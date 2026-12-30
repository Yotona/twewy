#include "Battle/Enemy/Tasks/BtlEnmAura.h"
#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/Boss/Boss15.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BossExp1.h"
#include "Battle/Tasks/BtlAura.h"
#include "Battle/Tasks/BtlCutIn.h"
#include "Display.h"
#include "Engine/Color.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include "Engine/Math/Random.h"
#include "Engine/Resources/TexVram.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "Field/FieldRegion.h"
#include "FixedPoint.h"
#include "SpriteMgr.h"

typedef struct BtlEnmAura BtlEnmAura;
typedef void (*BtlEnmAuraStateFunc)(BtlEnmAura*);

struct BtlEnmAura {
    /* 0x000 */ BattleSprite        orb[2]; // [0] on the sub screen, [1] on the main screen
    /* 0x0C0 */ BattleList          freeParticles;
    /* 0x0C8 */ BattleList          liveParticles;
    /* 0x0D0 */ BtlAuraParticle     particles[16];
    /* 0x790 */ s16                 particleCooldown; // frames until the next particle
    /* 0x792 */ u16                 reserved792;
    /* 0x794 */ BtlEnmAuraStateFunc state;
    /* 0x798 */ s16                 timer;
    /* 0x79A */ s16                 phase;
    /* 0x79C */ s32                 holder; // 0 = the main-screen owner, 1 = the sub-screen owner
    /* 0x7A0 */ s32                 x;      // battle-space position: 0..192 px is the sub screen, 192..384 px the main
    /* 0x7A4 */ s32                 y;
    /* 0x7A8 */ Vec                 particlePosition;
    /* 0x7B4 */ s32                 scale; // 0x1000 = full size; the aura is gone at 20 or less
    /* 0x7B8 */ s16                 holdTimeLeft;
    /* 0x7BA */ u16                 reserved7BA;
};

static s32 btlEnmAura_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_btlEnmAura = {"Tsk_btlEnmAura", btlEnmAura_RunTask, sizeof(BtlEnmAura)};

const BinIdentifier Iden_BtlEnmAura = {3, "Apl_Mor/Grp_BtlEnmAura.bin"};

/// The animations of the aura orb: flying, held.
static const BattleSpriteAnim btlEnmAura_OrbAnims[2] = {
    {1, 3, 2, 0},
    {1, 3, 2, 2}
};

BtlEnmAuraState gBtlEnmAura;

static void btlEnmAura_StatePass(BtlEnmAura*);

/// Gives the owner holding the aura half again its attack power.
static void btlEnmAura_ApplyPower(void) {
    BattleEnemyParams* sub  = BtlEnmMgr_GetParams(&gBtlEnmAura.ownerSub->base);
    BattleEnemyParams* main = BtlEnmMgr_GetParams(&gBtlEnmAura.ownerMain->base);

    if (gBtlEnmAura.activeMain) {
        gBtlEnmAura.ownerSub->base.actor.baseArgs.powerPercent  = sub->powerPercent * 3 / 2;
        gBtlEnmAura.ownerMain->base.actor.baseArgs.powerPercent = main->powerPercent;
    } else if (gBtlEnmAura.activeSub) {
        gBtlEnmAura.ownerSub->base.actor.baseArgs.powerPercent  = sub->powerPercent;
        gBtlEnmAura.ownerMain->base.actor.baseArgs.powerPercent = main->powerPercent * 3 / 2;
    } else {
        gBtlEnmAura.ownerSub->base.actor.baseArgs.powerPercent  = sub->powerPercent;
        gBtlEnmAura.ownerMain->base.actor.baseArgs.powerPercent = main->powerPercent;
    }
}

static void btlEnmAura_SetState(BtlEnmAura* self, BtlEnmAuraStateFunc state) {
    self->state = state;
    self->phase = 0;
    self->timer = 0;
}

/// Moves `*value` a third of `1 / frames` of the way to `target`.
static void btlEnmAura_EaseTo(s32* value, s32 target, u16 frames) {
    frames *= 3;
    s32 delta = target - *value;
    if (frames < 1) {
        frames = 1;
    }
    *value += delta / frames;
}

/// Plays a random catch line of the owner that caught the aura.
static void btlEnmAura_PlayCatchVoice(BattleNoiseActor* owner) {
    switch ((u32)(owner->base.group - 55)) {
        case 0:
        case 1:
            if (owner->base.spriteIndex < 2) {
                if (RNG_Next(2)) {
                    BtlSe_PlayAtMainX(SEIDX_KARIYA_BTL_OTHER01, gBtlEnmAura.ownerMain->base.actor.position.x);
                } else {
                    BtlSe_PlayAtMainX(SEIDX_KARIYA_BTL_OTHER02, gBtlEnmAura.ownerMain->base.actor.position.x);
                }
            }
            break;
        case 2:
        case 3:
            if (owner->base.spriteIndex < 2) {
                if (RNG_Next(2)) {
                    BtlSe_PlayAtSubX(SEIDX_YASHIRO_BTL_OTHER01, gBtlEnmAura.ownerSub->base.actor.position.x);
                } else {
                    BtlSe_PlayAtSubX(SEIDX_YASHIRO_BTL_OTHER02, gBtlEnmAura.ownerSub->base.actor.position.x);
                }
            }
            break;
        default:
            break;
    }
}

/// Spawns a trail particle (`trail` = TRUE) or a glint around the held aura, on the screen the aura is on.
// Nonmatching: regalloc, fewer saved registers
static void btlEnmAura_EmitParticle(BtlEnmAura* self, BOOL trail) {
    BtlAuraParticle* particle;
    s32              engine, palette, x, y, sortKey;
    s16              anim;

    if (self->particleCooldown > 0) {
        self->particleCooldown--;
        return;
    }
    particle = BtlList_GetHead(&self->freeParticles);
    if (particle == NULL) {
        return;
    }
    if (self->y >= I2F(192) || gBtlEnmAura.activeSub) {
        if (self->y <= I2F(192)) {
            return;
        }
        if (gBtlEnmAura.activeMain) {
            return;
        }
    }
    if (trail != FALSE && trail == TRUE) {
        anim = RNG_Next(5);
        if (self->y < I2F(192)) {
            engine  = DISPLAY_SUB;
            palette = 8;
            x       = self->x + I2F(RNG_Next(17) - 8);
            y       = self->y;
        } else {
            engine  = DISPLAY_MAIN;
            palette = 7;
            x       = self->x + I2F(RNG_Next(17) - 8);
            y       = self->y - I2F(192);
        }
        self->particleCooldown = 2;
    } else {
        anim = RNG_Next(2) + 5;
        if (self->y < I2F(192)) {
            s32 dx                   = RNG_Next(25) - 12;
            s32 dy                   = RNG_Next(49) - 16;
            engine                   = DISPLAY_SUB;
            palette                  = 8;
            self->particlePosition.x = gBtlEnmAura.ownerSub->base.actor.position.x + I2F(dx);
            x                        = self->x + I2F(dx);
            y                        = self->y + I2F(dy);
            self->particlePosition.y = gBtlEnmAura.ownerSub->base.actor.position.y;
            self->particlePosition.z = gBtlEnmAura.ownerSub->base.actor.position.z + I2F(dy) - I2F(32);
        } else {
            s32 dx                   = RNG_Next(25) - 12;
            s32 dy                   = RNG_Next(49) - 16;
            engine                   = DISPLAY_MAIN;
            palette                  = 7;
            self->particlePosition.x = gBtlEnmAura.ownerMain->base.actor.position.x + I2F(dx);
            x                        = self->x + I2F(dx);
            self->particlePosition.y = gBtlEnmAura.ownerMain->base.actor.position.y;
            y                        = self->y + I2F(dy) - I2F(192);
            self->particlePosition.z = gBtlEnmAura.ownerMain->base.actor.position.z + I2F(dy) - I2F(32);
        }
        self->particleCooldown = 4;
    }
    BattleNoiseActor* owner = engine ? gBtlEnmAura.ownerSub : gBtlEnmAura.ownerMain;
    sortKey                 = 0x80000000 - owner->base.actor.position.y;
    BtlSprite_LoadDirect(engine, &particle->sprite, &Iden_BtlEnmAura, 4, 6, 5, palette, (u16)anim);
    BtlSprite_SetAnim(&particle->sprite, (u16)anim, 1);
    BtlSprite_SetPosition(&particle->sprite, F2Ix(x), F2Ix(y));
    BtlSprite_SetSortKey(&particle->sprite, sortKey);
    BtlList_Remove(&self->freeParticles, &particle->node);
    BtlList_Append(&self->liveParticles, &particle->node, particle);
}

static void btlEnmAura_FreeParticle(BtlEnmAura* self, BtlAuraParticle* particle) {
    if (particle) {
        BtlSprite_Release(&particle->sprite);
        BtlList_Remove(&self->liveParticles, &particle->node);
        BtlList_Append(&self->freeParticles, &particle->node, particle);
    }
}

static void btlEnmAura_InitParticles(BtlEnmAura* self) {
    BtlList_Init(&self->freeParticles);
    BtlList_Init(&self->liveParticles);
    self->particleCooldown = 0;
    for (s32 i = 0; i < 16; i++) {
        BtlAuraParticle* particle = &self->particles[i];
        BtlSprite_Init(&particle->sprite);
        BtlList_Append(&self->freeParticles, &particle->node, particle);
    }
}

/// Animates the live particles and frees the finished ones.
static void btlEnmAura_UpdateParticles(BtlEnmAura* self) {
    BtlAuraParticle* particle = BtlList_GetHead(&self->liveParticles);

    while (particle) {
        if (SpriteMgr_IsAnimationFinished(&particle->sprite.sprite)) {
            BtlAuraParticle* next = BtlList_GetNext(&particle->node);
            btlEnmAura_FreeParticle(self, particle);
            particle = next;
        } else {
            BtlSprite_Update(&particle->sprite);
            particle = BtlList_GetNext(&particle->node);
        }
    }
}

/// Draws the live particles, depth-sorted against the owner of their screen.
static void btlEnmAura_RenderParticles(BtlEnmAura* self) {
    BtlAuraParticle* particle = BtlList_GetHead(&self->liveParticles);

    while (particle) {
        if (particle->sprite.sprite.bits_0_1 == DISPLAY_SUB) {
            BtlSprite_SetSortKey(&particle->sprite, 0x80000000 - gBtlEnmAura.ownerSub->base.actor.position.y);
        } else {
            BtlSprite_SetSortKey(&particle->sprite, 0x80000000 - gBtlEnmAura.ownerMain->base.actor.position.y);
        }
        BtlSprite_Render(&particle->sprite);
        particle = BtlList_GetNext(&particle->node);
    }
}

static void btlEnmAura_ReleaseParticles(BtlEnmAura* self) {
    for (s32 i = 0; i < 16; i++) {
        if (Sprite_HasAnimation(&self->particles[i].sprite.sprite)) {
            BtlSprite_Release(&self->particles[i].sprite);
        }
    }
}

/// Puts the aura over the owner that holds it.
static void btlEnmAura_MoveToHolder(BtlEnmAura* self, s32 holder) {
    if (holder == 1) {
        self->x = I2F(gBtlEnmAura.ownerSub->base.actor.screenX);
        self->y = I2F(gBtlEnmAura.ownerSub->base.actor.screenY - 32);
    } else {
        self->x = I2F(gBtlEnmAura.ownerMain->base.actor.screenX);
        self->y = I2F(gBtlEnmAura.ownerMain->base.actor.screenY + 160);
    }
}

/// Brings the aura back to full size with 20 seconds of hold time, unless it is already full.
static void btlEnmAura_StartHoldTime(BtlEnmAura* self) {
    if (self->scale < FX32_ONE) {
        self->scale        = FX32_ONE;
        self->holdTimeLeft = 1200;
    }
}

/// Shrinks the aura over its hold time; once it runs out the aura is gone and the pass chain resets.
static void btlEnmAura_TickHoldTime(BtlEnmAura* self) {
    if (self->holdTimeLeft > 0) {
        btlEnmAura_EaseTo(&self->scale, 0, (u16)self->holdTimeLeft);
        self->holdTimeLeft--;
    } else {
        self->scale            = 0;
        self->holdTimeLeft     = 0;
        gBtlEnmAura.passCount  = 0;
        gBtlEnmAura.scale      = 100;
        gBtlEnmAura.activeSub  = 0;
        gBtlEnmAura.activeMain = 0;
    }
}

/// Holds the aura over its owner and starts a pass when one is requested.
static void btlEnmAura_StateHold(BtlEnmAura* self) {
    switch (gBtlEnmAura.request) {
        case 1:
            gBtlEnmAura.request = 0;
            btlEnmAura_MoveToHolder(self, 0);
            if (self->scale <= 0) {
                BtlSe_PlayAtMainX(SEIDX_SE_GREEN_LIGHT02, self->x);
            }
            if (self->scale > 0 && self->holder) {
                return;
            }
            self->holder          = 1;
            gBtlEnmAura.activeSub = 0;
            if (gBtlEnmAura.passCount) {
                gBtlEnmAura.scale -= 5;
                if (gBtlEnmAura.scale > 10) {
                    gBtlEnmAura.scale = 10;
                }
            } else {
                gBtlEnmAura.scale = 50;
            }
            gBtlEnmAura.passCooldown = (gBtlEnmAura.passCount + 7) * 60;
            if (gBtlEnmAura.passCooldown > 900) {
                gBtlEnmAura.passCooldown = 900;
            }
            gBtlEnmAura.passCount++;
            if (gBtlEnmAura.passCount % 5 == 0 && func_ov024_020f10d8(gBtlEnmAura.ownerMain)) {
                if ((gBattle->flags & BATTLE_FLAG_SPECIAL_LOCKED) == 0) {
                    gBattle->flags |= BATTLE_FLAG_SPECIAL_LOCKED;
                    gBattle->flags |= BATTLE_FLAG_NO_PAUSE;
                    BattleActor* partner = gBattle->partner;
                    partner->flags &= ~ACTOR_FLAG_GUARDING;
                    BtlActSp00_SpawnKariyaYashiro(&gBattle->specialPool);
                }
            }
            btlEnmAura_StartHoldTime(self);
            btlEnmAura_SetState(self, btlEnmAura_StatePass);
            return;
        case 2:
            gBtlEnmAura.request = 0;
            btlEnmAura_MoveToHolder(self, 1);
            if (self->scale <= 0) {
                BtlSe_PlayAtSubX(SEIDX_SE_GREEN_LIGHT02, self->x);
            }
            if (self->scale > 0 && self->holder != 1) {
                return;
            }
            self->holder           = 0;
            gBtlEnmAura.activeMain = 0;
            if (gBtlEnmAura.passCount) {
                gBtlEnmAura.scale -= 5;
                if (gBtlEnmAura.scale > 10) {
                    gBtlEnmAura.scale = 10;
                }
            } else {
                gBtlEnmAura.scale = 50;
            }
            gBtlEnmAura.passCooldown = (gBtlEnmAura.passCount + 7) * 60;
            if (gBtlEnmAura.passCooldown > 900) {
                gBtlEnmAura.passCooldown = 900;
            }
            gBtlEnmAura.passCount++;
            if (gBtlEnmAura.passCount % 5 == 0 && func_ov024_020f10d8(gBtlEnmAura.ownerMain)) {
                if ((gBattle->flags & BATTLE_FLAG_SPECIAL_LOCKED) == 0) {
                    gBattle->flags |= BATTLE_FLAG_SPECIAL_LOCKED;
                    gBattle->flags |= BATTLE_FLAG_NO_PAUSE;
                    BattleActor* partner = gBattle->partner;
                    partner->flags &= ~ACTOR_FLAG_GUARDING;
                    BtlActSp00_SpawnKariyaYashiro(&gBattle->specialPool);
                }
            }
            btlEnmAura_StartHoldTime(self);
            btlEnmAura_SetState(self, btlEnmAura_StatePass);
            return;
        case 3:
            gBtlEnmAura.request = 0;
            if (self->scale > 0 && self->holder == 0) {
                btlEnmAura_StartHoldTime(self);
            }
            btlEnmAura_MoveToHolder(self, self->holder);
            return;
        case 4:
            gBtlEnmAura.request = 0;
            if (self->scale > 0 && self->holder == 1) {
                btlEnmAura_StartHoldTime(self);
            }
            btlEnmAura_MoveToHolder(self, self->holder);
            return;
        default:
        case 0:
            btlEnmAura_TickHoldTime(self);
            btlEnmAura_MoveToHolder(self, self->holder);
            if (self->scale > 20) {
                btlEnmAura_EmitParticle(self, FALSE);
            }
            return;
    }
}

/// Flies the aura to its new holder over 90 frames, then spawns the catch burst and powers up the other owner.
// Nonmatching: regswap, instruction reordering
static void btlEnmAura_StatePass(BtlEnmAura* self) {
    s16 screenX;
    s32 screenY;

    if (self->holder == 1) {
        screenX = gBtlEnmAura.ownerSub->base.actor.screenX;
        screenY = gBtlEnmAura.ownerSub->base.actor.screenY - 32;
    } else {
        screenX = gBtlEnmAura.ownerMain->base.actor.screenX;
        screenY = gBtlEnmAura.ownerMain->base.actor.screenY + 160;
    }
    s32 x = I2F(screenX);
    s32 y = I2F(screenY);
    switch (self->phase) {
        case 0:
            if (self->timer == 0) {
                self->timer = 90;
                BtlSprite_SetAnimFromTable(&self->orb[0], 0, 0);
                BtlSprite_SetAnimFromTable(&self->orb[1], 0, 0);
                self->particleCooldown = 2;
            }
            if (self->timer > 0) {
                func_020265d4(&self->x, x, (u16)self->timer);
                func_020265d4(&self->y, y, (u16)self->timer);
                self->timer--;
            }
            btlEnmAura_EmitParticle(self, TRUE);
            if (self->timer <= 0) {
                self->phase++;
                self->timer = 0;
            }
            break;
        case 1:
            if (self->timer == 0) {
                self->timer++;
                BtlEnmAuraSub_Spawn(x, y);
            }
            if (self->holder == 1) {
                gBtlEnmAura.activeMain = 1;
                btlEnmAura_PlayCatchVoice(gBtlEnmAura.ownerSub);
            } else {
                gBtlEnmAura.activeSub = 1;
                btlEnmAura_PlayCatchVoice(gBtlEnmAura.ownerMain);
            }
            btlEnmAura_ApplyPower();
            self->x = x;
            self->y = y;
            BtlSprite_SetAnimFromTable(&self->orb[0], 1, 0);
            BtlSprite_SetAnimFromTable(&self->orb[1], 1, 0);
            btlEnmAura_SetState(self, btlEnmAura_StateHold);
            break;
    }
}

static s32 btlEnmAura_Init(TaskPool* pool, Task* task, void* args) {
    BtlEnmAura* self = task->data;

    self->x                = 0;
    self->y                = 0;
    self->scale            = 0;
    self->holdTimeLeft     = 0;
    self->holder           = 1;
    gBtlEnmAura.scale      = 100;
    gBtlEnmAura.passCount  = 0;
    gBtlEnmAura.activeMain = 0;
    gBtlEnmAura.activeSub  = 0;
    BtlSprite_LoadFromTable(DISPLAY_SUB, &self->orb[0], &Iden_BtlEnmAura, btlEnmAura_OrbAnims, 0, 8, 64);
    BtlSprite_LoadFromTable(DISPLAY_MAIN, &self->orb[1], &Iden_BtlEnmAura, btlEnmAura_OrbAnims, 0, 7, 64);
    BtlSprite_SetAnimFromTable(&self->orb[0], 1, 0);
    BtlSprite_SetAnimFromTable(&self->orb[1], 1, 0);
    btlEnmAura_InitParticles(self);
    btlEnmAura_SetState(self, btlEnmAura_StateHold);
    return 1;
}

static s32 btlEnmAura_Update(TaskPool* pool, Task* task, void* args) {
    BtlEnmAura* self = task->data;

    if (BossExp1_IsRunning()) {
        return 0;
    }
    if (BtlEnmMgr_IsSpecialActive()) {
        return 1;
    }
    if (self->state) {
        self->state(self);
    }
    if (gBtlEnmAura.passCooldown > 0) {
        gBtlEnmAura.passCooldown--;
    }
    BtlSprite_Update(&self->orb[0]);
    BtlSprite_Update(&self->orb[1]);
    btlEnmAura_UpdateParticles(self);
    return 1;
}

static s32 btlEnmAura_Render(TaskPool* pool, Task* task, void* args) {
    BtlEnmAura* self = task->data;

    if (BtlEnmMgr_IsSpecialActive()) {
        return 1;
    }
    s32 scale = self->scale;
    if (scale > 20) {
        if (self->y < I2F(216) && gBtlEnmAura.activeSub == 0) {
            BattleNoiseActor* owner = gBtlEnmAura.ownerSub;
            BtlSprite_SetAffineTransform(&self->orb[0], 0, scale, scale, 1);
            BtlSprite_SetPosition(&self->orb[0], F2Ix(self->x), F2Ix(self->y));
            BtlSprite_SetSortKey(&self->orb[0], 0x80000001 - owner->base.actor.position.y);
            BtlSprite_Render(&self->orb[0]);
        }
        if (self->y > I2F(168) && gBtlEnmAura.activeMain == 0) {
            s32               scale = self->scale;
            BattleNoiseActor* owner = gBtlEnmAura.ownerMain;
            BtlSprite_SetAffineTransform(&self->orb[1], 0, scale, scale, 1);
            BtlSprite_SetPosition(&self->orb[1], F2Ix(self->x), (s16)(F2I(self->y) - 192));
            BtlSprite_SetSortKey(&self->orb[1], 0x80000001 - owner->base.actor.position.y);
            BtlSprite_Render(&self->orb[1]);
        }
    }
    btlEnmAura_RenderParticles(self);
    return 1;
}

static s32 btlEnmAura_Release(TaskPool* pool, Task* task, void* args) {
    BtlEnmAura* self = task->data;

    BtlSprite_Release(&self->orb[0]);
    BtlSprite_Release(&self->orb[1]);
    btlEnmAura_ReleaseParticles(self);
    return 1;
}

static s32 btlEnmAura_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = btlEnmAura_Init,
        .update     = btlEnmAura_Update,
        .render     = btlEnmAura_Render,
        .cleanup    = btlEnmAura_Release,
    };

    return stages.iter[stage](pool, task, args);
}

/// Makes the owner on the main screen and its partner on the sub screen the aura's two owners.
static void btlEnmAura_SetOwners(BattleNoiseActor* owner) {
    if (BtlEnmMgr_IsSubScreen(&owner->base.sprite)) {
        gBtlEnmAura.ownerMain = (BattleNoiseActor*)owner->base.partner;
        gBtlEnmAura.ownerSub  = owner;
    } else {
        gBtlEnmAura.ownerMain = owner;
        gBtlEnmAura.ownerSub  = (BattleNoiseActor*)owner->base.partner;
    }
}

void btlEnmAura_Spawn(BattleNoiseActor* owner) {
    btlEnmAura_SetOwners(owner);
    EasyTask_CreateTask(BtlEnmMgr_GetActorPool(&owner->base), &Tsk_btlEnmAura, NULL, 0, NULL, NULL);
}
