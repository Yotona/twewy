#include "Battle/Enemy/Boss/Boss1516.h"

const Boss16StatePair data_ov024_020f6884 = {
    .steps = {func_ov024_020f4264, func_ov024_020f4378},
};

const Boss16StateTriple data_ov024_020f688c = {
    .steps = {func_ov024_020f44c4, func_ov024_020f4524, func_ov024_020f46cc},
};

const TaskStages data_ov024_020f6898 = {
    func_ov024_020f48a0,
    func_ov024_020f495c,
    func_ov024_020f4ccc,
    func_ov024_020f4ce0,
};

const TaskHandle data_ov024_020f68a8 = {data_ov024_020f6bfc, func_ov024_020f4cf4, 0x22C};

char data_ov024_020f6bfc[20] = "Tsk_BtlBoss16_RG";

BtlBoss16RecoveryState data_ov024_020f6c80;

void func_ov024_020f40a0(BtlBoss16* boss, void (*arg1)(BtlBoss16*)) {
    BtlEnmMgr_ResetNoise((void*)boss);
    boss->unk_224 = arg1;
    boss->unk_220 = 0;
    boss->unk_21C = 0;
}

void func_ov024_020f40c8(BtlBoss16* boss) {
    if (BtlEnmAi_UpdateEntrance((void*)boss) != 0) {
        return;
    }
    func_ov024_020f40a0((void*)boss, func_ov024_020f40f0);
}

void func_ov024_020f40f0(BtlBoss16* boss) {
    s16 temp_r2;
    s16 temp_r2_2;
    s32 temp_r5;
    u16 var_r5;

    if (boss->unk_21C == 0) {
        BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0U, 0);
        BtlEnmAi_FaceTarget((void*)boss);
        boss->unk_21E = BtlEnmAura_GetAttack((void*)boss);
        temp_r2       = boss->unk_21E;
        temp_r5       = temp_r2 + ((u32)temp_r2 >> 0x1F);
        boss->unk_21E = (s16)(((s32)((temp_r5 >> 1) * boss->actor.currentHp) / (s16)boss->actor.maxHp) + (temp_r5 >> 1));
    }
    temp_r2_2 = boss->unk_21C;
    if ((s32)temp_r2_2 > (s32)(boss->unk_21E)) {
        if ((boss->spriteIndex != 1) && (data_ov024_020f6c80.timer <= 0)) {
            func_ov024_020f40a0((void*)boss, func_ov024_020f4730);
        } else if (BtlEnmAi_RollAttack((void*)boss) != 0) {
            if (BtlEnmAi_ClaimSubAttackSlot((s32)boss) != 0) {
                func_ov024_020f40a0((void*)boss, func_ov024_020f445c);
            }
        } else {
            Boss16StatePair table0 = data_ov024_020f6884;
            var_r5                 = RNG_Next(2U);
            if (func_ov024_020f1080((void*)boss) != 0) {
                var_r5 = RNG_Next(1U);
            }
            func_ov024_020f40a0((void*)boss, table0.steps[var_r5]);
        }
    } else {
        boss->unk_21C = (s16)(temp_r2_2 + 1);
    }
    if (!(boss->partner->flags18C & 0x80)) {
        return;
    }
    func_ov024_020f40a0((void*)boss, func_ov024_020f4378);
}

void func_ov024_020f4264(BtlBoss16* boss) {
    Vec2 target;

    s32 temp_r0;
    s32 temp_r2;
    s32 var_r0;
    s32 var_r2;

    if (boss->unk_21C == 0) {
        BtlEnmAi_FindSubSpotFromHome((void*)boss, (s32*)&target);
        temp_r2 = gBattle->stages[1].width;
        temp_r0 = temp_r2 + ((u32)(temp_r2 >> 1) >> 0x1E);
        if (target.x < (s32)((temp_r2 / 2))) {
            var_r0 = (temp_r0 >> 2) - 0x14000;
        } else {
            var_r0 = ((temp_r0 >> 2) * 3) + 0x14000;
        }
        boss->unk_1DC = var_r0;
        boss->unk_1E0 = target.y;
        if (RNG_Next(2U) != 0) {
            var_r2 = 0;
        } else {
            var_r2 = -0x40000;
        }
        boss->unk_1E4 = var_r2;
        BtlEnmAi_PlaySe((void*)boss, 0x2B6);
    }
    if (BtlEnmMgr_UpdateLeap((void*)boss, 1, boss->unk_1DC, boss->unk_1E0, boss->unk_1E4, 0x3000) == 0) {
        boss->homeX = (s32)boss->actor.position.x;
        boss->homeY = (s32)boss->actor.position.y;
        boss->homeZ = (s32)boss->actor.position.z;
        func_ov024_020f40a0((void*)boss, func_ov024_020f40f0);
        return;
    }
    boss->unk_21C = (s16)(boss->unk_21C + 1);
}

void func_ov024_020f4378(BtlBoss16* boss) {
    Vec2 target;

    s32 temp_r4;

    if (boss->unk_21C == 0) {
        BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0U, 0);
    }
    temp_r4 = BtlEnmMgr_UpdateSwap((void*)boss, 7U);
    if ((boss->unk_1F4 == 1) && (boss->unk_1EC == 0)) {
        BtlEnmAi_PlaySe((void*)boss, 0x2B4);
    }
    if ((boss->unk_1F4 == 2) && (boss->unk_1EC == 0)) {
        BtlEnmAi_FindSubSpotFromHome((void*)boss, (s32*)&target);
        boss->homeX            = target.x;
        boss->actor.position.x = target.x;
        boss->homeY            = target.y;
        boss->actor.position.y = target.y;
        BtlEnmAi_FacePartner((void*)boss);
        BtlEnmAi_PlaySe((void*)boss, 0x2B5);
    }
    if (temp_r4 == 0) {
        func_ov024_020f40a0((void*)boss, func_ov024_020f40f0);
        return;
    }
    boss->unk_21C = (s16)(boss->unk_21C + 1);
}

void func_ov024_020f445c(BtlBoss16* boss) {

    if (BtlEnmAi_UpdateFlash((void*)boss) == 0) {
        Boss16StateTriple steps = data_ov024_020f688c;
        func_ov024_020f40a0((void*)boss, steps.steps[RNG_Next(3U)]);
        return;
    }
    boss->unk_21C = (s16)(boss->unk_21C + 1);
}

void func_ov024_020f44c4(BtlBoss16* boss) {
    if (func_ov024_020f3634((void*)boss, 0x129, 0x4000, 3, 0xCU) == 0) {
        func_ov024_020f40a0((void*)boss, func_ov024_020f40f0);
        return;
    }
    boss->unk_21C = (s16)(boss->unk_21C + 1);
}

void func_ov024_020f4524(BtlBoss16* boss) {
    s16          temp_r3;
    s32          temp_r0;
    BattleActor* partner;

    temp_r3 = boss->unk_220;
    partner = gBattle->partner;
    switch (temp_r3) {
        case 0:
            if (boss->unk_21C == 0) {
                boss->unk_210 = (s32)(partner->position.x);
                boss->targetY = (s32)(partner->position.y);
                boss->unk_218 = (s32)(partner->position.z);
                temp_r0       = boss->unk_210;
                if ((s32)boss->actor.position.x < (s32)(partner->position.x)) {
                    boss->unk_210 = (s32)(temp_r0 - 0x3C000);
                } else {
                    boss->unk_210 = (s32)(temp_r0 + 0x3C000);
                }
            }
            if (BtlEnmMgr_UpdateLeap((void*)boss, 1, boss->unk_210, boss->targetY, boss->unk_218, 0x5000) == 0) {
                BtlEnmMgr_ResetNoise((void*)boss);
                boss->unk_21C = 0;
                boss->unk_220 = (s16)(boss->unk_220 + 1);
                return;
            }
            boss->unk_21C = (s16)(boss->unk_21C + 1);
            return;
        case 1:
            if (func_ov024_020f38e4((void*)boss, boss->rgShotTaskIds, 0x12A) == 0) {
                BtlEnmMgr_ResetNoise((void*)boss);
                boss->unk_21C = 0;
                boss->unk_220 = (s16)(boss->unk_220 + 1);
                return;
            }
            boss->unk_21C = (s16)(boss->unk_21C + 1);
            return;
        case 2:
            if (BtlEnmMgr_UpdateLeap((void*)boss, 1, boss->homeX, boss->homeY, boss->homeZ, 0x5000) == 0) {
                func_ov024_020f40a0((void*)boss, func_ov024_020f40f0);
                return;
            }
            boss->unk_21C = (s16)(boss->unk_21C + 1);
            return;
    }
}

void func_ov024_020f46cc(BtlBoss16* boss) {
    if (func_ov024_020f3b3c((void*)boss, 0x12B, 0x5000, 0x7000, 0x2DU, 0x12C) == 0) {
        func_ov024_020f40a0((void*)boss, func_ov024_020f40f0);
        return;
    }
    boss->unk_21C = (s16)(boss->unk_21C + 1);
}

void func_ov024_020f4730(BtlBoss16* boss) {
    s16 var_r0;
    s16 var_r5;
    u32 temp_r0;

    if (boss->unk_21C == 0) {
        BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0x17U, 1);
        func_ov024_020f406c((void*)boss);
        data_ov024_020f6c80.timer = (s32)func_ov024_020f3e68((void*)boss);
        if ((u32)(boss->spriteIndex) < 2U) {
            BtlEnmAi_PlaySe((void*)boss, 0x53F);
        }
    }
    if (boss->unk_21C == 0x14) {
        var_r0 = BtlHit_GetAttackInfo(0x12CU)->power;
        if ((s32)var_r0 < 0) {
            var_r0 = 0 - var_r0;
        }
        var_r5 = var_r0;
        if (gBtlEnmAura.activeMain != 0) {
            temp_r0 = var_r5 * 3;
            var_r5  = (s16)((s32)((temp_r0 + (temp_r0 >> 0x1F)) << 0xF) >> 0x10);
        }
        BtlMgr_AddUnitHp(1, (void*)boss, var_r5);
        BtlPop_Num_Spawn(1, (s32)var_r5, (void*)boss, 1);
        if (func_ov024_020f1080((void*)boss) != 0) {
            BtlEnmAura_RequestPass((void*)boss);
        }
    }
    if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite) != 0) {
        func_ov024_020f40a0((void*)boss, func_ov024_020f40f0);
        return;
    }
    boss->unk_21C = (s16)(boss->unk_21C + 1);
}

void func_ov024_020f4854(BtlBoss16* boss) {
    if (BtlEnmAi_UpdateSubDefeat((void*)boss) == 0) {
        boss->unk_228 = 0;
    }
}

void func_ov024_020f4870(BtlBoss16* boss) {
    if (BtlEnmAi_UpdateSpecialWait((void*)boss, 0, 0) != 0) {
        return;
    }
    func_ov024_020f40a0((void*)boss, func_ov024_020f40f0);
}

s32 func_ov024_020f48a0(TaskPool* pool, Task* task, void* args) {
    u32        var_r2;
    BtlBoss16* boss;

    boss = task->data;
    MI_CpuSet((void*)boss, 0U, 0x22CU);
    BtlEnmMgr_InitActor((void*)boss, (void*)args);
    BtlEnmAi_LoadSubSprite((void*)boss);
    BtlEnmAi_FacePartner((void*)boss);
    BtlEnmMgr_LinkWithGroup((void*)boss, 0x37);
    BtlEnmMgr_LinkWithGroup((void*)boss, 0x39);
    boss->actor.zGravity = 0;
    if (boss->partner != NULL) {
        btlEnmAura_Spawn((void*)boss);
    }
    var_r2 = 0;
    do {
        boss->rgShotTaskIds[var_r2] = -1;
        var_r2 += 1;
    } while (var_r2 < 6U);
    data_ov024_020f6c80.timer = (s32)func_ov024_020f3e68((void*)((BattleActor*)boss));
    boss->unk_228             = 1;
    func_ov024_020f40a0((void*)((BattleActor*)boss), func_ov024_020f40c8);
    return 1;
}

s32 func_ov024_020f495c(TaskPool* pool, Task* task, void* args) {
    BtlBoss16Callback temp_r1;
    u32               var_r5;
    BtlBoss16*        boss;

    boss = task->data;
    switch ((u32)CombatActor_PopPendingCommand((void*)&boss->actor)) {
        default:
            break;
        case 1:
            if ((SndMgr_IsSEPlaying(SEIDX_YASHIRO_BTL_DMG01) == 0) && (SndMgr_IsSEPlaying(SEIDX_YASHIRO_BTL_DMG02) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_YASHIRO_BTL_DMG_L02) == 0) && (SndMgr_IsSEPlaying(SEIDX_YASHIRO_B_BTL_DMG01) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_YASHIRO_B_BTL_DMG02) == 0) && (SndMgr_IsSEPlaying(SEIDX_YASHIRO_B_BTL_DMG_L02) == 0))
            {
                if ((u32)(boss->spriteIndex) < 2U) {
                    if (RNG_Next(2U) != 0) {
                        BtlEnmAi_PlaySe((void*)boss, 0x537);
                    } else {
                        BtlEnmAi_PlaySe((void*)boss, 0x538);
                    }
                } else if (RNG_Next(2U) != 0) {
                    BtlEnmAi_PlaySe((void*)boss, 0x545);
                } else {
                    BtlEnmAi_PlaySe((void*)boss, 0x546);
                }
            }
            if ((func_ov024_020f1080((void*)&boss->actor) == 0) && (boss->unk_224 == func_ov024_020f40f0)) {
                if (RNG_Next(3U) == 0) {
                    func_ov024_020f40a0((void*)&boss->actor, func_ov024_020f4378);
                }
            }
            break;
        case 2:
            if ((SndMgr_IsSEPlaying(SEIDX_YASHIRO_BTL_DMG01) == 0) && (SndMgr_IsSEPlaying(SEIDX_YASHIRO_BTL_DMG02) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_YASHIRO_BTL_DMG_L02) == 0) && (SndMgr_IsSEPlaying(SEIDX_YASHIRO_B_BTL_DMG01) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_YASHIRO_B_BTL_DMG02) == 0) && (SndMgr_IsSEPlaying(SEIDX_YASHIRO_B_BTL_DMG_L02) == 0))
            {
                if ((u32)(boss->spriteIndex) < 2U) {
                    BtlEnmAi_PlaySe((void*)boss, 0x539);
                } else {
                    BtlEnmAi_PlaySe((void*)boss, 0x547);
                }
            }
            if ((func_ov024_020f1080((void*)&boss->actor) == 0) && (boss->unk_224 == func_ov024_020f40f0)) {
                if (RNG_Next(3U) == 0) {
                    func_ov024_020f40a0((void*)&boss->actor, func_ov024_020f4378);
                }
            }
            break;
        case 3:
            if ((SndMgr_IsSEPlaying(SEIDX_YASHIRO_BTL_DMG01) == 0) && (SndMgr_IsSEPlaying(SEIDX_YASHIRO_BTL_DMG02) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_YASHIRO_BTL_DMG_L02) == 0) && (SndMgr_IsSEPlaying(SEIDX_YASHIRO_B_BTL_DMG01) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_YASHIRO_B_BTL_DMG02) == 0) && (SndMgr_IsSEPlaying(SEIDX_YASHIRO_B_BTL_DMG_L02) == 0))
            {
                if ((u32)(boss->spriteIndex) < 2U) {
                    BtlEnmAi_PlaySe((void*)boss, 0x539);
                } else {
                    BtlEnmAi_PlaySe((void*)boss, 0x547);
                }
            }
            func_ov024_020f40a0((void*)&boss->actor, func_ov024_020f4854);
            break;
        case 6:
            func_ov024_020f40a0((void*)&boss->actor, func_ov024_020f4870);
            break;
    }
    temp_r1 = boss->unk_224;
    if (temp_r1 != NULL) {
        temp_r1(boss);
    }
    if (func_ov024_020f1080((void*)&boss->actor) != 0) {
        if (func_ov003_020ccca4(boss->sprite.sprite.bits_0_1, boss->unk_1E8) == 1) {
            BtlEnmAura_RequestPass((void*)boss);
        }
        var_r5 = 0;
        do {
            if (func_ov003_020ccca4(boss->sprite.sprite.bits_0_1, boss->rgShotTaskIds[var_r5]) == 1) {
                BtlEnmAura_RequestPass((void*)boss);
            }
            var_r5 += 1;
        } while (var_r5 < 6U);
    }
    if (data_ov024_020f6c80.timer > 0) {
        data_ov024_020f6c80.timer -= 1;
    }
    BtlEnmAi_UpdateSub((void*)boss);
    return (boss->unk_228);
}

s32 func_ov024_020f4ccc(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_RenderNoise((void*)task->data);
    return 1;
}

s32 func_ov024_020f4ce0(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_ReleaseNoise((void*)task->data);
    return 1;
}

s32 func_ov024_020f4cf4(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov024_020f6898;
    return stages.iter[arg3](pool, task, arg2);
}
