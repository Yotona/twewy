#ifndef TWEWY_BATTLE_PARTNER_BEAT_H
#define TWEWY_BATTLE_PARTNER_BEAT_H

#include "Battle/Core/BtlSprite.h"
#include "Engine/EasyTask.h"

extern const TaskHandle Tsk_BtlPlayer03;
extern const TaskHandle Tsk_BtlCard_Suit;

/// Beat's fusion features, by fusion level.
extern const TaskHandle Tsk_BtlFeat20;
extern const TaskHandle Tsk_BtlFeat21;
typedef struct {
    /* 0x00 */ s16 xy[3][2];
} BeatFeaturePositions; // Size: 0xC

/// The third fusion task record includes its right-hand spawn coordinates.
typedef struct {
    TaskHandle           handle;
    BeatFeaturePositions rightSpawnPositions;
} BeatFeatureTask;

extern const BeatFeatureTask Tsk_BtlFeat22;

struct BeatCardManager;

/**
 * @brief Draws one of Beat's cards in the command deck
 *
 * @param sprite The card sprite
 * @param anim The card: 16 is the combo card; on the ground, rank * 4 + suit, drawn as two halves
 * @param flipped TRUE to use the flipped animation
 * @param x Screen X of the card, in pixels
 * @param y Screen Y of the card, in pixels
 * @param spacing Distance between the two halves, in pixels
 */
void BtlPlayer03_DrawCard(BattleSprite* sprite, s32 anim, s32 flipped, s32 x, s32 y, s16 spacing);

/**
 * @brief Rolls how many more cards are drawn before the combo card comes up
 *
 * @param cards Beat's card state
 * @param redeal Unused
 */
void BtlPlayer03_ResetComboDelay(struct BeatCardManager* cards, s32 redeal);

/**
 * @brief Draws the next card of the command deck
 *
 * @param cards Beat's card state
 * @return 16 for the combo card; otherwise the deck card, or rank * 4 + suit when the partner is on the ground
 */
u16 BtlPlayer03_DrawNextCard(struct BeatCardManager* cards);

/**
 * @brief Checks for the Fusion Boost sticker
 *
 * @return TRUE when the sticker is equipped
 */
BOOL BtlPlayer03_HasFusionBoost(void);

/**
 * @brief Plays a command card: the combo card starts the tally, any other card deals one suit
 * (while jumping) or two suits onto the board
 *
 * @param anim The card, as returned by BtlPlayer03_DrawNextCard
 * @param x Board X of the card, in fx32 pixels
 * @param y Board Y of the card, in fx32 pixels
 * @param spacing Distance between the two halves, in pixels; its sign picks which half comes first
 */
void BtlCard_Suit_PlayCard(s32 anim, s32 x, s32 y, s32 spacing);

/**
 * @brief Spawns the skateboard effect of one of Beat's attacks
 *
 * @param animIndex The attack: 0 = combo hit, 1 = dash finisher (on the sub pool), 2 = air attack
 */
void BtlEff_Board_CreateTask(s16 animIndex);

/// Set once the third fusion has torn its display down; its bubbles stop with it.
extern s32 BtlFeat22_Ended[8];

/**
 * @brief Spawns one of the skater copies of the first fusion
 *
 * @param engine The screen it is drawn on (DISPLAY_MAIN or DISPLAY_SUB)
 * @param animIndex Its animation pair
 * @param x Start X, in fx32 pixels
 * @param y Start Y, in fx32 pixels
 * @param z Start height, in fx32 pixels
 * @param flip TRUE to mirror it horizontally
 */
void BtlFeat20_Multi_CreateTask(s32 engine, u16 animIndex, s32 x, s32 y, s32 z, s32 flip);

/**
 * @brief Spawns one of the shards of the second fusion
 *
 * @param screen The screen it flies across (DISPLAY_MAIN or DISPLAY_SUB)
 * @param row Row of its flight path, also its animation
 * @param column Column of its flight path
 * @param frame Spawn frame; later shards fly faster
 */
void BtlFeat21_Multi_CreateTask(u16 screen, u16 row, u16 column, u16 frame);

/**
 * @brief Spawns one of the bubbles of the third fusion
 *
 * @param x Start X, in fx32 pixels
 * @param y Start Y, in fx32 pixels
 * @param horizontalStep Horizontal speed, in fx32 pixels per frame
 */
void BtlFeat22_Awa_CreateTask(s32 x, s32 y, s32 horizontalStep);

#endif // TWEWY_BATTLE_PARTNER_BEAT_H
