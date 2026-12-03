#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackQueue.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsy_Sword_Slash_S_Args {
    /* 0x00 */ BattlePsych* effect;
    /* 0x04 */ void*        target;
    /* 0x08 */ u16          direction;
} BtlPsy_Sword_Slash_S_Args; // Size: 0xC

typedef struct BtlPsy_Sword_Slash_S {
    /* 0x00 */ BattlePsych* effect;
    /* 0x04 */ void*        target;
    /* 0x08 */ s16          state;
    /* 0x0A */ s16          timer;
    /* 0x0C */ void (*update)(struct BtlPsy_Sword_Slash_S*);
    /* 0x10 */ s32 active;
} BtlPsy_Sword_Slash_S; // Size: 0x14

static u16 BtlPsy_Sword_Slash_S_GetSlashDirection(void) {
    Battle* global = gBattle;
    s32     x      = global->touchWork.startX;
    s32     y      = global->touchWork.startY;
    s32     px     = global->touchWork.endX;
    s32     py     = global->touchWork.endY;
    s32     dy     = y - py;
    s32     dx;

    if (dy < 0) {
        dy = -dy;
    }
    dx = x - px;
    if (dx < 0) {
        dx = -dx;
    }
    if (dx > dy) {
        return x < px ? 1 : 2;
    }
    return y < py ? 0 : 3;
}

static void BtlPsy_Sword_Slash_S_Strike(BtlPsy_Sword_Slash_S* self) {
    void* target;

    if (BtlPsyMgr_IsLrModeActive(self->effect) == FALSE) {
        return;
    }
    if (BtlTouch_SlashCrosses(self->target)) {
        BtlAttackQueue_Push(self->effect, self->target, BtlPsy_Sword_Slash_S_GetSlashDirection());
        return;
    }
    target = BtlTouch_GetSlashed(ACTOR_KIND_ENEMY);
    if (target == NULL) {
        return;
    }
    BtlAttackQueue_Push(self->effect, self->target, BtlPsy_Sword_Slash_S_GetSlashDirection());
    // Retail launches this attack at the old target before saving the replacement.
    self->target = target;
}

static s32 BtlPsy_Sword_Slash_S_Init(TaskPool* pool, Task* task, void* args) {
    BtlPsy_Sword_Slash_S*      self = task->data;
    BtlPsy_Sword_Slash_S_Args* arg  = args;

    MI_CpuSet(self, 0, sizeof(*self));
    self->effect = arg->effect;
    self->target = arg->target;
    self->active = 1;
    self->update = BtlPsy_Sword_Slash_S_Strike;
    self->timer  = 0;
    self->state  = 0;
    BtlAttackQueue_Push(self->effect, self->target, arg->direction);
    gBattle->psychCasting = 1;
    return 1;
}

static s32 BtlPsy_Sword_Slash_S_Update(TaskPool* pool, Task* task, void* args) {
    BtlPsy_Sword_Slash_S* self = task->data;

    if (gBattle->psychCasting == 0 || BtlPsyUtil_ShouldStop(self->effect)) {
        self->update = NULL;
        self->timer  = 0;
        self->state  = 0;
        self->active = 0;
    }
    if (self->update) {
        self->update(self);
    }
    return self->active;
}

static s32 BtlPsy_Sword_Slash_S_Render(TaskPool* pool, Task* task, void* args) {
    return 1;
}

static s32 BtlPsy_Sword_Slash_S_Release(TaskPool* pool, Task* task, void* args) {
    gBattle->psychCasting = 0;
    BtlAttackQueue_Clear();
    return 1;
}

static s32              BtlPsy_Sword_Slash_S_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);
static const TaskHandle Tsk_BtlPsy_Sword_Slash_S = {"Tsk_BtlPsy_Sword_Slash_S", BtlPsy_Sword_Slash_S_RunTask,
                                                    sizeof(BtlPsy_Sword_Slash_S)};

static s32 BtlPsy_Sword_Slash_S_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlPsy_Sword_Slash_S_Init,
        .update     = BtlPsy_Sword_Slash_S_Update,
        .render     = BtlPsy_Sword_Slash_S_Render,
        .cleanup    = BtlPsy_Sword_Slash_S_Release,
    };

    return stages.iter[stage](pool, task, args);
}

s32 BtlPsy_Sword_Slash_S_Start(BattlePsychStart* context, BattlePsych* effect) {
    void* target = BtlTouch_GetSlashed(ACTOR_KIND_ENEMY);

    if (target == NULL) {
        return 0;
    }
    BtlPsy_Sword_Slash_S_Args* arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_Sword_Slash_S.taskName);
    arg->effect                    = effect;
    arg->target                    = target;
    arg->direction                 = BtlPsy_Sword_Slash_S_GetSlashDirection();
    context->handle                = &Tsk_BtlPsy_Sword_Slash_S;
    context->arg                   = arg;
    context->post                  = NULL;
    return 1;
}
