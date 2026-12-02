#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include <nitro/mi/cpumem.h>

static const TaskHandle Tsk_BtlPsy_Element_S;

s32 BtlPsy_Element_S_Start(BattlePsychStart* context, BattlePsych* effect) {
    if (BtlTouch_GetSlashed(ACTOR_KIND_PLAYER) == 0) {
        return 0;
    }
    BattlePsych** arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_Element_S.taskName);
    *arg              = effect;
    context->handle   = &Tsk_BtlPsy_Element_S;
    context->arg      = arg;
    context->post     = NULL;
    return 1;
}

// Nonmatching: initialization registers and the predicated update return differ.
static s32 BtlPsy_Element_S_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsych**     arg = args;
    BattlePsychTimer* self;

    switch (stage) {
        default:
        case 0: {
            self                = task->data;
            BattleTouch* touch  = BtlPsyUtil_GetTouch();
            BattleActor* player = BtlPsyUtil_GetPlayer();
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect = *arg;
            self->timer  = 8;
            BtlPsyUtil_SetCasting(1);
            BattlePsych* effect = self->effect;
            s32          kind   = effect->index == 3 ? 1 : 0;
            s32          angle  = BtlPsyUtil_GetAnglePx(touch->startX, touch->startY, touch->endX, touch->endY);
            SubTsk_BtlPsy_Element_CreateTask(self->effect, 1, kind, player->screenX,
                                             (s16)(player->screenY - player->centerHeight), angle, effect->params[1],
                                             effect->params[2], effect->params[3]);
            BtlPsyUtil_FaceScreenX(touch->endX);
            return 1;
        }
        case 1:
            self = task->data;
            if (--self->timer == 0) {
                return 0;
            }
            return BtlPsyUtil_ShouldStop(self->effect) ? 0 : 1;
        case 2:
            return 1;
        case 3:
            BtlPsyUtil_SetCasting(0);
            return 1;
    }
}

// Descriptor words at 020dc7c0/020dc7c4/020dc7c8 belong to the unified array in
// SubTsk_BtlPsy_Element.c rather than separate, cross-indexed C objects here.

static char             BtlPsy_Element_S_TaskName[24] = "Tsk_BtlPsy_Element_S";
static const TaskHandle Tsk_BtlPsy_Element_S = {BtlPsy_Element_S_TaskName, BtlPsy_Element_S_RunTask, sizeof(BattlePsychTimer)};
