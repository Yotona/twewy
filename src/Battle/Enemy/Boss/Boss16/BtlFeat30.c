#include "Battle/Core/BtlList.h"
#include "Battle/Enemy/Boss/Boss1516.h"

const BtlFeat30VariantIndices data_ov024_020f68e4 = {
    .palettes = {0x22, 0x2B, 0x1F},
    .bins     = {   1,    2,    3},
};

const BtlFeat30AnimTables data_ov024_020f68f0 = {
    .tables = {data_ov024_020f696c, data_ov024_020f699c, data_ov024_020f69cc},
};

const TaskStages data_ov024_020f68fc = {
    func_ov024_020f620c,
    func_ov024_020f62d8,
    func_ov024_020f63b8,
    func_ov024_020f64d8,
};

const BattleSpriteAnim data_ov024_020f690c[3] = {
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
};

const BattleSpriteAnim data_ov024_020f6924[3] = {
    {5, 7, 6, 0},
    {5, 7, 6, 0},
    {5, 7, 6, 0},
};

const BattleSpriteAnim data_ov024_020f693c[6] = {
    {1, 3, 2, 0},
    {7, 9, 8, 1},
    {7, 9, 8, 2},
    {7, 9, 8, 3},
    {7, 9, 8, 4},
    {7, 9, 8, 5},
};

const BattleSpriteAnim data_ov024_020f696c[6] = {
    {1, 3, 2,  0},
    {4, 6, 5,  6},
    {4, 6, 5,  7},
    {4, 6, 5,  8},
    {4, 6, 5,  9},
    {4, 6, 5, 10},
};

const BattleSpriteAnim data_ov024_020f699c[6] = {
    {1, 3, 2,  0},
    {4, 6, 5,  6},
    {4, 6, 5,  7},
    {4, 6, 5,  8},
    {4, 6, 5,  9},
    {4, 6, 5, 10},
};

const BattleSpriteAnim data_ov024_020f69cc[6] = {
    {1, 3, 2,  0},
    {4, 6, 5,  6},
    {4, 6, 5,  7},
    {4, 6, 5,  8},
    {4, 6, 5,  9},
    {4, 6, 5, 10},
};

const Boss1516TimelineRow data_ov024_020f69fc[32] = {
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
const Boss1516TimelineRow data_ov024_020f6abc[32] = {
    {0x0009, 0x0024, 0},
    {    10,      4, 1},
    {     9,      2, 0},
    {    11,      6, 1},
    {    12,      4, 1},
    {    12,      2, 1},
    {    13,      4, 1},
    {     9,      2, 0},
    {    14,      6, 1},
    {    15,      4, 1},
    {    15,      2, 1},
    {    16,      4, 1},
    {     9,      2, 0},
    {    17,      6, 1},
    {    18,      4, 1},
    {    18,      2, 1},
    {    13,      4, 1},
    {     9,      2, 0},
    {    14,      6, 1},
    {    15,      4, 1},
    {    15,      2, 1},
    {    10,      4, 1},
    {     9,      2, 0},
    {    11,      6, 1},
    {    12,      4, 1},
    {    12,      2, 1},
    {     9,     35, 0},
    {    19,      6, 1},
    {    20,      4, 1},
    {    21,      2, 1},
    {    22,      2, 1},
    {     9,      1, 2},
};

const TaskHandle Tsk_BtlFeat30 = {data_ov024_020f6c24, func_ov024_020f6528, 0x340};

char data_ov024_020f6c24[16] = "Tsk_BtlFeat30";

Boss16EffectStep data_ov024_020f6c34[11] = {
    func_ov024_020f59a0, func_ov024_020f5a2c, func_ov024_020f5a3c, func_ov024_020f5b9c,
    func_ov024_020f5d30, func_ov024_020f5d5c, func_ov024_020f5dd0, func_ov024_020f5e20,
    func_ov024_020f64b4, func_ov024_020f59dc, func_ov024_020f5984,
};

char data_ov024_020f6c60[32] = "prcset_BtlFeat30A";

void func_ov024_020f5790(BtlFeat30* feat) {
    feat->unk_2C0 = (s16)(feat->unk_2C0 + 1);
    feat->unk_2BE = 0;
    feat->unk_338 = 0;
    feat->unk_33A = 0;
    feat->unk_33C = 0;
}

void func_ov024_020f57bc(BtlFeat30* feat, Boss16EffectStep* steps, const char* name) {
    feat->steps    = steps;
    feat->stepName = name;
}

void func_ov024_020f57c8(BtlFeat30* feat, s32 arg1) {
    Data* temp_r0;
    Data* temp_r0_2;
    u16   temp_r4;
    u16   temp_r4_2;

    temp_r0 = feat->unk_28C;
    if (temp_r0 != NULL) {
        DatMgr_ReleaseData((void*)temp_r0);
    }
    temp_r0_2 = feat->unk_290;
    if (temp_r0_2 != NULL) {
        DatMgr_ReleaseData((void*)temp_r0_2);
    }
    temp_r4       = data_ov024_020f6abc[arg1].packIndex;
    feat->unk_28C = DatMgr_LoadPackEntry(1, NULL, 0, (void*)&Iden_BtlSpecial2_Sini, (s32)temp_r4, 0);
    feat->unk_290 =
        DatMgr_LoadPackEntry(1, NULL, 0, (void*)&Iden_BtlSpecial2_Sini, (s32)data_ov024_020f69fc[arg1].packIndex, 0);
    feat->unk_31C = ((BgResourceData*)feat->unk_28C->buffer)->payload;
    feat->unk_320 = ((BgResourceData*)feat->unk_290->buffer)->payload;
    func_0200d1d8((void*)&feat->screenMapEntrys[1], 1, 1, NULL, (void*)&feat->unk_31C, 1, 1);
    func_0200d1d8((void*)&feat->screenMapEntrys[0], 0, 1, NULL, (void*)&feat->unk_320, 1, 1);
    func_0200d858((void*)&feat->screenMapEntrys[1], 0, 0, 0);
    func_0200d858((void*)&feat->screenMapEntrys[0], 0, 0, 0);
    switch ((temp_r4 - 0xA)) {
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
    temp_r4_2 = data_ov024_020f6abc[arg1].animation;
    if (feat->sprite_10.sprite.animIndex == (temp_r4_2 + 1)) {
        return;
    }
    BtlSprite_SetAnimFromTable((void*)&feat->sprite_10, temp_r4_2, 0);
    BtlSprite_SetAnimFromTable((void*)&feat->sprite_78, temp_r4_2, 0);
}

s32 func_ov024_020f5984(BtlFeat30* feat) {
    EasyFade_FadeBothDisplays(FADER_SMOOTH, 0x10, 0x1000);
    return 1;
}

s32 func_ov024_020f59a0(BtlFeat30* feat) {
    g_DisplaySettings.engineState[0].blendMode = 1;
    Display_SetBlendLayers(0, 0, 0x2F);
    g_DisplaySettings.engineState[1].blendMode = 1;
    Display_SetBlendLayers(1, 0, 0x2F);
    func_ov024_020f5790((void*)feat);
    return 2;
}

s32 func_ov024_020f59dc(BtlFeat30* feat) {
    g_DisplaySettings.engineState[0].blendMode = 1;
    Display_SetBlendLayers(0, 1, 0x3E);
    Display_SetBlendCoeffs(0, 6, 0xA);
    g_DisplaySettings.engineState[1].blendMode = 1;
    Display_SetBlendLayers(1, 1, 0x3E);
    Display_SetBlendCoeffs(1, 6, 0xA);
    func_ov024_020f5790((void*)feat);
    return 0;
}

s32 func_ov024_020f5a2c(BtlFeat30* feat) {
    func_ov024_020f5790((void*)feat);
    return 2;
}

s32 func_ov024_020f5a3c(BtlFeat30* feat) {

    BtlFeat30AnimTables     anims   = data_ov024_020f68f0;
    u16                     variant = *(u16*)&feat->unk_0C;
    BtlFeat30VariantIndices indices = data_ov024_020f68e4;

    BtlSprite_LoadFromTable(1, &feat->sprite_10, &(&Iden_BtlPly00)[indices.bins[variant]], anims.tables[variant], 0U,
                            indices.palettes[variant], 0x50U);
    BtlSprite_SetAnimFromTable((void*)&feat->sprite_10, 0U, 0);
    BtlSprite_LoadFromTable(0, (void*)&feat->sprite_78, &(&Iden_BtlPly00)[0], data_ov024_020f693c, 0U, 0x3AU, 0x50U);
    BtlSprite_SetAnimFromTable((void*)&feat->sprite_78, 0U, 0);
    feat->unk_74 = 0x9C000;
    feat->unk_DC = 0x9C000;
    func_ov024_020f5790((void*)feat);
    return 2;
}

void func_ov024_020f5b48(s32 arg0, BattleActor** arg1) {
    BtlCutIn_GetSnapshotScreenX(arg0, (void*)arg1);
    BtlCutIn_GetSnapshotScreenY(arg0, (void*)arg1);
    BtlCutIn_SetSpecialKind((void*)((void*)2));
    CombatActor_SetPendingCommand((void*)(*arg1), 6);
    BtlCutIn_SetSnapshotScreenX(arg0, (void*)arg1, -0x14);
    BtlCutIn_SetSnapshotScreenY(arg0, (void*)arg1, -0x14);
}

s32 func_ov024_020f5b9c(BtlFeat30* feat) {
    BtlSprite_LoadFromTable(1, (void*)&feat->sprite_E0, (void*)&Iden_BtlSpecial2_Sini, data_ov024_020f690c, 0U, 4U, 0x78U);
    BtlSprite_LoadFromTable(1, (void*)&feat->sprite_1B0, (void*)&Iden_BtlSpecial2_Sini, data_ov024_020f6924, 0U, 8U, 0x78U);
    BtlSprite_SetAnimFromTable((void*)&feat->sprite_E0, 0U, 1);
    BtlSprite_SetFlip((void*)&feat->sprite_E0, 0);
    BtlSprite_SetAnimFromTable((void*)&feat->sprite_1B0, 0U, 1);
    BtlSprite_SetFlip((void*)&feat->sprite_1B0, 0);
    feat->unk_140 = 0xE4000;
    feat->unk_144 = 0x9C000;
    feat->unk_210 = 0x1C000;
    feat->unk_214 = 0x9C000;
    BtlSprite_LoadFromTable(0, (void*)&feat->sprite_218, (void*)&Iden_BtlSpecial2_Sini, data_ov024_020f6924, 0U, 8U, 0x78U);
    BtlSprite_LoadFromTable(0, (void*)&feat->sprite_148, (void*)&Iden_BtlSpecial2_Sini, data_ov024_020f690c, 0U, 4U, 0x78U);
    feat->unk_1A8 = 0x1C000;
    feat->unk_1AC = 0x9C000;
    feat->unk_278 = 0xE4000;
    feat->unk_27C = 0x9C000;
    BtlSprite_SetAnimFromTable((void*)&feat->sprite_148, 0U, 1);
    BtlSprite_SetFlip((void*)&feat->sprite_148, 1);
    BtlSprite_SetAnimFromTable((void*)&feat->sprite_218, 0U, 1);
    BtlSprite_SetFlip((void*)&feat->sprite_218, 1);
    SndMgr_StartPlayingSE(SEIDX_YASHIRO_B_BTL_ATCS04);
    SndMgr_StartPlayingSE(SEIDX_KARIYA_B_BTL_ATCM04);
    func_ov024_020f5790((void*)feat);
    return 2;
}

s32 func_ov024_020f5d30(BtlFeat30* feat) {
    *(s16*)&feat->unk_324 = 0;
    *(s16*)&feat->unk_326 = 0;
    func_ov024_020f57c8((void*)feat, 0);
    func_ov024_020f5790((void*)feat);
    return 0;
}

s32 func_ov024_020f5d5c(BtlFeat30* feat) {
    u16 temp_ip;
    u16 temp_lr;
    u16 temp_r1;

    temp_lr       = feat->unk_326;
    feat->unk_326 = (u16)(temp_lr + 1);
    temp_ip       = feat->unk_324;
    if (temp_lr == data_ov024_020f6abc[temp_ip].duration) {
        feat->unk_324 = (u16)(temp_ip + 1);
        feat->unk_326 = 0U;
        temp_r1       = feat->unk_324;
        if (temp_r1 == 0x20) {
            func_ov024_020f5790((void*)feat);
            return 0;
        }
        func_ov024_020f57c8((void*)feat, (s32)temp_r1);
        return 0;
    }
    return 0;
}

s32 func_ov024_020f5dd0(BtlFeat30* feat) {
    BtlSprite_SetAnimFromTable((void*)&feat->sprite_10, 2U, 1);
    BtlSprite_SetAnimFromTable((void*)&feat->sprite_78, 2U, 1);
    feat->unk_280         = 0;
    *(s16*)&feat->unk_324 = 0;
    feat->unk_334         = -0x2000;
    func_ov024_020f5790((void*)feat);
    return 0;
}

s32 func_ov024_020f5e20(BtlFeat30* feat) {
    feat->unk_324 = (u16)(feat->unk_324 + 1);
    feat->unk_74  = (s32)(feat->unk_74 + feat->unk_334);
    feat->unk_DC  = (s32)(feat->unk_DC + feat->unk_334);
    feat->unk_334 = (s32)(feat->unk_334 + 0xCD);
    BtlSprite_SetPosition((void*)&feat->sprite_10, 0x80, (s32)(feat->unk_32C * 0x10) >> 0x10);
    BtlSprite_SetPosition((void*)&feat->sprite_78, 0x80, (s32)(feat->unk_330 * 0x10) >> 0x10);
    if (feat->unk_324 == 2) {
        func_ov024_020f5790((void*)feat);
    }
    return 0;
}

void func_ov024_020f5eb4(BtlFeat30* feat) {
    Data* temp_r0;
    Data* temp_r2_3;
    void* temp_r1;
    void* temp_r2;
    void* temp_r2_2;
    void* temp_r2_4;
    void* var_r1;
    void* var_r1_2;
    void* var_r5;
    void* var_r5_2;

    g_DisplaySettings.engineState[0].bgSettings[1].priority = 2;
    g_DisplaySettings.controls[0].layers                    = g_DisplaySettings.controls[0].layers & ~4 & ~8;
    switch (g_DisplaySettings.engineState[0].bgSettings[1].bgMode) {
        default:
            break;
        case DISPLAY_BGMODE_AFFINE:
        case DISPLAY_BGMODE_PLTT:
        case DISPLAY_BGMODE_BMP256:
        case DISPLAY_BGMODE_BMPDIRECT:
        case DISPLAY_BGMODE_BMPLARGE:
            g_DisplaySettings.engineState[0].bgAffines[1].unk_14 = 1;
            break;
    }
    g_DisplaySettings.engineState[0].bgOffsets[1].hOffset   = 0;
    g_DisplaySettings.engineState[0].bgOffsets[1].vOffset   = 0;
    g_DisplaySettings.engineState[1].bgSettings[1].priority = 2;
    g_DisplaySettings.controls[1].layers                    = g_DisplaySettings.controls[1].layers & ~4 & ~8;
    switch (g_DisplaySettings.engineState[1].bgSettings[1].bgMode) {
        default:
            break;
        case DISPLAY_BGMODE_AFFINE:
        case DISPLAY_BGMODE_PLTT:
        case DISPLAY_BGMODE_BMP256:
        case DISPLAY_BGMODE_BMPDIRECT:
        case DISPLAY_BGMODE_BMPLARGE:
            g_DisplaySettings.engineState[1].bgAffines[1].unk_14 = 1;
            break;
    }
    g_DisplaySettings.engineState[1].bgOffsets[1].hOffset = 0;
    g_DisplaySettings.engineState[1].bgOffsets[1].vOffset = 0;
    feat->unk_288                                         = DatMgr_LoadPackEntry(1, NULL, 0, (void*)&Iden_BtlSpecial2, 1, 0);
    temp_r0                                               = DatMgr_LoadPackEntry(1, NULL, 0, (void*)&Iden_BtlSpecial2, 4, 0);
    feat->unk_284                                         = temp_r0;
    var_r1                                                = Data_GetPackEntryData(temp_r0, 4);
    var_r5                                                = Data_GetPackEntryData(temp_r0, 3);
    feat->unk_294 = BgResMgr_AllocChar32((void*)(g_BgResourceManagers[0]), (void*)var_r1,
                                         g_DisplaySettings.engineState[0].bgSettings[1].charBase, 0, 0x8000);
    feat->unk_2A4 = PaletteMgr_AllocPalette((void*)(g_PaletteManagers[0]), (void*)var_r5, 0U, 0, 0xAU);
    PaletteMgr_Flush((void*)(g_PaletteManagers[0]), (void*)feat->unk_2A4);
    temp_r2_3     = feat->unk_284;
    var_r1_2      = Data_GetPackEntryData(temp_r2_3, 2);
    var_r5_2      = Data_GetPackEntryData(temp_r2_3, 1);
    feat->unk_298 = BgResMgr_AllocChar32((void*)g_BgResourceManagers[1], (void*)var_r1_2,
                                         g_DisplaySettings.engineState[1].bgSettings[1].charBase, 0, 0x8000);
    feat->unk_2A8 = PaletteMgr_AllocPalette((void*)g_PaletteManagers[1], (void*)var_r5_2, 0U, 0, 0xAU);
    PaletteMgr_Flush((void*)g_PaletteManagers[1], (void*)feat->unk_2A8);
    feat->unk_2AC = 0;
    func_ov024_020f57c8((void*)feat, 0);
}

void func_ov024_020f6108(BtlFeat30* feat) {
    BgResource*      resource;
    BgResource*      temp_r1_3;
    BgResource*      temp_r1_4;
    BgResource*      temp_r1_6;
    Data*            temp_r0;
    Data*            temp_r0_2;
    PaletteResource* temp_r1_2;
    PaletteResource* temp_r1_5;

    resource = feat->unk_29C;
    if (resource != NULL) {
        BgResMgr_ReleaseScreen((void*)(g_BgResourceManagers[0]), (void*)resource);
        feat->unk_29C = NULL;
    }
    temp_r1_2 = feat->unk_2A4;
    if (temp_r1_2 != NULL) {
        PaletteMgr_ReleaseResource((void*)(g_PaletteManagers[0]), (void*)temp_r1_2);
        feat->unk_2A4 = NULL;
    }
    temp_r1_3 = feat->unk_294;
    if (temp_r1_3 != NULL) {
        BgResMgr_ReleaseChar((void*)(g_BgResourceManagers[0]), (void*)temp_r1_3);
        feat->unk_294 = NULL;
    }
    temp_r1_4 = feat->unk_2A0;
    if (temp_r1_4 != NULL) {
        BgResMgr_ReleaseScreen((void*)g_BgResourceManagers[1], (void*)temp_r1_4);
        feat->unk_2A0 = NULL;
    }
    temp_r1_5 = feat->unk_2A8;
    if (temp_r1_5 != NULL) {
        PaletteMgr_ReleaseResource((void*)g_PaletteManagers[1], (void*)temp_r1_5);
        feat->unk_2A8 = NULL;
    }
    temp_r1_6 = feat->unk_298;
    if (temp_r1_6 != NULL) {
        BgResMgr_ReleaseChar((void*)g_BgResourceManagers[1], (void*)temp_r1_6);
        feat->unk_298 = NULL;
    }
    temp_r0 = feat->unk_284;
    if (temp_r0 != NULL) {
        DatMgr_ReleaseData((void*)temp_r0);
        feat->unk_284 = NULL;
    }
    temp_r0_2 = feat->unk_288;
    if (temp_r0_2 == NULL) {
        return;
    }
    DatMgr_ReleaseData((void*)temp_r0_2);
    feat->unk_288 = NULL;
}

s32 func_ov024_020f620c(TaskPool* pool, Task* task, void* args) {
    BtlFeat30* feat;

    feat = task->data;
    MI_CpuSet((void*)feat, 0U, 0x340U);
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
    func_ov024_020f5eb4((void*)feat);
    EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x800);
    func_ov024_020f57bc(feat, data_ov024_020f6c34, data_ov024_020f6c60);
    return 1;
}

s32 func_ov024_020f62d8(TaskPool* pool, Task* task, void* args) {
    s32        temp_r0;
    BtlFeat30* feat;

    feat = task->data;
    if (feat->steps[feat->unk_2C0] == 0) {
        return 0;
    }
    do {
        temp_r0 = feat->steps[feat->unk_2C0](feat);
    } while (temp_r0 == 2);
    if (temp_r0 == 1) {
        return 0;
    }
    BtlSprite_Update((void*)&feat->sprite_10);
    BtlSprite_Update((void*)&feat->sprite_78);
    BtlSprite_Update((void*)&feat->sprite_E0);
    BtlSprite_Update((void*)&feat->sprite_148);
    BtlSprite_Update((void*)&feat->sprite_1B0);
    BtlSprite_Update((void*)&feat->sprite_218);
    feat->unk_2AC = (s32)(feat->unk_2AC - 0x6000);
    BtlFeat_ForEachEnmSnapshot(0, (s32)func_ov024_020f5b48, (void*)feat);
    BtlFeat_ForEachEnmSnapshot(1, (s32)func_ov024_020f5b48, (void*)feat);
    return 1;
}

void func_ov024_020f638c(BattleSprite* sprite, s32 arg1, s32 arg2) {
    BtlSprite_SetPosition((void*)sprite, arg1, arg2);
    BtlSprite_SetSortKey((void*)sprite, 0x7FFFFFFF - arg2);
    BtlSprite_Render((void*)sprite);
}

s32 func_ov024_020f63b8(TaskPool* pool, Task* task, void* args) {
    BtlFeat30* feat;

    feat = task->data;
    func_ov024_020f638c((void*)&feat->sprite_10, 0x80, (s32)(feat->unk_74 * 0x10) >> 0x10);
    func_ov024_020f638c((void*)&feat->sprite_E0, (s32)(feat->unk_140 * 0x10) >> 0x10, (s32)(feat->unk_144 * 0x10) >> 0x10);
    func_ov024_020f638c((void*)&feat->sprite_1B0, (s32)(feat->unk_210 * 0x10) >> 0x10, (s32)(feat->unk_214 * 0x10) >> 0x10);
    func_ov024_020f638c((void*)&feat->sprite_148, (s32)(feat->unk_1A8 * 0x10) >> 0x10, (s32)(feat->unk_1AC * 0x10) >> 0x10);
    func_ov024_020f638c((void*)&feat->sprite_218, (s32)(feat->unk_278 * 0x10) >> 0x10, (s32)(feat->unk_27C * 0x10) >> 0x10);
    func_ov024_020f638c((void*)&feat->sprite_78, 0x80, (s32)(feat->unk_DC * 0x10) >> 0x10);
    return 1;
}

void func_ov024_020f6478(BtlFeat30* feat) {
    BtlSprite_Release((void*)&feat->sprite_10);
    BtlSprite_Release((void*)&feat->sprite_78);
    BtlSprite_Release((void*)&feat->sprite_E0);
    BtlSprite_Release((void*)&feat->sprite_148);
    BtlSprite_Release((void*)&feat->sprite_1B0);
    BtlSprite_Release((void*)&feat->sprite_218);
}

s32 func_ov024_020f64b4(BtlFeat30* feat) {
    func_ov024_020f6478((void*)feat);
    func_ov024_020f6108((void*)feat);
    func_ov024_020f5790((void*)feat);
    return 0;
}

s32 func_ov024_020f64d8(TaskPool* pool, Task* task, void* args) {
    Data*      temp_r0;
    Data*      temp_r0_2;
    BtlFeat30* feat;

    feat = task->data;
    func_ov024_020f6478((void*)feat);
    func_ov024_020f6108((void*)feat);
    temp_r0 = feat->unk_28C;
    if (temp_r0 != NULL) {
        DatMgr_ReleaseData((void*)temp_r0);
        feat->unk_28C = NULL;
    }
    temp_r0_2 = feat->unk_290;
    if (temp_r0_2 != NULL) {
        DatMgr_ReleaseData((void*)temp_r0_2);
        feat->unk_290 = NULL;
    }
    return 0;
}

s32 func_ov024_020f6528(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov024_020f68fc;
    return stages.iter[arg3](pool, task, arg2);
}
