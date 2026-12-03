#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackQueue.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsy_Sword_Pierce_S {
    /* 0x00 */ BattlePsych* effect;
    /* 0x04 */ s32          unk_04;
    /* 0x08 */ void (*update)(struct BtlPsy_Sword_Pierce_S*);
    /* 0x0C */ s16 state;
    /* 0x0E */ s16 timer;
    /* 0x10 */ s32 active;
} BtlPsy_Sword_Pierce_S; // Size: 0x14

static s32 BtlPsy_Sword_Pierce_S_IsAcrossSlash(void) {
    s32     y, py, x, px, dx, dy;
    Battle* global;

    if (BtlTouch_SlashCrosses(gBattle->player) == 0) {
        return 0;
    }
    global = gBattle;
    y      = global->touchWork.startY;
    py     = global->touchWork.endY;
    x      = global->touchWork.startX;
    px     = global->touchWork.endX;
    dy     = y - py;
    if (dy < 0) {
        dy = -dy;
    }
    dx = x - px;
    if (dx < 0) {
        dx = -dx;
    }
    return dx > dy;
}

static s32 BtlPsy_Sword_Pierce_S_Init(TaskPool* pool, Task* task, void* args) {
    BtlPsy_Sword_Pierce_S* self = task->data;
    BattlePsych**          arg  = args;

    MI_CpuSet(self, 0, sizeof(*self));
    gBattle->psychFacingX = BtlStage_ToWorldX(0, gBattle->touchWork.endX);
    gBattle->psychCasting = 1;
    self->effect          = *arg;
    self->active          = 1;
    self->update          = NULL;
    self->state           = 0;
    self->timer           = 0;
    BtlAttackQueue_Push(self->effect, gBattle->player, gBattle->touchWork.angle);
    return 1;
}

static s32 BtlPsy_Sword_Pierce_S_Update(TaskPool* pool, Task* task, void* args) {
    BtlPsy_Sword_Pierce_S* self = task->data;

    if (gBattle->psychCasting == 0 || BtlPsyUtil_ShouldStop(self->effect)) {
        self->update = NULL;
        self->state  = 0;
        self->timer  = 0;
        self->active = 0;
    }
    if (self->update) {
        self->update(self);
    }
    return self->active;
}

static s32 BtlPsy_Sword_Pierce_S_Render(TaskPool* pool, Task* task, void* args) {
    return 1;
}

static s32 BtlPsy_Sword_Pierce_S_Release(TaskPool* pool, Task* task, void* args) {
    gBattle->psychCasting = 0;
    return 1;
}

static s32              BtlPsy_Sword_Pierce_S_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);
static const TaskHandle Tsk_BtlPsy_Sword_Pierce_S = {"Tsk_BtlPsy_Sword_Pierce_S", BtlPsy_Sword_Pierce_S_RunTask,
                                                     sizeof(BtlPsy_Sword_Pierce_S)};

static s32 BtlPsy_Sword_Pierce_S_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlPsy_Sword_Pierce_S_Init,
        .update     = BtlPsy_Sword_Pierce_S_Update,
        .render     = BtlPsy_Sword_Pierce_S_Render,
        .cleanup    = BtlPsy_Sword_Pierce_S_Release,
    };

    return stages.iter[stage](pool, task, args);
}

s32 BtlPsy_Sword_Pierce_S_Start(BattlePsychStart* context, BattlePsych* effect) {
    if (BtlPsy_Sword_Pierce_S_IsAcrossSlash() == 0) {
        return 0;
    }
    BattlePsych** arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_Sword_Pierce_S.taskName);
    *arg              = effect;
    context->handle   = &Tsk_BtlPsy_Sword_Pierce_S;
    context->arg      = arg;
    context->post     = NULL;
    return 1;
}
