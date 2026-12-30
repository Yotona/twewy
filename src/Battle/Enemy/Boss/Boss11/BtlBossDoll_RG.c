#include "Battle/BattleRegion.h"
#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/Boss/Boss11.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BossExp1.h"
#include "Battle/Tasks/BtlEff.h"
#include "Engine/EasyTask.h"
#include "Engine/Resources/TexVram.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "FixedPoint.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlBossDollParams {
    BattleActor* owner;
    u16*         command;
} BtlBossDollParams;

static void func_ov023_020f37ec(BtlBossDoll_RG* rg);
static void func_ov023_020f3978(BtlBossDoll_RG* rg);
static void func_ov023_020f3a40(BtlBossDoll_RG* rg);
static void func_ov023_020f3b28(BtlBossDoll_RG* rg);
static void func_ov023_020f3c74(BtlBossDoll_RG* rg);
static void func_ov023_020f3e74(BtlBossDoll_RG* rg);
static void func_ov023_020f4164(BtlBossDoll_RG* rg);
static s32  BtlBossDoll_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlBossDoll_RG = {"Tsk_BtlBossDoll_RG", BtlBossDoll_RG_RunTask, sizeof(BtlBossDoll_RG)};

static const BattleSpriteAnim data_ov023_020f76b0[17] = {
    {24, 26, 25, 0},
    {27, 29, 28, 0},
    {27, 29, 28, 4},
    {27, 29, 28, 1},
    {27, 29, 28, 2},
    {27, 29, 28, 3},
    {33, 35, 34, 0},
    {33, 35, 34, 1},
    {33, 35, 34, 2},
    {39, 41, 40, 0},
    {39, 41, 40, 0},
    {45, 47, 46, 0},
    {45, 47, 46, 1},
    {45, 47, 46, 2},
    {45, 47, 46, 3},
    {45, 47, 46, 4},
    {45, 47, 46, 5},
};

static void func_ov023_020f34f0(BtlBossDoll_RG* rg, BtlBossDollRGCallback state) {
    rg->actor.zGravity = 0x400;
    rg->state          = state;
    rg->stateStep      = 0;
    rg->stateTimer     = 0;
}

static void func_ov023_020f3510(BtlBossDoll_RG* rg) {
    BattleActor* owner = rg->owner;

    if (rg->unk_160) {
        rg->actor.isFlipped = 0;
        rg->unk_148         = owner->position.x + I2F(16);
    } else {
        rg->actor.isFlipped = 1;
        rg->unk_148         = owner->position.x - I2F(16);
    }
}

static s32 func_ov023_020f3550(BtlBossDoll_RG* rg, s32 queued, s32 restart) {
    BattleActor* owner   = rg->owner;
    u16*         command = rg->command;
    u16          input   = *command;

    if (input) {
        s32 facingRight = 0;
        *command        = 0;
        if (owner->isFlipped == 0) {
            facingRight = 1;
        }
        rg->unk_160 = facingRight;
        rg->unk_15C = queued;
        if (restart) {
            rg->animSequence = 0;
        }
    }
    switch (input) {
        case 4:
            func_ov023_020f34f0(rg, func_ov023_020f37ec);
            return 1;
        case 5:
            func_ov023_020f34f0(rg, func_ov023_020f3978);
            return 1;
        case 1:
            rg->unk_158 = 0;
            func_ov023_020f34f0(rg, func_ov023_020f3a40);
            return 1;
        case 2:
            rg->unk_158 = 1;
            if (rg->unk_15C == 0) {
                func_ov023_020f34f0(rg, func_ov023_020f3a40);
            } else {
                func_ov023_020f34f0(rg, func_ov023_020f3e74);
            }
            return 1;
        case 8:
            func_ov023_020f34f0(rg, func_ov023_020f4164);
            return 1;
        default:
        case 0:
        case 3:
        case 6:
        case 7:
            return 0;
    }
}

static void func_ov023_020f3658(BtlBossDoll_RG* rg) {
    s32          targetPositionX;
    BattleActor* actor = gBattle->partner;
    s32          posX  = actor->position.x;

    if (rg->unk_160) {
        targetPositionX = posX + 0x10000;
    } else {
        targetPositionX = posX - 0x10000;
    }
    rg->targetPosition.x = targetPositionX;
    rg->targetPosition.y = actor->position.y;
    rg->targetPosition.z = actor->position.z - I2F(actor->centerHeight);
}

static s32 func_ov023_020f36a0(BtlBossDoll_RG* rg, const BattleAttackInfo* info, s32 offsetX, s32 offsetZ) {
    s32 hitX;

    if (rg->actor.isFlipped == 0) {
        hitX = (&rg->actor.position)->x - I2F(offsetX);
    } else {
        hitX = (&rg->actor.position)->x + I2F(offsetX);
    }
    if (BtlHit_AttackAt(info, &rg->actor.baseArgs, hitX, (&rg->actor.position)->y, (&rg->actor.position)->z + I2F(offsetZ)) ==
        1)
    {
        return 1;
    }
    return 0;
}

static void func_ov023_020f36e8(BtlBossDoll_RG* rg, s32 offsetX, s32 offsetZ) {
    s32 x;

    if (rg->actor.isFlipped == 0) {
        x = rg->actor.position.x - I2F(offsetX);
    } else {
        x = rg->actor.position.x + I2F(offsetX);
    }
    BtlEff_Splash_Spawn(1, x, rg->actor.position.y, rg->actor.position.z + I2F(offsetZ), 16, 0);
}

static void func_ov023_020f3734(BtlBossDoll_RG* rg) {
    BtlSprite_SetAnimFromTable(&rg->sprites[0], 0, 0);
    rg->actor.zVelocity = 0;
    rg->actor.zGravity  = 0;
    func_ov023_020f3550(rg, 0, 1);
}

static void func_ov023_020f3768(BtlBossDoll_RG* rg) {
    BtlSprite_SetAnimFromTable(&rg->sprites[0], 14, 0);
    rg->actor.zVelocity = 0;
    rg->actor.zGravity  = 0;
    s16 sin             = FX_SinIdx(rg->angle);
    rg->zOffset         = FX_Mul(sin, I2F(4));
    rg->angle += 0x200;
    func_ov023_020f3550(rg, 1, 1);
}

static void func_ov023_020f37ec(BtlBossDoll_RG* rg) {
    BattleActor* owner = rg->owner;

    switch (rg->stateStep) {
        case 0:
            if (rg->stateTimer == 0) {
                BtlSprite_SetAnimFromTable(&rg->sprites[0], 11, 1);
                rg->stateTimer++;
            }
            if (SpriteMgr_IsAnimationFinished(&rg->sprites[0].sprite)) {
                rg->stateStep++;
                rg->stateTimer = 0;
            }
            break;
        case 1:
            if (rg->stateTimer == 0) {
                BtlSprite_SetAnimFromTable(&rg->sprites[0], 12, 0);
                BtlActor_SetJumpDuration(&rg->actor, 58);
                rg->stateTimer = 29;
            }
            rg->stateTimer--;
            if ((rg->stateTimer <= 0) || (rg->actor.position.z <= owner->position.z - I2F(16))) {
                rg->stateStep++;
                rg->stateTimer = 0;
            }
            break;
        case 2:
            if (rg->stateTimer == 0) {
                BtlSprite_SetAnimFromTable(&rg->sprites[0], 14, 0);
                rg->actor.zVelocity = 0;
                rg->actor.zGravity  = 0;
                rg->stateTimer      = 4;
            }
            rg->stateTimer--;
            if (rg->stateTimer <= 0) {
                func_ov023_020f34f0(rg, func_ov023_020f3768);
            }
            break;
    }
    if (rg->stateStep == 2) {
        func_ov023_020f3550(rg, 1, 1);
    }
}

static void func_ov023_020f3978(BtlBossDoll_RG* rg) {
    switch (rg->stateStep) {
        case 0:
            if (rg->stateTimer == 0) {
                BtlSprite_SetAnimFromTable(&rg->sprites[0], 15, 0);
                rg->stateTimer++;
            }
            if (rg->actor.position.z >= 0) {
                rg->stateStep++;
                rg->stateTimer = 0;
            }
            break;
        case 1:
            if (rg->stateTimer == 0) {
                BtlSprite_SetAnimFromTable(&rg->sprites[0], 16, 1);
                rg->stateTimer++;
            }
            if (SpriteMgr_IsAnimationFinished(&rg->sprites[0].sprite)) {
                func_ov023_020f34f0(rg, func_ov023_020f3734);
            }
            break;
    }
}

static void func_ov023_020f3a40(BtlBossDoll_RG* rg) {
    rg->actor.zVelocity = 0;
    if (rg->stateTimer == 0) {
        BtlSprite_SetAnimFromTable(&rg->sprites[0], 1, 0);
        func_ov023_020f3510(rg);
        func_ov023_020f3658(rg);
        rg->stateTimer = 4;
    }
    if (rg->stateTimer > 0) {
        func_02026590(&rg->actor.position.x, rg->targetPosition.x, rg->stateTimer);
        func_02026590(&rg->actor.position.y, rg->targetPosition.y, rg->stateTimer);
        func_02026590(&rg->actor.position.z, rg->targetPosition.z, rg->stateTimer);
        rg->stateTimer--;
    }
    if (rg->stateTimer <= 0) {
        if (rg->unk_158) {
            func_ov023_020f34f0(rg, func_ov023_020f3c74);
        } else {
            func_ov023_020f34f0(rg, func_ov023_020f3b28);
        }
    }
}

static void func_ov023_020f3b28(BtlBossDoll_RG* rg) {
    s32          id;
    BattleActor* partner = gBattle->partner;

    rg->actor.zVelocity = 0;
    if (rg->stateStep == 0) {
        s32 animSequence = rg->animSequence % 3;
        BtlSprite_SetAnimFromTable(&rg->sprites[0], animSequence + 3, 1);
        BtlSprite_Restart(&rg->sprites[0]);
        BtlBossDoll_Eff_CreateTask(animSequence, rg);
        rg->animSequence++;
        rg->stateStep++;
    }
    if (rg->stateTimer == 10) {
        if (rg->unk_15C) {
            id = 305;
        } else {
            id = 303;
        }
        s32 hit = BtlHit_AttackActor(BtlHit_GetAttackInfo(id), &rg->actor.baseArgs, partner, rg->actor.position.x);
        if (hit == 1) {
            BtlSe_PlayAtSubX(SEIDX_SE_GIRL_BEAR_ATTACK, partner->position.x);
        }
        if (hit != 1) {
            *rg->command = 0;
        }
    }
    if ((rg->stateTimer < 10) || (func_ov023_020f3550(rg, rg->unk_15C, 0) == 0)) {
        rg->stateTimer++;
    }
}

static void func_ov023_020f3c74(BtlBossDoll_RG* rg) {
    BattleAttackInfo attack;
    BattleActor*     partner = gBattle->partner;

    if (rg->stateStep == 0) {
        rg->actor.zVelocity = 0;
    }
    switch (rg->stateStep) {
        case 0:
            if (rg->stateTimer == 0) {
                BtlSe_PlayAtSubX(SEIDX_SE_GIRL_BEAR_ATTACKSP, partner->position.x);
                BtlSprite_SetAnimFromTable(&rg->sprites[0], 6, 1);
                rg->animSequence = 0;
                rg->stateTimer++;
            }
            if (SpriteMgr_IsAnimationFinished(&rg->sprites[0].sprite)) {
                rg->stateStep++;
                rg->stateTimer = 0;
            }
            break;
        case 1:
            if (rg->stateTimer == 0) {
                BtlSprite_SetAnimFromTable(&rg->sprites[0], 7, 1);
                BtlBossDoll_Eff_CreateTask(3, rg);
                rg->actor.zGravity = 0x400;
                BtlActor_SetJumpDuration(&rg->actor, 46);
                rg->stateTimer++;
            }
            attack = *BtlHit_GetAttackInfo(304);
            if (func_ov023_020f36a0(rg, &attack, 8, 0)) {
                if (rg->animSequence == 0) {
                    func_ov023_020f36e8(rg, 8, 0);
                }
                rg->animSequence++;
            }
            if (rg->actor.zVelocity >= 0) {
                rg->stateStep++;
                rg->stateTimer = 0;
            }
            break;
        case 2:
            if (rg->stateTimer == 0) {
                BtlSprite_SetAnimFromTable(&rg->sprites[0], 8, 1);
                rg->stateTimer++;
            }
            if (rg->actor.position.z >= 0) {
                func_ov023_020f34f0(rg, func_ov023_020f4164);
            }
            break;
    }
}

static void func_ov023_020f3e74(BtlBossDoll_RG* rg) {
    s32          stageWidth;
    BattleActor* owner = rg->owner;

    switch (rg->stateStep) {
        case 0:
            if (rg->stateTimer == 0) {
                BtlSprite_SetAnimFromTable(&rg->sprites[0], 2, 0);
                rg->targetPosition.x = owner->position.x;
                rg->targetPosition.y = rg->actor.position.y;
                rg->targetPosition.z = rg->actor.position.z;
                rg->animSequence     = 0;
                rg->stateTimer       = 16;
            }
            if (rg->stateTimer > 0) {
                func_020265d4(&rg->actor.position.x, rg->targetPosition.x, rg->stateTimer);
                func_020265d4(&rg->actor.position.y, rg->targetPosition.y, rg->stateTimer);
                func_02026590(&rg->actor.position.z, rg->targetPosition.z, rg->stateTimer);
                rg->stateTimer--;
            }
            if (rg->stateTimer <= 0) {
                rg->stateStep++;
                rg->stateTimer = 0;
            }
            rg->actor.zVelocity = 0;
            break;
        case 1:
            if (rg->stateTimer == 0) {
                BtlSe_PlayAtSubX(SEIDX_SE_GIRL_AIRATTACK, rg->actor.position.x);
                BtlSprite_SetAnimFromTable(&rg->sprites[0], 9, 1);
                BtlBossDoll_Eff_CreateTask(4, rg);
                if (rg->actor.isFlipped == 0) {
                    stageWidth = -0x20000;
                } else {
                    stageWidth = gBattle->stages[1].width + I2F(32);
                }
                rg->targetPosition.x = stageWidth;
                rg->stateTimer       = 16;
            }
            if (rg->stateTimer > 0) {
                func_02026590(&rg->actor.position.x, rg->targetPosition.x, rg->stateTimer);
                rg->stateTimer--;
            }
            if (BtlHit_AttackAt(BtlHit_GetAttackInfo(306), &rg->actor.baseArgs, rg->actor.position.x, rg->actor.position.y,
                                rg->actor.position.z - I2F(24)) == 1)
            {
                BtlSe_PlayAtSubX(SEIDX_SE_GIRL_AIRATTACK_HIT, rg->actor.position.x);
                if (rg->animSequence == 0) {
                    func_ov023_020f36e8(rg, 24, -8);
                }
                rg->animSequence++;
            }
            if (rg->stateTimer <= 0) {
                rg->stateStep++;
                rg->stateTimer = 0;
            }
            rg->actor.zVelocity = 0;
            break;
        case 2:
            if (rg->stateTimer == 0) {
                BtlSprite_SetAnimFromTable(&rg->sprites[0], 2, 0);
                if (rg->actor.isFlipped == 0) {
                    rg->targetPosition.x += I2F(40);
                } else {
                    rg->targetPosition.x -= I2F(40);
                }
                BtlActor_SetJumpDuration(&rg->actor, 16);
                rg->stateTimer = 16;
            }
            if (rg->stateTimer > 0) {
                func_020265d4(&rg->actor.position.x, rg->targetPosition.x, rg->stateTimer);
                rg->stateTimer--;
            }
            if (rg->stateTimer <= 0) {
                func_ov023_020f34f0(rg, func_ov023_020f4164);
            }
            break;
    }
}

static void func_ov023_020f4164(BtlBossDoll_RG* rg) {
    BattleActor* owner = rg->owner;

    if ((rg->stateStep == 0) && (rg->stateTimer == 0) && (rg->actor.position.x == rg->unk_148) &&
        (rg->actor.position.y == rg->unk_14C))
    {
        if (rg->actor.position.z >= 0) {
            func_ov023_020f34f0(rg, func_ov023_020f3734);
            return;
        }
        func_ov023_020f34f0(rg, func_ov023_020f3768);
        return;
    }
    switch (rg->stateStep) {
        case 0:
            if (rg->stateTimer == 0) {
                BtlSprite_SetAnimFromTable(&rg->sprites[0], 2, 1);
                rg->actor.zGravity = 0x2800;
                BtlActor_SetJumpDuration(&rg->actor, 12);
                rg->zOffset          = rg->actor.position.z;
                rg->actor.position.z = 0;
                rg->stateTimer       = 12;
                rg->unk_150          = owner->position.z;
                if (owner->position.z < 0) {
                    rg->unk_150 -= 0x10000;
                }
            }
            if (rg->stateTimer > 0) {
                func_02026590(&rg->actor.position.x, rg->unk_148, rg->stateTimer);
                func_02026590(&rg->actor.position.y, rg->unk_14C, rg->stateTimer);
                func_02026590(&rg->actor.position.z, rg->unk_150, rg->stateTimer);
                func_02026590(&rg->zOffset, 0, rg->stateTimer);
                rg->stateTimer--;
            }
            if (rg->stateTimer <= 0) {
                if (rg->unk_150 < 0) {
                    func_ov023_020f34f0(rg, func_ov023_020f3768);
                    rg->actor.zVelocity = 0;
                    rg->actor.zGravity  = 0;
                } else {
                    rg->stateStep++;
                    rg->stateTimer = 0;
                }
            }
            break;
        case 1:
            if (rg->actor.position.z >= 0) {
                func_ov023_020f34f0(rg, func_ov023_020f3734);
            }
            break;
    }
}

static s32 BtlBossDoll_RG_Init(TaskPool* pool, Task* task, void* args) {
    BtlBossDollParams* params  = args;
    BtlBossDoll_RG*    rg      = task->data;
    BattleActor*       owner   = params->owner;
    BattleActor*       partner = gBattle->partner;

    MI_CpuSet(rg, 0, sizeof(*rg));
    BtlActor_Init(&rg->actor, 1);
    rg->owner            = params->owner;
    rg->command          = params->command;
    rg->actor.position.x = owner->position.x - I2F(8);
    rg->actor.position.y = owner->position.y + I2F(8);
    rg->actor.position.z = 0;
    rg->actor.zGravity   = 0x400;
    s32 posX             = partner->position.x;
    if (rg->actor.position.x > posX) {
        rg->actor.isFlipped = 0;
    }
    if (rg->actor.position.x < posX) {
        rg->actor.isFlipped = 1;
    }
    BtlSprite_LoadFromTable(1, &rg->sprites[0], &data_ov023_020f776c, data_ov023_020f76b0, 0, 48, 20);
    BtlHit_LoadSparkForActor(1, &rg->sprites[1], &rg->actor);
    rg->unk_148      = rg->actor.position.x;
    rg->unk_14C      = rg->actor.position.y;
    rg->zOffset      = 0;
    rg->unk_144      = 0;
    rg->unk_160      = 1;
    rg->animSequence = 0;
    rg->unk_158      = 0;
    rg->unk_15C      = 0;
    func_ov023_020f34f0(rg, func_ov023_020f3734);
    return 1;
}

static s32 BtlBossDoll_RG_Update(TaskPool* pool, Task* task, void* args) {
    BtlBossDoll_RG* rg = task->data;

    if (BossExp1_IsRunning()) {
        return 0;
    }
    if (data_ov023_020f7c60) {
        return 1;
    }
    if (rg->state != NULL) {
        rg->state(rg);
    }
    BtlActor_UpdatePhysics(&rg->actor);
    BtlSprite_Update(&rg->sprites[0]);
    BtlSprite_Update(&rg->sprites[1]);
    return 1;
}

static s32 BtlBossDoll_RG_Render(TaskPool* pool, Task* task, void* args) {
    BtlBossDoll_RG* rg = task->data;

    if (gBattle->flags & BATTLE_FLAG_FEAT) {
        return 1;
    }
    rg->actor.position.z += rg->zOffset;
    BtlActor_Render(&rg->actor, &rg->sprites[0]);
    BtlHit_DrawSparkOnActor(&rg->sprites[1], &rg->actor);
    rg->actor.position.z -= rg->zOffset;
    return 1;
}

static s32 BtlBossDoll_RG_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlBossDoll_RG* rg = task->data;

    BtlSprite_Release(&rg->sprites[0]);
    BtlSprite_Release(&rg->sprites[1]);
    return 1;
}

static s32 BtlBossDoll_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlBossDoll_RG_Init,
        .update     = BtlBossDoll_RG_Update,
        .render     = BtlBossDoll_RG_Render,
        .cleanup    = BtlBossDoll_RG_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}

s32 BtlBossDoll_RG_CreateTask(BtlBossPlayer01_RG* rg, u16* command) {
    BtlBossDollParams params;

    params.owner   = &rg->base.actor;
    params.command = command;
    return EasyTask_CreateTask(BtlEnmMgr_GetActorPool(&rg->base), &Tsk_BtlBossDoll_RG, NULL, 0, NULL, &params);
}
