#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/Boss/Boss01.h"
#include "Battle/Enemy/BtlEnm/BtlEnm000.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlObs_RG {
    /* 0x000 */ BattleEnemyActor base;
    /* 0x1C0 */ u16              unk_1C0;
    /* 0x1C2 */ u16              unk_1C2;
    /* 0x1C4 */ char             unk_1C4[0x284 - 0x1C4];
    /* 0x284 */ BattleAttackArgs unk_284;
    /* 0x28C */ void (*unk_28C)(struct BtlObs_RG*);
    /* 0x290 */ u16 unk_290;
    /* 0x292 */ s16 unk_292;
    /* 0x294 */ u32 unk_294;
} BtlObs_RG; // Size: 0x298

typedef struct {
    u16               unused;
    u16               unk_2;
    u32               unk_4;
    u32               unk_8;
    BattleAttackArgs* unk_C;
} BtlObs_RG_Args;

static s32  BtlObs_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);
static void BtlObs_RG_StateFall(BtlObs_RG* obs);

static const TaskHandle Tsk_BtlObs_RG = {"Tsk_BtlObs_RG", BtlObs_RG_RunTask, sizeof(BtlObs_RG)};

static void BtlObs_RG_SetState(BtlObs_RG* obs, void (*arg1)(BtlObs_RG*)) {
    obs->unk_28C = arg1;
    obs->unk_290 = 0;
    obs->unk_292 = 0;
}

static void BtlObs_RG_StateIdle(BtlObs_RG* obs) {
    return;
}

static void BtlObs_RG_StateHit(BtlObs_RG* obs) {
    obs->base.actor.flags |= ACTOR_FLAG_STAGGERED | ACTOR_FLAG_DEFEATED;
    BtlEnmAi_RemoveFromSubList(&obs->base);

    if (gBattle->lockOnTarget == obs) {
        gBattle->lockOnTarget = NULL;
    }

    if (obs->base.flags18C & 0x1000) {
        obs->unk_294 = 0;
        return;
    }

    if (func_ov009_020fa71c(&obs->unk_1C0) != 0) {
        BtlEff_Bomb_CreateTaskDefault(233, &obs->unk_284, obs->base.actor.position.x, obs->base.actor.position.y,
                                      obs->base.actor.position.z);
        obs->unk_294 = 0;
    } else {
        BtlObs_RG_SetState(obs, BtlObs_RG_StateFall);
    }
}

static void BtlObs_RG_StateFall(BtlObs_RG* obs) {
    BattleActor* temp_r5 = gBattle->partner;

    if (obs->unk_292 == 0) {
        if (obs->unk_1C2 == 0) {
            BtlSprite_SetAnimFromTable(&obs->base.sprite, 1, 0);
        }

        obs->base.actor.xVelocity = (obs->base.actor.position.x >= temp_r5->position.x) ? 0x5000 : -0x5000;
        obs->base.actor.yVelocity = 0;
        obs->base.actor.zVelocity = 0;
    }
    if ((obs->base.actor.position.z == 0) && (obs->base.actor.zVelocity == 0)) {
        obs->unk_294 = 0;
    } else {
        obs->unk_292++;
    }
}

static s32 BtlObs_RG_Init(TaskPool* pool, Task* task, void* args) {
    BtlObs_RG_Args* spawnArgs = (BtlObs_RG_Args*)args;
    BtlObs_RG*      obs       = task->data;

    MI_CpuSet(obs, 0, sizeof(BtlObs_RG));

    obs->unk_284 = *spawnArgs->unk_C;

    BtlObsMgr_LoadSprite(1, &obs->base.sprite, spawnArgs->unk_2);
    BtlObsMgr_InitActor(&obs->base.actor, spawnArgs->unk_2);
    obs->unk_1C2 = spawnArgs->unk_2;

    if (RNG_Next(2) != 0) {
        BtlSprite_SetFlip(&obs->base.sprite, 1);
    }

    BtlEnmAi_AddToSubList(&obs->base);
    obs->unk_294 = 1;
    BtlObs_RG_SetState(obs, BtlObs_RG_StateIdle);
    return 1;
}

static s32 BtlObs_RG_Update(TaskPool* pool, Task* task, void* args) {
    BtlObs_RG* obs = task->data;

    if (gBattle->flags & BATTLE_FLAG_SPECIAL) {
        return 1;
    }

    s32 temp = BtlActor_PopPendingCommand(&obs->base.actor);
    if ((temp == 1) || (temp == 3)) {
        BtlObs_RG_SetState(obs, BtlObs_RG_StateHit);
    }

    if (obs->unk_28C != NULL) {
        obs->unk_28C(obs);
    }

    BtlActor_UpdatePhysics(&obs->base.actor);
    BtlSprite_Update(&obs->base.sprite);
    return obs->unk_294;
}

static s32 BtlObs_RG_Render(TaskPool* pool, Task* task, void* args) {
    BtlObs_RG* obs = task->data;

    if (func_ov003_0208656c() == 0) {
        return 1;
    }
    BtlActor_Render(&obs->base.actor, &obs->base.sprite);
    return 1;
}

static s32 BtlObs_RG_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlObs_RG* obs = task->data;

    BtlSprite_Release(&obs->base.sprite);
    BtlEnmAi_RemoveFromSubList(&obs->base);
    if (gBattle->lockOnTarget == obs) {
        gBattle->lockOnTarget = NULL;
    }
    return 1;
}

static s32 BtlObs_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages data_ov016_02129148 = {
        .initialize = BtlObs_RG_Init,
        .update     = BtlObs_RG_Update,
        .render     = BtlObs_RG_Render,
        .cleanup    = BtlObs_RG_Destroy,
    };
    return data_ov016_02129148.iter[stage](pool, task, args);
}

s32 BtlObs_RG_CreateTask(u16 arg0, void* arg1) {
    BtlObs_RG_Args args;
    args.unk_C = arg1;
    args.unk_2 = arg0;
    return EasyTask_CreateTask(&gBattle->subPool, &Tsk_BtlObs_RG, NULL, 0, NULL, &args);
}