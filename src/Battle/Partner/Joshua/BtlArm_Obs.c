#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Partner/Joshua.h"
#include "Battle/Psych/BtlAbility.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "SpriteMgr.h"
#include <nitro/fx.h>
#include <nitro/mi/cpumem.h>

struct BtlArmObstaclePattern {
    /* 0x0 */ u16 unk0;
    /* 0x2 */ u16 unk2;
    /* 0x4 */ u16 unk4;
    /* 0x6 */ u16 unk6;
    /* 0x8 */ u16 unk8;
    /* 0xA */ u16 unkA;
    /* 0xC */ u16 unkC;
}; // Size: 0xE

typedef struct BtlArmObstacleArgs {
    s32               engine;
    u16               variant;
    s16               attackParam;
    BattleEnemyActor* owner;
    struct {
        fx32 x;
        fx32 y;
    } position;
    s32 delay;
} BtlArmObstacleArgs;

typedef struct BtlArmObs {
    /* 0x00 */ BattleSprite       sprites[3];
    /* 0x120 */ BattleActor       actor;
    /* 0x19C */ BattleEnemyActor* owner;
    /* 0x1A0 */ u16               unk_1A0;
    /* 0x1A2 */ u16               unk_1A2;
    /* 0x1A4 */ s16               unk_1A4;
    /* 0x1A6 */ u8                unk_1A6[0x2];
    /* 0x1A8 */ void*             unk_1A8;
    /* 0x1AC */ s16               unk_1AC;
    /* 0x1AE */ s16               unk_1AE;
    /* 0x1B0 */ s32               unk_1B0;
    /* 0x1B4 */ s32               unk_1B4;
    /* 0x1B8 */ s32               unk_1B8;
#ifdef REGION_USA
    /* 0x1BC */ s32 facingAtSpawn;
#endif
    s32 active;
} BtlArmObs; // Size: 0x1C4 in USA, 0x1C0 in JP

static void BtlArm_Obs_SetState(BtlArmObs* obs, void (*state)(BtlArmObs*));
static void BtlArm_Obs_HitEnemy(u16 attackId, void* target);
#ifdef REGION_USA
static void BtlArm_Obs_HitEnemiesOnSide(s32 facing);
#else
static void BtlArm_Obs_HitEnemiesOnSide(void);
#endif
static void func_ov005_020e9d28(BtlArmObs* obs);
static void func_ov005_020e9db0(BtlArmObs* obs);
static void func_ov005_020e9e58(BtlArmObs* obs);
static s32  BtlArm_Obs_Init(TaskPool* pool, Task* task, void* args);
static s32  BtlArm_Obs_Update(TaskPool* pool, Task* task, void* args);
static s32  BtlArm_Obs_Render(TaskPool* pool, Task* task, void* args);
static s32  BtlArm_Obs_Destroy(TaskPool* pool, Task* task, void* args);
static s32  BtlArm_Obs_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlArm_Obs = {"Tsk_BtlArm_Obs", BtlArm_Obs_RunTask, sizeof(BtlArmObs)};

static const struct BtlArmObstaclePattern data_ov005_020f0288[10] = {
    {45, 47, 46, 48, 0, 2, 18},
    {45, 47, 46, 48, 1, 2, 18},
    {45, 47, 46, 48, 2, 2, 18},
    {49, 51, 50, 52, 0, 3, 19},
    {49, 51, 50, 52, 1, 3, 19},
    {45, 47, 46, 48, 3, 3, 20},
    {49, 51, 50, 52, 2, 3, 21},
    {45, 47, 46, 48, 4, 4, 22},
    {53, 55, 54, 56, 0, 5, 23},
    {57, 59, 58, 60, 0, 5, 23},
};

static void BtlArm_Obs_SetState(BtlArmObs* obs, void (*state)(BtlArmObs*)) {
    obs->unk_1A8 = state;
    obs->unk_1AC = 0;
    obs->unk_1AE = 0;
}

static void BtlArm_Obs_HitEnemy(u16 attackId, void* target) {
    BattleAttackInfo attack;
    BattleActor*     partner;

    attack = *(BtlHit_GetAttackInfo(attackId));
    if (BtlAbility_IsActive(33)) {
        attack.flags.bits.statusEffect = BtlAbility_GetValue(33);
    }
    partner = gBattle->partner;
    BtlHit_AttackActor(&attack, &partner->baseArgs, target, partner->position.x);
}

#ifdef REGION_USA
static void BtlArm_Obs_HitEnemiesOnSide(s32 facing)
#else
static void BtlArm_Obs_HitEnemiesOnSide(void)
#endif
{
    BattleEnemyActor* enemy;

    enemy = BtlList_GetHead(&gBattle->enemiesSub);
    if (enemy == NULL) {
        return;
    }
    do {
#ifdef REGION_JP
        s32 facing = gBattle->partner->isFlipped == 0 ? 1 : 0;
#endif
        if (BtlMgr_IsTargetOnSide(enemy, facing)) {
            BtlArm_Obs_HitEnemy(23, enemy);
        }
        enemy = BtlList_GetNext(&enemy->node);
    } while (enemy != NULL);
}

static void func_ov005_020e9d28(BtlArmObs* obs) {

    obs->actor.zVelocity = 0;
    switch (obs->unk_1AC) {
        case 0:
            if (obs->unk_1AE == 0) {
                obs->unk_1AE = (obs->unk_1A4);
            }
            obs->unk_1AE = (obs->unk_1AE - 1);
            if ((obs->unk_1AE) > 0) {
                return;
            }
            obs->unk_1AC = (obs->unk_1AC + 1);
            obs->unk_1AE = 0;
            return;
        case 1:
            obs->unk_1B4 = 1;
            obs->unk_1B8 = 1;
            BtlArm_Obs_SetState(obs, func_ov005_020e9db0);
            return;
    }
}

static void func_ov005_020e9db0(BtlArmObs* obs) {
    s32 facing;

    if ((obs->actor.position.z) < 0) {
        return;
    }
    if (obs->unk_1B0 == 0) {
        BtlObsMgr_PlaySe(1, obs->unk_1A0, obs->actor.position.x);
        if (obs->unk_1A2 == 23) {
#ifdef REGION_USA
            BtlArm_Obs_HitEnemiesOnSide(obs->facingAtSpawn);
#else
            BtlArm_Obs_HitEnemiesOnSide();
#endif
        } else {
            if (gBattle->partner->isFlipped == 0) {
                facing = 1;
            } else {
                facing = 0;
            }
            if (BtlMgr_IsTargetOnSide(obs->owner, facing)) {
                BtlArm_Obs_HitEnemy(obs->unk_1A2, obs->owner);
            }
        }
    }
    BtlArm_Obs_SetState(obs, func_ov005_020e9e58);
}

static void func_ov005_020e9e58(BtlArmObs* obs) {
    if (obs->unk_1AE < 10) {
        obs->unk_1B8 = obs->unk_1B8 == 0;
    } else if (obs->unk_1AE % 3 == 0) {
        obs->unk_1B8 = 1;
    } else {
        obs->unk_1B8 = 0;
    }

    if (obs->unk_1AE > 20) {
        obs->unk_1B8 = 0;
        obs->active  = 0;
    } else {
        obs->unk_1AE++;
    }
}

static s32 BtlArm_Obs_Init(TaskPool* pool, Task* task, void* args) {
    const BtlArmObstacleArgs* params = args;
    BtlArmObs*                obs;
#ifdef REGION_USA
    s32 var_r3;
#endif
    const struct BtlArmObstaclePattern* temp_r5;
    u16                                 temp_r1;

    obs = (BtlArmObs*)(task->data);
    MI_CpuSet(obs, 0, sizeof(*obs));
    BtlObsMgr_InitActor(&obs->actor, params->variant);
#ifdef REGION_USA
    var_r3 = 0;
#endif
    obs->unk_1A0 = params->variant;
    obs->owner   = params->owner;
    obs->unk_1A4 = params->attackParam;
    obs->unk_1B0 = params->delay;
    obs->unk_1B4 = 0;
    obs->unk_1B8 = 0;
#ifdef REGION_USA
    if (gBattle->partner->isFlipped == 0) {
        var_r3 = 1;
    }
    obs->facingAtSpawn = var_r3;
#endif
    obs->active           = 1;
    obs->actor.position.x = params->position.x;
    obs->actor.position.y = params->position.y;
    obs->actor.position.z = -0x80000;
    BtlArm_Obs_SetState(obs, func_ov005_020e9d28);
    temp_r1 = obs->unk_1A0;
    temp_r5 = &data_ov005_020f0288[temp_r1];
    BtlSprite_LoadDirect(params->engine, &obs->sprites[0], &Iden_BtlPly02, data_ov005_020f0288[temp_r1].unk0, temp_r5->unk2,
                         temp_r5->unk4, temp_r5->unk6, temp_r5->unk8);
    BtlSprite_SetAnim(&obs->sprites[0], temp_r5->unk8, 0);
    BtlHit_LoadSpark(params->engine, &obs->sprites[1], temp_r5->unkA);
    obs->unk_1A2 = temp_r5->unkC;
    BtlSprite_LoadDirect(params->engine, &obs->sprites[2], &Iden_BtlPly02, 0x1F, 0x21, 0x20, 0x2CU, 0);
    BtlSprite_SetAnim(&obs->sprites[2], 0, 1);
    BtlSprite_SetPriority(&obs->sprites[2], 0);
    BtlSe_PlayAtSubX(SEIDX_SE_JOSHUA_OBJ_FALL, obs->actor.position.x);
    return 1;
}

static s32 BtlArm_Obs_Update(TaskPool* pool, Task* task, void* args) {
    BtlArmObs* obs;
    s32 (*temp_r1)(BattleSprite*);

    obs = (BtlArmObs*)(task->data);
    if (gBattle->flags & (BATTLE_FLAG_SPECIAL | BATTLE_FLAG_FEAT)) {
        return 0;
    }
    temp_r1 = ((s32(*)(BattleSprite*))obs->unk_1A8);
    if (temp_r1 != NULL) {
        temp_r1(&obs->sprites[0]);
    }
    BtlActor_UpdatePhysics(&obs->actor);
    if (obs->unk_1B4) {
        if (SpriteMgr_IsAnimationFinished(&obs->sprites[2].sprite)) {
            obs->unk_1B4 = 0;
        }
        BtlSprite_Update(&obs->sprites[2]);
    }
    BtlSprite_Update(&obs->sprites[0]);
    BtlSprite_Update(&obs->sprites[1]);
    return (obs->active);
}

static s32 BtlArm_Obs_Render(TaskPool* pool, Task* task, void* args) {
    BtlArmObs* obs;
    s32        temp_r1;
    s32        var_r0;

    obs = (BtlArmObs*)(task->data);
    if (obs->unk_1B8) {
        BtlActor_Render(&obs->actor, &obs->sprites[0]);
        BtlHit_DrawSparkOnActor(&obs->sprites[1], &obs->actor);
    }
    if (obs->unk_1B4) {
        temp_r1 = obs->actor.position.x;
        if ((obs->sprites[2].sprite.bits_0_1) == 1) {
            var_r0 = BtlStage_ToScreenX(1, temp_r1);
        } else {
            var_r0 = BtlStage_ToScreenX(0, temp_r1);
        }
        BtlSprite_SetPosition(&obs->sprites[2], var_r0, 0x60);
        BtlSprite_SetSortKey(&obs->sprites[2], 0x7FFFFFFF - obs->actor.position.y);
        BtlSprite_Render(&obs->sprites[2]);
    }
    return 1;
}

static s32 BtlArm_Obs_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlArmObs* obs;

    obs = (BtlArmObs*)(task->data);
    BtlSprite_Release(&obs->sprites[0]);
    BtlSprite_Release(&obs->sprites[1]);
    BtlSprite_Release(&obs->sprites[2]);
    return 1;
}

static s32 BtlArm_Obs_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlArm_Obs_Init,
        .update     = BtlArm_Obs_Update,
        .render     = BtlArm_Obs_Render,
        .cleanup    = BtlArm_Obs_Destroy,
    };
    return stages.iter[stage](pool, task, args);
}

void BtlArm_Obs_CreateOnEnemy(BattleEnemyActor* enemy, u32 group, s32 variant, s16 attackParam) {
    BtlArmObstacleArgs params;
    s32                offsetX;
    s32                offsetY;

    switch (group) {
        case 4:
            params.variant = 7;
            break;
        case 3:
            params.variant = 6;
            break;
        case 2:
            params.variant = 5;
            break;
        case 1:
            params.variant = variant % 2 + 3;
            break;
        default:
        case 0:
            params.variant = variant % 3;
            break;
    }
    params.attackParam = attackParam;
    params.owner       = enemy;
    params.engine      = 1;
    offsetX            = -enemy->actor.radius + RNG_Next(enemy->actor.radius * 2 + 1);
    params.position.x  = enemy->actor.position.x + offsetX * FX32_ONE;
    offsetY            = -(enemy->actor.radius / 2) + RNG_Next((enemy->actor.radius / 2) * 2 + 1);
    params.position.y  = enemy->actor.position.y + offsetY * FX32_ONE;
    params.delay       = 0;
    EasyTask_CreateTask(&gBattle->subPool, &Tsk_BtlArm_Obs, NULL, 0, NULL, &params);
}

void BtlArm_Obs_CreateTask(void) {
    BtlArmObstacleArgs params;

    params.variant     = RNG_Next(2) + 8;
    params.attackParam = 0;
    params.owner       = 0;
    params.delay       = 0;
    params.engine      = 1;
    if (gBattle->partner->isFlipped == 0) {
        params.position.x = gBattle->stages[1].width / 4;
    } else {
        params.position.x = (gBattle->stages[1].width / 4) * 3;
    }
    params.position.y = (gBattle->stages[1].height / 2);
    EasyTask_CreateTask(&gBattle->subPool, &Tsk_BtlArm_Obs, NULL, 0, NULL, &params);
}
