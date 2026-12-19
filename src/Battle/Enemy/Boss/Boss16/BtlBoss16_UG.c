#include "Battle/Enemy/Boss/Boss1516.h"

const Boss16StatePair data_ov024_020f68b4 = {
    .steps = {func_ov024_020f4f70, func_ov024_020f4fd8},
};

const Boss16StateTriple data_ov024_020f68bc = {
    .steps = {func_ov024_020f51a0, func_ov024_020f51fc, func_ov024_020f5244},
};

const TaskStages data_ov024_020f68c8 = {
    func_ov024_020f5408,
    func_ov024_020f54a8,
    func_ov024_020f5720,
    func_ov024_020f5734,
};

const TaskHandle data_ov024_020f68d8 = {data_ov024_020f6c10, func_ov024_020f5748, 0x22C};

char data_ov024_020f6c10[20] = "Tsk_BtlBoss16_UG";

void func_ov024_020f4d3c(BtlBoss16* boss) {
    s32 temp_r2;

    if (boss->unk_228 != 0) {
        return;
    }
    temp_r2 = gBattle->bossMaxHp * 3;
    if ((s32)(gBattle->bossDamageByPartner + gBattle->bossDamageByPlayer) <
        (s32)((s32)(temp_r2 + ((u32)(temp_r2 >> 1) >> 0x1E)) >> 2))
    {
        return;
    }
    boss->unk_228 = 1;
    if ((u32)(boss->spriteIndex) >= 2U) {
        return;
    }
    BtlEnmAi_PlaySe((void*)boss, 0x53A);
}

void func_ov024_020f4da4(BtlBoss16* boss, void (*arg1)(BtlBoss16*)) {
    BtlEnmMgr_ResetNoise((void*)boss);
    boss->unk_214    = arg1;
    boss->stateTimer = 0;
    boss->unk_20C    = 0;
}

void func_ov024_020f4dcc(BtlBoss16* boss) {
    if (BtlEnmAi_UpdateEntrance((void*)boss) != 0) {
        return;
    }
    func_ov024_020f4da4((void*)boss, func_ov024_020f4e0c);
    if ((u32)(boss->spriteIndex) >= 2U) {
        return;
    }
    BtlEnmAi_PlaySe((void*)boss, 0x540);
}

void func_ov024_020f4e0c(BtlBoss16* boss) {
    s16 timer;
    u16 step;

    if (boss->unk_20C == 0) {
        BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0U, 0);
        boss->unk_20E = BtlEnmAura_GetAttack((void*)boss);
    }
    timer = boss->unk_20C;
    if ((s32)timer > (s32)(boss->unk_20E)) {
        if ((boss->spriteIndex != 1) && (data_ov024_020f6c80.timer <= 0)) {
            func_ov024_020f4da4((void*)boss, func_ov024_020f52a8);
        } else if (func_ov003_020c2bbc((void*)boss) != 0) {
            Boss16StatePair steps = data_ov024_020f68b4;
            step                  = RNG_Next(2U);
            if (func_ov024_020f1080((void*)boss) != 0) {
                step = RNG_Next(1U);
            }
            func_ov024_020f4da4((void*)boss, steps.steps[step]);
        } else if (BtlEnmAi_ClaimMainAttackSlot((s32)boss) != 0) {
            Boss16StateTriple steps = data_ov024_020f68bc;
            func_ov024_020f4da4((void*)boss, steps.steps[RNG_Next(3U)]);
        }
    } else {
        boss->unk_20C = (s16)(timer + 1);
    }
    if (!(boss->partner->flags18C & 0x80)) {
        return;
    }
    func_ov024_020f4da4((void*)boss, func_ov024_020f4fd8);
}

void func_ov024_020f4f70(BtlBoss16* boss) {
    if (boss->unk_20C == 0) {
        BtlEnmAi_PlaySe((void*)boss, 0x2B6);
    }
    if (BtlEnmMgr_UpdateDash((void*)boss, 1, 0x3000, 0x800) == 0) {
        func_ov024_020f4da4((void*)boss, func_ov024_020f4e0c);
        return;
    }
    boss->unk_20C = (s16)(boss->unk_20C + 1);
}

void func_ov024_020f4fd8(BtlBoss16* boss) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r4;

    if (boss->unk_20C == 0) {
        BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0U, 0);
    }
    temp_r4 = BtlEnmMgr_UpdateSwap((void*)boss, 7U);
    if ((boss->unk_1F4 == 1) && (boss->unk_1EC == 0)) {
        BtlEnmAi_PlaySe((void*)boss, 0x2B4);
    }
    if ((boss->unk_1F4 == 2) && (boss->unk_1EC == 0)) {
        // The SDK macro evaluates RNG_Next twice per coordinate, as retail does.
        temp_r0                = FX32_CONVERT(RNG_Next((u32)((s32)gBattle->stages[0].width >> 0xC)));
        temp_r0_2              = FX32_CONVERT(RNG_Next((u32)((s32)gBattle->stages[0].height >> 0xC)));
        boss->homeX            = temp_r0;
        boss->actor.position.x = temp_r0;
        boss->homeY            = temp_r0_2;
        boss->actor.position.y = temp_r0_2;
        BtlEnmAi_FacePlayer((void*)boss);
        BtlEnmAi_PlaySe((void*)boss, 0x2B5);
    }
    if (temp_r4 == 0) {
        func_ov024_020f4da4((void*)boss, func_ov024_020f4e0c);
        return;
    }
    boss->unk_20C = (s16)(boss->unk_20C + 1);
}

void func_ov024_020f51a0(BtlBoss16* boss) {
    if (func_ov024_020f3634((void*)boss, 0x125, 0x4800, 4, 0x19U) == 0) {
        func_ov024_020f4da4((void*)boss, func_ov024_020f4e0c);
        return;
    }
    boss->unk_20C = (s16)(boss->unk_20C + 1);
}

void func_ov024_020f51fc(BtlBoss16* boss) {
    if (func_ov024_020f38e4((void*)boss, boss->shotTaskIds, 0x126) == 0) {
        func_ov024_020f4da4((void*)boss, func_ov024_020f4e0c);
        return;
    }
    boss->unk_20C = (s16)(boss->unk_20C + 1);
}

void func_ov024_020f5244(BtlBoss16* boss) {
    if (func_ov024_020f3b3c((void*)boss, 0x127, 0x5000, 0x7000, 0x2DU, 0x12C) == 0) {
        func_ov024_020f4da4((void*)boss, func_ov024_020f4e0c);
        return;
    }
    boss->unk_20C = (s16)(boss->unk_20C + 1);
}

void func_ov024_020f52a8(BtlBoss16* boss) {
    s16 temp_r5;
    s16 var_r0;

    if (boss->unk_20C == 0) {
        BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0x17U, 1);
        func_ov024_020f406c((void*)boss);
        data_ov024_020f6c80.timer = (s32)func_ov024_020f3e68((void*)boss);
        if ((u32)(boss->spriteIndex) < 2U) {
            BtlEnmAi_PlaySe((void*)boss, 0x53F);
        }
    }
    if (boss->unk_20C == 0x14) {
        var_r0 = BtlHit_GetAttackInfo(0x128U)->power;
        if ((s32)var_r0 < 0) {
            var_r0 = 0 - var_r0;
        }
        temp_r5 = var_r0;
        BtlMgr_AddUnitHp(0, (void*)boss, temp_r5);
        BtlPop_Num_Spawn(0, (s32)temp_r5, (void*)boss, 1);
    }
    if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite) != 0) {
        func_ov024_020f4da4((void*)boss, func_ov024_020f4e0c);
        return;
    }
    boss->unk_20C = (s16)(boss->unk_20C + 1);
}

void func_ov024_020f5390(BtlBoss16* boss) {
    if (BtlEnmAi_UpdateLaunchLong((void*)boss, 9U) != 0) {
        return;
    }
    func_ov024_020f4da4((void*)boss, func_ov024_020f4e0c);
}

void func_ov024_020f53bc(BtlBoss16* boss) {
    if (BtlEnmAi_UpdateMainDefeat((void*)boss) == 0) {
        boss->unk_218 = 0;
    }
}

void func_ov024_020f53d8(BtlBoss16* boss) {
    if (BtlEnmAi_UpdateSpecialWait((void*)boss, 0, 0) != 0) {
        return;
    }
    func_ov024_020f4da4((void*)boss, func_ov024_020f4e0c);
}

s32 func_ov024_020f5408(TaskPool* pool, Task* task, void* args) {
    u32        var_r2;
    BtlBoss16* boss;

    boss = task->data;
    MI_CpuSet((void*)boss, 0U, 0x22CU);
    BtlEnmMgr_InitActor((void*)boss, (void*)args);
    BtlEnmAi_LoadMainSprite((void*)boss);
    BtlEnmAi_FacePlayer((void*)boss);
    BtlEnmMgr_LinkWithGroup((void*)boss, 0x38);
    BtlEnmMgr_LinkWithGroup((void*)boss, 0x3A);
    if (boss->partner != NULL) {
        btlEnmAura_Spawn((void*)boss);
    }
    var_r2 = 0;
    do {
        boss->shotTaskIds[var_r2] = -1;
        var_r2 += 1;
    } while (var_r2 < 5U);
    boss->unk_218 = 1;
    func_ov024_020f4da4((void*)((BattleActor*)boss), func_ov024_020f4dcc);
    return 1;
}

s32 func_ov024_020f54a8(TaskPool* pool, Task* task, void* args) {
    BtlBoss16Callback temp_r1;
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
            if ((boss->unk_214 == func_ov024_020f4e0c) && (RNG_Next(3U) == 0)) {
                func_ov024_020f4da4((void*)boss, func_ov024_020f4fd8);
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
            if (boss->unk_214 == func_ov024_020f52a8) {
                if (boss->actor.hit.finisher != 0) {
                    func_ov024_020f4da4((void*)boss, func_ov024_020f5390);
                }
            } else {
                func_ov024_020f4da4((void*)boss, func_ov024_020f5390);
            }
            break;
        case 3:
            BtlCollision_SetDisabled((void*)&boss->collider, 1);
            func_ov024_020f4da4((void*)boss, func_ov024_020f53bc);
            break;
        case 6:
            func_ov024_020f4da4((void*)boss, func_ov024_020f53d8);
            break;
    }
    temp_r1 = boss->unk_214;
    if (temp_r1 != NULL) {
        temp_r1(boss);
    }
    func_ov024_020f4d3c((void*)&boss->actor);
    BtlEnmAi_UpdateMain((void*)boss);
    return (boss->unk_218);
}

s32 func_ov024_020f5720(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_Render((void*)task->data);
    return 1;
}

s32 func_ov024_020f5734(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_ReleaseMain((void*)task->data);
    return 1;
}

s32 func_ov024_020f5748(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov024_020f68c8;
    return stages.iter[arg3](pool, task, arg2);
}
