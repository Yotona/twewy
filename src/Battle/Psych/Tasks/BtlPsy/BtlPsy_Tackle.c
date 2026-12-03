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

typedef struct BtlPsy_Tackle {
    /* 0x00 */ BattlePsych* effect;
    /* 0x04 */ s32          x;
    /* 0x08 */ s32          y;
    /* 0x0C */ void (*update)(struct BtlPsy_Tackle*);
    /* 0x10 */ s16 state;
    /* 0x12 */ s16 timer;
    /* 0x14 */ s32 active;
    /* 0x18 */ s32 handle;
} BtlPsy_Tackle; // Size: 0x1C

static void BtlPsy_Tackle_Follow(BtlPsy_Tackle*);

static void BtlPsy_Tackle_SetUpdate(BtlPsy_Tackle* self, void (*update)(BtlPsy_Tackle*)) {
    self->update = update;
    self->state  = 0;
    self->timer  = 0;
}

static void BtlPsy_Tackle_WaitCast(BtlPsy_Tackle* self) {
    if (gBattle->psychCasting == 0) {
        return;
    }
    self->handle = BtlPsy_DragAttack_Effect_CreateTask(self->effect);
    BtlPsy_Tackle_SetUpdate(self, BtlPsy_Tackle_Follow);
}

static void BtlPsy_Tackle_Follow(BtlPsy_Tackle* self) {
    BattleActor* actor;
#ifdef REGION_USA
    s32 x, y, oldX;
#endif
    u16 angle;

    if (gBattle->psychCasting == 0) {
        self->active = 0;
    }
    actor = gBattle->player;
#ifdef REGION_USA
    x    = actor->position.x;
    oldX = self->x;
    if (oldX == x && self->y == actor->position.y) {
        return;
    }
    y     = actor->position.y;
    angle = FX_Atan2Idx(y - self->y, actor->position.x - oldX);
#else
    // JP only follows diagonal movement: a purely horizontal or vertical step is skipped.
    if (self->x == actor->position.x || self->y == actor->position.y) {
        return;
    }
    angle = FX_Atan2Idx(actor->position.y - self->y, actor->position.x - self->x);
#endif
    BtlPsy_Blur_CreateTask();
    BtlPsy_DragAttack_Effect_SetAngle(self->handle, angle);
    self->x = gBattle->player->position.x;
    self->y = gBattle->player->position.y;
}

static s32 BtlPsy_Tackle_Init(TaskPool* pool, Task* task, void* args) {
    BtlPsy_Tackle* self = task->data;
    BattlePsych**  arg  = args;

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
    BtlPsy_Tackle* self = task->data;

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
    BtlPsy_Tackle* self = task->data;

    if (self->handle != -1) {
        BtlPsy_DragAttack_Effect_Finish(self->handle);
    }
    return 1;
}

static s32              BtlPsy_Tackle_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);
static const TaskHandle Tsk_BtlPsy_Tackle = {"Tsk_BtlPsy_Tackle", BtlPsy_Tackle_RunTask, sizeof(BtlPsy_Tackle)};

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
