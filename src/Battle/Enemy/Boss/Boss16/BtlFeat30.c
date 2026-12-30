#include "Battle/BattleRegion.h"
#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/Boss/Boss16.h"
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
#include "Engine/Sound/SndMgrSeIdx.h"
#include <nitro/mi/cpumem.h>

struct BtlFeat30;

typedef s32 (*Boss16EffectStep)(struct BtlFeat30*);

static const BattleSpriteAnim data_ov024_020f690c[3] = {
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
};

typedef struct Boss1516TimelineRow {
    u16 packIndex;
    u16 duration;
    u16 animation;
} Boss1516TimelineRow;

static const BattleSpriteAnim data_ov024_020f693c[6] = {
    {1, 3, 2, 0},
    {7, 9, 8, 1},
    {7, 9, 8, 2},
    {7, 9, 8, 3},
    {7, 9, 8, 4},
    {7, 9, 8, 5},
};

typedef struct BtlFeat30 {
    /* 0x00 */ Boss16EffectStep* steps;
    /* 0x04 */ u8                unk_04[4];
    /* 0x08 */ const char*       stepName;
    /* 0x0C */ s16               unk_0C;
    /* 0x0E */ u8                unk_0E[2];
    /* 0x10 */ BattleSprite      sprite_10;
    /* 0x70 */ u8                unk_70[4];
    /* 0x74 */ s32               unk_74;
    /* 0x78 */ BattleSprite      sprite_78;
    /* 0xD8 */ u8                unk_D8[4];
    /* 0xDC */ s32               unk_DC;
    /* 0xE0 */ BattleSprite      sprite_E0;
    /* 0x140 */ s32              unk_140;
    /* 0x144 */ s32              unk_144;
    /* 0x148 */ BattleSprite     sprite_148;
    /* 0x1A8 */ s32              unk_1A8;
    /* 0x1AC */ s32              unk_1AC;
    /* 0x1B0 */ BattleSprite     sprite_1B0;
    /* 0x210 */ s32              unk_210;
    /* 0x214 */ s32              unk_214;
    /* 0x218 */ BattleSprite     sprite_218;
    /* 0x278 */ s32              unk_278;
    /* 0x27C */ s32              unk_27C;
    /* 0x280 */ s32              unk_280;
    /* 0x284 */ Data*            unk_284;
    /* 0x288 */ Data*            unk_288;
    /* 0x28C */ Data*            unk_28C;
    /* 0x290 */ Data*            unk_290;
    /* 0x294 */ BgResource*      unk_294;
    /* 0x298 */ BgResource*      unk_298;
    /* 0x29C */ BgResource*      unk_29C;
    /* 0x2A0 */ BgResource*      unk_2A0;
    /* 0x2A4 */ PaletteResource* unk_2A4;
    /* 0x2A8 */ PaletteResource* unk_2A8;
    /* 0x2AC */ s32              unk_2AC;
    /* 0x2B0 */ u8               unk_2B0[14];
    /* 0x2BE */ s16              unk_2BE;
    /* 0x2C0 */ s16              unk_2C0;
    /* 0x2C2 */ u8               unk_2C2[2];
    /* 0x2C4 */ void*            unk_2C4;
    /* 0x2C8 */ void*            unk_2C8;
    /* 0x2CC */ ScreenMapEntry   screenMapEntrys[2];
    /* 0x31C */ void*            unk_31C;
    /* 0x320 */ void*            unk_320;
    /* 0x324 */ u16              unk_324;
    /* 0x326 */ u16              unk_326;
    /* 0x328 */ u8               unk_328[4];
    /* 0x32C */ s32              unk_32C;
    /* 0x330 */ s32              unk_330;
    /* 0x334 */ s32              unk_334;
    /* 0x338 */ s16              unk_338;
    /* 0x33A */ s16              unk_33A;
    /* 0x33C */ s16              unk_33C;
    /* 0x33E */ u8               unk_33E[2];
} BtlFeat30; // Size: 0x340

static const BattleSpriteAnim data_ov024_020f696c[6] = {
    {1, 3, 2,  0},
    {4, 6, 5,  6},
    {4, 6, 5,  7},
    {4, 6, 5,  8},
    {4, 6, 5,  9},
    {4, 6, 5, 10},
};

static s32 func_ov024_020f5984(BtlFeat30* feat);

static const Boss1516TimelineRow data_ov024_020f69fc[32] = {
    {23, 36, 0},
    {24,  4, 1},
    {23,  2, 0},
    {25,  6, 1},
    {26,  4, 1},
    {26,  2, 1},
    {27,  4, 1},
    {23,  2, 0},
    {28,  6, 1},
    {29,  4, 1},
    {29,  2, 1},
    {30,  4, 1},
    {23,  2, 0},
    {31,  6, 1},
    {32,  4, 1},
    {32,  2, 1},
    {27,  4, 1},
    {23,  2, 0},
    {28,  6, 1},
    {29,  4, 1},
    {29,  2, 1},
    {24,  4, 1},
    {23,  2, 0},
    {25,  6, 1},
    {26,  4, 1},
    {26,  2, 1},
    {23, 35, 0},
    {33,  6, 1},
    {34,  4, 1},
    {35,  2, 1},
    {36,  2, 1},
    {23,  1, 2},
};

static const Boss1516TimelineRow data_ov024_020f6abc[32] = {
    { 9, 36, 0},
    {10,  4, 1},
    { 9,  2, 0},
    {11,  6, 1},
    {12,  4, 1},
    {12,  2, 1},
    {13,  4, 1},
    { 9,  2, 0},
    {14,  6, 1},
    {15,  4, 1},
    {15,  2, 1},
    {16,  4, 1},
    { 9,  2, 0},
    {17,  6, 1},
    {18,  4, 1},
    {18,  2, 1},
    {13,  4, 1},
    { 9,  2, 0},
    {14,  6, 1},
    {15,  4, 1},
    {15,  2, 1},
    {10,  4, 1},
    { 9,  2, 0},
    {11,  6, 1},
    {12,  4, 1},
    {12,  2, 1},
    { 9, 35, 0},
    {19,  6, 1},
    {20,  4, 1},
    {21,  2, 1},
    {22,  2, 1},
    { 9,  1, 2},
};

static s32 func_ov024_020f59a0(BtlFeat30* feat);
static s32 func_ov024_020f59dc(BtlFeat30* feat);
static s32 func_ov024_020f5a2c(BtlFeat30* feat);
static s32 func_ov024_020f5a3c(BtlFeat30* feat);

static const BattleSpriteAnim data_ov024_020f699c[6] = {
    {1, 3, 2,  0},
    {4, 6, 5,  6},
    {4, 6, 5,  7},
    {4, 6, 5,  8},
    {4, 6, 5,  9},
    {4, 6, 5, 10},
};

static const BattleSpriteAnim data_ov024_020f6924[3] = {
    {5, 7, 6, 0},
    {5, 7, 6, 0},
    {5, 7, 6, 0},
};

static s32 func_ov024_020f5b9c(BtlFeat30* feat);
static s32 func_ov024_020f5d30(BtlFeat30* feat);
static s32 func_ov024_020f5d5c(BtlFeat30* feat);
static s32 func_ov024_020f5dd0(BtlFeat30* feat);
static s32 func_ov024_020f5e20(BtlFeat30* feat);
static s32 func_ov024_020f64b4(BtlFeat30* feat);
static s32 BtlFeat30_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static void func_ov024_020f5790(BtlFeat30* feat) {
    feat->unk_2C0++;
    feat->unk_2BE = 0;
    feat->unk_338 = 0;
    feat->unk_33A = 0;
    feat->unk_33C = 0;
}

static void func_ov024_020f57bc(BtlFeat30* feat, Boss16EffectStep* steps, const char* name) {
    feat->steps    = steps;
    feat->stepName = name;
}

// Nonmatching
static void func_ov024_020f57c8(BtlFeat30* feat, u16 index) {
    if (feat->unk_28C != NULL) {
        DatMgr_ReleaseData(feat->unk_28C);
    }
    if (feat->unk_290 != NULL) {
        DatMgr_ReleaseData(feat->unk_290);
    }
    feat->unk_28C = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial2_Sini, data_ov024_020f6abc[index].packIndex, 0);
    feat->unk_290 = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial2_Sini, data_ov024_020f69fc[index].packIndex, 0);
    feat->unk_31C = ((BgResourceData*)feat->unk_28C->buffer)->payload;
    feat->unk_320 = ((BgResourceData*)feat->unk_290->buffer)->payload;
    func_0200d1d8(&feat->screenMapEntrys[1], 1, 1, NULL, &feat->unk_31C, 1, 1);
    func_0200d1d8(&feat->screenMapEntrys[0], 0, 1, NULL, &feat->unk_320, 1, 1);
    func_0200d858(&feat->screenMapEntrys[1], 0, 0, 0);
    func_0200d858(&feat->screenMapEntrys[0], 0, 0, 0);
    switch (data_ov024_020f6abc[index].packIndex - 10) {
        default:
            break;
        case 0:
        case 3:
        case 6:
            SndMgr_StartPlayingSE(SEIDX_SE_B001_SP01);
            break;
        case 9:
            SndMgr_StartPlayingSE(SEIDX_SE_B001_SP02);
            break;
    }
    if (feat->sprite_10.sprite.animIndex != data_ov024_020f6abc[index].animation + 1) {
        BtlSprite_SetAnimFromTable(&feat->sprite_10, data_ov024_020f6abc[index].animation, 0);
        BtlSprite_SetAnimFromTable(&feat->sprite_78, data_ov024_020f6abc[index].animation, 0);
    }
}

static s32 func_ov024_020f5984(BtlFeat30* feat) {
    EasyFade_FadeBothDisplays(FADER_SMOOTH, 16, 0x1000);
    return 1;
}

static s32 func_ov024_020f59a0(BtlFeat30* feat) {
    g_DisplaySettings.engineState[0].blendMode = 1;
    Display_SetBlendLayers(0, 0, 47);
    g_DisplaySettings.engineState[1].blendMode = 1;
    Display_SetBlendLayers(1, 0, 47);
    func_ov024_020f5790(feat);
    return 2;
}

static s32 func_ov024_020f59dc(BtlFeat30* feat) {
    g_DisplaySettings.engineState[0].blendMode = 1;
    Display_SetBlendLayers(0, 1, 62);
    Display_SetBlendCoeffs(0, 6, 10);
    g_DisplaySettings.engineState[1].blendMode = 1;
    Display_SetBlendLayers(1, 1, 62);
    Display_SetBlendCoeffs(1, 6, 10);
    func_ov024_020f5790(feat);
    return 0;
}

static s32 func_ov024_020f5a2c(BtlFeat30* feat) {
    func_ov024_020f5790(feat);
    return 2;
}

const TaskHandle Tsk_BtlFeat30 = {"Tsk_BtlFeat30", BtlFeat30_RunTask, sizeof(BtlFeat30)};

static Boss16EffectStep data_ov024_020f6c34[11] = {
    func_ov024_020f59a0, func_ov024_020f5a2c, func_ov024_020f5a3c, func_ov024_020f5b9c,
    func_ov024_020f5d30, func_ov024_020f5d5c, func_ov024_020f5dd0, func_ov024_020f5e20,
    func_ov024_020f64b4, func_ov024_020f59dc, func_ov024_020f5984,
};

static const BattleSpriteAnim data_ov024_020f69cc[6];

// Nonmatching
static s32 func_ov024_020f5a3c(BtlFeat30* feat) {
    const BattleSpriteAnim* tables[3]   = {data_ov024_020f696c, data_ov024_020f699c, data_ov024_020f69cc};
    u16                     palettes[3] = {34, 43, 31};
    u16                     bins[3]     = {1, 2, 3};
    u16                     variant     = feat->unk_0C;

    BtlSprite_LoadFromTable(1, &feat->sprite_10, &(&Iden_BtlPly00)[bins[variant]], tables[variant], 0, palettes[variant], 80);
    BtlSprite_SetAnimFromTable(&feat->sprite_10, 0, 0);
    BtlSprite_LoadFromTable(0, &feat->sprite_78, &(&Iden_BtlPly00)[0], data_ov024_020f693c, 0, 58, 80);
    BtlSprite_SetAnimFromTable(&feat->sprite_78, 0, 0);
    feat->unk_74 = 0x9C000;
    feat->unk_DC = 0x9C000;
    func_ov024_020f5790(feat);
    return 2;
}

static void func_ov024_020f5b48(s32 screen, BtlFeatEnmSnapshot* snapshot) {
    BtlCutIn_GetSnapshotScreenX(screen, snapshot);
    BtlCutIn_GetSnapshotScreenY(screen, snapshot);
    BtlCutIn_SetSpecialKind(2);
    BtlActor_SetPendingCommand(&snapshot->unit->actor, 6);
    BtlCutIn_SetSnapshotScreenX(screen, snapshot, -20);
    BtlCutIn_SetSnapshotScreenY(screen, snapshot, -20);
}

static s32 func_ov024_020f5b9c(BtlFeat30* feat) {
    BtlSprite_LoadFromTable(1, &feat->sprite_E0, &Iden_BtlSpecial2_Sini, data_ov024_020f690c, 0, 4, 120);
    BtlSprite_LoadFromTable(1, &feat->sprite_1B0, &Iden_BtlSpecial2_Sini, data_ov024_020f6924, 0, 8, 120);
    BtlSprite_SetAnimFromTable(&feat->sprite_E0, 0, 1);
    BtlSprite_SetFlip(&feat->sprite_E0, 0);
    BtlSprite_SetAnimFromTable(&feat->sprite_1B0, 0, 1);
    BtlSprite_SetFlip(&feat->sprite_1B0, 0);
    feat->unk_140 = 0xE4000;
    feat->unk_144 = 0x9C000;
    feat->unk_210 = 0x1C000;
    feat->unk_214 = 0x9C000;
    BtlSprite_LoadFromTable(0, &feat->sprite_218, &Iden_BtlSpecial2_Sini, data_ov024_020f6924, 0, 8, 120);
    BtlSprite_LoadFromTable(0, &feat->sprite_148, &Iden_BtlSpecial2_Sini, data_ov024_020f690c, 0, 4, 120);
    feat->unk_1A8 = 0x1C000;
    feat->unk_1AC = 0x9C000;
    feat->unk_278 = 0xE4000;
    feat->unk_27C = 0x9C000;
    BtlSprite_SetAnimFromTable(&feat->sprite_148, 0, 1);
    BtlSprite_SetFlip(&feat->sprite_148, 1);
    BtlSprite_SetAnimFromTable(&feat->sprite_218, 0, 1);
    BtlSprite_SetFlip(&feat->sprite_218, 1);
    SndMgr_StartPlayingSE(SEIDX_YASHIRO_B_BTL_ATCS04);
    SndMgr_StartPlayingSE(SEIDX_KARIYA_B_BTL_ATCM04);
    func_ov024_020f5790(feat);
    return 2;
}

static s32 func_ov024_020f5d30(BtlFeat30* feat) {
    feat->unk_324 = 0;
    feat->unk_326 = 0;
    func_ov024_020f57c8(feat, 0);
    func_ov024_020f5790(feat);
    return 0;
}

static s32 func_ov024_020f5d5c(BtlFeat30* feat) {
    if (feat->unk_326++ == data_ov024_020f6abc[feat->unk_324].duration) {
        feat->unk_324++;
        feat->unk_326 = 0;
    } else {
        return 0;
    }
    if (feat->unk_324 == 32) {
        func_ov024_020f5790(feat);
        return 0;
    }
    func_ov024_020f57c8(feat, feat->unk_324);
    return 0;
}

static s32 func_ov024_020f5dd0(BtlFeat30* feat) {
    BtlSprite_SetAnimFromTable(&feat->sprite_10, 2, 1);
    BtlSprite_SetAnimFromTable(&feat->sprite_78, 2, 1);
    feat->unk_280 = 0;
    feat->unk_324 = 0;
    feat->unk_334 = -0x2000;
    func_ov024_020f5790(feat);
    return 0;
}

static s32 func_ov024_020f5e20(BtlFeat30* feat) {
    feat->unk_324++;
    feat->unk_74 += feat->unk_334;
    feat->unk_DC += feat->unk_334;
    feat->unk_334 += 205;
    BtlSprite_SetPosition(&feat->sprite_10, 128, (feat->unk_32C * 16) >> 0x10);
    BtlSprite_SetPosition(&feat->sprite_78, 128, (feat->unk_330 * 16) >> 0x10);
    if (feat->unk_324 == 2) {
        func_ov024_020f5790(feat);
    }
    return 0;
}

static void func_ov024_020f5eb4(BtlFeat30* feat) {
    g_DisplaySettings.engineState[0].bgSettings[1].priority = 2;
    g_DisplaySettings.controls[0].layers &= ~LAYER_BG2;
    g_DisplaySettings.controls[0].layers &= ~LAYER_BG3;
    Display_SetBGOffset(DISPLAY_MAIN, DISPLAY_BG1, 0, 0);
    g_DisplaySettings.engineState[1].bgSettings[1].priority = 2;
    g_DisplaySettings.controls[1].layers &= ~LAYER_BG2;
    g_DisplaySettings.controls[1].layers &= ~LAYER_BG3;
    Display_SetBGOffset(DISPLAY_SUB, DISPLAY_BG1, 0, 0);
    feat->unk_288   = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial2, 1, 0);
    feat->unk_284   = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial2, 4, 0);
    void* resource  = Data_GetPackEntryData(feat->unk_284, 4);
    void* resource2 = Data_GetPackEntryData(feat->unk_284, 3);
    feat->unk_294   = BgResMgr_AllocChar32(g_BgResourceManagers[0], resource,
                                           g_DisplaySettings.engineState[0].bgSettings[1].charBase, 0, 0x8000);
    feat->unk_2A4   = PaletteMgr_AllocPalette(g_PaletteManagers[0], resource2, 0, 0, 10);
    PaletteMgr_Flush(g_PaletteManagers[0], feat->unk_2A4);
    void* resource3 = Data_GetPackEntryData(feat->unk_284, 2);
    void* resource4 = Data_GetPackEntryData(feat->unk_284, 1);
    feat->unk_298   = BgResMgr_AllocChar32(g_BgResourceManagers[1], resource3,
                                           g_DisplaySettings.engineState[1].bgSettings[1].charBase, 0, 0x8000);
    feat->unk_2A8   = PaletteMgr_AllocPalette(g_PaletteManagers[1], resource4, 0, 0, 10);
    PaletteMgr_Flush(g_PaletteManagers[1], feat->unk_2A8);
    feat->unk_2AC = 0;
    func_ov024_020f57c8(feat, 0);
}

static void func_ov024_020f6108(BtlFeat30* feat) {
    if (feat->unk_29C != NULL) {
        BgResMgr_ReleaseScreen(g_BgResourceManagers[0], feat->unk_29C);
        feat->unk_29C = NULL;
    }
    if (feat->unk_2A4 != NULL) {
        PaletteMgr_ReleaseResource(g_PaletteManagers[0], feat->unk_2A4);
        feat->unk_2A4 = NULL;
    }
    if (feat->unk_294 != NULL) {
        BgResMgr_ReleaseChar(g_BgResourceManagers[0], feat->unk_294);
        feat->unk_294 = NULL;
    }
    if (feat->unk_2A0 != NULL) {
        BgResMgr_ReleaseScreen(g_BgResourceManagers[1], feat->unk_2A0);
        feat->unk_2A0 = NULL;
    }
    if (feat->unk_2A8 != NULL) {
        PaletteMgr_ReleaseResource(g_PaletteManagers[1], feat->unk_2A8);
        feat->unk_2A8 = NULL;
    }
    if (feat->unk_298 != NULL) {
        BgResMgr_ReleaseChar(g_BgResourceManagers[1], feat->unk_298);
        feat->unk_298 = NULL;
    }
    if (feat->unk_284 != NULL) {
        DatMgr_ReleaseData(feat->unk_284);
        feat->unk_284 = NULL;
    }
    if (feat->unk_288 != NULL) {
        DatMgr_ReleaseData(feat->unk_288);
        feat->unk_288 = NULL;
    }
}

static s32 BtlFeat30_Init(TaskPool* pool, Task* task, void* args) {
    BtlFeat30* feat = task->data;

    MI_CpuSet(feat, 0, sizeof(*feat));
    switch (gBattle->partnerId) {
        case 2:
            feat->unk_0C = 2;
            break;
        case 1:
            feat->unk_0C = 1;
            break;
        default:
        case 0:
            feat->unk_0C = 0;
            break;
    }
    feat->unk_2C4 = BtlList_GetHead(&gBattle->enemiesMain);
    feat->unk_2C8 = BtlList_GetHead(&gBattle->enemiesSub);
    func_ov024_020f5eb4(feat);
    EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x800);
    func_ov024_020f57bc(feat, data_ov024_020f6c34, "prcset_BtlFeat30A");
    return 1;
}

static s32 BtlFeat30_Update(TaskPool* pool, Task* task, void* args) {
    s32        steps;
    BtlFeat30* feat = task->data;

    if (feat->steps[feat->unk_2C0] == 0) {
        return 0;
    }
    do {
        steps = feat->steps[feat->unk_2C0](feat);
    } while (steps == 2);
    if (steps == 1) {
        return 0;
    }
    BtlSprite_Update(&feat->sprite_10);
    BtlSprite_Update(&feat->sprite_78);
    BtlSprite_Update(&feat->sprite_E0);
    BtlSprite_Update(&feat->sprite_148);
    BtlSprite_Update(&feat->sprite_1B0);
    BtlSprite_Update(&feat->sprite_218);
    feat->unk_2AC -= 0x6000;
    BtlFeat_ForEachEnmSnapshot(0, (BtlFeatEnmSnapshotCallback)func_ov024_020f5b48, feat);
    BtlFeat_ForEachEnmSnapshot(1, (BtlFeatEnmSnapshotCallback)func_ov024_020f5b48, feat);
    return 1;
}

static void func_ov024_020f638c(BattleSprite* sprite, s32 posX, s32 posY) {
    BtlSprite_SetPosition(sprite, posX, posY);
    BtlSprite_SetSortKey(sprite, 0x7FFFFFFF - posY);
    BtlSprite_Render(sprite);
}

static s32 BtlFeat30_Render(TaskPool* pool, Task* task, void* args) {
    BtlFeat30* feat = task->data;

    func_ov024_020f638c(&feat->sprite_10, 128, (feat->unk_74 * 16) >> 0x10);
    func_ov024_020f638c(&feat->sprite_E0, (feat->unk_140 * 16) >> 0x10, (feat->unk_144 * 16) >> 0x10);
    func_ov024_020f638c(&feat->sprite_1B0, (feat->unk_210 * 16) >> 0x10, (feat->unk_214 * 16) >> 0x10);
    func_ov024_020f638c(&feat->sprite_148, (feat->unk_1A8 * 16) >> 0x10, (feat->unk_1AC * 16) >> 0x10);
    func_ov024_020f638c(&feat->sprite_218, (feat->unk_278 * 16) >> 0x10, (feat->unk_27C * 16) >> 0x10);
    func_ov024_020f638c(&feat->sprite_78, 128, (feat->unk_DC * 16) >> 0x10);
    return 1;
}

static void func_ov024_020f6478(BtlFeat30* feat) {
    BtlSprite_Release(&feat->sprite_10);
    BtlSprite_Release(&feat->sprite_78);
    BtlSprite_Release(&feat->sprite_E0);
    BtlSprite_Release(&feat->sprite_148);
    BtlSprite_Release(&feat->sprite_1B0);
    BtlSprite_Release(&feat->sprite_218);
}

static s32 func_ov024_020f64b4(BtlFeat30* feat) {
    func_ov024_020f6478(feat);
    func_ov024_020f6108(feat);
    func_ov024_020f5790(feat);
    return 0;
}

static s32 BtlFeat30_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlFeat30* feat = task->data;

    func_ov024_020f6478(feat);
    func_ov024_020f6108(feat);
    if (feat->unk_28C != NULL) {
        DatMgr_ReleaseData(feat->unk_28C);
        feat->unk_28C = NULL;
    }
    if (feat->unk_290 != NULL) {
        DatMgr_ReleaseData(feat->unk_290);
        feat->unk_290 = NULL;
    }
    return 0;
}

static s32 BtlFeat30_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlFeat30_Init,
        .update     = BtlFeat30_Update,
        .render     = BtlFeat30_Render,
        .cleanup    = BtlFeat30_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}

static const BattleSpriteAnim data_ov024_020f69cc[6] = {
    {1, 3, 2,  0},
    {4, 6, 5,  6},
    {4, 6, 5,  7},
    {4, 6, 5,  8},
    {4, 6, 5,  9},
    {4, 6, 5, 10},
};
