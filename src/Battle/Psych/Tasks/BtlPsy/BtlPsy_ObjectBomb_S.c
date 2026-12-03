#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "Engine/Sound/SndMgr.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsy_ObjectBomb_S {
    /* 0x00 */ BattlePsychUnitArgs args;
    /* 0x08 */ s32                 timer;
} BtlPsy_ObjectBomb_S; // Size: 0xC

static const TaskHandle Tsk_BtlPsy_ObjectBomb_S;

s32 BtlPsy_ObjectBomb_S_Start(BattlePsychStart* context, BattlePsych* effect) {
    BattleEnemyActor* unit = (BattleEnemyActor*)BtlTouch_GetDragged(ACTOR_KIND_OBJECT);

    if (unit == NULL || BtlPsyUtil_IsDragHeldStill() == FALSE) {
        return 0;
    }
    BattlePsychUnitArgs* arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_ObjectBomb_S.taskName);
    arg->effect              = effect;
    arg->unit                = unit;
    context->handle          = &Tsk_BtlPsy_ObjectBomb_S;
    context->arg             = arg;
    context->post            = NULL;
    return 1;
}

static s32 BtlPsy_ObjectBomb_S_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsychUnitArgs* arg = args;
    BtlPsy_ObjectBomb_S* self;

    switch (stage) {
        default:
        case 0:
            self = task->data;
            MI_CpuSet(self, 0, sizeof(*self));
            self->args.effect = arg->effect;
            self->args.unit   = arg->unit;
            self->timer       = 0;
            BtlPsyUtil_SetCasting(1);
            BtlPsyUtil_FaceX(self->args.unit->actor.position.x);
            BtlSe_PlayAtMainX(64, self->args.unit->actor.position.x);
            return 1;
        case 1: {
            BtlPsy_ObjectBomb_S* self = task->data;
            if (BtlPsyUtil_IsDragHeldStill() == FALSE) {
                return 0;
            }
            if (BtlPsyUtil_ShouldStop(self->args.effect)) {
                return 0;
            }
            if (++self->timer >= 0) {
                SubTsk_BtlPsy_ObsBomb_CreateTask(self->args.effect, self->args.unit);
                BtlPsyMgr_UseOnce(self->args.effect);
                BtlPsyMgr_StartUseFlash(self->args.effect);
                return 0;
            }
            if (SndMgr_IsSEPlaying(SEIDX_SE_PSY_OBJBOMB01_01) == FALSE) {
                BtlSe_PlayAtMainX(64, self->args.unit->actor.position.x);
            }
            return 1;
        }
        case 2:
            return 1;
        case 3:
            BtlSe_Play(SEIDX_SE_PSY_OBJBOMB01_01_CANCEL);
            BtlPsyUtil_SetCasting(0);
            return 1;
    }
}

static const TaskHandle Tsk_BtlPsy_ObjectBomb_S = {"Tsk_BtlPsy_ObjectBomb_S", BtlPsy_ObjectBomb_S_RunTask,
                                                   sizeof(BtlPsy_ObjectBomb_S)};
