#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

extern const TaskHandle Task_BtlPsy_LineThunder_S;

static void BtlPsy_LineThunder_S_Strike(BattlePsychLineThunder* self);
static void BtlPsy_LineThunder_S_ClipToScreen(s32* outX, s32* outY, s32 x1, s32 y1, s32 x2, s32 y2);

// Nonmatching: the two task-handle loads share one literal.
s32 BtlPsy_LineThunder_S_Start(BattlePsychStart* context, BattlePsych* effect) {
    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_SLASH) == FALSE) {
        return 0;
    }
    BattlePsychArgs  value = {effect};
    BattlePsychArgs* arg   = BtlPsyMgr_Alloc(sizeof(*arg), Task_BtlPsy_LineThunder_S.taskName);
    *arg                   = value;
    context->handle        = &Task_BtlPsy_LineThunder_S;
    context->arg           = arg;
    context->post          = NULL;
    return 1;
}

s32 BtlPsy_LineThunder_S_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsychArgs*        arg = args;
    BattlePsychLineThunder* self;

    switch (stage) {
        default:
        case 0: {
            self               = task->data;
            BattleTouch* touch = BtlPsyUtil_GetTouch();
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect    = arg->effect;
            self->x         = touch->startX;
            self->y         = touch->startY;
            self->previousX = touch->endX;
            self->previousY = touch->endY;
            self->timer     = 5;
            BtlPsyUtil_FaceScreenX(touch->endX);
            BtlPsyUtil_SetCasting(1);
            BtlPsyUtil_FaceScreenX(touch->endX);
            self->phase = 0;
            self->timer = 5;
            return 1;
        }
        case 1:
            self = task->data;
            if (BtlPsyUtil_ShouldStop(self->effect)) {
                return 0;
            }
            BtlPsyMgr_StartUseFlash(self->effect);
            switch (self->phase) {
                case 0:
                    if (--self->timer == 0) {
                        BtlPsy_LineThunder_S_Strike(self);
                        if (BtlPsyMgr_UseOnce(self->effect) == FALSE) {
                            return 0;
                        }
                        self->phase = 1;
                        self->timer = 30;
                    }
                    break;
                case 1:
                    if (--self->timer == 0) {
                        return 0;
                    }
                    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_SLASH)) {
                        BattleTouch* touch = BtlPsyUtil_GetTouch();
                        self->x            = touch->startX;
                        self->y            = touch->startY;
                        self->previousX    = touch->endX;
                        self->previousY    = touch->endY;
                        BtlPsy_LineThunder_S_Strike(self);
                        if (BtlPsyMgr_UseOnce(self->effect) == FALSE) {
                            return 0;
                        }
                        BtlPsyUtil_FaceScreenX(touch->endX);
                        self->phase = 1;
                        self->timer = 30;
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

static void BtlPsy_LineThunder_S_Strike(BattlePsychLineThunder* self) {
    s32 x, y;

    BtlPsy_LineThunder_S_ClipToScreen(&x, &y, self->x, self->y, self->previousX, self->previousY);
    BattlePsych* effect    = self->effect;
    s32          previousX = self->previousX;
    s32          previousY = self->previousY;
    s32          lifetime  = effect->params[0];
    s32          kind;
    switch (effect->index) {
        default:
        case 0:
        case 1:
            kind = 0;
            break;
        case 2:
            kind = 1;
            break;
        case 3:
            kind = 2;
            break;
    }
    SubTsk_BtlPsy_SlashThunder_CreateTask(effect, kind, x, y, previousX, previousY, lifetime);
}

// Nonmatching: coordinate/register allocation and conditional-add scheduling differ.
static void BtlPsy_LineThunder_S_ClipToScreen(s32* outX, s32* outY, s32 x1, s32 y1, s32 x2, s32 y2) {
    s32 startX = x1 * 0x1000;
    s32 startY = y1 * 0x1000;
    s32 endX   = x2 * 0x1000;

    y2 *= 0x1000;
    if (startX == endX) {
        endX += 410;
    }
    if (startY == y2) {
        y2 += 410;
    }
    s32 dx        = endX - startX;
    s32 dy        = y2 - startY;
    s32 slope     = FX_Divide(dy, dx);
    s32 intercept = y2 - FX_Mul(slope, endX);
    s32 x         = 0;
    if (dx <= 0) {
        x = 0x100000;
    }
    s32 y = intercept + FX_Mul(slope, x);
    if (y < 0 || y > 0xC0000) {
        if (dy > 0) {
            y = 0;
        } else {
            y = 0xC0000;
        }
        x = FX_Divide(y - intercept, slope);
    }
    *outX = x >> 12;
    *outY = y >> 12;
}

char BtlPsy_LineThunder_S_TaskName[28] = "Task_BtlPsy_LineThunder_S";
