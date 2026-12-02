#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "SndMgrSeIdx.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyLockOnThunderP {
    /* 0x00 */ BattlePsych* effect;
    /* 0x04 */ BattleList   targets;
    /* 0x0C */ BattleSprite sprite;
    /* 0x6C */ s32          scaleX;
    /* 0x70 */ s32          scaleY;
    /* 0x74 */ s32          opacity;
    /* 0x78 */ s32          angle;
    /* 0x7C */ s16          x;
    /* 0x7E */ s16          y;
    /* 0x80 */ s32          launched;
    /* 0x84 */ s32          finished;
} BtlPsyLockOnThunderP; // Size: 0x88

static const TaskHandle Tsk_BtlPsy_LockOnThunder_P;
static s32              BtlPsy_LockOnThunder_P_UpdateMarking(BtlPsyLockOnThunderP* self);
static s32              BtlPsy_LockOnThunder_P_UpdateStrike(BtlPsyLockOnThunderP* self);

s32 BtlPsy_LockOnThunder_P_Start(BattlePsychStart* context, BattlePsych* effect) {
    if (BtlPsyUtil_IsDragHeldStill() == FALSE) {
        return 0;
    }
    BattlePsych** arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_LockOnThunder_P.taskName);
    *arg              = effect;
    context->handle   = &Tsk_BtlPsy_LockOnThunder_P;
    context->arg      = arg;
    context->post     = NULL;
    return 1;
}

static s32 BtlPsy_LockOnThunder_P_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsych**         arg = args;
    BtlPsyLockOnThunderP* self;

    switch (stage) {
        default:
        case 0: {
            self               = task->data;
            BattleTouch* touch = BtlPsyUtil_GetTouch();
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect = *arg;
            SubTask_BtlPsy_Target_InitList(&self->targets);
            self->launched = 0;
            self->finished = 0;
            self->x        = touch->x;
            self->y        = touch->y;
            self->scaleX   = self->effect->params[0];
            self->scaleY   = self->effect->params[1];
            self->opacity  = 0x1000;
            self->angle    = 0;
            BtlPsyAnim_Load(&self->sprite, 2, 1, self->effect->index + 18, 1);
            BtlPsyUtil_SetCasting(1);
            BtlPsyUtil_FaceScreenX(touch->x);
            return 1;
        }
        case 1: {
            self = task->data;
            s32 result;
            if (self->launched) {
                result = BtlPsy_LockOnThunder_P_UpdateStrike(self);
            } else {
                result = BtlPsy_LockOnThunder_P_UpdateMarking(self);
            }
            if (Sprite_HasAnimation(&self->sprite.sprite)) {
                if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                    BtlSe_PlayPanned(SEIDX_SE_PSY_ROCKONTHUNDER_DRAG01, self->x);
                    BtlSprite_Restart(&self->sprite);
                }
                BtlSprite_Update(&self->sprite);
            }
            return result;
        }
        case 2:
            self = task->data;
            if (Sprite_HasAnimation(&self->sprite.sprite)) {
                BtlSprite_SetPosition(&self->sprite, self->x, self->y);
                BtlSprite_SetAffineTransform(&self->sprite, self->angle, self->scaleX, self->scaleY, 1);
                BtlSprite_RenderTranslucent(&self->sprite, self->opacity >> 12);
            }
            return 1;
        case 3:
            self = task->data;
            SubTask_BtlPsy_Target_ClearList(&self->targets);
            if (Sprite_HasAnimation(&self->sprite.sprite)) {
                BtlSprite_Release(&self->sprite);
            }
            return 1;
    }
}

static s32 BtlPsy_LockOnThunder_P_UpdateMarking(BtlPsyLockOnThunderP* self) {
    s32 stop = 0;

    if (BtlPsyMgr_UseOnce(self->effect) == FALSE || BtlPsyUtil_ShouldStop(self->effect)) {
        BtlPsyUtil_SetCasting(0);
        stop = 1;
    }
    if (BtlPsyUtil_IsDragHeldStill() == FALSE || stop) {
        BtlPsyUtil_SetCasting(0);
        if (SubTsk_BtlPsy_Thunder_IsEmpty(&self->targets)) {
            return 0;
        }
        SubTsk_BtlPsy_Thunder_CreateTask(self->effect, &self->targets, &self->finished);
        self->launched = 1;
        return 1;
    }
    BtlPsyMgr_StartUseFlash(self->effect);
    BattleEnemyActor* unit = BtlList_GetHead(&gBattle->enemiesMain);
    while (unit) {
        s32 distance =
            BtlPsyUtil_GetDistancePx(unit->actor.screenX, unit->actor.screenY - unit->actor.centerHeight, self->x, self->y);
        s32 radius    = FX_Mul(self->scaleX, 0x14000);
        s32 halfWidth = unit->actor.radius / 2;
        if (distance < radius + halfWidth * 0x1000) {
            if (SubTsk_BtlPsy_Thunder_Contains(&self->targets, &unit->actor) == 0) {
                SubTask_BtlPsy_Target_Add(&self->targets, &unit->actor);
            }
        } else {
            if (SubTsk_BtlPsy_Thunder_Contains(&self->targets, &unit->actor)) {
                SubTask_BtlPsy_Target_Remove(&self->targets, &unit->actor);
            }
        }
        unit = BtlList_GetNext(&unit->node);
    }
    self->opacity += 1024;
    if (self->opacity > 0x14000) {
        self->opacity = 0x14000;
    }
    return 1;
}

static s32 BtlPsy_LockOnThunder_P_UpdateStrike(BtlPsyLockOnThunderP* self) {
    if (self->finished) {
        return 0;
    }
    if (Sprite_HasAnimation(&self->sprite.sprite)) {
        self->opacity -= 1024;
        if (self->opacity < 0x1000) {
            BtlSprite_Release(&self->sprite);
        }
    }
    return 1;
}

static char             BtlPsy_LockOnThunder_P_TaskName[28] = "Tsk_BtlPsy_LockOnThunder_P";
static const TaskHandle Tsk_BtlPsy_LockOnThunder_P          = {BtlPsy_LockOnThunder_P_TaskName, BtlPsy_LockOnThunder_P_RunTask,
                                                               sizeof(BtlPsyLockOnThunderP)};
