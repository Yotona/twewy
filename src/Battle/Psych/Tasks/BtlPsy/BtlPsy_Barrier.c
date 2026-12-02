#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlBarrierChargeArgs {
    BattlePsychBarrierSpawn spawn;
    s32                     automatic;
} BtlBarrierChargeArgs; // Size: 0x10

typedef struct BtlBarrierCharge {
    BtlBarrierChargeArgs args;
    s32                  timer;
} BtlBarrierCharge; // Size: 0x14

static const TaskHandle Tsk_BtlPsy_Barrier;
static s32 BtlPsy_Barrier_StartKind(BattlePsychStart* context, BattlePsych* effect, s32 automatic, s32 mode, s32 kind);

s32 BtlPsy_Barrier_StartShield(BattlePsychStart* context, BattlePsych* effect) {
    return BtlPsy_Barrier_StartKind(context, effect, 0, 0, 0);
}

s32 BtlPsy_Barrier_StartRegen(BattlePsychStart* context, BattlePsych* effect) {
    return BtlPsy_Barrier_StartKind(context, effect, 0, 0, 1);
}

s32 BtlPsy_Barrier_StartAbsorb(BattlePsychStart* context, BattlePsych* effect) {
    return BtlPsy_Barrier_StartKind(context, effect, 0, 1, 2);
}

static s32 BtlPsy_Barrier_StartKind(BattlePsychStart* context, BattlePsych* effect, s32 automatic, s32 mode, s32 kind) {
    BattleTouch* touch = BtlPsyUtil_GetTouch();

    if (BtlPsyMgr_CountLive(23) || BtlPsyMgr_CountLive(24) || BtlPsyMgr_CountLive(25)) {
        return 0;
    }
    if (automatic == 0) {
        if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_DRAG) == FALSE) {
            return 0;
        }
        if (touch->held != BtlPsyUtil_GetPlayer()) {
            return 0;
        }
    }
    BtlBarrierChargeArgs* arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_Barrier.taskName);
    arg->spawn.effect         = effect;
    arg->automatic            = automatic;
    arg->spawn.mode           = mode;
    arg->spawn.kind           = kind;
    context->handle           = &Tsk_BtlPsy_Barrier;
    context->arg              = arg;
    context->post             = NULL;
    return 1;
}

static s32 BtlPsy_Barrier_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlBarrierChargeArgs* arg = args;
    BtlBarrierCharge*     charge;

    switch (stage) {
        default:
        case 0:
            charge = task->data;
            MI_CpuSet(charge, 0, sizeof(*charge));
            charge->args.spawn.effect = arg->spawn.effect;
            charge->args.spawn.mode   = arg->spawn.mode;
            charge->args.spawn.kind   = arg->spawn.kind;
            charge->args.automatic    = arg->automatic;
            charge->timer             = 0;
            charge->args.spawn.effect->unk_0A++;
            if (charge->args.automatic == 0) {
                BtlPsyUtil_SetCasting(1);
                BtlPsyUtil_KeepFacing();
            }
            return 1;
        case 1: {
            BtlBarrierCharge* charge = task->data;
            BtlPsyUtil_GetPlayer();
            BattleTouch* touch = BtlPsyUtil_GetTouch();
            BtlPsyMgr_StartUseFlash(charge->args.spawn.effect);
            if (BtlPsyUtil_ShouldStop(charge->args.spawn.effect) || BtlTouch_IsGesture(BTL_TOUCH_GESTURE_DRAG) == FALSE ||
                touch->held != BtlPsyUtil_GetPlayer())
            {
                BtlPsyUtil_SetCasting(0);
                return 0;
            }
            charge->timer++;
            if (charge->timer < 60) {
                return 1;
            }
            SubTsk_BtlPsy_Barrier_CreateTask(charge->args.spawn.effect, charge->args.spawn.mode, charge->args.spawn.kind);
            return 0;
        }
        case 2:
            return 1;
        case 3:
            charge = task->data;
            charge->args.spawn.effect->unk_0A--;
            return 1;
    }
}

static char             BtlPsy_Barrier_TaskName[20] = "Tsk_BtlPsy_Barrier";
static const TaskHandle Tsk_BtlPsy_Barrier = {BtlPsy_Barrier_TaskName, BtlPsy_Barrier_RunTask, sizeof(BtlBarrierCharge)};
