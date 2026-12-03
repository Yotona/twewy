#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlPlayerUtil.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Tasks/BtlEff.h"
#include "Engine/EasyTask.h"

#include <nitro/mi/cpumem.h>

/// The sword effect's spawn parameter, handed to the init stage by `EasyTask_CreateTask`.
typedef struct BtlEffSwordSpawn {
    /* 0x00 */ s16 animIndex;
} BtlEffSwordSpawn;

static s32 BtlEff_Sword_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlEff_Sword = {"Tsk_BtlEff_Sword", BtlEff_Sword_RunTask, sizeof(BattleSprite)};

static const BattleSpriteAnim BtlEff_Sword_Anims[];

/// Clears the effect sprite and loads the slash animation named by the spawn parameter.
static s32 BtlEff_Sword_Init(TaskPool* pool, Task* task, void* args) {
    BattleSprite*     sprite = task->data;
    BtlEffSwordSpawn* spawn  = args;

    MI_CpuSet(sprite, 0, sizeof(BattleSprite));
    BtlSprite_LoadFromTable(0, sprite, &Iden_BtlPly00, BtlEff_Sword_Anims, spawn->animIndex, 58, 104);
    BtlSprite_SetAnimFromTable(sprite, spawn->animIndex, 1);
    return (sprite->flags & BTL_SPRITE_FLAG_LOAD_FAILED) ? 0 : 1;
}

/// Retires the effect once the battle leaves the effect-visible state, the hit-stun
/// is over, or the slash animation has finished.
static s32 BtlEff_Sword_Update(TaskPool* pool, Task* task, void* args) {
    BattleSprite* sprite = task->data;

    if (gBattle->flags & BATTLE_FLAG_ACTORS_FROZEN) {
        return 1;
    }
    if (BtlPlayerUtil_IsPlayerDown()) {
        return 0;
    }
    if (SpriteMgr_IsAnimationFinished(&sprite->sprite)) {
        return 0;
    }
    BtlSprite_Update(sprite);
    return 1;
}

/// Pins the slash to the main display's target actor and sorts it in front of it.
static s32 BtlEff_Sword_Render(TaskPool* pool, Task* task, void* args) {
    BattleSprite* sprite = task->data;
    BattleActor*  actor  = gBattle->player;
    s32           posX;
    s32           posY;

    if (actor->isFlipped == 0) {
        BtlSprite_SetFlip(sprite, 0);
    } else {
        BtlSprite_SetFlip(sprite, 1);
    }
    posX = BtlStage_ToScreenX(0, actor->position.x);
    posY = BtlStage_ToScreenY(0, actor->position.y, actor->position.z);
    BtlSprite_SetPosition(sprite, posX, posY);
    BtlSprite_SetSortKey(sprite, 0x7FFFFFFF - actor->position.y);
    BtlSprite_Render(sprite);
    return 1;
}

/// Releases the slash sprite.
static s32 BtlEff_Sword_Release(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release(task->data);
    return 1;
}

static s32 BtlEff_Sword_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlEff_Sword_Init,
        .update     = BtlEff_Sword_Update,
        .render     = BtlEff_Sword_Render,
        .cleanup    = BtlEff_Sword_Release,
    };

    if (BtlMgr_IsStageFrozen(stage)) {
        return 1;
    } else {
        return stages.iter[stage](pool, task, args);
    }
}

void BtlEff_Sword_Spawn(s16 animIndex) {
    s16 anim = animIndex;

    EasyTask_CreateTask(&gBattle->mainPool, &Tsk_BtlEff_Sword, NULL, 0, NULL, &anim);
}

static const BattleSpriteAnim BtlEff_Sword_Anims[10] = {
    {59, 61, 60, 0},
    {62, 64, 63, 0},
    {65, 67, 66, 0},
    {68, 70, 69, 0},
    {68, 70, 69, 4},
    {71, 73, 72, 1},
    {74, 76, 75, 0},
    {77, 79, 78, 0},
    {80, 82, 81, 2},
    {83, 85, 84, 0},
};
