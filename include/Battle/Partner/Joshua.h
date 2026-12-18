#ifndef TWEWY_BATTLE_PARTNER_JOSHUA_H
#define TWEWY_BATTLE_PARTNER_JOSHUA_H

#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"

/// Joshua's battle task and his number-card board.
extern const TaskHandle Tsk_BtlPlayer02;
extern const TaskHandle Tsk_BtlCard_Num;

/// The lock-on arm that fires Joshua's attacks.
extern const TaskHandle Tsk_BtlArm_LockOn;

/// Joshua's fusion features, by fusion level.
extern const TaskHandle Tsk_BtlFeat10;
extern const TaskHandle Tsk_BtlFeat11;
extern const TaskHandle Tsk_BtlFeat12;

/// State flags shared between each fusion and its sub-tasks; the third fusion reads all of them
/// as the tail of its trajectory table.
extern u32 BtlFeat10_Ended[1];
extern u32 data_ov005_020f0c24[1];
extern u32 BtlFeat11_Ended[6];

struct BtlNumberCardMgr;

/**
 * @brief Checks for the Fusion Boost sticker
 *
 * @return TRUE when the sticker is equipped
 */
BOOL BtlPlayer02_HasFusionBoost(void);

/**
 * @brief Deals new numbers onto Joshua's five board cards
 *
 * @param cards Joshua's card board
 * @param redeal TRUE to deal the cards face down
 */
void BtlPlayer02_DealCards(struct BtlNumberCardMgr* cards, s32 redeal);

/**
 * @brief Fills the command deck with every number not on the board, in random order
 *
 * @param queue The deck to fill
 * @param capacity Number of distinct card numbers
 * @param cards Joshua's card board
 * @return Number of cards put in the deck
 */
s32 BtlPlayer02_BuildDeck(u16* queue, u32 capacity, struct BtlNumberCardMgr* cards);

/**
 * @brief Spawns an obstacle dropping onto an enemy
 *
 * @param enemy The enemy it drops onto
 * @param group Obstacle group: 0 = one of three small ones, 1 = one of two large ones, 2-4 = single kinds
 * @param variant Choice within the group
 * @param attackParam Attack strength bonus passed to the hit
 */
void BtlArm_Obs_CreateOnEnemy(BattleEnemyActor* enemy, u32 group, s32 variant, s16 attackParam);

/**
 * @brief Spawns a free-standing obstacle a quarter of the stage in front of Joshua
 */
void BtlArm_Obs_CreateTask(void);

/**
 * @brief Fires the laser at a locked-on enemy
 *
 * @param target The enemy hit by the laser
 */
void BtlArm_Laser_CreateTask(BattleEnemyActor* target);

/**
 * @brief Spawns the angel attack
 */
void BtlArm_Angel_CreateTask(void);

/**
 * @brief Spawns the elemental attack
 */
void BtlArm_Element_CreateTask(void);

/**
 * @brief Spawns a number card played from the command deck
 *
 * @param number The card number
 * @param x Board X of the card, in fx32 pixels
 * @param y Board Y of the card, in fx32 pixels
 */
void BtlCmd_Num_CreateTask(s32 number, s32 x, s32 y);

/**
 * @brief Spawns the aura shared by Joshua's fusions
 *
 * @param pool The task pool to run it in
 * @param engine The screen it is drawn on (DISPLAY_MAIN or DISPLAY_SUB)
 * @param variant The fusion level it belongs to (0-2)
 */
void BtlFeat10_Aura_CreateTask(TaskPool* pool, s32 engine, s16 variant);

/**
 * @brief Spawns one of the falling objects of the first fusion
 *
 * @param variant The object
 * @param x Start X, in fx32 pixels
 * @param mode Script variant of the object
 */
void BtlFeat10_Obj_CreateTask(u16 variant, s32 x, s32 mode);

/**
 * @brief Spawns one of the meteors of the second fusion
 *
 * @param engine The screen it falls on (DISPLAY_MAIN or DISPLAY_SUB)
 * @param x Start X, in fx32 pixels
 */
void BtlFeat11_Meteo_CreateTask(s32 engine, s32 x);

#endif // TWEWY_BATTLE_PARTNER_JOSHUA_H
