#ifndef TWEWY_BATTLE_PSYCH_BTLPSYMGR_H
#define TWEWY_BATTLE_PSYCH_BTLPSYMGR_H

#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlSprite.h"
#include "Engine/EasyTask.h"
#include "Player/Inventory/Pins.h"
#include <nitro/fx/fx_vector.h>

/// Hit counter, payload and configured maximum consecutive hits (0xFF = unlimited).
typedef struct BattlePsychAttack {
    /* 0x00 */ u8               unk_00[0x8];
    /* 0x08 */ s16              hits;
    /* 0x0A */ u8               unk_0A[0x2];
    /* 0x0C */ BattleAttackArgs args;
    /* 0x14 */ u8               maxHits;
    /* 0x15 */ u8               unk_15[3];
} BattlePsychAttack; // Size: 0x18

/// A point that pulls in the psychs the player uses instead of letting them take effect, set up by noise that
/// absorb psychs (`Battle::psychAbsorber`).
typedef struct BattlePsychAbsorber {
    /* 0x00 */ Vec position;                // where the absorbed psych flies to
    /* 0x0C */ void (*onAbsorb)(void* arg); // called as each absorbed spark arrives; NULL = no absorber
    /* 0x10 */ void* arg;                   // the absorbing noise, passed to `onAbsorb`
    /* 0x14 */ u8    cooldown;              // frames until the next psych can be absorbed
    /* 0x15 */ u8    liveSparks;            // absorbed sparks still flying to the absorber
} BattlePsychAbsorber;                      // Size: 0x18

/// What a psych does once its start handler has found its input: filled by the start handler, then run by
/// `BtlPsyMgr_Fire`.
typedef struct BattlePsychStart {
    /* 0x0 */ void (*callback)(void* arg); // run on fire with `arg`
    /* 0x4 */ const TaskHandle* handle;    // task spawned on fire with `arg`, NULL = none
    /* 0x8 */ void*             arg;       // allocated with BtlPsyMgr_Alloc, freed by the manager
    /* 0xC */ s32 (*post)(void* arg);      // run right after the start handler; its result replaces the handler's
} BattlePsychStart;                        // Size: 0x10

/// The psych a badge carries: its kind, its PsyData record and its start state.
typedef struct BattlePsych {
    union {
        struct {
            /* 0x00 */ s32              state;  // psych kind, indexes the psych table; 0xFFFF = none
            /* 0x04 */ s32              index;  // variant: picks the PsyData record and the bounce speed slot
            /* 0x08 */ s16              unk_08;
            /* 0x0A */ s16              unk_0A; // tasks of this psych still alive
            /* 0x0C */ BattleAttackArgs args;   // what the psych's hits deal
            /* 0x14 */ u8               flag;
            /* 0x15 */ u8               unk_15[3];
        };

        BattlePsychAttack streak;
    };

    union {
        /* 0x18 */ u8  data[0x10];
        /* 0x18 */ s32 params[4]; // kind-specific PsyData words
    };

    /* 0x28 */ s32              result;  // the start handler fired this frame
    /* 0x2C */ BattlePsychStart context; // what firing does
} BattlePsych;                           // Size: 0x3C

/// A badge on the touch screen: one equipped pin, or the fusion badge; kept in `Battle::badges`.
typedef struct BattleBadgeActor {
    /* 0x000 */ s32            state;  // 0..4, 0xFF = free
    /* 0x004 */ s32            request;
    /* 0x008 */ u8             slot;   // deck slot
    /* 0x009 */ u8             unk_009[1];
    /* 0x00A */ u16            kind;   // pin id, 0xFFFE = the fusion badge
    /* 0x00C */ u16            level;
    /* 0x00E */ u8             lrMode; // 0 = usable while L/R is released, 1 = while held, 2 = always
    /* 0x00F */ u8             unk_00F;
    /* 0x010 */ RawPinData     params;
    /* 0x044 */ s16            remaining; // uses or frames left
    /* 0x046 */ s16            total;     // `remaining` when full
    /* 0x048 */ s16            bootTimer; // frames until a timed boot finishes
    /* 0x04A */ u8             unk_04A[2];
    /* 0x04C */ s32            dragged;
    /* 0x050 */ s16            useFlashTimer;
    /* 0x052 */ s16            hitFlashTimer;
    /* 0x054 */ s32            startFlash; // restarts the start flash
    /* 0x058 */ BattleSprite   sprite;
    /* 0x0B8 */ s16            radius;     // collision radius, pixels
    /* 0x0BC */ s32            x;          // 20.12 fixed point
    /* 0x0C0 */ s32            y;
    /* 0x0C4 */ s32            velocityX;
    /* 0x0C8 */ s32            velocityY;
    /* 0x0CC */ BattlePsych    effect;
    /* 0x108 */ BattleListNode node;
} BattleBadgeActor; // Size: 0x114

/// One sprite of a psych's effect, with its spin and fade timers.
typedef struct BattlePsychSprite {
    /* 0x00 */ BattleSprite sprite;
    /* 0x60 */ s16          timer;  // frames before the slot starts
    /* 0x62 */ s16          unk_62;
    /* 0x64 */ s32          radius; // distance from the centre, 0x1000 = 1 pixel
    /* 0x68 */ s32          shrink; // how much `radius` shrinks per frame
    /* 0x6C */ u16          angle;  // direction from the centre, 0x10000 = full turn
    /* 0x6E */ s16          unk_6E;
} BattlePsychSprite;                // Size: 0x70

/**
 * @brief Runs a ready badge's psych start handler for this frame
 *
 * The handler checks for its input and fills `psych->context`; its result tells whether the psych can fire. Nothing
 * runs while the psych pool is nearly full, and ground-only psychs wait while the player is airborne. Badges of the
 * bouncing psych also move.
 *
 * @param psych The badge's psych
 * @param badge The badge carrying it
 */
void BtlPsyMgr_Poll(BattlePsych* psych, BattleBadgeActor* badge);

/**
 * @brief Frees the payload the psych's start handler allocated
 *
 * @param psych The psych to clean up
 */
void BtlPsyMgr_ReleaseArg(BattlePsych* psych);

/**
 * @brief Fires the best psych usable while the player is stunned (the healing psychs)
 *
 * @return The player animation of the psych fired, 0 if none fired
 */
s32 BtlPsyMgr_FireWhileStunned(void);

/**
 * @brief Fires the psych with the best input priority among those whose start handler triggered this frame
 *
 * While an absorber is active, psychs with limited uses are absorbed instead.
 *
 * @return The player animation of the psych fired, 0 if none fired or it was absorbed
 */
s32 BtlPsyMgr_FireTriggered(void);

/**
 * @brief Sets up a badge's psych and loads its PsyData record
 *
 * @param psych The psych to set up
 * @param kind The psych kind, 0xFFFF = none
 * @param variant The PsyData variant
 */
void BtlPsyMgr_Init(BattlePsych* psych, u16 kind, u8 variant);

/**
 * @brief Starts absorbing the player's psychs into a point
 *
 * @param x Absorber position, 20.12 fixed point
 * @param y Absorber position, 20.12 fixed point
 * @param z Absorber height, 20.12 fixed point
 * @param onAbsorb Called with `arg` as each absorbed spark arrives
 * @param arg The absorbing noise
 */
void BtlPsyMgr_SetAbsorber(s32 x, s32 y, s32 z, void (*onAbsorb)(void* arg), void* arg);

/**
 * @brief Stops absorbing psychs
 */
void BtlPsyMgr_StopAbsorber(void);

/**
 * @brief Returns how many absorbed sparks are still flying to the absorber
 *
 * @return The spark count
 */
u8 BtlPsyMgr_CountAbsorbSparks(void);

/**
 * @brief Finds the badge carrying a psych
 *
 * @param psych The psych
 * @return The badge, or NULL if no pin badge carries it
 */
BattleBadgeActor* BtlPsyMgr_FindBadge(BattlePsych* psych);

/**
 * @brief Flashes the badge carrying a psych, as when it is used
 *
 * @param psych The psych
 */
void BtlPsyMgr_StartUseFlash(BattlePsych* psych);

/**
 * @brief Spends one use of the badge carrying a psych
 *
 * @param psych The psych
 * @return The result of BtlBadgeActor_UseOnce
 */
s32 BtlPsyMgr_UseOnce(BattlePsych* psych);

/**
 * @brief Whether the badge carrying a psych may be used with the current L/R state
 *
 * @param psych The psych
 * @return TRUE if it may be used
 */
s32 BtlPsyMgr_IsLrModeActive(BattlePsych* psych);

/**
 * @brief Collects the badges of a group psych (one per variant) and checks the group is complete
 *
 * @param badges Receives the badge of each variant, NULL where missing
 * @param count Entries in `badges`
 * @param psych A psych of the group
 * @param requireReady TRUE to collect only badges with uses left that are in play
 * @return TRUE if the group has as many badges as it needs (2 for kind 0x3B, 4 for kind 0x3C)
 */
s32 BtlPsyMgr_IsGroupComplete(BattleBadgeActor** badges, s32 count, BattlePsych* psych, s32 requireReady);

/**
 * @brief Counts the live tasks of every pin badge carrying a psych kind
 *
 * @param kind The psych kind
 * @return The total of their `unk_0A` counters
 */
s32 BtlPsyMgr_CountLive(s32 kind);

/**
 * @brief Allocates a psych payload from the psych heap
 *
 * @param size Bytes to allocate
 * @param name The payload's name (unused)
 * @return The payload
 */
void* BtlPsyMgr_Alloc(s32 size, const char* name);

/**
 * @brief Staggers the countdown timers of psych sprites
 *
 * @param sprites The sprites
 * @param count Sprites in `sprites`
 * @param step Frames between two sprites' timers
 */
void BtlPsyMgr_StaggerTimers(BattlePsychSprite* sprites, s32 count, s32 step);

#endif // TWEWY_BATTLE_PSYCH_BTLPSYMGR_H
