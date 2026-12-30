#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss11.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "Engine/Sound/SndMgr.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlBossPly01_Eff {
    /* 0x00 */ BattleSprite      sprite;
    /* 0x60 */ BattleEnemyActor* owner;
    /* 0x64 */ s16               unk_64;
    /* 0x66 */ s16               unk_66;
    /* 0x68 */ s16               unk_68;
    /* 0x6A */ u8                unk_6A[2];
    /* 0x6C */ s32               unk_6C;
} BtlBossPly01_Eff; // Size: 0x70

static s32 BtlBossPly01_Eff_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlBossPly01_Eff = {"Tsk_BtlBossPly01_Eff", BtlBossPly01_Eff_RunTask, sizeof(BtlBossPly01_Eff)};

static const BattleSpriteAnim data_ov023_020f7754[3] = {
    {20, 22, 21, 0},
    {20, 22, 21, 1},
    {20, 22, 21, 2},
};

static void func_ov023_020f45c4(BtlBossPly01_Eff* effect) {
    BattleEnemyActor* owner = effect->owner;

    if (effect->unk_6C == 0) {
        effect->unk_6C = 1;
        BtlEnmAi_PlaySe(owner, SEIDX_SE_GIRL_AYATSU_BLACKSHADOW);
    }
}

static void func_ov023_020f45f4(BtlBossPly01_Eff* effect) {
    if (effect->unk_6C) {
        effect->unk_6C = 0;
        SndMgr_StopPlayingSE(SEIDX_SE_GIRL_AYATSU_BLACKSHADOW);
    }
}

static s32 BtlBossPly01_Eff_Init(TaskPool* pool, Task* task, void* args) {
    BtlBossPly01_Eff* effect = task->data;
    u32               engine = (*(BattleEnemyActor**)args)->sprite.sprite.bits_0_1;

    MI_CpuSet(effect, 0, sizeof(*effect));
    effect->owner = *(BattleEnemyActor**)args;
    BtlSprite_LoadFromTable(engine, &effect->sprite, &data_ov023_020f776c, data_ov023_020f7754, 0, 23, 0);
    return 1;
}

static s32 BtlBossPly01_Eff_Update(TaskPool* pool, Task* task, void* args) {
    BtlBossPly01_Eff* effect = task->data;
    BattleEnemyActor* owner  = effect->owner;

    BtlEnmMgr_GetSpriteStage(&effect->sprite);
    if (owner->actor.flags & 4) {
        return 0;
    }
    if (data_ov023_020f7c60) {
        func_ov023_020f45f4(effect);
        return 1;
    }
    if (effect->unk_68 <= 2) {
        func_ov023_020f45c4(effect);
    } else {
        func_ov023_020f45f4(effect);
    }
    switch (effect->unk_68) {
        default:
            break;
        case 0:
            if (effect->unk_64 == 0) {
                BtlSprite_SetAnimFromTable(&effect->sprite, 0, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&effect->sprite.sprite)) {
                effect->unk_64 = 0;
                effect->unk_68++;
            } else {
                effect->unk_64++;
            }
            break;
        case 1:
            if (effect->unk_64 == 0) {
                BtlSprite_SetAnimFromTable(&effect->sprite, 1, 0);
                effect->unk_66 = RNG_Next(121) + 60;
            }
            if (effect->unk_64 <= effect->unk_66) {
                effect->unk_64++;
            } else {
                effect->unk_64 = 0;
                effect->unk_68++;
            }
            break;
        case 2:
            if (effect->unk_64 == 0) {
                BtlSprite_SetAnimFromTable(&effect->sprite, 2, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&effect->sprite.sprite)) {
                effect->unk_64 = 0;
                effect->unk_68++;
            } else {
                effect->unk_64++;
            }
            break;
        case 3:
            if (effect->unk_64 == 0) {
                BtlEnmMgr_StopAnim(&effect->sprite);
                effect->unk_66 = RNG_Next(121) + 60;
            }
            if (effect->unk_64 > effect->unk_66) {
                effect->unk_64 = 0;
                effect->unk_68 = 0;
            } else {
                effect->unk_64++;
            }
            break;
    }
    BtlSprite_Update(&effect->sprite);
    return 1;
}

static s32 BtlBossPly01_Eff_Render(TaskPool* pool, Task* task, void* args) {
    s16               screenX;
    s16               screenY;
    BtlBossPly01_Eff* effect = task->data;
    BattleEnemyActor* owner  = effect->owner;

    if (BtlEnmMgr_IsSpecialActive()) {
        return 1;
    }
    BtlStage_WorldToScreen(BtlEnmMgr_GetSpriteStageIndex(&effect->sprite), &screenX, &screenY, owner->actor.position.x,
                           owner->actor.position.y, owner->actor.position.z);
    s32 warp = 0x80000FFF - owner->actor.position.y;
    BtlSprite_SetPosition(&effect->sprite, screenX, screenY);
    BtlSprite_SetSortKey(&effect->sprite, warp);
    BtlSprite_Render(&effect->sprite);
    return 1;
}

static s32 BtlBossPly01_Eff_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlBossPly01_Eff* effect = task->data;

    BtlSprite_Release(&effect->sprite);
    func_ov023_020f45f4(effect);
    return 1;
}

static s32 BtlBossPly01_Eff_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlBossPly01_Eff_Init,
        .update     = BtlBossPly01_Eff_Update,
        .render     = BtlBossPly01_Eff_Render,
        .cleanup    = BtlBossPly01_Eff_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}

s32 BtlBossPly01_Eff_CreateTask(BtlBossPlayer01_RG* rg) {
    BattleEnemyActor* params = &rg->base;

    return EasyTask_CreateTask(BtlEnmMgr_GetActorPool(&rg->base), &Tsk_BtlBossPly01_Eff, NULL, 0, NULL, &params);
}
