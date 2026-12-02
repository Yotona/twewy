#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Psych/BtlMic.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "SpriteMgr.h"
#include <nitro/math.h>
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyShockWaveKind {
    /* 0x00 */ s32 speed;           // initial travel speed
    /* 0x04 */ s32 acceleration;
    /* 0x08 */ s32 animation;       // sprite animation
    /* 0x0C */ s32 effectAnimation; // travelling effect animation
    /* 0x10 */ s32 attackKind;
    /* 0x14 */ s32 trailSound;      // played while the wave trails
    /* 0x18 */ s32 spawnSound;      // played while spawning child waves
} BtlPsyShockWaveKind;              // Size: 0x1C

typedef struct BtlPsyShockWaveBody {
    /* 0x00 */ BattlePsych*   effect;
    /* 0x04 */ s32            kind;
    /* 0x08 */ s32            x;
    /* 0x0C */ s32            y;
    /* 0x10 */ s32            z;
    /* 0x14 */ s32            angle;
    /* 0x18 */ s32            speed;
    /* 0x1C */ s32            acceleration;
    /* 0x20 */ s32            distance;
    /* 0x24 */ s32            distanceLimit;
    /* 0x28 */ s32            scale;
    /* 0x2C */ s32            targetAngle;
    /* 0x30 */ s32            phase;
    /* 0x34 */ BattleSprite   sprite;
    /* 0x94 */ OamAffineParam affine;
    /* 0xA4 */ s32            animation;
    /* 0xA8 */ s32            renderAngle;
    /* 0xAC */ s32            spinTimer;
    /* 0xB0 */ s32            mode;
    /* 0xB4 */ s32            firstTick;
    /* 0xB8 */ u8             trailIndex;
    /* 0xB9 */ u8             pad_B9[3];
} BtlPsyShockWaveBody; // Size: 0xBC

static const BtlPsyShockWaveKind BtlPsy_ShockWave_Body_Kinds[27];

static void BtlPsy_ShockWave_Body_UpdateSprite(BtlPsyShockWaveBody* self);
static void BtlPsy_ShockWave_Body_Move(BtlPsyShockWaveBody* self);
static s32  BtlPsy_ShockWave_Body_IsOnScreen(BtlPsyShockWaveBody* self);
static s32  BtlPsy_ShockWave_Body_Attack(BtlPsyShockWaveBody* self);
static void BtlPsy_ShockWave_Body_SteerToTap(BtlPsyShockWaveBody* self);
static void BtlPsy_ShockWave_Body_SteerToSlash(BtlPsyShockWaveBody* self);
static s32  BtlPsy_ShockWave_Body_Split(BtlPsyShockWaveBody* self);
static void BtlPsy_ShockWave_Body_UpdateBoomerang(BtlPsyShockWaveBody* self);
static s32  BtlPsy_ShockWave_Body_ShrinkOverRange(BtlPsyShockWaveBody* self);
static s32  BtlPsy_ShockWave_Body_ShrinkNearRange(BtlPsyShockWaveBody* self);

static char             BtlPsy_ShockWave_Body_TaskName[28] = "Tsk_BtlPsy_ShockWave_Body";
static const TaskHandle Tsk_BtlPsy_ShockWave_Body          = {BtlPsy_ShockWave_Body_TaskName, BtlPsy_ShockWave_Body_RunTask,
                                                              sizeof(BtlPsyShockWaveBody)};

s32 BtlPsy_ShockWave_Body_CreateTask(BattlePsychShockWaveArgs* args) {
    return BtlPsyUtil_CreateTask(&Tsk_BtlPsy_ShockWave_Body, args);
}

static s32 BtlPsy_ShockWave_Body_GetEffectAnim(s32 kind) {
    return BtlPsy_ShockWave_Body_Kinds[kind].effectAnimation;
}

u32 BtlPsy_ShockWave_Body_ClampAngle(u32 angle, u32 limit) {
    if (angle < 0x4000U) {
        if (angle > limit) {
            angle = limit;
        }
        return angle;
    }
    if (angle < 0x8000U) {
        if (angle < 0x8000U - limit) {
            angle = 0x8000U - limit;
        }
        return angle;
    }
    if (angle < 0xC000U) {
        if (angle > limit + 0x8000U) {
            angle = limit + 0x8000U;
        }
        return angle;
    }
    if (angle < 0x10000U - limit) {
        angle = 0x10000U - limit;
    }
    return angle;
}

s32 BtlPsy_ShockWave_Body_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsychShockWaveArgs* arg = args;
    BtlPsyShockWaveBody*      self;
    s32                       animation;
    u16                       angle;

    switch (stage) {
        default:
        case 0: {
            s32 angleCopy;
            self = task->data;
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect        = arg->effect;
            self->kind          = arg->kind;
            self->x             = arg->position.x;
            self->y             = arg->position.y;
            self->z             = arg->position.z;
            self->trailIndex    = arg->flag;
            angleCopy           = arg->angle;
            self->angle         = angleCopy;
            self->renderAngle   = angleCopy;
            self->distance      = 0;
            self->distanceLimit = arg->unk_18;
            self->mode          = arg->mode;
            self->spinTimer     = 0;
            self->firstTick     = 1;
            self->speed         = BtlPsy_ShockWave_Body_Kinds[self->kind].speed;
            self->acceleration  = BtlPsy_ShockWave_Body_Kinds[self->kind].acceleration;
            self->scale         = 0x1000;
            switch (self->kind) {
                default:
                    break;
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                case 16:
                case 21:
                case 22:
                case 24:
                case 25:
                    animation = BtlPsy_ShockWave_Body_Kinds[self->kind].animation;
                    BtlPsyAnim_Load(&self->sprite, 2, 1, animation, 1);
                    self->animation = animation + 1;
                    break;
                case 17:
                case 18:
                case 19:
                case 20:
                case 23:
                case 26:
                    animation = BtlPsy_ShockWave_Body_Kinds[self->kind].animation;
                    BtlPsyAnim_Load(&self->sprite, 2, 1, animation, 0);
                    self->animation = animation;
                    break;
            }
            switch (self->kind) {
                default:
                    break;
                case 17:
                case 18:
                    if (self->distanceLimit < 0x50000) {
                        self->distanceLimit = 0x50000;
                    }
                    angle             = (u16)(self->angle + 2048);
                    self->angle       = angle;
                    self->targetAngle = (u16)(angle - 0x9000);
                    self->phase       = 0;
                    break;
                case 19:
                case 20:
                    BtlSe_PlayAtMainX(87, self->x);
                    self->phase = 2;
                    break;
                case 7:
                    self->distanceLimit = 0x190000;
                    break;
                case 8:
                    self->distanceLimit = 0x190000;
                    break;
                case 5:
                    self->renderAngle   = 0;
                    self->distanceLimit = 0x78000;
                    break;
                case 6:
                    self->distanceLimit = 0x64000;
                    break;
                case 15:
                    self->acceleration = FX_Divide((RNG_Next(34) + 12) << 12, 0x64000);
                    angle              = (u16)(self->angle + (RNG_Next(0x3001) - 0x1800));
                    self->angle        = angle;
                    self->renderAngle  = angle;
                    break;
                case 16:
                    self->acceleration = FX_Divide((RNG_Next(34) + 12) << 12, 0x64000);
                    angle              = (u16)(self->angle + (RNG_Next(0x3001) - 0x1800));
                    self->angle        = angle;
                    self->renderAngle  = angle;
                    break;
                case 14:
                    self->acceleration = FX_Divide((RNG_Next(34) + 12) << 12, 0x64000);
                    angle              = (u16)(self->angle + (RNG_Next(0x3001) - 0x1800));
                    self->angle        = angle;
                    self->renderAngle  = angle;
                    break;
            }
            if (arg->trail) {
                s32 sound = BtlPsy_ShockWave_Body_Kinds[self->kind].trailSound;
                s32 sePan = self->x;
                if (sound < 1388) {
                    BtlSe_PlayAtMainX(sound, sePan);
                }
            }
            return 1;
        }
        case 1: {
            self = task->data;
            BtlPsy_ShockWave_Body_UpdateSprite(self);
            if (self->firstTick) {
                self->firstTick = 0;
                return 1;
            }
            BtlPsy_ShockWave_Body_Move(self);
            if (BtlPsy_ShockWave_Body_IsOnScreen(self) == 0) {
                return 0;
            }
            if (BtlPsy_ShockWave_Body_Attack(self) == 0) {
                return 0;
            }
            switch (self->kind) {
                default:
                case 0:
                case 1:
                case 3:
                case 4:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                case 16:
                case 21:
                case 22:
                case 24:
                case 25:
                    break;
                case 7:
                    BtlPsy_ShockWave_Body_SteerToTap(self);
                    if (BtlPsy_ShockWave_Body_ShrinkOverRange(self) == 0) {
                        return 0;
                    }
                    break;
                case 8:
                    BtlPsy_ShockWave_Body_SteerToSlash(self);
                    if (BtlPsy_ShockWave_Body_ShrinkOverRange(self) == 0) {
                        return 0;
                    }
                    break;
                case 2:
                    if (BtlPsy_ShockWave_Body_Split(self) == 0) {
                        return 0;
                    }
                    break;
                case 5:
                case 6:
                    if (BtlPsy_ShockWave_Body_ShrinkOverRange(self) == 0) {
                        return 0;
                    }
                    break;
                case 17:
                case 18:
                case 19:
                case 20:
                    BtlPsy_ShockWave_Body_UpdateBoomerang(self);
                    break;
                case 23:
                case 26:
                    if (BtlPsy_ShockWave_Body_ShrinkNearRange(self) == 0) {
                        return 0;
                    }
                    break;
            }
            return 1;
        }
        case 2: {
            // The render path re-derives the on-screen position and mirrors the affine scale
            // for flipped sprites; the sprite keeps its position as 16-bit cells.
            self  = task->data;
            s32 x = BtlStage_ToScreenX(0, self->x);
            s32 y = BtlStage_ToScreenY(0, self->y, self->z);
            BtlSprite_SetPosition(&self->sprite, (s16)x, (s16)y);
            BtlSprite_SetSortKey(&self->sprite, self->y + 0x1F4000);
            s32 scale                         = self->scale;
            self->affine.rotation             = self->renderAngle;
            self->affine.scaleX               = (self->sprite.flags & BTL_SPRITE_FLAG_FLIPPED) ? -scale : scale;
            self->affine.scaleY               = scale;
            self->affine.unk_0C               = 0;
            self->affine.unk_0E               = 0;
            self->sprite.affine               = &self->affine;
            self->sprite.sprite.unk_0A.unk_00 = 1;
            BtlSprite_Render(&self->sprite);
            return 1;
        }
        case 3:
            self = task->data;
            BtlSprite_Release(&self->sprite);
            return 1;
    }
}

static void BtlPsy_ShockWave_Body_UpdateSprite(BtlPsyShockWaveBody* self) {
    if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
        BtlPsyAnim_SetAnim(&self->sprite, self->animation, 0);
    }
    BtlSprite_Update(&self->sprite);
}

static void BtlPsy_ShockWave_Body_Move(BtlPsyShockWaveBody* self) {
    self->x += FX_Mul(self->speed, COS2(FX_SinCosTable_, self->angle));
    self->y += FX_Mul(self->speed, SIN2(FX_SinCosTable_, self->angle));
    self->distance += self->speed;
    self->speed += self->acceleration;
}

// Nonmatching: the off-screen test is if-converted and its `return 1` tails are not merged.
static s32 BtlPsy_ShockWave_Body_IsOnScreen(BtlPsyShockWaveBody* self) {
    s32 x = BtlStage_ToScreenX(0, self->x);
    s32 y = BtlStage_ToScreenY(0, self->y, self->z);

    if (BtlPsyUtil_IsOnScreen(x, y, 48) == 0) {
        if (self->kind >= 17 && self->kind <= 20) {
            if (self->phase == 4) {
                return 0;
            }
            return 1;
        }
        return 0;
    }
    return 1;
}

static s32 BtlPsy_ShockWave_Body_Attack(BtlPsyShockWaveBody* self) {
    BattlePsychAnimArgs      anim15;
    BattlePsychAnimArgs      anim16;
    BattlePsychAnimArgs      anim18;
    BattlePsychAnimArgs      anim19;
    BattlePsychShockWaveArgs args15;
    BattlePsychShockWaveArgs args16;
    BattlePsychShockWaveArgs args18;
    BattlePsychShockWaveArgs args19;
    s32                      x;
    s32                      y;
    s32                      kind;
    s32                      i;
    s32                      offset;
    s16                      targetX;
    s16                      targetY;

    x    = BtlStage_ToScreenX(0, self->x);
    y    = BtlStage_ToScreenY(0, self->y, self->z);
    kind = BtlPsy_ShockWave_Body_Kinds[self->kind].attackKind;
    if (kind == 384 && BtlMic_HasFullPinSet()) {
        kind = 385;
    }
    if (BtlPsyUtil_AttackAtScreen(&self->effect->streak, (u16)kind, (s16)x, (s16)y, 0, 0) == 1) {
        s32 sound = BtlPsy_ShockWave_Body_Kinds[self->kind].spawnSound;
        s32 sePan = self->x;

        if (sound < 1388) {
            BtlSe_PlayAtMainX(sound, sePan);
        }
        switch (self->kind - 21) {
            case 0:
                args15.effect     = self->effect;
                args15.kind       = 23;
                args15.position.x = self->x;
                args15.position.y = self->y;
                args15.position.z = self->z;
                args15.unk_18     = 0x46000;
                args15.mode       = self->mode;
                args15.trail      = 0;
                for (i = 0, offset = 0; i < 4; i++) {
                    args15.angle = (u16)(self->angle + 0x2000 + offset);
                    BtlPsy_ShockWave_Body_CreateTask(&args15);
                    offset += 0x4000;
                }
                CmnTsk_BtlPsy_Anm_Init(&anim15, self->x, self->y, self->z, 2, 83);
                CmnTsk_BtlPsy_Anm_SetSortKey(&anim15, 0);
                CmnTsk_BtlPsy_Anm_CreateTask(&anim15);
                BtlSe_PlayAtMainX(105, self->x);
                return 0;
            case 1:
                CmnTsk_BtlPsy_Anm_Init(&anim16, self->x, self->y, self->z, 2, 83);
                CmnTsk_BtlPsy_Anm_SetSortKey(&anim16, 0);
                CmnTsk_BtlPsy_Anm_CreateTask(&anim16);
                for (i = 0, offset = 0; i < 8; i++) {
                    args16.effect     = self->effect;
                    args16.kind       = 23;
                    args16.position.x = self->x;
                    args16.position.y = self->y;
                    args16.position.z = self->z;
                    args16.angle      = (u16)(self->angle + offset);
                    args16.unk_18     = 0x78000;
                    args16.mode       = self->mode;
                    args16.trail      = 0;
                    BtlPsy_ShockWave_Body_CreateTask(&args16);
                    offset += 0x2000;
                }
                BtlSe_PlayAtMainX(105, self->x);
                return 0;
            case 3:
                CmnTsk_BtlPsy_Anm_Init(&anim18, self->x, self->y, self->z, 2, 88);
                CmnTsk_BtlPsy_Anm_SetSortKey(&anim18, 0);
                CmnTsk_BtlPsy_Anm_CreateTask(&anim18);
                for (i = 0, offset = 0; i < 4; i++) {
                    args18.effect     = self->effect;
                    args18.kind       = 26;
                    args18.position.x = self->x;
                    args18.position.y = self->y;
                    args18.position.z = self->z;
                    args18.angle      = (u16)(self->angle + 0x2000 + offset);
                    args18.unk_18     = 0x46000;
                    args18.mode       = self->mode;
                    args18.trail      = 0;
                    BtlPsy_ShockWave_Body_CreateTask(&args18);
                    offset += 0x4000;
                }
                BtlSe_PlayAtMainX(105, self->x);
                return 0;
            case 4:
                CmnTsk_BtlPsy_Anm_Init(&anim19, self->x, self->y, self->z, 2, 88);
                CmnTsk_BtlPsy_Anm_SetSortKey(&anim19, 0);
                CmnTsk_BtlPsy_Anm_CreateTask(&anim19);
                for (i = 0, offset = 0; i < 8; i++) {
                    args19.effect     = self->effect;
                    args19.kind       = 26;
                    args19.position.x = self->x;
                    args19.position.y = self->y;
                    args19.position.z = self->z;
                    args19.angle      = (u16)(self->angle + offset);
                    args19.unk_18     = 0x78000;
                    args19.mode       = self->mode;
                    args19.trail      = 0;
                    BtlPsy_ShockWave_Body_CreateTask(&args19);
                    offset += 0x2000;
                }
                BtlSe_PlayAtMainX(105, self->x);
                return 0;
            default:
            case 2:
                if (self->mode == 0) {
                    return 0;
                }
                break;
        }
    }
    return 1;
}

static void BtlPsy_ShockWave_Body_SteerToTap(BtlPsyShockWaveBody* self) {
    BattleTouch* touch = &gBattle->touchWork;
    s32          x     = BtlStage_ToScreenX(0, self->x);
    s32          y     = BtlStage_ToScreenY(0, self->y, self->z);

    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_TAP) == FALSE) {
        return;
    }
    BtlSe_PlayAtMainX(165, self->x);
    self->renderAngle = self->angle = BtlPsyUtil_GetAnglePx(x, y, touch->x, touch->y);
}

static void BtlPsy_ShockWave_Body_SteerToSlash(BtlPsyShockWaveBody* self) {
    BattleTouch* touch = &gBattle->touchWork;

    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_SLASH) == FALSE) {
        return;
    }
    BtlSe_PlayAtMainX(165, self->x);
    self->renderAngle = self->angle = touch->angle;
}

static s32 BtlPsy_ShockWave_Body_Split(BtlPsyShockWaveBody* self) {
    BattlePsychShockWaveArgs args;
    u32                      angle = self->angle;

    if (angle >= 0x4000 && angle <= 0xC000) {
        self->renderAngle = (u16)(self->renderAngle - 0x2000);
    } else {
        self->renderAngle = (u16)(self->renderAngle + 0x2000);
    }
    if (self->trailIndex <= 2 && self->distance >= 0x18000) {
        args.effect     = self->effect;
        args.kind       = self->kind;
        args.position.x = self->x;
        args.position.y = self->y;
        args.position.z = self->z;
        args.unk_18     = 0;
        args.mode       = self->mode;
        args.flag       = self->trailIndex + 1;
        args.trail      = 0;
        args.angle      = (u16)(self->angle + 0x1800);
        BtlPsy_ShockWave_Body_CreateTask(&args);
        args.angle = (u16)(self->angle - 0x1800);
        BtlPsy_ShockWave_Body_CreateTask(&args);
        BtlSe_PlayAtMainX(165, self->x);
        return 0;
    }
    return 1;
}

static void BtlPsy_ShockWave_Body_UpdateBoomerang(BtlPsyShockWaveBody* self) {
    BattleActor* actor = gBattle->player;
    s32          x;
    s32          y;
    s16          targetX;
    s16          targetY;

    self->spinTimer = (self->spinTimer + 1) % 8;
    if (self->spinTimer == 0) {
        BtlPsy_ShockWaveBlur_CreateTask(self->animation, self->x, self->y, self->z, self->renderAngle);
    }
    self->renderAngle = (u16)(self->renderAngle - 0x1800);
    switch (self->phase) {
        case 0:
            if (self->distance < self->distanceLimit) {
                return;
            }
            self->phase        = 1;
            self->acceleration = -self->acceleration;
            return;
        case 1:
            self->angle = (u16)(self->angle - 2048);
            if (self->targetAngle != self->angle) {
                return;
            }
            self->phase    = 3;
            self->distance = 0;
            return;
        case 2:
            if (self->speed > 0) {
                return;
            }
            self->phase         = 3;
            self->distanceLimit = self->distance;
            self->distance      = 0;
            self->acceleration  = -self->acceleration;
            return;
        case 3:
            x = BtlStage_ToScreenX(0, self->x);
            y = BtlStage_ToScreenY(0, self->y, self->z);
            BtlMgr_WorldToScreen(&targetX, &targetY, actor->position.x, actor->position.y,
                                 actor->position.z - ((actor->height / 2) << 12));
            self->angle = BtlPsyUtil_GetAnglePx(x, y, targetX, targetY);
            if (self->distance >= self->distanceLimit) {
                self->phase = 4;
            }
            if (BtlPsyUtil_GetDistancePx(targetX, targetY, x, y) <= 0x10000) {
                self->phase = 4;
            }
            return;
        case 4:
            self->acceleration = 205;
    }
}

static s32 BtlPsy_ShockWave_Body_ShrinkOverRange(BtlPsyShockWaveBody* self) {
    if (self->distance >= self->distanceLimit) {
        return 0;
    }
    if (self->distance >= self->distanceLimit / 2) {
        self->scale = 0x1800 - FX_Divide(self->distance, self->distanceLimit);
    }
    return 1;
}

static s32 BtlPsy_ShockWave_Body_ShrinkNearRange(BtlPsyShockWaveBody* self) {
    if (self->mode == 0) {
        if (self->distance >= self->distanceLimit) {
            return 0;
        }
        if (self->distance >= self->distanceLimit * 7 / 10) {
            self->scale -= 31;
            self->scale -= 256;
        }
    }
    return 1;
}

void BtlPsy_ShockWave_Body_PlayEffect(s32 x, s32 y, s32 z, s32 kind, s32 flip, u32* out) {
    BattlePsychAnimArgs args;

    if (out && *out != (u32)-1) {
        if (BtlPsyUtil_IsTaskValid(out)) {
            BtlPsyUtil_DeleteTask(*out);
            *out = (u32)-1;
        }
    }
    CmnTsk_BtlPsy_Anm_Init(&args, x, y, z, 2, BtlPsy_ShockWave_Body_GetEffectAnim(kind));
    CmnTsk_BtlPsy_Anm_SetSortKey(&args, 0);
    if (flip) {
        CmnTsk_BtlPsy_Anm_SetFlip(&args);
    }
    if (out) {
        *out = CmnTsk_BtlPsy_Anm_CreateTask(&args);
        return;
    }
    CmnTsk_BtlPsy_Anm_CreateTask(&args);
}

// Twenty-seven contiguous records, indexed by kind.
static const BtlPsyShockWaveKind BtlPsy_ShockWave_Body_Kinds[27] = {
    {     0,   410, 41, 40, 373,  108, 109},
    {     0,   410, 41, 40, 374,  108, 109},
    {0x3800,     0, 44, 43, 375,  164, 109},
    {0x4000,   205, 47, 46, 376,  168, 109},
    {0x3333,   205, 50, 49, 377,  170, 109},
    {0x6000,  -614, 53, 52, 378,  167, 109},
    {0x4800,     0, 60, 74, 379,  108, 109},
    {0x2000,     0, 56, 55, 380,  164, 109},
    {0x2000,     0, 56, 55, 381,  164, 109},
    {0x9000,     0, 58, 74, 382,  166, 109},
    {0x5800,     0, 60, 74, 383,  108, 109},
    {0x5800,     0, 62, 75, 384,  169, 109},
    {0x1CCD,  1843, 64, 74, 386,  108, 109},
    {0x8000,  -205, 66, 74, 387,  166, 109},
    {0x8000,  -205, 68, 74, 388,  166, 109},
    {0x24CD,     0, 70, 74, 389,  166, 109},
    {     0,     0, 72, 74, 390,  166, 109},
    {0x7000,     0, 76, 74, 322,   87,  88},
    {0x7000,     0, 77, 74, 322,   87,  88},
    {0xA000, -1229, 78, 74, 322,   87,  88},
    {0xA000, -1229, 79, 74, 322,   87,  88},
    {0x7000,     0, 80, 90, 320,  104, 106},
    {0x7000,     0, 80, 90, 320,  104, 106},
    {0x6000,     0, 82, 90, 321, 1388, 106},
    {0x7000,     0, 85, 91, 320,  104, 106},
    {0x7000,     0, 85, 91, 320,  104, 106},
    {0x6000,     0, 87, 91, 321, 1388, 106},
};
