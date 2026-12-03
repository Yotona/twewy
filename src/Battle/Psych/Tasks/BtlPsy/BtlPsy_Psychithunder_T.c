#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "SpriteMgr.h"
#include <nitro/fx.h>
#include <nitro/mi/cpumem.h>

typedef struct BtlPsy_Psychithunder_T {
    /* 0x00 */ s32          phase;
    /* 0x04 */ BattlePsych* effect;
    /* 0x08 */ u8           timer;
    /* 0x09 */ u8           reserved;
    /* 0x0A */ s16          x;
    /* 0x0C */ s16          y;
    /* 0x0E */ u16          padding;
    /* 0x10 */ u32          taskIds[2];
} BtlPsy_Psychithunder_T; // Size: 0x18

static const TaskHandle Task_BtlPsy_Psychithunder_T;
static void             BtlPsy_Psychithunder_T_Strike(BtlPsy_Psychithunder_T* self);

s32 BtlPsy_Psychithunder_T_Start(BattlePsychStart* context, BattlePsych* effect) {
    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_TAP) == FALSE) {
        return 0;
    }
    BattlePsychArgs  value = {effect};
    BattlePsychArgs* arg   = BtlPsyMgr_Alloc(sizeof(*arg), Task_BtlPsy_Psychithunder_T.taskName);
    *arg                   = value;
    context->handle        = &Task_BtlPsy_Psychithunder_T;
    context->arg           = arg;
    context->post          = NULL;
    return 1;
}

static s32 BtlPsy_Psychithunder_T_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsychArgs*        arg = args;
    BtlPsy_Psychithunder_T* self;

    switch (stage) {
        default:
        case 0: {
            self               = task->data;
            BattleTouch* touch = BtlPsyUtil_GetTouch();
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect     = arg->effect;
            self->x          = touch->x;
            self->y          = touch->y;
            self->taskIds[0] = -1;
            self->taskIds[1] = -1;
            BtlPsyUtil_FaceScreenX(touch->x);
            BtlPsyUtil_SetCasting(1);
            BtlPsyUtil_FaceScreenX(touch->x);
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
                        BtlPsy_Psychithunder_T_Strike(self);
                        BtlPsyMgr_UseOnce(self->effect);
                        self->phase = 1;
                    }
                    break;
                case 1:
                    if (BtlPsyUtil_IsTaskValid(&self->taskIds[0]) == 0) {
                        return 0;
                    }
                    break;
            }
            return 1;
        case 2:
            return 1;
        case 3: {
            BtlPsy_Psychithunder_T* data = task->data;
            for (s32 i = 0; i < 2; i++) {
                if (data->taskIds[i] != (u32)-1 && BtlPsyUtil_IsTaskValid(&data->taskIds[i])) {
                    BtlPsyUtil_DeleteTask(data->taskIds[i]);
                }
            }
            BtlPsyUtil_SetCasting(0);
            return 1;
        }
    }
}

static void BtlPsy_Psychithunder_T_Strike(BtlPsy_Psychithunder_T* self) {
    BattleActor* player  = BtlPsyUtil_GetPlayer();
    s32          playerY = player->screenY;
    s32          x;
    s32          targetX = self->x;
    s32          targetY = self->y;
    BattlePsych* effect  = self->effect;

    if (targetX < player->screenX) {
        x = player->screenX - 24;
    } else {
        x = player->screenX + 24;
    }
    s32 y        = playerY - 39;
    s32 lifetime = effect->params[0];
    if (effect->index == 2) {
        s32 angle = BtlPsyUtil_GetAnglePx(x, y, targetX, targetY);
        u16 first = angle + 0x1000;
        s32 dx    = FX_Mul(FX_CosIdx(first), 0x64000);
        s32 dy    = FX_Mul(FX_SinIdx(first), 0x64000);
        self->taskIds[0] =
            SubTsk_BtlPsy_SlashThunder_CreateTask(self->effect, 3, x, y, x + (dx >> 12), y + (dy >> 12), lifetime);
        u16 second = angle - 0x1000;
        dx         = FX_Mul(FX_CosIdx(second), 0x64000);
        dy         = FX_Mul(FX_SinIdx(second), 0x64000);
        self->taskIds[1] =
            SubTsk_BtlPsy_SlashThunder_CreateTask(self->effect, 3, x, y, x + (dx >> 12), y + (dy >> 12), lifetime);
        return;
    }
    self->taskIds[0] = SubTsk_BtlPsy_SlashThunder_CreateTask(effect, 3, x, y, targetX, targetY, lifetime);
}

extern char             BtlPsy_LineThunder_S_TaskName[28];
static char             BtlPsy_Psychithunder_T_TaskName[28] = "Task_BtlPsy_Psychithunder_T";
const TaskHandle        Task_BtlPsy_LineThunder_S           = {BtlPsy_LineThunder_S_TaskName, BtlPsy_LineThunder_S_RunTask,
                                                               sizeof(BattlePsychLineThunder)};
static const TaskHandle Task_BtlPsy_Psychithunder_T         = {BtlPsy_Psychithunder_T_TaskName, BtlPsy_Psychithunder_T_RunTask,
                                                               sizeof(BtlPsy_Psychithunder_T)};
