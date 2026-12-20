#ifdef REGION_JP
    #define func_02010b84 func_02010b20
#endif

#include "Interface/Debug/ChkBtlEnm.h"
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
#include "Save/Inventory.h"
#include "Save/Savefile.h"
#include <nitro/gx.h>
#include <nitro/hw.h>
#include <nitro/mi/cpumem.h>
#include <printf.h>

char ChkBtlEnm_SequenceName[] = "Seq_ChkBtlEnm()";
char ChkBtlEnm_CategoryEnm[]  = "ENM";
char ChkBtlEnm_CategoryBoss[] = "BOSS";
char ChkBtlEnm_Label0Id[]     = "0:ENEMY ID";
char ChkBtlEnm_Label2Num[]    = "2:ENEMY NUM";
char ChkBtlEnm_Label0Ver[]    = "0:ENEMY VER";
char ChkBtlEnm_Label2Id[]     = "2:ENEMY ID";
char ChkBtlEnm_Label2Ver[]    = "2:ENEMY VER";
char ChkBtlEnm_Label1Num[]    = "1:ENEMY NUM";
char ChkBtlEnm_Label1Id[]     = "1:ENEMY ID";
char ChkBtlEnm_Label0Num[]    = "0:ENEMY NUM";
char ChkBtlEnm_Label1Ver[]    = "1:ENEMY VER";

const OverlayProcess OvlProc_ChkBtlEnm = {
    .init = ChkBtlEnm_Init,
    .main = ChkBtlEnm_Update,
    .exit = ChkBtlEnm_Exit,
};

const u32 ChkBtlEnm_ExclusiveTypes[18] = {
    5, 6, 10, 11, 15, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29,
};

void ChkBtlEnm_InitDisplay(void) {
    Interrupts_Init();
    HBlank_Init();
    GX_Init();
    DMA_Init(0x100);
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

void ChkBtlEnm_VBlank(void) {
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

void ChkBtlEnm_RegisterVBlank(void) {
    ChkBtlEnm_InitDisplay();
    Interrupts_RegisterVBlankCallback(ChkBtlEnm_VBlank, TRUE);
}

void ChkBtlEnm_UnregisterVBlank(void) {
    ChkBtlEnm_InitDisplay();
    Interrupts_RegisterVBlankCallback(NULL, TRUE);
}

void ChkBtlEnm_FormatSlot(char* output, s32 slot) {
    if (slot % CHKBTLENM_FIELD_COUNT == CHKBTLENM_FIELD_ID) {
        sprintf(output, "%d %s", ChkBtlEnm_Catalog.types[gBattleEnemySave.slots[slot]].id,
                ChkBtlEnm_Catalog.types[gBattleEnemySave.slots[slot]].name);
    } else {
        sprintf(output, "%d", gBattleEnemySave.slots[slot]);
    }
}

void ChkBtlEnm_DrawSettings(ChkBtlEnmState* state) {
    char text[64];

    func_02010b84(&state->text.text, 16, 8, 240, 186);
    for (s32 row = 0; row <= CHKBTL_VISIBLE_ROWS - 1; row++) {
        s32 slot = row + state->topRow;
        if (slot >= CHKBTLENM_GROUP_COUNT * CHKBTLENM_FIELD_COUNT) {
            break;
        }
        sprintf(text, "%s", ChkBtlEnm_Settings[slot].label);
        s32 y = (row + 1) * 8;
        Text_RenderToScreen(&state->text.text, 16, y, text);
        ChkBtlEnm_FormatSlot(text, slot);
        Text_RenderToScreen(&state->text.text, 112, y, text);
    }
    Text_RenderToScreen(&state->text.text, 16, 88, "・次のノイズは同時に選択できません");
    for (s32 i = 0; i < 6; i++) {
        Text_RenderToScreen(&state->text.text, 16, (i + 12) * 8, ChkBtlEnm_Catalog.types[ChkBtlEnm_ExclusiveTypes[i]].name);
    }
}

void ChkBtlEnm_InitText(ChkBtlEnmState* state) {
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
    ChkBtlEnm_DrawSettings(state);
    Text_RenderToScreen(&state->text.text, 0, (state->selectedRow - state->topRow + 1) * 8, ">");
}

void ChkBtlEnm_FreeText(ChkBtlEnmState* state) {
    BgText_Free(&state->text);
}

void ChkBtlEnm_MoveCursor(ChkBtlEnmState* state) {
    s32 oldCursorRow = state->selectedRow - state->topRow;
    if (InputStatus.buttonState.holdButtons & INPUT_BUTTON_UP) {
        if (--state->selectedRow < 0) {
            state->selectedRow = 0;
        }
    }
    if (InputStatus.buttonState.holdButtons & INPUT_BUTTON_DOWN) {
        if (++state->selectedRow >= CHKBTLENM_GROUP_COUNT * CHKBTLENM_FIELD_COUNT) {
            state->selectedRow = CHKBTLENM_GROUP_COUNT * CHKBTLENM_FIELD_COUNT - 1;
        }
    }
    if (state->selectedRow > state->topRow + CHKBTL_VISIBLE_ROWS - 1) {
        state->topRow++;
        ChkBtlEnm_DrawSettings(state);
    }
    if (state->selectedRow < state->topRow) {
        state->topRow--;
        ChkBtlEnm_DrawSettings(state);
    }
    if (oldCursorRow != state->selectedRow - state->topRow) {
        func_02010b84(&state->text.text, 0, (oldCursorRow + 1) * 8, 8, 8);
        Text_RenderToScreen(&state->text.text, 0, (state->selectedRow - state->topRow + 1) * 8, ">");
    }
}

void ChkBtlEnm_ClampSlot(s32 slot, s32 min, s32 max) {
    s32 value = gBattleEnemySave.slots[slot];

    if (value < min) {
        gBattleEnemySave.slots[slot] = min;
    } else if (value > max) {
        gBattleEnemySave.slots[slot] = max;
    }
}

void ChkBtlEnm_ClampSlots(void) {
    s32 group;
    s32 idSlot;
    s32 versionSlot;
    s32 numSlot;

    for (group = 0, idSlot = CHKBTLENM_FIELD_ID, versionSlot = CHKBTLENM_FIELD_VERSION, numSlot = CHKBTLENM_FIELD_NUM;
         group < CHKBTLENM_GROUP_COUNT; group++)
    {
        u32 enemyType = BtlEnmMgr_GetCustomSlot(idSlot);
        ChkBtlEnm_ClampSlot(idSlot, 0, 31);
        ChkBtlEnm_ClampSlot(versionSlot, 0, ChkBtlEnm_Catalog.types[enemyType].variantCount - 1);
        ChkBtlEnm_ClampSlot(numSlot, 0, 50);
        idSlot += CHKBTLENM_FIELD_COUNT;
        versionSlot += CHKBTLENM_FIELD_COUNT;
        numSlot += CHKBTLENM_FIELD_COUNT;
    }
}

void ChkBtlEnm_AdjustSlot(ChkBtlEnmState* state) {
    s32 row      = state->selectedRow;
    s32 oldValue = gBattleEnemySave.slots[row];
    s16 step;

    if (InputStatus.buttonState.currButtons & INPUT_BUTTON_A) {
        step = 8;
    } else {
        step = 1;
    }
    if (InputStatus.buttonState.holdButtons & INPUT_BUTTON_LEFT) {
        gBattleEnemySave.slots[row] -= step;
    }
    if (InputStatus.buttonState.holdButtons & INPUT_BUTTON_RIGHT) {
        gBattleEnemySave.slots[state->selectedRow] += step;
    }
    ChkBtlEnm_ClampSlots();
    if (oldValue != gBattleEnemySave.slots[state->selectedRow]) {
        ChkBtlEnm_DrawSettings(state);
    }
}

// Nonmatching: the sub-screen BG0 register address loads after the color-mode store.
void ChkBtlEnm_Setup(ChkBtlEnmState* state) {
    void* charData;

    state->selectedRow   = gBattleEnemySave.selectedRow;
    state->topRow        = gBattleEnemySave.topRow;
    state->exitRequested = FALSE;
    state->touchReleased = FALSE;
    ChkBtlEnm_RegisterVBlank();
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

SpriteFrameInfo* ChkBtlEnm_GetFrameInfo(Sprite* sprite, s32 unused, s32 mode) {
    switch (mode) {
        case SPRITE_FRAME_UPDATE:
            g_SpriteFrameInfo.updateSteps = 1;
            return &g_SpriteFrameInfo;
        case SPRITE_FRAME_RENDER: {
            SpriteFrameInfo* info = &g_SpriteFrameInfo;
            Sprite_FillFrameInfo(info, sprite);
            return info;
        }
        default:
            return NULL;
    }
}

void ChkBtlEnm_LoadSprites(ChkBtlEnmState* state) {
    ChkBtlEnm_SelectorTemplate.animation.pos.x     = 128;
    ChkBtlEnm_SelectorTemplate.animation.pos.y     = 176;
    ChkBtlEnm_SelectorTemplate.animation.owner     = state;
    ChkBtlEnm_SelectorTemplate.animation.animIndex = 1;
    BtlSprite_LoadDirect(DISPLAY_SUB, &state->topSprite, &ChkBtl_SelectorBin, 5, 7, 6, 8, 0);
    BtlSprite_SetPosition(&state->topSprite, 128, 176);
}

s8 ChkBtlEnm_GetExclusiveGroup(ChkBtlEnmState* state, s32 enemyType) {
    for (s32 i = 0; i < ARRAY_LEN_U(ChkBtlEnm_ExclusiveTypes); i++) {
        if (enemyType == ChkBtlEnm_ExclusiveTypes[i]) {
            if (enemyType < 17) {
                return i;
            }
            return 5;
        }
    }
    return -1;
}

BOOL ChkBtlEnm_CheckParty(ChkBtlEnmState* state) {
    s32 group;
    s32 partyGroup;
    s32 idSlot;
    s32 versionSlot;
    s32 numSlot;

    partyGroup = -1;
    BtlDebug_SetCurrent(-1);
    for (group = 0, idSlot = CHKBTLENM_FIELD_ID, versionSlot = CHKBTLENM_FIELD_VERSION, numSlot = CHKBTLENM_FIELD_NUM;
         group < CHKBTLENM_GROUP_COUNT;
         group++, idSlot += CHKBTLENM_FIELD_COUNT, versionSlot += CHKBTLENM_FIELD_COUNT, numSlot += CHKBTLENM_FIELD_COUNT)
    {
        u32 enemyType = BtlEnmMgr_GetCustomSlot(idSlot);
        BtlEnmMgr_GetCustomSlot(versionSlot);
        if (BtlEnmMgr_GetCustomSlot(numSlot) != 0) {
            s8 exclusiveGroup = ChkBtlEnm_GetExclusiveGroup(state, enemyType);
            if (partyGroup >= 0 && exclusiveGroup >= 0 && partyGroup != exclusiveGroup) {
                return FALSE;
            }
            if (exclusiveGroup >= 0) {
                partyGroup = exclusiveGroup;
            }
        }
    }
    BtlDebug_SetCurrent(partyGroup);
    return TRUE;
}

void ChkBtlEnm_UpdateMenu(ChkBtlEnmState* state) {
    ChkBtlEnm_MoveCursor(state);
    ChkBtlEnm_AdjustSlot(state);
    BtlSprite_Update(&state->topSprite);
    BtlSprite_Render(&state->topSprite);
    if (TouchInput_IsTouchActive() == FALSE) {
        state->touchReleased = TRUE;
    }
    if (state->touchReleased && TouchInput_WasTouchPressed()) {
        gBattleEnemySave.selectedRow = state->selectedRow;
        gBattleEnemySave.topRow      = state->topRow;
        if (ChkBtlEnm_CheckParty(state)) {
            OverlayTag tag;
            MainOvlDisp_ReplaceTop(&tag, &OVERLAY_27_ID, ProcessOverlay_ChkBtl, NULL, PROCESS_STAGE_INIT);
        }
    } else if (InputStatus.buttonState.pressedButtons & INPUT_BUTTON_SELECT) {
        DebugOvlDisp_Pop();
    }
}

void ChkBtlEnm_Init(ChkBtlEnmState* state) {
    if (state == NULL) {
        const char* sequence = ChkBtlEnm_SelectorTemplate.sequenceName;
        state                = Mem_AllocHeapTail(&gDebugHeap, sizeof(ChkBtlEnmState));
        Mem_SetSequence(&gDebugHeap, state, sequence);
        MainOvlDisp_SetCbArg(state);
    }
    MI_CpuFill(0, state, Mem_GetBlockSize(&gDebugHeap, state));
    OvlMgr_LoadOverlay(3, (u32)&OVERLAY_3_ID);
    gSaveData.unk_3130 = 3;
    BtlDebug_InitSettings();
    BtlEnmMgr_InitSave();
    ChkBtlEnm_Setup(state);
    ChkBtlEnm_InitText(state);
    ChkBtlEnm_LoadSprites(state);
    DebugOvlDisp_Init();
    DebugOvlDisp_Push((OverlayCB)ChkBtlEnm_UpdateMenu, state, PROCESS_STAGE_INIT);
    MainOvlDisp_NextProcessStage();
    MainOvlDisp_Run();
}

void ChkBtlEnm_Update(ChkBtlEnmState* state) {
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

void ChkBtlEnm_Exit(ChkBtlEnmState* state) {
    if (state != NULL) {
        ChkBtlEnm_FreeText(state);
        BtlSprite_Release(&state->topSprite);
        ResourceMgr_ReleaseResource((Resource*)&state->resources);
        DatMgr_ClearSlot(state->dataSlot);
        ChkBtlEnm_UnregisterVBlank();
        Mem_Free(&gDebugHeap, state);
        MainOvlDisp_SetCbArg(NULL);
        OvlMgr_UnloadOverlay(3);
    }
}

void ProcessOverlay_ChkBtlEnm(void* state) {
    OverlayProcessStage stage = MainOvlDisp_GetProcessStage();

    if (stage == PROCESS_STAGE_EXIT) {
        ChkBtlEnm_Exit(state);
    } else {
        OvlProc_ChkBtlEnm.funcs[stage](state);
    }
}
