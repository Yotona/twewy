#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include <nitro/mi/cpumem.h>

static const TaskHandle Tsk_BtlPsy_RockBind;

s32 BtlPsy_RockBind_Start(BattlePsychStart* context, BattlePsych* effect) {
    BattleEnemyActor* unit = (BattleEnemyActor*)BtlTouch_GetTapped(ACTOR_KIND_ENEMY);

    if (unit == NULL) {
        return 0;
    }
    if (BtlPsyUtil_CanRelease(unit, 3)) {
        return 0;
    }
    BattlePsychUnitArgs* arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_RockBind.taskName);
    arg->effect              = effect;
    arg->unit                = unit;
    context->handle          = &Tsk_BtlPsy_RockBind;
    context->arg             = arg;
    context->post            = NULL;
    return 1;
}

// Nonmatching: the final conditional return moves are emitted in reverse order.
static s32 BtlPsy_RockBind_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsychUnitArgs*  arg = args;
    BattlePsychUnitTimer* self;

    switch (stage) {
        default:
        case 0:
            self = task->data;
            MI_CpuSet(self, 0, sizeof(*self));
            self->args.effect = arg->effect;
            self->args.unit   = arg->unit;
            self->timer       = 8;
            BtlPsyUtil_SetCasting(1);
            BtlPsy_ElementBind_CreateTask(self->args.effect, self->args.unit, 0, 394);
            return 1;
        case 1:
            self = task->data;
            if (--self->timer == 0) {
                return 0;
            }
            return BtlPsyUtil_ShouldStop(self->args.effect) ? 0 : 1;
        case 2:
            return 1;
        case 3:
            BtlPsyUtil_SetCasting(0);
            return 1;
    }
}

static const TaskHandle Tsk_BtlPsy_RockBind = {"Tsk_BtlPsy_RockBind", BtlPsy_RockBind_RunTask, sizeof(BattlePsychUnitTimer)};
