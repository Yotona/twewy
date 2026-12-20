#include "Display.h"
#include "Engine/Core/Memory.h"
#include "Engine/Core/OamMgr.h"
#include "Engine/Core/System.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/IO/TouchInput.h"
#include "Engine/Overlay/OverlayDispatcher.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Interface/Phone/NoiseReport.h"

extern void ProcessOverlay_MenuTop(void* state);
extern void func_ov030_020ae92c();

void NoiseReportSeq_Init(NoiseReportState*);
void NoiseReportSeq_Update(NoiseReportState*);
void NoiseReportSeq_Destroy(NoiseReportState*);

const OverlayProcess OvlProc_NoiseReport = {
    .init = NoiseReportSeq_Init,
    .main = NoiseReportSeq_Update,
    .exit = NoiseReportSeq_Destroy,
};

const char* NoiseReportSeq_SequenceName = "Seq_Nrep()";

void ProcessOverlay_NoiseReport(NoiseReportState* state) {
    s32 stage = MainOvlDisp_GetProcessStage();
    if (stage == PROCESS_STAGE_EXIT) {
        NoiseReportSeq_Destroy(state);
        return;
    }
    OvlProc_NoiseReport.funcs[stage](state);
}

void NoiseReportSeq_VBlank(void) {
    if (SystemStatusFlags.vblank != FALSE) {
        Display_Commit();
        DMA_Flush();
        OamMgr_Commit();
        DC_PurgeRange(g_PaletteBuffers[DISPLAY_MAIN].bg, 1024);
        GX_LoadBgPltt(g_PaletteBuffers[DISPLAY_MAIN].bg, 0, 0x200);
        GX_LoadObjPltt(g_PaletteBuffers[DISPLAY_MAIN].obj, 0, 0x200);
        DC_PurgeRange(g_PaletteBuffers[DISPLAY_SUB].bg, 1024);
        GXs_LoadBgPltt(g_PaletteBuffers[DISPLAY_SUB].bg, 0, 0x200);
        GXs_LoadObjPltt(g_PaletteBuffers[DISPLAY_SUB].obj, 0, 0x200);
        func_02001b44(2, NULL, &g_PaletteBuffers[DISPLAY_EXTENDED], 0x400);
    }
}

// Nonmatching
void NoiseReportSeq_InitDisplay(void) {
    Interrupts_Init();
    HBlank_Init();
    GX_Init();
    func_0202b878();
    DMA_Init(256);
    Display_Init();
    GX_DisableBankForLCDC();
    GX_SetBankForLCDC(0x1ff);
    GX_SetBankForTex(1);
    GX_SetBankForTexPltt(0x40);
    GX_SetBankForBG(2);
    GX_SetBankForOBJ(0x10);
    GX_SetBankForBGExtPltt(0);
    GX_SetBankForOBJExtPltt(0);
    GX_SetBankForSubBG(4);
    GX_SetBankForSubOBJ(8);
    GX_SetBankForSubBGExtPltt(0);
    GX_SetBankForSubOBJExtPltt(0);
    MI_CpuFill(0, 0x06800000, 0xa4000);
    MI_CpuFill(0, 0x6000000, 0x80000);
    MI_CpuFill(0, 0x06200000, 0x20000);
    MI_CpuFill(0, 0x06400000, 0x40000);
    MI_CpuFill(0, 0x06600000, 0x20000);
    REG_POWER_CNT &= ~0x8000;
    Display_CommitSynced();

    g_DisplaySettings.controls[DISPLAY_MAIN].dispMode  = GX_DISPMODE_GRAPHICS;
    g_DisplaySettings.controls[DISPLAY_MAIN].bgMode    = GX_BGMODE_0;
    g_DisplaySettings.controls[DISPLAY_MAIN].dimension = GX2D3D_MODE_3D;
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX2D3D_MODE_3D);

    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 1, 1, 0, 0x4);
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

    g_DisplaySettings.controls[DISPLAY_MAIN].objTileMode = GX_OBJTILEMODE_1D_32K;
    g_DisplaySettings.controls[DISPLAY_MAIN].objBmpMode  = GX_OBJBMPMODE_1D_128K;

    g_DisplaySettings.controls[DISPLAY_SUB].objTileMode = GX_OBJTILEMODE_1D_128K;
    g_DisplaySettings.controls[DISPLAY_SUB].objBmpMode  = GX_OBJBMPMODE_1D_128K;

    data_0206aa78 = 0x300010;
    data_0206aa7c = 0x400040;

    Display_SetMainLayers(LAYER_BG0 | LAYER_BG1 | LAYER_BG2 | LAYER_BG3);
    g_DisplaySettings.controls[DISPLAY_MAIN].layers |= LAYER_OBJ;
    g_DisplaySettings.controls[DISPLAY_MAIN].brightness = 16;
    g_DisplaySettings.engineState[0].blendMode          = 1;
    g_DisplaySettings.engineState[0].blendLayer0        = 1;
    g_DisplaySettings.engineState[0].blendLayer1        = 62;
    g_DisplaySettings.engineState[0].blendCoeff0        = 6;
    g_DisplaySettings.engineState[0].blendCoeff1        = 10;
    g_DisplaySettings.controls[DISPLAY_SUB].bgMode      = GX_BGMODE_0;
    GXs_SetGraphicsMode(0);

    Display_InitSubBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 1, 1, 0, 0x104);
    Display_InitSubBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 2, 3, 1, 0x20C);
    Display_InitSubBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 3, 5, 1, 0x314);

    g_DisplaySettings.engineState[1].bgSettings[0].priority = 0;
    g_DisplaySettings.engineState[1].bgSettings[1].priority = 1;
    g_DisplaySettings.engineState[1].bgSettings[2].priority = 2;
    g_DisplaySettings.engineState[1].bgSettings[3].priority = 3;
    g_DisplaySettings.engineState[1].bgSettings[0].mosaic   = 0;
    g_DisplaySettings.engineState[1].bgSettings[1].mosaic   = 0;
    g_DisplaySettings.engineState[1].bgSettings[2].mosaic   = 0;
    g_DisplaySettings.engineState[1].bgSettings[3].mosaic   = 0;

    g_DisplaySettings.controls[DISPLAY_SUB].objTileMode = GX_OBJTILEMODE_1D_128K;
    g_DisplaySettings.controls[DISPLAY_SUB].objBmpMode  = GX_OBJBMPMODE_1D_128K;
    Display_SetSubLayers(LAYER_BG0 | LAYER_BG1 | LAYER_BG2 | LAYER_BG3 | LAYER_OBJ);
    g_DisplaySettings.controls[DISPLAY_SUB].brightness = 16;

    OamMgr_Init3DSpritePipeline();
    OamMgr_Swap3DBuffers();
    OamMgr_Init();
    OamMgr_InitEngine(0, DISPLAY_EXTENDED);
    OamMgr_SetAffineCount(&g_OamMgr[DISPLAY_EXTENDED], 0);
    Interrupts_RegisterVBlankCallback(NoiseReportSeq_VBlank, TRUE);
}

void NoiseReportSeq_DeregisterVBlank(void) {
    Interrupts_RegisterVBlankCallback(NULL, TRUE);
}

void NoiseReportSeq_StageFadeIn(void* unused) {
    EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x1000);
    if (EasyFade_IsFading() == FALSE) {
        DebugOvlDisp_Pop();
    }
}

void NoiseReportSeq_StageMain(void* state) {
    if (((NoiseReportState*)state)->exitMode != 0) {
        DebugOvlDisp_Pop();
    }
}

void NoiseReportSeq_StageFadeOut(void* unused) {
    EasyFade_FadeBothDisplays(FADER_LINEAR, 16, 0x1000);
    if (EasyFade_IsFading() == FALSE) {
        DebugOvlDisp_Pop();
    }
}

void NoiseReportSeq_Init(NoiseReportState* state) {
    if (state == NULL) {
        const char* sequence = NoiseReportSeq_SequenceName;
        state                = Mem_AllocHeapTail(&gDebugHeap, sizeof(NoiseReportState));
        Mem_SetSequence(&gDebugHeap, state, sequence);
        MainOvlDisp_SetCbArg(state);
    }

    NoiseReportSeq_InitDisplay();

    state->prevResMgr = ResourceMgr_ReinitManagers(&state->resMgr);
    TouchInput_Init();
    Mem_InitializeHeap(&state->heap, &state->memBlock, 0x10000);
    EasyTask_InitializePool(&state->taskPool, &state->heap, 512, NULL, NULL);
    g_PaletteBuffers[DISPLAY_MAIN].bg[0] = 0;
    g_PaletteBuffers[DISPLAY_SUB].bg[0]  = 0;
    EasyTask_CreateTask(&state->taskPool, &Task_EasyFade, NULL, 0, NULL, 0);
    EasyFade_FadeBothDisplays(FADER_SMOOTH, 16, 0x1000);
    NoiseReport_Init(&state->taskPool, &state->report);
    DebugOvlDisp_Init();
    DebugOvlDisp_Push(NoiseReportSeq_StageFadeOut, state, 0);
    DebugOvlDisp_Push(NoiseReportSeq_StageMain, state, 0);
    DebugOvlDisp_Push(NoiseReportSeq_StageFadeIn, state, 0);
    MainOvlDisp_NextProcessStage();

    state->exitMode = 0;
}

void NoiseReportSeq_Update(NoiseReportState* state) {
    BOOL fadedOut = FALSE;

    TouchInput_Update();
    OamMgr_Reset3DState();
    OamMgr_Reset(&g_OamMgr[DISPLAY_MAIN], 0, 0);
    OamMgr_Reset(&g_OamMgr[DISPLAY_SUB], 0, 0);
    OamMgr_SetAffineCount(&g_OamMgr[DISPLAY_EXTENDED], 0);
    OamMgr_ResetCommandQueues(&g_OamMgr[DISPLAY_MAIN]);
    OamMgr_ResetCommandQueues(&g_OamMgr[DISPLAY_SUB]);
    DebugOvlDisp_Run();

    if (state->exitMode == 0) {
        state->exitMode = NoiseReport_Update(&state->taskPool, &state->report);
    }

    EasyTask_ProcessPendingTasks(&state->taskPool);
    EasyTask_UpdateActiveTasks(&state->taskPool);

    if (DebugOvlDisp_IsStackAtBase() == TRUE) {
        fadedOut = TRUE;
    }

    OamMgr_Swap3DBuffers();
    OamMgr_FlushCommands(&g_OamMgr[DISPLAY_MAIN]);
    OamMgr_FlushCommands(&g_OamMgr[DISPLAY_SUB]);
    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_MAIN], NULL);
    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_SUB], NULL);
    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_EXTENDED], NULL);

    if (fadedOut) {
        switch (state->exitMode) {
            case 1: {
                OverlayTag tag;
                MainOvlDisp_ReplaceTop(&tag, &OVERLAY_43_ID, ProcessOverlay_MenuTop, NULL, 0);
            } break;

            case 2: {
                OverlayTag tag;
                MainOvlDisp_ReplaceTop(&tag, &OVERLAY_30_ID, func_ov030_020ae92c, NULL, 0);
            } break;

            default: {
                OverlayTag tag;
                MainOvlDisp_ReplaceTop(&tag, &OVERLAY_43_ID, ProcessOverlay_MenuTop, NULL, 0);
            } break;
        }
    }
}

void NoiseReportSeq_Destroy(NoiseReportState* state) {
    NoiseReport_Destroy(&state->taskPool, &state->report);
    EasyTask_DestroyPool(&state->taskPool);
    ResourceMgr_ReinitManagers(NULL);
    NoiseReportSeq_DeregisterVBlank();
    Mem_Free(&gDebugHeap, state);
}
