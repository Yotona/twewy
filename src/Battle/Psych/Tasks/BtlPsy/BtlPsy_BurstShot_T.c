#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyBurstShot {
    /* 0x00 */ s32          phase;
    /* 0x04 */ BattlePsych* effect;
    /* 0x08 */ s16          x;
    /* 0x0A */ s16          y;
    /* 0x0C */ s16          originX;
    /* 0x0E */ s16          originY;
    /* 0x10 */ u8           timer;
    /* 0x11 */ u8           reserved[3];
    /* 0x14 */ s32          burstTimer;
    /* 0x18 */ s32          soundPlayed;
} BtlPsyBurstShot; // Size: 0x1C

typedef struct BtlPsyBurstShotKind {
    /* 0x0 */ s32 kind;
    /* 0x4 */ s32 mode;
    /* 0x8 */ s32 animation;
    /* 0xC */ s32 angleLimit;
} BtlPsyBurstShotKind; // Size: 0x10

static const TaskHandle Tsk_BtlPsy_BurstShot_T;
// One contiguous kind table indexed by effect variant.
static const BtlPsyBurstShotKind BtlPsy_BurstShot_T_Kinds[5];

static void BtlPsy_BurstShot_T_Fire(BtlPsyBurstShot* self);

s32 BtlPsy_BurstShot_T_Start(BattlePsychStart* context, BattlePsych* effect) {
    if (BtlPsyUtil_IsDragHeldStill() == FALSE) {
        return 0;
    }
    BattlePsychArgs* arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_BurstShot_T.taskName);
    arg->effect          = effect;
    context->handle      = &Tsk_BtlPsy_BurstShot_T;
    context->arg         = arg;
    context->post        = NULL;
    return 1;
}

static s32 BtlPsy_BurstShot_T_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsychArgs* arg = args;
    BtlPsyBurstShot* self;

    switch (stage) {
        default:
        case 0: {
            self                = task->data;
            BattleActor* player = BtlPsyUtil_GetPlayer();
            BattleTouch* touch  = BtlPsyUtil_GetTouch();
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect      = arg->effect;
            self->x           = touch->x;
            self->y           = touch->y;
            self->soundPlayed = 0;
            BtlPsyUtil_FaceScreenX(touch->x);
            BtlPsyUtil_SetCasting(1);
            self->originX    = touch->x < player->screenX ? player->screenX - 24 : player->screenX + 24;
            self->originY    = player->screenY - 39;
            self->phase      = 0;
            self->timer      = 30;
            self->burstTimer = 4;
            return 1;
        }
        case 1:
            self = task->data;
            if (BtlPsyUtil_ShouldStop(self->effect)) {
                return 0;
            }
            switch (self->phase) {
                case 0:
                    BtlPsyMgr_StartUseFlash(self->effect);
                    if (self->timer > 14) {
                        if (self->soundPlayed == 0) {
                            BtlSe_PlayAtMainX(110, BtlPsyUtil_GetPlayer()->position.x);
                            self->soundPlayed = 1;
                        }
                        if (self->burstTimer) {
                            self->burstTimer--;
                        } else {
                            BattlePsychAnimArgs effect;
                            CmnTsk_BtlPsy_Anm_InitScreen(&effect, self->originX, self->originY, 2,
                                                         BtlPsy_BurstShot_T_Kinds[self->effect->index].animation);
                            CmnTsk_BtlPsy_Anm_SetSortKey(&effect, 0);
                            CmnTsk_BtlPsy_Anm_SetOpacity(&effect, 30);
                            CmnTsk_BtlPsy_Anm_SetAffine(&effect, RNG_Next(16) << 0xC, 0x1000, 0x1000);
                            CmnTsk_BtlPsy_Anm_CreateTask(&effect);
                            self->burstTimer = 2;
                        }
                    }
                    if (BtlPsyUtil_IsDragHeldStill() == 0) {
                        self->phase = 2;
                        self->timer = 12;
                    } else if (--self->timer == 0) {
                        self->phase = 1;
                        BtlPsy_BurstShot_T_Fire(self);
                        BtlPsyMgr_UseOnce(self->effect);
                    }
                    break;
                case 1:
                    self->phase = 2;
                    self->timer = 12;
                    // fallthrough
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
            BtlTouch_Clear();
            BtlPsyUtil_SetCasting(0);
            return 1;
    }
}

static void BtlPsy_BurstShot_T_Fire(BtlPsyBurstShot* self) {
    s32                        left = 0;
    BattleActor*               player;
    s32                        originX;
    s32                        originY;
    const BtlPsyBurstShotKind* kind;
    s32                        targetX;
    s32                        targetY;
    kind    = &BtlPsy_BurstShot_T_Kinds[self->effect->index];
    targetX = BtlStage_ToWorldX(0, self->x);
    targetY = BtlStage_ToWorldY(0, self->y, -0x27000);
    player  = gBattle->player;
    originY = player->position.y;
    if (targetX < player->position.x) {
        originX = player->position.x - 0x18000;
        left    = 1;
    } else {
        originX = player->position.x + 0x18000;
    }
    s32 angle = BtlPsyUtil_GetAngle(originX, originY, targetX, targetY);
    if (left == 0) {
        if ((player->position.x >> 12) < (targetX >> 12) && (targetX >> 12) <= (originX >> 12)) {
            angle = 0;
        }
    } else {
        if ((player->position.x >> 12) > (targetX >> 12) && (targetX >> 12) >= (originX >> 12)) {
            angle = 0x8000;
        }
    }
    angle = BtlPsy_ShockWave_Body_ClampAngle(angle, BtlPsy_BurstShot_T_Kinds[self->effect->index].angleLimit);
    BattlePsychShockWaveArgs args;
    args.effect     = self->effect;
    args.kind       = kind->kind;
    args.position.x = originX;
    args.position.y = originY;
    args.position.z = -0x27000;
    args.angle      = angle;
    args.unk_18     = 0;
    args.mode       = kind->mode;
    args.flag       = 0;
    args.trail      = 1;
    BtlPsy_ShockWave_Body_CreateTask(&args);
    BtlPsy_ShockWave_Body_PlayEffect(originX, originY, -0x27000, args.kind, left, NULL);
}

static char                      BtlPsy_BurstShot_T_TaskName[24] = "Tsk_BtlPsy_BurstShot_T";
static const TaskHandle          Tsk_BtlPsy_BurstShot_T          = {BtlPsy_BurstShot_T_TaskName, BtlPsy_BurstShot_T_RunTask,
                                                                    sizeof(BtlPsyBurstShot)};
static const BtlPsyBurstShotKind BtlPsy_BurstShot_T_Kinds[5]     = {
    {21, 0, 84, 0x2000},
    {22, 0, 84, 0x2000},
    {21, 1, 84, 0x2000},
    {22, 1, 84, 0x2000},
    {24, 0, 89, 0x2000},
};
