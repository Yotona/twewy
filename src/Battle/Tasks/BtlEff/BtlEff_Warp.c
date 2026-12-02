#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Tasks/BtlEff.h"
#include "Engine/EasyTask.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

/// Task data of the warp effect (`Tsk_BtlEff_Warp`): a pair of sprites, one left behind at the
/// previous position of the display actor and one at its new position.
typedef struct BtlEff_Warp {
    /* 0x00 */ BattleEffect halves[2];
} BtlEff_Warp; // Size: 0xE0

/// Parameters handed to the warp task by `BtlEff_Warp_Spawn`.
typedef struct BtlEff_WarpArgs {
    /* 0x00 */ volatile DisplayEngine engine;
    /* 0x04 */ s32                    x; // previous world position of the display actor
    /* 0x08 */ s32                    y;
    /* 0x0C */ s32                    z;
} BtlEff_WarpArgs; // Size: 0x10

static s32 BtlEff_Warp_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlEff_Warp = {"Tsk_BtlEff_Warp", BtlEff_Warp_RunTask, sizeof(BtlEff_Warp)};

static const BattleSpriteAnim BtlEff_Warp_Anims[2];

/// Loads one half of the warp effect: animation `animIndex` of the warp sprite, flipped to match
/// the display actor it belongs to, and marks that half as playing.
static s32 BtlEff_Warp_LoadHalf(s32 mode, BattleEffect* sprite, u16 animIndex, s32 flip) {
    BtlSprite_LoadFromTable(mode, &sprite->sprite, &Iden_BtlEffect, BtlEff_Warp_Anims, animIndex, 1, 48);
    BtlSprite_SetAnimFromTable(&sprite->sprite, animIndex, 1);
    BtlSprite_SetFlip(&sprite->sprite, flip);
    sprite->active = TRUE;
    return 1;
}

/// Advances one half of the warp effect and stops it once its animation is over.
static void BtlEff_Warp_UpdateHalf(BattleEffect* sprite) {
    if (SpriteMgr_IsAnimationFinished(&sprite->sprite.sprite)) {
        sprite->active = FALSE;
    }
    BtlSprite_Update(&sprite->sprite);
}

/// Draws one half of the warp effect at its world position, depth-sorted by Y.
static void BtlEff_Warp_RenderHalf(BattleEffect* sprite) {
    s32 posX;
    s32 posY;

    if (sprite->active) {
        if (sprite->sprite.sprite.bits_0_1 == DISPLAY_SUB) {
            posX = BtlStage_ToScreenX(DISPLAY_SUB, sprite->position.x);
            posY = BtlStage_ToScreenY(DISPLAY_SUB, sprite->position.y, sprite->position.z);
        } else {
            posX = BtlStage_ToScreenX(DISPLAY_MAIN, sprite->position.x);
            posY = BtlStage_ToScreenY(DISPLAY_MAIN, sprite->position.y, sprite->position.z);
        }
        BtlSprite_SetPosition(&sprite->sprite, posX, posY);
        BtlSprite_SetSortKey(&sprite->sprite, 0x7FFFFFFF - (sprite->position.y + 0x8000));
        BtlSprite_Render(&sprite->sprite);
    }
}

static void BtlEff_Warp_ReleaseHalf(BattleSprite* sprite) {
    BtlSprite_Release(sprite);
}

/// Moves one half of the warp effect to a world position.
static void BtlEff_Warp_SetHalfPosition(BattleEffect* sprite, s32 x, s32 y, s32 z) {
    sprite->position.x = x;
    sprite->position.y = y;
    sprite->position.z = z;
}

/// Builds the previous-position half and current-position half, both flipped like the actor.
static s32 BtlEff_Warp_Init(TaskPool* pool, Task* task, void* args) {
    BtlEff_Warp*     eff = task->data;
    BtlEff_WarpArgs* p   = args;
    BattleActor*     actor;
    s32              flip;

    MI_CpuSet(eff, 0, sizeof(*eff));
    if (p->engine == DISPLAY_SUB) {
        actor = gBattle->partner;
    } else {
        actor = gBattle->player;
    }
    flip = actor->isFlipped != 0;
    BtlEff_Warp_LoadHalf(p->engine, &eff->halves[0], 0, flip);
    BtlEff_Warp_LoadHalf(p->engine, &eff->halves[1], 1, flip);
    BtlEff_Warp_SetHalfPosition(&eff->halves[0], p->x, p->y, p->z);
    BtlEff_Warp_SetHalfPosition(&eff->halves[1], actor->position.x, actor->position.y, actor->position.z);
    return 1;
}

/// Advances both halves, keeping the task alive while either is still playing.
static s32 BtlEff_Warp_Update(TaskPool* pool, Task* task, void* args) {
    BtlEff_Warp* eff = task->data;

    BtlEff_Warp_UpdateHalf(&eff->halves[0]);
    BtlEff_Warp_UpdateHalf(&eff->halves[1]);
    return eff->halves[0].active || eff->halves[1].active;
}

/// Draws both halves.
static s32 BtlEff_Warp_Render(TaskPool* pool, Task* task, void* args) {
    BtlEff_Warp* eff = task->data;

    BtlEff_Warp_RenderHalf(&eff->halves[0]);
    BtlEff_Warp_RenderHalf(&eff->halves[1]);
    return 1;
}

/// Releases both halves.
static s32 BtlEff_Warp_Release(TaskPool* pool, Task* task, void* args) {
    BtlEff_Warp* eff = task->data;

    BtlEff_Warp_ReleaseHalf(&eff->halves[0].sprite);
    BtlEff_Warp_ReleaseHalf(&eff->halves[1].sprite);
    return 1;
}

static s32 BtlEff_Warp_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlEff_Warp_Init,
        .update     = BtlEff_Warp_Update,
        .render     = BtlEff_Warp_Render,
        .cleanup    = BtlEff_Warp_Release,
    };

    if (BtlMgr_IsStageFrozen(stage)) {
        return 1;
    } else {
        return stages.iter[stage](pool, task, args);
    }
}

static const BattleSpriteAnim BtlEff_Warp_Anims[2] = {
    {53, 55, 54, 0},
    {53, 55, 54, 1},
};

void BtlEff_Warp_Spawn(DisplayEngine engine, s32 x, s32 y, s32 z) {
    BtlEff_WarpArgs args;

    args.engine = engine;
    args.x      = x;
    args.y      = y;
    args.z      = z;
    EasyTask_CreateTask(&gBattle->commonPool, &Tsk_BtlEff_Warp, NULL, 0, NULL, &args);
}
