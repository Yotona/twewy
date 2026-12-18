#include "Battle/BattleRegion.h"
#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Partner/Beat.h"
#include "Battle/Tasks/BtlCutIn.h"
#include "Display.h"
#include "Engine/EasyTask.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/Math/Random.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/ScreenMapper.h"
#include "Engine/Sound/SndMgr.h"
#include "FixedPoint.h"
#include <nitro/fx/fx_division.h>
#include <nitro/gx/gx_bg.h>
#include <nitro/mi/cpumem.h>
#include <nitro/os.h>
#include <nitro/os/cache.h>

/// Third fusion: the partner surfs across both screens over four scrolling BG tilemaps,
/// sweeping up every enemy it passes, in three phases.
typedef struct BtlFeat22 {
    /* 0x000 */ s32 (**stateCallbacks)(struct BtlFeat22*);
    /* 0x004 */ char        unk_004[4];
    /* 0x008 */ const char* name;

    /* 0x00C */ BattleSprite spriteMainLeft;
    /* 0x06C */ s32          spriteMainLeftPosX;
    /* 0x070 */ s32          spriteMainLeftPosY;

    /* 0x074 */ BattleSprite spriteMainRight;
    /* 0x0D4 */ s32          spriteMainRightPosX;
    /* 0x0D8 */ s32          spriteMainRightPosY;

    /* 0x0DC */ ScreenMapEntry screenMapMainBG2;
    /* 0x104 */ ScreenMapEntry screenMapSubBG2;
    /* 0x12C */ ScreenMapEntry screenMapMainBG3;
    /* 0x154 */ ScreenMapEntry screenMapSubBG3;

    /* 0x17C */ void* bgTilesSubBG2[3];
    /* 0x188 */ void* bgTilesSubBG3[3];
    /* 0x194 */ void* bgTilesMainBG2[3];
    /* 0x1A0 */ void* bgTilesMainBG3[3];

    /* 0x1AC */ Data* packDataSubBG2[3];
    /* 0x1B8 */ Data* packDataSubBG3[3];
    /* 0x1C4 */ Data* packDataMainBG2[3];
    /* 0x1D0 */ Data* packDataMainBG3[3];

    /* 0x1DC */ PaletteResource* mainPalette;
    /* 0x1E0 */ PaletteResource* subPalette;
    /* 0x1E4 */ Data*            mainPalettePack;
    /* 0x1E8 */ Data*            subPalettePack;
    /* 0x1EC */ char             unk_1EC[0x1FE - 0x1EC];
    /* 0x1FE */ u16              unk_1FE;

    /* 0x200 */ s16  stateCounter;
    /* 0x202 */ char unk_202[2];

    /* 0x204 */ s32 mainBG2OffsetX;
    /* 0x208 */ s32 mainBG2OffsetY;
    /* 0x20C */ s32 subBG2OffsetX;
    /* 0x210 */ s32 subBG2OffsetY;
    /* 0x214 */ s32 mainBG3OffsetX;
    /* 0x218 */ s32 mainBG3OffsetY;
    /* 0x21C */ s32 subBG3OffsetX;
    /* 0x220 */ s32 subBG3OffsetY;

    /* 0x224 */ BattleList* unk_224;
    /* 0x228 */ BattleList* unk_228;

    /* 0x22C */ u16  unk_22C;
    /* 0x22E */ u16  unk_22E;
    /* 0x230 */ u16  unk_230;
    /* 0x232 */ s16  unk_232;
    /* 0x234 */ u16  animVariant;
    /* 0x236 */ u16  animTimer;
    /* 0x238 */ u16  unk_238;
    /* 0x23A */ char unk_23A[0x240 - 0x23A];

    /* 0x240 */ s32 bgOffsetStep;
    /* 0x244 */ s32 unk_244;
    /* 0x248 */ s32 unk_248;
    /* 0x24C */ s32 subBG3OffsetStep;

    /* 0x250 */ s16 unk_250;
    /* 0x252 */ s16 unk_252;
    /* 0x254 */ s16 unk_254;
} BtlFeat22; // Size: 0x258

static s32 BtlFeat22_End(BtlFeat22* feat);
static s32 BtlFeat22_RestoreDisplay(BtlFeat22* feat);
static s32 BtlFeat22_ReleasePalettes(BtlFeat22* feat);
static s32 BtlFeat22_SetupDisplay(BtlFeat22* feat);
static s32 BtlFeat22_LoadPhase1(BtlFeat22* feat);
static s32 BtlFeat22_Phase1(BtlFeat22* feat);
static s32 BtlFeat22_LoadPhase2(BtlFeat22* feat);
static s32 BtlFeat22_Phase2(BtlFeat22* feat);
static s32 BtlFeat22_LoadPhase3(BtlFeat22* feat);
static s32 BtlFeat22_Phase3(BtlFeat22* feat);
static s32 BtlFeat22_StartShortWait(BtlFeat22* feat);
static s32 BtlFeat22_StartLongWait(BtlFeat22* feat);
static s32 BtlFeat22_Wait(BtlFeat22* feat);
static s32 BtlFeat22_FadeIn(BtlFeat22* feat);
static s32 BtlFeat22_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

/// BG2 tilemap pack entries by phase, [sub/main frame][animation step].
typedef struct {
    u16 frames[3][2][4];
} BtlFeat22Frames;

/// Three-step variant of `BtlFeat22Frames`, used by the sub screen in the third phase.
typedef struct {
    u16 frames[3][2][3];
} BtlFeat22SubFrames;

static const BtlFeat22Frames BtlFeat22_Bg2MainFrames = {
    {
     {{11, 12, 11, 13}, {14, 15, 14, 16}},
     {{28, 29, 28, 30}, {31, 32, 31, 33}},
     {{49, 50, 49, 51}, {46, 47, 46, 48}},
     },
};

static const BtlFeat22Frames BtlFeat22_Bg2MainFramesThird = {
    {
     {{11, 12, 13, 0}, {14, 15, 16, 0}},
     {{28, 29, 30, 0}, {31, 32, 33, 0}},
     {{49, 50, 51, 0}, {46, 47, 48, 0}},
     },
};

/// Animation table of the two large paired sprites.
static const BattleSpriteAnim BtlFeat22_Anim[6] = {
    {20, 22, 21, 0},
    {23, 25, 24, 0},
    {20, 22, 21, 0},
    {23, 25, 24, 0},
    {26, 28, 27, 0},
    {29, 31, 30, 0},
};

static const BtlFeat22Frames BtlFeat22_Bg2SubFrames = {
    {
     {{3, 4, 3, 5}, {6, 7, 6, 8}},
     {{20, 21, 20, 22}, {23, 24, 23, 25}},
     {{40, 41, 40, 42}, {37, 38, 37, 39}},
     },
};

static const BtlFeat22SubFrames BtlFeat22_Bg2SubFramesThird = {
    {
     {{3, 4, 5}, {6, 7, 8}},
     {{20, 21, 22}, {23, 24, 25}},
     {{40, 41, 42}, {37, 38, 39}},
     },
};

/// Start position of the left sprite in each phase, in pixels.
static const BeatFeaturePositions BtlFeat22_LeftSpawnPositions = {
    {{160, 90}, {-350, 130}, {90, 100}}
};

/// State steps: 0 = keep running, 1 = end the task, 2 = run the next state this frame.
static s32 (*BtlFeat22_States[30])(BtlFeat22*) = {
    BtlFeat22_SetupDisplay,   BtlFeat22_LoadPhase1,     BtlFeat22_FadeIn, BtlFeat22_Phase1,         BtlFeat22_ReleasePalettes,
    BtlFeat22_LoadPhase2,     BtlFeat22_StartLongWait,  BtlFeat22_Wait,   BtlFeat22_StartShortWait, BtlFeat22_Wait,
    BtlFeat22_StartShortWait, BtlFeat22_Wait,           BtlFeat22_FadeIn, BtlFeat22_Phase2,         BtlFeat22_ReleasePalettes,
    BtlFeat22_LoadPhase3,     BtlFeat22_StartLongWait,  BtlFeat22_Wait,   BtlFeat22_StartShortWait, BtlFeat22_Wait,
    BtlFeat22_StartShortWait, BtlFeat22_Wait,           BtlFeat22_FadeIn, BtlFeat22_Phase3,         BtlFeat22_StartShortWait,
    BtlFeat22_Wait,           BtlFeat22_StartShortWait, BtlFeat22_Wait,   BtlFeat22_RestoreDisplay, BtlFeat22_End,
};

const BeatFeatureTask Tsk_BtlFeat22 = {
    {"Tsk_BtlFeat22", BtlFeat22_RunTask, sizeof(BtlFeat22)},
    {{{250, 80}, {-280, 110}, {166, 100}}},
};

s32 BtlFeat22_Ended[8];

static void BtlFeat22_NextState(BtlFeat22* feat) {
    feat->stateCounter++;
    feat->unk_250 = 0;
    feat->unk_252 = 0;
    feat->unk_254 = 0;
}

static void BtlFeat22_SetStates(BtlFeat22* feat, s32 (**callbacks)(BtlFeat22*), const char* name) {
    feat->stateCallbacks = callbacks;
    feat->name           = name;
}

static void BtlFeat22_ReleasePalettePacks(BtlFeat22* feat) {
    if (feat->mainPalettePack != NULL) {
        DatMgr_ReleaseData(feat->mainPalettePack);
        feat->mainPalettePack = NULL;
    }
    if (feat->subPalettePack == NULL) {
        return;
    }
    DatMgr_ReleaseData(feat->subPalettePack);
    feat->subPalettePack = NULL;
}

static void BtlFeat22_ReleaseBg2Packs(BtlFeat22* feat) {
    u16 i;

    for (i = 0; i < 3; i++) {
        if (feat->packDataSubBG2[i] != NULL) {
            DatMgr_ReleaseData(feat->packDataSubBG2[i]);
            feat->packDataSubBG2[i] = NULL;
        }
        if (feat->packDataMainBG2[i] != NULL) {
            DatMgr_ReleaseData(feat->packDataMainBG2[i]);
            feat->packDataMainBG2[i] = NULL;
        }
    }
}

static void BtlFeat22_ReleaseBg3Packs(BtlFeat22* feat) {
    u16 i;

    for (i = 0; i < 3; i++) {
        if (feat->packDataSubBG3[i] != NULL) {
            DatMgr_ReleaseData(feat->packDataSubBG3[i]);
            feat->packDataSubBG3[i] = NULL;
        }
        if (feat->packDataMainBG3[i] != NULL) {
            DatMgr_ReleaseData(feat->packDataMainBG3[i]);
            feat->packDataMainBG3[i] = NULL;
        }
    }
}

static void BtlFeat22_Release(BtlFeat22* feat) {
    BtlSprite_Release(&feat->spriteMainLeft);
    BtlSprite_Release(&feat->spriteMainRight);

    ScreenMapper_UnbindLayer(0, 2);
    ScreenMapper_UnbindLayer(0, 3);
    ScreenMapper_UnbindLayer(1, 2);
    ScreenMapper_UnbindLayer(1, 3);

    if (feat->mainPalette != NULL) {
        PaletteMgr_ReleaseResource(g_PaletteManagers[DISPLAY_MAIN], feat->mainPalette);
        feat->mainPalette = NULL;
    }
    if (feat->subPalette != NULL) {
        PaletteMgr_ReleaseResource(g_PaletteManagers[DISPLAY_SUB], feat->subPalette);
        feat->subPalette = NULL;
    }
    BtlFeat22_ReleasePalettePacks(feat);
    BtlFeat22_ReleaseBg2Packs(feat);
    BtlFeat22_ReleaseBg3Packs(feat);
}

static void BtlFeat22_ResetTarget(s32 engine, BtlFeatEnmSnapshot* target, void* args) {
    target->beatSweep.caughtBySweep = 0;
    target->beatSweep.sweepOffsetX  = RNG_Next(100);
    target->beatSweep.reserved_88   = 0;
}

/// Loads the four BG tilemap layers for one Awa attack variant (`index` is the
/// engine pair selector, `variant` picks the frame pair).
static void BtlFeat22_LoadBg2Frames(BtlFeat22* feat, u32 index, u16 variant) {
    BtlFeat22Frames spriteFrames = BtlFeat22_Bg2SubFrames;
    BtlFeat22Frames subFrames    = BtlFeat22_Bg2MainFrames;

    BtlFeat22_ReleaseBg2Packs(feat);

    if (index < 2) {
        feat->packDataSubBG2[0] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, 1, 0);
        feat->bgTilesSubBG2[0]  = ((BgResourceData*)feat->packDataSubBG2[0]->buffer)->payload;
        feat->packDataSubBG2[1] =
            DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, spriteFrames.frames[index][0][variant], 0);
        feat->bgTilesSubBG2[1] = ((BgResourceData*)feat->packDataSubBG2[1]->buffer)->payload;
        feat->packDataSubBG2[2] =
            DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, spriteFrames.frames[index][1][variant], 0);
        feat->bgTilesSubBG2[2] = ((BgResourceData*)feat->packDataSubBG2[2]->buffer)->payload;

        feat->packDataMainBG2[0] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, 1, 0);
        feat->bgTilesMainBG2[0]  = ((BgResourceData*)feat->packDataMainBG2[0]->buffer)->payload;
        feat->packDataMainBG2[1] =
            DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, subFrames.frames[index][0][variant], 0);
        feat->bgTilesMainBG2[1] = ((BgResourceData*)feat->packDataMainBG2[1]->buffer)->payload;
        feat->packDataMainBG2[2] =
            DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, subFrames.frames[index][1][variant], 0);
        feat->bgTilesMainBG2[2] = ((BgResourceData*)feat->packDataMainBG2[2]->buffer)->payload;

        func_0200d1d8(&feat->screenMapSubBG2, 1, 2, NULL, feat->bgTilesSubBG2, 3, 1);
        func_0200d1d8(&feat->screenMapMainBG2, 0, 2, NULL, feat->bgTilesMainBG2, 3, 1);
        return;
    }

    feat->packDataSubBG2[2] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, 1, 0);
    feat->bgTilesSubBG2[2]  = ((BgResourceData*)feat->packDataSubBG2[2]->buffer)->payload;
    feat->packDataSubBG2[1] =
        DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, spriteFrames.frames[index][0][variant], 0);
    feat->bgTilesSubBG2[1] = ((BgResourceData*)feat->packDataSubBG2[1]->buffer)->payload;
    feat->packDataSubBG2[0] =
        DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, spriteFrames.frames[index][1][variant], 0);
    feat->bgTilesSubBG2[0] = ((BgResourceData*)feat->packDataSubBG2[0]->buffer)->payload;

    feat->packDataMainBG2[2] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, 1, 0);
    feat->bgTilesMainBG2[2]  = ((BgResourceData*)feat->packDataMainBG2[2]->buffer)->payload;
    feat->packDataMainBG2[1] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, subFrames.frames[index][0][variant], 0);
    feat->bgTilesMainBG2[1]  = ((BgResourceData*)feat->packDataMainBG2[1]->buffer)->payload;
    feat->packDataMainBG2[0] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, subFrames.frames[index][1][variant], 0);
    feat->bgTilesMainBG2[0]  = ((BgResourceData*)feat->packDataMainBG2[0]->buffer)->payload;

    func_0200d1d8(&feat->screenMapSubBG2, 1, 2, NULL, feat->bgTilesSubBG2, 1, 3);
    func_0200d1d8(&feat->screenMapMainBG2, 0, 2, NULL, feat->bgTilesMainBG2, 1, 3);
}

/// Same as `BtlFeat22_LoadBg2Frames` but for the three-frame BG2 layers of one
/// attack variant.
static void BtlFeat22_LoadBg2FramesThird(BtlFeat22* feat, s32 index, s32 variant, s32 arg3) {
    BtlFeat22SubFrames subFrames    = BtlFeat22_Bg2SubFramesThird;
    BtlFeat22Frames    spriteFrames = BtlFeat22_Bg2MainFramesThird;

    BtlFeat22_ReleaseBg2Packs(feat);

    feat->packDataSubBG2[2] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, 1, 0);
    feat->bgTilesSubBG2[2]  = ((BgResourceData*)feat->packDataSubBG2[2]->buffer)->payload;
    feat->packDataSubBG2[1] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, subFrames.frames[index][0][variant], 0);
    feat->bgTilesSubBG2[1]  = ((BgResourceData*)feat->packDataSubBG2[1]->buffer)->payload;
    feat->packDataSubBG2[0] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, subFrames.frames[index][1][variant], 0);
    feat->bgTilesSubBG2[0]  = ((BgResourceData*)feat->packDataSubBG2[0]->buffer)->payload;

    feat->packDataMainBG2[2] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, 1, 0);
    feat->bgTilesMainBG2[2]  = ((BgResourceData*)feat->packDataMainBG2[2]->buffer)->payload;
    feat->packDataMainBG2[1] =
        DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, spriteFrames.frames[index][0][variant], 0);
    feat->bgTilesMainBG2[1] = ((BgResourceData*)feat->packDataMainBG2[1]->buffer)->payload;
    feat->packDataMainBG2[0] =
        DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, spriteFrames.frames[index][1][variant], 0);
    feat->bgTilesMainBG2[0] = ((BgResourceData*)feat->packDataMainBG2[0]->buffer)->payload;

    func_0200d1d8(&feat->screenMapSubBG2, 1, 2, NULL, feat->bgTilesSubBG2, 1, 3);
    func_0200d858(&feat->screenMapSubBG2, 1, 0, NULL);

    if (arg3 == 0) {
        return;
    }
    func_0200d1d8(&feat->screenMapMainBG2, 0, 2, NULL, feat->bgTilesMainBG2, 1, 3);
    func_0200d858(&feat->screenMapMainBG2, 1, 0, NULL);
}

static s32 BtlFeat22_End(BtlFeat22* feat) {
    return 1;
}

// Nonmatching: the sub-screen BG3 hardware register update materializes the settings differently.
static s32 BtlFeat22_RestoreDisplay(BtlFeat22* feat) {
    g_DisplaySettings.controls[0].brightness = 16;
    g_DisplaySettings.controls[1].brightness = 16;
    Display_CommitSynced();
    g_DisplaySettings.unk_000 = 0;
    REG_POWER_CNT &= ~0x8000;

    g_DisplaySettings.controls[0].dispMode  = GX_DISPMODE_GRAPHICS;
    g_DisplaySettings.controls[0].bgMode    = GX_BGMODE_0;
    g_DisplaySettings.controls[0].dimension = GX2D3D_MODE_3D;
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX2D3D_MODE_3D);

    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 0, 1, 0, 0x4004);
    // The field order here improves the retail instruction match.
    DisplayBGSettings* bgMain2 = Display_GetBG2Settings(DISPLAY_MAIN);
    bgMain2->bgMode            = DISPLAY_BGMODE_TEXT;
    bgMain2->screenSizeText    = GX_BG_SIZE_TEXT_512x256;
    bgMain2->colorMode         = GX_BG_COLORS_16;
    bgMain2->screenBase        = 2;
    bgMain2->extPlttSlot       = 1;
    bgMain2->charBase          = 3;
    REG_BG2CNT                 = (REG_BG2CNT & 0x43) | 0x420C;
    Display_InitMainBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 4, 1, 1, 0x404);

    g_DisplaySettings.engineState[0].bgSettings[0].priority = 1;
    g_DisplaySettings.engineState[0].bgSettings[1].priority = 2;
    g_DisplaySettings.engineState[0].bgSettings[2].priority = 2;
    g_DisplaySettings.engineState[0].bgSettings[3].priority = 3;

    g_DisplaySettings.engineState[0].bgSettings[0].mosaic = 0;
    g_DisplaySettings.engineState[0].bgSettings[1].mosaic = 0;
    g_DisplaySettings.engineState[0].bgSettings[2].mosaic = 0;
    g_DisplaySettings.engineState[0].bgSettings[3].mosaic = 0;
    Display_SetMainLayers(LAYER_BG0 | LAYER_BG1 | LAYER_BG2 | LAYER_BG3 | LAYER_OBJ);

    g_DisplaySettings.controls[1].bgMode = GX_BGMODE_0;
    GXs_SetGraphicsMode(GX_BGMODE_0);
    Display_InitSubBG0(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_256, 6, 5, 0, 0x4694);
    Display_InitSubBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_256, 0, 1, 0, 0x4084);
    Display_InitSubBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_256, 2, 3, 1, 0x428C);
    // Preserve the retail order of the sub-screen BG3 settings stores.
    volatile DisplayBGSettings* bgSub3 = Display_GetBG3Settings(DISPLAY_SUB);
    bgSub3->bgMode                     = DISPLAY_BGMODE_TEXT;
    bgSub3->screenSizeText             = GX_BG_SIZE_TEXT_256x256;
    bgSub3->colorMode                  = GX_BG_COLORS_256;
    bgSub3->screenBase                 = 4;
    bgSub3->charBase                   = 5;
    bgSub3->extPlttSlot                = 1;
    // The preserved priority and mosaic bits are disjoint from the new settings.
    REG_BG3CNT_SUB = (REG_BG3CNT_SUB & 0x43) + 0x494;

    g_DisplaySettings.engineState[1].bgSettings[0].priority = 1;
    g_DisplaySettings.engineState[1].bgSettings[1].priority = 2;
    g_DisplaySettings.engineState[1].bgSettings[2].priority = 2;
    g_DisplaySettings.engineState[1].bgSettings[3].priority = 3;

    g_DisplaySettings.engineState[1].bgSettings[0].mosaic = 0;
    g_DisplaySettings.engineState[1].bgSettings[1].mosaic = 0;
    g_DisplaySettings.engineState[1].bgSettings[2].mosaic = 0;
    g_DisplaySettings.engineState[1].bgSettings[3].mosaic = 0;
    Display_SetSubLayers(LAYER_BG1 | LAYER_BG2 | LAYER_BG3 | LAYER_OBJ);

    g_DisplaySettings.engineState[0].blendMode = 1;
    Display_SetBlendLayers(0, 1, 0x3E);
    Display_SetBlendCoeffs(0, 6, 0xA);

    g_DisplaySettings.engineState[1].blendMode = 1;
    Display_SetBlendLayers(1, 1, 0x3E);
    Display_SetBlendCoeffs(1, 6, 0xA);

    g_DisplaySettings.controls[0].windows |= 4;
    g_DisplaySettings.engineState[0].windowObj            = 8;
    g_DisplaySettings.engineState[0].windowObjEffects     = 0;
    g_DisplaySettings.engineState[0].windowOutside        = 0x17;
    g_DisplaySettings.engineState[0].windowOutsideEffects = 0;

    g_DisplaySettings.controls[1].windows |= 4;
    g_DisplaySettings.engineState[1].windowObj            = 8;
    g_DisplaySettings.engineState[1].windowObjEffects     = 0;
    g_DisplaySettings.engineState[1].windowOutside        = 0x17;
    g_DisplaySettings.engineState[1].windowOutsideEffects = 0;

    Display_Commit();
    BtlFeat22_NextState(feat);
    return 0;
}

/// Releases the two palettes and hands control to the next state.
static s32 BtlFeat22_ReleasePalettes(BtlFeat22* feat) {
    if (feat->mainPalette != NULL) {
        PaletteMgr_ReleaseResource(g_PaletteManagers[DISPLAY_MAIN], feat->mainPalette);
        feat->mainPalette = NULL;
    }
    if (feat->subPalette != NULL) {
        PaletteMgr_ReleaseResource(g_PaletteManagers[DISPLAY_SUB], feat->subPalette);
        feat->subPalette = NULL;
    }
    BtlFeat22_NextState(feat);
    return 2;
}

static s32 BtlFeat22_SetupDisplay(BtlFeat22* feat) {
    g_DisplaySettings.engineState[0].blendMode = 1;
    Display_SetBlendLayers(0, 0, 0x2F);
    g_DisplaySettings.engineState[1].blendMode = 1;
    Display_SetBlendLayers(1, 0, 0x2F);

    Display_InitSubBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 2, 3, 1, 0x420C);
    Display_InitSubBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 4, 5, 1, 0x414);

    g_DisplaySettings.engineState[1].bgSettings[0].priority = 0;
    g_DisplaySettings.engineState[1].bgSettings[1].priority = 1;
    g_DisplaySettings.engineState[1].bgSettings[2].priority = 2;
    g_DisplaySettings.engineState[1].bgSettings[3].priority = 3;

    g_DisplaySettings.engineState[1].bgSettings[0].mosaic = 0;
    g_DisplaySettings.engineState[1].bgSettings[1].mosaic = 0;
    g_DisplaySettings.engineState[1].bgSettings[2].mosaic = 0;
    g_DisplaySettings.engineState[1].bgSettings[3].mosaic = 0;
    Display_SetSubLayers(LAYER_BG2 | LAYER_BG3);
    // Keep the masked sprite-layer update for the retail instruction match.
    g_DisplaySettings.controls[DISPLAY_SUB].layers = (g_DisplaySettings.controls[DISPLAY_SUB].layers & ~LAYER_OBJ) | LAYER_OBJ;

    Display_InitMainBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 2, 3, 1, 0x420C);
    Display_InitMainBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 4, 1, 1, 0x404);

    g_DisplaySettings.engineState[0].bgSettings[0].priority = 0;
    g_DisplaySettings.engineState[0].bgSettings[1].priority = 1;
    g_DisplaySettings.engineState[0].bgSettings[2].priority = 2;
    g_DisplaySettings.engineState[0].bgSettings[3].priority = 3;

    g_DisplaySettings.engineState[0].bgSettings[0].mosaic = 0;
    g_DisplaySettings.engineState[0].bgSettings[1].mosaic = 0;
    g_DisplaySettings.engineState[0].bgSettings[2].mosaic = 0;
    g_DisplaySettings.engineState[0].bgSettings[3].mosaic = 0;
    Display_SetMainLayers(LAYER_BG0 | LAYER_BG2 | LAYER_BG3 | LAYER_OBJ);

    Display_Commit();
    SndMgr_StartPlayingSE(SEIDX_SE_BEAT_SP_LV3_01);
    BtlFeat22_NextState(feat);
    return 2;
}

/// Loads the animation pair of the two large sprites for attack variant `index`.
// Nonmatching: the retail object places the right-hand spawn table closer to the left-hand table.
static void BtlFeat22_LoadSprites(BtlFeat22* feat, s32 index) {
    BeatFeaturePositions posA;
    BeatFeaturePositions posB;
    u16                  animIndex;
    u16                  animIndexNext;
    s32                  fixedX;
    s32                  fixedY;

    animIndex     = index * 2;
    s32 flipped   = index % 2;
    animIndexNext = animIndex + 1;

    posA = BtlFeat22_LeftSpawnPositions;
    posB = Tsk_BtlFeat22.rightSpawnPositions;

    switch (index) {
        case 0:
            BtlSprite_LoadFromTable(DISPLAY_SUB, &feat->spriteMainLeft, &Iden_BtlSpecialBito, BtlFeat22_Anim, animIndex, 17,
                                    208);
            break;
        case 1:
            BtlSprite_Release(&feat->spriteMainLeft);
            BtlSprite_LoadFromTable(DISPLAY_MAIN, &feat->spriteMainLeft, &Iden_BtlSpecialBito, BtlFeat22_Anim, animIndex, 17,
                                    208);
            break;
        case 2:
            BtlSprite_Release(&feat->spriteMainLeft);
            BtlSprite_LoadFromTable(DISPLAY_SUB, &feat->spriteMainLeft, &Iden_BtlSpecialBito, BtlFeat22_Anim, animIndex, 17,
                                    64);
            break;
        default:
            OS_WaitForever();
            break;
    }

    fixedX                   = posA.xy[index][0] * FX32_ONE;
    feat->spriteMainLeftPosX = (s32)(posA.xy[index][0] > 0 ? 0.5f + (f32)fixedX : (f32)fixedX - 0.5f);
    fixedY                   = posA.xy[index][1] * FX32_ONE;
    feat->spriteMainLeftPosY = (s32)(posA.xy[index][1] > 0 ? 0.5f + (f32)fixedY : (f32)fixedY - 0.5f);

    BtlSprite_SetPriority(&feat->spriteMainLeft, 0);
    BtlSprite_SetAnimFromTable(&feat->spriteMainLeft, animIndex, 0);
    BtlSprite_SetFlip(&feat->spriteMainLeft, flipped);

    switch (index) {
        case 0:
            BtlSprite_LoadFromTable(DISPLAY_SUB, &feat->spriteMainRight, &Iden_BtlSpecialBito, BtlFeat22_Anim, animIndexNext,
                                    18, 208);
            break;
        case 1:
            BtlSprite_Release(&feat->spriteMainRight);
            BtlSprite_LoadFromTable(DISPLAY_MAIN, &feat->spriteMainRight, &Iden_BtlSpecialBito, BtlFeat22_Anim, animIndexNext,
                                    18, 208);
            break;
        case 2:
            BtlSprite_Release(&feat->spriteMainRight);
            BtlSprite_LoadFromTable(DISPLAY_SUB, &feat->spriteMainRight, &Iden_BtlSpecialBito, BtlFeat22_Anim, animIndexNext,
                                    18, 64);
            break;
        default:
            OS_WaitForever();
            break;
    }

    BtlSprite_SetPriority(&feat->spriteMainRight, 0);

    fixedX                    = posB.xy[index][0] * FX32_ONE;
    feat->spriteMainRightPosX = (s32)(posB.xy[index][0] > 0 ? 0.5f + (f32)fixedX : (f32)fixedX - 0.5f);
    fixedY                    = posB.xy[index][1] * FX32_ONE;
    feat->spriteMainRightPosY = (s32)(posB.xy[index][1] > 0 ? 0.5f + (f32)fixedY : (f32)fixedY - 0.5f);

    BtlSprite_SetAnimFromTable(&feat->spriteMainRight, animIndexNext, 0);
    BtlSprite_SetFlip(&feat->spriteMainRight, flipped);
}

static inline void BtlFeat22_LoadBackground(s32 entry, void* (*getDestination)(void), s32 size) {
    Data* data = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial2_Bito, entry, 0);
    DC_PurgeAll();
    u8* payload = ((BgResourceData*)data->buffer)->payload;
    func_0203ab7c(3, payload, getDestination(), size);
    DatMgr_ReleaseData(data);
}

static inline void BtlFeat22_LoadPalettes(BtlFeat22* feat, s32 subIndex, s32 mainIndex, u16 count) {
    Data* subPack = feat->subPalettePack = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, subIndex, 0);
    u8*   subBuffer;
    Data* mainPack;
    u8*   mainBuffer;

    subBuffer = subPack->buffer;
    mainPack = feat->mainPalettePack = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, mainIndex, 0);
    mainBuffer                       = mainPack->buffer;
    feat->subPalette                 = PaletteMgr_AllocPalette(g_PaletteManagers[DISPLAY_SUB], subBuffer, 0, 0, count);
    feat->mainPalette                = PaletteMgr_AllocPalette(g_PaletteManagers[DISPLAY_MAIN], mainBuffer, 0, 0, count);
}

/// First screen-attack load: background layer B and the palettes.
static s32 BtlFeat22_LoadPhase1(BtlFeat22* feat) {
    BtlFeat22_LoadBackground(3, G2S_GetBG2CharPtr, 0x7EC0);
    BtlFeat22_LoadBackground(4, G2S_GetBG3CharPtr, 0x30C0);
    BtlFeat22_LoadBackground(5, G2_GetBG2CharPtr, 0x7960);
    BtlFeat22_LoadBackground(6, G2_GetBG3CharPtr, 0x4060);

    BtlFeat22_ReleasePalettePacks(feat);

    BtlFeat22_LoadPalettes(feat, 2, 10, 12);

    BtlFeat22_ReleaseBg3Packs(feat);

    feat->packDataSubBG3[0]  = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, 9, 0);
    feat->bgTilesSubBG3[0]   = ((BgResourceData*)feat->packDataSubBG3[0]->buffer)->payload;
    feat->packDataMainBG3[0] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, 17, 0);
    feat->bgTilesMainBG3[0]  = ((BgResourceData*)feat->packDataMainBG3[0]->buffer)->payload;

    func_0200d1d8(&feat->screenMapSubBG3, 1, 3, NULL, feat->bgTilesSubBG3, 1, 1);
    func_0200d1d8(&feat->screenMapMainBG3, 0, 3, NULL, feat->bgTilesMainBG3, 1, 1);
    func_0200d858(&feat->screenMapSubBG2, 0, 0, NULL);
    func_0200d858(&feat->screenMapSubBG3, 0, 0, NULL);
    func_0200d858(&feat->screenMapMainBG2, 0, 0, NULL);
    func_0200d858(&feat->screenMapMainBG3, 0, 0, NULL);

    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_SUB], feat->subPalette);
    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_MAIN], feat->mainPalette);

    BtlFeat22_LoadSprites(feat, 0);

    feat->unk_1FE        = 130;
    feat->unk_238        = 300;
    feat->mainBG2OffsetX = 0;
    feat->mainBG3OffsetX = 0;
    feat->mainBG3OffsetY = 0;
    feat->subBG3OffsetY  = I2F(16);
    feat->bgOffsetStep   = I2F(5);
    feat->unk_22C        = 0;
    feat->unk_22E        = 0;
    feat->unk_230        = 0;
    feat->unk_232        = 0;
    feat->animVariant    = 0;
    feat->animTimer      = 4;
    BtlFeat22_LoadBg2Frames(feat, 1, feat->animVariant);
    feat->unk_244 = 0;
    feat->unk_248 = 0;
    BtlFeat_ForEachEnmSnapshot(0, BtlFeat22_ResetTarget, feat);
    BtlFeat_ForEachEnmSnapshot(1, BtlFeat22_ResetTarget, feat);
    BtlFeat22_NextState(feat);
    return 0;
}

/// Per-target callback: arms a target once it scrolls into range and then hands
/// it to the "depart" update.
static void BtlFeat22_SweepTarget1(s32 engine, BtlFeatEnmSnapshot* target, void* args) {
    BtlFeat22* feat   = args;
    s32        value  = BtlCutIn_GetSnapshotScreenX(engine, target);
    s16        offset = (-feat->mainBG2OffsetX >> 12) + 512;

    if (target->beatSweep.caughtBySweep == 0) {
        if (value > (s32)(u16)(target->beatSweep.sweepOffsetX + offset)) {
            target->beatSweep.caughtBySweep = 1;
            BtlCutIn_SetSpecialKind(2);
            BtlActor_SetPendingCommand(&target->unit->actor, ACTOR_CMD_FEAT);
        }
    }
    if (target->beatSweep.caughtBySweep == 0) {
        return;
    }
    BtlCutIn_SetSnapshotScreenX(engine, target, (s16)(target->beatSweep.sweepOffsetX + offset));
}

/// Advances the screen scroll and switches the attack variant every four frames.
static s32 BtlFeat22_Phase1(BtlFeat22* feat) {
    if (feat->unk_244 >= I2F(8)) {
        feat->unk_244 = I2F(8);
    } else {
        feat->unk_248 += 0x171;
    }

    feat->subBG3OffsetY += -0x266;
    feat->subBG2OffsetY = feat->subBG3OffsetY;

    feat->mainBG3OffsetY += 0x4CD;
    feat->mainBG2OffsetY = feat->mainBG3OffsetY;

    if (feat->mainBG2OffsetX > I2F(456)) {
        feat->bgOffsetStep -= 0x11F;
        if (feat->unk_22E == 0) {
            feat->unk_22E = 1;
            EasyFade_FadeBothDisplays(FADER_LINEAR, 16, I2F(2));
        }
    }

    feat->animTimer--;
    if (feat->animTimer == 0) {
        feat->animTimer = 4;
        feat->animVariant++;
        feat->animVariant &= 3;
        BtlFeat22_LoadBg2Frames(feat, 0, feat->animVariant);
    }

    feat->unk_238 -= 20;
    feat->mainBG2OffsetX += feat->bgOffsetStep;
    feat->mainBG3OffsetX += feat->bgOffsetStep;
    feat->unk_1FE--;

    if (feat->mainBG2OffsetX > I2F(512)) {
        feat->mainBG2OffsetX = I2F(512);
        BtlFeat22_NextState(feat);
    }

    BtlFeat_ForEachEnmSnapshot(0, BtlFeat22_SweepTarget1, feat);
    BtlFeat_ForEachEnmSnapshot(1, BtlFeat22_SweepTarget1, feat);

    {
        s32 shrink = FX_Divide(feat->mainBG2OffsetY, I2F(3));

        BtlSprite_SetPosition(&feat->spriteMainLeft, (s16)(((feat->spriteMainLeftPosX - feat->mainBG2OffsetX) >> 12) + 256),
                              (s16)((feat->spriteMainLeftPosY - shrink) >> 12));
        BtlSprite_SetPosition(&feat->spriteMainRight, (s16)(((feat->spriteMainRightPosX - feat->mainBG2OffsetX) >> 12) + 256),
                              (s16)((feat->spriteMainRightPosY - shrink) >> 12));
    }
    return 0;
}

/// Second screen-attack load: layer C of both engines.
static s32 BtlFeat22_LoadPhase2(BtlFeat22* feat) {
    BtlFeat22_LoadBackground(7, G2S_GetBG2CharPtr, 0x7EC0);
    BtlFeat22_LoadBackground(8, G2S_GetBG3CharPtr, 0x3C40);
    BtlFeat22_LoadBackground(9, G2_GetBG2CharPtr, 0x7960);
    BtlFeat22_LoadBackground(10, G2_GetBG3CharPtr, 0x3DA0);

    BtlFeat22_ReleasePalettePacks(feat);

    BtlFeat22_LoadPalettes(feat, 19, 27, 12);

    BtlFeat22_ReleaseBg3Packs(feat);

    feat->packDataSubBG3[0]  = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, 26, 0);
    feat->bgTilesSubBG3[0]   = ((BgResourceData*)feat->packDataSubBG3[0]->buffer)->payload;
    feat->packDataMainBG3[0] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, 34, 0);
    feat->bgTilesMainBG3[0]  = ((BgResourceData*)feat->packDataMainBG3[0]->buffer)->payload;

    func_0200d1d8(&feat->screenMapSubBG2, 1, 2, NULL, feat->bgTilesSubBG2, 3, 1);
    func_0200d1d8(&feat->screenMapSubBG3, 1, 3, NULL, feat->bgTilesSubBG3, 1, 1);
    func_0200d1d8(&feat->screenMapMainBG2, 0, 2, NULL, feat->bgTilesMainBG2, 3, 1);
    func_0200d1d8(&feat->screenMapMainBG3, 0, 3, NULL, feat->bgTilesMainBG3, 1, 1);
    func_0200d858(&feat->screenMapSubBG2, 0, 0, NULL);
    func_0200d858(&feat->screenMapSubBG3, 0, 0, NULL);
    func_0200d858(&feat->screenMapMainBG2, 0, 0, NULL);
    func_0200d858(&feat->screenMapMainBG3, 0, 0, NULL);

    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_SUB], feat->subPalette);
    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_MAIN], feat->mainPalette);

    feat->unk_1FE        = 130;
    feat->unk_238        = 300;
    feat->mainBG2OffsetX = I2F(768);
    feat->mainBG3OffsetX = I2F(768);
    feat->mainBG3OffsetY = 0;
    feat->subBG3OffsetY  = I2F(16);
    feat->bgOffsetStep   = -I2F(5);
    feat->unk_22C        = 0;
    feat->unk_22E        = 0;
    feat->unk_244        = 0;
    feat->unk_232        = 0;
    feat->unk_244        = 0;
    feat->unk_248        = 0;
    feat->animVariant    = 0;
    feat->animTimer      = 4;
    BtlFeat22_LoadBg2Frames(feat, 1, feat->animVariant);
    feat->unk_230 = 0;
    BtlFeat22_LoadSprites(feat, 1);
    BtlFeat_ForEachEnmSnapshot(0, BtlFeat22_ResetTarget, feat);
    BtlFeat_ForEachEnmSnapshot(1, BtlFeat22_ResetTarget, feat);
    SndMgr_StartPlayingSE(SEIDX_SE_BEAT_SP_LV3_02);
    BtlFeat22_NextState(feat);
    return 0;
}

/// Mirror of `BtlFeat22_SweepTarget1` for the second half of the attack.
static void BtlFeat22_SweepTarget2(s32 engine, BtlFeatEnmSnapshot* target, void* args) {
    BtlFeat22* feat   = args;
    s32        value  = BtlCutIn_GetSnapshotScreenX(engine, target);
    s16        offset = (-feat->mainBG2OffsetX >> 12) + 432;

    if (target->beatSweep.caughtBySweep == 0) {
        if (value < (s32)(u16)(offset - target->beatSweep.sweepOffsetX)) {
            target->beatSweep.caughtBySweep = 1;
            BtlCutIn_SetSpecialKind(2);
            BtlActor_SetPendingCommand(&target->unit->actor, ACTOR_CMD_FEAT);
        }
    }
    if (target->beatSweep.caughtBySweep == 0) {
        return;
    }
    BtlCutIn_SetSnapshotScreenX(engine, target, (s16)(offset - target->beatSweep.sweepOffsetX));
}

/// Advances the second attack phase's screen scroll.
static s32 BtlFeat22_Phase2(BtlFeat22* feat) {
    feat->subBG3OffsetY += -0x266;
    feat->subBG2OffsetY = feat->subBG3OffsetY;

    feat->mainBG3OffsetY += 0x4CD;
    feat->mainBG2OffsetY = feat->mainBG3OffsetY;

    feat->animTimer--;
    if (feat->animTimer == 0) {
        feat->animTimer = 4;
        feat->animVariant++;
        feat->animVariant &= 3;
        BtlFeat22_LoadBg2Frames(feat, 1, feat->animVariant);
    }

    if (feat->mainBG2OffsetX < I2F(312)) {
        feat->bgOffsetStep += 0x11F;
        if (feat->unk_22E == 0) {
            feat->unk_22E = 1;
            EasyFade_FadeBothDisplays(FADER_LINEAR, 16, I2F(2));
        }
    }

    BtlFeat_ForEachEnmSnapshot(0, BtlFeat22_SweepTarget2, feat);
    BtlFeat_ForEachEnmSnapshot(1, BtlFeat22_SweepTarget2, feat);

    feat->unk_1FE--;
    feat->unk_238 -= 20;
    feat->mainBG2OffsetX += feat->bgOffsetStep;
    feat->mainBG3OffsetX += feat->bgOffsetStep;

    if (feat->mainBG2OffsetX < I2F(256)) {
        feat->mainBG2OffsetX = I2F(256);
        BtlFeat22_NextState(feat);
    }

    {
        s32 shrink = FX_Divide(feat->mainBG2OffsetY, I2F(3));

        BtlSprite_SetPosition(&feat->spriteMainLeft, (s16)(((feat->spriteMainLeftPosX - feat->mainBG2OffsetX) >> 12) + 768),
                              (s16)((feat->spriteMainLeftPosY - shrink) >> 12));
        BtlSprite_SetPosition(&feat->spriteMainRight, (s16)(((feat->spriteMainRightPosX - feat->mainBG2OffsetX) >> 12) + 768),
                              (s16)((feat->spriteMainRightPosY - shrink) >> 12));
    }
    return 0;
}

/// Third screen-attack load: layer D of both engines plus the full display setup.
static s32 BtlFeat22_LoadPhase3(BtlFeat22* feat) {
    BtlFeat22_LoadBackground(11, G2S_GetBG2CharPtr, 0x6280);
    BtlFeat22_LoadBackground(12, G2S_GetBG3CharPtr, 0x8000);
    BtlFeat22_LoadBackground(13, G2_GetBG2CharPtr, 0x6280);
    BtlFeat22_LoadBackground(14, G2_GetBG3CharPtr, 0x8000);

    g_DisplaySettings.controls[0].layers |= 2;
    g_DisplaySettings.controls[1].layers |= 2;

    Display_SetBGOffset(DISPLAY_MAIN, DISPLAY_BG1, 0, I2F(8));
    Display_SetBGOffset(DISPLAY_SUB, DISPLAY_BG1, 0, I2F(8));

    Display_InitSubBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 0, 5, 0, 0x14);
    Display_InitSubBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 2, 3, 1, 0x20C);
    Display_InitSubBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 4, 5, 1, 0x414);

    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 0, 1, 0, 0x4);
    Display_InitMainBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 2, 3, 1, 0x20C);
    Display_InitMainBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 4, 1, 1, 0x404);

    g_DisplaySettings.engineState[0].bgSettings[2].priority = 0;
    g_DisplaySettings.engineState[1].bgSettings[2].priority = 0;

    BtlFeat22_ReleasePalettePacks(feat);

    BtlFeat22_LoadPalettes(feat, 36, 45, 6);

    BtlFeat22_ReleaseBg3Packs(feat);

    feat->packDataSubBG3[0]  = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, 43, 0);
    feat->bgTilesSubBG3[0]   = ((BgResourceData*)feat->packDataSubBG3[0]->buffer)->payload;
    feat->packDataSubBG3[1]  = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, 44, 0);
    feat->bgTilesSubBG3[1]   = ((BgResourceData*)feat->packDataSubBG3[1]->buffer)->payload;
    feat->packDataMainBG3[0] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, 52, 0);
    feat->bgTilesMainBG3[0]  = ((BgResourceData*)feat->packDataMainBG3[0]->buffer)->payload;
    feat->packDataMainBG3[1] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, 53, 0);
    feat->bgTilesMainBG3[1]  = ((BgResourceData*)feat->packDataMainBG3[1]->buffer)->payload;

    func_0200d1d8(&feat->screenMapSubBG3, 1, 3, NULL, feat->bgTilesSubBG3, 1, 2);
    func_0200d1d8(&feat->screenMapMainBG3, 0, 3, NULL, feat->bgTilesMainBG3, 1, 2);

    feat->animVariant = 0;
    feat->animTimer   = 4;
    func_0200d858(&feat->screenMapSubBG3, 0, 1, NULL);
    func_0200d858(&feat->screenMapMainBG3, 0, 1, NULL);

    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_SUB], feat->subPalette);
    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_MAIN], feat->mainPalette);

    feat->unk_1FE        = 130;
    feat->unk_238        = 300;
    feat->mainBG2OffsetX = 0;
    feat->subBG2OffsetX  = 0;
    feat->mainBG3OffsetX = 0;
    feat->subBG3OffsetX  = 0;
    feat->subBG2OffsetY  = -I2F(552);
    feat->subBG3OffsetY  = feat->subBG2OffsetY - I2F(256);
    feat->mainBG2OffsetY = I2F(312);
    feat->mainBG3OffsetY = feat->mainBG2OffsetY + I2F(256);
    feat->bgOffsetStep   = I2F(5);
    feat->unk_22E        = 0;

    Display_Commit();
    feat->subBG3OffsetStep = 0;
    feat->unk_230          = 0;

    BtlFeat_SplashEnm_Spawn(5, 20, SEIDX_SE_BEAT_SP_LV3_HIT);
    BtlFeat_SplashBg_Spawn(DISPLAY_MAIN, 2, 2, 140);
    BtlFeat_SplashBg_Spawn(DISPLAY_SUB, 2, 2, 140);
    BtlFeat22_LoadBg2FramesThird(feat, 2, 0, feat->mainBG2OffsetY > 0);
    BtlFeat22_LoadSprites(feat, 2);
    feat->unk_230 = 0;
    SndMgr_StartPlayingSE(SEIDX_SE_BEAT_SP_LV3_03);
    BtlFeat22_NextState(feat);
    return 0;
}

/// Third attack phase: the scroll accelerates away from the camera.
static s32 BtlFeat22_Phase3(BtlFeat22* feat) {
    feat->subBG2OffsetY += feat->subBG3OffsetStep;
    feat->subBG3OffsetY = feat->subBG2OffsetY - I2F(256);
    feat->subBG3OffsetStep += 0x333;
    feat->mainBG2OffsetY += feat->bgOffsetStep;
    feat->mainBG3OffsetY = feat->mainBG2OffsetY + I2F(256);
    feat->bgOffsetStep += -0x266;

    if (feat->unk_230 == 0 && feat->mainBG2OffsetY < I2F(286)) {
        feat->unk_230 = 1;
        BtlFeat22_Awa_CreateTask(I2F(30), I2F(242), -0x1800);
        BtlFeat22_Awa_CreateTask(I2F(100), I2F(262), -0x2000);
        BtlFeat22_Awa_CreateTask(I2F(226), I2F(242), 0x1800);
        BtlFeat22_Awa_CreateTask(I2F(156), I2F(262), 0x2000);
    }

    if (feat->mainBG2OffsetY < I2F(100) && feat->unk_22E == 0) {
        feat->unk_22E = 1;
        EasyFade_FadeBothDisplays(FADER_LINEAR, 16, FX32_ONE);
    }

    feat->animTimer = 4;
    feat->animVariant++;
    feat->animVariant &= 1;

    if (feat->mainBG2OffsetY < 0) {
        BtlFeat22_NextState(feat);
    }

    BtlSprite_SetPosition(&feat->spriteMainLeft, (s16)((feat->spriteMainLeftPosX - feat->mainBG2OffsetX) >> 12),
                          (s16)(((feat->spriteMainLeftPosY - feat->mainBG2OffsetY) >> 12) + 256));
    BtlSprite_SetPosition(&feat->spriteMainRight, (s16)((feat->spriteMainRightPosX - feat->mainBG2OffsetX) >> 12),
                          (s16)(((feat->spriteMainRightPosY - feat->mainBG2OffsetY) >> 12) + 256));
    return 0;
}

static s32 BtlFeat22_StartShortWait(BtlFeat22* feat) {
    feat->unk_22C = 10;
    BtlFeat22_NextState(feat);
    return 2;
}

static s32 BtlFeat22_StartLongWait(BtlFeat22* feat) {
    feat->unk_22C = 30;
    BtlFeat22_NextState(feat);
    return 2;
}

static s32 BtlFeat22_Wait(BtlFeat22* feat) {
    if (feat->unk_22C) {
        feat->unk_22C--;
    } else {
        BtlFeat22_NextState(feat);
    }
    return 0;
}

static s32 BtlFeat22_FadeIn(BtlFeat22* feat) {
    EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x800);
    BtlFeat22_NextState(feat);
    return 0;
}

static s32 BtlFeat22_Init(TaskPool* pool, Task* task, void* args) {
    BtlFeat22* feat = task->data;

    MI_CpuSet(feat, 0, sizeof(BtlFeat22));
    BtlFeat22_Ended[0] = 0;
    feat->unk_224      = BtlList_GetHead(&gBattle->enemiesMain);
    feat->unk_228      = BtlList_GetHead(&gBattle->enemiesSub);
    BtlFeat22_SetStates(feat, BtlFeat22_States, "prcset_BtlFeat22");
    return 1;
}

static s32 BtlFeat22_Update(TaskPool* pool, Task* task, void* args) {
    BtlFeat22* feat = task->data;
    s32        result;

    if (feat->stateCallbacks[feat->stateCounter] == NULL) {
        return 0;
    }
    do {
        result = feat->stateCallbacks[feat->stateCounter](feat);
    } while (result == 2);
    if (result == 1) {
        return 0;
    }

    BtlSprite_Update(&feat->spriteMainLeft);
    BtlSprite_Update(&feat->spriteMainRight);

    Display_SetBGOffset(feat->screenMapSubBG2.engineId, feat->screenMapSubBG2.bgLayer, feat->mainBG2OffsetX,
                        feat->mainBG2OffsetY);
    Display_SetBGOffset(feat->screenMapSubBG3.engineId, feat->screenMapSubBG3.bgLayer, feat->subBG2OffsetX,
                        feat->subBG2OffsetY);
    Display_SetBGOffset(feat->screenMapMainBG2.engineId, feat->screenMapMainBG2.bgLayer, feat->mainBG3OffsetX,
                        feat->mainBG3OffsetY);
    Display_SetBGOffset(feat->screenMapMainBG3.engineId, feat->screenMapMainBG3.bgLayer, feat->subBG3OffsetX,
                        feat->subBG3OffsetY);
    return 1;
}

static s32 BtlFeat22_Render(TaskPool* pool, Task* task, void* args) {
    BtlFeat22* feat = task->data;

    BtlSprite_SetSortKey(&feat->spriteMainLeft, 3);
    BtlSprite_Render(&feat->spriteMainLeft);
    BtlSprite_SetSortKey(&feat->spriteMainRight, 3);
    BtlSprite_Render(&feat->spriteMainRight);
    return 1;
}

static s32 BtlFeat22_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlFeat22* feat = task->data;

    BtlFeat22_Ended[0] = 1;
    BtlFeat22_Release(feat);
    return 0;
}

static s32 BtlFeat22_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlFeat22_Init,
        .update     = BtlFeat22_Update,
        .render     = BtlFeat22_Render,
        .cleanup    = BtlFeat22_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}
