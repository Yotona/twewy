#ifndef TWEWY_BATTLE_PARTNER_BEATCARD_H
#define TWEWY_BATTLE_PARTNER_BEATCARD_H

#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlSprite.h"
#include <stddef.h>

/// One suit card and its position in the deck's render order.
typedef struct BeatCard {
    /* 0x00 */ u16            animId;
    /* 0x02 */ s16            order; // stacking order used for the depth sort
    /* 0x04 */ BattleSprite   sprite;
    /* 0x64 */ u16            state;
    /* 0x66 */ s16            unk_66;
    /* 0x68 */ s32            x;
    /* 0x6C */ s32            y;
    /* 0x70 */ s32            offsetY;
    /* 0x74 */ s32            yVelocity;
    /* 0x78 */ s32            sortKey;
    /* 0x7C */ s16            timer;
    /* 0x7E */ s16            unk_7E;
    /* 0x80 */ BattleListNode node;
} BeatCard; // Size: 0x8C

/// Active and free cards, also used by the shared command deck.
typedef struct BeatCardManager {
    /* 0x000 */ BattleList active;
    /* 0x008 */ BattleList free;
    /* 0x010 */ u16        flags;
    /* 0x012 */ s16        order;
    /* 0x014 */ s8         count;
    /* 0x015 */ s8         comboDelay;
    /* 0x016 */ u8         pad_16[2];
    /* 0x018 */ s32        delay;
    /* 0x01C */ BeatCard   entries[16];
} BeatCardManager; // Size: 0x8DC

BeatCard* func_ov006_020e74c8(BattleList* list, s32 suitId);

typedef char BeatCardSizeCheck[sizeof(BeatCard) == 0x8C ? 1 : -1];
typedef char BeatCardManagerSizeCheck[sizeof(BeatCardManager) == 0x8DC ? 1 : -1];
typedef char BeatCardDelayOffsetCheck[offsetof(BeatCardManager, comboDelay) == 0x15 ? 1 : -1];

#endif
