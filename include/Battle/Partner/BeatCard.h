#ifndef TWEWY_BATTLE_PARTNER_BEATCARD_H
#define TWEWY_BATTLE_PARTNER_BEATCARD_H

#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlSprite.h"

/// What a suit card on the board is doing.
typedef enum BeatCardState {
    BEAT_CARD_IDLE     = 0,
    BEAT_CARD_SLIDING  = 1, // moving to its sort-key position
    BEAT_CARD_SCORING  = 2, // part of a scored run, playing its match animation
    BEAT_CARD_LAUNCHED = 3, // flung off the board after the tally
    BEAT_CARD_HIT      = 4, // hit by the timeout sweep
    BEAT_CARD_SPENT    = 5, // ready to go back to the free list
} BeatCardState;

/// BeatCardManager::flags
typedef enum BeatCardFlags {
    BEAT_CARD_FLAG_TALLY   = 1 << 0, // the finisher card was played: score the board
    BEAT_CARD_FLAG_TIMEOUT = 1 << 1, // the sweep reached the board before the finisher
    BEAT_CARD_FLAG_MOVING  = 1 << 2, // cards are sliding to make room for new ones
} BeatCardFlags;

/// One suit card and its position in the deck's render order.
typedef struct BeatCard {
    /* 0x00 */ u16            animId;
    /* 0x02 */ s16            order; // stacking order used for the depth sort
    /* 0x04 */ BattleSprite   sprite;
    /* 0x64 */ u16            state; // BeatCardState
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
    /* 0x010 */ u16        flags; // BeatCardFlags
    /* 0x012 */ s16        order;
    /* 0x014 */ s8         count;
    /* 0x015 */ s8         comboDelay;
    /* 0x016 */ u8         pad_16[2];
    /* 0x018 */ s32        sweepSpeed; // per-frame speed of the timeout sweep, 0x1000 = 1 pixel
    /* 0x01C */ BeatCard   entries[16];
} BeatCardManager;                     // Size: 0x8DC

BeatCard* BtlPlayer03_FindCard(BattleList* list, s32 suitId);

/**
 * @brief Pushes the cards on the board apart to make room for new ones
 *
 * Every card at `minOrder` or deeper moves back by `delta`, all cards start sliding to their new
 * positions and BEAT_CARD_FLAG_MOVING is set until the new cards are dealt.
 *
 * @param minOrder First stacking order that moves back
 * @param delta Number of cards being added
 */
void BtlCmd_Suit_MakeRoom(s16 minOrder, s32 delta);

/**
 * @brief Creates a task that slides one suit card onto the board
 *
 * @param animId Suit of the card
 * @param x Start position, 0x1000 = 1 pixel
 * @param y Start position, 0x1000 = 1 pixel
 * @param order Stacking order the card is dealt at
 * @param startOrder Number of cards on the board once it lands, used for its target position
 * @param active TRUE to deal the card, FALSE when the board is full and the card is dropped
 */
void BtlCmd_Suit_CreateTask(s32 animId, s32 x, s32 y, s16 order, s16 startOrder, BOOL active);

#endif // TWEWY_BATTLE_PARTNER_BEATCARD_H
