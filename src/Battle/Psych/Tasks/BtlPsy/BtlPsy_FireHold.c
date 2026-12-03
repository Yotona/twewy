#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsy_FireHold {
    /* 0x00 */ s32               state; // 0 = ignite, 1 = held
    /* 0x04 */ BattlePsych*      effect;
    /* 0x08 */ BattleEnemyActor* unit;
    /* 0x0C */ s32               timer;
    /* 0x10 */ s32               particleTimer;
    /* 0x14 */ s32               holdTimer; // 0x3C while the actor stays held
    /* 0x18 */ s32               frames;
} BtlPsy_FireHold;                          // Size: 0x1C

/// Hold-type fire psych: the held actor is engulfed for as long as the touch
/// stays on it, then the effect switches to its release loop.

static const TaskHandle  Tsk_BtlPsy_FireHold;
static BattleEnemyActor* BtlPsy_FireHold_GetScribbledUnit(void);
static void              BtlPsy_FireHold_SpawnBurst(BattleEnemyActor* unit);
static void              BtlPsy_FireHold_SpawnFlame(BattleEnemyActor* unit);
static void              BtlPsy_FireHold_SpawnBurn(BattleEnemyActor* unit, s32 charged);

s32 BtlPsy_FireHold_Start(BattlePsychStart* context, BattlePsych* effect) {
    BattleEnemyActor* unit = BtlPsy_FireHold_GetScribbledUnit();

    if (unit == NULL) {
        return 0;
    }
    BattlePsychUnitArgs* arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_FireHold.taskName);
    arg->effect              = effect;
    arg->unit                = unit;
    context->handle          = &Tsk_BtlPsy_FireHold;
    context->arg             = arg;
    context->post            = NULL;
    return 1;
}

static s32 BtlPsy_FireHold_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsychUnitArgs* arg = args;
    BtlPsy_FireHold*     self;

    switch (stage) {
        default:
        case 0:
            self = task->data;
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect = arg->effect;
            self->unit   = arg->unit;
            BtlPsyUtil_SetCasting(1);
            self->state         = 0;
            self->timer         = 0;
            self->particleTimer = 0;
            self->frames        = 0;
            self->holdTimer     = 60;
            return 1;
        case 1: {
            BtlPsy_FireHold* self = task->data;
            if (BtlPsyUtil_ShouldStop(self->effect)) {
                return 0;
            }
            if (self->state == 1 && BtlPsyMgr_UseOnce(self->effect) == FALSE) {
                return 0;
            }
            if (self->unit != BtlPsy_FireHold_GetScribbledUnit()) {
                if (--self->holdTimer == 0) {
                    return 0;
                }
            } else {
                self->holdTimer = 60;
                self->frames++;
            }
            switch (self->state) {
                case 0:
                    if (self->timer == 0) {
                        self->timer = 20;
                        BtlPsy_FireHold_SpawnBurst(self->unit);
                        BtlPsy_FireHold_SpawnFlame(self->unit);
                        BtlSe_PlayAtMainX(172, self->unit->actor.position.x);
                    }
                    if (self->frames >= 15) {
                        self->frames        = 0;
                        self->timer         = 0;
                        self->particleTimer = 0;
                        self->state         = 1;
                    }
                    break;
                case 1:
                    if (self->timer == 0 && self->frames < 60) {
                        self->timer = 20;
                        BtlPsy_FireHold_SpawnFlame(self->unit);
                        BtlSe_PlayAtMainX(172, self->unit->actor.position.x);
                    }
                    if (self->particleTimer == 0) {
                        self->particleTimer = 20;
                        BtlPsy_FireHold_SpawnBurn(self->unit, self->effect->index == 2);
                        BtlSe_PlayAtMainX(144, self->unit->actor.position.x);
                    }
                    BtlPsyUtil_AttackUnit(&self->effect->streak, 360, self->unit, self->unit->actor.position.x, 0,
                                          self->effect->unk_08 >= 4 ? (u16)25 : (u16)0);
                    BtlPsyMgr_StartUseFlash(self->effect);
                    break;
            }
            BtlPsyUtil_FaceX(self->unit->actor.position.x);
            if (self->timer > 0) {
                self->timer--;
            }
            if (self->particleTimer > 0) {
                self->particleTimer--;
            }
            return 1;
        }
        case 2:
            return 1;
        case 3:
            BtlPsyUtil_SetCasting(0);
            return 1;
    }
}

/// The actor currently held by the touch, if it is a live enemy.
static BattleEnemyActor* BtlPsy_FireHold_GetScribbledUnit(void) {
    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_SCRIBBLE) == FALSE) {
        return NULL;
    }
    BattleEnemyActor* unit = (BattleEnemyActor*)BtlPsyUtil_GetTouch()->held;
    if (unit == NULL) {
        return NULL;
    }
    if (unit->actor.kind != ACTOR_KIND_ENEMY) {
        return NULL;
    }
    return unit;
}

static void BtlPsy_FireHold_SpawnBurst(BattleEnemyActor* unit) {
    BattlePsychAnimArgs args;

    CmnTsk_BtlPsy_Anm_Init(&args, unit->actor.position.x, unit->actor.position.y, unit->actor.position.z, 2, 194);
    CmnTsk_BtlPsy_Anm_SetSortKey(&args, 2);
    CmnTsk_BtlPsy_Anm_CreateTask(&args);
}

static void BtlPsy_FireHold_SpawnFlame(BattleEnemyActor* unit) {
    BattlePsychAnimArgs args;

    CmnTsk_BtlPsy_Anm_Init(&args, unit->actor.position.x, unit->actor.position.y, unit->actor.position.z, 2,
                           RNG_Next(2) + 195);
    CmnTsk_BtlPsy_Anm_SetSortKey(&args, 1);
    CmnTsk_BtlPsy_Anm_SetFade(&args, 0x1F000, -FX_Divide(0x1F000, 0x50000));
    CmnTsk_BtlPsy_Anm_CreateTask(&args);
}

static void BtlPsy_FireHold_SpawnBurn(BattleEnemyActor* unit, s32 charged) {
    BattlePsychAnimArgs args;
    s32                 kind = 197;

    if (charged) {
        kind = 198;
    }
    CmnTsk_BtlPsy_Anm_InitOnActor(&args, &unit->actor, 2, kind);
    CmnTsk_BtlPsy_Anm_SetSortKey(&args, 0);
    CmnTsk_BtlPsy_Anm_CreateTask(&args);
}

static const TaskHandle Tsk_BtlPsy_FireHold = {"Tsk_BtlPsy_FireHold", BtlPsy_FireHold_RunTask, sizeof(BtlPsy_FireHold)};
