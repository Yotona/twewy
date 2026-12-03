#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsy_Psycho_T {
    /* 0x00 */ BattlePsych*    effect;
    /* 0x04 */ s32             phase;
    /* 0x08 */ BattlePsychoHit hit;
    /* 0x28 */ u8              timer;
    /* 0x29 */ u8              reserved[3];
    /* 0x2C */ BattleSprite    sprite;
} BtlPsy_Psycho_T; // Size: 0x8C

static const TaskHandle  Tsk_BtlPsy_Psycho_T;
static BattleEnemyActor* BtlPsy_Psycho_T_GetTappedUnit(BattlePsych* effect);

s32 BtlPsy_Psycho_T_Start(BattlePsychStart* context, BattlePsych* effect) {
    BattleEnemyActor* unit = BtlPsy_Psycho_T_GetTappedUnit(effect);

    if (unit == NULL) {
        return 0;
    }
    if (BtlPsyUtil_CanHold(unit, 5) == FALSE) {
        return 0;
    }
    BattlePsychUnitArgs* arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_Psycho_T.taskName);
    arg->effect              = effect;
    arg->unit                = unit;
    context->handle          = &Tsk_BtlPsy_Psycho_T;
    context->arg             = arg;
    context->post            = NULL;
    return 1;
}

static s32 BtlPsy_Psycho_T_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsychUnitArgs* arg = args;
    BtlPsy_Psycho_T*     self;

    switch (stage) {
        default:
        case 0:
            self = task->data;
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect               = arg->effect;
            self->hit.activated        = 0;
            self->hit.finished         = 0;
            self->hit.effect           = self->effect;
            self->hit.target           = NULL;
            self->hit.targetPosition.x = 0;
            self->hit.targetPosition.y = 0;
            self->hit.targetPosition.z = 0;
            self->hit.refCount         = 0;
            BtlPsyMgr_StartUseFlash(self->effect);
            BtlPsyUtil_SetCasting(1);
            self->phase = 0;
            self->timer = self->effect->params[0];
            SubTsk_BtlPsy_Psycho_T_CreateTask(arg->unit, &self->hit);
            BtlPsyUtil_FaceX(arg->unit->actor.position.x);
            BtlPsyAnim_Load(&self->sprite, 2, 1, 16, 1);
            return 1;
        case 1: {
            BtlPsy_Psycho_T* self  = task->data;
            BattleTouch*     touch = BtlPsyUtil_GetTouch();
            switch (self->phase) {
                case 0:
                    if (--self->timer == 0) {
                        self->phase = 1;
                        break;
                    }
                    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_TAP)) {
                        BtlPsyUtil_FaceScreenX(touch->x);
                        BattleEnemyActor* unit = BtlPsy_Psycho_T_GetTappedUnit(self->effect);
                        if (unit) {
                            SubTsk_BtlPsy_Psycho_T_CreateTask(unit, &self->hit);
                            self->timer = self->effect->params[0];
                        } else {
                            self->hit.target = NULL;
                            if (self->hit.target == NULL) {
                                self->hit.targetPosition.x = BtlStage_ToWorldX(0, touch->x);
                                self->hit.targetPosition.y = BtlStage_ToWorldY(0, touch->y, 0);
                                self->hit.targetPosition.z = -0x10000;
                            }
                            self->hit.activated = 1;
                            self->phase         = 2;
                            BtlSe_PlayAtMainX(158, touch->x);
                        }
                    }
                    break;
                case 1:
                    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_TAP)) {
                        BtlPsyUtil_FaceScreenX(touch->x);
                        self->hit.target = NULL;
                        if (self->hit.target == NULL) {
                            self->hit.targetPosition.x = BtlStage_ToWorldX(0, touch->x);
                            self->hit.targetPosition.y = BtlStage_ToWorldY(0, touch->y, 0);
                            self->hit.targetPosition.z = 0;
                        }
                        self->hit.activated = 1;
                        self->phase         = 2;
                        BtlSe_PlayAtMainX(158, touch->x);
                    }
                    break;
                case 2:
                    BtlSprite_Update(&self->sprite);
                    if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                        BtlPsyAnim_SetAnim(&self->sprite, 17, 0);
                    }
                    if (self->hit.refCount == 0) {
                        self->phase = 3;
                    }
                    break;
                case 3:
                    return 0;
            }
            if (BtlPsyMgr_UseOnce(self->effect) == FALSE || BtlPsyUtil_ShouldStop(self->effect)) {
                self->hit.finished = 1;
                self->phase        = 3;
            }
            return 1;
        }
        case 2: {
            self = task->data;
            if (self->phase != 2) {
                return 1;
            }
            s32 x, y;
            if (self->hit.target) {
                x = self->hit.target->screenX;
                y = self->hit.target->screenY - self->hit.target->centerHeight;
            } else {
                x = BtlStage_ToScreenX(0, self->hit.targetPosition.x);
                y = BtlStage_ToScreenY(0, self->hit.targetPosition.y, self->hit.targetPosition.z);
            }
            BtlSprite_SetPosition(&self->sprite, (s16)x, (s16)y);
            BtlSprite_Render(&self->sprite);
            return 1;
        }
        case 3:
            self = task->data;
            BtlPsyUtil_SetCasting(0);
            BtlSprite_Release(&self->sprite);
            return 1;
    }
}

static BattleEnemyActor* BtlPsy_Psycho_T_GetTappedUnit(BattlePsych* effect) {
    BattleEnemyActor* primary   = (BattleEnemyActor*)BtlTouch_GetTapped(ACTOR_KIND_OBJECT);
    BattleEnemyActor* secondary = (BattleEnemyActor*)BtlTouch_GetTapped(ACTOR_KIND_ENEMY);

    switch (effect->index) {
        case 0:
        case 1:
            secondary = NULL;
            break;
        case 2:
            break;
        default:
            return NULL;
    }
    if (primary) {
        return primary;
    }
    if (secondary) {
        return secondary;
    }
    return NULL;
}

static const TaskHandle Tsk_BtlPsy_Psycho_T = {"Tsk_BtlPsy_Psycho_T", BtlPsy_Psycho_T_RunTask, sizeof(BtlPsy_Psycho_T)};
