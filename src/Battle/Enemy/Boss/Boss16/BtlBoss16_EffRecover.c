#include "Battle/Enemy/Boss/Boss1516.h"

const BattleSpriteDesc data_ov024_020f6758 = {&Iden_BtlBoss16b, data_ov024_020f67a0, 0, 0x1c, 100};

const BattleSpriteDesc data_ov024_020f6768 = {&Iden_BtlBoss16, data_ov024_020f67a0, 0, 0x1c, 100};

const BattleSpriteDesc data_ov024_020f6778 = {&Iden_BtlBoss16, data_ov024_020f67a0, 0, 0x1d, 100};

const BattleSpriteAnim data_ov024_020f6788[3] = {
    {13, 15, 14, 0},
    {19, 21, 20, 0},
    {22, 24, 23, 0},
};

const BattleSpriteAnim data_ov024_020f67a0[24] = {
    { 1,  3,  2, 0},
    { 4,  6,  5, 0},
    { 4,  6,  5, 1},
    { 4,  6,  5, 2},
    { 4,  6,  5, 3},
    { 4,  6,  5, 4},
    { 4,  6,  5, 5},
    { 4,  6,  5, 6},
    { 4,  6,  5, 7},
    { 7,  9,  8, 0},
    { 7,  9,  8, 1},
    { 7,  9,  8, 2},
    {10, 12, 11, 0},
    {10, 12, 11, 1},
    {10, 12, 11, 2},
    {16, 18, 17, 0},
    {16, 18, 17, 1},
    {16, 18, 17, 2},
    {16, 18, 17, 3},
    {16, 18, 17, 4},
    {10, 12, 11, 3},
    {10, 12, 11, 4},
    {10, 12, 11, 5},
    {25, 27, 26, 0},
};

const BattleSpriteAnim data_ov024_020f6860[1] = {
    {0x19, 0x1B, 0x1A, 1},
};

const TaskHandle data_ov024_020f6868 = {data_ov024_020f6be0, func_ov024_020f4024, 0x6C};

const TaskStages data_ov024_020f6874 = {
    func_ov024_020f3e94,
    func_ov024_020f3f38,
    func_ov024_020f3f98,
    func_ov024_020f4010,
};

const BattleSpriteDesc* data_ov024_020f6bd4[3] = {
    &data_ov024_020f6768,
    &data_ov024_020f6778,
    &data_ov024_020f6758,
};

char data_ov024_020f6be0[28] = "Tsk_BtlBoss16_EffRecover";

void func_ov024_020f35f8(BtlBoss16* boss, BattleSpriteDesc* setup, s16 arg2) {
    setup->iden         = BtlEnmMgr_GetSpriteDesc((void*)boss)->iden;
    setup->table        = data_ov024_020f6788;
    setup->entry        = arg2;
    setup->paletteEntry = 0x1E;
    setup->charTiles    = 0;
}

s32 func_ov024_020f3634(BtlBoss16* boss, s32 arg1, s32 arg2, s32 arg3, u16 arg4) {
    BattleEnemyShotSource shot;

    s32          temp_r1;
    s32          temp_r2;
    BattleActor* target;

    temp_r1 = boss->unk_1F4;
    target  = BtlEnmMgr_GetActorTarget((void*)boss);
    switch (temp_r1) {
        case 0:
            if (boss->unk_1EC == 0) {
                BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0xCU, 1);
                BtlEnmAi_FaceTarget((void*)boss);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite) != 0) {
                temp_r2 = boss->actor.isFlipped;
                if (((temp_r2 == 0) && ((s32)(boss->actor.position.x - 0x18000) > (s32)(target->position.x))) ||
                    ((temp_r2 != 0) && ((s32)(boss->actor.position.x + 0x18000) < (s32)(target->position.x))))
                {
                    func_ov024_020f35f8((void*)boss, &boss->shotLoadParams, 0);
                    func_ov003_020cc834(&shot, (void*)boss, &boss->shotLoadParams, arg1);
                    shot.core.flags |= 0x8000;
                    shot.core.flags |= 0xC000;
                    if (boss->actor.isFlipped != 0) {
                        shot.core.position.x += 0x18000;
                    } else {
                        shot.core.position.x -= 0x18000;
                    }
                    shot.core.position.z -= 0x28000;
                    if (boss->spriteIndex == 1) {
                        shot.sound = 0x2B2;
                    } else {
                        shot.sound = 0x2AE;
                    }
                    boss->unk_1E8 = func_ov003_020cf81c(&shot, arg2, arg3, arg4, 0, 1, 0x8000, 1);
                    boss->unk_1EC = 0;
                    boss->unk_1F4 = (s32)(boss->unk_1F4 + 1);
                } else {
                    boss->unk_1EC = 0;
                    boss->unk_1F4 = (s32)(boss->unk_1F4 + 2);
                }
            } else {
                boss->unk_1EC = (s32)(boss->unk_1EC + 1);
            }
        default:
            return 1;
        case 1:
            if (boss->unk_1EC == 0) {
                BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0xDU, 0);
                boss->unk_1F0 = (s32)((arg3 - 1) * arg4);
                if ((u32)(boss->spriteIndex) < 2U) {
                    BtlEnmAi_PlaySe((void*)boss, 0x531);
                } else {
                    BtlEnmAi_PlaySe((void*)boss, 0x541);
                }
            }
            if (((s32)(boss->unk_1EC) > (s32)(boss->unk_1F0)) ||
                (EasyTask_ValidateTaskId((void*)(BtlEnmMgr_GetActorPool((void*)boss)), (void*)&boss->unk_1E8) == 0))
            {
                boss->unk_1EC = 0;
                boss->unk_1F4 = (s32)(boss->unk_1F4 + 1);
            } else {
                boss->unk_1EC = (s32)(boss->unk_1EC + 1);
            }

            return 1;
        case 2:
            if (boss->unk_1EC == 0) {
                BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0xEU, 1);
                BtlEnmAi_ReleaseAttackSlot((void*)boss);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite) != 0) {
                return 0;
            }
            boss->unk_1EC = (s32)(boss->unk_1EC + 1);

            return 1;
    }
}

s32 func_ov024_020f38e4(BtlBoss16* boss, s32* shotIds, s32 arg2) {
    BattleEnemyShotSource shot;

    s32 var_r7;
    u16 temp_r0_2;
    u16 var_r8;

    BtlEnmMgr_GetActorTarget((void*)boss);
    switch (boss->unk_1F4) {
        case 0:
            if (boss->unk_1EC == 0) {
                BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0x14U, 1);
                BtlEnmAi_FaceTarget((void*)boss);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite) != 0) {
                boss->unk_1EC = 0;
                boss->unk_1F4 = (s32)(boss->unk_1F4 + 1);
            } else {
                boss->unk_1EC = (s32)(boss->unk_1EC + 1);
            }
        default:
            return 1;
        case 1:
            if (boss->unk_1EC == 0) {
                BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0x15U, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite) != 0) {
                boss->unk_1EC = 0;
                boss->unk_1F4 = (s32)(boss->unk_1F4 + 1);
            } else {
                boss->unk_1EC = (s32)(boss->unk_1EC + 1);
            }

            return 1;
        case 2:
            if (boss->unk_1EC == 0) {
                BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0x16U, 1);
                func_ov024_020f35f8((void*)boss, &boss->shotLoadParams, 2);
                func_ov003_020cc834(&shot, (void*)boss, &boss->shotLoadParams, arg2);
                shot.core.timer = 0x92;
                temp_r0_2       = shot.core.flags & ~1;
                shot.core.flags = temp_r0_2;
                shot.core.flags = temp_r0_2 | 0x8040;
                if (boss->actor.isFlipped != 0) {
                    shot.core.position.x += 0x18000;
                } else {
                    shot.core.position.x -= 0x18000;
                }
                var_r7 = 0;
                var_r8 = 0;
                shot.core.position.z -= 0x28000;
                do {
                    shotIds[var_r7] = func_ov003_020cd134(&shot, var_r8, 0x5000, 0x1B4, 0x800);
                    var_r7 += 1;
                    var_r8 += 0x3333;
                } while (var_r7 < 5);
                if (boss->spriteIndex == 1) {
                    BtlEnmAi_PlaySe((void*)boss, 0x2B1);
                } else {
                    BtlEnmAi_PlaySe((void*)boss, 0x2AD);
                }
                if ((u32)(boss->spriteIndex) < 2U) {
                    BtlEnmAi_PlaySe((void*)boss, 0x534);
                } else {
                    BtlEnmAi_PlaySe((void*)boss, 0x543);
                }
            }
            if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite) != 0) {
                return 0;
            }
            boss->unk_1EC = (s32)(boss->unk_1EC + 1);

            return 1;
    }
}

s32 func_ov024_020f3b3c(BtlBoss16* boss, s32 arg1, s32 arg2, s32 arg3, u16 arg4, s16 arg5) {
    BattleEnemyShotSource shot;

    s32 temp_r0_2;
    s32 temp_r1;
    s32 var_r1;

    BtlEnmMgr_GetActorTarget((void*)boss);
    switch ((u32)boss->unk_1F4) {
        default:
            return 1;
        case 0:
            if (boss->unk_1EC == 0) {
                BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0xFU, 1);
                BtlEnmAi_FaceTarget((void*)boss);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite) != 0) {
                boss->unk_1EC = 0;
                boss->unk_1F4 += 1;
            } else {
                boss->unk_1EC = (s32)(boss->unk_1EC + 1);
            }

            return 1;
        case 1:
            if (boss->unk_1EC == 0) {
                BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0x10U, 0);
                boss->actor.zGravity = 0;
            }
            temp_r1                = boss->actor.position.z - 0xA000;
            boss->actor.position.z = temp_r1;
            if (temp_r1 <= -0x50000) {
                boss->unk_1EC = 0;
                boss->unk_1F4 += 1;
            } else {
                boss->unk_1EC = (s32)(boss->unk_1EC + 1);
            }

            return 1;
        case 2:
            if (boss->unk_1EC == 0) {
                BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0x11U, 1);
                BtlEnmAi_FaceTarget((void*)boss);
                if ((u32)(boss->spriteIndex) < 2U) {
                    if (RNG_Next(2U) != 0) {
                        BtlEnmAi_PlaySe((void*)boss, 0x532);
                    } else {
                        BtlEnmAi_PlaySe((void*)boss, 0x533);
                    }
                } else {
                    BtlEnmAi_PlaySe((void*)boss, 0x542);
                }
            }
            if (boss->unk_1EC == 6) {
                func_ov024_020f35f8((void*)boss, &boss->shotLoadParams, 1);
                func_ov003_020cc834(&shot, (void*)boss, &boss->shotLoadParams, arg1);
                shot.core.flags |= 0x4000;
                if (boss->actor.isFlipped == 0) {
                    var_r1 = 0x8000;
                    shot.core.position.x -= 0x28000;
                } else {
                    var_r1 = 0;
                    shot.core.position.x += 0x28000;
                }
                shot.core.position.z -= 0x18000;
                if (boss->spriteIndex == 1) {
                    shot.sound = 0x2B3;
                } else {
                    shot.sound = 0x2AF;
                }
                boss->unk_1E8 = func_ov003_020cf34c(&shot, var_r1, arg2, arg3, (s32)arg4, (s32)arg5);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite) != 0) {
                boss->unk_1EC = 0;
                boss->unk_1F4 += 1;
            } else {
                boss->unk_1EC = (s32)(boss->unk_1EC + 1);
            }

            return 1;
        case 3:
            if (boss->unk_1EC == 0) {
                BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0x12U, 0);
            }
            temp_r0_2              = boss->actor.position.z + 0xA000;
            boss->actor.position.z = temp_r0_2;
            if (temp_r0_2 >= 0) {
                boss->unk_1EC = 0;
                boss->unk_1F4 += 1;
            } else {
                boss->unk_1EC = (s32)(boss->unk_1EC + 1);
            }

            return 1;
        case 4:
            if (boss->unk_1EC == 0) {
                BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0x13U, 1);
                if (BtlEnmMgr_IsSubScreen((void*)&boss->sprite) != 0) {
                    boss->actor.zGravity = 0;
                } else {
                    boss->actor.zGravity = 0x400;
                }
            }
            if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite) != 0) {
                return 0;
            }
            boss->unk_1EC = (s32)(boss->unk_1EC + 1);

            return 1;
    }
}

s16 func_ov024_020f3e68(BtlBoss16* boss) {
    return (s16)(((s32)(boss->actor.currentHp * 0x708) / (s16)boss->actor.maxHp) + 0xE10);
}

s32 func_ov024_020f3e94(TaskPool* pool, Task* task, void* args) {
    s32                  var_r1;
    u32                  temp_r6;
    BtlBoss16EffRecover* recover;
    BattleEnemyActor*    owner;

    owner   = *(BattleEnemyActor**)args;
    recover = task->data;
    temp_r6 = owner->sprite.sprite.bits_0_1;
    MI_CpuSet((void*)recover, 0U, 0x6CU);
    recover->owner = *(BattleEnemyActor**)args;
    BtlSprite_LoadFromTable((s32)temp_r6, (void*)&recover->sprite, owner->sprite.sprite.resourceData->binIden,
                            data_ov024_020f6860, 0U, 0x1CU, 0U);
    BtlSprite_SetAnimFromTable((void*)&recover->sprite, 0U, 1);
    if (owner->actor.isFlipped != 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    BtlSprite_SetFlip((void*)&recover->sprite, var_r1);
    BtlEnmAi_PlaySe((void*)owner, 0x2B0);
    return 1;
}

s32 func_ov024_020f3f38(TaskPool* pool, Task* task, void* args) {
    BtlBoss16EffRecover* recover;
    BattleEnemyActor*    owner;

    recover = task->data;
    owner   = recover->owner;
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 0;
    }
    if (BtlEnmAi_IsBusy((void*)owner) != 0) {
        return 0;
    }
    if (SpriteMgr_IsAnimationFinished((void*)((Sprite*)recover)) != 0) {
        return 0;
    }
    recover->unk_64 = (s16)(recover->unk_64 + 1);
    BtlSprite_Update((void*)((BattleSprite*)recover));
    return 1;
}

s32 func_ov024_020f3f98(TaskPool* pool, Task* task, void* args) {
    struct {
        s16 y;
        s16 x;
    } screen;

    s32                  temp_r5_2;
    BtlBoss16EffRecover* recover;
    BattleEnemyActor*    owner;

    recover = task->data;
    owner   = recover->owner;
    BtlStage_WorldToScreen(BtlEnmMgr_GetSpriteStageIndex((void*)recover), &screen.x, &screen.y, owner->actor.position.x,
                           owner->actor.position.y, owner->actor.position.z);
    temp_r5_2 = 0x7FFFEFFF - owner->actor.position.y;
    BtlSprite_SetPosition((void*)&recover->sprite, (s32)screen.x, (s32)screen.y);
    BtlSprite_SetSortKey((void*)&recover->sprite, temp_r5_2);
    BtlSprite_Render((void*)&recover->sprite);
    return 1;
}

s32 func_ov024_020f4010(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release((void*)((BattleSprite*)task->data));
    return 1;
}

s32 func_ov024_020f4024(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov024_020f6874;
    return stages.iter[arg3](pool, task, arg2);
}

s32 func_ov024_020f406c(BtlBoss16* boss) {
    BattleNoiseActor* params;

    params = (BattleNoiseActor*)boss;
    return EasyTask_CreateTask((void*)(BtlEnmMgr_GetActorPool((void*)boss)), (void*)&data_ov024_020f6868, NULL, 0, NULL,
                               (void*)&params);
}
