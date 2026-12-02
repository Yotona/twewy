#ifndef TWEWY_BATTLE_PSYCH_BTLCAMERASHAKE_H
#define TWEWY_BATTLE_PSYCH_BTLCAMERASHAKE_H

#include "Battle/Core/BtlStage.h"

/// The camera shake animation driven through the battle camera views.
typedef struct BattleCameraShake {
    /* 0x00 */ s32          axis;   // 0 = the offset moves the view vertically, 1 = horizontally
    /* 0x04 */ BattleStage* camera;
    /* 0x08 */ s32          timer;  // -1 = idle
    /* 0x0C */ s32          period; // frames between direction flips
    /* 0x10 */ s32          dir;    // 1 = negative offset
    /* 0x14 */ s32          offset; // 0x1000 = 1 pixel
} BattleCameraShake;                // Size: 0x18

/**
 * @brief Binds a camera shake to one of the battle views and stops it
 *
 * @param obj The camera shake
 * @param stage Which battle view to shake: 0 = main screen, 1 = sub screen
 * @param axis 0 = shake vertically, 1 = horizontally
 */
void BtlCameraShake_Bind(BattleCameraShake* obj, s32 stage, s32 axis);

/**
 * @brief Starts shaking
 *
 * @param obj The camera shake
 * @param period Frames between direction flips
 * @param offset The starting offset, 0x1000 = 1 pixel
 */
void BtlCameraShake_Start(BattleCameraShake* obj, s32 period, s32 offset);

/**
 * @brief Advances a camera shake by one frame
 *
 * Flips the direction every `period` frames, jitters the other axis by up to a pixel, and moves the offset by
 * `delta` within `min`..`max`.
 *
 * @param obj The camera shake
 * @param delta Change of the offset this frame, 0x1000 = 1 pixel
 * @param min Smallest offset, 0x1000 = 1 pixel
 * @param max Largest offset, 0x1000 = 1 pixel
 * @return 1 when the offset hit `min` or `max` this frame
 */
s32 BtlCameraShake_Update(BattleCameraShake* obj, s32 delta, s32 min, s32 max);

/**
 * @brief Puts the shaken view back in place
 *
 * @param obj The camera shake
 */
void BtlCameraShake_Reset(BattleCameraShake* obj);

#endif // TWEWY_BATTLE_PSYCH_BTLCAMERASHAKE_H
