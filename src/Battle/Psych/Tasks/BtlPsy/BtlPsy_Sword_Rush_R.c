#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackQueue.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyRushArgs {
    BattlePsych* effect;
    void*        target;
} BtlPsyRushArgs;

typedef struct BtlPsyRush {
    BattlePsych* effect;
    void*        target;
    s16          count;
    s16          unk_0A[4];
    s16          timer;
    s32          active;
} BtlPsyRush;

static void BtlPsy_Sword_Rush_R_Strike(BtlPsyRush* self) {
    if (self->timer == 0) {
        if (self->count >= 9) {
            BtlAttackQueue_Clear();
            BtlAttackQueue_Push(self->effect, self->target, 1);
            self->active = 0;
            return;
        }
        BtlAttackQueue_Clear();
        BtlAttackQueue_Push(self->effect, self->target, 0);
        self->count++;
        self->timer = 15;
    }
    self->timer--;
    if (gBattle->touchWork.tapCount) {
        return;
    }
    BtlAttackQueue_Clear();
}

static s32 BtlPsy_Sword_Rush_R_Init(TaskPool* pool, Task* task, void* args) {
    BtlPsyRush*     self = task->data;
    BtlPsyRushArgs* arg  = args;

    MI_CpuSet(self, 0, sizeof(*self));
    gBattle->psychCasting = 1;
    self->effect          = arg->effect;
    self->target          = arg->target;
    self->count           = 0;
    self->active          = 1;
    return 1;
}

static s32 BtlPsy_Sword_Rush_R_Update(TaskPool* pool, Task* task, void* args) {
    BtlPsyRush* self = task->data;

    if (gBattle->psychCasting == 0 || BtlPsyUtil_ShouldStop(self->effect)) {
        BtlAttackQueue_Clear();
        return 0;
    }
    BtlPsy_Sword_Rush_R_Strike(self);
    return self->active;
}

static s32 BtlPsy_Sword_Rush_R_Render(TaskPool* pool, Task* task, void* args) {
    return 1;
}

static s32 BtlPsy_Sword_Rush_R_Release(TaskPool* pool, Task* task, void* args) {
    return 1;
}

static s32              BtlPsy_Sword_Rush_R_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);
static const TaskHandle Tsk_BtlPsy_Sword_Rush_R = {"Tsk_BtlPsy_Sword_Rush_R", BtlPsy_Sword_Rush_R_RunTask, 0x18};

static s32 BtlPsy_Sword_Rush_R_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlPsy_Sword_Rush_R_Init,
        .update     = BtlPsy_Sword_Rush_R_Update,
        .render     = BtlPsy_Sword_Rush_R_Render,
        .cleanup    = BtlPsy_Sword_Rush_R_Release,
    };

    return stages.iter[stage](pool, task, args);
}

s32 BtlPsy_Sword_Rush_R_Start(BattlePsychStart* context, BattlePsych* effect) {
    void* target = BtlTouch_GetRapidTapped(ACTOR_KIND_ENEMY);

    if (target == NULL) {
        return 0;
    }
    BtlPsyRushArgs* arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_Sword_Rush_R.taskName);
    arg->effect         = effect;
    arg->target         = target;
    context->handle     = &Tsk_BtlPsy_Sword_Rush_R;
    context->arg        = arg;
    context->post       = NULL;
    return 1;
}
