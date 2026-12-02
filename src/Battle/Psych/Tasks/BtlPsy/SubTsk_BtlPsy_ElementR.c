#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "SndMgr.h"
#include "SndMgrSeIdx.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyElementR {
    /* 0x000 */ BattlePsych* effect;
    /* 0x004 */ Vec2p        position;
    /* 0x00C */ s32          delay;
    /* 0x010 */ s32          releasedFrames;
    /* 0x014 */ BattleSprite sprites[3];
    /* 0x134 */ s32          phase;
    /* 0x138 */ u8           directions[16];
    /* 0x148 */ s32          directionIndex;
    /* 0x14C */ s32          auraOpacity;
    /* 0x150 */ s32          cancelled;
} BtlPsyElementR; // Size: 0x154

static const TaskHandle SubTsk_BtlPsy_ElementR;
static void             SubTsk_BtlPsy_ElementR_Finish(BtlPsyElementR* self);
static void             SubTsk_BtlPsy_ElementR_EmitSpark(BtlPsyElementR* self);
static void             SubTsk_BtlPsy_ElementR_ShuffleDirections(BtlPsyElementR* self);

s32 SubTsk_BtlPsy_ElementR_Start(BattlePsychStart* context, BattlePsych* effect) {
    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_RAPID_TAP) == FALSE) {
        return 0;
    }
    BattlePsych** arg = BtlPsyMgr_Alloc(sizeof(*arg), SubTsk_BtlPsy_ElementR.taskName);
    *arg              = effect;
    context->handle   = &SubTsk_BtlPsy_ElementR;
    context->arg      = arg;
    context->post     = NULL;
    return 1;
}

static s32 SubTsk_BtlPsy_ElementR_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsych**   arg = args;
    BtlPsyElementR* self;

    switch (stage) {
        default:
        case 0: {
            self               = task->data;
            BattleTouch* touch = BtlPsyUtil_GetTouch();
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect     = *arg;
            self->position.x = touch->x;
            self->position.y = touch->y;
            self->cancelled  = 0;
            BtlPsyAnim_Load(&self->sprites[0], 2, 1, 108, 1);
            BtlPsyAnim_Load(&self->sprites[1], 2, 1, 111, 0);
            BtlPsyAnim_Load(&self->sprites[2], 2, 1, 130, 0);
            for (s32 i = 0; i < 3; i++) {
                CmnTsk_BtlPsy_EffBrilliant_CreateTask(self->position.x, self->position.y, 2, i + 113, 8, 0, 20);
            }
            SubTsk_BtlPsy_ElementR_ShuffleDirections(self);
            BtlPsyUtil_SetCasting(1);
            BtlPsyUtil_FaceScreenX(touch->x);
            BtlPsyMgr_StartUseFlash(self->effect);
            self->phase       = 0;
            self->delay       = 20;
            self->auraOpacity = 0;
            return 1;
        }
        case 1: {
            BtlPsyElementR* self = task->data;
            if (self->cancelled == 0 && (BtlPsyUtil_ShouldStop(self->effect) || BtlPsyMgr_UseOnce(self->effect) == FALSE)) {
                self->cancelled = 1;
                switch (self->phase) {
                    case 0:
                    case 1:
                    case 3:
                        BtlPsyUtil_SetCasting(0);
                        return 0;
                    case 2:
                        SubTsk_BtlPsy_ElementR_Finish(self);
                        break;
                }
            }
            switch (self->phase) {
                case 0:
                    if (--self->delay == 0) {
                        self->phase = 1;
                    }
                    break;
                case 1:
                    if (SpriteMgr_IsAnimationFinished(&self->sprites[0].sprite)) {
                        BtlPsyAnim_SetAnim(&self->sprites[0], 110, 0);
                        self->phase          = 2;
                        self->releasedFrames = 0;
                        self->auraOpacity    = 0x3000;
                    } else {
                        self->auraOpacity += 1229;
                        if (self->auraOpacity > 0x3000) {
                            self->auraOpacity = 0x3000;
                        }
                    }
                    break;
                case 2:
                    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_RAPID_TAP)) {
                        self->releasedFrames = 0;
                    }
                    if (self->releasedFrames == 0) {
                        for (s32 i = 0; i < 3; i++) {
                            SubTsk_BtlPsy_ElementR_EmitSpark(self);
                        }
                        BtlPsyMgr_StartUseFlash(self->effect);
                        BtlSe_PlayPanned(SEIDX_SE_PSY_EGENERATE_SHOT01_01, (s16)self->position.x);
                    }
                    if (++self->releasedFrames >= 30) {
                        SubTsk_BtlPsy_ElementR_Finish(self);
                    }
                    break;
                case 3:
                    if (SpriteMgr_IsAnimationFinished(&self->sprites[0].sprite)) {
                        return 0;
                    }
                    self->auraOpacity -= 1229;
                    if (self->auraOpacity < 0) {
                        self->auraOpacity = 0;
                    }
                    break;
            }
            if (SndMgr_IsSEPlaying(SEIDX_SE_PSY_EGENERATE_BOOT01_01) == FALSE) {
                BtlSe_PlayPanned(SEIDX_SE_PSY_EGENERATE_BOOT01_01, (s16)self->position.x);
            }
            if (self->phase) {
                BtlSprite_Update(&self->sprites[0]);
                BtlSprite_Update(&self->sprites[1]);
                BtlSprite_Update(&self->sprites[2]);
            }
            return 1;
        }
        case 2: {
            BtlPsyElementR* self = task->data;
            s16             x    = self->position.x;
            s16             y    = self->position.y;
            if (self->phase == 0) {
                return 1;
            }
            BtlSprite_SetPosition(&self->sprites[0], x, y);
            BtlSprite_SetSortKey(&self->sprites[0], 0x383000);
            BtlSprite_Render(&self->sprites[0]);
            if (self->auraOpacity >= 0x1000) {
                BtlSprite_SetPosition(&self->sprites[2], x, y);
                BtlSprite_SetSortKey(&self->sprites[2], 0x382000);
                BtlSprite_SetAffineTransform(&self->sprites[2], 0, 0x199A, 0x199A, 0);
                BtlSprite_RenderTranslucent(&self->sprites[2], self->auraOpacity >> 12);
            }
            if (self->phase == 2) {
                BtlSprite_SetPosition(&self->sprites[1], x, y);
                BtlSprite_SetSortKey(&self->sprites[0], 0x384000);
                BtlSprite_Render(&self->sprites[1]);
            }
            return 1;
        }
        case 3:
            self = task->data;
            BtlSprite_Release(&self->sprites[0]);
            BtlSprite_Release(&self->sprites[1]);
            BtlSprite_Release(&self->sprites[2]);
            SndMgr_StopPlayingSE(SEIDX_SE_PSY_EGENERATE_BOOT01_01);
            return 1;
    }
}

static void SubTsk_BtlPsy_ElementR_Finish(BtlPsyElementR* self) {
    BtlPsyUtil_SetCasting(0);
    BtlPsyAnim_SetAnim(&self->sprites[0], 109, 1);
    self->phase = 3;
}

static void SubTsk_BtlPsy_ElementR_EmitSpark(BtlPsyElementR* self) {
    SubTsk_BtlPsy_Spark_CreateTask(&self->effect->streak, self->position.x, self->position.y,
                                   self->directions[self->directionIndex] * 0x1000, 0x5000, 0x1000);
    self->directionIndex = (self->directionIndex + 1) % 16;
}

static void SubTsk_BtlPsy_ElementR_ShuffleDirections(BtlPsyElementR* self) {
    for (s32 i = 0; i < 16; i++) {
        self->directions[i] = i;
    }
    for (s32 i = 0; i < 16; i++) {
        u16 a               = RNG_Next(16);
        u16 b               = RNG_Next(16);
        u8  temp            = self->directions[a];
        self->directions[a] = self->directions[b];
        self->directions[b] = temp;
    }
    self->directionIndex = 0;
}

// mwcc emits these definitions in reverse order within their linked sections.
static char             SubTsk_BtlPsy_ElementR_TaskName[24] = "SubTsk_BtlPsy_ElementR";
static const TaskHandle SubTsk_BtlPsy_ElementR              = {SubTsk_BtlPsy_ElementR_TaskName, SubTsk_BtlPsy_ElementR_RunTask,
                                                               sizeof(BtlPsyElementR)};
