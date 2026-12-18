#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Partner/Joshua.h"
#include "Engine/EasyTask.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlArmLaser {
    /* 0x00 */ BattleSprite sprites[2];
    /* 0xC0 */ BattleActor* target;
    /* 0xC4 */ s32          x;
    /* 0xC8 */ s32          y;
    /* 0xCC */ void (*action)(struct BtlArmLaser* laser);
    /* 0xD0 */ s16  phase;
    /* 0xD2 */ s16  timer;
    /* 0xD4 */ BOOL active;
} BtlArmLaser; // Size: 0xD8

static void BtlArm_Laser_Strike(BtlArmLaser* laser);
static s32  BtlArm_Laser_Init(TaskPool* pool, Task* task, void* args);
static s32  BtlArm_Laser_Update(TaskPool* pool, Task* task, void* args);
static s32  BtlArm_Laser_Render(TaskPool* pool, Task* task, void* args);
static s32  BtlArm_Laser_Destroy(TaskPool* pool, Task* task, void* args);
static s32  BtlArm_Laser_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlArm_Laser = {"Tsk_BtlArm_Laser", BtlArm_Laser_RunTask, sizeof(BtlArmLaser)};

static const BattleSpriteAnim data_ov005_020f0330[2] = {
    {34, 36, 35, 0},
    {34, 36, 35, 1},
};

static void BtlArm_Laser_Strike(BtlArmLaser* laser) {
    BattleActor* partner;

    if (laser->phase == 0) {
        partner = gBattle->partner;
        BtlHit_AttackActor(BtlHit_GetAttackInfo(26), &partner->baseArgs, laser->target, partner->position.x);
        laser->phase++;
    }
    if (SpriteMgr_IsAnimationFinished(&laser->sprites[1].sprite)) {
        laser->active = FALSE;
    }
}

// Nonmatching
static s32 BtlArm_Laser_Init(TaskPool* pool, Task* task, void* args) {
    BattleActor* owner = args;
    BtlArmLaser* laser = task->data;

    MI_CpuSet(laser, 0, sizeof(BtlArmLaser));
    laser->target = args;
    laser->x      = owner->position.x;
    laser->y      = owner->position.y;
    laser->active = TRUE;
    laser->action = BtlArm_Laser_Strike;
    laser->timer = laser->phase = 0;
    BtlSprite_LoadFromTable(1, &laser->sprites[0], &Iden_BtlPly02, data_ov005_020f0330, 0, 44, 16);
    BtlSprite_SetAnimFromTable(&laser->sprites[0], 0, 1);
    BtlSprite_LoadFromTable(1, &laser->sprites[1], &Iden_BtlPly02, data_ov005_020f0330, 1, 44, 52);
    BtlSprite_SetAnimFromTable(&laser->sprites[1], 1, 1);
    BtlSe_PlayAtSubX(SEIDX_SE_JOSHUA_BEAM, laser->x);
    return 1;
}

static s32 BtlArm_Laser_Update(TaskPool* pool, Task* task, void* args) {
    BtlArmLaser* laser = task->data;

    if (gBattle->flags & (BATTLE_FLAG_SPECIAL | BATTLE_FLAG_FEAT)) {
        return 0;
    }
    if (laser->action != NULL) {
        laser->action(laser);
    }
    BtlSprite_Update(&laser->sprites[0]);
    BtlSprite_Update(&laser->sprites[1]);
    return laser->active;
}

static s32 BtlArm_Laser_Render(TaskPool* pool, Task* task, void* args) {
    BtlArmLaser* laser = task->data;
    s32          screenX;
    s32          screenY;

    screenX = BtlStage_ToScreenX(1, laser->x);
    screenY = BtlStage_ToScreenY(1, laser->y, 0);
    BtlSprite_SetPosition(&laser->sprites[0], screenX, 96);
    BtlSprite_SetSortKey(&laser->sprites[0], 0x7FFFFFFD - laser->y);
    BtlSprite_Render(&laser->sprites[0]);
    BtlSprite_SetPosition(&laser->sprites[1], screenX, screenY);
    BtlSprite_SetSortKey(&laser->sprites[1], 0x7FFFFFFE - laser->y);
    BtlSprite_Render(&laser->sprites[1]);
    return 1;
}

static s32 BtlArm_Laser_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlArmLaser* laser = task->data;

    BtlSprite_Release(&laser->sprites[0]);
    BtlSprite_Release(&laser->sprites[1]);
    return 1;
}

static s32 BtlArm_Laser_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlArm_Laser_Init,
        .update     = BtlArm_Laser_Update,
        .render     = BtlArm_Laser_Render,
        .cleanup    = BtlArm_Laser_Destroy,
    };
    return stages.iter[stage](pool, task, args);
}

void BtlArm_Laser_CreateTask(BattleEnemyActor* target) {
    EasyTask_CreateTask(&gBattle->commonPool, &Tsk_BtlArm_Laser, NULL, 0, NULL, target);
}
