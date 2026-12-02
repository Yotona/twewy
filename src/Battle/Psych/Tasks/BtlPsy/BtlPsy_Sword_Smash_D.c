#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackQueue.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "SndMgr.h"
#include "SndMgrSeIdx.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsySmash {
    /* 0x00 */ BattlePsych* effect;
    /* 0x04 */ u16          tier;
    /* 0x06 */ s16          particleTimer;
    /* 0x08 */ void (*update)(struct BtlPsySmash*);
    /* 0x0C */ s16 state;
    /* 0x0E */ s16 timer;
    /* 0x10 */ s32 active;
} BtlPsySmash; // Size: 0x14

static void BtlPsy_Sword_Smash_D_Swing(BtlPsySmash*);

static void BtlPsy_Sword_Smash_D_SetUpdate(BtlPsySmash* smash, void (*update)(BtlPsySmash*)) {
    smash->update = update;
    smash->state  = 0;
    smash->timer  = 0;
}

static s32 BtlPsy_Sword_Smash_D_IsHeldStill(void) {
    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_DRAG)) {
        Battle* global = gBattle;
        if (global->touchWork.held && global->touchWork.held->kind == ACTOR_KIND_PLAYER) {
            return global->touchWork.stillFrames > 16;
        }
    }
    return 0;
}

static void BtlPsy_Sword_Smash_D_SpawnCharge(s32 tier) {
    BattlePsychAnimArgs args;
    BattleActor*        actor = gBattle->player;
    s32                 kind;

    switch (tier) {
        case 0:
            kind = 208;
            break;
        case 1:
            kind = 209;
            break;
        case 2:
            kind = 210;
            break;
        default:
            kind = 210;
            break;
    }
    CmnTsk_BtlPsy_Anm_Init(&args, actor->position.x, actor->position.y, actor->position.z - (actor->centerHeight << 12), 2,
                           kind);
    CmnTsk_BtlPsy_Anm_SetSortKey(&args, 0);
    CmnTsk_BtlPsy_Anm_SetOpacity(&args, 30);
    CmnTsk_BtlPsy_Anm_SetAffine(&args, RNG_Next(16) << 12, 0x1000, 0x1000);
    CmnTsk_BtlPsy_Anm_CreateTask(&args);
}

static void BtlPsy_Sword_Smash_D_SpawnFullCharge(void) {
    BattlePsychAnimArgs args;
    BattleActor*        actor = gBattle->player;

    CmnTsk_BtlPsy_Anm_Init(&args, actor->position.x, actor->position.y, actor->position.z - (actor->centerHeight << 12), 2,
                           211);
    CmnTsk_BtlPsy_Anm_SetSortKey(&args, 0);
    CmnTsk_BtlPsy_Anm_CreateTask(&args);
}

static void BtlPsy_Sword_Smash_D_UpdateCharge(BtlPsySmash* smash) {
    if (smash->particleTimer == 0) {
        smash->particleTimer = 6;
        BtlPsy_Sword_Smash_D_SpawnCharge(smash->tier);
    }
    smash->particleTimer--;
}

static void BtlPsy_Sword_Smash_D_ScalePower(BattlePsych* effect, s32 tier) {
    switch (tier) {
        case 0:
            effect->args.power = effect->args.power * 10 / 100;
            break;
        case 1:
            effect->args.power = effect->args.power * 20 / 100;
            break;
        case 2:
            effect->args.power = effect->args.power * 50 / 100;
            break;
    }
}

static void BtlPsy_Sword_Smash_D_Charge(BtlPsySmash* smash) {
    BtlPsy_Sword_Smash_D_UpdateCharge(smash);
    smash->timer++;
    if (smash->timer >= 60) {
        smash->tier = 3;
        BtlPsy_Sword_Smash_D_SpawnFullCharge();
        BtlPsy_Sword_Smash_D_SetUpdate(smash, BtlPsy_Sword_Smash_D_Swing);
    } else if (smash->timer >= 40) {
        smash->tier = 2;
    } else if (smash->timer >= 20) {
        smash->tier = 1;
    } else {
        smash->tier = 0;
    }
    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_DRAG)) {
        return;
    }
    SndMgr_StopPlayingSE(SEIDX_SE_PSY_HVSWORD_TAME01_01);
    BtlPsy_Sword_Smash_D_ScalePower(smash->effect, smash->tier);
    BtlTouch_Clear();
    BtlAttackQueue_Push(smash->effect, gBattle->player, smash->tier);
    smash->active = 0;
}

static void BtlPsy_Sword_Smash_D_Swing(BtlPsySmash* smash) {
    if (smash->timer == 0) {
        BtlSe_PlayAtMainX(182, gBattle->player->position.x);
        smash->timer = 21;
    }
    if (smash->timer > 0) {
        smash->timer--;
    }
    if (smash->timer > 0 && BtlTouch_IsGesture(BTL_TOUCH_GESTURE_DRAG)) {
        return;
    }
    BtlPsy_Sword_Smash_D_ScalePower(smash->effect, smash->tier);
    BtlTouch_Clear();
    BtlAttackQueue_Push(smash->effect, gBattle->player, smash->tier);
    smash->active = 0;
}

static s32 BtlPsy_Sword_Smash_D_Init(TaskPool* pool, Task* task, void* args) {
    BtlPsySmash*  smash = task->data;
    BattlePsych** arg   = args;

    MI_CpuSet(smash, 0, sizeof(*smash));
    gBattle->psychCasting = 1;
    smash->effect         = *arg;
    smash->tier           = 0;
    smash->particleTimer  = 0;
    smash->active         = 1;
    BtlPsy_Sword_Smash_D_SetUpdate(smash, BtlPsy_Sword_Smash_D_Charge);
    BtlSe_PlayAtMainX(181, gBattle->player->position.x);
    return 1;
}

static s32 BtlPsy_Sword_Smash_D_Update(TaskPool* pool, Task* task, void* args) {
    BtlPsySmash* smash = task->data;

    if (BtlPsyUtil_ShouldStop(smash->effect)) {
        return 0;
    }
    if (smash->update) {
        smash->update(smash);
    }
    return smash->active;
}

static s32 BtlPsy_Sword_Smash_D_Render(TaskPool* pool, Task* task, void* args) {
    return 1;
}

static s32 BtlPsy_Sword_Smash_D_Release(TaskPool* pool, Task* task, void* args) {
    gBattle->psychCasting = 0;
    return 1;
}

static s32              BtlPsy_Sword_Smash_D_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);
static char             BtlPsy_Sword_Smash_D_TaskName[28] = "Tsk_BtlPsy_Sword_Smash_D";
static const TaskHandle Tsk_BtlPsy_Sword_Smash_D          = {BtlPsy_Sword_Smash_D_TaskName, BtlPsy_Sword_Smash_D_RunTask,
                                                             sizeof(BtlPsySmash)};
static const TaskStages BtlPsy_Sword_Smash_D_Stages       = {BtlPsy_Sword_Smash_D_Init, BtlPsy_Sword_Smash_D_Update,
                                                             BtlPsy_Sword_Smash_D_Render, BtlPsy_Sword_Smash_D_Release};

static s32 BtlPsy_Sword_Smash_D_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = BtlPsy_Sword_Smash_D_Stages;

    return stages.iter[stage](pool, task, args);
}

s32 BtlPsy_Sword_Smash_D_Start(BattlePsychStart* context, BattlePsych* effect) {
    if (BtlPsy_Sword_Smash_D_IsHeldStill() == 0) {
        return 0;
    }
    BattlePsych** arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_Sword_Smash_D.taskName);
    *arg              = effect;
    context->handle   = &Tsk_BtlPsy_Sword_Smash_D;
    context->arg      = arg;
    context->post     = NULL;
    return 1;
}
