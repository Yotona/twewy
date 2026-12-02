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

typedef struct BtlPsyBoomerangShotT {
    /* 0x00 */ s32          phase;
    /* 0x04 */ BattlePsych* effect;
    /* 0x08 */ s16          x;
    /* 0x0A */ s16          y;
    /* 0x0C */ u8           timer;
    /* 0x0D */ u8           reserved[3];
} BtlPsyBoomerangShotT; // Size: 0x10

static const TaskHandle               Tsk_BtlPsy_BoomerangShot_T;
static const BattlePsychBoomerangKind BtlPsy_BoomerangShot_T_Kinds[3];
static s32                            BtlPsy_BoomerangShot_T_Fire(BtlPsyBoomerangShotT* self);

s32 BtlPsy_BoomerangShot_T_Start(BattlePsychStart* context, BattlePsych* effect) {
    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_TAP) == FALSE) {
        return 0;
    }
    BattlePsychArgs* arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_BoomerangShot_T.taskName);
    arg->effect          = effect;
    context->handle      = &Tsk_BtlPsy_BoomerangShot_T;
    context->arg         = arg;
    context->post        = NULL;
    return 1;
}

static s32 BtlPsy_BoomerangShot_T_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsychArgs*      arg = args;
    BtlPsyBoomerangShotT* self;

    switch (stage) {
        default:
        case 0: {
            self               = task->data;
            BattleTouch* touch = &gBattle->touchWork;
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect = arg->effect;
            self->x      = touch->x;
            self->y      = touch->y;
            self->timer  = 5;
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
                        if (BtlPsy_BoomerangShot_T_Fire(self) == 0) {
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
                    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_TAP) || BtlTouch_IsGesture(BTL_TOUCH_GESTURE_RAPID_TAP)) {
                        BattleTouch* touch = &gBattle->touchWork;
                        BtlPsyUtil_FaceScreenX(touch->x);
                        self->x = touch->x;
                        self->y = touch->y;
                        if (BtlPsy_BoomerangShot_T_Fire(self) == 0) {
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

static s32 BtlPsy_BoomerangShot_T_Fire(BtlPsyBoomerangShotT* self) {
    s32          originY;
    BattleActor* player;
    s32          angle;
    s32          targetY;
    s32          originX;
    s32          targetX;
    s32          i;
    s32          count;
    s32          left;
    s32          distance;

    left    = 0;
    count   = self->effect->params[0];
    targetX = BtlStage_ToWorldX(0, self->x);
    targetY = BtlStage_ToWorldY(0, self->y, -0x27000);
    player  = gBattle->player;
    if (targetX < player->position.x) {
        originX = player->position.x - 0x18000;
        left    = 1;
    } else {
        originX = player->position.x + 0x18000;
    }
    originY = player->position.y;
    angle   = BtlPsyUtil_GetAngle(originX, originY, targetX, targetY);
    if (left == 0) {
        if ((player->position.x >> 12) < (targetX >> 12) && (targetX >> 12) <= (originX >> 12)) {
            angle = 0;
        }
    } else {
        if ((player->position.x >> 12) > (targetX >> 12) && (targetX >> 12) >= (originX >> 12)) {
            angle = 0x8000;
        }
    }
    distance = BtlPsyUtil_GetDistance(originX, originY, targetX, targetY);
    angle    = BtlPsy_ShockWave_Body_ClampAngle(angle, BtlPsy_BoomerangShot_T_Kinds[self->effect->index].angleLimit);
    angle    = (u16)(angle - (count / 2) * 0x1800);
    BattlePsychShockWaveArgs args;
    args.effect     = self->effect;
    args.kind       = BtlPsy_BoomerangShot_T_Kinds[self->effect->index].kind;
    args.position.x = originX;
    args.position.y = originY;
    args.position.z = -0x27000;
    args.unk_18     = distance;
    args.mode       = 1;
    args.flag       = 0;
    args.trail      = 1;
    for (i = 0; i < count; i++) {
        args.angle = angle;
        BtlPsy_ShockWave_Body_CreateTask(&args);
        angle      = (u16)(angle + 0x1800);
        args.trail = 0;
    }
    BtlPsy_ShockWave_Body_PlayEffect(originX, originY, -0x27000, args.kind, left, NULL);
    BtlPsyMgr_StartUseFlash(self->effect);
    return BtlPsyMgr_UseOnce(self->effect);
}

static char             BtlPsy_BoomerangShot_T_TaskName[28] = "Tsk_BtlPsy_BoomerangShot_T";
static const TaskHandle Tsk_BtlPsy_BoomerangShot_T          = {BtlPsy_BoomerangShot_T_TaskName, BtlPsy_BoomerangShot_T_RunTask,
                                                               sizeof(BtlPsyBoomerangShotT)};
static const BattlePsychBoomerangKind BtlPsy_BoomerangShot_T_Kinds[3] = {
    {17, 0x2000},
    {17, 0x2000},
    {18, 0x2000}
};
