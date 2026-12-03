#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlPsyInstant.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Psych/BtlBadgeActor.h"
#include "Battle/Psych/BtlMic.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/Color.h"
#include "Engine/Core/DMA.h"
#include "Engine/Core/Interrupts.h"
#include "Engine/Core/Memory.h"
#include "Engine/Core/OamMgr.h"
#include "Engine/Core/System.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include "Engine/File/DatMgr.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/IO/Input.h"
#include "Engine/IO/Str.h"
#include "Engine/IO/TouchInput.h"
#include "Engine/Math/Random.h"
#include "Engine/Overlay/OverlayDispatcher.h"
#include "Engine/Overlay/OverlayManager.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/ResourceMgr.h"
#include "Save/Savefile.h"
#include "common_data.h"

#include <nitro/fx.h>
#include <nitro/gx.h>
#include <nitro/mi/cpumem.h>

/// Flags of a psych table entry.
typedef union BattlePsychDefFlags {
    s32 raw;

    struct {
        s32 groundOnly : 1; // the psych cannot start while the player is airborne
        s32 rest       : 31;
    } bits;
} BattlePsychDefFlags;

/// One psych kind: its start handler and the player animation it plays.
typedef struct BattlePsychDef {
    /* 0x0 */ s32 (*start)(BattlePsychStart* context, BattlePsych* psych); // checks the input, fills `context`
    /* 0x4 */ u16                 animId;                                  // player animation, returned when the psych fires
    /* 0x6 */ u16                 pad;
    /* 0x8 */ BattlePsychDefFlags flags;
} BattlePsychDef; // Size: 0xC

static BattlePsychDef* BtlPsyMgr_GetDef(s32 kind);
static void            BtlPsyMgr_Absorb(BattlePsych* psych);
static s32             BtlPsyMgr_IsAbsorbing(void);
static s32             BtlPsyMgr_GetGroupSize(s32 kind);
static void            BtlPsyMgr_FindGroup(BattleBadgeActor** badges, s32 count, BattlePsych* psych, s32 requireReady);
static void            BtlPsyMgr_Free(void* ptr);

static char                Path_PsyData[20];
static const BinIdentifier Iden_PsyData = {3, Path_PsyData};

/// Firing priority per pin input type (`RawPinData.inputType`); lower wins.
static const u8 BtlPsyMgr_InputPriority[24] = {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};

/// Every psych kind, indexed by `BattlePsych.state`.
static const BattlePsychDef BtlPsyMgr_Defs[65] = {
    {                        BtlPsy_Element_Z_Start,  2, 0, 1},
    {                        BtlPsy_Element_S_Start,  2, 0, 1},
    {                        BtlPsy_Element_T_Start,  2, 0, 1},
    {                   BtlPsy_StraightShot_S_Start,  4, 0, 1},
    {                   BtlPsy_StraightShot_T_Start,  4, 0, 1},
    {                  BtlPsy_BoomerangShot_S_Start,  4, 0, 1},
    {                  BtlPsy_BoomerangShot_T_Start,  4, 0, 1},
    {                      BtlPsy_BurstShot_T_Start,  4, 0, 1},
    {                      BtlPsy_IcePillar_S_Start,  4, 0, 0},
    {                      BtlPsy_IcePillar_R_Start,  4, 0, 0},
    {                    BtlPsy_LineThunder_S_Start,  4, 0, 0},
    {                  BtlPsy_Psychithunder_T_Start,  4, 0, 1},
    {                          BtlPsy_IceBind_Start,  2, 0, 0},
    {                         BtlPsy_RockBind_Start,  2, 0, 0},
    {                  SubTsk_BtlPsy_ElementR_Start,  2, 0, 0},
    {                  SubTsk_BtlPsy_ElementK_Start,  2, 0, 0},
    {                      BtlPsy_OpticalHold_Start,  2, 0, 0},
    {                         BtlPsy_FireHold_Start,  2, 0, 0},
    {                          BtlPsy_IceHold_Start,  2, 0, 0},
    {                       BtlPsy_FireWave_D_Start,  2, 0, 0},
    {               SubTsk_BtlPsy_FireStorm_P_Start,  2, 0, 0},
    {                        BtlPsy_BlackHoll_Start,  2, 0, 0},
    {                      BtlPsy_BlackHoll_Z_Start,  2, 0, 0},
    {                    BtlPsy_Barrier_StartShield,  2, 0, 1},
    {                     BtlPsy_Barrier_StartRegen,  2, 0, 1},
    {                    BtlPsy_Barrier_StartAbsorb,  2, 0, 1},
    {                    BtlPsy_PsychoQuake_K_Start,  5, 0, 0},
    {                  BtlPsy_PsychoTyphoon_M_Start,  5, 0, 0},
    {                           BtlPsy_Tackle_Start, 14, 0, 0},
    {                        BtlPsy_Tackle_StartAlt, 14, 0, 0},
    {                       BtlPsy_Invisble_D_Start, 15, 0, 0},
    {                     BtlPsy_PsychoBomb_T_Start,  2, 0, 0},
    {                      BtlPsy_FireWorks_P_Start,  2, 0, 0},
    {                     BtlPsy_ObjectBomb_S_Start,  2, 0, 0},
    {                   BtlPsyInstant_StartTeleport, 16, 0, 0},
    {  SubTsk_BtlPsy_PsychoTerritory_S_StartPassive,  2, 0, 0},
    {                    BtlPsy_Sword_Slash_S_Start,  1, 0, 0},
    {                    BtlPsy_Sword_Smash_D_Start, 12, 0, 0},
    {                     BtlPsyInstant_StartPierce,  6, 0, 0},
    {                   BtlPsy_Sword_Pierce_S_Start,  7, 0, 0},
    {                     BtlPsy_Sword_Rush_R_Start, 13, 0, 0},
    {                     BtlPsy_Sword_Spin_M_Start,  8, 0, 0},
    {                     BtlPsy_Sword_Spin_Z_Start,  9, 0, 0},
    {                     BtlPsyInstant_StartSyoryu, 10, 0, 0},
    {                     BtlPsyInstant_StartKabuto, 11, 0, 0},
    {                         BtlPsy_Psycho_T_Start,  2, 0, 0},
    {                         BtlPsy_Psycho_S_Start,  2, 0, 0},
    {                         BtlPsy_Psycho_D_Start,  2, 0, 0},
    {                     BtlPsy_PsychoFall_T_Start,  5, 0, 0},
    {                     BtlPsy_PsychoFall_Z_Start,  5, 0, 0},
    {                  BtlPsy_LockOnThunder_T_Start,  2, 0, 0},
    {                  BtlPsy_LockOnThunder_D_Start,  2, 0, 0},
    {                  BtlPsy_LockOnThunder_P_Start,  2, 0, 0},
    {                BtlPsy_PsychoTerritory_S_Start,  4, 0, 0},
    {                       BtlPsy_StreetLive_Start,  5, 0, 0},
    {                         BtlPsy_Heal_StartHeal,  3, 0, 0},
    {                         BtlPsy_Heal_StartCure,  3, 0, 0},
    {                    SubTsk_BtlPsy_Lime_T_Start,  4, 0, 0},
    {                    BtlPsy_ChargeLaser_P_Start,  4, 0, 1},
    {                BtlPsy_ChargeLaser_P_StartPair,  4, 0, 1},
    {                 BtlPsy_BadgeFormation_A_Start,  0, 0, 0},
    {                      BtlPsy_Heal_StartPassive,  0, 0, 0},
    {                     BtlPsy_Heal_StartAutoHeal,  0, 0, 0},
    {                     BtlPsy_Heal_StartAutoCure,  0, 0, 0},
    {SubTsk_BtlPsy_PsychoTerritory_S_StartTapAttack,  4, 0, 0},
};

/// Speed of the bouncing badges, per variant (20.12); a tap near a badge speeds it up, then it slows back down.
static s32 BtlPsyMgr_BounceSpeeds[4] = {819, 819, 819, 819};

static char Path_PsyData[0x14] = "Data/PsyData.bin";

/// Moves a badge of the bouncing psych: a tap near it kicks it away, it bounces off the screen edges and off the
/// other badges.
static void BtlPsyMgr_BounceBadge(BattleBadgeActor* actor) {
    BattleBadgeActor* other;
    BattleTouch*      origin;
    s32               angle;

    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_TAP)) {
        origin = BtlPsyUtil_GetTouch();
        if (BtlPsyUtil_GetDistance(origin->x << 12, origin->y << 12, actor->x, actor->y) < 0xF000) {
            angle            = (BtlPsyUtil_GetAngle(origin->x << 12, origin->y << 12, actor->x, actor->y) >> 4) * 2;
            actor->velocityX = FX_Mul(FX_SinCosTable_[angle + 1], 0x1000);
            actor->velocityY = FX_Mul(FX_SinCosTable_[angle], 0x1000);
            BtlPsyMgr_BounceSpeeds[actor->effect.index] += 410;
            if (BtlPsyMgr_BounceSpeeds[actor->effect.index] > 0xA000) {
                BtlPsyMgr_BounceSpeeds[actor->effect.index] = 0xA000;
            }
        }
    }

    actor->x += FX_Mul(BtlPsyMgr_BounceSpeeds[actor->effect.index], actor->velocityX);
    actor->y += FX_Mul(BtlPsyMgr_BounceSpeeds[actor->effect.index], actor->velocityY);
    BtlPsyMgr_BounceSpeeds[actor->effect.index] -= 4;
    if (BtlPsyMgr_BounceSpeeds[actor->effect.index] < 819) {
        BtlPsyMgr_BounceSpeeds[actor->effect.index] = 819;
    }

    if (actor->x < (actor->radius << 12)) {
        actor->x         = actor->radius << 12;
        actor->velocityX = -actor->velocityX;
    } else if (actor->x > ((256 - actor->radius) << 12)) {
        actor->x         = (256 - actor->radius) << 12;
        actor->velocityX = -actor->velocityX;
    }

    if (actor->y < (actor->radius << 12)) {
        actor->y         = actor->radius << 12;
        actor->velocityY = -actor->velocityY;
    } else if (actor->y > ((192 - actor->radius) << 12)) {
        actor->y         = (192 - actor->radius) << 12;
        actor->velocityY = -actor->velocityY;
    }

    for (other = BtlList_GetHead(&gBattle->badges); other != NULL; other = BtlList_GetNext(&other->node)) {
        if (other != actor &&
            BtlPsyUtil_GetDistance(other->x, other->y, actor->x, actor->y) < ((other->radius + actor->radius) << 12))
        {
            angle            = (BtlPsyUtil_GetAngle(other->x, other->y, actor->x, actor->y) >> 4) * 2;
            actor->velocityX = FX_Mul(FX_SinCosTable_[angle + 1], 0x1000);
            actor->velocityY = FX_Mul(FX_SinCosTable_[angle], 0x1000);
        }
    }
}

void BtlPsyMgr_Poll(BattlePsych* effect, BattleBadgeActor* actor) {
    BattlePsychDef* entry;

    if (actor->state != 3 || effect->state == 0xFFFF) {
        return;
    }
    effect->result           = 0;
    effect->context.callback = NULL;
    effect->context.handle   = NULL;
    effect->context.post     = NULL;
    if (effect->context.arg) {
        BtlPsyMgr_Free(effect->context.arg);
        effect->context.arg = NULL;
    }
    if (func_0200f93c((StrListOwner*)&gBattle->psychPool) > 0x80U) {
        return;
    }
    entry = BtlPsyMgr_GetDef(effect->state);
    if (entry->flags.bits.groundOnly && (BtlPsyUtil_GetPlayer()->position.z < 0)) {
        return;
    }
    effect->result = entry->start(&effect->context, effect);
    if (effect->result) {
        actor->hitFlashTimer = 15;
    }
    if (effect->context.post) {
        effect->result = effect->context.post(effect->context.arg);
    }
    if (effect->state == 60 && actor->state == 3) {
        BtlPsyMgr_BounceBadge(actor);
    }
}

void BtlPsyMgr_ReleaseArg(BattlePsych* effect) {
    if (effect->context.arg == NULL) {
        return;
    }
    BtlPsyMgr_Free(effect->context.arg);
    effect->context.arg = NULL;
}

/// Fires a badge's psych: runs its start callback and spawns its task; returns the player animation to play.
static u16 BtlPsyMgr_Fire(BattleBadgeActor* actor) {
    BattlePsychDef* entry = BtlPsyMgr_GetDef(actor->effect.state);

    actor->effect.unk_08 = 0;
    actor->effect.flag   = (u8)actor->params.unk_2E;
    actor->startFlash    = 1;
    BtlPsyUtil_InitPower(&actor->effect, 100);
    if (actor->effect.context.callback) {
        actor->effect.context.callback(actor->effect.context.arg);
    }
    if (actor->effect.context.handle) {
        BtlPsyUtil_CreateTask(actor->effect.context.handle, actor->effect.context.arg);
    }
    return entry->animId;
}

/// Whether a badge's psych triggered this frame and the badge may fire it.
static s32 BtlPsyMgr_IsTriggered(BattleBadgeActor* actor) {
    if (BtlBadgeActor_IsLrModeActive(actor) == 0) {
        return 0;
    }
    if (actor->params.durationType && actor->remaining <= 0) {
        return 0;
    }
    if (actor->state != 3) {
        return 0;
    }
    if (actor->effect.state == 0xFFFF) {
        return 0;
    }
    if (actor->effect.result) {
        return 1;
    }
    return 0;
}

/// Collects the pin badges whose psych triggered; `stunned` keeps only those usable while the player is stunned.
/// Returns how many were collected.
// Nonmatching: the two store arms become conditional stores.
static s32 BtlPsyMgr_CollectTriggered(BattleBadgeActor** slots, s32 count, s32 stunned) {
    BattleBadgeActor* actor;
    s32               n = 0;
    s32               i;

    for (i = 0; i < count; i++) {
        slots[i] = NULL;
    }
    for (actor = BtlList_GetHead(&gBattle->badges); actor != NULL; actor = BtlList_GetNext(&actor->node)) {
        if (actor->kind == 0xFFFE) {
            continue;
        }
        if (BtlPsyMgr_IsTriggered(actor) == 0) {
            continue;
        }
        if (stunned) {
            if (actor->effect.state == 63) {
                slots[n] = actor;
                n++;
            } else if (actor->effect.state != 56) {
                continue;
            } else if (actor->effect.index == 0 || actor->effect.index == 3) {
                slots[n] = actor;
                n++;
            }
        } else {
            slots[n] = actor;
            n++;
        }
    }
    return n;
}

/// Fires the triggered psych with the best input priority, or absorbs it; returns the player animation, 0 if
/// nothing fired.
static u16 BtlPsyMgr_FireBest(s32 stunned) {
    BattleBadgeActor* slots[6];
    s32               count = BtlPsyMgr_CollectTriggered(slots, 6, stunned);

    if (count > 0) {
        s32 i;
        s32 best;
        s32 bestPriority = 255;

        best = 0;
        for (i = 0; i < count; i++) {
            u8 priority = BtlPsyMgr_InputPriority[slots[i]->params.inputType];
            if (bestPriority > (s32)priority) {
                best         = i;
                bestPriority = priority;
            }
        }
        if (slots[best]) {
            if (BtlPsyMgr_IsAbsorbing() && slots[best]->params.durationType) {
                BtlPsyMgr_Absorb(&slots[best]->effect);
            } else {
                return BtlPsyMgr_Fire(slots[best]);
            }
        }
    }
    return 0;
}

s32 BtlPsyMgr_FireWhileStunned(void) {
    return BtlPsyMgr_FireBest(1);
}

s32 BtlPsyMgr_FireTriggered(void) {
    return BtlPsyMgr_FireBest(0);
}

void BtlPsyMgr_Init(BattlePsych* effect, u16 kind, u8 variant) {
    effect->state  = kind;
    effect->index  = variant;
    effect->unk_08 = 0;
    effect->unk_0A = 0;
    if (effect->state != 0xFFFF) {
        func_020274e4(effect->data, effect->state, effect->index, &Iden_PsyData);
    }
    effect->result           = 0;
    effect->context.callback = NULL;
    effect->context.handle   = NULL;
    effect->context.arg      = NULL;
}

void BtlPsyMgr_SetAbsorber(s32 x, s32 y, s32 z, void (*onAbsorb)(void* arg), void* arg) {
    BattlePsychAbsorber* absorber = &gBattle->psychAbsorber;

    absorber->position.x = x;
    absorber->position.y = y;
    absorber->position.z = z;
    absorber->onAbsorb   = onAbsorb;
    absorber->arg        = arg;
    absorber->cooldown   = 0;
    absorber->liveSparks = 0;
}

/// Sends five sparks of a psych to the absorber and spends one use of its badge, unless the absorber is cooling down.
static void BtlPsyMgr_Absorb(BattlePsych* effect) {
    BattlePsychAbsorber* absorber = &gBattle->psychAbsorber;
    s32                  i;

    if (absorber->cooldown) {
        return;
    }
    RNG_Next(3);
    for (i = 0; i <= 4; i++) {
        BtlPsy_AbsorbEffect_CreateTask(absorber, effect);
    }
    absorber->cooldown = 10;
    BtlPsyMgr_StartUseFlash(effect);
    BtlPsyMgr_UseOnce(effect);
}

void BtlPsyMgr_StopAbsorber(void) {
    gBattle->psychAbsorber.onAbsorb = NULL;
}

static s32 BtlPsyMgr_IsAbsorbing(void) {
    if (gBattle->psychAbsorber.onAbsorb) {
        return 1;
    }
    return 0;
}

u8 BtlPsyMgr_CountAbsorbSparks(void) {
    return gBattle->psychAbsorber.liveSparks;
}

BattleBadgeActor* BtlPsyMgr_FindBadge(BattlePsych* effect) {
    BattleBadgeActor* actor;

    for (actor = BtlList_GetHead(&gBattle->badges); actor != NULL; actor = BtlList_GetNext(&actor->node)) {
        if (actor->kind != 0xFFFE && &actor->effect == effect) {
            return actor;
        }
    }
    return NULL;
}

void BtlPsyMgr_StartUseFlash(BattlePsych* effect) {
    BtlBadgeActor_StartUseFlash(BtlPsyMgr_FindBadge(effect));
}

s32 BtlPsyMgr_UseOnce(BattlePsych* effect) {
    return BtlBadgeActor_UseOnce(BtlPsyMgr_FindBadge(effect));
}

s32 BtlPsyMgr_IsLrModeActive(BattlePsych* effect) {
    return BtlBadgeActor_IsLrModeActive(BtlPsyMgr_FindBadge(effect));
}

s32 BtlPsyMgr_IsGroupComplete(BattleBadgeActor** slots, s32 count, BattlePsych* effect, s32 requireReady) {
    s32 i;
    s32 n = 0;

    BtlPsyMgr_FindGroup(slots, count, effect, requireReady);
    for (i = 0; i < count; i++) {
        if (slots[i]) {
            n++;
        }
    }
    return n == BtlPsyMgr_GetGroupSize(effect->state);
}

s32 BtlPsyMgr_CountLive(s32 kind) {
    BattleBadgeActor* actor;
    s32               total = 0;

    for (actor = BtlList_GetHead(&gBattle->badges); actor != NULL; actor = BtlList_GetNext(&actor->node)) {
        if (actor->kind != 0xFFFE && actor->effect.state == kind) {
            total += actor->effect.unk_0A;
        }
    }
    return total;
}

/// How many badges a group psych kind needs.
static s32 BtlPsyMgr_GetGroupSize(s32 kind) {
    switch (kind) {
        case 59:
            return 2;
        case 60:
            return 4;
        default:
            return 0;
    }
}

/// Fills `slots` with the badges carrying `effect`'s kind, one per variant.
static void BtlPsyMgr_FindGroup(BattleBadgeActor** slots, s32 count, BattlePsych* effect, s32 requireReady) {
    BattleBadgeActor* actor;
    s32               i;
    s32               slot;

    for (i = 0; i < count; i++) {
        slots[i] = NULL;
    }
    actor = BtlList_GetHead(&gBattle->badges);
    while (actor) {
        if (actor->kind == 0xFFFE) {
            actor = BtlList_GetNext(&actor->node);
        } else if (actor->effect.state != effect->state) {
            actor = BtlList_GetNext(&actor->node);
        } else if (actor->effect.index == effect->index && &actor->effect != effect) {
            actor = BtlList_GetNext(&actor->node);
        } else if (BtlBadgeActor_IsLrModeActive(actor) == 0) {
            actor = BtlList_GetNext(&actor->node);
        } else if (requireReady) {
            if (actor->params.durationType && actor->remaining <= 0) {
                actor = BtlList_GetNext(&actor->node);
            } else if (actor->state != 3) {
                actor = BtlList_GetNext(&actor->node);
            } else {
                goto add;
            }
        } else {
        add:
            slot = actor->effect.index;
            if (slot >= count) {
                actor = BtlList_GetNext(&actor->node);
            } else if (slots[slot]) {
                actor = BtlList_GetNext(&actor->node);
            } else {
                slots[slot] = actor;
                actor       = BtlList_GetNext(&actor->node);
            }
        }
    }
}

void* BtlPsyMgr_Alloc(s32 size, const char* name) {
    return Mem_AllocHeapTail(&gBattle->psychHeap, size);
}

static void BtlPsyMgr_Free(void* ptr) {
    Mem_Free(&gBattle->psychHeap, ptr);
}

/// The table entry of a psych kind.
static BattlePsychDef* BtlPsyMgr_GetDef(s32 kind) {
    return &BtlPsyMgr_Defs[kind];
}

// Nonmatching: `i * step` becomes an addition.
void BtlPsyMgr_StaggerTimers(BattlePsychSprite* sprites, s32 count, s32 step) {
    BattlePsychSprite* end = sprites + count;
    s32                i   = 0;

    while (sprites != end) {
        sprites->timer = i * step;
        i++;
        sprites++;
    }
}
