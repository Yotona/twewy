#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss04.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include <nitro/fx.h>
#include <nitro/mi/cpumem.h>

static const s32 data_ov019_020fa320[2] = {
    0x4800,
    0x4800,
};

static const s32 data_ov019_020fa310[2] = {
    263,
    264,
};

typedef struct BtlBoss04_EffLightBallSml_RG {
    /* 0x00 */ BattleSprite      sprite;
    /* 0x60 */ BattleEnemyActor* owner;
    /* 0x64 */ BattleAttackArgs  attackArgs;
    /* 0x6C */ Vec               position;
    /* 0x78 */ s32               unk_78;
    /* 0x7C */ u8                unk_7C[4];
    /* 0x80 */ s32               unk_80;
    /* 0x84 */ u8                unk_84[8];
    /* 0x8C */ s32               unk_8C;
    /* 0x90 */ s32               unk_90;
    /* 0x94 */ s32               unk_94;
    /* 0x98 */ u8                unk_98[8];
} BtlBoss04_EffLightBallSml_RG; // Size: 0xA0

static const s32 data_ov019_020fa308[2] = {
    0x2000,
    0x2000,
};

static const s32 data_ov019_020fa330[2] = {
    0x2000,
    0x2000,
};

static s32 BtlBoss04_EffLightBallSml_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const s32 data_ov019_020fa328[2] = {
    0x1E66,
    0x1CCD,
};

static const BattleSpriteAnim data_ov019_020fa354[2] = {
    {4, 6, 5, 4},
    {4, 6, 5, 3},
};

static const s32 data_ov019_020fa318[2] = {
    287,
    287,
};

static const TaskHandle Tsk_BtlBoss04_EffLightBallSml_RG = {
    "Tsk_BtlBoss04_EffLightBallSml_RG", BtlBoss04_EffLightBallSml_RG_RunTask, sizeof(BtlBoss04_EffLightBallSml_RG)};

static s32 BtlBoss04_EffLightBallSml_RG_Init(TaskPool* pool, Task* task, void* args) {
    const BtlBoss04EffectVariantArgs* effectArgs = args;
    BtlBoss04_EffLightBallSml_RG*     rg         = task->data;

    MI_CpuSet(rg, 0, sizeof(*rg));
    rg->owner      = effectArgs->owner;
    rg->attackArgs = effectArgs->owner->actor.baseArgs;
    rg->position   = *effectArgs->position;
    rg->unk_90     = effectArgs->position->z;
    BtlSprite_LoadFromTable(effectArgs->owner->sprite.sprite.bits_0_1, &rg->sprite, &BtlBoss04_Idens[7], data_ov019_020fa354,
                            effectArgs->variant, 13, 32);
    BtlSprite_SetAnimFromTable(&rg->sprite, effectArgs->variant, 0);
    rg->unk_78 =
        data_ov019_020fa308[rg->sprite.animTableIndex] +
        RNG_Next((data_ov019_020fa330[rg->sprite.animTableIndex] - data_ov019_020fa308[rg->sprite.animTableIndex]) + 1);
    rg->unk_80 =
        0 - (data_ov019_020fa328[rg->sprite.animTableIndex] +
             RNG_Next((data_ov019_020fa320[rg->sprite.animTableIndex] - data_ov019_020fa328[rg->sprite.animTableIndex]) + 1));
    rg->unk_8C = data_ov019_020fa318[rg->sprite.animTableIndex];
    BtlEnmAi_PlaySe(rg->owner, SEIDX_SE_B004_SPATTACK03);
    return 1;
}

static s32 BtlBoss04_EffLightBallSml_RG_Update(TaskPool* pool, Task* task, void* args) {
    BtlBoss04_EffLightBallSml_RG* rg    = task->data;
    void*                         owner = rg->owner;

    if (BtlEnmMgr_IsSpecialActive()) {
        return 0;
    }
    if (BtlEnmAi_IsBusy(owner)) {
        return 0;
    }
    rg->unk_80 += rg->unk_8C;
    rg->position.x += rg->unk_78;
    rg->position.z += rg->unk_80;
    if (BtlEnmAi_AttackAtWithArgs(data_ov019_020fa310[rg->sprite.animTableIndex], &rg->attackArgs, rg->position.x,
                                  rg->position.y, rg->position.z) == 1)
    {
        BtlEnmAi_PlaySe(owner, SEIDX_SE_B004_SPATTACK_HIT);
    }
    if (rg->position.z > rg->unk_90) {
        return 0;
    }
    rg->unk_94++;
    BtlSprite_Update(&rg->sprite);
    return 1;
}

static s32 BtlBoss04_EffLightBallSml_RG_Render(TaskPool* pool, Task* task, void* args) {
    struct {
        s16 y;
        s16 x;
    } screen;
    BtlBoss04_EffLightBallSml_RG* rg = task->data;

    BtlStage_WorldToScreen(BtlEnmMgr_GetSpriteStageIndex(&rg->sprite), &screen.x, &screen.y, rg->position.x, rg->position.y,
                           rg->position.z);
    BtlSprite_SetPosition(&rg->sprite, screen.x, screen.y);
    BtlSprite_SetSortKey(&rg->sprite, 0x7FE00FFF);
    BtlSprite_Render(&rg->sprite);
    return 1;
}

static s32 BtlBoss04_EffLightBallSml_RG_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release(task->data);
    return 1;
}

static s32 BtlBoss04_EffLightBallSml_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlBoss04_EffLightBallSml_RG_Init,
        .update     = BtlBoss04_EffLightBallSml_RG_Update,
        .render     = BtlBoss04_EffLightBallSml_RG_Render,
        .cleanup    = BtlBoss04_EffLightBallSml_RG_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}

s32 BtlBoss04_EffLightBallSml_RG_CreateTaskVariant0(BtlBoss04_RG* rg, s32 x, s32 y, s32 z) {
    BtlBoss04EffectVariantArgs effectArgs;
    Vec                        position;

    position.x          = x;
    position.y          = y;
    position.z          = z;
    effectArgs.owner    = &rg->base;
    effectArgs.position = &position;
    effectArgs.variant  = 0;
    return EasyTask_CreateTask(BtlEnmMgr_GetActorPool(&rg->base), &Tsk_BtlBoss04_EffLightBallSml_RG, NULL, 0, NULL,
                               &effectArgs);
}

s32 BtlBoss04_EffLightBallSml_RG_CreateTaskVariant1(BtlBoss04_RG* rg, s32 x, s32 y, s32 z) {
    BtlBoss04EffectVariantArgs effectArgs;
    Vec                        position;

    position.x          = x;
    position.y          = y;
    position.z          = z;
    effectArgs.owner    = &rg->base;
    effectArgs.position = &position;
    effectArgs.variant  = 1;
    return EasyTask_CreateTask(BtlEnmMgr_GetActorPool(&rg->base), &Tsk_BtlBoss04_EffLightBallSml_RG, NULL, 0, NULL,
                               &effectArgs);
}
