#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlFireStorm {
    BattlePsych* effect;
    s32          cooldown;
} BtlFireStorm; // Size: 0x8

static const TaskHandle SubTsk_BtlPsy_FireStorm_P;

s32 SubTsk_BtlPsy_FireStorm_P_Start(BattlePsychStart* context, BattlePsych* effect) {
    if (BtlPsyUtil_IsDragHeldStill() == FALSE) {
        return 0;
    }
    BattlePsych** arg = BtlPsyMgr_Alloc(sizeof(*arg), SubTsk_BtlPsy_FireStorm_P.taskName);
    *arg              = effect;
    context->handle   = &SubTsk_BtlPsy_FireStorm_P;
    context->arg      = arg;
    context->post     = NULL;
    return 1;
}

static s32 SubTsk_BtlPsy_FireStorm_P_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlFireStorm* storm;

    switch (stage) {
        default:
        case 0:
            storm = task->data;
            MI_CpuSet(storm, 0, sizeof(*storm));
            storm->effect   = *(BattlePsych**)args;
            storm->cooldown = 0;
            BtlPsyUtil_SetCasting(1);
            return 1;
        case 1: {
            BtlFireStorm* storm = task->data;
            s32           x, y, radius, offsetY;
            u32           parentId;
            if (BtlPsyUtil_IsDragHeldStill() == FALSE) {
                return 0;
            }
            if (BtlPsyUtil_ShouldStop(storm->effect)) {
                return 0;
            }
            if (BtlPsyMgr_UseOnce(storm->effect) == FALSE) {
                return 0;
            }
            if (storm->cooldown > 0) {
                storm->cooldown--;
                return 1;
            }
            storm->cooldown = storm->effect->params[1];
            x               = BtlStage_ToWorldX(0, gBattle->touchWork.x);
            y               = BtlStage_ToWorldY(0, gBattle->touchWork.y, 0);
            radius          = storm->effect->params[0];
            parentId        = ((u32)task->generation << 16) | task->id;
            offsetY         = -radius + RNG_Next(radius * 2 + 1);
            SubTsk_BtlPsy_FireChild_CreateTask(storm->effect, x + ((-radius + RNG_Next(radius * 2 + 1)) << 12),
                                               y + (offsetY << 12), 107, 343, 0x1000, 0, 0, parentId);
            BtlPsyUtil_FaceScreenX(gBattle->touchWork.x);
            BtlPsyMgr_StartUseFlash(storm->effect);
            return 1;
        }
        case 2:
            return 1;
        case 3:
            BtlPsyUtil_SetCasting(0);
            return 1;
    }
}

static char             SubTsk_BtlPsy_FireStorm_P_TaskName[28] = "SubTsk_BtlPsy_FireStorm_P";
static const TaskHandle SubTsk_BtlPsy_FireStorm_P = {SubTsk_BtlPsy_FireStorm_P_TaskName, SubTsk_BtlPsy_FireStorm_P_RunTask,
                                                     sizeof(BtlFireStorm)};
