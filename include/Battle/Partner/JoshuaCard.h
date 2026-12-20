#ifndef TWEWY_BATTLE_PARTNER_JOSHUACARD_H
#define TWEWY_BATTLE_PARTNER_JOSHUACARD_H

#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlSprite.h"

/// BtlNumberCard::flags
enum {
    NUMBER_CARD_SHOW_BACK        = 1 << 0,
    NUMBER_CARD_ANSWERED         = 1 << 1,
    NUMBER_CARD_ANSWER_ANIM_DONE = 1 << 2,
    NUMBER_CARD_CORRECT          = 1 << 3,
};

/// A number card, its two visual layers, and its intrusive list node.
typedef struct BtlNumberCard {
    /* 0x00 */ u16            number;
    /* 0x02 */ u16            variant;
    /* 0x04 */ BattleSprite   face;
    /* 0x64 */ BattleSprite   back;
    /* 0xC4 */ s16            visible;
    /* 0xC6 */ s16            phase;
    /* 0xC8 */ s16            timer;
    /* 0xCA */ u16            flags;
    /* 0xCC */ s16            index;
    /* 0xCE */ s16            x;
    /* 0xD0 */ s16            y;
    /* 0xD2 */ u16            unk_D2;
    /* 0xD4 */ s32            z;
    /* 0xD8 */ s16            delay;
    /* 0xDA */ u16            unk_DA;
    /* 0xDC */ BattleListNode node;
} BtlNumberCard; // Size: 0xE8

/// The five number cards on Joshua's board.
typedef struct BtlNumberCardMgr {
    /* 0x000 */ s16           index;
    /* 0x002 */ u16           unk_002;
    /* 0x004 */ BattleList    list;
    /* 0x00C */ BtlNumberCard cards[5];
} BtlNumberCardMgr; // Size: 0x494

/**
 * @brief Finds the number card at a board position
 *
 * @param mgr Joshua's card board
 * @param index Board position of the card
 * @return The card, or NULL if no card has that position
 */
BtlNumberCard* BtlPlayer02_FindCard(BtlNumberCardMgr* mgr, s16 index);

#endif // TWEWY_BATTLE_PARTNER_JOSHUACARD_H
