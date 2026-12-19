// Boss10 (USA overlay 22). See docs/ov019-023-decomp.md for validation and matching status.
#include "Battle/Enemy/Boss/Overlay022.h"

const BinIdentifier data_ov022_020f538c = {3, data_ov022_020f5a78};

const BattleSpriteAnim data_ov022_020f5394[1] = {
    {0x25, 0x27, 0x26, 0},
};

const BattleSpriteDesc data_ov022_020f539c = {&data_ov022_020f538c, data_ov022_020f53bc, 0, 0x2E, 0x74};

const BattleSpriteDesc data_ov022_020f53ac = {&data_ov022_020f538c, data_ov022_020f53bc, 0, 0x2F, 0x74};

const BattleSpriteAnim data_ov022_020f53bc[32] = {
    {   1,    3,    2, 0},
    {   4,    6,    5, 0},
    {   4,    6,    5, 1},
    {   4,    6,    5, 2},
    {0x28, 0x2A, 0x29, 0},
    {0x28, 0x2A, 0x29, 1},
    {   7,    9,    8, 0},
    {   7,    9,    8, 1},
    {   7,    9,    8, 2},
    {   7,    9,    8, 3},
    { 0xA,  0xC,  0xB, 0},
    { 0xA,  0xC,  0xB, 1},
    {0x10, 0x12, 0x11, 0},
    {0x10, 0x12, 0x11, 1},
    {0x10, 0x12, 0x11, 2},
    {0x10, 0x12, 0x11, 3},
    {0x10, 0x12, 0x11, 4},
    {0x16, 0x18, 0x17, 0},
    {0x16, 0x18, 0x17, 1},
    {0x16, 0x18, 0x17, 2},
    {0x16, 0x18, 0x17, 3},
    {0x16, 0x18, 0x17, 4},
    {0x16, 0x18, 0x17, 5},
    {0x1C, 0x1E, 0x1D, 0},
    {0x1C, 0x1E, 0x1D, 1},
    {0x1C, 0x1E, 0x1D, 2},
    {0x1C, 0x1E, 0x1D, 3},
    {0x1C, 0x1E, 0x1D, 4},
    {0x22, 0x24, 0x23, 0},
    {0x2B, 0x2D, 0x2C, 0},
    {0x2B, 0x2D, 0x2C, 1},
    {0x2B, 0x2D, 0x2C, 2},
};

const BattleSpriteDesc data_ov022_020f54bc = {&data_ov022_020f538c, data_ov022_020f5394, 0, 0x30, 0};

const TaskHandle data_ov022_020f54cc = {data_ov022_020f5a94, func_ov022_020f1260, 0x7C};

const TaskStages data_ov022_020f54d8 = {
    func_ov022_020f10f0,
    func_ov022_020f119c,
    func_ov022_020f11d8,
    func_ov022_020f124c,
};

const BattleSpriteAnim data_ov022_020f54e8[32] = {
    {0xD, 0xF, 0xE, 0},
    {  0,   0,   0, 0},
    {  0,   0,   0, 0},
    {  0,   0,   0, 0},
    {  0,   0,   0, 0},
    {  0,   0,   0, 0},
    {  0,   0,   0, 0},
    {  0,   0,   0, 0},
    {  0,   0,   0, 0},
    {  0,   0,   0, 0},
    {  0,   0,   0, 0},
    {  0,   0,   0, 0},
    {  0,   0,   0, 0},
    {  0,   0,   0, 0},
    {  0,   0,   0, 0},
    {  0,   0,   0, 0},
    {  0,   0,   0, 0},
    {  0,   0,   0, 0},
    {  0,   0,   0, 0},
    {  0,   0,   0, 0},
    {  0,   0,   0, 0},
    {  0,   0,   0, 0},
    {  0,   0,   0, 0},
    {  0,   0,   0, 0},
    {  0,   0,   0, 0},
    {  0,   0,   0, 0},
    {  0,   0,   0, 0},
    {  0,   0,   0, 0},
    {  0,   0,   0, 0},
    {  0,   0,   0, 0},
    {  0,   0,   0, 0},
    {  0,   0,   0, 0},
};

const TaskHandle data_ov022_020f55e8 = {data_ov022_020f5aac, func_ov022_020f1494, 0x7C};

const TaskStages data_ov022_020f55f4 = {
    func_ov022_020f12dc,
    func_ov022_020f1378,
    func_ov022_020f140c,
    func_ov022_020f1480,
};

const BattleSpriteAnim data_ov022_020f5604[32] = {
    {0x13, 0x15, 0x14, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
};

const TaskHandle data_ov022_020f5704 = {data_ov022_020f5ac4, func_ov022_020f166c, 0x7C};

const TaskStages data_ov022_020f5710 = {
    func_ov022_020f1510,
    func_ov022_020f15b4,
    func_ov022_020f15f0,
    func_ov022_020f1658,
};

const BattleSpriteAnim data_ov022_020f5720[32] = {
    {0x19, 0x1B, 0x1A, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
};

const TaskHandle data_ov022_020f5820 = {data_ov022_020f5adc, func_ov022_020f18fc, 0x7C};

const TaskStages data_ov022_020f582c = {
    func_ov022_020f16e8,
    func_ov022_020f1784,
    func_ov022_020f1874,
    func_ov022_020f18e8,
};

const BattleSpriteAnim data_ov022_020f583c[32] = {
    {0x1F, 0x21, 0x20, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
    {   0,    0,    0, 0},
};

const BtlBoss10SoundPair data_ov022_020f593c = {
    .ids = {0x000003E5, 0x000003E6},
};

const BtlBoss10SoundTriple data_ov022_020f5944 = {
    .ids = {0x000003CD, 0x000003CE, 0x000003CF},
};

const BtlBoss10SoundTriple data_ov022_020f5950 = {
    .ids = {0x000003E2, 0x000003E3, 0x000003E4},
};

const TaskStages data_ov022_020f595c = {
    func_ov022_020f319c,
    func_ov022_020f3218,
    func_ov022_020f3480,
    func_ov022_020f34e8,
};

const s32 data_ov022_020f596c[5] = {
    0x000003CB, 0x000003CC, 0x000003D0, 0x000003D1, 0x000003D2,
};

const BtlBoss10RGStateTable data_ov022_020f5980 = {
    .steps = {func_ov022_020f1f50, func_ov022_020f21c4, func_ov022_020f24fc, func_ov022_020f2910, func_ov022_020f2dd8},
};

const VtxXY data_ov022_020f5994[8] = {
    { 0,   0},
    { 8,   0},
    { 0,   0},
    { 0,   0},
    {31,   0},
    {-1, -10},
    {22,  10},
    { 0,   0},
};

const TaskHandle data_ov022_020f59b4 = {data_ov022_020f5af4, func_ov022_020f34fc, 0x284};

const u32 data_ov022_020f59c0 = 0x00001616;

const BtlBoss10SoundPair data_ov022_020f59c4 = {
    .ids = {0x000003E5, 0x000003E6},
};

const BtlBoss10UGStateTriple data_ov022_020f59cc = {
    .steps = {func_ov022_020f38d0, func_ov022_020f3a8c, func_ov022_020f3c88},
};

const BtlBoss10SoundTriple data_ov022_020f59d8 = {
    .ids = {0x000003E2, 0x000003E3, 0x000003E4},
};

const BtlBoss10SoundTriple data_ov022_020f59e4 = {
    .ids = {0x000003CD, 0x000003CE, 0x000003CF},
};

const TaskStages data_ov022_020f59f0 = {
    func_ov022_020f4fb8,
    func_ov022_020f5028,
    func_ov022_020f52b8,
    func_ov022_020f5330,
};

const BtlBoss10UGStateTable data_ov022_020f5a00 = {
    .steps = {func_ov022_020f3d14, func_ov022_020f3fa8, func_ov022_020f42dc, func_ov022_020f4790, func_ov022_020f4c60},
};

const s32 data_ov022_020f5a14[5] = {
    0x000003CB, 0x000003CC, 0x000003D0, 0x000003D1, 0x000003D2,
};

const VtxXY data_ov022_020f5a28[8] = {
    { 0,   0},
    { 8,   0},
    { 0,   0},
    { 0,   0},
    {31,   0},
    {-1, -10},
    {22,  10},
    { 0,   0},
};

const TaskHandle data_ov022_020f5a48 = {data_ov022_020f5b08, func_ov022_020f5344, 0x288};

const BattleSpriteDesc* data_ov022_020f5a60[6] = {
    &data_ov022_020f539c, &data_ov022_020f53ac, &data_ov022_020f539c,
    &data_ov022_020f53ac, &data_ov022_020f539c, &data_ov022_020f53ac,
};

char data_ov022_020f5a78[28] = "Apl_Mor/Grp_BtlBoss10.bin";

char data_ov022_020f5a94[24] = "Tsk_BtlBoss10_EffDash";

char data_ov022_020f5aac[24] = "Tsk_BtlBoss10_EffJump";

char data_ov022_020f5ac4[24] = "Tsk_BtlBoss10_EffBack";

char data_ov022_020f5adc[24] = "Tsk_BtlBoss10_EffRush";

char data_ov022_020f5af4[20] = "Tsk_BtlBoss10_RG";

char data_ov022_020f5b08[24] = "Tsk_BtlBoss10_UG";

// Nonmatching: Recovered C; instruction matching remains.
void func_ov022_020f1080(void) {
    if (gBattle->encounterId == 0x1A) {
        return;
    }
    if (gSaveData.battleClearTime <= 0x7BCU) {
        return;
    }
    gBattle->goal = 2;
    gBattle->flags |= 0x20000000;
    gBattle->flags |= 0x200000;
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov022_020f10f0(TaskPool* pool, Task* task, void* args) {
    BtlBoss10EffectParams* params = args;
    s32                    var_r1;
    u32                    temp_r6;
    BtlBoss10Effect*       effect;
    BattleEnemyActor*      enemy;

    enemy   = params->owner;
    effect  = task->data;
    temp_r6 = enemy->sprite.sprite.bits_0_1;
    MI_CpuSet((void*)effect, 0U, 0x7CU);
    effect->owner      = params->owner;
    effect->position.x = (s32)(enemy->actor.position.x);
    effect->position.y = (s32)(enemy->actor.position.y);
    BtlSprite_LoadFromTable((s32)temp_r6, (void*)&effect->sprite, &data_ov022_020f538c, data_ov022_020f54e8, 0U, 0x30U, 0U);
    BtlSprite_SetAnimFromTable((void*)&effect->sprite, 0U, 1);
    if (enemy->actor.isFlipped != 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    BtlSprite_SetFlip((void*)&effect->sprite, var_r1);
    return 1;
}

s32 func_ov022_020f119c(TaskPool* pool, Task* task, void* args) {
    BtlBoss10Effect* effect;

    effect = task->data;
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 0;
    }
    if (SpriteMgr_IsAnimationFinished((void*)((Sprite*)effect)) != 0) {
        return 0;
    }
    BtlSprite_Update((void*)((BattleSprite*)effect));
    return 1;
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov022_020f11d8(TaskPool* pool, Task* task, void* args) {
    VtxXY screen;

    s32              warp;
    BtlBoss10Effect* effect;

    effect = task->data;
    BtlStage_WorldToScreen(BtlEnmMgr_GetSpriteStageIndex((void*)effect), (void*)&screen.x, (void*)&screen.y,
                           effect->position.x, effect->position.y, effect->position.z);
    warp = 0x7FFFEFFF - effect->position.y;
    BtlSprite_SetPosition((void*)&effect->sprite, (s32)(screen.x), (s32)(screen.y));
    BtlSprite_SetSortKey((void*)&effect->sprite, warp);
    BtlSprite_Render((void*)&effect->sprite);
    return 1;
}

s32 func_ov022_020f124c(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release((void*)((BattleSprite*)task->data));
    return 1;
}

s32 func_ov022_020f1260(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov022_020f54d8;
    return stages.iter[arg3](pool, task, arg2);
}

s32 func_ov022_020f12a8(BattleEnemyActor* owner) {
    BtlBoss10EffectParams params;
    params.owner = owner;
    return EasyTask_CreateTask((TaskPool*)BtlEnmMgr_GetActorPool((void*)owner), &data_ov022_020f54cc, NULL, 0, NULL, &params);
}

s32 func_ov022_020f12dc(TaskPool* pool, Task* task, void* args) {
    BtlBoss10EffectParams* params = args;
    s32                    var_r1;
    u32                    temp_r6;
    BtlBoss10Effect*       effect;
    BattleEnemyActor*      enemy;

    enemy   = params->owner;
    effect  = task->data;
    temp_r6 = enemy->sprite.sprite.bits_0_1;
    MI_CpuSet((void*)effect, 0U, 0x7CU);
    effect->owner = params->owner;
    BtlSprite_LoadFromTable((s32)temp_r6, (void*)&effect->sprite, &data_ov022_020f538c, data_ov022_020f5604, 0U, 0x30U, 0U);
    BtlSprite_SetAnimFromTable((void*)&effect->sprite, 0U, 1);
    if (enemy->actor.isFlipped != 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    BtlSprite_SetFlip((void*)&effect->sprite, var_r1);
    return 1;
}

s32 func_ov022_020f1378(TaskPool* pool, Task* task, void* args) {
    BtlBoss10Effect*  effect;
    BattleEnemyActor* enemy;

    effect = task->data;
    enemy  = effect->owner;
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 0;
    }
    if (BtlEnmAi_IsBusy((void*)enemy) != 0) {
        return 0;
    }
    if (SpriteMgr_IsAnimationFinished((void*)((Sprite*)effect)) != 0) {
        return 0;
    }
    effect->position.x = (s32)(enemy->actor.position.x);
    effect->position.y = (s32)(enemy->actor.position.y);
    effect->position.z = (s32)(enemy->actor.position.z);
    BtlSprite_Update((void*)((BattleSprite*)effect));
    if (effect->timer == 0x1E) {
        BtlEnmAi_PlaySe((void*)enemy, 0x2BA);
    }
    effect->timer = (s32)(effect->timer + 1);
    return 1;
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov022_020f140c(TaskPool* pool, Task* task, void* args) {
    VtxXY screen;

    s32              warp;
    BtlBoss10Effect* effect;

    effect = task->data;
    BtlStage_WorldToScreen(BtlEnmMgr_GetSpriteStageIndex((void*)effect), (void*)&screen.x, (void*)&screen.y,
                           effect->position.x, effect->position.y, effect->position.z);
    warp = 0x7FFFEFFF - effect->position.y;
    BtlSprite_SetPosition((void*)&effect->sprite, (s32)(screen.x), (s32)(screen.y));
    BtlSprite_SetSortKey((void*)&effect->sprite, warp);
    BtlSprite_Render((void*)&effect->sprite);
    return 1;
}

s32 func_ov022_020f1480(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release((void*)((BattleSprite*)task->data));
    return 1;
}

s32 func_ov022_020f1494(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov022_020f55f4;
    return stages.iter[arg3](pool, task, arg2);
}

s32 func_ov022_020f14dc(BattleEnemyActor* owner) {
    BtlBoss10EffectParams params;
    params.owner = owner;
    return EasyTask_CreateTask((TaskPool*)BtlEnmMgr_GetActorPool((void*)owner), &data_ov022_020f55e8, NULL, 0, NULL, &params);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov022_020f1510(TaskPool* pool, Task* task, void* args) {
    BtlBoss10EffectParams* params = args;
    u32                    temp_r6;
    BtlBoss10Effect*       effect;
    BattleEnemyActor*      enemy;

    enemy   = params->owner;
    effect  = task->data;
    temp_r6 = enemy->sprite.sprite.bits_0_1;
    MI_CpuSet((void*)effect, 0U, 0x7CU);
    effect->owner      = params->owner;
    effect->position.x = (s32)(enemy->actor.position.x);
    effect->position.y = (s32)(enemy->actor.position.y);
    BtlSprite_LoadFromTable((s32)temp_r6, (void*)&effect->sprite, &data_ov022_020f538c, data_ov022_020f5720, 0U, 0x30U, 0U);
    BtlSprite_SetAnimFromTable((void*)&effect->sprite, 0U, 1);
    BtlEnmAi_PlaySe((void*)enemy, 0x2BA);
    return 1;
}

s32 func_ov022_020f15b4(TaskPool* pool, Task* task, void* args) {
    BtlBoss10Effect* effect;

    effect = task->data;
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 0;
    }
    if (SpriteMgr_IsAnimationFinished((void*)((Sprite*)effect)) != 0) {
        return 0;
    }
    BtlSprite_Update((void*)((BattleSprite*)effect));
    return 1;
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov022_020f15f0(TaskPool* pool, Task* task, void* args) {
    VtxXY screen;

    BtlBoss10Effect* effect;

    effect = task->data;
    BtlStage_WorldToScreen(BtlEnmMgr_GetSpriteStageIndex((void*)effect), (void*)&screen.x, (void*)&screen.y,
                           effect->position.x, effect->position.y, effect->position.z);
    BtlSprite_SetPosition((void*)&effect->sprite, (s32)(screen.x), (s32)(screen.y));
    BtlSprite_SetSortKey((void*)&effect->sprite, 0x7FFFEFFF);
    BtlSprite_Render((void*)&effect->sprite);
    return 1;
}

s32 func_ov022_020f1658(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release((void*)((BattleSprite*)task->data));
    return 1;
}

s32 func_ov022_020f166c(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov022_020f5710;
    return stages.iter[arg3](pool, task, arg2);
}

s32 func_ov022_020f16b4(BattleEnemyActor* owner) {
    BtlBoss10EffectParams params;
    params.owner = owner;
    return EasyTask_CreateTask((TaskPool*)BtlEnmMgr_GetActorPool((void*)owner), &data_ov022_020f5704, NULL, 0, NULL, &params);
}

s32 func_ov022_020f16e8(TaskPool* pool, Task* task, void* args) {
    BtlBoss10EffectParams* params = args;
    s32                    var_r1;
    u32                    temp_r6;
    BtlBoss10Effect*       effect;
    BattleEnemyActor*      enemy;

    enemy   = params->owner;
    effect  = task->data;
    temp_r6 = enemy->sprite.sprite.bits_0_1;
    MI_CpuSet((void*)effect, 0U, 0x7CU);
    effect->owner = params->owner;
    BtlSprite_LoadFromTable((s32)temp_r6, (void*)&effect->sprite, &data_ov022_020f538c, data_ov022_020f583c, 0U, 0x30U, 0U);
    BtlSprite_SetAnimFromTable((void*)&effect->sprite, 0U, 0);
    if (enemy->actor.isFlipped != 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    BtlSprite_SetFlip((void*)&effect->sprite, var_r1);
    return 1;
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov022_020f1784(TaskPool* pool, Task* task, void* args) {
    f32               var_r0;
    f32               var_r0_2;
    s16               temp_r8;
    s32               temp_r4;
    BattleStage*      camera;
    s32               temp_r9;
    BtlBoss10Effect*  effect;
    BattleEnemyActor* enemy;

    effect = task->data;
    enemy  = effect->owner;
    camera = BtlEnmMgr_GetSpriteStage((void*)effect);
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 0;
    }
    if (BtlEnmAi_IsBusy((void*)enemy) != 0) {
        return 0;
    }
    temp_r8 = enemy->actor.radius;
    temp_r9 = temp_r8 << 0xC;
    if ((s32)temp_r8 > 0) {
        var_r0 = 0.5f + (f32)temp_r9;
    } else {
        var_r0 = (f32)temp_r9 - 0.5f;
    }
    temp_r4 = enemy->actor.position.x;
    if (temp_r4 >= (s32)((0 - (s32)var_r0) * 2)) {
        if ((s32)temp_r8 > 0) {
            var_r0_2 = 0.5f + (f32)temp_r9;
        } else {
            var_r0_2 = (f32)temp_r9 - 0.5f;
        }
        if (temp_r4 > camera->width + ((s32)var_r0_2 * 2)) {

            return 0;
        }
        effect->position.x = temp_r4;
        effect->position.y = (s32)(enemy->actor.position.y);
        effect->position.z = (s32)(enemy->actor.position.z);
        BtlSprite_Update((void*)&effect->sprite);
        return 1;
    }
    return 0;
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov022_020f1874(TaskPool* pool, Task* task, void* args) {
    VtxXY screen;

    s32              warp;
    BtlBoss10Effect* effect;

    effect = task->data;
    BtlStage_WorldToScreen(BtlEnmMgr_GetSpriteStageIndex((void*)effect), (void*)&screen.x, (void*)&screen.y,
                           effect->position.x, effect->position.y, effect->position.z);
    warp = 0x7FFFEFFF - effect->position.y;
    BtlSprite_SetPosition((void*)&effect->sprite, (s32)(screen.x), (s32)(screen.y));
    BtlSprite_SetSortKey((void*)&effect->sprite, warp);
    BtlSprite_Render((void*)&effect->sprite);
    return 1;
}

s32 func_ov022_020f18e8(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release((void*)((BattleSprite*)task->data));
    return 1;
}

s32 func_ov022_020f18fc(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov022_020f582c;
    return stages.iter[arg3](pool, task, arg2);
}

s32 func_ov022_020f1944(BattleEnemyActor* owner) {
    BtlBoss10EffectParams params;
    params.owner = owner;
    return EasyTask_CreateTask((TaskPool*)BtlEnmMgr_GetActorPool((void*)owner), &data_ov022_020f5820, NULL, 0, NULL, &params);
}

void func_ov022_020f1978(s32 scalar, Vec* src, Vec* dest) {
    Vec origin;

    origin.x = 0;
    origin.y = 0;
    origin.z = 0;
    Vec_MultAdd(scalar, src, &origin, dest);
}

void func_ov022_020f19a4(BtlBoss10RG* rg, void (*arg1)(BtlBoss10RG*)) {
    BtlEnmMgr_ResetNoise((void*)rg);
    rg->unk_200                 = arg1;
    rg->unk_1FC                 = 0;
    rg->unk_1F8                 = 0;
    rg->actor.zGravity          = 0;
    rg->actor.linearDampingStep = 0x19A;
    BtlEnmMgr_ClearAfterimage((void*)&rg->unk_22C[0]);
    rg->unk_27C = 0;
}

void func_ov022_020f19ec(BtlBoss10RG* rg) {
    if (BtlEnmAi_UpdateEntrance((void*)rg) != 0) {
        return;
    }
    func_ov022_020f19a4((void*)rg, func_ov022_020f1a14);
}

void func_ov022_020f1a14(BtlBoss10RG* rg) {
    s16               temp_r2;
    BattleEnemyActor* partner;

    partner = rg->partner;
    if (rg->unk_1F8 == 0) {
        BtlSprite_SetAnimFromTable((void*)&rg->sprite, 0U, 0);
        BtlEnmAi_FacePartner((void*)rg);
        rg->unk_1FA = BtlEnmAi_RollIdleTime((void*)rg);
    }
    temp_r2 = rg->unk_1F8;
    if ((s32)temp_r2 > (s32)(rg->unk_1FA)) {
        if (BtlEnmAi_RollAttack((void*)rg) != 0) {
            if (BtlEnmAi_ClaimSubAttackSlot((s32)rg) != 0) {
                func_ov022_020f19a4((void*)rg, func_ov022_020f1e1c);
            }
        } else if (RNG_Next(5U) != 0) {
            func_ov022_020f19a4((void*)rg, func_ov022_020f1b4c);
        } else {
            func_ov022_020f19a4((void*)rg, func_ov022_020f1d90);
        }
        if (partner->actor.flags & 8) {
            func_ov022_020f19a4((void*)rg, func_ov022_020f1e1c);
        } else if (RNG_Next(0xAU) == 0) {
            BtlEnmAi_ReleaseSubAttackSlot((void*)rg);
            BtlEnmAi_ClearHitSource((void*)rg);
            func_ov022_020f19a4((void*)rg, func_ov022_020f30f8);
        }
    } else {
        rg->unk_1F8 = (s16)(temp_r2 + 1);
    }
    if (!(partner->flags18C & 0x80)) {
        return;
    }
    func_ov022_020f19a4((void*)rg, func_ov022_020f1d90);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov022_020f1b4c(BtlBoss10RG* rg) {
    s16 temp_r2_4;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r2;
    s32 temp_r2_2;
    s32 temp_r2_3;
    s32 temp_r2_5;
    s32 var_r0;
    s32 var_r0_2;

    if (rg->unk_1F8 == 0) {
        BtlEnmAi_FacePartner((void*)rg);
        BtlEnmAi_FindSubSpot((void*)rg, (void*)&rg->unk_208, (void*)&rg->unk_20C);
        temp_r2 = gBattle->stages[1].width;
        temp_r0 = temp_r2 + ((u32)(temp_r2 >> 1) >> 0x1E);
        if ((s32)(rg->unk_208) < (s32)((temp_r2 / 2))) {
            var_r0 = (temp_r0 >> 2) - 0x14000;
        } else {
            var_r0 = ((temp_r0 >> 2) * 3) + 0x14000;
        }
        rg->unk_208 = var_r0;
        if (RNG_Next(2U) != 0) {
            var_r0_2 = 0;
        } else {
            var_r0_2 = -0x40000;
        }
        rg->unk_210 = var_r0_2;
        temp_r2_2   = rg->actor.isFlipped;
        if (((temp_r2_2 == 0) && ((s32)rg->actor.position.x >= (s32)(rg->unk_208))) ||
            ((temp_r2_2 != 0) && ((s32)rg->actor.position.x <= (s32)(rg->unk_208))))
        {
            BtlSprite_SetAnimFromTable((void*)&rg->sprite, 1U, 0);
        } else {
            BtlSprite_SetAnimFromTable((void*)&rg->sprite, 3U, 0);
        }
        rg->unk_1FA =
            func_ov003_020cb910((void*)&rg->unk_214, (void*)&rg->unk_218, (void*)&rg->unk_21C, rg->actor.position.x,
                                rg->actor.position.y, rg->actor.position.z, rg->unk_208, rg->unk_20C, rg->unk_210, 0xA000);
        BtlEnmMgr_ClearAfterimage((void*)&rg->unk_22C[0]);
        BtlEnmAi_PlaySe((void*)rg, 0x2B8);
    }
    rg->actor.position.x += rg->unk_214;
    rg->actor.position.y += rg->unk_218;
    rg->actor.position.z += rg->unk_21C;
    temp_r2_3 = rg->actor.isFlipped;
    if (((temp_r2_3 == 1) && (temp_r0_2 = gBattle->stages[1].width, ((s32)rg->actor.position.x > (s32)((temp_r0_2 / 2))))) ||
        ((temp_r2_3 == 0) && (temp_r0_3 = gBattle->stages[1].width, ((s32)rg->actor.position.x < (s32)((temp_r0_3 / 2))))))
    {
        rg->homeX = (s32)(rg->unk_208);
        rg->homeY = (s32)(rg->unk_20C);
        rg->homeZ = (s32)(rg->unk_210);
    }
    temp_r2_4 = rg->unk_1F8;
    if ((s32)temp_r2_4 < (s32)(rg->unk_1FA)) {
        rg->unk_1F8 = (s16)(temp_r2_4 + 1);
        return;
    }
    BtlEnmAi_FacePartner((void*)rg);
    rg->homeX            = (s32)rg->actor.position.x;
    rg->homeY            = (s32)rg->actor.position.y;
    temp_r2_5            = rg->unk_210;
    rg->actor.position.z = temp_r2_5;
    rg->homeZ            = temp_r2_5;
    func_ov022_020f19a4((void*)rg, func_ov022_020f1a14);
}

void func_ov022_020f1d90(BtlBoss10RG* rg) {
    s32 temp_r4;

    temp_r4 = BtlEnmMgr_UpdateSwap((void*)rg, 4U);
    if ((rg->unk_1F4 == 1) && (rg->unk_1EC == 0)) {
        BtlEnmAi_PlaySe((void*)rg, 0x2BE);
    }
    if ((rg->unk_1F4 == 2) && (rg->unk_1EC == 0)) {
        BtlEnmAi_PlaySe((void*)rg, 0x2BF);
    }
    if (temp_r4 == 0) {
        func_ov022_020f19a4((void*)rg, func_ov022_020f1a14);
        return;
    }
    rg->unk_1F8 = (s16)(rg->unk_1F8 + 1);
}

void func_ov022_020f1e1c(BtlBoss10RG* rg) {
    BattleEnemyActor* partner;
    BattleActor*      mainActor;

    partner   = rg->partner;
    mainActor = gBattle->partner;
    if (BtlEnmAi_UpdateFlash((void*)rg) != 0) {
        return;
    }
    BtlBoss10RGStateTable table0 = data_ov022_020f5980;
    func_ov022_020f19a4((void*)rg, table0.steps[RNG_Next(5U)]);
    if ((s32)rg->actor.position.z >= 0) {
        func_ov022_020f19a4((void*)rg, func_ov022_020f1f50);
    } else {
        func_ov022_020f19a4((void*)rg, func_ov022_020f2910);
    }
    if (RNG_Next(5U) == 0) {
        func_ov022_020f19a4((void*)rg, func_ov022_020f24fc);
    }
    if (((s32)rg->actor.position.z >= 0) && ((s32)mainActor->position.z < 0)) {
        func_ov022_020f19a4((void*)rg, func_ov022_020f21c4);
    }
    if (((u32)(rg->spriteIndex) >= 4U) && (RNG_Next(2U) != 0)) {
        func_ov022_020f19a4((void*)rg, func_ov022_020f2dd8);
    }
    if (!(partner->actor.flags & 8)) {
        return;
    }
    func_ov022_020f19a4((void*)rg, func_ov022_020f24fc);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov022_020f1f50(BtlBoss10RG* rg) {
    Vec*         vec;
    s16          temp_r2;
    s16          temp_r2_2;
    s32          temp_r0;
    s32          var_r0;
    BattleActor* partner;

    temp_r2 = rg->unk_1FC;
    partner = gBattle->partner;
    switch (temp_r2) {
        case 0:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&rg->sprite, 1U, 1);
                BtlEnmAi_FacePartner((void*)rg);
                vec         = (void*)&rg->unk_214;
                rg->unk_214 = (s32)(partner->position.x - rg->actor.position.x);
                rg->unk_218 = (s32)(partner->position.y - rg->actor.position.y);
                rg->unk_21C = 0;
                temp_r0     = rg->unk_214;
                if (rg->actor.isFlipped == 0) {
                    var_r0 = temp_r0 + 0x30000;
                } else {
                    var_r0 = temp_r0 - 0x30000;
                }
                rg->unk_214 = var_r0;
                func_ov022_020f1978(0x400, (void*)vec, (void*)vec);
                rg->unk_1FA = 4;
            }
            rg->actor.position.x += rg->unk_214;
            rg->actor.position.y += rg->unk_218;
            rg->actor.position.z += rg->unk_21C;
            temp_r2_2 = rg->unk_1F8;
            if ((s32)temp_r2_2 < (s32)(rg->unk_1FA)) {
                rg->unk_1F8 = (s16)(temp_r2_2 + 1);
                return;
            }
            rg->unk_1F8 = 0;
            rg->unk_1FC = (s16)(rg->unk_1FC + 1);
            return;
        case 1:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&rg->sprite, 0xAU, 1);
                BtlEnmAi_FacePartner((void*)rg);
                func_ov022_020f12a8((void*)rg);
                BtlEnmAi_AttackAt(0x10EU, (void*)rg, rg->actor.position.x, rg->actor.position.y, rg->actor.position.z);
                BtlEnmAi_PlaySe((void*)rg, 0x2BB);
                BtlEnmAi_PlaySe((void*)rg, data_ov022_020f596c[RNG_Next(5U)]);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&rg->sprite) != 0) {
                rg->unk_1F8 = 0;
                rg->unk_1FC = (s16)(rg->unk_1FC + 1);
                return;
            }
            rg->unk_1F8 = (s16)(rg->unk_1F8 + 1);
            return;
        case 2:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&rg->sprite, 0xBU, 1);
                BtlEnmAi_ReleaseAttackSlot((void*)rg);
                BtlEnmAi_AttackAt(0x10EU, (void*)rg, rg->actor.position.x, rg->actor.position.y, rg->actor.position.z);
                BtlEnmAi_PlaySe((void*)rg, data_ov022_020f5944.ids[RNG_Next(3U)]);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&rg->sprite) != 0) {
                func_ov022_020f19a4((void*)rg, func_ov022_020f1b4c);
                return;
            }
            rg->unk_1F8 = (s16)(rg->unk_1F8 + 1);
            return;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov022_020f21c4(BtlBoss10RG* rg) {
    Vec*         vec;
    Vec*         temp_r1;
    f32          var_r0;
    s16          temp_r2;
    s16          temp_r2_2;
    s32          temp_r0_4;
    s32          temp_r0_5;
    void*        temp_r0_2;
    BattleActor* partner;

    temp_r2 = rg->unk_1FC;
    partner = gBattle->partner;
    switch (temp_r2) {
        default:
            return;
        case 0:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&rg->sprite, 0xCU, 1);
                BtlEnmAi_FacePartner((void*)rg);
                BtlEnmMgr_InitAfterimage((void*)&rg->unk_22C[0], (void*)&rg->unk_22C[8], 4U);
                func_ov022_020f14dc((void*)rg);
                rg->unk_1FA = 0x17;
                rg->unk_214 = (s32)(partner->position.x - rg->actor.position.x);
                rg->unk_218 = (s32)(partner->position.y - rg->actor.position.y);
                rg->unk_21C = 0;
                vec         = (void*)&rg->unk_214;
                Vec_Normalize((void*)vec, (void*)vec);
                temp_r1 = (void*)&rg->unk_214;
                func_ov022_020f1978(0xF000, (void*)temp_r1, (void*)temp_r1);
                temp_r0_2 = &rg->unk_214;
                func_ov003_020c39b0((void*)temp_r0_2, (void*)temp_r0_2);
            }
            temp_r2_2 = rg->unk_1F8;
            if ((s32)temp_r2_2 < (s32)(rg->unk_1FA)) {
                rg->unk_1F8 = (s16)(temp_r2_2 + 1);
                return;
            }
            rg->unk_1F8 = 0;
            rg->unk_1FC = (s16)(rg->unk_1FC + 1);
            return;
        case 1:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&rg->sprite, 0xDU, 1);
                rg->actor.xVelocity         = rg->unk_214;
                rg->actor.yVelocity         = rg->unk_218;
                rg->actor.linearDampingStep = 0xA00;
                rg->actor.zVelocity         = -0x12000;
                rg->actor.zGravity          = 0x2666;
                BtlEnmAi_PlaySe((void*)rg, 0x2B9);
                BtlEnmAi_PlaySe((void*)rg, 0x2C0);
                BtlEnmAi_PlaySe((void*)rg, 0x3D7);
            }
            if ((s32)rg->actor.zVelocity > (s32)((0 - rg->actor.zGravity) * 2)) {
                rg->unk_1F8 = 0;
                rg->unk_1FC = (s16)(rg->unk_1FC + 1);
                return;
            }
            rg->unk_1F8 = (s16)(rg->unk_1F8 + 1);
            return;
        case 2:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&rg->sprite, 0xEU, 1);
            }
            temp_r0_4 = (rg->actor.height / 2);
            temp_r0_5 = temp_r0_4 << 0xC;
            if (temp_r0_4 > 0) {
                var_r0 = 0.5f + (f32)temp_r0_5;
            } else {
                var_r0 = (f32)temp_r0_5 - 0.5f;
            }
            rg->unk_280 = BtlEnmAi_AttackAt(0x10FU, (void*)rg, rg->actor.position.x, rg->actor.position.y,
                                            rg->actor.position.z - (s32)var_r0);
            if ((s32)rg->actor.zVelocity > (s32)(rg->actor.zGravity * 2)) {
                rg->unk_1F8 = 0;
                rg->unk_1FC = (s16)(rg->unk_1FC + 1);
                return;
            }
            rg->unk_1F8 = (s16)(rg->unk_1F8 + 1);
            return;
        case 3:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&rg->sprite, 0xFU, 1);
            }
            if ((s32)rg->actor.position.z >= 0) {
                rg->unk_1F8 = 0;
                rg->unk_1FC = (s16)(rg->unk_1FC + 1);
                return;
            }
            rg->unk_1F8 = (s16)(rg->unk_1F8 + 1);
            return;
        case 4:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&rg->sprite, 0x10U, 1);
                BtlEnmAi_PlaySe((void*)rg, 0x2C0);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&rg->sprite) != 0) {
                func_ov022_020f19a4((void*)rg, func_ov022_020f1a14);
                return;
            }
            rg->unk_1F8 = (s16)(rg->unk_1F8 + 1);
            return;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov022_020f24fc(BtlBoss10RG* rg) {
    Vec*         vec;
    s16          temp_r1_2;
    s16          temp_r2;
    s16          temp_r3;
    s32          temp_r0;
    s32          temp_r0_2;
    s32          var_r0;
    u32          temp_r0_3;
    u32          temp_r0_4;
    BattleActor* partner;

    temp_r3 = rg->unk_1FC;
    partner = gBattle->partner;
    switch (temp_r3) {
        default:
            return;
        case 0:
            if (rg->unk_1F8 == 0) {
                BtlEnmAi_FacePartner((void*)rg);
                BtlSprite_SetAnimFromTable((void*)&rg->sprite, 2U, 0);
                rg->unk_208 = (s32)(partner->position.x);
                rg->unk_20C = (s32)(partner->position.y);
                temp_r0     = rg->unk_208;
                if (rg->actor.isFlipped == 0) {
                    var_r0 = temp_r0 - 0x40000;
                } else {
                    var_r0 = temp_r0 + 0x40000;
                }
                rg->unk_208 = var_r0;
                rg->unk_1FA = 0x16;
            }
            BtlEnmAi_EaseTowards((void*)rg, rg->unk_208, rg->unk_20C);
            temp_r2 = rg->unk_1F8;
            if ((s32)temp_r2 <= (s32)(rg->unk_1FA)) {
                rg->unk_1F8 = (s16)(temp_r2 + 1);
                return;
            }
            rg->unk_1F8 = 0;
            rg->unk_1FC = (s16)(rg->unk_1FC + 1);
            return;
        case 1:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&rg->sprite, 0x11U, 1);
                vec                 = (void*)&rg->unk_214;
                *(u32*)&rg->unk_214 = (u32)(partner->position.x - rg->actor.position.x);
                *(u32*)&rg->unk_218 = (u32)(partner->position.y - rg->actor.position.y);
                rg->unk_21C         = 0;
                func_ov022_020f1978(0x88, (void*)vec, (void*)vec);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&rg->sprite) != 0) {
                rg->unk_1F8 = 0;
                rg->unk_1FC = (s16)(rg->unk_1FC + 1);
                return;
            }
            rg->unk_1F8 = (s16)(rg->unk_1F8 + 1);
            return;
        case 2:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&rg->sprite, 0x12U, 1);
                rg->actor.zVelocity = -0x8000;
                rg->actor.zGravity  = 0x888;
                BtlEnmAi_PlaySe((void*)rg, 0x2C0);
                BtlEnmAi_PlaySe((void*)rg, 0x3D4);
            }
            rg->actor.position.x += *(u32*)&rg->unk_214;
            rg->actor.position.y += *(u32*)&rg->unk_218;
            temp_r1_2 = rg->unk_1F8;
            if ((s32)temp_r1_2 < 8) {
                rg->unk_1F8 = (s16)(temp_r1_2 + 1);
                return;
            }
            rg->unk_1F8 = 0;
            rg->unk_1FC = (s16)(rg->unk_1FC + 1);
            return;
        case 3:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&rg->sprite, 0x13U, 1);
            }
            if ((s32)(rg->unk_1F8) >= 0xA) {
                rg->actor.zVelocity = 0;
                rg->actor.zGravity  = 0;
            } else {
                rg->actor.position.x += *(u32*)&rg->unk_214;
                rg->actor.position.y += *(u32*)&rg->unk_218;
            }
            if (SpriteMgr_IsAnimationFinished((void*)&rg->sprite) != 0) {
                rg->unk_1F8 = 0;
                rg->unk_1FC = (s16)(rg->unk_1FC + 1);
                return;
            }
            rg->unk_1F8 = (s16)(rg->unk_1F8 + 1);
            return;
        case 4:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&rg->sprite, 0x14U, 1);
                rg->unk_21C = 0xA000;
            }
            rg->actor.position.x += *(u32*)&rg->unk_214;
            rg->actor.position.y += *(u32*)&rg->unk_218;
            temp_r0_2            = rg->actor.position.z + rg->unk_21C;
            rg->actor.position.z = temp_r0_2;
            if (temp_r0_2 >= 0) {
                rg->unk_1F8 = 0;
                rg->unk_1FC = (s16)(rg->unk_1FC + 1);
                return;
            }
            rg->unk_1F8 = (s16)(rg->unk_1F8 + 1);
            return;
        case 5:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&rg->sprite, 0x15U, 1);
                func_ov022_020f16b4((void*)rg);
                rg->actor.zVelocity = -0x3C00;
                rg->actor.zGravity  = 0x400;
                rg->unk_280 =
                    BtlEnmAi_AttackAt(0x110U, (void*)rg, rg->actor.position.x, rg->actor.position.y, rg->actor.position.z);
                BtlEnmAi_PlaySe((void*)rg, 0x2C0);
            }
            temp_r0_3 = *(u32*)&rg->unk_214;
            rg->actor.position.x -= (s32)(temp_r0_3 + (temp_r0_3 >> 0x1F)) >> 1;
            temp_r0_4 = *(u32*)&rg->unk_218;
            rg->actor.position.y -= (s32)(temp_r0_4 + (temp_r0_4 >> 0x1F)) >> 1;
            if (SpriteMgr_IsAnimationFinished((void*)&rg->sprite) != 0) {
                BtlSprite_SetAnimFromTable((void*)&rg->sprite, 0x15U, 0);
            }
            if (((s32)(rg->unk_1F8) > 0) && ((s32)rg->actor.position.z >= 0)) {
                func_ov022_020f19a4((void*)rg, func_ov022_020f1b4c);
                return;
            }
            rg->unk_1F8 = (s16)(rg->unk_1F8 + 1);
            return;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov022_020f2910(BtlBoss10RG* rg) {
    Vec*         temp_r0;
    f32          var_r0_2;
    f32          var_r0_3;
    s16          temp_r2;
    s16          temp_r3;
    s16          temp_r7;
    BattleStage* camera;
    s32          temp_r1;
    s32          temp_r1_2;
    s32          temp_r4_2;
    s32          temp_r8;
    s32          var_r0;
    BattleActor* partner;

    temp_r3 = rg->unk_1FC;
    partner = gBattle->partner;
    camera  = &gBattle->stages[1];
    switch (temp_r3) {
        default:
            return;
        case 0:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&rg->sprite, 0x17U, 1);
                BtlEnmAi_FacePartner((void*)rg);
                BtlEnmMgr_InitAfterimage((void*)&rg->unk_22C[0], (void*)&rg->unk_22C[8], 6U);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&rg->sprite) != 0) {
                rg->unk_1F8 = 0;
                rg->unk_1FC = (s16)(rg->unk_1FC + 1);
                return;
            }
            rg->unk_1F8 = (s16)(rg->unk_1F8 + 1);
            return;
        case 1:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&rg->sprite, 0x18U, 0);
                var_r0 = 0x2000;
                if (rg->actor.isFlipped != 0) {
                    var_r0 = -0x2000;
                }
                rg->unk_214 = var_r0;
                rg->unk_21C = -0x4000;
                rg->actor.flags |= 0x10000000;
                rg->actor.zGravity = 0;
            }
            temp_r1     = rg->unk_21C - 0x1000;
            rg->unk_21C = temp_r1;
            if (temp_r1 < -0x14000) {
                rg->unk_21C = -0x14000;
            }
            rg->actor.position.x += rg->unk_214;
            temp_r1_2            = rg->actor.position.z + rg->unk_21C;
            rg->actor.position.z = temp_r1_2;
            if (temp_r1_2 >= -0x3C000) {
                return;
            }
            rg->unk_1F8 = 0;
            rg->unk_1FC = (s16)(rg->unk_1FC + 1);
            return;
        case 2:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&rg->sprite, 0x19U, 0);
                rg->unk_1FA = 0xF;
            }
            temp_r2 = rg->unk_1F8;
            if ((s32)temp_r2 < (s32)(rg->unk_1FA)) {
                rg->unk_1F8 = (s16)(temp_r2 + 1);
                return;
            }
            rg->unk_1F8 = 0;
            rg->unk_1FC = (s16)(rg->unk_1FC + 1);
            return;
        case 3:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&rg->sprite, 0x1AU, 1);
                rg->unk_208 = (s32)(partner->position.x);
                rg->unk_20C = (s32)(partner->position.y + 0x1000);
                rg->unk_210 = 0;
                BtlEnmAi_PlaySe((void*)rg, 0x2BD);
                BtlEnmAi_PlaySe((void*)rg, 0x3D9);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&rg->sprite) != 0) {
                rg->unk_1F8 = 0;
                rg->unk_1FC = (s16)(rg->unk_1FC + 1);
                return;
            }
            rg->unk_1F8 = (s16)(rg->unk_1F8 + 1);
            return;
        case 4:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&rg->sprite, 0x1BU, 0);
                rg->unk_1F8 = 0x14;
                rg->unk_214 = 0xA000;
                rg->unk_218 = 0;
                rg->unk_21C = 0;
                rg->vec.x   = (s32)(0xA000 / (s16)(rg->unk_1F8));
                rg->vec.y   = 0;
                rg->vec.z   = 0;
                if (rg->actor.isFlipped == 0) {
                    rg->unk_214 = (s32)(rg->unk_214 * -1);
                    rg->vec.x   = (s32)(rg->vec.x * -1);
                }
                rg->unk_280 = 0;
                func_ov022_020f1944((void*)rg);
            }
            temp_r0 = (void*)&rg->unk_214;
            Vec_Add((void*)temp_r0, (void*)&rg->vec, (void*)temp_r0);
            rg->actor.position.x += rg->unk_214;
            func_020265d4((void*)&rg->actor.position.y, rg->unk_20C, (u16)(rg->unk_1F8));
            func_020265d4((void*)&rg->actor.position.z, rg->unk_210, (u16)(rg->unk_1F8));
            rg->unk_1F8 = (s16)(rg->unk_1F8 - 1);
            if (rg->unk_280 == 0) {
                rg->unk_280 =
                    BtlEnmAi_AttackAt(0x111U, (void*)rg, rg->actor.position.x, rg->actor.position.y, rg->actor.position.z);
            }
            if ((s32)(rg->unk_1F8) > 0) {
                return;
            }
            rg->unk_1F8 = 0;
            rg->unk_1FC = (s16)(rg->unk_1FC + 1);
            return;
        case 5:
            rg->actor.position.x += rg->unk_214;
            if (rg->unk_280 == 0) {
                rg->unk_280 =
                    BtlEnmAi_AttackAt(0x111U, (void*)rg, rg->actor.position.x, rg->actor.position.y, rg->actor.position.z);
            }
            temp_r7 = rg->actor.radius;
            temp_r8 = temp_r7 << 0xC;
            if ((s32)temp_r7 > 0) {
                var_r0_2 = 0.5f + (f32)temp_r8;
            } else {
                var_r0_2 = (f32)temp_r8 - 0.5f;
            }
            temp_r4_2 = rg->actor.position.x;
            if (temp_r4_2 >= (s32)((0 - (s32)var_r0_2) * 2)) {
                if ((s32)temp_r7 > 0) {
                    var_r0_3 = 0.5f + (f32)temp_r8;
                } else {
                    var_r0_3 = (f32)temp_r8 - 0.5f;
                }
                if (temp_r4_2 > (s32)(camera->width + ((s32)var_r0_3 * 2))) {

                    func_ov022_020f19a4((void*)rg, func_ov022_020f1b4c);
                    return;
                }
                rg->unk_1F8 = (s16)(rg->unk_1F8 + 1);
                return;
            }
            func_ov022_020f19a4((void*)rg, func_ov022_020f1b4c);
            return;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov022_020f2dd8(BtlBoss10RG* rg) {
    BattleEnemyShotSource shot;

    f32 var_r0;
    f32 var_r0_2;
    f32 var_r0_3;
    s16 temp_r0;
    s16 temp_r0_3;
    s16 temp_r0_5;
    s32 temp_r0_2;
    s32 temp_r0_4;
    s32 temp_r0_6;
    u16 temp_r0_7;
    u16 temp_r1_2;
    u16 var_r4;

    switch (rg->unk_1FC) {
        case 0:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&rg->sprite, 0x1CU, 1);
                BtlEnmAi_FacePartner((void*)rg);
                rg->homeX = (s32)rg->actor.position.x;
                rg->homeY = (s32)rg->actor.position.y;
                rg->homeZ = (s32)rg->actor.position.z;
            }
            if (rg->sprite.sprite.frameTimer == 1) {
                temp_r1_2 = rg->sprite.sprite.currentFrame;
                if (rg->actor.isFlipped == 0) {
                    temp_r0   = data_ov022_020f5994[temp_r1_2 - 4].x;
                    temp_r0_2 = temp_r0 << 0xC;
                    if ((s32)temp_r0 > 0) {
                        var_r0 = 0.5f + (f32)temp_r0_2;
                    } else {
                        var_r0 = (f32)temp_r0_2 - 0.5f;
                    }
                    rg->actor.position.x -= (s32)var_r0;
                } else {
                    temp_r0_3 = data_ov022_020f5994[temp_r1_2 - 4].x;
                    temp_r0_4 = temp_r0_3 << 0xC;
                    if ((s32)temp_r0_3 > 0) {
                        var_r0_2 = 0.5f + (f32)temp_r0_4;
                    } else {
                        var_r0_2 = (f32)temp_r0_4 - 0.5f;
                    }
                    rg->actor.position.x += (s32)var_r0_2;
                }
                temp_r0_5 = data_ov022_020f5994[rg->sprite.sprite.currentFrame - 4].y;
                temp_r0_6 = temp_r0_5 << 0xC;
                if ((s32)temp_r0_5 > 0) {
                    var_r0_3 = 0.5f + (f32)temp_r0_6;
                } else {
                    var_r0_3 = (f32)temp_r0_6 - 0.5f;
                }
                rg->actor.position.y += (s32)var_r0_3;
            }
            if ((rg->sprite.sprite.currentFrame == 8) && (rg->sprite.sprite.frameTimer == 1)) {
                if (rg->actor.isFlipped == 0) {
                    var_r4 = 0x8000;
                } else {
                    var_r4 = 0;
                }
                func_ov003_020cc834(&shot, (void*)&(rg->actor), &data_ov022_020f54bc, 0x112);
                temp_r0_7       = shot.core.flags & ~1;
                shot.core.flags = temp_r0_7;
                shot.core.flags = temp_r0_7 | 0x24;
                if (rg->actor.isFlipped != 0) {
                    shot.core.position.x += 0x20000;
                } else {
                    shot.core.position.x -= 0x20000;
                }
                shot.core.position.z -= 0x18000;
                func_ov003_020d1dc0(&shot, 0x2000, var_r4, 0x800, 5);
                BtlEnmAi_PlaySe((void*)rg, 0x2BC);
                BtlEnmAi_PlaySe((void*)rg, 0x3D5);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&rg->sprite) != 0) {
                rg->unk_1F8 = 0;
                rg->unk_1FC = (s16)(rg->unk_1FC + 1);
                return;
            }
            rg->unk_1F8 = (s16)(rg->unk_1F8 + 1);
            return;
        case 1:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&rg->sprite, 3U, 0);
                rg->unk_1F8 = 0x16;
                BtlEnmMgr_ClearAfterimage((void*)&rg->unk_22C[0]);
                rg->unk_27C = 1;
            }
            BtlEnmAi_EaseTowards((void*)rg, rg->homeX, rg->homeY);
            rg->unk_1F8 = (s16)(rg->unk_1F8 - 1);
            if ((s32)(rg->unk_1F8) > 0) {
                return;
            }
            rg->unk_27C = 0;
            func_ov022_020f19a4((void*)rg, func_ov022_020f1a14);
            return;
    }
}

void func_ov022_020f30dc(BtlBoss10RG* rg) {
    if (BtlEnmAi_UpdateSubDefeat((void*)rg) == 0) {
        rg->unk_204 = 0;
    }
}

void func_ov022_020f30f8(BtlBoss10RG* rg) {
    if (rg->unk_1F8 == 0) {
        rg->seqLength = (s16)(RNG_Next(0x78U) + 0x2C);
        BtlEnmAi_PlaySe((void*)rg, 0x2C0);
    }
    if (BtlEnmAi_UpdateGuard((void*)rg, 0x1D) == 0) {
        func_ov022_020f19a4((void*)rg, func_ov022_020f1a14);
        return;
    }
    rg->unk_1F8 = (s16)(rg->unk_1F8 + 1);
}

void func_ov022_020f316c(BtlBoss10RG* rg) {
    if (BtlEnmAi_UpdateSpecialWait((void*)rg, 0, 0) != 0) {
        return;
    }
    func_ov022_020f19a4((void*)rg, func_ov022_020f1a14);
}

s32 func_ov022_020f319c(TaskPool* pool, Task* task, void* args) {
    BtlBoss10RG*      rg;
    BattleEnemySpawn* spawn = args;

    rg = task->data;
    MI_CpuSet((void*)rg, 0U, 0x284U);
    spawn->sprite = (u16)(spawn->sprite + 1);
    BtlEnmMgr_InitActor((void*)rg, (void*)args);
    BtlEnmAi_LoadSubSprite((void*)rg);
    BtlEnmAi_FacePartner((void*)rg);
    func_ov003_020c2b5c((void*)rg);
    rg->unk_204 = 1;
    BtlEnmMgr_InitAfterimage((void*)&rg->unk_22C[0], (void*)&rg->unk_22C[8], 6U);
    func_ov022_020f19a4((void*)((BattleActor*)rg), func_ov022_020f19ec);
    return 1;
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov022_020f3218(TaskPool* pool, Task* task, void* args) {
    BtlBoss10RGCallback temp_r1_2;
    u16                 temp_r1;
    BtlBoss10RG*        rg;

    rg = task->data;
    switch ((u32)CombatActor_PopPendingCommand((void*)&rg->actor)) {
        default:
            break;
        case 1:
            if ((SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG01) == 0) && (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG02) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG03) == 0) && (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG_L01) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG_L02) == 0) && (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_FB01) == 0))
            {
                BtlBoss10SoundTriple table8 = data_ov022_020f5950;
                BtlEnmAi_PlaySe((void*)rg, table8.ids[RNG_Next(3U)]);
            }
            break;
        case 2:
            if ((SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG01) == 0) && (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG02) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG03) == 0) && (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG_L01) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG_L02) == 0) && (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_FB01) == 0))
            {
                BtlBoss10SoundPair table0 = data_ov022_020f593c;
                BtlEnmAi_PlaySe((void*)rg, table0.ids[RNG_Next(2U)]);
            }
            break;
        case 9:
            if ((SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG01) == 0) && (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG02) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG03) == 0) && (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG_L01) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG_L02) == 0) && (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_FB01) == 0))
            {
                BtlEnmAi_PlaySe((void*)rg, 0x3D3);
            }
            BtlEnmAi_PlaySe((void*)rg, 0x85);
            break;
        case 3:
            temp_r1 = rg->flags18C;
            if (temp_r1 & 0x10) {
                rg->flags18C = (u16)(temp_r1 | 0x20);
            } else {
                func_ov022_020f19a4((void*)&rg->actor, func_ov022_020f30dc);
            }
            break;
        case 6:
            func_ov022_020f19a4((void*)&rg->actor, func_ov022_020f316c);
            break;
    }
    temp_r1_2 = rg->unk_200;
    if (temp_r1_2 != NULL) {
        temp_r1_2(rg);
    }
    BtlEnmAi_UpdateSub((void*)rg);
    return (rg->unk_204);
}

s32 func_ov022_020f3480(TaskPool* pool, Task* task, void* args) {
    s32          temp_r1;
    BtlBoss10RG* rg;

    rg = task->data;
    BtlEnmAi_RenderNoise((void*)rg);
    temp_r1 = *(s32*)&rg->unk_200;
    if (((temp_r1 == (s32)func_ov022_020f21c4) && ((s32)(rg->unk_1FC) >= 1)) ||
        ((temp_r1 == (s32)func_ov022_020f2910) && ((s32)(rg->unk_1FC) >= 3)))
    {
        BtlEnmMgr_RenderAfterimage((void*)&rg->unk_22C[0], (void*)rg);
    }
    return 1;
}

s32 func_ov022_020f34e8(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_ReleaseNoise((void*)task->data);
    return 1;
}

s32 func_ov022_020f34fc(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov022_020f595c;
    return stages.iter[arg3](pool, task, arg2);
}

void func_ov022_020f3544(s32 scalar, Vec* src, Vec* dest) {
    Vec origin;

    origin.x = 0;
    origin.y = 0;
    origin.z = 0;
    Vec_MultAdd(scalar, src, &origin, dest);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov022_020f3570(BtlBoss10UG* ug) {
    s32 temp_r2;

    if (ug->unk_284 != 0) {
        return;
    }
    temp_r2 = gBattle->bossMaxHp * 3;
    if ((s32)(gBattle->bossDamageByPartner + gBattle->bossDamageByPlayer) <
        (s32)((s32)(temp_r2 + ((u32)(temp_r2 >> 1) >> 0x1E)) >> 2))
    {
        return;
    }
    ug->unk_284 = 1;
    BtlEnmAi_PlaySe((void*)ug, 0x3E7);
    gBattle->flags |= 0x20000000;
}

void func_ov022_020f35e0(BtlBoss10UG* ug, void (*arg1)(BtlBoss10UG*)) {
    BtlEnmMgr_ResetNoise((void*)ug);
    ug->unk_200                 = arg1;
    ug->unk_1FC                 = 0;
    ug->unk_1F8                 = 0;
    ug->actor.zGravity          = 0x400;
    ug->actor.linearDampingStep = 0x19A;
    BtlEnmMgr_ClearAfterimage((void*)&ug->unk_22C[0]);
    ug->unk_27C = 0;
}

void func_ov022_020f362c(BtlBoss10UG* ug) {
    if (BtlEnmAi_UpdateEntrance((void*)ug) != 0) {
        return;
    }
    func_ov022_020f35e0((void*)ug, func_ov022_020f3654);
}

void func_ov022_020f3654(BtlBoss10UG* ug) {
    s16               temp_r2;
    s32               temp_r4_2;
    BattleActor*      mainActor;
    BattleEnemyActor* partner;

    partner   = ug->partner;
    mainActor = gBattle->player;
    if (ug->unk_1F8 == 0) {
        BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0U, 0);
        ug->unk_1FA = BtlEnmAi_RollIdleTime((void*)ug);
    }
    temp_r2 = ug->unk_1F8;
    if ((s32)temp_r2 > (s32)(ug->unk_1FA)) {
        if (BtlEnmAi_RollAttack((void*)ug) != 0) {
            temp_r4_2 =
                func_ov003_020cba2c(ug->actor.position.x, ug->actor.position.y, mainActor->position.x, mainActor->position.y);
            BtlBoss10UGStateTable table12 = data_ov022_020f5a00;
            func_ov022_020f35e0((void*)ug, table12.steps[RNG_Next(5U)]);
            if (temp_r4_2 < 0x96000) {
                if (RNG_Next(2U) != 0) {
                    func_ov022_020f35e0((void*)ug, func_ov022_020f3d14);
                } else {
                    func_ov022_020f35e0((void*)ug, func_ov022_020f3fa8);
                }
            } else {
                func_ov022_020f35e0((void*)ug, func_ov022_020f4790);
            }
            if (RNG_Next(4U) == 0) {
                func_ov022_020f35e0((void*)ug, func_ov022_020f42dc);
            }
            if (((u32)(ug->spriteIndex) >= 4U) && (RNG_Next(3U) == 0)) {
                func_ov022_020f35e0((void*)ug, func_ov022_020f42dc);
            }
        } else if (BtlEnmAi_ClaimMainAttackSlot((s32)ug) != 0) {
            BtlBoss10UGStateTriple table0 = data_ov022_020f59cc;
            func_ov022_020f35e0((void*)ug, table0.steps[RNG_Next(3U)]);
            if (RNG_Next(5U) != 0) {
                if (RNG_Next(3U) != 0) {
                    func_ov022_020f35e0((void*)ug, func_ov022_020f38d0);
                } else {
                    func_ov022_020f35e0((void*)ug, func_ov022_020f3a8c);
                }
            } else {
                func_ov022_020f35e0((void*)ug, func_ov022_020f3c88);
            }
        }
        if (partner->actor.flags & 8) {
            func_ov022_020f35e0((void*)ug, func_ov022_020f42dc);
        } else if (RNG_Next(0xAU) == 0) {
            BtlEnmAi_ReleaseMainAttackSlot((void*)ug);
            BtlEnmAi_ClearHitSource((void*)ug);
            func_ov022_020f35e0((void*)ug, func_ov022_020f4f14);
        }
    } else {
        ug->unk_1F8 = (s16)(temp_r2 + 1);
    }
    if (!(partner->flags18C & 0x80)) {
        return;
    }
    func_ov022_020f35e0((void*)ug, func_ov022_020f3c88);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov022_020f38d0(BtlBoss10UG* ug) {
    BattleStage* camera;

    camera = &gBattle->stages[0];
    if (ug->unk_1F8 == 0) {
        ug->unk_208 = (s32)(RNG_Next(((s32)gBattle->stages[0].width >> 0xC) + 1) << 0xC);
        ug->unk_20C = (s32)(RNG_Next(((s32)camera->height >> 0xC) + 1) << 0xC);
        ug->unk_210 = 0;
        ug->unk_1FA =
            func_ov003_020cb910((void*)&ug->vecs[0], (void*)&ug->vecs[0].y, (void*)&ug->vecs[0].z, ug->actor.position.x,
                                ug->actor.position.y, ug->actor.position.z, ug->unk_208, ug->unk_20C, ug->unk_210, 0x5000);
        BtlSprite_SetAnimFromTable((void*)&ug->sprite, 1U, 0);
        if ((s32)(ug->vecs[0].x) > 0x2800) {
            BtlEnmAi_SetFacing((void*)ug, 1);
        }
        if ((s32)(ug->vecs[0].x) < -0x2800) {
            BtlEnmAi_SetFacing((void*)ug, 0);
        }
        BtlEnmAi_PlaySe((void*)ug, 0x2B8);
    }
    ug->actor.position.x += ug->vecs[0].x;
    ug->actor.position.y += ug->vecs[0].y;
    ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
    if ((s32)(ug->unk_1F8) < (s32)(ug->unk_1FA)) {
        return;
    }
    if (RNG_Next(3U) != 0) {
        func_ov022_020f35e0((void*)ug, func_ov022_020f38d0);
        return;
    }
    if (RNG_Next(3U) != 0) {
        func_ov022_020f35e0((void*)ug, func_ov022_020f3a8c);
        return;
    }
    BtlEnmAi_FacePlayer((void*)ug);
    func_ov022_020f35e0((void*)ug, func_ov022_020f3654);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov022_020f3a8c(BtlBoss10UG* ug) {
    s16          temp_r2_2;
    s32          temp_r0;
    s32          temp_r1;
    s32          temp_r2;
    u16          angle;
    u16          temp_r4_2;
    BattleStage* camera;

    camera = &gBattle->stages[0];
    if (ug->unk_1F8 == 0) {
        BtlEnmAi_FacePlayer((void*)ug);
        BtlCollision_SetDisabled((void*)&ug->collider, 1);
        BtlSprite_SetAnimFromTable((void*)&ug->sprite, 2U, 0);
        angle       = RNG_Next(0x10000U);
        ug->unk_208 = (s32)(ug->actor.position.x + (FX_CosIdx(angle) << 7));
        ug->unk_20C = (s32)(ug->actor.position.y + (FX_SinIdx(angle) << 7));
        temp_r0     = ug->actor.position.x;
        if (temp_r0 < 0) {
            ug->unk_208 = (s32)(temp_r0 + 0x80000);
            ug->unk_20C = (s32)ug->actor.position.y;
        }
        temp_r1 = ug->actor.position.x;
        if (temp_r1 > (s32)camera->width) {
            ug->unk_208 = (s32)(temp_r1 - 0x80000);
            ug->unk_20C = (s32)ug->actor.position.y;
        }
        temp_r2 = ug->actor.isFlipped;
        if (((temp_r2 == 0) && ((s32)ug->actor.position.x >= (s32)(ug->unk_208))) ||
            ((temp_r2 != 0) && ((s32)ug->actor.position.x <= (s32)(ug->unk_208))))
        {
            BtlSprite_SetAnimFromTable((void*)&ug->sprite, 1U, 0);
        } else {
            BtlSprite_SetAnimFromTable((void*)&ug->sprite, 3U, 0);
        }
        ug->unk_1FA = 0x16;
        BtlEnmMgr_InitAfterimage((void*)&ug->unk_22C[0], (void*)&ug->unk_22C[8], 4U);
        BtlEnmAi_PlaySe((void*)ug, 0x2B8);
    }
    BtlEnmAi_EaseTowards((void*)ug, ug->unk_208, ug->unk_20C);
    temp_r2_2 = ug->unk_1F8;
    if ((s32)temp_r2_2 > (s32)(ug->unk_1FA)) {
        temp_r4_2 = RNG_Next(0x64U);
        ug->actor.flags &= ~0x10000000;
        BtlCollision_SetDisabled((void*)&ug->collider, 0);
        if ((u32)temp_r4_2 < 0x1EU) {
            func_ov022_020f35e0((void*)ug, func_ov022_020f38d0);
            return;
        }
        if ((u32)temp_r4_2 < 0x3CU) {
            func_ov022_020f35e0((void*)ug, func_ov022_020f3a8c);
            return;
        }
        BtlEnmAi_FacePlayer((void*)ug);
        func_ov022_020f35e0((void*)ug, func_ov022_020f3654);
        return;
    }
    ug->unk_1F8 = (s16)(temp_r2_2 + 1);
}

void func_ov022_020f3c88(BtlBoss10UG* ug) {
    s32 temp_r4;

    temp_r4 = BtlEnmMgr_UpdateSwap((void*)ug, 4U);
    if ((ug->unk_1F4 == 1) && (ug->unk_1EC == 0)) {
        BtlEnmAi_PlaySe((void*)ug, 0x2BE);
    }
    if ((ug->unk_1F4 == 2) && (ug->unk_1EC == 0)) {
        BtlEnmAi_PlaySe((void*)ug, 0x2BF);
    }
    if (temp_r4 == 0) {
        func_ov022_020f35e0((void*)ug, func_ov022_020f3654);
        return;
    }
    ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov022_020f3d14(BtlBoss10UG* ug) {
    Vec*         vec;
    Vec*         temp_r1;
    Vec*         temp_r1_2;
    s16          temp_r2;
    s16          temp_r2_2;
    void*        temp_r0_2;
    BattleActor* mainActor;

    temp_r2   = ug->unk_1FC;
    mainActor = gBattle->player;
    switch (temp_r2) {
        case 0:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 1U, 1);
                BtlEnmAi_FacePlayer((void*)ug);
                ug->vecs[0].x = (s32)(mainActor->position.x - ug->actor.position.x);
                ug->vecs[0].y = (s32)(mainActor->position.y - ug->actor.position.y);
                ug->vecs[0].z = 0;
                if (Vec_Magnitude((void*)&ug->vecs[0]) > 0x3C000) {
                    vec = (void*)&ug->vecs[0];
                    Vec_Normalize((void*)vec, (void*)vec);
                    temp_r1 = (void*)&ug->vecs[0];
                    func_ov022_020f3544(0x3C000, (void*)temp_r1, (void*)temp_r1);
                }
                temp_r0_2 = &ug->vecs[0];
                func_ov003_020c39b0((void*)temp_r0_2, (void*)temp_r0_2);
                temp_r1_2 = (void*)&ug->vecs[0];
                func_ov022_020f3544(0x400, (void*)temp_r1_2, (void*)temp_r1_2);
                ug->unk_1FA = 4;
            }
            ug->actor.position.x += ug->vecs[0].x;
            ug->actor.position.y += ug->vecs[0].y;
            ug->actor.position.z += ug->vecs[0].z;
            temp_r2_2 = ug->unk_1F8;
            if ((s32)temp_r2_2 < (s32)(ug->unk_1FA)) {
                ug->unk_1F8 = (s16)(temp_r2_2 + 1);
                return;
            }
            ug->unk_1F8 = 0;
            ug->unk_1FC = (s16)(ug->unk_1FC + 1);
            return;
        case 1:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0xAU, 1);
                BtlEnmAi_FacePlayer((void*)ug);
                func_ov022_020f12a8((void*)ug);
                BtlEnmAi_AttackAt(0x109U, (void*)ug, ug->actor.position.x, ug->actor.position.y, ug->actor.position.z);
                BtlEnmAi_PlaySe((void*)ug, 0x2BB);
                BtlEnmAi_PlaySe((void*)ug, data_ov022_020f5a14[RNG_Next(5U)]);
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
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0xBU, 1);
                BtlEnmAi_ReleaseAttackSlot((void*)ug);
                BtlEnmAi_AttackAt(0x109U, (void*)ug, ug->actor.position.x, ug->actor.position.y, ug->actor.position.z);
                BtlEnmAi_PlaySe((void*)ug, data_ov022_020f59e4.ids[RNG_Next(3U)]);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) != 0) {
                func_ov022_020f35e0((void*)ug, func_ov022_020f3654);
                return;
            }
            ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
            return;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov022_020f3fa8(BtlBoss10UG* ug) {
    s16 temp_r2;
    s32 var_r0;

    switch (ug->unk_1FC) {
        default:
            return;
        case 0:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0xCU, 1);
                BtlCollision_SetDisabled((void*)&ug->collider, 1);
                BtlEnmAi_FacePlayer((void*)ug);
                BtlEnmMgr_InitAfterimage((void*)&ug->unk_22C[0], (void*)&ug->unk_22C[8], 4U);
                func_ov022_020f14dc((void*)ug);
                ug->unk_1FA = 0x17;
                var_r0      = 0xF000;
                if (ug->actor.isFlipped == 0) {
                    var_r0 = -0xF000;
                }
                ug->vecs[0].x = var_r0;
                ug->vecs[0].y = 0;
                ug->vecs[0].z = 0;
            }
            temp_r2 = ug->unk_1F8;
            if ((s32)temp_r2 < (s32)(ug->unk_1FA)) {
                ug->unk_1F8 = (s16)(temp_r2 + 1);
                return;
            }
            ug->unk_1F8 = 0;
            ug->unk_1FC = (s16)(ug->unk_1FC + 1);
            return;
        case 1:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0xDU, 1);
                ug->actor.xVelocity         = ug->vecs[0].x;
                ug->actor.yVelocity         = ug->vecs[0].y;
                ug->actor.linearDampingStep = 0xA00;
                ug->actor.zVelocity         = -0xC000;
                ug->actor.zGravity          = 0x1332;
                BtlEnmAi_PlaySe((void*)ug, 0x2B9);
                BtlEnmAi_PlaySe((void*)ug, 0x2C0);
                BtlEnmAi_PlaySe((void*)ug, 0x3D7);
            }
            ug->unk_280 =
                BtlEnmAi_AttackAt(0x10AU, (void*)ug, ug->actor.position.x, ug->actor.position.y, ug->actor.position.z);
            if ((s32)ug->actor.zVelocity > (s32)((0 - ug->actor.zGravity) * 2)) {
                ug->unk_1F8 = 0;
                ug->unk_1FC = (s16)(ug->unk_1FC + 1);
                return;
            }
            ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
            return;
        case 2:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0xEU, 1);
            }
            ug->unk_280 =
                BtlEnmAi_AttackAt(0x10AU, (void*)ug, ug->actor.position.x, ug->actor.position.y, ug->actor.position.z);
            if ((s32)ug->actor.zVelocity > (s32)(ug->actor.zGravity * 2)) {
                ug->unk_1F8 = 0;
                ug->unk_1FC = (s16)(ug->unk_1FC + 1);
                return;
            }
            ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
            return;
        case 3:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0xFU, 1);
            }
            ug->unk_280 =
                BtlEnmAi_AttackAt(0x10AU, (void*)ug, ug->actor.position.x, ug->actor.position.y, ug->actor.position.z);
            if ((s32)ug->actor.position.z >= 0) {
                ug->unk_1F8 = 0;
                ug->unk_1FC = (s16)(ug->unk_1FC + 1);
                return;
            }
            ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
            return;
        case 4:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0x10U, 1);
                BtlCollision_SetDisabled((void*)&ug->collider, 0);
                BtlEnmAi_PlaySe((void*)ug, 0x2C0);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) != 0) {
                func_ov022_020f35e0((void*)ug, func_ov022_020f3654);
                return;
            }
            ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
            return;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov022_020f42dc(BtlBoss10UG* ug) {
    Vec*         vec;
    Vec*         temp_r0_3;
    Vec*         temp_r1;
    Vec*         temp_r1_2;
    Vec*         temp_r1_3;
    s16          temp_r1_4;
    s16          temp_r2;
    s16          temp_r3;
    s32          temp_r0_4;
    u32          temp_r0_5;
    u32          temp_r0_6;
    void*        temp_r0_2;
    BattleActor* mainActor;

    temp_r3   = ug->unk_1FC;
    mainActor = gBattle->player;
    switch (temp_r3) {
        default:
            return;
        case 0:
            if (ug->unk_1F8 == 0) {
                BtlEnmAi_FacePlayer((void*)ug);
                BtlCollision_SetDisabled((void*)&ug->collider, 1);
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 2U, 0);
                *(u32*)&ug->vecs[0].x = (u32)(mainActor->position.x - ug->actor.position.x);
                *(u32*)&ug->vecs[0].y = (u32)(mainActor->position.y - ug->actor.position.y);
                vec                   = (void*)&ug->vecs[0];
                ug->vecs[0].z         = 0;
                Vec_Normalize((void*)vec, (void*)vec);
                temp_r1 = (void*)&ug->vecs[0];
                func_ov022_020f3544(0xC0000, (void*)temp_r1, (void*)temp_r1);
                temp_r0_2 = &ug->vecs[0];
                func_ov003_020c39b0((void*)temp_r0_2, (void*)temp_r0_2);
                ug->unk_208 = (s32)(ug->actor.position.x + *(u32*)&ug->vecs[0].x);
                ug->unk_20C = (s32)(ug->actor.position.y + *(u32*)&ug->vecs[0].y);
                ug->unk_1FA = 0x16;
            }
            BtlEnmAi_EaseTowards((void*)ug, ug->unk_208, ug->unk_20C);
            temp_r2 = ug->unk_1F8;
            if ((s32)temp_r2 <= (s32)(ug->unk_1FA)) {
                ug->unk_1F8 = (s16)(temp_r2 + 1);
                return;
            }
            ug->unk_1F8 = 0;
            ug->unk_1FC = (s16)(ug->unk_1FC + 1);
            return;
        case 1:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0x11U, 1);
                *(u32*)&ug->vecs[0].x = (u32)(mainActor->position.x - ug->actor.position.x);
                *(u32*)&ug->vecs[0].y = (u32)(mainActor->position.y - ug->actor.position.y);
                ug->vecs[0].z         = 0;
                if (Vec_Magnitude((void*)&ug->vecs[0]) > 0x40000) {
                    temp_r0_3 = (void*)&ug->vecs[0];
                    Vec_Normalize((void*)temp_r0_3, (void*)temp_r0_3);
                    temp_r1_2 = (void*)&ug->vecs[0];
                    func_ov022_020f3544(0x40000, (void*)temp_r1_2, (void*)temp_r1_2);
                }
                temp_r1_3 = (void*)&ug->vecs[0];
                func_ov022_020f3544(0x88, (void*)temp_r1_3, (void*)temp_r1_3);
                BtlEnmAi_PlaySe((void*)ug, 0x3D4);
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
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0x12U, 1);
                ug->actor.zVelocity = -0x8000;
                ug->actor.zGravity  = 0x888;
                BtlEnmAi_PlaySe((void*)ug, 0x2B9);
                BtlEnmAi_PlaySe((void*)ug, 0x2C0);
            }
            ug->actor.position.x += *(u32*)&ug->vecs[0].x;
            ug->actor.position.y += *(u32*)&ug->vecs[0].y;
            temp_r1_4 = ug->unk_1F8;
            if ((s32)temp_r1_4 < 8) {
                ug->unk_1F8 = (s16)(temp_r1_4 + 1);
                return;
            }
            ug->unk_1F8 = 0;
            ug->unk_1FC = (s16)(ug->unk_1FC + 1);
            return;
        case 3:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0x13U, 1);
            }
            if ((s32)(ug->unk_1F8) >= 0xA) {
                ug->actor.zVelocity = 0;
                ug->actor.zGravity  = 0;
            } else {
                ug->actor.position.x += *(u32*)&ug->vecs[0].x;
                ug->actor.position.y += *(u32*)&ug->vecs[0].y;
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
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0x14U, 1);
                ug->vecs[0].z = 0xA000;
            }
            ug->actor.position.x += *(u32*)&ug->vecs[0].x;
            ug->actor.position.y += *(u32*)&ug->vecs[0].y;
            temp_r0_4            = ug->actor.position.z + ug->vecs[0].z;
            ug->actor.position.z = temp_r0_4;
            if (temp_r0_4 >= 0) {
                ug->unk_1F8 = 0;
                ug->unk_1FC = (s16)(ug->unk_1FC + 1);
                return;
            }
            ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
            return;
        case 5:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0x15U, 1);
                func_ov022_020f16b4((void*)ug);
                ug->actor.zVelocity = -0x3C00;
                ug->actor.zGravity  = 0x400;
                ug->unk_280 =
                    BtlEnmAi_AttackAt(0x10BU, (void*)ug, ug->actor.position.x, ug->actor.position.y, ug->actor.position.z);
                BtlEnmAi_PlaySe((void*)ug, 0x2C0);
            }
            temp_r0_5 = *(u32*)&ug->vecs[0].x;
            ug->actor.position.x -= (s32)(temp_r0_5 + (temp_r0_5 >> 0x1F)) >> 1;
            temp_r0_6 = *(u32*)&ug->vecs[0].y;
            ug->actor.position.y -= (s32)(temp_r0_6 + (temp_r0_6 >> 0x1F)) >> 1;
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) != 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0x15U, 0);
            }
            if (((s32)(ug->unk_1F8) > 0) && ((s32)ug->actor.position.z >= 0)) {
                BtlCollision_SetDisabled((void*)&ug->collider, 0);
                func_ov022_020f35e0((void*)ug, func_ov022_020f3654);
                return;
            }
            ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
            return;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov022_020f4790(BtlBoss10UG* ug) {
    Vec*         vec;
    f32          var_r0_2;
    f32          var_r0_3;
    s16          temp_r2;
    s16          temp_r3;
    s16          temp_r7;
    s32          temp_r1;
    s32          temp_r1_2;
    s32          temp_r4_2;
    s32          temp_r8;
    s32          var_r0;
    BattleStage* camera;
    BattleActor* mainActor;

    temp_r3   = ug->unk_1FC;
    mainActor = gBattle->player;
    camera    = &gBattle->stages[0];
    switch (temp_r3) {
        default:
            return;
        case 0:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0x17U, 1);
                BtlEnmAi_FacePlayer((void*)ug);
                BtlEnmMgr_InitAfterimage((void*)&ug->unk_22C[0], (void*)&ug->unk_22C[8], 6U);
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
                var_r0 = 0x2000;
                if (ug->actor.isFlipped != 0) {
                    var_r0 = -0x2000;
                }
                ug->vecs[0].x = var_r0;
                ug->vecs[0].z = -0x4000;
                ug->actor.flags |= 0x10000000;
                BtlCollision_SetDisabled((void*)&ug->collider, 1);
                ug->actor.zGravity = 0;
            }
            temp_r1       = ug->vecs[0].z - 0x1000;
            ug->vecs[0].z = temp_r1;
            if (temp_r1 < -0x14000) {
                ug->vecs[0].z = -0x14000;
            }
            ug->actor.position.x += ug->vecs[0].x;
            temp_r1_2            = ug->actor.position.z + ug->vecs[0].z;
            ug->actor.position.z = temp_r1_2;
            if (temp_r1_2 >= -0x3C000) {
                return;
            }
            ug->unk_1F8 = 0;
            ug->unk_1FC = (s16)(ug->unk_1FC + 1);
            return;
        case 2:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0x19U, 0);
                ug->unk_1FA = 0xF;
            }
            temp_r2 = ug->unk_1F8;
            if ((s32)temp_r2 < (s32)(ug->unk_1FA)) {
                ug->unk_1F8 = (s16)(temp_r2 + 1);
                return;
            }
            ug->unk_1F8 = 0;
            ug->unk_1FC = (s16)(ug->unk_1FC + 1);
            return;
        case 3:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0x1AU, 1);
                ug->unk_208 = (s32)(mainActor->position.x);
                ug->unk_20C = (s32)(mainActor->position.y + 0x1000);
                ug->unk_210 = 0;
                BtlEnmAi_PlaySe((void*)ug, 0x2BD);
                BtlEnmAi_PlaySe((void*)ug, 0x3D9);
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
                BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0x1BU, 0);
                ug->unk_1F8   = 0x14;
                ug->vecs[0].x = 0xA000;
                ug->vecs[0].y = 0;
                ug->vecs[0].z = 0;
                ug->vecs[1].x = (s32)(0xA000 / (s16)(ug->unk_1F8));
                ug->vecs[1].y = 0;
                ug->vecs[1].z = 0;
                if (ug->actor.isFlipped == 0) {
                    ug->vecs[0].x = (s32)(ug->vecs[0].x * -1);
                    ug->vecs[1].x = (s32)(ug->vecs[1].x * -1);
                }
                ug->unk_280 = 0;
                func_ov022_020f1944((void*)ug);
            }
            vec = (void*)&ug->vecs[0];
            Vec_Add((void*)vec, (void*)&ug->vecs[1], (void*)vec);
            ug->actor.position.x += ug->vecs[0].x;
            func_020265d4((void*)&ug->actor.position.y, ug->unk_20C, (u16)(ug->unk_1F8));
            func_020265d4((void*)&ug->actor.position.z, ug->unk_210, (u16)(ug->unk_1F8));
            ug->unk_1F8 = (s16)(ug->unk_1F8 - 1);
            if (ug->unk_280 == 0) {
                ug->unk_280 =
                    BtlEnmAi_AttackAt(0x10CU, (void*)ug, ug->actor.position.x, ug->actor.position.y, ug->actor.position.z);
            }
            if ((s32)(ug->unk_1F8) > 0) {
                return;
            }
            ug->unk_1F8 = 0;
            ug->unk_1FC = (s16)(ug->unk_1FC + 1);
            return;
        case 5:
            ug->actor.position.x += ug->vecs[0].x;
            if (ug->unk_280 == 0) {
                ug->unk_280 =
                    BtlEnmAi_AttackAt(0x10CU, (void*)ug, ug->actor.position.x, ug->actor.position.y, ug->actor.position.z);
            }
            temp_r7 = ug->actor.radius;
            temp_r8 = temp_r7 << 0xC;
            if ((s32)temp_r7 > 0) {
                var_r0_2 = 0.5f + (f32)temp_r8;
            } else {
                var_r0_2 = (f32)temp_r8 - 0.5f;
            }
            temp_r4_2 = ug->actor.position.x;
            if (temp_r4_2 >= (s32)((0 - (s32)var_r0_2) * 2)) {
                if ((s32)temp_r7 > 0) {
                    var_r0_3 = 0.5f + (f32)temp_r8;
                } else {
                    var_r0_3 = (f32)temp_r8 - 0.5f;
                }
                if (temp_r4_2 > (s32)(camera->width + ((s32)var_r0_3 * 2))) {

                    func_ov022_020f35e0((void*)ug, func_ov022_020f3a8c);
                    return;
                }
                ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
                return;
            }
            func_ov022_020f35e0((void*)ug, func_ov022_020f3a8c);
            return;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov022_020f4c60(BtlBoss10UG* ug) {
    BattleEnemyShotSource shot;

    f32          var_r0;
    f32          var_r0_2;
    f32          var_r0_3;
    s16          temp_r0;
    s16          temp_r0_3;
    s16          temp_r0_5;
    s32          temp_r0_2;
    s32          temp_r0_4;
    s32          temp_r0_6;
    u16          temp_r1;
    u16          temp_r4_2;
    BattleActor* temp_r4;

    temp_r4 = gBattle->player;
    if (ug->unk_1FC != 0) {
        return;
    }
    if (ug->unk_1F8 == 0) {
        BtlSprite_SetAnimFromTable((void*)&ug->sprite, 0x1CU, 1);
        BtlEnmAi_FacePlayer((void*)ug);
    }
    if (ug->sprite.sprite.frameTimer == 1) {
        temp_r1 = ug->sprite.sprite.currentFrame;
        if (ug->actor.isFlipped == 0) {
            temp_r0   = data_ov022_020f5a28[temp_r1 - 4].x;
            temp_r0_2 = temp_r0 << 0xC;
            if ((s32)temp_r0 > 0) {
                var_r0 = 0.5f + (f32)temp_r0_2;
            } else {
                var_r0 = (f32)temp_r0_2 - 0.5f;
            }
            ug->actor.position.x -= (s32)var_r0;
        } else {
            temp_r0_3 = data_ov022_020f5a28[temp_r1 - 4].x;
            temp_r0_4 = temp_r0_3 << 0xC;
            if ((s32)temp_r0_3 > 0) {
                var_r0_2 = 0.5f + (f32)temp_r0_4;
            } else {
                var_r0_2 = (f32)temp_r0_4 - 0.5f;
            }
            ug->actor.position.x += (s32)var_r0_2;
        }
        temp_r0_5 = data_ov022_020f5a28[ug->sprite.sprite.currentFrame - 4].y;
        temp_r0_6 = temp_r0_5 << 0xC;
        if ((s32)temp_r0_5 > 0) {
            var_r0_3 = 0.5f + (f32)temp_r0_6;
        } else {
            var_r0_3 = (f32)temp_r0_6 - 0.5f;
        }
        ug->actor.position.y += (s32)var_r0_3;
    }
    if ((ug->sprite.sprite.currentFrame == 8) && (ug->sprite.sprite.frameTimer == 1)) {
        temp_r4_2 = FX_Atan2Idx(temp_r4->position.y - ug->actor.position.y, temp_r4->position.x - ug->actor.position.x);
        func_ov003_020cc834(&shot, (void*)&(ug->actor), &data_ov022_020f54bc, 0x10D);
        shot.core.flags |= 4;
        if (ug->actor.isFlipped != 0) {
            shot.core.position.x += 0x20000;
        } else {
            shot.core.position.x -= 0x20000;
        }
        shot.core.position.z -= 0x18000;
        func_ov003_020d1dc0(&shot, 0x2000, temp_r4_2, 0x800, 5);
        BtlEnmAi_PlaySe((void*)ug, 0x2BC);
        BtlEnmAi_PlaySe((void*)ug, 0x3D5);
    }
    if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) != 0) {
        func_ov022_020f35e0((void*)ug, func_ov022_020f3654);
        return;
    }
    ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
}

void func_ov022_020f4ecc(BtlBoss10UG* ug) {
    if (BtlEnmAi_UpdateLaunchLong((void*)ug, 6U) != 0) {
        return;
    }
    func_ov022_020f35e0((void*)ug, func_ov022_020f3654);
}

void func_ov022_020f4ef8(BtlBoss10UG* ug) {
    if (BtlEnmAi_UpdateMainDefeat((void*)ug) == 0) {
        ug->unk_204 = 0;
    }
}

void func_ov022_020f4f14(BtlBoss10UG* ug) {
    if (ug->unk_1F8 == 0) {
        ug->seqLength = (s16)(RNG_Next(0x78U) + 0x2C);
        BtlEnmAi_PlaySe((void*)ug, 0x2C0);
    }
    if (BtlEnmAi_UpdateGuard((void*)ug, 0x1D) == 0) {
        func_ov022_020f35e0((void*)ug, func_ov022_020f3654);
        return;
    }
    ug->unk_1F8 = (s16)(ug->unk_1F8 + 1);
}

void func_ov022_020f4f88(BtlBoss10UG* ug) {
    if (BtlEnmAi_UpdateSpecialWait((void*)ug, 0, 0) != 0) {
        return;
    }
    func_ov022_020f35e0((void*)ug, func_ov022_020f3654);
}

s32 func_ov022_020f4fb8(TaskPool* pool, Task* task, void* args) {
    BtlBoss10UG* ug;

    ug = task->data;
    MI_CpuSet((void*)ug, 0U, 0x288U);
    BtlEnmMgr_InitActor((void*)ug, (void*)args);
    BtlEnmAi_LoadMainSprite((void*)ug);
    BtlEnmAi_FacePlayer((void*)ug);
    func_ov003_020c2b5c((void*)ug);
    ug->unk_204 = 1;
    BtlEnmMgr_InitAfterimage((void*)&ug->unk_22C[0], (void*)&ug->unk_22C[8], 6U);
    func_ov022_020f35e0((void*)((BattleActor*)ug), func_ov022_020f362c);
    return 1;
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov022_020f5028(TaskPool* pool, Task* task, void* args) {
    BtlBoss10UGCallback temp_r1;
    BtlBoss10UG*        ug;

    ug = task->data;
    switch ((u32)CombatActor_PopPendingCommand((void*)&ug->actor)) {
        default:
            break;
        case 1:
            if ((SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG01) == 0) && (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG02) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG03) == 0) && (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG_L01) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG_L02) == 0) && (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_FB01) == 0))
            {
                BtlBoss10SoundTriple table8 = data_ov022_020f59d8;
                BtlEnmAi_PlaySe((void*)ug, table8.ids[RNG_Next(3U)]);
            }
            break;
        case 2:
            if ((SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG01) == 0) && (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG02) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG03) == 0) && (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG_L01) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG_L02) == 0) && (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_FB01) == 0))
            {
                BtlBoss10SoundPair table0 = data_ov022_020f59c4;
                BtlEnmAi_PlaySe((void*)ug, table0.ids[RNG_Next(2U)]);
            }
            BtlCollision_SetDisabled((void*)&ug->collider, 0);
            func_ov022_020f35e0((void*)&ug->actor, func_ov022_020f4ecc);
            break;
        case 9:
            if ((SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG01) == 0) && (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG02) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG03) == 0) && (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG_L01) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG_L02) == 0) && (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_FB01) == 0))
            {
                BtlEnmAi_PlaySe((void*)ug, 0x3D3);
            }
            BtlEnmAi_PlaySe((void*)ug, 0x85);
            break;
        case 3:
            BtlCollision_SetDisabled((void*)&ug->collider, 1);
            func_ov022_020f35e0((void*)&ug->actor, func_ov022_020f4ef8);
            break;
        case 6:
            BtlCollision_SetDisabled((void*)&ug->collider, 0);
            func_ov022_020f35e0((void*)&ug->actor, func_ov022_020f4f88);
            break;
    }
    temp_r1 = ug->unk_200;
    if (temp_r1 != NULL) {
        temp_r1(ug);
    }
    func_ov022_020f3570((void*)&ug->actor);
    BtlEnmAi_UpdateMain((void*)ug);
    func_ov022_020f1080();
    return (ug->unk_204);
}

s32 func_ov022_020f52b8(TaskPool* pool, Task* task, void* args) {
    s32          temp_r1;
    BtlBoss10UG* ug;

    ug = task->data;
    BtlEnmAi_Render((void*)ug);
    temp_r1 = *(s32*)&ug->unk_200;
    if ((temp_r1 == (s32)func_ov022_020f3a8c) || ((temp_r1 == (s32)func_ov022_020f3fa8) && ((s32)(ug->unk_1FC) >= 1)) ||
        ((temp_r1 == (s32)func_ov022_020f4790) && ((s32)(ug->unk_1FC) >= 3)))
    {
        BtlEnmMgr_RenderAfterimage((void*)&ug->unk_22C[0], (void*)ug);
    }
    return 1;
}

s32 func_ov022_020f5330(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_ReleaseMain((void*)task->data);
    return 1;
}

s32 func_ov022_020f5344(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov022_020f59f0;
    return stages.iter[arg3](pool, task, arg2);
}
