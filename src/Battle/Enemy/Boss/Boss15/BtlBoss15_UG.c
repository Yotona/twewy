#include "Battle/Enemy/Boss/Boss1516.h"

const Boss15StateTriple data_ov024_020f6720 = {
    .steps = {func_ov024_020f2b08, func_ov024_020f2b70, func_ov024_020f2eec},
};

const Boss15StateQuad data_ov024_020f672c = {
    .steps = {func_ov024_020f2f74, func_ov024_020f2fd4, func_ov024_020f3034, func_ov024_020f309c},
};

const TaskStages data_ov024_020f673c = {
    func_ov024_020f3234,
    func_ov024_020f32dc,
    func_ov024_020f3588,
    func_ov024_020f359c,
};

const TaskHandle data_ov024_020f674c = {data_ov024_020f6bc0, func_ov024_020f35b0, 0x24C};

char data_ov024_020f6bc0[20] = "Tsk_BtlBoss15_UG";

void func_ov024_020f288c(BtlBoss15* boss) {
    s32 need;
    s32 banked;

    if (boss->unk_248 != 0) {
        return;
    }
    // Three quarters of the second gauge's maximum has to be banked before the cut-in starts.
    need   = (gBattle->bossMaxHp * 3) / 4;
    banked = (s32)(gBattle->bossDamageByPartner + gBattle->bossDamageByPlayer);
    if (banked < need) {
        return;
    }
    boss->unk_248 = 1;
    if ((u32)(boss->spriteIndex) >= 2U) {
        return;
    }
    BtlEnmAi_PlaySe((void*)boss, 0x522);
}

void func_ov024_020f28f4(BtlBoss15* boss, void (*arg1)(BtlBoss15*)) {
    BtlEnmMgr_ResetNoise((void*)boss);
    boss->unk_228 = arg1;
    boss->unk_224 = 0;
    boss->unk_220 = 0;
}

void func_ov024_020f291c(BtlBoss15* boss) {
    if (BtlEnmAi_UpdateEntrance((void*)boss) != 0) {
        return;
    }
    func_ov024_020f28f4((void*)boss, func_ov024_020f29a0);
    if ((u32)(boss->spriteIndex) >= 2U) {
        return;
    }
    if (func_ov024_020f1080((void*)boss) != 0) {
        if (RNG_Next(2U) != 0) {
            BtlEnmAi_PlaySe((void*)boss, 0x527);
            return;
        }
        BtlEnmAi_PlaySe((void*)boss, 0x540);
        return;
    }
    BtlEnmAi_PlaySe((void*)boss, 0x527);
}

void func_ov024_020f29a0(BtlBoss15* boss) {
    s16 timer;
    u16 step;

    if (boss->unk_220 == 0) {
        BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0U, 0);
        boss->unk_222 = BtlEnmAura_GetAttack((void*)boss);
    }
    timer = boss->unk_220;
    if ((s32)timer > (s32)(boss->unk_222)) {
        if (func_ov003_020c2bbc((void*)boss) != 0) {
            Boss15StateTriple steps = data_ov024_020f6720;
            step                    = RNG_Next(3U);
            if (func_ov024_020f1080((void*)boss) != 0) {
                step = RNG_Next(2U);
            }
            if ((u32)RNG_Next(((s32)(boss->actor.currentHp * 0x32) / (s16)boss->actor.maxHp) + 0x32) < 0x1EU) {
                step = 1;
            }
            func_ov024_020f28f4((void*)boss, steps.steps[step]);
        } else if (BtlEnmAi_ClaimMainAttackSlot((s32)boss) != 0) {
            Boss15StateQuad steps = data_ov024_020f672c;
            step                  = RNG_Next(4U);
            if (boss->spriteIndex == 1) {
                step = RNG_Next(3U);
            }
            func_ov024_020f28f4((void*)boss, steps.steps[step]);
        }
    } else {
        boss->unk_220 = (s16)(timer + 1);
    }
    if (!(boss->partner->flags18C & 0x80)) {
        return;
    }
    func_ov024_020f28f4((void*)boss, func_ov024_020f2eec);
}

void func_ov024_020f2b08(BtlBoss15* boss) {
    if (boss->unk_220 == 0) {
        BtlEnmAi_PlaySe((void*)boss, 0x2A9);
    }
    if (BtlEnmMgr_UpdateDash((void*)boss, 1, 0x5000, 0x800) == 0) {
        func_ov024_020f28f4((void*)boss, func_ov024_020f29a0);
        return;
    }
    boss->unk_220 = (s16)(boss->unk_220 + 1);
}

void func_ov024_020f2b70(BtlBoss15* boss) {
    s16          temp_ip;
    s16          temp_r2_3;
    s16          temp_r4_2;
    s32          temp_r1;
    s32          temp_r2;
    s32          temp_r2_2;
    s32          temp_r2_4;
    BattleActor* mainActor;
    BattleStage* camera;

    temp_ip   = boss->unk_224;
    mainActor = gBattle->player;
    camera    = &gBattle->stages[0];
    switch (temp_ip) {
        case 0:
            if (boss->unk_220 == 0) {
                BtlEnmAi_FacePlayer((void*)boss);
                temp_r1 = boss->actor.position.x;
                if (temp_r1 < 0x50000) {
                    boss->unk_23C = (s32)(boss->actor.position.x + ((RNG_Next(0x41U) + 0xA0) << 0xC));
                } else if (temp_r1 > (s32)(camera->width - 0x50000)) {
                    boss->unk_23C = (s32)(boss->actor.position.x - ((RNG_Next(0x41U) + 0xA0) << 0xC));
                } else if (temp_r1 < (s32)(mainActor->position.x)) {
                    boss->unk_23C = (s32)(boss->actor.position.x - ((RNG_Next(0x41U) + 0xA0) << 0xC));
                } else {
                    boss->unk_23C = (s32)(boss->actor.position.x + ((RNG_Next(0x41U) + 0xA0) << 0xC));
                }
                s32 dy        = (RNG_Next(0x81U) - 0x40) << 0xC;
                boss->unk_240 = (s32)(boss->actor.position.y + dy);
                temp_r4_2     = boss->actor.radius;
                BtlStage_ClampToFloor((void*)&boss->unk_23C, (void*)&boss->unk_240, temp_r4_2 << 0xC,
                                      ((temp_r4_2 / 2)) << 0xC);
                boss->homeX = (s32)boss->actor.position.x;
                boss->homeY = (s32)boss->actor.position.y;
                boss->homeZ = (s32)boss->actor.position.z;
                temp_r2     = boss->actor.isFlipped;
                if (((temp_r2 == 0) && ((s32)(boss->unk_23C) < (s32)(boss->homeX))) ||
                    ((temp_r2 != 0) && ((s32)(boss->unk_23C) > (s32)(boss->homeX))))
                {
                    BtlSprite_SetAnimFromTable((void*)&boss->sprite, 1U, 1);
                } else {
                    BtlSprite_SetAnimFromTable((void*)&boss->sprite, 4U, 1);
                }
                BtlEnmAi_PlaySe((void*)boss, 0x2A9);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite) != 0) {
                boss->unk_220 = 0;
                boss->unk_224 = (s16)(boss->unk_224 + 1);
                return;
            }
            boss->unk_220 = (s16)(boss->unk_220 + 1);
            return;
        case 1:
            if (boss->unk_220 == 0) {
                BtlCollision_SetDisabled((void*)&boss->collider, 1);
                temp_r2_2 = boss->actor.isFlipped;
                if (((temp_r2_2 == 0) && ((s32)(boss->unk_23C) < (s32)(boss->homeX))) ||
                    ((temp_r2_2 != 0) && ((s32)(boss->unk_23C) > (s32)(boss->homeX))))
                {
                    BtlSprite_SetAnimFromTable((void*)&boss->sprite, 2U, 0);
                } else {
                    BtlSprite_SetAnimFromTable((void*)&boss->sprite, 5U, 0);
                }
                boss->unk_222 = 0x16;
            }
            BtlEnmAi_EaseTowards((void*)boss, boss->unk_23C, boss->unk_240);
            temp_r2_3 = boss->unk_220;
            if ((s32)temp_r2_3 <= (s32)(boss->unk_222)) {
                boss->unk_220 = (s16)(temp_r2_3 + 1);
                return;
            }
            BtlCollision_SetDisabled((void*)&boss->collider, 0);
            boss->unk_220 = 0;
            boss->unk_224 = (s16)(boss->unk_224 + 1);
            return;
        case 2:
            if (boss->unk_220 == 0) {
                temp_r2_4 = boss->actor.isFlipped;
                if (((temp_r2_4 == 0) && ((s32)(boss->unk_23C) < (s32)(boss->homeX))) ||
                    ((temp_r2_4 != 0) && ((s32)(boss->unk_23C) > (s32)(boss->homeX))))
                {
                    BtlSprite_SetAnimFromTable((void*)&boss->sprite, 3U, 1);
                } else {
                    BtlSprite_SetAnimFromTable((void*)&boss->sprite, 6U, 1);
                }
            }
            if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite) != 0) {
                BtlEnmAi_FacePlayer((void*)boss);
                if (EasyTask_ValidateTaskId((void*)&gBattle->mainPool, (void*)&boss->unk_1E8) != 0) {
                    func_ov024_020f28f4((void*)boss, func_ov024_020f2b70);
                    return;
                }
                func_ov024_020f28f4((void*)boss, func_ov024_020f29a0);
                return;
            }
            boss->unk_220 = (s16)(boss->unk_220 + 1);
            return;
    }
}

void func_ov024_020f2eec(BtlBoss15* boss) {
    s32 temp_r4;

    temp_r4 = BtlEnmMgr_UpdateSwap((void*)boss, 7U);
    if ((boss->unk_1F4 == 1) && (boss->unk_1EC == 0)) {
        BtlEnmAi_PlaySe((void*)boss, 0x2A7);
    }
    if ((boss->unk_1F4 == 2) && (boss->unk_1EC == 0)) {
        BtlEnmAi_PlaySe((void*)boss, 0x2A8);
    }
    if (temp_r4 == 0) {
        func_ov024_020f28f4((void*)boss, func_ov024_020f29a0);
        return;
    }
    boss->unk_220 = (s16)(boss->unk_220 + 1);
}

void func_ov024_020f2f74(BtlBoss15* boss) {
    if (func_ov024_020f1168((void*)boss, 0x11B, 0x4800, 6, 0x14U) == 0) {
        func_ov024_020f28f4((void*)boss, func_ov024_020f29a0);
        return;
    }
    boss->unk_220 = (s16)(boss->unk_220 + 1);
}

void func_ov024_020f2fd4(BtlBoss15* boss) {
    if (func_ov024_020f15ec((void*)boss, 0x11C, 0x666, 0x12C, 0x3C) == 0) {
        func_ov024_020f28f4((void*)boss, func_ov024_020f2b70);
        return;
    }
    boss->unk_220 = (s16)(boss->unk_220 + 1);
}

void func_ov024_020f3034(BtlBoss15* boss) {
    if (func_ov024_020f17f8((void*)boss, boss->shotTaskIds, 0x11D, 0x4000, 0x222, 0x222) == 0) {
        func_ov024_020f28f4((void*)boss, func_ov024_020f29a0);
        return;
    }
    boss->unk_220 = (s16)(boss->unk_220 + 1);
}

void func_ov024_020f309c(BtlBoss15* boss) {
    if (func_ov024_020f1bac((void*)boss, &boss->secondShotLoadParams, 0x11E, 0x11F, 0x3000) == 0) {
        func_ov024_020f28f4((void*)boss, func_ov024_020f29a0);
        return;
    }
    boss->unk_220 = (s16)(boss->unk_220 + 1);
}

void func_ov024_020f30fc(BtlBoss15* boss) {
    s16 temp_r2;

    if (boss->unk_220 == 0) {
        boss->actor.flags |= 2;
    }
    temp_r2 = boss->unk_220;
    if ((s32)temp_r2 <= 0) {
        boss->unk_220 = (s16)(temp_r2 + 1);
        return;
    }
    boss->actor.flags &= ~2;
    func_ov024_020f28f4((void*)boss, func_ov024_020f2b08);
}

void func_ov024_020f314c(BtlBoss15* boss) {
    if (BtlEnmAi_UpdateLaunchLong((void*)boss, 9U) != 0) {
        return;
    }
    func_ov024_020f28f4((void*)boss, func_ov024_020f2b08);
}

void func_ov024_020f3178(BtlBoss15* boss) {
    if (BtlEnmAi_UpdateMainDefeat((void*)boss) == 0) {
        boss->unk_22C = 0;
    }
}

void func_ov024_020f3194(BtlBoss15* boss) {
    BattleEnemyActor* partner;
    s32               temp_r5;

    partner = boss->partner;
    temp_r5 = BtlEnmAi_UpdateSpecialWait((void*)boss, 0, 0);
    if ((BtlEnmMgr_IsPausedForSpecial((void*)boss) != 0) && (BtlActSp00_Character == 3)) {
        boss->flags18C    = (u16)(boss->flags18C | 1);
        partner->flags18C = (u16)(partner->flags18C | 1);
    } else {
        boss->flags18C    = (u16)(boss->flags18C & ~1);
        partner->flags18C = (u16)(partner->flags18C & ~1);
    }
    if (temp_r5 != 0) {
        return;
    }
    func_ov024_020f28f4((void*)boss, func_ov024_020f29a0);
}

s32 func_ov024_020f3234(TaskPool* pool, Task* task, void* args) {
    u32        var_r2;
    BtlBoss15* boss;

    boss = task->data;
    MI_CpuSet((void*)boss, 0U, 0x24CU);
    BtlEnmMgr_InitActor((void*)boss, (void*)args);
    BtlEnmAi_LoadMainSprite((void*)boss);
    BtlEnmAi_FacePlayer((void*)boss);
    BtlEnmMgr_LinkWithGroup((void*)boss, 0x38);
    BtlEnmMgr_LinkWithGroup((void*)boss, 0x3A);
    func_ov003_020c2b5c((void*)boss);
    if (boss->partner != NULL) {
        btlEnmAura_Spawn((void*)boss);
    }
    var_r2 = 0;
    do {
        boss->shotTaskIds[var_r2] = -1;
        var_r2 += 1;
    } while (var_r2 < 6U);
    boss->unk_22C = 1;
    func_ov024_020f28f4((void*)((BattleActor*)boss), func_ov024_020f291c);
    return 1;
}

s32 func_ov024_020f32dc(TaskPool* pool, Task* task, void* args) {
    BtlBoss15Callback temp_r1;
    u32               var_r5;
    BtlBoss15*        boss;

    boss = task->data;
    switch ((u32)BtlActor_PopPendingCommand((void*)&boss->actor)) {
        default:
            break;
        case 1:
            BtlCollision_SetDisabled((void*)&boss->collider, 0);
            if ((SndMgr_IsSEPlaying(SEIDX_KARIYA_BTL_DMG01) == 0) && (SndMgr_IsSEPlaying(SEIDX_KARIYA_BTL_DMG02) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_KARIYA_BTL_DMG_L01) == 0) && (SndMgr_IsSEPlaying(SEIDX_KARIYA_B_BTL_DMG01) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_KARIYA_B_BTL_DMG02) == 0) && (SndMgr_IsSEPlaying(SEIDX_KARIYA_B_BTL_DMG03) == 0))
            {
                if ((u32)(boss->spriteIndex) < 2U) {
                    if (RNG_Next(2U) != 0) {
                        BtlEnmAi_PlaySe((void*)boss, 0x51F);
                    } else {
                        BtlEnmAi_PlaySe((void*)boss, 0x520);
                    }
                } else if (RNG_Next(2U) != 0) {
                    BtlEnmAi_PlaySe((void*)boss, 0x52D);
                } else {
                    BtlEnmAi_PlaySe((void*)boss, 0x52E);
                }
            }
            func_ov024_020f28f4((void*)&boss->actor, func_ov024_020f30fc);
            break;
        case 2:
            BtlCollision_SetDisabled((void*)&boss->collider, 0);
            if ((SndMgr_IsSEPlaying(SEIDX_KARIYA_BTL_DMG01) == 0) && (SndMgr_IsSEPlaying(SEIDX_KARIYA_BTL_DMG02) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_KARIYA_BTL_DMG_L01) == 0) && (SndMgr_IsSEPlaying(SEIDX_KARIYA_B_BTL_DMG01) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_KARIYA_B_BTL_DMG02) == 0) && (SndMgr_IsSEPlaying(SEIDX_KARIYA_B_BTL_DMG03) == 0))
            {
                if ((u32)(boss->spriteIndex) < 2U) {
                    BtlEnmAi_PlaySe((void*)boss, 0x521);
                } else {
                    BtlEnmAi_PlaySe((void*)boss, 0x52F);
                }
            }
            func_ov024_020f28f4((void*)&boss->actor, func_ov024_020f314c);
            break;
        case 3:
            BtlCollision_SetDisabled((void*)&boss->collider, 1);
            func_ov024_020f28f4((void*)&boss->actor, func_ov024_020f3178);
            break;
        case 6:
            BtlCollision_SetDisabled((void*)&boss->collider, 0);
            func_ov024_020f28f4((void*)&boss->actor, func_ov024_020f3194);
            break;
    }
    temp_r1 = boss->unk_228;
    if (temp_r1 != NULL) {
        temp_r1(boss);
    }
    if (func_ov024_020f1080((void*)&boss->actor) != 0) {
        if (func_ov003_020ccca4(boss->sprite.sprite.bits_0_1, boss->unk_1E8) == 1) {
            BtlEnmAura_RequestPass((void*)boss);
        }
        var_r5 = 0;
        do {
            if (func_ov003_020ccca4(boss->sprite.sprite.bits_0_1, boss->shotTaskIds[var_r5]) == 1) {
                BtlEnmAura_RequestPass((void*)boss);
            }
            var_r5 += 1;
        } while (var_r5 < 6U);
    }
    func_ov024_020f288c((void*)&boss->actor);
    BtlEnmAi_UpdateMain((void*)boss);
    return (boss->unk_22C);
}

s32 func_ov024_020f3588(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_Render((void*)task->data);
    return 1;
}

s32 func_ov024_020f359c(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_ReleaseMain((void*)task->data);
    return 1;
}

s32 func_ov024_020f35b0(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov024_020f673c;
    return stages.iter[arg3](pool, task, arg2);
}
