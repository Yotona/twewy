#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlObsMgr.h"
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
#include "Engine/Resources/TexVram.h"
#include "Field/FieldRegion.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsy_Psycho_D {
    /* 0x00 */ BattlePsych*      effect;
    /* 0x04 */ BattleEnemyActor* unit;
    /* 0x08 */ u16               flags;
    /* 0x0A */ u16               pad_0A;
    /* 0x0C */ s32               unk_0C;
    /* 0x10 */ s32               x;
    /* 0x14 */ s32               y;
    /* 0x18 */ s32               angle;
    /* 0x1C */ s32               radius;
    /* 0x20 */ s32               phase;
    /* 0x24 */ s16               subPhase;
    /* 0x26 */ s16               timer;
    /* 0x28 */ BattleSprite      spriteA;
    /* 0x88 */ BattleSprite      spriteB;
} BtlPsy_Psycho_D; // Size: 0xE8

static const TaskHandle Tsk_BtlPsy_Psycho_D;

static s32  BtlPsy_Psycho_D_Init(BtlPsy_Psycho_D* self);
static s32  BtlPsy_Psycho_D_Update(BtlPsy_Psycho_D* self);
static s32  BtlPsy_Psycho_D_Render(BtlPsy_Psycho_D* self);
static s32  BtlPsy_Psycho_D_Release(BtlPsy_Psycho_D* self);
static void BtlPsy_Psycho_D_SetPhase(BtlPsy_Psycho_D* self, s32 phase);

s32 BtlPsy_Psycho_D_Start(BattlePsychStart* context, BattlePsych* effect) {
    BattleTouch* touch = BtlPsyUtil_GetTouch();

    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_DRAG) == FALSE) {
        return 0;
    }
    if (BtlTouch_IsTargetKind(BTL_TOUCH_TARGET_PLAYER)) {
        return 0;
    }
    BattleEnemyActor* unit = (BattleEnemyActor*)touch->held;
    if (unit == NULL || &unit->actor != touch->target || (u32)(unit->actor.kind - 1) > 1 ||
        (unit->actor.flags & ACTOR_FLAG_INTANGIBLE))
    {
        return 0;
    }
    if (BtlPsyUtil_CanHold(unit, 5) == FALSE) {
        return 0;
    }
    switch (effect->index) {
        case 0:
        case 1:
            if (unit->actor.kind != ACTOR_KIND_OBJECT) {
                return 0;
            }
            break;
        case 2:
            break;
        default:
            return 0;
    }
    {
        BattlePsychUnitArgs* arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_Psycho_D.taskName);
        arg->effect              = effect;
        arg->unit                = unit;
        context->handle          = &Tsk_BtlPsy_Psycho_D;
        context->arg             = arg;
        context->post            = NULL;
        return 1;
    }
}

// Nonmatching: the stage-2 sprite x/y registers are swapped.
static s32 BtlPsy_Psycho_D_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsychUnitArgs* arg = args;
    BtlPsy_Psycho_D*     self;

    switch (stage) {
        default:
        case 0:
            self = task->data;
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect = arg->effect;
            self->unit   = arg->unit;
            self->flags  = 0;
            self->angle  = 0;
            self->radius = 0;
            BtlPsyUtil_SetCasting(1);
            BtlPsyMgr_StartUseFlash(self->effect);
            BtlPsyAnim_Load(&self->spriteB, 2, 1, 172, 1);
            BtlPsyAnim_Load(&self->spriteA, 2, 1, 173, 0);
            BtlPsy_Psycho_D_SetPhase(self, 0);
            return 1;
        case 1: {
            self = task->data;
            if (self->phase != 3) {
                if (BtlPsyUtil_ShouldStop(self->effect)) {
                    BtlPsyUtil_Release(self->unit, 5);
                    return 0;
                }
                BtlPsyMgr_StartUseFlash(self->effect);
                if (BtlPsyMgr_UseOnce(self->effect) == FALSE) {
                    BtlPsyUtil_Release(self->unit, 5);
                    return 0;
                }
            }
            if (self->phase && BtlPsyUtil_CanRelease(self->unit, 5) == FALSE) {
                return 0;
            }
            BtlPsyUtil_FaceX(self->unit->actor.position.x);
            switch (self->phase) {
                case 1:
                case 2:
                    if (SpriteMgr_IsAnimationFinished(&self->spriteB.sprite)) {
                        BtlSprite_Restart(&self->spriteB);
                        BtlSe_PlayAtMainX(93, self->unit->actor.position.x);
                    }
                    BtlSprite_Update(&self->spriteB);
                    BtlSprite_Update(&self->spriteA);
                    break;
            }
            switch (self->phase) {
                case 0:
                    return BtlPsy_Psycho_D_Init(self);
                case 1:
                    return BtlPsy_Psycho_D_Update(self);
                case 2:
                    return BtlPsy_Psycho_D_Render(self);
                case 3:
                    return BtlPsy_Psycho_D_Release(self);
                default:
                    return 0;
            }
        }
        case 2: {
            self  = task->data;
            s32 x = self->unit->actor.screenX;
            s32 y = self->unit->actor.screenY - self->unit->actor.centerHeight;
            switch (self->phase) {
                case 1:
                case 2:
                    BtlSprite_SetPosition(&self->spriteB, (s16)x, (s16)y);
                    BtlSprite_SetSortKey(&self->spriteB, 0x385000);
                    BtlSprite_Render(&self->spriteB);
                    BtlSprite_SetPosition(&self->spriteA, (s16)x, (s16)y);
                    BtlSprite_SetSortKey(&self->spriteA, 0x384000);
                    BtlSprite_Render(&self->spriteA);
                    break;
            }
            return 1;
        }
        case 3:
            self = task->data;
            BtlTouch_Clear();
            BtlPsyUtil_SetCasting(0);
            BtlSprite_Release(&self->spriteB);
            BtlSprite_Release(&self->spriteA);
            return 1;
    }
}

static s32 BtlPsy_Psycho_D_Init(BtlPsy_Psycho_D* self) {
    BattleEnemyActor* unit = self->unit;

    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_DRAG) == FALSE) {
        BtlPsyUtil_Release(self->unit, 5);
        BtlSe_PlayAtMainX(92, unit->actor.position.x);
        return 0;
    }
    if (self->timer == 0) {
        if (BtlPsyUtil_Hold(unit, 5) == 0) {
            return 0;
        }
        BtlSe_PlayAtMainX(91, unit->actor.position.x);
        self->x     = unit->actor.position.x;
        self->y     = unit->actor.position.y;
        self->timer = 10;
    }
    if (self->timer > 0) {
        unit->actor.position.x = self->x;
        unit->actor.position.y = self->y;
        if (self->timer % 4 <= 1) {
            unit->actor.position.x += 0x1000;
        } else {
            unit->actor.position.x -= 0x1000;
        }
        func_020265d4(&unit->actor.position.z, -0x10000, (u16)self->timer);
        unit->actor.zVelocity = 0;
        self->timer--;
    }
    if (self->timer <= 0) {
        BtlSe_PlayAtMainX(92, unit->actor.position.x);
        BtlPsy_Psycho_D_SetPhase(self, 1);
    }
    return 1;
}

// Nonmatching: the `dy <= 4` result is if-converted.
static s32 BtlPsy_Psycho_D_Update(BtlPsy_Psycho_D* self) {
    BattleEnemyActor* unit = self->unit;

    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_DRAG) == FALSE) {
        BtlPsyUtil_Release(self->unit, 5);
        return 0;
    }
    unit->actor.position.x = self->x;
    unit->actor.position.y = self->y;
    unit->actor.position.z = -0x10000;
    unit->actor.zVelocity  = 0;
    s32 dx                 = gBattle->touchWork.startX - gBattle->touchWork.x;
    if (dx < 0) {
        dx = -dx;
    }
    s32 near;
    if (dx <= 4) {
        s32 dy = gBattle->touchWork.startY - gBattle->touchWork.y;
        if (dy < 0) {
            dy = -dy;
        }
        near = dy <= 4;
    } else {
        near = 0;
    }
    if (near == 0) {
        BtlPsy_Psycho_D_SetPhase(self, 2);
    }
    return 1;
}

// Nonmatching: the final flag is if-converted and `unit` is reloaded in a different order.
static s32 BtlPsy_Psycho_D_Render(BtlPsy_Psycho_D* self) {
    BattleTouch*      touch = &gBattle->touchWork;
    BattleEnemyActor* unit  = self->unit;

    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_DRAG) == FALSE && BtlTouch_IsGesture(BTL_TOUCH_GESTURE_SCRIBBLE) == FALSE) {
        s16 half = unit->actor.radius;
        if (BtlStage_IsOutsideFloor(unit->actor.position.x, unit->actor.position.y, half << 12, (half / 2) << 12)) {
            BtlPsy_Psycho_D_SetPhase(self, 3);
            return 1;
        }
        BtlPsyUtil_Release(self->unit, 5);
        return 0;
    }
    switch (self->subPhase) {
        case 0: {
            if (self->timer == 0) {
                self->timer = 10;
            }
            s32 x = BtlStage_ToWorldX(0, gBattle->touchWork.x);
            s32 y = BtlStage_ToWorldY(0, (s16)(gBattle->touchWork.y - (12 - unit->actor.height) / 2), -0x10000);
            if (self->timer > 0) {
                func_020265d4(&unit->actor.position.x, x, (u16)self->timer);
                func_020265d4(&unit->actor.position.y, y, (u16)self->timer);
                unit->actor.position.z = -0x10000;
                unit->actor.zVelocity  = 0;
                self->timer--;
            }
            if (self->timer <= 0) {
                self->flags |= 1;
                self->subPhase++;
                self->timer = 0;
            }
            break;
        }
        case 1:
            unit->actor.position.x = BtlStage_ToWorldX(0, gBattle->touchWork.x);
            unit->actor.position.y =
                BtlStage_ToWorldY(0, (s16)(gBattle->touchWork.y - (12 - unit->actor.height) / 2), -0x10000);
            unit->actor.position.z = -0x10000;
            unit->actor.zVelocity  = 0;
            break;
    }
    self->angle = FX_Atan2Idx(touch->velocityY, touch->velocityX);
    self->radius -= 0x1000;
    if (self->radius < 0) {
        self->radius = 0;
    }
    s32 vx = touch->velocityX * 410;
    s32 vy = touch->velocityY * 410;
    self->radius += FX_Sqrt(FX_Mul(vx, vx) + FX_Mul(vy, vy));
    if (self->radius > 0x5000) {
        self->radius = 0x5000;
    }
    s16 half = unit->actor.radius;
    if (BtlStage_ClampToFloorTop(&unit->actor.position.y, (half / 2) << 12, unit->actor.position.x)) {
        s32 above = 0;
        if (self->flags & 1) {
            above = ((self->unit->actor.screenY - self->unit->actor.height) - 32) > gBattle->touchWork.y;
        }
        if (above) {
            BtlPsyUtil_Release(self->unit, 5);
            return 0;
        }
    }
    if (self->radius >= 0x1000 && BtlPsyUtil_ImpactUnit(&self->effect->streak, 391, unit) == 1) {
        BtlSe_PlayAtMainX(101, self->unit->actor.position.x);
    }
    BtlStage_SetCameraTarget(0, unit->actor.position.x, unit->actor.position.y, unit->actor.position.z);
    return 1;
}

static s32 BtlPsy_Psycho_D_Release(BtlPsy_Psycho_D* self) {
    BattleEnemyActor* unit = self->unit;

    if (self->timer == 0) {
        self->timer           = 16;
        unit->actor.xVelocity = 0;
        unit->actor.yVelocity = 0;
        self->x               = unit->actor.position.x;
        self->y               = unit->actor.position.y;
        s16 half              = unit->actor.radius;
        BtlStage_ClampToFloor(&self->x, &self->y, half << 12, (half / 2) << 12);
    }
    if (self->timer > 0) {
        func_020265d4(&unit->actor.position.x, self->x, (u16)self->timer);
        func_020265d4(&unit->actor.position.y, self->y, (u16)self->timer);
        self->timer--;
    }
    if (self->timer > 0) {
        return 1;
    }
    BtlPsyUtil_Release(self->unit, 5);
    return 0;
}

static void BtlPsy_Psycho_D_SetPhase(BtlPsy_Psycho_D* self, s32 phase) {
    self->phase    = phase;
    self->subPhase = 0;
    self->timer    = 0;
}

static const TaskHandle Tsk_BtlPsy_Psycho_D = {"Tsk_BtlPsy_Psycho_D", BtlPsy_Psycho_D_RunTask, sizeof(BtlPsy_Psycho_D)};
