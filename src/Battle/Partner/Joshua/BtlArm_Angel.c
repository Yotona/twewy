#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Partner/Joshua.h"
#include "Battle/Psych/BtlAbility.h"
#include "Engine/EasyTask.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlArmAngel {
    /* 0x000 */ BattleSprite sprites[4];
    /* 0x180 */ void (*action)(struct BtlArmAngel* angel);
    /* 0x184 */ s16  phase;
    /* 0x186 */ s16  timer;
    /* 0x188 */ BOOL active;
} BtlArmAngel; // Size: 0x18C

static void BtlArm_Angel_LoadSprite(BattleSprite* sprite, u16 animation, s32 isLeft);
static void BtlArm_Angel_Strike(BtlArmAngel* angel);
static s32  BtlArm_Angel_Init(TaskPool* pool, Task* task, void* args);
static s32  BtlArm_Angel_Update(TaskPool* pool, Task* task, void* args);
static s32  BtlArm_Angel_Render(TaskPool* pool, Task* task, void* args);
static s32  BtlArm_Angel_Destroy(TaskPool* pool, Task* task, void* args);
static s32  BtlArm_Angel_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlArm_Angel = {"Tsk_BtlArm_Angel", BtlArm_Angel_RunTask, sizeof(BtlArmAngel)};

static void BtlArm_Angel_LoadSprite(BattleSprite* sprite, u16 animation, s32 isLeft) {
    BOOL flipped;
    s32  screenX;

    if (isLeft) {
        screenX = 64;
    } else {
        screenX = 192;
    }
    BtlSprite_LoadDirect(1, sprite, &Iden_BtlPly02, 37, 39, 38, 44, animation);
    BtlSprite_SetAnim(sprite, animation, 1);
    if (isLeft == FALSE) {
        flipped = TRUE;
    } else {
        flipped = FALSE;
    }
    BtlSprite_SetFlip(sprite, flipped);
    BtlSprite_SetPriority(sprite, 0);
    BtlSprite_SetPosition(sprite, screenX, 96);
    BtlSprite_SetSortKey(sprite, 0);
}

static void BtlArm_Angel_Strike(BtlArmAngel* angel) {
    BattleAttackInfo  attack;
    BattleEnemyActor* enemy;
    BattleActor*      partner;

    attack = *(BtlHit_GetAttackInfo(25));
    if (BtlAbility_IsActive(33)) {
        attack.flags.bits.statusEffect = BtlAbility_GetValue(33);
    }
    partner = gBattle->partner;
    enemy   = BtlList_GetHead(&gBattle->enemiesSub);
    if (enemy != NULL) {
        do {
            BtlHit_AttackActor(&attack, &partner->baseArgs, &enemy->actor, partner->position.x);
            enemy = BtlList_GetNext(&enemy->node);
        } while (enemy != NULL);
    }
    if (SpriteMgr_IsAnimationFinished(&angel->sprites[0].sprite)) {
        angel->active = FALSE;
    }
}

static s32 BtlArm_Angel_Init(TaskPool* pool, Task* task, void* args) {
    BtlArmAngel* angel = task->data;

    MI_CpuSet(angel, 0, sizeof(BtlArmAngel));
    angel->active = TRUE;
    angel->action = BtlArm_Angel_Strike;
    angel->phase  = 0;
    angel->timer  = 0;
    BtlArm_Angel_LoadSprite(&angel->sprites[0], 0, 1);
    BtlArm_Angel_LoadSprite(&angel->sprites[1], 0, 0);
    BtlArm_Angel_LoadSprite(&angel->sprites[2], 1, 1);
    BtlArm_Angel_LoadSprite(&angel->sprites[3], 1, 0);
    BtlSe_Play(SEIDX_SE_JOSHUA_BEAM_SP);
    return 1;
}

static s32 BtlArm_Angel_Update(TaskPool* pool, Task* task, void* args) {
    BtlArmAngel* angel = task->data;

    if (gBattle->flags & (BATTLE_FLAG_SPECIAL | BATTLE_FLAG_FEAT)) {
        return 0;
    }
    if (angel->action != NULL) {
        angel->action(angel);
    }
    BtlSprite_Update(&angel->sprites[0]);
    BtlSprite_Update(&angel->sprites[1]);
    BtlSprite_Update(&angel->sprites[2]);
    BtlSprite_Update(&angel->sprites[3]);
    return angel->active;
}

static s32 BtlArm_Angel_Render(TaskPool* pool, Task* task, void* args) {
    BtlArmAngel* angel = task->data;

    BtlSprite_Render(&angel->sprites[0]);
    BtlSprite_Render(&angel->sprites[1]);
    BtlSprite_Render(&angel->sprites[2]);
    BtlSprite_Render(&angel->sprites[3]);
    return 1;
}

static s32 BtlArm_Angel_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlArmAngel* angel = task->data;

    BtlSprite_Release(&angel->sprites[0]);
    BtlSprite_Release(&angel->sprites[1]);
    BtlSprite_Release(&angel->sprites[2]);
    BtlSprite_Release(&angel->sprites[3]);
    return 1;
}

static s32 BtlArm_Angel_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlArm_Angel_Init,
        .update     = BtlArm_Angel_Update,
        .render     = BtlArm_Angel_Render,
        .cleanup    = BtlArm_Angel_Destroy,
    };
    return stages.iter[stage](pool, task, args);
}

void BtlArm_Angel_CreateTask(void) {
    EasyTask_CreateTask(&gBattle->commonPool, &Tsk_BtlArm_Angel, NULL, 0, NULL, NULL);
}
