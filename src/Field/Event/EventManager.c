#include "Field/FieldRegion.h"

#include "Display.h"
#include "Engine/Core/System.h"
#include "Engine/EasyTask.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/IO/TouchInput.h"
#include "Engine/Overlay/OverlayDispatcher.h"
#include "Engine/Resources/TexVram.h"
#include "Engine/Sound/CriSndMgr.h"
#include "Engine/Sound/SndMgr.h"
#include "Field/Battle/FieldBattleSetup.h"
#include "Field/Battle/FieldEncounter.h"
#include "Field/Event/EventFlags.h"
#include "Field/Event/EventManager.h"
#include "Field/Event/EventTables.h"
#include "Field/Event/Events.h"
#include "Field/Scene/FieldAmbientSound.h"
#include "Field/Scene/FieldBg.h"
#include "Field/Scene/FieldMain.h"
#include "Field/Scene/FieldMusic.h"
#include "Field/Scene/FieldPaths.h"
#include "Field/Tasks/FldMesWindow.h"
#include "Field/Tasks/FldSpriteFrame.h"
#include "Field/Tasks/Fld_Badge.h"
#include "Field/Tasks/Fld_BustShot.h"
#include "Field/Tasks/Fld_Choice.h"
#include "Field/Tasks/Fld_GetBase.h"
#include "Field/Tasks/Fld_GetItem.h"
#include "Field/Tasks/Fld_GetMess.h"
#include "Field/Tasks/Fld_GetPlate.h"
#include "Field/Tasks/Fld_Player.h"
#include "Field/Tasks/Fld_TalkEventDecide.h"
#include "Field/Tasks/Fld_TalkEventKeywordMenu.h"
#include "Field/Tasks/Fld_TalkEventStringPlate.h"
#include "Field/Tasks/Fld_TalkEventTitle.h"
#include "Field/Tasks/Fld_TalkEventTouch.h"
#include "Field/Tasks/Fld_TouchNext.h"
#include "Field/Tasks/Fld_UGFade.h"
#include "Field/Tasks/Fld_WhichArrow.h"
#include "Save/Inventory.h"
#include "Save/Savefile.h"
#include "Util/SysFont.h"
#include "nitro/reg.h"
#include <nitro/types.h>
#include <stdarg.h>

extern s32 FldEvent_HandleScriptEnd(FieldEventManager* eventMgr);

// Nonmatching
void FldEvent_SetCurrent(FieldEvent event) {
    const s16* const* scripts = EventScripts;
    s32               index   = (event >= 2207) ? event - 2207 : event;

    gSaveData.eventScriptPos = 0;
    gSaveData.currentEvent   = event;
    gSaveData.eventScript    = scripts[index];
}

static BOOL FldEvent_IsTouchEvent(FieldEventManager* eventMgr) {
    if (gSaveData.isNormalPlay == FALSE) {
        if (gSaveData.currentEvent >= EVENT_TOUCH_STROKE_SELECT && gSaveData.currentEvent <= EVENT_TOUCH_STROKE_BEGIN_BASE) {
            return TRUE;
        }
    }
    if (eventMgr->touchEventKind != TOUCH_KIND_NONE) {
        return TRUE;
    }
    return FALSE;
}

void FldEvent_AdvanceScript(FieldEventManager* eventMgr) {
    s16* script = gSaveData.eventScript;

    gSaveData.eventScriptPos += FldEvent_OpLengths[script[gSaveData.eventScriptPos]];
    if (eventMgr->canFastForward && FldEvent_IsTouchEvent(eventMgr) == FALSE && eventMgr->isFastForwarding) {
        while (TRUE) {
            s16 op = script[gSaveData.eventScriptPos];

            switch (op) {
                case EVOP_BEGIN_SCENE_BLACK:
                case EVOP_BEGIN_SCENE_WHITE:
                case EVOP_BEGIN_SCENE_BLACK_2:
                case EVOP_BEGIN_SCENE_WHITE_TIMED:
                case EVOP_BEGIN_SCENE_BLACK_TIMED:
                case EVOP_SET_FADE_WHITE:
                case EVOP_SET_FADE_BLACK:
                case EVOP_SET_FADE_WHITE_TIMED:
                case EVOP_SET_FADE_BLACK_TIMED:
                case EVOP_SET_GATE:
                case EVOP_SKIP_STOP:
                case EVOP_BATTLE:
                case EVOP_EXIT_FIELD:
                case EVOP_SET_KEYWORD:
                case EVOP_BADGE_ANIM:
                case EVOP_SKIP_STOP_2:
                case EVOP_PLAY_BGM:
                case EVOP_STOP_ADX:
                case EVOP_END:
                case EVOP_END_SCENE:
                    return;
                default:
                    gSaveData.eventScriptPos += FldEvent_OpLengths[op];
            }
        }
    }
}

s32 FldEvent_ResolvePose(FieldEventManager* eventMgr, s32 pose) {
    if (pose == BUST_POSE_AUTO) {
        s32 prevVal = eventMgr->nextAutoPose;
        pose        = eventMgr->nextAutoPose % BUST_POSE_COUNT;
        eventMgr->nextAutoPose++;
        eventMgr->nextAutoPose = eventMgr->nextAutoPose & 0xFFFFFFFFFFFFFFFF;
    }
    return pose;
}

// Nonmatching: target keeps the entry test of the const-init loop
u32 FldEvent_GetBustIndex(s32 pose) {
    FieldBustShotPoseTable bounds = FieldBustShotPoseBounds;
    u32                    i;

    for (i = 0; i < BUST_SLOT_COUNT; i++) {
        if (pose < bounds.bounds[i]) {
            return i;
        }
    }
    return i;
}

u32* FldEvent_GetBustSlot(FieldEventManager* eventMgr, s32 pose) {
    u32* slot;

    if (pose == BUST_POSE_LAST) {
        if (eventMgr->lastBustSlot != NULL) {
            return eventMgr->lastBustSlot;
        }
        slot = eventMgr->taskId_BustShots;
    } else {
        slot = &eventMgr->taskId_BustShots[FldEvent_GetBustIndex(pose)];
    }
    eventMgr->lastBustSlot = slot;
    return slot;
}

BOOL FldEvent_HideBust(TaskPool* taskPool, u32* bustSlot, s16 toNearEdge) {
    if (*bustSlot != -1) {
        Fld_BustShot_SlideOut(EasyTask_GetTaskById(taskPool, *bustSlot), toNearEdge, 0);
        if (Fld_BustShot_IsSlideOutDone(EasyTask_GetTaskById(taskPool, *bustSlot)) == FALSE) {
            return FALSE;
        }
        EasyTask_DeleteTask(taskPool, *bustSlot);
        *bustSlot = -1;
        return TRUE;
    }
    return TRUE;
}

void FldEvent_DeleteAllWindows(FieldEventManager* eventMgr) {
    for (s32 i = 0; i < MES_SLOT_COUNT; i++) {
        if (eventMgr->taskId_MesWindows[i] != -1) {
            EasyTask_DeleteTask(&eventMgr->taskPool, eventMgr->taskId_MesWindows[i]);
            eventMgr->taskId_MesWindows[i] = -1;
        }
    }
}

void FldEvent_DeleteBubbles(FieldEventManager* eventMgr) {
    for (s32 i = MES_SLOT_BUBBLE; i < MES_SLOT_COUNT; i++) {
        if (eventMgr->taskId_MesWindows[i] != -1) {
            EasyTask_DeleteTask(&eventMgr->taskPool, eventMgr->taskId_MesWindows[i]);
            eventMgr->taskId_MesWindows[i] = -1;
        }
    }
}

BOOL FldEvent_UpdateWindows(FieldEventManager* eventMgr) {
    s32  i;
    BOOL found = FALSE;

    for (i = 0; i < MES_SLOT_COUNT; i++) {
        if ((eventMgr->taskId_MesWindows[i] != -1) &&
            (EasyTask_ValidateTaskId(&eventMgr->taskPool, &eventMgr->taskId_MesWindows[i])))
        {
            if (FieldEvent_IsDebugSkipHeld()) {
                if (eventMgr->currentWindow == i) {
                    FldMesWindow_SkipAnim(EasyTask_GetTaskById(&eventMgr->taskPool, eventMgr->taskId_MesWindows[i]));
                } else {
                    EasyTask_DeleteTask(&eventMgr->taskPool, eventMgr->taskId_MesWindows[i]);
                    eventMgr->taskId_MesWindows[i] = -1;
                }
            }
            found = TRUE;
        }
    }
    return found;
}

void FldEvent_ScrollOtherWindowsInRange(FieldEventManager* eventMgr, s16 distance, s32 first, s32 end) {
    for (s32 i = first; i < end; i++) {
        if ((eventMgr->taskId_MesWindows[i] != -1) && (eventMgr->currentWindow != i)) {
            if (FieldEvent_IsDebugSkipHeld()) {
                EasyTask_DeleteTask(&eventMgr->taskPool, eventMgr->taskId_MesWindows[i]);
                eventMgr->taskId_MesWindows[i] = -1;
            } else {
                FldMesWindow_ScrollUp(EasyTask_GetTaskById(&eventMgr->taskPool, eventMgr->taskId_MesWindows[i]), distance);
                FldMesWindow_SetPriority(EasyTask_GetTaskById(&eventMgr->taskPool, eventMgr->taskId_MesWindows[i]), 2);
            }
        }
    }
}

void FldEvent_ScrollOtherDialogs(FieldEventManager* eventMgr, s16 distance) {
    FldEvent_ScrollOtherWindowsInRange(eventMgr, distance, MES_SLOT_DIALOG, MES_SLOT_BUBBLE);
}

void FldEvent_ScrollOtherBubbles(FieldEventManager* eventMgr, s16 distance) {
    FldEvent_ScrollOtherWindowsInRange(eventMgr, distance, MES_SLOT_BUBBLE, MES_SLOT_COUNT);
}

void FldEvent_ScrollWindowsInRange(FieldEventManager* eventMgr, s16 distance, s32 first, s32 end) {
    for (s32 i = first; i < end; i++) {
        if (eventMgr->taskId_MesWindows[i] != -1) {
            if (FieldEvent_IsDebugSkipHeld()) {
                EasyTask_DeleteTask(&eventMgr->taskPool, eventMgr->taskId_MesWindows[i]);
                eventMgr->taskId_MesWindows[i] = -1;
            } else {
                FldMesWindow_ScrollUp(EasyTask_GetTaskById(&eventMgr->taskPool, eventMgr->taskId_MesWindows[i]), distance);
                FldMesWindow_SetPriority(EasyTask_GetTaskById(&eventMgr->taskPool, eventMgr->taskId_MesWindows[i]), 2);
            }
        }
    }
}

void FldEvent_ScrollAllWindows(FieldEventManager* eventMgr, s16 distance) {
    FldEvent_ScrollWindowsInRange(eventMgr, distance, MES_SLOT_DIALOG, MES_SLOT_COUNT);
}

void FldEvent_ScrollBubbles(FieldEventManager* eventMgr, s16 distance) {
    FldEvent_ScrollWindowsInRange(eventMgr, distance, MES_SLOT_BUBBLE, MES_SLOT_COUNT);
}

void FldEvent_ScrollDialogs(FieldEventManager* eventMgr, s16 distance) {
    FldEvent_ScrollWindowsInRange(eventMgr, distance, MES_SLOT_DIALOG, MES_SLOT_BUBBLE);
}

u32* FldEvent_FindFreeWindowInRange(FieldEventManager* eventMgr, s32 first, s32 end) {
    for (s32 i = first; i < end; i++) {
        if (eventMgr->taskId_MesWindows[i] == -1) {
            eventMgr->currentWindow = i;
            return &eventMgr->taskId_MesWindows[i];
        }
    }
    return NULL;
}

u32* FldEvent_GetFreeDialogSlot(FieldEventManager* eventMgr) {
    return FldEvent_FindFreeWindowInRange(eventMgr, MES_SLOT_DIALOG, MES_SLOT_BUBBLE);
}

u32* FldEvent_GetFreeBubbleSlot(FieldEventManager* eventMgr) {
    return FldEvent_FindFreeWindowInRange(eventMgr, MES_SLOT_BUBBLE, MES_SLOT_COUNT);
}

void FldEvent_InitState(FieldEventManager* eventMgr) {
    for (s32 i = 0; i < BUST_SLOT_COUNT; i++) {
        eventMgr->taskId_BustShots[i] = -1;
    }

    eventMgr->lastBustSlot = NULL;
    for (s32 i = 0; i < MES_SLOT_COUNT; i++) {
        eventMgr->taskId_MesWindows[i] = -1;
    }

#ifdef REGION_USA
    eventMgr->messagePage = 0;
#endif
    eventMgr->currentWindow     = -1;
    eventMgr->speakerPose       = BUST_POSE_LAST;
    eventMgr->shiftWindowsLeft  = FALSE;
    eventMgr->sceneSoundPending = TRUE;
    eventMgr->talkPromptOpen    = FALSE;
    eventMgr->canFastForward    = TRUE;
    eventMgr->isFastForwarding  = FALSE;
    eventMgr->respawnHumans     = FALSE;
    eventMgr->humansRespawned   = FALSE;
    eventMgr->newKeywordCount   = 0;
    eventMgr->newItemCount      = 0;
    eventMgr->touchEventKind    = TOUCH_KIND_NONE;
}

s32 FldEvent_IsFocusBgVisible(void) {
    return Display_GetSubControls()->layers & LAYER_BG3;
}

void FldEvent_RaiseSpeakerOverFocusBg(FieldEventManager* eventMgr, u32 bustTaskId, Task* bust) {
    u32 speakerTaskId;

    if (FldEvent_IsFocusBgVisible() != 0) {
        speakerTaskId = *FldEvent_GetBustSlot(eventMgr, eventMgr->speakerPose);
        if (speakerTaskId == bustTaskId) {
            Fld_BustShot_SetPriority(bust, 0);
        }
    }
}

void FldEvent_EnterBust(FieldEventManager* eventMgr, s32 pose, s32 frames, s16 fromX, s16 fromY, s16 toX, s16 toY) {
    s32  resolvedPose = FldEvent_ResolvePose(eventMgr, pose);
    u32* bustSlot     = FldEvent_GetBustSlot(eventMgr, resolvedPose);
    u32  taskId       = *bustSlot;

    if (taskId != -1) {
        Task* bust = EasyTask_GetTaskById(&eventMgr->taskPool, taskId);
        Fld_BustShot_ChangePose(&eventMgr->taskPool, bust, pose, TRUE);
        Fld_BustShot_ClearPoseChanged(bust);
        Fld_BustShot_MoveTo(bust, toX, toY, frames);
        FldEvent_RaiseSpeakerOverFocusBg(eventMgr, *bustSlot, bust);
    } else {
        *bustSlot =
            Fld_BustShot_CreateTask(&eventMgr->taskPool, eventMgr->dataType, resolvedPose, frames, fromX, fromY, toX, toY);
    }
}

void FldEvent_OpenSpeakerBubble(FieldEventManager* eventMgr) {
    u32*  windowSlot = FldEvent_GetFreeBubbleSlot(eventMgr);
    u32*  bustSlot   = FldEvent_GetBustSlot(eventMgr, eventMgr->speakerPose);
    Task* bust       = EasyTask_GetTaskById(&eventMgr->taskPool, *bustSlot);
    s32   x          = Fld_BustShot_GetScreenX(bust);
#ifdef REGION_USA
    *windowSlot = FldMesWindow_Create(&eventMgr->taskPool, eventMgr->dataType, x, 208, x, 208, 0, FLDMES_WINKIND_LARGE_FIRST,
                                      8, 0, 0, 0);
#else
    *windowSlot =
        FldMesWindow_Create(&eventMgr->taskPool, eventMgr->dataType, x, 208, x, 208, 0, FLDMES_WINKIND_LARGE_FIRST, 8, 0, 0);
#endif
}

BOOL FldEvent_UpdateKeywordMenu(FieldEventManager* eventMgr) {
    s32 keyword = Fld_TalkEventKeywordMenu_GetTouchedKeyword(
        &eventMgr->taskPool, EasyTask_GetTaskById(&eventMgr->taskPool, eventMgr->taskId_KeywordMenu));

    if (keyword >= 0) {
        if (keyword != eventMgr->highlightedKeyword) {
            eventMgr->highlightedKeyword = keyword;
        } else {
            SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_EXECUTE);

            Task* bust = EasyTask_GetTaskById(&eventMgr->taskPool, *FldEvent_GetBustSlot(eventMgr, eventMgr->speakerPose));
            Fld_BustShot_SetPriority(bust, 1);

            s16 x                     = Fld_BustShot_GetScreenX(bust);
            gSaveData.selectedKeyword = eventMgr->highlightedKeyword;
            EasyTask_DeleteTask(&eventMgr->taskPool, eventMgr->taskId_KeywordMenu);
            eventMgr->taskId_KeywordMenu = -1;
            Display_GetSubControls()->layers &= ~LAYER_BG3;
            Display_SetBlendLayers(DISPLAY_SUB, LAYER_NONE, LAYER_NONE);
            Display_SetBlendCoeffs(DISPLAY_SUB, 0, 0);
            eventMgr->taskId_KeywordDecide = Fld_TalkEventDecide_CreateTask(&eventMgr->taskPool, eventMgr->dataType, x, 120);
            eventMgr->taskId_TalkMarker    = Fld_Badge_CreateTask(&eventMgr->taskPool, eventMgr->dataType, x, 120, 0, 1);
            Fld_Badge_SetAnimation(EasyTask_GetTaskById(&eventMgr->taskPool, eventMgr->taskId_TalkMarker), 2);
            FldEvent_OpenSpeakerBubble(eventMgr);
            FldEvent_ScrollBubbles(eventMgr, FLDMES_SCROLL_STEP);
        }
        return FALSE;
    }
    if (keyword != -2) {
        return TRUE;
    }
    return FALSE;
}

BOOL FldEvent_UpdateKeywordChoice(FieldEventManager* eventMgr) {
    if (eventMgr->taskId_KeywordDecide != -1) {
        if (EasyTask_ValidateTaskId(&eventMgr->taskPool, &eventMgr->taskId_KeywordDecide) == 0) {
            EasyTask_DeleteTask(&eventMgr->taskPool, eventMgr->taskId_TalkMarker);
            eventMgr->taskId_TalkMarker = -1;
            eventMgr->keywordCallback(eventMgr);
        }
        return FALSE;
    }
    if (eventMgr->taskId_KeywordMenu == -1) {
        return TRUE;
    }
    return FldEvent_UpdateKeywordMenu(eventMgr);
}

static BOOL FldEvent_CheckAdvanceInput(FieldEventManager* eventMgr) {
    if (FldEvent_UpdateKeywordChoice(eventMgr) == FALSE) {
        return FALSE;
    }
    if ((TouchInput_WasTouchPressed()) ||
        (SysControl.buttonState.pressedButtons & (INPUT_ABXY | INPUT_DPAD | INPUT_BUTTON_START)))
    {
        return TRUE;
    }
    if (FieldEvent_IsDebugSkipHeld()) {
        return TRUE;
    }
    return FALSE;
}

void FldEvent_CrossFadeBust(FieldEventManager* eventMgr, s16 pose, s32 arg2, s32 frames) {
    Task* bust;
    u32*  bustSlot;

    bustSlot = FldEvent_GetBustSlot(eventMgr, pose);
    bust     = EasyTask_GetTaskById(&eventMgr->taskPool, *bustSlot);
    if (Fld_BustShot_IsCrossFadeDone(bust) != 0) {
        FldEvent_AdvanceScript(eventMgr);
    } else {
        Fld_BustShot_CrossFadeTo(&eventMgr->taskPool, bust, pose, arg2, frames);
    }
    FldEvent_RaiseSpeakerOverFocusBg(eventMgr, *bustSlot, bust);
}

void FldEvent_ChangeBustPose(FieldEventManager* eventMgr, s16 pose, s16 arg2) {
    Task* bust;
    u32*  bustSlot;

    bustSlot = FldEvent_GetBustSlot(eventMgr, pose);
    bust     = EasyTask_GetTaskById(&eventMgr->taskPool, *bustSlot);
    if (bust == NULL) {
        FldEvent_AdvanceScript(eventMgr);
        return;
    }
    if (Fld_BustShot_ConsumePoseChanged(bust) != 0) {
        FldEvent_AdvanceScript(eventMgr);
    } else {
        Fld_BustShot_ChangePose(&eventMgr->taskPool, bust, pose, arg2);
    }
    FldEvent_RaiseSpeakerOverFocusBg(eventMgr, *bustSlot, bust);
}

void FldEvent_BeginTalkScene(FieldEventManager* eventMgr) {
    if (eventMgr->topBgMode != TOP_BG_EVENT) {
        if (eventMgr->targetBrightness != g_DisplaySettings.controls[DISPLAY_SUB].brightness) {
            EasyFade_FadeBothDisplays(FADER_INSTANT, eventMgr->targetBrightness, (s32)eventMgr->fadeFrames);
            return;
        }
        REG_POWER_CNT |= 0x8000;
        FieldBg_SetTopBgMode(eventMgr, TOP_BG_EVENT);
        FieldBg_LoadScanPicture(eventMgr);
        Display_GetMainControls()->layers |= LAYER_BG1;
        Field_DestroyHud(eventMgr);
        Fld_Badge_SetVisible(EasyTask_GetTaskById(&eventMgr->taskPool, eventMgr->taskId_Badge), FALSE);
        FldEvent_AdvanceScript(eventMgr);
        EasyFade_FadeBothDisplays(FADER_INSTANT, BRIGHTNESS_NORMAL, eventMgr->fadeFrames);
        eventMgr->taskId_TalkTitle = Fld_TalkEventTitle_CreateTask(&eventMgr->taskPool, eventMgr->dataType);
        return;
    }
    FldEvent_AdvanceScript(eventMgr);
}

void FldEvent_BeginFieldScene(FieldEventManager* eventMgr) {
    EasyFade_FadeMainDisplay(FADER_INSTANT, BRIGHTNESS_NORMAL, eventMgr->fadeFrames);
    if (eventMgr->taskId_UGFade == -1) {
        Display_SetBlendCoeffs(DISPLAY_MAIN, 0, 16);
        eventMgr->taskId_UGFade =
            Fld_UGFade_CreateTask(&eventMgr->taskPool, (u16)eventMgr->fadeFrames, 0, &eventMgr->taskId_UGFade);
    }
    if (eventMgr->topBgMode != TOP_BG_EVENT) {
        if (eventMgr->targetBrightness != g_DisplaySettings.controls[DISPLAY_SUB].brightness) {
            EasyFade_FadeSubDisplay(FADER_INSTANT, eventMgr->targetBrightness, eventMgr->fadeFrames);
            return;
        }
        FieldBg_SetTopBgMode(eventMgr, TOP_BG_EVENT);
        FldEvent_AdvanceScript(eventMgr);
        EasyFade_FadeSubDisplay(FADER_INSTANT, BRIGHTNESS_NORMAL, eventMgr->fadeFrames);
        return;
    }
    FldEvent_AdvanceScript(eventMgr);
}

BOOL FldEvent_HideAllBusts(FieldEventManager* eventMgr) {
    for (s32 i = 0; i < BUST_SLOT_COUNT; i++) {
        FldEvent_HideBust(&eventMgr->taskPool, &eventMgr->taskId_BustShots[i], TRUE);
    }

    for (s32 i = 0; i < BUST_SLOT_COUNT; i++) {
        if (eventMgr->taskId_BustShots[i] != -1) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL FldEvent_ClearScene(FieldEventManager* eventMgr) {
    FldEvent_DeleteAllWindows(eventMgr);
    return FldEvent_HideAllBusts(eventMgr);
}

BOOL FldEvent_ChangeAreaBg(FieldEventManager* eventMgr, s16 area) {
    if (eventMgr->topBgMode != TOP_BG_EVENT_LOADED) {
        if (eventMgr->targetBrightness != g_DisplaySettings.controls[DISPLAY_SUB].brightness) {
            EasyFade_FadeSubDisplay(FADER_INSTANT, eventMgr->targetBrightness, eventMgr->fadeFrames);
            if (eventMgr->fieldObjectsLoaded) {
                EasyFade_FadeMainDisplay(FADER_INSTANT, eventMgr->targetBrightness, eventMgr->fadeFrames);
            }
        } else {
            FldEvent_DeleteAllWindows(eventMgr);
            if (FldEvent_HideAllBusts(eventMgr)) {
                return TRUE;
            }
            if (area == AREA_BG_CURRENT) {
                area = gSaveData.fieldArea;
            }
            FieldBg_LoadAreaBg(eventMgr, TOP_BG_EVENT_LOADED, area);
            if (eventMgr->fieldObjectsLoaded) {
                EasyFade_FadeMainDisplay(FADER_INSTANT, BRIGHTNESS_NORMAL, eventMgr->fadeFrames);
                if (eventMgr->taskId_UGFade == -1) {
                    if (area == gSaveData.fieldArea) {
                        eventMgr->taskId_UGFade =
                            Fld_UGFade_CreateTask(&eventMgr->taskPool, (u16)eventMgr->fadeFrames, 0, &eventMgr->taskId_UGFade);
                    } else {
                        eventMgr->taskId_UGFade =
                            Fld_UGFade_CreateTask(&eventMgr->taskPool, (u16)eventMgr->fadeFrames, 1, &eventMgr->taskId_UGFade);
                    }
                }
            }
            EasyFade_FadeSubDisplay(FADER_INSTANT, BRIGHTNESS_NORMAL, eventMgr->fadeFrames);
        }
        return TRUE;
    }

    if (area == gSaveData.fieldArea) {
        eventMgr->topBgMode = TOP_BG_EVENT;
    } else {
        eventMgr->topBgMode = TOP_BG_EVENT_OTHER;
    }
    return FALSE;
}

BOOL FldEvent_GetItemMessages(u16 itemID, u16* nameMsg, u16* descMsg) {
    BOOL         isPin    = FALSE;
    ItemCategory category = Inventory_GetCategory(itemID);
    u16          index    = Inventory_GetCategorizedIndex(itemID);

    if (category == ITEM_CATEGORY_THREAD) {
        *nameMsg = index + SYSMSG_THREAD_NAMES_START;
        *descMsg = index + SYSMSG_THREAD_DESC_START;
    } else if (category == ITEM_CATEGORY_FOOD) {
        *nameMsg = index + SYSMSG_FOOD_NAMES_START;
        *descMsg = index + SYSMSG_FOOD_DESC_START;
    } else if (category == ITEM_CATEGORY_SWAG) {
        *nameMsg = index + SYSMSG_SWAG_NAMES_START;
        *descMsg = index + SYSMSG_SWAG_DESC_START;
    } else {
        *nameMsg = index + SYSMSG_PIN_NAMES_START;
        *descMsg = index + SYSMSG_PIN_EFFECT_HELP_START;
        isPin    = TRUE;
    }
    return isPin;
}

void FldEvent_ShowFocusBg(FieldEventManager* eventMgr) {
    Display_GetSubControls()->layers |= LAYER_BG3;
    Display_GetBG3Settings(DISPLAY_SUB)->priority        = 0;
    g_DisplaySettings.engineState[DISPLAY_SUB].blendMode = 1;

    Display_SetBlendLayers(DISPLAY_SUB, LAYER_BG3, LAYER_BG2 | LAYER_OBJ);
    eventMgr->blendEva = 0;
    eventMgr->blendEvb = I2F(16);
    Display_SetBlendCoeffs(DISPLAY_SUB, F2I(eventMgr->blendEva), F2I(eventMgr->blendEvb));
    eventMgr->blendTimer = 30;
    DebugOvlDisp_Push((OverlayCB)FieldMain_StepBlendInSub, eventMgr, PROCESS_STAGE_INIT);
}

void FldEvent_HideFocusBg(FieldEventManager* eventMgr) {
    eventMgr->blendEva   = I2F(10);
    eventMgr->blendEvb   = I2F(8);
    eventMgr->blendTimer = 10;
    DebugOvlDisp_Push((OverlayCB)FieldMain_StepBlendOutSub, eventMgr, PROCESS_STAGE_INIT);
}

void FldEvent_BeginScene(FieldEventManager* eventMgr) {
    if (eventMgr->sceneSoundPending) {
        SndMgr_StartPlayingSeqWithCustomSeqArc(1, 2, 7);
        eventMgr->sceneSoundPending = FALSE;
    }
    if (eventMgr->talkEventActive) {
        FldEvent_BeginTalkScene(eventMgr);
        return;
    }
    FldEvent_BeginFieldScene(eventMgr);
}

void FldEvent_SetupScreenFade(FieldEventManager* eventMgr, s32 screens, s16 target, s16 frames) {
    eventMgr->screenFadeScreens = screens;
    eventMgr->screenFadeFrames  = frames;
    if (eventMgr->screenFadeFrames == 0) {
        eventMgr->screenFadeFrames = 1;
    }
    eventMgr->screenFadeMain = I2F(g_DisplaySettings.controls[DISPLAY_MAIN].brightness);
    eventMgr->screenFadeSub  = I2F(g_DisplaySettings.controls[DISPLAY_SUB].brightness);
    if (target == SCREEN_FADE_TO_WHITE) {
        eventMgr->screenFadeTarget = BRIGHTNESS_WHITE;
        return;
    }
    if (target == SCREEN_FADE_TO_BLACK) {
        eventMgr->screenFadeTarget = BRIGHTNESS_BLACK;
        return;
    }
    eventMgr->screenFadeTarget = BRIGHTNESS_NORMAL;
}

#ifdef REGION_USA
BOOL FldEvent_WaitTap(FieldEventManager* eventMgr) {
    if (eventMgr->taskId_MesWindows[eventMgr->currentWindow] != -1) {
        if (FldMesWindow_IsAnimating(
                EasyTask_GetTaskById(&eventMgr->taskPool, eventMgr->taskId_MesWindows[eventMgr->currentWindow])))
        {
            return FALSE;
        }
    }

    Task* bust = EasyTask_GetTaskById(&eventMgr->taskPool, *FldEvent_GetBustSlot(eventMgr, BUST_POSE_LAST));
    if ((bust != NULL) && Fld_BustShot_IsMoveDone(bust) == 0) {
        return FALSE;
    }
    if (eventMgr->taskId_TouchNext == -1) {
        BOOL isTalkEvent = FALSE;
        if (eventMgr->talkEventActive) {
            isTalkEvent = TRUE;
        }
        eventMgr->taskId_TouchNext = Fld_TouchNext_CreateTask(&eventMgr->taskPool, eventMgr->dataType, isTalkEvent);
    }
    if (FldEvent_CheckAdvanceInput(eventMgr)) {
        SndMgr_StartPlayingSE(SEIDX_SE_DIALOG_NEXT);
        if (eventMgr->taskId_TouchNext != -1) {
            EasyTask_DeleteTask(&eventMgr->taskPool, eventMgr->taskId_TouchNext);
            eventMgr->taskId_TouchNext = -1;
        }
        return TRUE;
    }
    return FALSE;
}
#endif

#ifdef REGION_USA
void FldEvent_AdvanceMessage(u32 windowTaskId, FieldEventManager* eventMgr, s16 message) {
#else
void FldEvent_AdvanceMessage(u32 windowTaskId, FieldEventManager* eventMgr) {
#endif
    if (windowTaskId != -1) {
#ifdef REGION_USA
        if ((eventMgr->messagePage + 1) == SysFont_LoadMsgCount((u16)message)) {
            eventMgr->messagePage = 0;
            FldEvent_AdvanceScript(eventMgr);
        } else {
            gSaveData.eventReturnPos    = gSaveData.eventScriptPos;
            gSaveData.eventReturnScript = gSaveData.eventScript;
            gSaveData.eventScript       = EvScript_ScrollNextPageReturn;
            gSaveData.eventScriptPos    = 0;
        }
#else
        FldEvent_AdvanceScript(eventMgr);
#endif
    } else {
        FldEvent_ScrollAllWindows(eventMgr, FLDMES_SCROLL_OUT);
        gSaveData.eventReturnPos    = gSaveData.eventScriptPos;
        gSaveData.eventReturnScript = gSaveData.eventScript;
        gSaveData.eventScript       = EvScript_MsgPageReturn;
        gSaveData.eventScriptPos    = 0;
    }
}

void FldEvent_RunScript(FieldEventManager* eventMgr) {
    s16* script = gSaveData.eventScript;

    FldEvent_UpdateWindows(eventMgr);
    switch (script[gSaveData.eventScriptPos]) {
        case EVOP_BEGIN_SCENE_BLACK:
        case EVOP_BEGIN_SCENE_BLACK_2:
            eventMgr->targetBrightness = BRIGHTNESS_BLACK;
            eventMgr->fadeFrames       = 16;
            FldEvent_BeginScene(eventMgr);
            return;
        case EVOP_BEGIN_SCENE_BLACK_TIMED:
            eventMgr->targetBrightness = BRIGHTNESS_BLACK;
            eventMgr->fadeFrames       = script[gSaveData.eventScriptPos + 1];
            FldEvent_BeginScene(eventMgr);
            return;
        case EVOP_BEGIN_SCENE_WHITE:
            eventMgr->targetBrightness = BRIGHTNESS_WHITE;
            eventMgr->fadeFrames       = 16;
            FldEvent_BeginScene(eventMgr);
            return;
        case EVOP_BEGIN_SCENE_WHITE_TIMED:
            eventMgr->targetBrightness = BRIGHTNESS_WHITE;
            eventMgr->fadeFrames       = script[gSaveData.eventScriptPos + 1];
            FldEvent_BeginScene(eventMgr);
            return;
        case EVOP_SET_FADE_WHITE_TIMED_2:
            eventMgr->targetBrightness = BRIGHTNESS_WHITE;
            eventMgr->fadeFrames       = script[gSaveData.eventScriptPos + 1];
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_SET_FADE_BLACK_TIMED_2:
            eventMgr->targetBrightness = BRIGHTNESS_BLACK;
            eventMgr->fadeFrames       = script[gSaveData.eventScriptPos + 1];
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_BUST_ENTER_RIGHT:
            FldEvent_EnterBust(eventMgr, script[gSaveData.eventScriptPos + 1], 20, BUST_X_OFF_RIGHT, BUST_Y_MIDDLE,
                               BUST_X_RIGHT, BUST_Y_MIDDLE);
            FldEvent_AdvanceScript(eventMgr);
            func_ov030_020aac84(eventMgr);
            return;
        case EVOP_BUST_ENTER_LEFT:
            FldEvent_EnterBust(eventMgr, script[gSaveData.eventScriptPos + 1], 20, BUST_X_OFF_LEFT, BUST_Y_MIDDLE, BUST_X_LEFT,
                               BUST_Y_MIDDLE);
            FldEvent_AdvanceScript(eventMgr);
            func_ov030_020aac84(eventMgr);
            return;
        case EVOP_BUST_ENTER_RIGHT_TIMED:
            FldEvent_EnterBust(eventMgr, script[gSaveData.eventScriptPos + 1], script[gSaveData.eventScriptPos + 2],
                               BUST_X_OFF_RIGHT, BUST_Y_MIDDLE, BUST_X_RIGHT, BUST_Y_MIDDLE);
            FldEvent_AdvanceScript(eventMgr);
            func_ov030_020aac84(eventMgr);
            return;
        case EVOP_BUST_ENTER_LEFT_TIMED:
            FldEvent_EnterBust(eventMgr, script[gSaveData.eventScriptPos + 1], script[gSaveData.eventScriptPos + 2],
                               BUST_X_OFF_LEFT, BUST_Y_MIDDLE, BUST_X_LEFT, BUST_Y_MIDDLE);
            FldEvent_AdvanceScript(eventMgr);
            func_ov030_020aac84(eventMgr);
            return;
        case EVOP_BUST_ENTER:
            FldEvent_EnterBust(eventMgr, script[gSaveData.eventScriptPos + 1], script[gSaveData.eventScriptPos + 2],
                               script[gSaveData.eventScriptPos + 3], script[gSaveData.eventScriptPos + 4],
                               script[gSaveData.eventScriptPos + 5], script[gSaveData.eventScriptPos + 6]);
            FldEvent_AdvanceScript(eventMgr);
            func_ov030_020aac84(eventMgr);
            return;
        case EVOP_WAIT_TAP:
#ifdef REGION_USA
            if (FldEvent_WaitTap(eventMgr) == FALSE) {
                return;
            }
            FldEvent_AdvanceScript(eventMgr);
            return;
#else
        {
            Task* bust;

            if (eventMgr->taskId_MesWindows[eventMgr->currentWindow] != -1) {
                if (FldMesWindow_IsAnimating(
                        EasyTask_GetTaskById(&eventMgr->taskPool, eventMgr->taskId_MesWindows[eventMgr->currentWindow])))
                {
                    return;
                }
            }

            bust = EasyTask_GetTaskById(&eventMgr->taskPool, *FldEvent_GetBustSlot(eventMgr, BUST_POSE_LAST));
            if ((bust != NULL) && Fld_BustShot_IsMoveDone(bust) == 0) {
                return;
            }
            if (eventMgr->taskId_TouchNext == -1) {
                BOOL isTalkEvent = FALSE;
                if (eventMgr->talkEventActive) {
                    isTalkEvent = TRUE;
                }
                eventMgr->taskId_TouchNext = Fld_TouchNext_CreateTask(&eventMgr->taskPool, eventMgr->dataType, isTalkEvent);
            }
            if (FldEvent_CheckAdvanceInput(eventMgr) == FALSE) {
                return;
            }
            FldEvent_AdvanceScript(eventMgr);
            SndMgr_StartPlayingSE(SEIDX_SE_DIALOG_NEXT);
            if (eventMgr->taskId_TouchNext != -1) {
                EasyTask_DeleteTask(&eventMgr->taskPool, eventMgr->taskId_TouchNext);
                eventMgr->taskId_TouchNext = -1;
            }
            return;
        }
#endif
        case EVOP_MSG_MOVE:
            if (eventMgr->taskId_MesWindows[eventMgr->currentWindow] != -1) {
                Task* window = EasyTask_GetTaskById(&eventMgr->taskPool, eventMgr->taskId_MesWindows[eventMgr->currentWindow]);
                FldMesWindow_Move(window, script[gSaveData.eventScriptPos + 1], script[gSaveData.eventScriptPos + 2]);
            }
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_SET_GATE:
            FldGate_Set(script[gSaveData.eventScriptPos + 1]);
            FldEvent_AdvanceScript(eventMgr);
            return;

        case EVOP_MSG_KIND8: {
            u32* windowSlot = FldEvent_GetFreeDialogSlot(eventMgr);
#ifdef REGION_USA
            *windowSlot = FldMesWindow_CreateMessage(
                &eventMgr->taskPool, eventMgr->dataType, (s16)(script[gSaveData.eventScriptPos + 1] - 64),
                script[gSaveData.eventScriptPos + 2], 64, script[gSaveData.eventScriptPos + 2],
                script[gSaveData.eventScriptPos + 3], 8, 8, 1, eventMgr->messagePage);
            FldEvent_AdvanceMessage(*windowSlot, eventMgr, script[gSaveData.eventScriptPos + 3]);
#else
            *windowSlot = FldMesWindow_CreateMessage(
                &eventMgr->taskPool, eventMgr->dataType, (s16)(script[gSaveData.eventScriptPos + 1] - 64),
                script[gSaveData.eventScriptPos + 2], 64, script[gSaveData.eventScriptPos + 2],
                script[gSaveData.eventScriptPos + 3], 8, 8, 1);
            FldEvent_AdvanceMessage(*windowSlot, eventMgr);
#endif
        } break;

        case EVOP_MSG_KIND8_EX: {
            u32* windowSlot = FldEvent_GetFreeDialogSlot(eventMgr);
#ifdef REGION_USA
            *windowSlot = FldMesWindow_CreateMessage(
                &eventMgr->taskPool, eventMgr->dataType, (s16)(script[gSaveData.eventScriptPos + 1] - 64),
                script[gSaveData.eventScriptPos + 2], 64, script[gSaveData.eventScriptPos + 2],
                script[gSaveData.eventScriptPos + 3], 8, script[gSaveData.eventScriptPos + 4], 1, eventMgr->messagePage);
            FldEvent_AdvanceMessage(*windowSlot, eventMgr, script[gSaveData.eventScriptPos + 3]);
#else
            *windowSlot = FldMesWindow_CreateMessage(
                &eventMgr->taskPool, eventMgr->dataType, (s16)(script[gSaveData.eventScriptPos + 1] - 64),
                script[gSaveData.eventScriptPos + 2], 64, script[gSaveData.eventScriptPos + 2],
                script[gSaveData.eventScriptPos + 3], 8, script[gSaveData.eventScriptPos + 4], 1);
            FldEvent_AdvanceMessage(*windowSlot, eventMgr);
#endif
        } break;

        case EVOP_MSG_KIND2_CLEAR: {
            FldEvent_DeleteAllWindows(eventMgr);
            u32* windowSlot = FldEvent_GetFreeDialogSlot(eventMgr);
#ifdef REGION_USA
            *windowSlot = FldMesWindow_CreateMessage(
                &eventMgr->taskPool, eventMgr->dataType, script[gSaveData.eventScriptPos + 1],
                script[gSaveData.eventScriptPos + 2], 128, script[gSaveData.eventScriptPos + 2],
                script[gSaveData.eventScriptPos + 3], FLDMES_WINKIND_CAPTION, 0, 0, eventMgr->messagePage);
            FldEvent_AdvanceMessage(*windowSlot, eventMgr, script[gSaveData.eventScriptPos + 3]);
#else
            *windowSlot =
                FldMesWindow_CreateMessage(&eventMgr->taskPool, eventMgr->dataType, script[gSaveData.eventScriptPos + 1],
                                           script[gSaveData.eventScriptPos + 2], 128, script[gSaveData.eventScriptPos + 2],
                                           script[gSaveData.eventScriptPos + 3], FLDMES_WINKIND_CAPTION, 0, 0);
            FldEvent_AdvanceMessage(*windowSlot, eventMgr);
#endif
            return;
        }

        case EVOP_MSG_KIND12: {
            u32* windowSlot = FldEvent_GetFreeDialogSlot(eventMgr);
#ifdef REGION_USA
            *windowSlot = FldMesWindow_CreateMessage(
                &eventMgr->taskPool, eventMgr->dataType, script[gSaveData.eventScriptPos + 1],
                script[gSaveData.eventScriptPos + 2], FLDMES_X_AUTO, script[gSaveData.eventScriptPos + 2],
                script[gSaveData.eventScriptPos + 3], FLDMES_WINKIND_SHOUT, 8, 1, eventMgr->messagePage);
            FldEvent_AdvanceMessage(*windowSlot, eventMgr, script[gSaveData.eventScriptPos + 3]);
#else
            *windowSlot = FldMesWindow_CreateMessage(
                &eventMgr->taskPool, eventMgr->dataType, script[gSaveData.eventScriptPos + 1],
                script[gSaveData.eventScriptPos + 2], FLDMES_X_AUTO, script[gSaveData.eventScriptPos + 2],
                script[gSaveData.eventScriptPos + 3], FLDMES_WINKIND_SHOUT, 8, 1);
            FldEvent_AdvanceMessage(*windowSlot, eventMgr);
#endif
        } break;

        case EVOP_MSG_KIND12_EX: {
            u32* windowSlot = FldEvent_GetFreeDialogSlot(eventMgr);
#ifdef REGION_USA
            *windowSlot = FldMesWindow_CreateMessage(
                &eventMgr->taskPool, eventMgr->dataType, script[gSaveData.eventScriptPos + 1],
                script[gSaveData.eventScriptPos + 2], FLDMES_X_AUTO, script[gSaveData.eventScriptPos + 2],
                script[gSaveData.eventScriptPos + 3], FLDMES_WINKIND_SHOUT, script[gSaveData.eventScriptPos + 4], 1,
                eventMgr->messagePage);
            FldEvent_AdvanceMessage(*windowSlot, eventMgr, script[gSaveData.eventScriptPos + 3]);
#else
            *windowSlot = FldMesWindow_CreateMessage(
                &eventMgr->taskPool, eventMgr->dataType, script[gSaveData.eventScriptPos + 1],
                script[gSaveData.eventScriptPos + 2], FLDMES_X_AUTO, script[gSaveData.eventScriptPos + 2],
                script[gSaveData.eventScriptPos + 3], FLDMES_WINKIND_SHOUT, script[gSaveData.eventScriptPos + 4], 1);
            FldEvent_AdvanceMessage(*windowSlot, eventMgr);
#endif
        } break;

        case EVOP_MSG_KIND14: {
            u32* windowSlot = FldEvent_GetFreeDialogSlot(eventMgr);
#ifdef REGION_USA
            *windowSlot = FldMesWindow_CreateMessage(
                &eventMgr->taskPool, eventMgr->dataType, script[gSaveData.eventScriptPos + 1],
                script[gSaveData.eventScriptPos + 2], FLDMES_X_AUTO, script[gSaveData.eventScriptPos + 2],
                script[gSaveData.eventScriptPos + 3], 14, 8, 1, eventMgr->messagePage);
            FldEvent_AdvanceMessage(*windowSlot, eventMgr, script[gSaveData.eventScriptPos + 3]);
#else
            *windowSlot = FldMesWindow_CreateMessage(
                &eventMgr->taskPool, eventMgr->dataType, script[gSaveData.eventScriptPos + 1],
                script[gSaveData.eventScriptPos + 2], FLDMES_X_AUTO, script[gSaveData.eventScriptPos + 2],
                script[gSaveData.eventScriptPos + 3], 14, 8, 1);
            FldEvent_AdvanceMessage(*windowSlot, eventMgr);
#endif
        } break;

        case EVOP_MSG_KIND10: {
            u32* windowSlot = FldEvent_GetFreeDialogSlot(eventMgr);
#ifdef REGION_USA
            *windowSlot = FldMesWindow_CreateMessage(
                &eventMgr->taskPool, eventMgr->dataType, script[gSaveData.eventScriptPos + 1],
                script[gSaveData.eventScriptPos + 2], FLDMES_X_AUTO, script[gSaveData.eventScriptPos + 2],
                script[gSaveData.eventScriptPos + 3], FLDMES_WINKIND_SPEECH, 8, 1, eventMgr->messagePage);
            FldEvent_AdvanceMessage(*windowSlot, eventMgr, script[gSaveData.eventScriptPos + 3]);
#else
            *windowSlot = FldMesWindow_CreateMessage(
                &eventMgr->taskPool, eventMgr->dataType, script[gSaveData.eventScriptPos + 1],
                script[gSaveData.eventScriptPos + 2], FLDMES_X_AUTO, script[gSaveData.eventScriptPos + 2],
                script[gSaveData.eventScriptPos + 3], FLDMES_WINKIND_SPEECH, 8, 1);
            FldEvent_AdvanceMessage(*windowSlot, eventMgr);
#endif
        } break;

        case EVOP_MSG_KIND10_EX: {
            u32* windowSlot = FldEvent_GetFreeDialogSlot(eventMgr);
#ifdef REGION_USA
            *windowSlot = FldMesWindow_CreateMessage(
                &eventMgr->taskPool, eventMgr->dataType, script[gSaveData.eventScriptPos + 1],
                script[gSaveData.eventScriptPos + 2], FLDMES_X_AUTO, script[gSaveData.eventScriptPos + 2],
                script[gSaveData.eventScriptPos + 3], FLDMES_WINKIND_SPEECH, script[gSaveData.eventScriptPos + 4], 1,
                eventMgr->messagePage);
            FldEvent_AdvanceMessage(*windowSlot, eventMgr, script[gSaveData.eventScriptPos + 3]);
#else
            *windowSlot = FldMesWindow_CreateMessage(
                &eventMgr->taskPool, eventMgr->dataType, script[gSaveData.eventScriptPos + 1],
                script[gSaveData.eventScriptPos + 2], FLDMES_X_AUTO, script[gSaveData.eventScriptPos + 2],
                script[gSaveData.eventScriptPos + 3], FLDMES_WINKIND_SPEECH, script[gSaveData.eventScriptPos + 4], 1);
            FldEvent_AdvanceMessage(*windowSlot, eventMgr);
#endif
        } break;

        case EVOP_MSG: {
            u32* windowSlot = FldEvent_GetFreeDialogSlot(eventMgr);
#ifdef REGION_USA
            *windowSlot =
                FldMesWindow_CreateMessage(&eventMgr->taskPool, eventMgr->dataType, script[gSaveData.eventScriptPos + 1],
                                           script[gSaveData.eventScriptPos + 2], script[gSaveData.eventScriptPos + 3],
                                           script[gSaveData.eventScriptPos + 4], script[gSaveData.eventScriptPos + 5],
                                           (s32)(u8)script[gSaveData.eventScriptPos + 6], script[gSaveData.eventScriptPos + 7],
                                           (s32)(u8)script[gSaveData.eventScriptPos + 8], eventMgr->messagePage);
            FldEvent_AdvanceMessage(*windowSlot, eventMgr, script[gSaveData.eventScriptPos + 5]);
#else
            *windowSlot =
                FldMesWindow_CreateMessage(&eventMgr->taskPool, eventMgr->dataType, script[gSaveData.eventScriptPos + 1],
                                           script[gSaveData.eventScriptPos + 2], script[gSaveData.eventScriptPos + 3],
                                           script[gSaveData.eventScriptPos + 4], script[gSaveData.eventScriptPos + 5],
                                           (s32)(u8)script[gSaveData.eventScriptPos + 6], script[gSaveData.eventScriptPos + 7],
                                           (s32)(u8)script[gSaveData.eventScriptPos + 8]);
            FldEvent_AdvanceMessage(*windowSlot, eventMgr);
#endif
        } break;

        case EVOP_MSG_BUBBLE: {
            u8   winKind;
            s16  tailX;
            s16  windowX;
            u32* windowSlot;

            windowSlot = FldEvent_GetFreeBubbleSlot(eventMgr);
            winKind    = (u8)script[gSaveData.eventScriptPos + 6];
            tailX      = script[gSaveData.eventScriptPos + 1];
            windowX    = script[gSaveData.eventScriptPos + 3];
            if (winKind != FLDMES_WINKIND_CAPTION) {
                winKind = FLDMES_WINKIND_BUST_BUBBLE;
                tailX   = Fld_BustShot_GetScreenX(
                    EasyTask_GetTaskById(&eventMgr->taskPool, *FldEvent_GetBustSlot(eventMgr, eventMgr->speakerPose)));
                windowX = tailX;
            }
#ifdef REGION_USA
            *windowSlot = FldMesWindow_Create(&eventMgr->taskPool, eventMgr->dataType, windowX, 208, tailX, 208,
                                              script[gSaveData.eventScriptPos + 5], winKind,
                                              script[gSaveData.eventScriptPos + 7], 0, 0, eventMgr->messagePage);
            FldEvent_AdvanceMessage(*windowSlot, eventMgr, script[gSaveData.eventScriptPos + 5]);
#else
            *windowSlot =
                FldMesWindow_Create(&eventMgr->taskPool, eventMgr->dataType, windowX, 208, tailX, 208,
                                    script[gSaveData.eventScriptPos + 5], winKind, script[gSaveData.eventScriptPos + 7], 0, 0);
            FldEvent_AdvanceMessage(*windowSlot, eventMgr);
#endif
        } break;

        case EVOP_MSG_KIND: {
            u32* windowSlot = FldEvent_GetFreeDialogSlot(eventMgr);
#ifdef REGION_USA
            *windowSlot =
                FldMesWindow_CreateMessage(&eventMgr->taskPool, eventMgr->dataType, script[gSaveData.eventScriptPos + 1],
                                           script[gSaveData.eventScriptPos + 2], FLDMES_X_AUTO,
                                           script[gSaveData.eventScriptPos + 2], script[gSaveData.eventScriptPos + 3],
                                           (s32)(u8)script[gSaveData.eventScriptPos + 4], 8, 1, eventMgr->messagePage);
            FldEvent_AdvanceMessage(*windowSlot, eventMgr, script[gSaveData.eventScriptPos + 3]);
#else
            *windowSlot = FldMesWindow_CreateMessage(
                &eventMgr->taskPool, eventMgr->dataType, script[gSaveData.eventScriptPos + 1],
                script[gSaveData.eventScriptPos + 2], FLDMES_X_AUTO, script[gSaveData.eventScriptPos + 2],
                script[gSaveData.eventScriptPos + 3], (s32)(u8)script[gSaveData.eventScriptPos + 4], 8, 1);
            FldEvent_AdvanceMessage(*windowSlot, eventMgr);
#endif
        } break;

        case EVOP_MSG_PAGE_RETURN:
            if (FldEvent_UpdateWindows(eventMgr)) {
                return;
            }
            gSaveData.eventScriptPos = gSaveData.eventReturnPos;
            gSaveData.eventScript    = gSaveData.eventReturnScript;
            return;
#ifdef REGION_USA
        case EVOP_MSG_NEXT_PAGE_RETURN:
            if (FldEvent_WaitTap(eventMgr) == FALSE) {
                return;
            }
            eventMgr->messagePage++;
            gSaveData.eventScriptPos = gSaveData.eventReturnPos;
            gSaveData.eventScript    = gSaveData.eventReturnScript;
            return;
#endif
        case EVOP_DIALOG_SCROLL_OTHERS:
            FldEvent_ScrollOtherDialogs(eventMgr, FLDMES_SCROLL_STEP);
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_WINDOWS_SCROLL:
            FldEvent_ScrollAllWindows(eventMgr, FLDMES_SCROLL_STEP);
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_BUBBLE_SCROLL_OTHERS:
            FldEvent_ScrollOtherBubbles(eventMgr, FLDMES_SCROLL_STEP);
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_BUBBLE_SCROLL:
            FldEvent_ScrollBubbles(eventMgr, FLDMES_SCROLL_STEP);
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_WINDOWS_SCROLL_OUT:
            FldEvent_ScrollAllWindows(eventMgr, FLDMES_SCROLL_OUT);
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_BUBBLE_SCROLL_OUT:
            FldEvent_ScrollBubbles(eventMgr, FLDMES_SCROLL_OUT);
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_CLEAR_WINDOWS:
            FldEvent_DeleteAllWindows(eventMgr);
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_SKIP_STOP:
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_BATTLE:
            FieldBattle_SetupScripted(script[gSaveData.eventScriptPos + 1]);
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_EXIT_FIELD:
            eventMgr->exitRequest = FIELD_EXIT_RETURN;
            DebugOvlDisp_Pop();
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_SHIFT_WINDOWS_LEFT:
            eventMgr->shiftWindowsLeft = TRUE;
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_SET_KEYWORD:
            gSaveData.selectedKeyword = script[gSaveData.eventScriptPos + 1];
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_SUB_FADE_WHITE:
            EasyFade_FadeSubDisplay(FADER_SMOOTH, BRIGHTNESS_WHITE, 0);
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_SUB_FADE_CLEAR:
            EasyFade_FadeSubDisplay(FADER_SMOOTH, BRIGHTNESS_NORMAL, 0);
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_SCREEN_FADE_SETUP:
            FldEvent_SetupScreenFade(eventMgr, script[gSaveData.eventScriptPos + 1], script[gSaveData.eventScriptPos + 2],
                                     script[gSaveData.eventScriptPos + 3]);
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_SCREEN_FADE_SETUP_20:
            FldEvent_SetupScreenFade(eventMgr, script[gSaveData.eventScriptPos + 1], script[gSaveData.eventScriptPos + 2], 20);
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_SCREEN_FADE_RUN:
            if (FieldEvent_IsDebugSkipHeld()) {
                eventMgr->screenFadeFrames = 1;
            }
            if (eventMgr->screenFadeScreens == SCREEN_FADE_SUB) {
                func_02026590(&eventMgr->screenFadeSub, I2F(eventMgr->screenFadeTarget), eventMgr->screenFadeFrames);
                EasyFade_FadeSubDisplay(FADER_SMOOTH, F2I(eventMgr->screenFadeSub), 0);
            } else {
                if (eventMgr->screenFadeScreens == SCREEN_FADE_MAIN) {
                    func_02026590(&eventMgr->screenFadeMain, I2F(eventMgr->screenFadeTarget), eventMgr->screenFadeFrames);
                    EasyFade_FadeMainDisplay(FADER_SMOOTH, F2I(eventMgr->screenFadeMain), 0);
                } else {
                    func_02026590(&eventMgr->screenFadeMain, I2F(eventMgr->screenFadeTarget), eventMgr->screenFadeFrames);
                    EasyFade_FadeMainDisplay(FADER_SMOOTH, F2I(eventMgr->screenFadeMain), 0);
                    func_02026590(&eventMgr->screenFadeSub, I2F(eventMgr->screenFadeTarget), eventMgr->screenFadeFrames);
                    EasyFade_FadeSubDisplay(FADER_SMOOTH, F2I(eventMgr->screenFadeSub), 0);
                }
            }
            eventMgr->screenFadeFrames--;
            if (eventMgr->screenFadeFrames != 0) {
                return;
            }
            FldEvent_AdvanceScript(eventMgr);
            return;

        case EVOP_FOCUS_BUST_BEGIN: {
            u32 bustTaskId = *FldEvent_GetBustSlot(eventMgr, script[gSaveData.eventScriptPos + 1]);
            if (bustTaskId != -1) {
                Fld_BustShot_SetPriority(EasyTask_GetTaskById(&eventMgr->taskPool, bustTaskId), 0);
            }
            FieldBg_LoadDownScreenSubBg(eventMgr, 0);
            FldEvent_ShowFocusBg(eventMgr);
            FldEvent_AdvanceScript(eventMgr);
        } break;

        case EVOP_FOCUS_BUST_END:
            FldEvent_HideFocusBg(eventMgr);
            gSaveData.eventReturnPos    = gSaveData.eventScriptPos;
            gSaveData.eventReturnScript = gSaveData.eventScript;
            gSaveData.eventScript       = EvScript_FocusReturn;
            gSaveData.eventScriptPos    = 0;
            return;
        case EVOP_FOCUS_RETURN: {
            gSaveData.eventScriptPos = gSaveData.eventReturnPos;
            gSaveData.eventScript    = gSaveData.eventReturnScript;
            u32 bustTaskId           = *FldEvent_GetBustSlot(eventMgr, gSaveData.eventScript[gSaveData.eventScriptPos + 1]);
            if (bustTaskId != -1) {
                Fld_BustShot_SetPriority(EasyTask_GetTaskById(&eventMgr->taskPool, bustTaskId), 1);
            }
            FldEvent_AdvanceScript(eventMgr);
            return;
        }
        case EVOP_MSG_CLOSE:
            if (eventMgr->taskId_MesWindows[eventMgr->currentWindow] != -1) {
                FldMesWindow_Close(
                    EasyTask_GetTaskById(&eventMgr->taskPool, eventMgr->taskId_MesWindows[eventMgr->currentWindow]));
            }
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_PLAY_SE:
            SndMgr_StartPlayingSE((enum SndMgrSeIdx)script[gSaveData.eventScriptPos + 1]);
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_PLAY_SE_PAN:
            SndMgr_PlaySEWithPan(script[gSaveData.eventScriptPos + 1], script[gSaveData.eventScriptPos + 2]);
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_BADGE_ANIM: {
            Task* badge = EasyTask_GetTaskById(&eventMgr->taskPool, eventMgr->taskId_Badge);

            Fld_Badge_SetAnimation(badge, script[gSaveData.eventScriptPos + 2]);
            FldEvent_AdvanceScript(eventMgr);
            return;
        }
        case EVOP_SKIP_STOP_2:
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_PLAY_BGM:
            func_ov030_020c2fc0(script[gSaveData.eventScriptPos + 1]);
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_STOP_ADX:
            CriSndMgr_Stop(ADX_TITLE);
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_WAIT_RESET:
            gSaveData.eventWaitCounter = 0;
            FldEvent_AdvanceScript(eventMgr);
            /* fallthrough */
        case EVOP_WAIT_FRAMES:
            gSaveData.eventWaitCounter++;
            if (gSaveData.eventWaitCounter < script[gSaveData.eventScriptPos + 1]) {
                if (eventMgr->canFastForward == FALSE) {
                    return;
                }
                if (FieldEvent_IsDebugSkipHeld() == FALSE) {
                    return;
                }
            }
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_WAIT_CLEAR:
            if (FldEvent_UpdateWindows(eventMgr)) {
                return;
            }
            if (FldEvent_HideAllBusts(eventMgr)) {
                return;
            }
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_SHOW_KEYWORD_GET:
            eventMgr->newKeywordCount--;
            if (eventMgr->newKeywordCategories[eventMgr->newKeywordCount] == KEYWORD_MEME) {
                eventMgr->taskId_GetPlate =
                    Fld_GetPlate_CreateTask(&eventMgr->taskPool, eventMgr->dataType, SYSMSG_SYSTEM_MESSAGE_START + 2);
            } else if (eventMgr->newKeywordCategories[eventMgr->newKeywordCount] == KEYWORD_PHOTO) {
                eventMgr->taskId_GetPlate =
                    Fld_GetPlate_CreateTask(&eventMgr->taskPool, eventMgr->dataType, SYSMSG_SYSTEM_MESSAGE_START + 3);
            } else {
                eventMgr->taskId_GetPlate =
                    Fld_GetPlate_CreateTask(&eventMgr->taskPool, eventMgr->dataType, SYSMSG_SYSTEM_MESSAGE_START + 4);
            }

            eventMgr->taskId_Mess  = Fld_GetMess_CreateTask(&eventMgr->taskPool, eventMgr->dataType,
                                                            eventMgr->newKeywordDescs[eventMgr->newKeywordCount],
                                                            eventMgr->newKeywordNames[eventMgr->newKeywordCount]);
            eventMgr->taskId_Plate = Fld_TalkEventStringPlate_CreateTask(
                &eventMgr->taskPool, eventMgr->dataType, 136, 96, eventMgr->newKeywordCategories[eventMgr->newKeywordCount],
                eventMgr->newKeywords[eventMgr->newKeywordCount], 0);

            if (eventMgr->newKeywordCategories[eventMgr->newKeywordCount] == KEYWORD_MEME) {
                eventMgr->taskId_Item  = Fld_WhichArrow_CreateTask(&eventMgr->taskPool, eventMgr->dataType, 96, 4, 1);
                eventMgr->taskId_Arrow = Fld_WhichArrow_CreateTask(&eventMgr->taskPool, eventMgr->dataType, 96, 5, 1);
            } else if (eventMgr->newKeywordCategories[eventMgr->newKeywordCount] == KEYWORD_PHOTO) {
                eventMgr->taskId_Item  = Fld_WhichArrow_CreateTask(&eventMgr->taskPool, eventMgr->dataType, 96, 7, 1);
                eventMgr->taskId_Arrow = Fld_WhichArrow_CreateTask(&eventMgr->taskPool, eventMgr->dataType, 96, 8, 1);
            } else {
                eventMgr->taskId_Item  = Fld_WhichArrow_CreateTask(&eventMgr->taskPool, eventMgr->dataType, 96, 10, 1);
                eventMgr->taskId_Arrow = Fld_WhichArrow_CreateTask(&eventMgr->taskPool, eventMgr->dataType, 96, 11, 1);
            }
            SndMgr_StartPlayingSE(SEIDX_SE_GET_KEYWORD);
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_HIDE_KEYWORD_GET:
            EasyTask_DeleteTask(&eventMgr->taskPool, eventMgr->taskId_GetPlate);
            EasyTask_DeleteTask(&eventMgr->taskPool, eventMgr->taskId_Mess);
            EasyTask_DeleteTask(&eventMgr->taskPool, eventMgr->taskId_Plate);
            EasyTask_DeleteTask(&eventMgr->taskPool, eventMgr->taskId_Item);
            EasyTask_DeleteTask(&eventMgr->taskPool, eventMgr->taskId_Arrow);
            FldEvent_AdvanceScript(eventMgr);
            return;

        case EVOP_SHOW_ITEM_GET: {
            u16 nameMsg;
            u16 descMsg;

            eventMgr->newItemCount--;

            BOOL isPin = FldEvent_GetItemMessages(eventMgr->newItems[eventMgr->newItemCount], &nameMsg, &descMsg);
            eventMgr->taskId_GetPlate = Fld_GetPlate_CreateTask(&eventMgr->taskPool, eventMgr->dataType, nameMsg);
            eventMgr->taskId_Mess = Fld_GetMess_CreateTask(&eventMgr->taskPool, eventMgr->dataType, descMsg, SYSFONT_NO_LIMIT);
            eventMgr->taskId_Plate = Fld_GetBase_CreateTask(&eventMgr->taskPool, eventMgr->dataType, isPin);
            eventMgr->taskId_Item =
                Fld_GetItem_CreateTask(&eventMgr->taskPool, eventMgr->dataType, eventMgr->newItems[eventMgr->newItemCount]);
            SndMgr_StartPlayingSE(SEIDX_SE_GET_ITEM);
            FldEvent_AdvanceScript(eventMgr);
        } break;

        case EVOP_HIDE_ITEM_GET:
            EasyTask_DeleteTask(&eventMgr->taskPool, eventMgr->taskId_GetPlate);
            EasyTask_DeleteTask(&eventMgr->taskPool, eventMgr->taskId_Mess);
            EasyTask_DeleteTask(&eventMgr->taskPool, eventMgr->taskId_Plate);
            EasyTask_DeleteTask(&eventMgr->taskPool, eventMgr->taskId_Item);
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_BUST_WAIT_MOVE:

            if (Fld_BustShot_IsMoveDone(EasyTask_GetTaskById(
                    &eventMgr->taskPool, *FldEvent_GetBustSlot(eventMgr, script[gSaveData.eventScriptPos + 1]))) == 0)
            {
                return;
            }
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_BUST_FLIP:
            Fld_BustShot_ToggleFlip(EasyTask_GetTaskById(
                &eventMgr->taskPool, *FldEvent_GetBustSlot(eventMgr, script[gSaveData.eventScriptPos + 1])));
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_BUST_NUDGE: {
            Task* bust = EasyTask_GetTaskById(&eventMgr->taskPool,
                                              *FldEvent_GetBustSlot(eventMgr, script[gSaveData.eventScriptPos + 1]));

            Fld_BustShot_Nudge(bust, script[gSaveData.eventScriptPos + 2]);
            FldEvent_AdvanceScript(eventMgr);
            return;
        }
        case EVOP_BUST_MOVE_CENTER: {
            Task* bust = EasyTask_GetTaskById(&eventMgr->taskPool,
                                              *FldEvent_GetBustSlot(eventMgr, script[gSaveData.eventScriptPos + 1]));

            Fld_BustShot_MoveToCenter(bust, script[gSaveData.eventScriptPos + 2]);
            FldEvent_AdvanceScript(eventMgr);
            return;
        }
        case EVOP_BUST_SORT: {
            Task* bust = EasyTask_GetTaskById(&eventMgr->taskPool,
                                              *FldEvent_GetBustSlot(eventMgr, script[gSaveData.eventScriptPos + 1]));

            Fld_BustShot_SetSortKey(bust, script[gSaveData.eventScriptPos + 2]);
            FldEvent_AdvanceScript(eventMgr);
            return;
        }
        case EVOP_BUST_MOVE: {
            Task* bust = EasyTask_GetTaskById(&eventMgr->taskPool,
                                              *FldEvent_GetBustSlot(eventMgr, script[gSaveData.eventScriptPos + 1]));

            Fld_BustShot_MoveTo(bust, script[gSaveData.eventScriptPos + 2], script[gSaveData.eventScriptPos + 3],
                                script[gSaveData.eventScriptPos + 4]);
            FldEvent_AdvanceScript(eventMgr);
            return;
        }
        case EVOP_BUST_CROSSFADE:
            FldEvent_CrossFadeBust(eventMgr, script[gSaveData.eventScriptPos + 1], 1, script[gSaveData.eventScriptPos + 2]);
            return;
        case EVOP_BUST_POSE:
            FldEvent_ChangeBustPose(eventMgr, script[gSaveData.eventScriptPos + 1], 1);
            return;
        case EVOP_BUST_POSE_EX:
            FldEvent_ChangeBustPose(eventMgr, script[gSaveData.eventScriptPos + 1], script[gSaveData.eventScriptPos + 2]);
            return;
        case EVOP_BUST_SHAKE:
            Fld_BustShot_StartShake(EasyTask_GetTaskById(
                &eventMgr->taskPool, *FldEvent_GetBustSlot(eventMgr, script[gSaveData.eventScriptPos + 1])));
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_BUST_HIDE:
            if (FldEvent_HideBust(&eventMgr->taskPool, FldEvent_GetBustSlot(eventMgr, script[gSaveData.eventScriptPos + 1]),
                                  TRUE) == FALSE)
            {
                return;
            }
            FldEvent_AdvanceScript(eventMgr);
            FldEvent_RunScript(eventMgr);
            return;
        case EVOP_BUST_HIDE_LAST:
            if (FldEvent_HideBust(&eventMgr->taskPool, FldEvent_GetBustSlot(eventMgr, BUST_POSE_LAST), TRUE) == FALSE) {
                return;
            }
            FldEvent_AdvanceScript(eventMgr);
            FldEvent_RunScript(eventMgr);
            return;
        case EVOP_BUST_HIDE_MODE0:
            if (FldEvent_HideBust(&eventMgr->taskPool, FldEvent_GetBustSlot(eventMgr, script[gSaveData.eventScriptPos + 1]),
                                  FALSE) == FALSE)
            {
                return;
            }
            FldEvent_AdvanceScript(eventMgr);
            FldEvent_RunScript(eventMgr);
            return;
        case EVOP_BUST_SLIDE_OUT: {
            Task* bust = EasyTask_GetTaskById(&eventMgr->taskPool,
                                              *FldEvent_GetBustSlot(eventMgr, script[gSaveData.eventScriptPos + 1]));

            Fld_BustShot_SlideOut(bust, script[gSaveData.eventScriptPos + 2], 1);
            FldEvent_AdvanceScript(eventMgr);
            return;
        }
        case EVOP_BUST_SWAP_SIDE: {
            Task* bust = EasyTask_GetTaskById(&eventMgr->taskPool,
                                              *FldEvent_GetBustSlot(eventMgr, script[gSaveData.eventScriptPos + 1]));

            Fld_BustShot_SwapSide(bust, script[gSaveData.eventScriptPos + 2]);
            FldEvent_AdvanceScript(eventMgr);
            return;
        }
        case EVOP_SHOW_PICTURE:
            eventMgr->eventPictureId = script[gSaveData.eventScriptPos + 1];
            if ((GXx_GetMasterBrightness(&REG_MASTER_BRIGHT) != BRIGHTNESS_WHITE) &&
                (GXx_GetMasterBrightness(&REG_MASTER_BRIGHT) != BRIGHTNESS_BLACK))
            {
                DebugOvlDisp_Push((OverlayCB)FieldMain_StepFadeInMain, eventMgr, PROCESS_STAGE_INIT);
            }
            DebugOvlDisp_Push((OverlayCB)FieldMain_StepOpenEventPicture, eventMgr, PROCESS_STAGE_INIT);
            DebugOvlDisp_Push((OverlayCB)FieldMain_StepSetup2D, eventMgr, PROCESS_STAGE_INIT);
            DebugOvlDisp_Push((OverlayCB)FieldMain_StepCloseEventPicture, eventMgr, PROCESS_STAGE_INIT);
            if ((GXx_GetMasterBrightness(&REG_MASTER_BRIGHT) != BRIGHTNESS_WHITE) &&
                (GXx_GetMasterBrightness(&REG_MASTER_BRIGHT) != BRIGHTNESS_BLACK))
            {
                DebugOvlDisp_Push((OverlayCB)FieldMain_StepFadeMain, eventMgr, PROCESS_STAGE_INIT);
            }
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_CLOSE_TOUCH_EVENT:
            if (eventMgr->fieldObjectsLoaded == FALSE) {
                if ((GXx_GetMasterBrightness(&REG_MASTER_BRIGHT) != BRIGHTNESS_WHITE) &&
                    (GXx_GetMasterBrightness(&REG_MASTER_BRIGHT) != BRIGHTNESS_BLACK))
                {
                    DebugOvlDisp_Push((OverlayCB)FieldMain_StepStartUGFade, eventMgr, PROCESS_STAGE_INIT);
                }
                DebugOvlDisp_Push((OverlayCB)FieldMain_StepCloseTouchEvent, eventMgr, PROCESS_STAGE_INIT);
                if ((GXx_GetMasterBrightness(&REG_MASTER_BRIGHT) != BRIGHTNESS_WHITE) &&
                    (GXx_GetMasterBrightness(&REG_MASTER_BRIGHT) != BRIGHTNESS_BLACK))
                {
                    DebugOvlDisp_Push((OverlayCB)FieldMain_StepFadeMain, eventMgr, PROCESS_STAGE_INIT);
                }
            }
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_LOAD_AREA_BG:
            if (FldEvent_ChangeAreaBg(eventMgr, script[gSaveData.eventScriptPos + 1])) {
                return;
            }
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_NOP:
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_SET_FADE_WHITE:
            eventMgr->targetBrightness = BRIGHTNESS_WHITE;
            eventMgr->fadeFrames       = 16;
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_SET_FADE_WHITE_TIMED:
            eventMgr->targetBrightness = BRIGHTNESS_WHITE;
            eventMgr->fadeFrames       = script[gSaveData.eventScriptPos + 1];
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_SET_FADE_BLACK:
            eventMgr->targetBrightness = BRIGHTNESS_BLACK;
            eventMgr->fadeFrames       = 16;
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_SET_FADE_BLACK_TIMED:
            eventMgr->targetBrightness = BRIGHTNESS_BLACK;
            eventMgr->fadeFrames       = script[gSaveData.eventScriptPos + 1];
            FldEvent_AdvanceScript(eventMgr);
            return;
        case EVOP_END:
            eventMgr->isFastForwarding = FALSE;
            SndMgr_StartPlayingSE(SEIDX_EV_SE_LOOP_STOP);
            if (FldEvent_HandleScriptEnd(eventMgr)) {
                return;
            }
            if (eventMgr->newKeywordCount != 0) {
                eventMgr->canFastForward = FALSE;
                FldEvent_SetCurrent(EVENT_KEYWORD_GET);
                return;
            }
            if (eventMgr->newItemCount != 0) {
                eventMgr->canFastForward = FALSE;
                FldEvent_SetCurrent(EVENT_ITEM_GET);
                return;
            }
            if (gSaveData.isEventPending) {
                return;
            }
            FldEvent_SetCurrent(EVENT_END_SCENE);
            return;

        case EVOP_END_SCENE: {
            for (s32 i = 0; i < BUST_SLOT_COUNT; i++) {
                FldEvent_HideBust(&eventMgr->taskPool, &eventMgr->taskId_BustShots[i], TRUE);
            }

            if ((eventMgr->targetBrightness != g_DisplaySettings.controls[DISPLAY_MAIN].brightness) ||
                (eventMgr->targetBrightness != g_DisplaySettings.controls[DISPLAY_SUB].brightness))
            {
                EasyFade_FadeBothDisplays(FADER_INSTANT, eventMgr->targetBrightness, eventMgr->fadeFrames);
                return;
            }

            if (FldEvent_ClearScene(eventMgr)) {
                return;
            }
            if (eventMgr->taskId_TalkTitle != -1) {
                EasyTask_DeleteTask(&eventMgr->taskPool, eventMgr->taskId_TalkTitle);
                eventMgr->taskId_TalkTitle = -1;
            }
            if (eventMgr->taskId_TouchNext != -1) {
                EasyTask_DeleteTask(&eventMgr->taskPool, eventMgr->taskId_TouchNext);
                eventMgr->taskId_TouchNext = -1;
            }
            if (eventMgr->fieldObjectsLoaded == FALSE) {
                DebugOvlDisp_Push((OverlayCB)FieldMain_StepCloseTouchEvent, eventMgr, PROCESS_STAGE_INIT);
                return;
            }
            if (eventMgr->topBgMode != TOP_BG_AREA) {
                FieldBg_SetTopBgMode(eventMgr, TOP_BG_AREA);
            }
            if (eventMgr->talkEventActive) {
                REG_POWER_CNT &= ~0x8000;
                Display_GetMainControls()->layers &= ~LAYER_BG1;
                Field_CreateHud(eventMgr);
                Fld_Badge_SetVisible(EasyTask_GetTaskById(&eventMgr->taskPool, eventMgr->taskId_Badge), TRUE);
                eventMgr->talkEventActive = FALSE;
            }
            if (eventMgr->respawnHumans) {
                if (eventMgr->humansRespawned) {
                    eventMgr->respawnHumans = FALSE;
                } else {
                    if (eventMgr->humanCount != 0) {
                        for (s32 i = 0; i < eventMgr->humanCount; i++) {
                            EasyTask_DeleteTask(&eventMgr->taskPool, eventMgr->taskId_Humans[i]);
                        }
                        func_ov030_020c6300();
                        eventMgr->humanCount = 0;
                        return;
                    }
                    func_ov030_020c6150(&eventMgr->humanSpriteCache);
                    Field_SpawnHumans(eventMgr);
                    eventMgr->humansRespawned = TRUE;
                    return;
                }
            }
            Display_GetSubControls()->layers &= ~LAYER_BG3;
            Display_GetMainControls()->layers &= ~LAYER_BG1;
            Display_SetBlendLayers(DISPLAY_MAIN, LAYER_BG0, 0x3F);
            Display_SetBlendCoeffs(DISPLAY_MAIN, 10, 6);
            Fld_Badge_SetPriority(EasyTask_GetTaskById(&eventMgr->taskPool, eventMgr->taskId_Badge), 0);
            gSaveData.isEventActive = FALSE;
            SndMgr_StartPlayingSE(SEIDX_EV_SE_LOOP_STOP);
            func_ov030_020c2de8();
            func_ov030_020c2d50(gSaveData.areaPopulation[gSaveData.fieldArea]);
            Field_ReleaseEventPicture(eventMgr);
            if (eventMgr->shopEventActive) {
                func_ov030_020c2e28();
            }
            EasyFade_FadeBothDisplays(FADER_INSTANT, BRIGHTNESS_NORMAL, eventMgr->fadeFrames);
        } break;
    }
}

// Nonmatching
void FldEvent_BeginScript(FieldEventManager* eventMgr, FieldEvent event, s32 humanIndex) {
    if (gSaveData.isEventActive != FALSE) {
        return;
    }

    FldEvent_InitState(eventMgr);
    gSaveData.isEventActive = TRUE;

    if (event >= EVENTFLAG_NOBGM) {
        event -= EVENTFLAG_NOBGM;
    }

    gSaveData.eventScriptPos  = 0;
    gSaveData.eventHumanIndex = humanIndex;
    eventMgr->shopEventActive = FALSE;
    eventMgr->talkEventActive = FALSE;

    if (event >= EVENTFLAG_SHOP) {
        eventMgr->shopEventActive = TRUE;
        event -= EVENTFLAG_SHOP;
    } else if (event >= EVENTFLAG_TALK) {
        eventMgr->talkEventActive = TRUE;
        event -= EVENTFLAG_TALK;
    }

    FldEvent_SetCurrent(event);
    Fld_Player_StopWalking(EasyTask_GetTaskById(&eventMgr->taskPool, eventMgr->taskId_Player));
}

BOOL FldEvent_FadeToEvent(FieldEventManager* eventMgr, FieldEvent event) {
    for (s32 i = 0; i < BUST_SLOT_COUNT; i++) {
        FldEvent_HideBust(&eventMgr->taskPool, &eventMgr->taskId_BustShots[i], TRUE);
    }

    EasyFade_FadeBothDisplays(FADER_INSTANT, eventMgr->targetBrightness, eventMgr->fadeFrames);
    if (EasyFade_IsFading()) {
        return FALSE;
    }

    for (s32 i = 0; i < BUST_SLOT_COUNT; i++) {
        if (eventMgr->taskId_BustShots[i] != -1) {
            return FALSE;
        }
    }

    FldEvent_DeleteAllWindows(eventMgr);
    FldEvent_SetCurrent(event);
    FldEvent_AdvanceScript(eventMgr);
    return TRUE;
}

void FldEvent_FinishTouchEvent(FieldEventManager* eventMgr, FieldEvent event) {
    if (FldEvent_FadeToEvent(eventMgr, event) == FALSE) {
        return;
    }
    if (eventMgr->touchEventKind == TOUCH_KIND_COIN) {
        DebugOvlDisp_Push((OverlayCB)FieldMain_StepFadeInBoth, eventMgr, PROCESS_STAGE_INIT);
    } else if (eventMgr->touchEventResult != TOUCH_RESULT_QUIT) {
        DebugOvlDisp_Push((OverlayCB)FieldMain_StepStartUGFadeWithBg, eventMgr, PROCESS_STAGE_INIT);
    }
    DebugOvlDisp_Push((OverlayCB)FieldMain_StepCloseTouchEvent, eventMgr, PROCESS_STAGE_INIT);
    DebugOvlDisp_Push((OverlayCB)FieldMain_StepFadeBoth, eventMgr, PROCESS_STAGE_INIT);
}

void FldEvent_ShowTalkPrompt(FieldEventManager* eventMgr) {
    Task* bust = EasyTask_GetTaskById(&eventMgr->taskPool, *FldEvent_GetBustSlot(eventMgr, eventMgr->speakerPose));
    s16   x    = Fld_BustShot_GetScreenX(bust);

    eventMgr->taskId_TalkBadge = Fld_Badge_CreateTask(&eventMgr->taskPool, eventMgr->dataType, x, 120, 0, 1);
    SndMgr_PlaySEWithPan(SEIDX_DEV_SE_SCANBADGE_APPEAR02, x);
    Fld_Badge_SetAnimation(EasyTask_GetTaskById(&eventMgr->taskPool, eventMgr->taskId_TalkBadge), 2);
    eventMgr->taskId_TalkMarker  = Fld_TalkEventTouch_CreateTask(&eventMgr->taskPool, eventMgr->dataType, x, 120);
    eventMgr->highlightedKeyword = -1;
    FldEvent_ScrollDialogs(eventMgr, FLDMES_SCROLL_STEP);
    if (eventMgr->taskId_KeywordMenu != -1) {
        EasyTask_DeleteTask(&eventMgr->taskPool, eventMgr->taskId_KeywordMenu);
        eventMgr->taskId_KeywordMenu = -1;
    }
    FldEvent_HideFocusBg(eventMgr);
}

s32 FldEvent_RunChoice(FieldEventManager* eventMgr, s32 (*callback)(FieldEventManager*), s32 question, u16 count, ...) {
    if (eventMgr->taskId_Choice == -1) {
        FldEvent_DeleteAllWindows(eventMgr);

        va_list choices;
        if (count > 8) {
            count = 8;
        }
        va_start(choices, count);
        for (s32 index = 0; index < count; index++) {
            eventMgr->choiceMessages[index] = va_arg(choices, u16);
        }
        va_end(choices);

        eventMgr->taskId_ChoiceWindow =
#ifdef REGION_USA
            FldMesWindow_CreateMessage(&eventMgr->taskPool, eventMgr->dataType, 128, 96, 128, 96, question,
                                       FLDMES_WINKIND_CAPTION, 0, 0, 0);
#else
            FldMesWindow_CreateMessage(&eventMgr->taskPool, eventMgr->dataType, 128, 96, 128, 96, question,
                                       FLDMES_WINKIND_CAPTION, 0, 0);
#endif
        eventMgr->taskId_Choice =
            Fld_Choice_CreateTask(&eventMgr->taskPool, eventMgr->dataType, count, eventMgr->choiceMessages);
    } else {
        eventMgr->choiceResult =
            Fld_Choice_GetResult(&eventMgr->taskPool, EasyTask_GetTaskById(&eventMgr->taskPool, eventMgr->taskId_Choice));
        if (eventMgr->choiceResult >= 0) {
            EasyTask_DeleteTask(&eventMgr->taskPool, eventMgr->taskId_Choice);
            EasyTask_DeleteTask(&eventMgr->taskPool, eventMgr->taskId_ChoiceWindow);
            eventMgr->taskId_Choice = -1;
            callback(eventMgr);
        }
    }
    return 1;
}

s32 FldEvent_RunTalkPrompt(FieldEventManager* eventMgr, s32 speakerPose, s16 badgeEvent, s16 skipEvent,
                           s32 (*keywordCallback)(FieldEventManager*)) {
    s16 x;

    eventMgr->speakerPose     = speakerPose;
    eventMgr->talkBadgeEvent  = badgeEvent;
    eventMgr->talkSkipEvent   = skipEvent;
    eventMgr->keywordCallback = keywordCallback;
    if ((eventMgr->talkPromptOpen == FALSE) && (eventMgr->taskId_SpeakerDecide == -1)) {
        Task* bust = EasyTask_GetTaskById(&eventMgr->taskPool, *FldEvent_GetBustSlot(eventMgr, eventMgr->speakerPose));
        eventMgr->taskId_SpeakerDecide =
            Fld_TalkEventDecide_CreateSpeakerTask(&eventMgr->taskPool, eventMgr->dataType, Fld_BustShot_GetScreenX(bust), 120);
    } else if ((eventMgr->talkPromptOpen == FALSE) &&
               (EasyTask_ValidateTaskId(&eventMgr->taskPool, &eventMgr->taskId_SpeakerDecide) == 0))
    {
        eventMgr->talkPromptOpen       = TRUE;
        eventMgr->taskId_SpeakerDecide = -1;
        FldEvent_ShowTalkPrompt(eventMgr);
    } else {
        if (eventMgr->talkPromptOpen && (eventMgr->taskId_TalkBadge == -1)) {
            FldEvent_ShowTalkPrompt(eventMgr);
        } else if (eventMgr->talkPromptOpen && FldEvent_CheckAdvanceInput(eventMgr)) {
            Fld_BustShot_SetPriority(
                EasyTask_GetTaskById(&eventMgr->taskPool, *FldEvent_GetBustSlot(eventMgr, eventMgr->speakerPose)), 1);

            if ((TouchInput_WasTouchPressed() != 0) &&
                (Fld_Badge_IsTouched(EasyTask_GetTaskById(&eventMgr->taskPool, eventMgr->taskId_TalkBadge)) != 0))
            {
                SndMgr_StartPlayingSE(SEIDX_SE_SCANS_OPEN);
                Task* bust = EasyTask_GetTaskById(&eventMgr->taskPool, *FldEvent_GetBustSlot(eventMgr, eventMgr->speakerPose));
                Fld_BustShot_SetPriority(bust, 0);
                x = Fld_BustShot_GetScreenX(bust);
                FldMesWindow_SetPriority(
                    EasyTask_GetTaskById(&eventMgr->taskPool, eventMgr->taskId_MesWindows[eventMgr->currentWindow]), 2);
                if ((eventMgr->keywordCallback != NULL) && (FieldTalk_GetKeywordCount() != 0)) {
                    eventMgr->taskId_KeywordMenu =
                        Fld_TalkEventKeywordMenu_CreateTask(&eventMgr->taskPool, eventMgr->dataType, x);
                }
                FieldBg_LoadDownScreenSubBg(eventMgr, 1);
                FldEvent_ShowFocusBg(eventMgr);
                EasyTask_DeleteTask(&eventMgr->taskPool, eventMgr->taskId_TalkBadge);
                eventMgr->taskId_TalkBadge = -1;
                EasyTask_DeleteTask(&eventMgr->taskPool, eventMgr->taskId_TalkMarker);
                FldEvent_SetCurrent(eventMgr->talkBadgeEvent);
                FldEvent_AdvanceScript(eventMgr);
            } else {
                SndMgr_StartPlayingSE(SEIDX_SE_DIALOG_NEXT);
                EasyTask_DeleteTask(&eventMgr->taskPool, eventMgr->taskId_TalkBadge);
                eventMgr->taskId_TalkBadge = -1;
                EasyTask_DeleteTask(&eventMgr->taskPool, eventMgr->taskId_TalkMarker);
                eventMgr->talkPromptOpen = FALSE;
                FldEvent_SetCurrent(eventMgr->talkSkipEvent);
                FldEvent_AdvanceScript(eventMgr);
            }
        }
    }
    return 1;
}

s32 FldEvent_HandleTestCoinCue(FieldEventManager* eventMgr) {
    switch (eventMgr->touchEventTarget) {
        case COIN_CUE_MOVE:
            FldEvent_SetCurrent(EVENT_TOUCH_STROKE_HEAD_1);
            return 1;
        case COIN_CUE_FLICK:
            FldEvent_SetCurrent(EVENT_TOUCH_STROKE_HEAD_2);
            return 1;
        case COIN_CUE_IDLE:
            FldEvent_SetCurrent(EVENT_TOUCH_STROKE_HEAD_3);
            return 1;
        case COIN_CUE_ENTER_WHITE:
            FldEvent_SetCurrent(EVENT_TOUCH_STROKE_NECK_1);
            return 1;
        case COIN_CUE_ENTER_BLACK:
            FldEvent_SetCurrent(EVENT_TOUCH_STROKE_NECK_2);
            return 1;
        case COIN_CUE_ENTER_GATE:
            FldEvent_SetCurrent(EVENT_TOUCH_STROKE_NECK_3);
            return 1;
        case COIN_CUE_LEAVE_WHITE:
            FldEvent_SetCurrent(EVENT_TOUCH_STROKE_HAND_1);
            return 1;
        case COIN_CUE_LEAVE_BLACK:
            FldEvent_SetCurrent(EVENT_TOUCH_STROKE_HAND_2);
            return 1;
        case COIN_CUE_LEAVE_GATE:
            FldEvent_SetCurrent(EVENT_TOUCH_STROKE_HAND_3);
            return 1;
        case COIN_CUE_CHOOSE_WHITE:
            FldEvent_FinishTouchEvent(eventMgr, EVENT_BUST_TEST_10);
            return 0;
        case COIN_CUE_CHOOSE_BLACK:
            FldEvent_FinishTouchEvent(eventMgr, EVENT_BUST_TEST_11);
            return 0;
        case COIN_CUE_CHOOSE_GATE:
            FldEvent_FinishTouchEvent(eventMgr, EVENT_BUST_TEST_12);
            return 0;
        case COIN_CUE_EXAMINE:
            FldEvent_FinishTouchEvent(eventMgr, EVENT_BUST_TEST_2);
            return 0;
        default:
        case COIN_CUE_FLICK_END:
            return 0;
    }
}

s32 FldEvent_HandleScriptEnd(FieldEventManager* eventMgr) {
    if (gSaveData.isEventPending) {
        return 0;
    }
    if (gSaveData.chapter >= 44) {
        gSaveData.chapter = 0;
    }
    if (FieldChapterEventHandlers[gSaveData.chapter](eventMgr) != 0) {
        return 1;
    }
    if (func_ov030_020ab3b8(gSaveData.currentEvent) != 0) {
        s16 nextEvent              = func_ov030_020ab420(gSaveData.currentEvent);
        gSaveData.fieldEntryReason = 0;
        gSaveData.isEventPending   = TRUE;
        gSaveData.currentEvent     = nextEvent;
        FieldBattle_SetupScripted(-2);
        return 1;
    }
    if (func_ov030_020ab3ec(gSaveData.currentEvent) != 0) {
        FldEvent_GrantMasteredPin(eventMgr, PIN_1000_YEN);
        return 0;
    }

    if (gSaveData.currentEvent == EVENT_BEAT7_KITANIJI_LAST_STAND) {
        gSaveData.flashSequence = 48;
        gSaveData.flashExitMode = 0;
        eventMgr->exitRequest   = FIELD_EXIT_FLASH;
        DebugOvlDisp_Pop();
        return 0;
    } else if (gSaveData.currentEvent == EVENT_BUST_TEST_14) {
        if (FldEvent_FadeToEvent(eventMgr, EVENT_TOUCH_STROKE_SELECT) == FALSE) {
            return 1;
        }
        eventMgr->touchEventKind     = TOUCH_KIND_COIN;
        eventMgr->touchEventCallback = FldEvent_HandleTestCoinCue;
        eventMgr->touchEventMessage  = SYSMSG_SYSTEM_MESSAGE_START;
        eventMgr->touchEventResult   = TOUCH_RESULT_NONE;
        DebugOvlDisp_Push((OverlayCB)FieldMain_StepFadeIn, eventMgr, PROCESS_STAGE_INIT);
        DebugOvlDisp_Push((OverlayCB)FieldMain_StepOpenTouchEvent, eventMgr, PROCESS_STAGE_INIT);
        DebugOvlDisp_Push((OverlayCB)FieldMain_StepSetup2D, eventMgr, PROCESS_STAGE_INIT);
        DebugOvlDisp_Push((OverlayCB)FieldMain_StepCloseEventPicture, eventMgr, PROCESS_STAGE_INIT);
        DebugOvlDisp_Push((OverlayCB)FieldMain_StepFadeBoth, eventMgr, PROCESS_STAGE_INIT);
        return 1;
    } else if (gSaveData.currentEvent == EVENT_BUST_TEST_12) {
        if (FldEvent_FadeToEvent(eventMgr, EVENT_TOUCH_STROKE_SELECT) == FALSE) {
            return 1;
        }
        eventMgr->touchEventCompleteEvent    = EVENT_SHIKI2_POLISH_DONE;
        eventMgr->touchEventCompleteAltEvent = EVENT_SHIKI2_POLISH_DONE;
        eventMgr->touchEventKind             = TOUCH_KIND_PAT;
        eventMgr->touchEventCallback         = NULL;

        if (eventMgr->touchEventKind == TOUCH_KIND_PAT) {
            func_ov030_020aec1c(FIELD_FLAG_PAT_SEAL);
            func_ov030_020aec1c(FIELD_FLAG_EXAMINE_SEAL);
        } else if (eventMgr->touchEventKind == TOUCH_KIND_PAT_EXAMINE_ONLY) {
            func_ov030_020aec38(FIELD_FLAG_PAT_SEAL);
            func_ov030_020aec1c(FIELD_FLAG_EXAMINE_SEAL);
        } else if (eventMgr->touchEventKind == TOUCH_KIND_POLISH) {
            func_ov030_020aec1c(FIELD_FLAG_PAT_SEAL);
            func_ov030_020aec38(FIELD_FLAG_EXAMINE_SEAL);
        } else if (eventMgr->touchEventKind == TOUCH_KIND_POLISH_NO_TOOLS) {
            func_ov030_020aec38(FIELD_FLAG_PAT_SEAL);
            func_ov030_020aec38(FIELD_FLAG_EXAMINE_SEAL);
        }

        eventMgr->touchEventResult = TOUCH_RESULT_NONE;
        DebugOvlDisp_Push((OverlayCB)FieldMain_StepFadeIn, eventMgr, PROCESS_STAGE_INIT);
        DebugOvlDisp_Push((OverlayCB)FieldMain_StepOpenTouchEvent, eventMgr, PROCESS_STAGE_INIT);
        DebugOvlDisp_Push((OverlayCB)FieldMain_StepSetup2D, eventMgr, PROCESS_STAGE_INIT);
        DebugOvlDisp_Push((OverlayCB)FieldMain_StepCloseEventPicture, eventMgr, PROCESS_STAGE_INIT);
        DebugOvlDisp_Push((OverlayCB)FieldMain_StepFadeBoth, eventMgr, PROCESS_STAGE_INIT);
        return 1;
    } else if (gSaveData.currentEvent == EVENT_BUST_TEST_13) {
        if (FldEvent_FadeToEvent(eventMgr, EVENT_TOUCH_STROKE_SELECT) == FALSE) {
            return 1;
        }
        eventMgr->touchEventCompleteEvent    = EVENT_SHIKI2_POLISH_DONE;
        eventMgr->touchEventCompleteAltEvent = EVENT_SHIKI2_POLISH_DONE;
        eventMgr->touchEventKind             = TOUCH_KIND_POLISH_NO_TOOLS;
        eventMgr->touchEventCallback         = NULL;

        if (eventMgr->touchEventKind == TOUCH_KIND_PAT) {
            func_ov030_020aec1c(FIELD_FLAG_PAT_SEAL);
            func_ov030_020aec1c(FIELD_FLAG_EXAMINE_SEAL);
        } else if (eventMgr->touchEventKind == TOUCH_KIND_PAT_EXAMINE_ONLY) {
            func_ov030_020aec38(FIELD_FLAG_PAT_SEAL);
            func_ov030_020aec1c(FIELD_FLAG_EXAMINE_SEAL);
        } else if (eventMgr->touchEventKind == TOUCH_KIND_POLISH) {
            func_ov030_020aec1c(FIELD_FLAG_PAT_SEAL);
            func_ov030_020aec38(FIELD_FLAG_EXAMINE_SEAL);
        } else if (eventMgr->touchEventKind == TOUCH_KIND_POLISH_NO_TOOLS) {
            func_ov030_020aec38(FIELD_FLAG_PAT_SEAL);
            func_ov030_020aec38(FIELD_FLAG_EXAMINE_SEAL);
        }

        eventMgr->touchEventResult = TOUCH_RESULT_NONE;
        DebugOvlDisp_Push((OverlayCB)FieldMain_StepFadeIn, eventMgr, PROCESS_STAGE_INIT);
        DebugOvlDisp_Push((OverlayCB)FieldMain_StepOpenTouchEvent, eventMgr, PROCESS_STAGE_INIT);
        DebugOvlDisp_Push((OverlayCB)FieldMain_StepSetup2D, eventMgr, PROCESS_STAGE_INIT);
        DebugOvlDisp_Push((OverlayCB)FieldMain_StepCloseEventPicture, eventMgr, PROCESS_STAGE_INIT);
        DebugOvlDisp_Push((OverlayCB)FieldMain_StepFadeBoth, eventMgr, PROCESS_STAGE_INIT);
        return 1;
    } else {
        if (FldEvent_IsTouchEvent(eventMgr)) {
            if (eventMgr->touchEventResult == TOUCH_RESULT_NONE) {
                return 1;
            } else if (eventMgr->touchEventResult == TOUCH_RESULT_COMPLETE) {
                FldEvent_FinishTouchEvent(eventMgr, eventMgr->touchEventCompleteEvent);
                return 1;
            } else if (eventMgr->touchEventResult == TOUCH_RESULT_COMPLETE_ALT) {
                FldEvent_FinishTouchEvent(eventMgr, eventMgr->touchEventCompleteAltEvent);
                return 1;
            } else if (eventMgr->touchEventResult == TOUCH_RESULT_SCRIPT) {
                FldEvent_SetCurrent(eventMgr->touchEventTarget);
                FldEvent_AdvanceScript(eventMgr);
                eventMgr->touchEventResult = TOUCH_RESULT_NONE;
                return 1;
            } else if (eventMgr->touchEventResult == TOUCH_RESULT_COIN) {
                if (eventMgr->touchEventCallback != NULL) {
                    if (eventMgr->touchEventCallback(eventMgr) != 0) {
                        FldEvent_AdvanceScript(eventMgr);
                        eventMgr->touchEventResult = TOUCH_RESULT_NONE;
                    }
                    return 1;
                }
                FldEvent_FinishTouchEvent(eventMgr, EVENT_TOUCH_QUIT);
                return 1;
            } else if (eventMgr->touchEventResult == TOUCH_RESULT_QUIT) {
                FldEvent_FinishTouchEvent(eventMgr, EVENT_TOUCH_QUIT);
                return 1;
            }
        }
        return 0;
    }
}

void FldEvent_AddKeyword(FieldEventManager* eventMgr, s16 keyword, s16 desc, s16 category) {
    for (s32 i = 0; i < 16; i++) {
        if (keyword == gSaveData.keywords[i]) {
            return;
        }
        if (gSaveData.keywords[i] == -1) {
            gSaveData.keywords[i]          = keyword;
            gSaveData.keywordCategories[i] = category;
            if (eventMgr->newKeywordCount >= 8) {
                return;
            }
            eventMgr->newKeywords[eventMgr->newKeywordCount]     = keyword;
            eventMgr->newKeywordDescs[eventMgr->newKeywordCount] = desc;
            if (category == KEYWORD_MEME) {
                eventMgr->newKeywordNames[eventMgr->newKeywordCount] = keyword;
            } else {
                eventMgr->newKeywordNames[eventMgr->newKeywordCount] = -2;
            }
            eventMgr->newKeywordCategories[eventMgr->newKeywordCount] = category;
            eventMgr->newKeywordCount++;
            return;
        }
    }
}

u8 Field_GetTopBrand(void) {
    return gSaveData.brandTrends[Field_GetCurrentTrendZone()].ranking[0];
}

static BOOL FldEvent_CanGrantItem(u16 itemID, s32 addMode) {
    if (Inventory_HasRequiredQuantity(ITEM_STICKER_GAME_CLEARED, 1, 0) == FALSE) {
        return TRUE;
    }

    s32 price = func_02023be8(itemID, addMode);
    if (price == 0) {
        return FALSE;
    }
    if (price != 10000000) {
        return TRUE;
    }
    if (Inventory_HasRequiredQuantity(itemID, 1, 0) == FALSE) {
        return TRUE;
    }
    return FALSE;
}

void FldEvent_GrantItem(FieldEventManager* eventMgr, u16 itemID) {
    if (FldEvent_CanGrantItem(itemID, ITEM_ADD_DEFAULT) && Inventory_AddItem(itemID, ITEM_ADD_DEFAULT)) {
        eventMgr->newItems[eventMgr->newItemCount] = itemID;
        eventMgr->newItemCount++;
    }
}

void FldEvent_GrantMasteredPin(FieldEventManager* eventMgr, u16 itemID) {
    if (FldEvent_CanGrantItem(itemID, ITEM_ADD_MASTERED) && Inventory_AddItem(itemID, ITEM_ADD_MASTERED)) {
        eventMgr->newItems[eventMgr->newItemCount] = itemID;
        eventMgr->newItemCount++;
    }
}

void FldEvent_GrantStockpiledPin(FieldEventManager* eventMgr, u16 itemID) {
    if (FldEvent_CanGrantItem(itemID, ITEM_ADD_STOCKPILED) && Inventory_AddItem(itemID, ITEM_ADD_STOCKPILED)) {
        eventMgr->newItems[eventMgr->newItemCount] = itemID;
        eventMgr->newItemCount++;
    }
}
