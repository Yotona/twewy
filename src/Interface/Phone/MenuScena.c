#ifdef REGION_USA
    #define MENUSCENA_OVL_SELF 43
    #define MENUSCENA_OVL_MENU OVERLAY_43_ID
#else
    #define MENUSCENA_OVL_SELF 42
    #define MENUSCENA_OVL_MENU OVERLAY_42_ID

    #define data_0206aa78       data_0206b2d8
    #define data_0206aa7c       data_0206b2dc
    #define func_0202b878       func_0202b820
    #define func_ov030_020b0fe8 func_ov030_020b16f0
#endif

#include "Interface/Phone/MenuScena.h"
#include "Display.h"
#include "Engine/Core/DMA.h"
#include "Engine/Core/HBlank.h"
#include "Engine/Core/Interrupts.h"
#include "Engine/Core/Memory.h"
#include "Engine/Core/OamMgr.h"
#include "Engine/Core/System.h"
#include "Engine/File/DatMgr.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/IO/Input.h"
#include "Engine/IO/TouchInput.h"
#include "Engine/Overlay/OverlayDispatcher.h"
#include "Engine/Overlay/OverlayManager.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/ResourceMgr.h"
#include "Engine/Sound/CriSndMgr.h"
#include "Engine/Sound/SndMgr.h"
#include "Save/Inventory.h"
#include "Save/Savefile.h"
#include "SpriteMgr.h"
#include "common_data.h"
#include <nitro/fs/overlay.h>
#include <nitro/mi/cpumem.h>
#include <nitro/reg.h>

typedef struct {
    /* 0x00000 */ MenuStateBase base;
    /* 0x21618 */ s32           taskId_Icon;
    /* 0x2161C */ s32           taskId_SceChr[22];
    /* 0x21674 */ s32           taskId_SceStar[22];
    /* 0x216CC */ s32           taskId_SceRep[22];
    /* 0x21724 */ s32           taskId_Cur;
    /* 0x21728 */ char          unk_21728[0x21B44 - 0x21728];
    /* 0x21B44 */ s32           taskId_HelpCur;
#ifdef REGION_USA
    /* 0x21B48 */ s32 taskId_Pointer;
#endif
    /* 0x21B4C */ s32 taskId_HelpCurU;
    /* 0x21B50 */ s32 taskId_TextScrU;
    /* 0x21B54 */ s32 taskId_SceStarU;
    /* 0x21B58 */ s16 helpDelay;
    /* 0x21B5C */ s32 done;
#ifdef REGION_USA
    /* 0x21B60 */ u16 repeatTimer;
#endif
    /* 0x21B64 */ MenuScenaObject menuScena;
} MenuScenaState; // Size: 0x21D5C

void        func_0202b878(void);
extern void ProcessOverlay_MenuTop(void* state);
extern void func_ov030_020b0fe8(void* state);

void MenuScena_StageFadeIn(MenuScenaState* state);
void MenuScena_StageOpenHelp(MenuScenaState* state);
void MenuScena_StageMain(MenuScenaState* state);
void MenuScena_StageHelp(MenuScenaState* state);
void MenuScena_StageCloseHelp(MenuScenaState* state);
void MenuScena_StageReport(MenuScenaState* state);
void MenuScena_StageFadeOut(MenuScenaState* state);
void MenuScena_Init(MenuScenaState* state);
void MenuScena_Update(MenuScenaState* state);
void MenuScena_Destroy(MenuScenaState* state);
void MenuScena_RegisterVBlank(void);
void MenuScena_DeregisterVBlank(void);

static const char* data_ov043_020cbec4 = "Seq_MenuScena()";

static const OverlayProcess OvlProc_MenuScena = {
    .init = MenuScena_Init,
    .main = MenuScena_Update,
    .exit = MenuScena_Destroy,
};

// Pages of each chapter's secret report
static const u8 MenuScena_ReportPageCounts[22] = {6, 4, 5, 5, 6, 5, 6, 4, 3, 4, 6, 4, 4, 3, 5, 3, 5, 5, 5, 2, 5, 5};

// Position of each chapter in the list: three weeks of seven days, then the post-game chapter.
const Point MenuScena_ChapterPositions[22] = {
    {0x05, 0x22},
    {0x05, 0x38},
    {0x05, 0x4E},
    {0x05, 0x64},
    {0x05, 0x7A},
    {0x05, 0x90},
    {0x05, 0xA6},
    {0x58, 0x22},
    {0x58, 0x38},
    {0x58, 0x4E},
    {0x58, 0x64},
    {0x58, 0x7A},
    {0x58, 0x90},
    {0x58, 0xA6},
    {0xAB, 0x22},
    {0xAB, 0x38},
    {0xAB, 0x4E},
    {0xAB, 0x64},
    {0xAB, 0x7A},
    {0xAB, 0x90},
    {0xAB, 0xA6},
    {0x58, 0x0A},
};

const BinIdentifier MenuScena_BinIdentifiers[13] = {
    [9]  = {MENUSCENA_OVL_SELF, "Apl_Tak/Grp_MenuScena_OBU00.bin"},
    [4]  = {MENUSCENA_OVL_SELF, "Apl_Tak/Grp_MenuScena_OBD01.bin"},
    [8]  = {MENUSCENA_OVL_SELF,        "Apl_Tak/Grp_Menu_BGU.bin"},
    [1]  = {MENUSCENA_OVL_SELF, "Apl_Tak/Grp_MenuScena_BGD00.bin"},
    [5]  = {MENUSCENA_OVL_SELF, "Apl_Tak/Grp_MenuScena_OBD02.bin"},
    [3]  = {MENUSCENA_OVL_SELF, "Apl_Tak/Grp_MenuScena_OBD00.bin"},
    [0]  = {MENUSCENA_OVL_SELF, "Apl_Tak/Grp_MenuScena_BGD01.bin"},
    [7]  = {MENUSCENA_OVL_SELF, "Apl_Tak/Grp_MenuScena_BGU00.bin"},
    [2]  = {MENUSCENA_OVL_SELF,        "Apl_Tak/Grp_Menu_BGD.bin"},
    [6]  = {MENUSCENA_OVL_SELF, "Apl_Tak/Grp_MenuScena_OBD03.bin"},
    [10] = {MENUSCENA_OVL_SELF,        "Apl_Tak/Grp_MenuIcon.bin"},
    [11] = {MENUSCENA_OVL_SELF,    "Apl_Tak/Grp_Menu_fontSCR.bin"},
    [12] = {MENUSCENA_OVL_SELF,    "Apl_Tak/Grp_Menu_fontSCR.bin"},
};

// What earns each chapter's report stars
const MenuScenaStarCondition MenuScena_StarConditions[22][4] = {
    {    {562, MENUSCENA_STAR_ITEM},       {0, MENUSCENA_STAR_NONE},       {0, MENUSCENA_STAR_NONE},   {0, MENUSCENA_STAR_NONE}},
    {   {0, MENUSCENA_STAR_CHAPTER}, {0xFFFF, MENUSCENA_STAR_QUEST},     {554, MENUSCENA_STAR_ITEM},   {0, MENUSCENA_STAR_NONE}},
    {   {1, MENUSCENA_STAR_CHAPTER}, {0xFFFF, MENUSCENA_STAR_QUEST},     {559, MENUSCENA_STAR_ITEM}, {87, MENUSCENA_STAR_ENEMY}},
    {{0xFFFF, MENUSCENA_STAR_QUEST},     {569, MENUSCENA_STAR_ITEM},     {86, MENUSCENA_STAR_ENEMY}, {79, MENUSCENA_STAR_ENEMY}},
    {   {3, MENUSCENA_STAR_CHAPTER}, {0xFFFF, MENUSCENA_STAR_QUEST},     {583, MENUSCENA_STAR_ITEM}, {89, MENUSCENA_STAR_ENEMY}},
    {   {4, MENUSCENA_STAR_CHAPTER},    {2, MENUSCENA_STAR_CHAPTER}, {0xFFFF, MENUSCENA_STAR_QUEST}, {580, MENUSCENA_STAR_ITEM}},
    {   {5, MENUSCENA_STAR_CHAPTER}, {0xFFFF, MENUSCENA_STAR_QUEST},     {564, MENUSCENA_STAR_ITEM}, {90, MENUSCENA_STAR_ENEMY}},
    {    {567, MENUSCENA_STAR_ITEM},       {0, MENUSCENA_STAR_NONE},       {0, MENUSCENA_STAR_NONE},   {0, MENUSCENA_STAR_NONE}},
    {   {7, MENUSCENA_STAR_CHAPTER}, {0xFFFF, MENUSCENA_STAR_QUEST},     {574, MENUSCENA_STAR_ITEM}, {85, MENUSCENA_STAR_ENEMY}},
    {   {8, MENUSCENA_STAR_CHAPTER}, {0xFFFF, MENUSCENA_STAR_QUEST},     {566, MENUSCENA_STAR_ITEM}, {43, MENUSCENA_STAR_ENEMY}},
    {   {9, MENUSCENA_STAR_CHAPTER},    {6, MENUSCENA_STAR_CHAPTER}, {0xFFFF, MENUSCENA_STAR_QUEST}, {563, MENUSCENA_STAR_ITEM}},
    {  {10, MENUSCENA_STAR_CHAPTER}, {0xFFFF, MENUSCENA_STAR_QUEST},     {572, MENUSCENA_STAR_ITEM}, {83, MENUSCENA_STAR_ENEMY}},
    {  {11, MENUSCENA_STAR_CHAPTER}, {0xFFFF, MENUSCENA_STAR_QUEST},     {575, MENUSCENA_STAR_ITEM}, {21, MENUSCENA_STAR_ENEMY}},
    {  {12, MENUSCENA_STAR_CHAPTER}, {0xFFFF, MENUSCENA_STAR_QUEST},     {555, MENUSCENA_STAR_ITEM}, {91, MENUSCENA_STAR_ENEMY}},
    {{0xFFFF, MENUSCENA_STAR_QUEST},     {556, MENUSCENA_STAR_ITEM},     {80, MENUSCENA_STAR_ENEMY}, {82, MENUSCENA_STAR_ENEMY}},
    {  {14, MENUSCENA_STAR_CHAPTER}, {0xFFFF, MENUSCENA_STAR_QUEST},     {581, MENUSCENA_STAR_ITEM}, {65, MENUSCENA_STAR_ENEMY}},
    {  {15, MENUSCENA_STAR_CHAPTER}, {0xFFFF, MENUSCENA_STAR_QUEST},     {570, MENUSCENA_STAR_ITEM}, {88, MENUSCENA_STAR_ENEMY}},
    {  {16, MENUSCENA_STAR_CHAPTER},   {13, MENUSCENA_STAR_CHAPTER},     {553, MENUSCENA_STAR_ITEM},   {0, MENUSCENA_STAR_NONE}},
    {  {17, MENUSCENA_STAR_CHAPTER}, {0xFFFF, MENUSCENA_STAR_QUEST},     {558, MENUSCENA_STAR_ITEM}, {46, MENUSCENA_STAR_ENEMY}},
    {  {18, MENUSCENA_STAR_CHAPTER}, {0xFFFF, MENUSCENA_STAR_QUEST},     {582, MENUSCENA_STAR_ITEM}, {92, MENUSCENA_STAR_ENEMY}},
    {  {19, MENUSCENA_STAR_CHAPTER}, {0xFFFF, MENUSCENA_STAR_QUEST},     {576, MENUSCENA_STAR_ITEM}, {93, MENUSCENA_STAR_ENEMY}},
    {  {20, MENUSCENA_STAR_CHAPTER}, {0xFFFF, MENUSCENA_STAR_QUEST},     {557, MENUSCENA_STAR_ITEM}, {549, MENUSCENA_STAR_ITEM}},
};

void MenuScena_InitState(MenuScenaState* state) {
    MenuScenaObject* menuScena = &state->menuScena;

    state->done               = 0;
    state->helpDelay          = 0;
    menuScena->dirtyFlags     = 0;
    menuScena->iconPressed[0] = 0;
    menuScena->iconPressed[1] = 0;
    menuScena->pressTimer     = 0;
    menuScena->startChapter   = 0;
#ifndef REGION_USA
    menuScena->cursor = 0;
#endif
    for (u16 i = 0; i < 3; i++) {
        menuScena->helpPressed[i] = 0;
    }
    menuScena->helpPage      = 0;
    menuScena->helpPageCount = 0;
    menuScena->helpMode      = MENUSCENA_HELP_NONE;
#ifdef REGION_USA
    state->repeatTimer = 0;
    MenuScena_InitChapters(menuScena);
#else
    MenuScena_InitChapters(menuScena);
    MenuScena_HideIcons = FALSE;
#endif
}

void MenuScena_CreateTasks(MenuScenaState* state) {
    MenuScenaObject* menuScena = &state->menuScena;

    EasyTask_CreateTask(&state->base.taskPool, &Task_EasyFade, NULL, 0, NULL, NULL);
    EasyFade_FadeBothDisplays(FADER_SMOOTH, -16, 0x1000);
#ifdef REGION_USA
    state->taskId_Pointer = MenuScena_pointer_CreateTask(&state->base.taskPool, state->base.dataType, menuScena);
#endif
    state->taskId_Icon = MenuScena_icon_CreateTask(&state->base.taskPool, state->base.dataType, menuScena);
    state->taskId_Cur  = MenuScena_cur_CreateTask(&state->base.taskPool, state->base.dataType, menuScena);
    for (u16 i = 0; i < 21; i++) {
        state->taskId_SceChr[i] = MenuScena_sceChr_CreateTask(&state->base.taskPool, state->base.dataType, i, menuScena);
    }
    for (u16 i = 0; i < 22; i++) {
        state->taskId_SceStar[i] = MenuScena_sceStar_CreateTask(&state->base.taskPool, state->base.dataType, i, menuScena);
        state->taskId_SceRep[i]  = MenuScena_sceRep_CreateTask(&state->base.taskPool, state->base.dataType, i, menuScena);
    }
    state->taskId_TextScrU = MenuScena_textScrU_CreateTask(&state->base.taskPool, state->base.dataType, menuScena);
    state->taskId_SceStarU = MenuScena_sceStarU_CreateTask(&state->base.taskPool, state->base.dataType, menuScena);
}

void MenuScena_RefreshChapterBg(MenuScenaObject* menuScena) {
    s32 screenIndex;
    u16 starCount = menuScena->chapters[menuScena->cursor].starCount;

    if (starCount == 1) {
        screenIndex = 2;
    } else if (starCount == 2) {
        screenIndex = 4;
    } else if (starCount == 3) {
        screenIndex = 5;
    } else {
        screenIndex = 6;
    }
    MenuScena_ReloadBgScreen(&menuScena->resources[3], menuScena->resources[3].data, DISPLAY_SUB, 3, screenIndex);
}

#ifdef REGION_USA
void MenuScena_UpdateButtonInput(MenuScenaState* state) {
    MenuScenaObject* menuScena = &state->menuScena;

    if (!(InputStatus.buttonState.currButtons & INPUT_ABXY) && !(InputStatus.buttonState.currButtons & INPUT_DPAD)) {
        state->repeatTimer = 0;
    }
    if (state->repeatTimer != 0) {
        state->repeatTimer--;
        return;
    }
    if ((InputStatus.buttonState.pressedButtons & INPUT_ABXY) || (InputStatus.buttonState.pressedButtons & INPUT_DPAD)) {
        state->repeatTimer = 20;
    } else if ((InputStatus.buttonState.currButtons & INPUT_ABXY) || (InputStatus.buttonState.currButtons & INPUT_DPAD)) {
        state->repeatTimer = 1;
    }

    if ((InputStatus.buttonState.currButtons & INPUT_BUTTON_UP) || (InputStatus.buttonState.currButtons & INPUT_BUTTON_X)) {
        SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_CURSOR);
        switch (menuScena->cursor) {
            case 0:
                menuScena->cursor = 6;
                break;
            case 7:
                menuScena->cursor = 21;
                break;
            case 14:
                menuScena->cursor = 20;
                break;
            case 21:
                menuScena->cursor = 13;
                break;
            default:
                menuScena->cursor--;
                break;
        }
        menuScena->helpMode = MENUSCENA_HELP_NONE;
        menuScena->dirtyFlags |= MENUSCENA_FLAG_REDRAW;
        MenuScena_RefreshChapterBg(menuScena);
    } else if ((InputStatus.buttonState.currButtons & INPUT_BUTTON_DOWN) ||
               (InputStatus.buttonState.currButtons & INPUT_BUTTON_B))
    {
        SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_CURSOR);
        switch (menuScena->cursor) {
            case 6:
                menuScena->cursor = 0;
                break;
            case 13:
                menuScena->cursor = 21;
                break;
            case 20:
                menuScena->cursor = 14;
                break;
            case 21:
                menuScena->cursor = 7;
                break;
            default:
                menuScena->cursor++;
                break;
        }
        menuScena->helpMode = MENUSCENA_HELP_NONE;
        menuScena->dirtyFlags |= MENUSCENA_FLAG_REDRAW;
        MenuScena_RefreshChapterBg(menuScena);
    } else if ((InputStatus.buttonState.currButtons & INPUT_BUTTON_LEFT) ||
               (InputStatus.buttonState.currButtons & INPUT_BUTTON_Y))
    {
        SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_CURSOR);
        if (menuScena->cursor <= 6) {
            menuScena->cursor += 14;
        } else if (menuScena->cursor == 21) {
            menuScena->cursor = 0;
        } else {
            menuScena->cursor -= 7;
        }
        menuScena->helpMode = MENUSCENA_HELP_NONE;
        menuScena->dirtyFlags |= MENUSCENA_FLAG_REDRAW;
        MenuScena_RefreshChapterBg(menuScena);
    } else if ((InputStatus.buttonState.currButtons & INPUT_BUTTON_RIGHT) ||
               (InputStatus.buttonState.currButtons & INPUT_BUTTON_A))
    {
        SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_CURSOR);
        if ((menuScena->cursor >= 14) && (menuScena->cursor <= 20)) {
            menuScena->cursor -= 14;
        } else if (menuScena->cursor == 21) {
            menuScena->cursor = 14;
        } else {
            menuScena->cursor += 7;
        }
        menuScena->helpMode = MENUSCENA_HELP_NONE;
        menuScena->dirtyFlags |= MENUSCENA_FLAG_REDRAW;
        MenuScena_RefreshChapterBg(menuScena);
    }
}
#endif

void MenuScena_StageFadeIn(MenuScenaState* state) {
    EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x1000);
    if (EasyFade_IsFading() == FALSE) {
        if (Inventory_IsHelpSeen(5) == 0) {
            state->helpDelay = 30;
            DebugOvlDisp_ReplaceTop((OverlayCB)MenuScena_StageOpenHelp, state, PROCESS_STAGE_INIT);
        } else {
            DebugOvlDisp_ReplaceTop((OverlayCB)MenuScena_StageMain, state, PROCESS_STAGE_INIT);
        }
    }
}

void MenuScena_StageOpenHelp(MenuScenaState* state) {
    MenuScenaObject* menuScena = &state->menuScena;

    if (state->helpDelay > 0) {
        state->helpDelay--;
        return;
    }

    SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_EXECUTE);
    g_DisplaySettings.controls[DISPLAY_SUB].layers |= LAYER_BG1 | LAYER_BG2;
    g_DisplaySettings.controls[DISPLAY_MAIN].layers |= LAYER_BG1;
    state->taskId_HelpCur    = MenuScena_helpCur_CreateTask(&state->base.taskPool, state->base.dataType, menuScena);
    state->taskId_HelpCurU   = MenuScena_helpCurU_CreateTask(&state->base.taskPool, state->base.dataType, menuScena);
    menuScena->helpPage      = 0;
    menuScena->helpPageCount = 4;
    menuScena->helpMode      = MENUSCENA_HELP_MENU;
    menuScena->dirtyFlags |= MENUSCENA_FLAG_REDRAW;
    DebugOvlDisp_ReplaceTop((OverlayCB)MenuScena_StageHelp, state, PROCESS_STAGE_INIT);
}

void MenuScena_StageMain(MenuScenaState* state) {
    MenuScenaObject* menuScena = &state->menuScena;
    TouchCoord       touch;

    if (TouchInput_WasTouchPressed()) {
        TouchInput_GetCoord(&touch);

        s16 report = MenuScena_GetReportAtPoint(touch.x, touch.y);
        if (report != -1) {
            if (menuScena->cursor == report) {
                if (menuScena->chapters[report].complete == 1) {
                    SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_EXECUTE);
                    g_DisplaySettings.controls[DISPLAY_SUB].layers |= LAYER_BG1 | LAYER_BG2;
                    g_DisplaySettings.controls[DISPLAY_MAIN].layers |= LAYER_BG1;
                    state->taskId_HelpCur =
                        MenuScena_helpCur_CreateTask(&state->base.taskPool, state->base.dataType, menuScena);
                    state->taskId_HelpCurU =
                        MenuScena_helpCurU_CreateTask(&state->base.taskPool, state->base.dataType, menuScena);
                    menuScena->helpPage      = 0;
                    menuScena->helpPageCount = MenuScena_ReportPageCounts[menuScena->cursor];
                    menuScena->helpMode      = MENUSCENA_HELP_REPORT;
                    menuScena->dirtyFlags |= MENUSCENA_FLAG_REDRAW;
                    DebugOvlDisp_ReplaceTop((OverlayCB)MenuScena_StageReport, state, PROCESS_STAGE_INIT);
                }
            } else {
                SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_CURSOR);
                menuScena->cursor   = report;
                menuScena->helpMode = MENUSCENA_HELP_NONE;
                menuScena->dirtyFlags |= MENUSCENA_FLAG_REDRAW;
                MenuScena_RefreshChapterBg(menuScena);
            }
            return;
        }

        s16 chapter = MenuScena_GetChapterAtPoint(touch.x, touch.y);
        if (chapter != -1) {
            if (menuScena->cursor == chapter) {
                SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_EXECUTE);
                SndMgr_StartPlayingSE(SEIDX_MENU_MEXIT);
                gSaveData.unk_1AB4 |= 1;
                gSaveData.chapter       = chapter;
                menuScena->startChapter = TRUE;
                DebugOvlDisp_Pop();
            } else {
                SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_CURSOR);
                menuScena->cursor   = chapter;
                menuScena->helpMode = MENUSCENA_HELP_NONE;
                menuScena->dirtyFlags |= MENUSCENA_FLAG_REDRAW;
                MenuScena_RefreshChapterBg(menuScena);
            }
            return;
        }

        s16 button = MenuScena_GetButtonAtPoint(touch.x, touch.y);
        if (button != -1) {
            menuScena->iconPressed[button] = 1;
            menuScena->pressTimer          = 12;
            if (button == 0) {
                SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_EXECUTE);
                g_DisplaySettings.controls[DISPLAY_SUB].layers |= LAYER_BG1 | LAYER_BG2;
                g_DisplaySettings.controls[DISPLAY_MAIN].layers |= LAYER_BG1;
                state->taskId_HelpCur  = MenuScena_helpCur_CreateTask(&state->base.taskPool, state->base.dataType, menuScena);
                state->taskId_HelpCurU = MenuScena_helpCurU_CreateTask(&state->base.taskPool, state->base.dataType, menuScena);
                menuScena->helpPage    = 0;
                menuScena->helpPageCount = 4;
                menuScena->helpMode      = MENUSCENA_HELP_MENU;
                menuScena->dirtyFlags |= MENUSCENA_FLAG_REDRAW;
                DebugOvlDisp_ReplaceTop((OverlayCB)MenuScena_StageHelp, state, PROCESS_STAGE_INIT);
            } else {
                SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_RETURN);
                SndMgr_StartPlayingSE(SEIDX_MENU_MEXIT);
                menuScena->dirtyFlags |= MENUSCENA_FLAG_EXITING;
                menuScena->startChapter = FALSE;
                DebugOvlDisp_Pop();
            }
        }
    }
#ifdef REGION_USA
    else if (TouchInput_IsTouchActive() == FALSE)
    {
        MenuScena_UpdateButtonInput(state);
    }
#endif
}

void MenuScena_StageHelp(MenuScenaState* state) {
    MenuScenaObject* menuScena = &state->menuScena;

    if (TouchInput_WasTouchPressed()) {
        TouchCoord touch;
        TouchInput_GetCoord(&touch);
        s16 button = MenuScena_GetHelpButtonAtPoint(touch.x, touch.y);
        if (button != -1) {
            if (menuScena->pressTimer != 0) {
                return;
            }
            menuScena->helpPressed[button] = 1;
            menuScena->pressTimer          = 12;
            if (button == 0) {
                if (menuScena->helpPage != 0) {
                    SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_CURSOR);
                    menuScena->helpPage--;
                    menuScena->dirtyFlags |= MENUSCENA_FLAG_REDRAW;
                }
            } else if (button == 1) {
                if (menuScena->helpPage < 3) {
                    SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_CURSOR);
                    menuScena->helpPage++;
                    menuScena->dirtyFlags |= MENUSCENA_FLAG_REDRAW;
                }
            } else if (Inventory_IsHelpSeen(5) == 1) {
                SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_RETURN);
                DebugOvlDisp_ReplaceTop((OverlayCB)MenuScena_StageCloseHelp, state, PROCESS_STAGE_INIT);
            }
        }
    }
#ifdef REGION_USA
    if (Inventory_IsHelpSeen(5) == 0) {
#else
    if (Inventory_IsHelpSeen(5) == 0 && menuScena->helpPage == 3) {
#endif
        Inventory_SetHelpSeen(5);
    }
}

void MenuScena_StageCloseHelp(MenuScenaState* state) {
    MenuScenaObject* menuScena = &state->menuScena;

    if (menuScena->helpPressed[2] == 0) {
        g_DisplaySettings.controls[DISPLAY_SUB].layers &= ~LAYER_BG1;
        g_DisplaySettings.controls[DISPLAY_SUB].layers &= ~LAYER_BG2;
        g_DisplaySettings.controls[DISPLAY_MAIN].layers &= ~LAYER_BG1;
        EasyTask_DeleteTask(&state->base.taskPool, state->taskId_HelpCur);
        EasyTask_DeleteTask(&state->base.taskPool, state->taskId_HelpCurU);
        menuScena->helpPage = 0;
        menuScena->helpMode = MENUSCENA_HELP_NONE;
        menuScena->dirtyFlags |= MENUSCENA_FLAG_REDRAW;
        DebugOvlDisp_ReplaceTop((OverlayCB)MenuScena_StageMain, state, PROCESS_STAGE_INIT);
    }
}

void MenuScena_StageReport(MenuScenaState* state) {
    MenuScenaObject* menuScena = &state->menuScena;

    if (TouchInput_WasTouchPressed()) {
        TouchCoord touch;
        TouchInput_GetCoord(&touch);
        s16 button = MenuScena_GetHelpButtonAtPoint(touch.x, touch.y);
        if (button != -1) {
            if (menuScena->pressTimer != 0) {
                return;
            }
            menuScena->helpPressed[button] = 1;
            menuScena->pressTimer          = 12;
            if (button == 0) {
                if (menuScena->helpPage != 0) {
                    SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_CURSOR);
                    menuScena->helpPage--;
                    menuScena->dirtyFlags |= MENUSCENA_FLAG_REDRAW;
                }
            } else if (button == 1) {
                if (menuScena->helpPage < MenuScena_ReportPageCounts[menuScena->cursor] - 1) {
                    SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_CURSOR);
                    menuScena->helpPage++;
                    menuScena->dirtyFlags |= MENUSCENA_FLAG_REDRAW;
                }
            } else {
                SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_RETURN);
                DebugOvlDisp_ReplaceTop((OverlayCB)MenuScena_StageCloseHelp, state, PROCESS_STAGE_INIT);
            }
        }
    }
}

void MenuScena_StageFadeOut(MenuScenaState* state) {
    EasyFade_FadeBothDisplays(FADER_LINEAR, 16, 0x1000);
    if (EasyFade_IsFading() == FALSE) {
        DebugOvlDisp_Pop();
    }
}

void MenuScena_Init(MenuScenaState* state) {
    if (state == NULL) {
        const char* sequence = data_ov043_020cbec4;
        state                = Mem_AllocHeapTail(&gDebugHeap, sizeof(MenuScenaState));
        Mem_SetSequence(&gDebugHeap, state, sequence);
        MainOvlDisp_SetCbArg(state);
    }
    state->base.spareDataType = DatMgr_AllocateSlot();
    state->base.dataType      = DatMgr_AllocateSlot();
    MenuScena_RegisterVBlank();
    state->base.prevResMgr = ResourceMgr_ReinitManagers(&state->base.resMgr);
    TouchInput_Init();
    Mem_InitializeHeap(&state->base.heap, state->base.heapBuffer, sizeof(state->base.heapBuffer));
    FS_LoadOverlay(0, (u32)&OVERLAY_31_ID);
    EasyTask_InitializePool(&state->base.taskPool, &state->base.heap, 0x100, NULL, NULL);
    g_PaletteBuffers[DISPLAY_MAIN].bg[0] = 0;
    g_PaletteBuffers[DISPLAY_SUB].bg[0]  = 0;
    MenuScena_InitState(state);
    MenuScena_LoadBackgrounds(&state->menuScena);
    MenuScena_CreateTasks(state);
    DebugOvlDisp_Init();
    DebugOvlDisp_Push((OverlayCB)MenuScena_StageFadeOut, state, PROCESS_STAGE_INIT);
    DebugOvlDisp_Push((OverlayCB)MenuScena_StageFadeIn, state, PROCESS_STAGE_INIT);
    MainOvlDisp_NextProcessStage();
}

void MenuScena_Update(MenuScenaState* state) {
    MenuScenaObject* menuScena = &state->menuScena;

    TouchInput_Update();
    OamMgr_Reset3DState();
    OamMgr_Reset(&g_OamMgr[DISPLAY_MAIN], 0, 0);
    OamMgr_Reset(&g_OamMgr[DISPLAY_SUB], 0, 0);
    OamMgr_SetAffineCount(&g_OamMgr[DISPLAY_EXTENDED], 0);
    OamMgr_ResetCommandQueues(&g_OamMgr[DISPLAY_MAIN]);
    OamMgr_ResetCommandQueues(&g_OamMgr[DISPLAY_SUB]);
    MenuScena_UpdateBackgrounds(menuScena);
    DebugOvlDisp_Run();
    EasyTask_UpdatePool(&state->base.taskPool);
    if (DebugOvlDisp_IsStackAtBase() == TRUE) {
        state->done = 1;
    }
    OamMgr_Swap3DBuffers();
    OamMgr_FlushCommands(&g_OamMgr[DISPLAY_MAIN]);
    OamMgr_FlushCommands(&g_OamMgr[DISPLAY_SUB]);
    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_MAIN], NULL);
    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_SUB], NULL);
    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_EXTENDED], NULL);

    if (state->done != 0) {
        if (menuScena->startChapter == TRUE) {
            OverlayTag fieldTag;
            MainOvlDisp_ReplaceTop(&fieldTag, (s32)&OVERLAY_30_ID, func_ov030_020b0fe8, NULL, PROCESS_STAGE_INIT);
        } else {
            OverlayTag menuTag;
            MainOvlDisp_ReplaceTop(&menuTag, (s32)&MENUSCENA_OVL_MENU, ProcessOverlay_MenuTop, NULL, PROCESS_STAGE_INIT);
        }
    }
}

void MenuScena_Destroy(MenuScenaState* state) {
    MenuScenaObject* menuScena = &state->menuScena;

    if (menuScena->startChapter == TRUE) {
        CriSndMgr_Stop(0);
    }
    MenuScena_ReleaseBackgrounds(menuScena);
    EasyTask_DestroyPool(&state->base.taskPool);
    ResourceMgr_ReinitManagers(NULL);
    DatMgr_ClearSlot(state->base.spareDataType);
    DatMgr_ClearSlot(state->base.dataType);
    MenuScena_DeregisterVBlank();
    FS_UnloadOverlay(0, (u32)&OVERLAY_31_ID);
    Mem_Free(&gDebugHeap, state);
}

void ProcessOverlay_MenuScena(MenuScenaState* state) {
    s32 stage = MainOvlDisp_GetProcessStage();
    if (stage == PROCESS_STAGE_EXIT) {
        MenuScena_Destroy(state);
    } else {
        OvlProc_MenuScena.funcs[stage](state);
    }
}

void MenuScena_InitDisplay(void) {
    Interrupts_Init();
    HBlank_Init();
    GX_Init();
    func_0202b878();
    DMA_Init(0x100);
    Display_Init();
    GX_DisableBankForLCDC();
    GX_SetBankForLCDC(GX_VRAM_ALL);
    GX_SetBankForTex(GX_VRAM_A);
    GX_SetBankForTexPltt(GX_VRAM_G);
    GX_SetBankForBG(GX_VRAM_B);
    GX_SetBankForOBJ(GX_VRAM_E);
    GX_SetBankForBGExtPltt(GX_VRAM_NONE);
    GX_SetBankForOBJExtPltt(GX_VRAM_NONE);
    GX_SetBankForSubBG(GX_VRAM_C);
    GX_SetBankForSubOBJ(GX_VRAM_D);
    GX_SetBankForSubBGExtPltt(GX_VRAM_NONE);
    GX_SetBankForSubOBJExtPltt(GX_VRAM_NONE);
    MI_CpuFill(0, (void*)0x06800000, 0xA4000);
    MI_CpuFill(0, (void*)0x06000000, 0x80000);
    MI_CpuFill(0, (void*)0x06200000, 0x20000);
    MI_CpuFill(0, (void*)0x06400000, 0x40000);
    MI_CpuFill(0, (void*)0x06600000, 0x20000);
    REG_POWER_CNT &= ~0x8000;
    Display_CommitSynced();
    g_DisplaySettings.controls[DISPLAY_MAIN].dispMode  = GX_DISPMODE_GRAPHICS;
    g_DisplaySettings.controls[DISPLAY_MAIN].bgMode    = GX_BGMODE_0;
    g_DisplaySettings.controls[DISPLAY_MAIN].dimension = GX2D3D_MODE_3D;
    g_DisplaySettings.controls[DISPLAY_MAIN].dimension &= 0xFF;
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX2D3D_MODE_3D);

    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 0, 1, 0, 0x4);
    Display_InitMainBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 1, 1, 1, 0x104);
    Display_InitMainBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 2, 3, 1, 0x20C);

    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[0].priority = 1;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[1].priority = 0;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[2].priority = 2;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[3].priority = 3;

    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[0].mosaic = 0;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[1].mosaic = 0;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[2].mosaic = 0;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[3].mosaic = 0;

    g_DisplaySettings.controls[DISPLAY_MAIN].objTileMode = GX_OBJTILEMODE_1D_128K;
    g_DisplaySettings.controls[DISPLAY_MAIN].objBmpMode  = GX_OBJBMPMODE_1D_128K;
    g_DisplaySettings.controls[DISPLAY_SUB].objTileMode  = GX_OBJTILEMODE_1D_128K;
    g_DisplaySettings.controls[DISPLAY_SUB].objBmpMode   = GX_OBJBMPMODE_1D_128K;
    g_DisplaySettings.controls[DISPLAY_SUB].objBmpMode   = GX_OBJBMPMODE_1D_128K;
    data_0206aa78                                        = 0x300010;
    data_0206aa7c                                        = 0x400040;
    g_DisplaySettings.controls[DISPLAY_MAIN].layers &= 0xFF;
    Display_SetMainLayers(LAYER_BG0 | LAYER_BG2 | LAYER_BG3 | LAYER_OBJ);
    g_DisplaySettings.controls[DISPLAY_MAIN].brightness = 16;

    g_DisplaySettings.controls[DISPLAY_SUB].bgMode = GX_BGMODE_0;
    GXs_SetGraphicsMode(GX_BGMODE_0);

    Display_InitSubBG0(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 0, 1, 0, 0x4);
    Display_InitSubBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 1, 3, 0, 0x10C);
    Display_InitSubBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 2, 3, 1, 0x20C);
    Display_InitSubBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 3, 3, 1, 0x30C);

    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[0].priority = 0;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[1].priority = 1;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[2].priority = 2;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[3].priority = 3;

    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[0].mosaic = 0;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[1].mosaic = 0;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[2].mosaic = 0;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[3].mosaic = 0;

    g_DisplaySettings.controls[DISPLAY_SUB].objTileMode = GX_OBJTILEMODE_1D_128K;
    g_DisplaySettings.controls[DISPLAY_SUB].objBmpMode  = GX_OBJBMPMODE_1D_128K;
    Display_SetSubLayers(LAYER_BG0 | LAYER_BG3 | LAYER_OBJ);
    g_DisplaySettings.controls[DISPLAY_SUB].brightness = 16;
    OamMgr_Init3DSpritePipeline();
    OamMgr_Swap3DBuffers();

    g_DisplaySettings.engineState[DISPLAY_MAIN].blendMode   = 1;
    g_DisplaySettings.engineState[DISPLAY_MAIN].blendLayer0 = 2;
    g_DisplaySettings.engineState[DISPLAY_MAIN].blendLayer1 = 0x3D;
    g_DisplaySettings.engineState[DISPLAY_MAIN].blendCoeff0 = 6;
    g_DisplaySettings.engineState[DISPLAY_MAIN].blendCoeff1 = 10;
    g_DisplaySettings.engineState[DISPLAY_SUB].blendMode    = 1;
    g_DisplaySettings.engineState[DISPLAY_SUB].blendLayer0  = 4;
    g_DisplaySettings.engineState[DISPLAY_SUB].blendLayer1  = 0x38;
    g_DisplaySettings.engineState[DISPLAY_SUB].blendCoeff0  = 6;
    g_DisplaySettings.engineState[DISPLAY_SUB].blendCoeff1  = 10;
    OamMgr_InitExtended();
    OamMgr_ResetCommandQueues(&g_OamMgr[DISPLAY_MAIN]);
    OamMgr_ResetCommandQueues(&g_OamMgr[DISPLAY_SUB]);
}

void MenuScena_VBlank(void) {
    if (SystemStatusFlags.vblank) {
        Display_Commit();
        DMA_Flush();
        OamMgr_Commit();
        DC_PurgeRange(g_PaletteBuffers[DISPLAY_MAIN].bg, 0x400);
        GX_LoadBgPltt(g_PaletteBuffers[DISPLAY_MAIN].bg, 0, 0x200);
        GX_LoadObjPltt(g_PaletteBuffers[DISPLAY_MAIN].obj, 0, 0x200);
        DC_PurgeRange(g_PaletteBuffers[DISPLAY_SUB].bg, 0x400);
        GXs_LoadBgPltt(g_PaletteBuffers[DISPLAY_SUB].bg, 0, 0x200);
        GXs_LoadObjPltt(g_PaletteBuffers[DISPLAY_SUB].obj, 0, 0x200);
        func_02001b44(2, 0, &g_PaletteBuffers[DISPLAY_EXTENDED], 0x400);
    }
}

void MenuScena_RegisterVBlank(void) {
    MenuScena_InitDisplay();
    Interrupts_RegisterVBlankCallback(MenuScena_VBlank, 1);
}

void MenuScena_DeregisterVBlank(void) {
    Interrupts_RegisterVBlankCallback(NULL, 1);
}
