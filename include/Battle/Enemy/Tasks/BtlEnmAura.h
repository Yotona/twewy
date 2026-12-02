#ifndef TWEWY_BATTLE_ENEMY_TASKS_BTLENMAURA_H
#define TWEWY_BATTLE_ENEMY_TASKS_BTLENMAURA_H

#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/File/BinMgr.h"

/// The enemy-side aura, shared by the main-screen `Tsk_btlEnmAura` and its catch burst `Tsk_BtlEnmAuraSub`.
typedef struct BtlEnmAuraState {
    /* 0x00 */ struct BattleNoiseActor* ownerMain; // actor whose height sets the main-screen depth
    /* 0x04 */ struct BattleNoiseActor* ownerSub;  // actor whose height sets the sub-screen depth
    /* 0x08 */ u16                      request;   // 1 = pass to the main-screen owner, 2 = to the sub-screen owner
    /* 0x0A */ u8                       unk_0A[0x2];
    /* 0x0C */ s32                      activeMain;
    /* 0x10 */ s32                      activeSub;
    /* 0x14 */ s16                      passCount;    // passes in the current chain
    /* 0x16 */ s16                      passCooldown; // frames until the next pass may be requested
    /* 0x18 */ s16                      scale;        // per-cent scale of the holder's attack
} BtlEnmAuraState;                                    // Size: 0x1C

extern BtlEnmAuraState gBtlEnmAura;

/// The sprite resource of the enemy aura (`Apl_Mor/Grp_BtlEnmAura.bin`).
extern const BinIdentifier Iden_BtlEnmAura;

/**
 * @brief Starts the main-screen enemy aura of `owner` and its partner
 *
 * @param owner Enemy that owns the aura on the main screen; its partner owns the sub-screen side
 */
void btlEnmAura_Spawn(struct BattleNoiseActor* owner);

/**
 * @brief Requests that the enemy aura is passed to the other owner
 *
 * Does nothing while `BtlEnmAuraState::passCooldown` runs, or while a pass chain is going and the aura is not held
 * on the unit's side.
 *
 * @param unit Enemy that throws the aura; its screen picks the direction (`BtlEnmAuraState::request`)
 */
void BtlEnmAura_RequestPass(struct BattleNoiseActor* unit);

/**
 * @brief The unit's attack value, scaled by the aura's per-cent scale while the aura is engaged
 *
 * @param unit Enemy whose attack value is read
 * @return The attack value, multiplied by `BtlEnmAuraState::scale` per cent while the aura is engaged on the unit's
 *         side
 */
s16 BtlEnmAura_GetAttack(struct BattleNoiseActor* unit);

/**
 * @brief Spawns the enemy-side catch burst
 *
 * @param x Battle-space x of the catch point, 0x1000 = 1 pixel
 * @param y Battle-space y of the catch point, 0x1000 = 1 pixel
 */
void BtlEnmAuraSub_Spawn(s32 x, s32 y);

#endif // TWEWY_BATTLE_ENEMY_TASKS_BTLENMAURA_H
