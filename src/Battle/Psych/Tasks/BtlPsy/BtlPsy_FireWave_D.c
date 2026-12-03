#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Psych/BtlMic.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsy_FireWave_D {
    /* 0x00 */ BattlePsych* effect;
    /* 0x04 */ Vec2p        position;
    /* 0x0C */ s16          activeTicks;
    /* 0x0E */ u16          flags;
    /* 0x10 */ s16          wasHeld;
    /* 0x12 */ s16          phase;
    /* 0x14 */ s32          hasSpawned;
    /* 0x18 */ s32          exhausted;
    /* 0x1C */ s16          emitTimer;
    /* 0x1E */ u16          pad_1E;
    /* 0x20 */ u64          seed;
    /* 0x28 */ u64          multiplier;
    /* 0x30 */ u64          increment;
} BtlPsy_FireWave_D; // Size: 0x38

typedef struct FireWaveDef {
    /* 0x00 */ s32 kind;
    /* 0x04 */ s32 attackId;
} FireWaveDef; // Size: 0x8

static const FireWaveDef BtlPsy_FireWave_D_Kinds[5];
static const TaskHandle  Tsk_BtlPsy_FireWave_D;

s32 BtlPsy_FireWave_D_Start(BattlePsychStart* context, BattlePsych* effect) {
    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_DRAG) == FALSE) {
        return 0;
    }
    if (BtlTouch_IsTargetKind(BTL_TOUCH_TARGET_PLAYER)) {
        return 0;
    }
    BattlePsych** arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_FireWave_D.taskName);
    *arg              = effect;
    context->handle   = &Tsk_BtlPsy_FireWave_D;
    context->arg      = arg;
    context->post     = NULL;
    return 1;
}

// Nonmatching: register allocation differs.
static s32 BtlPsy_FireWave_D_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlPsy_FireWave_D* wave;

    switch (stage) {
        default:
        case 0:
            wave = task->data;
            MI_CpuSet(wave, 0, sizeof(*wave));
            wave->effect     = *(BattlePsych**)args;
            wave->position.x = BtlStage_ToWorldX(0, gBattle->touchWork.x);
            wave->position.y = BtlStage_ToWorldY(0, gBattle->touchWork.y, 0);
            wave->flags      = 0;
            wave->hasSpawned = 0;
            wave->exhausted  = 0;
            wave->seed       = 7;
            wave->multiplier = 0x5D588B656C078965ULL;
            wave->increment  = 0x269EC3;
            BtlPsyUtil_SetCasting(1);
            BtlPsyUtil_FaceX(wave->position.x);
            return 1;
        case 1:
            wave = task->data;
            if (BtlPsyUtil_ShouldStop(wave->effect)) {
                return 0;
            }
            switch (wave->phase) {
                case 0:
                    wave->phase++;
                    wave->emitTimer = 0;
                    break;
                case 1:
                    if (wave->wasHeld == 0) {
                        wave->position.x  = BtlStage_ToWorldX(0, gBattle->touchWork.x);
                        wave->position.y  = BtlStage_ToWorldY(0, gBattle->touchWork.y, 0);
                        wave->activeTicks = 0;
                        wave->flags |= 1;
                    }
                    wave->wasHeld = 0;
                    wave->phase++;
                    break;
                case 3:
                    wave->activeTicks = 0;
                    return 0;
            }
            wave->flags &= ~1;
            if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_DRAG) && wave->exhausted == 0) {
                if (BtlPsyMgr_UseOnce(wave->effect) == FALSE) {
                    wave->exhausted = 1;
                }
                wave->flags |= 1;
            }
            if (wave->flags & 1) {
                s32 x = BtlStage_ToWorldX(0, gBattle->touchWork.x);
                s32 y = BtlStage_ToWorldY(0, gBattle->touchWork.y, 0);
                wave->position.x += (x - wave->position.x) >> 3;
                wave->position.y += (y - wave->position.y) >> 3;
                BtlStage_ClampToFloor(&wave->position.x, &wave->position.y, 0, 0);
                wave->emitTimer--;
                if (wave->emitTimer < 0) {
                    s32 attackId = BtlPsy_FireWave_D_Kinds[wave->effect->index].attackId;
                    if (attackId == 341 && BtlMic_HasFullPinSet()) {
                        attackId = 342;
                    }
                    BattlePsych* effect   = wave->effect;
                    s32          speed    = effect->params[0];
                    s32          scale    = effect->params[1];
                    u16          angle    = RNG_Next(32) << 11;
                    u32          parentId = ((u32)task->generation << 16) | task->id;
                    SubTsk_BtlPsy_FireChild_CreateTask(effect, wave->position.x, wave->position.y,
                                                       BtlPsy_FireWave_D_Kinds[effect->index].kind, attackId, scale, speed,
                                                       angle, parentId);
                    BtlPsyMgr_StartUseFlash(wave->effect);
                    wave->seed       = wave->seed * wave->multiplier + wave->increment;
                    wave->emitTimer  = ((u64)(u32)(wave->seed >> 32) * 3 >> 32) + 1;
                    wave->hasSpawned = 1;
                }
                BtlPsyUtil_FaceX(wave->position.x);
                if (wave->hasSpawned) {
                    BtlStage_SetCameraTarget(0, wave->position.x, wave->position.y, 0);
                }
                wave->activeTicks++;
            } else {
                if (wave->phase == 2) {
                    wave->phase++;
                }
                wave->wasHeld = 0;
            }
            return 1;
        case 2:
            return 1;
        case 3:
            BtlPsyUtil_SetCasting(0);
            return 1;
    }
}

static const FireWaveDef BtlPsy_FireWave_D_Kinds[5] = {
    {104, 337},
    {104, 338},
    {106, 339},
    {104, 340},
    {105, 341}
};
static const TaskHandle Tsk_BtlPsy_FireWave_D = {"Tsk_BtlPsy_FireWave_D", BtlPsy_FireWave_D_RunTask,
                                                 sizeof(BtlPsy_FireWave_D)};
