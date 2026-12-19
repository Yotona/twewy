#include "Battle/Enemy/Boss/Boss00.h"

const TaskHandle data_ov018_020ff104 = {data_ov018_020ff4b8, func_ov018_020fb0b0, 0x274};

const TaskHandle data_ov018_020ff110 = {data_ov018_020ff52c, func_ov018_020fb674, 0x98};

const TaskHandle data_ov018_020ff11c = {data_ov018_020ff518, func_ov018_020fb6bc, 0x98};

const TaskStages data_ov018_020ff128 = {
    func_ov018_020fb0f8,
    func_ov018_020fb2ac,
    func_ov018_020fb5cc,
    func_ov018_020fb660,
};

const TaskStages data_ov018_020ff138 = {
    func_ov018_020fb1c8,
    func_ov018_020fb548,
    func_ov018_020fb5cc,
    func_ov018_020fb660,
};

const BattleSpriteAnim data_ov018_020ff148[2] = {
    {1, 3, 2, 0},
    {1, 3, 2, 0},
};

char data_ov018_020ff518[20] = "TaskBoss00_DarkEye";

char data_ov018_020ff52c[20] = "TaskBoss00_Darkness";

s32 func_ov018_020fb0f8(TaskPool* pool, Task* task, void* args) {
    BattleActor*    temp_r2;
    Boss00Darkness* boss;

    boss = task->data;
    MI_CpuSet((void*)boss, 0U, 0x98U);
    boss->unk_60 = (BattleEnemyActor*)((Boss00AttackArgs*)args)->owner;
    temp_r2      = ((Boss00AttackArgs*)args)->owner;
    boss->unk_64 = *(u16*)&temp_r2->baseArgs.power;
    boss->unk_66 = *(u16*)&temp_r2->baseArgs.comboFrames;
    boss->unk_68 = *(u16*)&temp_r2->baseArgs.powerPercent;
    boss->unk_6A = *(u16*)&temp_r2->baseArgs.effectPercent;
    boss->spawn  = *((Boss00AttackArgs*)args)->spawn;
    boss->unk_84 = (s32)(boss->spawn.position.x);
    boss->unk_88 = (s32)(boss->spawn.position.y);
    boss->unk_8C = (s32)(boss->spawn.position.z);
    boss->unk_90 = 0x2000;
    BtlEnmMgr_LoadSprite(0, (void*)boss, &data_ov018_020fee00, (const u8*)data_ov018_020ff148, 0U, 4U, 0U, 1, 2U, 1);
    BtlSprite_SetFlip((void*)&boss->sprite, (s32)boss->spawn.direction);
    return 1;
}

s32 func_ov018_020fb1c8(TaskPool* pool, Task* task, void* args) {
    BattleActor*   temp_r2;
    Boss00DarkEye* boss;

    boss = task->data;
    MI_CpuSet((void*)boss, 0U, 0x98U);
    boss->unk_60 = (BattleEnemyActor*)((Boss00AttackArgs*)args)->owner;
    temp_r2      = ((Boss00AttackArgs*)args)->owner;
    boss->unk_64 = *(u16*)&temp_r2->baseArgs.power;
    boss->unk_66 = *(u16*)&temp_r2->baseArgs.comboFrames;
    boss->unk_68 = *(u16*)&temp_r2->baseArgs.powerPercent;
    boss->unk_6A = *(u16*)&temp_r2->baseArgs.effectPercent;
    boss->spawn  = *((Boss00AttackArgs*)args)->spawn;
    boss->unk_84 = (s32)(boss->spawn.position.x);
    boss->unk_88 = (s32)(boss->spawn.position.y);
    boss->unk_8C = (s32)(boss->spawn.position.z);
    boss->unk_90 = 0x3000;
    BtlEnmMgr_LoadSprite(0, (void*)boss, &data_ov018_020fee00, (const u8*)data_ov018_020ff148, 1U,
                         (u16)(s32)(u16)(boss->unk_60->spriteIndex + 4), 0U, 1, 2U, 2);
    BtlSprite_SetFlip((void*)&boss->sprite, (s32)boss->spawn.direction);
    return 1;
}

s32 func_ov018_020fb2ac(TaskPool* pool, Task* task, void* args) {
    f32             var_r0_2;
    f32             var_r0_5;
    f32             var_r0_8;
    s32             temp_r0;
    s32             temp_r0_2;
    s32             temp_r0_3;
    s32             temp_r0_4;
    s32             temp_r0_5;
    s32             temp_r0_6;
    s32             temp_r0_7;
    s32             temp_r0_8;
    s32             temp_r0_9;
    s32             var_r0;
    s32             var_r0_3;
    s32             var_r0_4;
    s32             var_r0_6;
    s32             var_r0_7;
    s32             var_r0_9;
    s32             var_r1;
    s32             var_r1_2;
    s32             var_r1_3;
    Boss00Darkness* boss;

    boss = task->data;
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 1;
    }
    if (boss->unk_94 == 0) {
        BtlSe_PlayAtMainX(0x1B5, boss->unk_84);
        BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0U, 1);
    }
    if (boss->unk_80 == 0) {
        temp_r0 = boss->unk_94;
        if (temp_r0 >= 4) {
            if (temp_r0 < 0xC) {
                temp_r0_2 = boss->sprite.flags & 1;
                if (temp_r0_2 != 0) {
                    var_r1 = 0x68;
                } else {
                    var_r1 = -0x68;
                }
                if (var_r1 > 0) {
                    if (temp_r0_2 != 0) {
                        var_r0 = 0x68;
                    } else {
                        var_r0 = -0x68;
                    }
                    var_r0_2 = 0.5f + (f32)(var_r0 << 0xC);
                } else {
                    if (temp_r0_2 != 0) {
                        var_r0_3 = 0x68;
                    } else {
                        var_r0_3 = -0x68;
                    }
                    var_r0_2 = (f32)(var_r0_3 << 0xC) - 0.5f;
                }
                temp_r0_3 = BtlEnmAi_AttackAtWithArgs(0xDEU, (void*)&boss->unk_64, boss->unk_84 + (s32)var_r0_2, boss->unk_88,
                                                      boss->unk_8C + 0x14000);
                boss->unk_80 = temp_r0_3;
                if (temp_r0_3 == 1) {
                    BtlSe_PlayAtMainX(0x1B7, boss->unk_84);
                }
            } else if (temp_r0 < 0x14) {
                temp_r0_4 = boss->sprite.flags & 1;
                if (temp_r0_4 != 0) {
                    var_r1_2 = 0x88;
                } else {
                    var_r1_2 = -0x88;
                }
                if (var_r1_2 > 0) {
                    if (temp_r0_4 != 0) {
                        var_r0_4 = 0x88;
                    } else {
                        var_r0_4 = -0x88;
                    }
                    var_r0_5 = 0.5f + (f32)(var_r0_4 << 0xC);
                } else {
                    if (temp_r0_4 != 0) {
                        var_r0_6 = 0x88;
                    } else {
                        var_r0_6 = -0x88;
                    }
                    var_r0_5 = (f32)(var_r0_6 << 0xC) - 0.5f;
                }
                temp_r0_5 = BtlEnmAi_AttackAtWithArgs(0xDEU, (void*)&boss->unk_64, boss->unk_84 + (s32)var_r0_5, boss->unk_88,
                                                      boss->unk_8C + 0x14000);
                boss->unk_80 = temp_r0_5;
                if (temp_r0_5 == 1) {
                    BtlSe_PlayAtMainX(0x1B7, boss->unk_84);
                }
            } else if (temp_r0 < 0x1C) {
                temp_r0_6 = boss->sprite.flags & 1;
                if (temp_r0_6 != 0) {
                    var_r1_3 = 0xA8;
                } else {
                    var_r1_3 = -0xA8;
                }
                if (var_r1_3 > 0) {
                    if (temp_r0_6 != 0) {
                        var_r0_7 = 0xA8;
                    } else {
                        var_r0_7 = -0xA8;
                    }
                    var_r0_8 = 0.5f + (f32)(var_r0_7 << 0xC);
                } else {
                    if (temp_r0_6 != 0) {
                        var_r0_9 = 0xA8;
                    } else {
                        var_r0_9 = -0xA8;
                    }
                    var_r0_8 = (f32)(var_r0_9 << 0xC) - 0.5f;
                }
                temp_r0_7 = BtlEnmAi_AttackAtWithArgs(0xDEU, (void*)&boss->unk_64, boss->unk_84 + (s32)var_r0_8, boss->unk_88,
                                                      boss->unk_8C + 0x14000);
                boss->unk_80 = temp_r0_7;
                if (temp_r0_7 == 1) {
                    BtlSe_PlayAtMainX(0x1B7, boss->unk_84);
                }
            }
        }
    }
    temp_r0_8 = boss->unk_94;
    if ((temp_r0_8 != 4) && (temp_r0_8 != 0xC) && (temp_r0_8 != 0x14) && (temp_r0_8 != 0x1C)) {

    } else {
        BtlSe_PlayAtMainX(0x1BC, boss->unk_84);
    }
    BtlSprite_Update((void*)&boss->sprite);
    temp_r0_9 = boss->unk_94;
    if (temp_r0_9 >= 0x28) {
        return 0;
    }
    boss->unk_94 = (s32)(temp_r0_9 + 1);
    return 1;
}

s32 func_ov018_020fb548(TaskPool* pool, Task* task, void* args) {
    u16            temp_r0;
    u16            var_r0;
    Boss00DarkEye* boss;

    boss = task->data;
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 1;
    }
    if (boss->unk_94 == 0) {
        BtlSprite_SetAnimFromTable((void*)((BattleSprite*)boss), 1U, 1);
    }
    temp_r0 = boss->unk_7C;
    if (data_ov018_020ff646 & 0x13) {
        var_r0 = temp_r0 | 1;
    } else {
        var_r0 = temp_r0 & ~1;
    }
    boss->unk_7C = var_r0;
    BtlSprite_Update((void*)((BattleSprite*)boss));
    if (SpriteMgr_IsAnimationFinished((void*)((Sprite*)boss)) != 0) {
        return 0;
    }
    boss->unk_94 = (s32)(boss->unk_94 + 1);
    return 1;
}

s32 func_ov018_020fb5cc(TaskPool* pool, Task* task, void* args) {
    s32            temp_r1;
    s32            temp_r2;
    s32            temp_r5;
    s32            var_r3;
    s32            var_r6;
    Boss00DarkEye* boss;

    boss = task->data;
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 1;
    }
    if (!(boss->unk_7C & 1)) {
        temp_r5 = BtlStage_ToScreenX(0, boss->unk_84);
        temp_r1 = boss->unk_90;
        temp_r2 = BtlStage_ToScreenY(0, boss->unk_88, boss->unk_8C);
        if (temp_r1 == 0x80000001) {
            var_r3 = 1;
        } else {
            var_r3 = 0;
        }
        if ((0x7FFFFFFF - var_r3) == 0) {
            var_r6 = boss->unk_88 + temp_r1;
        } else {
            var_r6 = 0;
        }
        BtlSprite_SetPosition((void*)&boss->sprite, temp_r5, temp_r2);
        BtlSprite_SetSortKey((void*)&boss->sprite, var_r6);
        BtlSprite_Render((void*)&boss->sprite);
    }
    return 1;
}

s32 func_ov018_020fb660(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release((void*)((BattleSprite*)task->data));
    return 1;
}

s32 func_ov018_020fb674(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov018_020ff128;
    return stages.iter[arg3](pool, task, arg2);
}

s32 func_ov018_020fb6bc(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov018_020ff138;
    return stages.iter[arg3](pool, task, arg2);
}

void func_ov018_020fb704(Boss00Lrg* boss, Boss00AttackSpawn* spawn) {
    Boss00AttackArgs args;

    args.owner = &boss->actor;
    args.spawn = spawn;
    EasyTask_CreateTask(BtlEnmMgr_GetActorPool((void*)boss), &data_ov018_020ff110, NULL, 0, NULL, &args);
}

void func_ov018_020fb73c(Boss00Lrg* boss, Boss00AttackSpawn* spawn) {
    Boss00AttackArgs args;

    args.owner = &boss->actor;
    args.spawn = spawn;
    EasyTask_CreateTask(BtlEnmMgr_GetActorPool((void*)boss), &data_ov018_020ff11c, NULL, 0, NULL, &args);
}
