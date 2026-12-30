#ifndef TWEWY_BATTLE_ENEMY_BOSS_BOSS05_H
#define TWEWY_BATTLE_ENEMY_BOSS_BOSS05_H

#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include "Engine/File/DatMgr.h"
#include <nitro/fx.h>

struct BtlBoss05_RG;

typedef void (*BtlBoss05RGCallback)(struct BtlBoss05_RG*);

typedef struct BtlBoss05_RG {
    /* 0x000 */ BattleEnemyActor    base;
    /* 0x1C0 */ u8                  unk_1C0[0x60];
    /* 0x220 */ BattleSprite        sprite_220;
    /* 0x280 */ s16                 unk_280;
    /* 0x282 */ s16                 unk_282;
    /* 0x284 */ Data*               unk_284;
    /* 0x288 */ void*               unk_288;
    /* 0x28C */ s32                 unk_28C;
    /* 0x290 */ s32                 unk_290;
    /* 0x294 */ u32                 unk_294;
    /* 0x298 */ BtlBoss05RGCallback unk_298;
    /* 0x29C */ s32                 unk_29C;
    /* 0x2A0 */ s32                 unk_2A0;
    /* 0x2A4 */ s32                 unk_2A4;
    /* 0x2A8 */ u16                 unk_2A8;
    /* 0x2AA */ u8                  unk_2AA[0x2];
    /* 0x2AC */ s32                 unk_2AC;
    /* 0x2B0 */ s32                 unk_2B0;
    /* 0x2B4 */ s32                 unk_2B4;
} BtlBoss05_RG; // Size: 0x2B8

/// Spawn arguments of Boss05's shots.
typedef struct BtlBoss05ShotArgs {
    /* 0x0 */ Vec position;
    /* 0xC */ u16 unk_0C;
    /* 0xE */ u16 angle;
} BtlBoss05ShotArgs;

// BtlBoss05.c
extern const BinIdentifier     BtlBoss05_Idens[6];
extern const BattleSpriteAnim  data_ov020_020f6e4c[24];
extern const BattleSpriteDesc  data_ov020_020f6f0c;
extern const s16               data_ov020_020f6f1c[8];
extern const s16               data_ov020_020f6f2c[24];
extern const BattleSpriteDesc* data_ov020_020f70a0[1];
extern const BattleSpriteDesc* data_ov020_020f70a4[5];
extern u16                     gBoss05BindMode; // state of the shot that binds the player; 0 when there is none

// BtlBoss05_RG.c
extern const TaskHandle Tsk_BtlBoss05_RG;
extern u16              data_ov020_020f7644;

// BtlBoss05_UG.c
extern const TaskHandle Tsk_BtlBoss05_UG;
extern BOOL             gBoss05PendingScreen; // the screen capture still has to be applied to the backgrounds

// BtlFieldBoss05_RG.c
extern const TaskHandle Tsk_BtlFieldBoss05_RG;

// BtlFieldBoss05_UG.c
extern const TaskHandle Tsk_BtlFieldBoss05_UG;

// BtlBoss05_ShotRG.c
extern const TaskHandle Tsk_BtlBoss05_ShotRG;

// BtlBoss05_ShotUG.c
extern const TaskHandle Tsk_BtlBoss05_ShotUG;

// BtlBoss05_BindShot.c
extern const TaskHandle Tsk_BtlBoss05_BindShot;

#endif
