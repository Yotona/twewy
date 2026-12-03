#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlPlayerUtil.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include <nitro/mi/cpumem.h>

#include "SpriteMgr.h"

typedef struct BtlPsy_Invisble_D {
    /* 0x00 */ BattlePsych* effect;
    /* 0x04 */ BattleSprite sprite;
    /* 0x64 */ s32          x;
    /* 0x68 */ s32          y;
    /* 0x6C */ void (*update)(struct BtlPsy_Invisble_D*);
    /* 0x70 */ s16 state;
    /* 0x72 */ s16 timer;
    /* 0x74 */ s32 visible;
    /* 0x78 */ s32 active;
} BtlPsy_Invisble_D; // Size: 0x7C

static void BtlPsy_Invisble_D_Hide(BtlPsy_Invisble_D*);
static void BtlPsy_Invisble_D_Reappear(BtlPsy_Invisble_D*);
static s32  BtlPsy_Invisble_D_Init(TaskPool* pool, Task* task, void* args);
static s32  BtlPsy_Invisble_D_Update(TaskPool* pool, Task* task, void* args);
static s32  BtlPsy_Invisble_D_Render(TaskPool* pool, Task* task, void* args);
static s32  BtlPsy_Invisble_D_Release(TaskPool* pool, Task* task, void* args);
static s32  BtlPsy_Invisble_D_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle       Tsk_BtlPsy_Invisble_D      = {"Tsk_BtlPsy_Invisble_D", BtlPsy_Invisble_D_RunTask,
                                                            sizeof(BtlPsy_Invisble_D)};
static const BattleSpriteAnim BtlPsy_Invisble_D_Anims[2] = {
    {53, 55, 54, 0},
    {53, 55, 54, 1}
};

static void BtlPsy_Invisble_D_SetUpdate(BtlPsy_Invisble_D* self, void (*update)(BtlPsy_Invisble_D*)) {
    self->update = update;
    self->state  = 0;
    self->timer  = 0;
}

static void BtlPsy_Invisble_D_Vanish(BtlPsy_Invisble_D* self) {
    if (self->state == 0) {
        self->x = gBattle->player->position.x;
        self->y = gBattle->player->position.y;
        BtlSprite_SetAnim(&self->sprite, 0, 1);
        self->state++;
    }
    if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite) == 0) {
        return;
    }
    self->visible = 0;
    BtlPsy_Invisble_D_SetUpdate(self, BtlPsy_Invisble_D_Hide);
}

static void BtlPsy_Invisble_D_Hide(BtlPsy_Invisble_D* self) {
    BtlPsyMgr_StartUseFlash(self->effect);
    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_DRAG) && BtlPsyMgr_UseOnce(self->effect) &&
        BtlPsyUtil_ShouldStop(self->effect) == FALSE)
    {
        return;
    }
    gBattle->psychCasting = 0;
    self->visible         = 1;
    self->x               = gBattle->player->position.x;
    self->y               = gBattle->player->position.y;
    BtlPsy_Invisble_D_SetUpdate(self, BtlPsy_Invisble_D_Reappear);
}

static void BtlPsy_Invisble_D_Reappear(BtlPsy_Invisble_D* self) {
    if (self->state == 0) {
        BtlSprite_SetAnim(&self->sprite, 1, 1);
        self->state++;
    }
    if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
        self->active = 0;
    }
}

static s32 BtlPsy_Invisble_D_Init(TaskPool* pool, Task* task, void* args) {
    BtlPsy_Invisble_D* self = task->data;
    BattlePsych**      arg  = args;

    MI_CpuSet(self, 0, sizeof(*self));
    gBattle->psychCasting = 1;
    self->effect          = *arg;
    self->visible         = 1;
    self->active          = 1;
    BtlPsy_Invisble_D_SetUpdate(self, BtlPsy_Invisble_D_Vanish);
    BtlSprite_LoadFromTable(0, &self->sprite, &Iden_BtlEffect, BtlPsy_Invisble_D_Anims, 0, 1, 48);
    return 1;
}

static s32 BtlPsy_Invisble_D_Update(TaskPool* pool, Task* task, void* args) {
    BtlPsy_Invisble_D* self = task->data;

    if (self->update) {
        self->update(self);
    }
    BtlSprite_Update(&self->sprite);
    return self->active;
}

static s32 BtlPsy_Invisble_D_Render(TaskPool* pool, Task* task, void* args) {
    BtlPsy_Invisble_D* self = task->data;
    s16                x, y;

    if (self->visible) {
        x = BtlStage_ToScreenX(0, self->x);
        y = BtlStage_ToScreenY(0, self->y, 0);
        BtlSprite_SetPosition(&self->sprite, x, y);
        BtlSprite_SetSortKey(&self->sprite, 0x7FFFFFFE - self->y);
        BtlSprite_Render(&self->sprite);
    }
    return 1;
}

static s32 BtlPsy_Invisble_D_Release(TaskPool* pool, Task* task, void* args) {
    BtlPsy_Invisble_D* self = task->data;

    BtlSprite_Release(&self->sprite);
    return 1;
}

static s32 BtlPsy_Invisble_D_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlPsy_Invisble_D_Init,
        .update     = BtlPsy_Invisble_D_Update,
        .render     = BtlPsy_Invisble_D_Render,
        .cleanup    = BtlPsy_Invisble_D_Release,
    };

    return stages.iter[stage](pool, task, args);
}

s32 BtlPsy_Invisble_D_Start(BattlePsychStart* context, BattlePsych* effect) {
    if (gBattle->moveSpeed < 100) {
        return 0;
    }
    if (BtlPlayerUtil_IsLongPlayerDrag() == FALSE) {
        return 0;
    }
    BattlePsych** arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_Invisble_D.taskName);
    *arg              = effect;
    context->handle   = &Tsk_BtlPsy_Invisble_D;
    context->arg      = arg;
    context->post     = NULL;
    return 1;
}
