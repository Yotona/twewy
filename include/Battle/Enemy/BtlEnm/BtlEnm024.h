#ifndef TWEWY_BATTLE_ENEMY_BTLENM_BTLENM024_H
#define TWEWY_BATTLE_ENEMY_BTLENM_BTLENM024_H

#include "Battle/Core/BtlSprite.h"
#include "Engine/File/BinMgr.h"

/**
 * @brief Gets one of the noise's sprite files.
 * @param index Sprite file index, 0-2.
 * @return The file's identifier.
 */
const BinIdentifier* func_ov009_020f6f88(s32 index);

/**
 * @brief Gets the animation table of the noise's effect sprites.
 * @return The animation table.
 */
const BattleSpriteAnim* func_ov009_020f6f98(void);

#endif // TWEWY_BATTLE_ENEMY_BTLENM_BTLENM024_H
