#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Display.h"
#include "Engine/EasyTask.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/Math/Random.h"
#include "Engine/Sound/SndMgr.h"
#include <nitro/mi/cpumem.h>

extern BinIdentifier Iden_BtlSpecial2_Bito;
extern BinIdentifier Iden_BtlSpecial2;

/// BtlFeat20_Multi's task factory; the feat spawns one sub-task per spawned sprite.
extern void func_ov006_020ec5e0(s32 engine, u16 animIndex, s32 x, s32 y, s32 z, s32 flip);

typedef struct BtlFeat20 BtlFeat20;
typedef s32 (*BtlFeat20Step)(BtlFeat20*);

/// One entry of the spawn table at `data_ov006_020f0adc`: sub-screen variant plus facing.
typedef struct {
    /* 0x0 */ u16 subScreen; // adds 2 to the animation index, i.e. uses the sub-screen sprites
    /* 0x2 */ u16 flip;
} Feat20_SpawnVariant;

/// The spawner copies the 11 live entries into a local array; the delinker's object carries
/// two extra bytes of padding so the global symbol is 0x18 bytes.
typedef struct {
    /* 0x00 */ s16 values[11];
    /* 0x16 */ s16 padding;
} Feat20_HeightTable;

/// Task data for the psych feat 20 background task. Both screens get a copy of the same BG
/// layer, so the resource handles are duplicated per engine.
typedef struct BtlFeat20 {
    /* 0x000 */ BtlFeat20Step*   callbacks;
    /* 0x004 */ u8               unk_004[0xD8 - 0x004];
    /* 0x0D8 */ Data*            palettePack; // pack holding the palette entry
    /* 0x0DC */ Data*            bgPack;      // pack holding the char/screen entries
    /* 0x0E0 */ BgResource*      mainChar;
    /* 0x0E4 */ BgResource*      subChar;
    /* 0x0E8 */ BgResource*      mainScreen;
    /* 0x0EC */ BgResource*      subScreen;
    /* 0x0F0 */ PaletteResource* mainPalette;
    /* 0x0F4 */ PaletteResource* subPalette;
    /* 0x0F8 */ s32              bgScroll; // vertical BG1 scroll, advanced every update
    /* 0x0FC */ u8               unk_0FC[0x100 - 0x0FC];
    /* 0x100 */ u8               unk_100[0x10A - 0x100];
    /* 0x10A */ u16              unk_10A;
    /* 0x10C */ s16              state; // index into `callbacks`
    /* 0x10E */ u16              count; // frames spent in the current state
    /* 0x110 */ void*            unk_110;
    /* 0x114 */ void*            unk_114;
    /* 0x118 */ u16              timer;
    /* 0x11A */ u16              blinkTimer;
    /* 0x11C */ u16              unk_11C;
    /* 0x11E */ u8               unk_11E[0x12C - 0x11E];
    /* 0x12C */ u16              unk_12C;
    /* 0x12E */ u16              unk_12E;
    /* 0x130 */ u16              unk_130;
    /* 0x132 */ u8               unk_132[0x2];
} BtlFeat20; // Size: 0x134

void func_ov006_020eb620(BtlFeat20* feat);
void func_ov006_020eb648(BtlFeat20* feat, BtlFeat20Step* callbacks);
s32  func_ov006_020eb650(BtlFeat20* feat);
s32  func_ov006_020eb658(BtlFeat20* feat);
s32  func_ov006_020eb694(BtlFeat20* feat);
s32  func_ov006_020eb6e4(BtlFeat20* feat);
void func_ov006_020eb6f4(s32 engine, s32 index);
s32  func_ov006_020eb8cc(BtlFeat20* feat);
s32  func_ov006_020eb8f4(BtlFeat20* feat);
s32  func_ov006_020eb99c(BtlFeat20* feat);
s32  func_ov006_020eb9b8(BtlFeat20* feat);
void func_ov006_020eb9e0(BtlFeat20* feat);
void func_ov006_020ebcb0(BtlFeat20* feat);
s32  func_ov006_020ebd34(TaskPool* pool, Task* task, void* args);
s32  func_ov006_020ebdb0(TaskPool* pool, Task* task, void* args);
s32  func_ov006_020ebe9c(TaskPool* pool, Task* task, void* args);
s32  func_ov006_020ebea4(TaskPool* pool, Task* task, void* args);
s32  func_ov006_020ebeb8(TaskPool* pool, Task* task, void* args, s32 stage);

/// Y offsets/magnitudes fed to `func_ov006_020eb6f4`'s spawner, one per variant.
/// The final zero is the delinker's 2-byte tail padding inside the 0x18-byte object.
const Feat20_HeightTable data_ov006_020f0aec = {
    {0xB4, 0x78, 0x0A, 0x3C, 0x64, 0xAA, 0x14, 0x5A, 0x32, 0x82, 0x0A},
    0,
};

/// Spawn variants: sub-screen animation set and the facing flag for the sub-task.
const Feat20_SpawnVariant data_ov006_020f0adc[4] = {
    {0, 1},
    {1, 0},
    {1, 1},
    {0, 0},
};

const TaskStages data_ov006_020f0acc = {
    .initialize = func_ov006_020ebd34,
    .update     = func_ov006_020ebdb0,
    .render     = func_ov006_020ebe9c,
    .cleanup    = func_ov006_020ebea4,
};

char data_ov006_020f0e88[0x10] = "Tsk_BtlFeat20";

const TaskHandle Tsk_BtlFeat20 = {data_ov006_020f0e88, func_ov006_020ebeb8, sizeof(BtlFeat20)};

/// Per-state update callbacks; `state` walks this table once per spawned sprite.
s32 (*data_ov006_020f0e98[])(BtlFeat20*) = {
    func_ov006_020eb658, func_ov006_020eb6e4, func_ov006_020eb8cc, func_ov006_020eb8f4,
    func_ov006_020eb99c, func_ov006_020eb9b8, func_ov006_020eb694, func_ov006_020eb650,
};

/// Advances `state` and clears the per-state counters.
void func_ov006_020eb620(BtlFeat20* feat) {
    feat->state++;
    feat->unk_10A = 0;
    feat->unk_12C = 0;
    feat->unk_12E = 0;
    feat->unk_130 = 0;
}

void func_ov006_020eb648(BtlFeat20* feat, BtlFeat20Step* callbacks) {
    feat->callbacks = callbacks;
}

s32 func_ov006_020eb650(BtlFeat20* feat) {
    return 1;
}

/// Blends the two BG1 layers together, then keeps the task alive for one more frame.
s32 func_ov006_020eb658(BtlFeat20* feat) {
    g_DisplaySettings.engineState[DISPLAY_MAIN].blendMode   = 1;
    g_DisplaySettings.engineState[DISPLAY_MAIN].blendLayer0 = 0;
    g_DisplaySettings.engineState[DISPLAY_MAIN].blendLayer1 = 0x2F;
    g_DisplaySettings.engineState[DISPLAY_SUB].blendMode    = 1;
    g_DisplaySettings.engineState[DISPLAY_SUB].blendLayer0  = 0;
    g_DisplaySettings.engineState[DISPLAY_SUB].blendLayer1  = 0x2F;
    func_ov006_020eb620(feat);
    return 0;
}

/// Same blend as `func_ov006_020eb658` but with additive coefficients.
s32 func_ov006_020eb694(BtlFeat20* feat) {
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
    func_ov006_020eb620(feat);
    return 0;
}

s32 func_ov006_020eb6e4(BtlFeat20* feat) {
    func_ov006_020eb620(feat);
    return 2;
}

/// Spawns one `BtlFeat20_Multi` sub-task: picks the spawn variant from `index`, converts the
/// animation's Y offset for the requested engine and plays the spawn SE.
void func_ov006_020eb6f4(s32 engine, s32 index) {
    s16                 heights[11];
    Feat20_SpawnVariant variants[4];
    s32                 variant;
    s32                 y;
    u16                 offset;
    s16                 ofs;
    u16                 flip;
    u16                 animIndex;
    s32                 x;

    heights  = data_ov006_020f0aec.values;
    variants = data_ov006_020f0adc;

    if (engine != 0) {
        offset = (u32)index % 11;
    } else {
        offset = 11 - index % 11;
    }

    variant   = index % 4;
    flip      = variants[variant].flip;
    animIndex = RNG_Next(2);
    if (variants[variant].subScreen != 0) {
        animIndex += 2;
    }

    ofs = (flip != 0) ? -10 : 0x10A;
    y   = heights[offset];

    if (engine == 0) {
        x = BtlStage_ToWorldX(0, ofs);
        y = BtlStage_ToWorldY(0, y, 0);
    } else {
        x = BtlStage_ToWorldX(1, ofs);
        y = BtlStage_ToWorldY(1, y, 0);
    }

    func_ov006_020ec5e0(engine, animIndex, x, y, 0, flip);

    if (engine == 0) {
        SndMgr_PlaySEWithPan(0x1F, BtlStage_ToScreenX(0, x));
    } else {
        SndMgr_PlaySEWithPan(0x1F, BtlStage_ToScreenX(1, x));
    }
}

s32 func_ov006_020eb8cc(BtlFeat20* feat) {
    feat->count      = 0;
    feat->timer      = 0;
    feat->unk_11C    = 0;
    feat->blinkTimer = 0;
    func_ov006_020eb620(feat);
    return 2;
}

/// Spawns a sub-task every 6 frames, fading both screens out once 0x20 frames have elapsed.
s32 func_ov006_020eb8f4(BtlFeat20* feat) {
    if (feat->count == 0x20) {
        EasyFade_FadeBothDisplays(FADER_SMOOTH, 0x10, 0x1000);
    }
    if (feat->count == 0x20) {
        func_ov006_020eb620(feat);
    }
    if (feat->blinkTimer != 0) {
        feat->blinkTimer--;
        return 0;
    }
    feat->blinkTimer = 6;
    // count / 2, written the way the original spells it (a Q16 shift pair).
    if (feat->count & 1) {
        func_ov006_020eb6f4(0, (feat->count << 15) >> 16);
    } else {
        func_ov006_020eb6f4(1, (feat->count << 15) >> 16);
    }
    feat->count++;
    return 0;
}

s32 func_ov006_020eb99c(BtlFeat20* feat) {
    feat->timer = 0xA;
    func_ov006_020eb620(feat);
    return 2;
}

s32 func_ov006_020eb9b8(BtlFeat20* feat) {
    if (feat->timer != 0) {
        feat->timer--;
    } else {
        func_ov006_020eb620(feat);
    }
    return 0;
}

/// Loads the shared BG1 layer for both screens and hides it behind the board.
// Nonmatching: the sub-screen pair of source pointers lands in r4/r5, the target swaps them
void func_ov006_020eb9e0(BtlFeat20* feat) {
    void* srcChar;
    void* srcScreen;
    void* srcPalette;

    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG1].priority = 2;
    g_DisplaySettings.controls[DISPLAY_MAIN].layers &= ~4;
    g_DisplaySettings.controls[DISPLAY_MAIN].layers &= ~8;
    Display_SetBGOffset(DISPLAY_MAIN, DISPLAY_BG1, 0, 0);

    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[DISPLAY_BG1].priority = 2;
    g_DisplaySettings.controls[DISPLAY_SUB].layers &= ~4;
    g_DisplaySettings.controls[DISPLAY_SUB].layers &= ~8;
    Display_SetBGOffset(DISPLAY_SUB, DISPLAY_BG1, 0, 0);

    feat->bgPack      = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial2, 1, 0);
    feat->palettePack = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial2_Bito, 1, 0);

    srcChar    = Data_GetPackEntryData(feat->bgPack, 3);
    srcScreen  = Data_GetPackEntryData(feat->bgPack, 4);
    srcPalette = Data_GetPackEntryData(feat->palettePack, 2);

    feat->mainChar =
        BgResMgr_AllocChar32(g_BgResourceManagers[DISPLAY_MAIN], srcChar,
                             g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG1].charBase, 0, 0x7B60);
    feat->mainScreen =
        BgResMgr_AllocScreen(g_BgResourceManagers[DISPLAY_MAIN], srcScreen,
                             g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG1].screenBase,
                             g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG1].screenSizeText);
    feat->mainPalette = PaletteMgr_AllocPalette(g_PaletteManagers[DISPLAY_MAIN], srcPalette, 0, 0, 1);
    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_MAIN], feat->mainPalette);

    srcChar           = Data_GetPackEntryData(feat->bgPack, 1);
    srcScreen         = Data_GetPackEntryData(feat->bgPack, 2);
    Data* palettePack = feat->palettePack;
    if (palettePack == NULL) {
        srcPalette = NULL;
    } else {
        PackEntry* entries = (PackEntry*)((u8*)palettePack->buffer + sizeof(PackHeader));
        srcPalette         = (u8*)entries + entries[1].offset;
    }

    feat->subChar =
        BgResMgr_AllocChar32(g_BgResourceManagers[DISPLAY_SUB], srcChar,
                             g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[DISPLAY_BG1].charBase, 0, 0x7B60);
    feat->subScreen  = BgResMgr_AllocScreen(g_BgResourceManagers[DISPLAY_SUB], srcScreen,
                                            g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[DISPLAY_BG1].screenBase,
                                            g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[DISPLAY_BG1].screenSizeText);
    feat->subPalette = PaletteMgr_AllocPalette(g_PaletteManagers[DISPLAY_SUB], srcPalette, 0, 0, 1);
    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_SUB], feat->subPalette);

    feat->bgScroll = 0;
}

void func_ov006_020ebcb0(BtlFeat20* feat) {
    BgResMgr_ReleaseScreen(g_BgResourceManagers[DISPLAY_MAIN], feat->mainScreen);
    PaletteMgr_ReleaseResource(g_PaletteManagers[DISPLAY_MAIN], feat->mainPalette);
    BgResMgr_ReleaseChar(g_BgResourceManagers[DISPLAY_MAIN], feat->mainChar);
    BgResMgr_ReleaseScreen(g_BgResourceManagers[DISPLAY_SUB], feat->subScreen);
    PaletteMgr_ReleaseResource(g_PaletteManagers[DISPLAY_SUB], feat->subPalette);
    BgResMgr_ReleaseChar(g_BgResourceManagers[DISPLAY_SUB], feat->subChar);
    DatMgr_ReleaseData(feat->palettePack);
    DatMgr_ReleaseData(feat->bgPack);
}

s32 func_ov006_020ebd34(TaskPool* pool, Task* task, void* args) {
    BtlFeat20* feat = task->data;

    MI_CpuSet(feat, 0, sizeof(BtlFeat20));
    feat->unk_110 = BtlList_GetHead(&gBattle->enemiesMain);
    feat->unk_114 = BtlList_GetHead(&gBattle->enemiesSub);
    func_ov006_020eb9e0(feat);
    EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x800);
    func_ov006_020eb648(feat, data_ov006_020f0e98);
    return 1;
}

/// Runs the current state callback chain and scrolls the BG1 layer up until the feat ends.
s32 func_ov006_020ebdb0(TaskPool* pool, Task* task, void* args) {
    BtlFeat20* feat = task->data;
    s32        result;

    if (feat->callbacks[feat->state] == NULL) {
        return 0;
    }
    do {
        result = feat->callbacks[feat->state](feat);
    } while (result == 2);
    if (result == 1) {
        return 0;
    }
    feat->bgScroll -= 0x6000;
    Display_SetBGOffset(DISPLAY_MAIN, DISPLAY_BG1, 0, feat->bgScroll);
    Display_SetBGOffset(DISPLAY_SUB, DISPLAY_BG1, 0, feat->bgScroll);
    return 1;
}

s32 func_ov006_020ebe9c(TaskPool* pool, Task* task, void* args) {
    return 1;
}

s32 func_ov006_020ebea4(TaskPool* pool, Task* task, void* args) {
    func_ov006_020ebcb0(task->data);
    return 0;
}

s32 func_ov006_020ebeb8(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages stages = data_ov006_020f0acc;

    return stages.iter[stage](pool, task, args);
}
