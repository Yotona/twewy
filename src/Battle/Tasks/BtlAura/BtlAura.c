#include "Battle/Tasks/BtlAura.h"
#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "Engine/Resources/TexVram.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "FixedPoint.h"
#include "Save/Stats.h"
#include "SpriteMgr.h"

struct BtlAura;

typedef void (*BtlAuraState)(struct BtlAura*);

/// What `BtlAura_EmitParticle` spawns.
enum {
    BTL_AURA_PARTICLE_GLINT = 0, // glints around the held aura
    BTL_AURA_PARTICLE_TRAIL = 1, // the trail behind the aura in flight
};

typedef struct BtlAura {
    /* 0x000 */ BattleSprite    orb[2]; // the aura itself, [0] on the sub screen (partner), [1] on the main screen (player)
    /* 0x0C0 */ BattleList      freeParticles;
    /* 0x0C8 */ BattleList      liveParticles;
    /* 0x0D0 */ BtlAuraParticle particles[16];
    /* 0x790 */ s16             particleCooldown; // frames until the next particle
    /* 0x792 */ s16             reserved792;
    /* 0x794 */ s32             inFlight;         // the aura is flying between the screens
    /* 0x798 */ BtlAuraState    state;
    /* 0x79C */ s16             timer;
    /* 0x79E */ s16             phase;
    /* 0x7A0 */ s32             holder;   // 0 = the player, 1 = the partner; while in flight, the one it flies to
    /* 0x7A4 */ s32             x;        // battle-space position: 0..192 px is the sub screen, 192..384 px the main screen
    /* 0x7A8 */ s32             y;
    /* 0x7AC */ s32             scale;    // 0x1000 = full size; shrinks while held, the aura is gone at 20 or less
    /* 0x7B0 */ s16             baseRate; // `Battle::auraRate` the current hold started from, percent
    /* 0x7B2 */ s16             holdDuration; // frames the holder may keep the aura
    /* 0x7B4 */ s16             holdTimeLeft;
    /* 0x7B6 */ s16             reserved7B6;
} BtlAura; // Size: 0x7B8

static s32 BtlAura_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlAura = {"Tsk_BtlAura", BtlAura_RunTask, sizeof(BtlAura)};

static void BtlAura_StatePass(BtlAura* self);

/// The animations of the aura orb: flying, held.
static const BattleSpriteAnim BtlAura_OrbAnims[2];

static void BtlAura_SetState(BtlAura* self, BtlAuraState state) {
    self->state = state;
    self->phase = 0;
    self->timer = 0;
}

/// Moves `*value` a third of `1 / frames` of the way to `target`.
// Nonmatching: regswap
static void BtlAura_EaseTo(s32* value, s32 target, u16 frames) {
    u16 count = frames * 3;
    s32 diff  = target - *value;

    if (count < 1) {
        count = 1;
    }
    *value = *value + diff / count;
}

/// The player's voice on catching the aura; a different line once the rate is maxed out.
static void BtlAura_PlayPlayerCatchVoice(void) {
    if (gBattle->auraRate < 500) {
        BtlSe_PlayAtMainX(SEIDX_NEKU_BTL_CAT01, gBattle->player->position.x);
    } else {
        BtlSe_PlayAtMainX(SEIDX_NEKU_BTL_CAT02, gBattle->player->position.x);
    }
}

/// The partner's voice on catching the aura; a different line once the rate is maxed out.
static void BtlAura_PlayPartnerCatchVoice(void) {
    if (gBattle->auraRate < 500) {
        switch (gBattle->partnerId) {
            case PARTNER_SHIKI:
                BtlSe_PlayAtSubX(SEIDX_SHIKI_BTL_CAT01, gBattle->partner->position.x);
                break;
            case PARTNER_JOSHUA:
                BtlSe_PlayAtSubX(SEIDX_YOSHUA_BTL_CAT01, gBattle->partner->position.x);
                break;
            case PARTNER_BEAT:
                BtlSe_PlayAtSubX(SEIDX_BIITO_BTL_CAT01, gBattle->partner->position.x);
                break;
        }
    } else {
        switch (gBattle->partnerId) {
            case PARTNER_SHIKI:
                BtlSe_PlayAtSubX(SEIDX_SHIKI_BTL_CAT02, gBattle->partner->position.x);
                break;
            case PARTNER_JOSHUA:
                BtlSe_PlayAtSubX(SEIDX_YOSHUA_BTL_CAT02, gBattle->partner->position.x);
                break;
            case PARTNER_BEAT:
                BtlSe_PlayAtSubX(SEIDX_BIITO_BTL_CAT02, gBattle->partner->position.x);
                break;
        }
    }
}

/// Counts a pass and sets the rate the next hold starts from: the current rate when the chain goes on, else 200%
/// plus the bonus of ability 57.
static void BtlAura_InitBaseRate(s16* baseRate) {
    if (gBattle->auraPasses) {
        *baseRate = gBattle->auraRate;
    } else if (BtlAbility_IsActive(57) == 0) {
        *baseRate = 200;
    } else {
        *baseRate = BtlAbility_GetValue(57) + 200;
    }
    BtlMgr_CountAuraPass();
}

/// Sets the battle's aura rate from how long the aura has been held: passing it on quickly raises the rate by up to
/// 50 points, keeping it lowers it by 100; the result stays within 200..500%.
static void BtlAura_UpdateRate(BtlAura* self) {
    s32 elapsed = self->holdDuration - self->holdTimeLeft;

    if (elapsed <= self->holdDuration * 2 / 100) {
        gBattle->auraRate = self->baseRate + 50;
    } else if (elapsed <= self->holdDuration * 8 / 100) {
        gBattle->auraRate = self->baseRate + 20;
    } else if (elapsed <= self->holdDuration * 30 / 100) {
        gBattle->auraRate = self->baseRate + 10;
    } else {
        gBattle->auraRate = self->baseRate - 100;
    }
    if (gBattle->auraRate > 500) {
        gBattle->auraRate = 500;
    }
    if (gBattle->auraRate < 200) {
        gBattle->auraRate = 200;
    }
}

/// Spawns a trail or glint particle at the aura, once the cooldown has run out.
// Nonmatching: regswap
static void BtlAura_EmitParticle(BtlAura* self, s32 kind) {
    if (self->particleCooldown > 0) {
        self->particleCooldown--;
        return;
    }

    s32 engine;
    s32 palette;
    s32 x;
    s32 y;
    s16 anim;

    BtlAuraParticle* particle = BtlList_GetHead(&self->freeParticles);
    if (particle) {
        switch (kind) {
            case BTL_AURA_PARTICLE_TRAIL:
                anim = RNG_Next(5);
                if (self->y < I2F(192)) {
                    engine  = 1;
                    palette = 64;
                    x       = self->x + (I2F(RNG_Next(17) - 8));
                    y       = self->y;
                } else {
                    engine  = 0;
                    palette = 62;
                    x       = self->x + (I2F(RNG_Next(17) - 8));
                    y       = self->y - I2F(192);
                }
                self->particleCooldown = 2;
                break;

            case BTL_AURA_PARTICLE_GLINT:
            default:
                anim = RNG_Next(2) + 5;
                if (self->holder == 1 && self->y < I2F(192)) {
                    engine  = 1;
                    palette = 64;
                    x       = self->x + (I2F(RNG_Next(25) - 12));
                    y       = self->y + (I2F(RNG_Next(49) - 16));
                }
                if (self->holder == 0 && self->y > I2F(192)) {
                    engine  = 0;
                    palette = 62;
                    x       = self->x + (I2F(RNG_Next(25) - 12));
                    y       = self->y + (I2F(RNG_Next(49) - 16)) - I2F(192);
                }
                self->particleCooldown = 4;
                break;
        }

        s32 sortKey;
        if (engine == 0) {
            sortKey = 0x80000000 - gBattle->player->position.y;
        } else {
            sortKey = 0x80000000 - gBattle->partner->position.y;
        }
        BtlSprite_LoadDirectNoProto(engine, &particle->sprite, &Iden_BtlMenu, 19, 21, 20, palette, (u16)anim);
        BtlSprite_SetAnim(&particle->sprite, anim, 1);
        BtlSprite_SetPosition(&particle->sprite, F2Ix(x), F2Ix(y));
        BtlSprite_SetSortKey(&particle->sprite, sortKey);
        BtlList_Remove(&self->freeParticles, &particle->node);
        BtlList_Append(&self->liveParticles, &particle->node, particle);
    }
}

/// Returns a finished particle to the free list.
static void BtlAura_FreeParticle(BtlAura* self, BtlAuraParticle* particle) {
    if (particle) {
        BtlSprite_Release(&particle->sprite);
        BtlList_Remove(&self->liveParticles, &particle->node);
        BtlList_Append(&self->freeParticles, &particle->node, particle);
    }
}

/// Puts every particle on the free list.
static void BtlAura_InitParticles(BtlAura* self) {
    BtlList_Init(&self->freeParticles);
    BtlList_Init(&self->liveParticles);
    self->particleCooldown = 0;

    for (s32 i = 0; i < 16; i++) {
        BtlAuraParticle* particle = &self->particles[i];

        BtlSprite_Init(&particle->sprite);
        BtlList_Append(&self->freeParticles, &particle->node, particle);
    }
}

/// Advances the live particles and frees the finished ones.
static void BtlAura_UpdateParticles(BtlAura* self) {
    BtlAuraParticle* particle = BtlList_GetHead(&self->liveParticles);

    while (particle) {
        if (SpriteMgr_IsAnimationFinished(&particle->sprite.sprite)) {
            BtlAuraParticle* next = BtlList_GetNext(&particle->node);
            BtlAura_FreeParticle(self, particle);
            particle = next;
        } else {
            BtlSprite_Update(&particle->sprite);
            particle = BtlList_GetNext(&particle->node);
        }
    }
}

/// Draws the live particles, depth-sorted against the character of their screen.
static void BtlAura_RenderParticles(BtlAura* self) {
    BtlAuraParticle* particle = BtlList_GetHead(&self->liveParticles);

    while (particle) {
        if (particle->sprite.sprite.bits_0_1 == 1) {
            BtlSprite_SetSortKey(&particle->sprite, 0x80000000 - gBattle->partner->position.y);
        } else {
            BtlSprite_SetSortKey(&particle->sprite, 0x80000000 - gBattle->player->position.y);
        }
        BtlSprite_Render(&particle->sprite);
        particle = BtlList_GetNext(&particle->node);
    }
}

/// Releases the particles that are still loaded.
static void BtlAura_ReleaseParticles(BtlAura* self) {
    for (s32 i = 0; i < 16; i++) {
        if (Sprite_HasAnimation(&self->particles[i].sprite.sprite)) {
            BtlSprite_Release(&self->particles[i].sprite);
        }
    }
}

/// Puts the aura on `holder`: over the partner's head, or the player's.
static void BtlAura_MoveToHolder(BtlAura* self, s32 holder) {
    if (holder == 1) {
        self->x = I2F(gBattle->partner->screenX);
        self->y = I2F(gBattle->partner->screenY - 32);
    } else {
        self->x = I2F(gBattle->player->screenX);
        self->y = I2F(gBattle->player->screenY + 160);
    }
}

/// Grows the aura back to full size and starts its hold time: 1.8 frames per point of the partner's sync rate,
/// 30 frames less for every further pass in the chain but at least 120, plus the holder's ability 58 bonus.
static void BtlAura_StartHoldTime(BtlAura* self) {
    if (self->scale < FX32_ONE) {
        self->scale        = FX32_ONE;
        self->holdDuration = gBattle->partnerSync * 1800 / 1000;
        self->holdDuration -= (s16)((gBattle->auraPasses - 1) * 30);
        if (self->holdDuration < 120) {
            self->holdDuration = 120;
        }
        if (self->holder == 0 && BtlAbility_IsActiveForPlayer(58)) {
            self->holdDuration += BtlAbility_GetPlayerValue(58);
        }
        if (self->holder == 1 && BtlAbility_IsActiveForPartner(58)) {
            self->holdDuration += BtlAbility_GetPartnerValue(58);
        }
        self->holdTimeLeft = self->holdDuration;
    }
}

/// Shrinks the held aura; once the hold time is up, the aura is gone and the chain ends.
static void BtlAura_TickHoldTime(BtlAura* self) {
    if (self->holdTimeLeft > 0) {
        BtlAura_EaseTo(&self->scale, 0, self->holdTimeLeft);
        self->holdTimeLeft--;
    } else {
        self->scale            = 0;
        self->holdTimeLeft     = 0;
        gBattle->auraPasses    = 0;
        gBattle->auraRate      = 100;
        gBattle->auraOnPlayer  = 0;
        gBattle->auraOnPartner = 0;
    }
}

/// The aura is held (or gone): passes it on when a finisher asks for it, else keeps it on the holder.
static void BtlAura_StateHold(BtlAura* self) {
    switch (gBattle->auraPassRequest) {
        case 1:
            gBattle->auraPassRequest = 0;
            BtlAura_MoveToHolder(self, 0);
            if (self->scale <= 0) {
                BtlSe_PlayAtMainX(SEIDX_SE_GREEN_LIGHT02, self->x);
            }
            if (self->scale <= 0 || self->holder == 0) {
                self->holder          = 1;
                gBattle->auraOnPlayer = 0;
                BtlAura_InitBaseRate(&self->baseRate);
                BtlAura_StartHoldTime(self);
                BtlAura_SetState(self, BtlAura_StatePass);
            }
            break;

        case 2:
            gBattle->auraPassRequest = 0;
            BtlAura_MoveToHolder(self, 1);
            if (self->scale <= 0) {
                BtlSe_PlayAtSubX(SEIDX_SE_GREEN_LIGHT02, self->x);
            }
            if (self->scale <= 0 || self->holder == 1) {
                self->holder           = 0;
                gBattle->auraOnPartner = 0;
                BtlAura_InitBaseRate(&self->baseRate);
                BtlAura_StartHoldTime(self);
                BtlAura_SetState(self, BtlAura_StatePass);
            }
            break;

        default:
            BtlAura_UpdateRate(self);
            BtlAura_TickHoldTime(self);
            BtlAura_MoveToHolder(self, self->holder);
            if (self->scale > 20) {
                BtlAura_EmitParticle(self, BTL_AURA_PARTICLE_GLINT);
            }
            break;
    }
}

/// The aura flies to the new holder (90 frames, less with ability 59), then bursts there and is caught.
static void BtlAura_StatePass(BtlAura* self) {
    s32 x;
    s32 y;

    if (self->holder == 1) {
        BattleActor* actor = gBattle->partner;

        x = I2F(actor->screenX);
        y = I2F(actor->screenY - 32);
    } else {
        BattleActor* actor = gBattle->player;

        x = I2F(actor->screenX);
        y = I2F(actor->screenY + 160);
    }

    switch (self->phase) {
        case 0:
            if (self->timer == 0) {
                self->inFlight = 1;
                self->timer    = 90;
                if (BtlAbility_IsActive(59)) {
                    self->timer -= (s16)BtlAbility_GetValue(59);
                }
                BtlSprite_SetAnimFromTable(&self->orb[0], 0, 0);
                BtlSprite_SetAnimFromTable(&self->orb[1], 0, 0);
                self->particleCooldown = 2;
            }
            if (self->timer > 0) {
                func_020265d4(&self->x, x, (u16)self->timer);
                func_020265d4(&self->y, y, self->timer);
                self->timer--;
            }
            BtlAura_EmitParticle(self, BTL_AURA_PARTICLE_TRAIL);
            if (self->timer <= 0) {
                self->phase++;
                self->timer = 0;
            }
            break;

        case 1:
            if (self->timer == 0) {
                self->timer++;
                BtlAuraSub_CreateTask(x, y);
            }
            if (self->holder == 1) {
                gBattle->auraOnPartner = 1;
                BtlAura_PlayPartnerCatchVoice();
            } else {
                gBattle->auraOnPlayer = 1;
                BtlAura_PlayPlayerCatchVoice();
            }
            self->x = x;
            self->y = y;
            BtlSprite_SetAnimFromTable(&self->orb[0], 1, 0);
            BtlSprite_SetAnimFromTable(&self->orb[1], 1, 0);
            self->inFlight = 0;
            BtlAura_SetState(self, BtlAura_StateHold);
            break;
    }
}

static s32 BtlAura_Init(TaskPool* pool, Task* task, void* args) {
    BtlAura* self = task->data;

    self->x                = 0;
    self->y                = 0;
    self->scale            = 0;
    self->holdTimeLeft     = 0;
    self->holder           = 1;
    gBattle->auraRate      = 100;
    gBattle->auraPasses    = 0;
    gBattle->auraOnPartner = 0;
    gBattle->auraOnPlayer  = 0;
    BtlSprite_LoadFromTable(1, &self->orb[0], &Iden_BtlMenu, BtlAura_OrbAnims, 0, 64, 64);
    BtlSprite_LoadFromTable(0, &self->orb[1], &Iden_BtlMenu, BtlAura_OrbAnims, 0, 62, 64);
    BtlSprite_SetAnimFromTable(&self->orb[0], 1, 0);
    BtlSprite_SetAnimFromTable(&self->orb[1], 1, 0);
    BtlAura_InitParticles(self);
    self->inFlight = 0;
    BtlAura_SetState(self, BtlAura_StateHold);
    return 1;
}

static s32 BtlAura_Update(TaskPool* pool, Task* task, void* args) {
    BtlAura* self = task->data;

    if (gBattle->flags & BATTLE_FLAG_ACTORS_FROZEN) {
        return 1;
    }
    if (self->state) {
        self->state(self);
    }
    BtlSprite_Update(&self->orb[0]);
    BtlSprite_Update(&self->orb[1]);
    BtlAura_UpdateParticles(self);
    return 1;
}

/// Draws the orb on each screen it overlaps (on both while in flight), sized by `scale`, then the particles.
static s32 BtlAura_Render(TaskPool* pool, Task* task, void* args) {
    BtlAura* self = task->data;

    if (self->scale > 20) {
        if (self->inFlight || self->holder == 1) {
            if (self->y < I2F(216)) {
                BattleActor* actor = gBattle->partner;

                BtlSprite_SetAffineTransform(&self->orb[0], 0, self->scale, self->scale, 1);
                BtlSprite_SetPosition(&self->orb[0], F2Ix(self->x), F2Ix(self->y));
                BtlSprite_SetSortKey(&self->orb[0], 0x80000001 - actor->position.y);
                BtlSprite_Render(&self->orb[0]);
            }
        }
        if (self->inFlight || self->holder == 0) {
            if (self->y > I2F(168)) {
                BattleActor* actor = gBattle->player;

                BtlSprite_SetAffineTransform(&self->orb[1], 0, self->scale, self->scale, 1);
                BtlSprite_SetPosition(&self->orb[1], F2Ix(self->x), (s16)(F2I(self->y) - 192));
                BtlSprite_SetSortKey(&self->orb[1], 0x80000001 - actor->position.y);
                BtlSprite_Render(&self->orb[1]);
            }
        }
    }
    BtlAura_RenderParticles(self);
    return 1;
}

static s32 BtlAura_Release(TaskPool* pool, Task* task, void* args) {
    BtlAura* self = task->data;

    BtlSprite_Release(&self->orb[0]);
    BtlSprite_Release(&self->orb[1]);
    BtlAura_ReleaseParticles(self);
    return 1;
}

static s32 BtlAura_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlAura_Init,
        .update     = BtlAura_Update,
        .render     = BtlAura_Render,
        .cleanup    = BtlAura_Release,
    };
    if (BtlMgr_IsStageFrozen(stage)) {
        return 1;
    } else {
        return stages.iter[stage](pool, task, args);
    }
}

static const BattleSpriteAnim BtlAura_OrbAnims[2] = {
    {16, 18, 17, 0},
    {16, 18, 17, 2},
};
