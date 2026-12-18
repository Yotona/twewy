#include "Battle/BattleRegion.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Partner/Joshua.h"
#include "Battle/Tasks/BtlCutIn.h"
#include "Battle/Tasks/BtlFeat.h"
#include "Display.h"
#include "Engine/EasyTask.h"
#include "Engine/File/DatMgr.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/Math/Random.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/ScreenMapper.h"
#include "Engine/Sound/SndMgr.h"
#include <nitro/fx.h>
#include <nitro/gx.h>
#include <nitro/gx/gx.h>
#include <nitro/gx/gx_bg.h>
#include <nitro/gx/gx_bgcnt.h>
#include <nitro/mi/cpumem.h>
#include <nitro/reg.h>

/// One of the fifteen reusable objects in Joshua's third special attack.
typedef struct BtlFeat12Object {
    /* 0x00 */ s32          active;
    /* 0x04 */ BattleSprite sprite;
    /* 0x64 */ u16          animation;
    /* 0x66 */ u16          unk_66;
    /* 0x68 */ s32          x;
    /* 0x6C */ s32          y;
    /* 0x70 */ s32          scale;
    /* 0x74 */ s32          rotation;
    /* 0x78 */ s32          velocityX;
    /* 0x7C */ s32          velocityY;
    /* 0x80 */ s32          rotationSpeed;
    /* 0x84 */ s32          scaleSpeed;
} BtlFeat12Object;

typedef struct BtlFeat12 BtlFeat12;

typedef struct {
    u16 entries[4][3];
} BtlFeat12ScreenPacks;

/// One step of the state list; 2 runs the next step at once, 1 ends the task.
typedef s32 (*BtlFeat12State)(BtlFeat12*);

/// Joshua's third special attack: the falling objects plus four background layers on both screens.
struct BtlFeat12 {
    /* 0x000 */ BtlFeat12State*  states;
    /* 0x004 */ u32              unk_004;
    /* 0x008 */ BtlFeat12Object  objects[15];
    /* 0x800 */ u16              sequence;
    /* 0x802 */ u16              unk_802;
    /* 0x804 */ s32              spawned;
    /* 0x808 */ Data*            pack;
    /* 0x80C */ Data*            screenData[4];
    /* 0x81C */ BgResource*      chars[4];
    /* 0x82C */ ScreenMapEntry   screens[4];
    /* 0x8CC */ void*            tiles0[4];
    /* 0x8DC */ void*            tiles1[2];
    /* 0x8E4 */ void*            tiles2[1];
    /* 0x8E8 */ void*            tiles3[2];
    /* 0x8F0 */ PaletteResource* palettes[2];
    /* 0x8F8 */ u8               unk_8F8[0x12];
    /* 0x90A */ u16              unk_90A;
    /* 0x90C */ s16              stateIndex;
    /* 0x90E */ u16              unk_90E;
    /* 0x910 */ s32              unk_910;
    /* 0x914 */ s32              unk_914;
    /* 0x918 */ s32              unk_918;
    /* 0x91C */ s32              unk_91C;
    /* 0x920 */ s32              unk_920;
    /* 0x924 */ s32              unk_924;
    /* 0x928 */ s32              unk_928;
    /* 0x92C */ s32              unk_92C;
    /* 0x930 */ void*            unk_930;
    /* 0x934 */ void*            unk_934;
    /* 0x938 */ s16              unk_938;
    /* 0x93A */ s16              unk_93A;
    /* 0x93C */ u16              unk_93C;
    /* 0x93E */ u16              unk_93E;
    /* 0x940 */ u16              unk_940;
    /* 0x942 */ u8               unk_942[0x6];
    /* 0x948 */ s32              unk_948;
    /* 0x94C */ s32              unk_94C;
    /* 0x950 */ s32              unk_950;
    /* 0x954 */ u32              unk_954;
    /* 0x958 */ s16              timers[3];
    /* 0x95E */ u16              unk_95E;
}; // Size: 0x960

static void func_ov005_020ee484(BtlFeat12* feat);
static void func_ov005_020ee4a8(BtlFeat12* feat, BtlFeat12State* states);
static s32  func_ov005_020ee4b0(BtlFeat12* feat);
static s32  func_ov005_020ee4b8(BtlFeat12* feat);
static s32  func_ov005_020ee798(BtlFeat12* feat);
static s32  func_ov005_020ee848(BtlFeat12* feat);
static void func_ov005_020eea28(BtlFeat12* feat, u16 arg1);
static s32  func_ov005_020eeb4c(BtlFeat12* feat);
static s32  func_ov005_020eef64(BtlFeat12* feat);
static void func_ov005_020ef05c(BtlFeat12* self, u16 elapsed);
static s32  func_ov005_020ef28c(BtlFeat12* feat);
static s32  func_ov005_020ef6c0(BtlFeat12* feat);
static void func_ov005_020ef8c4(BtlFeat12* feat);
static s32  func_ov005_020efa6c(BtlFeat12* feat);
static s32  func_ov005_020efa88(BtlFeat12* feat);
static s32  func_ov005_020efaa4(BtlFeat12* feat);
static s32  func_ov005_020efacc(BtlFeat12* feat);
static void func_ov005_020efaf4(void);
static void func_ov005_020efb0c(BtlFeat12* feat);
static s32  BtlFeat12_Init(TaskPool* pool, Task* task, void* args);
static s32  BtlFeat12_Update(TaskPool* pool, Task* task, void* args);
static s32  BtlFeat12_Render(TaskPool* pool, Task* task, void* args);
static s32  BtlFeat12_Destroy(TaskPool* pool, Task* task, void* args);
static s32  BtlFeat12_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static BtlFeat12State data_ov005_020f0a74[13] = {
    func_ov005_020ee848, func_ov005_020eeb4c, func_ov005_020efacc, func_ov005_020eef64, func_ov005_020ee798,
    func_ov005_020ef28c, func_ov005_020efacc, func_ov005_020ef6c0, func_ov005_020efa88, func_ov005_020efaa4,
    func_ov005_020efa6c, func_ov005_020ee4b8, func_ov005_020ee4b0,
};

static s32 data_ov005_020f0aa8[94] = {
    0xFFFFF800, 0xFFFFD000, 0x00000000, 0x00000029, 0xFFFFF000, 0x00000800, 0x00000003, 0x00000052, 0x00000B33, 0x00001000,
    0x00000001, 0x00000052, 0x00002000, 0xFFFFF333, 0x00000002, 0x00000052, 0x00001000, 0xFFFFF800, 0x00000000, 0x00000052,
    0xFFFFF800, 0x00002000, 0x00000000, 0x00000052, 0x00000CCD, 0xFFFFD000, 0x00000004, 0x00000052, 0xFFFFE000, 0xFFFFF000,
    0x00000004, 0x00000029, 0x00001333, 0x00000CCD, 0x00000002, 0x00000052, 0x00003000, 0xFFFFE800, 0x00000000, 0x00000052,
    0xFFFFE800, 0xFFFFF000, 0x00000005, 0x00000052, 0x00000800, 0x00001800, 0x00000002, 0x00000052, 0x0000199A, 0xFFFFF000,
    0x00000000, 0x00000029, 0xFFFFF4CD, 0xFFFFE000, 0x00000004, 0x00000052, 0x00000800, 0x00001800, 0x00000005, 0x00000052,
    0x00001000, 0xFFFFFCCD, 0x00000000, 0x00000052, 0xFFFFDB33, 0xFFFFF000, 0x00000004, 0x00000052, 0xFFFFF000, 0xFFFFF4CD,
    0x00000002, 0x00000029, 0x00003333, 0x00000CCD, 0x00000005, 0x00000052, 0x00002800, 0xFFFFF000, 0x00000000, 0x00000029,
    0xFFFFE000, 0x00000800, 0x00000004, 0x00000052, 0x00001B33, 0x00001000, 0x00000000, 0x00000052, 0x00000000, 0x00000000,
    0,          0,          0,          0,
};

static const u16 data_ov005_020f0770[6] = {7, 8, 9, 7, 8, 9};

const TaskHandle Tsk_BtlFeat12 = {"Tsk_BtlFeat12", BtlFeat12_RunTask, sizeof(BtlFeat12)};

static const BtlFeat12ScreenPacks data_ov005_020f078c = {
    {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}, {10, 11, 12}}
};

static const BattleSpriteAnim data_ov005_020f07a4[6] = {
    {4, 6, 5, 0},
    {4, 6, 5, 1},
    {4, 6, 5, 2},
    {4, 6, 5, 3},
    {4, 6, 5, 4},
    {4, 6, 5, 5},
};

static const BattleSpriteAnim data_ov005_020f07d4[6] = {
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 2},
    {1, 3, 2, 3},
    {1, 3, 2, 4},
    {1, 3, 2, 5},
};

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

/// Read a trajectory word using the retail overlay's data/BSS boundary.
static s32 BtlFeat12_TrajectoryWord(u32 wordIndex) {
    enum {
        INITIALIZED_WORDS = sizeof(data_ov005_020f0aa8) / sizeof(data_ov005_020f0aa8[0])
    };
    if (wordIndex < INITIALIZED_WORDS)
        return data_ov005_020f0aa8[wordIndex];
    if (wordIndex == INITIALIZED_WORDS)
        return BtlFeat10_Ended[0];
    if (wordIndex == INITIALIZED_WORDS + 1)
        return data_ov005_020f0c24[0];
    return BtlFeat11_Ended[wordIndex - (INITIALIZED_WORDS + 2)];
}

static void func_ov005_020ee484(BtlFeat12* feat) {
    feat->stateIndex = (feat->stateIndex + 1);
    feat->timers[0]  = 0;
    feat->timers[1]  = 0;
    feat->timers[2]  = 0;
}

static void func_ov005_020ee4a8(BtlFeat12* feat, BtlFeat12State* states) {
    feat->states = states;
}

static s32 func_ov005_020ee4b0(BtlFeat12* feat) {
    return 1;
}

// Nonmatching
static s32 func_ov005_020ee4b8(BtlFeat12* feat) {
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
    Display_Commit();
    func_ov005_020ee484(feat);
    return 0;
}

static s32 func_ov005_020ee798(BtlFeat12* feat) {
    BgResMgr_ReleaseChar(g_BgResourceManagers[0], feat->chars[0]);
    feat->chars[0] = NULL;
    BgResMgr_ReleaseChar(g_BgResourceManagers[0], feat->chars[2]);
    feat->chars[2] = NULL;
    BgResMgr_ReleaseChar(g_BgResourceManagers[1], feat->chars[1]);
    feat->chars[1] = NULL;
    BgResMgr_ReleaseChar(g_BgResourceManagers[1], feat->chars[3]);
    feat->chars[3] = NULL;
    PaletteMgr_ReleaseResource(g_PaletteManagers[0], feat->palettes[0]);
    feat->palettes[0] = NULL;
    PaletteMgr_ReleaseResource(g_PaletteManagers[1], feat->palettes[1]);
    feat->palettes[1] = NULL;
    func_ov005_020ee484(feat);
    return 2;
}

static s32 func_ov005_020ee848(BtlFeat12* feat) {
    g_DisplaySettings.engineState[0].blendMode = 1;
    Display_SetBlendLayers(0, 0, 47);
    g_DisplaySettings.engineState[1].blendMode = 1;
    Display_SetBlendLayers(1, 0, 47);
    Display_InitSubBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 0, 5, 0, 0x14);
    Display_InitSubBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 2, 3, 1, 0x420C);
    Display_InitSubBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 4, 5, 1, 0x4414);
    g_DisplaySettings.engineState[1].bgSettings[0].priority = 0;
    g_DisplaySettings.engineState[1].bgSettings[1].priority = 1;
    g_DisplaySettings.engineState[1].bgSettings[2].priority = 2;
    g_DisplaySettings.engineState[1].bgSettings[3].priority = 3;
    g_DisplaySettings.engineState[1].bgSettings[0].mosaic   = 0;
    g_DisplaySettings.engineState[1].bgSettings[1].mosaic   = 0;
    g_DisplaySettings.engineState[1].bgSettings[2].mosaic   = 0;
    g_DisplaySettings.engineState[1].bgSettings[3].mosaic   = 0;
    Display_SetSubLayers(LAYER_BG2 | LAYER_BG3);
    // Keep the masked sprite-layer update for the retail instruction match.
    g_DisplaySettings.controls[DISPLAY_SUB].layers = (g_DisplaySettings.controls[DISPLAY_SUB].layers & ~LAYER_OBJ) | LAYER_OBJ;
    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 0, 3, 0, 0xC);
    Display_InitMainBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 2, 3, 1, 0x420C);
    Display_InitMainBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 4, 1, 1, 0x4404);
    g_DisplaySettings.engineState[0].bgSettings[0].priority = 0;
    g_DisplaySettings.engineState[0].bgSettings[1].priority = 1;
    g_DisplaySettings.engineState[0].bgSettings[2].priority = 2;
    g_DisplaySettings.engineState[0].bgSettings[3].priority = 3;
    g_DisplaySettings.engineState[0].bgSettings[0].mosaic   = 0;
    g_DisplaySettings.engineState[0].bgSettings[1].mosaic   = 0;
    g_DisplaySettings.engineState[0].bgSettings[2].mosaic   = 0;
    g_DisplaySettings.engineState[0].bgSettings[3].mosaic   = 0;
    Display_SetMainLayers(29);
    Display_Commit();
    func_ov005_020ee484(feat);
    return 0;
}

static void func_ov005_020eea28(BtlFeat12* feat, u16 set) {
    BtlFeat12ScreenPacks packIndices = data_ov005_020f078c;
    u16                  i;

    for (i = 0; i < 4; i++) {
        if (feat->screenData[i] != NULL) {
            DatMgr_ReleaseData(feat->screenData[i]);
        }
        feat->screenData[i] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecialYoshua2a, packIndices.entries[i][set], 0);
    }
    feat->tiles0[0] = ((BgResourceData*)feat->screenData[0]->buffer)->payload;
    feat->tiles0[1] = ((BgResourceData*)feat->screenData[1]->buffer)->payload;
    feat->tiles0[2] = ((BgResourceData*)feat->screenData[2]->buffer)->payload;
    feat->tiles0[3] = ((BgResourceData*)feat->screenData[3]->buffer)->payload;
    func_0200d1d8(&feat->screens[1], 1, 2, 0, feat->tiles0, 2, 2);
}

static s32 func_ov005_020eeb4c(BtlFeat12* feat) {
    Data*           temp_r0;
    Data*           temp_r0_2;
    Data*           temp_r0_3;
    Data*           temp_r0_4;
    BgResourceData* var_r0;
    BgResourceData* var_r0_2;
    BgResourceData* var_r0_3;
    void*           var_r1;
    void*           var_r4;
    void*           var_r5;
    void*           var_r6;
    void*           var_r7;
    void*           var_r8;

    temp_r0           = feat->pack;
    var_r1            = Data_GetPackEntryData(temp_r0, 2);
    var_r4            = Data_GetPackEntryData(temp_r0, 3);
    var_r5            = Data_GetPackEntryData(temp_r0, 1);
    var_r6            = Data_GetPackEntryData(temp_r0, 6);
    var_r7            = Data_GetPackEntryData(temp_r0, 7);
    var_r8            = Data_GetPackEntryData(temp_r0, 5);
    feat->chars[1]    = BgResMgr_AllocChar32(g_BgResourceManagers[1], var_r1,
                                             g_DisplaySettings.engineState[1].bgSettings[2].charBase, 0, 0x8000);
    feat->chars[3]    = BgResMgr_AllocChar32(g_BgResourceManagers[1], var_r4,
                                             g_DisplaySettings.engineState[1].bgSettings[3].charBase, 0, 0x8000);
    feat->palettes[1] = PaletteMgr_AllocPalette(g_PaletteManagers[1], var_r5, 0, 0, 0xFU);
    feat->chars[0]    = BgResMgr_AllocChar32(g_BgResourceManagers[0], var_r6,
                                             g_DisplaySettings.engineState[0].bgSettings[2].charBase, 0, 0x8000);
    feat->chars[2]    = BgResMgr_AllocChar32(g_BgResourceManagers[0], var_r7,
                                             g_DisplaySettings.engineState[0].bgSettings[3].charBase, 0, 0x8000);
    feat->palettes[0] = PaletteMgr_AllocPalette(g_PaletteManagers[0], var_r8, 0, 0, 0xFU);
    temp_r0_2         = feat->pack;
    var_r0            = Data_GetPackEntryData(temp_r0_2, 4);
    feat->tiles1[0]   = var_r0->payload;
    temp_r0_3         = feat->pack;
    var_r0_2          = Data_GetPackEntryData(temp_r0_3, 8);
    feat->tiles2[0]   = var_r0_2->payload;
    temp_r0_4         = feat->pack;
    var_r0_3          = Data_GetPackEntryData(temp_r0_4, 9);
    feat->tiles3[0]   = var_r0_3->payload;
    func_0200d1d8(&feat->screens[3], 1, 3, 0, &feat->tiles1[0], 1, 1);
    func_0200d1d8(&feat->screens[0], 0, 2, 0, &feat->tiles2[0], 1, 1);
    func_0200d1d8(&feat->screens[2], 0, 3, 0, &feat->tiles3[0], 1, 1);
    func_0200d858(&feat->screens[1], 0, 0, 0);
    func_0200d858(&feat->screens[3], 0, 0, 0);
    func_0200d858(&feat->screens[0], 0, 0, 0);
    func_0200d858(&feat->screens[2], 0, 0, 0);
    PaletteMgr_Flush(g_PaletteManagers[1], feat->palettes[1]);
    PaletteMgr_Flush(g_PaletteManagers[0], feat->palettes[0]);
    (*&feat->unk_90A) = 0x82;
    feat->unk_910     = 0;
    feat->unk_920     = 0;
    feat->unk_924     = 0x8000;
    feat->unk_938     = 0;
    feat->unk_93A     = 0;
    feat->unk_93C     = 0;
    feat->unk_93E     = 0;
    feat->unk_910     = 0x37000;
    feat->unk_914     = 0x112000;
    feat->unk_920     = 0;
    feat->unk_924     = -0x40000;
    feat->unk_91C     = -0x8000;
    feat->unk_92C     = -0x8000;
    feat->unk_948     = 1229;
    feat->unk_94C     = -410;
    feat->unk_950     = 1638;
    (*&feat->unk_90A) = 0xC8;
    feat->unk_93E     = 0;
    feat->unk_940     = 5;
    func_ov005_020eea28(feat, feat->unk_93E);
    BtlFeat10_Aura_CreateTask(&gBattle->specialPool, 0, 2);
    BtlFeat10_Aura_CreateTask(&gBattle->specialPool, 1, 2);
    SndMgr_StartPlayingSE(369);
    func_ov005_020ee484(feat);
    return 0;
}

static s32 func_ov005_020eef64(BtlFeat12* feat) {
    u16 temp_r0;
    u16 temp_r1;

    feat->unk_948 = (feat->unk_948 + 4);
    feat->unk_94C = (feat->unk_94C - 61);
    if (feat->unk_90A == 50) {
        EasyFade_FadeBothDisplays(FADER_LINEAR, 16, 3277);
    }
    temp_r0 = feat->unk_940;
    if (temp_r0) {
        feat->unk_940 = (temp_r0 - 1);
    } else {
        feat->unk_940 = 5;
        feat->unk_93E = (feat->unk_93E + 1);
        feat->unk_93E = (feat->unk_93E % 3);
        func_ov005_020eea28(feat, feat->unk_93E);
    }
    feat->unk_910 = (feat->unk_910 + feat->unk_948);
    feat->unk_914 = (feat->unk_914 + feat->unk_94C);
    feat->unk_924 = (feat->unk_924 + feat->unk_950);
    temp_r1       = feat->unk_90A;
    if (temp_r1) {
        feat->unk_90A = (temp_r1 - 1);
    } else {
        func_ov005_020ee484(feat);
    }
    return 0;
}

// Nonmatching
static void func_ov005_020ef05c(BtlFeat12* self, u16 elapsed) {
    u16 sequence   = self->sequence;
    u16 trajectory = sequence % 25;
    u16 slot       = sequence % 15;
    u16 animation;
    s32 scaleSpeed;
    if (elapsed % 5) {
        return;
    }
    self->spawned = 1;
    if (self->objects[slot].active) {
        BtlSprite_Release(&self->objects[slot].sprite);
    }
    self->objects[slot].active = 1;
    enum {
        TRAJECTORY_VELOCITY_X_COLUMN  = 0,
        TRAJECTORY_VELOCITY_Y_COLUMN  = 1,
        TRAJECTORY_ANIMATION_COLUMN   = 2,
        TRAJECTORY_SCALE_SPEED_COLUMN = 3,
        TRAJECTORY_COLUMNS            = 4
    };
    const s32* animations         = &data_ov005_020f0aa8[TRAJECTORY_ANIMATION_COLUMN];
    self->objects[slot].animation = animations[slot * TRAJECTORY_COLUMNS];
    animation                     = self->objects[slot].animation;
    BtlSprite_LoadFromTable(2, &self->objects[slot].sprite, &Iden_BtlSpecialYoshua2b, data_ov005_020f07a4, animation,
                            data_ov005_020f0770[animation % 3], 280);
    BtlSprite_SetFlip(&self->objects[slot].sprite, 0);
    self->objects[slot].x   = (RNG_Next(21) + 118) << 12;
    BtlFeat12Object* object = &self->objects[slot];
    object->y               = (RNG_Next(31) + 325) << 12;
    u32 trajectoryWord      = trajectory * TRAJECTORY_COLUMNS;
    object->velocityX       = FX_Mul(BtlFeat12_TrajectoryWord(trajectoryWord + TRAJECTORY_VELOCITY_X_COLUMN), 0x3000);
    scaleSpeed              = BtlFeat12_TrajectoryWord(trajectoryWord + TRAJECTORY_SCALE_SPEED_COLUMN);
    object->velocityY       = FX_Mul(BtlFeat12_TrajectoryWord(trajectoryWord + TRAJECTORY_VELOCITY_Y_COLUMN), 0x3000);
    object->rotation        = slot * 2000;
    object->rotationSpeed   = (slot + 1) * 50 + 100;
    object->scale           = 410;
    object->scaleSpeed      = scaleSpeed;
    self->sequence++;
}

static s32 func_ov005_020ef28c(BtlFeat12* feat) {
    Data* temp_r0;
    void* var_r1;
    void* var_r4;
    void* var_r5;
    void* var_r6;

    func_ov005_020ef8c4(feat);
    feat->pack = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial2_Yoshua, 4, 0);
    g_DisplaySettings.controls[0].layers &= ~4;
    g_DisplaySettings.controls[1].layers &= ~4;
    temp_r0           = feat->pack;
    var_r1            = Data_GetPackEntryData(temp_r0, 2);
    var_r4            = Data_GetPackEntryData(temp_r0, 1);
    var_r5            = Data_GetPackEntryData(temp_r0, 6);
    var_r6            = Data_GetPackEntryData(temp_r0, 5);
    feat->chars[3]    = BgResMgr_AllocChar32(g_BgResourceManagers[1], var_r1,
                                             g_DisplaySettings.engineState[1].bgSettings[3].charBase, 0, 0x8000);
    feat->palettes[1] = PaletteMgr_AllocPalette(g_PaletteManagers[1], var_r4, 0, 0, 0xFU);
    feat->chars[2]    = BgResMgr_AllocChar32(g_BgResourceManagers[0], var_r5,
                                             g_DisplaySettings.engineState[0].bgSettings[3].charBase, 0, 0x8000);
    feat->palettes[0] = PaletteMgr_AllocPalette(g_PaletteManagers[0], var_r6, 0, 0, 0xFU);
    feat->tiles1[0]   = ((BgResourceData*)Data_GetPackEntryData(feat->pack, 3))->payload;
    feat->tiles1[1]   = ((BgResourceData*)Data_GetPackEntryData(feat->pack, 4))->payload;
    feat->tiles3[0]   = ((BgResourceData*)Data_GetPackEntryData(feat->pack, 7))->payload;
    feat->tiles3[1]   = ((BgResourceData*)Data_GetPackEntryData(feat->pack, 8))->payload;
    func_0200d1d8(&feat->screens[3], 1, 3, 0, &feat->tiles1[0], 2, 1);
    func_0200d1d8(&feat->screens[2], 0, 3, 0, &feat->tiles3[0], 2, 1);
    ScreenMapper_UnbindLayer(0, 2);
    ScreenMapper_UnbindLayer(1, 2);
    feat->tiles0[0] = NULL;
    feat->tiles2[0] = NULL;
    func_0200d858(&feat->screens[3], 0, 0, 0);
    func_0200d858(&feat->screens[2], 0, 0, 0);
    PaletteMgr_Flush(g_PaletteManagers[1], feat->palettes[1]);
    PaletteMgr_Flush(g_PaletteManagers[0], feat->palettes[0]);
    (*&feat->unk_90A)  = 0x82;
    feat->unk_918      = 0x80000;
    feat->unk_91C      = 0;
    feat->unk_928      = 0x80000;
    feat->unk_92C      = 0;
    feat->unk_938      = 0;
    feat->unk_93A      = 0;
    (*&feat->unk_93E)  = 0;
    feat->unk_93C      = 0;
    (*&feat->unk_93E)  = 0;
    (*&feat->unk_90A)  = 0xB4;
    (*&feat->sequence) = 0;
    g_DisplaySettings.controls[DISPLAY_MAIN].layers &= ~LAYER_BG2;
    g_DisplaySettings.controls[DISPLAY_MAIN].layers |= LAYER_BG1;
    g_DisplaySettings.controls[1].layers |= 2;
    Display_SetBGOffset(DISPLAY_MAIN, DISPLAY_BG1, 0, 0x8000);
    Display_SetBGOffset(DISPLAY_SUB, DISPLAY_BG1, 0, 0x8000);
    Display_Commit();
    BtlFeat_SplashEnm_Spawn(4, 25, 371);
    BtlFeat_SplashBg_Spawn(0, 1, 2, 145);
    BtlFeat_SplashBg_Spawn(1, 1, 2, 145);
    SndMgr_StartPlayingSE(370);
    func_ov005_020ee484(feat);
    return 0;
}

static s32 func_ov005_020ef6c0(BtlFeat12* feat) {
    s32 temp_r0_2;
    s32 temp_r1_2;
    u16 temp_r1;
    u16 temp_r1_3;
    u16 i;

    for (i = 0; i < 15; i++) {
        feat->objects[i].scale += feat->objects[i].scaleSpeed;
        if (feat->objects[i].scale > 0x1000) {
            feat->objects[i].scale = 0x1000;
        }
    }
    temp_r1 = feat->unk_940;
    if (temp_r1 == 0) {
        feat->unk_940 = 0;
        if (feat->unk_93C) {
            feat->unk_918 += (RNG_Next(3) + 6) * FX32_ONE;
        } else {
            feat->unk_918 += (RNG_Next(3) - 8) * FX32_ONE;
        }
        temp_r0_2 = feat->unk_918;
        if (temp_r0_2 < 0x78000) {
            feat->unk_918 = 0x78000;
            feat->unk_93C = (feat->unk_93C + 1);
            feat->unk_93C = (feat->unk_93C & 1);
        } else if (temp_r0_2 > 0x88000) {
            feat->unk_918 = 0x88000;
            feat->unk_93C = (feat->unk_93C + 1);
            feat->unk_93C = (feat->unk_93C & 1);
        }
        if (feat->unk_93E) {
            feat->unk_91C += (RNG_Next(3) + 6) * FX32_ONE;
        } else {
            feat->unk_91C += (RNG_Next(15) - 8) * FX32_ONE;
        }
        temp_r1_2 = feat->unk_91C;
        if (temp_r1_2 < -0x8000) {
            feat->unk_91C = -0x8000;
            feat->unk_93E = (feat->unk_93E + 1);
            feat->unk_93E = (feat->unk_93E & 1);
        } else if (temp_r1_2 > 0x8000) {
            feat->unk_91C = 0x8000;
            feat->unk_93E = (feat->unk_93E + 1);
            feat->unk_93E = (feat->unk_93E & 1);
        }
    } else {
        feat->unk_940 = (temp_r1 - 1);
    }
    feat->unk_928 = (feat->unk_918);
    feat->unk_92C = (feat->unk_91C);
    func_ov005_020ef05c(feat, (180 - feat->unk_90A));
    if (feat->unk_90A == 50) {
        func_ov005_020efaf4();
    }
    temp_r1_3 = feat->unk_90A;
    if (temp_r1_3) {
        feat->unk_90A = (temp_r1_3 - 1);
    } else {
        func_ov005_020ee484(feat);
    }
    return 0;
}

static void func_ov005_020ef8c4(BtlFeat12* feat) {
    u16 i;

    ScreenMapper_UnbindLayer(0, 2);
    ScreenMapper_UnbindLayer(0, 3);
    ScreenMapper_UnbindLayer(1, 2);
    ScreenMapper_UnbindLayer(1, 3);
    if (feat->chars[1] != NULL) {
        BgResMgr_ReleaseChar(g_BgResourceManagers[1], feat->chars[1]);
        feat->chars[1] = NULL;
    }
    if (feat->chars[3] != NULL) {
        BgResMgr_ReleaseChar(g_BgResourceManagers[1], feat->chars[3]);
        feat->chars[3] = NULL;
    }
    if (feat->chars[0] != NULL) {
        BgResMgr_ReleaseChar(g_BgResourceManagers[0], feat->chars[0]);
        feat->chars[0] = NULL;
    }
    if (feat->chars[2] != NULL) {
        BgResMgr_ReleaseChar(g_BgResourceManagers[0], feat->chars[2]);
        feat->chars[2] = NULL;
    }
    if (feat->spawned) {
        feat->spawned = 0;
        for (i = 0; i < 15; i++) {
            if (feat->objects[i].active) {
                feat->objects[i].active = 0;
                BtlSprite_Release(&feat->objects[i].sprite);
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (feat->screenData[i] != NULL) {
            DatMgr_ReleaseData(feat->screenData[i]);
            feat->screenData[i] = NULL;
        }
    }
    if (feat->palettes[0] != NULL) {
        PaletteMgr_ReleaseResource(g_PaletteManagers[0], feat->palettes[0]);
        feat->palettes[0] = NULL;
    }
    if (feat->palettes[1] != NULL) {
        PaletteMgr_ReleaseResource(g_PaletteManagers[1], feat->palettes[1]);
        feat->palettes[1] = NULL;
    }
    if (feat->pack == NULL) {
        return;
    }
    DatMgr_ReleaseData(feat->pack);
    feat->pack = NULL;
}

static s32 func_ov005_020efa6c(BtlFeat12* feat) {
    func_ov005_020ef8c4(feat);
    func_ov005_020ee484(feat);
    return 0;
}

static s32 func_ov005_020efa88(BtlFeat12* feat) {
    feat->unk_938 = 30;
    func_ov005_020ee484(feat);
    return 2;
}

static s32 func_ov005_020efaa4(BtlFeat12* feat) {
    u16 temp_r2;

    temp_r2 = (*&feat->unk_938);
    if (temp_r2) {
        (*&feat->unk_938) = (temp_r2 - 1);
    } else {
        func_ov005_020ee484(feat);
    }
    return 0;
}

static s32 func_ov005_020efacc(BtlFeat12* feat) {
    EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x800);
    func_ov005_020ee484(feat);
    return 0;
}

static void func_ov005_020efaf4(void) {
    EasyFade_FadeBothDisplays(FADER_LINEAR, 16, 0x800);
}

static void func_ov005_020efb0c(BtlFeat12* feat) {
    MI_CpuSet(feat, 0, sizeof(BtlFeat12));
    feat->unk_930 = BtlList_GetHead(&gBattle->enemiesMain);
    feat->unk_934 = BtlList_GetHead(&gBattle->enemiesSub);
    feat->pack    = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial2_Yoshua, 3, 0);
    func_ov005_020ee4a8(feat, data_ov005_020f0a74);
}

static s32 BtlFeat12_Init(TaskPool* pool, Task* task, void* args) {
    func_ov005_020efb0c(task->data);
    return 1;
}

static s32 BtlFeat12_Update(TaskPool* pool, Task* task, void* args) {
    BtlFeat12* feat = task->data;
    s32        result;
    u16        i;

    if (feat->states[feat->stateIndex] == NULL) {
        return 0;
    }
    do {
        result = feat->states[feat->stateIndex](feat);
    } while (result == 2);
    if (result == 1) {
        return 0;
    }
    if (feat->spawned) {
        for (i = 0; i < 15 && i < feat->sequence; i++) {
            if (feat->objects[i].active) {
                feat->objects[i].x += feat->objects[i].velocityX;
                feat->objects[i].y += feat->objects[i].velocityY;
                feat->objects[i].rotation += feat->objects[i].rotationSpeed;
                s32 x = feat->objects[i].x >> 12;
                s32 y = feat->objects[i].y >> 12;
                if (y < 222 && feat->objects[i].sprite.sprite.bits_0_1 == 2) {
                    BtlSprite_Release(&feat->objects[i].sprite);
                    BtlSprite_LoadFromTable(1, &feat->objects[i].sprite, &Iden_BtlSpecialYoshua2b, data_ov005_020f07d4,
                                            feat->objects[i].animation, data_ov005_020f0770[feat->objects[i].animation % 3],
                                            280);
                    BtlSprite_SetAnimFromTable(&feat->objects[i].sprite, feat->objects[i].animation, 1);
                }
                if (y < 0 || y > 0x1DE || x < -0x1E || x > 0x11E) {
                    feat->objects[i].active = 0;
                    BtlSprite_Release(&feat->objects[i].sprite);
                }
                BtlSprite_Update(&feat->objects[i].sprite);
            }
        }
    }
    if (feat->tiles0[0] != NULL) {
        Display_SetBGOffset(feat->screens[1].engineId, feat->screens[1].bgLayer, feat->unk_910, feat->unk_914);
    }
    if (feat->tiles1[0] != NULL) {
        Display_SetBGOffset(feat->screens[3].engineId, feat->screens[3].bgLayer, feat->unk_918, feat->unk_91C + 0x8000);
    }
    if (feat->tiles2[0] != NULL) {
        Display_SetBGOffset(feat->screens[0].engineId, feat->screens[0].bgLayer, feat->unk_920, feat->unk_924);
    }
    if (feat->tiles3[0] != NULL) {
        Display_SetBGOffset(feat->screens[2].engineId, feat->screens[2].bgLayer, feat->unk_928, feat->unk_92C + 0x8000);
    }
    return 1;
}

static s32 BtlFeat12_Render(TaskPool* pool, Task* task, void* args) {
    BtlFeat12* feat = task->data;
    s32        x;
    s32        y;
    u16        i;

    if (feat->spawned) {
        for (i = 0; i < 15 && i < feat->sequence; i++) {
            if (feat->objects[i].active) {
                x = (s16)(feat->objects[i].x >> 12);
                y = (s16)(feat->objects[i].y >> 12);
                BtlSprite_SetAffineTransform(&feat->objects[i].sprite, feat->objects[i].rotation, feat->objects[i].scale,
                                             feat->objects[i].scale, 1);
                if (y < 222) {
                    BtlSprite_SetPosition(&feat->objects[i].sprite, x, y);
                    BtlSprite_SetSortKey(&feat->objects[i].sprite, 0);
                    BtlSprite_Render(&feat->objects[i].sprite);
                } else if (y > 226) {
                    BtlSprite_SetPosition(&feat->objects[i].sprite, x, (s16)(y - 256));
                    BtlSprite_SetSortKey(&feat->objects[i].sprite, 0);
                    BtlSprite_Render(&feat->objects[i].sprite);
                }
            }
        }
    }
    return 1;
}

static s32 BtlFeat12_Destroy(TaskPool* pool, Task* task, void* args) {
    func_ov005_020ef8c4(task->data);
    return 1;
}

static s32 BtlFeat12_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlFeat12_Init,
        .update     = BtlFeat12_Update,
        .render     = BtlFeat12_Render,
        .cleanup    = BtlFeat12_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}
