// Boss05 (USA overlay 20). See docs/ov019-023-decomp.md for validation and matching status.
#include "Battle/Enemy/Boss/Overlay020.h"
#include <nitro/math.h>

// The delinked coordinate tables are split at each y half. Both halves keep the
// original 8-byte BtlVec2 stride, so read each split table through this view.
typedef struct Overlay020CoordSlot {
    s32 value;
    s32 next;
} Overlay020CoordSlot;

#define Overlay020_CoordAt(table, index) (((const Overlay020CoordSlot*)(table))[(index)].value)

const BattleSpriteDesc data_ov020_020f6d84 = {&data_ov020_020f6dec, data_ov020_020f6e4c, 0xC, 0, 0x8C};

const BattleSpriteDesc data_ov020_020f6d94 = {&data_ov020_020f6dec, data_ov020_020f6e4c, 0xC, 0, 0x114};

const BattleSpriteDesc data_ov020_020f6da4 = {&data_ov020_020f6e04, data_ov020_020f6dc4, 0, 4, 0x58};

const BattleSpriteDesc data_ov020_020f6db4 = {&data_ov020_020f6dec, data_ov020_020f6e4c, 0, 0, 0x252};

const BattleSpriteAnim data_ov020_020f6dc4[3] = {
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 2},
};

const BinIdentifier data_ov020_020f6ddc = {0x14, data_ov020_020f70b8};

const BinIdentifier data_ov020_020f6de4 = {0x00000014, data_ov020_020f70f8};

const BinIdentifier data_ov020_020f6dec = {0x14, data_ov020_020f70d8};

const BinIdentifier data_ov020_020f6df4 = {0x00000014, data_ov020_020f7118};

const BinIdentifier data_ov020_020f6dfc = {0x00000014, data_ov020_020f7138};

const BinIdentifier data_ov020_020f6e04 = {0x14, data_ov020_020f7158};

const BattleSpriteAnim data_ov020_020f6e0c[8] = {
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 2},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
};

const BattleSpriteAnim data_ov020_020f6e4c[24] = {
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 2},
    {1, 3, 2, 3},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 2},
    {1, 3, 2, 3},
    {1, 3, 2, 4},
    {1, 3, 2, 5},
    {1, 3, 2, 6},
    {1, 3, 2, 7},
};

const BattleSpriteDesc data_ov020_020f6f0c = {&data_ov020_020f6ddc, data_ov020_020f6e0c, 0, 1, 0x1BC};

const s16 data_ov020_020f6f1c[8] = {
    1, 2, 2, 2, 3, 3, 4, 4,
};

const s16 data_ov020_020f6f2c[24] = {
    1, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 8, 8, 9, 9, 9, 9, 9, 9, 9, 9,
};

const TaskHandle data_ov020_020f6f5c = {data_ov020_020f717c, func_ov020_020f1f6c, 0x2B8};

const TaskStages data_ov020_020f6f68 = {
    func_ov020_020f195c,
    func_ov020_020f1c90,
    func_ov020_020f1da0,
    func_ov020_020f1f28,
};

const u32 data_ov020_020f6f78[3] = {
    0x000C0000,
    0x000E000D,
    0x0000000F,
};

const BtlBoss05UGStateTable data_ov020_020f6f84 = {
    .steps = {func_ov020_020f3584, func_ov020_020f3634, func_ov020_020f3d5c},
};

const TaskHandle data_ov020_020f6f90 = {data_ov020_020f7190, func_ov020_020f4a04, 0x2A0};

const TaskStages data_ov020_020f6f9c = {
    func_ov020_020f4130,
    func_ov020_020f45e4,
    func_ov020_020f481c,
    func_ov020_020f49b8,
};

const s32 data_ov020_020f6fac[5] = {
    -0x64000, 0x64000, 0x64000, 0x64000, 0x64000,
};

const TaskHandle data_ov020_020f6fc0 = {data_ov020_020f75b4, func_ov020_020f5478, 0xD8};

const TaskStages data_ov020_020f6fcc = {
    func_ov020_020f4d54,
    func_ov020_020f535c,
    func_ov020_020f53c0,
    func_ov020_020f53c8,
};

const BattleAnimLayerFrame data_ov020_020f6fdc[4] = {
    {2,  1, 22, 0},
    {2,  3, 23, 0},
    {2,  5, 24, 0},
    {0, -1,  0, 0},
};

const BattleAnimLayerFrame data_ov020_020f6ffc[4] = {
    {2,  2, 22, 0},
    {2,  4, 23, 0},
    {2,  6, 24, 0},
    {0, -1,  0, 0},
};

const TaskHandle data_ov020_020f701c = {data_ov020_020f75cc, func_ov020_020f5e10, 0x80};

const TaskStages data_ov020_020f7028 = {
    func_ov020_020f5818,
    func_ov020_020f5d34,
    func_ov020_020f5d88,
    func_ov020_020f5d90,
};

const TaskHandle data_ov020_020f7038 = {data_ov020_020f75e4, func_ov020_020f610c, 0x8C};

const TaskStages data_ov020_020f7044 = {
    func_ov020_020f5f74,
    func_ov020_020f6054,
    func_ov020_020f6090,
    func_ov020_020f60ec,
};

const TaskHandle data_ov020_020f7054 = {data_ov020_020f75fc, func_ov020_020f657c, 0x94};

const TaskStages data_ov020_020f7060 = {
    func_ov020_020f6288,
    func_ov020_020f64c4,
    func_ov020_020f6500,
    func_ov020_020f655c,
};

const TaskHandle data_ov020_020f7070 = {data_ov020_020f7614, func_ov020_020f6d3c, 0x1F0};

const TaskStages data_ov020_020f707c = {
    func_ov020_020f6a88,
    func_ov020_020f6b90,
    func_ov020_020f6c44,
    func_ov020_020f6ce0,
};

const BattleSpriteDesc* data_ov020_020f70a0[1] = {
    &data_ov020_020f6da4,
};

const BattleSpriteDesc* data_ov020_020f70a4[5] = {
    &data_ov020_020f6db4, &data_ov020_020f6d94, &data_ov020_020f6d94, &data_ov020_020f6d84, &data_ov020_020f6d84,
};

char data_ov020_020f70b8[32] = "Apl_Mot/Grp_BtlBoss05_RG.bin";

char data_ov020_020f70d8[32] = "Apl_Mot/Grp_BtlBoss05_UG.bin";

char data_ov020_020f70f8[32] = "Apl_Mot/Grp_BtlBoss05_RBG.bin";

char data_ov020_020f7118[32] = "Apl_Mot/Grp_BtlBoss05_RGBG.bin";

char data_ov020_020f7138[32] = "Apl_Mot/Grp_BtlBoss05_UGBG.bin";

char data_ov020_020f7158[36] = "Apl_Mot/Grp_BtlBoss05_UG_eff2.bin";

char data_ov020_020f717c[20] = "Tsk_BtlBoss05_RG";

char data_ov020_020f7190[20] = "Tsk_BtlBoss05_UG";

// The target symbol table splits each coordinate pair at the y half.
#pragma explicit_zero_data on
s32 data_ov020_020f71a4[1] = {
    -0x58000,
};
#pragma explicit_zero_data off

s32 data_ov020_020f71a8[7] = {
    0, 0, 0, 0, 0, 0x58000, 0,
};

BattleShakeStep data_ov020_020f71c4[3] = {
    { 8, 0, -41472, 20480},
    {11, 0,  14520, -5958},
    {-1, 0,      0,     0},
};

BattleShakeStep data_ov020_020f71e8[3] = {
    { 8, 0, 16384, -24576},
    { 8, 0,  2048, -35840},
    {-1, 0,     0,      0},
};

BattleShakeStep data_ov020_020f720c[3] = {
    { 8, 0, -16384, -24576},
    { 8, 0,  -2048, -35840},
    {-1, 0,      0,      0},
};

BattleShakeStep data_ov020_020f7230[3] = {
    { 8, 0,  41472, 20480},
    {11, 0, -14520, -5958},
    {-1, 0,      0,     0},
};

#pragma explicit_zero_data on
s32 data_ov020_020f7254[1] = {
    0x0,
};
#pragma explicit_zero_data off

s32 data_ov020_020f7258[9] = {
    0x80000, 0x2D000, 0xBA000, 0x153000, 0xBA000, 0x2D000, 0x178000, 0x153000, 0x178000,
};

#pragma explicit_zero_data on
s32 data_ov020_020f727c[1] = {
    0x0,
};
#pragma explicit_zero_data off

s32 data_ov020_020f7280[9] = {
    0x80000, -0x73000, 0x1A000, 0x1F3000, 0x1A000, -0x73000, 0x218000, 0x1F3000, 0x218000,
};

#pragma explicit_zero_data on
s32 data_ov020_020f72a4[1] = {
    0,
};
#pragma explicit_zero_data off

s32 data_ov020_020f72a8[9] = {
    0, -184320, -237568, 184320, -237568, -184320, 32768, 184320, 32768,
};

BattleShakeStep data_ov020_020f72cc[4] = {
    { 8, 0,  -2048, 35840},
    { 8, 0, -13824, 25600},
    { 8, 0,   2048,  1024},
    {-1, 0,      0,     0},
};

BattleShakeStep data_ov020_020f72fc[4] = {
    { 8, 0,  2048, 35840},
    { 8, 0, 13824, 25600},
    { 8, 0, -2048,  1024},
    {-1, 0,     0,     0},
};

BattleShakeStep data_ov020_020f732c[4] = {
    {10, 0, -4506, -6144},
    {10, 0, -6963, -5325},
    {12, 0, -4792,  1368},
    {-1, 0,     0,     0},
};

BattleShakeStep data_ov020_020f735c[4] = {
    {10, 0, 4506, -6144},
    {10, 0, 6963, -5325},
    {12, 0, 4792,  1368},
    {-1, 0,    0,     0},
};

BattleShakeStep data_ov020_020f738c[6] = {
    { 8, 0, 8192, 32768},
    { 8, 0,    0, 22528},
    { 8, 0, 5120, 10240},
    {12, 0,    0,     0},
    { 2, 0,    0,     0},
    {-1, 0,    0,     0},
};

BattleShakeStep data_ov020_020f73d4[6] = {
    { 8, 0, -8192, 32768},
    { 8, 0,     0, 22528},
    { 8, 0, -5120, 10240},
    {12, 0,     0,     0},
    { 2, 0,     0,     0},
    {-1, 0,     0,     0},
};

BattleShakeStep data_ov020_020f741c[6] = {
    { 2, 0,     0,      0},
    { 6, 0,     0,      0},
    { 8, 0, -5120, -10240},
    { 8, 0,     0, -22528},
    { 8, 0, -8192, -32768},
    {-1, 0,     0,      0},
};

BattleShakeStep data_ov020_020f7464[6] = {
    { 2, 0,    0,      0},
    { 6, 0,    0,      0},
    { 8, 0, 5120, -10240},
    { 8, 0,    0, -22528},
    { 8, 0, 8192, -32768},
    {-1, 0,    0,      0},
};

BattleShakeStep data_ov020_020f74ac[11] = {
    { 1, 0,   16384,   77824},
    {10, 0,       0,       0},
    { 1, 0,  -98304,   61440},
    {12, 0,       0,       0},
    { 1, 0,   73728,  237568},
    {18, 0,       0,       0},
    { 1, 0,  159744,  -90112},
    { 8, 0,       0,       0},
    { 1, 0, -135168, -163840},
    { 9, 0,       0,       0},
    {-1, 0,       0,       0},
};

BattleShakeStep data_ov020_020f7530[11] = {
    { 1, 0,  -16384,   77824},
    {10, 0,       0,       0},
    { 1, 0,   98304,   61440},
    {12, 0,       0,       0},
    { 1, 0,  -73728,  237568},
    {18, 0,       0,       0},
    { 1, 0, -159744,  -90112},
    { 8, 0,       0,       0},
    { 1, 0,  135168, -163840},
    { 9, 0,       0,       0},
    {-1, 0,       0,       0},
};

char data_ov020_020f75b4[24] = "Tsk_BtlFieldBoss05_RG";

char data_ov020_020f75cc[24] = "Tsk_BtlFieldBoss05_UG";

char data_ov020_020f75e4[24] = "Tsk_BtlBoss05_ShotRG";

char data_ov020_020f75fc[24] = "Tsk_BtlBoss05_ShotUG";

char data_ov020_020f7614[24] = "Tsk_BtlBoss05_BindShot";

#pragma explicit_zero_data on
u8 data_ov020_020f762c[20] = {0};
#pragma explicit_zero_data off

u8 data_ov020_020f7640[4]; // bind-shot mode (halfword); retail gives the object four bytes
u8 data_ov020_020f7644[12];
u8 data_ov020_020f7650[12];
u8 data_ov020_020f765c[4];

void func_ov020_020f1080(BtlBoss05RG* rg, void (*arg1)(BtlBoss05RG*)) {
    BtlEnmAi_ResetState((void*)rg);
    rg->unk_298 = arg1;
    rg->unk_294 = 0;
    rg->unk_28C = 0;
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov020_020f10a4(BtlBoss05RG* rg, u16 arg1, s32 arg2) {
    const BattleSpriteDesc* desc;

    BtlSprite_Release((void*)&rg->sprite.sprite);
    // Retail reads the template from memory instead of folding its constant fields, so it is read through a cast.
    desc = (const BattleSpriteDesc*)(const u32*)&data_ov020_020f6f0c;
    BtlEnmMgr_LoadSprite(1, (void*)&rg->sprite.sprite, desc->iden, (const u8*)desc->table, arg1, 0U, desc->charTiles, 0, 2U,
                         data_ov020_020f6f1c[arg1]);
    Sprite_ChangePalette((void*)&rg->sprite.sprite, 1, (void*)rg->unk_288, 5U, 1U);
    rg->sprite.basePaletteSource = rg->sprite.sprite.unk3C;
    rg->sprite.basePalette       = rg->sprite.sprite.paletteData;
    if (arg2 & 1) {
        rg->sprite.sprite.animationMode = 2;
    } else {
        rg->sprite.sprite.animationMode = 1;
    }
}

void func_ov020_020f1158(BtlBoss05RG* rg) {
    if (gBattle->state != 2) {
        return;
    }
    func_ov020_020f1080((void*)rg, func_ov020_020f1708);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov020_020f1188(BtlBoss05RG* rg) {
    BattleSprite* temp_r0;

    switch (rg->unk_294) {
        case 0:
            func_ov020_020f10a4((void*)rg, 4, 1);
            rg->unk_294 = (u32)(rg->unk_294 + 1);
            return;
        case 1:
            if (SpriteMgr_IsAnimationFinished((void*)&rg->sprite.sprite) == 0) {
                return;
            }
            rg->unk_2AC = 1;
            BtlEnmMgr_LoadSprite(1, (void*)&rg->sprite_220, &data_ov020_020f6dec, (const u8*)data_ov020_020f6e4c, 0x11U, 4U,
                                 0x1CU, 1, 2U, ((const s16*)(const u32*)data_ov020_020f6f2c)[0x11]);
            rg->sprite_220.sprite.animationMode = 1;
            if (rg->unk_2A8 == 0) {
                rg->unk_280 = -0x2C;
                BtlSprite_SetFlip((void*)&rg->sprite_220, 0);
            } else {
                rg->unk_280 = 0x2C;
                BtlSprite_SetFlip((void*)&rg->sprite_220, 1);
            }
            rg->unk_282 = -0x2B;
            BtlEnmMgr_PlaySe(1, 0x317, rg->actor.position.x);
            rg->unk_294              = (u32)(rg->unk_294 + 1);
            gBoss05RGShared.sfxTimer = 0U;
            return;
        case 2:
            gBoss05RGShared.sfxTimer = (u16)(gBoss05RGShared.sfxTimer + 1);
            if ((u32)gBoss05RGShared.sfxTimer >= 6U) {
                BtlEnmMgr_PlaySe(1, 0x317, rg->actor.position.x);
                gBoss05RGShared.sfxTimer = 0U;
            }
            if ((s32)(rg->unk_28C) > 0x1E) {
                BtlSprite_Release((void*)&rg->sprite_220);
                rg->unk_280 = 0;
                rg->unk_282 = 0;
                BtlEnmMgr_LoadSprite(1, (void*)&rg->sprite_220, &data_ov020_020f6dec, (const u8*)data_ov020_020f6e4c, 0x14U,
                                     4U, 0x1CU, 1, 2U, ((const s16*)(const u32*)data_ov020_020f6f2c)[0x14]);
                rg->sprite_220.sprite.animationMode = 1;
                temp_r0                             = (void*)&rg->sprite_220;
                if (rg->unk_2A8 == 0) {
                    BtlSprite_SetFlip((void*)temp_r0, 0);
                } else {
                    BtlSprite_SetFlip((void*)temp_r0, 1);
                }
                rg->unk_294 = (u32)(rg->unk_294 + 1);
            }
            rg->unk_28C = (s32)(rg->unk_28C + 1);
            return;
        case 3:
            gBoss05RGShared.sfxTimer = (u16)(gBoss05RGShared.sfxTimer + 1);
            if ((u32)gBoss05RGShared.sfxTimer >= 0xCU) {
                BtlEnmMgr_PlaySe(1, 0x318, rg->actor.position.x);
                gBoss05RGShared.sfxTimer = 0U;
            }
            if ((s32)(rg->unk_28C) > 0x3C) {
                BtlEnmMgr_PlaySe(1, 0x319, rg->actor.position.x);
                BtlEnmAi_PlaySe((void*)rg, 0x4D6);
                BtlSprite_Release((void*)&rg->sprite_220);
                rg->unk_2AC = 0;
                func_ov020_020f10a4((void*)rg, 5, 1);
                rg->unk_294 = (u32)(rg->unk_294 + 1);
                EasyTask_CreateTask(&gBattle->subPool, (void*)&data_ov020_020f7038, NULL, 0, NULL, (void*)&rg->unk_29C);
            }
            rg->unk_28C = (s32)(rg->unk_28C + 1);
            return;
        case 4:
            if (SpriteMgr_IsAnimationFinished((void*)&rg->sprite.sprite) == 0) {
                return;
            }
            func_ov020_020f1080((void*)rg, func_ov020_020f1708);
            return;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov020_020f14c8(BtlBoss05RG* rg) {
    s32 temp_r0;
    s32 var_r5;

    rg->unk_28C = (s32)(rg->unk_28C + 1);
    if ((rg->unk_2B0 != 0) && ((s32)(rg->unk_28C) > 0x2B)) {
        if (rg->unk_2A8 == 0) {
            var_r5 = rg->actor.position.x - 0x88000;
        } else {
            var_r5 = rg->actor.position.x + 0x88000;
        }
        if (BtlHit_AttackAt(BtlHit_GetAttackInfo(0x137U), (void*)&rg->actor.baseArgs.power, var_r5,
                            ((BattleActor*)gBattle->partner)->position.y, 0) != 0)
        {
            rg->unk_2B0 = 0;
        }
    }
    switch ((s32)rg->unk_294) {
        case 0:
            BtlEnmAi_PlaySe((void*)rg, 0x4D5);
            func_ov020_020f10a4((void*)rg, 6, 1);
            rg->unk_294 += 1;
            rg->unk_2B0 = 1;
            return;
        case 1:
            if (SpriteMgr_IsAnimationFinished((void*)&rg->sprite.sprite) == 0) {
                return;
            }
            func_ov020_020f10a4((void*)rg, 7, 1);
            BtlEnmMgr_PlaySe(1, 0x314, rg->actor.position.x);
            rg->unk_294 += 1;
            return;
        case 2:
            if (SpriteMgr_IsAnimationFinished((void*)&rg->sprite.sprite) == 0) {
                return;
            }
            func_ov020_020f1080((void*)rg, func_ov020_020f1708);
            return;
    }
}

void func_ov020_020f160c(BtlBoss05RG* rg) {
    if (rg->unk_28C == 0) {
        func_ov020_020f10a4((void*)rg, 1, 1);
        BtlEnmMgr_PlaySe(1, 0x312, rg->actor.position.x);
    }
    rg->unk_28C = (s32)(rg->unk_28C + 1);
    if (SpriteMgr_IsAnimationFinished((void*)&rg->sprite.sprite) == 0) {
        return;
    }
    func_ov020_020f10a4((void*)rg, 2, 0);
    gBoss05RGShared.unk_00 = 1;
    func_ov020_020f1080((void*)rg, func_ov020_020f16e0);
}

void func_ov020_020f1690(BtlBoss05RG* rg) {
    if (rg->unk_28C == 0) {
        func_ov020_020f10a4((void*)rg, 3, 1);
    }
    rg->unk_28C = (s32)(rg->unk_28C + 1);
    if (SpriteMgr_IsAnimationFinished((void*)&rg->sprite.sprite) == 0) {
        return;
    }
    func_ov020_020f1080((void*)rg, func_ov020_020f1708);
}

void func_ov020_020f16e0(BtlBoss05RG* rg) {
    if (gBoss05RGShared.unk_00 != 0) {
        return;
    }
    func_ov020_020f1080((void*)rg, func_ov020_020f1690);
}

void func_ov020_020f1708(BtlBoss05RG* rg) {
    s32 temp_r1;

    if (rg->unk_28C == 0) {
        func_ov020_020f10a4((void*)rg, 0, 0);
        rg->unk_290 = (s32)BtlEnmAi_RollIdleTime((void*)rg);
    }
    temp_r1     = rg->unk_28C + 1;
    rg->unk_28C = temp_r1;
    if (temp_r1 < (s32)(rg->unk_290)) {
        return;
    }
    if (BtlEnmAi_RollAttack((void*)rg) != 0) {
        if ((u32)RNG_Next(0x64U) < 0x32U) {
            func_ov020_020f1080((void*)rg, func_ov020_020f1188);
            return;
        }
        func_ov020_020f1080((void*)rg, func_ov020_020f14c8);
        return;
    }
    if ((u32)RNG_Next(0x64U) < 0x32U) {
        func_ov020_020f1080((void*)rg, func_ov020_020f160c);
        return;
    }
    rg->unk_28C = 1;
    rg->unk_290 = (s32)BtlEnmAi_RollIdleTime((void*)rg);
}

void func_ov020_020f17cc(BtlBoss05RG* rg) {
    if (gBoss05RGShared.unk_00 == 0) {
        rg->actor.flags &= ~0x10;
    } else {
        rg->actor.flags |= 0x10;
    }
}

void func_ov020_020f17f0(BtlBoss05RG* rg) {
    if (rg->spriteIndex == 0) {
        if (gBoss05RGShared.unk_00 == 0) {
            func_ov020_020f1080((void*)rg, func_ov020_020f1708);
            return;
        }
        func_ov020_020f1080((void*)rg, func_ov020_020f16e0);
        return;
    }
    func_ov020_020f1080((void*)rg, func_ov020_020f17cc);
}

void func_ov020_020f1844(BtlBoss05RG* rg) {
    if ((rg->unk_28C == 0) && (gBoss05PendingScreen != 0) && (gBattle->encounterId != 0x14) && (rg->actor.flags & 0x2000)) {
        BtlEnmAi_GrantRewards((void*)rg);
        gBoss05PendingScreen = 0;
    }
    rg->unk_28C = (s32)(rg->unk_28C + 1);
}

void func_ov020_020f18b4(BtlBoss05RG* rg) {
    if (rg->spriteIndex == 1) {
        rg->actor.flags |= 0x10;
    }
    if ((rg->spriteIndex == 0) && (rg->unk_28C == 0)) {
        func_ov020_020f10a4((void*)rg, 0, 0);
        rg->unk_28C = (s32)(rg->unk_28C + 1);
    }
    if (gBattle->flags & 2) {
        return;
    }
    if (rg->spriteIndex == 0) {
        func_ov020_020f1080((void*)rg, func_ov020_020f1708);
        return;
    }
    rg->actor.flags &= ~0x10;
    func_ov020_020f1080((void*)rg, func_ov020_020f17cc);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov020_020f195c(TaskPool* pool, Task* task, void* args) {
    BattleEnemySpawn spawn;

    const BattleSpriteDesc* desc;
    Data*                   var_r0;
    s32                     temp_r0;
    s32                     temp_r0_2;
    s32                     temp_r0_3;
    s32                     temp_r0_4;
    s32                     temp_r0_5;
    s32                     var_r1;
    void*                   temp_r1;
    BtlBoss05RG*            rg;

    rg = task->data;
    MI_CpuSet((void*)rg, 0U, 0x2B8U);
    BtlEnmMgr_InitActor((void*)rg, (void*)args);
    rg->unk_2B4 = 1;
    rg->unk_2AC = 0;
    if (rg->spriteIndex == 0) {
        gBoss05RGShared.parts[0] = rg;
        if (BinMgr_FindById((s32)((u8*)((const u8*)(&data_ov020_020f6ddc)))) == NULL) {
            var_r0 = DatMgr_LoadPackEntry(2, NULL, 0, (void*)&data_ov020_020f6ddc, 5, 0);
        } else {
            var_r0 = DatMgr_LoadPackEntryDirect(2, (void*)&data_ov020_020f6ddc, 5, 0);
        }
        rg->unk_284 = var_r0;
        rg->unk_288 = Data_GetPackEntryData(var_r0, 1);
        // Read through a cast for the same reason as in func_ov020_020f10a4.
        desc = (const BattleSpriteDesc*)(const u32*)&data_ov020_020f6f0c;
        BtlEnmMgr_LoadSprite(1, (void*)&rg->sprite.sprite, desc->iden, (const u8*)desc->table, desc->entry, 0U,
                             desc->charTiles, 0, 2U, data_ov020_020f6f1c[desc->entry]);
        rg->sprite.sprite.animationMode = 1;
        Sprite_ChangePalette((void*)&rg->sprite.sprite, 1, (void*)rg->unk_288, 5U, 1U);
        rg->sprite.basePaletteSource = rg->sprite.sprite.unk3C;
        rg->sprite.basePalette       = rg->sprite.sprite.paletteData;
        BtlEnmAi_AddToSubList((void*)rg);
        rg->actor.flags |= 0x40000000;
        temp_r0 = gBattle->stages[1].width;
        if (gBattle->encounterId == 0x14) {
            temp_r0_2            = ((temp_r0 / 2)) + 0x2B000;
            rg->actor.position.x = temp_r0_2;
            rg->homeX            = temp_r0_2;
            temp_r0_3            = gBattle->stages[1].centerY + 0x70000;
            rg->actor.position.y = temp_r0_3;
            rg->homeY            = temp_r0_3;
            rg->unk_29C          = (s32)(rg->actor.position.x - 0x58000);
            rg->unk_2A8          = 0;
            spawn.x              = rg->actor.position.x - 0x20000;
            var_r1               = gBattle->flags | 0x200000;
        } else {
            temp_r0_4            = ((temp_r0 / 2)) - 0x2B000;
            rg->actor.position.x = temp_r0_4;
            rg->homeX            = temp_r0_4;
            temp_r0_5            = gBattle->stages[1].centerY + 0x62000;
            rg->actor.position.y = temp_r0_5;
            rg->homeY            = temp_r0_5;
            rg->unk_29C          = (s32)(rg->actor.position.x + 0x58000);
            rg->unk_2A8          = 1;
            spawn.x              = rg->actor.position.x + 0x20000;
            var_r1               = gBattle->flags | 0x100000;
        }
        gBattle->flags       = var_r1;
        rg->actor.position.z = 0;
        rg->homeZ            = 0;
        rg->unk_2A0          = (s32)(rg->actor.position.y + 0x50000);
        rg->unk_2A4          = (s32)(rg->actor.position.z - 0x50000);
        BtlEnmMgr_SpawnBossBar((void*)rg);
        rg->actor.flags |= 0x08000000;
        gBattle->goal = 1;
        func_ov020_020f1080((void*)((BattleActor*)rg), func_ov020_020f1158);
        spawn.sprite = 1;
        spawn.group  = rg->group;
        spawn.flags  = (spawn.flags & ~1) | 1;
        spawn.y      = rg->actor.position.y + 0x10000;
        spawn.z      = -0x40000;
        BtlEnmMgr_SpawnPair((void*)&data_ov020_020f6f5c, NULL, &spawn, NULL);
    } else {
        gBoss05RGShared.parts[1] = rg;
        BtlEnmAi_AddToSubList((void*)rg);
        rg->actor.flags |= 0x48000000;
        func_ov020_020f1080((void*)((BattleActor*)rg), func_ov020_020f17cc);
    }
    return 1;
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov020_020f1c90(TaskPool* pool, Task* task, void* args) {
    BtlBoss05RGCallback temp_r1;
    s32                 temp_r2;
    BtlBoss05RG*        rg;

    rg = task->data;
    switch ((u32)BtlActor_PopPendingCommand((void*)&rg->actor)) {
        default:
            break;
        case 1:
        case 2:
            func_ov020_020f1080((void*)&rg->actor, func_ov020_020f17f0);
            break;
        case 3:
            func_ov020_020f1080((void*)&rg->actor, func_ov020_020f1844);
            break;
        case 6:
            func_ov020_020f1080((void*)&rg->actor, func_ov020_020f18b4);
            break;
        case 4:
        case 5:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
            break;
    }
    temp_r1 = rg->unk_298;
    if (temp_r1 != NULL) {
        temp_r1((void*)rg);
    }
    if (rg->spriteIndex == 0) {
        temp_r2 = ((BattleActor*)gBattle->partner)->position.x;
        if ((s32)rg->actor.position.x > temp_r2) {
            rg->actor.isFlipped = 0;
        }
        if ((s32)rg->actor.position.x < temp_r2) {
            rg->actor.isFlipped = 1;
        }
        BtlActor_UpdateEffects(1, (void*)&rg->actor);
        BtlSprite_Update((void*)&rg->sprite.sprite);
        if (rg->unk_2AC != 0) {
            BtlSprite_Update((void*)&rg->sprite_220);
        }
    }
    return (rg->unk_2B4);
}

s32 func_ov020_020f1da0(TaskPool* pool, Task* task, void* args) {
    BattleSprite* temp_r0;
    s32           temp_r0_2;
    s32           temp_r5;
    BtlBoss05RG*  rg;

    rg = task->data;
    if (rg->spriteIndex != 0) {
        return 1;
    }
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        if (rg->unk_2AC != 0) {
            BtlSprite_Release((void*)&rg->sprite_220);
            rg->unk_2AC = 0;
        }
        return 1;
    }
    temp_r0 = (void*)&rg->sprite.sprite;
    if (rg->unk_2A8 == 0) {
        BtlSprite_SetFlip((void*)temp_r0, 0);
    } else {
        BtlSprite_SetFlip((void*)temp_r0, 1);
    }
    if ((rg->actor.flags & 0x1000) || (gBoss05RGShared.parts[1]->actor.flags & 0x1000)) {
        rg->actor.flags &= ~0x1000;
        gBoss05RGShared.parts[1]->actor.flags = (s32)(gBoss05RGShared.parts[1]->actor.flags & ~0x1000);
        rg->sprite.paletteTimer               = 0xC;
        rg->sprite.flags                      = (u16)(rg->sprite.flags | 0x1000);
        BtlSprite_SetPaletteMode((void*)&rg->sprite.sprite, 2);
    }
    temp_r5   = BtlStage_ToScreenX(1, rg->actor.position.x);
    temp_r0_2 = BtlStage_ToScreenY(1, rg->actor.position.y, rg->actor.position.z);
    BtlSprite_SetPosition((void*)&rg->sprite.sprite, temp_r5, temp_r0_2);
    rg->actor.screenX = (s16)temp_r5;
    rg->actor.screenY = (s16)temp_r0_2;
    BtlSprite_SetSortKey((void*)&rg->sprite.sprite, 0x7FFFFFFF - rg->actor.position.y);
    BtlSprite_Render((void*)&rg->sprite.sprite);
    rg->actor.screenX = (s16)temp_r5;
    rg->actor.screenY = (s16)temp_r0_2;
    if (rg->unk_2AC != 0) {
        BtlSprite_SetPosition((void*)&rg->sprite_220, (s32)(s16)(temp_r5 + rg->unk_280), (s32)(s16)(temp_r0_2 + rg->unk_282));
        BtlSprite_SetSortKey((void*)&rg->sprite_220, 1);
        BtlSprite_Render((void*)&rg->sprite_220);
    }
    return 1;
}

s32 func_ov020_020f1f28(TaskPool* pool, Task* task, void* args) {
    BtlBoss05RG* rg;

    rg = task->data;
    if (rg->spriteIndex == 0) {
        BtlEnmAi_ReleaseSubAttackSlot((void*)rg);
        BtlEnmAi_RemoveFromSubList((void*)rg);
        BtlSprite_Release((void*)&rg->sprite.sprite);
        DatMgr_ReleaseData((void*)rg->unk_284);
    } else {
        BtlEnmAi_RemoveFromSubList((void*)rg);
    }
    return 1;
}

s32 func_ov020_020f1f6c(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov020_020f6f68;
    return stages.iter[arg3](pool, task, arg2);
}

void func_ov020_020f1fb4(BtlBoss05UG* ug, void (*arg1)(BtlBoss05UG*)) {
    BtlEnmAi_ResetState((void*)ug);
    ug->unk_284 = arg1;
    ug->unk_280 = 0;
    ug->unk_278 = 0;
}

void func_ov020_020f1fd8(BtlBoss05UG* ug, s32 arg1) {
    BtlBoss05UGStateTable table = data_ov020_020f6f84;

    func_ov020_020f1fb4(ug, table.steps[arg1]);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov020_020f2010(BtlBoss05UG* ug, u16 arg1, s32 arg2) {
    BattleSpriteDesc* temp_r4;

    temp_r4 = BtlEnmMgr_GetSpriteDesc((void*)ug);
    BtlSprite_Release((void*)&ug->sprite);
    BtlEnmMgr_LoadSprite(0, (void*)&ug->sprite, temp_r4->iden, (const u8*)temp_r4->table, (u16)arg1, 0U,
                         (u16)(s32)(temp_r4->charTiles), 0, 2U, data_ov020_020f6f2c[arg1]);
    Sprite_ChangePalette((void*)&ug->sprite, 0, (void*)ug->unk_290, 5U, 1U);
    ug->sprite.basePaletteSource = ug->sprite.sprite.unk3C;
    ug->sprite.basePalette       = ug->sprite.sprite.paletteData;
    if (arg2 & 1) {
        ug->sprite.sprite.animationMode = 2;
    } else {
        ug->sprite.sprite.animationMode = 1;
    }
}

void func_ov020_020f20c4(BtlBoss05UG* ug) {
    if (ug->spriteIndex != 0) {
        return;
    }
    if (gBoss05RGShared.unk_00 == 0) {
        ug->actor.flags |= 0x10;
    } else {
        ug->actor.flags &= ~0x10;
    }
}

s32 func_ov020_020f20f8(s32* arg0, s32* arg1, s32* arg2, s32* arg3) {
    s16 temp_ip;
    s16 temp_r2_2;
    s32 var_r6;
    s32 var_r7;
    u16 temp_r0;

    var_r6  = *arg0 - *arg2;
    var_r7  = *arg1 - *arg3;
    temp_r0 = FX_Atan2Idx(var_r7, var_r6);
    if (var_r6 < 0) {
        var_r6 = 0 - var_r6;
    }
    if (var_r6 < 0x1000) {
        if (var_r7 < 0) {
            var_r7 = 0 - var_r7;
        }
        if (var_r7 < 0x1000) {
            return 1;
        }
    }
    temp_ip   = FX_CosIdx(temp_r0);
    temp_r2_2 = FX_SinIdx(temp_r0);
    *arg2 += FX_Mul(temp_ip, FX32_ONE);
    *arg3 += FX_Mul(temp_r2_2, FX32_ONE);
    return 0;
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov020_020f21cc(s32 arg0, BtlBoss05ShotArgs* shotArgs) {
    s32 temp_r0;
    s32 var_r8;
    u16 temp_r0_2;
    u16 var_r9;

    var_r8 = 0;
    var_r9 = (s32)(arg0 - 0xAA) - 0x2A00;
    do {
        shotArgs->angle = var_r9;
        EasyTask_CreateTask((void*)&gBattle->mainPool, (void*)&data_ov020_020f7054, NULL, 0, NULL, shotArgs);
        temp_r0 = (var_r9 + 0xC30) << 0x10;
        var_r9  = (u16)(var_r9 + 0xC30);
        var_r8 += 1;
    } while (var_r8 < 8);
    return temp_r0;
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov020_020f2244(s32 arg0, BtlBoss05ShotArgs* shotArgs) {
    s32 temp_r0;
    s32 var_r8;
    u16 temp_r0_2;
    u16 var_r10;

    var_r8  = 0;
    var_r10 = (s32)(arg0 - 0xAA) - 0x2A00;
    do {
        shotArgs->unk_0C = (s16)(RNG_Next(4U) + 3);
        shotArgs->angle  = var_r10;
        EasyTask_CreateTask((void*)&gBattle->mainPool, (void*)&data_ov020_020f7054, NULL, 0, NULL, shotArgs);
        temp_r0 = (var_r10 + 0xC30) << 0x10;
        var_r10 = (u16)(var_r10 + 0xC30);
        var_r8 += 1;
    } while (var_r8 < 8);
    return temp_r0;
}

s32 func_ov020_020f22cc(BtlBoss05UG* ug) {
    s32          var_r0;
    s32          var_r2;
    s32          var_r4;
    BattleActor* mainActor;

    mainActor = gBattle->player;
    var_r4    = 2;
    var_r2    = mainActor->position.x - ug->actor.position.x;
    if (var_r2 < 0) {
        var_r2 = 0 - var_r2;
    }
    var_r0 = mainActor->position.y - ug->actor.position.y;
    if (var_r2 <= 0x2C000) {
        if (var_r0 < 0) {
            var_r0 = 0 - var_r0;
        }
        if (var_r0 <= 0x80000) {
            var_r4 = 1;
        } else if ((u32)RNG_Next(0x64U) < 0x32U) {
            var_r4 = 0;
        }
    }
    return var_r4;
}

s32 func_ov020_020f2338(BtlBoss05UG* ug) {
    s32          var_r0;
    s32          var_r4;
    BattleActor* mainActor;

    mainActor = gBattle->player;
    var_r4    = 2;
    var_r0    = (mainActor->position.x - ug->actor.position.x) - (mainActor->position.y - ug->actor.position.y);
    if (var_r0 < 0) {
        var_r0 = 0 - var_r0;
    }
    if ((var_r0 <= 0x2C000) && ((u32)RNG_Next(0x64U) < 0x32U)) {
        var_r4 = 0;
    }
    return var_r4;
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov020_020f2394(BtlBoss05UG* ug) {
    s32          temp_r1;
    s32          temp_r2;
    u32          temp_r0;
    u32          temp_r0_2;
    u32          temp_r0_3;
    u32          temp_r2_2;
    BattleStage* camera;
    BattleActor* mainActor;

    mainActor = gBattle->player;
    camera    = &gBattle->stages[0];
    if (gBoss05RGShared.unk_00 == 1) {
        if ((u32)RNG_Next(0x64U) < 0x32U) {
        loop_3:
            gBoss05UGShared.positionIndex = RNG_Next(4U);
            if (gBoss05UGShared.positionIndex == 3) {
                temp_r0 = (u32)camera->width;
                if ((s32)(mainActor->position.x) >= (s32)(((s32)(temp_r0 + (temp_r0 >> 0x1F)) >> 1) - 0x60000)) {
                    goto loop_3;
                }
            } else if (gBoss05UGShared.positionIndex == 0) {
                temp_r0_2 = (u32)camera->width;
                if ((s32)(mainActor->position.x) <= (s32)(((s32)(temp_r0_2 + (temp_r0_2 >> 0x1F)) >> 1) + 0x60000)) {
                    goto loop_3;
                }
            }
        } else {
            temp_r0_3 = (u32)camera->width;
            temp_r1   = mainActor->position.x;
            temp_r2   = (s32)(temp_r0_3 + (temp_r0_3 >> 0x1F)) >> 1;
            if (temp_r1 > (s32)(temp_r2 + 0x60000)) {
                gBoss05UGShared.positionIndex = 0U;
            } else if (temp_r1 < (s32)(temp_r2 - 0x60000)) {
                gBoss05UGShared.positionIndex = 3U;
            } else if (temp_r1 >= temp_r2) {
                gBoss05UGShared.positionIndex = 2U;
            } else {
                gBoss05UGShared.positionIndex = 1U;
            }
        }
        temp_r2_2            = (u32)camera->width;
        ug->actor.position.x = Overlay020_CoordAt(data_ov020_020f71a4, gBoss05UGShared.positionIndex) +
                               ((s32)(temp_r2_2 + (temp_r2_2 >> 0x1F)) >> 1);
        ug->actor.position.y = Overlay020_CoordAt(data_ov020_020f71a8, gBoss05UGShared.positionIndex);
        ug->actor.position.y += (s32)((mainActor->position.y - camera->top) * 0x50) / (s32)((s32)camera->height >> 0xC);
        switch (gBoss05UGShared.positionIndex) {
            default:
                break;
            case 0:
                func_ov020_020f2010((void*)ug, 4, 1);
                BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov020_020f72fc);
                BtlSprite_SetFlip((void*)&ug->sprite, 1);
                break;
            case 1:
                func_ov020_020f2010((void*)ug, 2, 1);
                BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov020_020f738c);
                BtlSprite_SetFlip((void*)&ug->sprite, 0);
                break;
            case 2:
                func_ov020_020f2010((void*)ug, 2, 1);
                BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov020_020f73d4);
                BtlSprite_SetFlip((void*)&ug->sprite, 1);
                break;
            case 3:
                func_ov020_020f2010((void*)ug, 4, 1);
                BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov020_020f72cc);
                BtlSprite_SetFlip((void*)&ug->sprite, 0);
                break;
        }
        BtlCollision_SetDisabled((void*)&ug->collider, 0);
        func_ov020_020f1fb4((void*)ug, func_ov020_020f2618);
        return;
    }
    ug->actor.position.y = -0x80000;
}

void func_ov020_020f2618(BtlBoss05UG* ug) {
    ug->unk_278++;
    if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) == 0) {
        return;
    }
    BtlEnmAnim_ShakeStop(&ug->scriptedMotion);
    func_ov020_020f1fb4((void*)ug, func_ov020_020f27b4);
    ug->unk_268 = (s32)ug->actor.position.x;
    ug->unk_26C = (s32)ug->actor.position.y;
}

void func_ov020_020f2668(BtlBoss05UG* ug) {
    if (ug->unk_278 == 0) {
        switch (gBoss05UGShared.positionIndex) {
            default:
                break;
            case 0:
                func_ov020_020f2010((void*)ug, 5, 1);
                BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov020_020f720c);
                BtlSprite_SetFlip((void*)&ug->sprite, 1);
                break;
            case 1:
                func_ov020_020f2010((void*)ug, 3, 1);
                BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov020_020f741c);
                BtlSprite_SetFlip((void*)&ug->sprite, 0);
                break;
            case 2:
                func_ov020_020f2010((void*)ug, 3, 1);
                BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov020_020f7464);
                BtlSprite_SetFlip((void*)&ug->sprite, 1);
                break;
            case 3:
                func_ov020_020f2010((void*)ug, 5, 1);
                BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov020_020f71e8);
                BtlSprite_SetFlip((void*)&ug->sprite, 0);
                break;
        }
        BtlEnmMgr_PlaySe(1, 0x313, ug->actor.position.x);
    }
    ug->unk_278++;
    if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) == 0) {
        return;
    }
    BtlEnmAnim_ShakeStop(&ug->scriptedMotion);
    func_ov020_020f1fb4((void*)ug, func_ov020_020f2394);
    gBoss05RGShared.unk_00 = 0;
    BtlCollision_SetDisabled((void*)&ug->collider, 1);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov020_020f27b4(BtlBoss05UG* ug) {
    s32          temp_r0;
    s32          temp_r0_2;
    s32          temp_r1;
    s32          temp_r1_2;
    s32          temp_r2;
    s32          temp_r2_2;
    s32          temp_r3;
    s32          var_r0;
    u32          temp_r0_3;
    BattleActor* mainActor;
    BattleStage* camera;

    mainActor = gBattle->player;
    camera    = &gBattle->stages[0];
    if (ug->unk_278 == 0) {
        switch (gBoss05UGShared.positionIndex) {
            default:
                break;
            case 0:
                func_ov020_020f2010((void*)ug, 1, 0);
                BtlSprite_SetFlip((void*)&ug->sprite, 1);
                break;
            case 1:
                func_ov020_020f2010((void*)ug, 0, 0);
                BtlSprite_SetFlip((void*)&ug->sprite, 0);
                break;
            case 2:
                func_ov020_020f2010((void*)ug, 0, 0);
                BtlSprite_SetFlip((void*)&ug->sprite, 1);
                break;
            case 3:
                func_ov020_020f2010((void*)ug, 1, 0);
                BtlSprite_SetFlip((void*)&ug->sprite, 0);
                break;
        }
        ug->unk_27C = (s32)BtlEnmAi_RollIdleTime((void*)ug);
    }
    temp_r3 = ug->actor.position.y;
    temp_r2 = ((BattleActor*)gBattle->player)->position.y;
    if (temp_r2 < (s32)(temp_r3 + 0x20000)) {
        temp_r0 = ug->unk_26C;
        if (temp_r0 > 0x40000) {
            ug->unk_26C = (s32)(temp_r0 - 0x1000);
        }
    } else if (temp_r2 > (s32)(temp_r3 + 0x60000)) {
        temp_r0_2 = ug->unk_26C;
        if (temp_r0_2 < 0xA4000) {
            ug->unk_26C = (s32)(temp_r0_2 + 0x1000);
        }
    }
    func_ov020_020f20f8((void*)&ug->unk_268, &ug->unk_26C, (void*)&ug->actor.position.x, (void*)&ug->actor.position.y);
    temp_r1     = ug->unk_278 + 1;
    ug->unk_278 = temp_r1;
    if (temp_r1 > (s32)(ug->unk_27C)) {
        if (BtlEnmAi_RollAttack((void*)ug) != 0) {
            if ((u32)(u16)(gBoss05UGShared.positionIndex + 0xFFFF) <= 1U) {
                var_r0 = func_ov020_020f22cc((void*)ug);
            } else {
                var_r0 = func_ov020_020f2338((void*)ug);
            }
            func_ov020_020f1fd8((void*)ug, var_r0);
        } else if (((u32)RNG_Next(0x64U) < 0x32U) && (gBoss05BindMode != 0)) {
            func_ov020_020f1fb4((void*)ug, func_ov020_020f2668);
        } else {
            ug->unk_278 = 1;
            ug->unk_27C = (s32)BtlEnmAi_RollIdleTime((void*)ug);
        }
    }
    temp_r0_3 = (u32)camera->width;
    temp_r2_2 = (s32)(temp_r0_3 + (temp_r0_3 >> 0x1F)) >> 1;
    temp_r1_2 = mainActor->position.x;
    if (temp_r1_2 > (s32)(temp_r2_2 + 0x20000)) {
        if (gBoss05UGShared.positionIndex != 3) {
            return;
        }
        func_ov020_020f1fb4((void*)ug, func_ov020_020f2668);
        return;
    }
    if (temp_r1_2 >= (s32)(temp_r2_2 - 0x20000)) {
        return;
    }
    if (gBoss05UGShared.positionIndex != 0) {
        return;
    }
    func_ov020_020f1fb4((void*)ug, func_ov020_020f2668);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov020_020f2a08(BtlBoss05UG* ug) {
    BtlBoss05ShotArgs shotArgs;

    BattleSprite* temp_r0_2;
    BattleSprite* temp_r0_3;
    s32           temp_r0;

    switch (ug->unk_280) {
        case 0:
            func_ov020_020f2010((void*)ug, 6, 1);
            ug->actor.position.y -= 0xF000;
            if (gBoss05UGShared.positionIndex == 1) {
                ug->actor.position.x -= 0xB000;
                BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov020_020f732c);
                BtlSprite_SetFlip((void*)&ug->sprite, 0);
            } else {
                ug->actor.position.x += 0xB000;
                BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov020_020f735c);
                BtlSprite_SetFlip((void*)&ug->sprite, 1);
            }
            ug->unk_280++;
            return;
        case 1:
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) == 0) {
                return;
            }
            ug->unk_294 = 1;
            ug->unk_264 = 0;
            ug->unk_266 = 0x28;
            BtlEnmMgr_LoadSprite(0, (void*)&ug->sprite_204, &data_ov020_020f6dec, (const u8*)data_ov020_020f6e4c, 0x11U, 4U,
                                 0x1CU, 1, 2U, ((const volatile s16*)data_ov020_020f6f2c)[0x11]);
            ug->sprite_204.sprite.animationMode = 1;
            temp_r0_2                           = (void*)&ug->sprite_204;
            if (gBoss05UGShared.positionIndex == 1) {
                BtlSprite_SetFlip((void*)temp_r0_2, 0);
            } else {
                BtlSprite_SetFlip((void*)temp_r0_2, 1);
            }
            BtlEnmMgr_PlaySe(0, 0x317, ug->actor.position.x);
            ug->unk_280++;
            gBoss05UGShared.sfxTimers[1] = 0U;
            return;
        case 2:
            gBoss05UGShared.sfxTimers[1] = (u16)(gBoss05UGShared.sfxTimers[1] + 1);
            if ((u32)gBoss05UGShared.sfxTimers[1] >= 6U) {
                BtlEnmMgr_PlaySe(0, 0x317, ug->actor.position.x);
                gBoss05UGShared.sfxTimers[1] = 0U;
            }
            if (ug->unk_278 > 0x1E) {
                BtlSprite_Release((void*)&ug->sprite_204);
                ug->unk_264 = 0;
                ug->unk_266 = 0;
                BtlEnmMgr_LoadSprite(0, (void*)&ug->sprite_204, &data_ov020_020f6dec, (const u8*)data_ov020_020f6e4c, 0x12U,
                                     4U, 0x1CU, 1, 2U, ((const volatile s16*)data_ov020_020f6f2c)[0x12]);
                ug->sprite_204.sprite.animationMode = 1;
                temp_r0_3                           = (void*)&ug->sprite_204;
                if (gBoss05UGShared.positionIndex == 1) {
                    BtlSprite_SetFlip((void*)temp_r0_3, 0);
                } else {
                    BtlSprite_SetFlip((void*)temp_r0_3, 1);
                }
                ug->unk_280++;
                BtlEnmMgr_PlaySe(0, 0x318, ug->actor.position.x);
                gBoss05UGShared.sfxTimers[1] = 0U;
            }
            ug->unk_278++;
            return;
        case 3:
            gBoss05UGShared.sfxTimers[1] = (u16)(gBoss05UGShared.sfxTimers[1] + 1);
            if ((u32)gBoss05UGShared.sfxTimers[1] >= 0xCU) {
                BtlEnmMgr_PlaySe(0, 0x318, ug->actor.position.x);
                gBoss05UGShared.sfxTimers[1] = 0U;
            }
            if (ug->unk_278 > 0x3C) {
                BtlEnmAi_PlaySe((void*)ug, 0x4D7);
                BtlSprite_Release((void*)&ug->sprite_204);
                ug->unk_294 = 0;
                func_ov020_020f2010((void*)ug, 7, 1);
                if (gBoss05UGShared.positionIndex == 1) {
                    BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov020_020f7230);
                } else {
                    BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov020_020f71c4);
                }
                shotArgs.position.x = ug->actor.position.x;
                shotArgs.position.y = ug->actor.position.y + 0x28000;
                shotArgs.position.z = ug->actor.position.z;
                shotArgs.unk_0C     = 1;
                EasyTask_CreateTask((void*)&gBattle->mainPool, (void*)&data_ov020_020f7054, NULL, 0, NULL, &shotArgs);
                BtlEnmMgr_PlaySe(0, 0x319, ug->actor.position.x);
                shotArgs.position.x = ug->actor.position.x;
                shotArgs.position.y = ug->actor.position.y + 0x48000;
                shotArgs.position.z = ug->actor.position.z - 0x20000;
                shotArgs.unk_0C     = 3;
                func_ov020_020f21cc(0xC000, &shotArgs);
                ug->unk_280++;
            }
            ug->unk_278++;
            return;
        case 4:
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) == 0) {
                return;
            }
            BtlEnmAnim_ShakeStop(&ug->scriptedMotion);
            func_ov020_020f1fb4((void*)ug, func_ov020_020f27b4);
            return;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov020_020f2e58(BtlBoss05UG* ug) {
    BtlBoss05ShotArgs shotArgs;

    switch (ug->unk_280) {
        case 0:
            func_ov020_020f2010((void*)ug, 8, 1);
            BtlSprite_SetFlip((void*)&ug->sprite, 1);
            ug->unk_280++;
            return;
        case 1:
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) == 0) {
                return;
            }
            ug->unk_294 = 1;
            ug->unk_264 = 0x12;
            ug->unk_266 = 0x18;
            BtlEnmMgr_LoadSprite(0, (void*)&ug->sprite_204, &data_ov020_020f6dec, (const u8*)data_ov020_020f6e4c, 0x11U, 4U,
                                 0x1CU, 1, 2U, ((const volatile s16*)data_ov020_020f6f2c)[0x11]);
            ug->sprite_204.sprite.animationMode = 1;
            BtlEnmMgr_PlaySe(0, 0x317, ug->actor.position.x);
            ug->unk_280++;
            gBoss05UGShared.sfxTimers[0] = 0;
            return;
        case 2:
            gBoss05UGShared.sfxTimers[0] += 1;
            if ((u32)(gBoss05UGShared.sfxTimers[0]) >= 6U) {
                BtlEnmMgr_PlaySe(0, 0x317, ug->actor.position.x);
                gBoss05UGShared.sfxTimers[0] = 0;
            }
            if (ug->unk_278 > 0x1E) {
                BtlSprite_Release((void*)&ug->sprite_204);
                ug->unk_264 = 0;
                ug->unk_266 = 0;
                BtlEnmMgr_LoadSprite(0, (void*)&ug->sprite_204, &data_ov020_020f6dec, (const u8*)data_ov020_020f6e4c, 0x13U,
                                     4U, 0x1CU, 1, 2U, ((const volatile s16*)data_ov020_020f6f2c)[0x13]);
                ug->sprite_204.sprite.animationMode = 1;
                BtlSprite_SetFlip((void*)&ug->sprite_204, 1);
                BtlEnmMgr_PlaySe(0, 0x318, ug->actor.position.x);
                ug->unk_280++;
                gBoss05UGShared.sfxTimers[0] = 0;
            }
            ug->unk_278++;
            return;
        case 3:
            gBoss05UGShared.sfxTimers[0] += 1;
            if ((u32)(gBoss05UGShared.sfxTimers[0]) >= 0xCU) {
                BtlEnmMgr_PlaySe(0, 0x318, ug->actor.position.x);
                gBoss05UGShared.sfxTimers[0] = 0;
            }
            if (ug->unk_278 > 0x3C) {
                BtlEnmAi_PlaySe((void*)ug, 0x4D7);
                BtlSprite_Release((void*)&ug->sprite_204);
                ug->unk_294 = 0;
                func_ov020_020f2010((void*)ug, 9, 1);
                BtlSprite_SetFlip((void*)&ug->sprite, 1);
                shotArgs.position.x = ug->actor.position.x + 0x24000;
                shotArgs.position.y = ug->actor.position.y + 0x44000;
                shotArgs.position.z = ug->actor.position.z - 0x20000;
                shotArgs.unk_0C     = 0;
                EasyTask_CreateTask((void*)&gBattle->mainPool, (void*)&data_ov020_020f7054, NULL, 0, NULL, &shotArgs);
                BtlEnmMgr_PlaySe(0, 0x319, ug->actor.position.x);
                BtlEnmMgr_PlaySe(0, 0x315, ug->actor.position.x);
                shotArgs.position.x = ug->actor.position.x + 0x24000;
                shotArgs.position.y = ug->actor.position.y + 0x44000;
                shotArgs.unk_0C     = 3;
                shotArgs.position.z = ug->actor.position.z - 0x20000;
                func_ov020_020f21cc(0xE000, &shotArgs);
                ug->unk_280++;
            }
            ug->unk_278++;
            return;
        case 4:
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) == 0) {
                return;
            }
            func_ov020_020f1fb4((void*)ug, func_ov020_020f27b4);
            return;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov020_020f31f4(BtlBoss05UG* ug) {
    BtlBoss05ShotArgs shotArgs;

    switch (ug->unk_280) {
        case 0:
            func_ov020_020f2010((void*)ug, 8, 1);
            BtlSprite_SetFlip((void*)&ug->sprite, 0);
            ug->unk_280++;
            return;
        case 1:
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) == 0) {
                return;
            }
            ug->unk_294 = 1;
            ug->unk_264 = -0x12;
            ug->unk_266 = 0x18;
            BtlEnmMgr_LoadSprite(0, (void*)&ug->sprite_204, &data_ov020_020f6dec, (const u8*)data_ov020_020f6e4c, 0x11U, 4U,
                                 0x1CU, 1, 2U, ((const volatile s16*)data_ov020_020f6f2c)[0x11]);
            ug->sprite_204.sprite.animationMode = 2;
            BtlEnmMgr_PlaySe(0, 0x317, ug->actor.position.x);
            ug->unk_280++;
            gBoss05UGShared.sfxTimers[2] = 0U;
            return;
        case 2:
            gBoss05UGShared.sfxTimers[2] = (u16)(gBoss05UGShared.sfxTimers[2] + 1);
            if ((u32)gBoss05UGShared.sfxTimers[2] >= 6U) {
                BtlEnmMgr_PlaySe(0, 0x317, ug->actor.position.x);
                gBoss05UGShared.sfxTimers[2] = 0U;
            }
            if (ug->unk_278 > 0x1E) {
                ug->unk_264 = 0;
                ug->unk_266 = 0;
                BtlSprite_Release((void*)&ug->sprite_204);
                BtlEnmMgr_LoadSprite(0, (void*)&ug->sprite_204, &data_ov020_020f6dec, (const u8*)data_ov020_020f6e4c, 0x13U,
                                     4U, 0x1CU, 1, 2U, ((const volatile s16*)data_ov020_020f6f2c)[0x13]);
                ug->sprite_204.sprite.animationMode = 1;
                BtlSprite_SetFlip((void*)&ug->sprite_204, 0);
                BtlEnmMgr_PlaySe(0, 0x318, ug->actor.position.x);
                ug->unk_280++;
                gBoss05UGShared.sfxTimers[2] = 0U;
            }
            ug->unk_278++;
            return;
        case 3:
            gBoss05UGShared.sfxTimers[2] = (u16)(gBoss05UGShared.sfxTimers[2] + 1);
            if ((u32)gBoss05UGShared.sfxTimers[2] >= 0xCU) {
                BtlEnmMgr_PlaySe(0, 0x318, ug->actor.position.x);
                gBoss05UGShared.sfxTimers[2] = 0U;
            }
            if (ug->unk_278 > 0x3C) {
                BtlEnmAi_PlaySe((void*)ug, 0x4D7);
                BtlSprite_Release((void*)&ug->sprite_204);
                ug->unk_294 = 0;
                func_ov020_020f2010((void*)ug, 9, 1);
                BtlSprite_SetFlip((void*)&ug->sprite, 0);
                shotArgs.position.x = ug->actor.position.x - 0x24000;
                shotArgs.position.y = ug->actor.position.y + 0x44000;
                shotArgs.unk_0C     = 2;
                shotArgs.position.z = ug->actor.position.z - 0x20000;
                EasyTask_CreateTask((void*)&gBattle->mainPool, (void*)&data_ov020_020f7054, NULL, 0, NULL, &shotArgs);
                BtlEnmMgr_PlaySe(0, 0x319, ug->actor.position.x);
                shotArgs.position.x = ug->actor.position.x - 0x24000;
                shotArgs.position.y = ug->actor.position.y + 0x44000;
                shotArgs.unk_0C     = 3;
                shotArgs.position.z = ug->actor.position.z - 0x20000;
                func_ov020_020f21cc(0xA000, &shotArgs);
                ug->unk_280++;
            }
            ug->unk_278++;
            return;
        case 4:
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) == 0) {
                return;
            }
            func_ov020_020f1fb4((void*)ug, func_ov020_020f27b4);
            return;
    }
}

void func_ov020_020f3584(BtlBoss05UG* ug) {
    if (ug->unk_280 == 0) {
        ug->unk_270 = 0;
    }
    switch (gBoss05UGShared.positionIndex) {
        default:
            break;
        case 0:
            func_ov020_020f2e58((void*)ug);
            break;
        case 1:
        case 2:
            func_ov020_020f2a08((void*)ug);
            break;
        case 3:
            func_ov020_020f31f4((void*)ug);
            break;
    }
    if ((s32)(ug->unk_280) > 3) {
        return;
    }
    if ((s32)(ug->unk_270) < 0x1F4) {
        return;
    }
    if (ug->unk_294 != 0) {
        ug->unk_294 = 0;
        BtlSprite_Release((void*)&ug->sprite_204);
    }
    BtlEnmAnim_ShakeStop(&ug->scriptedMotion);
    func_ov020_020f1fb4((void*)ug, func_ov020_020f27b4);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov020_020f3634(BtlBoss05UG* ug) {
    s32 value;

    BattleSprite* temp_r0;
    s32           temp_r0_2;
    s32           temp_r0_3;

    switch (ug->unk_280) {
        case 0:
            value = 0x60000;
            if (func_ov020_020f20f8((void*)&ug->unk_268, (void*)&value, (void*)&ug->actor.position.x,
                                    (void*)&ug->actor.position.y) != 0)
            {
                ug->unk_280 = (s32)(ug->unk_280 + 1);
            }
            break;
        case 1:
            if (ug->unk_278 == 0) {
                func_ov020_020f2010((void*)ug, 0xA, 1);
                if (gBoss05UGShared.positionIndex == 1) {
                    BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov020_020f74ac);
                    BtlSprite_SetFlip((void*)&ug->sprite, 0);
                } else {
                    BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov020_020f7530);
                    BtlSprite_SetFlip((void*)&ug->sprite, 1);
                }
                BtlEnmAi_PlaySe((void*)ug, 0x4D8);
            }
            ug->unk_278++;
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) != 0) {
                BtlEnmAnim_ShakeStop(&ug->scriptedMotion);
                func_ov020_020f1fb4((void*)ug, func_ov020_020f27b4);
            }
            break;
    }
    if (ug->unk_278 == 0x18) {
        ug->unk_294 = 1;
        ug->unk_264 = 0;
        ug->unk_266 = 0;
        BtlEnmMgr_LoadSprite(0, (void*)&ug->sprite_204, &data_ov020_020f6dec, (const u8*)data_ov020_020f6e4c, 0xBU, 0U, 0xC8U,
                             0, 2U, ((const s16*)(const u32*)data_ov020_020f6f2c)[0xB]);
        ug->sprite_204.sprite.animationMode = 0;
        Sprite_ChangePalette((void*)&ug->sprite_204, 0, (void*)ug->unk_290, 5U, 1U);
        temp_r0 = (void*)&ug->sprite_204;
        if (gBoss05UGShared.positionIndex == 1) {
            BtlSprite_SetFlip((void*)temp_r0, 0);
        } else {
            BtlSprite_SetFlip((void*)temp_r0, 1);
        }
    }
    if (ug->unk_278 == 0x18) {
        BtlEnmMgr_PlaySe(0, 0x316, ug->actor.position.x);
    }
    temp_r0_2 = ug->unk_278;
    if ((temp_r0_2 > 0x18) && (temp_r0_2 <= 0x23)) {
        temp_r0_3 = BtlHit_AttackAt(BtlHit_GetAttackInfo(0x13AU), (void*)&ug->actor.baseArgs.power, ug->actor.position.x,
                                    ug->actor.position.y + 0x20000, ug->actor.position.z);
        if (((u32)(u16)(gBoss05BindMode + 0xFFFE) <= 1U) && (temp_r0_3 != 0)) {
            gBoss05BindMode = 4;
        }
    }
    if (ug->unk_278 != 0x24) {
        return;
    }
    if (ug->unk_294 == 0) {
        return;
    }
    BtlSprite_Release((void*)&ug->sprite_204);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov020_020f38b0(BtlBoss05UG* ug) {
    BtlBoss05ShotArgs shotArgs;
    BattleEnemySpawn  spawn;

    switch (ug->unk_280) {
        case 0:
            BtlEnmAi_PlaySe((void*)ug, 0x4D7);
            func_ov020_020f2010((void*)ug, 6, 1);
            if (gBoss05UGShared.positionIndex == 1) {
                ug->actor.position.x = (s32)(ug->actor.position.x - 0xB000);
                BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov020_020f732c);
                BtlSprite_SetFlip((void*)&ug->sprite, 0);
            } else {
                ug->actor.position.x = (s32)(ug->actor.position.x + 0xB000);
                BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov020_020f735c);
                BtlSprite_SetFlip((void*)&ug->sprite, 1);
            }
            ug->actor.position.y -= 0xF000;
            ug->unk_280 = (s32)(ug->unk_280 + 1);
            return;
        case 1:
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) == 0) {
                return;
            }
            if (gBoss05UGShared.positionIndex == 1) {
                func_ov020_020f2010((void*)ug, 7, 1);
                BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov020_020f7230);
                BtlSprite_SetFlip((void*)&ug->sprite, 0);
            } else {
                func_ov020_020f2010((void*)ug, 7, 1);
                BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov020_020f71c4);
                BtlSprite_SetFlip((void*)&ug->sprite, 1);
            }
            if ((gBoss05BindMode == 0) && ((u32)RNG_Next(0x64U) < 0x19U)) {
                spawn.group  = 0x32;
                spawn.sprite = 0;
                spawn.x      = ug->actor.position.x;
                spawn.y      = ug->actor.position.y + 0x48000;
                spawn.z      = ug->actor.position.z - 0x20000;
                EasyTask_CreateTask((void*)&gBattle->mainPool, (void*)&data_ov020_020f7070, NULL, 0, NULL, &spawn);
                BtlEnmMgr_PlaySe(0, 0x322, ug->actor.position.x);
                gBoss05BindMode = (u16)(gBoss05BindMode + 1);
            } else {
                shotArgs.position.x = ug->actor.position.x;
                shotArgs.position.y = ug->actor.position.y + 0x48000;
                shotArgs.position.z = ug->actor.position.z - 0x20000;
                func_ov020_020f2244(0xC000, &shotArgs);
                BtlEnmMgr_PlaySe(0, 0x315, ug->actor.position.x);
            }
            ug->unk_280 = (s32)(ug->unk_280 + 1);
            return;
        case 2:
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) == 0) {
                return;
            }
            BtlEnmAnim_ShakeStop(&ug->scriptedMotion);
            func_ov020_020f1fb4((void*)ug, func_ov020_020f27b4);
            return;
    }
}

void func_ov020_020f3b1c(BtlBoss05UG* ug) {
    BtlBoss05ShotArgs shotArgs;

    switch (ug->unk_280) {
        case 0:
            BtlEnmAi_PlaySe((void*)ug, 0x4D7);
            func_ov020_020f2010((void*)ug, 8, 1);
            BtlSprite_SetFlip((void*)&ug->sprite, 1);
            ug->unk_280 = (s32)(ug->unk_280 + 1);
            return;
        case 1:
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) == 0) {
                return;
            }
            func_ov020_020f2010((void*)ug, 9, 1);
            BtlSprite_SetFlip((void*)&ug->sprite, 1);
            BtlEnmMgr_PlaySe(0, 0x315, ug->actor.position.x);
            shotArgs.position.x = ug->actor.position.x + 0x24000;
            shotArgs.position.y = ug->actor.position.y + 0x44000;
            shotArgs.position.z = ug->actor.position.z - 0x20000;
            func_ov020_020f2244(0xE000, &shotArgs);
            ug->unk_280 = (s32)(ug->unk_280 + 1);
            return;
        case 2:
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) == 0) {
                return;
            }
            func_ov020_020f1fb4((void*)ug, func_ov020_020f27b4);
            return;
    }
}

void func_ov020_020f3c3c(BtlBoss05UG* ug) {
    BtlBoss05ShotArgs shotArgs;

    switch (ug->unk_280) {
        case 0:
            BtlEnmAi_PlaySe((void*)ug, 0x4D7);
            func_ov020_020f2010((void*)ug, 8, 1);
            BtlSprite_SetFlip((void*)&ug->sprite, 0);
            ug->unk_280 = (s32)(ug->unk_280 + 1);
            return;
        case 1:
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) == 0) {
                return;
            }
            func_ov020_020f2010((void*)ug, 9, 1);
            BtlSprite_SetFlip((void*)&ug->sprite, 0);
            BtlEnmMgr_PlaySe(0, 0x315, ug->actor.position.x);
            shotArgs.position.x = ug->actor.position.x - 0x24000;
            shotArgs.position.y = ug->actor.position.y + 0x44000;
            shotArgs.position.z = ug->actor.position.z - 0x20000;
            func_ov020_020f2244(0xA000, &shotArgs);
            ug->unk_280 = (s32)(ug->unk_280 + 1);
            return;
        case 2:
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) == 0) {
                return;
            }
            func_ov020_020f1fb4((void*)ug, func_ov020_020f27b4);
            return;
    }
}

void func_ov020_020f3d5c(BtlBoss05UG* ug) {
    switch (gBoss05UGShared.positionIndex) {
        case 0:
            func_ov020_020f3b1c((void*)ug);
            return;
        case 1:
        case 2:
            func_ov020_020f38b0((void*)ug);
            return;
        case 3:
            func_ov020_020f3c3c((void*)ug);
            return;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov020_020f3da0(BtlBoss05UG* ug) {
    if (ug->unk_278 == 0) {
        // Retail reaches the pending-screen flag at the end of the adjacent UG shared block.
        if ((*(s32*)(data_ov020_020f7650 + 12) != 0) && (gBattle->encounterId != 0x14) && (ug->actor.flags & 0x2000)) {
            BtlEnmAi_GrantRewards((void*)ug);
            *(s32*)(data_ov020_020f7650 + 12) = 0;
        }
        if ((u32)(u16)(gBoss05BindMode + 0xFFFE) <= 1U) {
            gBoss05BindMode = 4;
        }
    }
    ug->unk_278++;
}

void func_ov020_020f3e38(BtlBoss05UG* ug) {
    s32 temp_r1;

    if (ug->unk_278 == 0) {
        ug->unk_27C = (s32)BtlEnmAi_RollIdleTime((void*)ug);
        ug->actor.flags &= ~0x10;
    }
    temp_r1     = ug->unk_278 + 1;
    ug->unk_278 = temp_r1;
    if (temp_r1 <= (s32)(ug->unk_27C)) {
        return;
    }
    func_ov020_020f1fb4((void*)ug, func_ov020_020f3ea0);
    gBoss05UGShared.unk_08 = (u16)(gBoss05UGShared.unk_08 - 1);
}

void func_ov020_020f3ea0(BtlBoss05UG* ug) {
    s32 temp_ip;
    s32 temp_r2;

    temp_ip = Overlay020_CoordAt(data_ov020_020f727c, ug->spriteIndex) - ug->actor.position.x;
    temp_r2 = Overlay020_CoordAt(data_ov020_020f7280, ug->spriteIndex) - ug->actor.position.y;
    if (temp_ip != 0) {
        if (temp_ip < 0) {
            ug->actor.position.x -= 0x1000;
        } else {
            ug->actor.position.x += 0x1000;
        }
    }
    if (temp_r2 != 0) {
        if (temp_r2 < 0) {
            ug->actor.position.y -= 0x1000;
        } else {
            ug->actor.position.y += 0x1000;
        }
    }
    if ((temp_ip == 0) && (temp_r2 == 0)) {
        func_ov020_020f1fb4((void*)ug, func_ov020_020f3f24);
    }
}

void func_ov020_020f3f24(BtlBoss05UG* ug) {
    s32 temp_r1;

    if (ug->unk_278 == 0) {
        ug->unk_27C = (s32)BtlEnmAi_RollIdleTime((void*)ug);
        ug->actor.flags |= 0x10;
    }
    temp_r1     = ug->unk_278 + 1;
    ug->unk_278 = temp_r1;
    if (temp_r1 <= (s32)(ug->unk_27C)) {
        return;
    }
    if ((u32)gBoss05UGShared.unk_08 < 2U) {
        func_ov020_020f1fb4((void*)ug, func_ov020_020f3fb4);
        gBoss05UGShared.unk_08 = (u16)(gBoss05UGShared.unk_08 + 1);
        return;
    }
    ug->unk_27C = (s32)BtlEnmAi_RollIdleTime((void*)ug);
    ug->unk_278 = 1;
}

void func_ov020_020f3fb4(BtlBoss05UG* ug) {
    s32 temp_r3;
    s32 temp_r1;

    if (ug->unk_278 == 0) {
        BtlEnmMgr_PlaySe(0, 0x31A, ug->actor.position.x);
        ug->unk_278++;
    }
    temp_r3 = Overlay020_CoordAt(data_ov020_020f7254, ug->spriteIndex) - ug->actor.position.x;
    temp_r1 = Overlay020_CoordAt(data_ov020_020f7258, ug->spriteIndex) - ug->actor.position.y;
    if (temp_r3 != 0) {
        if (temp_r3 < 0) {
            ug->actor.position.x -= 0x1000;
        } else {
            ug->actor.position.x += 0x1000;
        }
    }
    if (temp_r1 != 0) {
        if (temp_r1 < 0) {
            ug->actor.position.y -= 0x1000;
        } else {
            ug->actor.position.y += 0x1000;
        }
    }
    if ((temp_r3 == 0) && (temp_r1 == 0)) {
        func_ov020_020f1fb4((void*)ug, func_ov020_020f3e38);
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov020_020f406c(BtlBoss05UG* ug) {
    u16 anims[5] = {0, 12, 13, 14, 15};

    if (ug->unk_278 == 0) {
        func_ov020_020f2010((void*)ug, anims[ug->spriteIndex], 0);
        ug->unk_278++;
    }
    if (gBattle->flags & 2) {
        return;
    }
    if (ug->spriteIndex == 0) {
        func_ov020_020f1fb4((void*)ug, func_ov020_020f2394);
        return;
    }
    func_ov020_020f1fb4((void*)ug, ug->unk_288);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov020_020f4130(TaskPool* pool, Task* task, void* args) {
    BattleEnemySpawn spawn;

    Data*              var_r0;
    Data*              var_r0_3;
    s16                var_r5;
    s32                temp_r0_2;
    s32                temp_r0_3;
    s32                temp_r1_2;
    s32                temp_r1_3;
    u16                temp_r2;
    u16                temp_r6;
    BattleEnemyParams* temp_r0;
    BattleEnemyParams* temp_r0_4;
    void*              temp_r1;
    void*              temp_r1_4;
    BtlBoss05UG*       ug;
    BattleSpriteDesc*  temp_r5;

    ug = task->data;
    MI_CpuSet((void*)ug, 0U, 0x2A0U);
    BtlEnmMgr_InitActor((void*)ug, (void*)args);
    temp_r5     = BtlEnmMgr_GetSpriteDesc((void*)ug);
    ug->unk_294 = 0;
    ug->unk_298 = 1;
    ug->unk_29C = 1;
    BtlEnmAnim_ShakeStop(&ug->scriptedMotion);
    ug->unk_270          = 0;
    ug->unk_274          = (s32)(ug->actor.currentHp);
    gBoss05PendingScreen = 1;
    if (ug->spriteIndex == 0) {
        gBoss05RGShared.unk_00 = 0;
        gBoss05UGShared.unk_08 = 0U;
        gBoss05BindMode        = 0;
        if (BinMgr_FindById((s32)((u8*)((const u8*)(&data_ov020_020f6dec)))) == NULL) {
            var_r0 = DatMgr_LoadPackEntry(2, NULL, 0, (void*)&data_ov020_020f6dec, 0xA, 0);
        } else {
            var_r0 = DatMgr_LoadPackEntryDirect(2, (void*)&data_ov020_020f6dec, 0xA, 0);
        }
        ug->unk_28C = var_r0;
        ug->unk_290 = Data_GetPackEntryData(var_r0, 1);
        temp_r2     = temp_r5->entry;
        BtlEnmMgr_LoadSprite(0, &ug->sprite, temp_r5->iden, (const u8*)temp_r5->table, temp_r2, 0U,
                             (u16)(s32)(temp_r5->charTiles), 0, 2U, data_ov020_020f6f2c[temp_r2]);
        ug->sprite.sprite.animationMode = 1;
        Sprite_ChangePalette((void*)&ug->sprite, 0, (void*)ug->unk_290, 5U, 1U);
        ug->sprite.basePaletteSource = ug->sprite.sprite.unk3C;
        ug->sprite.basePalette       = ug->sprite.sprite.paletteData;
        BtlEnmAi_AddToMainList((void*)ug);
        temp_r0 = BtlEnmMgr_GetParams((void*)ug);
        BtlCollision_Add((void*)&ug->collider, 1, (s32)(temp_r0->collisionRadius), (s32)(temp_r0->collisionHeight));
        BtlCollision_SetDisabled((void*)&ug->collider, 1);
        BtlEnmMgr_SpawnBossBar((void*)ug);
        ug->actor.flags      = (s32)(ug->actor.flags | 0x08000000);
        temp_r0_2            = gBattle->stages[0].width;
        temp_r0_3            = (s32)(temp_r0_2 + ((u32)temp_r0_2 >> 0x1F)) >> 1;
        ug->actor.position.x = temp_r0_3;
        ug->homeX            = temp_r0_3;
        temp_r1_2            = gBattle->stages[0].height;
        temp_r1_3            = ((s32)(temp_r1_2 + ((u32)temp_r1_2 >> 0x1F)) >> 1) + 0x58000;
        ug->actor.position.y = temp_r1_3;
        ug->homeY            = temp_r1_3;
        ug->actor.position.z = 0;
        ug->homeZ            = 0;
        func_ov020_020f20c4((void*)((BattleActor*)ug));
        var_r5 = 1;
        do {
            spawn.group  = ug->group;
            spawn.sprite = var_r5;
            spawn.flags  = (spawn.flags & ~1) | 1;
            spawn.x      = Overlay020_CoordAt(data_ov020_020f7254, var_r5);
            spawn.y      = Overlay020_CoordAt(data_ov020_020f7258, var_r5);
            spawn.z      = 0;
            BtlEnmMgr_SpawnPair((void*)&data_ov020_020f6f90, NULL, &spawn, NULL);
            var_r5 += 1;
        } while ((s32)var_r5 <= 4);
        func_ov020_020f1fb4((void*)((BattleActor*)ug), func_ov020_020f2394);
    } else {
        if (BinMgr_FindById((s32)((u8*)((const u8*)(&data_ov020_020f6dec)))) == NULL) {
            var_r0_3 = DatMgr_LoadPackEntry(2, NULL, 0, (void*)&data_ov020_020f6dec, 0xA, 0);
        } else {
            var_r0_3 = DatMgr_LoadPackEntryDirect(2, (void*)&data_ov020_020f6dec, 0xA, 0);
        }
        ug->unk_28C = var_r0_3;
        ug->unk_290 = Data_GetPackEntryData(var_r0_3, 2);
        temp_r6     = (temp_r5->entry + ug->spriteIndex) - 1;
        BtlEnmMgr_LoadSprite(0, &ug->sprite, temp_r5->iden, (const u8*)temp_r5->table, temp_r6, 0U,
                             (u16)(s32)(temp_r5->charTiles), 0, 2U, data_ov020_020f6f2c[temp_r6]);
        ug->sprite.sprite.animationMode = 1;
        Sprite_ChangePalette((void*)&ug->sprite, 0, (void*)ug->unk_290, 5U, 1U);
        ug->sprite.basePaletteSource = ug->sprite.sprite.unk3C;
        ug->sprite.basePalette       = ug->sprite.sprite.paletteData;
        BtlEnmAi_AddToMainList((void*)ug);
        temp_r0_4 = BtlEnmMgr_GetParams((void*)ug);
        BtlCollision_Add((void*)&ug->collider, 1, (s32)(temp_r0_4->collisionRadius), (s32)(temp_r0_4->collisionHeight));
        BtlCollision_Add((BattleCollider*)&ug->subMotion, 4, (s32)(temp_r0_4->collisionRadius),
                         (s32)(temp_r0_4->collisionHeight));
        BtlEnmMgr_SpawnBossBar((void*)ug);
        ug->actor.flags = (s32)(ug->actor.flags | 0x08000000);
        if ((u32)gBoss05UGShared.unk_08 < 2U) {
            if ((u32)RNG_Next(0x64U) < 0x3CU) {
                func_ov020_020f1fb4((void*)((BattleActor*)ug), func_ov020_020f3e38);
                gBoss05UGShared.unk_08 = (u16)(gBoss05UGShared.unk_08 + 1);
            } else {
                ug->actor.position.x = Overlay020_CoordAt(data_ov020_020f727c, ug->spriteIndex);
                ug->actor.position.y = Overlay020_CoordAt(data_ov020_020f7280, ug->spriteIndex);
                func_ov020_020f1fb4((void*)((BattleActor*)ug), func_ov020_020f3f24);
            }
        } else {
            ug->actor.position.x = Overlay020_CoordAt(data_ov020_020f727c, ug->spriteIndex);
            ug->actor.position.y = Overlay020_CoordAt(data_ov020_020f7280, ug->spriteIndex);
            func_ov020_020f1fb4((void*)((BattleActor*)ug), func_ov020_020f3f24);
        }
    }
    return 1;
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov020_020f45e4(TaskPool* pool, Task* task, void* args) {
    BtlBoss05UGCallback temp_r1;
    BtlBoss05UGCallback temp_r1_2;
    u16                 temp_r2;
    u16                 temp_r3_3;
    void*               temp_r0_2;
    BattleActor*        mainActor;
    BattleActor*        actor;
    BtlBoss05UG*        ug;
    void*               temp_r6;
    BattleCollider*     motion;

    ug = task->data;
    func_ov020_020f20c4((void*)&ug->actor);
    switch ((u32)BtlActor_PopPendingCommand((void*)&ug->actor)) {
        case 0:
        case 4:
        case 5:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        default:
            break;
        case 1:
        case 2:
            ug->unk_270 = (s32)(ug->unk_270 + (ug->unk_274 - ug->actor.currentHp));
            break;
        case 3:
            BtlCollision_SetDisabled((void*)&ug->collider, 1);
            func_ov020_020f1fb4((void*)&ug->actor, func_ov020_020f3da0);
            break;
        case 6:
            gBoss05RGShared.unk_00 = 0;
            temp_r1                = ug->unk_284;
            if (temp_r1 != func_ov020_020f406c) {
                ug->unk_288 = temp_r1;
            }
            func_ov020_020f1fb4((void*)&ug->actor, func_ov020_020f406c);
            break;
    }
    ug->unk_274 = (s32)gBattle->bossHp;
    temp_r1_2   = ug->unk_284;
    if (temp_r1_2 != NULL) {
        temp_r1_2(ug);
    }
    if (ug->spriteIndex == 0) {
        temp_r6   = BtlCollision_GetLayerList(4);
        temp_r0_2 = BtlCollision_GetLayerList(0);
        BtlCollision_CollideAll((void*)temp_r6, (void*)temp_r0_2);
        motion = BtlList_GetHead((void*)temp_r0_2);
        if (motion != NULL) {
            do {
                if (motion->hitLayers & 0x10) {
                    mainActor = gBattle->player;
                    if (mainActor != NULL) {
                        mainActor->position.x = (s32)(mainActor->position.x + motion->pushX);
                        actor                 = gBattle->player;
                        actor->position.y     = (s32)(actor->position.y + motion->pushY);
                    }
                }
                motion = BtlList_GetNext((void*)(&motion->node));
            } while (motion != NULL);
        }
    }
    BtlEnmAnim_ShakeApply(&ug->scriptedMotion, &ug->actor);
    BtlEnmAnim_ShakeUpdate(&ug->scriptedMotion);
    temp_r3_3 = ug->spriteIndex;
    BtlCollision_SetPosition((void*)&ug->collider, ug->actor.position.x + Overlay020_CoordAt(data_ov020_020f72a4, temp_r3_3),
                             ug->actor.position.y + Overlay020_CoordAt(data_ov020_020f72a8, temp_r3_3), ug->actor.position.z);
    temp_r2 = ug->spriteIndex;
    if (temp_r2 != 0) {
        BtlCollision_SetPosition(
            (BattleCollider*)&ug->subMotion, ug->actor.position.x + Overlay020_CoordAt(data_ov020_020f72a4, temp_r2),
            ug->actor.position.y + Overlay020_CoordAt(data_ov020_020f72a8, temp_r2), ug->actor.position.z);
    }
    BtlSprite_Update((void*)&ug->sprite);
    if (ug->unk_294 != 0) {
        BtlSprite_Update((void*)&ug->sprite_204);
    }
    return (ug->unk_29C);
}

s32 func_ov020_020f481c(TaskPool* pool, Task* task, void* args) {
    s32          temp_r0;
    s32          temp_r0_2;
    s32          temp_r5;
    BtlBoss05UG* ug;

    ug = task->data;
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        if (ug->unk_294 != 0) {
            BtlSprite_Release((void*)&ug->sprite_204);
            ug->unk_294 = 0;
        }
        return 1;
    }
    if ((ug->spriteIndex != 0) || (gBoss05RGShared.unk_00 == 1)) {
        temp_r0 = ug->actor.flags;
        if (temp_r0 & 0x1000) {
            ug->actor.flags         = (s32)(temp_r0 & ~0x1000);
            ug->sprite.paletteTimer = 0xC;
            ug->sprite.flags        = (u16)(ug->sprite.flags | 0x1000);
            BtlSprite_SetPaletteMode((void*)&ug->sprite, 2);
        }
        temp_r5   = BtlStage_ToScreenX(0, ug->actor.position.x + Overlay020_CoordAt(data_ov020_020f72a4, ug->spriteIndex));
        temp_r0_2 = BtlStage_ToScreenY(0, ug->actor.position.y + Overlay020_CoordAt(data_ov020_020f72a8, ug->spriteIndex),
                                       ug->actor.position.z);
        BtlSprite_SetPosition((void*)&ug->sprite, temp_r5, temp_r0_2);
        ug->actor.screenX = (s16)(temp_r5 - (Overlay020_CoordAt(data_ov020_020f72a4, ug->spriteIndex) >> 0xC));
        ug->actor.screenY = (s16)(temp_r0_2 - (Overlay020_CoordAt(data_ov020_020f72a8, ug->spriteIndex) >> 0xC));
        BtlSprite_SetSortKey((void*)&ug->sprite, (0x7FFFFFFF - ug->actor.position.y) + data_ov020_020f6fac[ug->spriteIndex]);
        BtlSprite_Render((void*)&ug->sprite);
        if (ug->unk_294 != 0) {
            BtlSprite_SetPosition((void*)&ug->sprite_204, (s32)(s16)(temp_r5 + ug->unk_264),
                                  (s32)(s16)(temp_r0_2 + ug->unk_266));
            BtlSprite_SetSortKey((void*)&ug->sprite_204, 0x7FFFFFFE - ug->actor.position.y);
            BtlSprite_Render((void*)&ug->sprite_204);
        }
    }
    return 1;
}

s32 func_ov020_020f49b8(TaskPool* pool, Task* task, void* args) {
    BtlBoss05UG* ug;

    ug = task->data;
    if (ug->unk_294 != 0) {
        BtlSprite_Release((void*)&ug->sprite_204);
    }
    BtlEnmAi_ReleaseMainAttackSlot((void*)ug);
    BtlEnmAi_RemoveFromMainList((void*)ug);
    BtlSprite_Release((void*)&ug->sprite);
    BtlCollision_Remove((void*)&ug->collider);
    DatMgr_ReleaseData((void*)ug->unk_28C);
    return 1;
}

s32 func_ov020_020f4a04(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov020_020f6f9c;
    return stages.iter[arg3](pool, task, arg2);
}

void func_ov020_020f4a4c(BtlFieldBoss05RG* rg, void (*arg1)(BtlFieldBoss05RG*)) {
    rg->unk_D4 = arg1;
    rg->unk_D2 = 0;
    rg->unk_D0 = 0;
}

void func_ov020_020f4a60(void) {
    Display_InitSubBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 0, 1, 0, 0x4004);
    Display_InitSubBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 2, 3, 1, 0x420C);
    g_DisplaySettings.engineState[1].bgSettings[1].priority = 2;
    g_DisplaySettings.engineState[1].bgSettings[2].priority = 3;
    g_DisplaySettings.controls[1].layers                    = ((g_DisplaySettings.controls[1].layers & ~1) | 6) & ~8;
}

void func_ov020_020f4b14(BtlFieldBoss05RG* rg) {
    s16 temp_r1;

    if (rg->unk_D0 == 0) {
        rg->unk_00->panOffsetY = -0x48000;
        rg->unk_D0             = 0x64;
    }
    temp_r1 = rg->unk_D0;
    if ((s32)temp_r1 > 0) {
        func_02026590((void*)&rg->unk_00->panOffsetY, 0, (u16)temp_r1);
        rg->unk_D0 = (s16)(rg->unk_D0 - 1);
    }
    if ((s32)(rg->unk_D0) > 0) {
        return;
    }
    func_ov020_020f4a4c((void*)rg, NULL);
}

void func_ov020_020f4b8c(BattleStage* camera) {
    s32 stepY = (camera->targetY - camera->focusY) >> 2;
    s32 stepZ = (camera->targetZ - camera->focusZ) >> 2;
    s32 minX;
    s32 maxX;

    if (stepY > 0x2000) {
        stepY = 0x2000;
    } else if (stepY < -0x2000) {
        stepY = -0x2000;
    }
    if (stepZ > 0x2000) {
        stepZ = 0x2000;
    } else if (stepZ < -0x2000) {
        stepZ = -0x2000;
    }
    camera->focusY += stepY;
    camera->focusZ += stepZ;
    camera->viewY = camera->focusZ + (camera->panOffsetY + camera->focusY);

    minX = camera->left + 0x80000;
    maxX = (camera->left - 0x80000) + camera->width;
    if (camera->viewX < minX) {
        camera->viewX = minX;
    } else if (camera->viewX > maxX) {
        camera->viewX = maxX;
    }
    if (camera->viewY < 0x178000) {
        camera->viewY = 0x178000;
    } else if (camera->viewY > 0x198000) {
        camera->viewY = 0x198000;
    }
}

void func_ov020_020f4c60(BtlFieldBoss05RG* rg) {
    BattleStage* camera;
    BattleStage* temp_lr;

    camera = rg->unk_00;
    Display_SetBGOffset(rg->screenMapEntrys[0].engineId, rg->screenMapEntrys[0].bgLayer, camera->viewX - 0x80000,
                        camera->viewY - 0x160000);
    temp_lr = rg->unk_00;
    Display_SetBGOffset(rg->screenMapEntrys[1].engineId, rg->screenMapEntrys[1].bgLayer, temp_lr->viewX - 0x80000,
                        temp_lr->viewY - 0x160000);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov020_020f4d54(TaskPool* pool, Task* task, void* args) {
    Data*             temp_r0;
    Data*             temp_r0_2;
    Data*             temp_r0_3;
    Data*             temp_r0_4;
    Data*             temp_r0_6;
    Data*             temp_r0_8;
    Data*             var_r7;
    BattleStage*      camera;
    s32               temp_r7;
    s32               var_r0_7;
    u32               temp_r0_10;
    u32               temp_r0_11;
    u32               temp_r1_12;
    u32               temp_r3;
    void*             temp_r1;
    void*             temp_r1_10;
    void*             temp_r1_11;
    void*             temp_r1_2;
    void*             temp_r1_3;
    void*             temp_r1_4;
    void*             temp_r1_5;
    void*             temp_r1_6;
    void*             temp_r1_7;
    void*             temp_r1_8;
    void*             temp_r1_9;
    BtlFieldBoss05RG* rg;
    BattleActor*      partner;

    rg     = task->data;
    camera = &gBattle->stages[1];
    func_ov020_020f4a60();
    MI_CpuSet((void*)rg, 0U, 0xD8U);
    rg->unk_00 = &gBattle->stages[1];
    gBattle->stages[1].flags |= 1;
    rg->unk_CC = 0;
    temp_r0    = DatMgr_LoadPackEntry(1, NULL, 0, &data_ov020_020f6de4, 1, 0);
    rg->unk_1C = BgResMgr_AllocChar32((void*)g_BgResourceManagers[1], (void*)(Data_GetPackEntryData(temp_r0, 1)),
                                      g_DisplaySettings.engineState[1].bgSettings[1].charBase, 0, 0x7BC0);
    if (gBattle->encounterId == 0x14) {
        var_r7     = DatMgr_LoadPackEntry(1, NULL, 0, &data_ov020_020f6df4, 1, 0);
        rg->unk_20 = BgResMgr_AllocChar32((void*)g_BgResourceManagers[1], (void*)(Data_GetPackEntryData(var_r7, 1)),
                                          g_DisplaySettings.engineState[1].bgSettings[2].charBase, 0, 0x6D20);
    } else {
        var_r7     = DatMgr_LoadPackEntry(1, NULL, 0, &data_ov020_020f6df4, 2, 0);
        rg->unk_20 = BgResMgr_AllocChar32((void*)g_BgResourceManagers[1], (void*)(Data_GetPackEntryData(var_r7, 1)),
                                          g_DisplaySettings.engineState[1].bgSettings[2].charBase, 0, 0x6D40);
    }
    DMA_Flush();
    DatMgr_ReleaseData((void*)var_r7);
    DatMgr_ReleaseData((void*)temp_r0);
    temp_r0_2  = DatMgr_LoadPackEntry(1, NULL, 0, &data_ov020_020f6de4, 2, 0);
    rg->unk_0C = temp_r0_2;
    rg->unk_14 =
        PaletteMgr_AllocPalette((void*)g_PaletteManagers[1], (void*)(Data_GetPackEntryData(temp_r0_2, 7)), 0U, 0xF, 1U);
    temp_r0_3  = DatMgr_LoadPackEntry(1, NULL, 0, &data_ov020_020f6df4, 5, 0);
    rg->unk_10 = temp_r0_3;
    rg->unk_18 =
        PaletteMgr_AllocPalette((void*)g_PaletteManagers[1], (void*)(Data_GetPackEntryData(temp_r0_3, 1)), 0U, 0, 0xFU);
    temp_r0_4       = DatMgr_LoadPackEntry(1, NULL, 0, &data_ov020_020f6de4, 2, 0);
    rg->unk_04      = temp_r0_4;
    rg->tiles[0][0] = ((BgResourceData*)(Data_GetPackEntryData(temp_r0_4, 1)))->payload;
    rg->tiles[0][1] = ((BgResourceData*)(Data_GetPackEntryData(rg->unk_04, 2)))->payload;
    func_0200d1d8((void*)&rg->screenMapEntrys[0], 1, 1, NULL, (void*)&rg->tiles[0][0], 2, 1);
    func_0200d858((void*)&rg->screenMapEntrys[0], 0, 0, 0);
    BtlEnmAnim_LayerInitLoaded(&rg->animations[0], NULL, 0, 1U, 0U, 0U);
    BtlEnmAnim_LayerInit(&rg->animations[0], &data_ov020_020f6de4, &rg->screenMapEntrys[0], &rg->tiles[0][0],
                         data_ov020_020f6fdc);
    BtlEnmAnim_LayerInitLoaded(&rg->animations[1], NULL, 0, 1U, 0U, 0U);
    BtlEnmAnim_LayerInit(&rg->animations[1], &data_ov020_020f6de4, &rg->screenMapEntrys[0], &rg->tiles[0][1],
                         data_ov020_020f6ffc);
    if (gBattle->encounterId == 0x14) {
        temp_r0_6       = DatMgr_LoadPackEntry(1, NULL, 0, &data_ov020_020f6df4, 3, 0);
        rg->unk_08      = temp_r0_6;
        rg->tiles[1][0] = ((BgResourceData*)(Data_GetPackEntryData(temp_r0_6, 1)))->payload;
        rg->tiles[1][1] = ((BgResourceData*)(Data_GetPackEntryData(rg->unk_08, 2)))->payload;
    } else {
        temp_r0_8       = DatMgr_LoadPackEntry(1, NULL, 0, &data_ov020_020f6df4, 4, 0);
        rg->unk_08      = temp_r0_8;
        rg->tiles[1][0] = ((BgResourceData*)(Data_GetPackEntryData(temp_r0_8, 1)))->payload;
        rg->tiles[1][1] = ((BgResourceData*)(Data_GetPackEntryData(rg->unk_08, 2)))->payload;
    }
    func_0200d1d8((void*)&rg->screenMapEntrys[1], 1, 2, NULL, (void*)&rg->tiles[1][0], 2, 1);
    func_0200d858((void*)&rg->screenMapEntrys[1], 0, 0, 0);
    gBattle->stages[1].flags = 0;
    BtlStage_SetFieldRect(1, 0x70, 0x118, 0x190, 0x1F8);
    temp_r0_10 = (u32)camera->width;
    if (gBattle->encounterId != 0x14) {
        var_r0_7 = ((s32)(temp_r0_10 + (temp_r0_10 >> 0x1F)) >> 1) + 0x60000;
    } else {
        var_r0_7 = ((s32)(temp_r0_10 + (temp_r0_10 >> 0x1F)) >> 1) - 0x60000;
    }
    camera->centerX = var_r0_7;
    temp_r0_11      = (u32)camera->height;
    camera->centerY = (s32)(((s32)(temp_r0_11 + (temp_r0_11 >> 0x1F)) >> 1) + 0x60000);
    if ((args != NULL) && (*(u16*)args != 0)) {
        func_ov020_020f4a4c((void*)rg, NULL);
    } else {
        temp_r1_12 = (u32)camera->height;
        temp_r3    = (u32)camera->width;
        partner    = gBattle->partner;
        BtlStage_SetCameraTarget(1, (s32)(temp_r3 + (temp_r3 >> 0x1F)) >> 1,
                                 ((s32)(temp_r1_12 + (temp_r1_12 >> 0x1F)) >> 1) + 0x60000, 0);
        camera->panOffsetY  = 0;
        camera->viewX       = (s32)camera->targetX;
        camera->focusY      = (s32)camera->targetY;
        temp_r7             = camera->targetZ;
        camera->focusZ      = temp_r7;
        camera->viewY       = (s32)(temp_r7 + (camera->panOffsetY + camera->focusY));
        partner->position.x = (s32)camera->centerX;
        partner->position.y = (s32)camera->centerY;
        func_ov020_020f4a4c((void*)rg, func_ov020_020f4b14);
    }
    func_ov020_020f4c60((void*)rg);
    return 1;
}

s32 func_ov020_020f535c(TaskPool* pool, Task* task, void* args) {
    BtlBossFieldRGCallback temp_r1;
    BtlFieldBoss05RG*      rg;

    rg = task->data;
    if (gBattle->flags & 0x1000) {
        return 0;
    }
    temp_r1 = rg->unk_D4;
    if (temp_r1 != NULL) {
        temp_r1(rg);
    }
    BtlEnmAnim_LayerUpdate(&rg->animations[0]);
    BtlEnmAnim_LayerUpdate(&rg->animations[1]);
    func_ov020_020f4b8c((void*)rg->unk_00);
    func_ov020_020f4c60((void*)rg);
    return 1;
}

s32 func_ov020_020f53c0(TaskPool* pool, Task* task, void* args) {
    return 1;
}

s32 func_ov020_020f53c8(TaskPool* pool, Task* task, void* args) {
    BattleStage*      camera;
    BtlFieldBoss05RG* rg;

    rg = task->data;
    BtlEnmAnim_LayerRelease(&rg->animations[0]);
    BtlEnmAnim_LayerRelease(&rg->animations[1]);
    ScreenMapper_UnbindLayer(1, 1);
    ScreenMapper_UnbindLayer(1, 2);
    BgResMgr_ReleaseChar((void*)g_BgResourceManagers[1], (void*)rg->unk_1C);
    BgResMgr_ReleaseChar((void*)g_BgResourceManagers[1], (void*)rg->unk_20);
    PaletteMgr_ReleaseResource((void*)g_PaletteManagers[1], (void*)rg->unk_14);
    PaletteMgr_ReleaseResource((void*)g_PaletteManagers[1], (void*)rg->unk_18);
    DatMgr_ReleaseData((void*)rg->unk_0C);
    DatMgr_ReleaseData((void*)rg->unk_10);
    DatMgr_ReleaseData((void*)rg->unk_04);
    DatMgr_ReleaseData((void*)rg->unk_08);
    camera        = rg->unk_00;
    camera->flags = (u16)(camera->flags & ~1);
    return 1;
}

s32 func_ov020_020f5478(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov020_020f6fcc;
    return stages.iter[arg3](pool, task, arg2);
}

void func_ov020_020f54c0(void) {
    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 0, 1, 0, 0x4004);
    Display_InitMainBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 2, 3, 1, 0x420C);
    g_DisplaySettings.engineState[0].bgSettings[1].priority = 2;
    g_DisplaySettings.engineState[0].bgSettings[2].priority = 2;
    g_DisplaySettings.controls[0].layers                    = (g_DisplaySettings.controls[0].layers | 6) & ~8;
    Display_Commit();
}

void func_ov020_020f556c(BtlFieldBoss05UG* ug, void (*arg1)(BtlFieldBoss05UG*)) {
    ug->state  = arg1;
    ug->unk_7A = 0;
    ug->unk_78 = 0;
}

void func_ov020_020f5580(BattleStage* camera) {
    s32 stepX = (camera->targetX - camera->viewX) >> 5;
    s32 stepY = (camera->targetY - camera->focusY) >> 5;
    s32 stepZ = (camera->targetZ - camera->focusZ) >> 2;
    s32 minX;
    s32 maxX;
    s32 minY;
    s32 maxY;

    if (ABS(stepX) < 0x666) {
        stepX = 0;
    }
    if (ABS(stepY) < 0x666) {
        stepY = 0;
    }
    if (ABS(stepZ) < 0x666) {
        stepZ = 0;
    }
    camera->viewX += stepX;
    camera->focusY += stepY;
    camera->focusZ += stepZ;
    camera->viewY = camera->focusZ + (camera->panOffsetY + camera->focusY);

    minX = camera->left + 0x80000;
    maxX = (camera->left - 0x80000) + camera->width;
    minY = camera->top + 0x60000 + camera->viewTop;
    maxY = (camera->top - 0x60000) + camera->height;
    if (camera->viewX < minX) {
        camera->viewX = minX;
    } else if (camera->viewX > maxX) {
        camera->viewX = maxX;
    }
    if (camera->viewY < minY) {
        camera->viewY = minY;
    } else if (camera->viewY > maxY) {
        camera->viewY = maxY;
    }
    camera->viewX += camera->shakeX;
    camera->viewY += camera->shakeY + camera->shakeZ;
}

void func_ov020_020f56c0(BtlFieldBoss05UG* ug) {
    BattleStage* camera;
    BattleStage* temp_lr;

    camera = ug->unk_00;
    Display_SetBGOffset(ug->screenMapEntrys[0].engineId, ug->screenMapEntrys[0].bgLayer, camera->viewX - 0x80000,
                        camera->viewY - 0x60000);
    temp_lr = ug->unk_00;
    Display_SetBGOffset(ug->screenMapEntrys[1].engineId, ug->screenMapEntrys[1].bgLayer, temp_lr->viewX - 0x180000,
                        temp_lr->viewY - 0x60000);
}

void func_ov020_020f57b4(BtlFieldBoss05UG* ug) {
    s16 temp_r1;

    if (ug->unk_78 == 0) {
        ug->unk_78 = 0x64;
    }
    temp_r1 = ug->unk_78;
    if ((s32)temp_r1 > 0) {
        func_02026590((void*)&ug->unk_00->panOffsetY, 0, (u16)temp_r1);
        ug->unk_78 = (s16)(ug->unk_78 - 1);
    }
    if ((s32)(ug->unk_78) > 0) {
        return;
    }
    func_ov020_020f556c((void*)ug, NULL);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov020_020f5818(TaskPool* pool, Task* task, void* args) {
    Data*             temp_r0;
    Data*             temp_r0_2;
    Data*             temp_r0_6;
    Data*             temp_r6;
    Data*             temp_r7;
    s32               temp_r6_2;
    s32               temp_r7_2;
    s32               var_r0;
    BattleStage*      camera;
    void*             temp_r1;
    void*             temp_r1_10;
    void*             temp_r1_2;
    void*             temp_r1_3;
    void*             temp_r1_4;
    void*             temp_r1_5;
    void*             temp_r1_6;
    void*             temp_r1_7;
    void*             temp_r1_8;
    void*             temp_r1_9;
    void*             temp_r2;
    BattleActor*      mainActor;
    BtlFieldBoss05UG* ug;
    void*             var_r1;
    void*             var_r8;

    ug     = task->data;
    camera = &gBattle->stages[0];
    MI_CpuSet((void*)ug, 0U, 0x80U);
    func_ov020_020f54c0();
    ug->unk_00    = camera;
    camera->flags = (u16)(camera->flags | 1);
    temp_r6       = DatMgr_LoadPackEntry(1, NULL, 0, &data_ov020_020f6dfc, 1, 0);
    temp_r7       = DatMgr_LoadPackEntry(1, NULL, 0, &data_ov020_020f6dfc, 2, 0);
    var_r1        = Data_GetPackEntryData(temp_r6, 1);
    var_r8        = Data_GetPackEntryData(temp_r7, 1);
    if (gBattle->encounterId == 0x14) {
        ug->unk_10 = BgResMgr_AllocChar32((void*)(*g_BgResourceManagers), (void*)var_r1,
                                          g_DisplaySettings.engineState[0].bgSettings[2].charBase, 0, 0x7FC0);
        var_r0     = BgResMgr_AllocChar32((void*)(*g_BgResourceManagers), (void*)var_r8,
                                          g_DisplaySettings.engineState[0].bgSettings[1].charBase, 0, 0x8000);
    } else {
        ug->unk_10 = BgResMgr_AllocChar32((void*)(*g_BgResourceManagers), (void*)var_r1,
                                          g_DisplaySettings.engineState[0].bgSettings[1].charBase, 0, 0x7FC0);
        var_r0     = BgResMgr_AllocChar32((void*)(*g_BgResourceManagers), (void*)var_r8,
                                          g_DisplaySettings.engineState[0].bgSettings[2].charBase, 0, 0x8000);
    }
    ug->unk_14 = var_r0;
    DMA_Flush();
    DatMgr_ReleaseData((void*)temp_r7);
    DatMgr_ReleaseData((void*)temp_r6);
    temp_r0    = DatMgr_LoadPackEntry(1, NULL, 0, &data_ov020_020f6dfc, 5, 0);
    ug->unk_08 = temp_r0;
    ug->unk_0C = PaletteMgr_AllocPalette((void*)(*g_PaletteManagers), (void*)(Data_GetPackEntryData(temp_r0, 1)), 0U, 0, 1U);
    if (gBattle->encounterId == 0x14) {
        temp_r0_2       = DatMgr_LoadPackEntry(1, NULL, 0, &data_ov020_020f6dfc, 4, 0);
        ug->unk_04      = temp_r0_2;
        ug->tiles[0][0] = ((BgResourceData*)(Data_GetPackEntryData(temp_r0_2, 2)))->payload;
        ug->tiles[0][1] = ((BgResourceData*)(Data_GetPackEntryData(ug->unk_04, 4)))->payload;
        ug->tiles[1][0] = ((BgResourceData*)(Data_GetPackEntryData(ug->unk_04, 1)))->payload;
        ug->tiles[1][1] = ((BgResourceData*)(Data_GetPackEntryData(ug->unk_04, 3)))->payload;
    } else {
        temp_r0_6       = DatMgr_LoadPackEntry(1, NULL, 0, &data_ov020_020f6dfc, 3, 0);
        ug->unk_04      = temp_r0_6;
        ug->tiles[0][0] = ((BgResourceData*)(Data_GetPackEntryData(temp_r0_6, 1)))->payload;
        ug->tiles[0][1] = ((BgResourceData*)(Data_GetPackEntryData(ug->unk_04, 3)))->payload;
        ug->tiles[1][0] = ((BgResourceData*)(Data_GetPackEntryData(ug->unk_04, 2)))->payload;
        ug->tiles[1][1] = ((BgResourceData*)(Data_GetPackEntryData(ug->unk_04, 4)))->payload;
    }
    func_0200d1d8((void*)&ug->screenMapEntrys[0], 0, 1, NULL, (void*)&ug->tiles[0][0], 1, 2);
    func_0200d1d8((void*)&ug->screenMapEntrys[1], 0, 2, NULL, (void*)&ug->tiles[1][0], 1, 2);
    func_0200d858((void*)&ug->screenMapEntrys[0], 0, 0, 0);
    func_0200d858((void*)&ug->screenMapEntrys[1], 0, 0, 0);
    gBattle->stages[0].flags = 0;
    BtlStage_SetFieldRect(0, 0x40, 0x60, 0x1C0, 0x1E0);
    camera->floorTop   = 0x80000;
    camera->floorSlope = FX_Atan2Idx(0, 0x180);
    camera->viewTop    = 0;
    if ((args != NULL) && (*(u16*)args != 0)) {
        func_ov020_020f556c((void*)ug, NULL);
    } else {
        temp_r7_2             = gBattle->stages[0].width;
        mainActor             = gBattle->player;
        mainActor->position.x = (s32)((temp_r7_2 / 2));
        mainActor->position.y = (s32)(((gBattle->stages[0].height / 2)) + 0x80000);
        mainActor->position.z = 0;
        BtlStage_SetCameraTarget(0, mainActor->position.x, mainActor->position.y, 0);
        camera->panOffsetY = -0x80000;
        camera->viewX      = (s32)camera->targetX;
        camera->focusY     = (s32)camera->targetY;
        temp_r6_2          = camera->targetZ;
        camera->focusZ     = temp_r6_2;
        camera->viewY      = (s32)(temp_r6_2 + (camera->panOffsetY + camera->focusY));
        func_ov020_020f556c((void*)ug, func_ov020_020f57b4);
    }
    func_ov020_020f56c0((void*)ug);
    return 1;
}

s32 func_ov020_020f5d34(TaskPool* pool, Task* task, void* args) {
    BtlFieldBoss05UGCallback temp_r1;
    BtlFieldBoss05UG*        ug;

    ug = task->data;
    if (gBattle->flags & 0x1000) {
        return 0;
    }
    temp_r1 = ug->state;
    if (temp_r1 != NULL) {
        temp_r1(ug);
    }
    func_ov020_020f5580((void*)ug->unk_00);
    func_ov020_020f56c0((void*)ug);
    return 1;
}

s32 func_ov020_020f5d88(TaskPool* pool, Task* task, void* args) {
    return 1;
}

s32 func_ov020_020f5d90(TaskPool* pool, Task* task, void* args) {
    BattleStage*      camera;
    BtlFieldBoss05UG* ug;

    ug = task->data;
    BgResMgr_ReleaseChar((void*)(*g_BgResourceManagers), (void*)(*(BgResource**)&ug->unk_10));
    BgResMgr_ReleaseChar((void*)(*g_BgResourceManagers), (void*)(*(BgResource**)&ug->unk_14));
    PaletteMgr_ReleaseResource((void*)(*g_PaletteManagers), (void*)ug->unk_0C);
    ScreenMapper_UnbindLayer(0, 1);
    ScreenMapper_UnbindLayer(0, 2);
    DatMgr_ReleaseData((void*)ug->unk_04);
    DatMgr_ReleaseData((void*)ug->unk_08);
    camera        = ug->unk_00;
    camera->flags = (u16)(camera->flags & ~1);
    return 1;
}

s32 func_ov020_020f5e10(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov020_020f7028;
    return stages.iter[arg3](pool, task, arg2);
}

void func_ov020_020f5e58(BtlBoss05ShotRG* shot, void (*arg1)(BtlBoss05ShotRG*)) {
    shot->state  = arg1;
    shot->unk_82 = 0;
}

void func_ov020_020f5e68(BtlBoss05ShotRG* shot) {
    s16 temp_r2;
    s32 temp_r2_2;
    u16 angle;

    if (shot->unk_80 == 0) {
        angle = 0xA000;
    } else {
        angle = 0xE000;
    }
    temp_r2          = FX_CosIdx(angle);
    temp_r2_2        = -FX_SinIdx(angle);
    shot->position.x = (s32)(shot->position.x + FX_Mul(temp_r2, 1 << 0xE));
    shot->position.z = (s32)(shot->position.z + FX_Mul(temp_r2_2, 1 << 0xE));
    if ((shot->unk_84 != 0) && (BtlHit_AttackAt(BtlHit_GetAttackInfo(0x133U), (void*)&shot->unk_60, shot->position.x,
                                                ((BattleActor*)gBattle->partner)->position.y, shot->position.z) != 0))
    {
        shot->unk_84 = 0;
    }
    shot->unk_82 = (u16)(shot->unk_82 + 1);
    if ((u32)(shot->unk_82) > 0x18U) {
        shot->unk_88 = 0;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov020_020f5f74(TaskPool* pool, Task* task, void* args) {
    BtlBoss05ShotArgs* shotArgs = args;
    BtlBoss05ShotRG*   shot;

    shot = task->data;
    MI_CpuSet((void*)shot, 0U, 0x8CU);
    shot->unk_88     = 1;
    shot->unk_84     = 1;
    shot->position.x = shotArgs->position.x;
    shot->position.y = shotArgs->position.y;
    shot->position.z = shotArgs->position.z;
    shot->unk_80     = shotArgs->unk_0C;
    shot->unk_60     = 0;
    shot->unk_64     = 0x64;
    shot->unk_66     = 0x64;
    BtlEnmMgr_LoadSprite(1, (void*)shot, &data_ov020_020f6dec, (const u8*)data_ov020_020f6e4c, 0x16U, 4U, 0xA0U, 1, 2U,
                         ((const volatile s16*)data_ov020_020f6f2c)[0x16]);
    func_ov020_020f5e58((void*)&shot->sprite, func_ov020_020f5e68);
    if (shot->unk_80 == 1) {
        BtlSprite_SetFlip((void*)&shot->sprite, 1);
    }
    return (shot->unk_88);
}

s32 func_ov020_020f6054(TaskPool* pool, Task* task, void* args) {
    BtlBoss05ShotRGCallback temp_r1;
    BtlBoss05ShotRG*        shot;

    shot = task->data;
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 0;
    }
    temp_r1 = shot->state;
    if (temp_r1 != NULL) {
        temp_r1(shot);
    }
    BtlSprite_Update((void*)&shot->sprite);
    return (shot->unk_88);
}

s32 func_ov020_020f6090(TaskPool* pool, Task* task, void* args) {
    BtlBoss05ShotRG* shot;

    shot = task->data;
    BtlSprite_SetPosition((void*)&shot->sprite, BtlStage_ToScreenX(1, shot->position.x),
                          BtlStage_ToScreenY(1, shot->position.y, shot->position.z));
    BtlSprite_SetSortKey((void*)&shot->sprite, 0x7FFFFFFF - shot->position.y);
    BtlSprite_Render((void*)&shot->sprite);
    return 1;
}

s32 func_ov020_020f60ec(TaskPool* pool, Task* task, void* args) {
    BtlBoss05ShotRG* shot;

    shot = task->data;
    DatMgr_ReleaseData((void*)shot->unk_68);
    BtlSprite_Release((void*)&shot->sprite);
    return 1;
}

s32 func_ov020_020f610c(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov020_020f7044;
    return stages.iter[arg3](pool, task, arg2);
}

void func_ov020_020f6154(BtlBoss05ShotUG* shot, void (*arg1)(BtlBoss05ShotUG*)) {
    shot->state  = arg1;
    shot->unk_8A = 0;
}

void func_ov020_020f6164(BtlBoss05ShotUG* shot) {
    s32 temp_r0;
    s32 temp_r1_3;

    shot->position.x = (s32)(shot->position.x + FX_Mul(FX_CosIdx(shot->unk_7E), shot->unk_80));
    shot->position.y = (s32)(shot->position.y - FX_Mul(FX_SinIdx(shot->unk_7E), shot->unk_80));
    if ((gBattle->moveSpeed != 0) && (shot->unk_8C != 0)) {
        if (BtlHit_AttackAt(BtlHit_GetAttackInfo((u16)shot->unk_88), (void*)&shot->unk_60, shot->position.x, shot->position.y,
                            shot->position.z) != 0)
        {
            shot->unk_8C = 0;
        }
    }
    shot->unk_8A = (u16)(shot->unk_8A + 1);
    temp_r1_3    = shot->position.x;
    if ((temp_r1_3 >= -0x20000) && (temp_r1_3 <= 0x220000)) {
        temp_r0 = shot->position.y;
        if ((temp_r0 >= 0) && (temp_r0 <= 0x220000)) {
            return;
        }
    }
    shot->unk_90 = 0;
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov020_020f6288(TaskPool* pool, Task* task, void* args) {
    BtlBoss05ShotArgs* shotArgs = args;
    s32                var_r5;
    s32                var_r6;
    u16                temp_r0_2;
    u16                temp_r0_3;
    BtlBoss05ShotUG*   shot;

    shot = task->data;
    MI_CpuSet((void*)shot, 0U, 0x94U);
    shot->unk_90     = 1;
    shot->unk_8C     = 1;
    shot->position.x = shotArgs->position.x;
    shot->position.y = shotArgs->position.y;
    shot->position.z = shotArgs->position.z;
    shot->unk_7C     = shotArgs->unk_0C;
    shot->unk_60     = 0;
    shot->unk_64     = 0x64;
    shot->unk_66     = 0x64;
    switch (shot->unk_7C) {
        default:
            break;
        case 0:
            shot->unk_7E = 0xE000U;
            var_r5       = 0x16;
            break;
        case 1:
            shot->unk_7E = 0xC000U;
            var_r5       = 0x15;
            break;
        case 2:
            shot->unk_7E = 0xA000U;
            var_r5       = 0x16;
            break;
        case 3:
            var_r5       = 0x10;
            shot->unk_7E = shotArgs->angle;
            shot->unk_88 = 0x138;
            var_r6       = 4;
            break;
        case 4:
            var_r5       = 0x10;
            shot->unk_7E = shotArgs->angle;
            shot->unk_88 = 0x134;
            var_r6       = 5;
            break;
        case 5:
            var_r5       = 0x10;
            shot->unk_7E = shotArgs->angle;
            shot->unk_88 = 0x135;
            var_r6       = 6;
            break;
        case 6:
            var_r5       = 0x10;
            shot->unk_7E = shotArgs->angle;
            shot->unk_88 = 0x136;
            var_r6       = 7;
            break;
    }
    temp_r0_2 = shot->unk_7C;
    if ((temp_r0_2 != 0) && (temp_r0_2 != 1) && (temp_r0_2 != 2)) {
        shot->unk_80 = 0x2000;
        BtlEnmMgr_LoadSprite(0, (void*)shot, &data_ov020_020f6dec, (const u8*)data_ov020_020f6e4c, (u16)var_r5, (u16)var_r6,
                             0x10U, 1, 2U, data_ov020_020f6f2c[var_r5]);
    } else {
        shot->unk_80 = 0x8000;
        shot->unk_88 = 0x139;
        BtlEnmMgr_LoadSprite(0, (void*)shot, &data_ov020_020f6dec, (const u8*)data_ov020_020f6e4c, (u16)var_r5, 4U, 0xA0U, 1,
                             2U, data_ov020_020f6f2c[var_r5]);
    }
    func_ov020_020f6154((void*)&shot->sprite, func_ov020_020f6164);
    temp_r0_3 = shot->unk_7E;
    if (((u32)temp_r0_3 > 0x4000U) && ((u32)temp_r0_3 < 0xC000U)) {
        BtlSprite_SetFlip((void*)&shot->sprite, 0);
    } else {
        BtlSprite_SetFlip((void*)&shot->sprite, 1);
    }
    return (shot->unk_90);
}

s32 func_ov020_020f64c4(TaskPool* pool, Task* task, void* args) {
    BtlBoss05ShotUGCallback temp_r1;
    BtlBoss05ShotUG*        shot;

    shot = task->data;
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 0;
    }
    temp_r1 = shot->state;
    if (temp_r1 != NULL) {
        temp_r1(shot);
    }
    BtlSprite_Update((void*)&shot->sprite);
    return (shot->unk_90);
}

s32 func_ov020_020f6500(TaskPool* pool, Task* task, void* args) {
    BtlBoss05ShotUG* shot;

    shot = task->data;
    BtlSprite_SetPosition((void*)&shot->sprite, BtlStage_ToScreenX(0, shot->position.x),
                          BtlStage_ToScreenY(0, shot->position.y, shot->position.z));
    BtlSprite_SetSortKey((void*)&shot->sprite, 0x7FFFFFFF - shot->position.y);
    BtlSprite_Render((void*)&shot->sprite);
    return 1;
}

s32 func_ov020_020f655c(TaskPool* pool, Task* task, void* args) {
    BtlBoss05ShotUG* shot;

    shot = task->data;
    DatMgr_ReleaseData((void*)shot->unk_68);
    BtlSprite_Release((void*)&shot->sprite);
    return 1;
}

s32 func_ov020_020f657c(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov020_020f7060;
    return stages.iter[arg3](pool, task, arg2);
}

void func_ov020_020f65c4(BtlBoss05BindShot* shot, void (*arg1)(BtlBoss05BindShot*)) {
    BtlEnmAi_ResetState((void*)shot);
    shot->unk_1D4 = arg1;
    shot->unk_1D0 = 0;
    shot->unk_1C8 = 0;
}

void func_ov020_020f65e8(BtlBoss05BindShot* shot) {
    BattleActor* mainActor = gBattle->player;

    if ((u32)(u16)(shot->unk_1E0 - FX_Atan2Idx(mainActor->position.y - shot->actor.position.y,
                                               mainActor->position.x - shot->actor.position.x)) < 0x8000U)
    {
        shot->unk_1E0 -= 0x200;
    } else {
        shot->unk_1E0 += 0x200;
    }
}

void func_ov020_020f6648(BtlBoss05BindShot* shot, s32 arg1) {
    shot->actor.position.x += FX_Mul(FX_CosIdx(shot->unk_1E0), arg1);
    shot->actor.position.y += FX_Mul(FX_SinIdx(shot->unk_1E0), arg1);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov020_020f66c4(BtlBoss05BindShot* shot) {
    s32 temp_r1;
    s32 temp_r3;
    s32 var_r4;
    s32 var_r5;
    s32 var_r6;

    temp_r1 = gBattle->stages[0].height;
    temp_r3 = gBattle->stages[0].width;
    var_r5  = ((s32)(temp_r3 + ((u32)temp_r3 >> 0x1F)) >> 1) - shot->actor.position.x;
    var_r6  = (((s32)(temp_r1 + ((u32)temp_r1 >> 0x1F)) >> 1) + 0x60000) - shot->actor.position.y;
    var_r4  = 0;
    if ((u32)(u16)(shot->unk_1E0 - FX_Atan2Idx(var_r6, var_r5)) < 0x8000U) {
        shot->unk_1E0 -= 0x200;
    } else {
        shot->unk_1E0 += 0x200;
    }
    if (var_r5 < 0) {
        var_r5 = 0 - var_r5;
    }
    if (var_r5 < 0x3000) {
        if (var_r6 < 0) {
            var_r6 = 0 - var_r6;
        }
        if (var_r6 < 0x3000) {
            var_r4 = 1;
        }
    }
    return var_r4;
}

void func_ov020_020f6760(BtlBoss05BindShot* shot) {
    func_ov020_020f65e8((void*)shot);
    func_ov020_020f6648((void*)shot, 0x3000);
    if (shot->unk_1D8 == 0) {
        func_ov020_020f65c4((void*)shot, func_ov020_020f69f0);
    } else if ((gBattle->moveSpeed != 0) &&
               (BtlHit_AttackAt(BtlHit_GetAttackInfo(0x13FU), (void*)&shot->unk_1C0, shot->actor.position.x,
                                shot->actor.position.y, shot->actor.position.z) != 0))
    {
        func_ov020_020f65c4((void*)shot, func_ov020_020f684c);
        shot->unk_1E2      = (s16)gBattle->moveSpeed;
        gBattle->moveSpeed = 0;
        gBoss05BindMode    = 2;
        BtlEnmMgr_PlaySe(0, 0x324, shot->actor.position.x);
    }
    shot->unk_1D8 = (s32)(shot->unk_1D8 - 1);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov020_020f684c(BtlBoss05BindShot* shot) {
    BattleActor* mainActor = gBattle->player;
    s32          temp_r1;
    s32          temp_r2;
    s32          temp_r3;

    shot->unk_1DC += 0x80;
    if (shot->unk_1DC >= 0x2000) {
        shot->unk_1DC = 0x2000;
        func_ov020_020f65c4((void*)shot, func_ov020_020f68ec);
        shot->actor.flags &= ~0x10;
        shot->actor.flags &= ~0x20;
        BtlCollision_SetDisabled((void*)&shot->collider, 0);
    }
    temp_r1               = mainActor->position.x;
    temp_r3               = shot->actor.position.y;
    temp_r2               = mainActor->position.y;
    mainActor->position.x = temp_r1 + ((shot->actor.position.x - temp_r1) >> 1);
    mainActor->position.y += (temp_r3 - temp_r2) >> 1;
    BtlStage_SetCameraTarget(0, mainActor->position.x, mainActor->position.y, 0);
}

void func_ov020_020f68ec(BtlBoss05BindShot* shot) {
    s32          temp_r2;
    BattleActor* mainActor;

    mainActor = gBattle->player;
    if (shot->unk_1C8 == 0) {
        shot->unk_1DC = 0x1000;
        BtlSprite_SetAnimFromTable((void*)&shot->sprite, 1U, 0);
    }
    if (func_ov020_020f66c4((void*)shot) != 0) {
        gBoss05BindMode = 3;
        func_ov020_020f65c4((void*)shot, func_ov020_020f698c);
    }
    func_ov020_020f6648((void*)shot, 0x800);
    mainActor->position.x = (s32)shot->actor.position.x;
    temp_r2               = shot->actor.position.y;
    mainActor->position.y = temp_r2;
    BtlStage_SetCameraTarget(0, mainActor->position.x, temp_r2, 0);
}

void func_ov020_020f698c(BtlBoss05BindShot* shot) {
    BattleActor* mainActor;

    mainActor             = gBattle->player;
    shot->unk_1C8         = (s32)(shot->unk_1C8 + 1);
    mainActor->position.x = (s32)shot->actor.position.x;
    mainActor->position.y = (s32)shot->actor.position.y;
    if ((s32)(shot->unk_1C8) > 0xF0) {
        func_ov020_020f65c4((void*)shot, func_ov020_020f69f0);
    }
    BtlStage_SetCameraTarget(0, mainActor->position.x, mainActor->position.y, 0);
}

void func_ov020_020f69f0(BtlBoss05BindShot* shot) {
    if (shot->unk_1C8 == 0) {
        shot->unk_1D8 = -1;
        BtlSprite_SetAnimFromTable((void*)&shot->sprite, 2U, 1);
        BtlEnmMgr_PlaySe(0, 0x323, shot->actor.position.x);
        if (gBattle->moveSpeed == 0) {
            gBattle->moveSpeed = shot->unk_1E2;
        }
    }
    shot->unk_1C8 = (s32)(shot->unk_1C8 + 1);
    if (SpriteMgr_IsAnimationFinished((void*)&shot->sprite) == 0) {
        return;
    }
    gBoss05BindMode = 0;
    shot->unk_1EC   = 0;
}

s32 func_ov020_020f6a88(TaskPool* pool, Task* task, void* args) {
    BattleEnemySpawn*  cmd = args;
    BattleSpriteDesc*  temp_r4;
    BtlBoss05BindShot* shot;

    shot = task->data;
    MI_CpuSet((void*)shot, 0U, 0x1F0U);
    shot->unk_1E0 = 0x4000;
    cmd->sprite   = 0;
    BtlEnmMgr_InitActor((void*)shot, (void*)args);
    temp_r4       = BtlEnmMgr_GetSpriteDesc((void*)shot);
    shot->unk_1E8 = 1;
    shot->unk_1EC = 1;
    shot->unk_1E4 = 0;
    shot->unk_1D8 = 0xB4;
    shot->unk_1DC = 0x1000;
    shot->unk_1C0 = 0;
    shot->unk_1C4 = 0x64;
    shot->unk_1C6 = 0x64;
    BtlEnmAi_AddToMainList((void*)shot);
    shot->actor.flags |= 0x30;
    BtlSprite_LoadFromTable(0, (void*)&shot->sprite, temp_r4->iden, temp_r4->table, (u16)(s32)(temp_r4->entry),
                            (u16)(s32)(temp_r4->paletteEntry), (u16)(s32)(temp_r4->charTiles));
    BtlCollision_Add((void*)&shot->collider, 1, (s32)(shot->actor.radius), (s32)(shot->actor.height));
    BtlCollision_SetDisabled((void*)&shot->collider, 1);
    func_ov020_020f65c4((void*)((BattleActor*)shot), func_ov020_020f6760);
    gBoss05BindMode = 1;
    return 1;
}

s32 func_ov020_020f6b90(TaskPool* pool, Task* task, void* args) {
    BtlBoss05BindShotCallback temp_r1;
    BtlBoss05BindShot*        shot;

    shot = task->data;
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 0;
    }
    switch (BtlActor_PopPendingCommand((void*)&shot->actor)) {
        case 1:
        case 2:
            break;
        case 3:
            BtlCollision_SetDisabled((void*)&shot->collider, 1);
            func_ov020_020f65c4((void*)&shot->actor, func_ov020_020f69f0);
            break;
    }
    if ((shot->unk_1D4 != func_ov020_020f69f0) && (gBoss05BindMode == 4)) {
        func_ov020_020f65c4((void*)&shot->actor, func_ov020_020f69f0);
    }
    temp_r1 = shot->unk_1D4;
    if (temp_r1 != NULL) {
        temp_r1((void*)shot);
    }
    BtlCollision_SetPosition((void*)&shot->collider, shot->actor.position.x, shot->actor.position.y, shot->actor.position.z);
    BtlSprite_Update((void*)&shot->sprite);
    return (shot->unk_1EC);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov020_020f6c44(TaskPool* pool, Task* task, void* args) {
    s16                temp_r5_2;
    s16                temp_r7;
    s32                temp_r2;
    s32                temp_r5;
    s32                temp_r6;
    BtlBoss05BindShot* shot;

    shot    = task->data;
    temp_r6 = BtlStage_ToScreenX(0, shot->actor.position.x);
    temp_r5 = BtlStage_ToScreenY(0, shot->actor.position.y, shot->actor.position.z);
    temp_r2 = shot->unk_1DC;
    BtlSprite_SetAffineTransform((void*)&shot->sprite, 0U, temp_r2, temp_r2, 1);
    temp_r7   = (s16)(u16)temp_r5;
    temp_r5_2 = (s16)(u16)temp_r6;
    BtlSprite_SetPosition((void*)&shot->sprite, (s32)temp_r5_2, (s32)temp_r7);
    shot->actor.screenX = temp_r5_2;
    shot->actor.screenY = temp_r7;
    BtlSprite_SetSortKey((void*)&shot->sprite, 0x1E0);
    BtlSprite_Render((void*)&shot->sprite);
    return 1;
}

s32 func_ov020_020f6ce0(TaskPool* pool, Task* task, void* args) {
    BtlBoss05BindShot* shot;

    shot            = task->data;
    gBoss05BindMode = 0;
    if (gBattle->moveSpeed == 0) {
        gBattle->moveSpeed = shot->unk_1E2;
    }
    BtlCollision_Remove((void*)&shot->collider);
    BtlSprite_Release((void*)&shot->sprite);
    BtlEnmAi_RemoveFromMainList((void*)shot);
    return 1;
}

s32 func_ov020_020f6d3c(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov020_020f707c;
    return stages.iter[arg3](pool, task, arg2);
}
