#ifndef TWEWY_BATTLE_PSYCH_BTLBADGEMGR_H
#define TWEWY_BATTLE_PSYCH_BTLBADGEMGR_H

#include <nitro/types.h>

/**
 * @brief Drops every badge of the battle
 */
void BtlBadgeMgr_Clear(void);

/**
 * @brief Saves the badge positions and states to `gSaveData.battleTouchSlots` for the next phase of the battle
 */
void BtlBadgeMgr_SaveSlots(void);

/**
 * @brief Queues the ability of every equipped pin of a deck
 *
 * @param deck Deck to read (see `BtlBadgeActor_GetEquippedPin`)
 */
void BtlBadgeMgr_QueueAbilities(s32 deck);

/**
 * @brief Spawns the fusion badge and one badge per equipped pin of a deck
 *
 * @param deck Deck to read (see `BtlBadgeActor_GetEquippedPin`)
 */
void BtlBadgeMgr_SpawnBadges(s32 deck);

/**
 * @brief Whether any pin badge can still be used
 *
 * @return TRUE while a badge other than the fusion badge is alive and not always usable
 */
BOOL BtlBadgeMgr_AnyActive(void);

/**
 * @brief Clears the "dragged" flag of every badge
 */
void BtlBadgeMgr_ClearDrag(void);

/**
 * @brief Lets the stylus drag the badges around; SELECT puts them back on their start positions
 */
void BtlBadgeMgr_DebugDrag(void);

#endif // TWEWY_BATTLE_PSYCH_BTLBADGEMGR_H
