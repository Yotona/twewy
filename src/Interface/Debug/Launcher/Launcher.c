#include "Interface/Debug/Launcher.h"
#include "Display.h"
#include "Engine/ColorTables.h"
#include "Engine/Core/HBlank.h"
#include "Engine/Core/Interrupts.h"
#include "Engine/Core/Memory.h"
#include "Engine/Core/OamMgr.h"
#include "Engine/Core/System.h"
#include "Engine/EasyTask.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/IO/TouchInput.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/ResourceMgr.h"
#include "Engine/Text/Text.h"
#include "nitro/gx/g3.h"
#include <nitro/fx.h>
#include <nitro/mi/cpumem.h>

static const char* Sequence = "Seq_Launcher(void *)";

#ifdef REGION_USA
    #define LAUNCHER_OVL_SELF 46
#else
    #define LAUNCHER_OVL_SELF 45
#endif

const BinIdentifier Launcher_GrpBin = {LAUNCHER_OVL_SELF, "Apl_Usr/Grp_Launcher.bin"};

const Vec Launcher_CameraUp     = {0, 0x1000, 0};
const Vec Launcher_CameraTarget = {0, 0, 0xFFFFF000};

void Launcher_ResetDisplay(void) {
    Interrupts_Init();
    HBlank_Init();
    GX_Init();
    G3X_Init();
    G3X_InitMtxStack();
    DMA_Init(0x100);
    Display_Init();
    GX_DisableBankForLCDC();
    GX_SetBankForLCDC(GX_VRAM_ALL);
    GX_SetBankForTex(GX_VRAM_A);
    GX_SetBankForBG(GX_VRAM_B);
    GX_SetBankForOBJ(GX_VRAM_E);
    GX_SetBankForTexPltt(GX_VRAM_F);
    GX_SetBankForBGExtPltt(GX_VRAM_G);
    GX_SetBankForSubBG(GX_VRAM_C);
    GX_SetBankForSubOBJ(GX_VRAM_D);
    GX_SetBankForSubBGExtPltt(GX_VRAM_H);
    GX_SetBankForSubOBJExtPltt(GX_VRAM_I);
    G3X_Unk1(TRUE);
    G3X_AlphaBlend(TRUE);
    G3X_AntiAlias(TRUE);
    G3X_SetClearColor(0, 0, 0x7fff, 0x3f, 0);
    REG_GFX_FIFO_VIEWPORT     = 0xbfff0000;
    REG_GFX_FIFO_SWAP_BUFFERS = 0;

    G3i_OrthoW_(0, 0xc0000, 0, 0x100000, -0x400000, 0x400000, 0x400000, 1, 0);
    Vec unk_14 = {0, 0, 0};
    Vec unk_20 = Launcher_CameraUp;
    Vec unk_2C = Launcher_CameraTarget;
    G3i_LookAt(&unk_14, &unk_20, &unk_2C, 1, 0);
    REG_GFX_FIFO_MATRIX_STORE = 0;

    g_DisplaySettings.controls[DISPLAY_MAIN].objTileMode = GX_OBJTILEMODE_1D_128K;
    g_DisplaySettings.controls[DISPLAY_MAIN].objBmpMode  = GX_OBJBMPMODE_1D_128K;
    g_DisplaySettings.controls[DISPLAY_SUB].objTileMode  = GX_OBJTILEMODE_1D_64K;
    g_DisplaySettings.controls[DISPLAY_SUB].objBmpMode   = GX_OBJBMPMODE_1D_128K;

    OamMgr_InitEngine(0, DISPLAY_MAIN);
    OamMgr_InitEngine(0, DISPLAY_SUB);
    MI_CpuFill(0, (void*)0x6800000, 0xa4000);
    OamMgr_ResetAndCommit();
    Color_CopyRange(g_PaletteBuffers[DISPLAY_MAIN].bg, data_0205a124.data, 0, 0x200, TRUE);
    Color_CopyRange(g_PaletteBuffers[DISPLAY_SUB].bg, data_0205a124.data, 0, 0x200, TRUE);
}

void Launcher_VBlank(void) {
    if (SystemStatusFlags.vblank != FALSE) {
        Display_Commit();
        DMA_Flush();
        OamMgr_Commit();
        DC_PurgeRange(g_PaletteBuffers[DISPLAY_MAIN].bg, 0x400);
        GX_LoadBgPltt(g_PaletteBuffers[DISPLAY_MAIN].bg, 0, 0x200);
        GX_LoadObjPltt(g_PaletteBuffers[DISPLAY_MAIN].obj, 0, 0x200);
        DC_PurgeRange(g_PaletteBuffers[DISPLAY_SUB].bg, 0x400);
        GXs_LoadBgPltt(g_PaletteBuffers[DISPLAY_SUB].bg, 0, 0x200);
        GXs_LoadObjPltt(g_PaletteBuffers[DISPLAY_SUB].obj, 0, 0x200);
    }
}

void Launcher_RegisterVBlank(void) {
    Launcher_ResetDisplay();
    Interrupts_RegisterVBlankCallback(Launcher_VBlank, TRUE);
}

void Launcher_UnregisterVBlank(void) {
    Launcher_ResetDisplay();
    Interrupts_RegisterVBlankCallback(NULL, TRUE);
}

void Launcher_FadeOut(void* arg) {
    EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x800);
    if (EasyFade_IsFading() == FALSE) {
        DebugOvlDisp_Pop();
    }
}

void Launcher_FadeIn(void* arg) {
    EasyFade_FadeBothDisplays(FADER_LINEAR, -32, 0x800);
    if (EasyFade_IsFading() == FALSE) {
        DebugOvlDisp_Pop();
    }
}

// Nonmatching: register allocation of the touched cell and option loop counters
void Launcher_HandleTouch(void* arg) {
    DebugLauncherState* state = arg;
    TouchCoord          touch;
    s32                 cell;

    TouchInput_GetCoord(&touch);

    // Touching the start button launches the selected option
    if (TouchInput_WasTouchPressed() == TRUE && touch.y >= 64) {
        s32 cell = ((touch.y - 64) >> 5) * 8 + (touch.x >> 5);
        if (cell == 15 && state->selectedCategoryIndex >= 0 && state->selectedOptionIndex >= 0) {
            DebugOvlDisp_Pop();
            const DebugLauncherOption* option = &Categories[state->selectedCategoryIndex].options[state->selectedOptionIndex];
            state->overlay                    = option->overlayId;
            state->overlayCB                  = option->overlayCB;
            return;
        }
    }

    if (TouchInput_IsTouchActive() != TRUE) {
        return;
    }

    // Top screen rows hold the categories, the rows below them the selected category's options
    if (touch.y < 64) {
        cell = (touch.y >> 5) * 8 + (touch.x >> 5);
        if (cell >= state->unk_1C || cell == state->selectedCategoryIndex) {
            return;
        }
        if (state->selectedCategoryIndex >= 0) {
            Launcher_SetIconHighlight(EasyTask_GetTaskData(&state->taskPool, state->unk_24[state->selectedCategoryIndex]),
                                      FALSE);
        }
        Launcher_SetIconHighlight(EasyTask_GetTaskData(&state->taskPool, state->unk_24[cell]), TRUE);

        for (u32 i = 0; i < 24; i++) {
            if (state->unk_6C[i] != 0xFFFFFFFF) {
                Launcher_ActivateIcon(EasyTask_GetTaskData(&state->taskPool, state->unk_6C[i]));
                state->unk_6C[i] = 0xFFFFFFFF;
            }
        }

        if (Categories[cell].options != NULL) {
            s32 count = 0;

            if (Categories[cell].options[0].unk_00 > 0) {
                const DebugLauncherOption*   option;
                const DebugLauncherCategory* category = &Categories[cell];
                option                                = category->options;

                do {
                    LauncherIcon_Args args;
                    args.dataType = state->unk_14;
                    args.unk_4    = option->unk_00;
                    args.unk_8    = (count & 7) * 32;
                    args.unk_C    = (count >> 3) * 32 + 64;
                    option++;
                    state->unk_6C[count] = EasyTask_CreateTask(&state->taskPool, &Tsk_LauncherIcon, NULL, 0, NULL, &args);
                    count++;
                } while (category->options[count].unk_00 > 0);
            }
            state->unk_64 = count;
        }

        func_02010b84(&state->bgTexts[0].text, 0, 128, 256, 16);
        Text_RenderToScreen(&state->bgTexts[0].text, 8, 128, Categories[cell].creator);
        Text_RenderToScreen(&state->bgTexts[0].text, 8, 136, Categories[cell].description);
        state->selectedCategoryIndex = cell;
        state->selectedOptionIndex   = -1;
        func_02010b84(&state->bgTexts[1].text, 0, 96, 256, 32);
        return;
    }

    cell = ((touch.y - 64) >> 5) * 8 + (touch.x >> 5);
    if (cell >= state->unk_64 || cell == state->selectedOptionIndex) {
        return;
    }
    if (state->selectedOptionIndex >= 0) {
        Launcher_SetIconHighlight(EasyTask_GetTaskData(&state->taskPool, state->unk_6C[state->selectedOptionIndex]), FALSE);
    }
    Launcher_SetIconHighlight(EasyTask_GetTaskData(&state->taskPool, state->unk_6C[cell]), TRUE);
    func_02010b84(&state->bgTexts[0].text, 0, 152, 256, 32);
    Text_RenderToScreen(&state->bgTexts[0].text, 8, 152, Categories[state->selectedCategoryIndex].options[cell].function);
    Text_RenderToScreen(&state->bgTexts[0].text, 8, 160, Categories[state->selectedCategoryIndex].options[cell].description);
    state->selectedOptionIndex = cell;
}

void Launcher_ReleaseListNode(EasyListNode* list, BOOL unk_r1) {
    if (unk_r1 == TRUE) {
        switch (list->priority) {
            case 0:
                ResourceMgr_SetActiveManagers(list->data);
                return;
            case 1:
                DatMgr_ClearSlot(list->data);
                return;
            case 2:
                DatMgr_ReleaseData(list->data);
                return;
            case 3:
                EasyTask_DestroyPool(list->data);
                return;
            case 4:
                BgText_Free(list->data);
                return;
        }
    }
}

// Nonmatching: the two sub layer stores are merged into one, plus minor scheduling
void Launcher_InitState(DebugLauncherState* state) {
    state->active                = FALSE;
    state->unk_1C                = 0;
    state->selectedCategoryIndex = -1;
    state->unk_64                = 0;
    state->selectedOptionIndex   = -1;
    for (u32 i = 0; i < 0x18; i++) {
        state->unk_6C[i] = 0xFFFFFFFF;
    }
    Launcher_RegisterVBlank();
    g_DisplaySettings.controls[DISPLAY_MAIN].brightness = -16;
    g_DisplaySettings.controls[DISPLAY_SUB].brightness  = -16;
    Display_CommitSynced();
    g_DisplaySettings.unk_000 = 0;
    REG_POWER_CNT &= ~0x8000;

    g_DisplaySettings.controls[DISPLAY_MAIN].dispMode  = GX_DISPMODE_GRAPHICS;
    g_DisplaySettings.controls[DISPLAY_MAIN].bgMode    = GX_BGMODE_0;
    g_DisplaySettings.controls[DISPLAY_MAIN].dimension = GX2D3D_MODE_2D;
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX2D3D_MODE_2D);

    Display_InitMainBG0(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 0, 1, 1, 0x2004);
    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 1, 4, 1, 0x2110);
    Display_InitMainBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 0, 1, 1, 0x4);
    Display_InitMainBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 0, 1, 1, 0x4);

    g_DisplaySettings.engineState[0].bgSettings[0].priority = 0;
    g_DisplaySettings.engineState[0].bgSettings[1].priority = 1;
    g_DisplaySettings.engineState[0].bgSettings[2].priority = 2;
    g_DisplaySettings.engineState[0].bgSettings[3].priority = 3;

    g_DisplaySettings.engineState[0].bgSettings[0].mosaic = 0;
    g_DisplaySettings.engineState[0].bgSettings[1].mosaic = 0;
    g_DisplaySettings.engineState[0].bgSettings[2].mosaic = 0;
    g_DisplaySettings.engineState[0].bgSettings[3].mosaic = 0;

    Display_SetMainLayers(LAYER_BG0 | LAYER_BG1 | LAYER_OBJ);

    g_DisplaySettings.controls[DISPLAY_SUB].bgMode = GX_BGMODE_0;
    GXs_SetGraphicsMode(GX_BGMODE_0);

    Display_InitSubBG0(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 0, 1, 0, 0x4);
    Display_InitSubBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 1, 4, 0, 0x110);
    Display_InitSubBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 0, 1, 1, 0x4);
    Display_InitSubBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 0, 1, 1, 0x4);

    g_DisplaySettings.engineState[1].bgSettings[0].priority = 0;
    g_DisplaySettings.engineState[1].bgSettings[1].priority = 1;
    g_DisplaySettings.engineState[1].bgSettings[2].priority = 2;
    g_DisplaySettings.engineState[1].bgSettings[3].priority = 3;

    g_DisplaySettings.engineState[1].bgSettings[0].mosaic = 0;
    g_DisplaySettings.engineState[1].bgSettings[1].mosaic = 0;
    g_DisplaySettings.engineState[1].bgSettings[2].mosaic = 0;
    g_DisplaySettings.engineState[1].bgSettings[3].mosaic = 0;

    g_DisplaySettings.controls[DISPLAY_SUB].layers = g_DisplaySettings.controls[DISPLAY_SUB].layers | LAYER_BG2;

    Display_SetSubLayers(LAYER_BG0 | LAYER_BG1);
    g_DisplaySettings.controls[DISPLAY_SUB].layers |= LAYER_BG2;
    TouchInput_Init();
    EasyList_Init(&state->unk_list_15F14, state->listNodes, 32, Launcher_ReleaseListNode);
    ResourceManager* resMgr = ResourceMgr_ReinitManagers(&state->unk_CC);
    state->unk_1164C        = resMgr;
    EasyList_InsertSorted(&state->unk_list_15F14, 0, resMgr);
    state->unk_14 = DatMgr_AllocateSlot();
    state->unk_18 = DatMgr_LoadPackEntry(state->unk_14, NULL, 0, &Launcher_GrpBin, 1, FALSE);
    EasyList_InsertSorted(&state->unk_list_15F14, 1, state->unk_14);
    EasyList_InsertSorted(&state->unk_list_15F14, 2, state->unk_18);
    g_PaletteBuffers[DISPLAY_MAIN].bg[0] = 31;

    void* charData   = Data_GetPackEntryData(state->unk_18, 1);
    void* screenData = Data_GetPackEntryData(state->unk_18, 2);
    void* palData    = Data_GetPackEntryData(state->unk_18, 3);

    BgResMgr_AllocScreen(g_BgResourceManagers[DISPLAY_MAIN], screenData,
                         g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[0].screenBase,
                         g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[0].screenSizeText);
    BgResMgr_AllocScreen(g_BgResourceManagers[DISPLAY_MAIN], screenData,
                         g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[1].screenBase,
                         g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[1].screenSizeText);
    u32 charSize = (*(u32*)charData & ~0xFF) >> 8;
    if ((*(u8*)charData & 0xF0) == 0) {
        charSize -= 4;
    }
    BgResMgr_AllocChar32(g_BgResourceManagers[DISPLAY_MAIN], charData,
                         g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[1].charBase, 0, charSize);
    PaletteResource* palette = PaletteMgr_AllocPalette(g_PaletteManagers[DISPLAY_MAIN], palData, 0, 0, 1);
    PaletteMgr_SetProcess(g_PaletteManagers[DISPLAY_MAIN], palette, 0, 5, 32, NULL);
    PaletteMgr_SetColorBias(g_PaletteManagers[DISPLAY_MAIN], palette, 0, -8);

    g_PaletteBuffers[DISPLAY_SUB].bg[0] = 31;

    charData   = Data_GetPackEntryData(state->unk_18, 1);
    screenData = Data_GetPackEntryData(state->unk_18, 2);
    palData    = Data_GetPackEntryData(state->unk_18, 3);

    BgResMgr_AllocScreen(g_BgResourceManagers[DISPLAY_SUB], screenData,
                         g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[0].screenBase,
                         g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[0].screenSizeText);
    BgResMgr_AllocScreen(g_BgResourceManagers[DISPLAY_SUB], screenData,
                         g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[1].screenBase,
                         g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[1].screenSizeText);
    charSize = (*(u32*)charData & ~0xFF) >> 8;
    if ((*(u8*)charData & 0xF0) == 0) {
        charSize -= 4;
    }
    BgResMgr_AllocChar32(g_BgResourceManagers[DISPLAY_SUB], charData,
                         g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[1].charBase, 0, charSize);
    PaletteMgr_AllocPalette(g_PaletteManagers[DISPLAY_SUB], palData, 0, 0, 1);

    Mem_InitializeHeap(&state->taskHeap, state->taskHeapBuffer, sizeof(state->taskHeapBuffer));
    EasyTask_InitializePool(&state->taskPool, &state->taskHeap, 64, NULL, NULL);
    EasyList_InsertSorted(&state->unk_list_15F14, 3, &state->taskPool);

    UnkStruct_usedby_02025b68 textArgs;
    textArgs.unk_00 = 0;
    textArgs.unk_04 = 0;
    textArgs.unk_08 = state->unk_14;
    textArgs.unk_0C = (s32)data_0205c9b0;
    textArgs.unk_10 = 0;
    textArgs.unk_14 = NULL;
    textArgs.unk_18 = 0;
    textArgs.unk_1A = 0;
    textArgs.unk_1C = 32;
    textArgs.unk_1E = 24;
    BgText_Init(&state->bgTexts[0], &textArgs);
    textArgs.unk_00 = 1;
    BgText_Init(&state->bgTexts[1], &textArgs);
    EasyList_InsertSorted(&state->unk_list_15F14, 4, &state->bgTexts[0]);
    EasyList_InsertSorted(&state->unk_list_15F14, 4, &state->bgTexts[1]);
    Text_RenderToScreen(&state->bgTexts[0].text, 8, 184, "ee071219a");

    DebugOvlDisp_Init();
    DebugOvlDisp_Push(Launcher_FadeIn, state, 0);
    DebugOvlDisp_Push(Launcher_HandleTouch, state, 0);
    DebugOvlDisp_Push(Launcher_FadeOut, state, 0);
}

/*Not implemented: Unclear stack frame */
void Launcher_CreateIcons(DebugLauncherState* state) {
    LauncherIcon_Args args;
    s32               i;

    EasyTask_CreateTask(&state->taskPool, &Task_EasyFade, NULL, 0, NULL, NULL);

    // One icon per category, eight to a row
    i = 0;
    do {
        args.unk_4       = Categories[i].unk_00;
        args.unk_8       = (i & 7) * 32;
        args.unk_C       = (i >> 3) * 32;
        state->unk_24[i] = EasyTask_CreateTask(&state->taskPool, &Tsk_LauncherIcon, NULL, 0, NULL, &args);
        i++;
    } while (Categories[i].unk_00 > 0);
    state->unk_1C = i;

    // Start button
    args.unk_4    = 38;
    args.unk_8    = 224;
    args.unk_C    = 96;
    state->unk_60 = EasyTask_CreateTask(&state->taskPool, &Tsk_LauncherIcon, NULL, 0, NULL, &args);
}

static inline BOOL Launcher_IsListEmpty(EasyList* list) {
    BOOL empty = FALSE;

    if (list->headSentinel.next == NULL) {
        empty = TRUE;
    }
    return empty;
}

void Launcher_Destroy(DebugLauncherState* state) {
    if (state != NULL) {
        while (Launcher_IsListEmpty(&state->unk_list_15F14) == FALSE) {
            if (state->unk_list_15F14.tailSentinel.prev != NULL) {
                EasyList_RemoveNode(&state->unk_list_15F14, state->unk_list_15F14.tailSentinel.prev);
            }
        }
        Launcher_UnregisterVBlank();
        Mem_Free(&gDebugHeap, state);
        MainOvlDisp_SetCbArg(NULL);
    }
}

void Launcher_Update(DebugLauncherState* state) {
    state->buttonState = InputStatus.buttonState;

    TouchInput_Update();
    OamMgr_Reset(&g_OamMgr[DISPLAY_MAIN], 0, 0);
    OamMgr_Reset(&g_OamMgr[DISPLAY_SUB], 0, 0);
    OamMgr_ResetCommandQueues(&g_OamMgr[DISPLAY_MAIN]);
    OamMgr_ResetCommandQueues(&g_OamMgr[DISPLAY_SUB]);
    DebugOvlDisp_Run();

    if (DebugOvlDisp_IsStackAtBase() == TRUE) {
        state->active = TRUE;
    }

    if (state->active == TRUE) {
        OverlayTag tag;
        MainOvlDisp_ReplaceTop(&tag, state->overlay, state->overlayCB, NULL, 0);
    } else {
        EasyTask_UpdatePool(&state->taskPool);
        OamMgr_FlushCommands(&g_OamMgr[DISPLAY_MAIN]);
        OamMgr_FlushCommands(&g_OamMgr[DISPLAY_SUB]);
        PaletteMgr_Flush(g_PaletteManagers[DISPLAY_MAIN], NULL);
        PaletteMgr_Flush(g_PaletteManagers[DISPLAY_SUB], NULL);
    }
}

void Launcher_Init(DebugLauncherState* state) {
    if (state == NULL) {
        const char* seq = Sequence;
        state           = Mem_AllocHeapTail(&gDebugHeap, sizeof(DebugLauncherState));
        Mem_SetSequence(&gDebugHeap, state, seq);
        MainOvlDisp_SetCbArg(state);
    }

    MI_CpuFill(0, state, Mem_GetBlockSize(&gDebugHeap, state));
    Launcher_InitState(state);
    Launcher_CreateIcons(state);
    MainOvlDisp_NextProcessStage();
}

static const OverlayProcess OvlProc_DebugLauncher = {
    .init = Launcher_Init,
    .main = Launcher_Update,
    .exit = Launcher_Destroy,
};

// Overlay Init function
void ProcessOverlay_Launcher(DebugLauncherState* state) {
    s32 stage = MainOvlDisp_GetProcessStage();
    if (stage == PROCESS_STAGE_EXIT) {
        Launcher_Destroy(state);
    } else {
        OvlProc_DebugLauncher.funcs[stage](state);
    }
}

void Launcher_SetIconHighlight(u16* unkptr, BOOL param_2) {
    *(unkptr + 0x0D) = (param_2 == TRUE) ? ((*(unkptr + 0x0D) & ~0xf000) | 0x1000) : (*(unkptr + 0x0D) & ~0xf000);
}

void Launcher_ActivateIcon(DebugLauncherState* state) {
    state->active = TRUE;
}
