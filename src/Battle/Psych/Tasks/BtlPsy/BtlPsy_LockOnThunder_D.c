#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "SndMgrSeIdx.h"
#include "SpriteMgr.h"
#include <nitro/math.h>
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyLockOnThunder {
    /* 0x00 */ BattlePsych* effect;
    /* 0x04 */ BattleList   targets;
    /* 0x0C */ s32          launched;
    /* 0x10 */ s32          finished;
} BtlPsyLockOnThunder; // Size: 0x14

static const TaskHandle Tsk_BtlPsy_LockOnThunder_D;
static void             BtlPsy_LockOnThunder_D_StartChase(BattlePsychThunder* self);
static void             BtlPsy_LockOnThunder_D_StartRestrike(BattlePsychThunder* self);
static void             BtlPsy_LockOnThunder_D_StartExit(BattlePsychThunder* self);
static s32              BtlPsy_LockOnThunder_D_UpdateMarking(BtlPsyLockOnThunder* self);
static s32              BtlPsy_LockOnThunder_D_UpdateStrike(BtlPsyLockOnThunder* self);

static void BtlPsy_LockOnThunder_D_Strike(BattlePsychThunder* self) {
    if (BtlPsyUtil_AttackUnit(&self->args.effect->streak, 363, (BattleEnemyActor*)self->target, self->position.x, 0, 0) == 1) {
        BattlePsychAnimArgs effect;
        CmnTsk_BtlPsy_Anm_InitScreen(&effect, (s16)(self->position.x >> 12), (s16)(self->position.y >> 12), 2,
                                     self->args.effect->index + 12);
        CmnTsk_BtlPsy_Anm_CreateTask(&effect);
    }
    SubTsk_BtlPsy_Thunder_RemoveFirst(self->args.targets);
}

static void BtlPsy_LockOnThunder_D_AimFirst(BattlePsychThunder* self) {
    self->target = SubTsk_BtlPsy_Thunder_GetFirst(self->args.targets)->actor;
}

static s32 BtlPsy_LockOnThunder_D_IsAimed(BattlePsychThunder* self) {
    BattlePsychTarget* entry = SubTsk_BtlPsy_Thunder_GetFirst(self->args.targets);

    if (entry == NULL) {
        return 0;
    }
    return entry->actor == self->target;
}

static void BtlPsy_LockOnThunder_D_NextTarget(BattlePsychThunder* self) {
    if (SubTsk_BtlPsy_Thunder_IsEmpty(self->args.targets)) {
        BtlPsy_LockOnThunder_D_StartExit(self);
        return;
    }
    BattleActor* previous = self->target;
    BtlPsy_LockOnThunder_D_AimFirst(self);
    if (self->target == previous) {
        BtlPsy_LockOnThunder_D_StartRestrike(self);
        return;
    }
    BtlPsy_LockOnThunder_D_StartChase(self);
}

void BtlPsy_LockOnThunder_D_StartDrop(BattlePsychThunder* self) {
    self->phase = 0;
    BtlPsyAnim_Load(&self->sprite, 2, 1, self->args.effect->index, 1);
    self->angle = 0x4000;
    BtlPsy_LockOnThunder_D_AimFirst(self);
    BtlSe_PlayAtMainX(331, self->target->position.x);
}

void BtlPsy_LockOnThunder_D_UpdateDrop(BattlePsychThunder* self) {
    if (BtlPsy_LockOnThunder_D_IsAimed(self) == 0) {
        BtlPsy_LockOnThunder_D_NextTarget(self);
        return;
    }
    if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
        BtlPsy_LockOnThunder_D_Strike(self);
        BtlPsy_LockOnThunder_D_NextTarget(self);
        return;
    }
    BattleActor* target = self->target;
    self->position.x    = target->screenX * 0x1000;
    self->position.y    = target->screenY * 0x1000;
}

static void BtlPsy_LockOnThunder_D_StartChase(BattlePsychThunder* self) {
    self->phase = 1;
    BtlSprite_Release(&self->sprite);
    BtlPsyAnim_Load(&self->sprite, 2, 1, self->args.effect->index + 4, 0);
    BtlSe_PlayAtMainX(331, self->target->position.x);
}

void BtlPsy_LockOnThunder_D_UpdateChase(BattlePsychThunder* self) {
    if (BtlPsy_LockOnThunder_D_IsAimed(self) == 0) {
        BtlPsy_LockOnThunder_D_NextTarget(self);
        return;
    }
    s32 x = self->target->screenX * 0x1000;
    s32 y = (self->target->screenY - self->target->centerHeight) * 0x1000;
    if (BtlPsyUtil_GetDistance(self->position.x, self->position.y, x, y) < self->speed) {
        BtlPsy_LockOnThunder_D_Strike(self);
        BtlPsy_LockOnThunder_D_NextTarget(self);
        return;
    }
    self->angle = BtlPsyUtil_GetAngle(self->position.x, self->position.y, x, y);
    self->position.x += FX_Mul(self->speed, COS2(FX_SinCosTable_, self->angle));
    self->position.y += FX_Mul(self->speed, SIN2(FX_SinCosTable_, self->angle));
}

static void BtlPsy_LockOnThunder_D_StartRestrike(BattlePsychThunder* self) {
    self->phase = 2;
    BtlSprite_Release(&self->sprite);
    BtlPsyAnim_Load(&self->sprite, 2, 1, self->args.effect->index + 8, 1);
    self->angle = (u16)(self->angle + 0x4000);
    BtlSe_PlayAtMainX(331, self->target->position.x);
}

void BtlPsy_LockOnThunder_D_UpdateRestrike(BattlePsychThunder* self) {
    if (BtlPsy_LockOnThunder_D_IsAimed(self) == 0) {
        BtlPsy_LockOnThunder_D_NextTarget(self);
        return;
    }
    if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
        BtlPsy_LockOnThunder_D_Strike(self);
        BtlPsy_LockOnThunder_D_NextTarget(self);
        return;
    }
    BattleActor* target = self->target;
    self->position.x    = target->screenX * 0x1000;
    self->position.y    = (target->screenY - target->centerHeight) * 0x1000;
}

static void BtlPsy_LockOnThunder_D_StartExit(BattlePsychThunder* self) {
    self->phase = 3;
    BtlSprite_Release(&self->sprite);
    BtlPsyAnim_Load(&self->sprite, 2, 1, self->args.effect->index + 4, 0);
    self->angle = (u16)(self->angle + (RNG_Next(0x1001) + 0x1000));
    BtlSe_PlayPanned(SEIDX_SE_BOY_THUNDER, (s16)(self->position.x >> 12));
}

void BtlPsy_LockOnThunder_D_UpdateExit(BattlePsychThunder* self) {
    if (BtlPsyUtil_IsOnScreen(self->position.x >> 12, self->position.y >> 12, 64) == FALSE) {
        self->phase = 4;
        return;
    }
    self->position.x += FX_Mul(self->speed, COS2(FX_SinCosTable_, self->angle));
    self->position.y += FX_Mul(self->speed, SIN2(FX_SinCosTable_, self->angle));
}

s32 BtlPsy_LockOnThunder_D_Start(BattlePsychStart* context, BattlePsych* effect) {
    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_DRAG) == FALSE) {
        return 0;
    }
    if (BtlTouch_IsTargetKind(BTL_TOUCH_TARGET_PLAYER)) {
        return 0;
    }
    BattlePsych** arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_LockOnThunder_D.taskName);
    *arg              = effect;
    context->handle   = &Tsk_BtlPsy_LockOnThunder_D;
    context->arg      = arg;
    context->post     = NULL;
    return 1;
}

static s32 BtlPsy_LockOnThunder_D_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsych**        arg = args;
    BtlPsyLockOnThunder* self;

    switch (stage) {
        default:
        case 0:
            self = task->data;
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect = *arg;
            SubTask_BtlPsy_Target_InitList(&self->targets);
            self->launched = 0;
            self->finished = 0;
            BtlPsyUtil_SetCasting(1);
            return 1;
        case 1:
            self = task->data;
            if (self->launched) {
                return BtlPsy_LockOnThunder_D_UpdateStrike(self);
            }
            return BtlPsy_LockOnThunder_D_UpdateMarking(self);
        case 2:
            return 1;
        case 3:
            self = task->data;
            SubTask_BtlPsy_Target_ClearList(&self->targets);
            return 1;
    }
}

static s32 BtlPsy_LockOnThunder_D_UpdateMarking(BtlPsyLockOnThunder* self) {
    BattleTouch* touch = BtlPsyUtil_GetTouch();
    s32          stop  = 0;

    if (BtlPsyMgr_UseOnce(self->effect) == FALSE || BtlPsyUtil_ShouldStop(self->effect)) {
        BtlPsyUtil_SetCasting(0);
        stop = 1;
    }
    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_DRAG) == FALSE || stop) {
        BtlPsyUtil_SetCasting(0);
        if (SubTsk_BtlPsy_Thunder_IsEmpty(&self->targets)) {
            return 0;
        }
        SubTsk_BtlPsy_Thunder_CreateTask(self->effect, &self->targets, &self->finished);
        self->launched = 1;
        return 1;
    }
    BtlPsyMgr_StartUseFlash(self->effect);
    BtlPsyUtil_FaceScreenX(touch->x);
    BattleActor* actor = BtlTouch_GetDragged(ACTOR_KIND_ENEMY);
    if (actor && SubTsk_BtlPsy_Thunder_Contains(&self->targets, actor) == 0) {
        SubTask_BtlPsy_Target_Add(&self->targets, actor);
    }
    return 1;
}

static s32 BtlPsy_LockOnThunder_D_UpdateStrike(BtlPsyLockOnThunder* self) {
    return self->finished == 0;
}

static char             BtlPsy_LockOnThunder_D_TaskName[28] = "Tsk_BtlPsy_LockOnThunder_D";
static const TaskHandle Tsk_BtlPsy_LockOnThunder_D          = {BtlPsy_LockOnThunder_D_TaskName, BtlPsy_LockOnThunder_D_RunTask,
                                                               sizeof(BtlPsyLockOnThunder)};
