#ifndef TWEWY_BATTLE_ENEMY_TASKS_BTLENM004_BLINK_H
#define TWEWY_BATTLE_ENEMY_TASKS_BTLENM004_BLINK_H

#include "Battle/Enemy/BtlEnmMgr.h"

/// Starts the blink streak of `owner` along `dir` in five lengths, 2 to 6 steps long.
void func_ov003_020cb0b4(BattleNoiseActor* owner, Vec* dir, s32 reverse);

#endif // TWEWY_BATTLE_ENEMY_TASKS_BTLENM004_BLINK_H
