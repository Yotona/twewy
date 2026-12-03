#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsy_Element_T_Args {
    /* 0x00 */ BattlePsych* effect;
    /* 0x04 */ s32          kind;
} BtlPsy_Element_T_Args; // Size: 0x8

typedef struct BtlPsy_Element_T {
    /* 0x00 */ BtlPsy_Element_T_Args args;
    /* 0x08 */ u8                    timer;
    /* 0x09 */ u8                    reserved[3];
} BtlPsy_Element_T; // Size: 0xC

static const TaskHandle Tsk_BtlPsy_Element_T;

s32 BtlPsy_Element_T_Start(BattlePsychStart* context, BattlePsych* effect) {
    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_TAP) == FALSE) {
        return 0;
    }
    BtlPsy_Element_T_Args* arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_Element_T.taskName);
    arg->effect                = effect;
    arg->kind                  = effect->index == 4 ? 3 : 2;
    context->handle            = &Tsk_BtlPsy_Element_T;
    context->arg               = arg;
    context->post              = NULL;
    return 1;
}

// Nonmatching: the final predicated return moves are emitted in reverse order.
static s32 BtlPsy_Element_T_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlPsy_Element_T_Args* arg = args;
    BtlPsy_Element_T*      self;

    switch (stage) {
        default:
        case 0: {
            self               = task->data;
            BattleTouch* touch = BtlPsyUtil_GetTouch();
            MI_CpuSet(self, 0, sizeof(*self));
            self->args.effect = arg->effect;
            self->args.kind   = arg->kind;
            self->timer       = 10;
            BtlPsyUtil_SetCasting(1);
            BattlePsych* effect = self->args.effect;
            SubTsk_BtlPsy_Element_CreateTask(effect, 0, self->args.kind, touch->x, touch->y, 0, 0, effect->params[1],
                                             effect->params[2]);
            BtlPsyUtil_FaceScreenX(touch->x);
            return 1;
        }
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

static const TaskHandle Tsk_BtlPsy_Element_T = {"Tsk_BtlPsy_Element_T", BtlPsy_Element_T_RunTask, sizeof(BtlPsy_Element_T)};
