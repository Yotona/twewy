#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss11.h"
#include "Engine/EasyTask.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlBossDollEffParams {
    /* 0x00 */ u16             animIndex;
    /* 0x02 */ u16             padding;
    /* 0x04 */ BtlBossDoll_RG* owner;
} BtlBossDollEffParams; // Size: 0x8

typedef struct BtlBossDoll_Eff {
    /* 0x00 */ BattleSprite    sprite;
    /* 0x60 */ BtlBossDoll_RG* owner;
} BtlBossDoll_Eff; // Size: 0x64

static s32 BtlBossDoll_Eff_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlBossDoll_Eff = {"Tsk_BtlBossDoll_Eff", BtlBossDoll_Eff_RunTask, sizeof(BtlBossDoll_Eff)};

static const BattleSpriteAnim data_ov023_020f766c[5] = {
    {30, 32, 31, 0},
    {30, 32, 31, 1},
    {30, 32, 31, 2},
    {36, 38, 37, 0},
    {42, 44, 43, 0},
};

static s32 BtlBossDoll_Eff_Init(TaskPool* pool, Task* task, void* args) {
    BtlBossDollEffParams* params = args;
    BtlBossDoll_Eff*      effect = task->data;

    MI_CpuSet(effect, 0, sizeof(*effect));
    effect->owner = params->owner;
    BtlSprite_LoadFromTable(1, &effect->sprite, &data_ov023_020f776c, data_ov023_020f766c, params->animIndex, 48, 64);
    BtlSprite_SetAnimFromTable(&effect->sprite, params->animIndex, 1);
    return 1;
}

static s32 BtlBossDoll_Eff_Update(TaskPool* pool, Task* task, void* args) {
    BtlBossDoll_Eff* effect = task->data;

    if (SpriteMgr_IsAnimationFinished(&effect->sprite.sprite)) {
        return 0;
    }
    if (data_ov023_020f7c60) {
        return 1;
    }
    BtlSprite_Update(&effect->sprite);
    return 1;
}

static s32 BtlBossDoll_Eff_Render(TaskPool* pool, Task* task, void* args) {
    BtlBossDoll_Eff* effect = task->data;
    BtlBossDoll_RG*  owner  = effect->owner;

    if (owner->actor.isFlipped == 0) {
        BtlSprite_SetFlip(&effect->sprite, 0);
    } else {
        BtlSprite_SetFlip(&effect->sprite, 1);
    }
    BtlSprite_SetPosition(&effect->sprite, BtlStage_ToScreenX(1, owner->actor.position.x),
                          BtlStage_ToScreenY(1, owner->actor.position.y, owner->actor.position.z));
    BtlSprite_SetSortKey(&effect->sprite, 0x7FFFFFFF - (owner->actor.position.y + 0x1000));
    BtlSprite_Render(&effect->sprite);
    return 1;
}

static s32 BtlBossDoll_Eff_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release(task->data);
    return 1;
}

static s32 BtlBossDoll_Eff_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlBossDoll_Eff_Init,
        .update     = BtlBossDoll_Eff_Update,
        .render     = BtlBossDoll_Eff_Render,
        .cleanup    = BtlBossDoll_Eff_Destroy,
    };

    if (BtlMgr_IsStageFrozen(stage)) {
        return 1;
    }
    return stages.iter[stage](pool, task, args);
}

s32 BtlBossDoll_Eff_CreateTask(u16 animIndex, BtlBossDoll_RG* owner) {
    BtlBossDollEffParams params;

    params.owner     = owner;
    params.animIndex = animIndex;
    return EasyTask_CreateTask(&gBattle->subPool, &Tsk_BtlBossDoll_Eff, NULL, 0, NULL, &params);
}
