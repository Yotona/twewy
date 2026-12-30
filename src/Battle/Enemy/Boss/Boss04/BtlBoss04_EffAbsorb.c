#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss04.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/Sound/SndMgr.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include <nitro/fx.h>
#include <nitro/mi/cpumem.h>

typedef struct BtlBoss04_EffAbsorb {
    /* 0x00 */ BattleSprite      sprite;
    /* 0x60 */ BattleEnemyActor* owner;
    /* 0x64 */ Vec               position;
    /* 0x70 */ u32               unk_70;
    /* 0x74 */ u8                unk_74[8];
} BtlBoss04_EffAbsorb; // Size: 0x7C

static s32 BtlBoss04_EffAbsorb_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlBoss04_EffAbsorb = {"Tsk_BtlBoss04_EffAbsorb", BtlBoss04_EffAbsorb_RunTask,
                                                   sizeof(BtlBoss04_EffAbsorb)};

static const BattleSpriteAnim data_ov019_020fa404[2] = {
    {10, 12, 11, 0},
    {10, 12, 11, 1},
};

static s32 BtlBoss04_EffAbsorb_Init(TaskPool* pool, Task* task, void* args) {
    BtlBoss04EffectArgs* effectArgs = args;
    BtlBoss04_EffAbsorb* absorb;
    BattleEnemyActor*    owner = effectArgs->owner;

    absorb     = task->data;
    u32 engine = owner->sprite.sprite.bits_0_1;
    MI_CpuSet(absorb, 0, sizeof(*absorb));
    absorb->owner    = effectArgs->owner;
    absorb->position = *effectArgs->position;
    BtlSprite_LoadFromTable(engine, &absorb->sprite, &BtlBoss04_Idens[7], data_ov019_020fa404, engine, 13, 0);
    if (BtlEnmMgr_IsSubScreen(&absorb->sprite) == 0) {
        BtlPsyMgr_SetAbsorber(absorb->position.x, absorb->position.y, absorb->position.z, (s32)func_ov019_020f6be0, owner);
    }
    BtlEnmAi_PlaySe(owner, SEIDX_SE_B004_VACUUM);
    return 1;
}

static s32 BtlBoss04_EffAbsorb_Update(TaskPool* pool, Task* task, void* args) {
    BtlBoss04_EffAbsorb* absorb = task->data;
    BattleEnemyActor*    owner  = absorb->owner;

    if (BtlEnmMgr_IsSpecialActive()) {
        return 0;
    }
    if (BtlEnmAi_IsBusy(owner)) {
        return 0;
    }
    if (((s32)absorb->unk_70 % 10) == 0) {
        BtlBoss04_EffParticle_CreateTask(owner, &absorb->position);
    }
    if ((owner->sprite.animTableIndex != 3) && (owner->sprite.animTableIndex != 26) && (owner->sprite.animTableIndex != 9)) {
        absorb->unk_70++;
        BtlSprite_Update(&absorb->sprite);
        return 1;
    }
    return 0;
}

static s32 BtlBoss04_EffAbsorb_Render(TaskPool* pool, Task* task, void* args) {
    s16                  screenX;
    s16                  screenY;
    BtlBoss04_EffAbsorb* absorb = task->data;

    BtlStage_WorldToScreen(BtlEnmMgr_GetSpriteStageIndex(&absorb->sprite), &screenX, &screenY, absorb->position.x,
                           absorb->position.y, absorb->position.z);
    s32 warp = 0x7FDFFFFF - absorb->position.y;
    BtlSprite_SetPosition(&absorb->sprite, screenX, screenY);
    BtlSprite_SetSortKey(&absorb->sprite, warp);
    BtlSprite_Render(&absorb->sprite);
    return 1;
}

static s32 BtlBoss04_EffAbsorb_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlBoss04_EffAbsorb* absorb = task->data;

    BtlSprite_Release(&absorb->sprite);
    if (BtlEnmMgr_IsSubScreen(&absorb->sprite) == 0) {
        BtlPsyMgr_StopAbsorber();
    }
    SndMgr_StopPlayingSE(SEIDX_SE_B004_VACUUM);
    return 1;
}

static s32 BtlBoss04_EffAbsorb_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlBoss04_EffAbsorb_Init,
        .update     = BtlBoss04_EffAbsorb_Update,
        .render     = BtlBoss04_EffAbsorb_Render,
        .cleanup    = BtlBoss04_EffAbsorb_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}

s32 BtlBoss04_EffAbsorb_CreateTask(BattleEnemyActor* enemy, s32 x, s32 y, s32 z) {
    BtlBoss04EffectArgs effectArgs;
    Vec                 position;

    position.x          = x;
    position.y          = y;
    position.z          = z;
    effectArgs.owner    = enemy;
    effectArgs.position = &position;
    return EasyTask_CreateTask(BtlEnmMgr_GetActorPool(enemy), &Tsk_BtlBoss04_EffAbsorb, NULL, 0, NULL, &effectArgs);
}
