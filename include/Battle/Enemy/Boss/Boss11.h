#ifndef TWEWY_BATTLE_ENEMY_BOSS_BOSS11_H
#define TWEWY_BATTLE_ENEMY_BOSS_BOSS11_H

#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include <nitro/fx.h>

struct BtlBossDoll_RG;

typedef void (*BtlBossDollRGCallback)(struct BtlBossDoll_RG*);

typedef struct BtlBossDoll_RG {
    /* 0x000 */ BattleActor           actor;
    /* 0x07C */ BattleSprite          sprites[2];
    /* 0x13C */ BattleActor*          owner;
    /* 0x140 */ u16*                  command;
    /* 0x144 */ s16                   unk_144;
    /* 0x146 */ u8                    unk_146[2];
    /* 0x148 */ s32                   unk_148;
    /* 0x14C */ s32                   unk_14C;
    /* 0x150 */ s32                   unk_150;
    /* 0x154 */ s16                   animSequence;
    /* 0x156 */ u8                    unk_156[2];
    /* 0x158 */ s32                   unk_158;
    /* 0x15C */ s32                   unk_15C;
    /* 0x160 */ s32                   unk_160;
    /* 0x164 */ Vec                   targetPosition;
    /* 0x170 */ u8                    unk_170[8];
    /* 0x178 */ s32                   zOffset;
    /* 0x17C */ u16                   angle;
    /* 0x17E */ u8                    unk_17E[2];
    /* 0x180 */ BtlBossDollRGCallback state;
    /* 0x184 */ s16                   stateStep;
    /* 0x186 */ s16                   stateTimer;
} BtlBossDoll_RG; // Size: 0x188

struct BtlBossPlayer01_RG;

typedef void (*BtlBossPlayer01RGCallback)(struct BtlBossPlayer01_RG*);

typedef struct BtlBossPlayer01_RG {
    /* 0x000 */ BattleEnemyActor          base;
    /* 0x1C0 */ s16                       unk_1C0;
    /* 0x1C2 */ s16                       unk_1C2;
    /* 0x1C4 */ u16                       unk_1C4;
    /* 0x1C6 */ u8                        unk_1C6[0x2];
    /* 0x1C8 */ s16                       unk_1C8;
    /* 0x1CA */ u8                        unk_1CA[0x2];
    /* 0x1CC */ s16                       unk_1CC;
    /* 0x1CE */ s16                       unk_1CE;
    /* 0x1D0 */ s16                       unk_1D0;
    /* 0x1D2 */ u8                        unk_1D2[0x2];
    /* 0x1D4 */ BtlBossPlayer01RGCallback unk_1D4;
    /* 0x1D8 */ s32                       unk_1D8;
} BtlBossPlayer01_RG; // Size: 0x1DC

// BtlBoss11.c
extern const BattleSpriteDesc* data_ov023_020f79a0[1];
extern const BattleSpriteDesc* data_ov023_020f79a4[4];

// BtlBoss11_UG.c
extern const TaskHandle Tsk_BtlBoss11_UG;
extern s32              data_ov023_020f7c60;

// BtlBossDoll_Eff.c
/**
 * @brief Spawns an effect of the doll on the sub screen.
 *
 * @param animIndex Animation to play.
 * @param owner     The doll the effect belongs to.
 * @return The new task's id.
 */
s32 BtlBossDoll_Eff_CreateTask(u16 animIndex, BtlBossDoll_RG* owner);

// BtlBossDoll_RG.c
/**
 * @brief Spawns the doll that fights beside the sub-screen boss.
 *
 * @param rg      The boss that owns the doll.
 * @param command Command word the boss gives the doll; the doll clears it once read.
 * @return The new task's id.
 */
s32 BtlBossDoll_RG_CreateTask(BtlBossPlayer01_RG* rg, u16* command);

// BtlBossPly01_Eff.c
/**
 * @brief Spawns the boss's summoning effect.
 *
 * @param rg The summoning boss.
 * @return The new task's id.
 */
s32 BtlBossPly01_Eff_CreateTask(BtlBossPlayer01_RG* rg);

// BtlBossPlayer01_RG.c
extern const BinIdentifier     data_ov023_020f776c;
extern const TaskHandle        Tsk_BtlBossPlayer01_RG;
extern const BattleSpriteDesc* data_ov023_020f7a24[1];

// BtlPiranha.c
/**
 * @brief Spawns one piranha on the sub screen.
 *
 * @param unused0 Unused.
 * @param index   Slot of the piranha.
 * @return The new task's id.
 */
s32 BtlPiranha_CreateTask(s32 unused0, s32 index);

// BtlFldBoss11_RG.c
extern const TaskHandle Tsk_BtlFldBoss11_RG;

// BtlFldBoss11_UG.c
extern const TaskHandle Tsk_BtlFldBoss11_UG;

#endif
