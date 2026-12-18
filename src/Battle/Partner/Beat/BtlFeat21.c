#include "Battle/BattleRegion.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Partner/Beat.h"
#include "Battle/Tasks/BtlCutIn.h"
#include "Battle/Tasks/BtlFeat.h"
#include "Display.h"
#include "Engine/EasyTask.h"
#include "Engine/File/DatMgr.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/ScreenMapper.h"
#include "Engine/Sound/SndMgr.h"
#include "FixedPoint.h"
#include <nitro/gx/gx_bg.h>
#include <nitro/mi/cpumem.h>

/// Second fusion: an animated BG2 frame sequence over a scrolling BG3 backdrop on both
/// screens, then a volley of partner sprites.
typedef struct BtlFeat21 {
    /* 0x000 */ s32 (**stateTable)(struct BtlFeat21*);
    /* 0x004 */ u8               unk_004[0xD8 - 0x004];
    /* 0x0D8 */ Data*            palettePack;    // pack data holding the BG3 char/screen/palette entries
    /* 0x0DC */ Data*            backgroundPack;
    /* 0x0E0 */ Data*            subFrameData;   // per-step sprite sheet pair
    /* 0x0E4 */ Data*            mainFrameData;
    /* 0x0E8 */ void*            subFrameTiles;  // tile data fed to the sub-screen map
    /* 0x0EC */ void*            mainFrameTiles; // tile data fed to the main-screen map
    /* 0x0F0 */ ScreenMapEntry   mainFrameMap;
    /* 0x118 */ ScreenMapEntry   subFrameMap;
    /* 0x140 */ u8               unk_140[0x190 - 0x140];
    /* 0x190 */ BgResource*      mainFrameCharacters;
    /* 0x194 */ BgResource*      subFrameCharacters;
    /* 0x198 */ BgResource*      mainBackdropCharacters;
    /* 0x19C */ BgResource*      subBackdropCharacters;
    /* 0x1A0 */ BgResource*      mainBackdropScreen;
    /* 0x1A4 */ BgResource*      subBackdropScreen;
    /* 0x1A8 */ PaletteResource* mainPalette;
    /* 0x1AC */ PaletteResource* subPalette;
    /* 0x1B0 */ s32              backdropScrollY; // BG3 scroll offset
    /* 0x1B4 */ u8               unk_1B4[0x1C2 - 0x1B4];
    /* 0x1C2 */ u16              unk_1C2;
    /* 0x1C4 */ s16              stateIndex; // state index into stateTable
    /* 0x1C6 */ u16              stateFrame; // frame counter of the current sequence
    /* 0x1C8 */ void*            unk_1C8;
    /* 0x1CC */ void*            unk_1CC;
    /* 0x1D0 */ u16              sequenceCounter; // sequence step
    /* 0x1D2 */ u16              stepDelay;       // delay until the next step
    /* 0x1D4 */ u8               unk_1D4[0x1E4 - 0x1D4];
    /* 0x1E4 */ u16              unk_1E4;
    /* 0x1E6 */ u16              unk_1E6;
    /* 0x1E8 */ u16              unk_1E8;
    /* 0x1EA */ u8               unk_1EA[0x1EC - 0x1EA];
} BtlFeat21; // Size: 0x1EC

static s32 BtlFeat21_End(BtlFeat21* feat);
static s32 BtlFeat21_SetupDisplay(BtlFeat21* feat);
static s32 BtlFeat21_BlendBg0(BtlFeat21* feat);
static s32 BtlFeat21_LoadBg(BtlFeat21* feat);
static s32 BtlFeat21_StartFrames(BtlFeat21* feat);
static s32 BtlFeat21_PlayFrames(BtlFeat21* feat);
static s32 BtlFeat21_StartSpawns(BtlFeat21* feat);
static s32 BtlFeat21_Spawn(BtlFeat21* feat);
static s32 BtlFeat21_StartShortWait(BtlFeat21* feat);
static s32 BtlFeat21_StartLongWait(BtlFeat21* feat);
static s32 BtlFeat21_Wait(BtlFeat21* feat);
static s32 BtlFeat21_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

/// Pack entries of the sub/main BG2 frame of each step.
static const u16 BtlFeat21_FramePacks[12] = {
    17, 23, 18, 24, 19, 25, 20, 26, 21, 27, 22, 28,
};

/// Spawn parameters (screen, row, column), cycled through per spawn.
static const u16 BtlFeat21_SpawnPattern[8][3] = {
    {0, 0, 0},
    {1, 1, 0},
    {0, 1, 1},
    {1, 0, 0},
    {0, 0, 1},
    {1, 1, 1},
    {0, 1, 0},
    {1, 0, 1},
};

const TaskHandle Tsk_BtlFeat21 = {"Tsk_BtlFeat21", BtlFeat21_RunTask, sizeof(BtlFeat21)};

/// State steps: 0 = keep running, 1 = end the task, 2 = run the next state this frame.
static s32 (*BtlFeat21_States[14])(BtlFeat21*) = {
    BtlFeat21_SetupDisplay,  BtlFeat21_LoadBg,     BtlFeat21_StartFrames,    BtlFeat21_StartShortWait,
    BtlFeat21_Wait,          BtlFeat21_PlayFrames, BtlFeat21_StartSpawns,    BtlFeat21_Spawn,
    BtlFeat21_StartLongWait, BtlFeat21_Wait,       BtlFeat21_StartShortWait, BtlFeat21_Wait,
    BtlFeat21_BlendBg0,      BtlFeat21_End,
};

static void BtlFeat21_NextState(BtlFeat21* feat) {
    feat->stateIndex++;
    feat->unk_1C2 = 0;
    feat->unk_1E4 = 0;
    feat->unk_1E6 = 0;
    feat->unk_1E8 = 0;
}

static void BtlFeat21_SetStates(BtlFeat21* feat, s32 (**table)(BtlFeat21*)) {
    feat->stateTable = table;
}

static s32 BtlFeat21_End(BtlFeat21* feat) {
    return 1;
}

static s32 BtlFeat21_SetupDisplay(BtlFeat21* feat) {
    g_DisplaySettings.engineState[DISPLAY_MAIN].blendMode = 1;
    Display_SetBlendLayers(DISPLAY_MAIN, 0, 0x2F);
    g_DisplaySettings.engineState[DISPLAY_SUB].blendMode = 1;
    Display_SetBlendLayers(DISPLAY_SUB, 0, 0x2F);

    Display_InitSubBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 0, 3, 0, 0xC);
    Display_InitSubBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 2, 3, 1, 0x420C);
    Display_InitSubBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 4, 5, 1, 0x414);

    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[DISPLAY_BG0].priority = 0;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[DISPLAY_BG3].priority = 1;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[DISPLAY_BG2].priority = 2;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[DISPLAY_BG3].priority = 3;

    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[DISPLAY_BG0].mosaic = 0;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[DISPLAY_BG3].mosaic = 0;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[DISPLAY_BG2].mosaic = 0;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[DISPLAY_BG3].mosaic = 0;

    Display_SetSubLayers(LAYER_BG2 | LAYER_BG3);
    g_DisplaySettings.controls[DISPLAY_SUB].layers = (g_DisplaySettings.controls[DISPLAY_SUB].layers & ~LAYER_OBJ) | LAYER_OBJ;

    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 0, 3, 0, 0xC);
    Display_InitMainBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 2, 3, 1, 0x420C);
    Display_InitMainBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 4, 1, 1, 0x404);

    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG0].priority = 0;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG3].priority = 1;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG2].priority = 2;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG3].priority = 3;

    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG0].mosaic = 0;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG3].mosaic = 0;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG2].mosaic = 0;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG3].mosaic = 0;

    Display_SetMainLayers(LAYER_BG0 | LAYER_BG2 | LAYER_BG3 | LAYER_OBJ);

    g_DisplaySettings.controls[DISPLAY_MAIN].windows |= LAYER_BG2;
    g_DisplaySettings.engineState[DISPLAY_MAIN].windowObj            = LAYER_BG3;
    g_DisplaySettings.engineState[DISPLAY_MAIN].windowObjEffects     = 0;
    g_DisplaySettings.engineState[DISPLAY_MAIN].windowOutside        = 0x1F;
    g_DisplaySettings.engineState[DISPLAY_MAIN].windowOutsideEffects = 0;

    g_DisplaySettings.controls[DISPLAY_SUB].windows |= LAYER_BG2;
    g_DisplaySettings.engineState[DISPLAY_SUB].windowObj            = LAYER_BG3;
    g_DisplaySettings.engineState[DISPLAY_SUB].windowObjEffects     = 0;
    g_DisplaySettings.engineState[DISPLAY_SUB].windowOutside        = 0x1F;
    g_DisplaySettings.engineState[DISPLAY_SUB].windowOutsideEffects = 0;

    Display_Commit();
    func_0203aafc(3, G2_GetBG1CharPtr(), 0, 0x10000);
    func_0203aafc(3, G2S_GetBG1CharPtr(), 0, 0x10000);
    func_0203aafc(3, G2_GetBG1ScrPtr(), 0, 0x10000);
    func_0203aafc(3, G2S_GetBG1ScrPtr(), 0, 0x10000);
    BtlFeat21_NextState(feat);
    return 0;
}

static s32 BtlFeat21_BlendBg0(BtlFeat21* feat) {
    g_DisplaySettings.engineState[DISPLAY_MAIN].blendMode = 1;
    Display_SetBlendLayers(DISPLAY_MAIN, 1, 0x3E);
    Display_SetBlendCoeffs(DISPLAY_MAIN, 6, 10);
    g_DisplaySettings.engineState[DISPLAY_SUB].blendMode = 1;
    Display_SetBlendLayers(DISPLAY_SUB, 1, 0x3E);
    Display_SetBlendCoeffs(DISPLAY_SUB, 6, 10);
    BtlFeat21_NextState(feat);
    return 0;
}

static s32 BtlFeat21_LoadBg(BtlFeat21* feat) {
    feat->palettePack    = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial2_Bito, 2, 0);
    feat->backgroundPack = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial2, 1, 0);

    void* charData    = Data_GetPackEntryData(feat->backgroundPack, 3);
    void* screenData  = Data_GetPackEntryData(feat->backgroundPack, 4);
    void* paletteData = Data_GetPackEntryData(feat->palettePack, 3);

    feat->subBackdropCharacters =
        BgResMgr_AllocChar32(g_BgResourceManagers[DISPLAY_SUB], charData,
                             g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[DISPLAY_BG3].charBase, 0, 0x7B60);
    feat->subBackdropScreen =
        BgResMgr_AllocScreen(g_BgResourceManagers[DISPLAY_SUB], screenData,
                             g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[DISPLAY_BG3].screenBase,
                             g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[DISPLAY_BG3].screenSizeText);
    feat->subPalette = PaletteMgr_AllocPalette(g_PaletteManagers[DISPLAY_SUB], paletteData, 0, 0, 3);
    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_SUB], feat->subPalette);

    void* charData2   = Data_GetPackEntryData(feat->backgroundPack, 1);
    void* screenData2 = Data_GetPackEntryData(feat->backgroundPack, 2);
    Data* palettePack = feat->palettePack;
    void* paletteData2;
    if (palettePack == NULL) {
        paletteData2 = NULL;
    } else {
        PackEntry* entries = (PackEntry*)((u8*)palettePack->buffer + sizeof(PackHeader));
        paletteData2       = (u8*)entries + entries[5].offset;
    }

    feat->mainBackdropCharacters =
        BgResMgr_AllocChar32(g_BgResourceManagers[DISPLAY_MAIN], charData2,
                             g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG3].charBase, 0, 0x7B60);
    feat->mainBackdropScreen =
        BgResMgr_AllocScreen(g_BgResourceManagers[DISPLAY_MAIN], screenData2,
                             g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG3].screenBase,
                             g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG3].screenSizeText);
    feat->mainPalette = PaletteMgr_AllocPalette(g_PaletteManagers[DISPLAY_MAIN], paletteData2, 0, 0, 3);
    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_MAIN], feat->mainPalette);

    feat->subFrameCharacters =
        BgResMgr_AllocChar32(g_BgResourceManagers[DISPLAY_SUB], Data_GetPackEntryData(feat->palettePack, 1),
                             g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[DISPLAY_BG2].charBase, 0, 0x4100);
    feat->mainFrameCharacters =
        BgResMgr_AllocChar32(g_BgResourceManagers[DISPLAY_MAIN], Data_GetPackEntryData(feat->palettePack, 1),
                             g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG2].charBase, 0, 0x4100);

    feat->backdropScrollY = 0;
    EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x800);
    BtlFeat21_NextState(feat);
    return 0;
}

/// Swaps in the BG2 frames of `step`. Returns the number of steps.
static s32 BtlFeat21_LoadFrame(BtlFeat21* feat, u16 step) {
    u16 frames[12];

    frames = BtlFeat21_FramePacks;
    if (feat->subFrameData != NULL) {
        DatMgr_ReleaseData(feat->subFrameData);
    }
    if (feat->mainFrameData != NULL) {
        DatMgr_ReleaseData(feat->mainFrameData);
    }
    feat->subFrameData   = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial2_Bito, frames[step * 2], 0);
    feat->mainFrameData  = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial2_Bito, frames[step * 2 + 1], 0);
    feat->subFrameTiles  = ((BgResourceData*)feat->subFrameData->buffer)->payload;
    feat->mainFrameTiles = ((BgResourceData*)feat->mainFrameData->buffer)->payload;
    func_0200d1d8(&feat->subFrameMap, 1, 2, NULL, &feat->subFrameTiles, 1, 1);
    func_0200d1d8(&feat->mainFrameMap, 0, 2, NULL, &feat->mainFrameTiles, 1, 1);
    func_0200d858(&feat->subFrameMap, 1, 0, 0);
    func_0200d858(&feat->mainFrameMap, 1, 0, 0);
    Display_SetBGOffset(feat->subFrameMap.engineId, feat->subFrameMap.bgLayer, 0, 0);
    Display_SetBGOffset(feat->mainFrameMap.engineId, feat->mainFrameMap.bgLayer, 0, 0);
    return 6;
}

static s32 BtlFeat21_StartFrames(BtlFeat21* feat) {
    feat->sequenceCounter = 0;
    feat->stepDelay       = 3;
    BtlFeat21_NextState(feat);
    return 2;
}

static s32 BtlFeat21_PlayFrames(BtlFeat21* feat) {
    feat->stepDelay--;
    if (feat->stepDelay == 0) {
        if (feat->sequenceCounter == 0) {
            SndMgr_StartPlayingSE(SEIDX_SE_BEAT_SP_LV2_01);
        }
        s32 count       = BtlFeat21_LoadFrame(feat, feat->sequenceCounter);
        feat->stepDelay = 3;
        feat->sequenceCounter++;
        if (feat->sequenceCounter == count) {
            BtlFeat21_NextState(feat);
            return 0;
        }
    }
    return 0;
}

static s32 BtlFeat21_StartSpawns(BtlFeat21* feat) {
    feat->stateFrame = 0;
    feat->stepDelay  = 0;
    g_DisplaySettings.controls[DISPLAY_MAIN].layers |= LAYER_BG1;
    g_DisplaySettings.controls[DISPLAY_SUB].layers |= LAYER_BG1;
    Display_SetBGOffset(DISPLAY_MAIN, DISPLAY_BG1, 0, I2F(8));
    Display_SetBGOffset(DISPLAY_SUB, DISPLAY_BG1, 0, I2F(8));
    Display_Commit();
    BtlFeat21_NextState(feat);
    return 2;
}

static s32 BtlFeat21_Spawn(BtlFeat21* feat) {
    if (feat->stateFrame == 40) {
        BtlFeat21_NextState(feat);
    }
    if (feat->stepDelay != 0) {
        feat->stepDelay--;
        return 0;
    }
    s32 frames = (u32)feat->stateFrame >> 1;
    if (frames > 8) {
        frames = 8;
    }
    feat->stepDelay = (u16)(15 - (u16)frames);
    if (feat->stateFrame == 4) {
        BtlFeat_SplashEnm_Spawn(5, 25, SEIDX_SE_BEAT_SP_LV2_HIT);
        BtlFeat_SplashBg_Spawn(DISPLAY_MAIN, 2, 1, 155);
        BtlFeat_SplashBg_Spawn(DISPLAY_SUB, 2, 1, 155);
    }
    if (feat->stateFrame == 32) {
        EasyFade_FadeBothDisplays(FADER_LINEAR, 16, 0x666);
    }
    u16 spawn[8][3];
    u16 index;

    spawn = BtlFeat21_SpawnPattern;
    index = feat->stateFrame % 8;
    BtlFeat21_Multi_CreateTask(spawn[index][0], spawn[index][1], spawn[index][2], feat->stateFrame);
    feat->stateFrame++;
    return 0;
}

static s32 BtlFeat21_StartShortWait(BtlFeat21* feat) {
    feat->sequenceCounter = 10;
    BtlFeat21_NextState(feat);
    return 2;
}

static s32 BtlFeat21_StartLongWait(BtlFeat21* feat) {
    feat->sequenceCounter = 30;
    BtlFeat21_NextState(feat);
    return 2;
}

static s32 BtlFeat21_Wait(BtlFeat21* feat) {
    if (feat->sequenceCounter != 0) {
        feat->sequenceCounter--;
    } else {
        BtlFeat21_NextState(feat);
    }
    return 0;
}

static s32 BtlFeat21_Init(TaskPool* pool, Task* task, void* args) {
    BtlFeat21* feat = task->data;

    MI_CpuSet(feat, 0, sizeof(BtlFeat21));
    feat->unk_1C8 = BtlList_GetHead(&gBattle->enemiesMain);
    feat->unk_1CC = BtlList_GetHead(&gBattle->enemiesSub);
    BtlFeat21_SetStates(feat, BtlFeat21_States);
    return 1;
}

static s32 BtlFeat21_Update(TaskPool* pool, Task* task, void* args) {
    BtlFeat21* feat = task->data;
    s32        result;

    if (feat->stateTable[feat->stateIndex] == NULL) {
        return 0;
    }
    do {
        result = feat->stateTable[feat->stateIndex](feat);
    } while (result == 2);
    if (result == 1) {
        return 0;
    }
    feat->backdropScrollY -= I2F(18);
    Display_SetBGOffset(DISPLAY_MAIN, DISPLAY_BG3, 0, feat->backdropScrollY);
    Display_SetBGOffset(DISPLAY_SUB, DISPLAY_BG3, 0, feat->backdropScrollY);
    return 1;
}

static s32 BtlFeat21_Render(TaskPool* pool, Task* task, void* args) {
    return 1;
}

static s32 BtlFeat21_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlFeat21* feat = task->data;

    BgResMgr_ReleaseScreen(g_BgResourceManagers[DISPLAY_MAIN], feat->mainBackdropScreen);
    PaletteMgr_ReleaseResource(g_PaletteManagers[DISPLAY_MAIN], feat->mainPalette);
    BgResMgr_ReleaseChar(g_BgResourceManagers[DISPLAY_MAIN], feat->mainFrameCharacters);
    BgResMgr_ReleaseChar(g_BgResourceManagers[DISPLAY_MAIN], feat->mainBackdropCharacters);
    BgResMgr_ReleaseScreen(g_BgResourceManagers[DISPLAY_SUB], feat->subBackdropScreen);
    PaletteMgr_ReleaseResource(g_PaletteManagers[DISPLAY_SUB], feat->subPalette);
    BgResMgr_ReleaseChar(g_BgResourceManagers[DISPLAY_SUB], feat->subFrameCharacters);
    BgResMgr_ReleaseChar(g_BgResourceManagers[DISPLAY_SUB], feat->subBackdropCharacters);
    DatMgr_ReleaseData(feat->subFrameData);
    DatMgr_ReleaseData(feat->mainFrameData);
    DatMgr_ReleaseData(feat->palettePack);
    DatMgr_ReleaseData(feat->backgroundPack);
    ScreenMapper_UnbindLayer(DISPLAY_MAIN, DISPLAY_BG2);
    ScreenMapper_UnbindLayer(DISPLAY_SUB, DISPLAY_BG2);
    return 0;
}

static s32 BtlFeat21_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages stages = {
        .initialize = BtlFeat21_Init,
        .update     = BtlFeat21_Update,
        .render     = BtlFeat21_Render,
        .cleanup    = BtlFeat21_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}
