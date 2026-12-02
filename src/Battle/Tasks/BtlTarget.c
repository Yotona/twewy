#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "FixedPoint.h"

typedef struct BtlTarget {
    /* 0x00 */ BattleSprite sprites[2];
    /* 0xC0 */ BattleActor* target;
    /* 0xC4 */ void (*update)(struct BtlTarget*);
    /* 0xC8 */ BOOL active;
} BtlTarget; // Size: 0xCC

static s32 BtlTarget_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlTarget = {"Tsk_BtlTarget", BtlTarget_RunTask, sizeof(BtlTarget)};

static const BattleSpriteAnim BtlTarget_MarkerAnims[2];

static void BtlTarget_SetUpdate(BtlTarget* target, void (*update)(BtlTarget*)) {
    target->update = update;
}

static void BtlTarget_RenderMarker(BattleSprite* sprite, BattleActor* actor) {
    s32 x;
    s32 y;

    if ((actor->flags & ACTOR_FLAG_NO_TARGET_MARKER) == 0) {
        s32 positionX = actor->position.x + I2F(actor->centerOffsetX);
        if (sprite->sprite.bits_0_1 == DISPLAY_MAIN) {
            x = BtlStage_ToScreenX(DISPLAY_MAIN, positionX);
            y = BtlStage_ToScreenY(DISPLAY_MAIN, actor->position.y, actor->position.z - I2F(actor->centerHeight));
        } else {
            x = BtlStage_ToScreenX(DISPLAY_SUB, positionX);
            y = BtlStage_ToScreenY(DISPLAY_SUB, actor->position.y, actor->position.z - I2F(actor->centerHeight));
        }
        BtlSprite_SetPosition(sprite, x, y);
        BtlSprite_SetSortKey(sprite, 10);
        BtlSprite_Render(sprite);
    }
}

static void BtlTarget_UpdateLockOn(BtlTarget* target) {
    if (SpriteMgr_IsAnimationFinished(&target->sprites[0].sprite)) {
        BtlSprite_SetAnimFromTable(&target->sprites[0], 0, 0);
        BtlSprite_SetAnimFromTable(&target->sprites[1], 0, 0);
        BtlTarget_SetUpdate(target, NULL);
    }
}

static s32 BtlTarget_Init(TaskPool* pool, Task* task, void* args) {
    BtlTarget* target = task->data;

    target->active = TRUE;
    target->target = NULL;
    BtlTarget_SetUpdate(target, NULL);
    BtlSprite_LoadFromTable(DISPLAY_SUB, &target->sprites[0], &Iden_BtlMenu, BtlTarget_MarkerAnims, 0, 63, 16);
    BtlSprite_LoadFromTable(DISPLAY_MAIN, &target->sprites[1], &Iden_BtlMenu, BtlTarget_MarkerAnims, 0, 61, 16);
    BtlSprite_SetAnimFromTable(&target->sprites[0], 1, 1);
    BtlSprite_SetAnimFromTable(&target->sprites[1], 1, 1);
    return 1;
}

static s32 BtlTarget_Update(TaskPool* pool, Task* task, void* args) {
    BtlTarget*   target = task->data;
    BattleActor* actor  = gBattle->lockOnTarget;

    if (actor && ((actor->flags & ACTOR_FLAG_DEFEATED) || (actor->flags & ACTOR_FLAG_INTANGIBLE))) {
        gBattle->lockOnTarget = NULL;
    }
    if (target->target != gBattle->lockOnTarget) {
        target->target = gBattle->lockOnTarget;
        BtlSprite_SetAnim(&target->sprites[0], 2, 1);
        BtlSprite_SetAnim(&target->sprites[1], 2, 1);
        BtlSprite_Restart(&target->sprites[0]);
        BtlSprite_Restart(&target->sprites[1]);
        BtlTarget_SetUpdate(target, BtlTarget_UpdateLockOn);
    }
    if (target->update) {
        target->update(target);
    }
    BtlSprite_Update(&target->sprites[0]);
    BtlSprite_Update(&target->sprites[1]);
    return target->active;
}

static s32 BtlTarget_Render(TaskPool* pool, Task* task, void* args) {
    BtlTarget* target = task->data;

    if (gBattle->state != BATTLE_STATE_FIGHT) {
        return 1;
    }
    if (target->target) {
        BtlTarget_RenderMarker(&target->sprites[0], target->target);
        if (target->target->linkedActor) {
            BtlTarget_RenderMarker(&target->sprites[1], target->target->linkedActor);
        }
    }
    return 1;
}

static s32 BtlTarget_Release(TaskPool* pool, Task* task, void* args) {
    BtlTarget* target = task->data;

    BtlSprite_Release(&target->sprites[0]);
    BtlSprite_Release(&target->sprites[1]);
    return 1;
}

static s32 BtlTarget_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlTarget_Init,
        .update     = BtlTarget_Update,
        .render     = BtlTarget_Render,
        .cleanup    = BtlTarget_Release,
    };

    if (BtlMgr_IsStageFrozen(stage)) {
        return 1;
    }
    return stages.iter[stage](pool, task, args);
}

static const BattleSpriteAnim BtlTarget_MarkerAnims[2] = {
    {49, 51, 50, 1},
    {49, 51, 50, 2}
};
