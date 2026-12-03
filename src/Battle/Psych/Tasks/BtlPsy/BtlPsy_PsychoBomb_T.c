#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include <nitro/mi/cpumem.h>

static const TaskHandle Tsk_BtlPsy_PsychoBomb_T;

s32 BtlPsy_PsychoBomb_T_Start(BattlePsychStart* context, BattlePsych* effect) {
    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_TAP) == FALSE) {
        return 0;
    }
    BattlePsych** arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_PsychoBomb_T.taskName);
    *arg              = effect;
    context->handle   = &Tsk_BtlPsy_PsychoBomb_T;
    context->arg      = arg;
    context->post     = NULL;
    return 1;
}

// Nonmatching: the final conditional return emits its two predicated moves in reverse order.
static s32 BtlPsy_PsychoBomb_T_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsych**     arg = args;
    BattlePsychTimer* self;

    switch (stage) {
        default:
        case 0: {
            self               = task->data;
            BattleTouch* touch = BtlPsyUtil_GetTouch();
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect = *arg;
            self->timer  = 8;
            BtlPsyUtil_SetCasting(1);
            s32 y = BtlStage_ToWorldY(0, touch->y, 0x1000);
            s32 x = BtlStage_ToWorldX(0, touch->x);
            SubTsk_BtlPsy_PsychoBomb_CreateTask(self->effect, x, y, 0x1000);
            BtlPsyUtil_FaceScreenX(touch->x);
            return 1;
        }
        case 1:
            self = task->data;
            if (--self->timer == 0) {
                return 0;
            }
            return BtlPsyUtil_ShouldStop(self->effect) ? 0 : 1;
        case 2:
            return 1;
        case 3:
            BtlPsyUtil_SetCasting(0);
            return 1;
    }
}

static const TaskHandle Tsk_BtlPsy_PsychoBomb_T = {"Tsk_BtlPsy_PsychoBomb_T", BtlPsy_PsychoBomb_T_RunTask,
                                                   sizeof(BattlePsychTimer)};
