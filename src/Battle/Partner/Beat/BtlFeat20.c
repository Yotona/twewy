#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Partner/Beat.h"
#include "Battle/Tasks/BtlCutIn.h"
#include "Display.h"
#include "Engine/EasyTask.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/Math/Random.h"
#include "Engine/Sound/SndMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlFeat20 BtlFeat20;
typedef s32 (*BtlFeat20Step)(BtlFeat20*);

/// One spawn variant of the fusion's sprites.
typedef struct {
    /* 0x0 */ u16 subScreen; // uses the sub-screen animation set (animation index + 2)
    /* 0x2 */ u16 flip;
} BtlFeat20_SpawnVariant;

typedef struct {
    /* 0x00 */ s16 values[11];
    /* 0x16 */ s16 padding;
} BtlFeat20_HeightTable;

/// First fusion: sprites dash across both screens over a scrolling BG1 layer.
/// Both screens get a copy of the same BG layer, so the resource handles are duplicated per engine.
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
    /* 0x10E */ u16              count; // sprites spawned so far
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

static s32 BtlFeat20_End(BtlFeat20* feat);
static s32 BtlFeat20_ClearBlend(BtlFeat20* feat);
static s32 BtlFeat20_BlendBg0(BtlFeat20* feat);
static s32 BtlFeat20_Next(BtlFeat20* feat);
static s32 BtlFeat20_StartSpawns(BtlFeat20* feat);
static s32 BtlFeat20_Spawn(BtlFeat20* feat);
static s32 BtlFeat20_StartWait(BtlFeat20* feat);
static s32 BtlFeat20_Wait(BtlFeat20* feat);
static s32 BtlFeat20_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

/// Screen heights of the spawned sprites, cycled through per spawn.
static const BtlFeat20_HeightTable BtlFeat20_SpawnHeights = {
    {180, 120, 10, 60, 100, 170, 20, 90, 50, 130, 10},
    0,
};

static const BtlFeat20_SpawnVariant BtlFeat20_SpawnVariants[4] = {
    {0, 1},
    {1, 0},
    {1, 1},
    {0, 0},
};

const TaskHandle Tsk_BtlFeat20 = {"Tsk_BtlFeat20", BtlFeat20_RunTask, sizeof(BtlFeat20)};

/// State steps: 0 = keep running, 1 = end the task, 2 = run the next state this frame.
static s32 (*BtlFeat20_States[])(BtlFeat20*) = {
    BtlFeat20_ClearBlend, BtlFeat20_Next, BtlFeat20_StartSpawns, BtlFeat20_Spawn,
    BtlFeat20_StartWait,  BtlFeat20_Wait, BtlFeat20_BlendBg0,    BtlFeat20_End,
};

static void BtlFeat20_NextState(BtlFeat20* feat) {
    feat->state++;
    feat->unk_10A = 0;
    feat->unk_12C = 0;
    feat->unk_12E = 0;
    feat->unk_130 = 0;
}

static void BtlFeat20_SetStates(BtlFeat20* feat, BtlFeat20Step* callbacks) {
    feat->callbacks = callbacks;
}

static s32 BtlFeat20_End(BtlFeat20* feat) {
    return 1;
}

static s32 BtlFeat20_ClearBlend(BtlFeat20* feat) {
    g_DisplaySettings.engineState[DISPLAY_MAIN].blendMode = 1;
    Display_SetBlendLayers(DISPLAY_MAIN, 0, 0x2F);
    g_DisplaySettings.engineState[DISPLAY_SUB].blendMode = 1;
    Display_SetBlendLayers(DISPLAY_SUB, 0, 0x2F);
    BtlFeat20_NextState(feat);
    return 0;
}

static s32 BtlFeat20_BlendBg0(BtlFeat20* feat) {
    g_DisplaySettings.engineState[DISPLAY_MAIN].blendMode = 1;
    Display_SetBlendLayers(DISPLAY_MAIN, 1, 0x3E);
    Display_SetBlendCoeffs(DISPLAY_MAIN, 6, 10);
    g_DisplaySettings.engineState[DISPLAY_SUB].blendMode = 1;
    Display_SetBlendLayers(DISPLAY_SUB, 1, 0x3E);
    Display_SetBlendCoeffs(DISPLAY_SUB, 6, 10);
    BtlFeat20_NextState(feat);
    return 0;
}

static s32 BtlFeat20_Next(BtlFeat20* feat) {
    BtlFeat20_NextState(feat);
    return 2;
}

/// Spawns one dashing sprite on `engine`, picking its height and direction from `index`.
static void BtlFeat20_SpawnMulti(s32 engine, s32 index) {
    s16                    heights[11];
    BtlFeat20_SpawnVariant variants[4];
    s32                    variant;
    s32                    y;
    u16                    offset;
    s16                    startX;
    u16                    flip;
    u16                    animIndex;
    s32                    x;

    heights  = BtlFeat20_SpawnHeights.values;
    variants = BtlFeat20_SpawnVariants;

    if (engine != DISPLAY_MAIN) {
        offset = (u32)index % 11;
    } else {
        offset = 11 - index % 11;
    }

    variant   = index % 4;
    flip      = variants[variant].flip;
    animIndex = RNG_Next(2);
    if (variants[variant].subScreen) {
        animIndex += 2;
    }

    startX = flip ? -10 : 266;
    y      = heights[offset];

    if (engine == DISPLAY_MAIN) {
        x = BtlStage_ToWorldX(DISPLAY_MAIN, startX);
        y = BtlStage_ToWorldY(DISPLAY_MAIN, y, 0);
    } else {
        x = BtlStage_ToWorldX(DISPLAY_SUB, startX);
        y = BtlStage_ToWorldY(DISPLAY_SUB, y, 0);
    }

    BtlFeat20_Multi_CreateTask(engine, animIndex, x, y, 0, flip);

    if (engine == DISPLAY_MAIN) {
        SndMgr_PlaySEWithPan(SEIDX_SE_FINISHMOVE_HIT, BtlStage_ToScreenX(DISPLAY_MAIN, x));
    } else {
        SndMgr_PlaySEWithPan(SEIDX_SE_FINISHMOVE_HIT, BtlStage_ToScreenX(DISPLAY_SUB, x));
    }
}

static s32 BtlFeat20_StartSpawns(BtlFeat20* feat) {
    feat->count      = 0;
    feat->timer      = 0;
    feat->unk_11C    = 0;
    feat->blinkTimer = 0;
    BtlFeat20_NextState(feat);
    return 2;
}

/// Spawns a sprite every 6 frames, alternating screens, and fades both screens out after 32.
static s32 BtlFeat20_Spawn(BtlFeat20* feat) {
    if (feat->count == 32) {
        EasyFade_FadeBothDisplays(FADER_SMOOTH, 16, FX32_ONE);
    }
    if (feat->count == 32) {
        BtlFeat20_NextState(feat);
    }
    if (feat->blinkTimer != 0) {
        feat->blinkTimer--;
        return 0;
    }
    feat->blinkTimer = 6;
    if (feat->count & 1) {
        BtlFeat20_SpawnMulti(DISPLAY_MAIN, (feat->count << 15) >> 16);
    } else {
        BtlFeat20_SpawnMulti(DISPLAY_SUB, (feat->count << 15) >> 16);
    }
    feat->count++;
    return 0;
}

static s32 BtlFeat20_StartWait(BtlFeat20* feat) {
    feat->timer = 10;
    BtlFeat20_NextState(feat);
    return 2;
}

static s32 BtlFeat20_Wait(BtlFeat20* feat) {
    if (feat->timer != 0) {
        feat->timer--;
    } else {
        BtlFeat20_NextState(feat);
    }
    return 0;
}

/// Loads the shared BG1 layer for both screens and hides it behind the board.
static void BtlFeat20_LoadBg(BtlFeat20* feat) {
    void* srcChar;
    void* srcScreen;
    void* srcPalette;

    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG1].priority = 2;
    g_DisplaySettings.controls[DISPLAY_MAIN].layers &= ~LAYER_BG2;
    g_DisplaySettings.controls[DISPLAY_MAIN].layers &= ~LAYER_BG3;
    Display_SetBGOffset(DISPLAY_MAIN, DISPLAY_BG1, 0, 0);

    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[DISPLAY_BG1].priority = 2;
    g_DisplaySettings.controls[DISPLAY_SUB].layers &= ~LAYER_BG2;
    g_DisplaySettings.controls[DISPLAY_SUB].layers &= ~LAYER_BG3;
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

static void BtlFeat20_ReleaseBg(BtlFeat20* feat) {
    BgResMgr_ReleaseScreen(g_BgResourceManagers[DISPLAY_MAIN], feat->mainScreen);
    PaletteMgr_ReleaseResource(g_PaletteManagers[DISPLAY_MAIN], feat->mainPalette);
    BgResMgr_ReleaseChar(g_BgResourceManagers[DISPLAY_MAIN], feat->mainChar);
    BgResMgr_ReleaseScreen(g_BgResourceManagers[DISPLAY_SUB], feat->subScreen);
    PaletteMgr_ReleaseResource(g_PaletteManagers[DISPLAY_SUB], feat->subPalette);
    BgResMgr_ReleaseChar(g_BgResourceManagers[DISPLAY_SUB], feat->subChar);
    DatMgr_ReleaseData(feat->palettePack);
    DatMgr_ReleaseData(feat->bgPack);
}

static s32 BtlFeat20_Init(TaskPool* pool, Task* task, void* args) {
    BtlFeat20* feat = task->data;

    MI_CpuSet(feat, 0, sizeof(BtlFeat20));
    feat->unk_110 = BtlList_GetHead(&gBattle->enemiesMain);
    feat->unk_114 = BtlList_GetHead(&gBattle->enemiesSub);
    BtlFeat20_LoadBg(feat);
    EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x800);
    BtlFeat20_SetStates(feat, BtlFeat20_States);
    return 1;
}

/// Runs the state steps and scrolls the BG1 layer up until the fusion ends.
static s32 BtlFeat20_Update(TaskPool* pool, Task* task, void* args) {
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
    feat->bgScroll -= I2F(6);
    Display_SetBGOffset(DISPLAY_MAIN, DISPLAY_BG1, 0, feat->bgScroll);
    Display_SetBGOffset(DISPLAY_SUB, DISPLAY_BG1, 0, feat->bgScroll);
    return 1;
}

static s32 BtlFeat20_Render(TaskPool* pool, Task* task, void* args) {
    return 1;
}

static s32 BtlFeat20_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlFeat20_ReleaseBg(task->data);
    return 0;
}

static s32 BtlFeat20_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages stages = {
        .initialize = BtlFeat20_Init,
        .update     = BtlFeat20_Update,
        .render     = BtlFeat20_Render,
        .cleanup    = BtlFeat20_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}
