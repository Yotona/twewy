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
#include <nitro/mi/cpumem.h>

static const TaskHandle  Tsk_BtlPsy_Psycho_S;
static BattleEnemyActor* BtlPsy_Psycho_S_GetSlashedUnit(s32 index);

s32 BtlPsy_Psycho_S_Start(BattlePsychStart* context, BattlePsych* effect) {
    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_SLASH) == FALSE) {
        return 0;
    }
    BattleEnemyActor* unit = BtlPsy_Psycho_S_GetSlashedUnit(effect->index);
    if (unit == NULL) {
        return 0;
    }
    BattlePsychUnitArgs* arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_Psycho_S.taskName);
    arg->effect              = effect;
    arg->unit                = unit;
    context->handle          = &Tsk_BtlPsy_Psycho_S;
    context->arg             = arg;
    context->post            = NULL;
    return 1;
}

static s32 BtlPsy_Psycho_S_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsychUnitArgs*  arg = args;
    BattlePsychUnitTimer* self;

    switch (stage) {
        default:
        case 0: {
            self               = task->data;
            BattleTouch* touch = BtlPsyUtil_GetTouch();
            MI_CpuSet(self, 0, sizeof(*self));
            self->args.effect = arg->effect;
            self->args.unit   = arg->unit;
            self->timer       = 8;
            BattlePsychAnimArgs effect;
            CmnTsk_BtlPsy_Anm_Init(&effect, self->args.unit->actor.position.x, self->args.unit->actor.position.y,
                                   self->args.unit->actor.position.z, 2, 171);
            CmnTsk_BtlPsy_Anm_CreateTask(&effect);
            BtlPsyUtil_SetCasting(1);
            BtlPsyMgr_UseOnce(self->args.effect);
            BtlPsyMgr_StartUseFlash(self->args.effect);
            BtlPsyUtil_Throw(self->args.unit, 5, 393, &self->args.effect->streak.args, touch->angle,
                             self->args.effect->params[0], self->args.effect->params[1]);
            BtlSe_PlayAtMainX(103, self->args.unit->actor.position.x);
            BtlPsyUtil_FaceX(self->args.unit->actor.position.x);
            return 1;
        }
        case 1:
            self = task->data;
            return --self->timer != 0;
        case 2:
            return 1;
        case 3:
            BtlPsyUtil_SetCasting(0);
            return 1;
    }
}

static BattleEnemyActor* BtlPsy_Psycho_S_GetSlashedUnit(s32 index) {
    BattleEnemyActor* secondary = NULL;
    BattleEnemyActor* primary   = (BattleEnemyActor*)BtlTouch_GetSlashed(ACTOR_KIND_OBJECT);

    if (primary && BtlPsyUtil_CanHold(primary, 5) == FALSE) {
        primary = NULL;
    }
    if (index == 2) {
        secondary = (BattleEnemyActor*)BtlTouch_GetSlashed(ACTOR_KIND_ENEMY);
        if (secondary && BtlPsyUtil_CanHold(secondary, 5) == FALSE) {
            secondary = NULL;
        }
    }
    if (primary) {
        return primary;
    }
    if (secondary) {
        return secondary;
    }
    return NULL;
}

static const TaskHandle Tsk_BtlPsy_Psycho_S = {"Tsk_BtlPsy_Psycho_S", BtlPsy_Psycho_S_RunTask, sizeof(BattlePsychUnitTimer)};
