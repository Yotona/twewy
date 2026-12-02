#ifndef TWEWY_BATTLE_ENEMY_TASKS_BOSSEXP1_H
#define TWEWY_BATTLE_ENEMY_TASKS_BOSSEXP1_H

#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"

/// The four sprite animations the boss defeat burst task (`Tsk_BossExp1`) is started with, plus the actor it belongs to.
typedef struct BossExp1Anims {
    /* 0x00 */ BattleSpriteAnimation slots[4]; // [engine * 2 + group]
    /* 0xC0 */ BattleEnemyActor*     actor;
} BossExp1Anims;                               // Size: 0xC4

/// The boss defeat burst: replays the defeated boss's cut-in sprites across both screens.
extern const TaskHandle Tsk_BossExp1;

/**
 * @brief Sets the four animation slots of the boss defeat burst and rearms it
 *
 * @param anims The animations to copy
 */
void BossExp1_SetAnims(const BossExp1Anims* anims);

/**
 * @brief Fills all four animation slots of the boss defeat burst with one animation and rearms it
 *
 * @param anim The animation to copy
 */
void BossExp1_SetAllAnims(const BattleSpriteAnimation* anim);

/**
 * @brief Fills the animation slots of the boss defeat burst from an enemy and its partner and rearms it
 *
 * @param actor The defeated enemy; its partner, if any, takes the slots of the partner's screen
 */
void BossExp1_SetAnimsFromEnemy(BattleEnemyActor* actor);

/**
 * @brief Starts the boss defeat burst task once it is free and waits for it to finish
 *
 * Call once per frame.
 *
 * @param actor The defeated enemy
 * @return 0 once the burst is over, 1 while it is still pending or playing
 */
s32 BossExp1_Play(BattleEnemyActor* actor);

s32 BossExp1_IsRunning(void);

#endif // TWEWY_BATTLE_ENEMY_TASKS_BOSSEXP1_H
