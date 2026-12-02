#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Battle/Tasks/BtlPrizeItem.h"
#include "Engine/EasyTask.h"
#include <nitro/mi/cpumem.h>

static const TaskHandle Tsk_BtlPsy_PsychoTerritory_S;

s32 BtlPsy_PsychoTerritory_S_Start(BattlePsychStart* context, BattlePsych* effect) {
    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_SLASH) == FALSE) {
        return 0;
    }
    BattlePsychArgs* arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_PsychoTerritory_S.taskName);
    arg->effect          = effect;
    context->handle      = &Tsk_BtlPsy_PsychoTerritory_S;
    context->arg         = arg;
    context->post        = NULL;
    return 1;
}

// Nonmatching: midpoint-register allocation and boolean instruction ordering differ.
static s32 BtlPsy_PsychoTerritory_S_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsychArgs*  arg = args;
    BattlePsychTimer* self;

    switch (stage) {
        default:
        case 0: {
            self               = task->data;
            BattleTouch* touch = BtlPsyUtil_GetTouch();
            s16          midX  = touch->startX + (touch->endX - touch->startX) / 2;
            s16          midY  = touch->startY + (touch->endY - touch->startY) / 2;
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect = arg->effect;
            self->timer  = 8;
            s32 y        = BtlStage_ToWorldY(0, midY, 0);
            s32 x        = BtlStage_ToWorldX(0, midX);
            s32 angle    = BtlPsyUtil_GetAnglePx(touch->startX, touch->startY, touch->endX, touch->endY);
            SubTsk_BtlPsy_PsychoTerritory_S_CreateTask(self->effect, x, y, angle);
            BtlPsyUtil_SetCasting(1);
            BtlPsyUtil_FaceScreenX(touch->endX);
            BtlPsyMgr_UseOnce(self->effect);
            BtlPsyMgr_StartUseFlash(self->effect);
            return 1;
        }
        case 1:
            self = task->data;
            if (--self->timer == 0) {
                return 0;
            }
            if (BtlPsyUtil_ShouldStop(self->effect)) {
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

static char             BtlPsy_PsychoTerritory_S_TaskName[32] = "Tsk_BtlPsy_PsychoTerritory_S";
static const TaskHandle Tsk_BtlPsy_PsychoTerritory_S    = {BtlPsy_PsychoTerritory_S_TaskName, BtlPsy_PsychoTerritory_S_RunTask,
                                                           sizeof(BattlePsychTimer)};
const BtlPrizeLookup    BtlPrizeItem_VariantRecords[13] = {
    {66, 17},
    {67, 18},
    {66, 19},
    {66, 20},
    {68, 21},
    {69, 23},
    {69, 22},
    {70, 24},
    {71, 25},
    {72, 26},
    {73, 27},
    {74, 28},
    {75, 29}
};

const BtlPrizeLookup BtlPrizeItem_GroupRecords[39] = {
    { 0,  1},
    { 9,  0},
    {11,  2},
    {14,  3},
    {17,  4},
    {19,  8},
    {23, 14},
    {25, 13},
    {28, 12},
    {32,  9},
    {38, 16},
    {41, 15},
    {44,  6},
    {48, 10},
    {52, 31},
    {57,  7},
    {60,  5},
    {63, 11},
    {66, 17},
    {76, 30},
    {77, 30},
    {78, 30},
    {79, 53},
    {80, 57},
    {81, 57},
    {82, 55},
    {83, 55},
    {84, 43},
    {85, 44},
    {86, 54},
    {87, 33},
    {88, 33},
    {89, 34},
    {90, 48},
    {91, 45},
    {92, 35},
    {93, 49},
    {94, 51},
    {95, 47}
};
