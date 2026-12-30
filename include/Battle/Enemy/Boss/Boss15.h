#ifndef TWEWY_BATTLE_ENEMY_BOSS_BOSS15_H
#define TWEWY_BATTLE_ENEMY_BOSS_BOSS15_H

#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"

// BtlBoss15.c
extern const BattleSpriteDesc* data_ov024_020f6ba0[3];
/**
 * @brief Tells whether a boss and its partner form one of the mixed Boss15 and Boss16 pairs.
 *
 * @param enemy Either boss of the pair.
 * @return TRUE for a mixed pair.
 */
s32 func_ov024_020f1080(BattleEnemyActor* enemy);

/**
 * @brief Tells whether a boss uses its third form.
 *
 * @param actor The boss to check.
 * @return TRUE for the third form.
 */
s32 func_ov024_020f10d8(BattleNoiseActor* actor);

/**
 * @brief Runs Boss15's rapid-fire attack.
 *
 * @param actor    The attacking Noise.
 * @param attackId Attack id of the shot.
 * @param speed    Shot speed.
 * @param count    Number of shots.
 * @param interval Frames between shots.
 * @return FALSE once the attack has finished, TRUE while it runs.
 */
s32 func_ov024_020f1168(BattleNoiseActor* actor, u16 attackId, s32 speed, u16 count, u16 interval);

/**
 * @brief Runs Boss15's attack that sets shots circling around it.
 *
 * @param actor      The attacking Noise.
 * @param attackId   Attack id of the shot.
 * @param angleStep  How far the shots turn each frame.
 * @param lifetime   Frames the shots last.
 * @param timerLimit Frames the boss stays in its pose.
 * @return FALSE once the attack has finished, TRUE while it runs.
 */
s32 func_ov024_020f15ec(BattleNoiseActor* actor, u16 attackId, u16 angleStep, s16 lifetime, s16 timerLimit);

/**
 * @brief Runs Boss15's spread shot aimed at its target.
 *
 * @param actor    The attacking Noise.
 * @param taskIds  Receives the ids of the shot tasks.
 * @param attackId Attack id of the shots.
 * @param speed    Shot speed.
 * @param spread   Angle between shots.
 * @param accel    Acceleration of the shots.
 * @return FALSE once the attack has finished, TRUE while it runs.
 */
s32 func_ov024_020f17f8(BattleNoiseActor* actor, s32* taskIds, u16 attackId, s32 speed, s32 spread, s32 accel);

/**
 * @brief Runs Boss15's jumping charged shot, which bursts into a second one.
 *
 * @param actor     The attacking Noise.
 * @param desc      Receives the sprite of the second shot.
 * @param attackId  Attack id of the first shot.
 * @param attackId2 Attack id of the second shot.
 * @param speed     Shot speed.
 * @return FALSE once the attack has finished, TRUE while it runs.
 */
s32 func_ov024_020f1bac(BattleNoiseActor* actor, BattleSpriteDesc* desc, u16 attackId, u16 attackId2, s32 speed);

// BtlBoss15_RG.c
extern const TaskHandle Tsk_BtlBoss15_RG;

// BtlBoss15_UG.c
extern const TaskHandle Tsk_BtlBoss15_UG;

#endif
