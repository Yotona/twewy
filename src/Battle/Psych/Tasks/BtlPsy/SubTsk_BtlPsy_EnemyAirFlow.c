#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "SpriteMgr.h"
#include <nitro/math.h>
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyEnemyAirFlowArgs {
    BattlePsych*      effect;
    BattleEnemyActor* unit;
    s32*              releaseFlag;
} BtlPsyEnemyAirFlowArgs; // Size: 0xC

typedef struct BtlPsyEnemyAirFlow {
    /* 0x00 */ s32               phase;
    /* 0x04 */ BattlePsych*      effect;
    /* 0x08 */ BattleEnemyActor* unit;
    /* 0x0C */ BattleSprite      sprite;
    /* 0x6C */ s32*              releaseFlag;
    /* 0x70 */ Vec               origin;
    /* 0x7C */ s32               radius;
    /* 0x80 */ s32               angle;
    /* 0x84 */ s32               zVelocity;
    /* 0x88 */ s32               landed;
    /* 0x8C */ s32               firstTick;
} BtlPsyEnemyAirFlow; // Size: 0x90

static const TaskHandle SubTsk_BtlPsy_EnemyAirFlow;
static s32              SubTsk_BtlPsy_EnemyAirFlow_Fall(BtlPsyEnemyAirFlow* self);
static s32              SubTsk_BtlPsy_EnemyAirFlow_Spin(BtlPsyEnemyAirFlow* self);

s32 SubTsk_BtlPsy_EnemyAirFlow_CreateTask(BattlePsych* effect, BattleEnemyActor* unit, s32* releaseFlag) {
    s32 allowed = BtlPsyUtil_CanHold(unit, 4);

    if (allowed == 0) {
        return allowed;
    }
    BtlPsyEnemyAirFlowArgs args;
    args.effect      = effect;
    args.unit        = unit;
    args.releaseFlag = releaseFlag;
    return BtlPsyUtil_CreateTask(&SubTsk_BtlPsy_EnemyAirFlow, &args);
}

static s32 SubTsk_BtlPsy_EnemyAirFlow_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlPsyEnemyAirFlowArgs* arg = args;
    BtlPsyEnemyAirFlow*     self;

    switch (stage) {
        default:
        case 0: {
            self = task->data;
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect           = arg->effect;
            self->unit             = arg->unit;
            self->releaseFlag      = arg->releaseFlag;
            self->phase            = 0;
            self->radius           = 0;
            self->angle            = 0;
            self->zVelocity        = -0x6000;
            self->landed           = 0;
            self->firstTick        = 1;
            BattleEnemyActor* unit = self->unit;
            self->origin.x         = unit->actor.position.x;
            self->origin.y         = unit->actor.position.y;
            self->origin.z         = unit->actor.position.z;
            BtlPsyUtil_Hold(unit, 4);
            BtlPsyAnim_Load(&self->sprite, 2, 1, 189, 0);
            BtlSe_PlayAtMainX(137, unit->actor.position.x);
            return 1;
        }
        case 1: {
            BtlPsyEnemyAirFlow* self   = task->data;
            BattleEnemyActor*   unit   = self->unit;
            s32                 result = 1;
            if (self->firstTick == 0 && BtlPsyUtil_CanRelease(unit, 4) == FALSE) {
                result = 0;
                goto done;
            }
            switch (self->phase) {
                case 0:
                    result = SubTsk_BtlPsy_EnemyAirFlow_Spin(self);
                    break;
                case 1:
                    result = SubTsk_BtlPsy_EnemyAirFlow_Fall(self);
                    break;
            }
            BtlSprite_Update(&self->sprite);
            self->firstTick = 0;
        done:
            return result;
        }
        case 2: {
            BtlPsyEnemyAirFlow* self = task->data;
            BattleEnemyActor*   unit = self->unit;
            if (self->phase == 0) {
                s32 y = BtlStage_ToScreenY(0, unit->actor.position.y, unit->actor.position.z);
                s32 x = BtlStage_ToScreenX(0, unit->actor.position.x);
                BtlSprite_SetPosition(&self->sprite, x, y);
                BtlSprite_SetSortKey(&self->sprite, unit->actor.position.y);
                BtlSprite_Render(&self->sprite);
            }
            return 1;
        }
        case 3: {
            self                   = task->data;
            BattleEnemyActor* unit = self->unit;
            BtlSprite_Release(&self->sprite);
            BtlPsyUtil_Release(unit, 4);
            return 1;
        }
    }
}

static s32 SubTsk_BtlPsy_EnemyAirFlow_Fall(BtlPsyEnemyAirFlow* self) {
    BattleEnemyActor* unit = self->unit;

    unit->actor.position.z += self->zVelocity;
    self->zVelocity += 0x6000;
    if (unit->actor.position.z < 0) {
        return 1;
    }
    unit->actor.position.z = 0;
    BattlePsychAnimArgs args;
    CmnTsk_BtlPsy_Anm_Init(&args, unit->actor.position.x, unit->actor.position.y, unit->actor.position.z, 2, 190);
    CmnTsk_BtlPsy_Anm_CreateTask(&args);
    BtlPsy_FldShake_CreateTask();
    BtlSe_PlayAtMainX(138, unit->actor.position.x);
    self->landed = 1;
    BtlPsyUtil_AttackUnit(&self->effect->streak, 358, unit, unit->actor.position.x, 0, 0);
    return 0;
}

static s32 SubTsk_BtlPsy_EnemyAirFlow_Spin(BtlPsyEnemyAirFlow* self) {
    s32 oldX, oldY, oldZ;

    BattleEnemyActor* unit = self->unit;
    s32               x    = BtlStage_ToScreenX(0, self->origin.x);
    if (x <= 128) {
        self->angle = (u16)(self->angle - 0x1000);
    } else {
        self->angle = (u16)(self->angle + 0x1000);
    }
    self->radius += 0x1000;
    if (self->radius > 0x10000) {
        self->radius = 0x10000;
    }
    oldX                   = unit->actor.position.x;
    oldY                   = unit->actor.position.y;
    oldZ                   = unit->actor.position.z;
    unit->actor.position.x = self->origin.x + FX_Mul(self->radius, COS2(FX_SinCosTable_, self->angle));
    unit->actor.position.y = self->origin.y + FX_Mul(self->radius, SIN2(FX_SinCosTable_, self->angle));
    unit->actor.position.z += self->zVelocity;
    x     = BtlStage_ToScreenX(0, unit->actor.position.x);
    s32 y = BtlStage_ToScreenY(0, unit->actor.position.y, unit->actor.position.z);
    if (BtlPsyUtil_IsOnScreen(x, y, 8) == FALSE) {
        unit->actor.position.x = oldX;
        unit->actor.position.y = oldY;
        unit->actor.position.z = oldZ;
    }
    if (*self->releaseFlag) {
        self->phase     = 1;
        self->zVelocity = 0;
    }
    return 1;
}

static char             SubTsk_BtlPsy_EnemyAirFlow_TaskName[28] = "SubTsk_BtlPsy_EnemyAirFlow";
static const TaskHandle SubTsk_BtlPsy_EnemyAirFlow = {SubTsk_BtlPsy_EnemyAirFlow_TaskName, SubTsk_BtlPsy_EnemyAirFlow_RunTask,
                                                      sizeof(BtlPsyEnemyAirFlow)};
