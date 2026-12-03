#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackQueue.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Psych/BtlMic.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsy_Sword_Spin_M {
    /* 0x00 */ BattlePsych* effect;
    /* 0x04 */ s16          timer;
    /* 0x06 */ s16          pad;
    /* 0x08 */ s32          active;
} BtlPsy_Sword_Spin_M; // Size: 0xC

static void BtlPsy_Sword_Spin_M_Strike(BtlPsy_Sword_Spin_M* self) {
    if (BtlMic_IsSoundDetected()) {
        BtlAttackQueue_Clear();
        BtlAttackQueue_Push(self->effect, gBattle->player, 0);
        self->timer = 8;
    }
    if (self->timer > 0) {
        self->timer--;
    }
    if (self->timer) {
        return;
    }
    BtlAttackQueue_Clear();
    self->active = 0;
}

static s32 BtlPsy_Sword_Spin_M_Init(TaskPool* pool, Task* task, void* args) {
    BtlPsy_Sword_Spin_M* self = task->data;
    BattlePsych**        arg  = args;

    MI_CpuSet(self, 0, sizeof(*self));
    gBattle->psychCasting = 1;
    self->effect          = *arg;
    self->timer           = 0;
    self->active          = 1;
    BtlAttackQueue_Push(self->effect, gBattle->player, 0);
    return 1;
}

static s32 BtlPsy_Sword_Spin_M_Update(TaskPool* pool, Task* task, void* args) {
    BtlPsy_Sword_Spin_M* self = task->data;

    if (gBattle->psychCasting == 0 || BtlPsyUtil_ShouldStop(self->effect)) {
        BtlAttackQueue_Clear();
        return 0;
    }
    BtlPsy_Sword_Spin_M_Strike(self);
    return self->active;
}

static s32 BtlPsy_Sword_Spin_M_Render(TaskPool* pool, Task* task, void* args) {
    return 1;
}

static s32 BtlPsy_Sword_Spin_M_Release(TaskPool* pool, Task* task, void* args) {
    return 1;
}

static s32              BtlPsy_Sword_Spin_M_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);
static const TaskHandle Tsk_BtlPsy_Sword_Spin_M = {"Tsk_BtlPsy_Sword_Spin_M", BtlPsy_Sword_Spin_M_RunTask,
                                                   sizeof(BtlPsy_Sword_Spin_M)};

static s32 BtlPsy_Sword_Spin_M_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlPsy_Sword_Spin_M_Init,
        .update     = BtlPsy_Sword_Spin_M_Update,
        .render     = BtlPsy_Sword_Spin_M_Render,
        .cleanup    = BtlPsy_Sword_Spin_M_Release,
    };

    return stages.iter[stage](pool, task, args);
}

s32 BtlPsy_Sword_Spin_M_Start(BattlePsychStart* context, BattlePsych* effect) {
    if (BtlMic_IsSoundDetected() == FALSE) {
        return 0;
    }
    BattlePsych** arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_Sword_Spin_M.taskName);
    *arg              = effect;
    context->handle   = &Tsk_BtlPsy_Sword_Spin_M;
    context->arg      = arg;
    context->post     = NULL;
    return 1;
}
