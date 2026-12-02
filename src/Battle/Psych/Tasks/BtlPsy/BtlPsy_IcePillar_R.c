#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlPlayerUtil.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyIcePillarR {
    /* 0x000 */ BattlePsych* effect;
    /* 0x004 */ u8           count;
    /* 0x005 */ u8           pad_005[3];
    /* 0x008 */ s32          x[3];
    /* 0x014 */ s32          y[3];
    /* 0x020 */ s32          z;
    /* 0x024 */ s32          phase;
    /* 0x028 */ BattleSprite spriteA;
    /* 0x088 */ BattleSprite spriteB;
    /* 0x0E8 */ BattleSprite spriteC;
    /* 0x148 */ s32          xOffset;
    /* 0x14C */ u8           timer;
    /* 0x14D */ u8           pad_14D[3];
} BtlPsyIcePillarR; // Size: 0x150

static const TaskHandle Tsk_BtlPsy_IcePillar_R;
static const s32        BtlPsy_IcePillar_R_Anims[3];
static void             BtlPsy_IcePillar_R_Shake(BtlPsyIcePillarR* self);

/// The three ice pillars spawned by IcePillar_R, plus the shared task state.
///
/// `count` pillars rise around the touch point: `x[i]`/`y[i]` are the beam
/// centres, `xOffset` sways them sideways and flips sign every step. `z` drops
/// the attack volume onto the floor over the last phase.

s32 BtlPsy_IcePillar_R_Start(BattlePsychStart* context, BattlePsych* effect) {
    BattlePsych** arg;

    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_RAPID_TAP) == FALSE) {
        return 0;
    }
    arg             = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_IcePillar_R.taskName);
    *arg            = effect;
    context->handle = &Tsk_BtlPsy_IcePillar_R;
    context->arg    = arg;
    context->post   = NULL;
    return 1;
}

static s32 BtlPsy_IcePillar_R_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsych** arg = args;

    switch (stage) {
        default:
        case 0: {
            BtlPsyIcePillarR* self  = task->data;
            BattleTouch*      touch = BtlPsyUtil_GetTouch();
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect = *arg;
            self->count  = (u8)self->effect->params[0];
            self->x[0]   = BtlStage_ToWorldX(0, touch->x);
            self->y[0]   = BtlStage_ToWorldY(0, touch->y, 0);
            BtlStage_ClampToFloor(&self->x[0], &self->y[0], 0, 0);
            self->z       = 0;
            self->xOffset = 0x2000;
            self->x[1]    = self->x[0] + 0x20000;
            self->y[1]    = self->y[0];
            BtlStage_ClampToFloor(&self->x[1], &self->y[1], 0, 0);
            self->x[2] = self->x[0] - 0x20000;
            self->y[2] = self->y[0];
            BtlStage_ClampToFloor(&self->x[2], &self->y[2], 0, 0);
            BtlPsyUtil_SetCasting(1);
            BtlPsyUtil_FaceScreenX(touch->x);
            BtlPsyMgr_UseOnce(self->effect);
            BtlPsyMgr_StartUseFlash(self->effect);
            self->phase = 0;
            self->timer = 60;
            BtlPsyAnim_Load(&self->spriteA, 2, 1, BtlPsy_IcePillar_R_Anims[self->effect->index], 1);
            BtlSprite_SetAnim(&self->spriteA, 2, 1);
            BtlPsyAnim_Load(&self->spriteB, 2, 1, BtlPsy_IcePillar_R_Anims[self->effect->index], 0);
            BtlSprite_SetAnim(&self->spriteB, 0, 0);
            BtlPlayerUtil_PlayAttackVoice(0);
            BtlSe_PlayAtMainX(135, self->x[0]);
            return 1;
        }
        case 1: {
            BtlPsyIcePillarR* self = task->data;
            s32               i;
            BtlSprite_Update(&self->spriteA);
            BtlSprite_Update(&self->spriteB);
            if (Sprite_HasAnimation(&self->spriteC.sprite)) {
                if (SpriteMgr_IsAnimationFinished(&self->spriteC.sprite)) {
                    BtlSprite_Release(&self->spriteC);
                } else {
                    BtlSprite_Update(&self->spriteC);
                }
            }
            if (BtlPsyUtil_ShouldStop(self->effect)) {
                return 0;
            }
            for (i = 0; i < self->count; i++) {
                BtlPsyUtil_AttackAt(&self->effect->streak, 329, self->x[i], self->y[i], self->z, 0, 0);
            }
            switch (self->phase) {
                case 0:
                    if (SpriteMgr_IsAnimationFinished(&self->spriteA.sprite)) {
                        if (--self->timer == 0) {
                            return 0;
                        }
                        if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_RAPID_TAP)) {
                            self->phase++;
                            self->timer = 60;
                            BtlSprite_SetAnim(&self->spriteA, 3, 1);
                            BtlSe_PlayAtMainX(135, self->x[0]);
                        }
                        if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_RAPID_TAP)) {
                            BtlPsy_IcePillar_R_Shake(self);
                        }
                    }
                    break;
                case 1:
                    if (SpriteMgr_IsAnimationFinished(&self->spriteA.sprite)) {
                        if (--self->timer == 0) {
                            return 0;
                        }
                        if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_RAPID_TAP)) {
                            self->phase++;
                            self->timer = 60;
                            BtlSprite_SetAnim(&self->spriteA, 4, 1);
                            BtlSe_PlayAtMainX(135, self->x[0]);
                        }
                        if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_RAPID_TAP)) {
                            BtlPsy_IcePillar_R_Shake(self);
                        }
                    }
                    break;
                case 2:
                    if (SpriteMgr_IsAnimationFinished(&self->spriteA.sprite)) {
                        if (--self->timer == 0) {
                            return 0;
                        }
                        if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_RAPID_TAP)) {
                            self->phase++;
                            self->timer = 60;
                            BtlSprite_SetAnim(&self->spriteA, 5, 1);
                            BtlSe_PlayAtMainX(135, self->x[0]);
                        }
                        if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_RAPID_TAP)) {
                            BtlPsy_IcePillar_R_Shake(self);
                        }
                    }
                    break;
                case 3:
                    if (SpriteMgr_IsAnimationFinished(&self->spriteA.sprite)) {
                        if (--self->timer == 0) {
                            return 0;
                        }
                        if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_RAPID_TAP)) {
                            self->phase++;
                            self->timer = 60;
                            BtlSprite_SetAnim(&self->spriteA, 6, 1);
                            BtlSprite_SetAnim(&self->spriteB, 1, 1);
                            BtlSe_PlayAtMainX(136, self->x[0]);
                            BtlPsyAnim_Load(&self->spriteC, 2, 1, BtlPsy_IcePillar_R_Anims[self->effect->index], 1);
                            BtlSprite_SetAnim(&self->spriteC, 7, 1);
                        }
                        if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_RAPID_TAP)) {
                            BtlPsy_IcePillar_R_Shake(self);
                        }
                    }
                    break;
                case 4:
                    // The animation result is ignored; the pillar only keeps falling.
                    SpriteMgr_IsAnimationFinished(&self->spriteA.sprite);
                    self->z -= 0x7000;
                    if (self->z < -0xC8000) {
                        return 0;
                    }
                    break;
            }
            return 1;
        }
        case 2: {
            BtlPsyIcePillarR* self = task->data;
            s32               i;
            for (i = 0; i < self->count; i++) {
                s32 x = BtlStage_ToScreenX(0, self->x[i]);
                s32 y = BtlStage_ToScreenY(0, self->y[i], 0);
                // The mid pillar renders only while the effect has not finished.
                if (self->phase >= 0 && SpriteMgr_IsAnimationFinished(&self->spriteB.sprite) == 0) {
                    BtlSprite_SetPosition(&self->spriteB, x, y);
                    BtlSprite_SetSortKey(&self->spriteB, self->y[i] + 0x1F6000);
                    BtlSprite_Render(&self->spriteB);
                }
                if (Sprite_HasAnimation(&self->spriteC.sprite)) {
                    BtlSprite_SetPosition(&self->spriteC, x, y);
                    BtlSprite_SetSortKey(&self->spriteC, self->y[i] + 0x1F5000);
                    BtlSprite_Render(&self->spriteC);
                }
                x = BtlStage_ToScreenX(0, self->x[i]);
                y = BtlStage_ToScreenY(0, self->y[i], self->z);
                BtlSprite_SetPosition(&self->spriteA, x, y);
                BtlSprite_SetSortKey(&self->spriteA, self->y[i] + 0x1F4000);
                BtlSprite_Render(&self->spriteA);
            }
            return 1;
        }
        case 3: {
            BtlPsyIcePillarR* self = task->data;
            BtlSprite_Release(&self->spriteB);
            BtlSprite_Release(&self->spriteA);
            if (Sprite_HasAnimation(&self->spriteC.sprite)) {
                BtlSprite_Release(&self->spriteC);
            }
            BtlPsyUtil_SetCasting(0);
            return 1;
        }
    }
}

/// Sways every pillar centre sideways and flips the sway direction for the
/// next step, so the three beams weave around the touch point.
static void BtlPsy_IcePillar_R_Shake(BtlPsyIcePillarR* self) {
    s32 i;

    for (i = 0; i < self->count; i++) {
        self->x[i] += self->xOffset;
    }
    self->xOffset = -self->xOffset;
}

static char             BtlPsy_IcePillar_R_TaskName[24] = "Tsk_BtlPsy_IcePillar_R";
static const TaskHandle Tsk_BtlPsy_IcePillar_R          = {BtlPsy_IcePillar_R_TaskName, BtlPsy_IcePillar_R_RunTask,
                                                           sizeof(BtlPsyIcePillarR)};
static const s32        BtlPsy_IcePillar_R_Anims[3]     = {141, 141, 142};
