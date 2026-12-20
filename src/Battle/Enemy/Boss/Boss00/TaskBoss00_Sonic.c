#include "Battle/Enemy/Boss/Boss00.h"

const TaskHandle data_ov018_020ff158 = {data_ov018_020ff540, func_ov018_020fc09c, 0xA4};

const TaskStages data_ov018_020ff164 = {
    func_ov018_020fb774,
    func_ov018_020fb844,
    func_ov018_020fc028,
    func_ov018_020fc088,
};

const BattleSpriteAnim data_ov018_020ff174[6] = {
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 2},
    {1, 3, 2, 3},
    {1, 3, 2, 4},
    {1, 3, 2, 5},
};

char data_ov018_020ff540[20] = "TaskBoss00_Sonic";

s32 func_ov018_020fb774(TaskPool* pool, Task* task, void* args) {
    BattleActor* temp_r2;
    Boss00Sonic* boss;

    boss = task->data;
    MI_CpuSet((void*)boss, 0U, 0xA4U);
    boss->unk_60                      = (BattleEnemyActor*)((Boss00AttackArgs*)args)->owner;
    temp_r2                           = ((Boss00AttackArgs*)args)->owner;
    *(BattleAttackArgs*)&boss->unk_64 = temp_r2->baseArgs;
    boss->spawn                       = *((Boss00AttackArgs*)args)->spawn;
    boss->unk_84                      = (s32)(boss->spawn.position.x);
    boss->unk_88                      = (s32)(boss->spawn.position.y);
    boss->unk_8C                      = (s32)(boss->spawn.position.z);
    BtlEnmMgr_LoadSprite(0, (void*)boss, &data_ov018_020fee00, (const u8*)data_ov018_020ff174, 0U, 4U, 0x50U, 1, 2U, 3);
    BtlSprite_SetFlip((void*)&boss->sprite, (s32)(boss->spawn.direction));
    return 1;
}

s32 func_ov018_020fb844(TaskPool* pool, Task* task, void* args) {
    f32          var_r0;
    f32          var_r0_2;
    f32          var_r0_3;
    f32          var_r0_4;
    f32          var_r0_5;
    f32          var_r0_6;
    s32          var_r0_7;
    s32          temp_r0_2;
    s32          temp_r0_5;
    s32          temp_r1;
    s32          temp_r1_2;
    s32          temp_r1_3;
    s32          temp_r1_4;
    s32          var_r1;
    s32          var_r2;
    s32          var_r3;
    Boss00Sonic* boss;
    BattleActor* mainActor;

    boss      = task->data;
    mainActor = gBattle->player;
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 0;
    }
    if (boss->unk_9C == 0) {
        BtlSe_PlayAtMainX(0x1B6, boss->unk_84);
        switch ((s32)boss->spawn.unk_0E) {
            case 0:
                temp_r1 = boss->unk_84;
                if (boss->spawn.direction != 0) {
                    boss->unk_84 = (s32)(temp_r1 + 0xC000);
                    if (RNG_Next((u32)((s32)((gBattle->stages[0].width / 5)) >> 0xC)) != 0) {
                        var_r0 = 0.5f + (f32)(RNG_Next((u32)((s32)((gBattle->stages[0].width / 5)) >> 0xC)) << 0xC);
                    } else {
                        var_r0 = (f32)(RNG_Next((u32)((s32)((gBattle->stages[0].width / 5)) >> 0xC)) << 0xC) - 0.5f;
                    }
                    boss->unk_90 = (s32)((gBattle->stages[0].width / 5) + (s32)var_r0);
                } else {
                    boss->unk_84 = (s32)(temp_r1 - 0xC000);
                    if (RNG_Next((u32)((s32)((gBattle->stages[0].width / 5)) >> 0xC)) != 0) {
                        var_r0_2 = 0.5f + (f32)(RNG_Next((u32)((s32)((gBattle->stages[0].width / 5)) >> 0xC)) << 0xC);
                    } else {
                        var_r0_2 = (f32)(RNG_Next((u32)((s32)((gBattle->stages[0].width / 5)) >> 0xC)) << 0xC) - 0.5f;
                    }
                    {
                        s32 off      = (gBattle->stages[0].width / 5) * 3;
                        boss->unk_90 = off + (s32)var_r0_2;
                    }
                }
                boss->unk_8C = (s32)(boss->unk_8C - 0x20000);
                break;
            case 1:
                temp_r1_2 = boss->unk_84;
                if (boss->spawn.direction != 0) {
                    boss->unk_84 = (s32)(temp_r1_2 + 0x10000);
                    if (RNG_Next((u32)((s32)((gBattle->stages[0].width / 5)) >> 0xC)) != 0) {
                        var_r0_3 = 0.5f + (f32)(RNG_Next((u32)((s32)((gBattle->stages[0].width / 5)) >> 0xC)) << 0xC);
                    } else {
                        var_r0_3 = (f32)(RNG_Next((u32)((s32)((gBattle->stages[0].width / 5)) >> 0xC)) << 0xC) - 0.5f;
                    }
                    boss->unk_90 = (s32)((s32)var_r0_3 + (((gBattle->stages[0].width / 5)) * 2));
                } else {
                    boss->unk_84 = (s32)(temp_r1_2 - 0x10000);
                    if (RNG_Next((u32)((s32)((gBattle->stages[0].width / 5)) >> 0xC)) != 0) {
                        var_r0_4 = 0.5f + (f32)(RNG_Next((u32)((s32)((gBattle->stages[0].width / 5)) >> 0xC)) << 0xC);
                    } else {
                        var_r0_4 = (f32)(RNG_Next((u32)((s32)((gBattle->stages[0].width / 5)) >> 0xC)) << 0xC) - 0.5f;
                    }
                    boss->unk_90 = (s32)((s32)var_r0_4 + (((gBattle->stages[0].width / 5)) * 2));
                }
                boss->unk_8C = (s32)(boss->unk_8C - 0x24000);
                break;
            case 2:
                temp_r1_3 = boss->unk_84;
                if (boss->spawn.direction != 0) {
                    boss->unk_84 = (s32)(temp_r1_3 + 0x14000);
                    if (RNG_Next((u32)((s32)((gBattle->stages[0].width / 5)) >> 0xC)) != 0) {
                        var_r0_5 = 0.5f + (f32)(RNG_Next((u32)((s32)((gBattle->stages[0].width / 5)) >> 0xC)) << 0xC);
                    } else {
                        var_r0_5 = (f32)(RNG_Next((u32)((s32)((gBattle->stages[0].width / 5)) >> 0xC)) << 0xC) - 0.5f;
                    }
                    boss->unk_90 = (s32)((s32)var_r0_5 + (((gBattle->stages[0].width / 5)) * 4));
                } else {
                    boss->unk_84 = (s32)(temp_r1_3 - 0x14000);
                    if (RNG_Next((u32)((s32)((gBattle->stages[0].width / 5)) >> 0xC)) != 0) {
                        var_r0_6 = 0.5f + (f32)(RNG_Next((u32)((s32)((gBattle->stages[0].width / 5)) >> 0xC)) << 0xC);
                    } else {
                        var_r0_6 = (f32)(RNG_Next((u32)((s32)((gBattle->stages[0].width / 5)) >> 0xC)) << 0xC) - 0.5f;
                    }
                    boss->unk_90 = (s32)var_r0_6;
                }
                boss->unk_8C = (s32)(boss->unk_8C - 0x28000);
                break;
        }
        boss->unk_94 = (s32)(mainActor->position.y);
        boss->unk_98 = -0x28000;
        var_r2       = boss->unk_94 - boss->unk_88;
        if (var_r2 < 0) {
            var_r2 = 0 - var_r2;
        }
        var_r3 = boss->unk_90 - boss->unk_84;
        if (var_r3 < 0) {
            var_r3 = 0 - var_r3;
        }
        var_r1 = boss->unk_98 - boss->unk_8C;
        if (var_r1 < 0) {
            var_r1 = 0 - var_r1;
        }
        temp_r0_2    = var_r3 + var_r2;
        boss->unk_A0 = (s32)(s16)(((var_r1 + temp_r0_2) >> 0xC) / 0x18 * 0x18);
        if (boss->spawn.unk_0E != 0) {
            if ((s32)(boss->unk_94) < (s32)((gBattle->stages[0].height / 2))) {
                BtlSprite_SetAnimFromTable((void*)((BattleSprite*)boss), 4U, 1);
            } else {
                BtlSprite_SetAnimFromTable((void*)((BattleSprite*)boss), 2U, 1);
            }
        } else {
            BtlSprite_SetAnimFromTable((void*)((BattleSprite*)boss), 0U, 1);
        }
    }
    if (SpriteMgr_IsAnimationFinished((void*)((Sprite*)boss)) != 0) {
        if (boss->spawn.unk_0E != 0) {
            if ((s32)(boss->unk_94) < (s32)((gBattle->stages[0].height / 2))) {
                BtlSprite_SetAnimFromTable((void*)((BattleSprite*)boss), 5U, 0);
            } else {
                BtlSprite_SetAnimFromTable((void*)((BattleSprite*)boss), 3U, 0);
            }
        } else {
            BtlSprite_SetAnimFromTable((void*)((BattleSprite*)boss), 1U, 0);
        }
    }
    func_02026590((void*)&boss->unk_84, boss->unk_90, (u16)(boss->unk_A0 - boss->unk_9C));
    func_02026590((void*)&boss->unk_88, boss->unk_94, (u16)(boss->unk_A0 - boss->unk_9C));
    func_02026590((void*)&boss->unk_8C, boss->unk_98, (u16)(boss->unk_A0 - boss->unk_9C));
    if (boss->unk_80 == 0) {
        var_r0_7     = (boss->spawn.direction == 0) ? ((0 - boss->spawn.unk_0E) << 3) : (boss->spawn.unk_0E << 3);
        temp_r0_5    = BtlEnmAi_AttackAtWithArgs(0xDFU, (void*)&boss->unk_64, boss->unk_84 + var_r0_7, boss->unk_88,
                                                 boss->unk_8C + 0x28000);
        boss->unk_80 = temp_r0_5;
        if (temp_r0_5 == 1) {
            BtlSe_PlayAtMainX(0x1B7, boss->unk_84);
        }
    }
    BtlSprite_Update((void*)((BattleSprite*)boss));
    temp_r1_4 = boss->unk_9C;
    if (temp_r1_4 > (s32)(boss->unk_A0)) {
        return 0;
    }
    boss->unk_9C = (s32)(temp_r1_4 + 1);
    return 1;
}

s32 func_ov018_020fc028(TaskPool* pool, Task* task, void* args) {
    s32          temp_r4;
    s32          temp_r4_2;
    s32          temp_r5;
    Boss00Sonic* boss;

    boss      = task->data;
    temp_r4   = BtlStage_ToScreenX(0, boss->unk_84);
    temp_r5   = BtlStage_ToScreenY(0, boss->unk_88, boss->unk_8C);
    temp_r4_2 = 0x7FFFFFFF - boss->unk_88;
    BtlSprite_SetPosition((void*)&boss->sprite, temp_r4, temp_r5);
    BtlSprite_SetSortKey((void*)&boss->sprite, temp_r4_2);
    BtlSprite_Render((void*)&boss->sprite);
    return 1;
}

s32 func_ov018_020fc088(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release((void*)((BattleSprite*)task->data));
    return 1;
}

s32 func_ov018_020fc09c(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov018_020ff164;
    return stages.iter[arg3](pool, task, arg2);
}

void func_ov018_020fc0e4(Boss00Lrg* boss, Boss00AttackSpawn* spawn) {
    Boss00AttackArgs args;

    args.owner = &boss->actor;
    args.spawn = spawn;
    EasyTask_CreateTask(BtlEnmMgr_GetActorPool((void*)boss), &data_ov018_020ff158, NULL, 0, NULL, &args);
}
