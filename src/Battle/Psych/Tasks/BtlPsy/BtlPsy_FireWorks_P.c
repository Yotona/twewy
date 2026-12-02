#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "SndMgrSeIdx.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlFireWorksCharge {
    /* 0x00 */ BattlePsych* effect;
    /* 0x04 */ s32          timer;
    /* 0x08 */ s32          reserved;
} BtlFireWorksCharge; // Size: 0xC

static const TaskHandle Tsk_BtlPsy_FireWorks_P;

s32 BtlPsy_FireWorks_P_Start(BattlePsychStart* context, BattlePsych* effect) {
    if (BtlPsyUtil_IsDragHeldStill() == FALSE) {
        return 0;
    }
    BattlePsych** arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_FireWorks_P.taskName);
    *arg              = effect;
    context->handle   = &Tsk_BtlPsy_FireWorks_P;
    context->arg      = arg;
    context->post     = NULL;
    return 1;
}

static s32 BtlPsy_FireWorks_P_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsych**       arg = args;
    BtlFireWorksCharge* self;

    switch (stage) {
        default:
        case 0: {
            self               = task->data;
            BattleTouch* touch = BtlPsyUtil_GetTouch();
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect   = *arg;
            self->timer    = 0;
            self->reserved = 0;
            BtlPsyUtil_SetCasting(1);
            BtlPsyUtil_FaceScreenX(touch->x);
            BtlSe_PlayPanned(SEIDX_SE_PSY_FIREWORKS01_01, touch->x);
            return 1;
        }
        case 1: {
            BtlFireWorksCharge* self = task->data;
            if (BtlPsyUtil_IsDragHeldStill() == FALSE) {
                return 0;
            }
            if (BtlPsyUtil_ShouldStop(self->effect)) {
                return 0;
            }
            self->timer++;
            if (self->timer < 60) {
                return 1;
            }
            BattleTouch* touch = BtlPsyUtil_GetTouch();
            s32          y     = BtlStage_ToWorldY(0, touch->y, 0x1000);
            s32          x     = BtlStage_ToWorldX(0, touch->x);
            SubTsk_BtlPsy_FireWorks_CreateTask(self->effect, x, y, 0x1000);
            BtlPsyMgr_UseOnce(self->effect);
            BtlPsyMgr_StartUseFlash(self->effect);
            return 0;
        }
        case 2:
            return 1;
        case 3:
            BtlSe_Play(SEIDX_SE_PSY_FIREWORKS01_01_CANCEL);
            BtlPsyUtil_SetCasting(0);
            return 1;
    }
}

static char             BtlPsy_FireWorks_P_TaskName[24] = "Tsk_BtlPsy_FireWorks_P";
static const TaskHandle Tsk_BtlPsy_FireWorks_P          = {BtlPsy_FireWorks_P_TaskName, BtlPsy_FireWorks_P_RunTask,
                                                           sizeof(BtlFireWorksCharge)};
