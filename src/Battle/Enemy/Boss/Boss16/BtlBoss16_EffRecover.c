#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss16.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlBoss16_EffRecover {
    /* 0x00 */ BattleSprite      sprite;
    /* 0x60 */ BattleEnemyActor* owner;
    /* 0x64 */ s16               unk_64;
    /* 0x66 */ u8                unk_66[6];
} BtlBoss16_EffRecover; // Size: 0x6C

static s32 BtlBoss16_EffRecover_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const BattleSpriteAnim data_ov024_020f6860[1] = {
    {25, 27, 26, 1},
};

static const TaskHandle Tsk_BtlBoss16_EffRecover = {"Tsk_BtlBoss16_EffRecover", BtlBoss16_EffRecover_RunTask,
                                                    sizeof(BtlBoss16_EffRecover)};

static s32 BtlBoss16_EffRecover_Init(TaskPool* pool, Task* task, void* args) {
    s32                   flipped;
    BtlBoss16_EffRecover* recover;
    BattleEnemyActor*     owner = *(BattleEnemyActor**)args;

    recover    = task->data;
    u32 engine = owner->sprite.sprite.bits_0_1;
    MI_CpuSet(recover, 0, sizeof(*recover));
    recover->owner = *(BattleEnemyActor**)args;
    BtlSprite_LoadFromTable(engine, &recover->sprite, owner->sprite.sprite.resourceData->binIden, data_ov024_020f6860, 0, 28,
                            0);
    BtlSprite_SetAnimFromTable(&recover->sprite, 0, 1);
    if (owner->actor.isFlipped) {
        flipped = 1;
    } else {
        flipped = 0;
    }
    BtlSprite_SetFlip(&recover->sprite, flipped);
    BtlEnmAi_PlaySe(owner, SEIDX_SE_B002_KAIFUKU);
    return 1;
}

static s32 BtlBoss16_EffRecover_Update(TaskPool* pool, Task* task, void* args) {
    BtlBoss16_EffRecover* recover = task->data;
    BattleEnemyActor*     owner   = recover->owner;

    if (BtlEnmMgr_IsSpecialActive()) {
        return 0;
    }
    if (BtlEnmAi_IsBusy(owner)) {
        return 0;
    }
    if (SpriteMgr_IsAnimationFinished(&recover->sprite.sprite)) {
        return 0;
    }
    recover->unk_64++;
    BtlSprite_Update(&recover->sprite);
    return 1;
}

static s32 BtlBoss16_EffRecover_Render(TaskPool* pool, Task* task, void* args) {
    struct {
        s16 y;
        s16 x;
    } screen;
    BtlBoss16_EffRecover* recover = task->data;
    BattleEnemyActor*     owner   = recover->owner;

    BtlStage_WorldToScreen(BtlEnmMgr_GetSpriteStageIndex(&recover->sprite), &screen.x, &screen.y, owner->actor.position.x,
                           owner->actor.position.y, owner->actor.position.z);
    s32 distanceY = 0x7FFFEFFF - owner->actor.position.y;
    BtlSprite_SetPosition(&recover->sprite, screen.x, screen.y);
    BtlSprite_SetSortKey(&recover->sprite, distanceY);
    BtlSprite_Render(&recover->sprite);
    return 1;
}

static s32 BtlBoss16_EffRecover_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release(task->data);
    return 1;
}

static s32 BtlBoss16_EffRecover_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlBoss16_EffRecover_Init,
        .update     = BtlBoss16_EffRecover_Update,
        .render     = BtlBoss16_EffRecover_Render,
        .cleanup    = BtlBoss16_EffRecover_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}

s32 BtlBoss16_EffRecover_CreateTask(BattleNoiseActor* actor) {
    BattleNoiseActor* params = actor;

    return EasyTask_CreateTask(BtlEnmMgr_GetActorPool(&actor->base), &Tsk_BtlBoss16_EffRecover, NULL, 0, NULL, &params);
}
