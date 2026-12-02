#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyLockOnThunderT {
    /* 0x00 */ BattlePsych* effect;
    /* 0x04 */ BattleList   targets;
    /* 0x0C */ u8           timer;
    /* 0x0D */ u8           reserved[3];
    /* 0x10 */ s32          ready;
    /* 0x14 */ s32          launched;
    /* 0x18 */ s32          finished;
    /* 0x1C */ s32          cancelled;
} BtlPsyLockOnThunderT; // Size: 0x20

static const TaskHandle Tsk_BtlPsy_LockOnThunder_T;
static s32              BtlPsy_LockOnThunder_T_UpdateMarking(BtlPsyLockOnThunderT* self);
static s32              BtlPsy_LockOnThunder_T_UpdateStrike(BtlPsyLockOnThunderT* self);

s32 BtlPsy_LockOnThunder_T_Start(BattlePsychStart* context, BattlePsych* effect) {
    BattleEnemyActor* unit = (BattleEnemyActor*)BtlTouch_GetTapped(ACTOR_KIND_ENEMY);

    if (unit == NULL) {
        return 0;
    }
    BattlePsychUnitArgs* arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_LockOnThunder_T.taskName);
    arg->effect              = effect;
    arg->unit                = unit;
    context->handle          = &Tsk_BtlPsy_LockOnThunder_T;
    context->arg             = arg;
    context->post            = NULL;
    return 1;
}

static s32 BtlPsy_LockOnThunder_T_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsychUnitArgs*  arg = args;
    BtlPsyLockOnThunderT* self;

    switch (stage) {
        default:
        case 0:
            self = task->data;
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect = arg->effect;
            SubTask_BtlPsy_Target_InitList(&self->targets);
            self->launched  = 0;
            self->finished  = 0;
            self->cancelled = 0;
            SubTask_BtlPsy_Target_Add(&self->targets, &arg->unit->actor);
            self->ready = BtlPsyMgr_UseOnce(self->effect);
            BtlPsyMgr_StartUseFlash(self->effect);
            self->timer = 60;
            BtlPsyUtil_SetCasting(1);
            BtlPsyUtil_FaceX(arg->unit->actor.position.x);
            return 1;
        case 1:
            self = task->data;
            if (self->launched) {
                return BtlPsy_LockOnThunder_T_UpdateStrike(self);
            }
            return BtlPsy_LockOnThunder_T_UpdateMarking(self);
        case 2:
            return 1;
        case 3:
            self = task->data;
            SubTask_BtlPsy_Target_ClearList(&self->targets);
            return 1;
    }
}

static s32 BtlPsy_LockOnThunder_T_UpdateMarking(BtlPsyLockOnThunderT* self) {
    if (self->ready == 0 || BtlPsyUtil_ShouldStop(self->effect)) {
        BtlPsyUtil_SetCasting(0);
        self->cancelled = 1;
    }
    if (--self->timer == 0 || self->cancelled) {
        if (SubTsk_BtlPsy_Thunder_IsEmpty(&self->targets)) {
            BtlPsyUtil_SetCasting(0);
            return 0;
        }
        SubTsk_BtlPsy_Thunder_CreateTask(self->effect, &self->targets, &self->finished);
        self->launched = 1;
        return 1;
    }
    BattleActor* actor = BtlTouch_GetTapped(ACTOR_KIND_ENEMY);
    if (actor) {
        SubTask_BtlPsy_Target_Add(&self->targets, actor);
        self->ready = BtlPsyMgr_UseOnce(self->effect);
        BtlPsyMgr_StartUseFlash(self->effect);
        BtlPsyUtil_FaceX(actor->position.x);
    }
    return 1;
}

static s32 BtlPsy_LockOnThunder_T_UpdateStrike(BtlPsyLockOnThunderT* self) {
    if (self->cancelled == 0) {
        if (self->finished) {
            BtlPsyUtil_SetCasting(0);
            return 0;
        }
        if (self->ready == 0 || BtlPsyUtil_ShouldStop(self->effect)) {
            BtlPsyUtil_SetCasting(0);
            self->cancelled = 1;
        } else {
            BattleActor* actor = BtlTouch_GetTapped(ACTOR_KIND_ENEMY);
            if (actor) {
                SubTask_BtlPsy_Target_Add(&self->targets, actor);
                self->ready = BtlPsyMgr_UseOnce(self->effect);
            }
        }
    } else if (self->finished) {
        return 0;
    }
    return 1;
}

static char             BtlPsy_LockOnThunder_T_TaskName[28] = "Tsk_BtlPsy_LockOnThunder_T";
static const TaskHandle Tsk_BtlPsy_LockOnThunder_T          = {BtlPsy_LockOnThunder_T_TaskName, BtlPsy_LockOnThunder_T_RunTask,
                                                               sizeof(BtlPsyLockOnThunderT)};
