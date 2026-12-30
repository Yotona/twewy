#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss04.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "SpriteMgr.h"
#include <nitro/fx.h>
#include <nitro/mi/cpumem.h>

typedef struct BtlBoss04_EffLightning {
    /* 0x00 */ BattleSprite      sprite;
    /* 0x60 */ BattleEnemyActor* owner;
    /* 0x64 */ BattleAttackArgs  attackArgs;
    /* 0x6C */ Vec               position;
} BtlBoss04_EffLightning; // Size: 0x78

static s32 BtlBoss04_EffLightning_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const BattleSpriteAnim data_ov019_020fa3c2[1] = {
    {7, 9, 8, 0},
};

static const TaskHandle Tsk_BtlBoss04_EffLightning = {"Tsk_BtlBoss04_EffLightning", BtlBoss04_EffLightning_RunTask,
                                                      sizeof(BtlBoss04_EffLightning)};

static s32 BtlBoss04_EffLightning_Init(TaskPool* pool, Task* task, void* args) {
    const u16               unusedCharTiles = 48;
    BtlBoss04EffectArgs*    effectArgs      = args;
    BtlBoss04_EffLightning* lightning       = task->data;

    MI_CpuSet(lightning, 0, sizeof(*lightning));
    lightning->owner      = effectArgs->owner;
    lightning->attackArgs = effectArgs->owner->actor.baseArgs;
    lightning->position   = *effectArgs->position;
    BtlSprite_LoadFromTable(effectArgs->owner->sprite.sprite.bits_0_1, &lightning->sprite, &BtlBoss04_Idens[7],
                            data_ov019_020fa3c2, 0, 13, 0);
    BtlSprite_SetAnimFromTable(&lightning->sprite, 0, 1);
    BtlSe_PlayAtMainX(SEIDX_SE_B004_SPATTACK04, lightning->position.x);
    return 1;
}

static s32 BtlBoss04_EffLightning_Update(TaskPool* pool, Task* task, void* args) {
    BtlBoss04_EffLightning* lightning = task->data;

    if (BtlEnmMgr_IsSpecialActive()) {
        return 0;
    }
    if (SpriteMgr_IsAnimationFinished(&lightning->sprite.sprite)) {
        return 0;
    }
    BtlEnmAi_AttackAtWithArgs(260, &lightning->attackArgs, lightning->position.x, lightning->position.y, 0);
    BtlSprite_Update(&lightning->sprite);
    return 1;
}

static s32 BtlBoss04_EffLightning_Render(TaskPool* pool, Task* task, void* args) {
    BtlBoss04_EffLightning* lightning = task->data;
    s32 screenX = BtlStage_ToScreenX(BtlEnmMgr_GetSpriteStageIndex(&lightning->sprite), lightning->position.x);
    s32 screenY =
        BtlStage_ToScreenY(BtlEnmMgr_GetSpriteStageIndex(&lightning->sprite), lightning->position.y, lightning->position.z);
    s32 warp = 0x7FFFFFFF - lightning->position.y;

    BtlSprite_SetPosition(&lightning->sprite, screenX, screenY);
    BtlSprite_SetSortKey(&lightning->sprite, warp);
    BtlSprite_Render(&lightning->sprite);
    return 1;
}

static s32 BtlBoss04_EffLightning_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release(task->data);
    return 1;
}

static s32 BtlBoss04_EffLightning_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlBoss04_EffLightning_Init,
        .update     = BtlBoss04_EffLightning_Update,
        .render     = BtlBoss04_EffLightning_Render,
        .cleanup    = BtlBoss04_EffLightning_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}

s32 BtlBoss04_EffLightning_CreateTask(BtlBoss04_UG* ug, s32 x, s32 y, s32 z) {
    BtlBoss04EffectArgs effectArgs;
    Vec                 position;

    position.x          = x;
    position.y          = y;
    position.z          = z;
    effectArgs.owner    = &ug->base;
    effectArgs.position = &position;
    return EasyTask_CreateTask(BtlEnmMgr_GetActorPool(&ug->base), &Tsk_BtlBoss04_EffLightning, NULL, 0, NULL, &effectArgs);
}
