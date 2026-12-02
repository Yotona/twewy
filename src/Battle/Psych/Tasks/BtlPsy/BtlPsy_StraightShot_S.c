#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyStraightShotS {
    /* 0x00 */ s32          phase;
    /* 0x04 */ BattlePsych* effect;
    /* 0x08 */ s32          angle;
    /* 0x0C */ u8           timer;
    /* 0x0D */ u8           burstTimer;
    /* 0x0E */ u8           burstCount;
    /* 0x0F */ u8           reserved;
    /* 0x10 */ s16          x;
    /* 0x12 */ u16          padding;
    /* 0x14 */ u32          taskId;
} BtlPsyStraightShotS; // Size: 0x18

typedef struct BtlPsyStraightShotSKind {
    /* 0x0 */ s32 kind;
    /* 0x4 */ u8  count;
    /* 0x5 */ u8  mode;
    /* 0x6 */ u8  directAngle; // 1 = aim along the stroke instead of fanning out
    /* 0x7 */ u8  repeat;      // 1 = the held stroke may launch another volley
    /* 0x8 */ s32 angleLimit;
} BtlPsyStraightShotSKind;     // Size: 0xC

static const TaskHandle Tsk_BtlPsy_StraightShot_S;
// One contiguous kind table indexed by effect variant.
static const BtlPsyStraightShotSKind BtlPsy_StraightShot_S_Kinds[10];

static s32 BtlPsy_StraightShot_S_Fire(BtlPsyStraightShotS* self);

s32 BtlPsy_StraightShot_S_Start(BattlePsychStart* context, BattlePsych* effect) {
    if (BtlTouch_GetSlashed(ACTOR_KIND_PLAYER) == 0) {
        return 0;
    }
    BattlePsychArgs* arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_StraightShot_S.taskName);
    arg->effect          = effect;
    context->handle      = &Tsk_BtlPsy_StraightShot_S;
    context->arg         = arg;
    context->post        = NULL;
    return 1;
}

static s32 BtlPsy_StraightShot_S_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsychArgs*     arg = args;
    BtlPsyStraightShotS* self;

    switch (stage) {
        default:
        case 0: {
            self               = task->data;
            BattleTouch* touch = &gBattle->touchWork;
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect = arg->effect;
            self->timer  = 5;
            self->angle  = BtlPsyUtil_GetAnglePx(touch->startX, touch->startY, touch->endX, touch->endY);
            self->x      = touch->endX;
            self->angle =
                BtlPsy_ShockWave_Body_ClampAngle(self->angle, BtlPsy_StraightShot_S_Kinds[self->effect->index].angleLimit);
            self->taskId = -1;
            BtlPsyUtil_FaceScreenX(self->x);
            BtlPsyUtil_SetCasting(1);
            return 1;
        }
        case 1: {
            BtlPsyStraightShotS* state = task->data;
            if (BtlPsyUtil_ShouldStop(state->effect)) {
                return 0;
            }
            switch (state->phase) {
                case 0:
                    if (--state->timer == 0) {
                        if (BtlPsy_StraightShot_S_Fire(state) == 0) {
                            state->phase = 2;
                            state->timer = 12;
                            return 1;
                        }
                        state->phase      = 1;
                        state->timer      = 30;
                        state->burstTimer = 10;
                        state->burstCount = 0;
                    }
                    break;
                case 1:
                    if (--state->timer == 0) {
                        return 0;
                    }
                    s32 relaunch = 0;
                    if (BtlPsy_StraightShot_S_Kinds[state->effect->index].repeat && state->burstCount < 2 &&
                        --state->burstTimer == 0)
                    {
                        relaunch = 1;
                        state->burstCount++;
                    } else if (BtlTouch_GetSlashed(ACTOR_KIND_PLAYER)) {
                        BattleTouch* touch = &gBattle->touchWork;
                        BtlPsyUtil_FaceScreenX(touch->endX);
                        state->angle = BtlPsyUtil_GetAnglePx(touch->startX, touch->startY, touch->endX, touch->endY);
                        state->angle = BtlPsy_ShockWave_Body_ClampAngle(
                            state->angle, BtlPsy_StraightShot_S_Kinds[state->effect->index].angleLimit);
                        state->x          = touch->endX;
                        relaunch          = 1;
                        state->burstCount = 0;
                    }
                    if (relaunch) {
                        if (BtlPsy_StraightShot_S_Fire(state) == 0) {
                            state->phase = 2;
                            state->timer = 12;
                            return 1;
                        }
                        state->timer      = 30;
                        state->burstTimer = 10;
                    }
                    break;
                case 2:
                    if (--state->timer == 0) {
                        return 0;
                    }
                    break;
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

// Nonmatching: one kind-table load is scheduled an instruction early.
static s32 BtlPsy_StraightShot_S_Fire(BtlPsyStraightShotS* self) {
    s32                            left;
    BattleActor*                   player;
    const BtlPsyStraightShotSKind* kind;
    s32                            targetX;
    s32                            originY;
    s32                            originX;
    kind    = &BtlPsy_StraightShot_S_Kinds[self->effect->index];
    left    = 0;
    player  = gBattle->player;
    targetX = BtlStage_ToWorldX(0, self->x);
    originY = player->position.y;
    if (targetX < player->position.x) {
        originX = player->position.x - 0x18000;
        left    = 1;
    } else {
        originX = player->position.x + 0x18000;
    }
    BattlePsychShockWaveArgs args;
    args.effect     = self->effect;
    args.kind       = kind->kind;
    args.position.x = originX;
    args.position.y = originY;
    args.position.z = -0x27000;
    if (kind->directAngle) {
        args.angle = self->angle;
    } else {
        args.angle = (u16)(self->angle - (kind->count / 2) * 3328);
    }
    args.unk_18 = 0;
    args.mode   = kind->mode;
    args.flag   = 0;
    args.trail  = 1;
    BtlPsy_ShockWave_Body_PlayEffect(args.position.x, args.position.y, args.position.z, args.kind, left, &self->taskId);
    for (s32 i = 0; i < kind->count; i++) {
        BtlPsy_ShockWave_Body_CreateTask(&args);
        if (kind->directAngle == 0) {
            args.angle = (u16)(args.angle + 3328);
        }
        args.trail = 0;
    }
    BtlPsyMgr_StartUseFlash(self->effect);
    return BtlPsyMgr_UseOnce(self->effect);
}

static char             BtlPsy_StraightShot_S_TaskName[28] = "Tsk_BtlPsy_StraightShot_S";
static const TaskHandle Tsk_BtlPsy_StraightShot_S          = {BtlPsy_StraightShot_S_TaskName, BtlPsy_StraightShot_S_RunTask,
                                                              sizeof(BtlPsyStraightShotS)};
static const BtlPsyStraightShotSKind BtlPsy_StraightShot_S_Kinds[10] = {
    {12, 1, 1, 0, 0, 0x2000},
    {13, 3, 0, 0, 0, 0x2000},
    {13, 3, 0, 0, 1, 0x2000},
    { 2, 1, 0, 0, 0, 0x2000},
    {12, 3, 1, 0, 0, 0x2000},
    {12, 3, 1, 0, 1, 0x2000},
    {15, 4, 1, 1, 0, 0x2000},
    { 8, 1, 1, 0, 0, 0x2000},
    { 1, 1, 0, 0, 0, 0x2000},
    {14, 2, 0, 1, 1, 0x2000},
};
