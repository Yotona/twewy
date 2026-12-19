// Boss04 (USA overlay 19). See docs/ov019-023-decomp.md for validation and matching status.
#include "Battle/Enemy/Boss/Overlay019.h"
#include <nitro/math.h>

const BattleSpriteDesc data_ov019_020fa138 = {&data_ov019_020fa168, data_ov019_020fa190, 0x16, 0xE, 0x200};

const BinIdentifier data_ov019_020fa148 = {3, data_ov019_020fa828};

const BinIdentifier data_ov019_020fa150 = {3, data_ov019_020fa84c};

const BinIdentifier data_ov019_020fa158 = {3, data_ov019_020fa8bc};

const BinIdentifier data_ov019_020fa160 = {3, data_ov019_020fa894};

const BinIdentifier data_ov019_020fa168 = {3, data_ov019_020fa7c4};

const BinIdentifier data_ov019_020fa170 = {3, data_ov019_020fa7e4};

const BinIdentifier data_ov019_020fa178 = {3, data_ov019_020fa870};

const BinIdentifier data_ov019_020fa180 = {3, data_ov019_020fa804};

const BinIdentifier data_ov019_020fa188 = {3, data_ov019_020fa7a4};

const BattleSpriteAnim data_ov019_020fa190[29] = {
    {1, 3, 2,    0},
    {1, 3, 2,    1},
    {1, 3, 2,    2},
    {1, 3, 2,    3},
    {1, 3, 2,    4},
    {1, 3, 2,    5},
    {1, 3, 2,    6},
    {1, 3, 2,    7},
    {1, 3, 2,    8},
    {1, 3, 2,    9},
    {1, 3, 2,  0xA},
    {1, 3, 2,  0xB},
    {1, 3, 2,  0xC},
    {1, 3, 2,  0xD},
    {1, 3, 2,  0xE},
    {1, 3, 2,  0xF},
    {1, 3, 2, 0x10},
    {1, 3, 2, 0x11},
    {1, 3, 2, 0x12},
    {1, 3, 2, 0x13},
    {1, 3, 2, 0x14},
    {1, 3, 2, 0x15},
    {1, 3, 2, 0x16},
    {1, 3, 2, 0x17},
    {1, 3, 2, 0x18},
    {1, 3, 2, 0x19},
    {1, 3, 2, 0x1A},
    {1, 3, 2, 0x1B},
    {1, 3, 2, 0x1C},
};

const BattleSpriteAnim data_ov019_020fa278[6] = {
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 2},
    {1, 3, 2, 3},
    {1, 3, 2, 4},
    {1, 3, 2, 5},
};

const BattleSpriteAnim data_ov019_020fa2a8[1] = {
    {1, 3, 2, 0},
};

const TaskHandle data_ov019_020fa2b0 = {data_ov019_020fa8e4, func_ov019_020f1238, 0x70};

const TaskStages data_ov019_020fa2bc = {
    func_ov019_020f1080,
    func_ov019_020f1184,
    func_ov019_020f11c0,
    func_ov019_020f1224,
};

const TaskHandle data_ov019_020fa2cc = {data_ov019_020fa8fc, func_ov019_020f15c8, 0x7C};

const TaskStages data_ov019_020fa2d8 = {
    func_ov019_020f12c8,
    func_ov019_020f1354,
    func_ov019_020f154c,
    func_ov019_020f15b4,
};

const BattleSpriteAnim data_ov019_020fa2e8[4] = {
    {4, 6, 5, 0},
    {4, 6, 5, 1},
    {4, 6, 5, 5},
    {4, 6, 5, 2},
};

const s32 data_ov019_020fa308[2] = {
    0x00002000,
    0x00002000,
};

const s32 data_ov019_020fa310[2] = {
    0x00000107,
    0x00000108,
};

const s32 data_ov019_020fa318[2] = {
    0x0000011F,
    0x0000011F,
};

const s32 data_ov019_020fa320[2] = {
    0x00004800,
    0x00004800,
};

const s32 data_ov019_020fa328[2] = {
    0x00001E66,
    0x00001CCD,
};

const s32 data_ov019_020fa330[2] = {
    0x00002000,
    0x00002000,
};

const TaskHandle data_ov019_020fa338 = {data_ov019_020fa91c, func_ov019_020f1918, 0xA0};

const TaskStages data_ov019_020fa344 = {
    func_ov019_020f1658,
    func_ov019_020f17c8,
    func_ov019_020f189c,
    func_ov019_020f1904,
};

const BattleSpriteAnim data_ov019_020fa354[2] = {
    {4, 6, 5, 4},
    {4, 6, 5, 3},
};

const s32 data_ov019_020fa364[2] = {
    0x0000019A,
    0x0000019A,
};

const s32 data_ov019_020fa36c[2] = {
    0x00000102,
    0x00000103,
};

const s32 data_ov019_020fa374[2] = {
    0x000000CD,
    0x000000CD,
};

const s32 data_ov019_020fa37c[2] = {
    0x00003B33,
    0x00003800,
};

const s32 data_ov019_020fa384[2] = {
    0x00001800,
    0x00001800,
};

const s32 data_ov019_020fa38c[2] = {
    0x00001800,
    0x00001800,
};

const TaskHandle data_ov019_020fa394 = {data_ov019_020fa940, func_ov019_020f1cd0, 0x9C};

const TaskStages data_ov019_020fa3a0 = {
    func_ov019_020f1a00,
    func_ov019_020f1b84,
    func_ov019_020f1c54,
    func_ov019_020f1cbc,
};

const BattleSpriteAnim data_ov019_020fa3b0[2] = {
    {4, 6, 5, 4},
    {4, 6, 5, 3}
};

// Retail word between the two animation tables.
const u16 data_ov019_020fa3c0 = 0x30;

const BattleSpriteAnim data_ov019_020fa3c2[1] = {
    {7, 9, 8, 0}
};

const u16 data_ov019_020fa3ca = 0;

const TaskHandle data_ov019_020fa3cc = {data_ov019_020fa964, func_ov019_020f1f58, 0x78};

const TaskStages data_ov019_020fa3d8 = {
    func_ov019_020f1db8,
    func_ov019_020f1e78,
    func_ov019_020f1edc,
    func_ov019_020f1f44,
};

const TaskHandle data_ov019_020fa3e8 = {data_ov019_020fa980, func_ov019_020f21f4, 0x7C};

const TaskStages data_ov019_020fa3f4 = {
    func_ov019_020f1fe8,
    func_ov019_020f20b0,
    func_ov019_020f2148,
    func_ov019_020f21bc,
};

const BattleSpriteAnim data_ov019_020fa404[2] = {
    {0xA, 0xC, 0xB, 0},
    {0xA, 0xC, 0xB, 1},
};

const TaskHandle data_ov019_020fa414 = {data_ov019_020fa998, func_ov019_020f2740, 0x94};

const TaskStages data_ov019_020fa420 = {
    func_ov019_020f22b0,
    func_ov019_020f25a0,
    func_ov019_020f26b8,
    func_ov019_020f272c,
};

const BattleSpriteAnim data_ov019_020fa430[4] = {
    {10, 12, 11, 2},
    {10, 12, 11, 3},
    {10, 12, 11, 4},
    {10, 12, 11, 5}
};

const u32 data_ov019_020fa450 = 5;

const TaskStages data_ov019_020fa454 = {
    func_ov019_020f27c0,
    func_ov019_020f2818,
    func_ov019_020f2964,
    func_ov019_020f296c,
};

const TaskHandle data_ov019_020fa464 = {data_ov019_020fa9b4, func_ov019_020f299c, 0x10};

const u32 data_ov019_020fa470[6] = {0x1E, 0, 0xF0, 0x1000, 0x19A, 0x14};

const TaskStages data_ov019_020fa488 = {
    func_ov019_020f29e4,
    func_ov019_020f3020,
    func_ov019_020f3078,
    func_ov019_020f309c,
};

const TaskHandle data_ov019_020fa498 = {data_ov019_020fa9cc, func_ov019_020f317c, 0x3C};

const u8 data_ov019_020fa4a4[4] = {10, 14, 15, 16};

const TaskHandle data_ov019_020fa4a8 = {data_ov019_020fa9e0, func_ov019_020f59bc, 0x22B0};

const TaskStages data_ov019_020fa4b4 = {
    func_ov019_020f57f0,
    func_ov019_020f58fc,
    func_ov019_020f597c,
    func_ov019_020f599c,
};

const OamCellBounds data_ov019_020fa4c4 = {512, 512, -512, -512};

const SpriteAnimation data_ov019_020fa4d4 = {
    .bits_0_1   = 1,
    .dataType   = 1,
    .bits_7_9   = 5,
    .bits_12_13 = 1,
    .unk_02.raw = 0x800,
    .unk_20     = 10,
    .unk_22     = 2,
    .animIndex  = 1,
};

const SpriteAnimation data_ov019_020fa500 = {
    .bits_0_1   = 1,
    .dataType   = 1,
    .bits_7_9   = 5,
    .bits_12_13 = 1,
    .unk_02.raw = 0x800,
    .unk_20     = 0,
    .unk_22     = 2,
    .animIndex  = 1,
};

const s32 data_ov019_020fa52c[36] = {
    0x00000000, 0x00000007, 0x00000008, 0x00000009, 0x00000004, 0x00000005, 0x00000006, 0x0000000A, 0x0000000B,
    0x0000000D, 0x0000000E, 0x0000000F, 0x00000011, 0x0000000A, 0x0000000B, 0x0000000D, 0x0000000E, 0x0000000F,
    0x00000011, 0x00000012, 0x00000013, 0x00000014, 0x00000015, 0x00000016, 0x00000007, 0x00000008, 0x00000009,
    0x00000012, 0x00000013, 0x00000015, 0x00000017, 0x00000018, 0x00000019, 0x0000001A, 0x0000001B, 0x0000001C,
};

const u32 data_ov019_020fa5bc[4] = {
    0x00480100,
    0x0140FFC0,
    0x00000040,
    0x00000096,
};

const u16 data_ov019_020fa5cc[8] = {336, 248, 272, 128, 96, 128, 96, 0};

const BtlBoss04SpriteDepths data_ov019_020fa5dc = {
    .values = {3, 2, 1}
};

const OamCellBounds data_ov019_020fa5e8 = {512, 512, -512, -512};

const TaskStages data_ov019_020fa5f8 = {
    func_ov019_020f8f8c,
    func_ov019_020f9104,
    func_ov019_020f9194,
    func_ov019_020f91f0,
};

const BtlBoss04UGStateTable data_ov019_020fa608 = {
    .steps = {func_ov019_020f7970, func_ov019_020f7ad0, func_ov019_020f7c2c, func_ov019_020f8080, func_ov019_020f8228},
};

const SpriteAnimation data_ov019_020fa61c = {
    .bits_0_1   = 1,
    .dataType   = 1,
    .bits_7_9   = 5,
    .bits_12_13 = 1,
    .unk_02.raw = 0x800,
    .unk_1C     = 1,
    .unk_20     = 7,
    .unk_22     = 2,
    .unk_26     = 2,
    .unk_28     = 3,
    .animIndex  = 1,
};

const SpriteAnimation data_ov019_020fa648 = {
    .bits_0_1   = 0,
    .dataType   = 1,
    .bits_7_9   = 5,
    .bits_12_13 = 1,
    .unk_02.raw = 0x800,
    .unk_1C     = 4,
    .unk_20     = 8,
    .unk_22     = 2,
    .unk_26     = 5,
    .unk_28     = 6,
    .animIndex  = 1,
};

const SpriteAnimation data_ov019_020fa674 = {
    .bits_0_1   = 0,
    .dataType   = 1,
    .bits_7_9   = 5,
    .bits_12_13 = 1,
    .unk_02.raw = 0x800,
    .unk_1C     = 1,
    .unk_20     = 7,
    .unk_22     = 2,
    .unk_26     = 2,
    .unk_28     = 3,
    .animIndex  = 1,
};

const u16 data_ov019_020fa6a0[36] = {0, 0, 1, 2, 0, 1, 2, 0, 1, 2, 0, 1, 2, 0, 1, 2, 0, 1,
                                     2, 0, 1, 2, 3, 0, 0, 1, 2, 0, 1, 2, 0, 1, 2, 3, 4, 5};

const u16 data_ov019_020fa6e8[36] = {1,  4,  4,  4,  7,  7,  7,  10, 10, 10, 13, 13, 13, 16, 16, 16, 19, 19,
                                     19, 22, 22, 22, 22, 25, 28, 28, 28, 31, 31, 31, 34, 34, 34, 34, 34, 34};

const u8 data_ov019_020fa730[4] = {7, 11, 12, 13};

const TaskHandle data_ov019_020fa734 = {data_ov019_020fa9f8, func_ov019_020f923c, 0x138C};

const u8 data_ov019_020fa740[36] = {24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 48, 48, 48, 48, 48,
                                    48, 3,  3,  3,  3,  24, 24, 24, 24, 3,  3,  3,  24, 24, 24, 24, 24, 24};

const TaskHandle data_ov019_020fa764 = {data_ov019_020faa0c, func_ov019_020f9898, 0x4C};

const TaskStages data_ov019_020fa770 = {
    func_ov019_020f9558,
    func_ov019_020f9734,
    func_ov019_020f9780,
    func_ov019_020f9838,
};

const TaskHandle data_ov019_020fa780 = {data_ov019_020faa20, func_ov019_020fa0d4, 0x54};

const TaskStages data_ov019_020fa78c = {
    func_ov019_020f9cd0,
    func_ov019_020f9f70,
    func_ov019_020f9fbc,
    func_ov019_020fa074,
};

const BattleSpriteDesc* data_ov019_020fa7a0[1] = {
    &data_ov019_020fa138,
};

char data_ov019_020fa7a4[32] = "Apl_Mor/Grp_BtlBoss04_exp1.bin";

char data_ov019_020fa7c4[32] = "Apl_Mor/Grp_BtlBoss04OBJ_RG.bin";

char data_ov019_020fa7e4[32] = "Apl_Mor/Grp_BtlBoss04OBJ_UG.bin";

char data_ov019_020fa804[36] = "Apl_Mor/Grp_BtlBoss04_effect.bin";

char data_ov019_020fa828[36] = "Apl_Mor/Grp_BtlFldBoss04_RG_0.bin";

char data_ov019_020fa84c[36] = "Apl_Mor/Grp_BtlFldBoss04_UG_0.bin";

char data_ov019_020fa870[36] = "Apl_Mor/Grp_Boss04OBJ_UG_Upper.bin";

char data_ov019_020fa894[40] = "Apl_Mor/Grp_BtlFldBoss04_Rain_UG.bin";

char data_ov019_020fa8bc[40] = "Apl_Mor/Grp_BtlFldBoss04_Rain_RG.bin";

char data_ov019_020fa8e4[24] = "Tsk_BtlBoss04_EffPunch";

char data_ov019_020fa8fc[32] = "Tsk_BtlBoss04_EffLightBallLrg";

char data_ov019_020fa91c[36] = "Tsk_BtlBoss04_EffLightBallSml_RG";

char data_ov019_020fa940[36] = "Tsk_BtlBoss04_EffLightBallSml_UG";

char data_ov019_020fa964[28] = "Tsk_BtlBoss04_EffLightning";

char data_ov019_020fa980[24] = "Tsk_BtlBoss04_EffAbsorb";

char data_ov019_020fa998[28] = "Tsk_BtlBoss04_EffParticle";

char data_ov019_020fa9b4[24] = "Tsk_BtlBoss04_Lightning";

char data_ov019_020fa9cc[20] = "Tsk_BtlBoss04_Rain";

char data_ov019_020fa9e0[20] = "Tsk_BtlBoss04._RG";

u32 data_ov019_020fa9f4[1] = {
    0x00000001,
};

char data_ov019_020fa9f8[20] = "Tsk_BtlBoss04_UG";

char data_ov019_020faa0c[20] = "Tsk_BtlFldBoss04_RG";

char data_ov019_020faa20[32] = "Tsk_BtlFldBoss04_UG";

// Retail loads the word-slot addresses separately. Keep their byte-backed
// declarations: scalar declarations make MWCC share a pooled BSS base.
s8                   data_ov019_020faa40[4];
u8                   data_ov019_020faa44[4];
u8                   data_ov019_020faa58[4];
u8                   data_ov019_020faa4c[4];
BtlBoss04UGFieldSlot data_ov019_020faa60;
u8                   data_ov019_020faa48[4];
u8                   data_ov019_020faa5c[4];
u8                   data_ov019_020faa54[4];
u8                   data_ov019_020faa50[4];

s32 func_ov019_020f1080(TaskPool* pool, Task* task, void* args) {
    BtlBoss04EffectArgs* effectArgs = args;
    s32                  temp_r6;
    BtlBoss04EffPunch*   punch;
    BattleActor*         mainActor;

    punch     = task->data;
    mainActor = gBattle->player;
    MI_CpuSet((void*)punch, 0U, 0x70U);
    punch->owner    = effectArgs->owner;
    punch->position = *effectArgs->position;
    BtlSprite_LoadFromTable((s32)(effectArgs->owner->sprite.sprite.bits_0_1), (void*)&punch->sprite, &data_ov019_020fa180,
                            data_ov019_020fa2a8, 0U, 0xDU, 0U);
    BtlSprite_SetAnimFromTable((void*)&punch->sprite, 0U, 1);
    temp_r6 = BtlEnmAi_AttackAt(0xFEU, (void*)punch->owner, punch->position.x, punch->position.y, punch->position.z);
    BtlEnmAi_PlaySe((void*)punch->owner, 0x2C8);
    if (temp_r6 == 1) {
        BtlEnmAi_PlaySe((void*)punch->owner, 0x2C9);
    } else {
        BtlHit_Stagger((s32)(punch->sprite.sprite.bits_0_1), (void*)mainActor, 0);
    }
    BtlPsy_FldShake_CreateTask();
    return 1;
}

s32 func_ov019_020f1184(TaskPool* pool, Task* task, void* args) {
    BtlBoss04EffPunch* punch;

    punch = task->data;
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 0;
    }
    if (SpriteMgr_IsAnimationFinished((void*)((Sprite*)punch)) != 0) {
        return 0;
    }
    BtlSprite_Update((void*)((BattleSprite*)punch));
    return 1;
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov019_020f11c0(TaskPool* pool, Task* task, void* args) {
    struct {
        s16 y;
        s16 x;
    } screen;

    BtlBoss04EffPunch* punch;

    punch = task->data;
    BtlStage_WorldToScreen(BtlEnmMgr_GetSpriteStageIndex((void*)punch), &screen.x, &screen.y, punch->position.x,
                           punch->position.y, punch->position.z);
    BtlSprite_SetPosition((void*)&punch->sprite, (s32)screen.x, (s32)screen.y);
    BtlSprite_SetSortKey((void*)&punch->sprite, 0x7FFFFFFF);
    BtlSprite_Render((void*)&punch->sprite);
    return 1;
}

s32 func_ov019_020f1224(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release((void*)((BattleSprite*)task->data));
    return 1;
}

s32 func_ov019_020f1238(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov019_020fa2bc;
    return stages.iter[arg3](pool, task, arg2);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov019_020f1280(BtlBoss04UG* ug, s32 x, s32 y, s32 z) {
    BtlBoss04EffectArgs effectArgs;
    Vec                 position;

    position.x          = x;
    position.y          = y;
    position.z          = z;
    effectArgs.owner    = (BattleEnemyActor*)ug;
    effectArgs.position = &position;
    return EasyTask_CreateTask(BtlEnmMgr_GetActorPool((void*)ug), &data_ov019_020fa2b0, NULL, 0, NULL, &effectArgs);
}

s32 func_ov019_020f12c8(TaskPool* pool, Task* task, void* args) {
    BtlBoss04EffectArgs*      effectArgs = args;
    BtlBoss04EffLightBallLrg* ball;

    ball = task->data;
    MI_CpuSet((void*)ball, 0U, 0x7CU);
    ball->owner    = effectArgs->owner;
    ball->position = *effectArgs->position;
    BtlSprite_LoadFromTable((s32)(effectArgs->owner->sprite.sprite.bits_0_1), (void*)&ball->sprite, &data_ov019_020fa180,
                            data_ov019_020fa2e8, 0U, 0xDU, 0U);
    BtlSprite_SetAnimFromTable((void*)&ball->sprite, 0U, 1);
    return 1;
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov019_020f1354(TaskPool* pool, Task* task, void* args) {
    BtlBoss04EffLightBallLrg* ball;
    BattleEnemyActor*         owner;

    ball  = task->data;
    owner = ball->owner;
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 0;
    }
    switch (ball->unk_78) {
        case 0:
            if (ball->unk_70 == 0) {
                BtlSprite_SetAnimFromTable((void*)((BattleSprite*)ball), 0U, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)((Sprite*)ball)) == 0) {
                ball->unk_70 = (s32)(ball->unk_70 + 1);
            } else {
                ball->unk_70 = 0;
                ball->unk_78 = (u32)(ball->unk_78 + 1);
            }

            BtlSprite_Update((void*)((BattleSprite*)ball));
            return 1;
        case 1:
            if (ball->unk_70 == 0) {
                BtlSprite_SetAnimFromTable((void*)((BattleSprite*)ball), 1U, 0);
            }
            ball->unk_70 = (s32)(ball->unk_70 + 1);
            if (BtlEnmMgr_IsSubScreen((void*)ball) != 0) {
                if (owner->sprite.animTableIndex == 0x14) {
                    ball->unk_70 = 0;
                    ball->unk_78 = (u32)(ball->unk_78 + 1);
                }
                if ((BtlEnmAi_IsBusy((void*)owner) != 0) || (owner->sprite.animTableIndex == 0x15)) {
                    ball->unk_70 = 0;
                    ball->unk_78 = (u32)(ball->unk_78 + 2);
                }
            } else {
                if (owner->sprite.animTableIndex == 0x15) {
                    ball->unk_70 = 0;
                    ball->unk_78 = (u32)(ball->unk_78 + 1);
                }
                if ((BtlEnmAi_IsBusy((void*)owner) != 0) || (owner->sprite.animTableIndex == 0x1D)) {
                    ball->unk_70 = 0;
                    ball->unk_78 = (u32)(ball->unk_78 + 2);
                }
            }

            BtlSprite_Update((void*)((BattleSprite*)ball));
            return 1;
        case 2:
            if (ball->unk_70 == 0) {
                BtlSprite_SetAnimFromTable((void*)((BattleSprite*)ball), 2U, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)((Sprite*)ball)) != 0) {
                return 0;
            }
            ball->unk_70 = (s32)(ball->unk_70 + 1);

            BtlSprite_Update((void*)((BattleSprite*)ball));
            return 1;
        case 3:
            if (ball->unk_70 == 0) {
                BtlSprite_SetAnimFromTable((void*)((BattleSprite*)ball), 3U, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)((Sprite*)ball)) != 0) {
                return 0;
            }
            ball->unk_70 = (s32)(ball->unk_70 + 1);

            BtlSprite_Update((void*)((BattleSprite*)ball));
            return 1;
        default:
            BtlSprite_Update((void*)((BattleSprite*)ball));
            return 1;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov019_020f154c(TaskPool* pool, Task* task, void* args) {
    struct {
        s16 y;
        s16 x;
    } screen;

    BtlBoss04EffLightBallLrg* ball;

    ball = task->data;
    BtlStage_WorldToScreen(BtlEnmMgr_GetSpriteStageIndex((void*)ball), &screen.x, &screen.y, ball->position.x,
                           ball->position.y, ball->position.z);
    BtlSprite_SetPosition((void*)&ball->sprite, (s32)screen.x, (s32)screen.y);
    BtlSprite_SetSortKey((void*)&ball->sprite, 0x7FDFFFFF);
    BtlSprite_Render((void*)&ball->sprite);
    return 1;
}

s32 func_ov019_020f15b4(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release((void*)((BattleSprite*)task->data));
    return 1;
}

s32 func_ov019_020f15c8(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov019_020fa2d8;
    return stages.iter[arg3](pool, task, arg2);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov019_020f1610(BattleEnemyActor* enemy, s32 x, s32 y, s32 z) {
    BtlBoss04EffectArgs effectArgs;
    Vec                 position;

    position.x          = x;
    position.y          = y;
    position.z          = z;
    effectArgs.owner    = (BattleEnemyActor*)enemy;
    effectArgs.position = &position;
    return EasyTask_CreateTask(BtlEnmMgr_GetActorPool((void*)enemy), &data_ov019_020fa2cc, NULL, 0, NULL, &effectArgs);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov019_020f1658(TaskPool* pool, Task* task, void* args) {
    const BtlBoss04EffectVariantArgs* effectArgs = args;
    s16                               temp_r0_2;
    s16                               temp_r2_2;
    void*                             temp_r2;
    BtlBoss04EffLightBallSmlRG*       temp_r4;

    temp_r4 = task->data;
    MI_CpuSet((void*)temp_r4, 0U, 0xA0U);
    temp_r4->owner    = effectArgs->owner;
    temp_r2           = effectArgs->owner;
    temp_r4->unk_64   = *(u16*)&((BattleActor*)temp_r2)->baseArgs.power;
    temp_r4->unk_66   = *(u16*)&((BattleActor*)temp_r2)->baseArgs.comboFrames;
    temp_r4->unk_68   = *(u16*)&((BattleActor*)temp_r2)->baseArgs.powerPercent;
    temp_r4->unk_6A   = *(u16*)&((BattleActor*)temp_r2)->baseArgs.effectPercent;
    temp_r4->position = *effectArgs->position;
    temp_r4->unk_90   = effectArgs->position->z;
    BtlSprite_LoadFromTable((s32)effectArgs->owner->sprite.sprite.bits_0_1, (void*)&temp_r4->sprite, &data_ov019_020fa180,
                            data_ov019_020fa354, (u16)effectArgs->variant, 0xDU, 0x20U);
    BtlSprite_SetAnimFromTable((void*)&temp_r4->sprite, (u16)effectArgs->variant, 0);
    temp_r2_2       = temp_r4->sprite.animTableIndex;
    temp_r4->unk_78 = (s32)(data_ov019_020fa308[temp_r4->sprite.animTableIndex] +
                            RNG_Next((data_ov019_020fa330[temp_r2_2] - data_ov019_020fa308[temp_r2_2]) + 1));
    temp_r0_2       = temp_r4->sprite.animTableIndex;
    temp_r4->unk_80 = (s32)(0 - (data_ov019_020fa328[temp_r4->sprite.animTableIndex] +
                                 RNG_Next((data_ov019_020fa320[temp_r0_2] - data_ov019_020fa328[temp_r0_2]) + 1)));
    temp_r4->unk_8C = (s32)data_ov019_020fa318[temp_r4->sprite.animTableIndex];
    BtlEnmAi_PlaySe((void*)temp_r4->owner, 0x2D1);
    return 1;
}

s32 func_ov019_020f17c8(TaskPool* pool, Task* task, void* args) {
    s32                         temp_r2;
    BtlBoss04EffLightBallSmlRG* temp_r4;
    void*                       temp_r5;

    temp_r4 = task->data;
    temp_r5 = temp_r4->owner;
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 0;
    }
    if (BtlEnmAi_IsBusy((void*)temp_r5) != 0) {
        return 0;
    }
    temp_r4->unk_80     = (s32)(temp_r4->unk_80 + temp_r4->unk_8C);
    temp_r4->position.x = (s32)(temp_r4->position.x + temp_r4->unk_78);
    temp_r2             = temp_r4->position.z + temp_r4->unk_80;
    temp_r4->position.z = temp_r2;
    if (BtlEnmAi_AttackAtWithArgs((u16)data_ov019_020fa310[temp_r4->sprite.animTableIndex], (void*)&temp_r4->unk_64,
                                  temp_r4->position.x, temp_r4->position.y, temp_r2) == 1)
    {
        BtlEnmAi_PlaySe((void*)temp_r5, 0x2D3);
    }
    if ((s32)(temp_r4->position.z) > (s32)(temp_r4->unk_90)) {
        return 0;
    }
    temp_r4->unk_94 = (s32)(temp_r4->unk_94 + 1);
    BtlSprite_Update((void*)&temp_r4->sprite);
    return 1;
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov019_020f189c(TaskPool* pool, Task* task, void* args) {
    struct {
        s16 y;
        s16 x;
    } screen;

    BtlBoss04EffLightBallSmlRG* temp_r4;

    temp_r4 = task->data;
    BtlStage_WorldToScreen(BtlEnmMgr_GetSpriteStageIndex((void*)temp_r4), &screen.x, &screen.y, temp_r4->position.x,
                           temp_r4->position.y, temp_r4->position.z);
    BtlSprite_SetPosition((void*)&temp_r4->sprite, (s32)screen.x, (s32)screen.y);
    BtlSprite_SetSortKey((void*)&temp_r4->sprite, 0x7FE00FFF);
    BtlSprite_Render((void*)&temp_r4->sprite);
    return 1;
}

s32 func_ov019_020f1904(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release((void*)((BattleSprite*)task->data));
    return 1;
}

s32 func_ov019_020f1918(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov019_020fa344;
    return stages.iter[arg3](pool, task, arg2);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov019_020f1960(BtlBoss04RG* rg, s32 x, s32 y, s32 z) {
    BtlBoss04EffectVariantArgs effectArgs;
    Vec                        position;

    position.x          = x;
    position.y          = y;
    position.z          = z;
    effectArgs.owner    = (BattleEnemyActor*)rg;
    effectArgs.position = &position;
    effectArgs.variant  = 0;
    return EasyTask_CreateTask(BtlEnmMgr_GetActorPool((void*)rg), &data_ov019_020fa338, NULL, 0, NULL, &effectArgs);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov019_020f19b0(BtlBoss04RG* rg, s32 x, s32 y, s32 z) {
    BtlBoss04EffectVariantArgs effectArgs;
    Vec                        position;

    position.x          = x;
    position.y          = y;
    position.z          = z;
    effectArgs.owner    = (BattleEnemyActor*)rg;
    effectArgs.position = &position;
    effectArgs.variant  = 1;
    return EasyTask_CreateTask(BtlEnmMgr_GetActorPool((void*)rg), &data_ov019_020fa338, NULL, 0, NULL, &effectArgs);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov019_020f1a00(TaskPool* pool, Task* task, void* args) {
    BtlBoss04EffectVariantArgs* effectArgs = args;
    s16                         temp_r0_2;
    s16                         temp_r2_2;
    void*                       temp_r2;
    BtlBoss04EffLightBallSmlUG* temp_r4;

    temp_r4 = task->data;
    MI_CpuSet((void*)temp_r4, 0U, 0x9CU);
    temp_r4->owner    = effectArgs->owner;
    temp_r2           = effectArgs->owner;
    temp_r4->unk_64   = *(u16*)&((BattleActor*)temp_r2)->baseArgs.power;
    temp_r4->unk_66   = *(u16*)&((BattleActor*)temp_r2)->baseArgs.comboFrames;
    temp_r4->unk_68   = *(u16*)&((BattleActor*)temp_r2)->baseArgs.powerPercent;
    temp_r4->unk_6A   = *(u16*)&((BattleActor*)temp_r2)->baseArgs.effectPercent;
    temp_r4->position = *effectArgs->position;
    BtlSprite_LoadFromTable((s32)(effectArgs->owner->sprite.sprite.bits_0_1), (void*)&temp_r4->sprite, &data_ov019_020fa180,
                            data_ov019_020fa3b0, (u16)(s32)(u16)effectArgs->variant, 0xDU, 0x20U);
    BtlSprite_SetAnimFromTable((void*)&temp_r4->sprite, (u16)effectArgs->variant, 0);
    temp_r2_2       = temp_r4->sprite.animTableIndex;
    temp_r4->unk_78 = (s32)(data_ov019_020fa364[temp_r4->sprite.animTableIndex] +
                            RNG_Next((data_ov019_020fa38c[temp_r2_2] - data_ov019_020fa364[temp_r2_2]) + 1));
    temp_r0_2       = temp_r4->sprite.animTableIndex;
    temp_r4->unk_80 = (s32)(0 - (data_ov019_020fa384[temp_r4->sprite.animTableIndex] +
                                 RNG_Next((data_ov019_020fa37c[temp_r0_2] - data_ov019_020fa384[temp_r0_2]) + 1)));
    temp_r4->unk_8C = (s32)data_ov019_020fa374[temp_r4->sprite.animTableIndex];
    if (RNG_Next(2U) != 0) {
        temp_r4->unk_78 = (s32)(temp_r4->unk_78 * -1);
    }
    BtlEnmAi_PlaySe((void*)temp_r4->owner, 0x2D1);
    return 1;
}

s32 func_ov019_020f1b84(TaskPool* pool, Task* task, void* args) {
    s32                         temp_r2;
    BtlBoss04EffLightBallSmlUG* temp_r4;
    void*                       temp_r5;

    temp_r4 = task->data;
    temp_r5 = temp_r4->owner;
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 0;
    }
    if (BtlEnmAi_IsBusy((void*)temp_r5) != 0) {
        return 0;
    }
    temp_r4->unk_80     = (s32)(temp_r4->unk_80 + temp_r4->unk_8C);
    temp_r4->position.x = (s32)(temp_r4->position.x + temp_r4->unk_78);
    temp_r2             = temp_r4->position.z + temp_r4->unk_80;
    temp_r4->position.z = temp_r2;
    if (BtlEnmAi_AttackAtWithArgs((u16)data_ov019_020fa36c[temp_r4->sprite.animTableIndex], (void*)&temp_r4->unk_64,
                                  temp_r4->position.x, temp_r4->position.y, temp_r2) == 1)
    {
        BtlEnmAi_PlaySe((void*)temp_r5, 0x2D3);
    }
    if ((s32)(temp_r4->position.z) >= 0) {
        return 0;
    }
    temp_r4->unk_90 = (s32)(temp_r4->unk_90 + 1);
    BtlSprite_Update((void*)&temp_r4->sprite);
    return 1;
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov019_020f1c54(TaskPool* pool, Task* task, void* args) {
    struct {
        s16 y;
        s16 x;
    } screen;

    BtlBoss04EffLightBallSmlUG* temp_r4;

    temp_r4 = task->data;
    BtlStage_WorldToScreen(BtlEnmMgr_GetSpriteStageIndex((void*)temp_r4), &screen.x, &screen.y, temp_r4->position.x,
                           temp_r4->position.y, temp_r4->position.z);
    BtlSprite_SetPosition((void*)&temp_r4->sprite, (s32)screen.x, (s32)screen.y);
    BtlSprite_SetSortKey((void*)&temp_r4->sprite, 0x7FE00FFF);
    BtlSprite_Render((void*)&temp_r4->sprite);
    return 1;
}

s32 func_ov019_020f1cbc(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release((void*)((BattleSprite*)task->data));
    return 1;
}

s32 func_ov019_020f1cd0(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov019_020fa3a0;
    return stages.iter[arg3](pool, task, arg2);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov019_020f1d18(BtlBoss04UG* ug, s32 x, s32 y, s32 z) {
    BtlBoss04EffectVariantArgs effectArgs;
    Vec                        position;

    position.x          = x;
    position.y          = y;
    position.z          = z;
    effectArgs.owner    = (BattleEnemyActor*)ug;
    effectArgs.position = &position;
    effectArgs.variant  = 0;
    return EasyTask_CreateTask(BtlEnmMgr_GetActorPool((void*)ug), &data_ov019_020fa394, NULL, 0, NULL, &effectArgs);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov019_020f1d68(BtlBoss04UG* ug, s32 x, s32 y, s32 z) {
    BtlBoss04EffectVariantArgs effectArgs;
    Vec                        position;

    position.x          = x;
    position.y          = y;
    position.z          = z;
    effectArgs.owner    = (BattleEnemyActor*)ug;
    effectArgs.position = &position;
    effectArgs.variant  = 1;
    return EasyTask_CreateTask(BtlEnmMgr_GetActorPool((void*)ug), &data_ov019_020fa394, NULL, 0, NULL, &effectArgs);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov019_020f1db8(TaskPool* pool, Task* task, void* args) {
    BtlBoss04EffectArgs*   effectArgs = args;
    void*                  temp_r2;
    BtlBoss04EffLightning* lightning;

    lightning = task->data;
    MI_CpuSet((void*)lightning, 0U, 0x78U);
    lightning->owner    = effectArgs->owner;
    temp_r2             = effectArgs->owner;
    lightning->unk_64   = *(u16*)&((BattleActor*)temp_r2)->baseArgs.power;
    lightning->unk_66   = *(u16*)&((BattleActor*)temp_r2)->baseArgs.comboFrames;
    lightning->unk_68   = *(u16*)&((BattleActor*)temp_r2)->baseArgs.powerPercent;
    lightning->unk_6A   = *(u16*)&((BattleActor*)temp_r2)->baseArgs.effectPercent;
    lightning->position = *effectArgs->position;
    BtlSprite_LoadFromTable((s32)(effectArgs->owner->sprite.sprite.bits_0_1), (void*)&lightning->sprite, &data_ov019_020fa180,
                            data_ov019_020fa3c2, 0U, 0xDU, 0U);
    BtlSprite_SetAnimFromTable((void*)&lightning->sprite, 0U, 1);
    BtlSe_PlayAtMainX(0x2D2, lightning->position.x);
    return 1;
}

s32 func_ov019_020f1e78(TaskPool* pool, Task* task, void* args) {
    BtlBoss04EffLightning* lightning;

    lightning = task->data;
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 0;
    }
    if (SpriteMgr_IsAnimationFinished((void*)((Sprite*)lightning)) != 0) {
        return 0;
    }
    BtlEnmAi_AttackAtWithArgs(0x104U, (void*)&lightning->unk_64, lightning->position.x, lightning->position.y, 0);
    BtlSprite_Update((void*)((BattleSprite*)lightning));
    return 1;
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov019_020f1edc(TaskPool* pool, Task* task, void* args) {
    s32                    screenX;
    s32                    screenY;
    s32                    warp;
    BtlBoss04EffLightning* lightning;

    lightning = task->data;
    screenX   = BtlStage_ToScreenX(BtlEnmMgr_GetSpriteStageIndex((void*)lightning), lightning->position.x);
    screenY =
        BtlStage_ToScreenY(BtlEnmMgr_GetSpriteStageIndex((void*)lightning), lightning->position.y, lightning->position.z);
    warp = 0x7FFFFFFF - lightning->position.y;
    BtlSprite_SetPosition((void*)&lightning->sprite, screenX, screenY);
    BtlSprite_SetSortKey((void*)&lightning->sprite, warp);
    BtlSprite_Render((void*)&lightning->sprite);
    return 1;
}

s32 func_ov019_020f1f44(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release((void*)((BattleSprite*)task->data));
    return 1;
}

s32 func_ov019_020f1f58(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov019_020fa3d8;
    return stages.iter[arg3](pool, task, arg2);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov019_020f1fa0(BtlBoss04UG* ug, s32 x, s32 y, s32 z) {
    BtlBoss04EffectArgs effectArgs;
    Vec                 position;

    position.x          = x;
    position.y          = y;
    position.z          = z;
    effectArgs.owner    = (BattleEnemyActor*)ug;
    effectArgs.position = &position;
    return EasyTask_CreateTask(BtlEnmMgr_GetActorPool((void*)ug), &data_ov019_020fa3cc, NULL, 0, NULL, &effectArgs);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov019_020f1fe8(TaskPool* pool, Task* task, void* args) {
    BtlBoss04EffectArgs* effectArgs = args;
    u32                  temp_r6;
    BtlBoss04EffAbsorb*  absorb;
    BattleEnemyActor*    owner;

    owner   = effectArgs->owner;
    absorb  = task->data;
    temp_r6 = owner->sprite.sprite.bits_0_1;
    MI_CpuSet((void*)absorb, 0U, 0x7CU);
    absorb->owner    = effectArgs->owner;
    absorb->position = *effectArgs->position;
    BtlSprite_LoadFromTable((s32)temp_r6, (void*)&absorb->sprite, &data_ov019_020fa180, data_ov019_020fa404,
                            (u16)(s32)(u16)temp_r6, 0xDU, 0U);
    if (BtlEnmMgr_IsSubScreen((void*)absorb) == 0) {
        BtlPsyMgr_SetAbsorber(absorb->position.x, absorb->position.y, absorb->position.z, (s32)func_ov019_020f6be0,
                              (s32)owner);
    }
    BtlEnmAi_PlaySe((void*)owner, 0x2CE);
    return 1;
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov019_020f20b0(TaskPool* pool, Task* task, void* args) {
    s16                 temp_r0;
    BtlBoss04EffAbsorb* absorb;
    BattleEnemyActor*   owner;

    absorb = task->data;
    owner  = absorb->owner;
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 0;
    }
    if (BtlEnmAi_IsBusy((void*)owner) != 0) {
        return 0;
    }
    if ((absorb->unk_70 - (0xA * (((s32)(absorb->unk_70) / 10)))) == 0) {
        func_ov019_020f2788((void*)owner, (void*)&absorb->position.x);
    }
    temp_r0 = owner->sprite.animTableIndex;
    if ((temp_r0 != 3) && (temp_r0 != 0x1A) && (temp_r0 != 9)) {
        absorb->unk_70 = (u32)(absorb->unk_70 + 1);
        BtlSprite_Update((void*)&absorb->sprite);
        return 1;
    }
    return 0;
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov019_020f2148(TaskPool* pool, Task* task, void* args) {
    VtxXY               screen;
    s32                 warp;
    BtlBoss04EffAbsorb* absorb;

    absorb = task->data;
    BtlStage_WorldToScreen(BtlEnmMgr_GetSpriteStageIndex((void*)absorb), &screen.x, &screen.y, absorb->position.x,
                           absorb->position.y, absorb->position.z);
    warp = 0x7FDFFFFF - absorb->position.y;
    BtlSprite_SetPosition((void*)&absorb->sprite, screen.x, screen.y);
    BtlSprite_SetSortKey((void*)&absorb->sprite, warp);
    BtlSprite_Render((void*)&absorb->sprite);
    return 1;
}

s32 func_ov019_020f21bc(TaskPool* pool, Task* task, void* args) {
    BtlBoss04EffAbsorb* absorb;

    absorb = task->data;
    BtlSprite_Release((void*)&absorb->sprite);
    if (BtlEnmMgr_IsSubScreen((void*)absorb) == 0) {
        BtlPsyMgr_StopAbsorber();
    }
    SndMgr_StopPlayingSE(SEIDX_SE_B004_VACUUM);
    return 1;
}

s32 func_ov019_020f21f4(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov019_020fa3f4;
    return stages.iter[arg3](pool, task, arg2);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov019_020f223c(BattleEnemyActor* enemy, s32 x, s32 y, s32 z) {
    BtlBoss04EffectArgs effectArgs;
    Vec                 position;

    position.x          = x;
    position.y          = y;
    position.z          = z;
    effectArgs.owner    = (BattleEnemyActor*)enemy;
    effectArgs.position = &position;
    return EasyTask_CreateTask(BtlEnmMgr_GetActorPool((void*)enemy), &data_ov019_020fa3e8, NULL, 0, NULL, &effectArgs);
}

void func_ov019_020f2284(s32 scalar, Vec* src, Vec* dest) {
    Vec origin;

    origin.x = 0;
    origin.y = 0;
    origin.z = 0;
    Vec_MultAdd(scalar, src, &origin, dest);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov019_020f22b0(TaskPool* pool, Task* task, void* args) {
    BtlBoss04EffectArgs*  effectArgs = args;
    f32                   var_r0;
    f32                   var_r0_2;
    f32                   var_r0_3;
    f32                   var_r0_4;
    f32                   var_r0_5;
    f32                   var_r0_6;
    s32                   temp_r0_3;
    s32                   temp_r0_4;
    s32                   temp_r0_5;
    s32                   temp_r0_6;
    u32                   temp_r0_2;
    u32                   temp_r6;
    Vec*                  src;
    Vec*                  dest;
    BattleStage*          camera;
    BtlBoss04EffParticle* particle;

    particle = task->data;
    camera   = BtlEnmMgr_GetActorStage((void*)effectArgs->owner);
    MI_CpuSet((void*)particle, 0U, 0x94U);
    dest                = (&particle->vecs[1]);
    particle->owner     = effectArgs->owner;
    src                 = effectArgs->position;
    particle->vecs[1].x = (s32)(src->x);
    dest->y             = (s32)(src->y);
    dest->z             = (s32)(src->z);
    temp_r0_2           = (u32)RNG_Next(4U);
    switch (temp_r0_2) {
        default:
            break;
        case 0:
            temp_r0_3 = (s32)(camera->width) >> 0xC;
            if (RNG_Next((u32)((s32)(camera->width) >> 0xC)) != 0) {
                var_r0 = 0.5f + (f32)(RNG_Next((u32)temp_r0_3) << 0xC);
            } else {
                var_r0 = (f32)(RNG_Next((u32)temp_r0_3) << 0xC) - 0.5f;
            }
            particle->vecs[0].x = (s32)var_r0;
            particle->vecs[0].y = 0;
            particle->vecs[0].z = -0xC0000;
            break;
        case 1:
            temp_r0_4 = (s32)(camera->width) >> 0xC;
            if (RNG_Next((u32)((s32)(camera->width) >> 0xC)) != 0) {
                var_r0_2 = 0.5f + (f32)(RNG_Next((u32)temp_r0_4) << 0xC);
            } else {
                var_r0_2 = (f32)(RNG_Next((u32)temp_r0_4) << 0xC) - 0.5f;
            }
            particle->vecs[0].x = (s32)var_r0_2;
            particle->vecs[0].y = 0xC0000;
            particle->vecs[0].z = 0;
            break;
        case 2:
            particle->vecs[0].x = -0x10000;
            temp_r0_5           = (s32)(camera->height) >> 0xC;
            if (RNG_Next((u32)((s32)(camera->height) >> 0xC)) != 0) {
                var_r0_3 = 0.5f + (f32)(RNG_Next((u32)temp_r0_5) << 0xC);
            } else {
                var_r0_3 = (f32)(RNG_Next((u32)temp_r0_5) << 0xC) - 0.5f;
            }
            particle->vecs[0].y = (s32)var_r0_3;
            if (RNG_Next(0xC0U) != 0) {
                var_r0_4 = 0.5f + (f32)(RNG_Next(0xC0U) << 0xC);
            } else {
                var_r0_4 = (f32)(RNG_Next(0xC0U) << 0xC) - 0.5f;
            }
            particle->vecs[0].z = (s32)(0 - (s32)var_r0_4);
            break;
        case 3:
            particle->vecs[0].x = (s32)(camera->width + 0x10000);
            temp_r0_6           = (s32)(camera->height) >> 0xC;
            if (RNG_Next((u32)((s32)(camera->height) >> 0xC)) != 0) {
                var_r0_5 = 0.5f + (f32)(RNG_Next((u32)temp_r0_6) << 0xC);
            } else {
                var_r0_5 = (f32)(RNG_Next((u32)temp_r0_6) << 0xC) - 0.5f;
            }
            particle->vecs[0].y = (s32)var_r0_5;
            if (RNG_Next(0xC0U) != 0) {
                var_r0_6 = 0.5f + (f32)(RNG_Next(0xC0U) << 0xC);
            } else {
                var_r0_6 = (f32)(RNG_Next(0xC0U) << 0xC) - 0.5f;
            }
            particle->vecs[0].z = (s32)(0 - (s32)var_r0_6);
            break;
    }
    temp_r6 = effectArgs->owner->sprite.sprite.bits_0_1;
    BtlSprite_LoadFromTable((s32)temp_r6, (void*)&particle->sprite, &data_ov019_020fa180, data_ov019_020fa430,
                            (u16)(s32)RNG_Next(4U), 0xDU, 8U);
    return 1;
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov019_020f25a0(TaskPool* pool, Task* task, void* args) {
    Vec value;

    Vec*                  vec;
    s16                   temp_r0;
    s32                   temp_r0_2;
    s32                   temp_r5_2;
    u32                   temp_r3;
    BtlBoss04EffParticle* particle;
    BattleEnemyActor*     owner;

    particle = task->data;
    owner    = particle->owner;
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 0;
    }
    if (BtlEnmAi_IsBusy((void*)owner) != 0) {
        return 0;
    }
    temp_r0 = owner->sprite.animTableIndex;
    if ((temp_r0 != 3) && (temp_r0 != 0x1A) && (temp_r0 != 9)) {
        Vec_Sub((void*)&particle->vecs[1], (void*)&particle->vecs[0], (void*)&value);
        temp_r5_2 = Vec_Magnitude((void*)&value);
        Vec_Normalize((void*)&value, (void*)&value);
        if ((value.x == 0) && (value.y == 0) && (value.z == 0)) {
            return 0;
        }
        temp_r0_2 = FX_Divide(-0x9E66, 0x100000);
        temp_r3   = (temp_r0_2 * temp_r5_2) + 0x800;
        func_ov019_020f2284(FX_Mul(temp_r0_2, temp_r5_2) + 0xA000, (void*)&value, (void*)&value);
        vec = (void*)&particle->vecs[0];
        Vec_Add((void*)vec, (void*)&value, (void*)vec);
        if (temp_r5_2 < 0x14000) {
            return 0;
        }
        BtlSprite_Update((void*)&particle->sprite);
        particle->unk_88 = (s32)(particle->unk_88 + 1);
        return 1;
    }
    return 0;
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov019_020f26b8(TaskPool* pool, Task* task, void* args) {
    VtxXY                 screen;
    s32                   warp;
    BtlBoss04EffParticle* particle;

    particle = task->data;
    BtlStage_WorldToScreen(BtlEnmMgr_GetSpriteStageIndex((void*)particle), &screen.x, &screen.y, particle->vecs[0].x,
                           particle->vecs[0].y, particle->vecs[0].z);
    warp = 0x7FDFFFFF - particle->vecs[0].y;
    BtlSprite_SetPosition((void*)&particle->sprite, screen.x, screen.y);
    BtlSprite_SetSortKey((void*)&particle->sprite, warp);
    BtlSprite_Render((void*)&particle->sprite);
    return 1;
}

s32 func_ov019_020f272c(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release((void*)((BattleSprite*)task->data));
    return 1;
}

s32 func_ov019_020f2740(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov019_020fa420;
    return stages.iter[arg3](pool, task, arg2);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov019_020f2788(void* arg0, void* arg1) {
    void* spawnArgs[2];

    spawnArgs[0] = arg0;
    spawnArgs[1] = arg1;
    return EasyTask_CreateTask((void*)(BtlEnmMgr_GetActorPool((void*)arg0)), (void*)&data_ov019_020fa414, NULL, 0, NULL,
                               (void*)spawnArgs);
}

s32 func_ov019_020f27c0(TaskPool* pool, Task* task, void* args) {
    BtlBoss04Flicker* flicker;

    flicker = task->data;
    MI_CpuSet((void*)flicker, 0U, 0x10U);
    if (*(void**)(void*)data_ov019_020faa50 != NULL) {
        return 0;
    }
    *(void**)(void*)data_ov019_020faa50 = flicker;
    flicker->unk_0C                     = (s32)(*(s32*)(void*)data_ov019_020faa44);
    *(s32*)(void*)data_ov019_020faa48   = 1;
    return 1;
}

s32 func_ov019_020f2818(TaskPool* pool, Task* task, void* args) {
    s32               temp_r2;
    s32               var_r2;
    u16               temp_r5;
    BtlBoss04Flicker* flicker;

    flicker = task->data;
    if (gBattle->flags & 0x1000) {
        return 0;
    }
    if (*(s32*)(void*)data_ov019_020faa48 == 0) {
        return 1;
    }
    if (flicker->timer > flicker->interval) {
        if (*(s32*)(void*)data_ov019_020faa4c == 0) {
            var_r2 = 1;
        } else {
            var_r2 = 0;
        }
        *(s32*)(void*)data_ov019_020faa4c = var_r2;
        flicker->timer                    = 0;
        if (*(s32*)(void*)data_ov019_020faa4c != 0) {
            temp_r5            = RNG_Next(5U);
            flicker->interval  = (s32)(s16)(RNG_Next(3U) + 1);
            temp_r2            = RNG_Next(0x1801U) + 0x800;
            flicker->fadeSpeed = temp_r2;
            EasyFade_FadeBothDisplays(FADER_SMOOTH, temp_r5 + 1, temp_r2);
            BtlSe_Play(0x2C2);
        } else if (RNG_Next(2U) != 0) {
            flicker->interval = (s32)(s16)(RNG_Next(0x12U) + 3);
        } else {
            flicker->interval = (s32)(s16)(RNG_Next(0xB5U) + 0x78);
        }
    }
    if (flicker->timer > 0) {
        EasyFade_FadeBothDisplays(FADER_LINEAR, 0, flicker->fadeSpeed);
    }
    flicker->timer = (s32)(flicker->timer + 1);
    return 1;
}

s32 func_ov019_020f2964(TaskPool* pool, Task* task, void* args) {
    return 1;
}

s32 func_ov019_020f296c(TaskPool* pool, Task* task, void* args) {
    *(void**)(void*)data_ov019_020faa50 = NULL;
    *(s32*)(void*)data_ov019_020faa4c   = 0;
    *(s32*)(void*)data_ov019_020faa48   = 0;
    return 1;
}

s32 func_ov019_020f299c(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov019_020fa454;
    return stages.iter[arg3](pool, task, arg2);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov019_020f29e4(TaskPool* pool, Task* task, void* args) {
    Data*              temp_r2;
    Data*              temp_r2_3;
    u32                temp_r1;
    BtlBoss04Rain*     rain;
    DisplayBGSettings* bg0;
    DisplayBGSettings* bg1;
    u32                charBase0;
    u32                screenBase0;
    u32                screenSize0;
    u32                charBase1;
    u32                screenBase1;
    u32                screenSize1;
    void*              var_r1;
    void*              var_r1_2;
    void*              var_r5;
    void*              var_r5_2;
    void*              var_r6;
    void*              var_r6_2;

    rain = task->data;
    MI_CpuSet((void*)rain, 0U, 0x3CU);
    temp_r1 = gBattle->flags;
    if (temp_r1 & 1) {
        return 0;
    }
    gBattle->flags = temp_r1 | 1;
    Display_InitMainBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 4, 4, 1, 0x410);
    g_DisplaySettings.engineState[0].bgSettings[3].priority = 1;
    g_DisplaySettings.controls[0].layers |= 8;
    Display_InitSubBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 4, 5, 1, 0x414);
    g_DisplaySettings.engineState[1].bgSettings[3].priority = 0;
    g_DisplaySettings.controls[1].layers |= 8;
    Display_SetBlendCoeffs(1, 0x10, 0);
    g_DisplaySettings.controls[0].windows &= ~4;
    g_DisplaySettings.controls[1].windows &= ~4;
    rain->unk_00 = DatMgr_LoadRawData(1, NULL, 0, &data_ov019_020fa160);
    rain->unk_04 = DatMgr_LoadRawData(1, NULL, 0, &data_ov019_020fa158);
    temp_r2      = rain->unk_00;
    var_r5       = Data_GetPackEntryData(temp_r2, 3);
    var_r1       = Data_GetPackEntryData(temp_r2, 1);
    var_r6       = Data_GetPackEntryData(temp_r2, 2);
    rain->unk_10 = BgResMgr_AllocChar32((void*)g_BgResourceManagers[0], (void*)var_r1,
                                        g_DisplaySettings.engineState[0].bgSettings[3].charBase, 0, 0x1000);
    rain->unk_08 = BgResMgr_AllocScreen((void*)g_BgResourceManagers[0], (void*)var_r6,
                                        g_DisplaySettings.engineState[0].bgSettings[3].screenBase,
                                        g_DisplaySettings.engineState[0].bgSettings[3].screenSizeText);
    rain->unk_18 = PaletteMgr_AllocPalette((void*)g_PaletteManagers[0], (void*)var_r5, 0U, 0xF, 1U);
    PaletteMgr_Flush((void*)g_PaletteManagers[0], (void*)rain->unk_18);
    temp_r2_3    = rain->unk_04;
    var_r6_2     = Data_GetPackEntryData(temp_r2_3, 3);
    var_r1_2     = Data_GetPackEntryData(temp_r2_3, 1);
    var_r5_2     = Data_GetPackEntryData(temp_r2_3, 2);
    rain->unk_14 = BgResMgr_AllocChar32((void*)g_BgResourceManagers[1], (void*)var_r1_2,
                                        g_DisplaySettings.engineState[1].bgSettings[3].charBase, 0, 0x1000);
    rain->unk_0C = BgResMgr_AllocScreen((void*)g_BgResourceManagers[1], (void*)var_r5_2,
                                        g_DisplaySettings.engineState[1].bgSettings[3].screenBase,
                                        g_DisplaySettings.engineState[1].bgSettings[3].screenSizeText);
    rain->unk_1C = PaletteMgr_AllocPalette((void*)g_PaletteManagers[1], (void*)var_r6_2, 0U, 0xF, 1U);
    PaletteMgr_Flush((void*)g_PaletteManagers[1], (void*)rain->unk_1C);
    rain->unk_38 = 1;
    BtlSe_Play(0x2C1);
    return 1;
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f2cec(BtlBoss04Rain* arg0) {
    s32   temp_ip;
    s32   temp_r4_2;
    s32   temp_r5_2;
    s32   temp_r6;
    u32   temp_r1;
    u32   temp_r4;
    u32   temp_r5;
    Data* temp_r0;
    Data* temp_r2;
    u8*   temp_r4_3;
    u8*   temp_r7;
    void* var_r2;
    void* var_r3;

    temp_r5 = *(u32*)&arg0->unk_2C;
    if (arg0->unk_2C % 3 != 0) {
        return;
    }
    temp_r4   = (arg0->unk_2C / 3);
    temp_r1   = temp_r4 >> 0x1F;
    temp_r2   = (void*)arg0->unk_00;
    temp_ip   = temp_r1 + Overlay019_RotateRight((temp_r4 << 0x1E) - temp_r1, 0x1E);
    var_r3    = Data_GetPackEntryData(temp_r2, 1);
    temp_r4_2 = 4 - temp_ip;
    temp_r7   = ((BgResourceData*)var_r3)->payload;
    temp_r6   = temp_r4_2 << 0xA;
    temp_r5_2 = temp_ip << 0xA;
    func_02001b44(7, g_BgResourceManagers[0]->vramBase + (arg0->unk_10->bitmapIndex << 8), &temp_r7[temp_ip << 0xA], temp_r6);
    func_02001b44(7, g_BgResourceManagers[0]->vramBase + (arg0->unk_10->bitmapIndex << 8) + (temp_r4_2 << 0xA), (void*)temp_r7,
                  temp_r5_2);
    temp_r0   = (void*)arg0->unk_04;
    var_r2    = Data_GetPackEntryData(temp_r0, 1);
    temp_r4_3 = ((BgResourceData*)var_r2)->payload;
    func_02001b44(7, g_BgResourceManagers[1]->vramBase + (arg0->unk_14->bitmapIndex << 8), &temp_r4_3[temp_r5_2], temp_r6);
    func_02001b44(7, g_BgResourceManagers[1]->vramBase + (arg0->unk_14->bitmapIndex << 8) + temp_r6, (void*)temp_r4_3,
                  temp_r5_2);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f2e34(BtlBoss04Rain* arg0) {
    BattleStage* camera;
    s32          temp_ip;
    s32          temp_r0;
    BattleStage* temp_r4;

    temp_r4 = &gBattle->stages[0];
    camera  = &gBattle->stages[1];
    if ((s32)(arg0->unk_2C) >= (s32)(arg0->unk_34)) {
        arg0->unk_2C = 0;
        arg0->unk_34 = (s32)(RNG_Next(0xD3U) + 0x1E);
        arg0->unk_28 = (s32)RNG_Next(0x15U);
        if (RNG_Next(2U) != 0) {
            arg0->unk_28 = (s32)(arg0->unk_28 * -1);
        }
        if ((arg0->unk_24 == 0x19A) && (RNG_Next(2U) != 0)) {
            arg0->unk_38 = (s32)(arg0->unk_38 * -1);
        }
    }
    temp_r0      = arg0->unk_24 + arg0->unk_28;
    arg0->unk_24 = temp_r0;
    if (temp_r0 > 0x1000) {
        arg0->unk_24 = 0x1000;
    }
    if ((s32)(arg0->unk_24) < 0x19A) {
        arg0->unk_24 = 0x19A;
    }
    temp_ip      = (arg0->unk_24 * arg0->unk_38) + arg0->unk_20;
    arg0->unk_20 = temp_ip;
    switch (g_DisplaySettings.engineState[0].bgSettings[3].bgMode) {
        default:
            break;
        case DISPLAY_BGMODE_AFFINE:
        case DISPLAY_BGMODE_PLTT:
        case DISPLAY_BGMODE_BMP256:
        case DISPLAY_BGMODE_BMPDIRECT:
        case DISPLAY_BGMODE_BMPLARGE:
            g_DisplaySettings.engineState[0].bgAffines[3].unk_14 = 1;
            break;
    }
    g_DisplaySettings.engineState[0].bgOffsets[3].hOffset = temp_r4->viewX + temp_ip;
    g_DisplaySettings.engineState[0].bgOffsets[3].vOffset = temp_r4->viewY - 0x60000;
    switch (g_DisplaySettings.engineState[1].bgSettings[3].bgMode) {
        default:
            break;
        case DISPLAY_BGMODE_AFFINE:
        case DISPLAY_BGMODE_PLTT:
        case DISPLAY_BGMODE_BMP256:
        case DISPLAY_BGMODE_BMPDIRECT:
        case DISPLAY_BGMODE_BMPLARGE:
            g_DisplaySettings.engineState[1].bgAffines[3].unk_14 = 1;
            break;
    }
    g_DisplaySettings.engineState[1].bgOffsets[3].hOffset = camera->viewX + arg0->unk_20;
    g_DisplaySettings.engineState[1].bgOffsets[3].vOffset = camera->viewY - 0x60000;
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f2fc8(BtlBoss04Rain* arg0) {
    u32 temp_r0;
    u32 temp_r1;

    temp_r0 = *(u32*)&arg0->unk_30;
    temp_r1 = temp_r0 >> 0x1F;
    if ((temp_r1 + Overlay019_RotateRight((temp_r0 << 0x1F) - temp_r1, 0x1F)) != 0) {
        g_DisplaySettings.controls[0].layers |= 8;
        g_DisplaySettings.controls[1].layers |= 8;
        return;
    }
    g_DisplaySettings.controls[0].layers &= ~8;
    g_DisplaySettings.controls[1].layers &= ~8;
}

s32 func_ov019_020f3020(TaskPool* pool, Task* task, void* args) {
    u32            temp_r0;
    BtlBoss04Rain* rain;

    rain    = task->data;
    temp_r0 = gBattle->flags;
    if (temp_r0 & 0x1000) {
        return 0;
    }
    if (temp_r0 & 0x2000) {
        return 0;
    }
    func_ov019_020f2cec((void*)rain);
    func_ov019_020f2e34((void*)rain);
    rain->unk_2C = (s32)(rain->unk_2C + 1);
    return 1;
}

s32 func_ov019_020f3078(TaskPool* pool, Task* task, void* args) {
    BtlBoss04Rain* rain;

    rain = task->data;
    func_ov019_020f2fc8((void*)rain);
    rain->unk_30 = (s32)(rain->unk_30 + 1);
    return 1;
}

s32 func_ov019_020f309c(TaskPool* pool, Task* task, void* args) {
    BtlBoss04Rain* rain;

    rain = task->data;
    Display_SetBlendCoeffs(1, 6, 0xA);
    g_DisplaySettings.controls[0].windows |= 4;
    g_DisplaySettings.controls[1].windows |= 4;
    BgResMgr_ReleaseScreen((void*)(g_BgResourceManagers[0]), (void*)rain->unk_08);
    BgResMgr_ReleaseChar((void*)(g_BgResourceManagers[0]), (void*)((BgResource*)rain->unk_10));
    PaletteMgr_ReleaseResource((void*)(g_PaletteManagers[0]), (void*)rain->unk_18);
    BgResMgr_ReleaseScreen((void*)g_BgResourceManagers[1], (void*)rain->unk_0C);
    BgResMgr_ReleaseChar((void*)g_BgResourceManagers[1], (void*)((BgResource*)rain->unk_14));
    PaletteMgr_ReleaseResource((void*)g_PaletteManagers[1], (void*)rain->unk_1C);
    DatMgr_ReleaseData((void*)rain->unk_00);
    DatMgr_ReleaseData((void*)rain->unk_04);
    gBattle->flags &= ~1;
    SndMgr_StopPlayingSE(SEIDX_SE_B004_RAIN);
    return 1;
}

s32 func_ov019_020f317c(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov019_020fa488;
    return stages.iter[arg3](pool, task, arg2);
}

OamCellPos func_ov019_020f31c4(OamCellPiece* piece) {
    OamCellPos pos;

    pos.x = piece->attr1 & 0x1FF;
    pos.y = (u8)piece->attr0;
    if (pos.x >= 0x100) {
        pos.x -= 0x200;
    }
    if (pos.y >= 0x80) {
        pos.y -= 0x100;
    }
    return pos;
}

void func_ov019_020f3224(OamCellBounds* bounds, OamCellPiece* piece) {
    OamCellPos    pos   = func_ov019_020f31c4(piece);
    OamCellShape* shape = OamMgr_GetCellShape(piece);
    OamCellBounds box;

    box.left   = pos.x;
    box.top    = pos.y;
    box.right  = pos.x + shape->width;
    box.bottom = pos.y + shape->height;
    *bounds    = box;
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f329c(OamCellPiece* arg0, void* arg1, s32* arg2, OamCellBounds* arg3, s32 arg4, s32 arg5, s32 arg6,
                         s32 arg7, u32 arg8, s32 arg9, s32 argA) {
    // Layout follows the stack: the declaration order below is the address order.

    s32           temp_r10;
    s32           temp_r10_2;
    s32           temp_r3;
    s32           temp_r3_2;
    s32           temp_r8;
    s32           temp_r8_2;
    s32           var_lr;
    s32           var_r10_2;
    s32           var_r10_3;
    s32           var_r10_4;
    s32           var_r3;
    s32           var_r3_2;
    s32           var_r6;
    s32           var_r7;
    s32           var_r8;
    s32           var_r9;
    u16           temp_r2;
    u16           temp_r8_3;
    u32           var_r10;
    s32           tileBase2;
    s32           rowOffset;
    s32           tileBase;
    OamCellPos    tileCountPos;
    OamCellShape* shape;
    OamCellPos    pos;
    s32           flipY;
    s32           flipX;
    s32           paletteRow;
    void*         dst;

    dst          = arg1;
    shape        = OamMgr_GetCellShape((void*)arg0);
    pos          = func_ov019_020f31c4(arg0);
    temp_r2      = arg0->attr2;
    tileCountPos = pos;
    tileBase     = arg4 + ((s32)temp_r2 >> 0xC);
    if (arg6 != 0) {
        temp_r3 = arg3->right - (s16)((u16)tileCountPos.x);
        var_r6  = ((s32)(temp_r3 + ((u32)(temp_r3 >> 2) >> 0x1D)) >> 3) - 1;
    } else {
        temp_r3_2 = (s16)((u16)tileCountPos.x) - arg3->left;
        var_r6    = (s32)(temp_r3_2 + ((u32)(temp_r3_2 >> 2) >> 0x1D)) >> 3;
    }
    if (arg5 != 0) {
        temp_r8   = arg3->bottom - (s16)tileCountPos.y;
        rowOffset = ((s32)(temp_r8 + ((u32)(temp_r8 >> 2) >> 0x1D)) >> 3) - 1;
    } else {
        temp_r8_2 = (s16)tileCountPos.y - arg3->top;
        rowOffset = (s32)(temp_r8_2 + ((u32)(temp_r8_2 >> 2) >> 0x1D)) >> 3;
    }
    temp_r8_3 = arg0->attr1;
    flipY     = (s32)(temp_r8_3 & 0x2000) >> 0xD;
    flipX     = (s32)(temp_r8_3 & 0x1000) >> 0xC;
    if (arg5 != 0) {
        flipY = ~flipY & 1;
    }
    if (arg6 != 0) {
        flipX = ~flipX & 1;
    }
    switch (arg8) {
        default:
            break;
        case 0:
        case 2:
            var_r10 = arg0->charName & 0x1FFF;
            break;
        case 1:
        case 3:
            var_r10 = temp_r2 & 0x3FF;
            break;
    }
    var_r9 = 0;
    if (arg0->attr0 & 0x2000) {
        var_r10 = (u32)((s32)(var_r10 + (var_r10 >> 0x1F)) >> 1);
    }
    if ((s32)shape->unk_04 <= 0) {
        return;
    }
    var_r8     = 0;
    paletteRow = var_r10 + arg7;
    do {
        var_lr = 0;
        var_r3 = shape->unk_00;
        if (var_r3 > 0) {
            var_r7    = 0;
            tileBase2 = rowOffset - var_r9;
            do {
                if (arg9 == 0) {
                    temp_r10 = arg2[0];
                    if (arg6 != 0) {
                        var_r10_2 = (temp_r10 - (s16)((u16)tileCountPos.x)) - var_r7;
                    } else {
                        var_r10_2 = temp_r10 + (s16)((u16)tileCountPos.x) + var_r7;
                    }
                    if ((var_r10_2 > -8) && (var_r10_2 < 0x100)) {
                        goto block_32;
                    }
                } else {
                block_32:
                    if (argA == 0) {
                        temp_r10_2 = arg2[1];
                        if (arg5 != 0) {
                            var_r10_3 = (temp_r10_2 - (s16)tileCountPos.y) - var_r8;
                        } else {
                            var_r10_3 = temp_r10_2 + (s16)tileCountPos.y + var_r8;
                        }
                        if ((var_r10_3 > -8) && (var_r10_3 < 0xC0)) {
                            goto block_38;
                        }
                    } else {
                    block_38:
                        if (arg6 != 0) {
                            var_r10_4 = var_r6 - var_lr;
                        } else {
                            var_r10_4 = var_r6 + var_lr;
                        }
                        if (arg5 != 0) {
                            var_r3_2 = tileBase2;
                        } else {
                            var_r3_2 = rowOffset + var_r9;
                        }
                        ((u16*)dst)[var_r10_4 + (var_r3_2 << 5)] =
                            (paletteRow + ((var_r9 * var_r3) + var_lr)) | (flipX << 0xA) | (flipY << 0xB) | (tileBase << 0xC);
                    }
                }
                var_lr += 1;
                var_r3 = shape->unk_00;
                var_r7 += 8;
            } while (var_lr < var_r3);
        }
        var_r9 += 1;
        var_r8 += 8;
    } while (var_r9 < (s32)shape->unk_04);
}

s32 func_ov019_020f356c(Unk_Bitfield attrs) {
    return attrs.unk_05 & 0x10;
}

s32 func_ov019_020f3588(Unk_Bitfield attrs) {
    return attrs.unk_05 & 0x8;
}

// Nonmatching: MWCC combines the typed cell access; retail computes a halfword offset in separate instructions.
u16 func_ov019_020f35a4(Sprite* sprite) {
    return sprite->cellTable[sprite->cellIndex].pieceCount;
}

OamCellPiece* func_ov019_020f35c0(Sprite* sprite) {
    SpriteCell* cells = sprite->cellTable;

    return (OamCellPiece*)&((u16*)cells)[cells[sprite->cellIndex].pieceOffset];
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f35d8(OamCellBounds* out, Sprite* sprite) {
    OamCellBounds total = data_ov019_020fa4c4;
    OamCellBounds bounds;
    u16           count;
    OamCellPiece* pieces;
    s32           i;

    if ((sprite->cellTable == NULL) || (sprite->cellIndex < 0)) {
        *out = total;
        return;
    }
    count  = func_ov019_020f35a4(sprite);
    pieces = func_ov019_020f35c0(sprite);
    for (i = 0; i < count; i++) {
        func_ov019_020f3224(&bounds, &pieces[i]);
        Rect_Union((s32*)&total, (s32*)&total, (s32*)&bounds);
    }
    *out = total;
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f3694(Ov019BgSprite* bgSprite, void* arg1, OamCellBounds* bounds, s32 arg3, s32 arg4, u32 arg5, s32 arg6,
                         s32 arg7) {
    OamCellPiece* pieces;
    s32           position[2];
    s32           attrs[2];
    void*         dst;
    s32           var_r4;
    u16           temp_r5;

    dst = arg1;
    if (bounds->left == 0x200) {
        return;
    }
    if (bgSprite->sprite.cellTable == NULL) {
        return;
    }
    if ((s32)(bgSprite->sprite.cellIndex) < 0) {
        return;
    }
    temp_r5     = func_ov019_020f35a4(&bgSprite->sprite);
    pieces      = func_ov019_020f35c0(&bgSprite->sprite);
    position[0] = bgSprite->sprite.posX + bgSprite->sprite.scaleX;
    position[1] = bgSprite->sprite.posY + bgSprite->sprite.scaleY;
    attrs[1]    = func_ov019_020f356c(bgSprite->sprite.unk_0A);
    attrs[0]    = func_ov019_020f3588(bgSprite->sprite.unk_0A);
    var_r4      = 0;
    if ((s32)temp_r5 <= 0) {
        return;
    }
    do {
        func_ov019_020f329c(&pieces[var_r4], dst, position, bounds, arg3, attrs[1], attrs[0], arg4, arg5, arg6, arg7);
        var_r4 += 1;
    } while (var_r4 < (s32)temp_r5);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f37b8(Ov019BgSprite* bgSprite, SpriteFrameInfo* frameInfo, Unk_Bitfield attrs) {
    BgResource*     temp_r0;
    u32             temp_r4;
    u32             var_lr;
    BgResourceData* temp_r1;

    temp_r4 = bgSprite->sprite.bits_0_1;
    if (bgSprite->charRes != NULL) {
        return;
    }
    temp_r1 = (BgResourceData*)bgSprite->sprite.unk34;
    var_lr  = (temp_r1->header.raw & ~0xFFU) >> 8;
    if (!(temp_r1->header.format & 0xF0)) {
        var_lr -= 4;
    }
    temp_r0           = BgResMgr_AllocChar32((void*)g_BgResourceManagers[temp_r4], temp_r1,
                                             Display_GetBGSettings(temp_r4, bgSprite->bgLayer)->charBase, 8, (s32)var_lr);
    bgSprite->charRes = temp_r0;
    if (temp_r0 == NULL) {
        return;
    }
    MI_CpuSet((void*)(g_BgResourceManagers[temp_r4]->vramBase + ((temp_r0->bitmapIndex - 1) << 8)), 0U, 0x100U);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f386c(Ov019BgSprite* bgSprite, SpriteFrameInfo* frameInfo, Unk_Bitfield attrs) {
    OamCellPiece* piece;
    u32           temp_r4;

    piece                           = frameInfo->cellPieces;
    bgSprite->sprite.lastCellPieces = piece;
    temp_r4                         = bgSprite->sprite.bits_0_1;
    OamMgr_QueueCellCharTransfers(&g_OamMgr[temp_r4],
                                  g_BgResourceManagers[temp_r4]->vramBase +
                                      (Display_GetBGSettings(temp_r4, bgSprite->bgLayer)->charBase << 0xE),
                                  0x100, (s32)((BgResourceData*)bgSprite->sprite.unk34)->payload, (void*)piece);
    MI_CpuSet((void*)(g_BgResourceManagers[temp_r4]->vramBase +
                      (Display_GetBGSettings(temp_r4, bgSprite->bgLayer)->charBase << 0xE)),
              0U, 0x100U);
}

void func_ov019_020f3924(void* arg0) {
    Sprite*          sprite     = arg0;
    SpriteFrameInfo* renderData = sprite->frameInfoCallback(sprite, 0, SPRITE_FRAME_RENDER);
    u32              engine     = sprite->bits_0_1;

    if (sprite->bits_7 == 0) {
        return;
    }
    if (renderData->cellPieces != NULL) {
        Unk_Bitfield attrs = sprite->unk_0A;

        switch (sprite->bits_3_4) {
            case 0:
            case 2:
                func_ov019_020f37b8(arg0, renderData, attrs);
                break;
            case 1:
            case 3:
                func_ov019_020f386c(arg0, renderData, attrs);
                break;
            default:
                break;
        }
    }
    if (sprite->paletteData != NULL && sprite->paletteData->sourcePalette != sprite->unk3C) {
        PaletteMgr_SetSource(g_PaletteManagers[engine], sprite->paletteData, sprite->unk3C);
    }
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov019_020f39f0(Ov019BgSprite* bgSprite, SpriteAnimation* arg1) {
    Sprite* sprite = &bgSprite->sprite;
    s32     sp8[5];
    s32     dataType;
    u32     paletteSlots;

    Sprite_Init(sprite);
    sprite->bits_0_1      = arg1->bits_0_1;
    sprite->bit_2         = arg1->bit_6;
    sprite->bits_3_4      = arg1->bits_10_11;
    sprite->animationMode = arg1->bits_12_13;
    sprite->unk_0A        = arg1->unk_02;
    sprite->posX          = arg1->pos.x;
    sprite->posY          = arg1->pos.y;
    sp8[0]                = 4;
    sp8[1]                = arg1->unk_1C;
    sp8[2]                = arg1->unk_20;
    sp8[3]                = arg1->unk_26;
    sp8[4]                = arg1->unk_28;
    dataType              = arg1->dataType;
    switch (arg1->unk_18) {
        case 0: {
            BinIdentifier* iden = (BinIdentifier*)arg1->binIden;

            sprite->resourceData = (BinMgr_FindById((s32)iden) == NULL) ? DatMgr_LoadRawData(dataType, NULL, 0, iden)
                                                                        : DatMgr_LoadUncompressedBin(dataType, iden);
        } break;
        case 1: {
            BinIdentifier* iden = (BinIdentifier*)arg1->binIden;

            sprite->resourceData = (BinMgr_FindById((s32)iden) == NULL) ? DatMgr_LoadCompressedBin(dataType, NULL, 0, iden)
                                                                        : DatMgr_LoadResource(dataType, iden);
        } break;
        case 2: {
            BinIdentifier* iden = (BinIdentifier*)arg1->binIden;
            s16            idx  = arg1->packIndex;

            sprite->resourceData = (BinMgr_FindById((s32)iden) == NULL) ? DatMgr_LoadPackEntry(dataType, NULL, 0, iden, idx, 0)
                                                                        : DatMgr_LoadPackEntryDirect(dataType, iden, idx, 0);
        } break;
        case 3: {
            BinIdentifier* iden = (BinIdentifier*)arg1->binIden;
            s16            idx  = arg1->packIndex;

            sprite->resourceData = (BinMgr_FindById((s32)iden) == NULL) ? DatMgr_LoadPackEntry(dataType, NULL, 0, iden, idx, 1)
                                                                        : DatMgr_LoadPackEntryDirect(dataType, iden, idx, 1);
        } break;
        case 4:
            sprite->resourceData = DatMgr_GeneratePackedData(dataType, NULL, NULL, (BinIdentifier*)arg1->binIden, (s32)&sp8);
            if (sp8[1] > 0) {
                sp8[1] = 1;
            }
            sp8[3] = 3;
            if (sp8[2] > 0) {
                sp8[2] = 2;
            }
            sp8[4] = 4;
            break;
    }
    Sprite_ChangeAnimation(sprite, Data_GetPackEntryData(sprite->resourceData, sp8[4]), arg1->animIndex,
                           (SpriteCell*)Data_GetPackEntryData(sprite->resourceData, sp8[3]));
    if (sp8[1] > 0) {
        sprite->unk34  = Data_GetPackEntryData(sprite->resourceData, sp8[1]);
        sprite->bit_13 = 1;
    }
    paletteSlots = arg1->unk_22;
    if (sp8[2] > 0) {
        if ((arg1->unk_24 == 0) || (arg1->unk_24 == 0xFFFF)) {
            if (arg1->unk_22 == 0) {
                PackEntry* entries = (PackEntry*)((u8*)sprite->resourceData->buffer + sizeof(PackHeader));

                paletteSlots = ((entries[sp8[2]].size + 0x1F) & ~0x1F) >> 5; // palette bytes -> 16-color slots
            }
        } else if (arg1->unk_22 == 0) {
            paletteSlots = 1;
        }
        sprite->unk3C  = Data_GetPackEntryData(sprite->resourceData, sp8[2]);
        sprite->bit_14 = 1;
    }
    // The palette is allocated later (func_ov019_020f3f2c); only its slot count is kept here.
    bgSprite->paletteCount = paletteSlots;
    sprite->lastCellPieces = NULL;
    if (arg1->frameInfoCallback != NULL) {
        sprite->frameInfoCallback = arg1->frameInfoCallback;
    }
    sprite->owner = arg1->owner;
    sprite->frameInfoCallback(sprite, arg1->callbackArg, SPRITE_FRAME_LOAD);
    return 1;
}

void func_ov019_020f3dec(Ov019BgSprite* bgSprite) {
    Data* temp_r0;

    bgSprite->sprite.frameInfoCallback(&bgSprite->sprite, 0, 3);
    temp_r0 = bgSprite->sprite.resourceData;
    if (temp_r0 != NULL) {
        DatMgr_ReleaseData((void*)temp_r0);
    }
    Sprite_Init((void*)bgSprite);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f3e20(Ov019BgSprite* bgSprite) {
    s32 temp_ip;
    s32 temp_r0;
    s32 temp_r1;
    s32 temp_r5;
    s32 var_r2;
    s32 var_r3;
    u32 temp_r6;

    temp_r6 = bgSprite->sprite.bits_0_1;
    temp_r5 = func_ov019_020f3588(((Sprite*)bgSprite)->unk_0A);
    temp_r0 = func_ov019_020f356c(((Sprite*)bgSprite)->unk_0A);
    temp_r1 = bgSprite->bounds.left;
    temp_ip = bgSprite->bounds.top;
    var_r2  = (0 - (temp_r1 + (bgSprite->sprite.posX + bgSprite->sprite.scaleX))) << 0xC;
    if (temp_r5 != 0) {
        var_r2 += (temp_r1 + bgSprite->bounds.right) << 0xC;
    }
    var_r3 = (0 - (temp_ip + (bgSprite->sprite.posY + bgSprite->sprite.scaleY))) << 0xC;
    if (temp_r0 != 0) {
        var_r3 += (temp_ip + bgSprite->bounds.bottom) << 0xC;
    }
    Display_SetBGOffset(temp_r6, bgSprite->bgLayer, var_r2, var_r3);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f3f2c(Ov019BgSprite* bgSprite) {
    UnkSmallInternal* internal;

    bgSprite->paletteLoaded = 1;
    if (bgSprite->sprite.paletteData != NULL) {
        return;
    }
    internal = bgSprite->sprite.unk3C;
    if (internal == NULL) {
        return;
    }
    bgSprite->sprite.paletteData =
        PaletteMgr_AllocPalette((void*)(g_PaletteManagers[bgSprite->sprite.bits_0_1]), (void*)internal,
                                bgSprite->paletteSlotType, (s16)(bgSprite->paletteStart), (u32)(bgSprite->paletteCount));
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f3f9c(Ov019BgSprite* bgSprite) {
    u32 temp_r5;

    bgSprite->paletteLoaded = 0;
    temp_r5                 = bgSprite->sprite.bits_0_1;
    BgResMgr_ReleaseScreen((void*)g_BgResourceManagers[temp_r5], (void*)bgSprite->screenRes);
    BgResMgr_ReleaseChar((void*)g_BgResourceManagers[temp_r5], (void*)bgSprite->charRes);
    PaletteMgr_ReleaseResource((void*)g_PaletteManagers[temp_r5], (void*)bgSprite->sprite.paletteData);
    bgSprite->screenRes          = NULL;
    bgSprite->charRes            = NULL;
    bgSprite->sprite.paletteData = NULL;
}

void func_ov019_020f4010(Ov019BgSprite* bgSprite) {
    MI_CpuSet(bgSprite, 0, sizeof(Ov019BgSprite));
    Sprite_Init(&bgSprite->sprite);
}

void func_ov019_020f4034(Ov019BgSprite* bgSprite) {
    if (bgSprite->paletteLoaded == 0) {
        return;
    }
    Sprite_Update((void*)bgSprite);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f4050(Ov019BgSprite* bgSprite) {
    OamCellBounds      bounds;
    DisplayBGSettings* bgSettings;
    BgResourceData*    screenData;

    u32 temp_r4;
    u32 temp_r5;
    u32 temp_r7;
    u32 var_r9;

    temp_r7 = bgSprite->sprite.bits_0_1;
    if (bgSprite->paletteLoaded == 0) {
        return;
    }
    func_ov019_020f3924((void*)bgSprite);
    bgSettings = Display_GetBGSettings(temp_r7, bgSprite->bgLayer);
    temp_r5    = bgSettings->screenSizeText;
    temp_r4    = bgSettings->screenBase;
    switch (temp_r5) {
        default:
            break;
        case 0:
            var_r9 = 0x800;
            break;
        case 1:
        case 2:
            var_r9 = 0x1000;
            break;
        case 3:
            var_r9 = 0x2000;
            break;
    }
    screenData = (BgResourceData*)bgSprite->screenStorage;
    MI_CpuSet(screenData->payload, 0U, var_r9);
    func_ov019_020f35d8(&bounds, (void*)bgSprite);
    bgSprite->bounds = bounds;
    func_ov019_020f3694((void*)bgSprite, screenData->payload, &bgSprite->bounds, (s32)(bgSprite->paletteStart),
                        8 / (s32)(g_DisplaySettings.engineState[temp_r7].bgSettings[bgSprite->bgLayer].colorMode + 1),
                        bgSprite->sprite.bits_3_4, 0, 0);
    BgResMgr_ReleaseScreen((void*)g_BgResourceManagers[temp_r7], (void*)bgSprite->screenRes);
    bgSprite->screenRes = BgResMgr_AllocScreen((void*)g_BgResourceManagers[temp_r7], screenData, temp_r4, (s32)temp_r5);
    func_ov019_020f3e20((void*)bgSprite);
}

s32 func_ov019_020f41c8(Ov019BgSprite* bgSprite, Ov019BgSpriteParams* params) {
    if (bgSprite->sprite.resourceData == NULL && bgSprite->screenRes == NULL && bgSprite->charRes == NULL &&
        bgSprite->sprite.paletteData == NULL)
    {
        func_ov019_020f4010(bgSprite);
        bgSprite->bgLayer         = params->bgLayer;
        bgSprite->paletteSlotType = params->paletteSlotType;
        bgSprite->paletteStart    = params->paletteStart;
        func_ov019_020f39f0(bgSprite, &params->anim);
        func_ov019_020f3f2c(bgSprite);
        return 1;
    }
    return 0;
}

void func_ov019_020f423c(Ov019BgSprite* bgSprite) {
    func_ov019_020f3f9c((void*)bgSprite);
    if (bgSprite->sprite.frameInfoCallback == NULL) {
        return;
    }
    func_ov019_020f3dec((void*)bgSprite);
}

s32 func_ov019_020f4260(BattleActor* actor) {
    if (*(s32*)(void*)data_ov019_020faa44 != 0) {
        return 0x78;
    }
    return 0x70;
}

s32 func_ov019_020f427c(BattleActor* actor) {
    return 0;
}

s32 func_ov019_020f4284(BattleActor* actor) {
    if (*(s32*)(void*)data_ov019_020faa44 != 0) {
        return -0x17;
    }
    return -0x10;
}

void func_ov019_020f42a0(BtlBoss04RG* rg) {
    void* var_r1;
    u8    var_r3;
    Data* temp_r1;

    var_r3 = data_ov019_020fa4a4[data_ov019_020faa40[0]];
    if (*(s32*)(void*)data_ov019_020faa4c != 0) {
        var_r3 += 7;
    }
    temp_r1                       = (void*)rg->bgSprites[0].sprite.resourceData;
    var_r1                        = Data_GetPackEntryData(temp_r1, var_r3);
    rg->sprite.basePaletteSource  = var_r1;
    rg->sprite.sprite.unk3C       = var_r1;
    rg->bgSprites[0].sprite.unk3C = var_r1;
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f430c(SpriteAnimation* anim, s32 index) {
    SpriteAnimation params = data_ov019_020fa4d4;
    params.unk_1C          = 4;
    params.unk_26          = 5;
    params.animIndex       = index + 1;
    params.binIden         = (const BinIdentifier*)(&data_ov019_020fa168);
    params.unk_28          = 6;
    *anim                  = params;
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f4390(SpriteAnimation* anim, s32 index) {
    SpriteAnimation params = data_ov019_020fa500;
    params.unk_1C          = 7;
    params.unk_26          = 8;
    params.animIndex       = index + 1;
    params.binIden         = (const BinIdentifier*)(&data_ov019_020fa168);
    params.unk_28          = 9;
    *anim                  = params;
}

void func_ov019_020f4414(Ov019BgSprite* bgSprite, s32 index) {
    Ov019BgSpriteParams params;

    func_ov019_020f430c(&params.anim, index);
    params.bgLayer         = 1;
    params.paletteSlotType = 0;
    params.paletteStart    = 0xD;
    func_ov019_020f41c8(bgSprite, &params);
}

void func_ov019_020f4454(Ov019BgSprite* bgSprite, s32 index) {
    Ov019BgSpriteParams params;

    func_ov019_020f4390(&params.anim, index);
    params.bgLayer         = 2;
    params.paletteSlotType = 0;
    params.paletteStart    = 0xD;
    func_ov019_020f41c8(bgSprite, &params);
}

void func_ov019_020f4494(BtlBoss04RG* rg, s32 arg1, s32 arg2) {
    Sprite_ChangeAnimation((void*)&rg->bgSprites[0].sprite, (void*)((void*)rg->bgSprites[0].sprite.animData), (s16)(arg1 + 1),
                           (void*)rg->bgSprites[0].sprite.cellTable);
    Sprite_ChangeAnimation((void*)&rg->bgSprites[1].sprite, (void*)((void*)rg->bgSprites[1].sprite.animData), (s16)(arg1 + 1),
                           (void*)rg->bgSprites[1].sprite.cellTable);
    if (arg2 & 1) {
        rg->bgSprites[0].sprite.animationMode = 2;
        rg->bgSprites[1].sprite.animationMode = 2;
    } else {
        rg->bgSprites[0].sprite.animationMode = 1;
        rg->bgSprites[1].sprite.animationMode = 1;
    }
    BtlSprite_SetAnimFromTable((void*)&rg->sprite, arg1, arg2);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f4544(BtlBoss04RG* rg) {
    BattleEnemyActor* actor;

    actor = rg->partner;
    func_ov019_020f4494(rg, data_ov019_020fa52c[actor->sprite.animTableIndex],
                        (s32)(u16)(actor->sprite.sprite.animationMode - 1));
}

void func_ov019_020f457c(BtlBoss04RG* rg, void (*arg1)(BtlBoss04RG*)) {
    BtlEnmAi_ResetState((void*)rg);
    rg->unk_1D0 = arg1;
    rg->unk_1CC = 0;
    rg->unk_1C4 = 0;
}

void func_ov019_020f45a0(BtlBoss04RG* rg) {
    s32 temp_r1;

    if (rg->unk_1C4 == 0) {
        rg->unk_1C4 = 0x64;
    }
    temp_r1 = rg->unk_1C4;
    if (temp_r1 > 0) {
        func_02026590(&rg->unk_1C0->shakeX, 0, (u16)temp_r1);
        rg->unk_1C4 = (s32)(rg->unk_1C4 - 1);
    }
    if ((s32)(rg->unk_1C4) > 0) {
        return;
    }
    func_ov019_020f457c((void*)rg, func_ov019_020f4608);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f4608(BtlBoss04RG* rg) {
    s32 temp_r1_2;
    u32 temp_r2;

    switch ((s32)rg->partner->sprite.animTableIndex) {
        case 4:
            temp_r2   = (u32)(*(u32*)(void*)data_ov019_020faa54) >> 0x1F;
            temp_r1_2 = (*(u32*)(void*)data_ov019_020faa54 << 0x1F) - temp_r2;
            *(u32*)(void*)data_ov019_020faa54 += 1;
            if ((temp_r2 + Overlay019_RotateRight(temp_r1_2, 0x1F)) != 0) {
                func_ov019_020f457c((void*)rg, func_ov019_020f46c8);
                return;
            }
            func_ov019_020f457c((void*)rg, func_ov019_020f4818);
            return;
        case 24:
        case 1:
            func_ov019_020f457c((void*)rg, func_ov019_020f496c);
            return;
        case 27:
        case 19:
            func_ov019_020f457c((void*)rg, func_ov019_020f4b9c);
            return;
        default:
            func_ov019_020f4544((void*)rg);
            return;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f46c8(BtlBoss04RG* rg) {
    s32               temp_r1;
    BattleEnemyActor* temp_r5;

    temp_r1 = rg->unk_1CC;
    temp_r5 = rg->partner;
    switch (temp_r1) {
        case 0:
            if (rg->unk_1C4 == 0) {
                func_ov019_020f4494((void*)rg, 1U, 1);
                BtlEnmAi_PlaySe((void*)rg, 0x50F);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&rg->sprite) != 0) {
                rg->unk_1C4 = 0;
                rg->unk_1CC = (s32)(rg->unk_1CC + 1);
                return;
            }
            rg->unk_1C4 = (s32)(rg->unk_1C4 + 1);
            return;
        case 1:
            if (rg->unk_1C4 == 0) {
                func_ov019_020f4494((void*)rg, 2U, 0);
                BtlEnmAi_AttackCharacter(0x106U, (void*)rg, rg->actor.position.x);
                BtlEnmAi_PlaySe((void*)rg, 0x2CA);
                BtlEnmAi_PlaySe((void*)rg, 0x2CB);
            }
            if (temp_r5->sprite.animTableIndex == 6) {
                rg->unk_1C4 = 0;
                rg->unk_1CC = (s32)(rg->unk_1CC + 1);
                return;
            }
            rg->unk_1C4 = (s32)(rg->unk_1C4 + 1);
            return;
        case 2:
            if (rg->unk_1C4 == 0) {
                func_ov019_020f4494((void*)rg, 3U, 1);
            }
            if (temp_r5->sprite.animTableIndex == 6) {
                rg->unk_1C4 = (s32)(rg->unk_1C4 + 1);
                return;
            }
            func_ov019_020f457c((void*)rg, func_ov019_020f4608);
            return;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f4818(BtlBoss04RG* rg) {
    s32               temp_r1;
    BattleEnemyActor* temp_r5;

    temp_r1 = rg->unk_1CC;
    temp_r5 = rg->partner;
    switch (temp_r1) {
        case 0:
            if (rg->unk_1C4 == 0) {
                func_ov019_020f4494((void*)rg, 4U, 1);
                BtlEnmAi_PlaySe((void*)rg, 0x50E);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&rg->sprite) != 0) {
                rg->unk_1C4 = 0;
                rg->unk_1CC = (s32)(rg->unk_1CC + 1);
                return;
            }
            rg->unk_1C4 = (s32)(rg->unk_1C4 + 1);
            return;
        case 1:
            if (rg->unk_1C4 == 0) {
                func_ov019_020f4494((void*)rg, 5U, 0);
                BtlEnmAi_AttackCharacter(0x105U, (void*)rg, rg->actor.position.x);
                BtlPsy_FldShake_CreateTask();
                BtlEnmAi_PlaySe((void*)rg, 0x2CA);
                BtlEnmAi_PlaySe((void*)rg, 0x2CB);
            }
            if (temp_r5->sprite.animTableIndex == 6) {
                rg->unk_1C4 = 0;
                rg->unk_1CC = (s32)(rg->unk_1CC + 1);
                return;
            }
            rg->unk_1C4 = (s32)(rg->unk_1C4 + 1);
            return;
        case 2:
            if (rg->unk_1C4 == 0) {
                func_ov019_020f4494((void*)rg, 6U, 1);
            }
            if (temp_r5->sprite.animTableIndex == 6) {
                rg->unk_1C4 = (s32)(rg->unk_1C4 + 1);
                return;
            }
            func_ov019_020f457c((void*)rg, func_ov019_020f4608);
            return;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f496c(BtlBoss04RG* rg) {
    f32               var_r0;
    f32               var_r0_2;
    f32               var_r0_3;
    s16               temp_r0;
    s32               temp_r1;
    BattleEnemyActor* actor;

    temp_r1 = rg->unk_1CC;
    actor   = rg->partner;
    switch (temp_r1) {
        case 0:
            if (rg->unk_1C4 == 0) {
                func_ov019_020f4494((void*)rg, 7U, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&rg->sprite) != 0) {
                rg->unk_1C4 = 0;
                rg->unk_1CC = (s32)(rg->unk_1CC + 1);
                return;
            }
            rg->unk_1C4 = (s32)(rg->unk_1C4 + 1);
            return;
        case 1:
            if (rg->unk_1C4 == 0) {
                func_ov019_020f4494((void*)rg, 8U, 0);
                if (func_ov019_020f4284((BattleActor*)rg) > 0) {
                    var_r0 = 0.5f + (f32)(func_ov019_020f4284((BattleActor*)rg) << 0xC);
                } else {
                    var_r0 = (f32)(func_ov019_020f4284((BattleActor*)rg) << 0xC) - 0.5f;
                }
                if ((s32)(func_ov019_020f427c((BattleActor*)rg) + 0x18) > 0) {
                    var_r0_2 = 0.5f + (f32)((func_ov019_020f427c((BattleActor*)rg) + 0x18) << 0xC);
                } else {
                    var_r0_2 = (f32)((func_ov019_020f427c((BattleActor*)rg) + 0x18) << 0xC) - 0.5f;
                }
                if ((s32)(func_ov019_020f4260((BattleActor*)rg) + 0x18) > 0) {
                    var_r0_3 = 0.5f + (f32)((func_ov019_020f4260((BattleActor*)rg) + 0x18) << 0xC);
                } else {
                    var_r0_3 = (f32)((func_ov019_020f4260((BattleActor*)rg) + 0x18) << 0xC) - 0.5f;
                }
                func_ov019_020f223c((void*)rg, (s32)var_r0_3, (s32)var_r0_2, (s32)var_r0);
            }
            temp_r0 = actor->sprite.animTableIndex;
            if ((temp_r0 != 3) && (temp_r0 != 0x1A)) {
                rg->unk_1C4 = (s32)(rg->unk_1C4 + 1);
                return;
            }
            rg->unk_1C4 = 0;
            rg->unk_1CC = (s32)(rg->unk_1CC + 1);
            return;
        case 2:
            if (rg->unk_1C4 == 0) {
                func_ov019_020f4494((void*)rg, 9U, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&rg->sprite) == 0) {
                rg->unk_1C4 = (s32)(rg->unk_1C4 + 1);
                return;
            }
            func_ov019_020f457c((void*)rg, func_ov019_020f4608);
            return;
    }
}

// Nonmatching: conversion scheduling and switch layout differ from retail.
void func_ov019_020f4b9c(BtlBoss04RG* rg) {
    fx32              var_r0;
    fx32              var_r0_2;
    fx32              var_r0_3;
    fx32              var_r0_4;
    fx32              var_r0_5;
    fx32              var_r0_6;
    s32               temp_r7;
    s32               temp_r7_2;
    s32               temp_r7_3;
    u32               temp_r1;
    u32               temp_r1_2;
    u32               temp_r1_3;
    u32               temp_r1_4;
    s32               temp_r3;
    BattleEnemyActor* partner;

    // The SDK conversion retains both evaluations of the coordinate queries, as in retail.
    temp_r1 = rg->unk_1CC;
    partner = rg->partner;
    switch (temp_r1) {
        default:
            return;
        case 0:
            if (rg->unk_1C4 == 0) {
                func_ov019_020f4494((void*)rg, 0x12U, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&rg->sprite) != 0) {
                rg->unk_1C4 = 0U;
                rg->unk_1CC = (u32)(rg->unk_1CC + 1);
                return;
            }
            rg->unk_1C4 = (u32)(rg->unk_1C4 + 1);
            return;
        case 1:
            if (rg->unk_1C4 == 0) {
                func_ov019_020f4494((void*)rg, 0x13U, 0);
                var_r0    = FX32_CONVERT(func_ov019_020f427c((BattleActor*)rg) + func_ov019_020f4284((BattleActor*)rg) + 0x60);
                var_r0_2  = FX32_CONVERT(func_ov019_020f4260((BattleActor*)rg) - 0x20);
                temp_r1_2 = (u32)rg->unk_1C0->height;
                temp_r7   = temp_r1_2 + (temp_r1_2 >> 0x1F);
                func_ov019_020f1610((void*)rg, var_r0_2, temp_r7 >> 1, var_r0 - (temp_r7 >> 1));
            }
            temp_r3 = rg->unk_1C4;
            if (*(s32*)(void*)data_ov019_020faa44 != 0) {
                if (temp_r3 % 40 == 0) {
                    var_r0_3 =
                        FX32_CONVERT(func_ov019_020f427c((BattleActor*)rg) + func_ov019_020f4284((BattleActor*)rg) + 0x60);
                    var_r0_4  = FX32_CONVERT(func_ov019_020f4260((BattleActor*)rg) - 0x20);
                    temp_r1_3 = (u32)rg->unk_1C0->height;
                    temp_r7_2 = temp_r1_3 + (temp_r1_3 >> 0x1F);
                    func_ov019_020f19b0((void*)rg, var_r0_4, (temp_r7_2 >> 1) + 0x1000, var_r0_3 - (temp_r7_2 >> 1));
                }
            } else if (temp_r3 % 60 == 0) {
                var_r0_5  = FX32_CONVERT(func_ov019_020f427c((BattleActor*)rg) + func_ov019_020f4284((BattleActor*)rg) + 0x60);
                var_r0_6  = FX32_CONVERT(func_ov019_020f4260((BattleActor*)rg) - 0x20);
                temp_r1_4 = (u32)rg->unk_1C0->height;
                temp_r7_3 = temp_r1_4 + (temp_r1_4 >> 0x1F);
                func_ov019_020f1960((void*)rg, var_r0_6, (temp_r7_3 >> 1) + 0x1000, var_r0_5 - (temp_r7_3 >> 1));
            }
            rg->unk_1C4 = (u32)(rg->unk_1C4 + 1);
            if (partner->sprite.animTableIndex == 0x15) {
                rg->unk_1C4 = 0U;
                rg->unk_1CC = (u32)(rg->unk_1CC + 1);
            }
            if (partner->sprite.animTableIndex != 0x1D) {
                return;
            }
            rg->unk_1C4 = 0U;
            rg->unk_1CC = (u32)(rg->unk_1CC + 2);
            return;
        case 2:
            if (rg->unk_1C4 == 0) {
                func_ov019_020f4494((void*)rg, 0x14U, 1);
            }
            rg->unk_1C4 = (u32)(rg->unk_1C4 + 1);
            if (partner->sprite.animTableIndex == 0x16) {
                rg->unk_1C4 = 0U;
                rg->unk_1CC = (u32)(rg->unk_1CC + 1);
            }
            if (partner->sprite.animTableIndex != 0) {
                return;
            }
            func_ov019_020f457c((void*)rg, func_ov019_020f4608);
            return;
        case 3:
            if (rg->unk_1C4 == 0) {
                func_ov019_020f4494((void*)rg, 0x15U, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&rg->sprite) == 0) {
                rg->unk_1C4 = (u32)(rg->unk_1C4 + 1);
                return;
            }
            func_ov019_020f457c((void*)rg, func_ov019_020f4608);
            return;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f50a8(BtlBoss04RG* rg) {

    switch (rg->unk_1CC) {
        case 0:
            if ((rg->unk_1C4 == 0) && (rg->actor.flags & 0x2000)) {
                BtlEnmAi_GrantRewards((void*)rg);
            }
            if (BossExp1_IsRunning() != 0) {
                func_ov019_020f57c4((void*)rg);
                rg->unk_1C4 = 0;
                rg->unk_1CC = (s32)(rg->unk_1CC + 1);
                return;
            }
            rg->unk_1C4 = (s32)(rg->unk_1C4 + 1);
            return;
        case 1:
            if (!(gBattle->flags & 2)) {
                rg->unk_1D4 = 0;
                return;
            }
            rg->unk_1C4 = (s32)(rg->unk_1C4 + 1);
            return;
    }
}

void func_ov019_020f5150(BtlBoss04RG* rg) {
    if (gBattle->flags & 2) {
        return;
    }
    func_ov019_020f457c((void*)rg, func_ov019_020f4608);
}

void func_ov019_020f5180(void) {
    Display_InitSubBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 2, 3, 0, 0x420C);
    Display_InitSubBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 6, 6, 1, 0x4618);
    g_DisplaySettings.engineState[1].bgSettings[1].priority = 2;
    g_DisplaySettings.engineState[1].bgSettings[2].priority = 1;
    g_DisplaySettings.controls[1].layers |= 6;
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f5220(void) {
    Display_SetSubLayers(g_DisplaySettings.controls[1].layers & ~2 & ~4);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f523c(BtlBoss04RG* rg) {
    OamCellPos result;
    OamCellPos pos;
    Sprite*    sprite = &rg->bgSprites[0].sprite;

    if (sprite->cellTable == NULL) {
        return;
    }
    result               = func_ov019_020f31c4(func_ov019_020f35c0(sprite));
    pos                  = result;
    rg->actor.position.x = FX32_CONVERT(pos.x + (sprite->scaleX + func_ov019_020f4260((BattleActor*)rg)) + 4);
    rg->actor.position.y = FX32_CONVERT(func_ov019_020f427c((BattleActor*)rg)) + rg->unk_1C0->height / 2;
    rg->actor.position.z =
        FX32_CONVERT(pos.y + (sprite->scaleY + func_ov019_020f4284((BattleActor*)rg)) + 4) - rg->unk_1C0->height / 2;
}

void func_ov019_020f53f8(BtlBoss04RG* rg) {
    func_ov019_020f5180();
    func_ov019_020f4414(&rg->bgSprites[0], 0x16);
    func_ov019_020f4454(&rg->bgSprites[1], 0x16);
    BtlSprite_LoadFromTable(1, (void*)&rg->sprite, &data_ov019_020fa168, data_ov019_020fa190, 0x16U, 0xAU, 0xE0U);
}

void func_ov019_020f5460(BtlBoss04RG* rg) {
    BattleStage* camera;
    BattleStage* temp_r1_2;

    if (gBattle->flags & 0x1000) {
        if (func_ov019_020f98e0() == 0) {
            func_ov019_020f3f9c((void*)&rg->bgSprites[0].sprite);
            func_ov019_020f3f9c((void*)&rg->bgSprites[1].sprite);
            camera        = rg->unk_1C0;
            camera->flags = (u16)(camera->flags & ~1);
        }
    } else if (*(s32*)&rg->sprite.sprite.resourceData != 0) {
        func_ov019_020f5180();
        rg->bgSprites[0].bgLayer = 1;
        func_ov019_020f3f2c((void*)&rg->bgSprites[0].sprite);
        rg->bgSprites[1].bgLayer = 2;
        func_ov019_020f3f2c((void*)&rg->bgSprites[1].sprite);
        if (func_ov019_020f98e0() != 0) {
            temp_r1_2        = rg->unk_1C0;
            temp_r1_2->flags = (u16)(temp_r1_2->flags | 1);
        }
    }
    func_ov019_020f4034(&rg->bgSprites[0]);
    func_ov019_020f4034(&rg->bgSprites[1]);
    BtlSprite_Update((void*)&rg->sprite);
    func_ov019_020f523c((void*)rg);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f5538(BtlBoss04RG* rg) {
    f32 var_r0;
    f32 var_r0_2;
    f32 var_r0_3;
    f32 var_r0_4;
    f32 var_r0_5;
    f32 var_r0_6;
    s16 temp_r2;
    s16 temp_r3;
    s32 temp_r6;
    s32 temp_r6_2;
    u32 temp_r0;

    temp_r0 = gBattle->flags;
    if ((temp_r0 & 0x1000) && (temp_r0 & 4)) {
        return;
    }
    if (func_ov019_020f4260((BattleActor*)rg) > 0) {
        var_r0 = 0.5f + (f32)(func_ov019_020f4260((BattleActor*)rg) << 0xC);
    } else {
        var_r0 = (f32)(func_ov019_020f4260((BattleActor*)rg) << 0xC) - 0.5f;
    }
    temp_r6 = BtlStage_ToScreenX(1, (s32)var_r0);
    if (func_ov019_020f4284((BattleActor*)rg) > 0) {
        var_r0_2 = 0.5f + (f32)(func_ov019_020f4284((BattleActor*)rg) << 0xC);
    } else {
        var_r0_2 = (f32)(func_ov019_020f4284((BattleActor*)rg) << 0xC) - 0.5f;
    }
    if (func_ov019_020f427c((BattleActor*)rg) > 0) {
        var_r0_3 = 0.5f + (f32)(func_ov019_020f427c((BattleActor*)rg) << 0xC);
    } else {
        var_r0_3 = (f32)(func_ov019_020f427c((BattleActor*)rg) << 0xC) - 0.5f;
    }
    temp_r3                      = (s16)temp_r6;
    temp_r2                      = (s16)BtlStage_ToScreenY(1, (s32)var_r0_3, (s32)var_r0_2);
    rg->bgSprites[0].sprite.posX = temp_r3;
    rg->bgSprites[0].sprite.posY = temp_r2;
    rg->bgSprites[1].sprite.posX = temp_r3;
    rg->bgSprites[1].sprite.posY = temp_r2;
    func_ov019_020f4050((void*)&rg->bgSprites[0].sprite);
    func_ov019_020f4050((void*)&rg->bgSprites[1].sprite);
    if (func_ov019_020f4260((BattleActor*)rg) > 0) {
        var_r0_4 = 0.5f + (f32)(func_ov019_020f4260((BattleActor*)rg) << 0xC);
    } else {
        var_r0_4 = (f32)(func_ov019_020f4260((BattleActor*)rg) << 0xC) - 0.5f;
    }
    temp_r6_2 = BtlStage_ToScreenX(1, (s32)var_r0_4);
    if (func_ov019_020f4284((BattleActor*)rg) > 0) {
        var_r0_5 = 0.5f + (f32)(func_ov019_020f4284((BattleActor*)rg) << 0xC);
    } else {
        var_r0_5 = (f32)(func_ov019_020f4284((BattleActor*)rg) << 0xC) - 0.5f;
    }
    if (func_ov019_020f427c((BattleActor*)rg) > 0) {
        var_r0_6 = 0.5f + (f32)(func_ov019_020f427c((BattleActor*)rg) << 0xC);
    } else {
        var_r0_6 = (f32)(func_ov019_020f427c((BattleActor*)rg) << 0xC) - 0.5f;
    }
    BtlSprite_SetPosition((void*)&rg->sprite, temp_r6_2, BtlStage_ToScreenY(1, (s32)var_r0_6, (s32)var_r0_5));
    BtlSprite_SetSortKey((void*)&rg->sprite, 0x7FDFFFFF);
    BtlSprite_Render((void*)&rg->sprite);
}

void func_ov019_020f57c4(BtlBoss04RG* rg) {
    func_ov019_020f5220();
    func_ov019_020f423c(&rg->bgSprites[0]);
    func_ov019_020f423c(&rg->bgSprites[1]);
    BtlSprite_Release((void*)&rg->sprite);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov019_020f57f0(TaskPool* pool, Task* task, void* args) {
    BattleStage* camera;
    BattleStage* temp_r3_2;
    BattleStage* temp_r3_3;
    u32          temp_r1_2;
    u32          temp_r1_3;
    BtlBoss04RG* rg;

    rg = task->data;
    MI_CpuSet((void*)rg, 0U, 0x22B0U);
    rg->unk_1C0 = &gBattle->stages[1];
    BtlEnmMgr_PlacePartner(((gBattle->stages[1].width / 2)) + 0x50000, (gBattle->stages[1].height / 2));
    gBattle->flags |= 0x40000000;
    camera            = rg->unk_1C0;
    camera->viewX     = (s32)camera->targetX;
    temp_r3_2         = rg->unk_1C0;
    temp_r3_2->focusY = (s32)temp_r3_2->targetY;
    temp_r3_3         = rg->unk_1C0;
    temp_r3_3->focusZ = (s32)temp_r3_3->targetZ;
    BtlEnmMgr_InitActor((void*)rg, (void*)args);
    rg->actor.centerOffsetX = 0;
    rg->actor.centerHeight  = 0;
    temp_r1_2               = (u32)rg->unk_1C0->width;
    rg->actor.position.x    = (s32)(((s32)(temp_r1_2 + (temp_r1_2 >> 0x1F)) >> 1) - 0x40000);
    temp_r1_3               = (u32)rg->unk_1C0->height;
    rg->actor.position.y    = (s32)((s32)(temp_r1_3 + (temp_r1_3 >> 0x1F)) >> 1);
    rg->actor.position.z    = 0;
    rg->unk_1D4             = 1;
    BtlEnmAi_AddToSubList((void*)rg);
    func_ov019_020f53f8((void*)((BattleActor*)rg));
    func_ov019_020f457c((void*)((BattleActor*)rg), func_ov019_020f45a0);
    return 1;
}

s32 func_ov019_020f58fc(TaskPool* pool, Task* task, void* args) {
    BtlBoss04RGCallback temp_r1;
    BtlBoss04RG*        rg;

    rg = task->data;
    switch (CombatActor_PopPendingCommand((void*)&rg->actor)) {
        case 1:
            break;
        case 3:
            func_ov019_020f457c((void*)&rg->actor, func_ov019_020f50a8);
            break;
        case 6:
            func_ov019_020f457c((void*)&rg->actor, func_ov019_020f5150);
            break;
    }
    temp_r1 = rg->unk_1D0;
    if (temp_r1 != NULL) {
        temp_r1(rg);
    }
    CombatActor_UpdateEffects(1, (void*)&rg->actor);
    func_ov019_020f5460((void*)&rg->actor);
    return (rg->unk_1D4);
}

s32 func_ov019_020f597c(TaskPool* pool, Task* task, void* args) {
    BtlBoss04RG* rg;

    rg = task->data;
    func_ov019_020f42a0((void*)((BattleActor*)rg));
    func_ov019_020f5538((void*)((BattleActor*)rg));
    return 1;
}

s32 func_ov019_020f599c(TaskPool* pool, Task* task, void* args) {
    BtlBoss04RG* rg;

    rg = task->data;
    func_ov019_020f57c4((void*)((BattleActor*)rg));
    BtlEnmAi_RemoveFromSubList((void*)rg);
    return 1;
}

s32 func_ov019_020f59bc(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov019_020fa4b4;
    return stages.iter[arg3](pool, task, arg2);
}

OamCellPos func_ov019_020f5a04(OamCellPiece* piece) {
    OamCellPos pos;

    pos.x = piece->attr1 & 0x1FF;
    pos.y = (u8)piece->attr0;
    if (pos.x >= 0x100) {
        pos.x -= 0x200;
    }
    if (pos.y >= 0x80) {
        pos.y -= 0x100;
    }
    return pos;
}

void func_ov019_020f5a64(OamCellBounds* bounds, OamCellPiece* piece) {
    OamCellPos    pos   = func_ov019_020f5a04(piece);
    OamCellShape* shape = OamMgr_GetCellShape(piece);
    OamCellBounds box;

    box.left   = pos.x;
    box.top    = pos.y;
    box.right  = pos.x + shape->width;
    box.bottom = pos.y + shape->height;
    *bounds    = box;
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f5adc(OamCellPiece* arg0, void* arg1, s32* arg2, OamCellBounds* arg3, s32 arg4, s32 arg5, s32 arg6,
                         s32 arg7, u32 arg8, s32 arg9, s32 argA) {
    // Layout follows the stack: the declaration order below is the address order.
    s32           temp_r10;
    s32           temp_r10_2;
    s32           temp_r3;
    s32           temp_r3_2;
    s32           temp_r8;
    s32           temp_r8_2;
    s32           var_lr;
    s32           var_r10_2;
    s32           var_r10_3;
    s32           var_r10_4;
    s32           var_r3;
    s32           var_r3_2;
    s32           var_r6;
    s32           var_r7;
    s32           var_r8;
    s32           var_r9;
    u16           temp_r2;
    u16           temp_r8_3;
    u32           var_r10;
    s32           tileBase2;
    s32           rowOffset;
    s32           tileBase;
    OamCellPos    tileCountPos;
    OamCellShape* shape;
    OamCellPos    pos;
    s32           flipY;
    s32           flipX;
    s32           paletteRow;
    void*         dst;

    dst          = arg1;
    shape        = OamMgr_GetCellShape((void*)arg0);
    pos          = func_ov019_020f5a04(arg0);
    temp_r2      = arg0->attr2;
    tileCountPos = pos;
    tileBase     = arg4 + ((s32)temp_r2 >> 0xC);
    if (arg6 != 0) {
        temp_r3 = arg3->right - (s16)((u16)tileCountPos.x);
        var_r6  = ((s32)(temp_r3 + ((u32)(temp_r3 >> 2) >> 0x1D)) >> 3) - 1;
    } else {
        temp_r3_2 = (s16)((u16)tileCountPos.x) - arg3->left;
        var_r6    = (s32)(temp_r3_2 + ((u32)(temp_r3_2 >> 2) >> 0x1D)) >> 3;
    }
    if (arg5 != 0) {
        temp_r8   = arg3->bottom - (s16)tileCountPos.y;
        rowOffset = ((s32)(temp_r8 + ((u32)(temp_r8 >> 2) >> 0x1D)) >> 3) - 1;
    } else {
        temp_r8_2 = (s16)tileCountPos.y - arg3->top;
        rowOffset = (s32)(temp_r8_2 + ((u32)(temp_r8_2 >> 2) >> 0x1D)) >> 3;
    }
    temp_r8_3 = arg0->attr1;
    flipY     = (s32)(temp_r8_3 & 0x2000) >> 0xD;
    flipX     = (s32)(temp_r8_3 & 0x1000) >> 0xC;
    if (arg5 != 0) {
        flipY = ~flipY & 1;
    }
    if (arg6 != 0) {
        flipX = ~flipX & 1;
    }
    switch (arg8) {
        default:
            break;
        case 0:
        case 2:
            var_r10 = arg0->charName & 0x1FFF;
            break;
        case 1:
        case 3:
            var_r10 = temp_r2 & 0x3FF;
            break;
    }
    var_r9 = 0;
    if (arg0->attr0 & 0x2000) {
        var_r10 = (u32)((s32)(var_r10 + (var_r10 >> 0x1F)) >> 1);
    }
    if ((s32)shape->unk_04 <= 0) {
        return;
    }
    var_r8     = 0;
    paletteRow = var_r10 + arg7;
    do {
        var_lr = 0;
        var_r3 = shape->unk_00;
        if (var_r3 > 0) {
            var_r7    = 0;
            tileBase2 = rowOffset - var_r9;
            do {
                if (arg9 == 0) {
                    temp_r10 = arg2[0];
                    if (arg6 != 0) {
                        var_r10_2 = (temp_r10 - (s16)((u16)tileCountPos.x)) - var_r7;
                    } else {
                        var_r10_2 = temp_r10 + (s16)((u16)tileCountPos.x) + var_r7;
                    }
                    if ((var_r10_2 > -8) && (var_r10_2 < 0x100)) {
                        goto block_32;
                    }
                } else {
                block_32:
                    if (argA == 0) {
                        temp_r10_2 = arg2[1];
                        if (arg5 != 0) {
                            var_r10_3 = (temp_r10_2 - (s16)tileCountPos.y) - var_r8;
                        } else {
                            var_r10_3 = temp_r10_2 + (s16)tileCountPos.y + var_r8;
                        }
                        if ((var_r10_3 > -8) && (var_r10_3 < 0xC0)) {
                            goto block_38;
                        }
                    } else {
                    block_38:
                        if (arg6 != 0) {
                            var_r10_4 = var_r6 - var_lr;
                        } else {
                            var_r10_4 = var_r6 + var_lr;
                        }
                        if (arg5 != 0) {
                            var_r3_2 = tileBase2;
                        } else {
                            var_r3_2 = rowOffset + var_r9;
                        }
                        ((u16*)dst)[var_r10_4 + (var_r3_2 << 5)] =
                            (paletteRow + ((var_r9 * var_r3) + var_lr)) | (flipX << 0xA) | (flipY << 0xB) | (tileBase << 0xC);
                    }
                }
                var_lr += 1;
                var_r3 = shape->unk_00;
                var_r7 += 8;
            } while (var_lr < var_r3);
        }
        var_r9 += 1;
        var_r8 += 8;
    } while (var_r9 < (s32)shape->unk_04);
}

s32 func_ov019_020f5dac(Unk_Bitfield attrs) {
    return attrs.unk_05 & 0x10;
}

s32 func_ov019_020f5dc8(Unk_Bitfield attrs) {
    return attrs.unk_05 & 0x8;
}

// Nonmatching: MWCC combines the typed cell access; retail computes a halfword offset in separate instructions.
u16 func_ov019_020f5de4(Sprite* sprite) {
    return sprite->cellTable[sprite->cellIndex].pieceCount;
}

OamCellPiece* func_ov019_020f5e00(Sprite* sprite) {
    SpriteCell* cells = sprite->cellTable;

    return (OamCellPiece*)&((u16*)cells)[cells[sprite->cellIndex].pieceOffset];
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f5e18(OamCellBounds* out, Sprite* sprite) {
    OamCellBounds total = data_ov019_020fa5e8;
    OamCellBounds bounds;
    u16           count;
    OamCellPiece* pieces;
    s32           i;

    if ((sprite->cellTable == NULL) || (sprite->cellIndex < 0)) {
        *out = total;
        return;
    }
    count  = func_ov019_020f5de4(sprite);
    pieces = func_ov019_020f5e00(sprite);
    for (i = 0; i < count; i++) {
        func_ov019_020f5a64(&bounds, &pieces[i]);
        Rect_Union((s32*)&total, (s32*)&total, (s32*)&bounds);
    }
    *out = total;
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f5ed4(Ov019BgSprite* bgSprite, void* arg1, OamCellBounds* bounds, s32 arg3, s32 arg4, u32 arg5, s32 arg6,
                         s32 arg7) {
    OamCellPiece* pieces;
    s32           position[2];
    s32           attrs[2];
    void*         dst;
    s32           var_r4;
    u16           temp_r5;

    dst = arg1;
    if (bounds->left == 0x200) {
        return;
    }
    if (bgSprite->sprite.cellTable == NULL) {
        return;
    }
    if ((s32)(bgSprite->sprite.cellIndex) < 0) {
        return;
    }
    temp_r5     = func_ov019_020f5de4(&bgSprite->sprite);
    pieces      = func_ov019_020f5e00(&bgSprite->sprite);
    position[0] = bgSprite->sprite.posX + bgSprite->sprite.scaleX;
    position[1] = bgSprite->sprite.posY + bgSprite->sprite.scaleY;
    attrs[1]    = func_ov019_020f5dac(bgSprite->sprite.unk_0A);
    attrs[0]    = func_ov019_020f5dc8(bgSprite->sprite.unk_0A);
    var_r4      = 0;
    if ((s32)temp_r5 <= 0) {
        return;
    }
    do {
        func_ov019_020f5adc(&pieces[var_r4], dst, position, bounds, arg3, attrs[1], attrs[0], arg4, arg5, arg6, arg7);
        var_r4 += 1;
    } while (var_r4 < (s32)temp_r5);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f5ff8(Ov019BgSprite* bgSprite, SpriteFrameInfo* frameInfo, Unk_Bitfield attrs) {
    BgResource*     temp_r0;
    u32             temp_r4;
    u32             var_lr;
    BgResourceData* temp_r1;

    temp_r4 = bgSprite->sprite.bits_0_1;
    if (bgSprite->charRes != NULL) {
        return;
    }
    temp_r1 = (BgResourceData*)bgSprite->sprite.unk34;
    var_lr  = (temp_r1->header.raw & ~0xFFU) >> 8;
    if (!(temp_r1->header.format & 0xF0)) {
        var_lr -= 4;
    }
    temp_r0           = BgResMgr_AllocChar32((void*)g_BgResourceManagers[temp_r4], temp_r1,
                                             Display_GetBGSettings(temp_r4, bgSprite->bgLayer)->charBase, 8, (s32)var_lr);
    bgSprite->charRes = temp_r0;
    if (temp_r0 == NULL) {
        return;
    }
    MI_CpuSet((void*)(g_BgResourceManagers[temp_r4]->vramBase + ((temp_r0->bitmapIndex - 1) << 8)), 0U, 0x100U);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f60ac(Ov019BgSprite* bgSprite, SpriteFrameInfo* frameInfo, Unk_Bitfield attrs) {
    OamCellPiece* piece;
    u32           temp_r4;

    piece                           = frameInfo->cellPieces;
    bgSprite->sprite.lastCellPieces = piece;
    temp_r4                         = bgSprite->sprite.bits_0_1;
    OamMgr_QueueCellCharTransfers(&g_OamMgr[temp_r4],
                                  g_BgResourceManagers[temp_r4]->vramBase +
                                      (Display_GetBGSettings(temp_r4, bgSprite->bgLayer)->charBase << 0xE),
                                  0x100, (s32)((BgResourceData*)bgSprite->sprite.unk34)->payload, (void*)piece);
    MI_CpuSet((void*)(g_BgResourceManagers[temp_r4]->vramBase +
                      (Display_GetBGSettings(temp_r4, bgSprite->bgLayer)->charBase << 0xE)),
              0U, 0x100U);
}

void func_ov019_020f6164(void* arg0) {
    Sprite*          sprite     = arg0;
    SpriteFrameInfo* renderData = sprite->frameInfoCallback(sprite, 0, SPRITE_FRAME_RENDER);
    u32              engine     = sprite->bits_0_1;

    if (sprite->bits_7 == 0) {
        return;
    }
    if (renderData->cellPieces != NULL) {
        Unk_Bitfield attrs = sprite->unk_0A;

        switch (sprite->bits_3_4) {
            case 0:
            case 2:
                func_ov019_020f5ff8(arg0, renderData, attrs);
                break;
            case 1:
            case 3:
                func_ov019_020f60ac(arg0, renderData, attrs);
                break;
            default:
                break;
        }
    }
    if (sprite->paletteData != NULL && sprite->paletteData->sourcePalette != sprite->unk3C) {
        PaletteMgr_SetSource(g_PaletteManagers[engine], sprite->paletteData, sprite->unk3C);
    }
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov019_020f6230(Ov019BgSprite* bgSprite, SpriteAnimation* arg1) {
    Sprite* sprite = &bgSprite->sprite;
    s32     sp8[5];
    s32     dataType;
    u32     paletteSlots;

    Sprite_Init(sprite);
    sprite->bits_0_1      = arg1->bits_0_1;
    sprite->bit_2         = arg1->bit_6;
    sprite->bits_3_4      = arg1->bits_10_11;
    sprite->animationMode = arg1->bits_12_13;
    sprite->unk_0A        = arg1->unk_02;
    sprite->posX          = arg1->pos.x;
    sprite->posY          = arg1->pos.y;
    sp8[0]                = 4;
    sp8[1]                = arg1->unk_1C;
    sp8[2]                = arg1->unk_20;
    sp8[3]                = arg1->unk_26;
    sp8[4]                = arg1->unk_28;
    dataType              = arg1->dataType;
    switch (arg1->unk_18) {
        case 0: {
            BinIdentifier* iden = (BinIdentifier*)arg1->binIden;

            sprite->resourceData = (BinMgr_FindById((s32)iden) == NULL) ? DatMgr_LoadRawData(dataType, NULL, 0, iden)
                                                                        : DatMgr_LoadUncompressedBin(dataType, iden);
        } break;
        case 1: {
            BinIdentifier* iden = (BinIdentifier*)arg1->binIden;

            sprite->resourceData = (BinMgr_FindById((s32)iden) == NULL) ? DatMgr_LoadCompressedBin(dataType, NULL, 0, iden)
                                                                        : DatMgr_LoadResource(dataType, iden);
        } break;
        case 2: {
            BinIdentifier* iden = (BinIdentifier*)arg1->binIden;
            s16            idx  = arg1->packIndex;

            sprite->resourceData = (BinMgr_FindById((s32)iden) == NULL) ? DatMgr_LoadPackEntry(dataType, NULL, 0, iden, idx, 0)
                                                                        : DatMgr_LoadPackEntryDirect(dataType, iden, idx, 0);
        } break;
        case 3: {
            BinIdentifier* iden = (BinIdentifier*)arg1->binIden;
            s16            idx  = arg1->packIndex;

            sprite->resourceData = (BinMgr_FindById((s32)iden) == NULL) ? DatMgr_LoadPackEntry(dataType, NULL, 0, iden, idx, 1)
                                                                        : DatMgr_LoadPackEntryDirect(dataType, iden, idx, 1);
        } break;
        case 4:
            sprite->resourceData = DatMgr_GeneratePackedData(dataType, NULL, NULL, (BinIdentifier*)arg1->binIden, (s32)&sp8);
            if (sp8[1] > 0) {
                sp8[1] = 1;
            }
            sp8[3] = 3;
            if (sp8[2] > 0) {
                sp8[2] = 2;
            }
            sp8[4] = 4;
            break;
    }
    Sprite_ChangeAnimation(sprite, Data_GetPackEntryData(sprite->resourceData, sp8[4]), arg1->animIndex,
                           (SpriteCell*)Data_GetPackEntryData(sprite->resourceData, sp8[3]));
    if (sp8[1] > 0) {
        sprite->unk34  = Data_GetPackEntryData(sprite->resourceData, sp8[1]);
        sprite->bit_13 = 1;
    }
    paletteSlots = arg1->unk_22;
    if (sp8[2] > 0) {
        if ((arg1->unk_24 == 0) || (arg1->unk_24 == 0xFFFF)) {
            if (arg1->unk_22 == 0) {
                PackEntry* entries = (PackEntry*)((u8*)sprite->resourceData->buffer + sizeof(PackHeader));

                paletteSlots = ((entries[sp8[2]].size + 0x1F) & ~0x1F) >> 5; // palette bytes -> 16-color slots
            }
        } else if (arg1->unk_22 == 0) {
            paletteSlots = 1;
        }
        sprite->unk3C  = Data_GetPackEntryData(sprite->resourceData, sp8[2]);
        sprite->bit_14 = 1;
    }
    // The palette is allocated later (func_ov019_020f3f2c); only its slot count is kept here.
    bgSprite->paletteCount = paletteSlots;
    sprite->lastCellPieces = NULL;
    if (arg1->frameInfoCallback != NULL) {
        sprite->frameInfoCallback = arg1->frameInfoCallback;
    }
    sprite->owner = arg1->owner;
    sprite->frameInfoCallback(sprite, arg1->callbackArg, SPRITE_FRAME_LOAD);
    return 1;
}

void func_ov019_020f662c(Ov019BgSprite* bgSprite) {
    Data* temp_r0;

    bgSprite->sprite.frameInfoCallback(&bgSprite->sprite, 0, 3);
    temp_r0 = bgSprite->sprite.resourceData;
    if (temp_r0 != NULL) {
        DatMgr_ReleaseData((void*)temp_r0);
    }
    Sprite_Init((void*)bgSprite);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f6660(Ov019BgSprite* bgSprite) {
    s32 temp_ip;
    s32 temp_r0;
    s32 temp_r1;
    s32 temp_r5;
    s32 var_r2;
    s32 var_r3;
    u32 temp_r6;

    temp_r6 = bgSprite->sprite.bits_0_1;
    temp_r5 = func_ov019_020f5dc8(((Sprite*)bgSprite)->unk_0A);
    temp_r0 = func_ov019_020f5dac(((Sprite*)bgSprite)->unk_0A);
    temp_r1 = bgSprite->bounds.left;
    temp_ip = bgSprite->bounds.top;
    var_r2  = (0 - (temp_r1 + (bgSprite->sprite.posX + bgSprite->sprite.scaleX))) << 0xC;
    if (temp_r5 != 0) {
        var_r2 += (temp_r1 + bgSprite->bounds.right) << 0xC;
    }
    var_r3 = (0 - (temp_ip + (bgSprite->sprite.posY + bgSprite->sprite.scaleY))) << 0xC;
    if (temp_r0 != 0) {
        var_r3 += (temp_ip + bgSprite->bounds.bottom) << 0xC;
    }
    Display_SetBGOffset(temp_r6, bgSprite->bgLayer, var_r2, var_r3);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f676c(Ov019BgSprite* bgSprite) {
    UnkSmallInternal* internal;

    bgSprite->paletteLoaded = 1;
    if (bgSprite->sprite.paletteData != NULL) {
        return;
    }
    internal = bgSprite->sprite.unk3C;
    if (internal == NULL) {
        return;
    }
    bgSprite->sprite.paletteData =
        PaletteMgr_AllocPalette((void*)(g_PaletteManagers[bgSprite->sprite.bits_0_1]), (void*)internal,
                                bgSprite->paletteSlotType, (s16)(bgSprite->paletteStart), (u32)(bgSprite->paletteCount));
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f67dc(Ov019BgSprite* bgSprite) {
    u32 temp_r5;

    bgSprite->paletteLoaded = 0;
    temp_r5                 = bgSprite->sprite.bits_0_1;
    BgResMgr_ReleaseScreen((void*)g_BgResourceManagers[temp_r5], (void*)bgSprite->screenRes);
    BgResMgr_ReleaseChar((void*)g_BgResourceManagers[temp_r5], (void*)bgSprite->charRes);
    PaletteMgr_ReleaseResource((void*)g_PaletteManagers[temp_r5], (void*)bgSprite->sprite.paletteData);
    bgSprite->screenRes          = NULL;
    bgSprite->charRes            = NULL;
    bgSprite->sprite.paletteData = NULL;
}

void func_ov019_020f6850(Ov019BgSprite* bgSprite) {
    MI_CpuSet(bgSprite, 0, sizeof(Ov019BgSprite));
    Sprite_Init(&bgSprite->sprite);
}

void func_ov019_020f6874(Ov019BgSprite* bgSprite) {
    if (bgSprite->paletteLoaded == 0) {
        return;
    }
    Sprite_Update((void*)bgSprite);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f6890(Ov019BgSprite* bgSprite) {
    OamCellBounds      bounds;
    DisplayBGSettings* bgSettings;
    BgResourceData*    screenData;

    u32 temp_r4;
    u32 temp_r5;
    u32 temp_r7;
    u32 var_r9;

    temp_r7 = bgSprite->sprite.bits_0_1;
    if (bgSprite->paletteLoaded == 0) {
        return;
    }
    func_ov019_020f6164((void*)bgSprite);
    bgSettings = Display_GetBGSettings(temp_r7, bgSprite->bgLayer);
    temp_r5    = bgSettings->screenSizeText;
    temp_r4    = bgSettings->screenBase;
    switch (temp_r5) {
        default:
            break;
        case 0:
            var_r9 = 0x800;
            break;
        case 1:
        case 2:
            var_r9 = 0x1000;
            break;
        case 3:
            var_r9 = 0x2000;
            break;
    }
    screenData = (BgResourceData*)bgSprite->screenStorage;
    MI_CpuSet(screenData->payload, 0U, var_r9);
    func_ov019_020f5e18(&bounds, (void*)bgSprite);
    bgSprite->bounds = bounds;
    func_ov019_020f5ed4((void*)bgSprite, screenData->payload, &bgSprite->bounds, (s32)(bgSprite->paletteStart),
                        8 / (s32)(g_DisplaySettings.engineState[temp_r7].bgSettings[bgSprite->bgLayer].colorMode + 1),
                        bgSprite->sprite.bits_3_4, 0, 0);
    BgResMgr_ReleaseScreen((void*)g_BgResourceManagers[temp_r7], (void*)bgSprite->screenRes);
    bgSprite->screenRes = BgResMgr_AllocScreen((void*)g_BgResourceManagers[temp_r7], screenData, temp_r4, (s32)temp_r5);
    func_ov019_020f6660((void*)bgSprite);
}

s32 func_ov019_020f6a08(Ov019BgSprite* bgSprite, Ov019BgSpriteParams* params) {
    if (bgSprite->sprite.resourceData == NULL && bgSprite->screenRes == NULL && bgSprite->charRes == NULL &&
        bgSprite->sprite.paletteData == NULL)
    {
        func_ov019_020f6850(bgSprite);
        bgSprite->bgLayer         = params->bgLayer;
        bgSprite->paletteSlotType = params->paletteSlotType;
        bgSprite->paletteStart    = params->paletteStart;
        func_ov019_020f6230(bgSprite, &params->anim);
        func_ov019_020f676c(bgSprite);
        return 1;
    }
    return 0;
}

void func_ov019_020f6a7c(Ov019BgSprite* bgSprite) {
    func_ov019_020f67dc((void*)bgSprite);
    if (bgSprite->sprite.frameInfoCallback == NULL) {
        return;
    }
    func_ov019_020f662c((void*)bgSprite);
}

void func_ov019_020f6aa0(BtlBoss04UG* ug, s32 index) {
    void* source;
    u32   i;

    source                    = Data_GetPackEntryData(ug->unk_1350, index);
    ug->unk_1360              = source;
    ug->bgSprite.sprite.unk3C = source;
    for (i = 0; i < 3; i++) {
        ug->sprites[i].basePaletteSource  = ug->unk_1360;
        ug->sprites[i].basePalette        = ug->unk_1364;
        ug->sprites[i].sprite.unk3C       = ug->unk_1360;
        ug->sprites[i].sprite.paletteData = ug->unk_1364;
    }
}

void func_ov019_020f6b14(BtlBoss04UG* ug) {
    u8 temp_r1;

    temp_r1      = data_ov019_020fa730[data_ov019_020faa40[0]];
    ug->unk_1368 = (s32)temp_r1;
    func_ov019_020f6aa0((void*)ug, (s32)temp_r1);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f6b40(BtlBoss04UG* ug) {
    s32 temp_r1;
    u32 temp_ip;
    u32 temp_lr;
    u32 temp_r2;
    u32 temp_r5;

    temp_r5 = *(u32*)&ug->unk_136C;
    temp_lr = temp_r5 >> 0x1F;
    if ((temp_r5 - (0xA * (ug->unk_136C / 10))) != 0) {
        return;
    }
    temp_ip      = ug->unk_136C / 10;
    temp_r2      = temp_ip >> 0x1F;
    temp_r1      = temp_r2 + Overlay019_RotateRight((temp_ip << 0x1E) - temp_r2, 0x1E) + 7;
    ug->unk_1368 = temp_r1;
    func_ov019_020f6aa0((void*)ug, temp_r1);
}

void func_ov019_020f6b94(BtlBoss04UG* ug, s32 arg1) {
    u32 temp_r3;

    temp_r3                = ug->unk_1384;
    ug->unk_1384           = (temp_r3 + arg1);
    data_ov019_020faa40[0] = ((s32)((temp_r3 + arg1)) / 10);
    if ((s32)(data_ov019_020faa40[0]) >= 4) {
        data_ov019_020faa40[0] = 3;
    }
    func_ov019_020f6b14((void*)ug);
}

void func_ov019_020f6be0(BattleActor* actor) {
    func_ov019_020f6b94((void*)actor, 1);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f6bf0(BtlBoss04UG* ug, s16 anim, s32 loop) {
    u16 tableIndex;
    u16 paletteBase;
    s32 i;

    if (ug->sprite.animTableIndex == anim) {
        return;
    }
    tableIndex  = data_ov019_020fa6a0[anim];
    paletteBase = data_ov019_020fa6e8[anim];
    for (i = 0; i < 3; i++) {
        if (tableIndex == 0 || anim == 0x21) {
            if (ug->sprites[i].sprite.frameInfoCallback != NULL) {
                BtlSprite_Release(&ug->sprites[i]);
            }
            BtlEnmMgr_LoadSprite(0, &ug->sprites[i], &data_ov019_020fa178, (const u8*)data_ov019_020fa278, tableIndex, 0,
                                 data_ov019_020fa5cc[i], 2, 2, (s16)(i + paletteBase));
        }
        BtlSprite_SetAnimFromTable(&ug->sprites[i], tableIndex, loop);
    }
    func_ov019_020f6b14(ug);
    ug->sprite.animTableIndex       = anim;
    ug->sprite.sprite.animationMode = loop + 1;
}

void func_ov019_020f6d0c(BtlBoss04UG* ug, s32 arg1, s32 arg2) {
    s32 temp_ip;

    temp_ip = ug->unk_136C;
    if (temp_ip < arg2) {
        return;
    }
    if (temp_ip >= (s32)(arg2 + 3)) {
        return;
    }
    ug->unk_1354[ug->unk_136C - arg2] = DatMgr_LoadPackEntry(1, NULL, 0, (void*)&data_ov019_020fa178,
                                                             (s32)(s16)((temp_ip + data_ov019_020fa6e8[arg1]) - arg2), 0);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f6da0(BtlBoss04UG* ug) {
    s32 var_r4;

    var_r4 = 0;
    do {
        DatMgr_ReleaseData(ug->unk_1354[var_r4]);
        var_r4 += 1;
    } while (var_r4 < 3);
}

void func_ov019_020f6dcc(BtlBoss04UG* ug) {
    *(s32*)(void*)data_ov019_020faa44 = 1;
    func_ov019_020f8f48((void*)ug);
    func_ov019_020f8d38((void*)ug);
    func_ov019_020f6bf0((void*)ug, 0, 0);
}

void func_ov019_020f6e04(BtlBoss04UG* ug) {
    *(s32*)(void*)data_ov019_020faa44 = 0;
    func_ov019_020f8f48((void*)ug);
    func_ov019_020f8d38((void*)ug);
    func_ov019_020f6bf0((void*)ug, 0x17, 0);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f6e3c(BtlBoss04UG* ug) {
    s32 temp_r3;

    if (ug->unk_1388 != 0) {
        return;
    }
    temp_r3 = gBattle->bossMaxHp * 3;
    if ((s32)(gBattle->bossDamageByPartner + gBattle->bossDamageByPlayer) <
        (s32)((s32)(temp_r3 + ((u32)(temp_r3 >> 1) >> 0x1E)) >> 2))
    {
        return;
    }
    ug->unk_1388 = 1;
    BtlEnmAi_PlaySe((void*)ug, 0x513);
}

void func_ov019_020f6e9c(BtlBoss04UG* ug, void (*arg1)(BtlBoss04UG*)) {
    BattleEnemyActor* temp_r4;

    temp_r4 = ug->partner;
    BtlEnmAi_ResetState((void*)ug);
    ug->unk_1378 = arg1;
    ug->unk_1374 = 0;
    ug->unk_136C = 0;
    ug->actor.flags &= ~0x10;
    if (temp_r4 != NULL) {
        temp_r4->actor.flags &= ~0x10;
    }
}

void func_ov019_020f6ee4(BtlBoss04UG* ug) {
    s32 temp_r1;

    if (ug->unk_136C == 0) {
        BtlEnmMgr_SpawnBossBar((void*)ug);
        ug->unk_136C = 0x64;
    }
    temp_r1 = ug->unk_136C;
    if (temp_r1 > 0) {
        ug->unk_136C = (s32)(temp_r1 - 1);
    }
    if ((s32)(ug->unk_136C) > 0) {
        return;
    }
    BtlEnmAi_PlaySe((void*)ug, 0x517);
    func_ov019_020f6e9c((void*)ug, func_ov019_020f6f54);
}

void func_ov019_020f6f54(BtlBoss04UG* ug) {
    s32 temp_r2;

    if (ug->unk_136C == 0) {
        if (*(s32*)(void*)data_ov019_020faa44 != 0) {
            func_ov019_020f6e04((void*)ug);
        }
        func_ov019_020f6bf0((void*)ug, 0x17, 0);
        ug->unk_1370 = (s32)BtlEnmAi_RollIdleTime((void*)ug);
    }
    temp_r2 = ug->unk_136C;
    if (temp_r2 >= (s32)(ug->unk_1370)) {
        if ((s32)(data_ov019_020faa40[0]) < 3) {
            func_ov019_020f6e9c((void*)ug, func_ov019_020f74fc);
        } else {
            func_ov019_020f6e9c((void*)ug, func_ov019_020f83e0);
        }
    } else {
        ug->unk_136C = (s32)(temp_r2 + 1);
    }
    if ((s32)gBattle->bossHp >= (s32)(((gBattle->bossMaxHp * 6) / 10))) {
        return;
    }
    func_ov019_020f6e9c((void*)ug, func_ov019_020f7304);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f704c(BtlBoss04UG* ug) {
    s32          temp_r0_2;
    s32          temp_r0_3;
    s32          temp_r1;
    s32          temp_r2;
    s32          temp_r2_2;
    u32          temp_r0;
    BattleActor* mainActor;

    mainActor = gBattle->player;
    if (ug->unk_136C == 0) {
        if (*(s32*)(void*)data_ov019_020faa44 == 0) {
            func_ov019_020f6dcc((void*)ug);
        }
        func_ov019_020f6bf0((void*)ug, 0, 0);
        ug->unk_1370 = (s32)BtlEnmAi_RollIdleTime((void*)ug->partner);
    }
    temp_r2 = ug->unk_136C;
    if (temp_r2 >= (s32)(ug->unk_1370)) {
        if ((s32)RNG_Next(gBattle->bossDamageByPartner + gBattle->bossDamageByPlayer) < (s32)gBattle->bossDamageByPartner) {
            func_ov019_020f6e9c((void*)ug, func_ov019_020f7834);
        } else {
            BtlBoss04UGStateTable table0 = data_ov019_020fa608;
            func_ov019_020f6e9c((void*)ug, table0.steps[RNG_Next(5U)]);
            temp_r1   = mainActor->position.x;
            temp_r0   = (u32)ug->unk_134C->width;
            temp_r2_2 = (s32)(temp_r0 + (temp_r0 >> 0x1F)) >> 1;
            if (temp_r1 < (s32)(temp_r2_2 - 0x64000)) {
                if (RNG_Next(2U) != 0) {
                    func_ov019_020f6e9c((void*)ug, func_ov019_020f7970);
                } else {
                    func_ov019_020f6e9c((void*)ug, func_ov019_020f8080);
                }
            } else if (temp_r1 > (s32)(temp_r2_2 + 0x64000)) {
                if (RNG_Next(2U) != 0) {
                    func_ov019_020f6e9c((void*)ug, func_ov019_020f7ad0);
                } else {
                    func_ov019_020f6e9c((void*)ug, func_ov019_020f8228);
                }
            } else if (temp_r1 < temp_r2_2) {
                temp_r0_2 = (s32)RNG_Next(0x64U);
                if (temp_r0_2 < 0x3C) {
                    func_ov019_020f6e9c((void*)ug, func_ov019_020f7970);
                } else if (temp_r0_2 < 0x50) {
                    func_ov019_020f6e9c((void*)ug, func_ov019_020f7c2c);
                } else {
                    func_ov019_020f6e9c((void*)ug, func_ov019_020f8080);
                }
            } else {
                temp_r0_3 = (s32)RNG_Next(0x64U);
                if (temp_r0_3 < 0x3C) {
                    func_ov019_020f6e9c((void*)ug, func_ov019_020f7ad0);
                } else if (temp_r0_3 < 0x50) {
                    func_ov019_020f6e9c((void*)ug, func_ov019_020f7c2c);
                } else {
                    func_ov019_020f6e9c((void*)ug, func_ov019_020f8228);
                }
            }
        }
        if (RNG_Next(6U) == 0) {
            func_ov019_020f6e9c((void*)ug, func_ov019_020f7698);
        }
        if ((s32)(data_ov019_020faa40[0]) >= 3) {
            func_ov019_020f6e9c((void*)ug, func_ov019_020f85c8);
        }
        if ((ug->sprites[0].sprite.currentFrame == 0xB) && (ug->sprites[0].sprite.frameTimer == 1)) {
            BtlEnmAi_PlaySe((void*)ug, 0x2C6);
            return;
        }
        return;
    }
    ug->unk_136C = (s32)(temp_r2 + 1);
}

void func_ov019_020f7304(BtlBoss04UG* ug) {
    s32               temp_r2;
    s32               temp_r2_2;
    BattleEnemyActor* temp_r4;

    temp_r2 = ug->unk_1374;
    temp_r4 = ug->partner;
    switch (temp_r2) {
        case 0:
            if (ug->unk_136C == 0) {
                *(s32*)(void*)data_ov019_020faa48 = 0;
                EasyFade_FadeBothDisplays(FADER_SMOOTH, 0x10, 0x1000);
                ug->unk_1370 = 0x3C;
                ug->actor.flags |= 0x10;
                temp_r4->actor.flags |= 0x10;
                BtlEnmAi_PlaySe((void*)ug, 0x2D4);
            }
            if (ug->unk_136C == 1) {
                EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x333);
            }
            temp_r2_2 = ug->unk_136C;
            if (temp_r2_2 < (s32)(ug->unk_1370)) {
                ug->unk_136C = (s32)(temp_r2_2 + 1);
                return;
            }
            ug->unk_136C = 0;
            ug->unk_1374 = (s32)(ug->unk_1374 + 1);
            return;
        case 1:
            if (ug->unk_136C == 0) {
                if (*(s32*)(void*)data_ov019_020faa44 != 0) {
                    func_ov019_020f6e04((void*)ug);
                } else {
                    func_ov019_020f6dcc((void*)ug);
                }
                EasyFade_FadeBothDisplays(FADER_SMOOTH, 0x10, 0x1000);
                ug->unk_1370 = 0x78;
                BtlEnmAi_PlaySe((void*)ug, 0x2D5);
                BtlEnmAi_PlaySe((void*)ug, 0x516);
            }
            if (ug->unk_136C == 1) {
                EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x19A);
            }
            if (((s32)(ug->unk_136C) >= (s32)(ug->unk_1370)) && (EasyFade_IsFading() == 0)) {
                *(s32*)(void*)data_ov019_020faa48 = 1;
                ug->actor.flags &= ~0x10;
                temp_r4->actor.flags &= ~0x10;
                if (*(s32*)(void*)data_ov019_020faa44 != 0) {
                    func_ov019_020f6e9c((void*)ug, func_ov019_020f704c);
                    return;
                }
                func_ov019_020f6e9c((void*)ug, func_ov019_020f6f54);
                return;
            }
            ug->unk_136C = (s32)(ug->unk_136C + 1);
            return;
    }
}

void func_ov019_020f74fc(BtlBoss04UG* ug) {
    s32               temp_r2;
    s32               temp_r2_2;
    BattleEnemyActor* temp_r4;

    temp_r2 = ug->unk_1374;
    temp_r4 = ug->partner;
    switch (temp_r2) {
        case 0:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0((void*)ug, 0x18, 1);
                BtlEnmAi_PlaySe((void*)ug, 0x2C7);
                BtlEnmAi_PlaySe((void*)ug, 0x50D);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprites[0].sprite) != 0) {
                ug->unk_136C = 0;
                ug->unk_1374 = (s32)(ug->unk_1374 + 1);
                return;
            }
            ug->unk_136C = (s32)(ug->unk_136C + 1);
            return;
        case 1:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0((void*)ug, 0x19, 0);
                ug->actor.flags |= 0x10;
                temp_r4->actor.flags |= 0x10;
                ug->unk_1370 = 0x78;
                func_ov019_020f223c((void*)ug, ug->actor.position.x, 0, -0x5C000);
            }
            temp_r2_2 = ug->unk_136C;
            if (temp_r2_2 < (s32)(ug->unk_1370)) {
                ug->unk_136C = (s32)(temp_r2_2 + 1);
                return;
            }
            ug->actor.flags &= ~0x10;
            temp_r4->actor.flags &= ~0x10;
            ug->unk_136C = 0;
            ug->unk_1374 = (s32)(ug->unk_1374 + 1);
            return;
        case 2:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0((void*)ug, 0x1A, 1);
                func_ov019_020f6b94((void*)ug, 0xA);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprites[0].sprite) != 0) {
                func_ov019_020f6e9c((void*)ug, func_ov019_020f6f54);
                return;
            }
            ug->unk_136C = (s32)(ug->unk_136C + 1);
            return;
    }
}

void func_ov019_020f7698(BtlBoss04UG* ug) {
    s32               temp_r2;
    s32               temp_r2_2;
    BattleEnemyActor* temp_r4;

    temp_r2 = ug->unk_1374;
    temp_r4 = ug->partner;
    switch (temp_r2) {
        case 0:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0((void*)ug, 1, 1);
                BtlEnmAi_PlaySe((void*)ug, 0x2C7);
                BtlEnmAi_PlaySe((void*)ug, 0x50D);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprites[0].sprite) != 0) {
                ug->unk_136C = 0;
                ug->unk_1374 = (s32)(ug->unk_1374 + 1);
                return;
            }
            ug->unk_136C = (s32)(ug->unk_136C + 1);
            return;
        case 1:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0((void*)ug, 2, 0);
                ug->actor.flags |= 0x10;
                temp_r4->actor.flags |= 0x10;
                ug->unk_1370 = 0x78;
                func_ov019_020f223c((void*)ug, ug->actor.position.x, 0, -0x6C000);
            }
            temp_r2_2 = ug->unk_136C;
            if (temp_r2_2 < (s32)(ug->unk_1370)) {
                ug->unk_136C = (s32)(temp_r2_2 + 1);
                return;
            }
            ug->actor.flags &= ~0x10;
            temp_r4->actor.flags &= ~0x10;
            ug->unk_136C = 0;
            ug->unk_1374 = (s32)(ug->unk_1374 + 1);
            return;
        case 2:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0((void*)ug, 3, 1);
                func_ov019_020f6b94((void*)ug, 0xA);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprites[0].sprite) != 0) {
                func_ov019_020f6e9c((void*)ug, func_ov019_020f704c);
                return;
            }
            ug->unk_136C = (s32)(ug->unk_136C + 1);
            return;
    }
}

void func_ov019_020f7834(BtlBoss04UG* ug) {
    s32 temp_r2_2;

    switch (ug->unk_1374) {
        case 0:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0((void*)ug, 4, 1);
                BtlEnmAi_PlaySe((void*)ug, 0x2C4);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprites[0].sprite) != 0) {
                ug->unk_136C = 0;
                ug->unk_1374 = (s32)(ug->unk_1374 + 1);
                return;
            }
            ug->unk_136C = (s32)(ug->unk_136C + 1);
            return;
        case 1:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0((void*)ug, 5, 0);
                ug->unk_1370 = (s32)(RNG_Next(0x1EU) + 0x1E);
            }
            temp_r2_2 = ug->unk_136C;
            if (temp_r2_2 < (s32)(ug->unk_1370)) {
                ug->unk_136C = (s32)(temp_r2_2 + 1);
                return;
            }
            ug->unk_136C = 0;
            ug->unk_1374 = (s32)(ug->unk_1374 + 1);
            return;
        case 2:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0((void*)ug, 6, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprites[0].sprite) != 0) {
                func_ov019_020f6e9c((void*)ug, func_ov019_020f704c);
                return;
            }
            ug->unk_136C = (s32)(ug->unk_136C + 1);
            return;
    }
}

void func_ov019_020f7970(BtlBoss04UG* ug) {
    s32 temp_r1;
    s32 temp_r2_2;

    switch (ug->unk_1374) {
        case 0:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0((void*)ug, 7, 1);
                BtlEnmAi_PlaySe((void*)ug, 0x2C3);
                BtlEnmAi_PlaySe((void*)ug, 0x510);
            }
            temp_r1 = ug->unk_136C;
            if (temp_r1 < 0x4C) {
                ug->unk_136C = (s32)(temp_r1 + 1);
                return;
            }
            ug->unk_136C = 0;
            ug->unk_1374 = (s32)(ug->unk_1374 + 1);
            return;
        case 1:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0((void*)ug, 8, 1);
                ug->unk_1370 = 0x3C;
            }
            if (ug->unk_136C == 2) {
                func_ov019_020f1280((void*)ug, ug->actor.position.x - 0x28000, 0x18000, 0);
            }
            temp_r2_2 = ug->unk_136C;
            if (temp_r2_2 < (s32)(ug->unk_1370)) {
                ug->unk_136C = (s32)(temp_r2_2 + 1);
                return;
            }
            ug->unk_136C = 0;
            ug->unk_1374 = (s32)(ug->unk_1374 + 1);
            return;
        case 2:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0((void*)ug, 9, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprites[0].sprite) != 0) {
                func_ov019_020f6e9c((void*)ug, func_ov019_020f704c);
                return;
            }
            ug->unk_136C = (s32)(ug->unk_136C + 1);
            return;
    }
}

void func_ov019_020f7ad0(BtlBoss04UG* ug) {
    s32 temp_r1;

    switch (ug->unk_1374) {
        case 0:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0((void*)ug, 0xA, 1);
                BtlEnmAi_PlaySe((void*)ug, 0x2C3);
                BtlEnmAi_PlaySe((void*)ug, 0x510);
            }
            temp_r1 = ug->unk_136C;
            if (temp_r1 < 0x4C) {
                ug->unk_136C = (s32)(temp_r1 + 1);
                return;
            }
            ug->unk_136C = 0;
            ug->unk_1374 = (s32)(ug->unk_1374 + 1);
            return;
        case 1:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0((void*)ug, 0xB, 1);
            }
            if (ug->unk_136C == 2) {
                func_ov019_020f1280((void*)ug, ug->actor.position.x + 0x28000, 0x18000, 0);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprites[0].sprite) != 0) {
                ug->unk_136C = 0;
                ug->unk_1374 = (s32)(ug->unk_1374 + 1);
                return;
            }
            ug->unk_136C = (s32)(ug->unk_136C + 1);
            return;
        case 2:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0((void*)ug, 0xC, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprites[0].sprite) != 0) {
                func_ov019_020f6e9c((void*)ug, func_ov019_020f704c);
                return;
            }
            ug->unk_136C = (s32)(ug->unk_136C + 1);
            return;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f7c2c(BtlBoss04UG* ug) {
    s32 temp_r0;
    s32 temp_r0_2;

    switch (*(u32*)&ug->unk_1374) {
        default:
            return;
        case 0:
            BtlEnmAi_PlaySe((void*)ug, 0x510);
            if (RNG_Next(2U) != 0) {
                *(u32*)&ug->unk_1374 = 1U;
            } else {
                *(u32*)&ug->unk_1374 = 2U;
            }
            return;
        case 1:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0((void*)ug, 0x1E, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprites[0].sprite) != 0) {
                ug->unk_136C         = 0;
                *(u32*)&ug->unk_1374 = 3U;
                return;
            }
            ug->unk_136C = (s32)(ug->unk_136C + 1);
            return;
        case 2:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0((void*)ug, 0x21, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprites[0].sprite) != 0) {
                ug->unk_136C         = 0;
                *(u32*)&ug->unk_1374 = 4U;
                return;
            }
            ug->unk_136C = (s32)(ug->unk_136C + 1);
            return;
        case 3:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0((void*)ug, 0x1F, 1);
                BtlEnmAi_PlaySe((void*)ug, 0x2CA);
                temp_r0      = BtlEnmAi_AttackAt(0x100U, (void*)ug, ug->actor.position.x - 0x28000, 0x18000, 0);
                ug->unk_1380 = temp_r0;
                if (temp_r0 == 1) {
                    BtlEnmAi_PlaySe((void*)ug, 0x2CB);
                }
                *(s32*)(void*)data_ov019_020faa58 += 1;
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprites[0].sprite) != 0) {
                ug->unk_136C         = 0;
                *(u32*)&ug->unk_1374 = 5U;
                return;
            }
            ug->unk_136C = (s32)(ug->unk_136C + 1);
            return;
        case 4:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0((void*)ug, 0x22, 1);
                BtlEnmAi_PlaySe((void*)ug, 0x2CA);
                temp_r0_2    = BtlEnmAi_AttackAt(0x100U, (void*)ug, ug->actor.position.x + 0x28000, 0x18000, 0);
                ug->unk_1380 = temp_r0_2;
                if (temp_r0_2 == 1) {
                    BtlEnmAi_PlaySe((void*)ug, 0x2CB);
                }
                *(s32*)(void*)data_ov019_020faa58 += 1;
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprites[0].sprite) != 0) {
                ug->unk_136C         = 0;
                *(u32*)&ug->unk_1374 = 6U;
                return;
            }
            ug->unk_136C = (s32)(ug->unk_136C + 1);
            return;
        case 5:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0((void*)ug, 0x20, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprites[0].sprite) == 0) {
                ug->unk_136C = (s32)(ug->unk_136C + 1);
            } else {
                ug->unk_136C         = 0;
                *(u32*)&ug->unk_1374 = 4U;
            }
            if ((s32)(*(s32*)(void*)data_ov019_020faa58) <= 5) {
                return;
            }
            *(s32*)(void*)data_ov019_020faa58 = 0;
            func_ov019_020f6e9c((void*)ug, func_ov019_020f704c);
            return;
        case 6:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0((void*)ug, 0x23, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprites[0].sprite) == 0) {
                ug->unk_136C = (s32)(ug->unk_136C + 1);
            } else {
                ug->unk_136C         = 0;
                *(u32*)&ug->unk_1374 = 3U;
            }
            if ((s32)(*(s32*)(void*)data_ov019_020faa58) <= 5) {
                return;
            }
            *(s32*)(void*)data_ov019_020faa58 = 0;
            func_ov019_020f6e9c((void*)ug, func_ov019_020f704c);
            return;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f7fa8(BtlBoss04UG* ug, s8 arg1, s32 arg2) {
    BattleAttackInfo attack;
    s32              temp_r0_2;
    s32              var_r1;
    BattleActor*     mainActor;

    mainActor = gBattle->player;
    if (ug->unk_1380 != 0) {
        return;
    }
    attack            = *BtlHit_GetAttackInfo(0xFFU);
    attack.halfHeight = 0x30;
    attack.halfDepth  = 0x80;
    attack.halfWidth  = arg1;
    temp_r0_2         = BtlEnmAi_AttackAtWithInfo(&attack, (void*)ug, arg2, 0x18000, 0);
    ug->unk_1380      = temp_r0_2;
    if (temp_r0_2 != 0) {
        var_r1 = 0xC000;
        if (arg2 != 0) {
            var_r1 = -0xC000;
        }
        mainActor->xVelocity = var_r1;
        mainActor->zVelocity = -0x8000;
    }
    if (ug->unk_1380 == 0) {
        return;
    }
    BtlEnmAi_PlaySe((void*)ug, 0x2CD);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f8080(BtlBoss04UG* ug) {
    s32 temp_r1;

    switch (ug->unk_1374) {
        case 0:
            func_ov019_020f6d0c((void*)ug, 0xD, 0);
            if (ug->unk_136C == 3) {
                func_ov019_020f6bf0((void*)ug, 0xD, 1);
                func_ov019_020f6da0((void*)ug);
                BtlEnmAi_PlaySe((void*)ug, 0x511);
            }
            temp_r1 = ug->unk_136C;
            if (temp_r1 < 0x4C) {
                ug->unk_136C = (s32)(temp_r1 + 1);
                return;
            }
            ug->unk_136C = 0;
            ug->unk_1374 = (s32)(ug->unk_1374 + 1);
            return;
        case 1:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0((void*)ug, 0xE, 1);
                ug->unk_1380 = 0;
                func_ov019_020f7fa8((void*)ug, 0x64, 0);
                BtlEnmAi_PlaySe((void*)ug, 0x2CC);
            }
            if (ug->unk_136C == 2) {
                func_ov019_020f7fa8((void*)ug, 0xBC, 0);
            }
            if (ug->unk_136C == 4) {
                func_ov019_020f7fa8((void*)ug, 0x110, 0);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprites[0].sprite) != 0) {
                ug->unk_136C = 0;
                ug->unk_1374 = (s32)(ug->unk_1374 + 1);
                return;
            }
            ug->unk_136C = (s32)(ug->unk_136C + 1);
            return;
        case 2:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0((void*)ug, 0xF, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprites[0].sprite) != 0) {
                func_ov019_020f6e9c((void*)ug, func_ov019_020f704c);
                return;
            }
            ug->unk_136C = (s32)(ug->unk_136C + 1);
            return;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f8228(BtlBoss04UG* ug) {
    s32 temp_r1;

    switch (ug->unk_1374) {
        case 0:
            func_ov019_020f6d0c((void*)ug, 0x10, 0);
            if (ug->unk_136C == 3) {
                func_ov019_020f6bf0((void*)ug, 0x10, 1);
                func_ov019_020f6da0((void*)ug);
                BtlEnmAi_PlaySe((void*)ug, 0x511);
            }
            temp_r1 = ug->unk_136C;
            if (temp_r1 < 0x4C) {
                ug->unk_136C = (s32)(temp_r1 + 1);
                return;
            }
            ug->unk_136C = 0;
            ug->unk_1374 = (s32)(ug->unk_1374 + 1);
            return;
        case 1:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0((void*)ug, 0x11, 1);
                ug->unk_1380 = 0;
                func_ov019_020f7fa8((void*)ug, 0x64, ug->unk_134C->width);
                BtlEnmAi_PlaySe((void*)ug, 0x2CC);
            }
            if (ug->unk_136C == 2) {
                func_ov019_020f7fa8((void*)ug, 0xBC, ug->unk_134C->width);
            }
            if (ug->unk_136C == 4) {
                func_ov019_020f7fa8((void*)ug, 0x110, ug->unk_134C->width);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprites[0].sprite) != 0) {
                ug->unk_136C = 0;
                ug->unk_1374 = (s32)(ug->unk_1374 + 1);
                return;
            }
            ug->unk_136C = (s32)(ug->unk_136C + 1);
            return;
        case 2:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0((void*)ug, 0x12, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprites[0].sprite) != 0) {
                func_ov019_020f6e9c((void*)ug, func_ov019_020f704c);
                return;
            }
            ug->unk_136C = (s32)(ug->unk_136C + 1);
            return;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f83e0(BtlBoss04UG* ug) {
    u32 temp_r2_2;

    switch (ug->unk_1374) {
        case 0:
            if (*(u32*)&ug->unk_136C == 0) {
                func_ov019_020f6bf0((void*)ug, 0x1B, 1);
                BtlEnmAi_PlaySe((void*)ug, 0x2C7);
                BtlEnmAi_PlaySe((void*)ug, 0x512);
            }
            if (*(u32*)&ug->unk_136C == 0x45) {
                BtlEnmAi_PlaySe((void*)ug, 0x2CF);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprites[0].sprite) != 0) {
                *(u32*)&ug->unk_136C = 0U;
                ug->unk_1374         = (s32)(ug->unk_1374 + 1);
            } else {
                *(u32*)&ug->unk_136C = (u32)(*(u32*)&ug->unk_136C + 1);
            }
            break;
        case 1:
            if (*(u32*)&ug->unk_136C == 0) {
                func_ov019_020f6bf0((void*)ug, 0x1C, 0);
                ug->unk_1370 = 0x12C;
                func_ov019_020f1610((void*)ug, ug->actor.position.x, 0, -0x50000);
            }
            if ((*(u32*)&ug->unk_136C - (0x19 * ((ug->unk_136C / 25)))) == 0) {
                func_ov019_020f1d18((void*)ug, ug->actor.position.x, 0x18000, -0x68000);
            }
            temp_r2_2 = *(u32*)&ug->unk_136C;
            if ((s32)temp_r2_2 < (s32)(ug->unk_1370)) {
                *(u32*)&ug->unk_136C = (u32)(temp_r2_2 + 1);
            } else {
                SndMgr_StopPlayingSE(SEIDX_SE_B004_SPATTACK01);
                *(u32*)&ug->unk_136C = 0U;
                ug->unk_1374         = (s32)(ug->unk_1374 + 1);
            }
            break;
        case 2:
            if (*(u32*)&ug->unk_136C == 0) {
                func_ov019_020f6bf0((void*)ug, 0x1D, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprites[0].sprite) != 0) {
                func_ov019_020f6e9c((void*)ug, func_ov019_020f6f54);
                data_ov019_020faa40[0] = 0;
                *(s32*)&ug->unk_1384   = 0;
            } else {
                *(u32*)&ug->unk_136C = (u32)(*(u32*)&ug->unk_136C + 1);
            }
            break;
    }
    func_ov019_020f6b40((void*)ug);
}

void func_ov019_020f85c8(BtlBoss04UG* ug) {
    u32          temp_ip;
    u32          temp_r2;
    u32          temp_r2_2;
    u32          temp_r3;
    BattleActor* mainActor;

    temp_r3   = *(u32*)&ug->unk_1374;
    mainActor = gBattle->player;
    switch (temp_r3) {
        default:
            break;
        case 0:
            if (*(u32*)&ug->unk_136C == 0) {
                func_ov019_020f6bf0((void*)ug, 0x13, 1);
                BtlEnmAi_PlaySe((void*)ug, 0x2C7);
                BtlEnmAi_PlaySe((void*)ug, 0x512);
            }
            if (*(u32*)&ug->unk_136C == 0x22) {
                BtlEnmAi_PlaySe((void*)ug, 0x2CF);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprites[0].sprite) != 0) {
                *(u32*)&ug->unk_136C = 0U;
                *(u32*)&ug->unk_1374 = (u32)(*(u32*)&ug->unk_1374 + 1);
            } else {
                *(u32*)&ug->unk_136C = (u32)(*(u32*)&ug->unk_136C + 1);
            }
            break;
        case 1:
            if (*(u32*)&ug->unk_136C == 0) {
                func_ov019_020f6bf0((void*)ug, 0x14, 0);
                ug->unk_1370 = 0x12C;
                func_ov019_020f1610((void*)ug, ug->actor.position.x, 0, -0x60000);
            }
            if ((s32)(*(u32*)&ug->unk_136C) % 15 == 0) {
                func_ov019_020f1d68((void*)ug, ug->actor.position.x, 0x18000, -0x78000);
            }
            temp_r2 = *(u32*)&ug->unk_136C;
            if ((s32)temp_r2 < (s32)(ug->unk_1370)) {
                *(u32*)&ug->unk_136C = (u32)(temp_r2 + 1);
            } else {
                *(u32*)&ug->unk_136C = 0U;
                *(u32*)&ug->unk_1374 = (u32)(*(u32*)&ug->unk_1374 + 1);
            }
            break;
        case 2:
            if (*(u32*)&ug->unk_136C == 0) {
                func_ov019_020f6bf0((void*)ug, 0x15, 1);
                *(s32*)(void*)data_ov019_020faa48 = 0;
                EasyFade_FadeBothDisplays(FADER_SMOOTH, 0x10, 0x1000);
                ug->unk_1370 = 0x78;
                BtlEnmAi_PlaySe((void*)ug, 0x2D0);
            }
            temp_ip = *(u32*)&ug->unk_136C;
            if (((s32)temp_ip % 30 == 0) && ((s32)temp_ip >= 0x1E)) {
                func_ov019_020f1fa0((void*)ug, mainActor->position.x, mainActor->position.y, 0);
            }
            if (*(u32*)&ug->unk_136C == 1) {
                EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x1000);
            }
            temp_r2_2 = *(u32*)&ug->unk_136C;
            if ((s32)temp_r2_2 < (s32)(ug->unk_1370)) {
                *(u32*)&ug->unk_136C = (u32)(temp_r2_2 + 1);
            } else {
                *(s32*)(void*)data_ov019_020faa48 = 1;
                SndMgr_StopPlayingSE(SEIDX_SE_B004_SPATTACK01);
                *(u32*)&ug->unk_136C = 0U;
                *(u32*)&ug->unk_1374 = (u32)(*(u32*)&ug->unk_1374 + 1);
            }
            break;
        case 3:
            if (*(u32*)&ug->unk_136C == 0) {
                func_ov019_020f6bf0((void*)ug, 0x16, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprites[0].sprite) != 0) {
                func_ov019_020f6e9c((void*)ug, func_ov019_020f704c);
                data_ov019_020faa40[0] = 0;
                *(s32*)&ug->unk_1384   = 0;
            } else {
                *(u32*)&ug->unk_136C = (u32)(*(u32*)&ug->unk_136C + 1);
            }
            break;
    }
    func_ov019_020f6b40((void*)ug);
}

// Nonmatching: typed coordinate entries fold to immediates; retail loads the same values from its constant pool.
void func_ov019_020f88c0(BtlBoss04UG* ug) {
    BattleSpriteAnimation anims[4]; // [1] and [3] are copies of [0] and [2]
    s32                   finished;

    if (ug->unk_136C == 0) {
        (*(s32*)(void*)((u8*)(data_ov019_020fa9f4))) = 1;
        func_ov019_020f8bf0(&anims[0].anim);
        func_ov019_020f8b90(&anims[2].anim);
        anims[0].anim.pos.x = data_ov019_020fa5cc[3];
        anims[0].anim.pos.y = data_ov019_020fa5cc[4];
        anims[2].anim.pos.x = data_ov019_020fa5cc[5];
        anims[2].anim.pos.y = data_ov019_020fa5cc[6];
        anims[1]            = anims[0];
        anims[3]            = anims[2];
        BossExp1_SetAnims((const BossExp1Anims*)anims);
    }
    finished = BossExp1_Play((void*)ug);
    if ((BossExp1_IsRunning() != 0) && ((*(s32*)(void*)((u8*)(data_ov019_020fa9f4))) != 0)) {
        func_ov019_020f8f48((void*)ug);
        (*(s32*)(void*)((u8*)(data_ov019_020fa9f4))) = 0;
    }
    if ((finished == 0) && (EasyFade_IsFading() == 0)) {
        ug->unk_137C = 0;
        return;
    }
    ug->unk_136C = (s32)(ug->unk_136C + 1);
}

void func_ov019_020f89e4(BtlBoss04UG* ug) {
    if (gBattle->flags & 2) {
        return;
    }
    if (*(s32*)(void*)data_ov019_020faa44 != 0) {
        func_ov019_020f6e9c((void*)ug, func_ov019_020f704c);
        return;
    }
    func_ov019_020f6e9c((void*)ug, func_ov019_020f6f54);
}

void func_ov019_020f8a38(void) {
    BattleStage* camera;

    camera = &gBattle->stages[0];
    BtlStage_SetFieldRect(0, 0x60, 0x1B0, 0x1A0, 0x1F0);
    camera->viewTop  = FX_Atan2Idx(0, camera->width);
    camera->floorTop = 0;
    camera->shakeX   = -0x40000;
}

void func_ov019_020f8a98(void) {
    BattleStage* camera;

    camera = &gBattle->stages[1];
    BtlStage_SetFieldRect(1, 0x80, 0x1B0, 0x180, 0x1F8);
    camera->shakeX = 0;
}

void func_ov019_020f8ae0(void) {
    gBattle->stages[0].flags = 0;
    gBattle->stages[1].flags = 0;
    func_ov019_020f8a38();
    func_ov019_020f8a98();
}

void func_ov019_020f8b18(void) {
    Display_InitMainBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 2, 3, 1, 0x20C);
    g_DisplaySettings.engineState[0].bgSettings[2].priority = 2;
    g_DisplaySettings.controls[0].layers |= 4;
    Display_SetBlendCoeffs(0, 6, 0xA);
}

void func_ov019_020f8b90(SpriteAnimation* anim) {
    SpriteAnimation params = data_ov019_020fa61c;
    params.binIden         = &data_ov019_020fa188;
    *anim                  = params;
}

void func_ov019_020f8bf0(SpriteAnimation* anim) {
    SpriteAnimation params = data_ov019_020fa648;
    params.binIden         = &data_ov019_020fa188;
    *anim                  = params;
}

void func_ov019_020f8c50(SpriteAnimation* anim) {
    SpriteAnimation params = data_ov019_020fa674;
    params.binIden         = &data_ov019_020fa170;
    if (*(s32*)(void*)data_ov019_020faa44 != 0) {
        params.unk_1C = 1;
        params.unk_26 = 2;
        params.unk_28 = 3;
    } else {
        params.unk_1C = 4;
        params.unk_26 = 5;
        params.unk_28 = 6;
    }
    *anim = params;
}

void func_ov019_020f8cf8(Ov019BgSprite* bgSprite) {
    Ov019BgSpriteParams params;

    func_ov019_020f8c50(&params.anim);
    params.bgLayer         = 2;
    params.paletteSlotType = 0;
    params.paletteStart    = 0xD;
    func_ov019_020f6a08(bgSprite, &params);
}

void func_ov019_020f8d38(BtlBoss04UG* ug) {
    func_ov019_020f8b18();
    func_ov019_020f8cf8(&ug->bgSprite);
}

void func_ov019_020f8d50(BtlBoss04UG* ug) {
    s32          i;
    BattleStage* camera;
    BattleStage* temp_r1_2;

    if (gBattle->flags & 0x1000) {
        if (func_ov019_020fa11c() == 0) {
            func_ov019_020f67dc((void*)&ug->bgSprite.sprite);
            camera        = ug->unk_134C;
            camera->flags = (u16)(camera->flags & ~1);
        }
    } else {
        func_ov019_020f8b18();
        ug->bgSprite.bgLayer = 2;
        func_ov019_020f676c((void*)&ug->bgSprite.sprite);
        if (func_ov019_020fa11c() != 0) {
            temp_r1_2        = ug->unk_134C;
            temp_r1_2->flags = (u16)(temp_r1_2->flags | 1);
        }
    }
    func_ov019_020f6874(&ug->bgSprite);
    for (i = 0; i < 3; i++) {
        BtlSprite_Update(&ug->sprites[i]);
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f8e04(BtlBoss04UG* ug) {
    s32 x;
    s32 y;
    s32 i;
    u32 flags;

    flags = gBattle->flags;
    if ((flags & 0x1000) && (flags & 4)) {
        return;
    }
    x                        = BtlStage_ToScreenX(0, ug->actor.position.x);
    y                        = BtlStage_ToScreenY(0, 0, -0x60000);
    ug->bgSprite.sprite.posX = (s16)x;
    ug->bgSprite.sprite.posY = (s16)y;
    func_ov019_020f6890(&ug->bgSprite);
    BtlBoss04SpriteDepths depths = data_ov019_020fa5dc;
    depths.values[0]             = data_ov019_020fa740[ug->sprite.animTableIndex];
    for (i = 0; i < 3; i++) {
        BattleSprite* sprite = &ug->sprites[i];

        x = BtlStage_ToScreenX(0, ug->actor.position.x);
        y = BtlStage_ToScreenY(0, 0, -0x60000);
        BtlSprite_SetPosition(sprite, x, y);
        BtlSprite_SetSortKey(sprite, 0x7FFFFFFF - FX32_CONVERT(depths.values[i]));
        BtlSprite_Render(sprite);
        ug->actor.screenX = (s16)x;
        ug->actor.screenY = (s16)(y + 0x60);
    }
}

void func_ov019_020f8f48(BtlBoss04UG* ug) {
    s32 i;

    func_ov019_020f6a7c(&ug->bgSprite);
    for (i = 0; i < 3; i++) {
        if (ug->sprites[i].sprite.frameInfoCallback != NULL) {
            BtlSprite_Release(&ug->sprites[i]);
        }
    }
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov019_020f8f8c(TaskPool* pool, Task* task, void* args) {
    Data*        temp_r0;
    s32          temp_r2;
    u32          temp_r1_4;
    BattleStage* camera;
    BattleStage* temp_r3_2;
    BattleStage* temp_r6;
    BattleActor* mainActor;
    BtlBoss04UG* ug;
    void*        var_r1;

    ug = task->data;
    MI_CpuSet((void*)ug, 0U, 0x138CU);
    ug->unk_134C = &gBattle->stages[0];
    func_ov019_020f8ae0();
    mainActor             = gBattle->player;
    mainActor->position.x = (s32)((gBattle->stages[0].width / 2));
    temp_r2               = (gBattle->stages[0].height / 2);
    mainActor->position.y = temp_r2;
    BtlStage_SetCameraTarget(0, mainActor->position.x, temp_r2, mainActor->position.z);
    temp_r3_2        = ug->unk_134C;
    temp_r3_2->viewX = (s32)temp_r3_2->targetX;
    temp_r6          = ug->unk_134C;
    temp_r6->focusY  = (s32)temp_r6->targetY;
    camera           = ug->unk_134C;
    camera->focusZ   = (s32)camera->targetZ;
    temp_r0          = DatMgr_LoadRawData(1, NULL, 0, &data_ov019_020fa170);
    ug->unk_1350     = temp_r0;
    var_r1           = Data_GetPackEntryData(temp_r0, 7);
    ug->unk_1360     = var_r1;
    ug->unk_1364     = PaletteMgr_AcquireContiguous((void*)(*g_PaletteManagers), (void*)var_r1, 5U, 2U);
    BtlEnmMgr_InitActor((void*)ug, (void*)args);
    temp_r1_4            = (u32)ug->unk_134C->width;
    ug->actor.position.x = (s32)((s32)(temp_r1_4 + (temp_r1_4 >> 0x1F)) >> 1);
    ug->actor.position.y = 0;
    ug->actor.position.z = 0;
    ug->unk_137C         = 1;
    func_ov019_020f6e04((void*)((BattleActor*)ug));
    BtlEnmAi_AddToMainList((void*)ug);
    func_ov019_020f6e9c((void*)((BattleActor*)ug), func_ov019_020f6ee4);
    return 1;
}

s32 func_ov019_020f9104(TaskPool* pool, Task* task, void* args) {
    BtlBoss04UGCallback temp_r1;
    BtlBoss04UG*        ug;

    ug = task->data;
    switch (CombatActor_PopPendingCommand((void*)&ug->actor)) {
        case 1:
            break;
        case 3:
            func_ov019_020f6e9c((void*)&ug->actor, func_ov019_020f88c0);
            break;
        case 6:
            func_ov019_020f6e9c((void*)&ug->actor, func_ov019_020f89e4);
            break;
    }
    temp_r1 = ug->unk_1378;
    if (temp_r1 != NULL) {
        temp_r1(ug);
    }
    CombatActor_UpdateEffects(0, (void*)&ug->actor);
    func_ov019_020f8d50((void*)&ug->actor);
    func_ov019_020f6e3c((void*)&ug->actor);
    return (ug->unk_137C);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov019_020f9194(TaskPool* pool, Task* task, void* args) {
    s32          temp_r0;
    s32          temp_r1;
    BtlBoss04UG* ug;

    ug      = task->data;
    temp_r1 = ug->unk_1368;
    if (*(s32*)(void*)data_ov019_020faa4c != 0) {
        func_ov019_020f6aa0((void*)ug, temp_r1 + 7);
    } else {
        func_ov019_020f6aa0((void*)ug, temp_r1);
    }
    temp_r0 = ug->actor.flags;
    if (temp_r0 & 1) {
        ug->actor.flags = (s32)(temp_r0 & ~1);
    }
    func_ov019_020f8e04((void*)ug);
    return 1;
}

s32 func_ov019_020f91f0(TaskPool* pool, Task* task, void* args) {
    BtlBoss04UG* ug;

    ug = task->data;
    func_ov019_020f8f48((void*)((BattleActor*)ug));
    DatMgr_ReleaseData((void*)ug->unk_1350);
    PaletteMgr_ReleaseResource((void*)(*g_PaletteManagers), (void*)ug->unk_1364);
    BtlEnmAi_RemoveFromMainList((void*)ug);
    BtlEnmAi_ResetPalette((void*)ug);
    return 1;
}

s32 func_ov019_020f923c(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov019_020fa5f8;
    return stages.iter[arg3](pool, task, arg2);
}

void func_ov019_020f9284(BtlFldBoss04RG* rg, void (*arg1)(BtlFldBoss04RG*)) {
    rg->unk_48 = arg1;
    rg->unk_46 = 0;
    rg->unk_44 = 0;
}

void func_ov019_020f9298(void) {
    Display_InitSubBG0(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 0, 1, 0, 0x4004);
    g_DisplaySettings.engineState[1].bgSettings[0].priority = 3;
    g_DisplaySettings.controls[1].layers |= 1;
}

void func_ov019_020f92fc(void) {
    g_DisplaySettings.controls[1].layers |= 0xF;
}

void func_ov019_020f9314(BattleStage* camera) {
    BattleStage* mainCamera = &gBattle->stages[0];
    s32          stepX      = (camera->targetX - camera->viewX) >> 2;
    s32          stepY      = (camera->targetY - camera->focusY) >> 2;
    s32          stepZ      = (camera->targetZ - camera->focusZ) >> 2;
    s32          minX;
    s32          maxX;
    s32          maxY;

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
    camera->viewX += mainCamera->shakeX + (stepX + camera->shakeX);
    camera->focusY += mainCamera->shakeY + (stepY + camera->shakeY);
    camera->focusZ += mainCamera->shakeZ + (stepZ + camera->shakeZ);
    camera->viewY = camera->focusZ + (camera->shakeX + camera->focusY);

    minX = camera->left + 0x70000;
    maxX = (camera->left - 0x70000) + camera->width;
    maxY = camera->height + (camera->top - 0x58000);
    if (camera->viewX < minX) {
        camera->viewX = minX;
    } else if (camera->viewX > maxX) {
        camera->viewX = maxX;
    }
    if (camera->viewY < 0x188000) {
        camera->viewY = 0x188000;
    } else if (camera->viewY > maxY) {
        camera->viewY = maxY;
    }
}

void func_ov019_020f9474(BtlFldBoss04RG* rg) {
    BattleStage* camera;

    camera = rg->unk_00;
    Display_SetBGOffset(rg->screenMapEntry.engineId, rg->screenMapEntry.bgLayer, camera->viewX - 0x80000,
                        camera->viewY - 0x60000);
}

void func_ov019_020f94f4(BtlFldBoss04RG* rg) {
    s16 temp_r1;

    if (rg->unk_44 == 0) {
        rg->unk_44 = 0x64;
    }
    temp_r1 = rg->unk_44;
    if ((s32)temp_r1 > 0) {
        func_02026590(&rg->unk_00->shakeX, 0, (u16)temp_r1);
        rg->unk_44 = (s16)(rg->unk_44 - 1);
    }
    if ((s32)(rg->unk_44) > 0) {
        return;
    }
    func_ov019_020f9284((void*)rg, NULL);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov019_020f9558(TaskPool* pool, Task* task, void* args) {
    Data*           temp_r0;
    BattleStage*    camera;
    BattleStage*    temp_r3_3;
    BattleStage*    temp_r3_4;
    BtlFldBoss04RG* rg;
    void*           var_r1;
    void*           var_r5;

    rg = task->data;
    MI_CpuSet((void*)rg, 0U, 0x4CU);
    rg->unk_00                          = &gBattle->stages[1];
    *(void**)(void*)data_ov019_020faa5c = rg;
    func_ov019_020f9298();
    temp_r0    = DatMgr_LoadRawData(1, NULL, 0, &data_ov019_020fa148);
    rg->unk_04 = temp_r0;
    var_r1     = Data_GetPackEntryData(temp_r0, 4);
    var_r5     = Data_GetPackEntryData(temp_r0, 1);
    rg->unk_38 = ((BgResourceData*)Data_GetPackEntryData(temp_r0, 2))->payload;
    rg->unk_3C = ((BgResourceData*)Data_GetPackEntryData(rg->unk_04, 3))->payload;
    rg->unk_08 = PaletteMgr_AllocPalette((void*)g_PaletteManagers[1], (void*)var_r1, 0U, 0, 0xDU);
    rg->unk_0C = BgResMgr_AllocChar32((void*)g_BgResourceManagers[1], (void*)var_r5,
                                      g_DisplaySettings.engineState[1].bgSettings[0].charBase, 0, 0x7E00);
    func_0200d1d8((void*)&rg->screenMapEntry, 1, 0, NULL, (void*)&rg->unk_38, 2, 1);
    func_0200d858((void*)&rg->screenMapEntry, 0, 1, 0);
    if (*(s32*)args == 0) {
        camera            = rg->unk_00;
        camera->viewX     = (s32)camera->targetX;
        temp_r3_3         = rg->unk_00;
        temp_r3_3->focusY = (s32)temp_r3_3->targetY;
        temp_r3_4         = rg->unk_00;
        temp_r3_4->focusZ = (s32)temp_r3_4->targetZ;
        func_ov019_020f9284((void*)rg, func_ov019_020f94f4);
    } else {
        func_ov019_020f9284((void*)rg, NULL);
    }
    func_ov019_020f9474((void*)rg);
    return 1;
}

s32 func_ov019_020f9734(TaskPool* pool, Task* task, void* args) {
    void (*temp_r1)(BattleActor*);
    BtlFldBoss04RG* rg;

    rg = task->data;
    if (gBattle->flags & 0x1000) {
        return 0;
    }
    temp_r1 = ((void (*)(BattleActor*))rg->unk_48);
    if (temp_r1 != NULL) {
        temp_r1((void*)rg);
    }
    func_ov019_020f9314((void*)((void*)rg->unk_00));
    return 1;
}

s32 func_ov019_020f9780(TaskPool* pool, Task* task, void* args) {
    s32             temp_r2;
    BtlFldBoss04RG* rg;
    void*           var_r1;
    void*           var_r5;

    rg = task->data;
    func_ov019_020f9474((void*)rg);
    if (*(s32*)(void*)data_ov019_020faa4c != 0) {
        PaletteMgr_SetSource((void*)g_PaletteManagers[1], (void*)rg->unk_08, (void*)rg->unk_40);
    } else {
        var_r5     = Data_GetPackEntryData(rg->unk_04, 4);
        temp_r2    = RNG_Next(4U) + 5;
        var_r1     = Data_GetPackEntryData(rg->unk_04, temp_r2);
        rg->unk_40 = var_r1;
        PaletteMgr_SetSource((void*)g_PaletteManagers[1], (void*)rg->unk_08, (void*)var_r5);
    }
    return 1;
}

s32 func_ov019_020f9838(TaskPool* pool, Task* task, void* args) {
    BtlFldBoss04RG* rg;

    rg                                  = task->data;
    *(void**)(void*)data_ov019_020faa5c = NULL;
    func_ov019_020f92fc();
    BgResMgr_ReleaseChar((void*)g_BgResourceManagers[1], (void*)rg->unk_0C);
    PaletteMgr_ReleaseResource((void*)g_PaletteManagers[1], (void*)rg->unk_08);
    ScreenMapper_UnbindLayer(1, 0);
    DatMgr_ReleaseData((void*)rg->unk_04);
    return 1;
}

s32 func_ov019_020f9898(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov019_020fa770;
    return stages.iter[arg3](pool, task, arg2);
}

s32 func_ov019_020f98e0(void) {
    if (*(void**)(void*)data_ov019_020faa5c != NULL) {
        return 1;
    }
    return 0;
}

void func_ov019_020f98fc(BtlFldBoss04UG* ug, void (*arg1)(BtlFldBoss04UG*)) {
    ug->unk_50 = arg1;
    ug->unk_4E = 0;
    ug->unk_4C = 0;
}

void func_ov019_020f9910(void) {
    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 0, 1, 0, 0x4004);
    g_DisplaySettings.engineState[0].bgSettings[1].priority = 3;
    g_DisplaySettings.controls[0].layers |= 2;
}

void func_ov019_020f9974(void) {
    g_DisplaySettings.controls[0].layers |= 0xE;
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov019_020f998c(BattleStage* camera) {
    BattleActor* gauge      = gBattle->player;
    s32          gaugeY     = gauge->position.y;
    fx32         scale      = FX_Divide(0x40000, camera->height);
    s32          halfHeight = gauge->radius / 2;
    s32          targetZ    = FX_Mul(scale, gaugeY) - 0x40000;
    s32          stepX;
    s32          stepY;
    s32          stepZ;
    s32          minX;
    s32          maxX;
    s32          maxY;

    if (camera->targetY < camera->top + FX32_CONVERT(halfHeight)) {
        camera->targetY = camera->top + FX32_CONVERT(halfHeight);
    }
    camera->targetZ = -0x28000;
    stepY           = camera->targetY - camera->focusY;
    stepX           = (camera->targetX - camera->viewX) >> 5;
    stepZ           = targetZ + (-0x28000 - camera->focusZ);
    if (stepY > 0) {
        stepY >>= 3;
    } else {
        stepY >>= 5;
    }
    if (stepZ > 0) {
        stepZ >>= 3;
    } else {
        stepZ >>= 5;
    }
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

    minX = camera->left + 0x80000;
    maxX = (camera->left - 0x80000) + camera->width;
    maxY = (camera->top - 0x60000) + camera->height;
    if (camera->viewX < minX) {
        camera->viewX = minX;
    } else if (camera->viewX > maxX) {
        camera->viewX = maxX;
    }
    if (camera->viewY < 0x150000) {
        camera->viewY = 0x150000;
    } else if (camera->viewY > maxY) {
        camera->viewY = maxY;
    }
    camera->viewX += camera->shakeX;
    camera->viewY += camera->shakeY + camera->shakeZ;
}

void func_ov019_020f9bb0(BtlFldBoss04UG* ug) {
    BattleStage* camera;

    camera = ug->unk_00;
    Display_SetBGOffset(ug->screenMapEntry.engineId, ug->screenMapEntry.bgLayer, camera->viewX - 0x80000,
                        camera->viewY - 0x60000);
}

void func_ov019_020f9c30(BtlFldBoss04UG* ug) {
    s16 temp_r1;

    if (ug->unk_4C == 0) {
        ug->unk_4C = 0x64;
    }
    temp_r1 = ug->unk_4C;
    if ((s32)temp_r1 > 0) {
        func_02026590(&ug->unk_00->shakeX, 0, (u16)temp_r1);
        ug->unk_4C = (s16)(ug->unk_4C - 1);
    }
    if ((s32)(ug->unk_4C) > 0) {
        return;
    }
    EasyTask_CreateTask(&gBattle->commonPool, &data_ov019_020fa464, NULL, 0, NULL, NULL);
    func_ov019_020f98fc((void*)ug, NULL);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov019_020f9cd0(TaskPool* pool, Task* task, void* args) {
    Data*           temp_r0;
    BattleStage*    camera;
    BattleStage*    temp_r3_3;
    BattleStage*    temp_r3_4;
    BtlFldBoss04UG* ug;
    void*           var_r1;
    void*           var_r5;

    ug = task->data;
    MI_CpuSet((void*)ug, 0U, 0x54U);
    ug->unk_00                  = &gBattle->stages[0];
    data_ov019_020faa60.current = ug;
    func_ov019_020f9910();
    temp_r0    = DatMgr_LoadRawData(1, NULL, 0, &data_ov019_020fa150);
    ug->unk_04 = temp_r0;
    var_r1     = Data_GetPackEntryData(temp_r0, 6);
    var_r5     = Data_GetPackEntryData(temp_r0, 1);
    ug->unk_38 = ((BgResourceData*)Data_GetPackEntryData(temp_r0, 2))->payload;
    ug->unk_3C = ((BgResourceData*)Data_GetPackEntryData(ug->unk_04, 3))->payload;
    ug->unk_40 = ((BgResourceData*)Data_GetPackEntryData(ug->unk_04, 4))->payload;
    ug->unk_44 = ((BgResourceData*)Data_GetPackEntryData(ug->unk_04, 5))->payload;
    ug->unk_08 = PaletteMgr_AllocPalette((void*)(*g_PaletteManagers), (void*)var_r1, 0U, 0, 0xDU);
    ug->unk_0C = BgResMgr_AllocChar32((void*)(*g_BgResourceManagers), (void*)var_r5,
                                      g_DisplaySettings.engineState[0].bgSettings[1].charBase, 0, 0x6CE0);
    func_0200d1d8((void*)&ug->screenMapEntry, 0, 1, NULL, (void*)&ug->unk_38, 2, 2);
    func_0200d858((void*)&ug->screenMapEntry, 0, 0, 0);
    if (*(s32*)args == 0) {
        camera            = ug->unk_00;
        camera->viewX     = (s32)camera->targetX;
        temp_r3_3         = ug->unk_00;
        temp_r3_3->focusY = (s32)temp_r3_3->targetY;
        temp_r3_4         = ug->unk_00;
        temp_r3_4->focusZ = (s32)temp_r3_4->targetZ;
        func_ov019_020f98fc((void*)ug, func_ov019_020f9c30);
    } else {
        ug->unk_00->shakeX = 0;
        func_ov019_020f98fc((void*)ug, NULL);
        if (!(gBattle->flags & 1)) {
            EasyTask_CreateTask(&gBattle->commonPool, &data_ov019_020fa464, NULL, 0, NULL, NULL);
        }
    }
    func_ov019_020f9bb0((void*)ug);
    EasyTask_CreateTask(&gBattle->commonPool, (void*)&data_ov019_020fa498, NULL, 0, NULL, NULL);
    return 1;
}

s32 func_ov019_020f9f70(TaskPool* pool, Task* task, void* args) {
    void (*temp_r1)(BattleActor*);
    BtlFldBoss04UG* ug;

    ug = task->data;
    if (gBattle->flags & 0x1000) {
        return 0;
    }
    temp_r1 = ((void (*)(BattleActor*))ug->unk_50);
    if (temp_r1 != NULL) {
        temp_r1((void*)ug);
    }
    func_ov019_020f998c((void*)((void*)ug->unk_00));
    return 1;
}

s32 func_ov019_020f9fbc(TaskPool* pool, Task* task, void* args) {
    s32             temp_r2;
    BtlFldBoss04UG* ug;
    void*           var_r1;
    void*           var_r5;

    ug = task->data;
    func_ov019_020f9bb0((void*)ug);
    if (*(s32*)(void*)data_ov019_020faa4c != 0) {
        PaletteMgr_SetSource((void*)(*g_PaletteManagers), (void*)ug->unk_08, (void*)ug->unk_48);
    } else {
        var_r5     = Data_GetPackEntryData(ug->unk_04, 6);
        temp_r2    = RNG_Next(4U) + 7;
        var_r1     = Data_GetPackEntryData(ug->unk_04, temp_r2);
        ug->unk_48 = var_r1;
        PaletteMgr_SetSource((void*)(*g_PaletteManagers), (void*)ug->unk_08, (void*)var_r5);
    }
    return 1;
}

s32 func_ov019_020fa074(TaskPool* pool, Task* task, void* args) {
    BtlFldBoss04UG* ug;

    ug                          = task->data;
    data_ov019_020faa60.current = NULL;
    func_ov019_020f9974();
    BgResMgr_ReleaseChar((void*)(*g_BgResourceManagers), ug->unk_0C);
    PaletteMgr_ReleaseResource((void*)(*g_PaletteManagers), (void*)ug->unk_08);
    ScreenMapper_UnbindLayer(0, 1);
    DatMgr_ReleaseData((void*)ug->unk_04);
    return 1;
}

s32 func_ov019_020fa0d4(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov019_020fa78c;
    return stages.iter[arg3](pool, task, arg2);
}

s32 func_ov019_020fa11c(void) {
    if (data_ov019_020faa60.current != NULL) {
        return 1;
    }
    return 0;
}
