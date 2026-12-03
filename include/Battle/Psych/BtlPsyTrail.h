#ifndef TWEWY_BATTLE_PSYCH_BTLPSYTRAIL_H
#define TWEWY_BATTLE_PSYCH_BTLPSYTRAIL_H

#include "Battle/Core/BtlSprite.h"
#include "Battle/Psych/BtlPsyMgr.h"

/// The stylus stroke a trail-drawn psych records and draws.
typedef struct BattlePsychTrail {
    /* 0x000 */ s32          state;
    /* 0x004 */ s32          count;          // points recorded
    /* 0x008 */ s16          points[120][2]; // screen pixels
    /* 0x1E8 */ BattleSprite spriteA;
    /* 0x248 */ BattleSprite spriteB;
    /* 0x2A8 */ s32          scale;  // 20.12 fixed point
    /* 0x2AC */ s16          pivotX; // centre of a valid loop, screen pixels
    /* 0x2AE */ s16          pivotY;
} BattlePsychTrail;                  // Size: 0x2B0

/// Task data of a trail-drawn psych: its effect plus the stroke.
typedef struct BattlePsychTrailTask {
    /* 0x000 */ BattlePsych*     effect;
    /* 0x004 */ BattlePsychTrail trail;
} BattlePsychTrailTask; // Size: 0x2B4

/**
 * @brief Starts an empty stroke and loads its two sprites
 *
 * @param effect The stroke
 */
void BtlPsyTrail_Init(BattlePsychTrail* effect);

/**
 * @brief Records the stylus while it is dragged and advances the stroke's sprites
 *
 * @param effect The stroke
 * @return 0 once the stroke is finished
 */
s32 BtlPsyTrail_Update(BattlePsychTrail* effect);

/**
 * @brief Draws the stroke
 *
 * @param effect The stroke
 */
void BtlPsyTrail_Render(BattlePsychTrail* effect);

/**
 * @brief Releases the stroke's sprites
 *
 * @param effect The stroke
 */
void BtlPsyTrail_Release(BattlePsychTrail* effect);

/**
 * @brief Checks whether the stroke is a closed, round loop, and stores its centre in `pivotX`/`pivotY`
 *
 * @param effect The stroke
 * @return 1 for a valid loop, 0 otherwise
 */
s32 BtlPsyTrail_IsValidStroke(BattlePsychTrail* effect);

#endif // TWEWY_BATTLE_PSYCH_BTLPSYTRAIL_H
