#ifndef TWEWY_BATTLE_TASKS_BTLFEAT_H
#define TWEWY_BATTLE_TASKS_BTLFEAT_H

#include "Battle/Core/BtlActor.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include <nitro/types.h>

/// An enemy's actor state, saved before a Feat moves it and written back afterwards.
typedef struct BtlFeatEnmSnapshot {
    /* 0x00 */ BattleEnemyActor* unit;
    /* 0x04 */ BattleActor       actor;
    /* 0x80 */ union {
        u8 reserved[0x1C];
        // Per-enemy state while Beat's final fusion sweeps across the screen.
        struct {
            u16 caughtBySweep;
            u8  reserved_82[4];
            s16 sweepOffsetX;
            s16 reserved_88;
        } beatSweep;
    };
} BtlFeatEnmSnapshot; // Size: 0x9C

typedef void (*BtlFeatEnmSnapshotCallback)(s32, BtlFeatEnmSnapshot*, void*);

/**
 * @brief Spawns splash effects at random spots of both screens (`Tsk_BtlFeat_SplashEnm`)
 *
 * The task alternates between the screens and ends with the feature of the running special.
 *
 * @param start Frames between two splashes
 * @param count Splashes in total
 * @param sound Sound effect of every splash, -1 = none
 */
void BtlFeat_SplashEnm_Spawn(u16 start, u16 count, s32 sound);

/**
 * @brief Spawns a scrolling splash picture on BG layer 1 of a screen (`Tsk_BtlFeat_SplashBg`)
 *
 * The picture is redrawn with random flips each time it has scrolled by; the task ends with the feature of the
 * running special.
 *
 * @param screen   1 = the sub screen, anything else the main screen
 * @param group    Partner whose special pack the picture comes from: 0 = Shiki, 1 = Joshua, 2 = Beat
 * @param variant  Picture of the partner, 0..2
 * @param duration Frames the picture scrolls for
 */
void BtlFeat_SplashBg_Spawn(s32 screen, u16 group, u16 variant, u16 duration);

/**
 * @brief Saves the state of every enemy still standing on both screens, to be restored after a feature
 */
void BtlFeat_SaveEnmPos(void);

/**
 * @brief Writes the saved enemy states back and frees them
 */
void BtlFeat_RestoreEnmPos(void);

/**
 * @brief Gives every enemy on both screens the feature command, which halts it while a feature plays
 */
void BtlFeat_HaltEnm(void);

/**
 * @brief Calls `callback` on each saved enemy of one screen
 *
 * @param mode     1 = the enemies saved from the sub screen list, anything else the main screen list
 * @param callback Called with `mode`, the saved enemy and `args`
 * @param args     Passed through to `callback`
 */
void BtlFeat_ForEachEnmSnapshot(s32 mode, BtlFeatEnmSnapshotCallback callback, void* args);

#endif // TWEWY_BATTLE_TASKS_BTLFEAT_H
