#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "SndMgrSeIdx.h"
#include "SpriteMgr.h"
#include <nitro/math.h>
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyLime {
    /* 0x00 */ BattlePsych* effect;
    /* 0x04 */ s32          phase;
    /* 0x08 */ s32          entered;
    /* 0x0C */ BattleSprite sprite;
    /* 0x6C */ Vec          position;
    /* 0x78 */ Vec          target;
    /* 0x84 */ s32          angle;
    /* 0x88 */ s32          speed;
    /* 0x8C */ BattleSprite icon;
} BtlPsyLime; // Size: 0xEC

static const TaskHandle SubTsk_BtlPsy_Lime_T;

s32 SubTsk_BtlPsy_Lime_T_Start(BattlePsychStart* context, BattlePsych* effect) {
    if (BtlPsyMgr_CountLive(effect->state)) {
        return 0;
    }
    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_TAP) == FALSE) {
        return 0;
    }
    BattlePsych** arg = BtlPsyMgr_Alloc(sizeof(*arg), SubTsk_BtlPsy_Lime_T.taskName);
    *arg              = effect;
    context->handle   = &SubTsk_BtlPsy_Lime_T;
    context->arg      = arg;
    context->post     = NULL;
    return 1;
}

// Nonmatching: the initial animation call schedules its sprite address before the final zero argument.
static s32 SubTsk_BtlPsy_Lime_T_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsych** arg = args;
    BtlPsyLime*   self;

    switch (stage) {
        default:
        case 0: {
            self               = task->data;
            BattleTouch* touch = &gBattle->touchWork;
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect  = *arg;
            self->phase   = 0;
            self->entered = 0;
            BtlPsyUtil_SetCasting(1);
            self->target.z = -0x8000;
            self->target.x = BtlStage_ToWorldX(0, touch->x);
            self->target.y = BtlStage_ToWorldY(0, touch->y, self->target.z);
            BtlStage_ClampToFloor(&self->target.x, &self->target.y, 0, 0);
            self->position.z = -0x20000;
            self->position.x = BtlStage_ToWorldX(0, 0);
            self->position.y = self->target.y;
            BtlStage_ClampToFloor(&self->position.x, &self->position.y, 0, 0);
            self->angle = BtlPsyUtil_GetAngle(self->position.x, self->position.z, self->target.x, self->target.z);
            self->speed = self->effect->params[0];
            BtlPsyAnim_Load(&self->sprite, 2, 1, 175, 0);
            BtlSprite_SetAnim(&self->sprite, 0, 0);
            BtlHit_LoadSpark(0, &self->icon, 2);
            BtlPsyMgr_UseOnce(self->effect);
            BtlPsyMgr_StartUseFlash(self->effect);
            BtlPsyUtil_FaceScreenX(touch->x);
            self->effect->unk_0A++;
            BtlSe_PlayPanned(SEIDX_SE_PSY_RHYME_FLY01_01, touch->x);
            return 1;
        }
        case 1:
            self = task->data;
            if (self->phase == 0 || self->phase == 2) {
                self->position.x += FX_Mul(self->speed, COS2(FX_SinCosTable_, self->angle));
                self->position.z += FX_Mul(self->speed, SIN2(FX_SinCosTable_, self->angle));
            }
            switch (self->phase) {
                case 0:
                    if (self->entered == 0 && BtlStage_ToScreenX(0, self->position.x) > 0 &&
                        BtlStage_ToScreenY(0, self->position.y, self->position.z) > 0)
                    {
                        BtlSe_PlayAtMainX(162, self->position.x);
                        self->entered = 1;
                        break;
                    }
                    if (BtlPsyUtil_GetDistance(self->position.x, self->position.z, self->target.x, self->target.z) <= 0x4000) {
                        self->phase = 1;
                    }
                    break;
                case 1:
                    if (BtlPsyUtil_AttackAt(&self->effect->streak, 336, self->position.x, self->position.y, self->position.z,
                                            0, 0) == 1)
                    {
                        self->phase = 3;
                        BtlSprite_SetAnim(&self->sprite, 2, 1);
                        BtlSe_PlayAtMainX(175, self->position.x);
                        break;
                    }
                    self->phase = 2;
                    self->angle = (u16)(0x10000 - self->angle);
                    BtlSprite_SetAnim(&self->sprite, 1, 0);
                    BtlSe_PlayAtMainX(163, self->position.x);
                    break;
                case 3:
                    if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                        BtlSprite_SetAnim(&self->sprite, 3, 1);
                        self->phase = 4;
                    }
                    break;
                case 4:
                    if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                        self->phase = 2;
                        self->angle = (u16)(0x10000 - self->angle);
                        BtlSprite_SetAnim(&self->sprite, 1, 0);
                        BtlSe_PlayAtMainX(163, self->position.x);
                    }
                    break;
                case 2:
                    if (BtlStage_ToScreenX(0, self->position.x) > 320 ||
                        BtlStage_ToScreenY(0, self->position.y, self->position.z) < 0)
                    {
                        return 0;
                    }
                    break;
            }
            BtlSprite_Update(&self->sprite);
            BtlSprite_Update(&self->icon);
            return 1;
        case 2: {
            self  = task->data;
            s32 y = BtlStage_ToScreenY(0, self->position.y, self->position.z);
            s32 x = BtlStage_ToScreenX(0, self->position.x);
            BtlSprite_SetPosition(&self->sprite, x, y);
            BtlSprite_Render(&self->sprite);
            BtlHit_DrawSpark(&self->icon, self->position.x, self->position.y);
            return 1;
        }
        case 3:
            self = task->data;
            BtlPsyUtil_SetCasting(0);
            BtlSprite_Release(&self->sprite);
            BtlSprite_Release(&self->icon);
            self->effect->unk_0A--;
            return 1;
    }
}

static char             SubTsk_BtlPsy_Lime_T_TaskName[24] = "SubTsk_BtlPsy_Lime_T";
static const TaskHandle SubTsk_BtlPsy_Lime_T              = {SubTsk_BtlPsy_Lime_T_TaskName, SubTsk_BtlPsy_Lime_T_RunTask,
                                                             sizeof(BtlPsyLime)};
