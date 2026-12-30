#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss04.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "SpriteMgr.h"
#include <nitro/fx.h>
#include <nitro/mi/cpumem.h>

typedef struct BtlBoss04_EffPunch {
    /* 0x00 */ BattleSprite      sprite;
    /* 0x60 */ BattleEnemyActor* owner;
    /* 0x64 */ Vec               position;
} BtlBoss04_EffPunch; // Size: 0x70

static s32 BtlBoss04_EffPunch_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const BattleSpriteAnim data_ov019_020fa2a8[1] = {
    {1, 3, 2, 0},
};

static const TaskHandle Tsk_BtlBoss04_EffPunch = {"Tsk_BtlBoss04_EffPunch", BtlBoss04_EffPunch_RunTask,
                                                  sizeof(BtlBoss04_EffPunch)};

static s32 BtlBoss04_EffPunch_Init(TaskPool* pool, Task* task, void* args) {
    BtlBoss04EffectArgs* effectArgs = args;
    BtlBoss04_EffPunch*  punch      = task->data;
    BattleActor*         mainActor  = gBattle->player;

    MI_CpuSet(punch, 0, sizeof(*punch));
    punch->owner    = effectArgs->owner;
    punch->position = *effectArgs->position;
    BtlSprite_LoadFromTable(effectArgs->owner->sprite.sprite.bits_0_1, &punch->sprite, &BtlBoss04_Idens[7],
                            data_ov019_020fa2a8, 0, 13, 0);
    BtlSprite_SetAnimFromTable(&punch->sprite, 0, 1);
    s32 hit = BtlEnmAi_AttackAt(254, punch->owner, punch->position.x, punch->position.y, punch->position.z);
    BtlEnmAi_PlaySe(punch->owner, SEIDX_SE_B004_PUNCH_GROUND);
    if (hit == 1) {
        BtlEnmAi_PlaySe(punch->owner, SEIDX_SE_B004_PUNCH_GROUND_HIT);
    } else {
        BtlHit_Stagger(punch->sprite.sprite.bits_0_1, mainActor, 0);
    }
    BtlPsy_FldShake_CreateTask();
    return 1;
}

static s32 BtlBoss04_EffPunch_Update(TaskPool* pool, Task* task, void* args) {
    BtlBoss04_EffPunch* punch = task->data;

    if (BtlEnmMgr_IsSpecialActive()) {
        return 0;
    }
    if (SpriteMgr_IsAnimationFinished(&punch->sprite.sprite)) {
        return 0;
    }
    BtlSprite_Update(&punch->sprite);
    return 1;
}

static s32 BtlBoss04_EffPunch_Render(TaskPool* pool, Task* task, void* args) {
    struct {
        s16 y;
        s16 x;
    } screen;
    BtlBoss04_EffPunch* punch = task->data;

    BtlStage_WorldToScreen(BtlEnmMgr_GetSpriteStageIndex(&punch->sprite), &screen.x, &screen.y, punch->position.x,
                           punch->position.y, punch->position.z);
    BtlSprite_SetPosition(&punch->sprite, screen.x, screen.y);
    BtlSprite_SetSortKey(&punch->sprite, 0x7FFFFFFF);
    BtlSprite_Render(&punch->sprite);
    return 1;
}

static s32 BtlBoss04_EffPunch_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release(task->data);
    return 1;
}

static s32 BtlBoss04_EffPunch_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlBoss04_EffPunch_Init,
        .update     = BtlBoss04_EffPunch_Update,
        .render     = BtlBoss04_EffPunch_Render,
        .cleanup    = BtlBoss04_EffPunch_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}

s32 BtlBoss04_EffPunch_CreateTask(BtlBoss04_UG* ug, s32 x, s32 y, s32 z) {
    BtlBoss04EffectArgs effectArgs;
    Vec                 position;

    position.x          = x;
    position.y          = y;
    position.z          = z;
    effectArgs.owner    = &ug->base;
    effectArgs.position = &position;
    return EasyTask_CreateTask(BtlEnmMgr_GetActorPool(&ug->base), &Tsk_BtlBoss04_EffPunch, NULL, 0, NULL, &effectArgs);
}
