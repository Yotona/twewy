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

typedef struct BtlArmElement {
    /* 0x000 */ BattleSprite sprites[8];
    /* 0x300 */ void (*action)(struct BtlArmElement* element);
    /* 0x304 */ s16  phase;
    /* 0x306 */ s16  timer;
    /* 0x308 */ BOOL facing;
    /* 0x30C */ BOOL active;
} BtlArmElement; // Size: 0x310

static void BtlArm_Element_LoadSprite(BattleSprite* sprite, u16 animation, BOOL isLeft);
static void BtlArm_Element_Strike(BtlArmElement* element);
static s32  BtlArm_Element_Init(TaskPool* pool, Task* task, void* args);
static s32  BtlArm_Element_Update(TaskPool* pool, Task* task, void* args);
static s32  BtlArm_Element_Render(TaskPool* pool, Task* task, void* args);
static s32  BtlArm_Element_Destroy(TaskPool* pool, Task* task, void* args);
static s32  BtlArm_Element_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlArm_Element = {"Tsk_BtlArm_Element", BtlArm_Element_RunTask, sizeof(BtlArmElement)};

static void BtlArm_Element_LoadSprite(BattleSprite* sprite, u16 animation, BOOL isLeft) {
    s32 screenX;

    if (isLeft) {
        screenX = 64;
    } else {
        screenX = 192;
    }
    BtlSprite_LoadDirect(1, sprite, &Iden_BtlPly02, 34, 36, 35, 44, animation);
    BtlSprite_SetAnim(sprite, animation, 1);
    BtlSprite_SetPriority(sprite, 0);
    BtlSprite_SetPosition(sprite, screenX, 96);
}

static void BtlArm_Element_Strike(BtlArmElement* element) {
    BattleAttackInfo  attack;
    BattleEnemyActor* enemy;
    BattleActor*      partner;

    attack = *(BtlHit_GetAttackInfo(24));
    if (BtlAbility_IsActive(33)) {
        attack.flags.bits.statusEffect = BtlAbility_GetValue(33);
    }
    partner = gBattle->partner;
    enemy   = BtlList_GetHead(&gBattle->enemiesSub);
    if (enemy != NULL) {
        do {
#ifdef REGION_USA
            s32 facing = element->facing;
#else
            s32 facing = gBattle->partner->isFlipped == 0 ? 1 : 0;
#endif
            if (BtlMgr_IsTargetOnSide(enemy, facing)) {
                BtlHit_AttackActor(&attack, &partner->baseArgs, &enemy->actor, partner->position.x);
            }
            enemy = BtlList_GetNext(&enemy->node);
        } while (enemy != NULL);
    }
    if (SpriteMgr_IsAnimationFinished(&element->sprites[3].sprite)) {
        element->active = FALSE;
    }
}

static s32 BtlArm_Element_Init(TaskPool* pool, Task* task, void* args) {
    BOOL           facing;
    s32            panX;
    BtlArmElement* element = task->data;

    MI_CpuSet(element, 0, sizeof(BtlArmElement));
    if (gBattle->partner->isFlipped == FALSE) {
        facing = TRUE;
    } else {
        facing = FALSE;
    }
    element->facing = facing;
    element->active = TRUE;
    element->action = BtlArm_Element_Strike;
    element->phase  = 0;
    element->timer  = 0;
    BtlArm_Element_LoadSprite(&element->sprites[0], 2, element->facing);
    BtlArm_Element_LoadSprite(&element->sprites[1], 3, element->facing);
    BtlArm_Element_LoadSprite(&element->sprites[2], 4, element->facing);
    BtlArm_Element_LoadSprite(&element->sprites[3], 5, element->facing);
    BtlArm_Element_LoadSprite(&element->sprites[4], 6, element->facing);
    BtlArm_Element_LoadSprite(&element->sprites[5], 7, element->facing);
    BtlArm_Element_LoadSprite(&element->sprites[6], 8, element->facing);
    BtlArm_Element_LoadSprite(&element->sprites[7], 9, element->facing);
    if (element->facing) {
        panX = 64;
    } else {
        panX = 192;
    }
    BtlSe_PlayPanned(SEIDX_SE_JOSHUA_BEAM_ANGEL, panX);
    return 1;
}

static s32 BtlArm_Element_Update(TaskPool* pool, Task* task, void* args) {
    BtlArmElement* element = task->data;

    if (gBattle->flags & (BATTLE_FLAG_SPECIAL | BATTLE_FLAG_FEAT)) {
        return 0;
    }
    if (element->action != NULL) {
        element->action(element);
    }
    for (s32 i = 0; i < 8; i++) {
        BtlSprite_Update(&element->sprites[i]);
    }
    return element->active;
}

static s32 BtlArm_Element_Render(TaskPool* pool, Task* task, void* args) {
    BtlArmElement* element = task->data;

    for (s32 i = 0; i < 8; i++) {
        BtlSprite_Render(&element->sprites[i]);
    }
    return 1;
}

static s32 BtlArm_Element_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlArmElement* element = task->data;

    for (s32 i = 0; i < 8; i++) {
        BtlSprite_Release(&element->sprites[i]);
    }
    return 1;
}

static s32 BtlArm_Element_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlArm_Element_Init,
        .update     = BtlArm_Element_Update,
        .render     = BtlArm_Element_Render,
        .cleanup    = BtlArm_Element_Destroy,
    };
    return stages.iter[stage](pool, task, args);
}

void BtlArm_Element_CreateTask(void) {
    EasyTask_CreateTask(&gBattle->commonPool, &Tsk_BtlArm_Element, NULL, 0, NULL, NULL);
}
