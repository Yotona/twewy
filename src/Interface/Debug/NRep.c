#include "Interface/Debug/NRep.h"
#include "Display.h"
#include "Engine/Core/DMA.h"
#include "Engine/Core/Interrupts.h"
#include "Engine/Core/OamMgr.h"
#include "Engine/Core/System.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/IO/TouchInput.h"
#include "Engine/Overlay/OverlayDispatcher.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/ResourceMgr.h"
#include <nitro/fs/overlay.h>
#include <nitro/os/cache.h>
#include <nitro/reg.h>
#include <nitro/types.h>

extern void ProcessOverlay_MenuTop(void*);

void func_ov043_020c6304(void);
void func_ov043_020c632c(void);
void func_ov043_020c6330(void);
void func_ov043_020c6358(NRepState* state);
void func_ov043_020c64a4(NRepState* state);
void func_ov043_020c65d4(NRepState* state);
void func_ov043_020c6a58(void);
void func_ov043_020c6b40(void);
void func_ov043_020c6b5c(void);

NRepState* data_ov043_020cd294 = NULL;

#ifdef REGION_USA
    #define NREP_OVL_SELF 43
#else
    #define NREP_OVL_SELF 42
#endif

const BinIdentifier NRep_BinIdentifiers[8] = {
    [7] = {NREP_OVL_SELF,        "Apl_Tak/Grp_Badge.bin"},
      [6] = {NREP_OVL_SELF,     "Apl_Tak/Grp_MenuIcon.bin"},
    [0] = {NREP_OVL_SELF,     "Apl_Tak/Grp_Menu_BGD.bin"},
      [4] = {NREP_OVL_SELF,   "Apl_Tak/Grp_Save_BGU00.bin"},
    [1] = {NREP_OVL_SELF,   "Apl_Tak/Grp_Save_BGD00.bin"},
      [3] = {NREP_OVL_SELF,   "Apl_Tak/Grp_Save_OBD00.bin"},
    [2] = {NREP_OVL_SELF, "Apl_Tak/Grp_Menu_fontSCR.bin"},
      [5] = {NREP_OVL_SELF, "Apl_Tak/Grp_Menu_fontSCR.bin"},
};

void func_ov043_020c61e4(NRepState* state) {
    NRepContext* ctx = &state->context;

    state->unk_21680 = 0;
    state->unk_21684 = 0;
    state->unk_21686 = 0;
    state->unk_21688 = 0;

    ctx->unk_00 = 0;
    ctx->unk_02 = 0;
    ctx->unk_03 = 0;
    ctx->unk_04 = 0;
    ctx->unk_05 = 0;
    func_ov043_020c6bf8(ctx);
}

void func_ov043_020c6238(NRepState* state) {
    NRepContext* context = &state->context;

    EasyTask_CreateTask(&state->taskPool, &Task_EasyFade, NULL, 0, NULL, NULL);
    EasyFade_FadeBothDisplays(FADER_SMOOTH, -16, 0x1000);
    state->taskId_Menu = NRepMenu_CreateTask(&state->taskPool, state->unk_11588, context);
    state->taskId_Text = NRepText_CreateTask(&state->taskPool, state->unk_11588, context);

    for (u16 index = 0; index < ARRAY_LEN(state->taskIds_Cursor); index++) {
        state->taskIds_Cursor[index] = NRepCursor_CreateTask(&state->taskPool, state->unk_11588, index, context);
    }
}

void func_ov043_020c6304(void) {
    EasyFade_FadeBothDisplays(0, 0, 0x1000);
    if (EasyFade_IsFading() != 0) {
        return;
    }
    DebugOvlDisp_Pop();
}

void func_ov043_020c632c(void) {}

void func_ov043_020c6330(void) {
    EasyFade_FadeBothDisplays(0, 0x10, 0x1000);
    if (EasyFade_IsFading() != 0) {
        return;
    }
    DebugOvlDisp_Pop();
}

const char* data_ov043_020cd164 = "Seq_Nrep()";

void func_ov043_020c6358(NRepState* state) {
    if (state == NULL) {
        const char* sequence = data_ov043_020cd164;
        state                = Mem_AllocHeapTail(&gDebugHeap, sizeof(NRepState));
        Mem_SetSequence(&gDebugHeap, state, sequence);
        data_ov043_020cd294 = state;
        MainOvlDisp_SetCbArg(state);
    }

    state->unk_11584 = DatMgr_AllocateSlot();
    state->unk_11588 = DatMgr_AllocateSlot();
    func_ov043_020c6b40();
    state->unk_11580 = ResourceMgr_ReinitManagers(&state->unk_00000);
    TouchInput_Init();
    Mem_InitializeHeap(&state->heap, state->heapBuffer, sizeof(state->heapBuffer));
    FS_LoadOverlay(0, &OVERLAY_31_ID);
    EasyTask_InitializePool(&state->taskPool, &state->heap, 0x200, NULL, NULL);
    g_PaletteBuffers[DISPLAY_MAIN].bg[0] = 0;
    g_PaletteBuffers[DISPLAY_SUB].bg[0]  = 0;
    func_ov043_020c61e4(state);
    func_ov043_020c6f9c(&state->context);
    func_ov043_020c6238(state);
    DebugOvlDisp_Init();
    DebugOvlDisp_Push((OverlayCB)func_ov043_020c6330, state, 0);
    DebugOvlDisp_Push((OverlayCB)func_ov043_020c632c, state, 0);
    DebugOvlDisp_Push((OverlayCB)func_ov043_020c6304, state, 0);
    MainOvlDisp_NextProcessStage();
}

void func_ov043_020c64a4(NRepState* state) {
    NRepContext* ctx = &state->context;

    TouchInput_Update();
    OamMgr_Reset3DState();
    OamMgr_Reset(&g_OamMgr[DISPLAY_MAIN], 0, 0);
    OamMgr_Reset(&g_OamMgr[DISPLAY_SUB], 0, 0);
    OamMgr_SetAffineCount(&g_OamMgr[DISPLAY_EXTENDED], 0);
    OamMgr_ResetCommandQueues(&g_OamMgr[DISPLAY_MAIN]);
    OamMgr_ResetCommandQueues(&g_OamMgr[DISPLAY_SUB]);
    func_ov043_020c707c(ctx);
    DebugOvlDisp_Run();
    EasyTask_UpdatePool(&state->taskPool);
    if (DebugOvlDisp_IsStackAtBase() == TRUE) {
        state->unk_21680 = 1;
    }
    OamMgr_Swap3DBuffers();
    OamMgr_FlushCommands(&g_OamMgr[DISPLAY_MAIN]);
    OamMgr_FlushCommands(&g_OamMgr[DISPLAY_SUB]);
    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_MAIN], NULL);
    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_SUB], NULL);
    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_EXTENDED], NULL);

    if (state->unk_21680 != 0) {
        if (ctx->unk_03 == 0) {
            OverlayTag tag;
            MainOvlDisp_ReplaceTop(&tag, &OVERLAY_43_ID, ProcessOverlay_MenuTop, NULL, 0);
        } else {
            OverlayTag tag;
            MainOvlDisp_Pop(&tag);
        }
    }
}

void func_ov043_020c65d4(NRepState* state) {
    NRepContext* ctx = &state->context;

    func_ov043_020c6bfc(ctx);
    func_ov043_020c7080(ctx);
    EasyTask_DestroyPool(&state->taskPool);
    ResourceMgr_ReinitManagers(NULL);
    DatMgr_ClearSlot(state->unk_11584);
    DatMgr_ClearSlot(state->unk_11588);
    func_ov043_020c6b5c();
    FS_UnloadOverlay(0, &OVERLAY_31_ID);
    Mem_Free(&gDebugHeap, state);
}

const OverlayProcess OvlProc_NRep = {
    .init = func_ov043_020c6358,
    .main = func_ov043_020c64a4,
    .exit = func_ov043_020c65d4,
};

void func_ov043_020c6644(NRepState* state) {
    s32 stage = MainOvlDisp_GetProcessStage();
    if (stage == PROCESS_STAGE_EXIT) {
        func_ov043_020c65d4(state);
    } else {
        OvlProc_NRep.funcs[stage](state);
    }
}

void func_ov043_020c6684(void) {
    Interrupts_Init();
    HBlank_Init();
    GX_Init();
    func_0202b878();
    DMA_Init(0x100);
    Display_Init();
    GX_DisableBankForLCDC();
    GX_SetBankForLCDC(GX_VRAM_ALL);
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
    MI_CpuFill(0, 0x06800000, 0xA4000);
    MI_CpuFill(0, 0x06000000, 0x80000);
    MI_CpuFill(0, 0x06200000, 0x20000);
    MI_CpuFill(0, 0x06400000, 0x40000);
    MI_CpuFill(0, 0x06600000, 0x20000);
    REG_POWER_CNT &= ~0x8000;
    Display_CommitSynced();

    g_DisplaySettings.controls[DISPLAY_MAIN].dispMode  = GX_DISPMODE_GRAPHICS;
    g_DisplaySettings.controls[DISPLAY_MAIN].bgMode    = GX_BGMODE_0;
    g_DisplaySettings.controls[DISPLAY_MAIN].dimension = GX2D3D_MODE_3D;
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX2D3D_MODE_3D);

    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 0, 1, 0, 4);
    Display_InitMainBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 1, 3, 1, 0x10C);
    Display_InitMainBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 2, 5, 1, 0x214);

    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[0].priority = 1;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[1].priority = 0;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[2].priority = 2;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[3].priority = 3;

    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[0].mosaic = 0;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[1].mosaic = 0;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[2].mosaic = 0;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[3].mosaic = 0;

    g_DisplaySettings.controls[DISPLAY_MAIN].objTileMode = GX_OBJTILEMODE_1D_32K;
    g_DisplaySettings.controls[DISPLAY_MAIN].objBmpMode  = GX_OBJBMPMODE_1D_128K;
    Display_SetMainLayers(LAYER_BG0 | LAYER_BG1 | LAYER_BG2 | LAYER_BG3 | LAYER_OBJ);
    g_DisplaySettings.controls[DISPLAY_MAIN].brightness = 16;

    data_0206aa78 = 0x300010;
    data_0206aa7c = 0x400040;

    g_DisplaySettings.controls[DISPLAY_SUB].bgMode = GX_BGMODE_0;
    GXs_SetGraphicsMode(0);

    Display_InitSubBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 1, 1, 0, 0x104);
    Display_InitSubBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 2, 3, 1, 0x20C);
    Display_InitSubBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 3, 5, 1, 0x314);

    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[0].priority = 1;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[1].priority = 0;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[2].priority = 2;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[3].priority = 3;

    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[0].mosaic = 0;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[1].mosaic = 0;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[2].mosaic = 0;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[3].mosaic = 0;

    g_DisplaySettings.controls[DISPLAY_SUB].objTileMode = GX_OBJTILEMODE_1D_128K;
    g_DisplaySettings.controls[DISPLAY_SUB].objBmpMode  = GX_OBJBMPMODE_1D_128K;
    Display_SetSubLayers(LAYER_BG0 | LAYER_BG1 | LAYER_OBJ);
    g_DisplaySettings.controls[DISPLAY_SUB].brightness = 16;

    OamMgr_Init3DSpritePipeline();
    OamMgr_Swap3DBuffers();
    OamMgr_InitExtended();
}

void func_ov043_020c6a58(void) {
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

void func_ov043_020c6b40(void) {
    func_ov043_020c6684();
    Interrupts_RegisterVBlankCallback((void (*)(void))func_ov043_020c6a58, 1);
}

void func_ov043_020c6b5c(void) {
    Interrupts_RegisterVBlankCallback(NULL, 1);
}
