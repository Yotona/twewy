#ifndef TWEWY_BATTLE_CORE_BTLMOTION_H
#define TWEWY_BATTLE_CORE_BTLMOTION_H

#include "Battle/Core/BtlActor.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"

// Apply a fixed displacement each frame. Duration -1 terminates the script.
typedef struct Ov003ActorMotionStep {
    /* 0x0 */ s16     duration;
    /* 0x2 */ u16     padding;
    /* 0x4 */ BtlVec2 delta;
} Ov003ActorMotionStep; // Size: 0xC

typedef struct Ov003ActorMotion {
    /* 0x0 */ s16                         timer;
    /* 0x2 */ s16                         stepIndex;
    /* 0x4 */ const Ov003ActorMotionStep* steps;
    /* 0x8 */ BtlVec2                     delta;
} Ov003ActorMotion; // Size: 0x10

void func_ov003_020d415c(Ov003ActorMotion* motion, const Ov003ActorMotionStep* steps);
void func_ov003_020d4180(Ov003ActorMotion* motion);
void func_ov003_020d41f0(const Ov003ActorMotion* motion, BattleActor* actor);
// Disable the script without resetting the timer, step index or cached delta.
void func_ov003_020d4220(Ov003ActorMotion* motion);

#endif // TWEWY_BATTLE_CORE_BTLMOTION_H
