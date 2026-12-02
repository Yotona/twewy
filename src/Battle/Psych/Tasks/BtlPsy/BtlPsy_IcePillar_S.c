#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlPlayerUtil.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Psych/BtlMic.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyIcePillarS {
    /* 0x00 */ BattlePsych* effect;
    /* 0x04 */ s32          x;
    /* 0x08 */ s32          y;
    /* 0x0C */ u8           count;
    /* 0x0D */ u8           timer;
    /* 0x0E */ u8           pad_0E[2];
    /* 0x10 */ s32          step;
} BtlPsyIcePillarS; // Size: 0x14

static const TaskHandle Tsk_BtlPsy_IcePillar_S;
static const s32        BtlPsy_IcePillar_S_AttackIds[3];

/// The small ice pillar that walks along the floor in the direction of the
/// swipe. `count` is how many pillars remain to be spawned; each hit nudges
/// `x` by `step` and arms `timer` before the next one.

s32 BtlPsy_IcePillar_S_Start(BattlePsychStart* context, BattlePsych* effect) {
    BattlePsych** arg;
    BattleTouch*  touch;

    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_SLASH) == FALSE) {
        return 0;
    }
    touch = BtlPsyUtil_GetTouch();
    if (touch->endY > touch->startY) {
        return 0;
    }
    arg             = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_IcePillar_S.taskName);
    *arg            = effect;
    context->handle = &Tsk_BtlPsy_IcePillar_S;
    context->arg    = arg;
    context->post   = NULL;
    return 1;
}

static s32 BtlPsy_IcePillar_S_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsych** arg = args;

    switch (stage) {
        default:
        case 0: {
            BtlPsyIcePillarS* self  = task->data;
            BattleTouch*      touch = BtlPsyUtil_GetTouch();
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect = *arg;
            self->x      = BtlStage_ToWorldX(0, touch->startX);
            self->y      = BtlStage_ToWorldY(0, touch->startY, 0);
            BtlStage_ClampToFloor(&self->x, &self->y, 0, 0);
            self->count = (u8)self->effect->params[0];
            self->timer = 0;
            BtlPsyUtil_SetCasting(1);
            BtlPsyMgr_UseOnce(self->effect);
            if (touch->startX >= touch->endX) {
                self->step = -0x18000;
            } else {
                self->step = 0x18000;
            }
            BtlPlayerUtil_PlayAttackVoice(0);
            return 1;
        }
        case 1: {
            BtlPsyIcePillarS* self = task->data;
            if (BtlPsyUtil_ShouldStop(self->effect)) {
                return 0;
            }
            if (self->timer == 0) {
                s32 attackId;
                if (self->count == 0) {
                    return 0;
                }
                attackId = BtlPsy_IcePillar_S_AttackIds[self->effect->index];
                if (attackId == 325 && BtlMic_HasFullPinSet()) {
                    attackId = 327;
                }
                SubTsk_BtlPsy_IcePillar_S_CreateTask(self->effect, self->x, self->y, attackId);
                BtlPsyUtil_FaceX(self->x);
                BtlPsyMgr_StartUseFlash(self->effect);
                BtlSe_PlayAtMainX(52, self->x);
                self->count--;
                self->timer = 16;
                self->x += self->step;
            } else {
                self->timer--;
            }
            return 1;
        }
        case 2:
            return 1;
        case 3:
            BtlPsyUtil_SetCasting(0);
            return 1;
    }
}

static char             BtlPsy_IcePillar_S_TaskName[24] = "Tsk_BtlPsy_IcePillar_S";
static const TaskHandle Tsk_BtlPsy_IcePillar_S          = {BtlPsy_IcePillar_S_TaskName, BtlPsy_IcePillar_S_RunTask,
                                                           sizeof(BtlPsyIcePillarS)};
static const s32        BtlPsy_IcePillar_S_AttackIds[3] = {323, 324, 325};
