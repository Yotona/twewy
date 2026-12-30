#ifndef TWEWY_BATTLE_ENEMY_BOSS_BOSS04_H
#define TWEWY_BATTLE_ENEMY_BOSS_BOSS04_H

#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include "Engine/File/DatMgr.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include "SpriteMgr.h"
#include <nitro/fx.h>

typedef struct OamCellPos {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
} OamCellPos; // Size: 0x4

typedef struct OamCellBounds {
    /* 0x0 */ s32 left;
    /* 0x4 */ s32 top;
    /* 0x8 */ s32 right;
    /* 0xC */ s32 bottom;
} OamCellBounds; // Size: 0x10

/// A sprite drawn through a BG layer: the cell graphics are copied into BG character/screen blocks instead of OAM.
typedef struct Ov019BgSprite {
    /* 0x0000 */ Sprite        sprite;
    /* 0x0040 */ u8            screenStorage[0x1004]; // BgResourceData header followed by generated screen bytes
    /* 0x1044 */ s32           bgLayer;
    /* 0x1048 */ u32           paletteSlotType;
    /* 0x104C */ u16           paletteStart;
    /* 0x104E */ u16           paletteCount;
    /* 0x1050 */ BgResource*   screenRes;
    /* 0x1054 */ BgResource*   charRes;
    /* 0x1058 */ OamCellBounds bounds;
    /* 0x1068 */ s32           paletteLoaded;
} Ov019BgSprite; // Size: 0x106C

/// Spawn arguments of Boss04's effect tasks: the actor that spawns them and where.
typedef struct BtlBoss04EffectArgs {
    /* 0x0 */ BattleEnemyActor* owner;
    /* 0x4 */ Vec*              position;
} BtlBoss04EffectArgs;

/// BtlBoss04EffectArgs plus which variant of the effect to spawn.
typedef struct BtlBoss04EffectVariantArgs {
    /* 0x0 */ BattleEnemyActor* owner;
    /* 0x4 */ Vec*              position;
    /* 0x8 */ s32               variant;
} BtlBoss04EffectVariantArgs;

/// Load parameters of an Ov019BgSprite: its sprite animation plus the BG layer and palette placement.
typedef struct Ov019BgSpriteParams {
    /* 0x00 */ SpriteAnimation anim;
    /* 0x2C */ s32             bgLayer;
    /* 0x30 */ u32             paletteSlotType;
    /* 0x34 */ u16             paletteStart;
} Ov019BgSpriteParams; // Size: 0x38

struct BtlBoss04_RG;

typedef void (*BtlBoss04RGCallback)(struct BtlBoss04_RG*);

typedef struct BtlBoss04_RG {
    /* 0x000 */ BattleEnemyActor    base;
    /* 0x1C0 */ BattleStage*        unk_1C0;
    /* 0x1C4 */ s32                 unk_1C4;
    /* 0x1C8 */ u8                  unk_1C8[0x4];
    /* 0x1CC */ s32                 unk_1CC;
    /* 0x1D0 */ BtlBoss04RGCallback unk_1D0;
    /* 0x1D4 */ s32                 unk_1D4;
    /* 0x1D8 */ Ov019BgSprite       bgSprites[2];
} BtlBoss04_RG; // Size: 0x22B0

struct BtlBoss04_UG;

typedef void (*BtlBoss04UGCallback)(struct BtlBoss04_UG*);

typedef struct BtlBoss04_UG {
    /* 0x000 */ BattleEnemyActor     base;
    /* 0x1C0 */ BattleSprite         sprites[3];
    /* 0x2E0 */ Ov019BgSprite        bgSprite;
    /* 0x134C */ BattleStage*        unk_134C;
    /* 0x1350 */ Data*               unk_1350;
    /* 0x1354 */ Data*               unk_1354[3];
    /* 0x1360 */ void*               unk_1360;
    /* 0x1364 */ PaletteResource*    unk_1364;
    /* 0x1368 */ s32                 unk_1368;
    /* 0x136C */ s32                 unk_136C;
    /* 0x1370 */ s32                 unk_1370;
    /* 0x1374 */ s32                 unk_1374;
    /* 0x1378 */ BtlBoss04UGCallback unk_1378;
    /* 0x137C */ s32                 unk_137C;
    /* 0x1380 */ s32                 unk_1380;
    /* 0x1384 */ u32                 unk_1384;
    /* 0x1388 */ s32                 unk_1388;
} BtlBoss04_UG; // Size: 0x138C

// BtlBoss04.c
extern const BinIdentifier     BtlBoss04_Idens[9];
extern const BattleSpriteAnim  data_ov019_020fa190[29];
extern const BattleSpriteAnim  data_ov019_020fa278[6];
extern const BattleSpriteDesc* data_ov019_020fa7a0[1];
extern s8                      gBoss04DamageLevel; // 0 to 3, one step per 10 damage
extern s32                     gBoss04IsAltForm;
extern s32                     gBoss04LightningEnabled;
extern s32                     gBoss04LightningFlash;

// BtlBoss04_EffPunch.c
/**
 * @brief Spawns the shock wave of a ground punch.
 *
 * @param ug The attacking boss.
 * @param x  Field X, 20.12 fixed point.
 * @param y  Field Y.
 * @param z  Field Z.
 * @return The new task's id.
 */
s32 BtlBoss04_EffPunch_CreateTask(BtlBoss04_UG* ug, s32 x, s32 y, s32 z);

// BtlBoss04_EffLightBallLrg.c
/**
 * @brief Spawns the large light ball.
 *
 * @param enemy The attacking boss.
 * @param x     Field X, 20.12 fixed point.
 * @param y     Field Y.
 * @param z     Field Z.
 * @return The new task's id.
 */
s32 BtlBoss04_EffLightBallLrg_CreateTask(BattleEnemyActor* enemy, s32 x, s32 y, s32 z);

// BtlBoss04_EffLightBallSml_RG.c
/**
 * @brief Spawns a small sub-screen light ball of the first kind.
 *
 * @param rg The attacking boss.
 * @param x  Field X, 20.12 fixed point.
 * @param y  Field Y.
 * @param z  Field Z.
 * @return The new task's id.
 */
s32 BtlBoss04_EffLightBallSml_RG_CreateTaskVariant0(BtlBoss04_RG* rg, s32 x, s32 y, s32 z);

/**
 * @brief Spawns a small sub-screen light ball of the second kind.
 *
 * @param rg The attacking boss.
 * @param x  Field X, 20.12 fixed point.
 * @param y  Field Y.
 * @param z  Field Z.
 * @return The new task's id.
 */
s32 BtlBoss04_EffLightBallSml_RG_CreateTaskVariant1(BtlBoss04_RG* rg, s32 x, s32 y, s32 z);

// BtlBoss04_EffLightBallSml_UG.c
/**
 * @brief Spawns a small main-screen light ball of the first kind.
 *
 * @param ug The attacking boss.
 * @param x  Field X, 20.12 fixed point.
 * @param y  Field Y.
 * @param z  Field Z.
 * @return The new task's id.
 */
s32 BtlBoss04_EffLightBallSml_UG_CreateTaskVariant0(BtlBoss04_UG* ug, s32 x, s32 y, s32 z);

/**
 * @brief Spawns a small main-screen light ball of the second kind.
 *
 * @param ug The attacking boss.
 * @param x  Field X, 20.12 fixed point.
 * @param y  Field Y.
 * @param z  Field Z.
 * @return The new task's id.
 */
s32 BtlBoss04_EffLightBallSml_UG_CreateTaskVariant1(BtlBoss04_UG* ug, s32 x, s32 y, s32 z);

// BtlBoss04_EffLightning.c
/**
 * @brief Spawns a lightning bolt.
 *
 * @param ug The attacking boss.
 * @param x  Field X, 20.12 fixed point.
 * @param y  Field Y.
 * @param z  Field Z.
 * @return The new task's id.
 */
s32 BtlBoss04_EffLightning_CreateTask(BtlBoss04_UG* ug, s32 x, s32 y, s32 z);

// BtlBoss04_EffAbsorb.c
/**
 * @brief Spawns the vortex that draws in psych effects.
 *
 * @param enemy The absorbing boss.
 * @param x     Field X, 20.12 fixed point.
 * @param y     Field Y.
 * @param z     Field Z.
 * @return The new task's id.
 */
s32 BtlBoss04_EffAbsorb_CreateTask(BattleEnemyActor* enemy, s32 x, s32 y, s32 z);

// BtlBoss04_EffParticle.c
/**
 * @brief Spawns a particle that flies from a random screen edge to a point.
 *
 * @param owner    The boss the particle belongs to.
 * @param position Where the particle is headed.
 * @return The new task's id.
 */
s32 BtlBoss04_EffParticle_CreateTask(BattleEnemyActor* owner, Vec* position);

// BtlBoss04_Lightning.c
extern const TaskHandle Tsk_BtlBoss04_Lightning;

// BtlBoss04_Rain.c
extern const TaskHandle Tsk_BtlBoss04_Rain;

// BtlBoss04_RG.c
extern const TaskHandle Tsk_BtlBoss04_RG;

// BtlBoss04_UG.c
extern const TaskHandle Tsk_BtlBoss04_UG;
/**
 * @brief Adds one point of damage to the main-screen boss each time its vortex absorbs an effect.
 *
 * @param actor The absorbing boss.
 */
void func_ov019_020f6be0(BattleActor* actor);

// BtlFldBoss04_RG.c
extern const TaskHandle Tsk_BtlFldBoss04_RG;
/**
 * @brief Tells whether the sub-screen field task exists.
 *
 * @return TRUE while it exists.
 */
s32 func_ov019_020f98e0(void);

// BtlFldBoss04_UG.c
extern const TaskHandle Tsk_BtlFldBoss04_UG;
/**
 * @brief Tells whether the main-screen field task exists.
 *
 * @return TRUE while it exists.
 */
s32 func_ov019_020fa11c(void);

#endif
