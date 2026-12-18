#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Partner/Joshua.h"
#include "Battle/Tasks/BtlCutIn.h"
#include "Battle/Tasks/BtlFeat.h"
#include "Display.h"
#include "Engine/Core/System.h"
#include "Engine/EasyTask.h"
#include "Engine/File/DatMgr.h"
#include "Engine/File/PacMgr.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/IO/Str.h"
#include "Engine/Math/Random.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Sound/SndMgr.h"
#include <nitro/gx.h>
#include <nitro/gx/gx.h>
#include <nitro/gx/gx_bg.h>
#include <nitro/gx/gx_bgcnt.h>
#include <nitro/mi/cpumem.h>
#include <nitro/reg.h>

typedef struct BtlFeat11 BtlFeat11;

typedef struct {
    fx32 values[9];
} BtlFeat11MeteorPositions;

/// One step of the state list; 2 runs the next step at once.
typedef s32 (*BtlFeat11State)(BtlFeat11*);

struct BtlFeat11 {
    /* 0x00 */ BtlFeat11State*  states;
    /* 0x04 */ u8               unk_04[0xC];
    /* 0x10 */ Data*            unk_10;
    /* 0x14 */ Data*            unk_14;
    /* 0x18 */ BgResource*      unk_18;
    /* 0x1C */ BgResource*      unk_1C;
    /* 0x20 */ BgResource*      unk_20;
    /* 0x24 */ BgResource*      unk_24;
    /* 0x28 */ u8               unk_28[0x8];
    /* 0x30 */ BgResource*      unk_30;
    /* 0x34 */ BgResource*      unk_34;
    /* 0x38 */ BgResource*      unk_38;
    /* 0x3C */ BgResource*      unk_3C;
    /* 0x40 */ u8               unk_40[0xA0];
    /* 0xE0 */ PaletteResource* unk_E0;
    /* 0xE4 */ PaletteResource* unk_E4;
    /* 0xE8 */ s32              unk_E8;
    /* 0xEC */ s32              unk_EC;
    /* 0xF0 */ s32              unk_F0;
    /* 0xF4 */ s32              unk_F4;
    /* 0xF8 */ s32              unk_F8;
    /* 0xFC */ s32              unk_FC;
    /* 0x100 */ s32             unk_100;
    /* 0x104 */ u8              unk_104[0x2];
    /* 0x106 */ u16             unk_106;
    /* 0x108 */ s16             unk_108;
    /* 0x10A */ u8              unk_10A[0x2];
    /* 0x10C */ void*           unk_10C;
    /* 0x110 */ void*           unk_110;
    /* 0x114 */ u16             unk_114;
    /* 0x116 */ u16             unk_116;
    /* 0x118 */ u16             unk_118;
    /* 0x11A */ u16             unk_11A;
    /* 0x11C */ u8              unk_11C[0x18];
    /* 0x134 */ s16             unk_134;
    /* 0x136 */ s16             unk_136;
    /* 0x138 */ s16             unk_138;
    /* 0x13A */ u8              unk_13A[0x2];
}; // Size: 0x13C

static void func_ov005_020ed134(BtlFeat11* feat);
static void func_ov005_020ed158(BtlFeat11* feat, BtlFeat11State* states);
static void func_ov005_020ed160(BtlFeat11* feat);
static s32  func_ov005_020ed234(BtlFeat11* feat);
static s32  func_ov005_020ed23c(BtlFeat11* feat);
static s32  func_ov005_020ed524(BtlFeat11* feat);
static s32  func_ov005_020ed7ac(BtlFeat11* feat);
static s32  func_ov005_020edb7c(BtlFeat11* feat);
static s32  func_ov005_020edcbc(BtlFeat11* feat);
static s32  func_ov005_020edcd8(BtlFeat11* feat);
static s32  func_ov005_020edcf4(BtlFeat11* feat);
static void func_ov005_020edd1c(BtlFeat11* feat);
static s32  BtlFeat11_Init(TaskPool* pool, Task* task, void* args);
static s32  BtlFeat11_Update(TaskPool* pool, Task* task, void* args);
static s32  BtlFeat11_Render(TaskPool* pool, Task* task, void* args);
static s32  BtlFeat11_Destroy(TaskPool* pool, Task* task, void* args);
static s32  BtlFeat11_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

u32 BtlFeat11_Ended[6];

static BtlFeat11State data_ov005_020f0a18[9] = {
    func_ov005_020ed524, func_ov005_020ed7ac, func_ov005_020edb7c, func_ov005_020edcbc, func_ov005_020edcf4,
    func_ov005_020edcd8, func_ov005_020edcf4, func_ov005_020ed23c, func_ov005_020ed234,
};

const TaskHandle Tsk_BtlFeat11 = {"Tsk_BtlFeat11", BtlFeat11_RunTask, sizeof(BtlFeat11)};

static const BtlFeat11MeteorPositions data_ov005_020f0724 = {
    {-0x14000, 0x32000, 0x64000, 0, -0x32000, -0x64000, 0x32000, 0x96000, 0xC8000}
};

// The initializer checks for a missing pack before reading the sub-screen palette.
static inline void* BtlPlayer02_GetSubPaletteData(Data* pack) {
    PackEntry* entries = (pack->buffer + sizeof(PackHeader));
    return (u8*)entries + entries[1].offset;
}

static inline void BtlPlayer02_InitSpecialMainBG2(void) {
    // The field order here improves the retail instruction match.
    DisplayBGSettings* bgMain2 = Display_GetBG2Settings(DISPLAY_MAIN);
    bgMain2->bgMode            = DISPLAY_BGMODE_TEXT;
    bgMain2->screenSizeText    = GX_BG_SIZE_TEXT_512x256;
    bgMain2->colorMode         = GX_BG_COLORS_16;
    bgMain2->screenBase        = 2;
    bgMain2->extPlttSlot       = 1;
    bgMain2->charBase          = 3;
    REG_BG2CNT                 = (REG_BG2CNT & 0x43) | 0x420C;
}

static inline void BtlPlayer02_InitSpecialSubBG3(void) {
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
}

static void func_ov005_020ed134(BtlFeat11* feat) {
    feat->unk_108 = (feat->unk_108 + 1);
    feat->unk_134 = 0;
    feat->unk_136 = 0;
    feat->unk_138 = 0;
}

static void func_ov005_020ed158(BtlFeat11* feat, BtlFeat11State* states) {
    feat->states = states;
}

static void func_ov005_020ed160(BtlFeat11* feat) {
    BtlFeat11_Ended[0] = 1;
    BgResMgr_ReleaseChar(g_BgResourceManagers[1], feat->unk_1C);
    BgResMgr_ReleaseChar(g_BgResourceManagers[0], feat->unk_18);
    BgResMgr_ReleaseScreen(g_BgResourceManagers[1], feat->unk_24);
    BgResMgr_ReleaseScreen(g_BgResourceManagers[0], feat->unk_20);
    BgResMgr_ReleaseChar(g_BgResourceManagers[1], feat->unk_34);
    BgResMgr_ReleaseChar(g_BgResourceManagers[0], feat->unk_30);
    BgResMgr_ReleaseScreen(g_BgResourceManagers[1], feat->unk_3C);
    BgResMgr_ReleaseScreen(g_BgResourceManagers[0], feat->unk_38);
    PaletteMgr_ReleaseResource(g_PaletteManagers[1], feat->unk_E4);
    PaletteMgr_ReleaseResource(g_PaletteManagers[0], feat->unk_E0);
    DatMgr_ReleaseData(feat->unk_10);
    DatMgr_ReleaseData(feat->unk_14);
}

static s32 func_ov005_020ed234(BtlFeat11* feat) {
    return 1;
}

// Nonmatching
static s32 func_ov005_020ed23c(BtlFeat11* feat) {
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
    BtlPlayer02_InitSpecialMainBG2();
    Display_InitMainBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 4, 1, 1, 0x404);
    g_DisplaySettings.engineState[0].bgSettings[0].priority = 1;
    g_DisplaySettings.engineState[0].bgSettings[1].priority = 2;
    g_DisplaySettings.engineState[0].bgSettings[2].priority = 2;
    g_DisplaySettings.engineState[0].bgSettings[3].priority = 3;
    g_DisplaySettings.engineState[0].bgSettings[0].mosaic   = 0;
    g_DisplaySettings.engineState[0].bgSettings[1].mosaic   = 0;
    g_DisplaySettings.engineState[0].bgSettings[2].mosaic   = 0;
    g_DisplaySettings.engineState[0].bgSettings[3].mosaic   = 0;
    Display_SetMainLayers(31);
    g_DisplaySettings.controls[1].bgMode = GX_BGMODE_0;
    GXs_SetGraphicsMode(GX_BGMODE_0);
    Display_InitSubBG0(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_256, 6, 5, 0, 0x4694);
    Display_InitSubBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_256, 0, 1, 0, 0x4084);
    Display_InitSubBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_256, 2, 3, 1, 0x428C);
    BtlPlayer02_InitSpecialSubBG3();
    g_DisplaySettings.engineState[1].bgSettings[0].priority = 1;
    g_DisplaySettings.engineState[1].bgSettings[1].priority = 2;
    g_DisplaySettings.engineState[1].bgSettings[2].priority = 2;
    g_DisplaySettings.engineState[1].bgSettings[3].priority = 3;
    g_DisplaySettings.engineState[1].bgSettings[0].mosaic   = 0;
    g_DisplaySettings.engineState[1].bgSettings[1].mosaic   = 0;
    g_DisplaySettings.engineState[1].bgSettings[2].mosaic   = 0;
    g_DisplaySettings.engineState[1].bgSettings[3].mosaic   = 0;
    Display_SetSubLayers(30);
    g_DisplaySettings.engineState[0].blendMode = 1;
    Display_SetBlendLayers(0, 1, 62);
    Display_SetBlendCoeffs(0, 6, 10);
    g_DisplaySettings.engineState[1].blendMode = 1;
    Display_SetBlendLayers(1, 1, 62);
    Display_SetBlendCoeffs(1, 6, 10);
    g_DisplaySettings.controls[0].windows |= 4;
    g_DisplaySettings.engineState[0].windowObj            = 8;
    g_DisplaySettings.engineState[0].windowObjEffects     = 0;
    g_DisplaySettings.engineState[0].windowOutside        = 23;
    g_DisplaySettings.engineState[0].windowOutsideEffects = 0;
    g_DisplaySettings.controls[1].windows |= 4;
    g_DisplaySettings.engineState[1].windowObj            = 8;
    g_DisplaySettings.engineState[1].windowObjEffects     = 0;
    g_DisplaySettings.engineState[1].windowOutside        = 23;
    g_DisplaySettings.engineState[1].windowOutsideEffects = 0;
    g_DisplaySettings.controls[0].hBlank                  = 0;
    g_DisplaySettings.controls[1].hBlank                  = 0;
    Display_Commit();
    func_ov005_020ed134(feat);
    return 0;
}

// Nonmatching
static s32 func_ov005_020ed524(BtlFeat11* feat) {
    g_DisplaySettings.engineState[0].blendMode = 1;
    Display_SetBlendLayers(0, 0, 47);
    g_DisplaySettings.engineState[1].blendMode = 1;
    Display_SetBlendLayers(1, 0, 47);
    Display_InitSubBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 0, 3, 0, 0xC);
    Display_InitSubBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 2, 3, 1, 0x20C);
    Display_InitSubBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 4, 5, 1, 0x4414);
    g_DisplaySettings.engineState[1].bgSettings[0].priority = 0;
    g_DisplaySettings.engineState[1].bgSettings[1].priority = 1;
    g_DisplaySettings.engineState[1].bgSettings[2].priority = 2;
    g_DisplaySettings.engineState[1].bgSettings[3].priority = 3;
    g_DisplaySettings.engineState[1].bgSettings[0].mosaic   = 0;
    g_DisplaySettings.engineState[1].bgSettings[1].mosaic   = 0;
    g_DisplaySettings.engineState[1].bgSettings[2].mosaic   = 0;
    g_DisplaySettings.engineState[1].bgSettings[3].mosaic   = 0;
    Display_SetSubLayers(LAYER_BG1 | LAYER_BG2 | LAYER_BG3);
    // Keep the masked sprite-layer update for the retail instruction match.
    g_DisplaySettings.controls[DISPLAY_SUB].layers = (g_DisplaySettings.controls[DISPLAY_SUB].layers & ~LAYER_OBJ) | LAYER_OBJ;
    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 0, 3, 0, 0xC);
    Display_InitMainBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 2, 3, 1, 0x20C);
    Display_InitMainBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 4, 1, 1, 0x4404);
    g_DisplaySettings.engineState[0].bgSettings[0].priority = 0;
    g_DisplaySettings.engineState[0].bgSettings[1].priority = 1;
    g_DisplaySettings.engineState[0].bgSettings[2].priority = 2;
    g_DisplaySettings.engineState[0].bgSettings[3].priority = 3;
    g_DisplaySettings.engineState[0].bgSettings[0].mosaic   = 0;
    g_DisplaySettings.engineState[0].bgSettings[1].mosaic   = 0;
    g_DisplaySettings.engineState[0].bgSettings[2].mosaic   = 0;
    g_DisplaySettings.engineState[0].bgSettings[3].mosaic   = 0;
    Display_SetMainLayers(LAYER_BG0 | LAYER_BG1 | LAYER_BG2 | LAYER_BG3 | LAYER_OBJ);
    Display_SetBGOffset(DISPLAY_MAIN, DISPLAY_BG1, 0, 0x8000);
    Display_SetBGOffset(DISPLAY_SUB, DISPLAY_BG1, 0, 0x8000);
    g_DisplaySettings.controls[0].hBlank = 1;
    g_DisplaySettings.controls[1].hBlank = 1;
    Display_Commit();
    func_ov005_020ed134(feat);
    return 2;
}

static s32 func_ov005_020ed7ac(BtlFeat11* feat) {
    Data* temp_r0;
    Data* subPalettePack;
    Data* temp_r2;
    Data* temp_r2_4;
    Data* temp_r2_7;
    Data* temp_r2_9;
    void* var_r1;
    void* var_r1_2;
    void* var_r1_3;
    void* var_r1_4;
    void* var_r4;
    void* subPaletteData;
    void* var_r4_3;
    void* var_r4_4;
    void* var_r5;
    void* var_r5_2;

    feat->unk_14 = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial2, 1, 0);
    feat->unk_10 = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial2, 3, 0);
    temp_r2      = feat->unk_14;
    var_r1       = Data_GetPackEntryData(temp_r2, 3);
    var_r4       = Data_GetPackEntryData(temp_r2, 4);
    temp_r0      = feat->unk_10;
    var_r5       = Data_GetPackEntryData(temp_r0, 2);
    feat->unk_30 = BgResMgr_AllocChar32(g_BgResourceManagers[0], var_r1,
                                        g_DisplaySettings.engineState[0].bgSettings[3].charBase, 0, 31584);
    feat->unk_38 =
        BgResMgr_AllocScreen(g_BgResourceManagers[0], var_r4, g_DisplaySettings.engineState[0].bgSettings[3].screenBase,
                             g_DisplaySettings.engineState[0].bgSettings[3].screenSizeText);
    feat->unk_E0 = PaletteMgr_AllocPalette(g_PaletteManagers[0], var_r5, 0, 0, 8);
    PaletteMgr_Flush(g_PaletteManagers[0], feat->unk_E0);
    temp_r2_4      = feat->unk_14;
    var_r1_2       = Data_GetPackEntryData(temp_r2_4, 1);
    var_r5_2       = Data_GetPackEntryData(temp_r2_4, 2);
    subPalettePack = feat->unk_10;
    if (subPalettePack == NULL) {
        subPaletteData = NULL;
    } else {
        subPaletteData = BtlPlayer02_GetSubPaletteData(subPalettePack);
    }
    feat->unk_34 = BgResMgr_AllocChar32(g_BgResourceManagers[1], var_r1_2,
                                        g_DisplaySettings.engineState[1].bgSettings[3].charBase, 0, 31584);
    feat->unk_3C =
        BgResMgr_AllocScreen(g_BgResourceManagers[1], var_r5_2, g_DisplaySettings.engineState[1].bgSettings[3].screenBase,
                             g_DisplaySettings.engineState[1].bgSettings[3].screenSizeText);
    feat->unk_E4 = PaletteMgr_AllocPalette(g_PaletteManagers[1], subPaletteData, 0, 0, 8);
    PaletteMgr_Flush(g_PaletteManagers[1], feat->unk_E4);
    temp_r2_7    = feat->unk_10;
    var_r1_3     = Data_GetPackEntryData(temp_r2_7, 5);
    var_r4_3     = Data_GetPackEntryData(temp_r2_7, 6);
    feat->unk_18 = BgResMgr_AllocChar32(g_BgResourceManagers[0], var_r1_3,
                                        g_DisplaySettings.engineState[0].bgSettings[2].charBase, 0, 0x8000);
    feat->unk_20 =
        BgResMgr_AllocScreen(g_BgResourceManagers[0], var_r4_3, g_DisplaySettings.engineState[0].bgSettings[2].screenBase,
                             g_DisplaySettings.engineState[0].bgSettings[2].screenSizeText);
    temp_r2_9    = feat->unk_10;
    var_r1_4     = Data_GetPackEntryData(temp_r2_9, 3);
    var_r4_4     = Data_GetPackEntryData(temp_r2_9, 4);
    feat->unk_1C = BgResMgr_AllocChar32(g_BgResourceManagers[1], var_r1_4,
                                        g_DisplaySettings.engineState[1].bgSettings[2].charBase, 0, 0x8000);
    feat->unk_24 =
        BgResMgr_AllocScreen(g_BgResourceManagers[1], var_r4_4, g_DisplaySettings.engineState[1].bgSettings[2].screenBase,
                             g_DisplaySettings.engineState[1].bgSettings[2].screenSizeText);
    feat->unk_E8    = 0;
    feat->unk_EC    = 0;
    feat->unk_F0    = 0;
    feat->unk_EC    = 0;
    feat->unk_F0    = 0;
    feat->unk_F4    = 0;
    feat->unk_F8    = 0;
    *&feat->unk_114 = 0;
    *&feat->unk_116 = 0;
    *&feat->unk_118 = 0;
    *&feat->unk_11A = 0;
    *&feat->unk_106 = 0;
    BtlFeat_SplashEnm_Spawn(4, 45, 368);
    BtlFeat_SplashBg_Spawn(0, 1, 1, 250);
    BtlFeat_SplashBg_Spawn(1, 1, 1, 250);
    BtlFeat10_Aura_CreateTask(&gBattle->specialPool, 0, 1);
    BtlFeat10_Aura_CreateTask(&gBattle->specialPool, 1, 1);
    SndMgr_StartPlayingSE(367);
    func_ov005_020ed134(feat);
    return 0;
}

static s32 func_ov005_020edb7c(BtlFeat11* feat) {
    BtlFeat11MeteorPositions positions = data_ov005_020f0724;
    u16                      spawnTimer;
    u16                      positionIndex;

    spawnTimer = feat->unk_106;
    if (spawnTimer == 0) {
        feat->unk_106 = 6;
    } else {
        feat->unk_106 = (spawnTimer - 1);
        return 0;
    }
    if (feat->unk_11A & 1) {
        positionIndex = feat->unk_114;
        BtlFeat11_Meteo_CreateTask(0, 0x100000 - positions.values[positionIndex]);
        feat->unk_114 = (feat->unk_114 + 1);
    } else {
        positionIndex = feat->unk_114;
        BtlFeat11_Meteo_CreateTask(1, positions.values[positionIndex]);
        feat->unk_116 = (feat->unk_116 + 1);
    }
    if (feat->unk_11A == 1) {
        EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x800);
    }
    feat->unk_11A = (feat->unk_11A + 1);
    if (feat->unk_116 == 9) {
        if (feat->unk_118 == 1) {
            EasyFade_FadeBothDisplays(FADER_LINEAR, 16, 3277);
            func_ov005_020ed134(feat);
        } else {
            feat->unk_114 = 0;
            feat->unk_116 = 0;
            feat->unk_118 = (feat->unk_118 + 1);
            feat->unk_11A = 0;
        }
    }
    return 0;
}

static s32 func_ov005_020edcbc(BtlFeat11* feat) {
    *&feat->unk_114 = 0xA;
    func_ov005_020ed134(feat);
    return 2;
}

static s32 func_ov005_020edcd8(BtlFeat11* feat) {
    *&feat->unk_114 = 0x1E;
    func_ov005_020ed134(feat);
    return 2;
}

static s32 func_ov005_020edcf4(BtlFeat11* feat) {
    u16 temp_r2;

    temp_r2 = feat->unk_114;
    if (temp_r2) {
        feat->unk_114 = (temp_r2 - 1);
    } else {
        func_ov005_020ed134(feat);
    }
    return 0;
}

static void func_ov005_020edd1c(BtlFeat11* feat) {
    MI_CpuSet(feat, 0, sizeof(BtlFeat11));
    BtlFeat11_Ended[0] = 0;
    feat->unk_10C      = BtlList_GetHead(&gBattle->enemiesMain);
    feat->unk_110      = BtlList_GetHead(&gBattle->enemiesSub);
    func_ov005_020ed158(feat, data_ov005_020f0a18);
}

static s32 BtlFeat11_Init(TaskPool* pool, Task* task, void* args) {
    func_ov005_020edd1c(task->data);
    return 1;
}

static s32 BtlFeat11_Update(TaskPool* pool, Task* task, void* args) {
    s32        verticalScroll;
    s32        temp_r0;
    s32        temp_r0_2;
    s32        temp_r0_3;
    s32        temp_r0_4;
    s32        temp_r0_5;
    s32        temp_r0_6;
    s32        temp_r0_7;
    s32        temp_r2;
    s32        temp_r2_2;
    s32        temp_r2_3;
    BtlFeat11* feat = task->data;

    if (feat->states[feat->unk_108] == 0) {
        return 0;
    }
    temp_r2      = feat->unk_E8 - 0xC000;
    feat->unk_E8 = temp_r2;
    Display_SetBGOffset(DISPLAY_MAIN, DISPLAY_BG3, 0, temp_r2);
    Display_SetBGOffset(DISPLAY_SUB, DISPLAY_BG3, 0, feat->unk_E8);
    if (SysControl.buttonState.pressedButtons & 0x200) {
        func_0200f8f8((StrListOwner*)&gBattle->specialPool);
    }
    temp_r2_2 = RNG_Next(4) + 4;
    temp_r0   = feat->unk_F4;
    if (feat->unk_FC) {
        temp_r0_2    = temp_r0 + (temp_r2_2 << 0xC);
        feat->unk_F4 = temp_r0_2;
        if (temp_r0_2 > 0) {
            feat->unk_F4 = 0;
            feat->unk_FC = 0;
        }
    } else {
        temp_r0_3    = temp_r0 - (temp_r2_2 << 0xC);
        feat->unk_F4 = temp_r0_3;
        if (temp_r0_3 < 0) {
            feat->unk_F4 = 0;
            feat->unk_FC = 1;
        }
    }
    temp_r2_3 = RNG_Next(4) + 4;
    temp_r0_4 = feat->unk_F8;
    if (feat->unk_100) {
        temp_r0_5    = temp_r0_4 + (temp_r2_3 << 0xC);
        feat->unk_F8 = temp_r0_5;
        if (temp_r0_5 > 0) {
            feat->unk_F8  = 0;
            feat->unk_100 = 0;
        }
    } else {
        temp_r0_6    = temp_r0_4 - (temp_r2_3 << 0xC);
        feat->unk_F8 = temp_r0_6;
        if (temp_r0_6 < 0) {
            feat->unk_F8  = 0;
            feat->unk_100 = 1;
        }
    }
    feat->unk_EC = (feat->unk_EC + 0x3000);
    feat->unk_F0 += 0x6000;
    verticalScroll = feat->unk_F0;
    Display_SetBGOffset(DISPLAY_MAIN, DISPLAY_BG2, feat->unk_EC + feat->unk_F4, feat->unk_F8 - verticalScroll);
    Display_SetBGOffset(DISPLAY_SUB, DISPLAY_BG2, feat->unk_F4 - feat->unk_EC, feat->unk_F8 - feat->unk_F0);
    do {
        temp_r0_7 = feat->states[feat->unk_108](feat);
    } while (temp_r0_7 == 2);
    if (temp_r0_7 != 1) {
        return 1;
    }
    return 0;
}

static s32 BtlFeat11_Render(TaskPool* pool, Task* task, void* args) {
    return 1;
}

static s32 BtlFeat11_Destroy(TaskPool* pool, Task* task, void* args) {
    func_ov005_020ed160(task->data);
    return 1;
}

static s32 BtlFeat11_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlFeat11_Init,
        .update     = BtlFeat11_Update,
        .render     = BtlFeat11_Render,
        .cleanup    = BtlFeat11_Destroy,
    };
    return stages.iter[stage](pool, task, args);
}
