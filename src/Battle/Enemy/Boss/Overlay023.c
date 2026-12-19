// Boss11 (USA overlay 23). See docs/ov019-023-decomp.md for validation and matching status.
#include "Battle/Enemy/Boss/Overlay023.h"
#include <nitro/math.h>

const BinIdentifier data_ov023_020f74a0 = {3, data_ov023_020f79b4};

const BattleSpriteDesc data_ov023_020f74a8 = {&data_ov023_020f74a0, data_ov023_020f74f8, 0, 0x1A, 0};

const BattleSpriteDesc data_ov023_020f74b8 = {&data_ov023_020f74a0, data_ov023_020f74f8, 2, 0x1A, 0};

const BattleSpriteDesc data_ov023_020f74c8 = {&data_ov023_020f74a0, data_ov023_020f7518, 0, 0x19, 0xC4};

const BattleSpriteDesc data_ov023_020f74d8 = {&data_ov023_020f74a0, data_ov023_020f74f8, 3, 0x1A, 0};

const BattleSpriteDesc data_ov023_020f74e8 = {&data_ov023_020f74a0, data_ov023_020f74f8, 1, 0x1A, 0};

const BattleSpriteAnim data_ov023_020f74f8[4] = {
    {0x10, 0x12, 0x11, 0},
    {0x13, 0x15, 0x14, 0},
    {0x16, 0x18, 0x17, 0},
    {0x16, 0x18, 0x17, 1},
};

const BattleSpriteAnim data_ov023_020f7518[34] = {
    { 1,  3,  2,  0},
    { 4,  6,  5,  0},
    { 4,  6,  5,  1},
    { 4,  6,  5,  2},
    { 4,  6,  5,  3},
    { 4,  6,  5,  4},
    { 4,  6,  5,  5},
    { 7,  9,  8,  0},
    { 7,  9,  8,  1},
    { 7,  9,  8,  2},
    {10, 12, 11,  0},
    {10, 12, 11,  1},
    {10, 12, 11,  2},
    {10, 12, 11,  3},
    {10, 12, 11,  4},
    {10, 12, 11,  5},
    {10, 12, 11,  6},
    {10, 12, 11,  7},
    {10, 12, 11,  8},
    {13, 15, 14,  0},
    {13, 15, 14,  1},
    {13, 15, 14,  2},
    {13, 15, 14,  3},
    {10, 12, 11,  9},
    {10, 12, 11, 10},
    {10, 12, 11, 11},
    {10, 12, 11, 12},
    {10, 12, 11, 13},
    {13, 15, 14,  4},
    {13, 15, 14,  5},
    {13, 15, 14,  6},
    {13, 15, 14,  7},
    {13, 15, 14,  8},
    {13, 15, 14,  9},
};

// Unreferenced retail word between the animation entries and the following bounds.
const u32 data_ov023_020f7628 = 0x7C;

const u32 data_ov023_020f762c[2] = {
    0x0058FFC0,
    0x01800120,
};

const TaskStages data_ov023_020f7634 = {
    func_ov023_020f2fbc,
    func_ov023_020f3048,
    func_ov023_020f3274,
    func_ov023_020f3288,
};

const TaskHandle data_ov023_020f7644 = {data_ov023_020f79d0, func_ov023_020f329c, 0x260};

const TaskHandle data_ov023_020f7650 = {data_ov023_020f79e4, func_ov023_020f343c, 0x64};

const TaskStages data_ov023_020f765c = {
    func_ov023_020f32e4,
    func_ov023_020f335c,
    func_ov023_020f33a0,
    func_ov023_020f3428,
};

const BattleSpriteAnim data_ov023_020f766c[5] = {
    {0x1E, 0x20, 0x1F, 0},
    {0x1E, 0x20, 0x1F, 1},
    {0x1E, 0x20, 0x1F, 2},
    {0x24, 0x26, 0x25, 0},
    {0x2A, 0x2C, 0x2B, 0},
};

const TaskHandle data_ov023_020f7694 = {data_ov023_020f79f8, func_ov023_020f4544, 0x188};

const TaskStages data_ov023_020f76a0 = {
    func_ov023_020f4328,
    func_ov023_020f4458,
    func_ov023_020f44bc,
    func_ov023_020f4524,
};

const BattleSpriteAnim data_ov023_020f76b0[17] = {
    {0x18, 0x1A, 0x19, 0},
    {0x1B, 0x1D, 0x1C, 0},
    {0x1B, 0x1D, 0x1C, 4},
    {0x1B, 0x1D, 0x1C, 1},
    {0x1B, 0x1D, 0x1C, 2},
    {0x1B, 0x1D, 0x1C, 3},
    {0x21, 0x23, 0x22, 0},
    {0x21, 0x23, 0x22, 1},
    {0x21, 0x23, 0x22, 2},
    {0x27, 0x29, 0x28, 0},
    {0x27, 0x29, 0x28, 0},
    {0x2D, 0x2F, 0x2E, 0},
    {0x2D, 0x2F, 0x2E, 1},
    {0x2D, 0x2F, 0x2E, 2},
    {0x2D, 0x2F, 0x2E, 3},
    {0x2D, 0x2F, 0x2E, 4},
    {0x2D, 0x2F, 0x2E, 5},
};

const TaskHandle data_ov023_020f7738 = {data_ov023_020f7a0c, func_ov023_020f491c, 0x70};

const TaskStages data_ov023_020f7744 = {
    func_ov023_020f461c,
    func_ov023_020f4690,
    func_ov023_020f4870,
    func_ov023_020f48fc,
};

const BattleSpriteAnim data_ov023_020f7754[3] = {
    {0x14, 0x16, 0x15, 0},
    {0x14, 0x16, 0x15, 1},
    {0x14, 0x16, 0x15, 2},
};

const BinIdentifier data_ov023_020f776c = {3, data_ov023_020f7a40};

const TaskStages data_ov023_020f7774 = {
    func_ov023_020f5308,
    func_ov023_020f5410,
    func_ov023_020f550c,
    func_ov023_020f5520,
};

const BattleSpriteDesc data_ov023_020f7784 = {&data_ov023_020f776c, data_ov023_020f7794, 0, 0x13, 0x40};

const BattleSpriteAnim data_ov023_020f7794[18] = {
    {  1,   3,   2,   0},
    {  1,   3,   2,   1},
    {  4,   6,   5,   0},
    {  4,   6,   5,   1},
    {  4,   6,   5,   2},
    {  4,   6,   5,   3},
    {  4,   6,   5,   4},
    {  4,   6,   5,   5},
    {  4,   6,   5,   6},
    {  4,   6,   5,   7},
    {  4,   6,   5,   8},
    {  4,   6,   5,   9},
    {  4,   6,   5, 0xA},
    {  4,   6,   5, 0xB},
    {  4,   6,   5, 0xC},
    {  4,   6,   5,   1},
    {  7,   9,   8,   0},
    {0xA, 0xC, 0xB,   0},
};

const u32 data_ov023_020f7824[14] = {
    0x000C000A, 0x0001000B, 0x000C000A, 0x0002000B, 0x000F000D, 0x0000000E, 0x000F000D,
    0x0001000E, 0x000F000D, 0x0002000E, 0x00120010, 0x00000011, 0x00120010, 0x00010011,
};

const TaskHandle data_ov023_020f785c = {data_ov023_020f7a28, func_ov023_020f5534, 0x1DC};

const BinIdentifier data_ov023_020f7868 = {3, data_ov023_020f7a70};

const TaskHandle data_ov023_020f7870 = {data_ov023_020f7a60, func_ov023_020f5a58, 0x6C};

const TaskStages data_ov023_020f787c = {
    func_ov023_020f56ac,
    func_ov023_020f580c,
    func_ov023_020f59bc,
    func_ov023_020f5a44,
};

const BattleSpriteAnim data_ov023_020f788c[1] = {
    {1, 3, 2, 0},
};

const TaskStages data_ov023_020f7894 = {
    func_ov023_020f5fd4,
    func_ov023_020f6268,
    func_ov023_020f62dc,
    func_ov023_020f636c,
};

const BinIdentifier data_ov023_020f78a4 = {3, data_ov023_020f7aa4};

const BinIdentifier data_ov023_020f78ac = {3, data_ov023_020f7ac8};

const TaskHandle data_ov023_020f78b4 = {data_ov023_020f7a8c, func_ov023_020f63ec, 0xD8};

const u32 data_ov023_020f78c0[4] = {0x00292A1B, 0xFF900200, 0xE, 1};

const u32 data_ov023_020f78d0[2] = {
    0x00200000,
    0x00000180,
};

const u32 data_ov023_020f78d8[3] = {
    0x00000452,
    0x00000452,
    0x00000452,
};

const TaskStages data_ov023_020f78e4 = {
    func_ov023_020f6ef4,
    func_ov023_020f72a4,
    func_ov023_020f7328,
    func_ov023_020f73c0,
};

const BattleSpriteAnim data_ov023_020f78f4[2] = {
    {1, 3, 2, 0},
    {4, 6, 5, 0},
};

const BattleSpriteAnim data_ov023_020f7904[8] = {
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 2},
    {1, 3, 2, 3},
    {1, 3, 2, 4},
    {1, 3, 2, 5},
    {1, 3, 2, 6},
    {1, 3, 2, 7},
};

const BinIdentifier data_ov023_020f7944 = {3, data_ov023_020f7b08};

const BinIdentifier data_ov023_020f794c = {3, data_ov023_020f7b2c};

const BinIdentifier data_ov023_020f7954 = {3, data_ov023_020f7b50};

const BinIdentifier data_ov023_020f795c[4] = {
    {3, data_ov023_020f7bf0},
    {3, data_ov023_020f7b78},
    {3, data_ov023_020f7ba0},
    {3, data_ov023_020f7bc8},
};

const BinIdentifier data_ov023_020f797c = {3, data_ov023_020f7c18};

const u8 data_ov023_020f7984[4] = {15, 24, 6, 0};

const u8 data_ov023_020f7988[4] = {2, 1, 5, 0};

const TaskHandle data_ov023_020f798c = {data_ov023_020f7af0, func_ov023_020f7458, 0x288};

const BattleSpriteDesc* data_ov023_020f79a0[1] = {
    &data_ov023_020f74c8,
};

const BattleSpriteDesc* data_ov023_020f79a4[4] = {
    &data_ov023_020f74a8,
    &data_ov023_020f74e8,
    &data_ov023_020f74b8,
    &data_ov023_020f74d8,
};

char data_ov023_020f79b4[28] = "Apl_Mor/Grp_BtlBoss11.bin";

char data_ov023_020f79d0[20] = "Tsk_BtlBoss11_UG";

char data_ov023_020f79e4[20] = "Tsk_BtlBossDoll_Eff";

char data_ov023_020f79f8[20] = "Tsk_BtlBossDoll_RG";

char data_ov023_020f7a0c[24] = "Tsk_BtlBossPly01_Eff";

const BattleSpriteDesc* data_ov023_020f7a24[1] = {
    &data_ov023_020f7784,
};

char data_ov023_020f7a28[24] = "Tsk_BtlBossPlayer01_RG";

char data_ov023_020f7a40[32] = "Apl_Mor/Grp_BtlBossPly01.bin";

char data_ov023_020f7a60[16] = "Tsk_BtlPiranha";

char data_ov023_020f7a70[28] = "Apl_Mor/Grp_BtlPiranha.bin";

char data_ov023_020f7a8c[24] = "Task_BtlFldBoss11_RG";

char data_ov023_020f7aa4[36] = "Apl_Mor/Grp_BtlFldBoss11_RG_0.bin";

char data_ov023_020f7ac8[40] = "Apl_Mor/Grp_BtlFldBoss11_RG_Water.bin";

char data_ov023_020f7af0[24] = "Task_BtlFldBoss11_UG";

char data_ov023_020f7b08[36] = "Apl_Mor/Grp_BtlFldBoss11_UG_0.bin";

char data_ov023_020f7b2c[36] = "Apl_Mor/Grp_BtlFldBoss11_UG_1.bin";

char data_ov023_020f7b50[40] = "Apl_Mor/Grp_BtlFldBoss11_UG_Water.bin";

char data_ov023_020f7b78[40] = "Apl_Mor/Grp_BtlFldBoss11_UG_Water0.bin";

char data_ov023_020f7ba0[40] = "Apl_Mor/Grp_BtlFldBoss11_UG_Water1.bin";

char data_ov023_020f7bc8[40] = "Apl_Mor/Grp_BtlFldBoss11_UG_Water2.bin";

char data_ov023_020f7bf0[40] = "Apl_Mor/Grp_BtlFldBoss11_UG_Monitor.bin";

char data_ov023_020f7c18[72] = "Apl_Mor/Grp_BtlFldBoss11_UG_Monitor0.bin";

s32         data_ov023_020f7c60;
BtlPiranha* data_ov023_020f7c64[31];

// Nonmatching: Recovered C; instruction matching remains.
void func_ov023_020f1080(BtlBoss11UG* ug, s32* arg1, s32* arg2) {
    s16          temp_ip_2;
    s32          temp_r3;
    s32          var_r3;
    BattleActor* mainActor;

    mainActor = gBattle->player;
    *arg1     = mainActor->position.x;
    *arg2     = mainActor->position.y;
    temp_r3   = *arg1;
    if ((s32)(mainActor->position.x) < (s32)ug->actor.position.x) {
        var_r3 = temp_r3 - 0x28000;
    } else {
        var_r3 = temp_r3 + 0x28000;
    }
    *arg1     = var_r3;
    temp_ip_2 = ug->actor.radius;
    BtlStage_ClampToFloor((void*)arg1, (void*)arg2, temp_ip_2 << 0xC, ((temp_ip_2 / 2)) << 0xC);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov023_020f10e8(BtlBoss11UG* ug, s32* arg1, s32* arg2) {
    s16          temp_r3;
    BattleStage* camera;

    camera  = &gBattle->stages[0];
    *arg1   = RNG_Next(((s32)gBattle->stages[0].width >> 0xC) + 1) << 0xC;
    *arg2   = RNG_Next(((s32)(camera->height) >> 0xC) + 1) << 0xC;
    temp_r3 = ug->actor.radius;
    BtlStage_ClampToFloor((void*)arg1, (void*)arg2, temp_r3 << 0xC, ((temp_r3 / 2)) << 0xC);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov023_020f1160(BtlBoss11UG* ug) {
    s32 temp_r2;

    if (ug->unk_25C != 0) {
        return;
    }
    temp_r2 = gBattle->bossMaxHp * 3;
    if ((s32)(gBattle->bossDamageByPartner + gBattle->bossDamageByPlayer) <
        (s32)((s32)(temp_r2 + ((u32)(temp_r2 >> 1) >> 0x1E)) >> 2))
    {
        return;
    }
    ug->unk_25C = 1;
    BtlEnmAi_PlaySe((void*)ug, 0x4D2);
}

void func_ov023_020f11bc(BtlBoss11UG* ug, void (*arg1)(BtlBoss11UG*)) {
    BtlEnmMgr_ResetNoise((void*)ug);
    ug->unk_200 = arg1;
    ug->unk_1FC = 0;
    ug->unk_1F8 = 0;
}

void func_ov023_020f11e4(BtlBoss11UG* ug) {
    if (BtlEnmAi_UpdateEntrance((void*)ug) != 0) {
        return;
    }
    func_ov023_020f11bc((void*)ug, func_ov023_020f13dc);
}

void func_ov023_020f120c(BtlBoss11UG* ug) {
    s32          temp_r0;
    s32          temp_r1;
    s32          temp_r6;
    s32          var_r0;
    s32          var_r0_2;
    s32          var_r0_3;
    BattleActor* mainActor;

    temp_r1   = gBattle->stages[0].width;
    mainActor = gBattle->player;
    temp_r0   = temp_r1 + ((u32)temp_r1 >> 0x1F);
    var_r0    = ug->actor.position.x - (temp_r0 >> 1);
    if (var_r0 < 0) {
        var_r0 = 0 - var_r0;
    }
    temp_r6 = FX_Divide(var_r0, temp_r0 >> 1) * 0x64;
    if ((s32)RNG_Next(0x64U) < (s32)(temp_r6 >> 0xC)) {
        if (RNG_Next(2U) != 0) {
            func_ov023_020f11bc((void*)ug, func_ov023_020f1c18);
        } else {
            func_ov023_020f11bc((void*)ug, func_ov023_020f1e8c);
        }
    } else if ((EasyTask_ValidateTaskId(&gBattle->mainPool, &ug->shotTaskIds[0]) != 0) ||
               (EasyTask_ValidateTaskId(&gBattle->mainPool, &ug->shotTaskIds[1]) != 0))
    {
        func_ov023_020f11bc((void*)ug, func_ov023_020f21d8);
    } else if (RNG_Next(2U) != 0) {
        func_ov023_020f11bc((void*)ug, func_ov023_020f21d8);
    } else {
        func_ov023_020f11bc((void*)ug, func_ov023_020f2534);
    }
    if (RNG_Next(2U) == 0) {
        return;
    }
    var_r0_2 = ug->actor.position.x - mainActor->position.x;
    if (var_r0_2 < 0) {
        var_r0_2 = 0 - var_r0_2;
    }
    if (var_r0_2 >= 0x80000) {
        return;
    }
    var_r0_3 = ug->actor.position.y - mainActor->position.y;
    if (var_r0_3 < 0) {
        var_r0_3 = 0 - var_r0_3;
    }
    if (var_r0_3 < 0x20000) {
        func_ov023_020f11bc((void*)ug, func_ov023_020f2818);
        return;
    }
    func_ov023_020f11bc((void*)ug, func_ov023_020f2b28);
}

void func_ov023_020f1370(BtlBoss11UG* ug) {
    s32* temp_r1;

    if ((s32)RNG_Next(0x64U) < 0x46) {
        temp_r1 = &ug->unk_220;
        if (RNG_Next(2U) != 0) {
            func_ov023_020f1080((void*)ug, (void*)temp_r1, (void*)&ug->unk_224);
        } else {
            func_ov023_020f10e8((void*)ug, (void*)temp_r1, (void*)&ug->unk_224);
        }
        func_ov023_020f11bc((void*)ug, func_ov023_020f14d4);
        return;
    }
    func_ov023_020f11bc((void*)ug, func_ov023_020f146c);
}

void func_ov023_020f13dc(BtlBoss11UG* ug) {
    s16 temp_r2;

    if (ug->unk_1F8 == 0) {
        BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0U, 0);
        ug->unk_1FA = BtlEnmAi_RollIdleTime((void*)ug);
    }
    temp_r2 = ug->unk_1F8;
    if ((s32)temp_r2 > (s32)(ug->unk_1FA)) {
        if ((BtlEnmAi_RollAttack((void*)ug) != 0) && (BtlEnmAi_ClaimMainAttackSlot((s32)ug) != 0)) {
            func_ov023_020f120c((void*)ug);
            return;
        }
        func_ov023_020f1370((void*)ug);
        return;
    }
    ug->unk_1F8 = (s16)(temp_r2 + 1);
}

void func_ov023_020f146c(BtlBoss11UG* ug) {
    if (ug->unk_1F8 == 0) {
        BtlEnmAi_PlaySe((void*)ug, 0x30D);
    }
    if (BtlEnmMgr_UpdateDash((void*)ug, 1, 0x4000, 0x800) == 0) {
        func_ov023_020f11bc((void*)ug, func_ov023_020f13dc);
        return;
    }
    ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov023_020f14d4(BtlBoss11UG* ug) {
    BattleSprite* temp_r0_5;
    BattleSprite* temp_r0_6;
    s16           temp_r0_2;
    s16           temp_r3;
    s32           temp_r0;
    s32           temp_r0_3;
    s32           temp_r0_4;
    s32           var_r0;
    u16           temp_r3_2;
    u32           temp_r1;
    BattleStage*  camera;

    temp_r3 = ug->unk_1FC;
    camera  = &gBattle->stages[0];
    switch (temp_r3) {
        case 0:
            if (ug->unk_1F8 == 0) {
                BtlEnmAi_FacePlayer((void*)ug);
                temp_r0 = ug->actor.isFlipped;
                if ((s32)ug->actor.position.x < (s32)(ug->unk_220)) {
                    if (temp_r0 == 0) {
                        BtlSprite_SetAnimFromTable((void*)&ug->sprite, 4U, 1);
                    } else {
                        BtlSprite_SetAnimFromTable((void*)&ug->sprite, 1U, 1);
                    }
                } else if (temp_r0 == 0) {
                    BtlSprite_SetAnimFromTable((void*)&ug->sprite, 1U, 1);
                } else {
                    BtlSprite_SetAnimFromTable((void*)&ug->sprite, 4U, 1);
                }
                ug->unk_214  = (s32)ug->actor.position.x;
                ug->unk_218  = (s32)ug->actor.position.y;
                ug->unk_1FA  = 0x3C;
                ug->unk_22C  = 0x30000;
                ug->arcAngle = 0;
                BtlEnmAi_PlaySe((void*)ug, 0x30D);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) != 0) {
                ug->unk_1F8 = 0;
                ug->unk_1FC = (s16)(ug->unk_1FC + 1);
                return;
            }
            ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
            return;
        case 1:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 2U, 0);
                ug->unk_1F8 = (s16)(ug->unk_1FA);
            }
            temp_r0_2 = ug->unk_1F8;
            if ((s32)temp_r0_2 > 0) {
                func_020265d4(&ug->actor.position.x, ug->unk_220, (u16)temp_r0_2);
                func_020265d4(&ug->arcPhase, 0x5B00, (u16)(ug->unk_1F8));
                temp_r1   = *(u32*)&camera->height;
                temp_r0_3 = ug->unk_218;
                temp_r3_2 = ug->arcAngle;
                if (temp_r0_3 < (s32)((s32)(temp_r1 + (temp_r1 >> 0x1F)) >> 1)) {
                    var_r0 = temp_r0_3 + (FX_SinIdx(temp_r3_2) * 0x30);
                } else {
                    var_r0 = temp_r0_3 - (FX_SinIdx(temp_r3_2) * 0x30);
                }
                ug->actor.position.y = var_r0;
                ug->unk_1F8          = (s16)(ug->unk_1F8 - 1);
            }
            BtlEnmAi_FacePlayer((void*)ug);
            temp_r0_4 = ug->actor.isFlipped;
            if ((s32)ug->actor.position.x < (s32)(ug->unk_220)) {
                temp_r0_5 = (void*)&ug->sprite;
                if (temp_r0_4 == 0) {
                    BtlSprite_SetAnimFromTable((void*)temp_r0_5, 5U, 0);
                } else {
                    BtlSprite_SetAnimFromTable((void*)temp_r0_5, 2U, 0);
                }
            } else {
                temp_r0_6 = (void*)&ug->sprite;
                if (temp_r0_4 == 0) {
                    BtlSprite_SetAnimFromTable((void*)temp_r0_6, 2U, 0);
                } else {
                    BtlSprite_SetAnimFromTable((void*)temp_r0_6, 5U, 0);
                }
            }
            if ((s32)(ug->unk_1F8) > 0) {
                return;
            }
            ug->unk_1F8 = 0;
            ug->unk_1FC = (s16)(ug->unk_1FC + 1);
            return;
        case 2:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, (u16)(ug->sprite.animTableIndex + 1), 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) != 0) {
                func_ov023_020f11bc((void*)ug, func_ov023_020f13dc);
                return;
            }
            ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
            return;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov023_020f17c4(BtlBoss11UG* ug) {
    s16          temp_r1_3;
    s16          temp_r2;
    s32          temp_r0;
    s32          temp_r0_2;
    s32          temp_r0_3;
    s32          temp_r1;
    s32          temp_r2_2;
    s32          var_ge;
    s32          var_r0;
    s32          var_r0_2;
    s32          var_r5;
    s32          var_r7;
    u32          temp_r1_2;
    u32          temp_r2_3;
    BattleActor* mainActor;

    temp_r2   = ug->unk_1FC;
    mainActor = gBattle->player;
    switch (temp_r2) {
        default:
            return;
        case 0:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 1U, 1);
                BtlEnmAi_FacePlayer((void*)ug);
                BtlEnmAi_PlaySe((void*)ug, 0x30D);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) != 0) {
                ug->unk_1F8 = 0;
                ug->unk_1FC = (s16)(ug->unk_1FC + 1);
                return;
            }
            ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
            return;
        case 1:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 2U, 0);
            }
            BtlEnmAi_FacePlayer((void*)ug);
            ug->unk_220 = (s32)(mainActor->position.x);
            ug->unk_224 = (s32)(mainActor->position.y);
            ug->unk_228 = 0;
            temp_r0     = ug->unk_220;
            if ((s32)ug->actor.position.x < (s32)(mainActor->position.x)) {
                var_r0 = temp_r0 - 0x28000;
            } else {
                var_r0 = temp_r0 + 0x28000;
            }
            ug->unk_220 = var_r0;
            var_r7      = ug->actor.position.x - ug->unk_220;
            if (var_r7 < 0) {
                var_r7 = 0 - var_r7;
            }
            var_r5 = ug->actor.position.y - ug->unk_224;
            if (var_r5 < 0) {
                var_r5 = 0 - var_r5;
            }
            temp_r0_2   = FX_Divide(var_r7, var_r7 + var_r5);
            temp_r2_2   = ug->unk_258;
            temp_r2_3   = (temp_r2_2 * temp_r0_2) + 0x800;
            ug->unk_208 = (s32)(FX_Mul(temp_r2_2, temp_r0_2));
            temp_r0_3   = FX_Divide(var_r5, var_r7 + var_r5);
            temp_r1     = ug->unk_258;
            temp_r1_2   = (temp_r1 * temp_r0_3) + 0x800;
            ug->unk_20C = (s32)(FX_Mul(temp_r1, temp_r0_3));
            if ((s32)(ug->unk_220) < (s32)ug->actor.position.x) {
                ug->unk_208 = (s32)(0 - ug->unk_208);
            }
            if ((s32)(ug->unk_224) < (s32)ug->actor.position.y) {
                ug->unk_20C = (s32)(0 - ug->unk_20C);
            }
            ug->actor.position.x += ug->unk_208;
            ug->actor.position.y += ug->unk_20C;
            var_r0_2 = ug->actor.position.x - mainActor->position.x;
            if (var_r0_2 < 0) {
                var_r0_2 = 0 - var_r0_2;
            }
            var_ge = var_r0_2 >= 0x50000;
            if (var_r0_2 < 0x50000) {
                var_ge = var_r5 >= (s32)(ug->unk_258);
            }
            if (!var_ge) {
                ug->unk_1F8 = 0;
                ug->unk_1FC = (s16)(ug->unk_1FC + 1);
                return;
            }
            temp_r1_3 = ug->unk_1F8;
            if ((s32)temp_r1_3 <= 0x12C) {
                ug->unk_1F8 = (s16)(temp_r1_3 + 1);
                return;
            }
            ug->unk_1F8 = 0;
            ug->unk_1FC = (s16)(ug->unk_1FC + 2);
            return;
        case 2:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 3U, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) != 0) {
                BtlEnmAi_FacePlayer((void*)ug);
                func_ov023_020f11bc((void*)ug, func_ov023_020f2818);
                return;
            }
            ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
            return;
        case 3:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 3U, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) != 0) {
                BtlEnmAi_FacePlayer((void*)ug);
                func_ov023_020f11bc((void*)ug, func_ov023_020f13dc);
                return;
            }
            ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
            return;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov023_020f1aac(BtlBoss11UG* ug) {
    BattleEnemyShotRootLaserArgs generator;
    BattleEnemyShotSource        shot0;
    BattleEnemyShotSource        shot1;

    s16          temp_lr;
    BattleStage* camera;

    camera = &gBattle->stages[0];
    func_ov003_020cc834(&shot1, (void*)&(ug->actor), data_ov023_020f79a4[0], 0x113);
    func_ov003_020cc834(&shot0, (void*)&(ug->actor), NULL, 0x113);
    if (ug->actor.isFlipped != 0) {
        shot1.core.position.x += 0x24000;
    } else {
        shot1.core.position.x -= 0x24000;
    }
    shot1.core.position.z -= 0x33000;
    if (ug->actor.isFlipped != 0) {
        shot0.core.position.x += 0x24000;
    } else {
        shot0.core.position.x -= 0x24000;
    }
    shot0.core.position.z -= 0x33000;
    shot0.animationMode      = 1;
    shot1.sound              = 0x311;
    generator.source         = &shot1;
    generator.ownerAnimation = 1;
    generator.childSource    = &shot0;
    generator.childAnimation = 2;
    generator.kind           = 0;
    generator.spacing        = 8;
    generator.animation      = -1;
    temp_lr                  = (s16)(u16)((s32)((s32)(camera->width) >> 0xC) / 8);
    generator.horizontalMin  = temp_lr;
    generator.horizontalMax  = temp_lr;
    generator.verticalMin    = 1;
    generator.verticalMax    = 1;
    generator.speed          = 0x5000;
    generator.delay          = 0;
    generator.length         = 5;
    generator.override       = 0;
    generator.sound          = 0x30E;
    generator.sound2         = 0x56C;
    func_ov003_020d1538(&generator);
}

void func_ov023_020f1c18(BtlBoss11UG* ug) {

    switch (ug->unk_1FC) {
        case 0:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0xCU, 1);
                BtlEnmAi_FacePlayer((void*)ug);
            }
            if (ug->unk_1F8 == 0x10) {
                BtlEnmAi_PlaySe((void*)ug, 0x4C9);
            }
            if (ug->unk_1F8 == 0x24) {
                BtlEnmAi_PlaySe((void*)ug, 0x30E);
                BtlEnmAi_PlaySe((void*)ug, 0x310);
                func_ov023_020f1aac((void*)ug);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) != 0) {
                ug->unk_1F8 = 0;
                ug->unk_1FC = (s16)(ug->unk_1FC + 1);
                return;
            }
            ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
            return;
        case 1:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0xDU, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) != 0) {
                func_ov023_020f11bc((void*)ug, func_ov023_020f13dc);
                return;
            }
            ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
            return;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov023_020f1d44(BtlBoss11UG* ug, s16 arg1, u16 arg2) {
    BattleEnemyShotRootLaserArgs generator;
    BattleEnemyShotSource        shot0;
    BattleEnemyShotSource        shot1;

    func_ov003_020cc834(&shot1, (void*)&(ug->actor), data_ov023_020f79a4[0], 0x113);
    func_ov003_020cc834(&shot0, (void*)&(ug->actor), data_ov023_020f79a4[0], 0x113);
    if (ug->actor.isFlipped != 0) {
        shot1.core.position.x += 0x24000;
    } else {
        shot1.core.position.x -= 0x24000;
    }
    shot1.core.position.z -= 0x33000;
    if (ug->actor.isFlipped != 0) {
        shot0.core.position.x += 0x24000;
    } else {
        shot0.core.position.x -= 0x24000;
    }
    shot0.core.position.z -= 0x33000;
    shot1.sound              = 0x311;
    shot0.sound              = 0x30F;
    generator.source         = &shot1;
    generator.childSource    = &shot0;
    generator.childAnimation = 2;
    shot0.animationMode      = 1;
    generator.ownerAnimation = 1;
    generator.kind           = 0;
    generator.animation      = 3;
    generator.spacing        = 8;
    generator.horizontalMin  = 5;
    generator.horizontalMax  = 8;
    generator.verticalMin    = 4;
    generator.verticalMax    = 9;
    generator.speed          = 0x5000;
    generator.delay          = arg1;
    generator.length         = 5;
    generator.override       = arg2;
    generator.sound          = 0x56C;
    generator.sound2         = 0x310;
    func_ov003_020d1538(&generator);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov023_020f1e8c(BtlBoss11UG* ug) {
    s16 temp_r2_2;
    u8  temp_r2;

    switch (ug->unk_1FC) {
        default:
            return;
        case 0:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0xAU, 1);
                BtlEnmAi_FacePlayer((void*)ug);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) != 0) {
                ug->unk_1F8 = 0;
                ug->unk_1FC = (s16)(ug->unk_1FC + 1);
                return;
            }
            ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
            return;
        case 1:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0xBU, 0);
                temp_r2     = RNG_Next(2U) + 1;
                ug->unk_255 = temp_r2;
                ug->unk_1FA = (s16)(u8)(temp_r2 * 0x22);
                if (data_ov023_020f7c60 != 0) {
                    func_ov023_020f1d44((void*)ug, ug->unk_256, (u16)(s16)(ug->unk_255 - 1));
                } else {
                    func_ov023_020f1d44((void*)ug, ug->unk_1FA + 0x24, (u16)(s16)(ug->unk_255 - 1));
                }
            }
            if ((ug->unk_255 == 2) && (ug->unk_1F8 == 0x22)) {
                if (data_ov023_020f7c60 != 0) {
                    func_ov023_020f1d44((void*)ug, ug->unk_256, 2U);
                } else {
                    func_ov023_020f1d44((void*)ug, 0x46, 2U);
                }
            }
            temp_r2_2 = ug->unk_1F8;
            if ((s32)temp_r2_2 <= (s32)(ug->unk_1FA)) {
                ug->unk_1F8 = (s16)(temp_r2_2 + 1);
                return;
            }
            ug->unk_1F8 = 0;
            ug->unk_1FC = (s16)(ug->unk_1FC + 1);
            return;
        case 2:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0xCU, 1);
            }
            if (ug->unk_1F8 == 0x10) {
                BtlEnmAi_PlaySe((void*)ug, 0x4C9);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) != 0) {
                ug->unk_1F8 = 0;
                ug->unk_1FC = (s16)(ug->unk_1FC + 1);
                return;
            }
            ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
            return;
        case 3:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0xDU, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) != 0) {
                if (data_ov023_020f7c60 != 0) {
                    ug->unk_258 = 0x8000;
                    func_ov023_020f11bc((void*)ug, func_ov023_020f17c4);
                    return;
                }
                func_ov023_020f11bc((void*)ug, func_ov023_020f13dc);
                return;
            }
            ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
            return;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov023_020f213c(BtlBoss11UG* ug, const Vec* position) {
    BattleEnemyShotSource shot;

    func_ov003_020cc834(&shot, (void*)&(ug->actor), data_ov023_020f79a4[1], 0x114);
    shot.core.timer = 0x12C;
    shot.core.flags |= 0x44;
    shot.core.position.x = position->x;
    shot.core.position.y = position->y;
    shot.core.position.z = position->z;
    shot.sound           = 0x30C;
    func_ov003_020d33f0(&shot, 0x2000, 0, 0xE00, 4, 0xA, 6, 0xC00);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov023_020f21d8(BtlBoss11UG* ug) {
    Vec position;

    s16 temp_r2;
    s16 temp_r2_2;
    s16 var_r1;
    s32 temp_r0_2;
    u32 temp_r1_2;
    u8  temp_r0;

    switch (ug->unk_1FC) {
        default:
            return;
        case 0:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0xEU, 1);
                if (data_ov023_020f7c60 != 0) {
                    temp_r0   = ug->unk_254;
                    temp_r1_2 = temp_r0 >> 0x1F;
                    if ((temp_r1_2 + Overlay023_RotateRight((temp_r0 << 0x1F) - temp_r1_2, 0x1F)) != 0) {
                        BtlEnmAi_TurnAround((void*)ug);
                    }
                } else {
                    BtlEnmAi_FacePlayer((void*)ug);
                }
                BtlEnmAi_PlaySe((void*)ug, 0x30B);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) != 0) {
                ug->unk_1F8 = 0;
                ug->unk_1FC = (s16)(ug->unk_1FC + 1);
                return;
            }
            ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
            return;
        case 1:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0xFU, 1);
                ug->unk_1FA = 0xA;
            }
            temp_r2 = ug->unk_1F8;
            if ((s32)temp_r2 <= (s32)(ug->unk_1FA)) {
                ug->unk_1F8 = (s16)(temp_r2 + 1);
                return;
            }
            ug->unk_1F8 = 0;
            ug->unk_1FC = (s16)(ug->unk_1FC + 1);
            return;
        case 2:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0x10U, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) != 0) {
                ug->unk_1F8 = 0;
                ug->unk_1FC = (s16)(ug->unk_1FC + 1);
                return;
            }
            ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
            return;
        case 3:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0x11U, 0);
                if (data_ov023_020f7c60 != 0) {
                    var_r1 = 6;
                } else {
                    var_r1 = 0x32;
                }
                ug->unk_1FA = var_r1;
                temp_r0_2   = ug->actor.position.x;
                if (ug->actor.isFlipped == 0) {
                    position.x = temp_r0_2 - 0x30000;
                } else {
                    position.x = temp_r0_2 + 0x30000;
                }
                position.z = -0x30000;
                position.y = ug->actor.position.y;
                if (data_ov023_020f7c60 != 0) {
                    ug->shotPositions[ug->unk_254] = position;
                    ug->unk_254                    = (u8)(ug->unk_254 + 1);
                } else {
                    func_ov023_020f213c((void*)ug, &position);
                }
                if (SndMgr_IsSEPlaying(SEIDX_KITA_BTL_ATCM03) == 0) {
                    BtlEnmAi_PlaySe((void*)ug, 0x4CA);
                }
            }
            temp_r2_2 = ug->unk_1F8;
            if ((s32)temp_r2_2 <= (s32)(ug->unk_1FA)) {
                ug->unk_1F8 = (s16)(temp_r2_2 + 1);
                return;
            }
            ug->unk_1F8 = 0;
            ug->unk_1FC = (s16)(ug->unk_1FC + 1);
            return;
        case 4:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0x12U, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) != 0) {
                if (data_ov023_020f7c60 != 0) {
                    if ((u32)(ug->unk_254) < 2U) {
                        func_ov023_020f11bc((void*)ug, func_ov023_020f21d8);
                        return;
                    }
                    ug->unk_258 = 0x6000;
                    func_ov023_020f11bc((void*)ug, func_ov023_020f17c4);
                    return;
                }
                func_ov023_020f11bc((void*)ug, func_ov023_020f13dc);
                return;
            }
            ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
            return;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov023_020f2534(BtlBoss11UG* ug) {
    BattleEnemyShotSource shot0;
    BattleEnemyShotSource shot1;

    s16 temp_r2;

    switch (ug->unk_1FC) {
        default:
            return;
        case 0:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0x13U, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) != 0) {
                ug->unk_1F8 = 0;
                ug->unk_1FC = (s16)(ug->unk_1FC + 1);
                return;
            }
            ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
            return;
        case 1:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0x14U, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) != 0) {
                ug->unk_1F8 = 0;
                ug->unk_1FC = (s16)(ug->unk_1FC + 1);
                return;
            }
            ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
            return;
        case 2:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0x15U, 0);
                ug->unk_1FA = 0x3C;
                func_ov003_020cc834(&shot1, (void*)&(ug->actor), data_ov023_020f79a4[2], 0x115);
                shot1.core.position.z -= 0x20000;
                shot1.sound = 0x305;
                shot1.core.flags &= ~1;
                func_ov003_020cc834(&shot0, (void*)&(ug->actor), data_ov023_020f79a4[3], 0x115);
                shot0.animation = 1;
                shot0.core.flags |= 0x44;
                shot0.core.timer = 0x12C;
                shot0.sound      = 0x306;
                ug->shotTaskIds[0] =
                    func_ov003_020cec78(&shot1, 0, 0x3000, 0xFB, &shot0, 0x4000, 0xE00, 0x1800, 0x19, 0x258, 0x1000);
                ug->shotTaskIds[1] =
                    func_ov003_020cec78(&shot1, 0x8000, 0x3000, 0xFB, &shot0, 0xC000, 0xF1FF, 0x1800, 0x19, 0x258, 0x1000);
                BtlEnmAi_PlaySe((void*)ug, 0x4CB);
            }
            temp_r2 = ug->unk_1F8;
            if ((s32)temp_r2 <= (s32)(ug->unk_1FA)) {
                ug->unk_1F8 = (s16)(temp_r2 + 1);
                return;
            }
            ug->unk_1F8 = 0;
            ug->unk_1FC = (s16)(ug->unk_1FC + 1);
            return;
        case 3:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0x16U, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) != 0) {
                func_ov023_020f11bc((void*)ug, func_ov023_020f13dc);
                return;
            }
            ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
            return;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov023_020f2818(BtlBoss11UG* ug) {
    s16 temp_r2;
    s16 temp_r2_2;

    switch (ug->unk_1FC) {
        default:
            return;
        case 0:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0x1CU, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) != 0) {
                ug->unk_1F8 = 0;
                ug->unk_1FC = (s16)(ug->unk_1FC + 1);
                return;
            }
            ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
            return;
        case 1:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0x1DU, 1);
                BtlEnmAi_PlaySe((void*)ug, 0x4CC);
                ug->unk_1FA = 0x1E;
            }
            temp_r2 = ug->unk_1F8;
            if ((s32)temp_r2 <= (s32)(ug->unk_1FA)) {
                ug->unk_1F8 = (s16)(temp_r2 + 1);
                return;
            }
            ug->unk_1F8 = 0;
            ug->unk_1FC = (s16)(ug->unk_1FC + 1);
            return;
        case 2:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0x1EU, 1);
                BtlEnmAi_PlaySe((void*)ug, 0x307);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) != 0) {
                ug->unk_1F8 = 0;
                ug->unk_1FC = (s16)(ug->unk_1FC + 1);
                return;
            }
            ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
            return;
        case 3:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0x1FU, 1);
            }
            if (ug->unk_1F8 == 0xE) {
                BtlEnmAi_PlaySe((void*)ug, 0x308);
            }
            if (ug->unk_1F8 == 0x1A) {
                if (ug->actor.isFlipped == 0) {
                    BtlEnmAi_AttackAt(0x116U, (void*)ug, ug->actor.position.x - 0x38000, ug->actor.position.y,
                                      ug->actor.position.z);
                } else {
                    BtlEnmAi_AttackAt(0x116U, (void*)ug, ug->actor.position.x + 0x38000, ug->actor.position.y,
                                      ug->actor.position.z);
                }
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) != 0) {
                ug->unk_1F8 = 0;
                ug->unk_1FC = (s16)(ug->unk_1FC + 1);
                return;
            }
            ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
            return;
        case 4:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0x20U, 1);
                ug->unk_1FA = 0;
            }
            temp_r2_2 = ug->unk_1F8;
            if ((s32)temp_r2_2 <= (s32)(ug->unk_1FA)) {
                ug->unk_1F8 = (s16)(temp_r2_2 + 1);
                return;
            }
            ug->unk_1F8 = 0;
            ug->unk_1FC = (s16)(ug->unk_1FC + 1);
            return;
        case 5:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0x21U, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) != 0) {
                func_ov023_020f11bc((void*)ug, func_ov023_020f13dc);
                return;
            }
            ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
            return;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov023_020f2b28(BtlBoss11UG* ug) {
    s16          temp_r2;
    s16          temp_r2_2;
    s32          temp_r0_2;
    s32          temp_r5_2;
    s32          var_r0;
    u32          temp_r0;
    u32          temp_r2_3;
    BattleStage* camera;

    temp_r2 = ug->unk_1FC;
    camera  = &gBattle->stages[0];
    switch (temp_r2) {
        default:
            return;
        case 0:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0x17U, 1);
                BtlEnmAi_PlaySe((void*)ug, 0x4CD);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) != 0) {
                ug->unk_1F8 = 0;
                ug->unk_1FC = (s16)(ug->unk_1FC + 1);
                return;
            }
            ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
            return;
        case 1:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0x18U, 0);
                ug->unk_1FA = 0x1E;
                BtlEnmAi_PlaySe((void*)ug, 0x309);
            }
            temp_r2_2 = ug->unk_1F8;
            if ((s32)temp_r2_2 <= (s32)(ug->unk_1FA)) {
                ug->unk_1F8 = (s16)(temp_r2_2 + 1);
                return;
            }
            ug->unk_1F8 = 0;
            ug->unk_1FC = (s16)(ug->unk_1FC + 1);
            return;
        case 2:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0x19U, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) != 0) {
                ug->unk_1F8 = 0;
                ug->unk_1FC = (s16)(ug->unk_1FC + 1);
                return;
            }
            ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
            return;
        case 3:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0x1AU, 1);
            }
            if (ug->unk_1F8 == 6) {
                temp_r2_3 = gBattle->flags;
                if (temp_r2_3 & 0x20000) {
                    SndMgr_StopPlayingSE(SEIDX_KITA_BTL_FB07);
                    func_ov023_020f11bc((void*)ug, func_ov023_020f13dc);
                } else {
                    gBattle->flags = temp_r2_3 | 0x40;
                    gBattle->flags |= 0x20000;
                    data_ov023_020f7c60 = 1;
                    ug->unk_256         = 0x270F;
                    BtlEnmAi_PlaySe((void*)ug, 0x30A);
                }
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) != 0) {
                ug->unk_1F8 = 0;
                ug->unk_1FC = (s16)(ug->unk_1FC + 1);
                return;
            }
            ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
            return;
        case 4:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0x1BU, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) != 0) {
                temp_r0   = *(u32*)&camera->width;
                temp_r0_2 = temp_r0 + (temp_r0 >> 0x1F);
                var_r0    = ug->actor.position.x - (temp_r0_2 >> 1);
                if (var_r0 < 0) {
                    var_r0 = 0 - var_r0;
                }
                temp_r5_2 = FX_Divide(var_r0, temp_r0_2 >> 1) * 0x64;
                if ((s32)RNG_Next(0x64U) < (s32)(temp_r5_2 >> 0xC)) {
                    ug->unk_256 = 0xB4;
                    func_ov023_020f11bc((void*)ug, func_ov023_020f1e8c);
                    return;
                }
                ug->unk_256        = 0xEA;
                *(s8*)&ug->unk_254 = 0;
                func_ov023_020f11bc((void*)ug, func_ov023_020f21d8);
                return;
            }
            ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
            return;
    }
}

void func_ov023_020f2e3c(BtlBoss11UG* ug) {
    if (BtlEnmAi_UpdateLaunchLong((void*)ug, 7U) != 0) {
        return;
    }
    func_ov023_020f11bc((void*)ug, func_ov023_020f13dc);
}

void func_ov023_020f2e68(BtlBoss11UG* ug) {
    if (BtlEnmAi_UpdateMainDefeat((void*)ug) == 0) {
        ug->unk_204 = 0;
    }
}

void func_ov023_020f2e84(BtlBoss11UG* ug) {
    if (BtlEnmAi_UpdateSpecialWait((void*)ug, 0, 0) != 0) {
        return;
    }
    func_ov023_020f11bc((void*)ug, func_ov023_020f13dc);
}

void func_ov023_020f2eb4(void) {
    BattleStage* camera;

    camera = &gBattle->stages[0];
    BtlStage_SetFieldRect(0, 0x50, 0x174, 0x1C0, 0x1F0);
    camera->viewTop  = FX_Atan2Idx(0, camera->width);
    camera->floorTop = 0;
    camera->shakeX   = -0x40000;
}

void func_ov023_020f2f14(void) {
    BattleStage* camera;

    camera = &gBattle->stages[1];
    BtlStage_SetFieldRect(1, 0x70, 0x1A8, 0x190, 0x200);
    camera->shakeX = 0;
}

void func_ov023_020f2f5c(void) {
    gBattle->stages[0].flags = 0;
    gBattle->stages[1].flags = 0;
    func_ov023_020f2eb4();
    func_ov023_020f2f14();
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov023_020f2f94(BtlBoss11UG* ug) {
    s8 var_r4;

    var_r4 = 0;
    do {
        func_ov023_020f5aa0((s32)ug, var_r4);
        var_r4 += 1;
    } while ((s32)var_r4 < 0x1E);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov023_020f2fbc(TaskPool* pool, Task* task, void* args) {
    BtlBoss11UG* ug;

    ug = task->data;
    MI_CpuSet((void*)ug, 0U, 0x260U);
    func_ov023_020f2f5c();
    BtlEnmMgr_InitActor((void*)ug, (void*)args);
    BtlEnmAi_LoadMainSprite((void*)ug);
    BtlEnmAi_FacePlayer((void*)ug);
    BtlEnmMgr_LinkWithGroup((void*)ug, 0x3B);
    func_ov003_020c2b5c((void*)ug);
    ug->unk_204         = 1;
    data_ov023_020f7c60 = 0;
    func_ov023_020f2f94((void*)((BattleActor*)ug));
    func_ov023_020f11bc((void*)((BattleActor*)ug), func_ov023_020f11e4);
    return 1;
}

s32 func_ov023_020f3048(TaskPool* pool, Task* task, void* args) {
    BtlBoss11UGCallback temp_r1;
    s16                 temp_r1_2;
    s32                 var_r5;
    u32                 temp_r0;
    BtlBoss11UG*        ug;

    ug      = task->data;
    temp_r0 = (u32)CombatActor_PopPendingCommand((void*)&ug->actor);
    switch (temp_r0) {
        default:
            break;
        case 1:
            if ((SndMgr_IsSEPlaying(SEIDX_KITA_BTL_DMG01) == 0) && (SndMgr_IsSEPlaying(SEIDX_KITA_BTL_DMG02) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_KITA_BTL_DMG_L01) == 0) && (SndMgr_IsSEPlaying(SEIDX_KITA_BTL_DMG_L02) == 0))
            {
                if (RNG_Next(2U) != 0) {
                    BtlEnmAi_PlaySe((void*)ug, 0x4CE);
                } else {
                    BtlEnmAi_PlaySe((void*)ug, 0x4CF);
                }
            }
            break;
        case 2:
            func_ov023_020f11bc((void*)&ug->actor, func_ov023_020f2e3c);
            if ((SndMgr_IsSEPlaying(SEIDX_KITA_BTL_DMG01) == 0) && (SndMgr_IsSEPlaying(SEIDX_KITA_BTL_DMG02) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_KITA_BTL_DMG_L01) == 0) && (SndMgr_IsSEPlaying(SEIDX_KITA_BTL_DMG_L02) == 0))
            {
                if (RNG_Next(2U) != 0) {
                    BtlEnmAi_PlaySe((void*)ug, 0x4D0);
                } else {
                    BtlEnmAi_PlaySe((void*)ug, 0x4D1);
                }
            }
            break;
        case 3:
            BtlCollision_SetDisabled((void*)&ug->collider, 1);
            func_ov023_020f11bc((void*)&ug->actor, func_ov023_020f2e68);
            break;
        case 6:
            func_ov023_020f11bc((void*)&ug->actor, func_ov023_020f2e84);
            break;
    }
    temp_r1 = ug->unk_200;
    if (temp_r1 != NULL) {
        temp_r1(ug);
    }
    temp_r1_2 = ug->unk_256;
    if ((s32)temp_r1_2 > 0) {
        ug->unk_256 = (s16)(temp_r1_2 - 1);
        if (ug->unk_256 == 0) {
            var_r5 = 0;
            if ((s32)(ug->unk_254) > 0) {
                do {
                    func_ov023_020f213c(ug, &ug->shotPositions[var_r5]);
                    var_r5 += 1;
                } while (var_r5 < (s32)(ug->unk_254));
            }
            ug->unk_254         = 0U;
            data_ov023_020f7c60 = 0;
            gBattle->flags &= ~0x40;
            gBattle->flags &= ~0x20000;
        }
    }
    func_ov023_020f1160((void*)&ug->actor);
    BtlEnmAi_UpdateMain((void*)ug);
    return (ug->unk_204);
}

s32 func_ov023_020f3274(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_Render((void*)task->data);
    return 1;
}

s32 func_ov023_020f3288(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_ReleaseMain((void*)task->data);
    return 1;
}

s32 func_ov023_020f329c(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov023_020f7634;
    return stages.iter[arg3](pool, task, arg2);
}

s32 func_ov023_020f32e4(TaskPool* pool, Task* task, void* args) {
    BtlBossDollEff*       effect;
    BtlBossDollEffParams* params = args;

    effect = task->data;
    MI_CpuSet((void*)effect, 0U, 0x64U);
    effect->owner = params->owner;
    BtlSprite_LoadFromTable(1, (void*)&effect->sprite, &data_ov023_020f776c, data_ov023_020f766c, (u16)(s32)params->animIndex,
                            0x30U, 0x40U);
    BtlSprite_SetAnimFromTable((void*)&effect->sprite, params->animIndex, 1);
    return 1;
}

s32 func_ov023_020f335c(TaskPool* pool, Task* task, void* args) {
    BtlBossDollEff* effect;

    effect = task->data;
    if (SpriteMgr_IsAnimationFinished((void*)((Sprite*)effect)) != 0) {
        return 0;
    }
    if (data_ov023_020f7c60 != 0) {
        return 1;
    }
    BtlSprite_Update((void*)((BattleSprite*)effect));
    return 1;
}

s32 func_ov023_020f33a0(TaskPool* pool, Task* task, void* args) {
    s32             temp_r4;
    BtlBossDollEff* effect;
    BtlBossDollRG*  temp_r6;

    effect  = task->data;
    temp_r6 = effect->owner;
    if (temp_r6->actor.isFlipped == 0) {
        BtlSprite_SetFlip((void*)&effect->sprite, 0);
    } else {
        BtlSprite_SetFlip((void*)&effect->sprite, 1);
    }
    temp_r4 = BtlStage_ToScreenX(1, temp_r6->actor.position.x);
    BtlSprite_SetPosition((void*)&effect->sprite, temp_r4,
                          BtlStage_ToScreenY(1, temp_r6->actor.position.y, temp_r6->actor.position.z));
    BtlSprite_SetSortKey((void*)&effect->sprite, 0x7FFFFFFF - (temp_r6->actor.position.y + 0x1000));
    BtlSprite_Render((void*)&effect->sprite);
    return 1;
}

s32 func_ov023_020f3428(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release((void*)((BattleSprite*)task->data));
    return 1;
}

s32 func_ov023_020f343c(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov023_020f765c;
    if (BtlMgr_IsStageFrozen((u16)arg3) != 0) {
        return 1;
    }
    return stages.iter[arg3](pool, task, arg2);
}

s32 func_ov023_020f34a4(u16 arg0, BtlBossDollRG* arg1) {
    BtlBossDollEffParams params;
    params.owner     = arg1;
    params.animIndex = arg0;
    return EasyTask_CreateTask(&gBattle->mainPool, &data_ov023_020f7650, NULL, 0, NULL, &params);
}

void func_ov023_020f34f0(BtlBossDollRG* arg0, BtlBossDollRGCallback arg1) {
    arg0->actor.zGravity = 0x400;
    arg0->state          = arg1;
    arg0->stateStep      = 0;
    arg0->stateTimer     = 0;
}

void func_ov023_020f3510(BtlBossDollRG* arg0) {
    BattleActor* temp_r2;

    temp_r2 = (void*)arg0->owner;
    if (arg0->unk_160 != 0) {
        arg0->actor.isFlipped = 0;
        arg0->unk_148         = (s32)(temp_r2->position.x + 0x10000);
        return;
    }
    arg0->actor.isFlipped = 1;
    arg0->unk_148         = (s32)(temp_r2->position.x - 0x10000);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov023_020f3550(BtlBossDollRG* arg0, s32 arg1, s32 arg2) {
    s32  var_r4;
    u16* temp_r3;
    u16  temp_lr;

    temp_r3 = arg0->command;
    temp_lr = *temp_r3;
    if (temp_lr != 0) {
        var_r4   = 0;
        *temp_r3 = 0;
        if (arg0->owner->isFlipped == 0) {
            var_r4 = 1;
        }
        arg0->unk_160 = var_r4;
        arg0->unk_15C = arg1;
        if (arg2 != 0) {
            arg0->animSequence = 0;
        }
    }
    switch (temp_lr) {
        default:
        case 0:
        case 3:
        case 6:
        case 7:
            return 0;
        case 4:
            func_ov023_020f34f0((void*)arg0, func_ov023_020f37ec);
            return 1;
        case 5:
            func_ov023_020f34f0((void*)arg0, func_ov023_020f3978);
            return 1;
        case 1:
            arg0->unk_158 = 0;
            func_ov023_020f34f0((void*)arg0, func_ov023_020f3a40);
            return 1;
        case 2:
            arg0->unk_158 = 1;
            if (arg0->unk_15C == 0) {
                func_ov023_020f34f0((void*)arg0, func_ov023_020f3a40);
            } else {
                func_ov023_020f34f0((void*)arg0, func_ov023_020f3e74);
            }
            return 1;
        case 8:
            func_ov023_020f34f0((void*)arg0, func_ov023_020f4164);
            return 1;
    }
}

void func_ov023_020f3658(BtlBossDollRG* arg0) {
    s32          temp_r1;
    s32          var_r1;
    BattleActor* actor;

    actor   = gBattle->partner;
    temp_r1 = actor->position.x;
    if (arg0->unk_160 != 0) {
        var_r1 = temp_r1 + 0x10000;
    } else {
        var_r1 = temp_r1 - 0x10000;
    }
    arg0->targetPosition.x = var_r1;
    arg0->targetPosition.y = (s32)(actor->position.y);
    arg0->targetPosition.z = (s32)(actor->position.z - (actor->centerHeight << 0xC));
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov023_020f36a0(BtlBossDollRG* arg0, const BattleAttackInfo* arg1, s32 arg2, s32 arg3) {
    Vec* pos;
    s32  hitX;

    pos = &arg0->actor.position;
    if (arg0->actor.isFlipped == 0) {
        hitX = pos->x - (arg2 << 0xC);
    } else {
        hitX = pos->x + (arg2 << 0xC);
    }
    if (BtlHit_AttackAt((void*)arg1, (void*)&arg0->actor.baseArgs.power, hitX, pos->y, pos->z + (arg3 << 0xC)) == 1) {
        return 1;
    }
    return 0;
}

void func_ov023_020f36e8(BtlBossDollRG* arg0, s32 arg1, s32 arg2) {
    s32 temp_r2;
    s32 var_r1;

    temp_r2 = arg0->actor.position.x;
    if (arg0->actor.isFlipped == 0) {
        var_r1 = temp_r2 - (arg1 << 0xC);
    } else {
        var_r1 = temp_r2 + (arg1 << 0xC);
    }
    BtlEff_Splash_Spawn(1, var_r1, arg0->actor.position.y, arg0->actor.position.z + (arg2 << 0xC), 0x10, 0);
}

void func_ov023_020f3734(BtlBossDollRG* arg0) {
    BtlSprite_SetAnimFromTable(&arg0->sprites[0], 0U, 0);
    arg0->actor.zVelocity = 0;
    arg0->actor.zGravity  = 0;
    func_ov023_020f3550((void*)arg0, 0, 1);
}

void func_ov023_020f3768(BtlBossDollRG* arg0) {
    s16 temp_lr;
    u32 temp_r5;

    BtlSprite_SetAnimFromTable(&arg0->sprites[0], 0xEU, 0);
    arg0->actor.zVelocity = 0;
    arg0->actor.zGravity  = 0;
    temp_lr               = FX_SinIdx(arg0->angle);
    temp_r5               = (temp_lr << 0xE) + 0x800;
    arg0->zOffset         = (s32)(FX_Mul(temp_lr, 1 << 0xE));
    arg0->angle           = (u16)(arg0->angle + 0x200);
    func_ov023_020f3550((void*)arg0, 1, 1);
}

void func_ov023_020f37ec(BtlBossDollRG* arg0) {
    s16          temp_r1;
    BattleActor* temp_r4;

    temp_r1 = arg0->stateStep;
    temp_r4 = (void*)arg0->owner;
    switch (temp_r1) {
        case 0:
            if (arg0->stateTimer == 0) {
                BtlSprite_SetAnimFromTable(&arg0->sprites[0], 0xBU, 1);
                arg0->stateTimer = (s16)(arg0->stateTimer + 1);
            }
            if (SpriteMgr_IsAnimationFinished(&arg0->sprites[0].sprite) != 0) {
                arg0->stateStep  = (s16)(arg0->stateStep + 1);
                arg0->stateTimer = 0;
            }
            break;
        case 1:
            if (arg0->stateTimer == 0) {
                BtlSprite_SetAnimFromTable(&arg0->sprites[0], 0xCU, 0);
                BtlActor_SetJumpDuration((void*)arg0, 0x3A);
                arg0->stateTimer = 0x1D;
            }
            arg0->stateTimer = (s16)(arg0->stateTimer - 1);
            if (((s32)(arg0->stateTimer) <= 0) || ((s32)arg0->actor.position.z <= (s32)(temp_r4->position.z - 0x10000))) {
                arg0->stateStep  = (s16)(arg0->stateStep + 1);
                arg0->stateTimer = 0;
            }
            break;
        case 2:
            if (arg0->stateTimer == 0) {
                BtlSprite_SetAnimFromTable(&arg0->sprites[0], 0xEU, 0);
                arg0->actor.zVelocity = 0;
                arg0->actor.zGravity  = 0;
                arg0->stateTimer      = 4;
            }
            arg0->stateTimer = (s16)(arg0->stateTimer - 1);
            if ((s32)(arg0->stateTimer) <= 0) {
                func_ov023_020f34f0((void*)arg0, func_ov023_020f3768);
            }
            break;
    }
    if (arg0->stateStep != 2) {
        return;
    }
    func_ov023_020f3550((void*)arg0, 1, 1);
}

void func_ov023_020f3978(BtlBossDollRG* arg0) {

    switch (arg0->stateStep) {
        case 0:
            if (arg0->stateTimer == 0) {
                BtlSprite_SetAnimFromTable(&arg0->sprites[0], 0xFU, 0);
                arg0->stateTimer = (s16)(arg0->stateTimer + 1);
            }
            if ((s32)arg0->actor.position.z < 0) {
                return;
            }
            arg0->stateStep  = (s16)(arg0->stateStep + 1);
            arg0->stateTimer = 0;
            return;
        case 1:
            if (arg0->stateTimer == 0) {
                BtlSprite_SetAnimFromTable(&arg0->sprites[0], 0x10U, 1);
                arg0->stateTimer = (s16)(arg0->stateTimer + 1);
            }
            if (SpriteMgr_IsAnimationFinished(&arg0->sprites[0].sprite) == 0) {
                return;
            }
            func_ov023_020f34f0((void*)arg0, func_ov023_020f3734);
            return;
    }
}

void func_ov023_020f3a40(BtlBossDollRG* arg0) {
    s16 temp_r0;

    arg0->actor.zVelocity = 0;
    if (arg0->stateTimer == 0) {
        BtlSprite_SetAnimFromTable(&arg0->sprites[0], 1U, 0);
        func_ov023_020f3510((void*)arg0);
        func_ov023_020f3658((void*)arg0);
        arg0->stateTimer = 4;
    }
    temp_r0 = arg0->stateTimer;
    if ((s32)temp_r0 > 0) {
        func_02026590(&arg0->actor.position.x, arg0->targetPosition.x, (u16)temp_r0);
        func_02026590(&arg0->actor.position.y, arg0->targetPosition.y, (u16)(arg0->stateTimer));
        func_02026590(&arg0->actor.position.z, arg0->targetPosition.z, (u16)(arg0->stateTimer));
        arg0->stateTimer = (s16)(arg0->stateTimer - 1);
    }
    if ((s32)(arg0->stateTimer) > 0) {
        return;
    }
    if (arg0->unk_158 != 0) {
        func_ov023_020f34f0((void*)arg0, func_ov023_020f3c74);
        return;
    }
    func_ov023_020f34f0((void*)arg0, func_ov023_020f3b28);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov023_020f3b28(BtlBossDollRG* arg0) {
    s32          temp_r0;
    u16          temp_r5;
    u16          var_r0;
    BattleActor* temp_r4;

    temp_r4               = gBattle->partner;
    arg0->actor.zVelocity = 0;
    if (arg0->stateStep == 0) {
        temp_r5 = arg0->animSequence % 3;
        BtlSprite_SetAnimFromTable(&arg0->sprites[0], (u16)(temp_r5 + 3), 1);
        BtlSprite_Restart(&arg0->sprites[0]);
        func_ov023_020f34a4(temp_r5, (void*)arg0);
        arg0->animSequence = (s16)(arg0->animSequence + 1);
        arg0->stateStep    = (s16)(arg0->stateStep + 1);
    }
    if (arg0->stateTimer == 0xA) {
        if (arg0->unk_15C != 0) {
            var_r0 = 0x131;
        } else {
            var_r0 = 0x12F;
        }
        temp_r0 = BtlHit_AttackActor(BtlHit_GetAttackInfo(var_r0), (void*)&arg0->actor.baseArgs.power, (void*)temp_r4,
                                     arg0->actor.position.x);
        if (temp_r0 == 1) {
            BtlSe_PlayAtSubX(0x157, temp_r4->position.x);
        }
        if (temp_r0 != 1) {
            *arg0->command = 0;
        }
    }
    if (((s32)(arg0->stateTimer) >= 0xA) && (func_ov023_020f3550((void*)arg0, arg0->unk_15C, 0) != 0)) {
        return;
    }
    arg0->stateTimer = (s16)(arg0->stateTimer + 1);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov023_020f3c74(BtlBossDollRG* arg0) {
    BattleAttackInfo attack;

    if (arg0->stateStep == 0) {
        arg0->actor.zVelocity = 0;
    }
    switch (arg0->stateStep) {
        case 0:
            if (arg0->stateTimer == 0) {
                BtlSe_PlayAtSubX(0x158, ((BattleActor*)gBattle->partner)->position.x);
                BtlSprite_SetAnimFromTable(&arg0->sprites[0], 6U, 1);
                arg0->animSequence = 0;
                arg0->stateTimer   = (s16)(arg0->stateTimer + 1);
            }
            if (SpriteMgr_IsAnimationFinished(&arg0->sprites[0].sprite) == 0) {
                return;
            }
            arg0->stateStep  = (s16)(arg0->stateStep + 1);
            arg0->stateTimer = 0;
            return;
        case 1:
            if (arg0->stateTimer == 0) {
                BtlSprite_SetAnimFromTable(&arg0->sprites[0], 7U, 1);
                func_ov023_020f34a4(3U, (void*)arg0);
                arg0->actor.zGravity = 0x400;
                BtlActor_SetJumpDuration((void*)arg0, 0x2E);
                arg0->stateTimer = (s16)(arg0->stateTimer + 1);
            }
            attack = *BtlHit_GetAttackInfo(0x130U);
            if (func_ov023_020f36a0((void*)arg0, &attack, 8, 0) != 0) {
                if (arg0->animSequence == 0) {
                    func_ov023_020f36e8((void*)arg0, 8, 0);
                }
                arg0->animSequence = (s16)(arg0->animSequence + 1);
            }
            if ((s32)arg0->actor.zVelocity < 0) {
                return;
            }
            arg0->stateStep  = (s16)(arg0->stateStep + 1);
            arg0->stateTimer = 0;
            return;
        case 2:
            if (arg0->stateTimer == 0) {
                BtlSprite_SetAnimFromTable(&arg0->sprites[0], 8U, 1);
                arg0->stateTimer = (s16)(arg0->stateTimer + 1);
            }
            if ((s32)arg0->actor.position.z < 0) {
                return;
            }
            func_ov023_020f34f0((void*)arg0, func_ov023_020f4164);
            return;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov023_020f3e74(BtlBossDollRG* arg0) {
    s16          temp_r0;
    s16          temp_r0_2;
    s16          temp_r0_4;
    s16          temp_r1;
    s32          temp_r0_3;
    s32          var_r0;
    s32          var_r0_2;
    BattleActor* temp_r5;

    temp_r1 = arg0->stateStep;
    temp_r5 = (void*)arg0->owner;
    switch (temp_r1) {
        case 0:
            if (arg0->stateTimer == 0) {
                BtlSprite_SetAnimFromTable(&arg0->sprites[0], 2U, 0);
                arg0->targetPosition.x = (s32)(temp_r5->position.x);
                arg0->targetPosition.y = (s32)arg0->actor.position.y;
                arg0->targetPosition.z = (s32)arg0->actor.position.z;
                arg0->animSequence     = 0;
                arg0->stateTimer       = 0x10;
            }
            temp_r0 = arg0->stateTimer;
            if ((s32)temp_r0 > 0) {
                func_020265d4(&arg0->actor.position.x, arg0->targetPosition.x, (u16)temp_r0);
                func_020265d4(&arg0->actor.position.y, arg0->targetPosition.y, (u16)(arg0->stateTimer));
                func_02026590(&arg0->actor.position.z, arg0->targetPosition.z, (u16)(arg0->stateTimer));
                arg0->stateTimer = (s16)(arg0->stateTimer - 1);
            }
            if ((s32)(arg0->stateTimer) <= 0) {
                arg0->stateStep  = (s16)(arg0->stateStep + 1);
                arg0->stateTimer = 0;
            }
            arg0->actor.zVelocity = 0;
            return;
        case 1:
            if (arg0->stateTimer == 0) {
                BtlSe_PlayAtSubX(0x161, arg0->actor.position.x);
                BtlSprite_SetAnimFromTable(&arg0->sprites[0], 9U, 1);
                func_ov023_020f34a4(4U, (void*)arg0);
                if (arg0->actor.isFlipped == 0) {
                    var_r0 = -0x20000;
                } else {
                    var_r0 = gBattle->stages[1].width + 0x20000;
                }
                arg0->targetPosition.x = var_r0;
                arg0->stateTimer       = 0x10;
            }
            temp_r0_2 = arg0->stateTimer;
            if ((s32)temp_r0_2 > 0) {
                func_02026590(&arg0->actor.position.x, arg0->targetPosition.x, (u16)temp_r0_2);
                arg0->stateTimer = (s16)(arg0->stateTimer - 1);
            }
            if (BtlHit_AttackAt(BtlHit_GetAttackInfo(0x132U), (void*)&arg0->actor.baseArgs.power, arg0->actor.position.x,
                                arg0->actor.position.y, arg0->actor.position.z - 0x18000) == 1)
            {
                BtlSe_PlayAtSubX(0x162, arg0->actor.position.x);
                if (arg0->animSequence == 0) {
                    func_ov023_020f36e8((void*)arg0, 0x18, -8);
                }
                arg0->animSequence = (s16)(arg0->animSequence + 1);
            }
            if ((s32)(arg0->stateTimer) <= 0) {
                arg0->stateStep  = (s16)(arg0->stateStep + 1);
                arg0->stateTimer = 0;
            }
            arg0->actor.zVelocity = 0;
            return;
        case 2:
            if (arg0->stateTimer == 0) {
                BtlSprite_SetAnimFromTable(&arg0->sprites[0], 2U, 0);
                temp_r0_3 = arg0->targetPosition.x;
                if (arg0->actor.isFlipped == 0) {
                    var_r0_2 = temp_r0_3 + 0x28000;
                } else {
                    var_r0_2 = temp_r0_3 - 0x28000;
                }
                arg0->targetPosition.x = var_r0_2;
                BtlActor_SetJumpDuration((void*)arg0, 0x10);
                arg0->stateTimer = 0x10;
            }
            temp_r0_4 = arg0->stateTimer;
            if ((s32)temp_r0_4 > 0) {
                func_020265d4(&arg0->actor.position.x, arg0->targetPosition.x, (u16)temp_r0_4);
                arg0->stateTimer = (s16)(arg0->stateTimer - 1);
            }
            if ((s32)(arg0->stateTimer) > 0) {
                return;
            }
            func_ov023_020f34f0((void*)arg0, func_ov023_020f4164);
            return;
    }
}

void func_ov023_020f4164(BtlBossDollRG* arg0) {
    s16          temp_r0;
    s16          temp_r3;
    BattleActor* temp_r4;

    temp_r3 = arg0->stateStep;
    temp_r4 = (void*)arg0->owner;
    if ((temp_r3 == 0) && (arg0->stateTimer == 0) && (arg0->actor.position.x == arg0->unk_148) &&
        (arg0->actor.position.y == arg0->unk_14C))
    {
        if ((s32)arg0->actor.position.z >= 0) {
            func_ov023_020f34f0((void*)arg0, func_ov023_020f3734);
            return;
        }
        func_ov023_020f34f0((void*)arg0, func_ov023_020f3768);
        return;
    }
    switch (temp_r3) {
        case 0:
            if (arg0->stateTimer == 0) {
                BtlSprite_SetAnimFromTable(&arg0->sprites[0], 2U, 1);
                arg0->actor.zGravity = 0x2800;
                BtlActor_SetJumpDuration((void*)arg0, 0xC);
                arg0->zOffset          = (s32)arg0->actor.position.z;
                arg0->actor.position.z = 0;
                arg0->stateTimer       = 0xC;
                arg0->unk_150          = (s32)(temp_r4->position.z);
                if ((s32)(temp_r4->position.z) < 0) {
                    arg0->unk_150 = (s32)(arg0->unk_150 - 0x10000);
                }
            }
            temp_r0 = arg0->stateTimer;
            if ((s32)temp_r0 > 0) {
                func_02026590(&arg0->actor.position.x, arg0->unk_148, (u16)temp_r0);
                func_02026590(&arg0->actor.position.y, arg0->unk_14C, (u16)(arg0->stateTimer));
                func_02026590(&arg0->actor.position.z, arg0->unk_150, (u16)(arg0->stateTimer));
                func_02026590((void*)&arg0->zOffset, 0, (u16)(arg0->stateTimer));
                arg0->stateTimer = (s16)(arg0->stateTimer - 1);
            }
            if ((s32)(arg0->stateTimer) > 0) {
                return;
            }
            if ((s32)(arg0->unk_150) < 0) {
                func_ov023_020f34f0((void*)arg0, func_ov023_020f3768);
                arg0->actor.zVelocity = 0;
                arg0->actor.zGravity  = 0;
                return;
            }
            arg0->stateStep  = (s16)(arg0->stateStep + 1);
            arg0->stateTimer = 0;
            return;
        case 1:
            if ((s32)arg0->actor.position.z < 0) {
                return;
            }
            func_ov023_020f34f0((void*)arg0, func_ov023_020f3734);
            return;
    }
}

s32 func_ov023_020f4328(TaskPool* pool, Task* task, void* args) {
    s32            temp_r2;
    BtlBossDollRG* temp_r4;
    BattleActor*   temp_r5;
    BattleActor*   temp_r6;

    BtlBossDollParams* params = args;

    temp_r4 = task->data;
    temp_r5 = params->owner;
    temp_r6 = gBattle->partner;
    MI_CpuSet((void*)temp_r4, 0U, 0x188U);
    CombatActor_Init(&temp_r4->actor, 1);
    temp_r4->owner            = (void*)params->owner;
    temp_r4->command          = params->command;
    temp_r4->actor.position.x = (s32)(temp_r5->position.x - 0x8000);
    temp_r4->actor.position.y = (s32)(temp_r5->position.y + 0x8000);
    temp_r4->actor.position.z = 0;
    temp_r4->actor.zGravity   = 0x400;
    temp_r2                   = temp_r6->position.x;
    if ((s32)temp_r4->actor.position.x > temp_r2) {
        temp_r4->actor.isFlipped = 0;
    }
    if ((s32)temp_r4->actor.position.x < temp_r2) {
        temp_r4->actor.isFlipped = 1;
    }
    BtlSprite_LoadFromTable(1, (void*)&temp_r4->sprites[0], &data_ov023_020f776c, data_ov023_020f76b0, 0U, 0x30U, 0x14U);
    BtlHit_LoadSparkForActor(1, (void*)&temp_r4->sprites[1], (void*)temp_r4);
    temp_r4->unk_148      = (s32)temp_r4->actor.position.x;
    temp_r4->unk_14C      = (s32)temp_r4->actor.position.y;
    temp_r4->zOffset      = 0;
    temp_r4->unk_144      = 0;
    temp_r4->unk_160      = 1;
    temp_r4->animSequence = 0;
    temp_r4->unk_158      = 0;
    temp_r4->unk_15C      = 0;
    func_ov023_020f34f0((void*)((BattleActor*)temp_r4), func_ov023_020f3734);
    return 1;
}

s32 func_ov023_020f4458(TaskPool* pool, Task* task, void* args) {
    BtlBossDollRGCallback temp_r1;
    BtlBossDollRG*        temp_r4;

    temp_r4 = task->data;
    if (BossExp1_IsRunning() != 0) {
        return 0;
    }
    if (data_ov023_020f7c60 != 0) {
        return 1;
    }
    temp_r1 = temp_r4->state;
    if (temp_r1 != NULL) {
        temp_r1(temp_r4);
    }
    CombatActor_UpdatePhysics(&temp_r4->actor);
    BtlSprite_Update((void*)&temp_r4->sprites[0]);
    BtlSprite_Update((void*)&temp_r4->sprites[1]);
    return 1;
}

s32 func_ov023_020f44bc(TaskPool* pool, Task* task, void* args) {
    BtlBossDollRG* temp_r4;

    temp_r4 = task->data;
    if (gBattle->flags & 4) {
        return 1;
    }
    temp_r4->actor.position.z = (s32)(temp_r4->actor.position.z + temp_r4->zOffset);
    CombatActor_Render(&temp_r4->actor, (void*)&temp_r4->sprites[0]);
    BtlHit_DrawSparkOnActor((void*)&temp_r4->sprites[1], (void*)temp_r4);
    temp_r4->actor.position.z = (s32)(temp_r4->actor.position.z - temp_r4->zOffset);
    return 1;
}

s32 func_ov023_020f4524(TaskPool* pool, Task* task, void* args) {
    BtlBossDollRG* temp_r4;

    temp_r4 = task->data;
    BtlSprite_Release(&temp_r4->sprites[0]);
    BtlSprite_Release(&temp_r4->sprites[1]);
    return 1;
}

s32 func_ov023_020f4544(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov023_020f76a0;
    return stages.iter[arg3](pool, task, arg2);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov023_020f458c(BtlBossPlayer01RG* rg, void* arg1) {
    void* spawnArgs[2];

    spawnArgs[0] = rg;
    spawnArgs[1] = arg1;
    return EasyTask_CreateTask((void*)(BtlEnmMgr_GetActorPool((void*)rg)), &data_ov023_020f7694, NULL, 0, NULL,
                               (void*)spawnArgs);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov023_020f45c4(BtlBossPly01Eff* arg0) {
    if (arg0->unk_6C != 0) {
        return;
    }
    arg0->unk_6C = 1;
    BtlEnmAi_PlaySe((void*)arg0->owner, 0x166);
}

void func_ov023_020f45f4(BtlBossPly01Eff* arg0) {
    if (arg0->unk_6C == 0) {
        return;
    }
    arg0->unk_6C = 0;
    SndMgr_StopPlayingSE(SEIDX_SE_GIRL_AYATSU_BLACKSHADOW);
}

s32 func_ov023_020f461c(TaskPool* pool, Task* task, void* args) {
    u32              temp_r5;
    BtlBossPly01Eff* effect;

    effect  = task->data;
    temp_r5 = (*(BattleEnemyActor**)args)->sprite.sprite.bits_0_1;
    MI_CpuSet((void*)effect, 0U, 0x70U);
    effect->owner = *(BattleEnemyActor**)args;
    BtlSprite_LoadFromTable((s32)temp_r5, (void*)&effect->sprite, &data_ov023_020f776c, data_ov023_020f7754, 0U, 0x17U, 0U);
    return 1;
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov023_020f4690(TaskPool* pool, Task* task, void* args) {
    s16               temp_r1;
    s16               temp_r1_2;
    BtlBossPly01Eff*  effect;
    BattleEnemyActor* owner;

    effect = task->data;
    owner  = effect->owner;
    BtlEnmMgr_GetSpriteStage((void*)effect);
    if (owner->actor.flags & 4) {
        return 0;
    }
    if (data_ov023_020f7c60 != 0) {
        func_ov023_020f45f4((void*)((BattleSprite*)effect));
        return 1;
    }
    if ((s32)(effect->unk_68) <= 2) {
        func_ov023_020f45c4((void*)effect);
    } else {
        func_ov023_020f45f4((void*)((BattleSprite*)effect));
    }
    switch (effect->unk_68) {
        default:
            break;
        case 0:
            if (effect->unk_64 == 0) {
                BtlSprite_SetAnimFromTable((void*)((BattleSprite*)effect), 0U, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)((Sprite*)effect)) != 0) {
                effect->unk_64 = 0;
                effect->unk_68 = (s16)(effect->unk_68 + 1);
            } else {
                effect->unk_64 = (s16)(effect->unk_64 + 1);
            }
            break;
        case 1:
            if (effect->unk_64 == 0) {
                BtlSprite_SetAnimFromTable((void*)((BattleSprite*)effect), 1U, 0);
                effect->unk_66 = (s16)(RNG_Next(0x79U) + 0x3C);
            }
            temp_r1 = effect->unk_64;
            if ((s32)temp_r1 <= (s32)(effect->unk_66)) {
                effect->unk_64 = (s16)(temp_r1 + 1);
            } else {
                effect->unk_64 = 0;
                effect->unk_68 = (s16)(effect->unk_68 + 1);
            }
            break;
        case 2:
            if (effect->unk_64 == 0) {
                BtlSprite_SetAnimFromTable((void*)((BattleSprite*)effect), 2U, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)((Sprite*)effect)) != 0) {
                effect->unk_64 = 0;
                effect->unk_68 = (s16)(effect->unk_68 + 1);
            } else {
                effect->unk_64 = (s16)(effect->unk_64 + 1);
            }
            break;
        case 3:
            if (effect->unk_64 == 0) {
                BtlEnmMgr_StopAnim((void*)effect);
                effect->unk_66 = (s16)(RNG_Next(0x79U) + 0x3C);
            }
            temp_r1_2 = effect->unk_64;
            if ((s32)temp_r1_2 <= (s32)(effect->unk_66)) {
                effect->unk_64 = (s16)(temp_r1_2 + 1);
            } else {
                effect->unk_64 = 0;
                effect->unk_68 = 0;
            }
            break;
    }
    BtlSprite_Update((void*)((BattleSprite*)effect));
    return 1;
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov023_020f4870(TaskPool* pool, Task* task, void* args) {
    VtxXY screen;

    BtlBossPly01Eff*  effect;
    s32               warp;
    BattleEnemyActor* owner;
    Vec*              ownerPos;

    effect   = task->data;
    owner    = effect->owner;
    ownerPos = &owner->actor.position;
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 1;
    }
    BtlStage_WorldToScreen(BtlEnmMgr_GetSpriteStageIndex((void*)effect), &screen.x, &screen.y, ownerPos->x, ownerPos->y,
                           ownerPos->z);
    warp = 0x80000FFF - ownerPos->y;
    BtlSprite_SetPosition((void*)&effect->sprite, screen.x, screen.y);
    BtlSprite_SetSortKey((void*)&effect->sprite, warp);
    BtlSprite_Render((void*)&effect->sprite);
    return 1;
}

s32 func_ov023_020f48fc(TaskPool* pool, Task* task, void* args) {
    BtlBossPly01Eff* effect;

    effect = task->data;
    BtlSprite_Release((void*)&effect->sprite);
    func_ov023_020f45f4((void*)&effect->sprite);
    return 1;
}

s32 func_ov023_020f491c(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov023_020f7744;
    return stages.iter[arg3](pool, task, arg2);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov023_020f4964(BtlBossPlayer01RG* rg) {
    BattleEnemyActor* params;

    params = (BattleEnemyActor*)rg;
    return EasyTask_CreateTask((void*)(BtlEnmMgr_GetActorPool((void*)rg)), (void*)&data_ov023_020f7738, NULL, 0, NULL,
                               (void*)&params);
}

void func_ov023_020f4998(BtlBossPlayer01RG* rg) {
    u16 temp_r0;
    u16 temp_r0_2;
    u16 temp_ret;

    if (SndMgr_IsSEPlaying(SEIDX_SHIKI_AYATSU_BTL_DMG01) != 0) {
        return;
    }
    if (SndMgr_IsSEPlaying(SEIDX_SHIKI_AYATSU_BTL_DMG02) != 0) {
        return;
    }
    if (SndMgr_IsSEPlaying(SEIDX_SHIKI_AYATSU_BTL_DMG03) != 0) {
        return;
    }
    temp_ret  = RNG_Next(0xFFFFU);
    temp_r0   = temp_ret;
    temp_r0_2 = temp_r0 % 3;
    switch (temp_r0_2) {
        case 0:
            BtlSe_PlayAtSubX(0x559, rg->actor.position.x);
            return;
        case 1:
            BtlSe_PlayAtSubX(0x55A, rg->actor.position.x);
            return;
        case 2:
            BtlSe_PlayAtSubX(0x55B, rg->actor.position.x);
            return;
    }
}

void func_ov023_020f4a54(BtlBossPlayer01RG* rg, s32 arg1, s32 arg2, s32 arg3) {
    BattleActor* partner;

    partner          = gBattle->partner;
    gBattle->partner = (BattleActor*)rg;
    BtlPlayerUtil_WarpCharacter(1, arg1, arg2, arg3);
    gBattle->partner = partner;
    rg->homeX        = arg1;
    rg->homeY        = arg2;
    rg->homeZ        = arg3;
}

void func_ov023_020f4aa8(BtlBossPlayer01RG* rg) {
    if (BtlEnmAi_UpdateEntrance((void*)rg) != 0) {
        return;
    }
    func_ov023_020f4964((void*)rg);
    BtlEnmAi_ResetState((void*)rg);
    rg->actor.zVelocity = 0;
    rg->actor.zGravity  = 0;
    rg->unk_1D4         = func_ov023_020f4b10;
    rg->unk_1D0         = 0;
    rg->unk_1CC         = 0;
}

void func_ov023_020f4af4(BtlBossPlayer01RG* rg) {
    if (BtlEnmAi_UpdateSubDefeat((void*)rg) == 0) {
        rg->unk_1D8 = 0;
    }
}

void func_ov023_020f4b10(BtlBossPlayer01RG* rg) {
    s16 temp_r2;

    if ((s32)(rg->actor.position.z) < 0) {
        BtlSprite_SetAnimFromTable((void*)&rg->sprite, 1U, 0);
    } else {
        BtlSprite_SetAnimFromTable((void*)&rg->sprite, 0U, 0);
    }
    if (rg->unk_1CC == 0) {
        rg->unk_1CE = BtlEnmAi_RollIdleTime((void*)rg);
    }
    temp_r2 = rg->unk_1CC;
    if ((s32)temp_r2 > (s32)(rg->unk_1CE)) {
        if (BtlEnmAi_RollAttack((void*)rg) != 0) {
            rg->unk_1C2 = 0;
            BtlEnmAi_ResetState((void*)rg);
            rg->actor.zVelocity = 0;
            rg->actor.zGravity  = 0;
            rg->unk_1D4         = func_ov023_020f4c3c;
            rg->unk_1D0         = 0;
            rg->unk_1CC         = 0;
            return;
        }
        if ((s32)(rg->actor.position.z) >= 0) {
            BtlEnmAi_ResetState((void*)rg);
            rg->actor.zVelocity = 0;
            rg->actor.zGravity  = 0;
            rg->unk_1D4         = func_ov023_020f519c;
            rg->unk_1D0         = 0;
            rg->unk_1CC         = 0;
            return;
        }
        BtlEnmAi_ResetState((void*)rg);
        rg->actor.zVelocity = 0;
        rg->actor.zGravity  = 0;
        rg->unk_1D4         = func_ov023_020f5230;
        rg->unk_1D0         = 0;
        rg->unk_1CC         = 0;
        return;
    }
    rg->unk_1CC = (s16)(temp_r2 + 1);
}

void func_ov023_020f4c3c(BtlBossPlayer01RG* rg) {
    if (BtlEnmAi_UpdateFlash((void*)rg) != 0) {
        return;
    }
    if ((s32)(rg->actor.position.z) >= 0) {
        BtlEnmAi_ResetState((void*)rg);
        rg->actor.zVelocity = 0;
        rg->actor.zGravity  = 0;
        rg->unk_1D4         = func_ov023_020f4cb8;
        rg->unk_1D0         = 0;
        rg->unk_1CC         = 0;
        return;
    }
    BtlEnmAi_ResetState((void*)rg);
    rg->actor.zVelocity = 0;
    rg->actor.zGravity  = 0;
    rg->unk_1D4         = func_ov023_020f4f28;
    rg->unk_1D0         = 0;
    rg->unk_1CC         = 0;
}

void func_ov023_020f4cb8(BtlBossPlayer01RG* rg) {
    if (rg->unk_1D0 != 0) {
        return;
    }
    if (rg->unk_1CC == 0) {
        rg->unk_1C4 = 1;
        BtlSprite_SetAnimFromTable((void*)&rg->sprite, 0x10U, 1);
        BtlSprite_Restart((void*)&rg->sprite);
        rg->unk_1C2 = (s16)(rg->unk_1C2 + 1);
        rg->unk_1CC = 0x14;
    }
    rg->unk_1CC = (s16)(rg->unk_1CC - 1);
    if ((s32)(rg->unk_1CC) > 0) {
        return;
    }
    if ((s32)(rg->unk_1C2) < 3) {
        return;
    }
    BtlEnmAi_ResetState((void*)rg);
    rg->actor.zVelocity = 0;
    rg->actor.zGravity  = 0;
    rg->unk_1D4         = func_ov023_020f4d68;
    rg->unk_1D0         = 0;
    rg->unk_1CC         = 0;
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov023_020f4d68(BtlBossPlayer01RG* rg) {

    switch (rg->unk_1D0) {
        default:
            return;
        case 0:
            if (rg->unk_1CC == 0) {
                *(u16*)&rg->unk_1C4 = 2U;
                rg->actor.flags |= 0x10;
                BtlSprite_SetAnimFromTable((void*)&rg->sprite, 0x11U, 1);
                rg->unk_1CC = (s16)(rg->unk_1CC + 1);
            }
            if (*(u16*)&rg->unk_1C4 != 0) {
                return;
            }
            rg->unk_1D0 = (s16)(rg->unk_1D0 + 1);
            rg->unk_1CC = 0;
            return;
        case 1:
            if (rg->unk_1CC == 0) {
                rg->unk_1CC = 0x14;
            }
            rg->unk_1CC = (s16)(rg->unk_1CC - 1);
            if ((s32)(rg->unk_1CC) > 0) {
                return;
            }
            rg->unk_1D0 = (s16)(rg->unk_1D0 + 1);
            rg->unk_1CC = 0;
            return;
        case 2:
            if (rg->unk_1CC == 0) {
                BtlSprite_SetAnimFromTable((void*)&rg->sprite, 0x12U, 0);
                rg->actor.zGravity = 0x400;
                BtlActor_SetJumpDuration((void*)rg, 0x2E);
                rg->unk_1CC = 0x2E;
            }
            rg->unk_1CC = (s16)(rg->unk_1CC - 1);
            if ((s32)(rg->unk_1CC) > 0) {
                return;
            }
            rg->unk_1D0 = (s16)(rg->unk_1D0 + 1);
            rg->unk_1CC = 0;
            return;
        case 3:
            if (rg->unk_1CC == 0) {
                BtlSprite_SetAnimFromTable((void*)&rg->sprite, 0x13U, 1);
                rg->unk_1CC = (s16)(rg->unk_1CC + 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&rg->sprite) == 0) {
                return;
            }
            rg->actor.flags &= ~0x10;
            BtlEnmAi_ResetState((void*)rg);
            rg->actor.zVelocity = 0;
            rg->actor.zGravity  = 0;
            rg->unk_1D4         = func_ov023_020f4b10;
            rg->unk_1D0         = 0;
            rg->unk_1CC         = 0;
            return;
    }
}

void func_ov023_020f4f28(BtlBossPlayer01RG* rg) {

    rg->actor.zVelocity = 0;
    if (rg->unk_1D0 != 0) {
        return;
    }
    if (rg->unk_1CC == 0) {
        BtlSprite_SetAnimFromTable((void*)&rg->sprite, (u16)((rg->unk_1C2 % 3) + 0x14), 1);
        BtlSprite_Restart((void*)&rg->sprite);
        rg->unk_1C4 = 1;
        rg->unk_1C2 = (s16)(rg->unk_1C2 + 1);
        rg->unk_1CC = 0x14;
    }
    rg->unk_1CC = (s16)(rg->unk_1CC - 1);
    if ((s32)(rg->unk_1CC) > 0) {
        return;
    }
    if ((s32)(rg->unk_1C2) < 3) {
        return;
    }
    BtlEnmAi_ResetState((void*)rg);
    rg->actor.zVelocity = 0;
    rg->actor.zGravity  = 0;
    rg->unk_1D4         = func_ov023_020f500c;
    rg->unk_1D0         = 0;
    rg->unk_1CC         = 0;
}

void func_ov023_020f500c(BtlBossPlayer01RG* rg) {
    s16 temp_r0;

    rg->actor.zVelocity = 0;
    switch (rg->unk_1D0) {
        case 0:
            if (rg->unk_1CC == 0) {
                *(u16*)&rg->unk_1C4 = 2U;
                rg->actor.flags |= 0x10;
                rg->unk_1CC = (s16)(rg->unk_1CC + 1);
            }
            if (*(u16*)&rg->unk_1C4 != 0) {
                return;
            }
            rg->unk_1D0 = (s16)(rg->unk_1D0 + 1);
            rg->unk_1CC = 0;
            return;
        case 1:
            if (rg->unk_1CC == 0) {
                BtlSprite_SetAnimFromTable((void*)&rg->sprite, 0x17U, 1);
                rg->unk_1CC = 0x14;
            }
            temp_r0 = rg->unk_1CC;
            if ((s32)temp_r0 > 0) {
                func_020265d4((void*)&rg->actor.position.z, -0x50000, (u16)temp_r0);
                rg->unk_1CC = (s16)(rg->unk_1CC - 1);
            }
            if ((s32)(rg->unk_1CC) > 0) {
                return;
            }
            rg->unk_1D0 = (s16)(rg->unk_1D0 + 1);
            rg->unk_1CC = 0;
            return;
        case 2:
            if (rg->unk_1CC == 0) {
                BtlSprite_SetAnimFromTable((void*)&rg->sprite, 0x18U, 1);
                rg->unk_1CC = 8;
            }
            rg->unk_1CC = (s16)(rg->unk_1CC - 1);
            if ((s32)(rg->unk_1CC) > 0) {
                return;
            }
            rg->actor.flags &= ~0x10;
            BtlEnmAi_ResetState((void*)rg);
            rg->actor.zVelocity = 0;
            rg->actor.zGravity  = 0;
            rg->unk_1D4         = func_ov023_020f4b10;
            rg->unk_1D0         = 0;
            rg->unk_1CC         = 0;
            return;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov023_020f519c(BtlBossPlayer01RG* rg) {
    if (rg->unk_1D0 != 0) {
        return;
    }
    if (rg->unk_1CC != 0) {
        return;
    }
    rg->unk_1C4 = 4;
    BtlSprite_SetAnimFromTable((void*)&rg->sprite, 1U, 0);
    func_ov023_020f4a54((void*)rg, rg->actor.position.x, rg->actor.position.y, -0x40000);
    BtlEnmAi_PlaySe((void*)rg, 0x163);
    BtlEnmAi_ResetState((void*)rg);
    rg->actor.zVelocity = 0;
    rg->actor.zGravity  = 0;
    rg->unk_1D4         = func_ov023_020f4b10;
    rg->unk_1D0         = 0;
    rg->unk_1CC         = 0;
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov023_020f5230(BtlBossPlayer01RG* rg) {
    if (rg->unk_1D0 != 0) {
        return;
    }
    if (rg->unk_1CC != 0) {
        return;
    }
    rg->unk_1C4 = 5;
    BtlSprite_SetAnimFromTable((void*)&rg->sprite, 0U, 0);
    func_ov023_020f4a54((void*)rg, rg->actor.position.x, rg->actor.position.y, 0);
    BtlEnmAi_PlaySe((void*)rg, 0x164);
    BtlEnmAi_ResetState((void*)rg);
    rg->actor.zVelocity = 0;
    rg->actor.zGravity  = 0;
    rg->unk_1D4         = func_ov023_020f4b10;
    rg->unk_1D0         = 0;
    rg->unk_1CC         = 0;
}

void func_ov023_020f52bc(BtlBossPlayer01RG* rg) {
    if (BtlEnmAi_UpdateSpecialWait((void*)rg, 1, 1) != 0) {
        return;
    }
    BtlEnmAi_ResetState((void*)rg);
    rg->actor.zVelocity = 0;
    rg->actor.zGravity  = 0;
    rg->unk_1D4         = func_ov023_020f4b10;
    rg->unk_1D0         = 0;
    rg->unk_1CC         = 0;
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov023_020f5308(TaskPool* pool, Task* task, void* args) {
    BattleStage*       camera;
    s32                temp_r0_3;
    s32                temp_r0_5;
    u32                temp_r0;
    u32                temp_r0_2;
    u32                temp_r0_4;
    u32                temp_r1;
    BtlBossPlayer01RG* rg;

    rg     = task->data;
    camera = &gBattle->stages[1];
    MI_CpuSet((void*)rg, 0U, 0x1DCU);
    temp_r0 = *(u32*)&camera->width;
    temp_r1 = *(u32*)&camera->height;
    BtlEnmMgr_PlacePartner(((s32)(temp_r0 + (temp_r0 >> 0x1F)) >> 1) + 0x40000, (s32)(temp_r1 + (temp_r1 >> 0x1F)) >> 1);
    BtlEnmMgr_InitActor((void*)rg, (void*)args);
    BtlEnmAi_LoadSubSprite((void*)rg);
    BtlEnmAi_FacePartner((void*)rg);
    BtlEnmMgr_LinkWithGroup((void*)rg, 0x36);
    temp_r0_2            = *(u32*)&camera->width;
    temp_r0_3            = ((s32)(temp_r0_2 + (temp_r0_2 >> 0x1F)) >> 1) - 0x40000;
    rg->homeX            = temp_r0_3;
    rg->actor.position.x = temp_r0_3;
    temp_r0_4            = *(u32*)&camera->height;
    temp_r0_5            = (s32)(temp_r0_4 + (temp_r0_4 >> 0x1F)) >> 1;
    rg->homeY            = temp_r0_5;
    rg->actor.position.y = temp_r0_5;
    rg->actor.zGravity   = 0;
    rg->unk_1C0          = 0;
    rg->unk_1C2          = 0;
    rg->unk_1C8          = 0;
    rg->unk_1C4          = 0;
    rg->unk_1D8          = 1;
    BtlEnmAi_ResetState((void*)rg);
    rg->actor.zVelocity = 0;
    rg->actor.zGravity  = 0;
    rg->unk_1D4         = func_ov023_020f4aa8;
    rg->unk_1D0         = 0;
    rg->unk_1CC         = 0;
    func_ov023_020f458c((void*)rg, (void*)&rg->unk_1C4);
    return 1;
}

s32 func_ov023_020f5410(TaskPool* pool, Task* task, void* args) {
    s16                       temp_r1;
    u32                       temp_r0;
    BtlBossPlayer01RGCallback temp_r1_2;
    BtlBossPlayer01RG*        rg;

    rg = task->data;
    if (data_ov023_020f7c60 != 0) {
        return 1;
    }
    temp_r0 = (u32)CombatActor_PopPendingCommand((void*)&rg->actor);
    switch (temp_r0) {
        default:
            break;
        case 1:
            func_ov023_020f4998((void*)&rg->actor);
            break;
        case 2:
            func_ov023_020f4998((void*)&rg->actor);
            break;
        case 3:
            BtlEnmAi_ResetState((void*)rg);
            rg->actor.zVelocity = 0;
            rg->actor.zGravity  = 0;
            rg->unk_1D4         = func_ov023_020f4af4;
            rg->unk_1D0         = 0;
            rg->unk_1CC         = 0;
            break;
        case 6:
            BtlEnmAi_ResetState((void*)rg);
            rg->actor.zVelocity = 0;
            rg->actor.zGravity  = 0;
            rg->unk_1D4         = func_ov023_020f52bc;
            rg->unk_1D0         = 0;
            rg->unk_1CC         = 0;
            break;
    }
    temp_r1 = rg->unk_1C8;
    if ((s32)temp_r1 > 0) {
        rg->unk_1C8 = (s16)(temp_r1 - 1);
    }
    temp_r1_2 = rg->unk_1D4;
    if (temp_r1_2 != NULL) {
        temp_r1_2(rg);
    }
    BtlEnmAi_UpdateSub((void*)rg);
    return (rg->unk_1D8);
}

s32 func_ov023_020f550c(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_RenderNoise((void*)task->data);
    return 1;
}

s32 func_ov023_020f5520(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_ReleaseNoise((void*)task->data);
    return 1;
}

s32 func_ov023_020f5534(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov023_020f7774;
    return stages.iter[arg3](pool, task, arg2);
}

u16 func_ov023_020f557c(s32 arg0) {
    if (arg0 < 0x1000) {
        return 0U;
    }
    if (arg0 < 0x4000) {
        return 6U;
    }
    if (arg0 < 0x7000) {
        return 7U;
    }
    if (arg0 < 0x9000) {
        return 1U;
    }
    if (arg0 < 0xC000) {
        return 4U;
    }
    if (arg0 < 0xF000) {
        return 3U;
    }
    return 0U;
}

u16 func_ov023_020f55c8(BtlPiranha* arg0) {
    BattleActor* actor;

    actor = gBattle->player;
    return FX_Atan2Idx(actor->position.y - arg0->position.y, actor->position.x - arg0->position.x);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov023_020f5600(BtlPiranha* arg0, BtlPiranha* arg1) {
    s32 temp_ip;
    s32 temp_r1;
    s32 temp_r2;
    s32 temp_r3;

    temp_ip = arg1->position.x;
    temp_r3 = arg0->position.x;
    if (((s32)(temp_ip - 0x10000) < temp_r3) && (temp_r3 < (s32)(temp_ip + 0x10000))) {
        temp_r2 = arg1->position.y;
        temp_r1 = arg0->position.y;
        if (((s32)(temp_r2 - 0x10000) < temp_r1) && (temp_r1 < (s32)(temp_r2 + 0x10000))) {
            return 1;
        }

        return 0;
    }
    return 0;
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov023_020f5644(BtlPiranha* arg0) {
    s32 var_r5;
    s32 var_r6;

    if ((u32)(arg0->index) < 0xFU) {
        var_r6 = 0;
        var_r5 = 0xF;
    } else {
        var_r6 = 0xF;
        var_r5 = 0x1E;
    }
    if (var_r6 < var_r5) {
    loop_5:
        if ((var_r6 != arg0->index) && (func_ov023_020f5600((void*)arg0, (void*)data_ov023_020f7c64[var_r6]) != 0)) {
            return 1;
        }
        var_r6 += 1;
        if (var_r6 >= var_r5) {

            return 0;
        }
        goto loop_5;
    }
    return 0;
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov023_020f56ac(TaskPool* pool, Task* task, void* args) {
    BattleSpriteAnimation anim;

    u16          temp_r0;
    u16          temp_r5_2;
    u16          temp_ret;
    BattleStage* camera;
    u8           temp_r1;
    BtlPiranha*  piranha;

    piranha = task->data;
    camera  = &gBattle->stages[0];
    MI_CpuSet((void*)piranha, 0U, 0x6CU);
    temp_r1                      = *(const u8*)args;
    piranha->index               = temp_r1;
    data_ov023_020f7c64[temp_r1] = piranha;
    piranha->position.x          = (s32)((RNG_Next(((s32)(camera->width) >> 0xC) - 0x1F) + 0x10) << 0xC);
    piranha->position.y          = (s32)((RNG_Next(((s32)(camera->height) >> 0xC) - 0x1F) + 0x10) << 0xC);
    piranha->angle               = func_ov023_020f55c8(piranha);
    temp_ret                     = RNG_Next(0x78U);
    piranha->moveTimer           = temp_ret / 10;
    BtlSprite_InitAnim((void*)&anim.anim, piranha->sprite.sprite.bits_0_1, (BinIdentifier*)&data_ov023_020f7868);
    temp_r5_2            = func_ov023_020f557c((s32)(piranha->angle));
    temp_r0              = RNG_Next(3U);
    anim.anim.animIndex  = temp_r5_2 + 1;
    anim.anim.unk_20     = temp_r0 + 4;
    anim.anim.unk_1C     = 1;
    anim.anim.bits_10_11 = 0;
    anim.anim.unk_26     = 2;
    anim.anim.unk_28     = 3;
    anim.animTable       = 0;
    anim.anim.unk_02.raw = (anim.anim.unk_02.raw & ~0xC00) | 0xC00;
    BtlSprite_Load((void*)&piranha->sprite, &anim);
    return 1;
}

u16 func_ov023_020f57ec(BattleSprite* arg0) {
    s16 temp_r0;

    temp_r0 = arg0->sprite.animIndex;
    if ((s32)temp_r0 <= 2) {
        return 2U;
    }
    if ((s32)temp_r0 <= 5) {
        return 5U;
    }
    return 8U;
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov023_020f580c(TaskPool* pool, Task* task, void* args) {
    BtlVec2 previous;

    BtlPiranha* piranha;
    s32         var_r8;
    u16         temp_r9;
    u16         temp_ret;
    u16         var_r10;
    u8          temp_r0;

    piranha = task->data;
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 1;
    }
    if (data_ov023_020f7c60 != 0) {
        return 1;
    }
    temp_r0 = piranha->moveTimer;
    if (temp_r0 != 0) {
        piranha->moveTimer = (u8)(temp_r0 - 1);
        BtlMgr_MoveByAngle((void*)&piranha->position, (void*)&piranha->position.y, piranha->angle, 0x119A);
    } else {
        piranha->moveTimer = 0xCU;
        temp_r9            = piranha->angle;
        previous.x         = piranha->position.x;
        previous.y         = piranha->position.y;
        piranha->angle     = func_ov023_020f55c8((void*)piranha);
        if ((RNG_Next(0x80U) >> 6) != 0) {
            var_r10 = RNG_Next(0x2000U);
        } else {
            var_r10 = 0 - RNG_Next(0x2000U);
        }
        var_r8 = 0;
    loop_10:
        BtlMgr_MoveByAngle((void*)&piranha->position, (void*)&piranha->position.y, piranha->angle, 0x119A);
        if (func_ov023_020f5644((void*)piranha) != 0) {
            piranha->position.x = previous.x;
            piranha->position.y = previous.y;
            var_r8 += 1;
            piranha->angle = (u16)(piranha->angle + var_r10);
            if (var_r8 < 4) {
                goto loop_10;
            }
        }
        if (func_02026528(piranha->angle, temp_r9) >= 0x3000) {
            BtlSprite_SetAnim(&piranha->sprite, func_ov023_020f57ec(&piranha->sprite), 0);
        } else if (BtlSprite_SetAnim(&piranha->sprite, func_ov023_020f557c((s32)(piranha->angle)), 0) != 0) {
            temp_ret                          = RNG_Next(0x136U);
            piranha->sprite.sprite.frameTimer = temp_ret / 10 + 1;
        }
    }
    if ((s32)(piranha->position.y) < 0) {
        piranha->position.y = 0;
    }
    BtlSprite_Update(&piranha->sprite);
    return 1;
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov023_020f59bc(TaskPool* pool, Task* task, void* args) {
    VtxXY screen;

    BtlPiranha* piranha;
    s32         temp_r5;

    piranha = task->data;
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 1;
    }
    BtlStage_WorldToScreen(BtlEnmMgr_GetSpriteStageIndex(&piranha->sprite), (void*)&screen.x, (void*)&screen.y,
                           piranha->position.x, piranha->position.y, 0x10000);
    temp_r5 = 0x801FFFFF - piranha->position.y;
    BtlSprite_SetPosition(&piranha->sprite, (s32)screen.x, (s32)screen.y);
    BtlSprite_SetSortKey(&piranha->sprite, temp_r5);
    BtlSprite_Render(&piranha->sprite);
    return 1;
}

s32 func_ov023_020f5a44(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release(&((BtlPiranha*)task->data)->sprite);
    return 1;
}

s32 func_ov023_020f5a58(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov023_020f787c;
    return stages.iter[arg3](pool, task, arg2);
}

s32 func_ov023_020f5aa0(s32 unused0, s8 arg1) {
    s8 index = arg1;
    return EasyTask_CreateTask(&gBattle->mainPool, &data_ov023_020f7870, NULL, 0, NULL, &index);
}

void func_ov023_020f5ae8(BtlFldBoss11RG* rg, BtlFldBoss11RGCallback arg1) {
    rg->state      = arg1;
    rg->stateStep  = 0;
    rg->stateTimer = 0;
}

void func_ov023_020f5afc(void) {
    Display_InitSubBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_256, 0, 1, 0, 0x4084);
    Display_InitSubBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_256, 2, 3, 1, 0x428C);
    g_DisplaySettings.engineState[1].bgSettings[1].priority = 2;
    g_DisplaySettings.engineState[1].bgSettings[2].priority = 2;
    g_DisplaySettings.controls[1].layers |= 6;
}

void func_ov023_020f5ba0(BtlFldBoss11RG* rg) {
    s16 temp_r1;

    if (rg->stateTimer == 0) {
        rg->camera->shakeX = -0x48000;
        rg->stateTimer     = 0x64;
    }
    temp_r1 = rg->stateTimer;
    if ((s32)temp_r1 > 0) {
        func_02026590((void*)((void*)rg->camera + 0x54), 0, (u16)temp_r1);
        rg->stateTimer = (s16)(rg->stateTimer - 1);
    }
    if ((s32)(rg->stateTimer) > 0) {
        return;
    }
    func_ov023_020f5ae8((void*)rg, NULL);
}

void func_ov023_020f5c18(BattleStage* camera) {
    s32 stepX = (camera->targetX - camera->viewX) >> 2;
    s32 stepY = (camera->targetY - camera->focusY) >> 2;
    s32 stepZ = (camera->targetZ - camera->focusZ) >> 2;
    s32 minX;
    s32 maxX;

    if (stepX > 0x2000) {
        stepX = 0x2000;
    } else if (stepX < -0x2000) {
        stepX = -0x2000;
    }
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
    camera->viewX += stepX;
    camera->focusY += stepY;
    camera->focusZ += stepZ;
    camera->viewY = camera->focusZ + (camera->shakeX + camera->focusY);

    minX = camera->left + 0x80000;
    maxX = camera->left + camera->width / 2;
    if (camera->viewX < minX) {
        camera->viewX = minX;
    } else if (camera->viewX > maxX) {
        camera->viewX = maxX;
    }
    if (camera->viewY < 0x178000) {
        camera->viewY = 0x178000;
    } else if (camera->viewY > 0x1A0000) {
        camera->viewY = 0x1A0000;
    }
}

void func_ov023_020f5d24(BtlFldBoss11RG* rg) {
    BattleStage* temp_ip;
    BattleStage* temp_lr;

    temp_ip = (void*)rg->camera;
    Display_SetBGOffset(rg->maps[0].engineId, rg->maps[0].bgLayer, temp_ip->viewX - 0x80000, temp_ip->viewY - 0x60000);
    temp_lr = (void*)rg->camera;
    Display_SetBGOffset(rg->maps[1].engineId, rg->maps[1].bgLayer, temp_lr->viewX - 0x180000, temp_lr->viewY - 0x60000);
}

void func_ov023_020f5e18(BtlFldBoss11RG* rg) {
    BtlSprite_LoadFromTable(1, &rg->sprite, &data_ov023_020f78ac, data_ov023_020f788c, 0U, 4U, 0U);
    BtlSprite_SetPriority(&rg->sprite, 3);
}

void func_ov023_020f5e68(BtlFldBoss11RG* rg) {
    rg->scrollTimer = (u16)(rg->scrollTimer + 1);
    BtlSprite_Update(&rg->sprite);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov023_020f5e84(BtlFldBoss11RG* rg) {
    VtxXY screen;

    BattleSprite* temp_r0_2;
    s16           temp_r2;
    s32           temp_ip;
    s32           temp_r4;
    u16           temp_r1;
    u32           temp_r0;

    temp_r1 = rg->scrollTimer;
    temp_ip = temp_r1 * 0x452;
    temp_r0 = (u32)rg->camera->width;
    temp_r4 = (temp_ip >> 0xC) - (0x30 * (((u32)(temp_ip >> 0xC) >> 0x1F) + ((temp_r1 * 0x452) / 196608)));
    BtlStage_WorldToScreen(1, (void*)&screen.x, (void*)&screen.y, (s32)(temp_r0 + (temp_r0 >> 0x1F)) >> 1, -0x80000, 0);
    temp_r2  = screen.y + temp_r4;
    screen.y = temp_r2;
    BtlSprite_SetPosition(&rg->sprite, (s32)screen.x, (s32)temp_r2);
    BtlSprite_Render(&rg->sprite);
    if (temp_r4 > 0) {
        BtlSprite_SetPosition(&rg->sprite, (s32)screen.x, (s32)(s16)(screen.y - 0x30));
        BtlSprite_Render(&rg->sprite);
    }
    BtlSprite_SetPosition(&rg->sprite, (s32)screen.x, (s32)screen.y);
    BtlSprite_Render(&rg->sprite);
    if (temp_r4 < 0x30) {
        BtlSprite_SetPosition(&rg->sprite, (s32)screen.x, (s32)(s16)(screen.y + 0x30));
        BtlSprite_Render(&rg->sprite);
    }
    temp_r0_2 = &rg->sprite;
    if (data_ov023_020f7c60 != 0) {
        BtlSprite_SetPaletteSource((void*)temp_r0_2, 5);
        return;
    }
    BtlSprite_SetPaletteSource((void*)temp_r0_2, 4);
}

void func_ov023_020f5fc4(BtlFldBoss11RG* rg) {
    BtlSprite_Release(&rg->sprite);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov023_020f5fd4(TaskPool* pool, Task* task, void* args) {
    Data*           temp_r0;
    Data*           temp_r0_2;
    BattleStage*    temp_r3;
    BattleStage*    temp_r3_2;
    BattleStage*    temp_r3_3;
    void*           temp_r1;
    void*           temp_r1_2;
    void*           temp_r1_3;
    void*           temp_r2;
    void*           temp_r2_2;
    BtlFldBoss11RG* rg;
    BgResourceData* tiles;
    BgResourceData* var_r0_2;
    void*           var_r1;
    void*           var_r1_2;
    void*           var_r5;

    rg = task->data;
    MI_CpuSet((void*)rg, 0U, 0xD8U);
    func_ov023_020f5afc();
    rg->camera = &gBattle->stages[1];
    gBattle->stages[1].flags |= 1;
    temp_r0              = DatMgr_LoadPackEntry(1, NULL, 0, (BinIdentifier*)&data_ov023_020f78a4, 1, 0);
    rg->data             = temp_r0;
    var_r1               = Data_GetPackEntryData(temp_r0, 1);
    var_r5               = Data_GetPackEntryData(temp_r0, 2);
    rg->charResources[0] = BgResMgr_AllocCharExtended((void*)g_BgResourceManagers[1], (void*)var_r1,
                                                      g_DisplaySettings.engineState[1].bgSettings[1].charBase, 0, 0x6640);
    rg->charResources[1] = BgResMgr_AllocCharExtended((void*)g_BgResourceManagers[1], (void*)var_r5,
                                                      g_DisplaySettings.engineState[1].bgSettings[2].charBase, 0, 0x6240);
    DMA_Flush();
    DatMgr_ReleaseData((void*)rg->data);
    temp_r0_2         = DatMgr_LoadPackEntry(1, NULL, 0, (BinIdentifier*)&data_ov023_020f78a4, 2, 0);
    rg->data          = temp_r0_2;
    tiles             = Data_GetPackEntryData(temp_r0_2, 1);
    rg->tilePixels[0] = tiles->payload;
    var_r0_2          = Data_GetPackEntryData(rg->data, 2);
    rg->tilePixels[1] = var_r0_2->payload;
    func_0200d1d8(&rg->maps[0], 1, 1, NULL, &rg->tilePixels[0], 1, 1);
    func_0200d1d8(&rg->maps[1], 1, 2, NULL, &rg->tilePixels[1], 1, 1);
    func_0200d858(&rg->maps[0], 0, 1, 0);
    func_0200d858(&rg->maps[1], 0, 1, 0);
    var_r1_2    = Data_GetPackEntryData(rg->data, 3);
    rg->palette = PaletteMgr_AllocPalette((void*)g_PaletteManagers[1], (void*)var_r1_2, 0U, 0, 0xFU);
    if (*(s32*)args == 0) {
        temp_r3           = rg->camera;
        temp_r3->viewX    = (s32)(temp_r3->targetX);
        temp_r3_2         = rg->camera;
        temp_r3_2->focusY = (s32)(temp_r3_2->targetY);
        temp_r3_3         = rg->camera;
        temp_r3_3->focusZ = (s32)(temp_r3_3->targetZ);
        func_ov023_020f5ae8((void*)rg, func_ov023_020f5ba0);
    } else {
        func_ov023_020f5ae8((void*)rg, NULL);
    }
    func_ov023_020f5d24((void*)rg);
    func_ov023_020f5e18((void*)rg);
    return 1;
}

s32 func_ov023_020f6268(TaskPool* pool, Task* task, void* args) {
    BtlFldBoss11RGCallback temp_r1;
    BtlFldBoss11RG*        rg;

    rg = task->data;
    if (gBattle->flags & 0x1000) {
        return 0;
    }
    if (data_ov023_020f7c60 != 0) {
        return 1;
    }
    temp_r1 = rg->state;
    if (temp_r1 != NULL) {
        temp_r1(rg);
    }
    func_ov023_020f5c18((void*)((void*)rg->camera));
    func_ov023_020f5d24((void*)rg);
    func_ov023_020f5e68((void*)rg);
    return 1;
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov023_020f62dc(TaskPool* pool, Task* task, void* args) {
    BtlFldBoss11RG* state = task->data;
    Data*           data  = state->data;
    if (data_ov023_020f7c60 != 0) {
        PaletteMgr_SetSource(g_PaletteManagers[1], state->palette, Data_GetPackEntryData(data, 4));
    } else {
        PaletteMgr_SetSource(g_PaletteManagers[1], state->palette, Data_GetPackEntryData(data, 3));
    }
    func_ov023_020f5e84(state);
    return 1;
}

s32 func_ov023_020f636c(TaskPool* pool, Task* task, void* args) {
    BattleStage*    temp_r2;
    BtlFldBoss11RG* rg;

    rg = task->data;
    BgResMgr_ReleaseChar((void*)g_BgResourceManagers[1], (void*)rg->charResources[0]);
    BgResMgr_ReleaseChar((void*)g_BgResourceManagers[1], (void*)rg->charResources[1]);
    PaletteMgr_ReleaseResource((void*)g_PaletteManagers[1], (void*)rg->palette);
    ScreenMapper_UnbindLayer(1, 1);
    ScreenMapper_UnbindLayer(1, 2);
    DatMgr_ReleaseData((void*)rg->data);
    temp_r2        = (void*)rg->camera;
    temp_r2->flags = (u16)(temp_r2->flags & ~1);
    func_ov023_020f5fc4((void*)rg);
    return 1;
}

s32 func_ov023_020f63ec(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov023_020f7894;
    return stages.iter[arg3](pool, task, arg2);
}

void func_ov023_020f6434(BtlFldBoss11UG* ug, BtlFldBoss11UGCallback arg1) {
    ug->state      = arg1;
    ug->stateStep  = 0;
    ug->stateTimer = 0;
}

void func_ov023_020f644c(void) {
    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 0, 1, 0, 0x4004);
    Display_InitMainBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 2, 3, 1, 0x420C);
    g_DisplaySettings.engineState[0].bgSettings[1].priority = 3;
    g_DisplaySettings.engineState[0].bgSettings[2].priority = 2;
    g_DisplaySettings.controls[0].layers |= 6;
}

void func_ov023_020f64f8(BattleStage* camera) {
    s32 stepX = (camera->targetX - camera->viewX) >> 5;
    s32 stepY = (camera->targetY - camera->focusY) >> 5;
    s32 stepZ = (camera->targetZ - camera->focusZ) >> 2;
    s32 minX;
    s32 maxX;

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
    camera->viewY = camera->focusZ + (camera->shakeX + camera->focusY);

    minX = camera->left + 0x70000;
    maxX = (camera->left - 0x80000) + camera->width;
    if (camera->viewX < minX) {
        camera->viewX = minX;
    } else if (camera->viewX > maxX) {
        camera->viewX = maxX;
    }
    if (camera->viewY < 0x120000) {
        camera->viewY = 0x120000;
    } else if (camera->viewY > 0x190000) {
        camera->viewY = 0x190000;
    }
    camera->viewX += camera->shakeX;
    camera->viewY += camera->shakeY + camera->shakeZ;
}

void func_ov023_020f6624(BtlFldBoss11UG* ug) {
    BattleStage* temp_ip;
    BattleStage* temp_lr;

    temp_ip = (void*)ug->camera;
    Display_SetBGOffset(ug->maps[0].engineId, ug->maps[0].bgLayer, temp_ip->viewX - 0x80000, temp_ip->viewY - 0x60000);
    temp_lr = (void*)ug->camera;
    Display_SetBGOffset(ug->maps[1].engineId, ug->maps[1].bgLayer, temp_lr->viewX - 0x80000, temp_lr->viewY - 0x60000);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov023_020f6718(BtlFldBoss11UG* ug, s32 arg1, u8 arg2, s32 arg3, u16 arg4, s32 arg5) {
    s32             step       = (arg5 * ug->animationTimer) >> 12;
    s32             entryIndex = arg1 + (step % 8) * 3 + 1;
    s32             scroll     = (step / 8) % arg3;
    BgResourceData* tiles      = Data_GetPackEntryData(ug->animationData, entryIndex);
    // Retail still adds the four-byte resource header if the lookup fails.
    u8* pixels   = tiles != NULL ? tiles->payload : (u8*)4;
    s32 rowBytes = arg2 << 5;
    if (scroll != 0) {
        func_02001b44(7, g_BgResourceManagers[0]->vramBase + (ug->charResources[0]->bitmapIndex << 8) + ((arg4 + 0x200) << 5),
                      &pixels[(arg3 - scroll) * rowBytes], scroll * rowBytes);
    }
    if (scroll == arg3) {
        return;
    }
    func_02001b44(7,
                  g_BgResourceManagers[0]->vramBase + (ug->charResources[0]->bitmapIndex << 8) + ((arg4 + 0x200) << 5) +
                      scroll * rowBytes,
                  pixels, (arg3 - scroll) * rowBytes);
}

void func_ov023_020f682c(BtlFldBoss11UG* ug) {
    s32 i;
    for (i = 0; i < 3; i++) {
        func_ov023_020f6718(ug, i, data_ov023_020f7988[i], data_ov023_020f7984[i], ((const u16*)data_ov023_020f78d0)[i],
                            data_ov023_020f78d8[i]);
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov023_020f6898(BtlFldBoss11UG* ug) {
    Data*           temp_r0;
    s32             temp_r1;
    BgResourceData* tiles;

    if (ug->animationTimer % 14 != 0) {
        return;
    }
    temp_r1       = (ug->animationTimer / 14) % 2 + ((ug->animationTimer / 14) / 2 * 2) % 14;
    ug->stepIndex = temp_r1;
    if (temp_r1 >= 0xC) {
        ug->stepIndex = temp_r1 + (((ug->animationTimer / 14) / 2 * 2) / 14 % 2) * 2;
    }
    if ((ug->animationTimer / 14) % 2 == 0) {
        ug->highlightedSprite = (s32)RNG_Next(3U);
    }
    DatMgr_ReleaseData((void*)ug->stepData);
    temp_r0      = DatMgr_LoadPackEntry(1, NULL, 0, (BinIdentifier*)&data_ov023_020f797c, ug->stepIndex + 1, 0);
    ug->stepData = temp_r0;
    tiles        = Data_GetPackEntryData(temp_r0, 1);
    func_02001b44(7, (*g_BgResourceManagers)->vramBase + (ug->charResources[1]->bitmapIndex << 8) + 0x4800, tiles->payload,
                  0x1000);
}

void func_ov023_020f6a20(BtlFldBoss11UG* ug) {
    func_ov023_020f682c((void*)ug);
    func_ov023_020f6898((void*)ug);
    ug->animationTimer = (u16)(ug->animationTimer + 1);
}

void func_ov023_020f6a44(BtlFldBoss11UG* ug) {
    s16 temp_r1;

    if (ug->stateTimer == 0) {
        ug->stateTimer = 0x64;
    }
    temp_r1 = ug->stateTimer;
    if ((s32)temp_r1 > 0) {
        func_02026590(&ug->camera->shakeX, 0, (u16)temp_r1);
        ug->stateTimer = (s16)(ug->stateTimer - 1);
    }
    if ((s32)(ug->stateTimer) > 0) {
        return;
    }
    func_ov023_020f6434((void*)ug, NULL);
}

void func_ov023_020f6ab8(BtlFldBoss11UG* ug) {
    u32 i;
    for (i = 0; i < 2; i++) {
        BtlSprite_LoadFromTable(0, &ug->scrollingSprites[i], &data_ov023_020f7954, data_ov023_020f78f4, (u16)i, 7, 0);
        BtlSprite_SetPriority(&ug->scrollingSprites[i], 3);
    }
}

void func_ov023_020f6b2c(BtlFldBoss11UG* ug) {
    u32 i;
    ug->scrollTimer++;
    for (i = 0; i < 2; i++) {
        BtlSprite_Update(&ug->scrollingSprites[i]);
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov023_020f6b64(BtlFldBoss11UG* ug) {
    VtxXY screen;

    BattleSprite* sprite;
    s32           temp_ip;
    s32           temp_r4;
    u16           temp_r2;

    temp_r2 = ug->scrollTimer;
    temp_ip = temp_r2 * 0x452;
    temp_r4 = (temp_ip >> 0xC) - (0x50 * (((u32)(temp_ip >> 0xC) >> 0x1F) + ((temp_r2 * 0x452) / 327680)));
    BtlStage_WorldToScreen(0, (void*)&screen.x, (void*)&screen.y, 0xF3000, 0, -0x91000);
    screen.y += temp_r4;
    if (temp_r4 < 0x50) {
        BtlSprite_SetPosition(&ug->scrollingSprites[0], (s32)screen.x, (s32)screen.y);
        BtlSprite_Render(&ug->scrollingSprites[0]);
    }
    if (temp_r4 > 0x10) {
        BtlSprite_SetPosition(&ug->scrollingSprites[0], (s32)screen.x, (s32)(s16)(screen.y - 0x50));
        BtlSprite_Render(&ug->scrollingSprites[0]);
    }
    if (temp_r4 < 0x10) {
        BtlSprite_SetPosition(&ug->scrollingSprites[1], (s32)screen.x, (s32)(s16)(screen.y + 0x40));
        BtlSprite_Render(&ug->scrollingSprites[1]);
    }
    if (temp_r4 > 0) {
        BtlSprite_SetPosition(&ug->scrollingSprites[1], (s32)screen.x, (s32)(s16)(screen.y - 0x10));
        BtlSprite_Render(&ug->scrollingSprites[1]);
    }
    sprite = &ug->scrollingSprites[0];
    if (data_ov023_020f7c60 != 0) {
        BtlSprite_SetPaletteSource((void*)sprite, 8);
        return;
    }
    BtlSprite_SetPaletteSource((void*)sprite, 7);
}

void func_ov023_020f6cb0(BtlFldBoss11UG* ug) {
    u32 i;
    for (i = 0; i < 2; i++) {
        BtlSprite_Release(&ug->scrollingSprites[i]);
    }
}

void func_ov023_020f6cd8(BtlFldBoss11UG* ug) {
    u32 i;
    for (i = 0; i < 3; i++) {
        BtlSprite_LoadFromTable(0, &ug->extraSprites[i], (BinIdentifier*)data_ov023_020f795c, data_ov023_020f7904, 0, 4, 0);
        BtlSprite_SetPriority(&ug->extraSprites[i], 3);
    }
}

void func_ov023_020f6d44(BtlFldBoss11UG* ug) {
    u32 i;
    for (i = 0; i < 3; i++) {
        BtlSprite_Update(&ug->extraSprites[i]);
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov023_020f6d6c(BtlFldBoss11UG* ug) {
    VtxXY screen;

    BattleSprite* sprite;
    BattleSprite* var_r9;
    s16           var_r6;
    s32           temp_r3;
    s32           temp_r3_2;
    s32           var_r8;
    u16           var_r0;
    u32           temp_r1;
    u32           temp_r2;
    u32           temp_r2_2;
    u32           temp_r2_3;
    u32           var_r5;

    if ((s32)(ug->stepIndex) >= 0xC) {
        return;
    }
    BtlStage_WorldToScreen(0, (void*)&screen.x, (void*)&screen.y, 0x2A000, 0, -0x70000);
    var_r5 = 0;
    var_r8 = 0;
    do {
        var_r9    = &ug->extraSprites[var_r5];
        temp_r3   = ug->stepIndex;
        temp_r1   = (u32)temp_r3 >> 0x1F;
        var_r0    = temp_r1 + Overlay023_RotateRight((temp_r3 << 0x1F) - temp_r1, 0x1F);
        temp_r2   = (u32)temp_r3 >> 0x1F;
        temp_r3_2 = temp_r2 + Overlay023_RotateRight((temp_r3 << 0x1E) - temp_r2, 0x1E);
        if (var_r5 == ug->highlightedSprite) {
            var_r0 += 4;
        }
        if (((temp_r3_2 < 2) &&
             (temp_r2_2 = var_r5 >> 0x1F, ((temp_r2_2 + Overlay023_RotateRight((var_r5 << 0x1F) - temp_r2_2, 0x1F)) == 0))) ||
            ((temp_r3_2 >= 2) &&
             (temp_r2_3 = var_r5 >> 0x1F, ((temp_r2_3 + Overlay023_RotateRight((var_r5 << 0x1F) - temp_r2_3, 0x1F)) == 1))))
        {
            var_r6 = screen.x;
        } else {
            var_r0 += 2;
            var_r6 = screen.x + 0x29;
        }
        BtlSprite_SetAnimFromTable((void*)var_r9, var_r0, 0);
        BtlSprite_SetPosition((void*)var_r9, (s32)(s16)(var_r6 - 0x10), (s32)(s16)(screen.y + var_r8));
        BtlSprite_SetSortKey((void*)var_r9, 0x7FFFFFFF);
        BtlSprite_Update((void*)var_r9);
        BtlSprite_Render((void*)var_r9);
        var_r5 += 1;
        var_r8 += 0x1B;
    } while (var_r5 < 3U);
    sprite = &ug->extraSprites[0];
    if (data_ov023_020f7c60 != 0) {
        BtlSprite_SetPaletteSource((void*)sprite, 5);
        return;
    }
    BtlSprite_SetPaletteSource((void*)sprite, 4);
}

void func_ov023_020f6ecc(BtlFldBoss11UG* ug) {
    u32 i;
    for (i = 0; i < 3; i++) {
        BtlSprite_Release(&ug->extraSprites[i]);
    }
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov023_020f6ef4(TaskPool* pool, Task* task, void* args) {
    Data*           temp_r0;
    Data*           temp_r0_2;
    BattleStage*    temp_r3;
    BattleStage*    temp_r3_2;
    BattleStage*    temp_r3_3;
    void*           temp_r1;
    void*           temp_r1_2;
    void*           temp_r1_3;
    void*           temp_r1_4;
    void*           temp_r1_5;
    void*           temp_r1_6;
    void*           temp_r1_7;
    void*           temp_r1_8;
    void*           temp_r1_9;
    void*           temp_r2;
    void*           temp_r2_2;
    BtlFldBoss11UG* ug;
    BgResourceData* tiles;
    BgResourceData* var_r0_2;
    BgResourceData* var_r0_3;
    BgResourceData* var_r0_4;
    BgResourceData* var_r0_5;
    BgResourceData* var_r0_6;
    BgResourceData* var_r0_7;
    BgResourceData* var_r0_8;
    void*           var_r1;
    void*           var_r1_2;
    void*           var_r5;

    ug = task->data;
    MI_CpuSet((void*)ug, 0U, 0x288U);
    func_ov023_020f644c();
    ug->camera = &gBattle->stages[0];
    gBattle->stages[0].flags |= 1;
    temp_r0                      = DatMgr_LoadPackEntry(1, NULL, 0, (BinIdentifier*)&data_ov023_020f7944, 1, 0);
    ug->data                     = temp_r0;
    var_r1                       = Data_GetPackEntryData(temp_r0, 1);
    var_r5                       = Data_GetPackEntryData(temp_r0, 2);
    *(s32*)&ug->charResources[0] = BgResMgr_AllocChar32((void*)(*g_BgResourceManagers), (void*)var_r1,
                                                        g_DisplaySettings.engineState[0].bgSettings[1].charBase, 0, 0x4000);
    ug->charResources[1]         = BgResMgr_AllocChar32((void*)(*g_BgResourceManagers), (void*)var_r5,
                                                        g_DisplaySettings.engineState[0].bgSettings[2].charBase, 0, 0x4000);
    DMA_Flush();
    DatMgr_ReleaseData((void*)ug->data);
    temp_r0_2            = DatMgr_LoadPackEntry(1, NULL, 0, (BinIdentifier*)&data_ov023_020f7944, 2, 0);
    ug->data             = temp_r0_2;
    tiles                = Data_GetPackEntryData(temp_r0_2, 1);
    ug->tilePixels[0][0] = tiles->payload;
    var_r0_2             = Data_GetPackEntryData(ug->data, 2);
    ug->tilePixels[0][1] = var_r0_2->payload;
    var_r0_3             = Data_GetPackEntryData(ug->data, 3);
    ug->tilePixels[0][2] = var_r0_3->payload;
    var_r0_4             = Data_GetPackEntryData(ug->data, 4);
    ug->tilePixels[0][3] = var_r0_4->payload;
    var_r0_5             = Data_GetPackEntryData(ug->data, 5);
    ug->tilePixels[1][0] = var_r0_5->payload;
    var_r0_6             = Data_GetPackEntryData(ug->data, 6);
    ug->tilePixels[1][1] = var_r0_6->payload;
    var_r0_7             = Data_GetPackEntryData(ug->data, 7);
    ug->tilePixels[1][2] = var_r0_7->payload;
    var_r0_8             = Data_GetPackEntryData(ug->data, 8);
    ug->tilePixels[1][3] = var_r0_8->payload;
    func_0200d1d8((void*)&ug->maps[0], 0, 1, NULL, (void*)&ug->tilePixels[0][0], 2, 2);
    func_0200d1d8((void*)&ug->maps[1], 0, 2, NULL, (void*)&ug->tilePixels[1][0], 2, 2);
    func_0200d858((void*)&ug->maps[0], 0, 0, 0);
    func_0200d858((void*)&ug->maps[1], 0, 0, 0);
    var_r1_2          = Data_GetPackEntryData(ug->data, 9);
    ug->palette       = PaletteMgr_AllocPalette((void*)(*g_PaletteManagers), (void*)var_r1_2, 0U, 0, 0xFU);
    ug->animationData = DatMgr_LoadRawData(1, NULL, 0, (BinIdentifier*)&data_ov023_020f794c);
    if (*(s32*)args == 0) {
        temp_r3           = ug->camera;
        temp_r3->viewX    = (s32)(temp_r3->targetX);
        temp_r3_2         = ug->camera;
        temp_r3_2->focusY = (s32)(temp_r3_2->targetY);
        temp_r3_3         = ug->camera;
        temp_r3_3->focusZ = (s32)(temp_r3_3->targetZ);
        func_ov023_020f6434((void*)ug, func_ov023_020f6a44);
    } else {
        ug->camera->shakeX = 0;
        func_ov023_020f6434((void*)ug, NULL);
    }
    func_ov023_020f6624((void*)ug);
    func_ov023_020f6ab8((void*)ug);
    func_ov023_020f6cd8((void*)ug);
    return 1;
}

s32 func_ov023_020f72a4(TaskPool* pool, Task* task, void* args) {
    BtlFldBoss11UGCallback temp_r1;
    BtlFldBoss11UG*        ug;

    ug = task->data;
    if (gBattle->flags & 0x1000) {
        return 0;
    }
    if (data_ov023_020f7c60 != 0) {
        return 1;
    }
    temp_r1 = ug->state;
    if (temp_r1 != NULL) {
        temp_r1((void*)ug);
    }
    func_ov023_020f64f8((void*)((void*)ug->camera));
    func_ov023_020f6624((void*)ug);
    func_ov023_020f6a20((void*)ug);
    func_ov023_020f6b2c((void*)ug);
    func_ov023_020f6d44((void*)ug);
    return 1;
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov023_020f7328(TaskPool* pool, Task* task, void* args) {
    BtlFldBoss11UG* state = task->data;
    Data*           data  = state->data;
    if (data_ov023_020f7c60 != 0) {
        PaletteMgr_SetSource(g_PaletteManagers[0], state->palette, Data_GetPackEntryData(data, 10));
    } else {
        PaletteMgr_SetSource(g_PaletteManagers[0], state->palette, Data_GetPackEntryData(data, 9));
    }
    func_ov023_020f6b64(state);
    func_ov023_020f6d6c(state);
    return 1;
}

s32 func_ov023_020f73c0(TaskPool* pool, Task* task, void* args) {
    BattleStage*    temp_r2;
    BtlFldBoss11UG* ug;

    ug = task->data;
    BgResMgr_ReleaseChar((void*)(*g_BgResourceManagers), (void*)ug->charResources[0]);
    BgResMgr_ReleaseChar((void*)(*g_BgResourceManagers), (void*)ug->charResources[1]);
    PaletteMgr_ReleaseResource((void*)(*g_PaletteManagers), (void*)ug->palette);
    ScreenMapper_UnbindLayer(0, 1);
    ScreenMapper_UnbindLayer(0, 2);
    DatMgr_ReleaseData((void*)ug->data);
    DatMgr_ReleaseData((void*)ug->animationData);
    DatMgr_ReleaseData((void*)ug->stepData);
    temp_r2        = (void*)ug->camera;
    temp_r2->flags = (u16)(temp_r2->flags & ~1);
    func_ov023_020f6cb0((void*)ug);
    func_ov023_020f6ecc((void*)ug);
    return 1;
}

s32 func_ov023_020f7458(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov023_020f78e4;
    return stages.iter[arg3](pool, task, arg2);
}
