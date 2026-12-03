#ifndef TWEWY_BATTLE_PSYCH_BTLPSYANIM_H
#define TWEWY_BATTLE_PSYCH_BTLPSYANIM_H

#include "Battle/Core/BtlSprite.h"

/**
 * @brief Loads one of the psych animations into a battle sprite
 *
 * @param cSprite The sprite to load into
 * @param engine Display engine to load for
 * @param direct 0 loads the animation with its animation table, so it can be switched with
 *               BtlPsyAnim_SetAnim; nonzero loads only its first animation
 * @param index Psych animation, 0..257
 * @param playOnce Bit 0 set plays the animation once, clear loops it
 * @return 1 when loaded, 0 when the sprite could not be loaded
 */
s32 BtlPsyAnim_Load(BattleSprite* cSprite, s32 engine, s32 direct, s32 index, u16 playOnce);

/**
 * @brief Switches a sprite loaded by BtlPsyAnim_Load to the first animation of another psych animation
 *
 * @param cSprite The sprite to change
 * @param index Psych animation whose first animation to show, 0..257
 * @param playOnce Bit 0 set plays the animation once, clear loops it
 */
void BtlPsyAnim_SetAnim(BattleSprite* cSprite, s32 index, s32 playOnce);

#endif // TWEWY_BATTLE_PSYCH_BTLPSYANIM_H
