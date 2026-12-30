#ifndef TWEWY_BATTLE_ENEMY_BOSS_BOSS16_H
#define TWEWY_BATTLE_ENEMY_BOSS_BOSS16_H

#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"

// BtlBoss16.c
extern const BattleSpriteDesc* data_ov024_020f6bd4[3];
/**
 * @brief Runs Boss16's rapid-fire attack.
 *
 * @param actor    The attacking Noise.
 * @param attackId Attack id of the shot.
 * @param speed    Shot speed.
 * @param count    Number of shots.
 * @param interval Frames between shots.
 * @return FALSE once the attack has finished, TRUE while it runs.
 */
s32 func_ov024_020f3634(BattleNoiseActor* actor, u16 attackId, s32 speed, u16 count, u16 interval);

/**
 * @brief Runs Boss16's blossom attack: five shots spread in a circle.
 *
 * @param actor    The attacking Noise.
 * @param shotIds  Receives the ids of the five shot tasks.
 * @param attackId Attack id of the shots.
 * @return FALSE once the attack has finished, TRUE while it runs.
 */
s32 func_ov024_020f38e4(BattleNoiseActor* actor, s32* shotIds, u16 attackId);

/**
 * @brief Runs Boss16's jumping homing shot.
 *
 * @param actor        The attacking Noise.
 * @param attackId     Attack id of the shot.
 * @param initialSpeed Speed at launch.
 * @param targetSpeed  Speed the shot settles at.
 * @param turnFrames   Frames the shot keeps turning towards its target.
 * @param lifetime     Frames the shot lasts.
 * @return FALSE once the attack has finished, TRUE while it runs.
 */
s32 func_ov024_020f3b3c(BattleNoiseActor* actor, u16 attackId, s32 initialSpeed, s32 targetSpeed, u16 turnFrames,
                        s16 lifetime);

/**
 * @brief Gets how long Boss16 waits before it can recover HP again.
 *
 * @param actor The boss to check.
 * @return 60 seconds at no HP, up to 90 seconds at full HP, in frames.
 */
s16 func_ov024_020f3e68(BattleNoiseActor* actor);

// BtlBoss16_EffRecover.c
/**
 * @brief Spawns the HP recovery effect.
 *
 * @param actor The recovering boss.
 * @return The new task's id.
 */
s32 BtlBoss16_EffRecover_CreateTask(BattleNoiseActor* actor);

// BtlBoss16_RG.c
extern const TaskHandle Tsk_BtlBoss16_RG;
extern s32              gBoss16RecoveryTimer;

// BtlBoss16_UG.c
extern const TaskHandle Tsk_BtlBoss16_UG;

// BtlFeat30.c
extern const TaskHandle Tsk_BtlFeat30;

#endif
