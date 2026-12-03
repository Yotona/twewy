#ifndef TWEWY_BATTLE_TASKS_BTLAURA_H
#define TWEWY_BATTLE_TASKS_BTLAURA_H

#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlSprite.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"

struct BattleNoiseActor;

/// One sparkle of the aura's trail or glint, linked into the aura's free or live particle list.
typedef struct BtlAuraParticle {
    /* 0x00 */ BattleSprite   sprite;
    /* 0x60 */ BattleListNode node;
} BtlAuraParticle; // Size: 0x6C

/// One of the sixteen sparks the catch burst throws out in a ring.
typedef struct BtlAuraSpark {
    /* 0x00 */ BattleSprite sprite;
    /* 0x60 */ s32          angle; // direction the spark flies in, 0x10000 = a full turn
    /* 0x64 */ s32          speed; // distance moved outward every frame, 0 = stays where it spawned
    /* 0x68 */ s32          x;
    /* 0x6C */ s32          y;
} BtlAuraSpark; // Size: 0x70

/// The task data of the catch burst: the player-side `Tsk_BtlAuraSub` and the enemy-side `Tsk_BtlEnmAuraSub`.
typedef struct BtlAuraSub {
    /* 0x000 */ BattleSprite flash;      // the flash at the catch point
    /* 0x060 */ BtlAuraSpark sparks[16];
    /* 0x760 */ s32          x;          // catch point on its screen, 0x1000 = 1 pixel
    /* 0x764 */ s32          y;
    /* 0x768 */ s32          flashScale; // 0x1000 = full size, 0 = hidden
    /* 0x76C */ s16          flashTimer; // frames left of the flash growing in
    /* 0x76E */ s16          pad_76E;
    /* 0x770 */ s32          alive;      // any spark still animating
} BtlAuraSub;                            // Size: 0x774

/// Parameters `BtlAuraSub_CreateTask` / `BtlEnmAuraSub_Spawn` hand to the new burst task.
typedef struct BtlAuraSubArgs {
    /* 0x00 */ s32 x;
    /* 0x04 */ s32 y;
} BtlAuraSubArgs;

/// The aura (the in-game light puck) passed between the player and the partner: a finisher throws it to the other character,
/// and whoever holds it deals boosted finisher damage (`Battle::auraRate`) until its hold time runs out.
extern const TaskHandle Tsk_BtlAura;

/**
 * @brief Spawns the catch burst: a flash and a ring of sparks where the aura lands
 *
 * @param x Battle-space x of the catch point, 0x1000 = 1 pixel
 * @param y Battle-space y of the catch point, 0x1000 = 1 pixel; 0..192 px is the sub screen, 192..384 px the main
 *          screen
 */
void BtlAuraSub_CreateTask(s32 x, s32 y);

#endif // TWEWY_BATTLE_TASKS_BTLAURA_H
