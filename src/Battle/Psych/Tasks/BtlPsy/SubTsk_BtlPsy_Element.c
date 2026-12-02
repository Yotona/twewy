#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Psych/BtlMic.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "SpriteMgr.h"
#include <nitro/math.h>
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyElementArgs {
    /* 0x00 */ BattlePsych* effect;
    /* 0x04 */ s32          mode;
    /* 0x08 */ s32          kind;
    /* 0x0C */ s16          x;
    /* 0x0E */ s16          y;
    /* 0x10 */ s32          angle;
    /* 0x14 */ s32          speed;
    /* 0x18 */ s32          scale;
    /* 0x1C */ s32          uses;
} BtlPsyElementArgs; // Size: 0x20

typedef struct BtlPsyElement {
    /* 0x00 */ BattlePsych*   effect;
    /* 0x04 */ s32            mode;
    /* 0x08 */ s32            kind;
    /* 0x0C */ Vec            position;
    /* 0x18 */ Vec2p          velocity;
    /* 0x20 */ s32            radius;
    /* 0x24 */ s32            opacity;
    /* 0x28 */ s32            angle;
    /* 0x2C */ s32            speed;
    /* 0x30 */ s32            deflectionAngle;
    /* 0x34 */ s32            deflectionSpeed;
    /* 0x38 */ s32            firstTick;
    /* 0x3C */ s32            remainingUses;
    /* 0x40 */ s32            remainingTicks;
    /* 0x44 */ BattleSprite   sprite;
    /* 0xA4 */ s32            scale;
    /* 0xA8 */ OamAffineParam affine;
    /* 0xB8 */ BattleActor*   target;
    /* 0xBC */ s32            paused;
    /* 0xC0 */ s32            turnTimer;
} BtlPsyElement; // Size: 0xC4

typedef struct BtlPsyElementKind {
    s32 startSound;
    s32 loopSound;
    s32 hitSound;
    s32 attackId;
    s32 animation;
} BtlPsyElementKind; // Size: 0x14

static s32          SubTsk_BtlPsy_Element_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);
static void         SubTsk_BtlPsy_Element_Move(BtlPsyElement* self);
static void         SubTsk_BtlPsy_Element_Deflect(BtlPsyElement* self);
static void         SubTsk_BtlPsy_Element_Steer(BtlPsyElement* self);
static void         SubTsk_BtlPsy_Element_Bounce(BtlPsyElement* self);
static void         SubTsk_BtlPsy_Element_Attack(BtlPsyElement* self);
static BattleActor* SubTsk_BtlPsy_Element_FindNearestEnemy(BtlPsyElement* self);

static char             SubTsk_BtlPsy_Element_TaskName[24] = "SubTsk_BtlPsy_Element";
static const TaskHandle SubTsk_BtlPsy_Element              = {SubTsk_BtlPsy_Element_TaskName, SubTsk_BtlPsy_Element_RunTask,
                                                              sizeof(BtlPsyElement)};

static const BtlPsyElementKind SubTsk_BtlPsy_Element_Kinds[8] = {
    {  73, 74, 75, 349, 33},
    {  73, 74, 75, 366, 33},
    {  76, 77, 78, 350, 34},
    {  76, 77, 78, 367, 35},
    {1388, 71, 72, 351, 36},
    {1388, 71, 72, 351, 37},
    {1388, 71, 72, 351, 38},
    {1388, 71, 72, 351, 39},
};

s32 SubTsk_BtlPsy_Element_CreateTask(BattlePsych* effect, s32 mode, s32 kind, s16 x, s16 y, s32 angle, s32 speed, s32 scale,
                                     s32 uses) {
    BtlPsyElementArgs args;

    args.effect = effect;
    args.mode   = mode;
    args.kind   = kind;
    args.x      = x;
    args.y      = y;
    args.angle  = angle;
    args.speed  = speed;
    args.scale  = scale;
    args.uses   = uses;
    return BtlPsyUtil_CreateTask(&SubTsk_BtlPsy_Element, &args);
}

// Nonmatching: register allocation differs.
static s32 SubTsk_BtlPsy_Element_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlPsyElementArgs* arg = args;
    BtlPsyElement*     self;

    switch (stage) {
        default:
        case 0:
            self = task->data;
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect          = arg->effect;
            self->mode            = arg->mode;
            self->kind            = arg->kind;
            self->position.x      = BtlStage_ToWorldX(0, arg->x);
            self->position.z      = 0x1000;
            self->position.y      = BtlStage_ToWorldY(0, arg->y, self->position.z);
            self->angle           = arg->angle;
            self->speed           = arg->speed;
            self->scale           = arg->scale;
            self->remainingUses   = arg->uses;
            self->target          = NULL;
            self->remainingTicks  = 360;
            self->opacity         = 0x1F000;
            self->radius          = FX_Mul(self->scale, 0x10000);
            self->firstTick       = 1;
            self->deflectionAngle = 0;
            self->deflectionSpeed = 0;
            self->velocity.x      = FX_Mul(self->speed, COS2(FX_SinCosTable_, self->angle));
            self->velocity.y      = FX_Mul(self->speed, SIN2(FX_SinCosTable_, self->angle));
            switch (self->mode) {
                case 2:
                    self->target = BtlPsyUtil_GetPlayer();
                    break;
                case 5:
                    self->target = SubTsk_BtlPsy_Element_FindNearestEnemy(self);
                    break;
                case 3:
                    self->angle     = RNG_Next(4) * 0x4000;
                    self->turnTimer = 0;
                    break;
                case 4:
                    self->paused    = 0;
                    self->turnTimer = 0;
                    break;
            }
            BtlPsyAnim_Load(&self->sprite, 2, 1, SubTsk_BtlPsy_Element_Kinds[self->kind].animation, 1);
            self->effect->unk_0A++;
            BtlPsyMgr_UseOnce(self->effect);
            BtlPsyMgr_StartUseFlash(self->effect);
            s32 sound = SubTsk_BtlPsy_Element_Kinds[self->kind].startSound;
            if (sound != 1388 && sound < 1388) {
                BtlSe_PlayAtMainX(sound, self->position.x);
            }
            return 1;
        case 1: {
            BtlPsyElement* self = task->data;
            if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                s32 sound = SubTsk_BtlPsy_Element_Kinds[self->kind].loopSound;
                if (sound < 1388) {
                    BtlSe_PlayAtMainX(sound, self->position.x);
                }
                BtlSprite_Restart(&self->sprite);
            }
            BtlSprite_Update(&self->sprite);
            if (self->firstTick) {
                self->firstTick = 0;
                return 1;
            }
            if (self->remainingUses > 0) {
                SubTsk_BtlPsy_Element_Move(self);
                SubTsk_BtlPsy_Element_Deflect(self);
                if (self->mode != 2 && self->mode != 5) {
                    SubTsk_BtlPsy_Element_Bounce(self);
                }
                SubTsk_BtlPsy_Element_Attack(self);
                SubTsk_BtlPsy_Element_Steer(self);
                if (--self->remainingTicks == 0) {
                    self->remainingUses = 0;
                }
            } else {
                self->opacity -= 0x1000;
                if (self->opacity <= 0) {
                    return 0;
                }
            }
            return 1;
        }
        case 2: {
            self  = task->data;
            s32 x = BtlStage_ToScreenX(0, self->position.x);
            s32 y = BtlStage_ToScreenY(0, self->position.y, self->position.z);
            BtlSprite_SetPosition(&self->sprite, x, y);
            s32 scale                         = self->scale;
            self->affine.rotation             = 0;
            self->affine.scaleX               = (self->sprite.flags & BTL_SPRITE_FLAG_FLIPPED) ? -scale : scale;
            self->affine.scaleY               = scale;
            self->affine.unk_0C               = 0;
            self->affine.unk_0E               = 0;
            self->sprite.affine               = &self->affine;
            self->sprite.sprite.unk_0A.unk_00 = 1;
            if (self->remainingTicks > 0 && self->remainingTicks < 36 && self->remainingTicks % 18 > 10) {
                return 1;
            }
            BtlSprite_RenderTranslucent(&self->sprite, self->opacity >> 12);
            return 1;
        }
        case 3:
            self = task->data;
            BtlSprite_Release(&self->sprite);
            self->effect->unk_0A--;
            return 1;
    }
}

static void SubTsk_BtlPsy_Element_Move(BtlPsyElement* self) {
    self->position.x += self->velocity.x;
    self->position.y += self->velocity.y;
}

static void SubTsk_BtlPsy_Element_Deflect(BtlPsyElement* self) {
    self->position.x += FX_Mul(self->deflectionSpeed, COS2(FX_SinCosTable_, self->deflectionAngle));
    self->position.y += FX_Mul(self->deflectionSpeed, SIN2(FX_SinCosTable_, self->deflectionAngle));
    if (self->deflectionSpeed > 0) {
        self->deflectionSpeed -= FX_Mul(self->scale, 410);
        if (self->deflectionSpeed < 0) {
            self->deflectionSpeed = 0;
        }
    }
}

// Nonmatching: temporaries and register allocation differ.
static void SubTsk_BtlPsy_Element_TurnRandomly(BtlPsyElement* self) {
    if (self->turnTimer == 0) {
        u16 angle;
        while (TRUE) {
            angle  = self->angle + (RNG_Next(3) + 1) * 0x4000;
            s32 dy = FX_Mul(FX_Mul(self->speed, FX_SinIdx(angle)), 0x4000);
            s32 dx = FX_Mul(FX_Mul(self->speed, FX_CosIdx(angle)), 0x4000);
            s32 y  = self->position.y;
            s32 x  = BtlStage_ToScreenX(0, self->position.x + dx);
            y      = BtlStage_ToScreenY(0, y + dy, self->position.z);
            if (x >= 0 && x <= 256 && y >= 0 && y <= 192) {
                break;
            }
        }
        self->angle      = angle;
        self->turnTimer  = 4;
        self->velocity.x = FX_Mul(self->speed, COS2(FX_SinCosTable_, self->angle));
        self->velocity.y = FX_Mul(self->speed, SIN2(FX_SinCosTable_, self->angle));
    } else {
        self->turnTimer--;
    }
}

// Nonmatching: temporaries and register allocation differ.
static void SubTsk_BtlPsy_Element_Wander(BtlPsyElement* self) {
    if (self->turnTimer == 0) {
        self->paused = self->paused == 0;
        if (self->paused) {
            self->turnTimer  = RNG_Next(11) + 20;
            self->velocity.x = 0;
            self->velocity.y = 0;
            return;
        }
        u16 angle;
        s32 frames;
        while (TRUE) {
            angle  = RNG_Next(0x10001);
            frames = RNG_Next(14) + 3;
            s32 dy = FX_Mul(FX_Mul(self->speed, FX_SinIdx(angle)), frames * 0x1000);
            s32 dx = FX_Mul(FX_Mul(self->speed, FX_CosIdx(angle)), frames * 0x1000);
            s32 y  = self->position.y;
            s32 x  = BtlStage_ToScreenX(0, self->position.x + dx);
            y      = BtlStage_ToScreenY(0, y + dy, self->position.z);
            if (x >= 0 && x <= 256 && y >= 0 && y <= 192) {
                break;
            }
        }
        self->angle      = angle;
        self->turnTimer  = frames;
        self->velocity.x = FX_Mul(self->speed, COS2(FX_SinCosTable_, self->angle));
        self->velocity.y = FX_Mul(self->speed, SIN2(FX_SinCosTable_, self->angle));
    } else {
        self->turnTimer--;
    }
}

// Nonmatching: vector temporaries and load scheduling differ.
static void SubTsk_BtlPsy_Element_Home(BtlPsyElement* self) {
    if (self->turnTimer) {
        self->turnTimer--;
        return;
    }
    self->turnTimer             = 3;
    Vec          current        = {self->position.x, self->position.y, self->position.z};
    BattleActor* target         = self->target;
    Vec          targetPosition = {target->position.x, target->position.y, target->position.z - target->centerHeight * 4096};
    Vec          toward;
    Vec_Sub(&targetPosition, &current, &toward);
    Vec_Normalize(&toward, &toward);
    Vec velocity = {self->velocity.x, self->velocity.y, 0};
    Vec_Normalize(&velocity, &velocity);
    Vec_Add(&velocity, &toward, &toward);
    Vec_Normalize(&toward, &toward);
    self->velocity.x = FX_Mul(self->speed, toward.x);
    self->velocity.y = FX_Mul(self->speed, toward.y);
    self->position.z += FX_Mul(self->speed, toward.z);
}

// Nonmatching: the empty mode branches return differently.
static void SubTsk_BtlPsy_Element_Steer(BtlPsyElement* self) {
    switch (self->mode) {
        case 2:
            if (self->target && (self->target->flags & ACTOR_FLAG_DEFEATED) == 0) {
                SubTsk_BtlPsy_Element_Home(self);
            } else {
                self->remainingUses = 0;
            }
            break;
        case 3:
            SubTsk_BtlPsy_Element_TurnRandomly(self);
            break;
        case 4:
            SubTsk_BtlPsy_Element_Wander(self);
            break;
        case 5:
            if (self->target && (self->target->flags & ACTOR_FLAG_DEFEATED) == 0) {
                SubTsk_BtlPsy_Element_Home(self);
            } else {
                self->target = SubTsk_BtlPsy_Element_FindNearestEnemy(self);
                if (self->target == NULL) {
                    self->remainingUses = 0;
                }
            }
            break;
    }
}

static void SubTsk_BtlPsy_Element_Bounce(BtlPsyElement* self) {
    s32 low  = BtlStage_ToWorldX(0, 0) + self->radius;
    s32 high = BtlStage_ToWorldX(0, 256) - self->radius;

    if (self->position.x < low) {
        self->position.x      = low;
        self->velocity.x      = -self->velocity.x;
        self->deflectionSpeed = 0;
        self->remainingUses--;
    } else if (self->position.x > high) {
        self->position.x      = high;
        self->velocity.x      = -self->velocity.x;
        self->deflectionSpeed = 0;
        self->remainingUses--;
    }
    low  = BtlStage_ToWorldY(0, 0, self->position.z) + self->radius;
    high = BtlStage_ToWorldY(0, 192, self->position.z) - self->radius;
    if (self->position.y < low) {
        self->position.y      = low;
        self->velocity.y      = -self->velocity.y;
        self->deflectionSpeed = 0;
        self->remainingUses--;
    } else if (self->position.y > high) {
        self->position.y      = high;
        self->velocity.y      = -self->velocity.y;
        self->deflectionSpeed = 0;
        self->remainingUses--;
    }
}

// Nonmatching: register allocation differs.
static void SubTsk_BtlPsy_Element_Attack(BtlPsyElement* self) {
    s32 attackId = SubTsk_BtlPsy_Element_Kinds[self->kind].attackId;
    s32 hit      = 0;

    if (attackId == 367 && BtlMic_HasFullPinSet()) {
        attackId = 368;
    }
    BattleEnemyActor* unit = BtlList_GetHead(&gBattle->enemiesMain);
    while (unit) {
        s32 x       = BtlStage_ToScreenX(0, self->position.x) * 4096;
        s32 y       = BtlStage_ToScreenY(0, self->position.y, self->position.z) * 4096;
        s32 targetX = unit->actor.screenX * 4096;
        s32 targetY = (unit->actor.screenY - unit->actor.centerHeight) * 4096;
        if (BtlPsyUtil_GetDistance(x, y, targetX, targetY) <= self->radius + (unit->actor.radius / 2) * 4096 &&
            BtlPsyUtil_AttackUnit(&self->effect->streak, (u16)attackId, unit, self->position.x, 0, 0) == 1)
        {
            u32 angle = BtlPsyUtil_GetAngle(x, y, targetX, targetY);
            hit       = 1;
            if (self->mode == 0) {
                self->deflectionAngle = (u16)(angle + 0x8000);
                self->deflectionSpeed = 0x3000;
            } else if (self->mode == 1) {
                if (angle <= 0x2000 || angle > 0xE000) {
                    self->velocity.x = -self->velocity.x;
                }
                if (angle >= 0x6000 && angle <= 0xA000) {
                    self->velocity.x = -self->velocity.x;
                }
                if (angle >= 0x2000 && angle <= 0x6000) {
                    self->velocity.y = -self->velocity.y;
                }
                if (angle >= 0xA000 && angle <= 0xE000) {
                    self->velocity.y = -self->velocity.y;
                }
            }
            self->remainingUses -= 3;
            break;
        }
        unit = BtlList_GetNext(&unit->node);
    }
    if (hit == 1) {
        s32 sound = SubTsk_BtlPsy_Element_Kinds[self->kind].hitSound;
        if (sound < 1388) {
            BtlSe_PlayAtMainX(sound, self->position.x);
        }
    }
}

// Nonmatching: projection and list setup scheduling differ.
static BattleActor* SubTsk_BtlPsy_Element_FindNearestEnemy(BtlPsyElement* self) {
    BattleActor*      best    = NULL;
    s32               nearest = 0x7FFFFFFF;
    s32               x       = BtlStage_ToScreenX(0, self->position.x);
    s32               y       = BtlStage_ToScreenY(0, self->position.y, self->position.z);
    BattleEnemyActor* unit    = BtlList_GetHead(&gBattle->enemiesMain);

    while (unit) {
        if ((unit->actor.flags & ACTOR_FLAG_DEFEATED) == 0) {
            s32 distance = BtlPsyUtil_GetDistancePx(x, y, unit->actor.screenX, unit->actor.screenY - unit->actor.centerHeight);
            if (distance < nearest) {
                best    = &unit->actor;
                nearest = distance;
            }
        }
        unit = BtlList_GetNext(&unit->node);
    }
    return best;
}
