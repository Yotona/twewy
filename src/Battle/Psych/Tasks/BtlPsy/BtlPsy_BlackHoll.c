#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlBlackHollCharge {
    /* 0x00 */ BattlePsych* effect;
    /* 0x04 */ s32          timer;
    /* 0x08 */ u8           reserved[0x60];
} BtlBlackHollCharge; // Size: 0x68

static const TaskHandle Tsk_BtlPsy_BlackHoll;

s32 BtlPsy_BlackHoll_Start(BattlePsychStart* context, BattlePsych* effect) {
    if (BtlPsyUtil_IsDragHeldStill() == FALSE) {
        return 0;
    }
    if (BtlPsyMgr_CountLive(22) || BtlPsyMgr_CountLive(21)) {
        return 0;
    }
    BattlePsych** arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_BlackHoll.taskName);
    *arg              = effect;
    context->handle   = &Tsk_BtlPsy_BlackHoll;
    context->arg      = arg;
    context->post     = NULL;
    return 1;
}

static s32 BtlPsy_BlackHoll_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsych**       arg = args;
    BtlBlackHollCharge* charge;

    switch (stage) {
        default:
        case 0:
            charge = task->data;
            MI_CpuSet(charge, 0, sizeof(*charge));
            charge->effect = *arg;
            charge->timer  = 0;
            BtlPsyUtil_SetCasting(1);
            return 1;
        case 1: {
            BtlBlackHollCharge* charge = task->data;
            BattleTouch*        touch  = BtlPsyUtil_GetTouch();
            if (BtlPsyUtil_ShouldStop(charge->effect)) {
                return 0;
            }
            if (BtlPsyUtil_IsDragHeldStill() == FALSE) {
                return 0;
            }
            BtlPsyUtil_FaceScreenX(touch->x);
            charge->timer++;
            if (charge->timer < 60) {
                return 1;
            }
            SubTsk_BtlPsy_BlackHoll_CreateTask(charge->effect, touch->x, touch->y, 0, charge->effect->params[1],
                                               charge->effect->params[2], charge->effect->params[3],
                                               charge->effect->params[0]);
            return 0;
        }
        case 2:
            return 1;
        case 3:
            BtlPsyUtil_SetCasting(0);
            return 1;
    }
}

static char             BtlPsy_BlackHoll_TaskName[24] = "Tsk_BtlPsy_BlackHoll";
static const TaskHandle Tsk_BtlPsy_BlackHoll          = {BtlPsy_BlackHoll_TaskName, BtlPsy_BlackHoll_RunTask,
                                                         sizeof(BtlBlackHollCharge)};
