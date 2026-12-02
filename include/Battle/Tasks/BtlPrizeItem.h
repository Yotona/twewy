#ifndef TWEWY_BATTLE_TASKS_BTLPRIZEITEM_H
#define TWEWY_BATTLE_TASKS_BTLPRIZEITEM_H

#include "Battle/Enemy/BtlEnmMgr.h"

/// The prize record an enemy group drops.
typedef struct BtlPrizeLookup {
    /* 0x0 */ s32 record;
    /* 0x4 */ s32 group;
} BtlPrizeLookup; // Size: 0x8

extern const BtlPrizeLookup BtlPrizeItem_VariantRecords[13];
extern const BtlPrizeLookup BtlPrizeItem_GroupRecords[39];

void func_ov003_020bb190(s32, u32, s32);
s32  func_ov003_020bb47c(void);
void func_ov003_020bb570(BattleNoiseActor* actor);
void func_ov003_020bb580(void*);

s32 func_ov003_020bb48c(s32, s8, u16, s32, s32, s32, s32);

#endif // TWEWY_BATTLE_TASKS_BTLPRIZEITEM_H
