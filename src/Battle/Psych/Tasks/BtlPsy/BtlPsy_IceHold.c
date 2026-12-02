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
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyIceHold {
    /* 0x00 */ s32               state; // 0 = freeze in, 1 = held, 2 = breaking, 3 = thawing
    /* 0x04 */ BattlePsych*      effect;
    /* 0x08 */ BattleEnemyActor* unit;
    /* 0x0C */ s32               timer;
    /* 0x10 */ s32               particleTimer;
    /* 0x14 */ s32               frames;
    /* 0x18 */ BattleSprite      spriteA;
    /* 0x78 */ BattleSprite      spriteB;
} BtlPsyIceHold; // Size: 0xD8

/// Hold-type ice psych: two sprites are attached to the held actor, the first
/// one plays the freeze-in animation while the second one trails behind.

static const TaskHandle  Tsk_BtlPsy_IceHold;
static BattleEnemyActor* BtlPsy_IceHold_GetRapidTappedUnit(void);

s32 BtlPsy_IceHold_Start(BattlePsychStart* context, BattlePsych* effect) {
    BattleEnemyActor* unit = BtlPsy_IceHold_GetRapidTappedUnit();

    if (unit == NULL) {
        return 0;
    }
    BattlePsychUnitArgs* arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_IceHold.taskName);
    arg->effect              = effect;
    arg->unit                = unit;
    context->handle          = &Tsk_BtlPsy_IceHold;
    context->arg             = arg;
    context->post            = NULL;
    return 1;
}

// Nonmatching: register allocation in the particle block differs.
static s32 BtlPsy_IceHold_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsychUnitArgs* arg = args;
    BtlPsyIceHold*       self;

    switch (stage) {
        default:
        case 0:
            self = task->data;
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect = arg->effect;
            self->unit   = arg->unit;
            BtlPsyUtil_SetCasting(1);
            self->state         = 0;
            self->frames        = 0;
            self->timer         = 60;
            self->particleTimer = 0;
            BtlPsyAnim_Load(&self->spriteA, 2, 1, 199, 1);
            BtlPsyAnim_Load(&self->spriteB, 2, 1, 203, 0);
            BtlSe_PlayAtMainX(145, self->unit->actor.position.x);
            return 1;
        case 1: {
            BtlPsyIceHold* self = task->data;
            if (BtlPsyUtil_ShouldStop(self->effect) || (self->state == 2 && BtlPsyMgr_UseOnce(self->effect) == FALSE) ||
                self->timer == 0)
            {
                switch (self->state) {
                    case 0:
                        BtlPsyUtil_SetCasting(0);
                        return 0;
                    case 1:
                    case 2:
                        BtlPsyAnim_SetAnim(&self->spriteA, 202, 1);
                        self->state = 3;
                        BtlPsyUtil_SetCasting(0);
                        break;
                    case 3:
                        break;
                }
            }
            if (self->unit != BtlPsy_IceHold_GetRapidTappedUnit()) {
                self->timer--;
            } else {
                BattleTouch* touch = BtlPsyUtil_GetTouch();
                self->timer        = 60;
                self->frames++;
                s32 kind  = RNG_Next(3);
                s32 angle = RNG_Next(0x5000) + 0x1800;
                SubTsk_BtlPsy_Snow_CreateTask(kind, touch->x, touch->y, angle, 0x1000);
            }
            switch (self->state) {
                case 0:
                    if (SpriteMgr_IsAnimationFinished(&self->spriteA.sprite)) {
                        BtlPsyAnim_SetAnim(&self->spriteA, 200, 0);
                        self->state = 1;
                    }
                    break;
                case 1:
                    if (self->frames >= 15) {
                        BtlPsyAnim_SetAnim(&self->spriteA, 201, 0);
                        self->state = 2;
                    }
                    break;
                case 2: {
                    BattlePsychAnimArgs args;
                    s32                 x, index;
                    s16                 y;
                    u16                 attackFlag;
                    if (self->particleTimer) {
                        self->particleTimer--;
                    } else {
                        self->particleTimer = 12;
                        BtlSe_PlayAtMainX(146, self->unit->actor.position.x);
                    }
                    attackFlag = self->effect->unk_08 >= 4 ? (u16)29 : (u16)0;
                    index      = ((s32)(RNG_Next(16) << 12) >> 4) * 2;
                    x          = self->unit->actor.screenX;
                    y          = self->unit->actor.screenY - self->unit->actor.centerHeight;
                    CmnTsk_BtlPsy_Anm_InitScreen(&args, x, y, 2, RNG_Next(4) + 251);
                    CmnTsk_BtlPsy_Anm_SetFade(&args, 0x1F000, -0x1000);
                    CmnTsk_BtlPsy_Anm_SetMotion(&args, FX_Mul(FX_SinCosTable_[index + 1], 0x3000),
                                                FX_Mul(FX_SinCosTable_[index], 0x3000), 0);
                    CmnTsk_BtlPsy_Anm_SetSortKey(&args, 2);
                    CmnTsk_BtlPsy_Anm_SetLifetime(&args, 30);
                    CmnTsk_BtlPsy_Anm_CreateTask(&args);
                    BtlPsyUtil_AttackUnit(&self->effect->streak, 361, self->unit, self->unit->actor.position.x, 0, attackFlag);
                    BtlPsyMgr_StartUseFlash(self->effect);
                    break;
                }
                case 3:
                    if (SpriteMgr_IsAnimationFinished(&self->spriteA.sprite)) {
                        return 0;
                    }
                    break;
            }
            BtlPsyUtil_FaceX(self->unit->actor.position.x);
            BtlSprite_Update(&self->spriteA);
            BtlSprite_Update(&self->spriteB);
            return 1;
        }
        case 2: {
            BtlPsyIceHold* self = task->data;
            s32            y    = (s16)(self->unit->actor.screenY - self->unit->actor.centerHeight);
            s32            x    = self->unit->actor.screenX;
            BtlSprite_SetPosition(&self->spriteA, x, y);
            BtlSprite_SetPosition(&self->spriteB, x, y);
            BtlSprite_SetSortKey(&self->spriteA, 0x384000);
            BtlSprite_SetSortKey(&self->spriteB, 0x385000);
            BtlSprite_Render(&self->spriteA);
            if (self->state == 2) {
                BtlSprite_Render(&self->spriteB);
            }
            return 1;
        }
        case 3: {
            BtlPsyIceHold* self = task->data;
            BtlSprite_Release(&self->spriteA);
            BtlSprite_Release(&self->spriteB);
            return 1;
        }
    }
}

/// The actor tracked by the ice psych.
static BattleEnemyActor* BtlPsy_IceHold_GetRapidTappedUnit(void) {
    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_RAPID_TAP) == FALSE) {
        return NULL;
    }
    BattleEnemyActor* unit = (BattleEnemyActor*)BtlPsyUtil_GetTouch()->released;
    if (unit == NULL) {
        return NULL;
    }
    if (unit->actor.kind != ACTOR_KIND_ENEMY) {
        return NULL;
    }
    return unit;
}

static char             BtlPsy_IceHold_TaskName[20] = "Tsk_BtlPsy_IceHold";
static const TaskHandle Tsk_BtlPsy_IceHold          = {BtlPsy_IceHold_TaskName, BtlPsy_IceHold_RunTask, sizeof(BtlPsyIceHold)};
