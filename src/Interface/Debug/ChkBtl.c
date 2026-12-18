#ifdef REGION_JP
    #define CHKBTL_OVL_MENU OVERLAY_42_ID

    #define func_02010b84 func_02010b20
    #define func_02024558 func_020244cc
#else
    #define CHKBTL_OVL_MENU OVERLAY_43_ID
#endif

#include "Interface/Debug/ChkBtl.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/Color.h"
#include "Engine/ColorTables.h"
#include "Engine/Core/DMA.h"
#include "Engine/Core/HBlank.h"
#include "Engine/Core/Interrupts.h"
#include "Engine/Core/Memory.h"
#include "Engine/Core/OamMgr.h"
#include "Engine/Core/System.h"
#include "Engine/IO/Input.h"
#include "Engine/IO/TouchInput.h"
#include "Engine/Overlay/OverlayManager.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Interface/Debug/ChkBtlEnm.h"
#include "Save/Inventory.h"
#include "Save/Savefile.h"
#include <nitro/gx.h>
#include <nitro/hw.h>
#include <nitro/mi/cpumem.h>
#include <printf.h>

void ProcessOverlay_MenuBadge(void* state);

const BinIdentifier ChkBtl_SelectorBin = {27, "Apl_Fur/Grp_Selector.bin"};

ChkBtlSetting ChkBtl_Settings[BTL_DEBUG_SETTING_COUNT] = {
    {"MODE            ", FALSE},
    {"DISP AREA       ", FALSE},
    {"DISP PRM        ", FALSE},
    {"RG CHARCTER     ", FALSE},
    {"BADGE SET       ", FALSE},
    {"ENEMY PARTY     ", FALSE},
    {"FIELD BG NUM    ", FALSE},
    {"INVINCIBLE      ",  TRUE},
    {"BADGE FREE      ",  TRUE},
    {"AUTOTOUCH       ",  TRUE},
    {"LEVEL MAX       ", FALSE},
    {"LEVEL NOW       ", FALSE},
    {"SYNC            ", FALSE},
    {"RG AUTO ATTACK  ", FALSE},
    {"DIFFICULTY      ", FALSE},
    {"CHAIN BATTLE    ", FALSE},
    {"UG: SIZE X      ", FALSE},
    {"UG: SIZE Y      ", FALSE},
    {"UG: UNDER Y     ", FALSE},
    {"UG: SCROLL Y    ", FALSE},
    {"UG: CAMERA Y    ", FALSE},
    {"RG: UNDER Y     ", FALSE},
    {"RG: SCROLL Y    ", FALSE},
    {"RG: CAMERA Y    ", FALSE},
    {"RG: SIZE Y      ", FALSE},
};

const OverlayProcess OvlProc_ChkBtl = {
    .init = ChkBtl_Init,
    .main = ChkBtl_Update,
    .exit = ChkBtl_Exit,
};

const char* ChkBtl_SequenceName = "Seq_ChkBtl()";

void ChkBtl_InitDisplay(void) {
    Interrupts_Init();
    HBlank_Init();
    GX_Init();
    DMA_Init(256);
    Display_Init();
    GX_DisableBankForLCDC();
    GX_SetBankForLCDC(GX_VRAM_ALL);
    GX_SetBankForBG(GX_VRAM_A);
    GX_SetBankForOBJ(GX_VRAM_B);
    GX_SetBankForSubBG(GX_VRAM_C);
    GX_SetBankForSubOBJ(GX_VRAM_D);
    OamMgr_InitEngine(0, DISPLAY_MAIN);
    OamMgr_InitEngine(0, DISPLAY_SUB);
    MI_CpuFill(0, HW_LCDC_VRAM, HW_LCDC_VRAM_SIZE);
    OamMgr_Reset(&g_OamMgr[DISPLAY_MAIN], 0, 0);
    DC_PurgeRange(g_OamMgr[DISPLAY_MAIN].oam, HW_OAM_SIZE);
    GX_LoadOam(g_OamMgr[DISPLAY_MAIN].oam, 0, HW_OAM_SIZE);
    OamMgr_Reset(&g_OamMgr[DISPLAY_SUB], 0, 0);
    DC_PurgeRange(g_OamMgr[DISPLAY_SUB].oam, HW_OAM_SIZE);
    GXs_LoadOam(g_OamMgr[DISPLAY_SUB].oam, 0, HW_OAM_SIZE);
    Color_CopyRange(g_PaletteBuffers[DISPLAY_MAIN].bg, data_0205a124.data, 0, 512, TRUE);
    Color_CopyRange(g_PaletteBuffers[DISPLAY_SUB].bg, data_0205a124.data, 0, 512, TRUE);
}

void ChkBtl_VBlank(void) {
    if (SystemStatusFlags.vblank) {
        Display_Commit();
        DMA_Flush();
        DC_PurgeRange(g_OamMgr[DISPLAY_MAIN].oam, HW_OAM_SIZE);
        GX_LoadOam(g_OamMgr[DISPLAY_MAIN].oam, 0, HW_OAM_SIZE);
        DC_PurgeRange(g_OamMgr[DISPLAY_SUB].oam, HW_OAM_SIZE);
        GXs_LoadOam(g_OamMgr[DISPLAY_SUB].oam, 0, HW_OAM_SIZE);
        DC_PurgeRange(g_PaletteBuffers[DISPLAY_MAIN].bg, HW_PLTT_SIZE);
        GX_LoadBgPltt(g_PaletteBuffers[DISPLAY_MAIN].bg, 0, 512);
        GX_LoadObjPltt(g_PaletteBuffers[DISPLAY_MAIN].obj, 0, 512);
        DC_PurgeRange(g_PaletteBuffers[DISPLAY_SUB].bg, HW_PLTT_SIZE);
        GXs_LoadBgPltt(g_PaletteBuffers[DISPLAY_SUB].bg, 0, 512);
        GXs_LoadObjPltt(g_PaletteBuffers[DISPLAY_SUB].obj, 0, 512);
    }
}

void ChkBtl_RegisterVBlank(void) {
    ChkBtl_InitDisplay();
    Interrupts_RegisterVBlankCallback(ChkBtl_VBlank, TRUE);
}

void ChkBtl_UnregisterVBlank(void) {
    ChkBtl_InitDisplay();
    Interrupts_RegisterVBlankCallback(NULL, TRUE);
}

void ChkBtl_DrawSettings(ChkBtlState* state) {
    char text[64];

    func_02010b84(&state->text.text, 16, 8, 240, 186);
    for (s32 row = 0; row <= CHKBTL_VISIBLE_ROWS - 1; row++) {
        s32 setting = row + state->topRow;
        if (setting >= BTL_DEBUG_SETTING_COUNT) {
            break;
        }
        sprintf(text, "%s", ChkBtl_Settings[setting].label);
        Text_RenderToScreen(&state->text.text, 16, (row + 1) * 8, text);
        if (ChkBtl_Settings[setting].isBoolean) {
            if (gBattleDebugSettings.values[setting]) {
                sprintf(text, "ON ");
            } else {
                sprintf(text, "OFF");
            }
        } else {
            sprintf(text, "%d", gBattleDebugSettings.values[setting]);
        }
        Text_RenderToScreen(&state->text.text, 144, (row + 1) * 8, text);
    }
}

void ChkBtl_InitText(ChkBtlState* state) {
    UnkStruct_usedby_02025b68 params;

    params.unk_00 = 1;
    params.unk_04 = 0;
    params.unk_08 = state->dataSlot;
    params.unk_0C = (s32)&data_0205c9b0;
    params.unk_10 = 0;
    params.unk_14 = 0;
    params.unk_18 = 0;
    params.unk_1A = 0;
    params.unk_1C = 32;
    params.unk_1E = 24;
    BgText_Init(&state->text, &params);
    ChkBtl_DrawSettings(state);
    Text_RenderToScreen(&state->text.text, 0, (state->selectedRow - state->topRow + 1) * 8, ">");
}

void ChkBtl_FreeText(ChkBtlState* state) {
    BgText_Free(&state->text);
}

void ChkBtl_MoveCursor(ChkBtlState* state) {
    s32 oldCursorRow = state->selectedRow - state->topRow;
    if (InputStatus.buttonState.holdButtons & INPUT_BUTTON_R) {
        state->topRow += CHKBTL_VISIBLE_ROWS - 1;
        state->selectedRow += CHKBTL_VISIBLE_ROWS - 1;
        if (state->topRow >= BTL_DEBUG_SETTING_COUNT - CHKBTL_VISIBLE_ROWS + 1) {
            state->topRow      = BTL_DEBUG_SETTING_COUNT - CHKBTL_VISIBLE_ROWS;
            state->selectedRow = BTL_DEBUG_SETTING_COUNT - 1;
        }
        ChkBtl_DrawSettings(state);
    }
    if (InputStatus.buttonState.holdButtons & INPUT_BUTTON_L) {
        state->topRow -= CHKBTL_VISIBLE_ROWS - 1;
        state->selectedRow -= CHKBTL_VISIBLE_ROWS - 1;
        if (state->topRow < 0) {
            state->topRow      = 0;
            state->selectedRow = 0;
        }
        ChkBtl_DrawSettings(state);
    }
    if (InputStatus.buttonState.holdButtons & INPUT_BUTTON_UP) {
        if (--state->selectedRow < 0) {
            state->selectedRow = 0;
        }
    }
    if (InputStatus.buttonState.holdButtons & INPUT_BUTTON_DOWN) {
        if (++state->selectedRow >= BTL_DEBUG_SETTING_COUNT) {
            state->selectedRow = BTL_DEBUG_SETTING_COUNT - 1;
        }
    }
    if (state->selectedRow > state->topRow + CHKBTL_VISIBLE_ROWS - 1) {
        state->topRow++;
        ChkBtl_DrawSettings(state);
    }
    if (state->selectedRow < state->topRow) {
        state->topRow--;
        ChkBtl_DrawSettings(state);
    }
    if (oldCursorRow != state->selectedRow - state->topRow) {
        func_02010b84(&state->text.text, 0, (oldCursorRow + 1) * 8, 8, 8);
        Text_RenderToScreen(&state->text.text, 0, (state->selectedRow - state->topRow + 1) * 8, ">");
    }
}

void ChkBtl_AdjustSetting(ChkBtlState* state) {
    char text[64];
    s16  step;

    s32 row      = state->selectedRow;
    s32 oldValue = gBattleDebugSettings.values[row];
    if (InputStatus.buttonState.currButtons & INPUT_BUTTON_A) {
        step = 8;
    } else {
        step = 1;
    }
    if (InputStatus.buttonState.holdButtons & INPUT_BUTTON_LEFT) {
        gBattleDebugSettings.values[row] -= step;
    }
    if (InputStatus.buttonState.holdButtons & INPUT_BUTTON_RIGHT) {
        gBattleDebugSettings.values[state->selectedRow] += step;
    }
    BtlDebug_ValidateSettings();
    row = state->selectedRow;
    if (oldValue != gBattleDebugSettings.values[row]) {
        s32 y = (row - state->topRow + 1) * 8;
        func_02010b84(&state->text.text, 144, y, 48, 8);
        s32 setting = state->selectedRow;
        if (ChkBtl_Settings[setting].isBoolean) {
            if (gBattleDebugSettings.values[setting]) {
                sprintf(text, "ON ", setting);
            } else {
                sprintf(text, "OFF", setting);
            }
        } else {
            sprintf(text, "%d", gBattleDebugSettings.values[setting]);
        }
        Text_RenderToScreen(&state->text.text, 144, y, text);
    }
}

void ChkBtl_UpdateButtons(ChkBtlState* state) {
    TouchCoord touch;
    TouchCoord sampledTouch;
    s32        released;
    s32        previous;

    TouchInput_GetCoord(&sampledTouch);
    touch    = sampledTouch;
    previous = state->pressedButton;
    released = CHKBTL_BUTTON_NONE;
    if (TouchInput_IsTouchActive()) {
        state->pressedButton = CHKBTL_BUTTON_NONE;
        if (touch.x > 128) {
            for (s32 button = 0; button < CHKBTL_BUTTON_COUNT; button++) {
                if (touch.y < (button + 1) * 24) {
                    state->pressedButton = button;
                    break;
                }
            }
        }
    } else {
        if (state->pressedButton != CHKBTL_BUTTON_NONE) {
            released             = state->pressedButton;
            state->pressedButton = CHKBTL_BUTTON_NONE;
        }
    }
    s32 pressed = state->pressedButton;
    if (pressed != CHKBTL_BUTTON_NONE) {
        BtlSprite_SetAnim(&state->buttons[pressed], (s16)(pressed * 2 + 1), 0);
        if (previous != CHKBTL_BUTTON_NONE && previous != state->pressedButton) {
            BtlSprite_SetAnim(&state->buttons[previous], (s16)(previous * 2), 0);
        }
    } else if (previous != CHKBTL_BUTTON_NONE) {
        BtlSprite_SetAnim(&state->buttons[previous], (s16)(previous * 2), 0);
    }
    state->releasedButton = released;
}

static inline void ChkBtl_ConfigureDisplayAndInput(void) {
    g_DisplaySettings.controls[DISPLAY_MAIN].brightness = 0;
    g_DisplaySettings.controls[DISPLAY_SUB].brightness  = 0;
    g_DisplaySettings.unk_000                           = 0;
    REG_POWER_CNT &= ~0x8000;
    g_DisplaySettings.controls[DISPLAY_MAIN].dispMode  = GX_DISPMODE_GRAPHICS;
    g_DisplaySettings.controls[DISPLAY_MAIN].bgMode    = GX_BGMODE_0;
    g_DisplaySettings.controls[DISPLAY_MAIN].dimension = GX2D3D_MODE_2D;
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX2D3D_MODE_2D);
    Display_InitMainBG0(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 0, 1, 0, 0x4);
    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 1, 1, 0, 0x104);
    Display_InitMainBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 3, 1, 1, 0x304);
    Display_InitMainBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 3, 2, 1, 0x308);
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG0].priority = 1;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG1].priority = 1;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG2].priority = 1;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG3].priority = 1;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG0].mosaic   = 0;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG1].mosaic   = 0;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG2].mosaic   = 0;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG3].mosaic   = 0;
    Display_SetMainLayers(LAYER_BG1 | LAYER_BG2);
    g_DisplaySettings.controls[DISPLAY_MAIN].layers =
        (g_DisplaySettings.controls[DISPLAY_MAIN].layers & ~LAYER_OBJ) | LAYER_OBJ;
    g_DisplaySettings.controls[DISPLAY_SUB].bgMode = GX_BGMODE_0;
    GXs_SetGraphicsMode(GX_BGMODE_0);
    Display_InitSubBG0(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 0, 2, 0, 0x8);
    Display_InitSubBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 1, 4, 0, 0x110);
    Display_InitSubBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 2, 4, 1, 0x210);
    Display_InitSubBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 3, 4, 1, 0x310);
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[DISPLAY_BG0].priority = 0;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[DISPLAY_BG1].priority = 1;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[DISPLAY_BG2].priority = 1;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[DISPLAY_BG3].priority = 1;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[DISPLAY_BG0].mosaic   = 0;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[DISPLAY_BG1].mosaic   = 0;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[DISPLAY_BG2].mosaic   = 0;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[DISPLAY_BG3].mosaic   = 0;
    Display_SetSubLayers(LAYER_BG0);
    g_DisplaySettings.controls[DISPLAY_SUB].layers = (g_DisplaySettings.controls[DISPLAY_SUB].layers & ~LAYER_OBJ) | LAYER_OBJ;
    Input_Init(&InputStatus, 12, 2, 1);
    TouchInput_Init();
}

// Nonmatching: the sub-screen BG0 register address loads after the color-mode store.
void ChkBtl_Setup(ChkBtlState* state) {
    void* charData;

    state->selectedRow    = gBattleDebugSettings.selectedRow;
    state->topRow         = gBattleDebugSettings.topRow;
    state->pressedButton  = CHKBTL_BUTTON_NONE;
    state->releasedButton = 0;
    state->exitRequested  = FALSE;
    state->touchReleased  = FALSE;
    ChkBtl_RegisterVBlank();
    ChkBtl_ConfigureDisplayAndInput();
    ResourceMgr_ReinitManagers(&state->resources);
    state->dataSlot                      = DatMgr_AllocateSlot();
    state->selectorData                  = DatMgr_LoadRawData(2, NULL, 0, &ChkBtl_SelectorBin);
    g_PaletteBuffers[DISPLAY_MAIN].bg[0] = 0;
    charData                             = Data_GetPackEntryData(state->selectorData, 9);
    BgResMgr_AllocChar32(g_BgResourceManagers[DISPLAY_MAIN], charData,
                         g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG1].charBase, 0, 0x8000);
    BgResMgr_AllocScreen(g_BgResourceManagers[DISPLAY_MAIN], Data_GetPackEntryData(state->selectorData, 10),
                         g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG1].screenBase,
                         g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG1].screenSizeText);
    BgResMgr_AllocScreen(g_BgResourceManagers[DISPLAY_MAIN], Data_GetPackEntryData(state->selectorData, 11),
                         g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG2].screenBase,
                         g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG2].screenSizeText);
    PaletteMgr_AllocPalette(g_PaletteManagers[DISPLAY_MAIN], Data_GetPackEntryData(state->selectorData, 12), 0, 0, 16);
    g_PaletteBuffers[DISPLAY_SUB].bg[0] = 0;
    charData                            = Data_GetPackEntryData(state->selectorData, 1);
    BgResMgr_AllocChar32(g_BgResourceManagers[DISPLAY_SUB], charData,
                         g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[DISPLAY_BG1].charBase, 0, 0x8000);
    PaletteMgr_AllocPalette(g_PaletteManagers[DISPLAY_SUB], Data_GetPackEntryData(state->selectorData, 4), 0, 0, 15);
}

void ChkBtl_LoadSprites(ChkBtlState* state) {
    BtlSprite_LoadDirect(DISPLAY_SUB, &state->topSprite, &ChkBtl_SelectorBin, 5, 7, 6, 8, 0);
    BtlSprite_SetPosition(&state->topSprite, 128, 176);
    for (s32 i = 0; i < CHKBTL_BUTTON_COUNT; i++) {
        BtlSprite_LoadDirect(DISPLAY_MAIN, &state->buttons[i], &ChkBtl_SelectorBin, 13, 15, 14, 16, (s16)(i * 2));
        BtlSprite_SetPosition(&state->buttons[i], 128, (s16)(i * 24));
        BtlSprite_SetPriority(&state->buttons[i], 0);
    }
}

void ChkBtl_ReleaseSprites(ChkBtlState* state) {
    BtlSprite_Release(&state->topSprite);
    for (s32 i = 0; i < CHKBTL_BUTTON_COUNT; i++) {
        BtlSprite_Release(&state->buttons[i]);
    }
}

void ChkBtl_UpdateMenu(ChkBtlState* state) {
    ChkBtl_MoveCursor(state);
    ChkBtl_AdjustSetting(state);
    ChkBtl_UpdateButtons(state);
    BtlSprite_Update(&state->topSprite);
    BtlSprite_Render(&state->topSprite);
    for (s32 i = 0; i < CHKBTL_BUTTON_COUNT; i++) {
        BtlSprite_Update(&state->buttons[i]);
        BtlSprite_Render(&state->buttons[i]);
    }
    if (TouchInput_IsTouchActive() == FALSE) {
        state->touchReleased = TRUE;
    }
    if (state->touchReleased && state->releasedButton != CHKBTL_BUTTON_NONE) {
        gBattleDebugSettings.selectedRow = state->selectedRow;
        gBattleDebugSettings.topRow      = state->topRow;

        gSaveData.playerStats.activePartner = BtlDebug_GetSetting(BTL_DEBUG_SETTING_RG_CHARACTER);
        gSaveData.playerStats.partnerAI     = BtlDebug_GetSetting(BTL_DEBUG_SETTING_RG_AUTO_ATTACK);
        gSaveData.playerStats.difficulty    = BtlDebug_GetSetting(BTL_DEBUG_SETTING_DIFFICULTY);
        gSaveData.battleCount               = BtlDebug_GetSetting(BTL_DEBUG_SETTING_CHAIN_BATTLE);
        gSaveData.unk_3140                  = 0;
        gSaveData.unk_3142                  = 0;
        gSaveData.battleDifficulty          = gSaveData.playerStats.difficulty;
        gSaveData.playerStats.maxLevel      = BtlDebug_GetSetting(BTL_DEBUG_SETTING_LEVEL_MAX);
        gSaveData.playerStats.currentLevel  = BtlDebug_GetSetting(BTL_DEBUG_SETTING_LEVEL_NOW);
        if (gSaveData.playerStats.activePartner >= 3) {
            gSaveData.playerStats.activePartner = PARTNER_NONE;
        } else {
            gSaveData.friendStats[gSaveData.playerStats.activePartner].sync = BtlDebug_GetSetting(BTL_DEBUG_SETTING_SYNC);
        }
        for (s32 i = 0; i < ARRAY_LEN(gSaveData.battleEncounters); i++) {
            gSaveData.battleEncounters[i] = BtlDebug_GetSetting(BTL_DEBUG_SETTING_ENEMY_PARTY);
        }
        gSaveData.unk_3138 = BtlDebug_GetSetting(BTL_DEBUG_SETTING_FIELD_BG_NUM);

        switch (state->releasedButton) {
            case CHKBTL_BUTTON_BADGES: {
                OverlayTag tag;
                MainOvlDisp_ReplaceTop(&tag, &CHKBTL_OVL_MENU, ProcessOverlay_MenuBadge, NULL, PROCESS_STAGE_INIT);
            } break;

            case CHKBTL_BUTTON_ENEMY: {
                OverlayTag tag;
                MainOvlDisp_ReplaceTop(&tag, &OVERLAY_27_ID, ProcessOverlay_ChkBtlEnm, NULL, PROCESS_STAGE_INIT);
            } break;

            case 5:
            default: {
                OverlayTag tag;
                MainOvlDisp_ReplaceTop(&tag, &OVERLAY_3_ID, ProcessOverlay_Battle, NULL, PROCESS_STAGE_INIT);
            } break;
        }
    } else if (InputStatus.buttonState.pressedButtons & INPUT_BUTTON_SELECT) {
        gSaveData.unk_3130 = 0;
        DebugOvlDisp_Pop();
    }
}

void ChkBtl_Init(ChkBtlState* state) {
    if (state == NULL) {
        const char* sequence = ChkBtl_SequenceName;
        state                = Mem_AllocHeapTail(&gDebugHeap, sizeof(ChkBtlState));
        Mem_SetSequence(&gDebugHeap, state, sequence);
        MainOvlDisp_SetCbArg(state);
    }
    MI_CpuFill(0, state, Mem_GetBlockSize(&gDebugHeap, state));
    OvlMgr_LoadOverlay(3, (u32)&OVERLAY_3_ID);
    gSaveData.unk_3130 = 3;
    BtlDebug_InitSettings();
    func_02024558();
    if (Inventory_AreAllEquippedPinSlotsEmpty()) {
        Inventory_SetStarterPins();
    }
    ChkBtl_Setup(state);
    ChkBtl_InitText(state);
    ChkBtl_LoadSprites(state);
    DebugOvlDisp_Init();
    DebugOvlDisp_Push((OverlayCB)ChkBtl_UpdateMenu, state, PROCESS_STAGE_INIT);
    MainOvlDisp_NextProcessStage();
    MainOvlDisp_Run();
}

void ChkBtl_Update(ChkBtlState* state) {
    TouchInput_Update();
    OamMgr_Reset(&g_OamMgr[DISPLAY_MAIN], 0, 0);
    OamMgr_Reset(&g_OamMgr[DISPLAY_SUB], 0, 0);
    OamMgr_ResetCommandQueues(&g_OamMgr[DISPLAY_MAIN]);
    OamMgr_ResetCommandQueues(&g_OamMgr[DISPLAY_SUB]);
    DebugOvlDisp_Run();
    if (DebugOvlDisp_IsStackAtBase()) {
        state->exitRequested = TRUE;
    }

    if (state->exitRequested) {
        OverlayTag tag;
        MainOvlDisp_Pop(&tag);
    } else {
        OamMgr_FlushCommands(&g_OamMgr[DISPLAY_MAIN]);
        OamMgr_FlushCommands(&g_OamMgr[DISPLAY_SUB]);
        PaletteMgr_Flush(g_PaletteManagers[DISPLAY_MAIN], NULL);
        PaletteMgr_Flush(g_PaletteManagers[DISPLAY_SUB], NULL);
    }
}

void ChkBtl_Exit(ChkBtlState* state) {
    if (state != NULL) {
        ChkBtl_FreeText(state);
        ChkBtl_ReleaseSprites(state);
        ResourceMgr_ReleaseResource((Resource*)&state->resources);
        DatMgr_ClearSlot(state->dataSlot);
        ChkBtl_UnregisterVBlank();
        Mem_Free(&gDebugHeap, state);
        MainOvlDisp_SetCbArg(NULL);
        OvlMgr_UnloadOverlay(3);
    }
}

void ProcessOverlay_ChkBtl(void* state) {
    OverlayProcessStage stage = MainOvlDisp_GetProcessStage();

    if (stage == PROCESS_STAGE_EXIT) {
        ChkBtl_Exit(state);
    } else {
        OvlProc_ChkBtl.funcs[stage](state);
    }
}
