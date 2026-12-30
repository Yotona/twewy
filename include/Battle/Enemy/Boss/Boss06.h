#ifndef TWEWY_BATTLE_ENEMY_BOSS_BOSS06_H
#define TWEWY_BATTLE_ENEMY_BOSS_BOSS06_H

#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/BtlEnmAnim.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include "Engine/File/DatMgr.h"
#include "Field/Flash/FO3D.h"
#include <nitro/fx.h>

// Creation arguments read by BtlBoss06_ShotUG_Init. Variant 5 uses speed,
// angle and phase; variants 0-4 select their own values for those fields.
typedef struct BtlBoss06ShotUGParams {
    /* 0x00 */ Vec position;
    /* 0x0C */ s32 speed;
    /* 0x10 */ u16 variant;
    /* 0x12 */ u16 angle;
    /* 0x14 */ u16 phase;
    /* 0x16 */ u16 padding_16;
} BtlBoss06ShotUGParams; // Size: 0x18

typedef struct BtlBoss06Backdrop {
    /* 0x00 */ Data*   resources[2];
    /* 0x08 */ u8      unk_08[0x24];
    /* 0x2C */ BtlVec2 position;
} BtlBoss06Backdrop; // Size: 0x34

/**
 * @brief Finds the texture block of a loaded NNS G3D resource.
 *
 * @param resource The resource file.
 * @return The texture block.
 */
NNSG3dResTex* func_0202bd5c(void* resource);

// BtlBoss06.c
extern const BinIdentifier     BtlBoss06_Idens[24];
extern const BattleAnimSeqStep data_ov021_020f72e4[2];
extern const BattleAnimSeqStep data_ov021_020f72ec[2];
extern const BattleAnimSeqStep data_ov021_020f72f4[2];
extern const BattleAnimSeqStep data_ov021_020f72fc[3];
extern const BattleSpriteDesc  data_ov021_020f7308;
extern const BattleSpriteAnim  data_ov021_020f7390[19];
extern const BattleSpriteAnim  data_ov021_020f7428[21];
extern const BattleAnimSeqStep data_ov021_020f7590[4];
extern const BattleAnimSeqStep data_ov021_020f75a0[5];
extern const s16               data_ov021_020f75b4[20];
extern const BattleSpriteAnim  data_ov021_020f75dc[10];
extern const BattleSpriteDesc* data_ov021_020f7940[1];
extern const BattleSpriteDesc* data_ov021_020f7944[5];
extern u16                     gBoss06BindMode; // state of the shot that binds the player; 0 when there is none
extern u16                     gBoss06PatternStep;

// BtlBoss06_RG.c
extern const TaskHandle Tsk_BtlBoss06_RG;
/**
 * @brief Finds the first exposed part of the sub-screen boss.
 *
 * @return Part index (0 to 2), or 255 when none is exposed.
 */
s16 func_ov021_020f1174(void);

/**
 * @brief Gets the field position of an exposed part; leaves the outputs alone when it is not exposed.
 *
 * @param part Part index.
 * @param x    Receives the X position.
 * @param y    Receives the Y position.
 * @param z    Receives the Z position.
 */
void func_ov021_020f11bc(s16 part, s32* x, s32* y, s32* z);

/**
 * @brief Closes every exposed part of the sub-screen boss and marks it as hit.
 */
void func_ov021_020f13b0(void);

/**
 * @brief Asks the sub-screen boss to expose a part for 1200 frames.
 *
 * @param part Part index, or 255 for none.
 */
void func_ov021_020f142c(u8 part);

// BtlBoss06_UG.c
extern const TaskHandle Tsk_BtlBoss06_UG;

// BtlFieldBoss06_RG.c
extern const TaskHandle Tsk_BtlFieldBoss06_RG;

// BtlFieldBoss06_UG.c
extern const TaskHandle Tsk_BtlFieldBoss06_UG;
/**
 * @brief Flickers one of the field's palettes, alternating every frame.
 *
 * @param index Palette slot.
 */
void func_ov021_020f4d94(u16 index);

/**
 * @brief Puts a flickering field palette back to normal.
 *
 * @param index Palette slot.
 */
void func_ov021_020f4e94(u16 index);

// BtlBoss06_ShotUG.c
extern const TaskHandle Tsk_BtlBoss06_ShotUG;

// BtlBoss06_SwordBom.c
extern const TaskHandle Tsk_BtlBoss06_SwordBom;

// BtlBoss06_BindShot.c
extern const TaskHandle Tsk_BtlBoss06_BindShot;

// BtlBoss06_Backdrop.c
/**
 * @brief Loads the two textures of a backdrop into texture VRAM.
 *
 * @param backdrop Backdrop to load.
 * @param index    Backdrop picture.
 * @return Always TRUE.
 */
s32 func_ov021_020f6e18(BtlBoss06Backdrop* backdrop, u16 index);

/**
 * @brief Draws the two layers of a backdrop.
 *
 * @param backdrop Backdrop to draw.
 * @param alpha    Polygon alpha, 0 to 31.
 */
void func_ov021_020f6ef4(BtlBoss06Backdrop* backdrop, u32 alpha);

/**
 * @brief Fades the backdrop's palettes towards white.
 *
 * @param backdrop   Backdrop to fade.
 * @param brightness 0 for the original colours, 31 for white.
 */
void func_ov021_020f70f4(BtlBoss06Backdrop* backdrop, u16 brightness);

/**
 * @brief Releases the textures of a backdrop.
 *
 * @param backdrop Backdrop to release.
 */
void func_ov021_020f72c8(BtlBoss06Backdrop* backdrop);

#endif
