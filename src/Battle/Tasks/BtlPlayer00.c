#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlAttackQueue.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlCollision.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlPlayerUtil.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Psych/BtlAbility.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Battle/Tasks/BtlEff.h"
#include "Battle/Tasks/BtlPhase.h"
#include "Battle/Tasks/BtlPop.h"
#include "Display.h"
#include "Engine/EasyTask.h"
#include "Engine/IO/TouchInput.h"
#include "Engine/Math/Random.h"
#include "Engine/Resources/TexVram.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "Field/FieldRegion.h"
#include "Save/Inventory.h"
#include "Save/Savefile.h"
#include "SpriteMgr.h"
#include <nitro/fx.h>
#include <nitro/mi/cpumem.h>

// The player (`Tsk_BtlPlayer00`): the character the stylus drags around the main screen in a battle. Every state is a
// function stored in `update`; the states count their animation in `phase`/`timer` and the commands the touch
// recognizer queues (`command`) pick the next one.

struct BtlPlayer00;

typedef void (*BtlPlayer00State)(struct BtlPlayer00* self);

/// One step of a scripted move: at animation tick `frame` the player jumps by (`x`, `z`) pixels.
typedef struct BtlPlayer00Step {
    /* 0x0 */ s16 frame; // -1 ends the table
    /* 0x2 */ s16 x;     // towards the facing, mirrored when flipped
    /* 0x4 */ s16 z;
} BtlPlayer00Step;       // Size: 0x6

typedef struct BtlPlayer00 {
    /* 0x000 */ BattleActor        actor;
    /* 0x07C */ BattleSprite       sprite;
    /* 0x0DC */ BattleCollider     collider;
    /* 0x110 */ BattleSprite       shadow;
    /* 0x170 */ BattleSprite       target; // the marker drawn at the stylus
    /* 0x1D0 */ u16                flags;  // 1: hidden, 2: marker shown, 4: follows the stylus
    /* 0x1D2 */ u8                 unk_1D2[2];
    /* 0x1D4 */ s32                targetX;
    /* 0x1D8 */ s32                targetY;
    /* 0x1DC */ BtlPlayer00State   update;
    /* 0x1E0 */ s16                phase;
    /* 0x1E2 */ s16                timer;
    /* 0x1E4 */ u16                comboState;
    /* 0x1E6 */ u8                 unk_1E6[2];
    /* 0x1E8 */ BattleQueuedAttack command; // the queued attack the current state plays
    /* 0x204 */ s16                guardTimer;
    /* 0x206 */ s16                hurtTimer;
    /* 0x208 */ s16                gaugeTimer;
    /* 0x20A */ u8                 unk_20A[2];
} BtlPlayer00; // Size: 0x20C

extern const s16 data_0205e4e0[];

static s32 BtlPlayer00_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlPlayer00 = {"Tsk_BtlPlayer00", BtlPlayer00_RunTask, sizeof(BtlPlayer00)};

static void func_ov003_02090288(BtlPlayer00* self);
static void func_ov003_02090588(BtlPlayer00* self);
static void func_ov003_02090688(BtlPlayer00* self);
static void func_ov003_020908c4(BtlPlayer00* self);
static void func_ov003_02090a5c(BtlPlayer00* self);
static void func_ov003_02090c18(BtlPlayer00* self);
static void func_ov003_02090ec4(BtlPlayer00* self);
static void func_ov003_02090f50(BtlPlayer00* self);
static void func_ov003_020910ac(BtlPlayer00* self);
static void func_ov003_02091214(BtlPlayer00* self);
static void func_ov003_02091468(BtlPlayer00* self);
static void func_ov003_02091680(BtlPlayer00* self);
static void func_ov003_02091850(BtlPlayer00* self);
static void func_ov003_02091a14(BtlPlayer00* self);
static void func_ov003_02091b7c(BtlPlayer00* self);
static void func_ov003_02091d10(BtlPlayer00* self);
static void func_ov003_02091ea0(BtlPlayer00* self);
static void func_ov003_02091fcc(BtlPlayer00* self);
static void func_ov003_020920c8(BtlPlayer00* self);
static void func_ov003_0209228c(BtlPlayer00* self);

/// The scripted steps of the three attack animations.
static const BtlPlayer00Step data_ov003_020d7960[5] = {
    { 0, -2, 0},
    { 3, -3, 0},
    { 6, -8, 0},
    {12, -3, 0},
    {-1,  0, 0},
};

static const BtlPlayer00Step data_ov003_020d797e[6] = {
    { 0,  0, -3},
    { 3, -9,  0},
    { 6, -8,  1},
    {12,  2,  0},
    {18,  0,  1},
    {-1,  0,  0},
};

static const BtlPlayer00Step data_ov003_020d79a2[7] = {
    { 2, -3, 0},
    { 3, -6, 0},
    { 6, -9, 0},
    {12, -1, 0},
    {19,  2, 0},
    {26,  0, 0},
    {-1,  0, 0},
};

/// The animation table of the player sprite.
static const BattleSpriteAnim data_ov003_020d79cc[48] = {
    { 1,  3,  2,  0},
    { 1,  3,  2,  3},
    { 1,  3,  2,  1},
    { 1,  3,  2,  2},
    { 7,  9,  8,  0},
    { 7,  9,  8,  9},
    { 7,  9,  8, 10},
    { 7,  9,  8,  1},
    { 7,  9,  8,  2},
    { 7,  9,  8,  3},
    { 7,  9,  8,  4},
    { 7,  9,  8,  5},
    { 7,  9,  8,  6},
    { 7,  9,  8,  8},
    { 4,  6,  5,  0},
    {16, 18, 17,  0},
    {16, 18, 17,  1},
    {16, 18, 17,  2},
    {49, 51, 50,  0},
    {49, 51, 50,  1},
    {49, 51, 50,  2},
    {25, 27, 26,  0},
    {28, 30, 29,  0},
    {31, 33, 32,  0},
    {34, 36, 35,  0},
    {34, 36, 35,  4},
    {37, 39, 38,  0},
    {40, 42, 41,  0},
    {43, 45, 44,  0},
    {28, 30, 29,  3},
    {28, 30, 29,  4},
    {28, 30, 29,  5},
    {46, 48, 47,  0},
    {46, 48, 47,  1},
    {46, 48, 47,  2},
    {13, 15, 14,  1},
    {13, 15, 14,  0},
    {19, 21, 20,  1},
    {19, 21, 20,  0},
    {19, 21, 20,  2},
    {22, 24, 23,  1},
    {22, 24, 23,  0},
    {22, 24, 23,  2},
    {52, 54, 53,  0},
    {10, 12, 11,  0},
    {10, 12, 11,  1},
    {10, 12, 11,  2},
    {55, 57, 56,  0},
};

/// Turns the actor towards `x`.
static inline void BtlPlayer00_FaceX(BattleActor* actor, s32 x) {
    if (actor->position.x > x) {
        actor->isFlipped = FALSE;
    }
    if (actor->position.x < x) {
        actor->isFlipped = TRUE;
    }
}

/// The animation tick of the current sprite animation counted from its loop start.
static inline u16 BtlPlayer00_Tick(BattleSprite* sprite) {
    if (SpriteMgr_IsFrameFinished(&sprite->sprite)) {
        return sprite->sprite.currentFrame - sprite->sprite.loopFrame + 1;
    }
    return sprite->sprite.currentFrame - sprite->sprite.loopFrame;
}

static void func_ov003_0208f384(BtlPlayer00* self, BtlPlayer00State state) {
    self->update = state;
    self->phase  = 0;
    self->timer  = 0;
}

/// Plays a scripted move: at the step whose frame is the current timer the player jumps.
static void func_ov003_0208f39c(BtlPlayer00* self, const BtlPlayer00Step* step) {
    s32 timer;

    if (step->frame == -1) {
        return;
    }
    timer = self->timer;
    do {
        if (step->frame == timer) {
            if (self->actor.isFlipped != 0) {
                self->actor.position.x = self->actor.position.x - (step->x << 12);
            } else {
                self->actor.position.x = self->actor.position.x + (step->x << 12);
            }
            self->actor.position.z += step->z << 12;
            self->actor.zVelocity = 0;
            self->targetX         = self->actor.position.x;
            self->targetY         = self->actor.position.y;
            return;
        }
        step++;
    } while (step->frame != -1);
}

/// Footstep sounds of the walk animation.
static void func_ov003_0208f418(BattleSprite* sprite, s32 x) {
    u16 tick;

    if (!(sprite->sprite.bit_11 != 1)) {
        tick = BtlPlayer00_Tick(sprite);
        switch (tick) {
            case 1:
                BtlSe_PlayAtMainX(3, x);
                break;
            case 5:
                BtlSe_PlayAtMainX(4, x);
                break;
        }
    }
}

/// A voice line of the player when hit (`flag` != 0) or when attacking.
static void func_ov003_0208f498(BtlPlayer00* self, s32 flag) {
    if (flag != 0) {
        switch (RNG_Next(2)) {
            case 0:
                BtlSe_PlayAtMainX(0x36D, self->actor.position.x);
                break;
            case 1:
                BtlSe_PlayAtMainX(0x36E, self->actor.position.x);
                break;
        }
        return;
    }
    if (self->hurtTimer <= 0) {
        switch (RNG_Next(3)) {
            case 0:
                BtlSe_PlayAtMainX(0x36A, self->actor.position.x);
                break;
            case 1:
                BtlSe_PlayAtMainX(0x36B, self->actor.position.x);
                break;
            case 2:
                BtlSe_PlayAtMainX(0x36C, self->actor.position.x);
                break;
        }
        self->hurtTimer = 0x2D;
    }
}

/// The partner's voice line.
static void func_ov003_0208f564(BtlPlayer00* self) {
    Battle* global = gBattle;

    switch (global->partnerId) {
        case 0:
            BtlSe_PlayAtSubX(SEIDX_SHIKI_BTL_KIZUKAI01, global->partner->position.x);
            break;
        case 1:
            BtlSe_PlayAtSubX(SEIDX_YOSHUA_BTL_KIZUKAI01, global->partner->position.x);
            break;
        case 2:
            BtlSe_PlayAtSubX(SEIDX_BIITO_BTL_KIZUKAI01, global->partner->position.x);
            break;
    }
}

static void func_ov003_0208f5e0(BtlPlayer00* self, s32 flag) {
    if (flag != 0) {
        BtlPlayerUtil_PlayAttackVoice(1);
        return;
    }
    if (self->guardTimer <= 0) {
        BtlPlayerUtil_PlayAttackVoice(0);
        self->guardTimer = 0x2D;
    }
}

/// Takes the oldest queued attack as the one to play.
static BOOL func_ov003_0208f624(BtlPlayer00* self) {
    BattleQueuedAttack* effect = BtlAttackQueue_GetHead();

    if (effect == NULL) {
        return FALSE;
    }
    self->command = *effect;
    BtlAttackQueue_Remove(effect);
    return TRUE;
}

/// Starts the attack the touch recognizer asked for. Returns whether one started.
static BOOL func_ov003_0208f664(BtlPlayer00* self) {
    switch (BtlPsyMgr_FireTriggered()) {
        case 1:
            if (func_ov003_0208f624(self)) {
                self->command.state->unk_08 = 0;
                func_ov003_0208f384(self, func_ov003_02090c18);
            }
            return TRUE;
        case 12:
            func_ov003_0208f384(self, func_ov003_02090ec4);
            return TRUE;
        case 6:
            if (func_ov003_0208f624(self)) {
                func_ov003_0208f384(self, func_ov003_020910ac);
            }
            return TRUE;
        case 7:
            if (func_ov003_0208f624(self)) {
                func_ov003_0208f384(self, func_ov003_02091214);
            }
            return TRUE;
        case 8:
            if (func_ov003_0208f624(self)) {
                func_ov003_0208f384(self, func_ov003_02091680);
            }
            return TRUE;
        case 9:
            func_ov003_0208f384(self, func_ov003_02091850);
            return TRUE;
        case 10:
            if (func_ov003_0208f624(self)) {
                func_ov003_0208f384(self, func_ov003_02091a14);
            }
            return TRUE;
        case 11:
            if (func_ov003_0208f624(self)) {
                func_ov003_0208f384(self, func_ov003_02091b7c);
            }
            return TRUE;
        case 13:
            if (func_ov003_0208f624(self)) {
                func_ov003_0208f384(self, func_ov003_02091468);
            }
            return TRUE;
        case 2:
            func_ov003_0208f384(self, func_ov003_02091d10);
            return TRUE;
        case 4:
            func_ov003_0208f384(self, func_ov003_02091ea0);
            return TRUE;
        case 5:
            func_ov003_0208f384(self, func_ov003_02091fcc);
            return TRUE;
        case 14:
            func_ov003_0208f384(self, func_ov003_02090a5c);
            return TRUE;
        case 15:
            func_ov003_0208f384(self, func_ov003_020920c8);
            return TRUE;
        case 16:
            func_ov003_0208f384(self, func_ov003_02090588);
            return TRUE;
        case 3:
            if (func_ov003_0208f624(self)) {
                func_ov003_0208f384(self, func_ov003_0209228c);
            }
            return TRUE;
    }
    return FALSE;
}

/// Starts a drag when the stylus travelled far from where it came down.
static BOOL func_ov003_0208f8d4(BtlPlayer00* self) {
    Battle* global;
    s32     dx;
    s32     dy;

    if (!BtlTouch_IsGesture(BTL_TOUCH_GESTURE_DRAG) || !BtlTouch_IsTargetKind(BTL_TOUCH_TARGET_PLAYER)) {
        return FALSE;
    }
    global = gBattle;
    dy     = (global->touchWork.startY - global->touchWork.y) << 12;
    dx     = (global->touchWork.startX - global->touchWork.x) << 12;
    if (FX_Sqrt(FX_Mul(dx, dx) + FX_Mul(dy, dy)) < 0x8000) {
        return FALSE;
    }
    func_ov003_0208f384(self, func_ov003_02090688);
    return TRUE;
}

/// Walks towards `target`, to its side (`near` keeps the player at most a screen away from the borders).
static void func_ov003_0208f998(BtlPlayer00* self, BattleActor* target, s32 near) {
    s32 targetX;
    s32 goal;
    s32 targetY;

    if (target == NULL) {
        return;
    }
    targetX = target->position.x;
    if (self->actor.position.x > targetX) {
        self->actor.isFlipped = FALSE;
    }
    if (self->actor.position.x < targetX) {
        self->actor.isFlipped = TRUE;
    }
    if (near != 0) {
        s32 x = self->actor.position.x;

        if (x < 0x6C000) {
            goal = target->position.x - 0x21000;
        } else if (x > gBattle->stages[0].width - 0x6C000) {
            goal = target->position.x + 0x21000;
        } else {
            near = 0;
        }
    }
    if (near == 0) {
        if (self->actor.isFlipped != 0) {
            goal = target->position.x - 0x21000;
        } else {
            goal = target->position.x + 0x21000;
        }
    }
    targetY = target->position.y;
    if (gBattle->moveSpeed < 100) {
        return;
    }
    self->actor.position.x += (goal - self->actor.position.x) / 8;
    self->actor.position.y += (targetY - self->actor.position.y) / 8;
}

/// Follows the stylus: the player glides towards the touch point (`mode` != 0 is the quick follow).
static void func_ov003_0208fa78(BtlPlayer00* self, s32 mode) {
    s32 vx;
    s32 vy;

    if (self->flags & 4) {
        BOOL moved;

        if (!BtlTouch_IsGesture(BTL_TOUCH_GESTURE_DRAG)) {
            moved = FALSE;
        } else {
            self->targetX = BtlStage_ToWorldX(0, gBattle->touchWork.x);
            self->targetY = BtlStage_ToWorldY(0, gBattle->touchWork.y, 0);
            BtlStage_ClampToFloor(&self->targetX, &self->targetY, 0x8000, 0x8000);
            moved = TRUE;
        }
        if (!moved) {
            self->flags &= ~4;
        }
    }
    if (mode != 0) {
        vx = (self->targetX - self->actor.position.x) / 4;
        vy = (self->targetY - self->actor.position.y) / 4;
        if (vx > 0xE000) {
            vx = 0xE000;
        } else if (vx < -0xE000) {
            vx = -0xE000;
        }
        if (vy > 0xE000) {
            vy = 0xE000;
        } else if (vy < -0xE000) {
            vy = -0xE000;
        }
    } else {
        vx = (self->targetX - self->actor.position.x) / 8;
        vy = (self->targetY - self->actor.position.y) / 8;
        if (vx > 0x8000) {
            vx = 0x8000;
        } else if (vx < -0x8000) {
            vx = -0x8000;
        }
        if (vy > 0x8000) {
            vy = 0x8000;
        } else if (vy < -0x8000) {
            vy = -0x8000;
        }
    }
    self->actor.position.x += vx;
    self->actor.position.y += vy;
    BtlStage_SetCameraTarget(0, self->targetX, self->targetY, 0);
}

/// Casts the hit box `id` of the current attack `x`,`z` pixels in front of the player.
static BOOL func_ov003_0208fc24(BtlPlayer00* self, u16 id, s32 x, s32 z) {
    BattlePsych* effect = self->command.state;
    s32          hitX;

    if (self->actor.isFlipped == 0) {
        hitX = self->actor.position.x - (x << 12);
    } else {
        hitX = self->actor.position.x + (x << 12);
    }
    return BtlHit_AttackAt(BtlHit_GetAttackInfo(id), &effect->args, hitX, self->actor.position.y,
                           self->actor.position.z + (z << 12)) == BTL_HIT_RESULT_LANDED;
}

/// The same for a multi-hit attack: counts the hits and puts the finishing flag on the last one.
static BOOL func_ov003_0208fc7c(BtlPlayer00* self, u16 id, s32 x, s32 z) {
    BattlePsych* effect = self->command.state;
    s32          hits   = effect->unk_08;
    s32          last   = hits >= effect->flag;
    s32          hitX;
    s32          hitZ;
    s32          result;

    if (self->actor.isFlipped == 0) {
        hitX = self->actor.position.x - (x << 12);
    } else {
        hitX = self->actor.position.x + (x << 12);
    }
    hitZ = self->actor.position.z + (z << 12);
    if (last == 0) {
        result = BtlHit_AttackAt(BtlHit_GetAttackInfo(id), &effect->args, hitX, self->actor.position.y, hitZ);
    } else {
        BattleAttackInfo hit = *BtlHit_GetAttackInfo(id);

        hit.flags.bits.finisher = TRUE;
        result                  = BtlHit_AttackAt(&hit, &effect->args, hitX, self->actor.position.y, hitZ);
    }
    if (result != BTL_HIT_RESULT_LANDED) {
        return FALSE;
    }
    effect->unk_08++;
    if (last != 0) {
        effect->unk_08 = 0;
        BtlEff_Splash_Spawn(2, hitX, self->actor.position.y, hitZ, 0x10, 0);
    }
    return TRUE;
}

static void func_ov003_0208fd6c(BtlPlayer00* self, s32 x, s32 z, s32 flag) {
    s32 hitX;
    s32 hitZ;

    if (self->actor.isFlipped == 0) {
        hitX = self->actor.position.x - (x << 12);
    } else {
        hitX = self->actor.position.x + (x << 12);
    }
    hitZ = self->actor.position.z + (z << 12);
    BtlSe_PlayAtMainX(0x145, hitX);
    if (flag != 0) {
        BtlEff_Splash_Spawn(2, hitX, self->actor.position.y, hitZ, 0x10, 0);
    }
}

/// The first state of a battle: waits for the battle to start.
static void func_ov003_0208fde0(BtlPlayer00* self) {
    if (!(gBattle->state != BATTLE_STATE_FIGHT)) {
        func_ov003_0208f384(self, func_ov003_02090588);
    }
}

/// Stands up from a hit.
static void func_ov003_0208fe10(BtlPlayer00* self) {
    if (self->actor.periodicEffectMode == 4 && BtlPsyMgr_FireWhileStunned() == 3 && func_ov003_0208f624(self)) {
        func_ov003_0208f384(self, func_ov003_0209228c);
        return;
    }
    switch (self->phase) {
        case 0:
            if (self->timer == 0) {
                self->actor.flags |= ACTOR_FLAG_STAGGERED;
                BtlPlayer00_FaceX(&self->actor, self->actor.hit.sourceX);
                BtlCollision_SetDisabled(&self->collider, 0);
                BtlSprite_SetAnimFromTable(&self->sprite, 4, 1);
                BtlSprite_Restart(&self->sprite);
                func_ov003_0208f498(self, 0);
                self->flags &= ~2;
                self->timer++;
            }
            if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                self->phase++;
                self->timer = 0;
            }
            break;
        case 1:
            if (self->timer == 0) {
                BtlSprite_SetAnimFromTable(&self->sprite, 5, 1);
                self->timer = self->actor.hit.stunTimer;
            }
            if (self->timer > 0) {
                self->timer--;
            }
            if (self->timer > 0) {
                return;
            }
            if (self->actor.periodicEffectMode == 4) {
                return;
            }
            self->phase++;
            self->timer = 0;
            break;
        case 2:
            if (self->timer == 0) {
                BtlSprite_SetAnimFromTable(&self->sprite, 6, 1);
                self->timer++;
            }
            if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                self->actor.flags &= ~ACTOR_FLAG_STAGGERED;
                func_ov003_0208f384(self, func_ov003_02090588);
            }
            break;
    }
}

/// Knocked into the air and falling down.
static void func_ov003_0208fff8(BtlPlayer00* self) {
    switch (self->phase) {
        case 0:
            if (self->timer == 0) {
                self->actor.flags |= ACTOR_FLAG_STAGGERED;
                self->actor.flags |= ACTOR_FLAG_LAUNCHED;
                BtlPlayer00_FaceX(&self->actor, self->actor.hit.sourceX);
                BtlSprite_SetAnimFromTable(&self->sprite, 8, 1);
                BtlSprite_Restart(&self->sprite);
                func_ov003_0208f498(self, 1);
                self->timer++;
            }
            if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                BtlSprite_SetAnimFromTable(&self->sprite, 9, 0);
                self->phase++;
                self->timer = 0;
            }
            break;
        case 1:
            if (TouchInput_WasTouchPressed() && !(self->actor.flags & ACTOR_FLAG_NO_RECOVERY) &&
                Inventory_GetOwnedCount(0x2A9) != 0)
            {
                self->actor.flags =
                    (self->actor.flags | ACTOR_FLAG_INTANGIBLE) & ~(ACTOR_FLAG_STAGGERED | ACTOR_FLAG_LAUNCHED);
                func_ov003_0208f384(self, func_ov003_02090288);
                return;
            }
            if (self->actor.position.z >= 0) {
                self->phase++;
                self->timer = 0;
            }
            break;
        case 2:
            if (self->timer == 0) {
                BtlSprite_SetAnimFromTable(&self->sprite, 10, 1);
                self->actor.flags =
                    (self->actor.flags | ACTOR_FLAG_INTANGIBLE) & ~(ACTOR_FLAG_STAGGERED | ACTOR_FLAG_LAUNCHED);
                self->timer++;
            }
            if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                self->phase++;
                self->timer = 0;
            }
            break;
        case 3:
            if (self->timer == 0) {
                BtlSprite_SetAnimFromTable(&self->sprite, 11, 0);
                self->timer = 0x1E;
            }
            self->timer--;
            if (self->timer <= 0) {
                self->phase++;
                self->timer = 0;
            }
            break;
        case 4:
            if (self->timer == 0) {
                BtlSprite_SetAnimFromTable(&self->sprite, 12, 1);
                func_ov003_0208f564(self);
                self->timer++;
            }
            if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                func_ov003_0208f384(self, func_ov003_02090288);
            }
            break;
    }
    BtlStage_SetCameraTarget(0, self->actor.position.x, self->actor.position.y, 0);
}

/// Gets up with the help of the revive item.
static void func_ov003_02090288(BtlPlayer00* self) {
    switch (self->phase) {
        case 0:
            BtlSprite_SetAnimFromTable(&self->sprite, 13, 1);
            BtlActor_SetJumpDuration(&self->actor, 0x10);
            self->phase++;
            break;
        case 1:
            if (self->actor.position.z >= 0) {
                self->actor.flags &= ~ACTOR_FLAG_INTANGIBLE;
                func_ov003_0208f384(self, func_ov003_02090588);
            }
            break;
    }
    BtlStage_SetCameraTarget(0, self->actor.position.x, self->actor.position.y, 0);
}

/// The battle ends in a win: the player cheers.
static void func_ov003_02090318(BtlPlayer00* self) {
    if (!(gBattle->state != BATTLE_STATE_FIGHT)) {
        if (self->timer == 0) {
            if (gSaveData.unk_3134 != 0x2B) {
                BtlMgr_SetState(BATTLE_STATE_LOSE);
                self->actor.flags |= ACTOR_FLAG_DEFEATED;
                BtlCollision_SetDisabled(&self->collider, 0);
                BtlSprite_SetAnimFromTable(&self->sprite, 7, 1);
                EasyTask_CreateTask(&gBattle->controlPool, &Task_BtlOver, NULL, 0, NULL, NULL);
            } else {
                BtlMgr_SetState(BATTLE_STATE_SCRIPTED_END);
            }
        }
        gBattle->hitStopMain = 2;
        gBattle->hitStopSub  = 2;
        self->timer++;
    }
}

/// The battle ends in a loss: the player collapses.
static void func_ov003_0209040c(BtlPlayer00* self) {
    switch (self->phase) {
        case 0:
            BtlCollision_SetDisabled(&self->collider, 1);
            BtlSprite_SetPaletteMode(&self->sprite, BTL_SPRITE_PALETTE_FLICKER);
            BtlSprite_SetAnimFromTable(&self->sprite, 47, 1);
            self->actor.zVelocity = -0x2000;
            self->phase++;
            break;
        case 1:
            if (self->actor.zVelocity > 0) {
                self->actor.zVelocity = 0;
            }
            if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                BtlSprite_SetAnimFromTable(&self->sprite, 2, 0);
                BtlSprite_SetPaletteMode(&self->sprite, BTL_SPRITE_PALETTE_OWN);
                self->phase++;
            }
            break;
        case 2:
            if (!(gBattle->flags & BATTLE_FLAG_LEVEL_UP)) {
                BtlCollision_SetDisabled(&self->collider, 0);
                self->actor.flags &= ~ACTOR_FLAG_INTANGIBLE;
                func_ov003_0208f384(self, func_ov003_02090588);
            }
            break;
    }
    BtlStage_SetCameraTarget(0, self->actor.position.x, self->actor.position.y, self->actor.position.z);
}

static void func_ov003_0209052c(BtlPlayer00* self) {
    if (func_ov003_0208f664(self)) {
        return;
    }
    if (func_ov003_0208f8d4(self)) {
        return;
    }
    if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
        func_ov003_0208f384(self, func_ov003_02090588);
    }
    BtlStage_SetCameraTarget(0, self->actor.position.x, self->actor.position.y, 0);
}

/// Idle: stands, walks in place and waits for the stylus.
static void func_ov003_02090588(BtlPlayer00* self) {
    self->flags &= ~2;
    switch (BtlPlayerUtil_UpdateIdlePose(&self->comboState, gBattle->playerDamage, self->timer)) {
        case 1:
            BtlSprite_SetAnimFromTable(&self->sprite, 0, 0);
            break;
        case 2:
            BtlSprite_SetAnimFromTable(&self->sprite, 1, 0);
            break;
        case 3:
            BtlSprite_SetAnimFromTable(&self->sprite, 3, 1);
            break;
    }
    if (self->comboState == 3 && SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
        BtlSprite_SetAnimFromTable(&self->sprite, 2, 0);
    }
    self->timer++;
    BtlStage_SetCameraTarget(0, self->actor.position.x, self->actor.position.y, self->actor.position.z);
    if (!func_ov003_0208f664(self)) {
        func_ov003_0208f8d4(self);
    }
}

/// Dragged by the stylus.
static void func_ov003_02090688(BtlPlayer00* self) {
    Battle* global;
    s32     dx;
    s32     dy;
    s32     distance;

    if (self->phase == 0) {
        self->flags |= 2;
        self->phase++;
    }
    if (func_ov003_0208f664(self)) {
        return;
    }
    if (!BtlTouch_IsTargetKind(BTL_TOUCH_TARGET_PLAYER)) {
        func_ov003_0208f384(self, func_ov003_02090588);
        return;
    }
    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_DRAG)) {
        self->targetX = BtlStage_ToWorldX(0, gBattle->touchWork.x);
        self->targetY = BtlStage_ToWorldY(0, gBattle->touchWork.y, 0);
        BtlStage_ClampToFloor(&self->targetX, &self->targetY, 0x8000, 0x8000);
    }
    dx       = self->targetX - self->actor.position.x;
    dy       = self->targetY - self->actor.position.y;
    distance = FX_Sqrt(FX_Mul(dx, dx) + FX_Mul(dy, dy)) >> 12;
    if (distance > 0x50 && gBattle->moveSpeed >= 100) {
        func_ov003_0208f384(self, func_ov003_020908c4);
        return;
    }
    if (distance > 8) {
        BtlPlayer00_FaceX(&self->actor, self->targetX);
        global = gBattle;
        BtlMgr_MoveByAngle(&self->actor.position.x, &self->actor.position.y, FX_Atan2Idx(dy, dx),
                           global->moveSpeed * 0x2CCD / 100);
        BtlStage_SetCameraTarget(0, self->targetX, self->targetY, 0);
        BtlSprite_SetAnimFromTable(&self->sprite, 14, 0);
        func_ov003_0208f418(&self->sprite, self->actor.position.x);
        return;
    }
    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_DRAG)) {
        BtlSprite_SetAnimFromTable(&self->sprite, 14, 0);
        func_ov003_0208f418(&self->sprite, self->actor.position.x);
        return;
    }
    func_ov003_0208f384(self, func_ov003_02090588);
}

/// The dash: the stylus is far away and the player runs to it.
static void func_ov003_020908c4(BtlPlayer00* self) {
    switch (self->phase) {
        case 0:
            if (self->timer == 0) {
                self->flags |= 4;
                self->actor.flags |= ACTOR_FLAG_INTANGIBLE;
                BtlCollision_SetDisabled(&self->collider, 1);
                BtlSprite_SetAnimFromTable(&self->sprite, 15, 1);
                self->timer++;
            }
            if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                self->phase++;
                self->timer = 0;
            }
            break;
        case 1:
            if (self->timer == 0) {
                BtlSprite_SetAnimFromTable(&self->sprite, 16, 1);
                self->timer++;
            }
            func_ov003_0208fa78(self, 0);
            if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                self->phase++;
                self->timer = 0;
            }
            break;
        case 2:
            if (self->timer == 0) {
                BtlSprite_SetAnimFromTable(&self->sprite, 17, 1);
                self->timer++;
            }
            if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                self->actor.flags &= ~ACTOR_FLAG_INTANGIBLE;
                BtlCollision_SetDisabled(&self->collider, 0);
                func_ov003_0208f384(self, func_ov003_02090588);
            }
            break;
    }
    BtlPlayer00_FaceX(&self->actor, self->targetX);
}

/// The dodge roll.
static void func_ov003_02090a5c(BtlPlayer00* self) {
    switch (self->phase) {
        case 0:
            if (self->timer == 0) {
                self->flags |= 4;
                self->actor.flags |= ACTOR_FLAG_INTANGIBLE;
                BtlCollision_SetDisabled(&self->collider, 1);
                BtlSprite_SetAnimFromTable(&self->sprite, 18, 1);
                self->timer++;
            }
            if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                self->phase++;
                self->timer = 0;
            }
            break;
        case 1:
            if (self->timer == 0) {
                gBattle->psychCasting = 1;
                BtlSprite_SetAnimFromTable(&self->sprite, 19, 1);
                self->timer++;
            }
            func_ov003_0208fa78(self, 1);
            if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                self->phase++;
                self->timer = 0;
            }
            break;
        case 2:
            if (self->timer == 0) {
                BtlSprite_SetAnimFromTable(&self->sprite, 20, 1);
                self->timer++;
            }
            if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                gBattle->psychCasting = 0;
                self->actor.flags &= ~ACTOR_FLAG_INTANGIBLE;
                BtlCollision_SetDisabled(&self->collider, 0);
                func_ov003_0208f384(self, func_ov003_02090588);
            }
            break;
    }
    BtlPlayer00_FaceX(&self->actor, self->targetX);
}

/// A slash combo: three animations by the kind of the queued attack, hits at frame 10.
static void func_ov003_02090c18(BtlPlayer00* self) {
    if (self->timer == 0) {
        func_ov003_0208f5e0(self, self->command.state->unk_08 >= self->command.state->flag);
        switch (self->command.variant) {
            case 0:
                BtlSe_PlayAtMainX(0x147, self->actor.position.x);
                BtlSprite_SetAnimFromTable(&self->sprite, 21, 1);
                BtlEff_Sword_Spawn(0);
                break;
            case 1:
            case 2:
                BtlSe_PlayAtMainX(0x146, self->actor.position.x);
                BtlSprite_SetAnimFromTable(&self->sprite, 22, 1);
                BtlEff_Sword_Spawn(1);
                break;
            case 3:
                BtlSe_PlayAtMainX(0x147, self->actor.position.x);
                BtlSprite_SetAnimFromTable(&self->sprite, 23, 1);
                BtlEff_Sword_Spawn(2);
                break;
        }
        BtlSprite_Restart(&self->sprite);
        BtlPsyMgr_UseOnce(self->command.state);
        BtlPsyMgr_StartUseFlash(self->command.state);
    }
    switch (self->command.variant) {
        case 0:
            func_ov003_0208f39c(self, data_ov003_020d7960);
            break;
        case 1:
        case 2:
            func_ov003_0208f39c(self, data_ov003_020d797e);
            break;
        case 3:
            func_ov003_0208f39c(self, data_ov003_020d79a2);
            break;
    }
    if (self->timer <= 7) {
        func_ov003_0208f998(self, self->command.target, 1);
        self->targetX = self->actor.position.x;
        self->targetY = self->actor.position.y;
        BtlStage_SetCameraTarget(0, self->targetX, self->actor.position.y, 0);
    }
    if (self->timer == 10) {
        if (self->command.state->unk_08 < self->command.state->flag) {
            if (func_ov003_0208fc24(self, 0, 0x24, -0x20)) {
                func_ov003_0208fd6c(self, 0x24, -0x20, 0);
            }
        } else {
            if (func_ov003_0208fc24(self, 1, 0x24, -0x20)) {
                func_ov003_0208fd6c(self, 0x24, -0x20, 1);
            }
        }
    }
    if (self->command.state->unk_08 < self->command.state->flag && self->timer >= 10 && func_ov003_0208f624(self)) {
        self->command.state->unk_08++;
        func_ov003_0208f384(self, func_ov003_02090c18);
        return;
    }
    if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
        gBattle->psychCasting = 0;
        func_ov003_0208f384(self, func_ov003_02090588);
        return;
    }
    self->timer++;
}

static void func_ov003_02090ec4(BtlPlayer00* self) {
    if (self->timer == 0) {
        BtlSprite_SetAnimFromTable(&self->sprite, 43, 1);
        self->timer++;
    }
    if (!(gBattle->psychCasting != 0)) {
        if (func_ov003_0208f624(self)) {
            func_ov003_0208f384(self, func_ov003_02090f50);
        } else {
            func_ov003_0208f384(self, func_ov003_02090588);
        }
    }
}

static void func_ov003_02090f50(BtlPlayer00* self) {
    u16 tick;

    if (self->timer == 0) {
        BtlSe_PlayAtMainX(0x363, self->actor.position.x);
        BtlSe_PlayAtMainX(0x9A, self->actor.position.x);
        BtlEff_Sword_Spawn(7);
        BtlSprite_SetAnimFromTable(&self->sprite, 28, 1);
        BtlSprite_Restart(&self->sprite);
        BtlPsyMgr_UseOnce(self->command.state);
        BtlPsyMgr_StartUseFlash(self->command.state);
    }
    tick = BtlPlayer00_Tick(&self->sprite);
    if (tick == 1 && self->sprite.sprite.bit_11 == 1) {
        BtlActor_SetJumpDuration(&self->actor, 0x15);
    }
    if (tick >= 1 && tick < 3) {
        if (self->actor.isFlipped == 0) {
            self->actor.position.x -= 0x2000;
        } else {
            self->actor.position.x += 0x2000;
        }
    }
    if (tick >= 4 && tick < 8) {
        func_ov003_0208fc24(self, 9, 0x40, -0x40);
    }
    if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
        gBattle->psychCasting = 0;
        func_ov003_0208f384(self, func_ov003_02090588);
        return;
    }
    self->timer++;
}

static void func_ov003_020910ac(BtlPlayer00* self) {
    if (self->timer == 0) {
        func_ov003_0208f5e0(self, 0);
        BtlEff_Spawn(DISPLAY_MAIN, 1, self->actor.position.x, self->actor.position.y, 0, self->actor.isFlipped != 0);
        BtlEff_Sword_Spawn(3);
        BtlSprite_SetAnimFromTable(&self->sprite, 24, 1);
        BtlSprite_Restart(&self->sprite);
        BtlPsyMgr_UseOnce(self->command.state);
        BtlPsyMgr_StartUseFlash(self->command.state);
    }
    if (self->timer == 0xE) {
        BtlSe_PlayAtMainX(0x37, self->actor.position.x);
    }
    if (self->timer <= 0xE) {
        func_ov003_0208f998(self, self->command.target, 0);
        self->targetX = self->actor.position.x;
        self->targetY = self->actor.position.y;
        BtlStage_SetCameraTarget(0, self->targetX, self->actor.position.y, 0);
    }
    if (self->timer == 0x11) {
        if (func_ov003_0208fc24(self, 3, 0x3C, -0x18)) {
            BtlSe_PlayAtMainX(0x38, self->actor.position.x);
        }
    }
    if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
        gBattle->psychCasting = 0;
        func_ov003_0208f384(self, func_ov003_02090588);
        return;
    }
    self->timer++;
}

static void func_ov003_02091214(BtlPlayer00* self) {
    BattlePsych* effect = self->command.state;
    s32          speed  = effect->params[0];
    u16          tick;
    s32          x;
    s32          wasFlipped;

    if (self->timer == 0) {
        BtlPlayer00_FaceX(&self->actor, gBattle->psychFacingX);
        func_ov003_0208f5e0(self, 0);
        BtlSe_PlayAtMainX(0x8E, self->actor.position.x);
        BtlEff_Sword_Spawn(4);
        BtlSprite_SetAnimFromTable(&self->sprite, 25, 1);
        BtlSprite_Restart(&self->sprite);
        BtlPsyMgr_UseOnce(self->command.state);
        BtlPsyMgr_StartUseFlash(self->command.state);
    }
    tick = BtlPlayer00_Tick(&self->sprite);
    if (tick == 3 && self->sprite.sprite.bit_11 == 1) {
        BtlEff_Spawn(DISPLAY_MAIN, 1, self->actor.position.x, self->actor.position.y, 0, self->actor.isFlipped != 0);
    }
    if (tick >= 3 && tick < 6) {
        BtlCollision_SetDisabled(&self->collider, 1);
        if (self->actor.isFlipped == 0) {
            BtlMgr_MoveByAngle(&self->actor.position.x, &self->actor.position.y, 0x8000, speed << 12);
        } else {
            BtlMgr_MoveByAngle(&self->actor.position.x, &self->actor.position.y, 0, speed << 12);
        }
        BtlStage_SetCameraTarget(0, self->actor.position.x, self->actor.position.y, self->actor.position.z);
        func_ov003_0208fc7c(self, 5, 0x3C, -0x18);
    }
    x          = self->actor.position.x;
    wasFlipped = self->actor.isFlipped;
    if (x < 0x10000) {
        self->actor.isFlipped = TRUE;
    } else if (x > gBattle->stages[0].width - 0x10000) {
        self->actor.isFlipped = FALSE;
    }
    if (wasFlipped != self->actor.isFlipped) {
        BtlSe_PlayAtMainX(0x8E, self->actor.position.x);
    }
    if (tick == 6 && self->sprite.sprite.bit_11 == 1) {
        BtlCollision_SetDisabled(&self->collider, 0);
    }
    if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
        gBattle->psychCasting = 0;
        func_ov003_0208f384(self, func_ov003_02090588);
        return;
    }
    self->timer++;
}

static void func_ov003_02091468(BtlPlayer00* self) {
    switch (self->phase) {
        case 0:
            if (self->timer == 0) {
                BtlSprite_SetAnimFromTable(&self->sprite, 32, 1);
                self->timer++;
            }
            func_ov003_0208f998(self, self->command.target, 1);
            self->targetX = self->actor.position.x;
            self->targetY = self->actor.position.y;
            BtlStage_SetCameraTarget(0, self->targetX, self->actor.position.y, 0);
            if (!SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                return;
            }
            func_ov003_0208f5e0(self, 0);
            self->phase++;
            self->timer = 0;
            break;
        case 1:
            if (self->timer == 0) {
                BtlSe_PlayAtMainX(0x8B, self->actor.position.x);
                BtlEff_Sword_Spawn(9);
                BtlSprite_SetAnimFromTable(&self->sprite, 33, 1);
                BtlSprite_Restart(&self->sprite);
                BtlPsyMgr_StartUseFlash(self->command.state);
                if (BtlPsyMgr_UseOnce(self->command.state) == 0) {
                    gBattle->psychCasting = 0;
                }
                self->timer++;
            }
            func_ov003_0208fc7c(self, 4, 0x3C, -0x18);
            if (!SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                return;
            }
            if (self->command.variant == 0) {
                if (func_ov003_0208f624(self)) {
                    self->timer = 0;
                    return;
                }
                self->phase++;
                self->timer = 0;
            } else {
                self->phase++;
                self->timer = 0;
            }
            break;
        case 2:
            if (self->timer == 0) {
                BtlSprite_SetAnimFromTable(&self->sprite, 34, 1);
                self->timer++;
            }
            if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                gBattle->psychCasting = 0;
                func_ov003_0208f384(self, func_ov003_02090588);
            }
            break;
    }
}

static void func_ov003_02091680(BtlPlayer00* self) {
    switch (self->phase) {
        case 0:
            if (self->timer == 0) {
                BtlSprite_SetAnimFromTable(&self->sprite, 29, 1);
                self->timer++;
            }
            if (!SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                return;
            }
            func_ov003_0208f5e0(self, 0);
            self->phase++;
            self->timer = 0;
            break;
        case 1:
            if (self->timer == 0) {
                BtlSe_PlayAtMainX(0x8F, self->actor.position.x);
                BtlEff_Sword_Spawn(8);
                BtlSprite_SetAnimFromTable(&self->sprite, 30, 1);
                BtlSprite_Restart(&self->sprite);
                BtlPsyMgr_StartUseFlash(self->command.state);
                if (BtlPsyMgr_UseOnce(self->command.state) == 0) {
                    gBattle->psychCasting = 0;
                }
            }
            if (self->timer > 3) {
                func_ov003_0208fc7c(self, 8, 0, -0x20);
            }
            self->timer++;
            if (!SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                return;
            }
            if (func_ov003_0208f624(self)) {
                self->timer = 0;
                return;
            }
            self->phase++;
            self->timer = 0;
            break;
        case 2:
            if (self->timer == 0) {
                BtlSprite_SetAnimFromTable(&self->sprite, 31, 1);
                self->timer++;
            }
            if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                gBattle->psychCasting = 0;
                func_ov003_0208f384(self, func_ov003_02090588);
            }
            break;
    }
}

static void func_ov003_02091850(BtlPlayer00* self) {
    switch (self->phase) {
        case 0:
            if (gBattle->psychCasting != 0) {
                return;
            }
            if (func_ov003_0208f624(self)) {
                self->phase++;
                return;
            }
            func_ov003_0208f384(self, func_ov003_02090588);
            break;
        case 1:
            if (self->timer == 0) {
                BtlSprite_SetAnimFromTable(&self->sprite, 29, 1);
                self->timer++;
            }
            if (!SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                return;
            }
            func_ov003_0208f5e0(self, 0);
            self->phase++;
            self->timer = 0;
            break;
        case 2:
            if (self->timer == 0) {
                BtlSe_PlayAtMainX(0x8F, self->actor.position.x);
                BtlEff_Sword_Spawn(8);
                BtlSprite_SetAnimFromTable(&self->sprite, 30, 1);
                BtlSprite_Restart(&self->sprite);
            }
            if (self->timer > 3) {
                func_ov003_0208fc7c(self, 8, 0, -0x20);
            }
            self->timer++;
            if (!SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                return;
            }
            self->phase++;
            self->timer = 0;
            break;
        case 3:
            if (self->timer == 0) {
                BtlSprite_SetAnimFromTable(&self->sprite, 31, 1);
                self->timer++;
            }
            if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                func_ov003_0208f384(self, func_ov003_02090588);
            }
            break;
    }
}

static void func_ov003_02091a14(BtlPlayer00* self) {
    u16 tick;

    if (self->timer == 0) {
        func_ov003_0208f5e0(self, 0);
        BtlSe_PlayAtMainX(0x39, self->actor.position.x);
        BtlEff_Sword_Spawn(5);
        BtlSprite_SetAnimFromTable(&self->sprite, 26, 1);
        BtlSprite_Restart(&self->sprite);
        BtlPsyMgr_UseOnce(self->command.state);
        BtlPsyMgr_StartUseFlash(self->command.state);
    }
    tick = BtlPlayer00_Tick(&self->sprite);
    if (tick < 2) {
        func_ov003_0208f998(self, self->command.target, 1);
        BtlStage_SetCameraTarget(0, self->actor.position.x, self->actor.position.y, self->actor.position.z);
        self->targetX = self->actor.position.x;
        self->targetY = self->actor.position.y;
    }
    if (tick == 2 && self->sprite.sprite.bit_11 == 1) {
        BtlActor_SetJumpDuration(&self->actor, 0x25);
    }
    if (tick == 2) {
        if (func_ov003_0208fc7c(self, 7, 0x18, -0x40)) {
            BtlSe_PlayAtMainX(0x3A, self->actor.position.x);
        }
    }
    if (tick == 3) {
        gBattle->psychCasting = 0;
        func_ov003_0208f384(self, func_ov003_0209052c);
        return;
    }
    self->timer++;
}

static void func_ov003_02091b7c(BtlPlayer00* self) {
    u16 tick;

    if (self->timer == 0) {
        BtlSe_PlayAtMainX(0x8C, self->actor.position.x);
        BtlPlayerUtil_WarpCharacter(DISPLAY_MAIN, self->command.target->position.x, self->command.target->position.y,
                                    self->command.target->position.z - 0x60000);
        func_ov003_0208f5e0(self, 0);
        BtlEff_Sword_Spawn(6);
        BtlSprite_SetAnimFromTable(&self->sprite, 27, 1);
        BtlSprite_Restart(&self->sprite);
        BtlPsyMgr_UseOnce(self->command.state);
        BtlPsyMgr_StartUseFlash(self->command.state);
    }
    tick = BtlPlayer00_Tick(&self->sprite);
    if (tick == 4 && self->sprite.sprite.bit_11 == 1) {
        BtlSe_PlayAtMainX(0x8D, self->actor.position.x);
    }
    if (tick >= 4 && tick < 7) {
        func_02026590(&self->actor.position.z, 0, (u16)(s16)(0x1C - self->timer));
        self->targetX = self->actor.position.x;
        self->targetY = self->actor.position.y;
        func_ov003_0208fc24(self, 6, 0, -0x18);
    }
    BtlStage_SetCameraTarget(0, self->actor.position.x, self->actor.position.y, 0);
    if (tick == 7) {
        gBattle->psychCasting = 0;
        func_ov003_0208f384(self, func_ov003_0209052c);
        return;
    }
    self->actor.zVelocity = 0;
    self->timer++;
}

/// Held up in the air by the stylus.
static void func_ov003_02091d10(BtlPlayer00* self) {
    s16 sine;

    switch (self->phase) {
        case 0:
            if (self->timer == 0) {
                BtlSprite_SetAnimFromTable(&self->sprite, 35, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                BtlSprite_SetAnimFromTable(&self->sprite, 36, 0);
                self->phase++;
                self->timer = 0;
            } else {
                self->timer++;
            }
            break;
        case 1:
            BtlPlayer00_FaceX(&self->actor, gBattle->psychFacingX);
            if (gBattle->psychCasting == 0) {
                BtlSprite_SetAnimFromTable(&self->sprite, 35, 1);
                func_ov003_0208f384(self, func_ov003_0209052c);
            } else {
                self->timer++;
            }
            break;
    }
    sine                  = data_0205e4e0[((u16)(self->timer << 9) >> 4) * 2];
    self->actor.zVelocity = 0;
    self->actor.position.z += ((sine << 3) - 0x10000 - self->actor.position.z) >> 3;
    if (!(self->timer % 60 == 0)) {
        BtlSe_PlayAtMainX(0x150, self->actor.position.x);
    }
}

static void func_ov003_02091ea0(BtlPlayer00* self) {
    switch (self->phase) {
        case 0:
            if (self->timer == 0) {
                BtlPlayer00_FaceX(&self->actor, gBattle->psychFacingX);
                BtlSprite_SetAnimFromTable(&self->sprite, 37, 1);
                self->timer++;
            }
            if (!SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                return;
            }
            BtlSprite_SetAnimFromTable(&self->sprite, 38, 0);
            self->phase++;
            self->timer = 0;
            break;
        case 1:
            BtlPlayer00_FaceX(&self->actor, gBattle->psychFacingX);
            if (gBattle->psychCasting != 0) {
                return;
            }
            BtlSprite_SetAnimFromTable(&self->sprite, 39, 1);
            func_ov003_0208f384(self, func_ov003_0209052c);
            break;
    }
}

static void func_ov003_02091fcc(BtlPlayer00* self) {
    switch (self->phase) {
        case 0:
            if (self->timer == 0) {
                BtlPlayer00_FaceX(&self->actor, gBattle->psychFacingX);
                BtlSprite_SetAnimFromTable(&self->sprite, 40, 1);
                self->timer++;
            }
            if (!SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                return;
            }
            BtlSprite_SetAnimFromTable(&self->sprite, 41, 0);
            self->phase++;
            self->timer = 0;
            break;
        case 1:
            if (gBattle->psychCasting != 0) {
                return;
            }
            BtlSprite_SetAnimFromTable(&self->sprite, 42, 1);
            func_ov003_0208f384(self, func_ov003_0209052c);
            break;
    }
}

/// Drags the marker with the stylus: the player is carried along.
static void func_ov003_020920c8(BtlPlayer00* self) {
    if (self->timer == 0) {
        self->flags |= 2;
        self->actor.flags |= ACTOR_FLAG_INTANGIBLE;
        BtlCollision_SetDisabled(&self->collider, 1);
    }
    if (self->timer == 4) {
        BtlSe_PlayAtMainX(0x3B, self->actor.position.x);
        self->flags |= 1;
    }
    if (self->timer > 4) {
        if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_DRAG)) {
            self->targetX = BtlStage_ToWorldX(0, gBattle->touchWork.x);
            self->targetY = BtlStage_ToWorldY(0, gBattle->touchWork.y, 0);
            BtlStage_ClampToFloor(&self->targetX, &self->targetY, 0x8000, 0x8000);
        }
        BtlStage_SetCameraTarget(0, self->targetX, self->targetY, 0);
        BtlPlayer00_FaceX(&self->actor, self->targetX);
        self->actor.position.x = self->targetX;
        self->actor.position.y = self->targetY;
        self->actor.screenX    = BtlStage_ToScreenX(0, self->actor.position.x);
        self->actor.screenY    = BtlStage_ToScreenY(0, self->actor.position.y, self->actor.position.z);
    }
    if (gBattle->psychCasting == 0) {
        self->flags &= ~1;
        self->actor.flags &= ~ACTOR_FLAG_INTANGIBLE;
        BtlCollision_SetDisabled(&self->collider, 0);
        BtlSe_PlayAtMainX(0x3C, self->actor.position.x);
        func_ov003_0208f384(self, func_ov003_02090588);
        return;
    }
    self->timer++;
}

/// A special: the queued effect hits for a share of the gauge.
static void func_ov003_0209228c(BtlPlayer00* self) {
    BattlePsych* effect = self->command.state;
    u16          anim;
    s32          hitFrame;
    s16          damage;

    switch (effect->params[1]) {
        case 2:
            anim     = 0x2E;
            hitFrame = 9;
            break;
        case 1:
            anim     = 0x2D;
            hitFrame = 0x15;
            break;
        default:
            anim     = 0x2C;
            hitFrame = 0x22;
            break;
    }
    if (self->timer == 0) {
        BtlSe_PlayAtMainX(0x14E, self->actor.position.x);
        self->actor.flags &= ~ACTOR_FLAG_STAGGERED;
        BtlSprite_SetAnimFromTable(&self->sprite, anim, 1);
    }
    if (self->timer == hitFrame) {
        BtlPsy_Heal_PlayEffect(effect, &self->actor);
    }
    if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
        damage = gBattle->teamMaxHp * effect->params[0] / 100;
        if (damage < 1) {
            damage = 1;
        }
        if (gBattle->auraOnPlayer != 0) {
            damage = damage * gBattle->auraRate / 100;
#ifdef REGION_USA
            BtlPop_Rate_Spawn(0);
#else
            BtlPop_Rate_Spawn(0, gBattle->auraRate);
#endif
        }
        if (BtlAbility_IsActive(0x4A)) {
            damage = damage + (s16)(damage * BtlAbility_GetValue(0x4A) / 100);
        }
        BtlMgr_AddTeamHp(0, damage);
        BtlPop_Num_Spawn(0, damage, &self->actor, 1);
        if (BtlPsy_Heal_CanCure(effect, &self->actor)) {
            BtlActor_ClearPeriodicEffect(&self->actor);
        }
        if (BtlPsy_Heal_CanCure(effect, gBattle->partner)) {
            BtlActor_ClearPeriodicEffect(gBattle->partner);
        }
        BtlPsyMgr_UseOnce(effect);
        if (gBattle->auraPasses == 0 || gBattle->auraOnPlayer != 0) {
            gBattle->auraPassRequest = 1;
        }
        func_ov003_0208f384(self, func_ov003_02090588);
        return;
    }
    self->timer++;
}

static s32 BtlPlayer00_Init(TaskPool* pool, Task* task, void* args) {
    BtlPlayer00* self = task->data;
    Battle*      global;

    MI_CpuSet(self, 0, sizeof(BtlPlayer00));
    BtlActor_Init(&self->actor, ACTOR_KIND_PLAYER);
    gBattle->player          = &self->actor;
    gBattle->psychCasting    = 0;
    self->actor.position.x   = gBattle->stages[0].width / 2;
    self->actor.position.y   = gBattle->stages[0].height / 2;
    self->actor.position.z   = 0;
    self->actor.radius       = 5;
    self->actor.height       = 0x28;
    self->actor.centerHeight = 0x18;
    self->actor.attack       = BtlMgr_GetAttack(0);
    self->actor.defense      = BtlMgr_GetDefense(0);
    if (BtlAbility_IsActiveForPlayer(1)) {
        self->actor.attack += (s16)BtlAbility_GetPlayerValue(1);
    }
    if (BtlAbility_IsActiveForPlayer(2)) {
        self->actor.defense += (s16)BtlAbility_GetPlayerValue(2);
    }
    self->comboState = 0;
    self->gaugeTimer = 0;
    self->guardTimer = 0;
    self->hurtTimer  = 0;
    BtlSprite_LoadFromTable(0, &self->sprite, &Iden_BtlPly00, data_ov003_020d79cc, 2, 0x3A, 0x64);
    BtlHit_LoadSpark(0, &self->shadow, 2);
    BtlSprite_LoadDirect(0, &self->target, &Iden_BtlMenu, 22, 24, 23, 0x3D, 0);
    BtlStage_SetCameraTarget(0, self->actor.position.x, self->actor.position.y, self->actor.position.z);
    BtlCollision_Add(&self->collider, 0, 0xC, 0x30);
    func_ov003_0208f384(self, func_ov003_0208fde0);
    return 1;
}

static s32 BtlPlayer00_Update(TaskPool* pool, Task* task, void* args) {
    BtlPlayer00* self = task->data;
    s32          flags;

    if (gBattle->flags & BATTLE_FLAG_ACTORS_FROZEN) {
        return 1;
    }
    switch (BtlActor_PopPendingCommand(&self->actor)) {
        case ACTOR_CMD_HIT:
            if (BtlAbility_IsActiveForPlayer(0x37)) {
                self->actor.zVelocity = -0x3800;
                func_ov003_0208f384(self, func_ov003_0208fff8);
            } else {
                func_ov003_0208f384(self, func_ov003_0208fe10);
            }
            break;
        case ACTOR_CMD_KNOCKDOWN:
            flags = self->actor.flags;
            if (!(flags & ACTOR_FLAG_NO_RECOVERY) && !(flags & ACTOR_FLAG_LAUNCHED) && BtlAbility_IsActiveForPlayer(0x36)) {
                self->actor.zVelocity = 0;
                func_ov003_0208f384(self, func_ov003_0208fe10);
            } else {
                func_ov003_0208f384(self, func_ov003_0208fff8);
            }
            break;
        case ACTOR_CMD_DEFEAT:
            func_ov003_0208f384(self, func_ov003_02090318);
            break;
        case ACTOR_CMD_LEVEL_UP:
            func_ov003_0208f384(self, func_ov003_0209040c);
            break;
    }
    if (self->update != NULL) {
        self->update(self);
    }
    BtlActor_UpdateEffects(0, &self->actor);
    BtlActor_UpdatePhysics(&self->actor);
    BtlPlayerUtil_UpdateRegen(0, &self->gaugeTimer);
    BtlPlayerUtil_UpdateAuraInvincibility(0);
    if (self->collider.hitLayers != 0) {
        BtlCollision_ApplyPush(&self->collider, &self->actor.position.x, &self->actor.position.y, &self->actor.position.z);
    }
    BtlStage_ClampToFloor(&self->actor.position.x, &self->actor.position.y, 0x8000, 0x8000);
    BtlCollision_SetPosition(&self->collider, self->actor.position.x, self->actor.position.y, self->actor.position.z);
    BtlSprite_Update(&self->sprite);
    BtlSprite_Update(&self->shadow);
    if (self->flags & 2) {
        BtlSprite_Update(&self->target);
    }
    if (self->guardTimer > 0) {
        self->guardTimer--;
    }
    if (self->hurtTimer > 0) {
        self->hurtTimer--;
    }
    return 1;
}

static s32 BtlPlayer00_Render(TaskPool* pool, Task* task, void* args) {
    BtlPlayer00* self = task->data;

    if (!(self->flags & 1)) {
        BtlActor_Render(&self->actor, &self->sprite);
        BtlHit_DrawSparkOnActor(&self->shadow, &self->actor);
    }
    if (self->flags & 2) {
        s32 x = BtlStage_ToScreenX(0, self->targetX);
        s32 y = BtlStage_ToScreenY(0, self->targetY, 0);

        BtlSprite_SetPosition(&self->target, x, y);
        BtlSprite_SetSortKey(&self->target, 0x7FFFFFFF - self->targetY);
        BtlSprite_Render(&self->target);
    }
    return 1;
}

static s32 BtlPlayer00_Release(TaskPool* pool, Task* task, void* args) {
    BtlPlayer00* self = task->data;

    BtlSprite_Release(&self->sprite);
    BtlSprite_Release(&self->shadow);
    BtlSprite_Release(&self->target);
    return 1;
}

static s32 BtlPlayer00_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlPlayer00_Init,
        .update     = BtlPlayer00_Update,
        .render     = BtlPlayer00_Render,
        .cleanup    = BtlPlayer00_Release,
    };

    if (BtlMgr_IsStageFrozen(stage)) {
        return 1;
    }
    return stages.iter[stage](pool, task, args);
}
