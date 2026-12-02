#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlPlayerUtil.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyTackle {
    BattlePsych* effect;
    s32          x;
    s32          y;
    void (*update)(struct BtlPsyTackle*);
    s16 state;
    s16 timer;
    s32 active;
    s32 handle;
} BtlPsyTackle;

static void BtlPsy_Tackle_Follow(BtlPsyTackle*);

static void BtlPsy_Tackle_SetUpdate(BtlPsyTackle* self, void (*update)(BtlPsyTackle*)) {
    self->update = update;
    self->state  = 0;
    self->timer  = 0;
}

static void BtlPsy_Tackle_WaitCast(BtlPsyTackle* self) {
    if (gBattle->psychCasting == 0) {
        return;
    }
    self->handle = BtlPsy_DragAttack_Effect_CreateTask(self->effect);
    BtlPsy_Tackle_SetUpdate(self, BtlPsy_Tackle_Follow);
}

static void BtlPsy_Tackle_Follow(BtlPsyTackle* self) {
    BattleActor* actor;
    s32          x, y, oldX;
    u16          angle;

    if (gBattle->psychCasting == 0) {
        self->active = 0;
    }
    actor = gBattle->player;
    x     = actor->position.x;
    oldX  = self->x;
    if (oldX == x && self->y == actor->position.y) {
        return;
    }
    y     = actor->position.y;
    angle = FX_Atan2Idx(y - self->y, actor->position.x - oldX);
    BtlPsy_Blur_CreateTask();
    BtlPsy_DragAttack_Effect_SetAngle(self->handle, angle);
    self->x = gBattle->player->position.x;
    self->y = gBattle->player->position.y;
}

static s32 BtlPsy_Tackle_Init(TaskPool* pool, Task* task, void* args) {
    BtlPsyTackle* self = task->data;
    BattlePsych** arg  = args;

    MI_CpuSet(self, 0, sizeof(*self));
    self->effect = *arg;
    self->x      = gBattle->player->position.x;
    self->y      = gBattle->player->position.y;
    BtlPsy_Tackle_SetUpdate(self, BtlPsy_Tackle_WaitCast);
    self->active = 1;
    self->handle = -1;
    return 1;
}

static s32 BtlPsy_Tackle_Update(TaskPool* pool, Task* task, void* args) {
    BtlPsyTackle* self = task->data;

    if (BtlPsyUtil_ShouldStop(self->effect) || BtlPsyMgr_UseOnce(self->effect) == FALSE) {
        return 0;
    }
    if (self->update) {
        self->update(self);
    }
    return self->active;
}

static s32 BtlPsy_Tackle_Render(TaskPool* pool, Task* task, void* args) {
    return 1;
}

static s32 BtlPsy_Tackle_Release(TaskPool* pool, Task* task, void* args) {
    BtlPsyTackle* self = task->data;

    if (self->handle != -1) {
        BtlPsy_DragAttack_Effect_Finish(self->handle);
    }
    return 1;
}

static s32              BtlPsy_Tackle_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);
static char             BtlPsy_Tackle_TaskName[20] = "Tsk_BtlPsy_Tackle";
static const TaskHandle Tsk_BtlPsy_Tackle          = {BtlPsy_Tackle_TaskName, BtlPsy_Tackle_RunTask, 28};

static s32 BtlPsy_Tackle_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlPsy_Tackle_Init,
        .update     = BtlPsy_Tackle_Update,
        .render     = BtlPsy_Tackle_Render,
        .cleanup    = BtlPsy_Tackle_Release,
    };

    return stages.iter[stage](pool, task, args);
}

s32 BtlPsy_Tackle_Start(BattlePsychStart* context, BattlePsych* effect) {
    if (BtlPlayerUtil_IsLongPlayerDrag() == FALSE) {
        return 0;
    }
    BattlePsych** arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_Tackle.taskName);
    *arg              = effect;
    context->handle   = &Tsk_BtlPsy_Tackle;
    context->arg      = arg;
    context->post     = NULL;
    return 1;
}

s32 BtlPsy_Tackle_StartAlt(BattlePsychStart* context, BattlePsych* effect) {
    if (BtlPlayerUtil_IsLongPlayerDrag() == FALSE) {
        return 0;
    }
    BattlePsych** arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_Tackle.taskName);
    *arg              = effect;
    context->handle   = &Tsk_BtlPsy_Tackle;
    context->arg      = arg;
    context->post     = NULL;
    return 1;
}
