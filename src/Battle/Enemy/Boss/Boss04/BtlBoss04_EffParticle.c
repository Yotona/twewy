#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss04.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "FixedPoint.h"
#include <nitro/fx.h>
#include <nitro/fx/fx_division.h>
#include <nitro/mi/cpumem.h>

typedef struct BtlBoss04_EffParticle {
    /* 0x00 */ BattleSprite      sprite;
    /* 0x60 */ BattleEnemyActor* owner;
    /* 0x64 */ Vec               vecs[2];
    /* 0x7C */ u8                unk_7C[12];
    /* 0x88 */ s32               unk_88;
    /* 0x8C */ u8                unk_8C[8];
} BtlBoss04_EffParticle; // Size: 0x94

static s32 BtlBoss04_EffParticle_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlBoss04_EffParticle = {"Tsk_BtlBoss04_EffParticle", BtlBoss04_EffParticle_RunTask,
                                                     sizeof(BtlBoss04_EffParticle)};

static const BattleSpriteAnim data_ov019_020fa430[4] = {
    {10, 12, 11, 2},
    {10, 12, 11, 3},
    {10, 12, 11, 4},
    {10, 12, 11, 5},
};

static void func_ov019_020f2284(s32 scalar, Vec* src, Vec* dest) {
    Vec origin;

    origin.x = 0;
    origin.y = 0;
    origin.z = 0;
    Vec_MultAdd(scalar, src, &origin, dest);
}

static s32 BtlBoss04_EffParticle_Init(TaskPool* pool, Task* task, void* args) {
    BtlBoss04EffectArgs*   effectArgs = args;
    BtlBoss04_EffParticle* particle   = task->data;
    BattleStage*           camera     = BtlEnmMgr_GetActorStage((BattleNoiseActor*)effectArgs->owner);

    MI_CpuSet(particle, 0, sizeof(*particle));
    particle->owner   = effectArgs->owner;
    particle->vecs[1] = *effectArgs->position;
    switch (RNG_Next(4)) {
        default:
            break;
        case 0:
            particle->vecs[0].x = I2F_RND(RNG_Next(F2I(camera->width)));
            particle->vecs[0].y = 0;
            particle->vecs[0].z = -I2F(192);
            break;
        case 1:
            particle->vecs[0].x = I2F_RND(RNG_Next(F2I(camera->width)));
            particle->vecs[0].y = I2F(192);
            particle->vecs[0].z = 0;
            break;
        case 2:
            particle->vecs[0].x = -I2F(16);
            particle->vecs[0].y = I2F_RND(RNG_Next(F2I(camera->height)));
            particle->vecs[0].z = -(s32)I2F_RND(RNG_Next(192));
            break;
        case 3:
            particle->vecs[0].x = camera->width + I2F(16);
            particle->vecs[0].y = I2F_RND(RNG_Next(F2I(camera->height)));
            particle->vecs[0].z = -(s32)I2F_RND(RNG_Next(192));
            break;
    }
    u32 engine = effectArgs->owner->sprite.sprite.bits_0_1;
    BtlSprite_LoadFromTable(engine, &particle->sprite, &BtlBoss04_Idens[7], data_ov019_020fa430, RNG_Next(4), 13, 8);
    return 1;
}

static s32 BtlBoss04_EffParticle_Update(TaskPool* pool, Task* task, void* args) {
    Vec                    value;
    BtlBoss04_EffParticle* particle = task->data;
    BattleEnemyActor*      owner    = particle->owner;

    if (BtlEnmMgr_IsSpecialActive()) {
        return 0;
    }
    if (BtlEnmAi_IsBusy(owner)) {
        return 0;
    }
    if ((owner->sprite.animTableIndex == 3) || (owner->sprite.animTableIndex == 26) || (owner->sprite.animTableIndex == 9)) {
        return 0;
    }
    Vec_Sub(&particle->vecs[1], &particle->vecs[0], &value);
    s32 y = Vec_Magnitude(&value);
    Vec_Normalize(&value, &value);
    if ((value.x == 0) && (value.y == 0) && (value.z == 0)) {
        return 0;
    }
    s32 ratio = FX_Divide(-0x9E66, 0x100000);
    func_ov019_020f2284(FX_Mul(ratio, y) + 0xA000, &value, &value);
    Vec_Add(&particle->vecs[0], &value, &particle->vecs[0]);
    if (y < 0x14000) {
        return 0;
    }
    BtlSprite_Update(&particle->sprite);
    particle->unk_88++;
    return 1;
}

static s32 BtlBoss04_EffParticle_Render(TaskPool* pool, Task* task, void* args) {
    s16                    screenX;
    s16                    screenY;
    BtlBoss04_EffParticle* particle = task->data;

    BtlStage_WorldToScreen(BtlEnmMgr_GetSpriteStageIndex(&particle->sprite), &screenX, &screenY, particle->vecs[0].x,
                           particle->vecs[0].y, particle->vecs[0].z);
    s32 warp = 0x7FDFFFFF - particle->vecs[0].y;
    BtlSprite_SetPosition(&particle->sprite, screenX, screenY);
    BtlSprite_SetSortKey(&particle->sprite, warp);
    BtlSprite_Render(&particle->sprite);
    return 1;
}

static s32 BtlBoss04_EffParticle_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release(task->data);
    return 1;
}

static s32 BtlBoss04_EffParticle_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlBoss04_EffParticle_Init,
        .update     = BtlBoss04_EffParticle_Update,
        .render     = BtlBoss04_EffParticle_Render,
        .cleanup    = BtlBoss04_EffParticle_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}

s32 BtlBoss04_EffParticle_CreateTask(BattleEnemyActor* owner, Vec* position) {
    BtlBoss04EffectArgs effectArgs;

    effectArgs.owner    = owner;
    effectArgs.position = position;
    return EasyTask_CreateTask(BtlEnmMgr_GetActorPool(owner), &Tsk_BtlBoss04_EffParticle, NULL, 0, NULL, &effectArgs);
}
