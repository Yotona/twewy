#include "Interface/Screen/OpenEnd.h"
#include "Display.h"
#include "Engine/ColorTables.h"
#include "Engine/Core/Interrupts.h"
#include "Engine/Core/OamMgr.h"
#include "Engine/Core/System.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/IO/Input.h"
#include "Engine/IO/TouchInput.h"
#include "Engine/Overlay/OverlayDispatcher.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Sound/CriSndMgr.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "Save/Savefile.h"
#include "SpriteMgr.h"
#include "common_data.h"
#include <nitro/reg.h>

#ifdef REGION_USA
    #define OPENEND_OVL_SELF 37
#else
    #define OPENEND_OVL_SELF 36
#endif

const BinIdentifier OpenEnd_FileList[] = {
    {OPENEND_OVL_SELF,          "Apl_Mor/Grp_Title.bin"},
    {OPENEND_OVL_SELF,        "Apl_Mor/COPY_RG_SE.nbfc"}, //"Square Enix"
    {OPENEND_OVL_SELF,        "Apl_Mor/COPY_RG_SE.nbfp"},
    {OPENEND_OVL_SELF,        "Apl_Mor/COPY_RG_SE.nbfs"},
    {OPENEND_OVL_SELF,        "Apl_Mor/COPY_UG_JP.nbfc"}, //"Jupiter"
    {OPENEND_OVL_SELF,        "Apl_Mor/COPY_UG_JP.nbfp"},
    {OPENEND_OVL_SELF,        "Apl_Mor/COPY_UG_JP.nbfs"},
#ifdef REGION_USA
    {OPENEND_OVL_SELF,     "Apl_Mor/N_COPY_RG_NIN.nbfc"}, //"LICENSED BY NINTENDO"
    {OPENEND_OVL_SELF,     "Apl_Mor/N_COPY_RG_NIN.nbfp"},
    {OPENEND_OVL_SELF,     "Apl_Mor/N_COPY_RG_NIN.nbfs"},
#endif
    {OPENEND_OVL_SELF,       "Apl_Mor/COPY_UG_CRI.nbfc"}, // "CRIWARE (Technology by ADX, SofDec)"
    {OPENEND_OVL_SELF,       "Apl_Mor/COPY_UG_CRI.nbfp"},
    {OPENEND_OVL_SELF,       "Apl_Mor/COPY_UG_CRI.nbfs"},
    {OPENEND_OVL_SELF,      "Apl_Mor/OpeningBG_RG.nbfc"}, // Title screen (Main display)
    {OPENEND_OVL_SELF,      "Apl_Mor/OpeningBG_RG.nbfp"},
    {OPENEND_OVL_SELF,      "Apl_Mor/OpeningBG_RG.nbfs"},
    {OPENEND_OVL_SELF, "Apl_Mor/OpeningBG_UGstart.nbfc"}, // Title screen (Sub display)
    {OPENEND_OVL_SELF, "Apl_Mor/OpeningBG_UGstart.nbfp"},
    {OPENEND_OVL_SELF, "Apl_Mor/OpeningBG_UGstart.nbfs"},
};

#ifdef REGION_USA
TaskPool*     g_taskPool;
OpenEndState* g_OpenEndstate;
#else
OpenEndState* g_OpenEndstate;
TaskPool*     g_taskPool;
#endif
s32 flag_screenTouched;

// Indexed by whether the title screen has been shown before.
static const s32 OpenEnd_FadeBrightness[2] = {-16, -16};
static const s32 OpenEnd_FadeRates[2]      = {0x333, 0x800};

/** @brief Function pointer type for OpenEnd screen lifecycle callbacks. */
typedef void (*OpenEndFunc)(OpenEndState*);

const OpenEndFunc screenFunctions[2][3] = {
    {OpenEnd_IntroScreen_Init, OpenEnd_IntroScreen_Update, OpenEnd_IntroScreen_Destroy},
    {OpenEnd_TitleScreen_Init, OpenEnd_TitleScreen_Update, OpenEnd_TitleScreen_Destroy}
};

typedef enum {
    BADGE_NEWGAME,
    BADGE_CONTINUE,
} BadgeIndex;

extern SpriteAnimation g_BadgeAnim;

/*Nonmatching: Regswaps, Opcode reorder*/
void OpenEnd_InitHardware(void) {
    Interrupts_Init();
    HBlank_Init();
    DMA_Init(0x100);
    Interrupts_ForceVBlank();
    GX_Init();
    g_PaletteBuffers[DISPLAY_MAIN].bg[0] = 0;
    g_PaletteBuffers[DISPLAY_SUB].bg[0]  = 0;
    GXx_SetMasterBrightness(&REG_MASTER_BRIGHT, 0 - 0x10);
    GXx_SetMasterBrightness(&REG_MASTER_BRIGHT_SUB, ~0xf);
    GX_DispOn();
    REG_DISPCNT_SUB |= 0x10000;
    Display_Init();
    GX_DisableBankForLCDC();
    GX_SetBankForLCDC(0x1FF);
    GX_SetBankForBG(0x1);
    GX_SetBankForOBJ(0x2);
    GX_SetBankForBGExtPltt(0x10);
    GX_SetBankForSubBG(0x4);
    GX_SetBankForSubOBJ(0x8);
    GX_SetBankForSubBGExtPltt(0x80);
    g_DisplaySettings.unk_000 = 0;
    REG_POWER_CNT &= ~0x8000;
    g_DisplaySettings.controls[DISPLAY_MAIN].dispMode  = GX_DISPMODE_GRAPHICS;
    g_DisplaySettings.controls[DISPLAY_MAIN].bgMode    = GX_BGMODE_0;
    g_DisplaySettings.controls[DISPLAY_MAIN].dimension = GX2D3D_MODE_2D;
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX2D3D_MODE_2D);

    Display_InitMainBG0(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_256, 0, 2, 0, 0x88);
    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_256, 2, 4, 0, 0x290);

    Display_SetMainLayers(LAYER_BG0 | LAYER_OBJ);
    g_DisplaySettings.controls[DISPLAY_SUB].bgMode = GX_BGMODE_0;

    GXs_SetGraphicsMode(0);

    Display_InitSubBG0(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_256, 0, 2, 0, 0x88);
#ifdef REGION_USA
    Display_InitSubBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_256, 2, 4, 0, 0x290);
#endif

    Display_SetSubLayers(LAYER_BG0 | LAYER_OBJ);
    g_DisplaySettings.controls[DISPLAY_MAIN].objTileMode = GX_OBJTILEMODE_1D_128K;
    g_DisplaySettings.controls[DISPLAY_SUB].objTileMode  = GX_OBJTILEMODE_1D_128K;

    OamMgr_InitEngine(0, DISPLAY_MAIN);
    OamMgr_InitEngine(0, DISPLAY_SUB);
    MI_CpuFill(0x0, 0x6800000, 0xa4000);
    MI_CpuFill(0x0, 0x6000000, 0x80000);
    MI_CpuFill(0x0, 0x6200000, 0x20000);
    MI_CpuFill(0x0, 0x6400000, 0x40000);
    MI_CpuFill(0x0, 0x6600000, 0x20000);
    OamMgr_Init();
    OamMgr_ResetCommandQueues(&g_OamMgr[0]);
    OamMgr_ResetCommandQueues(&g_OamMgr[1]);
    Color_CopyRange(g_PaletteBuffers[DISPLAY_MAIN].bg, data_0205a124.data, 0x0, 0x200, 1);
    Color_CopyRange(g_PaletteBuffers[DISPLAY_SUB].bg, data_0205a124.data, 0x0, 0x200, 1);
}

void OpenEnd_VBlankHandler(void) {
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

void OpenEnd_InitWithVBlank(void) {
    OpenEnd_InitHardware();
    Interrupts_RegisterVBlankCallback(OpenEnd_VBlankHandler, TRUE);
}

void OpenEnd_ReleaseVBlank(void) {
    Interrupts_RegisterVBlankCallback(NULL, TRUE);
}

// Load/Use .nbfs file
void OpenEnd_LoadScreenSpriteData(s32 r0, s32 r1, void* buffer, s32 r3, s32 dataSize) {
    if (r0 == 0) {
        if (r1 == 0) {
            func_020373c0(buffer, r3, dataSize);
        }
        if (r1 == 1) {
            func_02037480(buffer, r3, dataSize);
        }
        if (r1 == 2) {
            func_02037540(buffer, r3, dataSize);
        }
        if (r1 == 3) {
            func_02037600(buffer, r3, dataSize);
        }
    }
    if (r0 != 1) {
        return;
    }
    if (r1 == 0) {
        func_02037420(buffer, r3, dataSize);
    }
    if (r1 == 1) {
        func_020374e0(buffer, r3, dataSize);
    }
    if (r1 == 2) {
        func_020375a0(buffer, r3, dataSize);
    }
    if (r1 != 3) {
        return;
    }
    func_02037660(buffer, r3, dataSize);
}

// Load/Use .nbfc file
void OpenEnd_LoadScreenCharacterData(s32 r0, s32 r1, void* buffer, s32 r3, s32 dataSize) {
    if (r0 == 0) {
        if (r1 == 0) {
            func_020376c0(buffer, r3, dataSize);
        }
        if (r1 == 1) {
            func_02037780(buffer, r3, dataSize);
        }
        if (r1 == 2) {
            func_02037840(buffer, r3, dataSize);
        }
        if (r1 == 3) {
            func_02037900(buffer, r3, dataSize);
        }
    }
    if (r0 != 1) {
        return;
    }
    if (r1 == 0) {
        func_02037720(buffer, r3, dataSize);
    }
    if (r1 == 1) {
        func_020377e0(buffer, r3, dataSize);
    }
    if (r1 == 2) {
        func_020378a0(buffer, r3, dataSize);
    }
    if (r1 != 3) {
        return;
    }
    func_02037960(buffer, r3, dataSize);
}

// Load/Use .nbfp file
void OpenEnd_LoadScreenPaletteData(s32 r0, void* buffer, s32 r2, s32 dataSize) {
    if (r0 == 0) {
        GX_BeginLoadBgExtPltt();
        GX_LoadBgExtPltt(buffer, r2, dataSize);
        GX_EndLoadBgExtPltt();
    }
    if (r0 != 1) {
        return;
    }
    func_02037c10();                     // GX_BeginLoadBgExtPltt() but for sub display?
    func_02037c28(buffer, r2, dataSize); // GX_LoadBgExtPltt() but for sub display?
    func_02037c8c();                     // GX_EndLoadBgExtPltt() but for sub display?
    return;
}

void OpenEnd_LoadScreenAssets(OpenEndState* state, s32 r1, s32 r2, s32 screenIndex) {
    for (s32 idx = 0; idx < 3; idx++) {
        state->dataList[idx] = DatMgr_LoadRawData(state->dataType, 0, 0, &OpenEnd_FileList[(screenIndex * 3) + 1 + idx]);
    }
    DC_PurgeAll();
    OpenEnd_LoadScreenSpriteData(r1, r2, state->dataList[2]->buffer, 0, state->dataList[2]->dataSize);
    OpenEnd_LoadScreenCharacterData(r1, r2, state->dataList[0]->buffer, 0, state->dataList[0]->dataSize);
    OpenEnd_LoadScreenPaletteData(r1, state->dataList[1]->buffer, r2 << 0xd, state->dataList[1]->dataSize);
    for (s32 idx = 0; idx < 3; idx++) {
        DatMgr_ReleaseData(state->dataList[idx]);
    }
}

void OpenEnd_FadeToBlack(OpenEndState* state) {
    EasyFade_FadeBothDisplays(FADER_LINEAR, 0, state->fadeRate);
    if (EasyFade_IsFading() == 0) {
        DebugOvlDisp_Pop();
    }
}

void OpenEnd_FadeFromBlack(OpenEndState* state) {
    EasyFade_FadeBothDisplays(FADER_LINEAR, state->fadeBrightness, state->fadeRate);
    if (EasyFade_IsFading() == 0) {
        DebugOvlDisp_Pop();
    }
}

void OpenEnd_ValidateSaveData(OpenEndState* state) {
    if (state->isSaveValid != 0)
        return;
    s32 saveStatus     = Savefile_ValidateAllSlots();
    state->unk_11A38   = saveStatus;
    state->isSaveValid = 1;
#ifdef REGION_USA
    state->unk_11A40 = 0;
#endif
    if (saveStatus == 0) {
        if ((gSaveData.unk_1AB6 & 1) != FALSE) {
            state->isThereExistingSaveData = 1;
        }
        return;
    } else if (saveStatus != 1) {
        state->unk_11A48 = 1;
        return;
    }
    Savefile_ResetIOPipeline();
    state->unk_11A40 = 1;
}

#ifndef REGION_USA
// Runs the save pipeline started by OpenEnd_ValidateSaveData until it finishes.
static void OpenEnd_StepSavePipeline(OpenEndState* state) {
    if (state->unk_11A40 == 0) {
        return;
    }
    state->unk_11A40 = Savefile_RunSavePipelineStep() == 0;
}
#endif

void OpenEnd_IntroScreen_Init(OpenEndState* state) {
    OpenEnd_ValidateSaveData(state);
#ifdef REGION_USA
    OpenEnd_LoadScreenAssets(state, 1, 0, 0); // RG_SE
    OpenEnd_LoadScreenAssets(state, 0, 0, 1); // UG_JP
    OpenEnd_LoadScreenAssets(state, 1, 1, 2); // RG_NIN
    OpenEnd_LoadScreenAssets(state, 0, 1, 3); // UG_CRI
#else
    OpenEnd_LoadScreenAssets(state, 1, 0, 0); // RG_SE
    OpenEnd_LoadScreenAssets(state, 0, 0, 1); // UG_JP
    OpenEnd_LoadScreenAssets(state, 0, 1, 2); // UG_CRI
#endif
    state->introFrameCount = 0;
    state->fadeBrightness  = OpenEnd_FadeBrightness[gSaveData.titleSeen];
    state->fadeRate        = OpenEnd_FadeRates[gSaveData.titleSeen];
    DebugOvlDisp_Pop();
}

void OpenEnd_IntroScreen_Update(OpenEndState* state) {
#ifndef REGION_USA
    OpenEnd_StepSavePipeline(state);
#endif
    switch (state->sequenceStep) {
        case 0:
            if (state->introFrameCount > 120) {
                state->introFrameCount = 0;
                state->sequenceStep++;
                break;
            }
            state->introFrameCount++;
            break;
        case 1:
            EasyFade_FadeMainDisplay(FADER_LINEAR, -16, 0x333);
#ifdef REGION_USA
            EasyFade_FadeSubDisplay(FADER_LINEAR, -16, 0x333);
#endif
            if (EasyFade_IsFading() != 0)
                break;
            state->introFrameCount = 0;
            state->sequenceStep++;
            break;
        case 2:
            if (state->introFrameCount == 0) {
                g_DisplaySettings.controls[DISPLAY_MAIN].layers = g_DisplaySettings.controls[DISPLAY_MAIN].layers & ~0x1 | 0x2;
#ifdef REGION_USA
                g_DisplaySettings.controls[DISPLAY_SUB].layers = g_DisplaySettings.controls[DISPLAY_SUB].layers & ~0x1 | 0x2;
#endif
            }
            EasyFade_FadeMainDisplay(FADER_LINEAR, 0, 0x333);
#ifdef REGION_USA
            EasyFade_FadeSubDisplay(FADER_LINEAR, 0, 0x333);
#endif
            if (EasyFade_IsFading() == 0) {
                state->introFrameCount = 0;
                state->sequenceStep++;
                break;
            }
            state->introFrameCount++;
            break;
        case 3:
            if (state->introFrameCount > 120) {
                DebugOvlDisp_Pop();
                break;
            }
            state->introFrameCount++;
            break;
    }
}

extern void ProcessOverlay_OtosuMenu_DataInitialize(void* r0);
void        OpenEnd_IntroScreen_Destroy(OpenEndState* state) {
#ifdef REGION_USA
    OverlayTag tag;
    gSaveData.titleSeen = TRUE;
    if (state->unk_11A40 != 0) {
        MainOvlDisp_ReplaceTop(&tag, &OVERLAY_2_ID, ProcessOverlay_OtosuMenu_DataInitialize, NULL, 0);
    } else {
        OpenEnd_PlayScreenSequence(state);
    }
#else
    gSaveData.titleSeen = TRUE;
    OpenEnd_PlayScreenSequence(state);
#endif
}

/*Nonmatching: regswap */
extern void ProcessOverlay_OtosuMenu_DataCorrupted(void* state);
extern void ProcessOverlay_OtosuMenu_DataLoadFailure(void* state);
void        OpenEnd_TitleScreen_Init(OpenEndState* state) {
    OverlayTag tag, tag2;
    OpenEnd_ValidateSaveData(state);
    if (state->unk_11A48 != 0) {
        if (state->unk_11A38 == 2) {
            MainOvlDisp_ReplaceTop(&tag, &OVERLAY_2_ID, ProcessOverlay_OtosuMenu_DataLoadFailure, 0, 0);
        } else {
            MainOvlDisp_ReplaceTop(&tag2, &OVERLAY_2_ID, ProcessOverlay_OtosuMenu_DataCorrupted, 0, 0);
        }
        DebugOvlDisp_Init();
        return;
    }
#ifdef REGION_USA
    g_DisplaySettings.controls[DISPLAY_MAIN].layers = (g_DisplaySettings.controls[DISPLAY_MAIN].layers | 0x1) & ~0x2;
    g_DisplaySettings.controls[DISPLAY_SUB].layers  = (g_DisplaySettings.controls[DISPLAY_SUB].layers | 0x1) & ~0x2;
    OpenEnd_LoadScreenAssets(state, 0, 0, 5); // OpeningBG_UGstart
    OpenEnd_LoadScreenAssets(state, 1, 0, 4); // OpeningBG_RG
#else
    if (state->unk_11A40 != 0) {
        while (Savefile_RunSavePipelineStep() == 0) {
        }
    }
    g_DisplaySettings.controls[DISPLAY_MAIN].layers = (g_DisplaySettings.controls[DISPLAY_MAIN].layers | 0x1) & ~0x2;
    OpenEnd_LoadScreenAssets(state, 0, 0, 4); // OpeningBG_UGstart
    OpenEnd_LoadScreenAssets(state, 1, 0, 3); // OpeningBG_RG
#endif
    OpenEnd_CreateBadgeTask(BADGE_NEWGAME);
    if (state->isThereExistingSaveData != FALSE) {
        OpenEnd_CreateBadgeTask(BADGE_CONTINUE);
    }
#ifdef REGION_USA
    state->sequenceStep    = 0;
    state->titleFrameCount = 0;
#endif
    state->fadeBrightness  = OpenEnd_FadeBrightness[gSaveData.titleSeen]; // Regswap here
    state->fadeRate        = OpenEnd_FadeRates[gSaveData.titleSeen];      // and here
    state->alreadySelected = 0;
    CriSndMgr_PlayFile(ADX_TITLE);
    DebugOvlDisp_Pop();
}

// Nonmatching: USA schedules the sequenceStep offset load after the frame counter reset
void OpenEnd_TitleScreen_Update(OpenEndState* state) {
    TouchCoord coords;

    TouchInput_GetCoord(&coords);
#ifdef REGION_USA
    switch (state->sequenceStep) {
        case 0:
            if (state->titleFrameCount <= 648000) {
                state->titleFrameCount++;
            } else {
                CriSndMgr_Stop(ADX_TITLE);
                state->titleFrameCount = 0;
                state->sequenceStep++;
            }
            break;
        case 1:
            if (state->titleFrameCount <= 10) {
                state->titleFrameCount++;
            } else {
                CriSndMgr_PlayFile(ADX_TITLE);
                state->sequenceStep    = 0;
                state->titleFrameCount = 0;
            }
            break;
    }
#endif
    if (state->alreadySelected == FALSE)
        return;
    state->fadeBrightness = -16;
    state->fadeRate       = 0x800;
    DebugOvlDisp_Pop();
}

extern void ProcessOverlay_OtosuMenu_DataDeletion(void* r0);
extern void ProcessOverlay_FieldStart(void* r0);
void        OpenEnd_StartNewGame(OpenEndState* state) {
    OverlayTag tag, tag2;
    if (state->isThereExistingSaveData != FALSE) {
        MainOvlDisp_ReplaceTop(&tag, &OVERLAY_2_ID, ProcessOverlay_OtosuMenu_DataDeletion, NULL, 0);
    } else {
        MainOvlDisp_ReplaceTop(&tag2, &OVERLAY_30_ID, ProcessOverlay_FieldStart, NULL, 0); // Load game ?
    }
}

extern void ProcessOverlay_Result();
extern void func_ov030_020ae92c();

void OpenEnd_ContinueGame(OpenEndState* state) {

    OverlayTag tag, tag2, tag3, tag4;
    if (Savefile_Load() == 0) {
        if (Inventory_GetOwnedCount(ITEM_STICKER_SHUTDOWN) != 0) {
            gSaveData.unk_1AB4 |= 0x10;
            MainOvlDisp_ReplaceTop(&tag, &OVERLAY_44_ID, ProcessOverlay_Result, 0,
                                   0); //<-- Overlay44 -> Shutdown PP Gain screen
            return;
        }
        if ((gSaveData.unk_1AB4 & 0x2) != 0) {
            gSaveData.unk_1AB4 &= ~0x2;
            MainOvlDisp_ReplaceTop(&tag2, &OVERLAY_30_ID, ProcessOverlay_FieldStart, 0, 0); // Load game ?
            return;
        }
        MainOvlDisp_ReplaceTop(&tag3, &OVERLAY_30_ID, func_ov030_020ae92c, 0, 0); // Load game ?
        return;
    }
    MainOvlDisp_ReplaceTop(&tag4, &OVERLAY_2_ID, ProcessOverlay_OtosuMenu_DataCorrupted, 0, 0);
}

void OpenEnd_TitleScreen_Destroy(OpenEndState* state) {
    OverlayTag tag, tag2;
    state->isSaveValid = 0;
    OpenEnd_ValidateSaveData(state);
    if (state->unk_11A48 != 0) {
        if (state->unk_11A38 == 2) {
            MainOvlDisp_ReplaceTop(&tag, &OVERLAY_2_ID, ProcessOverlay_OtosuMenu_DataLoadFailure, 0, 0);
        } else {
            MainOvlDisp_ReplaceTop(&tag2, &OVERLAY_2_ID, ProcessOverlay_OtosuMenu_DataCorrupted, 0, 0);
        }
        DebugOvlDisp_Init();
        return;
    }
    CriSndMgr_Stop(ADX_TITLE);
    switch (state->selectedOption) {
        case BADGE_NEWGAME:
            OpenEnd_StartNewGame(state);
            break;
        case BADGE_CONTINUE:
            OpenEnd_ContinueGame(state);
            break;
    }
    DebugOvlDisp_Pop();
}

void OpenEnd_PlayScreenSequence(OpenEndState* state) {
    DebugOvlDisp_Init();
    DebugOvlDisp_Push((OverlayCB)screenFunctions[gSaveData.titleSeen][2], state, 0);
    DebugOvlDisp_Push((OverlayCB)OpenEnd_FadeFromBlack, state, 0);
    DebugOvlDisp_Push((OverlayCB)screenFunctions[gSaveData.titleSeen][1], state, 0);
    DebugOvlDisp_Push((OverlayCB)OpenEnd_FadeToBlack, state, 0);
    DebugOvlDisp_Push((OverlayCB)screenFunctions[gSaveData.titleSeen][0], state, 0);
}

static const char* seq_OpenEnd = "Seq_OpenEnd(void *)";
/*Nomatching: regswaps*/
void OpenEnd_Init(OpenEndState* state) {
    if (state == NULL) {
        char* SeqName = seq_OpenEnd;
        void* unk     = Mem_AllocHeapTail(&gDebugHeap, sizeof(OpenEndState));
        Mem_SetSequence(sizeof(OpenEndState), unk, SeqName);
        g_OpenEndstate = unk;
        MainOvlDisp_SetCbArg(unk);
    }
    MI_CpuFill(0, state, Mem_GetBlockSize(&gDebugHeap, state));
    OpenEnd_InitWithVBlank();
    u32 brightness = OpenEnd_FadeBrightness[gSaveData.titleSeen];
    if (OpenEnd_FadeBrightness[gSaveData.titleSeen] > 0x10) {
        brightness = 0x10;
    } else if (OpenEnd_FadeBrightness[gSaveData.titleSeen] < ~0xf) {
        brightness = ~0xF;
    }
    g_DisplaySettings.controls[DISPLAY_MAIN].brightness = brightness;
    if (OpenEnd_FadeBrightness[gSaveData.titleSeen] > 0x10) {
        brightness = 0x10;
    } else if (OpenEnd_FadeBrightness[gSaveData.titleSeen] < ~0xf) {
        brightness = ~0xF;
    }
    g_DisplaySettings.controls[DISPLAY_SUB].brightness = brightness;
    ResourceMgr_ReinitManagers(&state->unk_10);
    Input_Init(&InputStatus, 8, 1, 2);
    TouchInput_Init();
    TouchInput_Update();
    Savefile_InitNewGameDefaults();
    data_02066a58 &= ~0x8; // data_02066a58.bit_3 = 0
    state->dataType  = DatMgr_AllocateSlot();
    state->unk_11A38 = 0;
    Mem_InitializeHeap(&state->heap, &state->unk_1161C, 0x400);
    EasyTask_InitializePool(&state->taskPool, &state->heap, 0x10, 0, 0);
    g_taskPool = &state->taskPool;
    EasyTask_CreateTask(&state->taskPool, &Task_EasyFade, 0, 0, 0, 0);
    OpenEnd_PlayScreenSequence(state);
    MainOvlDisp_NextProcessStage();
}

void OpenEnd_Update(OpenEndState* state) {
    OamMgr_Reset(&g_OamMgr[0], 0, 0);
    OamMgr_Reset(&g_OamMgr[1], 0, 0);
    OamMgr_ResetCommandQueues(&g_OamMgr[0]);
    OamMgr_ResetCommandQueues(&g_OamMgr[1]);
    TouchInput_Update();
    if (TouchInput_WasTouchPressed() != 0) {
        flag_screenTouched = TRUE;
    }
    EasyTask_UpdatePool(&state->taskPool);
    DebugOvlDisp_Run();
    if (DebugOvlDisp_IsStackAtBase() != 0)
        return;
    OamMgr_FlushCommands(&g_OamMgr[0]);
    OamMgr_FlushCommands(&g_OamMgr[1]);
    PaletteMgr_Flush(g_PaletteManagers[0], 0);
    PaletteMgr_Flush(g_PaletteManagers[1], 0);
}

void OpenEnd_Destroy(OpenEndState* state) {
    if (state == NULL) {
        return;
    }
    gSaveData.titleSeen = TRUE;
    OpenEnd_ReleaseVBlank();
    DatMgr_ClearSlot(state->dataType);
    EasyTask_DestroyPool(&state->taskPool);
    Mem_Free(&gDebugHeap, state);
    MainOvlDisp_SetCbArg(NULL);
    CriSndMgr_Stop(ADX_TITLE);
}

static const OverlayProcess OvlProc_OpenEnd = {
    .init = OpenEnd_Init,
    .main = OpenEnd_Update,
    .exit = OpenEnd_Destroy,
};

void ProcessOverlay_OpenEnd(void* state) {
    u32 stage = MainOvlDisp_GetProcessStage();
    if (stage == PROCESS_STAGE_EXIT) {
        OpenEnd_Destroy(state);
    } else {
        OvlProc_OpenEnd.funcs[stage](state);
    }
}

void OpenEnd_OnButtonSelect(u32 r0) {
    if (g_OpenEndstate->alreadySelected == 0) {
        g_OpenEndstate->selectedOption  = r0;
        g_OpenEndstate->alreadySelected = 1;
        SndMgr_StartPlayingSE(SEIDX_SE_PAUSE);
    }
}
