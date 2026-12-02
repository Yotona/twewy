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

typedef struct BtlPsyBoomerangShotS {
    /* 0x00 */ s32          phase;
    /* 0x04 */ BattlePsych* effect;
    /* 0x08 */ s16          x;
    /* 0x0A */ u16          reserved;
    /* 0x0C */ u32          angle;
    /* 0x10 */ u8           timer;
    /* 0x11 */ u8           padding[3];
} BtlPsyBoomerangShotS; // Size: 0x14

static const TaskHandle               Tsk_BtlPsy_BoomerangShot_S;
static const BattlePsychBoomerangKind BtlPsy_BoomerangShot_S_Kinds[3];
static s32                            BtlPsy_BoomerangShot_S_Fire(BtlPsyBoomerangShotS* self);

s32 BtlPsy_BoomerangShot_S_Start(BattlePsychStart* context, BattlePsych* effect) {
    if (BtlTouch_GetSlashed(ACTOR_KIND_PLAYER) == 0) {
        return 0;
    }
    BattlePsychArgs* arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_BoomerangShot_S.taskName);
    arg->effect          = effect;
    context->handle      = &Tsk_BtlPsy_BoomerangShot_S;
    context->arg         = arg;
    context->post        = NULL;
    return 1;
}

static s32 BtlPsy_BoomerangShot_S_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsychArgs*      arg = args;
    BtlPsyBoomerangShotS* self;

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
                BtlPsy_ShockWave_Body_ClampAngle(self->angle, BtlPsy_BoomerangShot_S_Kinds[self->effect->index].angleLimit);
            BtlPsyUtil_FaceScreenX(touch->endX);
            BtlPsyUtil_SetCasting(1);
            return 1;
        }
        case 1:
            self = task->data;
            if (BtlPsyUtil_ShouldStop(self->effect)) {
                return 0;
            }
            switch (self->phase) {
                case 0:
                    if (--self->timer == 0) {
                        if (BtlPsy_BoomerangShot_S_Fire(self) == 0) {
                            self->phase = 2;
                            self->timer = 12;
                            return 1;
                        }
                        self->phase = 1;
                        self->timer = 30;
                    }
                    break;
                case 1:
                    if (--self->timer == 0) {
                        return 0;
                    }
                    if (BtlTouch_GetSlashed(ACTOR_KIND_PLAYER)) {
                        BattleTouch* touch = &gBattle->touchWork;
                        BtlPsyUtil_FaceScreenX(touch->endX);
                        self->angle = BtlPsyUtil_GetAnglePx(touch->startX, touch->startY, touch->endX, touch->endY);
                        self->angle = BtlPsy_ShockWave_Body_ClampAngle(
                            self->angle, BtlPsy_BoomerangShot_S_Kinds[self->effect->index].angleLimit);
                        self->x = touch->endX;
                        if (BtlPsy_BoomerangShot_S_Fire(self) == 0) {
                            self->phase = 2;
                            self->timer = 12;
                            return 1;
                        }
                        self->timer = 30;
                    }
                    break;
                case 2:
                    if (--self->timer == 0) {
                        return 0;
                    }
                    break;
            }
            return 1;
        case 2:
            return 1;
        case 3:
            BtlPsyUtil_SetCasting(0);
            return 1;
    }
}

static s32 BtlPsy_BoomerangShot_S_Fire(BtlPsyBoomerangShotS* self) {
    s32          left;
    BattleActor* player;
    s32          targetX;
    s32          originY;
    s32          originX;
    s32          i;
    s32          count;

    left    = 0;
    player  = gBattle->player;
    count   = self->effect->params[0];
    targetX = BtlStage_ToWorldX(0, self->x);
    originY = player->position.y;
    if (targetX < player->position.x) {
        originX = player->position.x - 0x18000;
        left    = 1;
    } else {
        originX = player->position.x + 0x18000;
    }
    self->angle = (u16)(self->angle - (count / 2) * 0x1000);
    BattlePsychShockWaveArgs args;
    args.effect     = self->effect;
    args.kind       = BtlPsy_BoomerangShot_S_Kinds[self->effect->index].kind;
    args.position.x = originX;
    args.position.y = originY;
    args.position.z = -0x27000;
    args.unk_18     = 0;
    args.mode       = 1;
    args.flag       = 0;
    args.trail      = 1;
    for (i = 0; i < count; i++) {
        args.angle = self->angle;
        BtlPsy_ShockWave_Body_CreateTask(&args);
        self->angle = (u16)(self->angle + 0x1000);
        args.trail  = 0;
    }
    BtlPsy_ShockWave_Body_PlayEffect(originX, originY, -0x27000, args.kind, left, NULL);
    BtlPsyMgr_StartUseFlash(self->effect);
    return BtlPsyMgr_UseOnce(self->effect);
}

static char             BtlPsy_BoomerangShot_S_TaskName[28] = "Tsk_BtlPsy_BoomerangShot_S";
static const TaskHandle Tsk_BtlPsy_BoomerangShot_S          = {BtlPsy_BoomerangShot_S_TaskName, BtlPsy_BoomerangShot_S_RunTask,
                                                               sizeof(BtlPsyBoomerangShotS)};
static const BattlePsychBoomerangKind BtlPsy_BoomerangShot_S_Kinds[3] = {
    {19, 0x2000},
    {19, 0x2000},
    {20, 0x2000}
};
