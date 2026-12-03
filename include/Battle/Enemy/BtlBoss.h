#ifndef TWEWY_BATTLE_ENEMY_BTLBOSS_H
#define TWEWY_BATTLE_ENEMY_BTLBOSS_H

#include "Engine/File/BinMgr.h"

/// A bin identifier with two extra pairs of halfwords (the load parameters of a sprite slot).
typedef struct BattleIdenEx {
    /* 0x0 */ BinIdentifier iden;
    /* 0x8 */ u16           unk_08[4];
} BattleIdenEx; // Size: 0x10

/// The graphics of bosses 15 and 16 (overlay 24).
extern const BinIdentifier Iden_BtlBoss16;
extern const BinIdentifier Iden_BtlBoss16b;
extern const BinIdentifier Iden_BtlBoss15;
extern const BattleIdenEx  Iden_BtlBoss15b;

#endif // TWEWY_BATTLE_ENEMY_BTLBOSS_H
