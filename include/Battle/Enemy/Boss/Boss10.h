#ifndef TWEWY_BATTLE_ENEMY_BOSS_BOSS10_H
#define TWEWY_BATTLE_ENEMY_BOSS_BOSS10_H

#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include <nitro/fx.h>

typedef struct BtlBoss10EffectParams {
    BattleEnemyActor* owner;
} BtlBoss10EffectParams;

typedef struct BtlBoss10Effect {
    /* 0x00 */ BattleSprite      sprite;
    /* 0x60 */ BattleEnemyActor* owner;
    /* 0x64 */ Vec               position;
    /* 0x70 */ s32               timer;
    /* 0x74 */ u8                unk_74[8];
} BtlBoss10Effect; // Size: 0x7C

// BtlBoss10.c
extern const BinIdentifier     data_ov022_020f538c;
extern const BattleSpriteDesc  data_ov022_020f54bc;
extern const BattleSpriteDesc* data_ov022_020f5a60[6];
/**
 * @brief Ends the battle through its scripted goal once the clear time passes 1980 frames.
 */
void func_ov022_020f1080(void);

// BtlBoss10_EffDash.c
/**
 * @brief Spawns the dash effect.
 *
 * @param owner The dashing boss.
 * @return The new task's id.
 */
s32 BtlBoss10_EffDash_CreateTask(BattleEnemyActor* owner);

// BtlBoss10_EffJump.c
/**
 * @brief Spawns the jump effect.
 *
 * @param owner The jumping boss.
 * @return The new task's id.
 */
s32 BtlBoss10_EffJump_CreateTask(BattleEnemyActor* owner);

// BtlBoss10_EffBack.c
/**
 * @brief Spawns the back-step effect.
 *
 * @param owner The boss stepping back.
 * @return The new task's id.
 */
s32 BtlBoss10_EffBack_CreateTask(BattleEnemyActor* owner);

// BtlBoss10_EffRush.c
/**
 * @brief Spawns the rush effect, which follows the boss until it leaves the screen.
 *
 * @param owner The rushing boss.
 * @return The new task's id.
 */
s32 BtlBoss10_EffRush_CreateTask(BattleEnemyActor* owner);

// BtlBoss10_RG.c
extern const TaskHandle Tsk_BtlBoss10_RG;

// BtlBoss10_UG.c
extern const TaskHandle Tsk_BtlBoss10_UG;

#endif
