#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlPlayerUtil.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Psych/BtlCameraShake.h"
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

typedef struct BtlPsyPsychoQuake {
    /* 0x00 */ BattlePsych*      effect;
    /* 0x04 */ s32               phase;
    /* 0x08 */ BattleCameraShake camera;
    /* 0x20 */ s32               remainingTicks;
    /* 0x24 */ s32               releaseTimer;
    /* 0x28 */ s32               sampleTimer;
    /* 0x2C */ BattleSprite      spriteA;
    /* 0x8C */ BattleSprite      spriteB;
    /* 0xEC */ s32               spriteOffset;
    /* 0xF0 */ s32               opacity;
} BtlPsyPsychoQuake; // Size: 0xF4

static const TaskHandle Tsk_BtlPsy_PsychoQuake_K;

s32 BtlPsy_PsychoQuake_K_Start(BattlePsychStart* context, BattlePsych* effect) {
    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_SCRIBBLE) == FALSE) {
        return 0;
    }
    BattlePsych** arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_PsychoQuake_K.taskName);
    *arg              = effect;
    context->handle   = &Tsk_BtlPsy_PsychoQuake_K;
    context->arg      = arg;
    context->post     = NULL;
    return 1;
}

static s32 BtlPsy_PsychoQuake_K_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsych**      arg = args;
    BtlPsyPsychoQuake* self;

    switch (stage) {
        default:
        case 0:
            self = task->data;
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect = *arg;
            BtlPlayerUtil_PlayAttackVoice(0);
            BtlPsyMgr_UseOnce(self->effect);
            BtlPsyMgr_StartUseFlash(self->effect);
            BtlPsyUtil_SetCasting(1);
            BtlPsyUtil_KeepFacing();
            BtlCameraShake_Bind(&self->camera, 0, 0);
            BtlCameraShake_Start(&self->camera, 6, 0);
            BtlPsyAnim_Load(&self->spriteA, 2, 1, 192, 1);
            BtlPsyAnim_Load(&self->spriteB, 2, 1, 191, 0);
            self->phase        = 0;
            self->spriteOffset = 20;
            self->opacity      = 0;
            return 1;
        case 1: {
            BtlPsyPsychoQuake* self   = task->data;
            s32                result = 1;
            if (BtlPsyUtil_ShouldStop(self->effect)) {
                result = 0;
                goto done;
            }
            if (SndMgr_IsSEPlaying(SEIDX_SE_PSY_SYCOQUAKE01) == FALSE) {
                BtlSe_Play(SEIDX_SE_PSY_SYCOQUAKE01);
            }
            switch (self->phase) {
                case 0:
                    if (BtlCameraShake_Update(&self->camera, 819, 0, 0x8000)) {
                        BattleEnemyActor* unit = BtlList_GetHead(&gBattle->enemiesMain);
                        while (unit) {
                            if (unit->actor.position.z == 0 && unit->actor.zGravity && unit->group != 4 && unit->group != 7 &&
                                unit->group != 8 && unit->group != 12 && unit->group != 15)
                            {
                                BtlPsyUtil_Hold(unit, 4);
                            }
                            unit = BtlList_GetNext(&unit->node);
                        }
                        self->phase          = 1;
                        self->remainingTicks = self->effect->params[0];
                        self->releaseTimer   = 10;
                        self->sampleTimer    = 0;
                    }
                    break;
                case 1:
                    if (self->sampleTimer == 0) {
                        s16 x = RNG_Next(256);
                        s16 y = RNG_Next(192);
                        s32 worldY;
                        s32 worldX = BtlStage_ToWorldX(0, x);
                        worldY     = BtlStage_ToWorldY(0, y, 0);
                        BtlStage_ClampToFloor(&worldX, &worldY, 0, 0);
                        BtlStage_ToScreenX(0, worldX);
                        BtlStage_ToScreenY(0, worldY, 0);
                        self->sampleTimer = 1;
                    } else {
                        self->sampleTimer--;
                    }
                    BtlCameraShake_Update(&self->camera, 0, 0, 0x8000);
                    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_SCRIBBLE)) {
                        self->releaseTimer = 10;
                    }
                    self->releaseTimer--;
                    self->remainingTicks--;
                    if (self->releaseTimer == 0 || self->remainingTicks == 0) {
                        self->phase = 2;
                    }
                    break;
                case 2:
                    if (BtlCameraShake_Update(&self->camera, -819, 0, 0x8000)) {
                        result = 0;
                    }
                    break;
            }
            switch (self->phase) {
                case 0:
                case 1:
                    if (self->opacity < 0x1F000) {
                        self->opacity += 0x1000;
                    }
                    break;
                case 2:
                    if (self->opacity > 0) {
                        self->opacity -= 0x1000;
                    }
                    break;
            }
            if (self->spriteOffset > 0) {
                self->spriteOffset--;
            }
            if (SpriteMgr_IsAnimationFinished(&self->spriteA.sprite)) {
                BtlPsyAnim_SetAnim(&self->spriteA, 193, 0);
            }
            BtlSprite_Update(&self->spriteA);
            BtlSprite_Update(&self->spriteB);
        done:
            return result;
        }
        case 2:
            self = task->data;
            BtlSprite_SetPosition(&self->spriteA, 128, 96);
            BtlSprite_SetPosition(&self->spriteB, 128, (s16)(self->spriteOffset + 96));
            BtlSprite_SetSortKey(&self->spriteA, 0x384000);
            BtlSprite_SetSortKey(&self->spriteB, 0x385000);
            switch (self->phase) {
                case 0:
                case 1:
                    if (self->opacity > 0) {
                        if (self->opacity > 0x14000) {
                            BtlSprite_RenderTranslucent(&self->spriteA, self->opacity >> 12);
                        }
                        BtlSprite_RenderTranslucent(&self->spriteB, self->opacity >> 12);
                    }
                    break;
                case 2:
                    if (self->opacity > 0) {
                        BtlSprite_RenderTranslucent(&self->spriteA, self->opacity >> 12);
                        BtlSprite_RenderTranslucent(&self->spriteB, self->opacity >> 12);
                    }
                    break;
            }
            return 1;
        case 3: {
            BtlPsyPsychoQuake* self = task->data;
            BtlPsyUtil_SetCasting(0);
            BattlePsych*      effect = self->effect;
            BattleEnemyActor* unit   = BtlList_GetHead(&gBattle->enemiesMain);
            while (unit) {
                if (BtlPsyUtil_CanRelease(unit, 4)) {
                    BtlPsyUtil_Release(unit, 4);
                    BtlPsyUtil_AttackUnit(&effect->streak, 359, unit, unit->actor.position.x, 0, 0);
                }
                unit = BtlList_GetNext(&unit->node);
            }
            BtlCameraShake_Reset(&self->camera);
            SndMgr_StopPlayingSE(SEIDX_SE_PSY_SYCOQUAKE01);
            BtlSprite_Release(&self->spriteA);
            BtlSprite_Release(&self->spriteB);
            return 1;
        }
    }
}

static char             BtlPsy_PsychoQuake_K_TaskName[28] = "Tsk_BtlPsy_PsychoQuake_K";
static const TaskHandle Tsk_BtlPsy_PsychoQuake_K          = {BtlPsy_PsychoQuake_K_TaskName, BtlPsy_PsychoQuake_K_RunTask,
                                                             sizeof(BtlPsyPsychoQuake)};
