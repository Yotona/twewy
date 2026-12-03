#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlPlayerUtil.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "SpriteMgr.h"
#include <nitro/math.h>
#include <nitro/mi/cpumem.h>

typedef struct BtlPsy_PsychoFall_T {
    /* 0x00 */ s32          state;
    /* 0x04 */ BattlePsych* effect;
    /* 0x08 */ s16          x;
    /* 0x0A */ s16          y;
    /* 0x0C */ u8           timer;
    /* 0x0D */ u8           pad_0D[3];
} BtlPsy_PsychoFall_T; // Size: 0x10

static const TaskHandle Tsk_BtlPsy_PsychoFall_T;
static s32              BtlPsy_PsychoFall_T_Drop(BtlPsy_PsychoFall_T* self);

/// Spawner state of the PsychoFall effect: positions itself on the touch point and drops one
/// meteor shard per `effect->params[0]` while the touch is held.

s32 BtlPsy_PsychoFall_T_Start(BattlePsychStart* context, BattlePsych* effect) {
    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_TAP) == FALSE) {
        return 0;
    }
    BattlePsych** arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_PsychoFall_T.taskName);
    *arg              = effect;
    context->handle   = &Tsk_BtlPsy_PsychoFall_T;
    context->arg      = arg;
    context->post     = NULL;
    return 1;
}

static s32 BtlPsy_PsychoFall_T_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsych**        arg = args;
    BtlPsy_PsychoFall_T* self;
    BattleTouch*         touch;

    switch (stage) {
        default:
        case 0:
            self  = task->data;
            touch = BtlPsyUtil_GetTouch();
            MI_CpuSet(self, 0, sizeof(*self));
            self->state  = 0;
            self->effect = *arg;
            self->x      = touch->x;
            self->y      = touch->y;
            self->timer  = 1;
            BtlPsyUtil_SetCasting(1);
            BtlPsyUtil_FaceScreenX(touch->x);
            BtlSe_PlayPanned(SEIDX_SE_PSY_PSYCOFALL02, self->x);
            BtlPlayerUtil_PlayAttackVoice(0);
            return 1;
        case 1:
            self = task->data;
            if (BtlPsyUtil_ShouldStop(self->effect)) {
                return 0;
            }
            BtlPsyMgr_StartUseFlash(self->effect);
            switch (self->state) {
                case 0:
                    if (--self->timer == 0) {
                        if (BtlPsy_PsychoFall_T_Drop(self) == 0) {
                            self->state = 2;
                            self->timer = 12;
                            return 1;
                        }
                        self->state = 1;
                        self->timer = 45;
                    }
                    break;
                case 1:
                    if (--self->timer == 0) {
                        return 0;
                    }
                    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_TAP) || BtlTouch_IsGesture(BTL_TOUCH_GESTURE_RAPID_TAP)) {
                        BattleTouch* held = &gBattle->touchWork;
                        BtlPsyUtil_FaceScreenX(held->x);
                        self->x = held->x;
                        self->y = held->y;
                        if (BtlPsy_PsychoFall_T_Drop(self) == 0) {
                            self->state = 2;
                            self->timer = 12;
                            return 1;
                        }
                        self->timer = 45;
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

/// Spawns `effect->params[0]` falling shards around the anchored position; the first one lands
/// dead centre and the rest are scattered along a random horizontal angle.
static s32 BtlPsy_PsychoFall_T_Drop(BtlPsy_PsychoFall_T* self) {
    s32 i;
    s32 count = self->effect->params[0];

    for (i = 0; i < count; i++) {
        s32 x = BtlStage_ToWorldX(0, self->x);
        s32 y = BtlStage_ToWorldY(0, self->y, 0);
        s32 z = -0x190000;
        if (i > 0) {
            s32 angle = RNG_Next(32) << 11;
            x += (s32)(((s64)COS2(FX_SinCosTable_, angle) * 0x20000 + 2048) >> 0xC);
            y += (s32)(((s64)SIN2(FX_SinCosTable_, angle) * 0x20000 + 2048) >> 0xC);
            z += (RNG_Next(33) - 64) * 4096;
        }
        SubTsk_BtlPsy_PsychoFall_T_CreateTask(self->effect, 0, x, y, z, 0x5000);
    }
    return BtlPsyMgr_UseOnce(self->effect);
}

static const TaskHandle Tsk_BtlPsy_PsychoFall_T = {"Tsk_BtlPsy_PsychoFall_T", BtlPsy_PsychoFall_T_RunTask,
                                                   sizeof(BtlPsy_PsychoFall_T)};
