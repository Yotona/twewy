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

typedef struct BtlPsy_Sword_Rush_R_Args {
    /* 0x00 */ BattlePsych* effect;
    /* 0x04 */ void*        target;
} BtlPsy_Sword_Rush_R_Args; // Size: 0x8

typedef struct BtlPsy_Sword_Rush_R {
    /* 0x00 */ BattlePsych* effect;
    /* 0x04 */ void*        target;
    /* 0x08 */ s16          count;
    /* 0x0A */ s16          unk_0A[4];
    /* 0x12 */ s16          timer;
    /* 0x14 */ s32          active;
} BtlPsy_Sword_Rush_R; // Size: 0x18

static void BtlPsy_Sword_Rush_R_Strike(BtlPsy_Sword_Rush_R* self) {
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
    BtlPsy_Sword_Rush_R*      self = task->data;
    BtlPsy_Sword_Rush_R_Args* arg  = args;

    MI_CpuSet(self, 0, sizeof(*self));
    gBattle->psychCasting = 1;
    self->effect          = arg->effect;
    self->target          = arg->target;
    self->count           = 0;
    self->active          = 1;
    return 1;
}

static s32 BtlPsy_Sword_Rush_R_Update(TaskPool* pool, Task* task, void* args) {
    BtlPsy_Sword_Rush_R* self = task->data;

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
static const TaskHandle Tsk_BtlPsy_Sword_Rush_R = {"Tsk_BtlPsy_Sword_Rush_R", BtlPsy_Sword_Rush_R_RunTask,
                                                   sizeof(BtlPsy_Sword_Rush_R)};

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
    BtlPsy_Sword_Rush_R_Args* arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_Sword_Rush_R.taskName);
    arg->effect                   = effect;
    arg->target                   = target;
    context->handle               = &Tsk_BtlPsy_Sword_Rush_R;
    context->arg                  = arg;
    context->post                 = NULL;
    return 1;
}
