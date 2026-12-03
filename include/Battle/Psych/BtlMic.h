#ifndef TWEWY_BATTLE_PSYCH_BTLMIC_H
#define TWEWY_BATTLE_PSYCH_BTLMIC_H

#include <nitro/types.h>

typedef struct BtlMicInput BtlMicInput;

/// Request consumed by the asynchronous microphone sampler.
typedef struct BtlMicSampling {
    /* 0x00 */ u32 type;
    /* 0x04 */ s8* buffer;
    /* 0x08 */ u32 size;
    /* 0x0C */ u32 rate;
    /* 0x10 */ u32 loop;
    /* 0x14 */ void (*callback)(s32 result, BtlMicInput* input);
    /* 0x18 */ BtlMicInput* callbackArg;
} BtlMicSampling; // Size: 0x1C

/// The battle's microphone state.
struct BtlMicInput {
    /* 0x00 */ s8             samples[32];
    /* 0x20 */ BtlMicSampling sampling;
    /* 0x3C */ s32            detected; // a sample of the last buffer was loud
    /* 0x40 */ u8             cooldown; // frames before detection is reported
    /* 0x41 */ u8             pad_41[3];
}; // Size: 0x44

/**
 * @brief Starts sampling the microphone into the battle's sample buffer
 */
void BtlMic_Init(void);

/**
 * @brief Creates the microphone sampler task in the common pool
 */
void BtlMic_CreateTask(void);

/**
 * @brief Reports whether the microphone picked up a loud enough sound
 *
 * @return 1 when the last sample buffer held a loud sample, 0 otherwise or while the start-up cooldown runs
 */
s32 BtlMic_IsSoundDetected(void);

/**
 * @brief Reports whether all six pins of the 212..217 set are equipped (upgrades some psych attacks)
 *
 * Duplicates of a pin count once.
 *
 * @return TRUE when every pin 212..217 is in the equipped badge list, FALSE otherwise
 */
BOOL BtlMic_HasFullPinSet(void);

s32  func_020405d4(void);
void func_02040770(BtlMicSampling* sampling);
s32  func_02040ac0(void);
void func_02041030(s32);
void func_02041048(s32);

#endif // TWEWY_BATTLE_PSYCH_BTLMIC_H
