#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyTrail.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include <nitro/mi/cpumem.h>

static const TaskHandle Tsk_BtlPsy_BlackHoll_Z;

s32 BtlPsy_BlackHoll_Z_Start(BattlePsychStart* context, BattlePsych* effect) {
    if (BtlPsyMgr_CountLive(22) || BtlPsyMgr_CountLive(21)) {
        return 0;
    }
    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_DRAG) == FALSE) {
        return 0;
    }
    if (BtlTouch_IsTargetKind(BTL_TOUCH_TARGET_PLAYER)) {
        return 0;
    }
    BattlePsych** arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_BlackHoll_Z.taskName);
    *arg              = effect;
    context->handle   = &Tsk_BtlPsy_BlackHoll_Z;
    context->arg      = arg;
    context->post     = NULL;
    return 1;
}

static s32 BtlPsy_BlackHoll_Z_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsych**         arg = args;
    BattlePsychTrailTask* self;

    switch (stage) {
        default:
        case 0:
            self = task->data;
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect = *arg;
            BtlPsyTrail_Init(&self->trail);
            BtlPsyUtil_SetCasting(1);
            BtlPsyUtil_KeepFacing();
            return 1;
        case 1: {
            BattlePsychTrailTask* self = task->data;
            if (BtlPsyUtil_ShouldStop(self->effect)) {
                return 0;
            }
            switch (BtlPsyTrail_Update(&self->trail)) {
                case 0:
                    SubTsk_BtlPsy_BlackHoll_CreateTask(self->effect, self->trail.pivotX, self->trail.pivotY, 1,
                                                       self->effect->params[1], self->effect->params[2],
                                                       self->effect->params[3], self->effect->params[0]);
                    return 0;
                case 1:
                    return 1;
                case 2:
                default:
                    return 0;
            }
        }
        case 2:
            self = task->data;
            BtlPsyTrail_Render(&self->trail);
            return 1;
        case 3:
            self = task->data;
            BtlPsyTrail_Release(&self->trail);
            BtlPsyUtil_SetCasting(0);
            return 1;
    }
}

static char             BtlPsy_BlackHoll_Z_TaskName[24] = "Tsk_BtlPsy_BlackHoll_Z";
static const TaskHandle Tsk_BtlPsy_BlackHoll_Z          = {BtlPsy_BlackHoll_Z_TaskName, BtlPsy_BlackHoll_Z_RunTask,
                                                           sizeof(BattlePsychTrailTask)};
