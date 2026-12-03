#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlPlayerUtil.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyTrail.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsy_PsychoFall_Z {
    /* 0x000 */ BattlePsychTrailTask trail;
    /* 0x2B4 */ s32                  phase;
    /* 0x2B8 */ s16                  x;
    /* 0x2BA */ s16                  y;
    /* 0x2BC */ u8                   spawnCount;
    /* 0x2BD */ u8                   spawnTimer;
    /* 0x2BE */ u8                   pad_2BE[2];
} BtlPsy_PsychoFall_Z; // Size: 0x2C0

/// Drops a PsychoFall falling-sprite sub-task at the trail's current pivot.

static const TaskHandle Tsk_BtlPsy_PsychoFall_Z;

s32 BtlPsy_PsychoFall_Z_Start(BattlePsychStart* context, BattlePsych* effect) {
    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_DRAG) == FALSE) {
        return 0;
    }
    if (BtlTouch_IsTargetKind(BTL_TOUCH_TARGET_PLAYER)) {
        return 0;
    }
    BattlePsych** arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_PsychoFall_Z.taskName);
    *arg              = effect;
    context->handle   = &Tsk_BtlPsy_PsychoFall_Z;
    context->arg      = arg;
    context->post     = NULL;
    return 1;
}

static s32 BtlPsy_PsychoFall_Z_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsych**        arg = args;
    BtlPsy_PsychoFall_Z* self;

    switch (stage) {
        default:
        case 0:
            self = task->data;
            MI_CpuSet(self, 0, sizeof(*self));
            self->trail.effect = *arg;
            self->phase        = 0;
            self->spawnCount   = 0;
            self->spawnTimer   = 0;
            BtlPsyTrail_Init(&self->trail.trail);
            BtlPsyUtil_SetCasting(1);
            BtlPsyUtil_KeepFacing();
            return 1;
        case 1: {
            BtlPsy_PsychoFall_Z* self = task->data;
            if (BtlPsyUtil_ShouldStop(self->trail.effect)) {
                return 0;
            }
            switch (self->phase) {
                case 0:
                    switch (BtlPsyTrail_Update(&self->trail.trail)) {
                        case 0:
                            self->phase = 1;
                            self->x     = self->trail.trail.pivotX;
                            self->y     = self->trail.trail.pivotY;
                            BtlPsyMgr_UseOnce(self->trail.effect);
                            BtlPlayerUtil_PlayAttackVoice(0);
                            return 1;
                        case 1:
                            return 1;
                        case 2:
                        default:
                            return 0;
                    }
                case 1: {
                    if (self->spawnTimer) {
                        self->spawnTimer--;
                        return 1;
                    }
                    self->spawnTimer = 60;
                    BtlPsyMgr_StartUseFlash(self->trail.effect);
                    s32 worldY = BtlStage_ToWorldY(0, self->y, 0);
                    SubTsk_BtlPsy_PsychoFall_T_CreateTask(self->trail.effect, 1, BtlStage_ToWorldX(0, self->x), worldY,
                                                          -0x190000, 0x5000);
                    // spawnCount is 1 after the first spawn, so the task always ends here.
                    self->spawnCount++;
                    if (self->spawnCount >= 1) {
                        return 0;
                    }
                    s32 x;
                    s32 y;
                    do {
                        x = RNG_Next(193) + 32;
                        y = RNG_Next(129) + 32;
                    } while (BtlPsyUtil_GetDistancePx(x, y, self->x, self->y) <= 0x40000);
                    self->x = x;
                    self->y = y;
                    return 1;
                }
                default:
                    return 1;
            }
        }
        case 2: {
            BtlPsy_PsychoFall_Z* self = task->data;
            if (self->phase == 0) {
                BtlPsyTrail_Render(&self->trail.trail);
            }
            return 1;
        }
        case 3: {
            BtlPsy_PsychoFall_Z* self = task->data;
            BtlPsyTrail_Release(&self->trail.trail);
            BtlPsyUtil_SetCasting(0);
            return 1;
        }
    }
}

static const TaskHandle Tsk_BtlPsy_PsychoFall_Z = {"Tsk_BtlPsy_PsychoFall_Z", BtlPsy_PsychoFall_Z_RunTask,
                                                   sizeof(BtlPsy_PsychoFall_Z)};
