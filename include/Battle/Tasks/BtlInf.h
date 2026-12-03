#ifndef TWEWY_BATTLE_TASKS_BTLINF_H
#define TWEWY_BATTLE_TASKS_BTLINF_H

#include "Engine/EasyTask.h"

/// The charge-command panel: the current charge step, its progress, the next step's length and a star.
extern const TaskHandle Tsk_BtlInf_Star;

/// The exp panel, shown for three seconds whenever the exp needed for the next level changes.
extern const TaskHandle Tsk_BtlInf_Exp;

/// The "Auto" HUD label.
extern const TaskHandle Tsk_BtlInf_Auto;

/// The battle clock, showing the clear time as mm:ss.hh.
extern const TaskHandle Tsk_BtlInf_Timer;

/**
 * @brief Spawns the value display
 *
 * @param pool The task pool to spawn the display in
 * @param ... `const u16*` pairs (main screen value, sub screen value), either of which may be NULL,
 *            terminated by a NULL pair
 * @return Task ID if successful, -1 otherwise
 */
s32 BtlInf_ShowVal_Spawn(TaskPool* pool, ...);

#endif // TWEWY_BATTLE_TASKS_BTLINF_H
