#include "Battle/Enemy/Boss/Boss00.h"

const BattleSpriteAnim data_ov018_020ff1a4[1] = {
    {1, 3, 2, 0},
};

const TaskHandle data_ov018_020ff1ac = {data_ov018_020ff554, func_ov018_020fc330, 0x94};

const TaskStages data_ov018_020ff1b8 = {
    func_ov018_020fc11c,
    func_ov018_020fc1c0,
    func_ov018_020fc2ac,
    func_ov018_020fc31c,
};

// Unreferenced retail words after the four task-stage callbacks.
const u32 data_ov018_020ff1c8[1] = {0x6000};

char data_ov018_020ff554[20] = "TaskBoss00_Glide";

s32 func_ov018_020fc11c(TaskPool* pool, Task* task, void* args) {
    Boss00Glide*      boss;
    BattleEnemyActor* temp_r5;

    boss = task->data;
    MI_CpuSet((void*)boss, 0U, 0x94U);
    boss->unk_60 = *(BattleEnemyActor**)args;
    temp_r5      = *(BattleEnemyActor**)args;
    boss->unk_64 = *(u16*)&temp_r5->actor.baseArgs.power;
    boss->unk_66 = *(u16*)&temp_r5->actor.baseArgs.comboFrames;
    boss->unk_68 = *(u16*)&temp_r5->actor.baseArgs.powerPercent;
    boss->unk_6A = *(u16*)&temp_r5->actor.baseArgs.effectPercent;
    BtlEnmMgr_LoadSprite(0, (void*)boss, &data_ov018_020fee00, (const u8*)data_ov018_020ff1a4, 0U, 4U, 0U, 2, 2U, 4);
    BtlSprite_SetFlip((void*)&boss->sprite, boss->unk_60->sprite.flags & 1);
    return 1;
}

s32 func_ov018_020fc1c0(TaskPool* pool, Task* task, void* args) {
    s32          temp_r0;
    s32          temp_r1;
    Boss00Glide* boss;

    boss = task->data;
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 1;
    }
    if (boss->unk_8C == 0) {
        boss->unk_90 = 0x28;
    }
    boss->unk_74 = (s32)boss->unk_60->actor.position.x;
    boss->unk_78 = (s32)boss->unk_60->actor.position.y;
    boss->unk_7C = (s32)boss->unk_60->actor.position.z;
    if (boss->unk_70 == 0) {
        temp_r0 = BtlEnmAi_AttackAtWithArgs(0xE0U, (void*)&boss->unk_64, boss->unk_74, boss->unk_78, boss->unk_7C - 0x10000);
        boss->unk_70 = temp_r0;
        if (temp_r0 == 1) {
            BtlSe_PlayAtMainX(0x1B7, boss->unk_74);
        }
    }
    BtlSprite_Update((void*)&boss->sprite);
    temp_r1 = boss->unk_8C;
    if ((temp_r1 > (s32)(boss->unk_90)) || ((data_ov018_020ff646 & 0x13) == 3)) {
        return 0;
    }
    boss->unk_8C = (s32)(temp_r1 + 1);
    return 1;
}

s32 func_ov018_020fc2ac(TaskPool* pool, Task* task, void* args) {
    s32          temp_r4;
    s32          temp_r4_2;
    Boss00Glide* boss;

    boss = task->data;
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 1;
    }
    temp_r4   = BtlStage_ToScreenX(0, boss->unk_74);
    temp_r4_2 = 0x7FFFFFFF - boss->unk_78;
    BtlSprite_SetPosition((void*)&boss->sprite, temp_r4, BtlStage_ToScreenY(0, boss->unk_78, boss->unk_7C));
    BtlSprite_SetSortKey((void*)&boss->sprite, temp_r4_2);
    BtlSprite_Render((void*)&boss->sprite);
    return 1;
}

s32 func_ov018_020fc31c(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release((void*)((BattleSprite*)task->data));
    return 1;
}

s32 func_ov018_020fc330(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov018_020ff1b8;
    return stages.iter[arg3](pool, task, arg2);
}

void func_ov018_020fc378(Boss00Lrg* boss) {
    BattleEnemyActor* params;

    params = (BattleEnemyActor*)boss;
    EasyTask_CreateTask((void*)(BtlEnmMgr_GetActorPool((void*)boss)), &data_ov018_020ff1ac, NULL, 0, NULL, (void*)&params);
}
