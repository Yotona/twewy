#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlPlayerUtil.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Psych/BtlMic.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyPsychoTyphoon {
    /* 0x00 */ BattlePsych* effect;
    /* 0x04 */ s32          phase;
    /* 0x08 */ s32          remainingTicks;
    /* 0x0C */ s32          releaseTimer;
    /* 0x10 */ s32          releaseFlag;
} BtlPsyPsychoTyphoon; // Size: 0x14

static const TaskHandle Tsk_BtlPsy_PsychoTyphoon_M;

/// Spawner state of the PsychoTyphoon effect. It walks the sub-screen unit list once and
/// hands the shared release flag at 0x10 to each per-unit sub-effect.

s32 BtlPsy_PsychoTyphoon_M_Start(BattlePsychStart* context, BattlePsych* effect) {
    if (BtlMic_IsSoundDetected() == FALSE) {
        return 0;
    }
    BattlePsych** arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_PsychoTyphoon_M.taskName);
    *arg              = effect;
    context->handle   = &Tsk_BtlPsy_PsychoTyphoon_M;
    context->arg      = arg;
    context->post     = NULL;
    return 1;
}

static s32 BtlPsy_PsychoTyphoon_M_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsych**        arg = args;
    BtlPsyPsychoTyphoon* self;

    switch (stage) {
        default:
        case 0:
            self = task->data;
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect = *arg;
            BtlPsyMgr_UseOnce(self->effect);
            BtlPsyMgr_StartUseFlash(self->effect);
            BtlPsyUtil_SetCasting(1);
            BtlPsyUtil_KeepFacing();
            self->phase          = 0;
            self->remainingTicks = self->effect->params[0];
            self->releaseTimer   = 30;
            self->releaseFlag    = 0;
            {
                BattleEnemyActor* unit = BtlList_GetHead(&gBattle->enemiesMain);
                while (unit) {
                    SubTsk_BtlPsy_EnemyAirFlow_CreateTask(self->effect, unit, &self->releaseFlag);
                    unit = BtlList_GetNext(&unit->node);
                }
            }
            BtlPlayerUtil_PlayAttackVoice(0);
            return 1;
        case 1:
            self = task->data;
            switch (self->phase) {
                case 0:
                    if (BtlPsyUtil_ShouldStop(self->effect)) {
                        self->remainingTicks = 0;
                    }
                    if (BtlMic_IsSoundDetected()) {
                        self->releaseTimer = 30;
                    }
                    if (self->releaseTimer <= 0 || self->remainingTicks <= 0) {
                        self->phase       = 1;
                        self->releaseFlag = 1;
                    } else {
                        self->releaseTimer--;
                        self->remainingTicks--;
                    }
                    break;
                case 1:
                    return 0;
            }
            return 1;
        case 2:
            return 1;
        case 3:
            BtlPsyUtil_SetCasting(0);
            return 1;
    }
}

static char             BtlPsy_PsychoTyphoon_M_TaskName[28] = "Tsk_BtlPsy_PsychoTyphoon_M";
static const TaskHandle Tsk_BtlPsy_PsychoTyphoon_M          = {BtlPsy_PsychoTyphoon_M_TaskName, BtlPsy_PsychoTyphoon_M_RunTask,
                                                               sizeof(BtlPsyPsychoTyphoon)};
