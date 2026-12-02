#ifndef TWEWY_BATTLE_PSYCH_BTLBADGEACTOR_H
#define TWEWY_BATTLE_PSYCH_BTLBADGEACTOR_H

#include "Battle/Psych/BtlPsyMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include "Player/Inventory/Pins.h"

enum {
    BTL_BADGE_DECK_EQUIPPED = 13,     ///< Deck index of the pins equipped in the save data
    BTL_BADGE_KIND_PLAYER   = 0xFFFE, ///< Touch actor kind of the fusion badge
};

/// What a badge is built from: one equipped pin of the deck.
typedef struct BattleBadgeSpawn {
    /* 0x00 */ u16               pinId;
    /* 0x02 */ u16               level;
    /* 0x04 */ u8                lrMode; // see `BattleBadgeActor::lrMode`
    /* 0x05 */ u8                unk_05[3];
    /* 0x08 */ const RawPinData* pin;
    /* 0x0C */ u8                slot; // deck slot, 0..5
    /* 0x0D */ u8                unk_0D[3];
} BattleBadgeSpawn;                    // Size: 0x10

/// The start position of each deck slot's badge on the touch screen, as (x, y) pixel pairs.
extern const u8 data_0205c19d[];

/// The badge effect sprites (`Apl_Hir/Grp_BtlBadge.bin`).
extern const BinIdentifier Iden_BtlBadgeEffect;

/**
 * @brief Builds the touch actor of a badge and links it into the badge list
 *
 * Also spawns the execution effect and, when the battle ranks the pin's brand, the ranking badge.
 *
 * @param actor Touch actor to initialise
 * @param spawn The pin the badge is built from
 */
void BtlBadgeActor_Init(BattleBadgeActor* actor, const BattleBadgeSpawn* spawn);

/**
 * @brief Runs one frame of the actor's psych effect
 *
 * @param actor Touch actor whose effect runs
 */
void BtlBadgeActor_UpdateEffect(BattleBadgeActor* actor);

/**
 * @brief Releases what the actor's psych effect allocated
 *
 * @param actor Touch actor whose effect is released
 */
void BtlBadgeActor_ReleaseEffect(BattleBadgeActor* actor);

/**
 * @brief Whether the badge is drawn this frame
 *
 * @param actor Touch actor to test
 * @return FALSE during fusions, specials and the player-only debug mode, and while the badge boots, reboots or is
 *         dead; the player actor is drawn while its fusion is ready
 */
BOOL BtlBadgeActor_IsVisible(BattleBadgeActor* actor);

/**
 * @brief Whether the badge can be pushed around and dragged
 *
 * @param actor Touch actor to test
 * @return FALSE during fusions, specials and the player-only debug mode, and once the badge is dead
 */
BOOL BtlBadgeActor_IsMovable(BattleBadgeActor* actor);

/**
 * @brief Whether the badge can be used with the current L/R state
 *
 * Badges that cannot be used are drawn translucent.
 *
 * @param actor Touch actor to test
 * @return TRUE when `actor->lrMode` allows the current L/R state
 */
BOOL BtlBadgeActor_IsLrModeActive(BattleBadgeActor* actor);

/**
 * @brief Whether the current touch hits the badge
 *
 * Counts taps on the badge, drags that start and stay on it, and rapid taps that end on it.
 *
 * @param actor Touch actor to test
 * @return TRUE when the current touch hits the badge
 */
BOOL BtlBadgeActor_IsTouched(BattleBadgeActor* actor);

/**
 * @brief Whether the current touch was released on the badge
 *
 * @param actor Touch actor to test
 * @return TRUE when a tap or the end of a rapid tap is on the badge
 */
BOOL BtlBadgeActor_IsReleasedOn(BattleBadgeActor* actor);

/**
 * @brief Shows the "used" flash of the badge for 15 frames
 *
 * @param actor Touch actor to flash
 */
void BtlBadgeActor_StartUseFlash(BattleBadgeActor* actor);

/**
 * @brief Spends one use of the badge
 *
 * @param actor Touch actor to spend from
 * @return The remaining uses
 */
s16 BtlBadgeActor_UseOnce(BattleBadgeActor* actor);

/**
 * @brief Spends uses of the badge, unless badges are free or the pin never runs out
 *
 * @param actor  Touch actor to spend from
 * @param amount Uses to spend; the count stops at 0
 * @return The remaining uses
 */
s16 BtlBadgeActor_Use(BattleBadgeActor* actor, s32 amount);

/**
 * @brief Whether a screen point is inside the badge's touch square
 *
 * @param actor Touch actor to test
 * @param x     Screen x, in pixels
 * @param y     Screen y, in pixels
 * @return TRUE when (`x`, `y`) is within `actor->radius` of the badge on both axes
 */
BOOL BtlBadgeActor_HitTest(BattleBadgeActor* actor, s16 x, s16 y);

/**
 * @brief Pushes overlapping badges apart, then keeps every badge on the touch screen
 */
void BtlBadgeActor_SeparateAll(void);

/**
 * @brief Requests a state change from the badge
 *
 * @param actor   Touch actor to request from
 * @param request Requested state: 5 = pick the next state from the battle state; 2 = start rebooting, which kills
 *                a pin that cannot reboot
 */
void BtlBadgeActor_Request(BattleBadgeActor* actor, s32 request);

/**
 * @brief Runs the badge's pending request
 *
 * Boot and reboot requests spawn the boot badge of the pin; ready requests refill the remaining uses.
 *
 * @param actor Touch actor whose request runs
 * @return The request that ran, 0 = none
 */
u32 BtlBadgeActor_RunRequest(BattleBadgeActor* actor);

/**
 * @brief Picks the state the badge starts the battle in
 *
 * Pins boot or start ready depending on their boot type; later phases of a multi-phase battle restore the state
 * saved in `gSaveData.battleTouchSlots`.
 *
 * @param actor Touch actor to update
 */
void BtlBadgeActor_PickRequest(BattleBadgeActor* actor);

/**
 * @brief The pin equipped in a deck slot
 *
 * @param deck Deck to read: a fixed deck layout, or BTL_BADGE_DECK_EQUIPPED for the pins equipped in the save data
 * @param slot Slot within the deck, 0..5
 * @return The equipped pin of `slot`
 */
const EquippedPin* BtlBadgeActor_GetEquippedPin(s32 deck, s32 slot);

/**
 * @brief Loads the record of a pin from `Data/BadgeData.bin`
 *
 * @param pinId Pin to load
 * @param out   Destination of the record
 * @return Always TRUE
 */
BOOL BtlBadgeActor_LoadPinData(u16 pinId, RawPinData* out);

/**
 * @brief The attack power of a pin at a level
 *
 * @param params The pin's record
 * @param level  Pin level, 1 = base attack
 * @return The attack, scaled by the brand's ability bonus and the battle's brand ranking
 */
s32 BtlBadgeActor_CalcAttack(RawPinData* params, s32 level);

#endif // TWEWY_BATTLE_PSYCH_BTLBADGEACTOR_H
