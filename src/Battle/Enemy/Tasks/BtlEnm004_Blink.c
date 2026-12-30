#include "Battle/Enemy/Tasks/BtlEnm004_Blink.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include <nitro/mi/cpumem.h>

// The blink streak of enemy 4 (`Task_BtlEnm004_Blink`): a sprite that slides along `dir` in `count` steps, from the
// owner's position forwards, or backwards from the far end when `reverse` is set.

/// The task parameter: the owner, the direction of the streak, its length in steps and whether it runs backwards.
typedef struct BtlEnm004BlinkArgs {
    /* 0x0 */ BattleNoiseActor* owner;
    /* 0x4 */ Vec*              dir;
    /* 0x8 */ s16               count;
    /* 0xA */ u16               reserved0A;
    /* 0xC */ s32               reverse;
} BtlEnm004BlinkArgs; // Size: 0x10

typedef struct BtlEnm004Blink {
    /* 0x00 */ BattleSprite      sprite; // the streak
    /* 0x60 */ BattleSprite      glow;
    /* 0xC0 */ BattleNoiseActor* owner;
    /* 0xC4 */ s32               reverse;
    /* 0xC8 */ Vec               position;
    /* 0xD4 */ Vec               dir;
    /* 0xE0 */ Vec               step; // `dir` normalised and scaled to one step
    /* 0xEC */ s16               frame;
    /* 0xEE */ s16               count;
} BtlEnm004Blink;                                 // Size: 0xF0

extern const BinIdentifier data_ov009_021232d8[]; // sprite pages of the group 4 owners
extern const BinIdentifier data_ov018_020fec90[]; // sprite pages of the group 0x20 owners

static s32 BtlEnm004_Blink_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Task_BtlEnm004_Blink = {"Task_BtlEnm004_Blink", BtlEnm004_Blink_RunTask, sizeof(BtlEnm004Blink)};

/// Writes `src` scaled by `scale` to `dst`.
static void func_ov003_020cac84(s32 scale, Vec* src, Vec* dst) {
    Vec zero;

    zero.x = 0;
    zero.y = 0;
    zero.z = 0;
    Vec_MultAdd(scale, src, &zero, dst);
}

static s32 BtlEnm004_Blink_Init(TaskPool* pool, Task* task, void* args) {
    BtlEnm004Blink*     self  = task->data;
    BtlEnm004BlinkArgs* spawn = args;
    BattleNoiseActor*   owner = spawn->owner;
    Vec                 offset;

    MI_CpuSet(self, 0, sizeof(*self));
    self->owner      = spawn->owner;
    self->dir        = *spawn->dir;
    self->count      = spawn->count;
    self->reverse    = spawn->reverse;
    self->position.x = owner->base.actor.position.x;
    self->position.y = owner->base.actor.position.y - 0x1000;
    self->position.z = owner->base.actor.position.z;
    if (owner->base.group == 4) {
        BtlSprite_LoadDirect(owner->base.sprite.sprite.bits_0_1, &self->sprite, &data_ov009_021232d8[owner->base.spriteIndex],
                             7, 9, 8, 13, 0);
    }
    if (owner->base.group == 32) {
        BtlSprite_LoadDirect(owner->base.sprite.sprite.bits_0_1, &self->sprite, &data_ov018_020fec90[owner->base.spriteIndex],
                             13, 15, 14, 19, 0);
    }
    BtlSprite_SetFlip(&self->sprite, owner->base.sprite.flags & BTL_SPRITE_FLAG_FLIPPED);
    Vec_Normalize(&self->dir, &self->step);
    func_ov003_020cac84(0xA000 / self->count, &self->step, &self->step);
    if (self->count > 2) {
        self->sprite.flags |= BTL_SPRITE_FLAG_TRANSLUCENT;
    }
    if (self->reverse == 0) {
        func_ov003_020cac84(FX32_CONVERT(self->count * self->count) / 2, &self->step, &offset);
        Vec_Sub(&self->position, &offset, &self->position);
    }
    BtlHit_LoadSpark(owner->base.sprite.sprite.bits_0_1, &self->glow, 2);
    return 1;
}

static s32 BtlEnm004_Blink_Update(TaskPool* pool, Task* task, void* args) {
    BtlEnm004Blink* self = task->data;
    Vec             offset;

    if (self->frame == 0) {
        BtlSprite_SetAnim(&self->sprite, 0, 0);
    }
    if (self->reverse) {
        func_ov003_020cac84(FX32_CONVERT(self->frame), &self->step, &offset);
        Vec_Add(&self->position, &offset, &self->position);
    } else {
        func_ov003_020cac84(FX32_CONVERT(self->count - self->frame), &self->step, &offset);
        Vec_Add(&self->position, &offset, &self->position);
    }
    if (self->frame == self->count - 1 && self->reverse == 0) {
        BtlSprite_SetAnim(&self->sprite, 0, 0);
    }
    BtlSprite_Update(&self->sprite);
    BtlSprite_Update(&self->glow);
    if (self->frame >= self->count) {
        return 0;
    }
    self->frame++;
    return 1;
}

static s32 BtlEnm004_Blink_Render(TaskPool* pool, Task* task, void* args) {
    BtlEnm004Blink* self = task->data;
    s32             x    = BtlStage_ToScreenX(BtlEnmMgr_GetSpriteStageIndex(&self->sprite), self->position.x);
    s32             y = BtlStage_ToScreenY(BtlEnmMgr_GetSpriteStageIndex(&self->sprite), self->position.y, self->position.z);
    s32             sort = 0x7FFFFFFF - self->position.y;

    BtlSprite_SetPosition(&self->sprite, x, y);
    BtlSprite_SetSortKey(&self->sprite, sort);
    BtlSprite_Render(&self->sprite);
    BtlHit_DrawSpark(&self->glow, self->position.x, self->position.y);
    return 1;
}

static s32 BtlEnm004_Blink_Release(TaskPool* pool, Task* task, void* args) {
    BtlEnm004Blink* self = task->data;

    BtlSprite_Release(&self->sprite);
    BtlSprite_Release(&self->glow);
    return 1;
}

static s32 BtlEnm004_Blink_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlEnm004_Blink_Init,
        .update     = BtlEnm004_Blink_Update,
        .render     = BtlEnm004_Blink_Render,
        .cleanup    = BtlEnm004_Blink_Release,
    };

    return stages.iter[stage](pool, task, args);
}

void func_ov003_020cb0b4(BattleNoiseActor* owner, Vec* dir, s32 reverse) {
    BtlEnm004BlinkArgs args;
    s32                i;

    BtlEnmMgr_GetActorTarget(owner);
    args.owner   = owner;
    args.dir     = dir;
    args.reverse = reverse;
    for (i = 0; i < 5; i++) {
        args.count = i + 2;
        EasyTask_CreateTask(BtlEnmMgr_GetActorPool(&owner->base), &Task_BtlEnm004_Blink, NULL, 0, NULL, &args);
    }
}
