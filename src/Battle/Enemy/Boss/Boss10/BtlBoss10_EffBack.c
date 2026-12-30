#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss10.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

static s32 BtlBoss10_EffBack_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlBoss10_EffBack = {"Tsk_BtlBoss10_EffBack", BtlBoss10_EffBack_RunTask, sizeof(BtlBoss10Effect)};

static const BattleSpriteAnim data_ov022_020f5720[32] = {
    {25, 27, 26, 0},
    { 0,  0,  0, 0},
    { 0,  0,  0, 0},
    { 0,  0,  0, 0},
    { 0,  0,  0, 0},
    { 0,  0,  0, 0},
    { 0,  0,  0, 0},
    { 0,  0,  0, 0},
    { 0,  0,  0, 0},
    { 0,  0,  0, 0},
    { 0,  0,  0, 0},
    { 0,  0,  0, 0},
    { 0,  0,  0, 0},
    { 0,  0,  0, 0},
    { 0,  0,  0, 0},
    { 0,  0,  0, 0},
    { 0,  0,  0, 0},
    { 0,  0,  0, 0},
    { 0,  0,  0, 0},
    { 0,  0,  0, 0},
    { 0,  0,  0, 0},
    { 0,  0,  0, 0},
    { 0,  0,  0, 0},
    { 0,  0,  0, 0},
    { 0,  0,  0, 0},
    { 0,  0,  0, 0},
    { 0,  0,  0, 0},
    { 0,  0,  0, 0},
    { 0,  0,  0, 0},
    { 0,  0,  0, 0},
    { 0,  0,  0, 0},
    { 0,  0,  0, 0},
};

static s32 BtlBoss10_EffBack_Init(TaskPool* pool, Task* task, void* args) {
    BtlBoss10EffectParams* params = args;
    BtlBoss10Effect*       effect;
    BattleEnemyActor*      enemy = params->owner;

    effect     = task->data;
    u32 engine = enemy->sprite.sprite.bits_0_1;
    MI_CpuSet(effect, 0, sizeof(*effect));
    effect->owner      = params->owner;
    effect->position.x = enemy->actor.position.x;
    effect->position.y = enemy->actor.position.y;
    BtlSprite_LoadFromTable(engine, &effect->sprite, &data_ov022_020f538c, data_ov022_020f5720, 0, 48, 0);
    BtlSprite_SetAnimFromTable(&effect->sprite, 0, 1);
    BtlEnmAi_PlaySe(enemy, SEIDX_SE_B003_JUMP_ATTACK_HIT);
    return 1;
}

static s32 BtlBoss10_EffBack_Update(TaskPool* pool, Task* task, void* args) {
    BtlBoss10Effect* effect = task->data;

    if (BtlEnmMgr_IsSpecialActive()) {
        return 0;
    }
    if (SpriteMgr_IsAnimationFinished(&effect->sprite.sprite)) {
        return 0;
    }
    BtlSprite_Update(&effect->sprite);
    return 1;
}

static s32 BtlBoss10_EffBack_Render(TaskPool* pool, Task* task, void* args) {
    s16              screenX;
    s16              screenY;
    BtlBoss10Effect* effect = task->data;

    BtlStage_WorldToScreen(BtlEnmMgr_GetSpriteStageIndex(&effect->sprite), &screenX, &screenY, effect->position.x,
                           effect->position.y, effect->position.z);
    BtlSprite_SetPosition(&effect->sprite, screenX, screenY);
    BtlSprite_SetSortKey(&effect->sprite, 0x7FFFEFFF);
    BtlSprite_Render(&effect->sprite);
    return 1;
}

static s32 BtlBoss10_EffBack_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release(task->data);
    return 1;
}

static s32 BtlBoss10_EffBack_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlBoss10_EffBack_Init,
        .update     = BtlBoss10_EffBack_Update,
        .render     = BtlBoss10_EffBack_Render,
        .cleanup    = BtlBoss10_EffBack_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}

s32 BtlBoss10_EffBack_CreateTask(BattleEnemyActor* owner) {
    BtlBoss10EffectParams params;

    params.owner = owner;
    return EasyTask_CreateTask(BtlEnmMgr_GetActorPool(owner), &Tsk_BtlBoss10_EffBack, NULL, 0, NULL, &params);
}
