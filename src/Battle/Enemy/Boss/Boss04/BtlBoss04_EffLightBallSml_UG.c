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

typedef struct BtlBoss04_EffLightBallSml_UG {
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
    /* 0x94 */ u8                unk_94[8];
} BtlBoss04_EffLightBallSml_UG; // Size: 0x9C

static s32 BtlBoss04_EffLightBallSml_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const s32 data_ov019_020fa374[2] = {
    205,
    205,
};

static const s32 data_ov019_020fa36c[2] = {
    258,
    259,
};

static const s32 data_ov019_020fa364[2] = {
    0x19A,
    0x19A,
};

static const s32 data_ov019_020fa38c[2] = {
    0x1800,
    0x1800,
};

static const s32 data_ov019_020fa384[2] = {
    0x1800,
    0x1800,
};

static const s32 data_ov019_020fa37c[2] = {
    0x3B33,
    0x3800,
};

static const BattleSpriteAnim data_ov019_020fa3b0[2] = {
    {4, 6, 5, 4},
    {4, 6, 5, 3},
};

static const TaskHandle Tsk_BtlBoss04_EffLightBallSml_UG = {
    "Tsk_BtlBoss04_EffLightBallSml_UG", BtlBoss04_EffLightBallSml_UG_RunTask, sizeof(BtlBoss04_EffLightBallSml_UG)};

static s32 BtlBoss04_EffLightBallSml_UG_Init(TaskPool* pool, Task* task, void* args) {
    BtlBoss04EffectVariantArgs*   effectArgs = args;
    BtlBoss04_EffLightBallSml_UG* ug         = task->data;

    MI_CpuSet(ug, 0, sizeof(*ug));
    ug->owner      = effectArgs->owner;
    ug->attackArgs = effectArgs->owner->actor.baseArgs;
    ug->position   = *effectArgs->position;
    BtlSprite_LoadFromTable(effectArgs->owner->sprite.sprite.bits_0_1, &ug->sprite, &BtlBoss04_Idens[7], data_ov019_020fa3b0,
                            effectArgs->variant, 13, 32);
    BtlSprite_SetAnimFromTable(&ug->sprite, effectArgs->variant, 0);
    ug->unk_78 =
        data_ov019_020fa364[ug->sprite.animTableIndex] +
        RNG_Next((data_ov019_020fa38c[ug->sprite.animTableIndex] - data_ov019_020fa364[ug->sprite.animTableIndex]) + 1);
    ug->unk_80 =
        0 - (data_ov019_020fa384[ug->sprite.animTableIndex] +
             RNG_Next((data_ov019_020fa37c[ug->sprite.animTableIndex] - data_ov019_020fa384[ug->sprite.animTableIndex]) + 1));
    ug->unk_8C = data_ov019_020fa374[ug->sprite.animTableIndex];
    if (RNG_Next(2)) {
        ug->unk_78 *= -1;
    }
    BtlEnmAi_PlaySe(ug->owner, SEIDX_SE_B004_SPATTACK03);
    return 1;
}

static s32 BtlBoss04_EffLightBallSml_UG_Update(TaskPool* pool, Task* task, void* args) {
    BtlBoss04_EffLightBallSml_UG* ug    = task->data;
    void*                         owner = ug->owner;

    if (BtlEnmMgr_IsSpecialActive()) {
        return 0;
    }
    if (BtlEnmAi_IsBusy(owner)) {
        return 0;
    }
    ug->unk_80 += ug->unk_8C;
    ug->position.x += ug->unk_78;
    ug->position.z += ug->unk_80;
    if (BtlEnmAi_AttackAtWithArgs(data_ov019_020fa36c[ug->sprite.animTableIndex], &ug->attackArgs, ug->position.x,
                                  ug->position.y, ug->position.z) == 1)
    {
        BtlEnmAi_PlaySe(owner, SEIDX_SE_B004_SPATTACK_HIT);
    }
    if (ug->position.z >= 0) {
        return 0;
    }
    ug->unk_90++;
    BtlSprite_Update(&ug->sprite);
    return 1;
}

static s32 BtlBoss04_EffLightBallSml_UG_Render(TaskPool* pool, Task* task, void* args) {
    struct {
        s16 y;
        s16 x;
    } screen;
    BtlBoss04_EffLightBallSml_UG* ug = task->data;

    BtlStage_WorldToScreen(BtlEnmMgr_GetSpriteStageIndex(&ug->sprite), &screen.x, &screen.y, ug->position.x, ug->position.y,
                           ug->position.z);
    BtlSprite_SetPosition(&ug->sprite, screen.x, screen.y);
    BtlSprite_SetSortKey(&ug->sprite, 0x7FE00FFF);
    BtlSprite_Render(&ug->sprite);
    return 1;
}

static s32 BtlBoss04_EffLightBallSml_UG_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release(task->data);
    return 1;
}

static s32 BtlBoss04_EffLightBallSml_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlBoss04_EffLightBallSml_UG_Init,
        .update     = BtlBoss04_EffLightBallSml_UG_Update,
        .render     = BtlBoss04_EffLightBallSml_UG_Render,
        .cleanup    = BtlBoss04_EffLightBallSml_UG_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}

s32 BtlBoss04_EffLightBallSml_UG_CreateTaskVariant0(BtlBoss04_UG* ug, s32 x, s32 y, s32 z) {
    BtlBoss04EffectVariantArgs effectArgs;
    Vec                        position;

    position.x          = x;
    position.y          = y;
    position.z          = z;
    effectArgs.owner    = &ug->base;
    effectArgs.position = &position;
    effectArgs.variant  = 0;
    return EasyTask_CreateTask(BtlEnmMgr_GetActorPool(&ug->base), &Tsk_BtlBoss04_EffLightBallSml_UG, NULL, 0, NULL,
                               &effectArgs);
}

s32 BtlBoss04_EffLightBallSml_UG_CreateTaskVariant1(BtlBoss04_UG* ug, s32 x, s32 y, s32 z) {
    BtlBoss04EffectVariantArgs effectArgs;
    Vec                        position;

    position.x          = x;
    position.y          = y;
    position.z          = z;
    effectArgs.owner    = &ug->base;
    effectArgs.position = &position;
    effectArgs.variant  = 1;
    return EasyTask_CreateTask(BtlEnmMgr_GetActorPool(&ug->base), &Tsk_BtlBoss04_EffLightBallSml_UG, NULL, 0, NULL,
                               &effectArgs);
}
