#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackQueue.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyTrail.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

static s32 BtlPsy_Sword_Spin_Z_Init(TaskPool* pool, Task* task, void* args) {
    BattlePsychTrailTask* self = task->data;
    BattlePsych**         arg  = args;

    MI_CpuSet(self, 0, sizeof(*self));
    self->effect = *arg;
    BtlPsyTrail_Init(&self->trail);
    gBattle->psychCasting = 1;
    return 1;
}

static s32 BtlPsy_Sword_Spin_Z_Update(TaskPool* pool, Task* task, void* args) {
    BattlePsychTrailTask* self = task->data;

    if (BtlPsyUtil_ShouldStop(self->effect)) {
        return 0;
    }
    switch (BtlPsyTrail_Update(&self->trail)) {
        case 0:
            BtlPsyMgr_UseOnce(self->effect);
            BtlPsyMgr_StartUseFlash(self->effect);
            BtlAttackQueue_Push(self->effect, gBattle->player, 0);
            return 0;
        case 1:
            return 1;
        case 2:
            break;
    }
    return 0;
}

static s32 BtlPsy_Sword_Spin_Z_Render(TaskPool* pool, Task* task, void* args) {
    BattlePsychTrailTask* self = task->data;

    BtlPsyTrail_Render(&self->trail);
    return 1;
}

static s32 BtlPsy_Sword_Spin_Z_Release(TaskPool* pool, Task* task, void* args) {
    BattlePsychTrailTask* self = task->data;

    BtlPsyTrail_Release(&self->trail);
    gBattle->psychCasting = 0;
    return 1;
}

static s32              BtlPsy_Sword_Spin_Z_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);
static const TaskHandle Tsk_BtlPsy_Sword_Spin_Z = {"Tsk_BtlPsy_Sword_Spin_Z", BtlPsy_Sword_Spin_Z_RunTask,
                                                   sizeof(BattlePsychTrailTask)};

static s32 BtlPsy_Sword_Spin_Z_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlPsy_Sword_Spin_Z_Init,
        .update     = BtlPsy_Sword_Spin_Z_Update,
        .render     = BtlPsy_Sword_Spin_Z_Render,
        .cleanup    = BtlPsy_Sword_Spin_Z_Release,
    };

    return stages.iter[stage](pool, task, args);
}

s32 BtlPsy_Sword_Spin_Z_Start(BattlePsychStart* context, BattlePsych* effect) {
    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_DRAG) == FALSE) {
        return 0;
    }
    if (BtlTouch_IsTargetKind(BTL_TOUCH_TARGET_PLAYER)) {
        return 0;
    }
    BattlePsych** arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_Sword_Spin_Z.taskName);
    *arg              = effect;
    context->handle   = &Tsk_BtlPsy_Sword_Spin_Z;
    context->arg      = arg;
    context->post     = NULL;
    return 1;
}
