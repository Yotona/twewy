#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Psych/BtlBadgeActor.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "Field/FieldRegion.h"
#include "SndMgr.h"
#include "SpriteMgr.h"
#include "main_02026528.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyPsychoUnitArgs {
    BattleEnemyActor* unit;
    BattlePsychoHit*  context;
} BtlPsyPsychoUnitArgs; // Size: 0x8

typedef struct BtlPsyPsychoUnit {
    /* 0x00 */ s32               phase;
    /* 0x04 */ BattleEnemyActor* unit;
    /* 0x08 */ BattlePsychoHit*  context;
    /* 0x0C */ u16               timer;
    /* 0x0E */ u16               pad_0E;
    /* 0x10 */ BattleSprite      sprite;
    /* 0x70 */ s32               angle;
    /* 0x74 */ s32               unk_74;
} BtlPsyPsychoUnit; // Size: 0x78

typedef struct BtlPsyPsychoTuning {
    u16 holdFrames[3];
    u16 lifetimeCost[3];
    u16 turnStep;
} BtlPsyPsychoTuning; // Size: 0xE

typedef struct BtlPsyPsychoTuningTable {
    BtlPsyPsychoTuning rows[3];
    u16                padding;
} BtlPsyPsychoTuningTable; // Size: 0x2C

/// Task handle owned by the neighbouring `BtlPsy_PsychoFall_Z` unit.
static const TaskHandle SubTsk_BtlPsy_Psycho_T;

static const BtlPsyPsychoTuningTable SubTsk_BtlPsy_Psycho_T_Tuning = {
    {{{10, 10, 10}, {30, 60, 90}, 1024}, {{10, 10, 10}, {30, 60, 90}, 1024}, {{10, 10, 10}, {30, 60, 90}, 1024}},
    0,
};

/// Size class of an enemy: 0 = small, 1 = medium, 2 = large.
static s32 SubTsk_BtlPsy_Psycho_T_GetSizeClass(u32 size) {
    if (size < 12) {
        return 0;
    }
    if (size < 32) {
        return 1;
    }
    return 2;
}

void SubTsk_BtlPsy_Psycho_T_CreateTask(BattleEnemyActor* unit, BattlePsychoHit* context) {
    BtlPsyPsychoUnitArgs args;

    if (BtlPsyUtil_CanHold(unit, 5) == FALSE) {
        return;
    }
    args.unit    = unit;
    args.context = context;
    BtlPsyUtil_CreateTask(&SubTsk_BtlPsy_Psycho_T, &args);
}

static s32 SubTsk_BtlPsy_Psycho_T_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlPsyPsychoUnitArgs* arg = args;
    BtlPsyPsychoUnit*     self;

    switch (stage) {
        default:
        case 0:
            self = task->data;
            MI_CpuSet(self, 0, sizeof(*self));
            self->unit    = arg->unit;
            self->context = arg->context;
            BtlPsyAnim_Load(&self->sprite, 2, 1, 174, 1);
            BtlPsyUtil_Hold(self->unit, 5);
            self->phase = 0;
            self->timer = SubTsk_BtlPsy_Psycho_T_Tuning.rows[self->context->effect->index]
                              .holdFrames[SubTsk_BtlPsy_Psycho_T_GetSizeClass(self->unit->actor.radius)];
            BtlBadgeActor_Use(BtlPsyMgr_FindBadge(self->context->effect),
                              SubTsk_BtlPsy_Psycho_T_Tuning.rows[self->context->effect->index]
                                  .lifetimeCost[SubTsk_BtlPsy_Psycho_T_GetSizeClass(self->unit->actor.radius)]);
            self->context->refCount++;
            BtlSe_PlayAtMainX(156, self->unit->actor.position.x);
            return 1;
        case 1: {
            s32 result = 0;
            self       = task->data;
            if (self->context->finished) {
                goto done;
            }
            if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                result = 1;
                BtlSprite_Restart(&self->sprite);
            }
            if (result) {
                BtlSe_PlayAtMainX(157, self->unit->actor.position.x);
            }
            BtlSprite_Update(&self->sprite);
            if (self->phase >= 2) {
                self->unit->actor.zVelocity = 0;
                if (BtlPsyUtil_CanRelease(self->unit, 5) == FALSE) {
                    result = 0;
                    goto done;
                }
            }
            switch (self->phase) {
                case 0:
                    self->phase = 2;
                    break;
                case 2:
                    if (self->timer % 4 <= 1) {
                        self->unit->actor.position.x += 0x2000;
                    } else {
                        self->unit->actor.position.x -= 0x2000;
                    }
                    func_020265d4(&self->unit->actor.position.z, -0x40000, self->timer);
                    if (self->context->activated) {
                        self->phase = 3;
                    } else {
                        self->timer--;
                        if (self->timer == 0) {
                            self->phase = 3;
                        }
                    }
                    break;
                case 3:
                    if (self->context->activated) {
                        self->phase = 4;
                        self->timer = 15;
                        if (self->context->target) {
                            self->context->targetPosition.x = self->context->target->position.x;
                            self->context->targetPosition.y = self->context->target->position.y;
                            self->context->targetPosition.z = self->context->target->position.z;
                        }
                        self->angle  = BtlPsyUtil_GetAngle(self->unit->actor.position.x, self->unit->actor.position.y,
                                                           self->context->targetPosition.x, self->context->targetPosition.y);
                        self->unk_74 = self->context->effect->params[1];
                    }
                    break;
                case 4:
                    if (self->context->target) {
                        s32 delta, step;
                        self->context->targetPosition.x = self->context->target->position.x;
                        self->context->targetPosition.y = self->context->target->position.y;
                        self->context->targetPosition.z = self->context->target->position.z;
                        delta = func_02026528(BtlPsyUtil_GetAngle(self->unit->actor.position.x, self->unit->actor.position.y,
                                                                  self->context->targetPosition.x,
                                                                  self->context->targetPosition.y),
                                              self->angle);
                        step  = SubTsk_BtlPsy_Psycho_T_Tuning.rows[self->context->effect->index].turnStep;
                        if (delta > 0) {
                            self->angle = (u16)(self->angle + step);
                        } else {
                            self->angle = (u16)(self->angle - step);
                        }
                    }
                    func_02026590(&self->unit->actor.position.x, self->context->targetPosition.x, self->timer);
                    func_02026590(&self->unit->actor.position.y, self->context->targetPosition.y, self->timer);
                    func_02026590(&self->unit->actor.position.z, self->context->targetPosition.z, self->timer);
                    BtlStage_ClampXToField(&self->unit->actor.position.x, 0);
                    BtlStage_ClampYToFloor(&self->unit->actor.position.y, 0, self->unit->actor.position.x);
                    self->timer--;
                    if (BtlPsyUtil_ImpactUnit(&self->context->effect->streak, 392, self->unit) == 1) {
                        self->phase = 1;
                        result      = 1;
                        goto done;
                    } else if (self->timer == 0) {
                        self->phase = 1;
                        result      = 1;
                        goto done;
                    }
                    break;
                case 1:
                    result = 0;
                    goto done;
                default:
                    break;
            }
            result = 1;
        done:
            return result;
        }
        case 2: {
            BattleEnemyActor* unit;
            s32               x, y;
            self = task->data;
            unit = self->unit;
            x    = unit->actor.screenX;
            y    = unit->actor.screenY - unit->actor.centerHeight;
            if (self->phase != 3 && self->phase != 4) {
                return 1;
            }
            BtlSprite_SetPosition(&self->sprite, (s16)x, (s16)y);
            BtlSprite_SetSortKey(&self->sprite, self->unit->actor.position.y + 0x1F5000);
            BtlSprite_Render(&self->sprite);
            return 1;
        }
        case 3:
            self = task->data;
            self->context->refCount--;
            BtlSprite_Release(&self->sprite);
            BtlPsyUtil_Release(self->unit, 5);
            return 1;
    }
}

static char             SubTsk_BtlPsy_Psycho_T_TaskName[24] = "SubTsk_BtlPsy_Psycho_T";
static const TaskHandle SubTsk_BtlPsy_Psycho_T              = {SubTsk_BtlPsy_Psycho_T_TaskName, SubTsk_BtlPsy_Psycho_T_RunTask,
                                                               sizeof(BtlPsyPsychoUnit)};
