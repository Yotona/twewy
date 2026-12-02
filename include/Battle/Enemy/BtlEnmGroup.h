#ifndef TWEWY_BATTLE_ENEMY_BTLENMGROUP_H
#define TWEWY_BATTLE_ENEMY_BTLENMGROUP_H

#include "nitro/types.h"

/// The sound archive each noise group loads.
extern const s8 BtlEnmGroup_SoundArc[0x40];

extern u8 data_ov003_020e6a30[8];
/// The stage each screen engine uses (engine 2 shares the main stage).
extern s32 BtlEnmGroup_EngineStages[3];

/// The sprite descriptor table of each noise group's variants, in the noise overlays.
extern void** BtlEnmGroup_SpriteDescs[61];

#endif // TWEWY_BATTLE_ENEMY_BTLENMGROUP_H
