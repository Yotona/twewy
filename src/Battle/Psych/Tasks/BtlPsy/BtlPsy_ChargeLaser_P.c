#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Psych/BtlBadgeActor.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyChargeLaserArgs {
    /* 0x00 */ s32               mode;
    /* 0x04 */ BattlePsych*      effect;
    /* 0x08 */ BattleBadgeActor* actors[2];
} BtlPsyChargeLaserArgs; // Size: 0x10

typedef struct BtlPsyChargeLaser {
    /* 0x00 */ s32               phase;
    /* 0x04 */ s32               mode;
    /* 0x08 */ BattlePsych*      effect;
    /* 0x0C */ BattleBadgeActor* actors[2];
    /* 0x14 */ s32               soundPlayed;
    /* 0x18 */ BattleSprite      sprite;
    /* 0x78 */ s32               animationKind;
    /* 0x7C */ s16               x;
    /* 0x7E */ s16               y;
    /* 0x80 */ s16               targetX;
    /* 0x82 */ s16               pad_82;
    /* 0x84 */ s32               facingLeft;
    /* 0x88 */ u8                timer;
    /* 0x89 */ u8                pad_89[3];
    /* 0x8C */ s32               particleTimer;
} BtlPsyChargeLaser; // Size: 0x90

static const TaskHandle Tsk_BtlPsy_ChargeLaser_P;

static void BtlPsy_ChargeLaser_P_Fire(BtlPsyChargeLaser* self);

// Nonmatching: the zeroed argument block is built differently.
s32 BtlPsy_ChargeLaser_P_Start(BattlePsychStart* context, BattlePsych* effect) {
    BtlPsyChargeLaserArgs args = {0};

    args.mode   = 0;
    args.effect = effect;
    if (BtlPsyUtil_IsDragHeldStill() == FALSE) {
        return 0;
    }
    if (BtlPsyMgr_CountLive(58)) {
        return 0;
    }
    BtlPsyChargeLaserArgs* arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_ChargeLaser_P.taskName);
    *arg                       = args;
    context->handle            = &Tsk_BtlPsy_ChargeLaser_P;
    context->arg               = arg;
    context->post              = NULL;
    return 1;
}

s32 BtlPsy_ChargeLaser_P_StartPair(BattlePsychStart* context, BattlePsych* effect) {
    BtlPsyChargeLaserArgs args;

    args.effect = effect;
    args.mode   = 1;
    if (BtlPsyUtil_IsDragHeldStill() == FALSE) {
        return 0;
    }
    if (BtlPsyMgr_CountLive(59)) {
        return 0;
    }
    if (BtlPsyMgr_IsGroupComplete(args.actors, 2, effect, 1) == FALSE) {
        return 0;
    }
    BtlPsyChargeLaserArgs* arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_ChargeLaser_P.taskName);
    *arg                       = args;
    context->handle            = &Tsk_BtlPsy_ChargeLaser_P;
    context->arg               = arg;
    context->post              = NULL;
    return 1;
}

static s32 BtlPsy_ChargeLaser_P_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlPsyChargeLaserArgs* arg = args;
    BtlPsyChargeLaser*     self;

    switch (stage) {
        default:
        case 0: {
            self = task->data;
            BattleTouch* touch;
            BattleActor* player = BtlPsyUtil_GetPlayer();
            touch               = BtlPsyUtil_GetTouch();
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect = arg->effect;
            self->mode   = arg->mode;
            MI_CpuCopyU8(arg->actors, self->actors, sizeof(self->actors));
            self->animationKind = 0;
            self->soundPlayed   = 0;
            if (self->mode == 0 && self->effect->index > 0) {
                self->animationKind = 1;
            }
            self->effect->unk_0A++;
            BtlPsyUtil_SetCasting(1);
            BtlPsyUtil_FaceScreenX(touch->x);
            self->facingLeft = touch->x < player->screenX ? 1 : 0;
            if (self->facingLeft) {
                self->x       = player->screenX - 24;
                self->targetX = self->x - 100;
            } else {
                self->x       = player->screenX + 24;
                self->targetX = self->x + 100;
            }
            self->y             = player->screenY - 39;
            self->phase         = 0;
            self->timer         = 50;
            self->particleTimer = 4;
            return 1;
        }
        case 1: {
            BtlPsyChargeLaser* self = task->data;
            if (BtlPsyUtil_ShouldStop(self->effect)) {
                return 0;
            }
            switch (self->phase) {
                case 0:
                    if (self->mode == 0) {
                        BtlPsyMgr_StartUseFlash(self->effect);
                    } else {
                        BtlBadgeActor_StartUseFlash(self->actors[0]);
                        BtlBadgeActor_StartUseFlash(self->actors[1]);
                    }
                    if (self->soundPlayed == 0) {
                        BtlSe_PlayAtMainX(159, BtlPsyUtil_GetPlayer()->position.x);
                        self->soundPlayed = 1;
                    }
                    if (self->particleTimer == 0) {
                        BattlePsychAnimArgs effect;
                        CmnTsk_BtlPsy_Anm_InitScreen(&effect, self->x, self->y, 2, self->animationKind + 240);
                        CmnTsk_BtlPsy_Anm_SetSortKey(&effect, 0);
                        CmnTsk_BtlPsy_Anm_SetOpacity(&effect, 30);
                        CmnTsk_BtlPsy_Anm_SetAffine(&effect, RNG_Next(16) << 12, 0x1000, 0x1000);
                        CmnTsk_BtlPsy_Anm_CreateTask(&effect);
                        self->particleTimer = 4;
                    }
                    self->particleTimer--;
                    if (BtlPsyUtil_IsDragHeldStill() == FALSE) {
                        self->phase = 2;
                        self->timer = 12;
                        break;
                    }
                    if (--self->timer == 0) {
                        self->phase = 1;
                        self->timer = 5;
                        if (self->mode == 0) {
                            BtlPsyMgr_UseOnce(self->effect);
                        } else {
                            BtlBadgeActor_UseOnce(self->actors[0]);
                            BtlBadgeActor_UseOnce(self->actors[1]);
                        }
                        BtlPsyAnim_Load(&self->sprite, 2, 1, self->animationKind + 236, 1);
                        BtlSe_PlayAtMainX(160, BtlPsyUtil_GetPlayer()->position.x);
                    }
                    break;
                case 1:
                    if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                        self->phase = 2;
                        self->timer = 12;
                    } else if (self->timer) {
                        self->timer--;
                    } else {
                        BtlPsy_ChargeLaser_P_Fire(self);
                    }
                    break;
                case 2:
                    if (--self->timer == 0) {
                        return 0;
                    }
                    break;
            }
            if (Sprite_HasAnimation(&self->sprite.sprite) && SpriteMgr_IsAnimationFinished(&self->sprite.sprite) == FALSE) {
                BtlSprite_Update(&self->sprite);
            }
            return 1;
        }
        case 2:
            self = task->data;
            if (Sprite_HasAnimation(&self->sprite.sprite) && SpriteMgr_IsAnimationFinished(&self->sprite.sprite) == FALSE) {
                BtlSprite_SetPosition(&self->sprite, self->x, self->y);
                BtlSprite_SetSortKey(&self->sprite, 0x384000);
                BtlSprite_SetFlip(&self->sprite, self->facingLeft);
                BtlSprite_Render(&self->sprite);
            }
            return 1;
        case 3:
            self = task->data;
            if (Sprite_HasAnimation(&self->sprite.sprite)) {
                BtlSprite_Release(&self->sprite);
            }
            self->effect->unk_0A--;
            BtlPsyUtil_SetCasting(0);
            return 1;
    }
}

static char             BtlPsy_ChargeLaser_P_TaskName[28] = "Tsk_BtlPsy_ChargeLaser_P";
static const TaskHandle Tsk_BtlPsy_ChargeLaser_P          = {BtlPsy_ChargeLaser_P_TaskName, BtlPsy_ChargeLaser_P_RunTask,
                                                             sizeof(BtlPsyChargeLaser)};

// Nonmatching: coordinate-load scheduling and redundant halfword narrowing differ.
static s32 BtlPsy_ChargeLaser_P_HitUnit(BtlPsyChargeLaser* self, BattleEnemyActor* unit) {
    s32 x = BtlStage_ToScreenX(0, self->x);

    if (BtlPsyUtil_AttackUnit(&self->effect->streak, 365, unit, x, 0, 0) == 1) {
        BattlePsychAnimArgs effect;
        if (unit->actor.flags & ACTOR_FLAG_NO_HIT_EFFECT) {
            return 1;
        }
        s32 x = unit->actor.screenX;
        if (x < self->x) {
            x += unit->actor.radius / 2;
        } else {
            x -= unit->actor.radius / 2;
        }
        CmnTsk_BtlPsy_Anm_InitScreen(&effect, (s16)x, (s16)self->y, 2, self->animationKind + 238);
        if (unit->actor.screenX < self->x) {
            CmnTsk_BtlPsy_Anm_SetFlip(&effect);
        }
        CmnTsk_BtlPsy_Anm_SetSortKey(&effect, 1);
        CmnTsk_BtlPsy_Anm_CreateTask(&effect);
        return 1;
    }
    return 0;
}

static void BtlPsy_ChargeLaser_P_Fire(BtlPsyChargeLaser* self) {
    BattleEnemyActor* unit = BtlList_GetHead(&gBattle->enemiesMain);

    while (unit) {
        s32 distance = unit->actor.screenY - unit->actor.centerHeight - self->y;
        if (distance < 0) {
            distance = -distance;
        }
        if (distance <= unit->actor.radius + 16) {
            if ((self->facingLeft == 0 && unit->actor.screenX > self->x) ||
                (self->facingLeft && unit->actor.screenX < self->x))
            {
                BtlPsy_ChargeLaser_P_HitUnit(self, unit);
            }
        }
        unit = BtlList_GetNext(&unit->node);
    }
}
