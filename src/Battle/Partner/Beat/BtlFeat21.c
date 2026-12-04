#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Tasks/BtlFeat.h"
#include "Display.h"
#include "Engine/EasyTask.h"
#include "Engine/File/DatMgr.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/ScreenMapper.h"
#include "Engine/Sound/SndMgr.h"
#include <nitro/g2.h>
#include <nitro/mi/cpumem.h>

extern BinIdentifier Iden_BtlSpecial2_Bito;
extern BinIdentifier Iden_BtlSpecial2;

extern void func_ov006_020ed8fc(u16, u16, u16, u16);

/// Psych feat 21 ("player combat overlay 6"): background/display state machine that
/// steps through a callback table while scrolling two BG3 layers toward the viewer.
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

s32 func_ov006_020ed3ac(TaskPool* pool, Task* task, void* args, s32 stage);
s32 func_ov006_020ed184(TaskPool* pool, Task* task, void* args);
s32 func_ov006_020ed1e8(TaskPool* pool, Task* task, void* args);
s32 func_ov006_020ed2d4(TaskPool* pool, Task* task, void* args);
s32 func_ov006_020ed2dc(TaskPool* pool, Task* task, void* args);

// State-machine helpers: `func_ov006_020ec644` bumps the sequence counter and clears the
// per-step fields, `func_ov006_020ec66c` installs the step table.
void func_ov006_020ec644(BtlFeat21* feat);
void func_ov006_020ec66c(BtlFeat21* feat, s32 (**table)(BtlFeat21*));
s32  func_ov006_020ece64(BtlFeat21* feat);
s32  func_ov006_020ec67c(BtlFeat21* feat);
s32  func_ov006_020ec90c(BtlFeat21* feat);
s32  func_ov006_020ec95c(BtlFeat21* feat);
s32  func_ov006_020ecc14(BtlFeat21* feat, u16 step);
s32  func_ov006_020ece40(BtlFeat21* feat);
s32  func_ov006_020eceec(BtlFeat21* feat);
s32  func_ov006_020ecfc8(BtlFeat21* feat);
s32  func_ov006_020ed124(BtlFeat21* feat);
s32  func_ov006_020ed140(BtlFeat21* feat);
s32  func_ov006_020ed15c(BtlFeat21* feat);
s32  func_ov006_020ec674(BtlFeat21* feat);

/// Frame-pair pack entry indices per step, used by the sub-effect sequence.
const u16 data_ov006_020f0b7c[12] = {
    0x11, 0x17, 0x12, 0x18, 0x13, 0x19, 0x14, 0x1A, 0x15, 0x1B, 0x16, 0x1C,
};

/// Spawn parameters (screen, x index, y index) cycled by `func_ov006_020ecfc8`.
const u16 data_ov006_020f0b94[8][3] = {
    {0, 0, 0},
    {1, 1, 0},
    {0, 1, 1},
    {1, 0, 0},
    {0, 0, 1},
    {1, 1, 1},
    {0, 1, 0},
    {1, 0, 1},
};

const TaskStages data_ov006_020f0b6c = {
    .initialize = func_ov006_020ed184,
    .update     = func_ov006_020ed1e8,
    .render     = func_ov006_020ed2d4,
    .cleanup    = func_ov006_020ed2dc,
};

char             data_ov006_020f0f14[0x10] = "Tsk_BtlFeat21";
const TaskHandle Tsk_BtlFeat21             = {data_ov006_020f0f14, func_ov006_020ed3ac, sizeof(BtlFeat21)};

s32 (*data_ov006_020f0f24[14])(BtlFeat21*) = {
    func_ov006_020ec67c, func_ov006_020ec95c, func_ov006_020ece40, func_ov006_020ed124, func_ov006_020ed15c,
    func_ov006_020ece64, func_ov006_020eceec, func_ov006_020ecfc8, func_ov006_020ed140, func_ov006_020ed15c,
    func_ov006_020ed124, func_ov006_020ed15c, func_ov006_020ec90c, func_ov006_020ec674,
};

void func_ov006_020ec644(BtlFeat21* feat) {
    feat->stateIndex++;
    feat->unk_1C2 = 0;
    feat->unk_1E4 = 0;
    feat->unk_1E6 = 0;
    feat->unk_1E8 = 0;
}

void func_ov006_020ec66c(BtlFeat21* feat, s32 (**table)(BtlFeat21*)) {
    feat->stateTable = table;
}

s32 func_ov006_020ec674(BtlFeat21* feat) {
    return 1;
}

// Nonmatching: register allocation only. The instruction sequence matches the target except
// that mwcc parks the constants 0/1 in r6/r7 (callee-saved) instead of lr/r5, which also
// lets it merge two adjacent word stores into an `stmia` and costs one extra saved register.
s32 func_ov006_020ec67c(BtlFeat21* feat) {
    g_DisplaySettings.engineState[DISPLAY_MAIN].blendMode   = 1;
    g_DisplaySettings.engineState[DISPLAY_MAIN].blendLayer0 = 0;
    g_DisplaySettings.engineState[DISPLAY_MAIN].blendLayer1 = 0x2F;
    g_DisplaySettings.engineState[DISPLAY_SUB].blendMode    = 1;
    g_DisplaySettings.engineState[DISPLAY_SUB].blendLayer0  = 0;
    g_DisplaySettings.engineState[DISPLAY_SUB].blendLayer1  = 0x2F;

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

    g_DisplaySettings.controls[DISPLAY_SUB].layers = LAYER_BG2 | LAYER_BG3 | LAYER_OBJ;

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

    g_DisplaySettings.controls[DISPLAY_MAIN].layers = LAYER_BG0 | LAYER_BG2 | LAYER_BG3 | LAYER_OBJ;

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
    func_ov006_020ec644(feat);
    return 0;
}

/// Leaves the title-style blend on both engines; the caller's state pointer is
/// forwarded untouched (the original calls `func_ov006_020ec644` without one).
s32 func_ov006_020ec90c(BtlFeat21* feat) {
    g_DisplaySettings.engineState[DISPLAY_MAIN].blendMode   = 1;
    g_DisplaySettings.engineState[DISPLAY_MAIN].blendLayer0 = 1;
    g_DisplaySettings.engineState[DISPLAY_MAIN].blendLayer1 = 0x3E;
    g_DisplaySettings.engineState[DISPLAY_MAIN].blendCoeff0 = 6;
    g_DisplaySettings.engineState[DISPLAY_MAIN].blendCoeff1 = 0xA;
    g_DisplaySettings.engineState[DISPLAY_SUB].blendMode    = 1;
    g_DisplaySettings.engineState[DISPLAY_SUB].blendLayer0  = 1;
    g_DisplaySettings.engineState[DISPLAY_SUB].blendLayer1  = 0x3E;
    g_DisplaySettings.engineState[DISPLAY_SUB].blendCoeff0  = 6;
    g_DisplaySettings.engineState[DISPLAY_SUB].blendCoeff1  = 0xA;
    func_ov006_020ec644(feat);
    return 0;
}

// Nonmatching: the second resource group's `screenData`/`paletteData` locals land in r4/r5
// swapped relative to the target; the code is otherwise instruction-identical.
s32 func_ov006_020ec95c(BtlFeat21* feat) {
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
    func_ov006_020ec644(feat);
    return 0;
}

/// Swaps in the next frame-pair pack for `step` and clears both BG3 layer offsets.
s32 func_ov006_020ecc14(BtlFeat21* feat, u16 step) {
    u16 frames[12];

    frames = data_ov006_020f0b7c;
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
    Display_SetBGOffset((DisplayEngine)feat->subFrameMap.engineId, (DisplayBGLayer)feat->subFrameMap.bgLayer, 0, 0);
    Display_SetBGOffset((DisplayEngine)feat->mainFrameMap.engineId, (DisplayBGLayer)feat->mainFrameMap.bgLayer, 0, 0);
    return 6;
}

s32 func_ov006_020ece40(BtlFeat21* feat) {
    feat->sequenceCounter = 0;
    feat->stepDelay       = 3;
    func_ov006_020ec644(feat);
    return 2;
}

s32 func_ov006_020ece64(BtlFeat21* feat) {
    feat->stepDelay--;
    if (feat->stepDelay == 0) {
        if (feat->sequenceCounter == 0) {
            SndMgr_StartPlayingSE(0x17E);
        }
        s32 count       = func_ov006_020ecc14(feat, feat->sequenceCounter);
        feat->stepDelay = 3;
        feat->sequenceCounter++;
        if (feat->sequenceCounter == count) {
            func_ov006_020ec644(feat);
            return 0;
        }
    }
    return 0;
}

s32 func_ov006_020eceec(BtlFeat21* feat) {
    feat->stateFrame = 0;
    feat->stepDelay  = 0;
    g_DisplaySettings.controls[DISPLAY_MAIN].layers |= LAYER_BG1;
    g_DisplaySettings.controls[DISPLAY_SUB].layers |= LAYER_BG1;
    Display_SetBGOffset(DISPLAY_MAIN, DISPLAY_BG1, 0, 0x8000);
    Display_SetBGOffset(DISPLAY_SUB, DISPLAY_BG1, 0, 0x8000);
    Display_Commit();
    func_ov006_020ec644(feat);
    return 2;
}

s32 func_ov006_020ecfc8(BtlFeat21* feat) {
    if (feat->stateFrame == 0x28) {
        func_ov006_020ec644(feat);
    }
    if (feat->stepDelay != 0) {
        feat->stepDelay--;
        return 0;
    }
    s32 frames = (u32)feat->stateFrame >> 1;
    if (frames > 8) {
        frames = 8;
    }
    feat->stepDelay = (u16)(0xF - (u16)frames);
    if (feat->stateFrame == 4) {
        BtlFeat_SplashEnm_Spawn(5, 25, 383);
        BtlFeat_SplashBg_Spawn(0, 2, 1, 0x9B);
        BtlFeat_SplashBg_Spawn(1, 2, 1, 0x9B);
    }
    if (feat->stateFrame == 0x20) {
        EasyFade_FadeBothDisplays(FADER_LINEAR, 0x10, 0x666);
    }
    u16 spawn[8][3];
    u16 index;

    spawn = data_ov006_020f0b94;
    index = feat->stateFrame % 8;
    func_ov006_020ed8fc(spawn[index][0], spawn[index][1], spawn[index][2], feat->stateFrame);
    feat->stateFrame++;
    return 0;
}

s32 func_ov006_020ed124(BtlFeat21* feat) {
    feat->sequenceCounter = 10;
    func_ov006_020ec644(feat);
    return 2;
}

s32 func_ov006_020ed140(BtlFeat21* feat) {
    feat->sequenceCounter = 30;
    func_ov006_020ec644(feat);
    return 2;
}

s32 func_ov006_020ed15c(BtlFeat21* feat) {
    if (feat->sequenceCounter != 0) {
        feat->sequenceCounter--;
    } else {
        func_ov006_020ec644(feat);
    }
    return 0;
}

s32 func_ov006_020ed184(TaskPool* pool, Task* task, void* args) {
    BtlFeat21* feat = task->data;

    MI_CpuSet(feat, 0, sizeof(BtlFeat21));
    feat->unk_1C8 = BtlList_GetHead(&gBattle->enemiesMain);
    feat->unk_1CC = BtlList_GetHead(&gBattle->enemiesSub);
    func_ov006_020ec66c(feat, data_ov006_020f0f24);
    return 1;
}

s32 func_ov006_020ed1e8(TaskPool* pool, Task* task, void* args) {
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
    feat->backdropScrollY -= 0x12000;
    Display_SetBGOffset(DISPLAY_MAIN, DISPLAY_BG3, 0, feat->backdropScrollY);
    Display_SetBGOffset(DISPLAY_SUB, DISPLAY_BG3, 0, feat->backdropScrollY);
    return 1;
}

s32 func_ov006_020ed2d4(TaskPool* pool, Task* task, void* args) {
    return 1;
}

s32 func_ov006_020ed2dc(TaskPool* pool, Task* task, void* args) {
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

s32 func_ov006_020ed3ac(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages stages = data_ov006_020f0b6c;
    return stages.iter[stage](pool, task, args);
}
