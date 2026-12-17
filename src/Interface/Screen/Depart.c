#include "Interface/Screen/Depart.h"
#include "Display.h"
#include "Engine/Core/Interrupts.h"
#include "Engine/Core/OamMgr.h"
#include "Engine/Core/System.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/IO/TouchInput.h"
#include "Engine/Overlay/OverlayDispatcher.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/ResourceMgr.h"
#include "Engine/Sound/CriSndMgr.h"
#include "Engine/Sound/SndMgr.h"
#include "Save/Inventory.h"
#include "Save/Savefile.h"
#include "SpriteMgr.h"
#include "common_data.h"

extern void func_ov030_020ae92c();
extern void ProcessOverlay_Shop();

VtxXY Depart_FloorPositions[6] = {
    {  0,  0},
    {130, 98},
    {125, 79},
    {121, 61},
    {115, 42},
    {110, 24}
};

s32 Depart_BrandBgOrder[13] = {11, 5, 12, 3, 6, 13, 9, 7, 2, 10, 8, 4, 1};

DepartState* data_ov043_020cd28c = NULL;

#ifdef REGION_USA
    #define DEPART_OVL_SELF 43
#else
    #define DEPART_OVL_SELF 42
#endif

void Depart_RegisterVBlank(void);
void Depart_UnregisterVBlank(void);

void Depart_Reset(DepartState* state) {
    DepartObject* temp = &state->unk_2165C;

    state->unk_21650 = 0;
    state->unk_21654 = 0;
    state->unk_21656 = 0;
    temp->unk_00     = 0;
    temp->unk_02     = 0;
#ifndef REGION_USA
    temp->unk_04 = 0;
#endif
    temp->unk_03 = 0;
    temp->unk_30 = 0;
    temp->unk_31 = 0;
    Depart_SetupFloors(temp);
}

void Depart_CreateTasks(DepartState* state) {
    DepartObject* temp_r5 = &state->unk_2165C;

    EasyTask_CreateTask(&state->base.taskPool, &Task_EasyFade, NULL, 0, NULL, NULL);
    EasyFade_FadeBothDisplays(FADER_SMOOTH, -16, 0x1000);

    state->taskId_Exit = DepartExit_CreateTask(&state->base.taskPool, state->base.dataType, temp_r5);

    for (u16 i = 0; i < temp_r5->unk_0C; i++) {
        state->taskIds_Panel[i] = DepartPanel_CreateTask(&state->base.taskPool, state->base.dataType, i, temp_r5);
        state->taskIds_Board[i] = DepartBoard_CreateTask(&state->base.taskPool, state->base.dataType, i, temp_r5);
    }

    state->taskId_Cur      = Depart_cur_CreateTask(&state->base.taskPool, state->base.dataType, temp_r5);
    state->taskId_TextScr  = DepartTextScr_CreateTask(&state->base.taskPool, state->base.dataType, temp_r5);
    state->taskId_TextScrU = Depart_textScrU_CreateTask(&state->base.taskPool, state->base.dataType, temp_r5);
}

void Depart_FadeInStage(DepartState* state) {
    EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x1000);
    if (EasyFade_IsFading() == FALSE) {
        DebugOvlDisp_Pop();
    }
}

void Depart_HandleTouch(DepartState* state) {
    DepartObject* depart = &state->unk_2165C;
    TouchCoord    coord;
    s16           floor;

    if (TouchInput_WasTouchPressed() == FALSE) {
        return;
    }

    TouchInput_GetCoord(&coord);
    floor = Depart_GetTouchedFloor(coord.x, coord.y, depart->unk_0C);
    if (floor != -1) {
        if (depart->unk_04 == floor) {
            SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_EXECUTE);
            gSaveData.unk_1AB2 = depart->floors[floor].shopId;
#ifdef REGION_USA
            gSaveData.unk_1AB3 = depart->unk_04;
#endif
            depart->unk_03 = 1;
            DebugOvlDisp_Pop();
        } else {
            SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_CURSOR);
            depart->unk_04 = floor;
        }
    } else if (Depart_IsExitTouched(coord.x, coord.y) == TRUE) {
        depart->unk_30 = 1;
        depart->unk_31 = 12;
        depart->unk_00 |= 0x1000;
        SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_RETURN);
        depart->unk_03 = 0;
#ifdef REGION_USA
        gSaveData.unk_1AB3 = 0;
#endif
        DebugOvlDisp_Pop();
    }
}

void Depart_FadeOutStage(DepartState* state) {
    EasyFade_FadeBothDisplays(FADER_LINEAR, 16, 0x1000);
    if (EasyFade_IsFading() == FALSE) {
        DebugOvlDisp_Pop();
    }
}

const char* data_ov043_020ccc48 = "Seq_Depart()";

void Depart_Init(DepartState* state) {
    if (state == NULL) {
        char* sequence = data_ov043_020ccc48;
        state          = Mem_AllocHeapTail(&gDebugHeap, sizeof(DepartState));
        Mem_SetSequence(&gDebugHeap, state, sequence);
        data_ov043_020cd28c = state;
        MainOvlDisp_SetCbArg(state);
    }

    DepartObject* temp = &state->unk_2165C;

    state->base.spareDataType = DatMgr_AllocateSlot();
    state->base.dataType      = DatMgr_AllocateSlot();
    Depart_RegisterVBlank();
    state->base.prevResMgr = ResourceMgr_ReinitManagers(&state->base.resMgr);
    TouchInput_Init();
    Mem_InitializeHeap(&state->base.heap, state->base.heapBuffer, sizeof(state->base.heapBuffer));
    FS_LoadOverlay(0, &OVERLAY_31_ID);
    EasyTask_InitializePool(&state->base.taskPool, &state->base.heap, 0x200, NULL, NULL);
    g_PaletteBuffers[DISPLAY_MAIN].bg[0] = 0;
    g_PaletteBuffers[DISPLAY_SUB].bg[0]  = 0;
    Depart_Reset(state);
    Depart_LoadBackgrounds(temp);
    Depart_CreateTasks(state);
    DebugOvlDisp_Init();
    DebugOvlDisp_Push((OverlayCB)Depart_FadeOutStage, state, 0);
    DebugOvlDisp_Push((OverlayCB)Depart_HandleTouch, state, 0);
    DebugOvlDisp_Push((OverlayCB)Depart_FadeInStage, state, 0);
    MainOvlDisp_NextProcessStage();
    CriSndMgr_PlayFile((temp->unk_08 % 3) + ADX_S01);
}

void Depart_Update(DepartState* state) {
    DepartObject* temp_r4 = &state->unk_2165C;

    TouchInput_Update();
    OamMgr_Reset3DState();
    OamMgr_Reset(&g_OamMgr[DISPLAY_MAIN], 0, 0);
    OamMgr_Reset(&g_OamMgr[DISPLAY_SUB], 0, 0);
    OamMgr_SetAffineCount(&g_OamMgr[DISPLAY_EXTENDED], 0);
    OamMgr_ResetCommandQueues(&g_OamMgr[DISPLAY_MAIN]);
    OamMgr_ResetCommandQueues(&g_OamMgr[DISPLAY_SUB]);
    Depart_UpdateBackgrounds(temp_r4);
    DebugOvlDisp_Run();
    EasyTask_UpdatePool(&state->base.taskPool);
    if (DebugOvlDisp_IsStackAtBase() == TRUE) {
        state->unk_21650 = 1;
    }
    OamMgr_Swap3DBuffers();
    OamMgr_FlushCommands(&g_OamMgr[DISPLAY_MAIN]);
    OamMgr_FlushCommands(&g_OamMgr[DISPLAY_SUB]);
    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_MAIN], NULL);
    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_SUB], NULL);
    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_EXTENDED], NULL);
    if (state->unk_21650 != 0) {
        switch (temp_r4->unk_03) {
            case 0: {
                OverlayTag tag;
                MainOvlDisp_ReplaceTop(&tag, &OVERLAY_30_ID, func_ov030_020ae92c, NULL, PROCESS_STAGE_INIT);
            } break;
            case 1: {
                OverlayTag tag;
                MainOvlDisp_ReplaceTop(&tag, &OVERLAY_43_ID, ProcessOverlay_Shop, NULL, PROCESS_STAGE_INIT);
            } break;
            default: {
                OverlayTag tag;
                MainOvlDisp_Pop(&tag);
            } break;
        }
    }
}

void Depart_Destroy(DepartState* state) {
    DepartObject* temp = &state->unk_2165C;

    CriSndMgr_Stop(ADX_TITLE);
    Depart_DestroyObject(temp);
    Depart_ReleaseBackgrounds(temp);
    EasyTask_DestroyPool(&state->base.taskPool);
    ResourceMgr_ReinitManagers(NULL);
    DatMgr_ClearSlot(state->base.spareDataType);
    DatMgr_ClearSlot(state->base.dataType);
    Depart_UnregisterVBlank();
    FS_UnloadOverlay(0, &OVERLAY_31_ID);
    Mem_Free(&gDebugHeap, state);
    Mem_ValidateSequences(&gMainHeap);
    Mem_ValidateSequences(&gDebugHeap);
}

const OverlayProcess OvlProc_Depart = {
    .init = Depart_Init,
    .main = Depart_Update,
    .exit = Depart_Destroy,
};

// Listed in this order to reproduce the original string layout.
const BinIdentifier Depart_BinIdentifiers[14] = {
    [9] = {DEPART_OVL_SELF,           "Data/BadgeData.bin"},
      [10] = {DEPART_OVL_SELF,         "Apl_Tak/ItemData.bin"},
    [11] = {DEPART_OVL_SELF,         "Apl_Tak/FoodData.bin"},
      [8] = {DEPART_OVL_SELF,         "Apl_Tak/Grp_Item.bin"},
    [13] = {DEPART_OVL_SELF,         "Apl_Tak/ShopData.bin"},
      [5] = {DEPART_OVL_SELF,        "Apl_Kit/Grp_FldBG.bin"},
    [7] = {DEPART_OVL_SELF,        "Apl_Tak/Grp_Badge.bin"},
      [12] = {DEPART_OVL_SELF,     "Apl_Tak/TreasureData.bin"},
    [0] = {DEPART_OVL_SELF,     "Apl_Tak/Grp_Menu_BGD.bin"},
      [2] = {DEPART_OVL_SELF, "Apl_Tak/Grp_Menu_fontSCR.bin"},
    [6] = {DEPART_OVL_SELF, "Apl_Tak/Grp_Menu_fontSCR.bin"},
      [3] = {DEPART_OVL_SELF, "Apl_Tak/Grp_Depart_OBD00.bin"},
    [1] = {DEPART_OVL_SELF, "Apl_Tak/Grp_Depart_BGD00.bin"},
      [4] = {DEPART_OVL_SELF, "Apl_Tak/Grp_Depart_OBD01.bin"},
};

void ProcessOverlay_Depart(void* object) {
    s32 stage = MainOvlDisp_GetProcessStage();
    if (stage == PROCESS_STAGE_EXIT) {
        Depart_Destroy(object);
    } else {
        OvlProc_Depart.funcs[stage](object);
    }
}

// Nonmatching
void Depart_InitDisplay(void) {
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
    MI_CpuFill(0, 0x06800000, 0xA4000);
    MI_CpuFill(0, 0x06000000, 0x80000);
    MI_CpuFill(0, 0x06200000, 0x20000);
    MI_CpuFill(0, 0x06400000, 0x40000);
    MI_CpuFill(0, 0x06600000, 0x20000);
    REG_POWER_CNT &= ~0x8000;
    Display_CommitSynced();
    g_DisplaySettings.controls[0].dispMode  = GX_DISPMODE_GRAPHICS;
    g_DisplaySettings.controls[0].bgMode    = GX_BGMODE_0;
    g_DisplaySettings.controls[0].dimension = GX2D3D_MODE_3D;
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX2D3D_MODE_3D);

    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 0, 1, 0, 4);
    Display_InitMainBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 1, 3, 1, 0x10C);
    Display_InitMainBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 2, 5, 1, 0x214);

    g_DisplaySettings.engineState[0].bgSettings[0].priority = 0;
    g_DisplaySettings.engineState[0].bgSettings[1].priority = 1;
    g_DisplaySettings.engineState[0].bgSettings[2].priority = 2;
    g_DisplaySettings.engineState[0].bgSettings[3].priority = 3;

    g_DisplaySettings.engineState[0].bgSettings[0].mosaic = 0;
    g_DisplaySettings.engineState[0].bgSettings[1].mosaic = 0;
    g_DisplaySettings.engineState[0].bgSettings[2].mosaic = 0;
    g_DisplaySettings.engineState[0].bgSettings[3].mosaic = 0;

    g_DisplaySettings.controls[0].objTileMode = GX_OBJTILEMODE_1D_32K;
    g_DisplaySettings.controls[0].objBmpMode  = GX_OBJBMPMODE_1D_128K;
    g_DisplaySettings.controls[1].objTileMode = GX_OBJTILEMODE_1D_128K;
    g_DisplaySettings.controls[1].objBmpMode  = GX_OBJBMPMODE_1D_128K;

    data_0206aa78 = 0x300010;
    data_0206aa7c = 0x400040;

    Display_SetMainLayers(LAYER_BG0 | LAYER_BG2 | LAYER_BG3 | LAYER_OBJ);
    g_DisplaySettings.controls[0].brightness = 0x10;
    g_DisplaySettings.controls[1].bgMode     = GX_BGMODE_0;

    GXs_SetGraphicsMode(GX_BGMODE_0);

    Display_InitSubBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 0, 1, 1, 4);
    Display_InitSubBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 1, 3, 1, 0x10C);

    g_DisplaySettings.engineState[1].bgSettings[0].priority = 0;
    g_DisplaySettings.engineState[1].bgSettings[1].priority = 1;
    g_DisplaySettings.engineState[1].bgSettings[2].priority = 2;
    g_DisplaySettings.engineState[1].bgSettings[3].priority = 3;

    g_DisplaySettings.engineState[1].bgSettings[0].mosaic = 0;
    g_DisplaySettings.engineState[1].bgSettings[1].mosaic = 0;
    g_DisplaySettings.engineState[1].bgSettings[2].mosaic = 0;
    g_DisplaySettings.engineState[1].bgSettings[3].mosaic = 0;

    g_DisplaySettings.controls[1].objTileMode = GX_OBJTILEMODE_1D_128K;
    g_DisplaySettings.controls[1].objBmpMode  = GX_OBJBMPMODE_1D_128K;

    Display_SetSubLayers(LAYER_BG2 | LAYER_BG3 | LAYER_OBJ);
    g_DisplaySettings.controls[1].brightness = 0x10;

    OamMgr_Init3DSpritePipeline();
    OamMgr_Swap3DBuffers();
    OamMgr_InitExtended();
}

void Depart_VBlank(void) {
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

void Depart_RegisterVBlank(void) {
    Depart_InitDisplay();
    Interrupts_RegisterVBlankCallback(Depart_VBlank, 1);
}

void Depart_UnregisterVBlank(void) {
    Interrupts_RegisterVBlankCallback(NULL, 1);
}
