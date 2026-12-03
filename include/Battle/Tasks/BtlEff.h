#ifndef TWEWY_BATTLE_TASKS_BTLEFF_H
#define TWEWY_BATTLE_TASKS_BTLEFF_H

#include "Battle/Core/BtlSprite.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include <nitro/fx.h>

/// A one-shot effect sprite at a world position.
typedef struct BattleEffect {
    /* 0x00 */ BattleSprite sprite;
    /* 0x60 */ Vec          position; // world position, 0x1000 = 1 pixel
    /* 0x6C */ s32          active;   // the sprite is still playing
} BattleEffect;                       // Size: 0x70

/// The task data of a hit effect.
typedef struct BattleHitEffect {
    /* 0x00 */ u8           kind; // the hit effect record it was spawned from
    /* 0x01 */ u8           padding[3];
    /* 0x04 */ BattleEffect effect;
} BattleHitEffect; // Size: 0x74

/// The sprite resources of one generic effect id.
typedef struct BattleEffectParams {
    /* 0x00 */ BattleSpriteAnim anim;
    /* 0x08 */ u16              pack;
    /* 0x0A */ u16              charTiles;    // char VRAM to reserve, in 32-byte units
    /* 0x0C */ u16              paletteEntry; // palette data entry
    /* 0x0E */ u16              padding;
    /* 0x10 */ s32              unused;
} BattleEffectParams; // Size: 0x14

/// The sprite resources, screen and sound of one hit effect record.
typedef struct BattleHitParams {
    /* 0x00 */ BattleSpriteAnim anim;
    /* 0x08 */ u16              engine;
    /* 0x0A */ u16              pack;
    /* 0x0C */ u16              charTiles;    // char VRAM to reserve, in 32-byte units
    /* 0x0E */ u16              paletteEntry; // palette data entry
    /* 0x10 */ SndMgrSeIdx      sound;
} BattleHitParams;                            // Size: 0x14

/// The level-up effect shown over the partner when the battle level rises.
extern const TaskHandle Tsk_BtlEff_LvUp;

/**
 * @brief Spawns a generic effect
 *
 * Ignored once ten effects are already live on that screen.
 *
 * @param engine The screen to show it on
 * @param id The effect id
 * @param x World x position, 0x1000 = 1 pixel
 * @param y World y position, 0x1000 = 1 pixel
 * @param z World z position, 0x1000 = 1 pixel
 * @param flip TRUE to mirror the effect horizontally
 */
void BtlEff_Spawn(DisplayEngine engine, s32 id, s32 x, s32 y, s32 z, s32 flip);

/**
 * @brief Spawns a hit effect
 *
 * The screen comes from the effect's record. Ignored once ten effects are already live on that screen.
 *
 * @param id The hit effect record
 * @param x World x position, 0x1000 = 1 pixel
 * @param y World y position, 0x1000 = 1 pixel
 * @param z World z position, 0x1000 = 1 pixel
 * @param flip TRUE to mirror the effect horizontally
 */
void BtlEff_Hit_Spawn(u8 id, s32 x, s32 y, s32 z, s32 flip);

/**
 * @brief Spawns the warp effect that trails the display actor from its old position to its new one
 *
 * @param engine The screen to show it on
 * @param x Old world x position, 0x1000 = 1 pixel
 * @param y Old world y position, 0x1000 = 1 pixel
 * @param z Old world z position, 0x1000 = 1 pixel
 */
void BtlEff_Warp_Spawn(DisplayEngine engine, s32 x, s32 y, s32 z);

/**
 * @brief Spawns the sword-slash effect over the player
 *
 * @param animIndex The slash animation to play (0-9)
 */
void BtlEff_Sword_Spawn(s16 animIndex);

/**
 * @brief Spawns the death burst of a defeated enemy
 *
 * When the burst ends with `playVoice` set, the screen's fighter calls out and is recorded as the one who finished
 * the battle.
 *
 * @param engine The screen to show it on
 * @param x World x position, 0x1000 = 1 pixel
 * @param y World y position, 0x1000 = 1 pixel
 * @param z World z position, 0x1000 = 1 pixel
 * @param playVoice TRUE to play the finishing voice line once the burst is over
 */
void BtlEff_Dead_Spawn(s32 engine, s32 x, s32 y, s32 z, s32 playVoice);

/**
 * @brief Spawns a splash of particles that burst out of one point
 *
 * A dependent splash only spawns once per arming of `BATTLE_FLAG_AURA_SPLASH` and pauses during specials and feats.
 *
 * @param engine 1 for the sub screen (the partner's particles), 2 for the main screen
 * @param x World x position, 0x1000 = 1 pixel
 * @param y World y position, 0x1000 = 1 pixel
 * @param z World z position, 0x1000 = 1 pixel
 * @param count The number of particles, at most 16
 * @param independent TRUE to always spawn and keep playing through specials and feats
 */
void BtlEff_Splash_Spawn(s32 engine, s32 x, s32 y, s32 z, s16 count, s32 independent);

/**
 * @brief Spawns the charge star effect around a touch actor
 *
 * @param level The charge level (1-3); sets how many trail sparks fly (3-5)
 * @param owner The actor the star and its sparks home in on
 * @return The task id, or -1 when the task could not be created
 */
s32 BtlEff_Star_Spawn(s32 level, BattleBadgeActor* owner);

#endif // TWEWY_BATTLE_TASKS_BTLEFF_H
