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
#include <nitro/math.h>
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyElementKRay {
    /* 0x00 */ s32          active;
    /* 0x04 */ BattleSprite sprite;
    /* 0x64 */ s32          angle;
} BtlPsyElementKRay; // Size: 0x68

typedef struct BtlPsyElementK {
    /* 0x000 */ BattlePsych*      effect;
    /* 0x004 */ s32               phase;
    /* 0x008 */ s32               heldFrames;
    /* 0x00C */ s32               releasedFrames;
    /* 0x010 */ BattleSprite      sprite;
    /* 0x070 */ s16               x;
    /* 0x072 */ s16               y;
    /* 0x074 */ BtlPsyElementKRay rays[3];
    /* 0x1AC */ s32               emitTimer;
    /* 0x1B0 */ u8                directions[8];
    /* 0x1B8 */ s32               directionIndex;
    /* 0x1BC */ BattleSprite      aura;
    /* 0x21C */ s32               auraOpacity;
    /* 0x220 */ s32               auraScale;
    /* 0x224 */ s32               cancelled;
} BtlPsyElementK; // Size: 0x228

static const TaskHandle SubTsk_BtlPsy_ElementK;
static void             SubTsk_BtlPsy_ElementK_NextPhase(BtlPsyElementK* self);
static void             SubTsk_BtlPsy_ElementK_Finish(BtlPsyElementK* self);
static void             SubTsk_BtlPsy_ElementK_InitRay(BtlPsyElementKRay* ray);
static void             SubTsk_BtlPsy_ElementK_FireRay(BtlPsyElementKRay* ray, s32 level, s32 direction);
static void             SubTsk_BtlPsy_ElementK_UpdateRay(BtlPsyElementKRay* ray, s16 x, s16 y, BattlePsych* effect);
static void             SubTsk_BtlPsy_ElementK_RenderRay(BtlPsyElementKRay* ray, s32 x, s32 y);
static void             SubTsk_BtlPsy_ElementK_ReleaseRay(BtlPsyElementKRay* ray);

s32 SubTsk_BtlPsy_ElementK_Start(BattlePsychStart* context, BattlePsych* effect) {
    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_SCRIBBLE) == FALSE) {
        return 0;
    }
    BattlePsych** arg = BtlPsyMgr_Alloc(sizeof(*arg), SubTsk_BtlPsy_ElementK.taskName);
    *arg              = effect;
    context->handle   = &SubTsk_BtlPsy_ElementK;
    context->arg      = arg;
    context->post     = NULL;
    return 1;
}

static s32 SubTsk_BtlPsy_ElementK_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsych**   arg = args;
    BtlPsyElementK* self;

    switch (stage) {
        default:
        case 0: {
            self               = task->data;
            BattleTouch* touch = BtlPsyUtil_GetTouch();
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect    = *arg;
            self->x         = touch->sweepCenterX;
            self->y         = touch->sweepCenterY;
            self->cancelled = 0;
            BtlPsyAnim_Load(&self->sprite, 2, 1, 116, 1);
            BtlPsyAnim_Load(&self->aura, 2, 1, 130, 0);
            for (s32 i = 0; i < 3; i++) {
                SubTsk_BtlPsy_ElementK_InitRay(&self->rays[i]);
            }
            BtlPsyUtil_SetCasting(1);
            BtlPsyUtil_FaceScreenX(touch->x);
            BtlPsyMgr_StartUseFlash(self->effect);
            self->phase       = 0;
            self->auraOpacity = 0;
            self->auraScale   = 0;
            return 1;
        }
        case 1: {
            BtlPsyElementK* self = task->data;
            s32             i;
            if (self->cancelled == 0 && (BtlPsyUtil_ShouldStop(self->effect) || BtlPsyMgr_UseOnce(self->effect) == FALSE)) {
                self->cancelled = 1;
                switch (self->phase) {
                    case 0:
                        BtlPsyUtil_SetCasting(0);
                        return 0;
                    case 5:
                        break;
                    default:
                        SubTsk_BtlPsy_ElementK_Finish(self);
                        break;
                }
            }
            switch (self->phase) {
                case 0:
                    if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                        SubTsk_BtlPsy_ElementK_NextPhase(self);
                    }
                    break;
                case 1:
                case 2:
                case 3:
                case 4:
                    self->auraScale = FX_Mul((self->phase - 1) * 0x1000, 819) + 0x1666;
                    self->auraOpacity += 1229;
                    if (self->auraOpacity > 0x3000) {
                        self->auraOpacity = 0x3000;
                    }
                    BtlPsyUtil_AttackAtScreen(&self->effect->streak, 352, self->x, self->y, 0, 0);
                    self->emitTimer++;
                    if (self->emitTimer == 6) {
                        self->emitTimer = 0;
                        for (i = 0; i < 3; i++) {
                            if (self->rays[i].active == 0) {
                                SubTsk_BtlPsy_ElementK_FireRay(&self->rays[i], self->phase - 1,
                                                               self->directions[self->directionIndex]);
                                self->directionIndex = (self->directionIndex + 1) % 8;
                            }
                        }
                    }
                    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_SCRIBBLE)) {
                        if (self->phase < 4 && ++self->heldFrames == 25) {
                            SubTsk_BtlPsy_ElementK_NextPhase(self);
                        }
                    } else if (++self->releasedFrames == 30) {
                        SubTsk_BtlPsy_ElementK_Finish(self);
                    }
                    break;
                case 5:
                    if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                        return 0;
                    }
                    self->auraOpacity -= 1229;
                    if (self->auraOpacity < 0) {
                        self->auraOpacity = 0;
                    }
                    break;
            }
            for (i = 0; i < 3; i++) {
                SubTsk_BtlPsy_ElementK_UpdateRay(&self->rays[i], self->x, self->y, self->effect);
            }
            if (SndMgr_IsSEPlaying(SEIDX_SE_PSY_EGENERATE_BOOT01_01) == FALSE) {
                BtlSe_PlayPanned(SEIDX_SE_PSY_EGENERATE_BOOT01_01, self->x);
            }
            BtlSprite_Update(&self->sprite);
            BtlSprite_Update(&self->aura);
            return 1;
        }
        case 2: {
            BtlPsyElementK* self = task->data;
            BtlSprite_SetPosition(&self->sprite, self->x, self->y);
            BtlSprite_SetSortKey(&self->sprite, 0x384000);
            BtlSprite_Render(&self->sprite);
            if (self->auraOpacity >= 0x1000) {
                BtlSprite_SetPosition(&self->aura, self->x, self->y);
                BtlSprite_SetSortKey(&self->aura, 0x383000);
                BtlSprite_SetAffineTransform(&self->aura, 0, self->auraScale, self->auraScale, 0);
                BtlSprite_RenderTranslucent(&self->aura, self->auraOpacity >> 12);
            }
            for (s32 i = 0; i < 3; i++) {
                SubTsk_BtlPsy_ElementK_RenderRay(&self->rays[i], self->x, self->y);
            }
            return 1;
        }
        case 3:
            self = task->data;
            BtlSprite_Release(&self->sprite);
            BtlSprite_Release(&self->aura);
            for (s32 i = 0; i < 3; i++) {
                SubTsk_BtlPsy_ElementK_ReleaseRay(&self->rays[i]);
            }
            SndMgr_StopPlayingSE(SEIDX_SE_PSY_EGENERATE_BOOT01_01);
            return 1;
    }
}

static void SubTsk_BtlPsy_ElementK_NextPhase(BtlPsyElementK* self) {
    self->phase++;
    self->heldFrames     = 0;
    self->releasedFrames = 0;
    self->emitTimer      = 0;
    BtlPsyAnim_SetAnim(&self->sprite, self->phase + 116, 0);
    for (u8 i = 0; i < 8; i++) {
        self->directions[i] = i;
    }
    for (u8 i = 0; i < 16; i++) {
        u16 a               = RNG_Next(8);
        u16 b               = RNG_Next(8);
        u8  temp            = self->directions[a];
        self->directions[a] = self->directions[b];
        self->directions[b] = temp;
    }
    self->directionIndex = 0;
}

static void SubTsk_BtlPsy_ElementK_Finish(BtlPsyElementK* self) {
    self->phase = 5;
    BtlPsyAnim_SetAnim(&self->sprite, 121, 1);
    BtlPsyUtil_SetCasting(0);
}

static void SubTsk_BtlPsy_ElementK_InitRay(BtlPsyElementKRay* ray) {
    ray->active = 0;
    BtlPsyAnim_Load(&ray->sprite, 2, 1, 122, 1);
}

static void SubTsk_BtlPsy_ElementK_FireRay(BtlPsyElementKRay* ray, s32 level, s32 direction) {
    ray->active   = 1;
    ray->angle    = direction * 0x2000;
    s32 animation = direction & 1 ? 122 : 126;
    animation += level;
    BtlPsyAnim_SetAnim(&ray->sprite, animation, 1);
    BtlSprite_Restart(&ray->sprite);
    BtlSprite_SetAffineTransform(&ray->sprite, (direction / 2) * 0x4000, 0x1000, 0x1000, 0);
}

static void SubTsk_BtlPsy_ElementK_UpdateRay(BtlPsyElementKRay* ray, s16 x, s16 y, BattlePsych* effect) {
    if (ray->active == 0) {
        return;
    }
    if (SpriteMgr_IsAnimationFinished(&ray->sprite.sprite)) {
        ray->active = 0;
        return;
    }
    s16 offsetX = FX_Mul(COS2(FX_SinCosTable_, ray->angle), 0x24000) >> 12;
    s16 offsetY = FX_Mul(SIN2(FX_SinCosTable_, ray->angle), 0x24000) >> 12;
    BtlPsyUtil_AttackAtScreen(&effect->streak, 353, (s16)(x + offsetX), (s16)(y + offsetY), 0, 0);
    BtlSprite_Update(&ray->sprite);
}

static void SubTsk_BtlPsy_ElementK_RenderRay(BtlPsyElementKRay* ray, s32 x, s32 y) {
    if (ray->active == 0) {
        return;
    }
    BtlSprite_SetPosition(&ray->sprite, x, y);
    BtlSprite_SetSortKey(&ray->sprite, 0x385000);
    BtlSprite_Render(&ray->sprite);
}

static void SubTsk_BtlPsy_ElementK_ReleaseRay(BtlPsyElementKRay* ray) {
    BtlSprite_Release(&ray->sprite);
}

static char             SubTsk_BtlPsy_ElementK_TaskName[24] = "SubTsk_BtlPsy_ElementK";
static const TaskHandle SubTsk_BtlPsy_ElementK              = {SubTsk_BtlPsy_ElementK_TaskName, SubTsk_BtlPsy_ElementK_RunTask,
                                                               sizeof(BtlPsyElementK)};
