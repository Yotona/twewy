#ifndef TWEWY_BATTLE_TASKS_BTLPOP_H
#define TWEWY_BATTLE_TASKS_BTLPOP_H

#include "Battle/Core/BtlActor.h"
#include "Engine/EasyTask.h"

/**
 * @brief A popup displaying the current hit combo count.
 * It flashes whenever the combo increases.
 */
extern const TaskHandle Tsk_BtlPop_Combo;

/**
 * @brief Posts a combo increase to the combo popup and records the longest combo of the battle
 *
 * @param combo The new combo count
 */
void BtlPop_Combo_Post(s16 combo);

/**
 * @brief Spawns a number popup above an actor
 *
 * Does nothing while ten popups of that screen are already alive.
 *
 * @param engine The screen to show it on (DISPLAY_MAIN or DISPLAY_SUB)
 * @param value The number to show
 * @param actor The actor the popup rises from
 * @param element Element animation base of the digits, 0..3
 */
void BtlPop_Num_Spawn(s32 engine, s32 value, BattleActor* actor, s32 element);

/**
 * @brief Spawns a damage number popup above an actor
 *
 * Picks the element and the critical/element icons out of the actor's hit flags. Does nothing while
 * ten popups of that screen are already alive.
 *
 * @param engine The screen to show it on (DISPLAY_MAIN or DISPLAY_SUB)
 * @param value The damage dealt; its sign is ignored
 * @param actor The actor that took the damage
 */
void BtlPop_Num_SpawnDamage(s32 engine, s32 value, BattleActor* actor);

#ifdef REGION_USA
/**
 * @brief Spawns the light puck damage-rate popup over the player (main screen) or the partner (sub screen)
 *
 * Only spawns when the rate is 200% or more and differs from the rate that screen last showed.
 *
 * @param engine The screen to show it on (DISPLAY_MAIN or DISPLAY_SUB)
 */
void BtlPop_Rate_Spawn(s32 engine);
#else
/**
 * @brief Spawns the light puck damage-rate popup over the player (main screen) or the partner (sub screen)
 *
 * Only spawns when the rate is 200% or more.
 *
 * @param engine The screen to show it on (DISPLAY_MAIN or DISPLAY_SUB)
 * @param rate   The damage rate to show, in percent
 */
void BtlPop_Rate_Spawn(s32 engine, s16 rate);
#endif

/**
 * @brief Spawns a message popup
 *
 * Does nothing while ten popups of that screen are already alive.
 *
 * @param engine The screen to show it on (DISPLAY_MAIN or DISPLAY_SUB)
 * @param animBase First animation of the message
 * @param x World x position, 0x1000 = 1 pixel
 * @param y World y position, 0x1000 = 1 pixel
 * @param z World z position, 0x1000 = 1 pixel
 */
void BtlPop_Message_Spawn(s32 engine, s32 animBase, s32 x, s32 y, s32 z);

/**
 * @brief Spawns the status popup following an actor
 *
 * @param engine The screen to show it on (DISPLAY_MAIN or DISPLAY_SUB)
 * @param actor The actor the popup follows
 * @return Task ID if successful, -1 otherwise
 */
s32 BtlPop_State_Spawn(s32 engine, BattleActor* actor);

/**
 * @brief Spawns a star popup
 *
 * @param value The number shown next to the star
 * @param x Screen x position, in pixels
 * @param y Screen y position, in pixels
 * @return Task ID if successful, -1 otherwise
 */
s32 BtlPop_Star_Spawn(s32 value, s16 x, s32 y);

/**
 * @brief Spawns the tech popup if a tech was used this frame
 */
void BtlPop_Tech_Spawn(void);

#endif // TWEWY_BATTLE_TASKS_BTLPOP_H
