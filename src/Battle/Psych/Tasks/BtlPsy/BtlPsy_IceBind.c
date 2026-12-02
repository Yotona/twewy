#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyIceBind {
    BattlePsychUnitArgs args;
    s32                 frames;
    s32                 particleTimer;
} BtlPsyIceBind; // Size: 0x10

static const TaskHandle Tsk_BtlPsy_IceBind;

s32 BtlPsy_IceBind_Start(BattlePsychStart* context, BattlePsych* effect) {
    BattleTouch* touch = BtlPsyUtil_GetTouch();

    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_DRAG) == FALSE) {
        return 0;
    }
    if (BtlTouch_IsTargetKind(BTL_TOUCH_TARGET_PLAYER)) {
        return 0;
    }
    BattleEnemyActor* unit = (BattleEnemyActor*)touch->held;
    if (unit == NULL || &unit->actor != touch->target || unit->actor.kind != ACTOR_KIND_ENEMY ||
        (unit->actor.flags & ACTOR_FLAG_INTANGIBLE))
    {
        return 0;
    }
    if (BtlPsyUtil_CanRelease(unit, 3)) {
        return 0;
    }
    BattlePsychUnitArgs* arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_IceBind.taskName);
    arg->effect              = effect;
    arg->unit                = unit;
    context->handle          = &Tsk_BtlPsy_IceBind;
    context->arg             = arg;
    context->post            = NULL;
    return 1;
}

static s32 BtlPsy_IceBind_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsychUnitArgs* arg = args;
    BtlPsyIceBind*       self;

    switch (stage) {
        default:
        case 0:
            self = task->data;
            MI_CpuSet(self, 0, sizeof(*self));
            self->args.effect   = arg->effect;
            self->args.unit     = arg->unit;
            self->frames        = 0;
            self->particleTimer = 0;
            BtlPsyUtil_SetCasting(1);
            return 1;
        case 1: {
            BtlPsyIceBind* self  = task->data;
            BattleTouch*   touch = BtlPsyUtil_GetTouch();
            BattleActor*   held  = touch->held;
            if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_DRAG) == FALSE) {
                return 0;
            }
            if (BtlPsyUtil_ShouldStop(self->args.effect)) {
                return 0;
            }
            if (held != &self->args.unit->actor) {
                return 0;
            }
            if (++self->frames == 30) {
                BtlPsy_ElementBind_CreateTask(self->args.effect, self->args.unit, 1, self->args.effect->index + 395);
                return 0;
            }
            if (self->particleTimer == 0) {
                s32 kind  = RNG_Next(3);
                s32 angle = RNG_Next(0x5000);
                SubTsk_BtlPsy_Snow_CreateTask(kind, touch->x, touch->y, angle + 0x1800, 0x1000);
                if (self->frames < 15) {
                    self->particleTimer = 1;
                } else if (self->frames < 21) {
                    self->particleTimer = 2;
                } else {
                    self->particleTimer = 3;
                }
            } else {
                self->particleTimer--;
            }
            BtlPsyUtil_FaceX(self->args.unit->actor.position.x);
            return 1;
        }
        case 2:
            return 1;
        case 3:
            BtlPsyUtil_SetCasting(0);
            return 1;
    }
}

static char             BtlPsy_IceBind_TaskName[20] = "Tsk_BtlPsy_IceBind";
static const TaskHandle Tsk_BtlPsy_IceBind          = {BtlPsy_IceBind_TaskName, BtlPsy_IceBind_RunTask, sizeof(BtlPsyIceBind)};
