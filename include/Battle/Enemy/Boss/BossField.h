#ifndef TWEWY_BATTLE_ENEMY_BOSS_BOSSFIELD_H
#define TWEWY_BATTLE_ENEMY_BOSS_BOSSFIELD_H

#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlEnmAnim.h"
#include "Engine/File/DatMgr.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/ScreenMapper.h"

// Shared sub-screen field task used by Boss05 and Boss06.
struct BtlBossFieldRG;
typedef void (*BtlBossFieldRGCallback)(struct BtlBossFieldRG*);

typedef struct BtlBossFieldRG {
    /* 0x00 */ BattleStage*           unk_00;
    /* 0x04 */ Data*                  unk_04;
    /* 0x08 */ Data*                  unk_08;
    /* 0x0C */ Data*                  unk_0C;
    /* 0x10 */ Data*                  unk_10;
    /* 0x14 */ PaletteResource*       unk_14;
    /* 0x18 */ PaletteResource*       unk_18;
    /* 0x1C */ BgResource*            unk_1C;
    /* 0x20 */ BgResource*            unk_20;
    /* 0x24 */ ScreenMapEntry         screenMapEntrys[2];
    /* 0x74 */ void*                  tiles[2][2];
    /* 0x84 */ BattleAnimLayer        animations[2];
    /* 0xCC */ s32                    unk_CC;
    /* 0xD0 */ s16                    unk_D0;
    /* 0xD2 */ s16                    unk_D2;
    /* 0xD4 */ BtlBossFieldRGCallback unk_D4;
} BtlBossFieldRG; // Size: 0xD8

#endif
