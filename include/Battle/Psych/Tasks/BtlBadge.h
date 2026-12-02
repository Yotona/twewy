#ifndef TWEWY_BATTLE_PSYCH_TASKS_BTLBADGE_H
#define TWEWY_BATTLE_PSYCH_TASKS_BTLBADGE_H

#include "Battle/Psych/BtlBadgeActor.h"
#include "Engine/EasyTask.h"

/// The fusion badge the player touches to start a fusion attack.
extern const TaskHandle Tsk_BtlBadge_Special;

/**
 * @brief Spawns the badge of a pin that never runs out (`Tsk_BtlBadge`)
 *
 * @param spawn The pin the badge is built from
 */
void BtlBadge_Spawn(BattleBadgeSpawn* spawn);

/**
 * @brief Spawns the boot badge of a pin that boots on a condition (`Tsk_BtlBadge_ConditionBoot`)
 *
 * @param actor    Touch actor the badge boots
 * @param bootType The pin's boot or reboot type; 2 = boot once every badge its psych needs is on the deck
 */
void BtlBadge_ConditionBoot_Spawn(BattleBadgeActor* actor, s32 bootType);

/**
 * @brief Spawns the use, hit and start flashes of a badge (`Tsk_BtlBadge_ExecEffect`)
 *
 * @param actor Touch actor the flashes follow
 */
void BtlBadge_ExecEffect_Spawn(BattleBadgeActor* actor);

/**
 * @brief Spawns the badge of a pin with a gauge (`Tsk_BtlBadge_Gauge`)
 *
 * @param spawn The pin the badge is built from
 */
void BtlBadge_Gauge_Spawn(BattleBadgeSpawn* spawn);

/**
 * @brief Spawns the brand ranking mark of a badge (`Tsk_BtlBadge_RankingEffect`)
 *
 * Does nothing unless the battle ranks brands and the pin's brand is ranked first, second, third or last.
 *
 * @param actor Touch actor whose pin is ranked
 */
void BtlBadge_RankingEffect_Spawn(BattleBadgeActor* actor);

/**
 * @brief Spawns the badge of a pin with a use count (`Tsk_BtlBadge_Stock`)
 *
 * @param spawn The pin the badge is built from
 */
void BtlBadge_Stock_Spawn(BattleBadgeSpawn* spawn);

/**
 * @brief Spawns the timed boot badge of a badge (`Tsk_BtlBadge_TimeBoot`)
 *
 * @param actor    Touch actor the badge boots
 * @param duration Frames until the badge is ready
 * @param total    The full boot time, in frames, the countdown bar is drawn against
 */
void BtlBadge_TimeBoot_Spawn(BattleBadgeActor* actor, s32 duration, s32 total);

#endif // TWEWY_BATTLE_PSYCH_TASKS_BTLBADGE_H
