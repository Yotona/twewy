#ifndef TWEWY_BATTLE_ENEMY_BOSS_OVERLAY019_H
#define TWEWY_BATTLE_ENEMY_BOSS_OVERLAY019_H

#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlCollision.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlMotion.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlSpriteSlot.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/BossField.h"
#include "Battle/Enemy/BtlBoss.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmAnim.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BossExp1.h"
#include "Battle/Enemy/Tasks/BtlEnmAura.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Battle/Psych/BtlAbility.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Tasks/BtlCutIn.h"
#include "Battle/Tasks/BtlEff.h"
#include "Battle/Tasks/BtlFeat.h"
#include "Battle/Tasks/BtlPop.h"
#include "Engine/Color.h"
#include "Engine/Core/DMA.h"
#include "Engine/Core/Interrupts.h"
#include "Engine/Core/Memory.h"
#include "Engine/Core/OamMgr.h"
#include "Engine/Core/System.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include "Engine/File/DatMgr.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/IO/Input.h"
#include "Engine/IO/TouchInput.h"
#include "Engine/Math/Random.h"
#include "Engine/Overlay/OverlayDispatcher.h"
#include "Engine/Overlay/OverlayManager.h"
#include "Engine/Resources/BgLayer.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/ResourceMgr.h"
#include "Engine/Resources/ScreenMapper.h"
#include "Engine/Resources/TexVram.h"
#include "Engine/Sound/SndMgr.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "Field/Flash/FO3D.h"
#include "Save/Savefile.h"
#include "common_data.h"
#include <nitro/fx.h>
#include <nitro/gx.h>
#include <nitro/mi/cpumem.h>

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

#include "Engine/Color.h"
#include "Engine/Core/DMA.h"
#include "Engine/Core/Interrupts.h"
#include "Engine/Core/Memory.h"
#include "Engine/Core/OamMgr.h"
#include "Engine/Core/System.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include "Engine/File/DatMgr.h"
#include "Engine/IO/Input.h"
#include "Engine/IO/TouchInput.h"
#include "Engine/Math/Random.h"
#include "Engine/Math/Rect.h"
#include "Engine/Overlay/OverlayDispatcher.h"
#include "Engine/Overlay/OverlayManager.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/ResourceMgr.h"
#include "Engine/Resources/ScreenMapper.h"
#include "SpriteMgr.h"
#include <nitro/fx.h>
#include <nitro/gx.h>
#include <nitro/mi/cpumem.h>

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

/// Boss04's screen flicker task: every `interval` frames it toggles a flash faded in over `fadeSpeed`.
typedef struct BtlBoss04Flicker {
    /* 0x0 */ s32 timer;
    /* 0x4 */ s32 interval;
    /* 0x8 */ s32 fadeSpeed;
    /* 0xC */ s32 unk_0C;
} BtlBoss04Flicker;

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

typedef struct BtlBoss04EffAbsorb {
    /* 0x00 */ BattleSprite      sprite;
    /* 0x60 */ BattleEnemyActor* owner;
    /* 0x64 */ Vec               position;
    /* 0x70 */ u32               unk_70;
    /* 0x74 */ u8                unk_74[0x8];
} BtlBoss04EffAbsorb; // Size: 0x7C

typedef struct BtlBoss04EffLightBallLrg {
    /* 0x00 */ BattleSprite      sprite;
    /* 0x60 */ BattleEnemyActor* owner;
    /* 0x64 */ Vec               position;
    /* 0x70 */ s32               unk_70;
    /* 0x74 */ u8                unk_74[0x4];
    /* 0x78 */ u32               unk_78;
} BtlBoss04EffLightBallLrg; // Size: 0x7C

typedef struct BtlBoss04EffLightBallSmlRG {
    /* 0x00 */ BattleSprite      sprite;
    /* 0x60 */ BattleEnemyActor* owner;
    /* 0x64 */ u16               unk_64;
    /* 0x66 */ u16               unk_66;
    /* 0x68 */ u16               unk_68;
    /* 0x6A */ u16               unk_6A;
    /* 0x6C */ Vec               position;
    /* 0x78 */ s32               unk_78;
    /* 0x7C */ u8                unk_7C[0x4];
    /* 0x80 */ s32               unk_80;
    /* 0x84 */ u8                unk_84[0x8];
    /* 0x8C */ s32               unk_8C;
    /* 0x90 */ s32               unk_90;
    /* 0x94 */ s32               unk_94;
    /* 0x98 */ u8                unk_98[0x8];
} BtlBoss04EffLightBallSmlRG; // Size: 0xA0

typedef struct BtlBoss04EffLightBallSmlUG {
    /* 0x00 */ BattleSprite      sprite;
    /* 0x60 */ BattleEnemyActor* owner;
    /* 0x64 */ u16               unk_64;
    /* 0x66 */ u16               unk_66;
    /* 0x68 */ u16               unk_68;
    /* 0x6A */ u16               unk_6A;
    /* 0x6C */ Vec               position;
    /* 0x78 */ s32               unk_78;
    /* 0x7C */ u8                unk_7C[0x4];
    /* 0x80 */ s32               unk_80;
    /* 0x84 */ u8                unk_84[0x8];
    /* 0x8C */ s32               unk_8C;
    /* 0x90 */ s32               unk_90;
    /* 0x94 */ u8                unk_94[0x8];
} BtlBoss04EffLightBallSmlUG; // Size: 0x9C

typedef struct BtlBoss04EffLightning {
    /* 0x00 */ BattleSprite      sprite;
    /* 0x60 */ BattleEnemyActor* owner;
    /* 0x64 */ u16               unk_64;
    /* 0x66 */ u16               unk_66;
    /* 0x68 */ u16               unk_68;
    /* 0x6A */ u16               unk_6A;
    /* 0x6C */ Vec               position;
} BtlBoss04EffLightning; // Size: 0x78

typedef struct BtlBoss04EffParticle {
    /* 0x00 */ BattleSprite      sprite;
    /* 0x60 */ BattleEnemyActor* owner;
    /* 0x64 */ Vec               vecs[2];
    /* 0x7C */ u8                unk_7C[0xC];
    /* 0x88 */ s32               unk_88;
    /* 0x8C */ u8                unk_8C[0x8];
} BtlBoss04EffParticle; // Size: 0x94

typedef struct BtlBoss04EffPunch {
    /* 0x00 */ BattleSprite      sprite;
    /* 0x60 */ BattleEnemyActor* owner;
    /* 0x64 */ Vec               position;
} BtlBoss04EffPunch; // Size: 0x70

struct BtlBoss04RG;
typedef void (*BtlBoss04RGCallback)(struct BtlBoss04RG*);

typedef struct BtlBoss04RG {
    BattleEnemyActor;
    /* 0x1C0 */ BattleStage*        unk_1C0;
    /* 0x1C4 */ s32                 unk_1C4;
    /* 0x1C8 */ u8                  unk_1C8[0x4];
    /* 0x1CC */ s32                 unk_1CC;
    /* 0x1D0 */ BtlBoss04RGCallback unk_1D0;
    /* 0x1D4 */ s32                 unk_1D4;
    /* 0x1D8 */ Ov019BgSprite       bgSprites[2];
} BtlBoss04RG; // Size: 0x22B0

typedef struct BtlBoss04Rain {
    /* 0x00 */ Data*            unk_00;
    /* 0x04 */ Data*            unk_04;
    /* 0x08 */ BgResource*      unk_08;
    /* 0x0C */ BgResource*      unk_0C;
    /* 0x10 */ BgResource*      unk_10;
    /* 0x14 */ BgResource*      unk_14;
    /* 0x18 */ PaletteResource* unk_18;
    /* 0x1C */ PaletteResource* unk_1C;
    /* 0x20 */ s32              unk_20;
    /* 0x24 */ s32              unk_24;
    /* 0x28 */ s32              unk_28;
    /* 0x2C */ s32              unk_2C;
    /* 0x30 */ s32              unk_30;
    /* 0x34 */ s32              unk_34;
    /* 0x38 */ s32              unk_38;
} BtlBoss04Rain; // Size: 0x3C

struct BtlBoss04UG;
typedef void (*BtlBoss04UGCallback)(struct BtlBoss04UG*);

typedef struct BtlBoss04UGStateTable {
    BtlBoss04UGCallback steps[5];
} BtlBoss04UGStateTable;

typedef struct BtlBoss04SpriteDepths {
    s32 values[3];
} BtlBoss04SpriteDepths;

typedef struct BtlBoss04UG {
    BattleEnemyActor;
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
} BtlBoss04UG; // Size: 0x138C

typedef struct BtlFldBoss04RG {
    /* 0x00 */ BattleStage*     unk_00;
    /* 0x04 */ Data*            unk_04;
    /* 0x08 */ PaletteResource* unk_08;
    /* 0x0C */ BgResource*      unk_0C;
    /* 0x10 */ ScreenMapEntry   screenMapEntry;
    /* 0x38 */ void*            unk_38;
    /* 0x3C */ void*            unk_3C;
    /* 0x40 */ void*            unk_40;
    /* 0x44 */ s16              unk_44;
    /* 0x46 */ s16              unk_46;
    /* 0x48 */ void*            unk_48;
} BtlFldBoss04RG; // Size: 0x4C

typedef struct BtlFldBoss04UG {
    /* 0x00 */ BattleStage*     unk_00;
    /* 0x04 */ Data*            unk_04;
    /* 0x08 */ PaletteResource* unk_08;
    /* 0x0C */ BgResource*      unk_0C;
    /* 0x10 */ ScreenMapEntry   screenMapEntry;
    /* 0x38 */ void*            unk_38;
    /* 0x3C */ void*            unk_3C;
    /* 0x40 */ void*            unk_40;
    /* 0x44 */ void*            unk_44;
    /* 0x48 */ void*            unk_48;
    /* 0x4C */ s16              unk_4C;
    /* 0x4E */ s16              unk_4E;
    /* 0x50 */ void*            unk_50;
} BtlFldBoss04UG; // Size: 0x54

// The current field task occupies the first word; the rest of the retail BSS
// symbol has no identified consumer yet, so preserve its full storage extent.
typedef union BtlBoss04UGFieldSlot {
    BtlFldBoss04UG* current;
    u8              storage[32];
} BtlBoss04UGFieldSlot;

typedef char BtlBoss04UGFieldSlotSizeCheck[(sizeof(BtlBoss04UGFieldSlot) == 32) ? 1 : -1];
void         BtlPsyMgr_StopAbsorber(void);
s32          BtlPsy_FldShake_CreateTask();

s32           func_ov019_020f1080(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov019_020f1184(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov019_020f11c0(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov019_020f1224(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov019_020f1238(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
s32           func_ov019_020f1280(BtlBoss04UG* arg0, s32 arg1, s32 arg2, s32 arg3);
s32           func_ov019_020f12c8(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov019_020f1354(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov019_020f154c(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov019_020f15b4(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov019_020f15c8(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
s32           func_ov019_020f1610(BattleEnemyActor* arg0, s32 arg1, s32 arg2, s32 arg3);
s32           func_ov019_020f1658(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov019_020f17c8(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov019_020f189c(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov019_020f1904(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov019_020f1918(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
s32           func_ov019_020f1960(BtlBoss04RG* arg0, s32 arg1, s32 arg2, s32 arg3);
s32           func_ov019_020f19b0(BtlBoss04RG* arg0, s32 arg1, s32 arg2, s32 arg3);
s32           func_ov019_020f1a00(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov019_020f1b84(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov019_020f1c54(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov019_020f1cbc(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov019_020f1cd0(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
s32           func_ov019_020f1d18(BtlBoss04UG* arg0, s32 arg1, s32 arg2, s32 arg3);
s32           func_ov019_020f1d68(BtlBoss04UG* arg0, s32 arg1, s32 arg2, s32 arg3);
s32           func_ov019_020f1db8(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov019_020f1e78(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov019_020f1edc(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov019_020f1f44(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov019_020f1f58(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
s32           func_ov019_020f1fa0(BtlBoss04UG* arg0, s32 arg1, s32 arg2, s32 arg3);
s32           func_ov019_020f1fe8(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov019_020f20b0(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov019_020f2148(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov019_020f21bc(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov019_020f21f4(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
s32           func_ov019_020f223c(BattleEnemyActor* arg0, s32 arg1, s32 arg2, s32 arg3);
void          func_ov019_020f2284(s32 arg0, Vec* arg1, Vec* arg2);
s32           func_ov019_020f22b0(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov019_020f25a0(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov019_020f26b8(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov019_020f272c(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov019_020f2740(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
s32           func_ov019_020f2788(void* arg0, void* arg1);
s32           func_ov019_020f27c0(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov019_020f2818(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov019_020f2964(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov019_020f296c(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov019_020f299c(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
s32           func_ov019_020f29e4(TaskPool* arg0, Task* arg1, void* arg2);
void          func_ov019_020f2cec(BtlBoss04Rain* arg0);
void          func_ov019_020f2e34(BtlBoss04Rain* arg0);
void          func_ov019_020f2fc8(BtlBoss04Rain* arg0);
s32           func_ov019_020f3020(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov019_020f3078(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov019_020f309c(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov019_020f317c(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
OamCellPos    func_ov019_020f31c4(OamCellPiece* piece);
void          func_ov019_020f3224(OamCellBounds* bounds, OamCellPiece* piece);
void          func_ov019_020f329c(OamCellPiece* arg0, void* arg1, s32* arg2, OamCellBounds* arg3, s32 arg4, s32 arg5, s32 arg6,
                                  s32 arg7, u32 arg8, s32 arg9, s32 argA);
s32           func_ov019_020f356c(Unk_Bitfield attrs);
s32           func_ov019_020f3588(Unk_Bitfield attrs);
u16           func_ov019_020f35a4(Sprite* sprite);
OamCellPiece* func_ov019_020f35c0(Sprite* sprite);
void          func_ov019_020f35d8(OamCellBounds* out, Sprite* sprite);
void       func_ov019_020f3694(Ov019BgSprite* arg0, void* arg1, OamCellBounds* bounds, s32 arg3, s32 arg4, u32 arg5, s32 arg6,
                               s32 arg7);
void       func_ov019_020f37b8(Ov019BgSprite* arg0, SpriteFrameInfo* arg1, Unk_Bitfield attrs);
void       func_ov019_020f386c(Ov019BgSprite* arg0, SpriteFrameInfo* arg1, Unk_Bitfield attrs);
void       func_ov019_020f3924(void* arg0);
s32        func_ov019_020f39f0(Ov019BgSprite* bgSprite, SpriteAnimation* arg1);
void       func_ov019_020f3dec(Ov019BgSprite* arg0);
void       func_ov019_020f3e20(Ov019BgSprite* arg0);
void       func_ov019_020f3f2c(Ov019BgSprite* arg0);
void       func_ov019_020f3f9c(Ov019BgSprite* arg0);
void       func_ov019_020f4010(Ov019BgSprite* bgSprite);
void       func_ov019_020f4034(Ov019BgSprite* arg0);
void       func_ov019_020f4050(Ov019BgSprite* arg0);
s32        func_ov019_020f41c8(Ov019BgSprite* bgSprite, Ov019BgSpriteParams* params);
void       func_ov019_020f423c(Ov019BgSprite* arg0);
s32        func_ov019_020f4260(BattleActor* arg0);
s32        func_ov019_020f427c(BattleActor* arg0);
s32        func_ov019_020f4284(BattleActor* arg0);
void       func_ov019_020f42a0(BtlBoss04RG* arg0);
void       func_ov019_020f430c(SpriteAnimation* anim, s32 index);
void       func_ov019_020f4390(SpriteAnimation* anim, s32 index);
void       func_ov019_020f4414(Ov019BgSprite* bgSprite, s32 index);
void       func_ov019_020f4454(Ov019BgSprite* bgSprite, s32 index);
void       func_ov019_020f4494(BtlBoss04RG* arg0, s32 arg1, s32 arg2);
void       func_ov019_020f4544(BtlBoss04RG* arg0);
void       func_ov019_020f457c(BtlBoss04RG* arg0, void (*arg1)(BtlBoss04RG*));
void       func_ov019_020f45a0(BtlBoss04RG* arg0);
void       func_ov019_020f4608(BtlBoss04RG* arg0);
void       func_ov019_020f46c8(BtlBoss04RG* arg0);
void       func_ov019_020f4818(BtlBoss04RG* arg0);
void       func_ov019_020f496c(BtlBoss04RG* arg0);
void       func_ov019_020f4b9c(BtlBoss04RG* arg0);
void       func_ov019_020f50a8(BtlBoss04RG* arg0);
void       func_ov019_020f5150(BtlBoss04RG* arg0);
void       func_ov019_020f5180(void);
void       func_ov019_020f5220(void);
void       func_ov019_020f523c(BtlBoss04RG* arg0);
void       func_ov019_020f53f8(BtlBoss04RG* arg0);
void       func_ov019_020f5460(BtlBoss04RG* arg0);
void       func_ov019_020f5538(BtlBoss04RG* arg0);
void       func_ov019_020f57c4(BtlBoss04RG* arg0);
s32        func_ov019_020f57f0(TaskPool* arg0, Task* arg1, void* arg2);
s32        func_ov019_020f58fc(TaskPool* arg0, Task* arg1, void* arg2);
s32        func_ov019_020f597c(TaskPool* arg0, Task* arg1, void* arg2);
s32        func_ov019_020f599c(TaskPool* arg0, Task* arg1, void* arg2);
s32        func_ov019_020f59bc(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
OamCellPos func_ov019_020f5a04(OamCellPiece* piece);
void       func_ov019_020f5a64(OamCellBounds* bounds, OamCellPiece* piece);
void       func_ov019_020f5adc(OamCellPiece* arg0, void* arg1, s32* arg2, OamCellBounds* arg3, s32 arg4, s32 arg5, s32 arg6,
                               s32 arg7, u32 arg8, s32 arg9, s32 argA);
s32        func_ov019_020f5dac(Unk_Bitfield attrs);
s32        func_ov019_020f5dc8(Unk_Bitfield attrs);
u16        func_ov019_020f5de4(Sprite* sprite);
OamCellPiece* func_ov019_020f5e00(Sprite* sprite);
void          func_ov019_020f5e18(OamCellBounds* out, Sprite* sprite);
void func_ov019_020f5ed4(Ov019BgSprite* arg0, void* arg1, OamCellBounds* bounds, s32 arg3, s32 arg4, u32 arg5, s32 arg6,
                         s32 arg7);
void func_ov019_020f5ff8(Ov019BgSprite* arg0, SpriteFrameInfo* arg1, Unk_Bitfield attrs);
void func_ov019_020f60ac(Ov019BgSprite* arg0, SpriteFrameInfo* arg1, Unk_Bitfield attrs);
void func_ov019_020f6164(void* arg0);
s32  func_ov019_020f6230(Ov019BgSprite* bgSprite, SpriteAnimation* arg1);
void func_ov019_020f662c(Ov019BgSprite* arg0);
void func_ov019_020f6660(Ov019BgSprite* arg0);
void func_ov019_020f676c(Ov019BgSprite* arg0);
void func_ov019_020f67dc(Ov019BgSprite* arg0);
void func_ov019_020f6850(Ov019BgSprite* bgSprite);
void func_ov019_020f6874(Ov019BgSprite* arg0);
void func_ov019_020f6890(Ov019BgSprite* arg0);
s32  func_ov019_020f6a08(Ov019BgSprite* bgSprite, Ov019BgSpriteParams* params);
void func_ov019_020f6a7c(Ov019BgSprite* arg0);
void func_ov019_020f6aa0(BtlBoss04UG* arg0, s32 arg1);
void func_ov019_020f6b14(BtlBoss04UG* arg0);
void func_ov019_020f6b40(BtlBoss04UG* arg0);
void func_ov019_020f6b94(BtlBoss04UG* arg0, s32 arg1);
void func_ov019_020f6be0(BattleActor* arg0);
void func_ov019_020f6bf0(BtlBoss04UG* arg0, s16 arg1, s32 arg2);
void func_ov019_020f6d0c(BtlBoss04UG* arg0, s32 arg1, s32 arg2);
void func_ov019_020f6da0(BtlBoss04UG* arg0);
void func_ov019_020f6dcc(BtlBoss04UG* arg0);
void func_ov019_020f6e04(BtlBoss04UG* arg0);
void func_ov019_020f6e3c(BtlBoss04UG* arg0);
void func_ov019_020f6e9c(BtlBoss04UG* arg0, void (*arg1)(BtlBoss04UG*));
void func_ov019_020f6ee4(BtlBoss04UG* arg0);
void func_ov019_020f6f54(BtlBoss04UG* arg0);
void func_ov019_020f704c(BtlBoss04UG* arg0);
void func_ov019_020f7304(BtlBoss04UG* arg0);
void func_ov019_020f74fc(BtlBoss04UG* arg0);
void func_ov019_020f7698(BtlBoss04UG* arg0);
void func_ov019_020f7834(BtlBoss04UG* arg0);
void func_ov019_020f7970(BtlBoss04UG* arg0);
void func_ov019_020f7ad0(BtlBoss04UG* arg0);
void func_ov019_020f7c2c(BtlBoss04UG* arg0);
void func_ov019_020f7fa8(BtlBoss04UG* arg0, s32 arg1, s32 arg2);
void func_ov019_020f8080(BtlBoss04UG* arg0);
void func_ov019_020f8228(BtlBoss04UG* arg0);
void func_ov019_020f83e0(BtlBoss04UG* arg0);
void func_ov019_020f85c8(BtlBoss04UG* arg0);
void func_ov019_020f88c0(BtlBoss04UG* arg0);
void func_ov019_020f89e4(BtlBoss04UG* arg0);
void func_ov019_020f8a38(void);
void func_ov019_020f8a98(void);
void func_ov019_020f8ae0(void*);
void func_ov019_020f8b18(void);
void func_ov019_020f8b90(SpriteAnimation* anim);
void func_ov019_020f8bf0(SpriteAnimation* anim);
void func_ov019_020f8c50(SpriteAnimation* anim);
void func_ov019_020f8cf8(Ov019BgSprite* bgSprite);
void func_ov019_020f8d38(BtlBoss04UG* arg0);
void func_ov019_020f8d50(BtlBoss04UG* arg0);
void func_ov019_020f8e04(BtlBoss04UG* arg0);
void func_ov019_020f8f48(BtlBoss04UG* arg0);
s32  func_ov019_020f8f8c(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov019_020f9104(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov019_020f9194(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov019_020f91f0(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov019_020f923c(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
void func_ov019_020f9284(BtlFldBoss04RG* arg0, void (*arg1)(BtlFldBoss04RG*));
void func_ov019_020f9298(void);
void func_ov019_020f92fc(void);
void func_ov019_020f9314(BattleStage* arg0);
void func_ov019_020f9474(BtlFldBoss04RG* arg0);
void func_ov019_020f94f4(BtlFldBoss04RG* arg0);
s32  func_ov019_020f9558(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov019_020f9734(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov019_020f9780(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov019_020f9838(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov019_020f9898(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
s32  func_ov019_020f98e0(void);
void func_ov019_020f98fc(BtlFldBoss04UG* arg0, void (*arg1)(BtlFldBoss04UG*));
void func_ov019_020f9910(void);
void func_ov019_020f9974(void);
void func_ov019_020f998c(BattleStage* arg0);
void func_ov019_020f9bb0(BtlFldBoss04UG* arg0);
void func_ov019_020f9c30(BtlFldBoss04UG* arg0);
s32  func_ov019_020f9cd0(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov019_020f9f70(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov019_020f9fbc(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov019_020fa074(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov019_020fa0d4(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
s32  func_ov019_020fa11c(void);

extern const BattleSpriteDesc data_ov019_020fa138;
extern const BinIdentifier    data_ov019_020fa148;
extern const BinIdentifier    data_ov019_020fa150;
extern const BinIdentifier    data_ov019_020fa158;
extern const BinIdentifier    data_ov019_020fa160;
extern const BinIdentifier    data_ov019_020fa168;
extern const BinIdentifier    data_ov019_020fa170;
extern const BinIdentifier    data_ov019_020fa178;
extern const BinIdentifier    data_ov019_020fa180;
extern const BinIdentifier    data_ov019_020fa188;
extern const BattleSpriteAnim data_ov019_020fa190[29];
extern const BattleSpriteAnim data_ov019_020fa278[6];
extern const BattleSpriteAnim data_ov019_020fa2a8[1];
extern const TaskHandle       data_ov019_020fa2b0;
extern const TaskStages       data_ov019_020fa2bc;
extern const TaskHandle       data_ov019_020fa2cc;
extern const TaskStages       data_ov019_020fa2d8;
extern const BattleSpriteAnim data_ov019_020fa2e8[4];
extern const s32              data_ov019_020fa308[2];
extern const s32              data_ov019_020fa310[2];
extern const s32              data_ov019_020fa318[2];
extern const s32              data_ov019_020fa320[2];
extern const s32              data_ov019_020fa328[2];
extern const s32              data_ov019_020fa330[2];
extern const TaskHandle       data_ov019_020fa338;
extern const TaskStages       data_ov019_020fa344;
extern const BattleSpriteAnim data_ov019_020fa354[2];
extern const s32              data_ov019_020fa364[2];
extern const s32              data_ov019_020fa36c[2];
extern const s32              data_ov019_020fa374[2];
extern const s32              data_ov019_020fa37c[2];
extern const s32              data_ov019_020fa384[2];
extern const s32              data_ov019_020fa38c[2];
extern const TaskHandle       data_ov019_020fa394;
extern const TaskStages       data_ov019_020fa3a0;
typedef struct Overlay019AnimPairWord {
    BattleSpriteAnim anims[2];
    u16              word;
} Overlay019AnimPairWord;

typedef struct Overlay019AnimWord {
    BattleSpriteAnim anims[1];
    u16              word;
} Overlay019AnimWord;

typedef struct Overlay019AnimQuadWord {
    BattleSpriteAnim anims[4];
    u32              word;
} Overlay019AnimQuadWord;

typedef struct Overlay019TaskParams {
    TaskHandle task;
    u32        params[6];
} Overlay019TaskParams;

extern const Overlay019AnimPairWord data_ov019_020fa3b0;
extern const Overlay019AnimWord     data_ov019_020fa3c2;
extern const TaskHandle             data_ov019_020fa3cc;
extern const TaskStages             data_ov019_020fa3d8;
extern const TaskHandle             data_ov019_020fa3e8;
extern const TaskStages             data_ov019_020fa3f4;
extern const BattleSpriteAnim       data_ov019_020fa404[2];
extern const TaskHandle             data_ov019_020fa414;
extern const TaskStages             data_ov019_020fa420;
extern const Overlay019AnimQuadWord data_ov019_020fa430;
extern const TaskStages             data_ov019_020fa454;
extern const Overlay019TaskParams   data_ov019_020fa464;
extern const TaskStages             data_ov019_020fa488;
extern const TaskHandle             data_ov019_020fa498;
extern const u8                     data_ov019_020fa4a4[4];
extern const TaskHandle             data_ov019_020fa4a8;
extern const TaskStages             data_ov019_020fa4b4;
extern const OamCellBounds          data_ov019_020fa4c4;
extern const SpriteAnimation        data_ov019_020fa4d4;
extern const SpriteAnimation        data_ov019_020fa500;
extern const s32                    data_ov019_020fa52c[36];
extern const u32                    data_ov019_020fa5bc[4];
extern const u16                    data_ov019_020fa5cc[8];
extern const BtlBoss04SpriteDepths  data_ov019_020fa5dc;
extern const OamCellBounds          data_ov019_020fa5e8;
extern const TaskStages             data_ov019_020fa5f8;
extern const BtlBoss04UGStateTable  data_ov019_020fa608;
extern const SpriteAnimation        data_ov019_020fa61c;
extern const SpriteAnimation        data_ov019_020fa648;
extern const SpriteAnimation        data_ov019_020fa674;
extern const u16                    data_ov019_020fa6a0[36];
extern const u16                    data_ov019_020fa6e8[36];
extern const u8                     data_ov019_020fa730[4];
extern const TaskHandle             data_ov019_020fa734;
extern const u8                     data_ov019_020fa740[36];
extern const TaskHandle             data_ov019_020fa764;
extern const TaskStages             data_ov019_020fa770;
extern const TaskHandle             data_ov019_020fa780;
extern const TaskStages             data_ov019_020fa78c;
extern const BattleSpriteDesc*      data_ov019_020fa7a0[1];
extern char                         data_ov019_020fa7a4[32];
extern char                         data_ov019_020fa7c4[32];
extern char                         data_ov019_020fa7e4[32];
extern char                         data_ov019_020fa804[36];
extern char                         data_ov019_020fa828[36];
extern char                         data_ov019_020fa84c[36];
extern char                         data_ov019_020fa870[36];
extern char                         data_ov019_020fa894[40];
extern char                         data_ov019_020fa8bc[40];
extern char                         data_ov019_020fa8e4[24];
extern char                         data_ov019_020fa8fc[32];
extern char                         data_ov019_020fa91c[36];
extern char                         data_ov019_020fa940[36];
extern char                         data_ov019_020fa964[28];
extern char                         data_ov019_020fa980[24];
extern char                         data_ov019_020fa998[28];
extern char                         data_ov019_020fa9b4[24];
extern char                         data_ov019_020fa9cc[20];
extern char                         data_ov019_020fa9e0[20];
extern u32                          data_ov019_020fa9f4[1];
extern char                         data_ov019_020fa9f8[20];
extern char                         data_ov019_020faa0c[20];
extern char                         data_ov019_020faa20[32];
extern s8                           data_ov019_020faa40[4];
extern u8                           data_ov019_020faa44[4];
extern u8                           data_ov019_020faa48[4];
extern u8                           data_ov019_020faa4c[4];
extern u8                           data_ov019_020faa50[4];
extern u8                           data_ov019_020faa54[4];
extern u8                           data_ov019_020faa58[4];
extern u8                           data_ov019_020faa5c[4];
extern BtlBoss04UGFieldSlot         data_ov019_020faa60;
static inline s32                   Overlay019_MultiplyHigh(s32 a, s32 b) {
    return (s32)(((s64)a * b) >> 32);
}
static inline u32 Overlay019_RotateRight(u32 value, u32 shift) {
    return (value >> shift) | (value << (32 - shift));
}

#endif
