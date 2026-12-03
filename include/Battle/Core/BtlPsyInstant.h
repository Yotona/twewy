#ifndef TWEWY_BATTLE_CORE_BTLPSYINSTANT_H
#define TWEWY_BATTLE_CORE_BTLPSYINSTANT_H

#include "Battle/Core/BtlActor.h"
#include "Battle/Psych/BtlPsyMgr.h"

/// The payload a psych's start handler allocates for its fire handler.
typedef struct BattleInstantAttack {
    /* 0x00 */ BattlePsych* effect; // the psych being used
    /* 0x04 */ BattleActor* target; // the enemy to attack (not allocated by the teleport)
} BattleInstantAttack;              // Size: 0x8

/**
 * @brief Starts the Sword Pierce psych if an enemy was tapped
 *
 * @param cmd Receives the fire callback and its payload
 * @param effect The psych being used
 * @return 1 if the psych started, 0 if no enemy was tapped
 */
s32 BtlPsyInstant_StartPierce(BattlePsychStart* cmd, BattlePsych* effect);

/**
 * @brief Starts the rising (Syoryu) sword psych if an enemy was slashed with an upward stroke
 *
 * @param cmd Receives the fire callback and its payload
 * @param effect The psych being used
 * @return 1 if the psych started, 0 otherwise
 */
s32 BtlPsyInstant_StartSyoryu(BattlePsychStart* cmd, BattlePsych* effect);

/**
 * @brief Starts the downward (Kabuto) sword psych if an enemy was slashed with a downward stroke
 *
 * Requires the player's full movement speed.
 *
 * @param cmd Receives the fire callback and its payload
 * @param effect The psych being used
 * @return 1 if the psych started, 0 otherwise
 */
s32 BtlPsyInstant_StartKabuto(BattlePsychStart* cmd, BattlePsych* effect);

/**
 * @brief Starts the teleport psych if empty ground was tapped
 *
 * Requires the player's full movement speed.
 *
 * @param cmd Receives the fire callback and its payload
 * @param effect The psych being used
 * @return 1 if the psych started, 0 otherwise
 */
s32 BtlPsyInstant_StartTeleport(BattlePsychStart* cmd, BattlePsych* effect);

#endif // TWEWY_BATTLE_CORE_BTLPSYINSTANT_H
