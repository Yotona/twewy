#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackQueue.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Psych/BtlBadgeActor.h"
#include "Battle/Psych/BtlMic.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Battle/Tasks/BtlPop.h"
#include "Engine/EasyTask.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsy_Heal_Args {
    /* 0x00 */ BattlePsych*      effect;
    /* 0x04 */ BattleBadgeActor* actor;
} BtlPsy_Heal_Args; // Size: 0x8

typedef struct BtlPsyHealAnimations {
    /* 0x00 */ s32 foreground;
    /* 0x04 */ s32 background;
} BtlPsyHealAnimations; // Size: 0x8

static const TaskHandle           Tsk_BtlPsy_Heal;
static const BtlPsyHealAnimations BtlPsy_Heal_Animations[2][4];
static char                       BtlPsy_Heal_AutoArgName[12];

s32 BtlPsy_Heal_StartPassive(BattlePsychStart* context, BattlePsych* effect) {
    return 0;
}

static void BtlPsy_Heal_AutoHeal(void* args) {
    BtlPsy_Heal_Args* arg    = args;
    BattleActor*      player = BtlPsyUtil_GetPlayer();
    s32               amount = gBattle->teamMaxHp * arg->effect->params[1] / 100;

    BtlPsyMgr_StartUseFlash(arg->effect);
    BtlSe_PlayAtMainX(334, player->position.x);
    BtlPsy_Heal_PlayEffect(arg->effect, player);
    BtlPop_Num_Spawn(0, amount, player, 1);
    if (arg->effect->state == 63) {
        BtlActor_ClearPeriodicEffect(player);
    }
    BtlMgr_AddTeamHp(0, (s16)amount);
    BtlPsyMgr_UseOnce(arg->effect);
}

s32 BtlPsy_Heal_StartAutoHeal(BattlePsychStart* context, BattlePsych* effect) {
    BtlPsyUtil_GetPlayer();
    if (gBattle->teamHp >= gBattle->teamMaxHp * effect->params[0] / 100) {
        return 0;
    }
    BtlPsy_Heal_Args* arg = BtlPsyMgr_Alloc(sizeof(*arg), BtlPsy_Heal_AutoArgName);
    arg->effect           = effect;
    context->callback     = BtlPsy_Heal_AutoHeal;
    context->arg          = arg;
    return 1;
}

s32 BtlPsy_Heal_StartAutoCure(BattlePsychStart* context, BattlePsych* effect) {
    BattleActor* player    = BtlPsyUtil_GetPlayer();
    s32          threshold = gBattle->teamMaxHp * effect->params[0] / 100;

    if (player->periodicEffectMode == 0 && gBattle->teamHp >= threshold) {
        return 0;
    }
    BtlPsy_Heal_Args* arg = BtlPsyMgr_Alloc(sizeof(*arg), BtlPsy_Heal_AutoArgName);
    arg->effect           = effect;
    context->callback     = BtlPsy_Heal_AutoHeal;
    context->arg          = arg;
    return 1;
}

static BattleBadgeActor* BtlPsy_Heal_FindAutoHealBadge(void) {
    BattleBadgeActor* best      = NULL;
    s32               threshold = 0;
    BattleBadgeActor* actor     = BtlList_GetHead(&gBattle->badges);

    while (actor) {
        if (actor->kind != 0xFFFE && actor->state == 3 && actor->effect.state == 61) {
            if (threshold < actor->effect.params[0]) {
                threshold = actor->effect.params[0];
                best      = actor;
            }
        }
        actor = BtlList_GetNext(&actor->node);
    }
    if (best && gBattle->teamHp >= gBattle->teamMaxHp * threshold / 100) {
        best = NULL;
    }
    return best;
}

static s32 BtlPsy_Heal_IsNeeded(void* args) {
    BtlPsy_Heal_Args* arg = args;

    if (gBattle->teamHp >= gBattle->teamMaxHp) {
        if (BtlPsy_Heal_CanCure(arg->effect, gBattle->player) == 0 && BtlPsy_Heal_CanCure(arg->effect, gBattle->partner) == 0)
        {
            return 0;
        }
    }
    return 1;
}

s32 BtlPsy_Heal_StartHeal(BattlePsychStart* context, BattlePsych* effect) {
    BattleBadgeActor* actor = BtlPsy_Heal_FindAutoHealBadge();

    if (actor == NULL && BtlBadgeActor_IsTouched(BtlPsyMgr_FindBadge(effect)) == FALSE) {
        return 0;
    }
    BtlPsy_Heal_Args* arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_Heal.taskName);
    arg->effect           = effect;
    arg->actor            = actor;
    context->handle       = &Tsk_BtlPsy_Heal;
    context->arg          = arg;
    context->post         = BtlPsy_Heal_IsNeeded;
    return 1;
}

s32 BtlPsy_Heal_StartCure(BattlePsychStart* context, BattlePsych* effect) {
    BattleBadgeActor* actor = BtlPsy_Heal_FindAutoHealBadge();

    if (actor == NULL && BtlBadgeActor_IsTouched(BtlPsyMgr_FindBadge(effect)) == FALSE) {
        return 0;
    }
    BtlPsy_Heal_Args* arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_Heal.taskName);
    arg->effect           = effect;
    arg->actor            = actor;
    context->handle       = &Tsk_BtlPsy_Heal;
    context->arg          = arg;
    context->post         = BtlPsy_Heal_IsNeeded;
    return 1;
}

static s32 BtlPsy_Heal_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlPsy_Heal_Args* arg = args;
    BattlePsychArgs*  self;

    switch (stage) {
        default:
        case 0:
            self = task->data;
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect = arg->effect;
            BtlAttackQueue_Push(self->effect, gBattle->player, 0);
            BtlPsyMgr_StartUseFlash(self->effect);
            if (arg->actor) {
                BtlBadgeActor_StartUseFlash(arg->actor);
                BtlBadgeActor_UseOnce(arg->actor);
            }
            BtlSe_PlayPanned(SEIDX_SE_PSY_BADGE_PUSH, (s16)(BtlPsyMgr_FindBadge(self->effect)->x >> 12));
            return 1;
        case 1:
            return 0;
        case 2:
            return 1;
        case 3:
            return 1;
    }
}

// Nonmatching: animation-selection registers and paired field loads differ.
void BtlPsy_Heal_PlayEffect(BattlePsych* effect, BattleActor* actor) {
    s32 kind, index;

    switch (effect->state) {
        case 55:
        case 56:
            kind  = effect->state;
            index = effect->index;
            break;
        case 62:
            kind  = 55;
            index = 1;
            break;
        case 63:
            kind  = 56;
            index = 3;
            break;
        case 24:
        case 25:
        default:
            kind  = 55;
            index = 0;
            break;
    }
    BattlePsychAnimArgs args;
    s32                 background = BtlPsy_Heal_Animations[kind - 55][index].background;
    CmnTsk_BtlPsy_Anm_InitOnActor(&args, actor, 2, BtlPsy_Heal_Animations[kind - 55][index].foreground);
    CmnTsk_BtlPsy_Anm_SetSortKey(&args, 1);
    CmnTsk_BtlPsy_Anm_CreateTask(&args);
    if (background < 258) {
        CmnTsk_BtlPsy_Anm_InitOnActor(&args, actor, 2, background);
        CmnTsk_BtlPsy_Anm_SetSortKey(&args, 0);
        CmnTsk_BtlPsy_Anm_CreateTask(&args);
    }
}

s32 BtlPsy_Heal_CanCure(BattlePsych* effect, BattleActor* actor) {
    if (effect->state != 56) {
        return 0;
    }
    switch (effect->index) {
        case 0:
            return actor->periodicEffectMode == 4;
        case 1:
            return actor->periodicEffectMode == 1;
        case 2:
            return actor->periodicEffectMode == 2 || actor->periodicEffectMode == 3;
        case 3:
            return actor->periodicEffectMode != 0;
        default:
            return 0;
    }
}

static const BtlPsyHealAnimations BtlPsy_Heal_Animations[2][4] = {
    {{242, 258}, {245, 247}, {245, 247}, {245, 247}},
    {{248, 250}, {248, 250}, {248, 250}, {249, 250}}
};
static char             BtlPsy_Heal_AutoArgName[12] = "ARG_Heal_AT";
static const TaskHandle Tsk_BtlPsy_Heal             = {"Tsk_BtlPsy_Heal", BtlPsy_Heal_RunTask, sizeof(BattlePsychArgs)};
