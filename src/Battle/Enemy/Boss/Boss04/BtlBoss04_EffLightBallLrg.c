#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss04.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"
#include "SpriteMgr.h"
#include <nitro/fx.h>
#include <nitro/mi/cpumem.h>

typedef struct BtlBoss04_EffLightBallLrg {
    /* 0x00 */ BattleSprite      sprite;
    /* 0x60 */ BattleEnemyActor* owner;
    /* 0x64 */ Vec               position;
    /* 0x70 */ s32               unk_70;
    /* 0x74 */ u8                unk_74[4];
    /* 0x78 */ u32               unk_78;
} BtlBoss04_EffLightBallLrg; // Size: 0x7C

static s32 BtlBoss04_EffLightBallLrg_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlBoss04_EffLightBallLrg = {"Tsk_BtlBoss04_EffLightBallLrg", BtlBoss04_EffLightBallLrg_RunTask,
                                                         sizeof(BtlBoss04_EffLightBallLrg)};

static const BattleSpriteAnim data_ov019_020fa2e8[4] = {
    {4, 6, 5, 0},
    {4, 6, 5, 1},
    {4, 6, 5, 5},
    {4, 6, 5, 2},
};

static s32 BtlBoss04_EffLightBallLrg_Init(TaskPool* pool, Task* task, void* args) {
    BtlBoss04EffectArgs*       effectArgs = args;
    BtlBoss04_EffLightBallLrg* ball       = task->data;

    MI_CpuSet(ball, 0, sizeof(*ball));
    ball->owner    = effectArgs->owner;
    ball->position = *effectArgs->position;
    BtlSprite_LoadFromTable(effectArgs->owner->sprite.sprite.bits_0_1, &ball->sprite, &BtlBoss04_Idens[7], data_ov019_020fa2e8,
                            0, 13, 0);
    BtlSprite_SetAnimFromTable(&ball->sprite, 0, 1);
    return 1;
}

// Nonmatching
static s32 BtlBoss04_EffLightBallLrg_Update(TaskPool* pool, Task* task, void* args) {
    BtlBoss04_EffLightBallLrg* ball  = task->data;
    BattleEnemyActor*          owner = ball->owner;

    if (BtlEnmMgr_IsSpecialActive()) {
        return 0;
    }
    switch (ball->unk_78) {
        case 0:
            if (ball->unk_70 == 0) {
                BtlSprite_SetAnimFromTable(&ball->sprite, 0, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&ball->sprite.sprite) == 0) {
                ball->unk_70++;
            } else {
                ball->unk_70 = 0;
                ball->unk_78++;
            }

            BtlSprite_Update(&ball->sprite);
            return 1;
        case 1:
            if (ball->unk_70 == 0) {
                BtlSprite_SetAnimFromTable(&ball->sprite, 1, 0);
            }
            ball->unk_70++;
            if (BtlEnmMgr_IsSubScreen(&ball->sprite)) {
                if (owner->sprite.animTableIndex == 20) {
                    ball->unk_70 = 0;
                    ball->unk_78++;
                }
                if (BtlEnmAi_IsBusy(owner) || (owner->sprite.animTableIndex == 21)) {
                    ball->unk_70 = 0;
                    ball->unk_78 += 2;
                }
            } else {
                if (owner->sprite.animTableIndex == 21) {
                    ball->unk_70 = 0;
                    ball->unk_78++;
                }
                if (BtlEnmAi_IsBusy(owner) || (owner->sprite.animTableIndex == 29)) {
                    ball->unk_70 = 0;
                    ball->unk_78 += 2;
                }
            }

            BtlSprite_Update(&ball->sprite);
            return 1;
        case 2:
            if (ball->unk_70 == 0) {
                BtlSprite_SetAnimFromTable(&ball->sprite, 2, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&ball->sprite.sprite)) {
                return 0;
            }
            ball->unk_70++;

            BtlSprite_Update(&ball->sprite);
            return 1;
        case 3:
            if (ball->unk_70 == 0) {
                BtlSprite_SetAnimFromTable(&ball->sprite, 3, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&ball->sprite.sprite)) {
                return 0;
            }
            ball->unk_70++;

            BtlSprite_Update(&ball->sprite);
            return 1;
        default:
            BtlSprite_Update(&ball->sprite);
            return 1;
    }
}

static s32 BtlBoss04_EffLightBallLrg_Render(TaskPool* pool, Task* task, void* args) {
    struct {
        s16 y;
        s16 x;
    } screen;
    BtlBoss04_EffLightBallLrg* ball = task->data;

    BtlStage_WorldToScreen(BtlEnmMgr_GetSpriteStageIndex(&ball->sprite), &screen.x, &screen.y, ball->position.x,
                           ball->position.y, ball->position.z);
    BtlSprite_SetPosition(&ball->sprite, screen.x, screen.y);
    BtlSprite_SetSortKey(&ball->sprite, 0x7FDFFFFF);
    BtlSprite_Render(&ball->sprite);
    return 1;
}

static s32 BtlBoss04_EffLightBallLrg_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release(task->data);
    return 1;
}

static s32 BtlBoss04_EffLightBallLrg_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlBoss04_EffLightBallLrg_Init,
        .update     = BtlBoss04_EffLightBallLrg_Update,
        .render     = BtlBoss04_EffLightBallLrg_Render,
        .cleanup    = BtlBoss04_EffLightBallLrg_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}

s32 BtlBoss04_EffLightBallLrg_CreateTask(BattleEnemyActor* enemy, s32 x, s32 y, s32 z) {
    BtlBoss04EffectArgs effectArgs;
    Vec                 position;

    position.x          = x;
    position.y          = y;
    position.z          = z;
    effectArgs.owner    = enemy;
    effectArgs.position = &position;
    return EasyTask_CreateTask(BtlEnmMgr_GetActorPool(enemy), &Tsk_BtlBoss04_EffLightBallLrg, NULL, 0, NULL, &effectArgs);
}
