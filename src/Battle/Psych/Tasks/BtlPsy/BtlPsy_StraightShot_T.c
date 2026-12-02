#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

static const TaskHandle Tsk_BtlPsy_StraightShot_T;

s32 BtlPsy_StraightShot_T_Start(BattlePsychStart* context, BattlePsych* effect) {
    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_TAP) == FALSE) {
        return 0;
    }
    BattlePsych** arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_StraightShot_T.taskName);
    *arg              = effect;
    context->handle   = &Tsk_BtlPsy_StraightShot_T;
    context->arg      = arg;
    context->post     = NULL;
    return 1;
}

static s32 BtlPsy_StraightShot_T_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsych**            arg = args;
    BattlePsychStraightShot* self;

    switch (stage) {
        default:
        case 0: {
            self               = task->data;
            BattleTouch* touch = &gBattle->touchWork;
            MI_CpuSet(self, 0, sizeof(*self));
            self->phase        = 0;
            self->effect       = *arg;
            self->x            = touch->x;
            self->y            = touch->y;
            self->count        = 0;
            self->timer        = 5;
            self->effectTaskId = -1;
            BtlPsyUtil_FaceScreenX(touch->x);
            BtlPsyUtil_SetCasting(1);
            return 1;
        }
        case 1:
            self = task->data;
            if (BtlPsyUtil_ShouldStop(self->effect)) {
                return 0;
            }
            switch (self->phase) {
                case 0:
                    if (--self->timer == 0) {
                        if (SubTsk_BtlPsy_SlashThunder_FireStraightShot(self) == 0) {
                            self->phase = 2;
                            self->timer = 12;
                            return 1;
                        }
                        self->phase = 1;
                        self->timer = 30;
                    }
                    break;
                case 1:
                    if (--self->timer == 0) {
                        return 0;
                    }
                    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_TAP) || BtlTouch_IsGesture(BTL_TOUCH_GESTURE_RAPID_TAP)) {
                        BattleTouch* touch = &gBattle->touchWork;
                        BtlPsyUtil_FaceScreenX(touch->x);
                        self->x = touch->x;
                        self->y = touch->y;
                        if (SubTsk_BtlPsy_SlashThunder_FireStraightShot(self) == 0) {
                            self->phase = 2;
                            self->timer = 12;
                            return 1;
                        }
                        self->timer = 30;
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

static char                       BtlPsy_StraightShot_T_TaskName[28] = "Tsk_BtlPsy_StraightShot_T";
static const TaskHandle           Tsk_BtlPsy_StraightShot_T = {BtlPsy_StraightShot_T_TaskName, BtlPsy_StraightShot_T_RunTask,
                                                               sizeof(BattlePsychStraightShot)};
const BattlePsychStraightShotKind BtlPsy_StraightShot_T_Kinds[10] = {
    { 5,  6, 0, {0}, 0x2000, 1, {0}},
    {10, 10, 0, {0}, 0x2000, 1, {0}},
    { 3,  3, 0, {0}, 0x2000, 1, {0}},
    { 9,  9, 1, {0}, 0x2000, 1, {0}},
    { 9,  4, 1, {0}, 0x2000, 1, {0}},
    { 2,  2, 0, {0}, 0x2000, 1, {0}},
    {16, 16, 1, {0}, 0x2000, 4, {0}},
    { 7,  7, 1, {0}, 0x2000, 1, {0}},
    { 0,  0, 0, {0}, 0x2000, 1, {0}},
    {11, 11, 0, {0}, 0x2000, 1, {0}}
};
