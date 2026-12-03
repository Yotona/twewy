#ifndef TWEWY_BATTLE_PSYCH_BTLABILITY_H
#define TWEWY_BATTLE_PSYCH_BTLABILITY_H

#include "Engine/File/BinMgr.h"
#include <nitro/types.h>

/// The item records (`Apl_Tak/ItemData.bin`).
extern const BinIdentifier Iden_ItemData;

/// Who an ability may be granted to; non-zero = allowed.
typedef union BattleAbilityUsers {
    struct {
        /* 0x0 */ u8 player;
        /* 0x1 */ u8 partners[3]; // indexed like `gSaveData.friendStats`
    };

    u32 raw;
} BattleAbilityUsers;

/// One effect of an ability.
typedef struct BattleAbilityEffect {
    /* 0x0 */ s32 effect; // the effect id queried through BtlAbility_IsActive / BtlAbility_GetValue
    /* 0x4 */ s32 amount;
} BattleAbilityEffect;    // Size: 0x8

/// One ability record of `Data/AbilityData.bin`.
typedef struct BattleAbility {
    /* 0x00 */ BattleAbilityUsers  users;
    /* 0x04 */ BattleAbilityEffect effects[4];
} BattleAbility; // Size: 0x24

/// An ability in effect for the current battle, granted by an equipped thread or a badge's pin.
typedef struct BattleActiveAbility {
    /* 0x00 */ u32           id;        // ability id, 0xFF = free entry
    /* 0x04 */ u32           forPlayer; // granted to the player rather than the partner
    /* 0x08 */ BattleAbility ability;
    /* 0x2C */ u32           badgeSlot; // deck slot of the badge granting it, -1 = not granted by a badge
} BattleActiveAbility;                  // Size: 0x30

/**
 * @brief Removes every active ability
 */
void BtlAbility_Clear(void);

/**
 * @brief Activates the ability of each of four equipped threads
 *
 * @param items The four equipped thread item ids
 * @param partner Whose threads they are: -1 = the player, otherwise the partner's `gSaveData.friendStats` slot
 */
void BtlAbility_AddThreads(const u16* items, s32 partner);

/**
 * @brief Activates an ability, unless it may not be granted to its user or all 14 entries are taken
 *
 * @param id The ability id
 * @param partner Who it is granted to: 0..2 = that partner, otherwise the player
 * @param badgeSlot Deck slot of the badge granting it, -1 = not granted by a badge
 */
void BtlAbility_Add(s32 id, s32 partner, u32 badgeSlot);

/**
 * @brief Whether an active ability has an effect, for either side
 *
 * Abilities granted by a badge only count while that badge is in play.
 *
 * @param effect The effect id
 * @return TRUE if it is active
 */
s32 BtlAbility_IsActive(s32 effect);

/**
 * @brief Whether an active ability of the player has an effect
 *
 * @param effect The effect id
 * @return TRUE if it is active
 */
s32 BtlAbility_IsActiveForPlayer(s32 effect);

/**
 * @brief Whether an active ability of the partner has an effect
 *
 * @param effect The effect id
 * @return TRUE if it is active
 */
s32 BtlAbility_IsActiveForPartner(s32 effect);

/**
 * @brief Sums an effect's amount over the active abilities of either side
 *
 * Effects 6, 10, 11, 15 and 33 do not stack: the first ability found decides the amount.
 *
 * @param effect The effect id
 * @return The total amount, 0 if no ability has the effect
 */
s32 BtlAbility_GetValue(s32 effect);

/**
 * @brief Sums an effect's amount over the player's active abilities
 *
 * @param effect The effect id
 * @return The total amount, 0 if no ability has the effect
 */
s32 BtlAbility_GetPlayerValue(s32 effect);

/**
 * @brief Sums an effect's amount over the partner's active abilities
 *
 * @param effect The effect id
 * @return The total amount, 0 if no ability has the effect
 */
s32 BtlAbility_GetPartnerValue(s32 effect);

#endif // TWEWY_BATTLE_PSYCH_BTLABILITY_H
