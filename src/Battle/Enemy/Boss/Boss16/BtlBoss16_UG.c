#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlCollision.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/Boss/Boss15.h"
#include "Battle/Enemy/Boss/Boss16.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnmAura.h"
#include "Battle/Tasks/BtlPop.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "Engine/Sound/SndMgr.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "FixedPoint.h"
#include "SpriteMgr.h"
#include <nitro/fx.h>
#include <nitro/mi/cpumem.h>

struct BtlBoss16_UG;

typedef void (*BtlBoss16UGCallback)(struct BtlBoss16_UG*);

typedef struct BtlBoss16_UG {
    /* 0x000 */ BattleNoiseActor    base;
    /* 0x1F8 */ s32                 shotTaskIds[5];
    /* 0x20C */ s16                 unk_20C;
    /* 0x20E */ s16                 unk_20E;
    /* 0x210 */ s16                 stateTimer;
    /* 0x212 */ u8                  unk_212[2];
    /* 0x214 */ BtlBoss16UGCallback unk_214;
    /* 0x218 */ s32                 unk_218;
    /* 0x21C */ u8                  unk_21C[12];
    /* 0x228 */ s32                 unk_228;
} BtlBoss16_UG; // Size: 0x22C

static void func_ov024_020f4e0c(BtlBoss16_UG* boss);
static void func_ov024_020f4f70(BtlBoss16_UG* boss);
static void func_ov024_020f4fd8(BtlBoss16_UG* boss);
static void func_ov024_020f51a0(BtlBoss16_UG* boss);
static void func_ov024_020f51fc(BtlBoss16_UG* boss);
static void func_ov024_020f5244(BtlBoss16_UG* boss);
static void func_ov024_020f52a8(BtlBoss16_UG* boss);
static s32  BtlBoss16_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlBoss16_UG = {"Tsk_BtlBoss16_UG", BtlBoss16_UG_RunTask, sizeof(BtlBoss16_UG)};

static void func_ov024_020f4d3c(BtlBoss16_UG* boss) {
    if (boss->unk_228 == 0) {
        if ((gBattle->bossDamageByPartner + gBattle->bossDamageByPlayer) >= (gBattle->bossMaxHp * 3) / 4) {
            boss->unk_228 = 1;
            if (boss->base.base.spriteIndex < 2) {
                BtlEnmAi_PlaySe(&boss->base.base, SEIDX_YASHIRO_BTL_PNC01);
            }
        }
    }
}

static void func_ov024_020f4da4(BtlBoss16_UG* boss, void (*callback)(BtlBoss16_UG*)) {
    BtlEnmMgr_ResetNoise(&boss->base);
    boss->unk_214    = callback;
    boss->stateTimer = 0;
    boss->unk_20C    = 0;
}

static void func_ov024_020f4dcc(BtlBoss16_UG* boss) {
    if (BtlEnmAi_UpdateEntrance(&boss->base.base) == 0) {
        func_ov024_020f4da4(boss, func_ov024_020f4e0c);
        if (boss->base.base.spriteIndex < 2) {
            BtlEnmAi_PlaySe(&boss->base.base, SEIDX_YASHIRO_BTL_OTHER03);
        }
    }
}

static void func_ov024_020f4e0c(BtlBoss16_UG* boss) {
    if (boss->unk_20C == 0) {
        BtlSprite_SetAnimFromTable(&boss->base.base.sprite, 0, 0);
        boss->unk_20E = BtlEnmAura_GetAttack(&boss->base);
    }
    if (boss->unk_20C > boss->unk_20E) {
        if ((boss->base.base.spriteIndex != 1) && (gBoss16RecoveryTimer <= 0)) {
            func_ov024_020f4da4(boss, func_ov024_020f52a8);
        } else if (func_ov003_020c2bbc(&boss->base)) {
            BtlBoss16UGCallback states[2] = {func_ov024_020f4f70, func_ov024_020f4fd8};
            u16                 step      = RNG_Next(2);
            if (func_ov024_020f1080(&boss->base.base)) {
                step = RNG_Next(1);
            }
            func_ov024_020f4da4(boss, states[step]);
        } else if (BtlEnmAi_ClaimMainAttackSlot(boss)) {
            BtlBoss16UGCallback steps[3] = {func_ov024_020f51a0, func_ov024_020f51fc, func_ov024_020f5244};
            func_ov024_020f4da4(boss, steps[RNG_Next(3)]);
        }
    } else {
        boss->unk_20C++;
    }
    if (!(boss->base.base.partner->flags18C & 0x80)) {
        return;
    }
    func_ov024_020f4da4(boss, func_ov024_020f4fd8);
}

static void func_ov024_020f4f70(BtlBoss16_UG* boss) {
    if (boss->unk_20C == 0) {
        BtlEnmAi_PlaySe(&boss->base.base, SEIDX_SE_B002_MOVE);
    }
    if (BtlEnmMgr_UpdateDash(&boss->base, 1, 0x3000, 0x800) == 0) {
        func_ov024_020f4da4(boss, func_ov024_020f4e0c);
    } else {
        boss->unk_20C++;
    }
}

static void func_ov024_020f4fd8(BtlBoss16_UG* boss) {
    if (boss->unk_20C == 0) {
        BtlSprite_SetAnimFromTable(&boss->base.base.sprite, 0, 0);
    }
    s32 swapState = BtlEnmMgr_UpdateSwap(&boss->base, 7);
    if ((boss->base.state == 1) && (boss->base.timer == 0)) {
        BtlEnmAi_PlaySe(&boss->base.base, SEIDX_SE_B002_KUUKANN_TENNI_DISAPPEAR);
    }
    if ((boss->base.state == 2) && (boss->base.timer == 0)) {
        // The SDK macro evaluates RNG_Next twice per coordinate, as retail does.
        s32 roll                         = FX32_CONVERT(RNG_Next(F2I(gBattle->stages[0].width)));
        s32 roll2                        = FX32_CONVERT(RNG_Next(F2I(gBattle->stages[0].height)));
        boss->base.base.actor.position.x = boss->base.base.homeX = roll;
        boss->base.base.actor.position.y = boss->base.base.homeY = roll2;
        BtlEnmAi_FacePlayer(&boss->base.base);
        BtlEnmAi_PlaySe(&boss->base.base, SEIDX_SE_B002_KUUKANN_TENNI_APPEAR);
    }
    if (swapState == 0) {
        func_ov024_020f4da4(boss, func_ov024_020f4e0c);
    } else {
        boss->unk_20C++;
    }
}

static void func_ov024_020f51a0(BtlBoss16_UG* boss) {
    if (func_ov024_020f3634(&boss->base, 293, 0x4800, 4, 25) == 0) {
        func_ov024_020f4da4(boss, func_ov024_020f4e0c);
    } else {
        boss->unk_20C++;
    }
}

static void func_ov024_020f51fc(BtlBoss16_UG* boss) {
    if (func_ov024_020f38e4(&boss->base, boss->shotTaskIds, 294) == 0) {
        func_ov024_020f4da4(boss, func_ov024_020f4e0c);
    } else {
        boss->unk_20C++;
    }
}

static void func_ov024_020f5244(BtlBoss16_UG* boss) {
    if (func_ov024_020f3b3c(&boss->base, 295, 0x5000, 0x7000, 45, 300) == 0) {
        func_ov024_020f4da4(boss, func_ov024_020f4e0c);
    } else {
        boss->unk_20C++;
    }
}

static void func_ov024_020f52a8(BtlBoss16_UG* boss) {
    if (boss->unk_20C == 0) {
        BtlSprite_SetAnimFromTable(&boss->base.base.sprite, 23, 1);
        BtlBoss16_EffRecover_CreateTask(&boss->base);
        gBoss16RecoveryTimer = func_ov024_020f3e68(&boss->base);
        if (boss->base.base.spriteIndex < 2) {
            BtlEnmAi_PlaySe(&boss->base.base, SEIDX_YASHIRO_BTL_FB04);
        }
    }
    if (boss->unk_20C == 20) {
        s32 delta2 = BtlHit_GetAttackInfo(296)->power;
        if (delta2 < 0) {
            delta2 = -delta2;
        }
        s16 delta = delta2;
        BtlMgr_AddUnitHp(0, &boss->base.base.actor, delta);
        BtlPop_Num_Spawn(0, delta, &boss->base.base.actor, 1);
    }
    if (SpriteMgr_IsAnimationFinished(&boss->base.base.sprite.sprite)) {
        func_ov024_020f4da4(boss, func_ov024_020f4e0c);
    } else {
        boss->unk_20C++;
    }
}

static void func_ov024_020f5390(BtlBoss16_UG* boss) {
    if (BtlEnmAi_UpdateLaunchLong(&boss->base.base, 9) == 0) {
        func_ov024_020f4da4(boss, func_ov024_020f4e0c);
    }
}

static void func_ov024_020f53bc(BtlBoss16_UG* boss) {
    if (BtlEnmAi_UpdateMainDefeat(&boss->base.base) == 0) {
        boss->unk_218 = 0;
    }
}

static void func_ov024_020f53d8(BtlBoss16_UG* boss) {
    if (BtlEnmAi_UpdateSpecialWait(&boss->base.base, 0, 0) == 0) {
        func_ov024_020f4da4(boss, func_ov024_020f4e0c);
    }
}

static s32 BtlBoss16_UG_Init(TaskPool* pool, Task* task, void* args) {
    u32           i;
    BtlBoss16_UG* boss = task->data;

    MI_CpuSet(boss, 0, sizeof(*boss));
    BtlEnmMgr_InitActor(&boss->base.base, args);
    BtlEnmAi_LoadMainSprite(&boss->base.base);
    BtlEnmAi_FacePlayer(&boss->base.base);
    BtlEnmMgr_LinkWithGroup(&boss->base, 56);
    BtlEnmMgr_LinkWithGroup(&boss->base, 58);
    if (boss->base.base.partner != NULL) {
        btlEnmAura_Spawn(&boss->base);
    }
    for (i = 0; i < 5; i++) {
        boss->shotTaskIds[i] = -1;
    }
    boss->unk_218 = 1;
    func_ov024_020f4da4(boss, func_ov024_020f4dcc);
    return 1;
}

static s32 BtlBoss16_UG_Update(TaskPool* pool, Task* task, void* args) {
    BtlBoss16_UG* boss = task->data;

    switch (BtlActor_PopPendingCommand(&boss->base.base.actor)) {
        default:
            break;
        case 1:
            if ((SndMgr_IsSEPlaying(SEIDX_YASHIRO_BTL_DMG01) == 0) && (SndMgr_IsSEPlaying(SEIDX_YASHIRO_BTL_DMG02) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_YASHIRO_BTL_DMG_L02) == 0) && (SndMgr_IsSEPlaying(SEIDX_YASHIRO_B_BTL_DMG01) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_YASHIRO_B_BTL_DMG02) == 0) && (SndMgr_IsSEPlaying(SEIDX_YASHIRO_B_BTL_DMG_L02) == 0))
            {
                if (boss->base.base.spriteIndex < 2) {
                    if (RNG_Next(2)) {
                        BtlEnmAi_PlaySe(&boss->base.base, SEIDX_YASHIRO_BTL_DMG01);
                    } else {
                        BtlEnmAi_PlaySe(&boss->base.base, SEIDX_YASHIRO_BTL_DMG02);
                    }
                } else if (RNG_Next(2)) {
                    BtlEnmAi_PlaySe(&boss->base.base, SEIDX_YASHIRO_B_BTL_DMG01);
                } else {
                    BtlEnmAi_PlaySe(&boss->base.base, SEIDX_YASHIRO_B_BTL_DMG02);
                }
            }
            if ((boss->unk_214 == func_ov024_020f4e0c) && (RNG_Next(3) == 0)) {
                func_ov024_020f4da4(boss, func_ov024_020f4fd8);
            }
            break;
        case 2:
            if ((SndMgr_IsSEPlaying(SEIDX_YASHIRO_BTL_DMG01) == 0) && (SndMgr_IsSEPlaying(SEIDX_YASHIRO_BTL_DMG02) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_YASHIRO_BTL_DMG_L02) == 0) && (SndMgr_IsSEPlaying(SEIDX_YASHIRO_B_BTL_DMG01) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_YASHIRO_B_BTL_DMG02) == 0) && (SndMgr_IsSEPlaying(SEIDX_YASHIRO_B_BTL_DMG_L02) == 0))
            {
                if (boss->base.base.spriteIndex < 2) {
                    BtlEnmAi_PlaySe(&boss->base.base, SEIDX_YASHIRO_BTL_DMG_L02);
                } else {
                    BtlEnmAi_PlaySe(&boss->base.base, SEIDX_YASHIRO_B_BTL_DMG_L02);
                }
            }
            if (boss->unk_214 == func_ov024_020f52a8) {
                if (boss->base.base.actor.hit.finisher) {
                    func_ov024_020f4da4(boss, func_ov024_020f5390);
                }
            } else {
                func_ov024_020f4da4(boss, func_ov024_020f5390);
            }
            break;
        case 3:
            BtlCollision_SetDisabled(&boss->base.base.collider, 1);
            func_ov024_020f4da4(boss, func_ov024_020f53bc);
            break;
        case 6:
            func_ov024_020f4da4(boss, func_ov024_020f53d8);
            break;
    }
    if (boss->unk_214 != NULL) {
        boss->unk_214(boss);
    }
    func_ov024_020f4d3c(boss);
    BtlEnmAi_UpdateMain(&boss->base.base);
    return boss->unk_218;
}

static s32 BtlBoss16_UG_Render(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_Render(task->data);
    return 1;
}

static s32 BtlBoss16_UG_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_ReleaseMain(task->data);
    return 1;
}

static s32 BtlBoss16_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlBoss16_UG_Init,
        .update     = BtlBoss16_UG_Update,
        .render     = BtlBoss16_UG_Render,
        .cleanup    = BtlBoss16_UG_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}
