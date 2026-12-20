#ifndef TWEWY_BATTLE_ENEMY_BOSS_BOSS00_H
#define TWEWY_BATTLE_ENEMY_BOSS_BOSS00_H

#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlBoss.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BossExp1.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Battle/Psych/BtlAbility.h"
#include "Battle/Tasks/BtlCutIn.h"
#include "Battle/Tasks/BtlEff.h"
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
#include "Engine/Sound/SndMgr.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "Save/Savefile.h"
#include "common_data.h"
#include <nitro/fx.h>
#include <nitro/gx.h>
#include <nitro/mi/cpumem.h>

/// Where an attack task appears, copied whole from its creation arguments.
/// Three-phase bounce driven by func_ov018_020fdecc: each phase eases the velocity down over `duration` frames.
typedef struct Boss00Bounce {
    /* 0x0 */ s16 timer;
    /* 0x2 */ s16 duration;
    /* 0x4 */ s16 phase;
} Boss00Bounce; // Size: 0x6

typedef struct Boss00AttackSpawn {
    /* 0x00 */ Vec position;
    /* 0x0C */ s16 direction;
    /* 0x0E */ union {
        s16 unk_0E;
        u16 variant;
    };
} Boss00AttackSpawn; // Size: 0x10

/// Creation arguments of the Boss00 attack tasks.
typedef struct Boss00AttackArgs {
    /* 0x00 */ BattleActor*       owner;
    /* 0x04 */ Boss00AttackSpawn* spawn;
} Boss00AttackArgs; // Size: 0x8

typedef struct Boss00BlinkParams {
    /* 0x00 */ Vec position;
    /* 0x0C */ s16 flipped;
    /* 0x0E */ s16 duration;
} Boss00BlinkParams; // Size: 0x10

typedef struct Boss00Blink {
    /* 0x00 */ BattleSprite      sprites[2];
    /* 0xC0 */ Boss00BlinkParams initial;
    /* 0xD0 */ Vec               position;
    /* 0xDC */ s32               xStep;
    /* 0xE0 */ s32               unk_E0;
    /* 0xE4 */ s32               zStep;
    /* 0xE8 */ s32               frame;
    /* 0xEC */ s32               period;
} Boss00Blink; // Size: 0xF0

typedef struct Boss00Cross {
    /* 0x00 */ BattleSprite      sprites[2];
    /* 0xC0 */ BattleEnemyActor* unk_C0;
    /* 0xC4 */ u16               unk_C4;
    /* 0xC6 */ u16               unk_C6;
    /* 0xC8 */ u16               unk_C8;
    /* 0xCA */ u16               unk_CA;
    /* 0xCC */ Boss00AttackSpawn spawn;
    /* 0xDC */ u8                unk_DC;
    /* 0xDD */ u8                unk_DD[0x3];
    /* 0xE0 */ s32               unk_E0;
    /* 0xE4 */ s32               unk_E4;
    /* 0xE8 */ s32               unk_E8;
    /* 0xEC */ s32               unk_EC;
    /* 0xF0 */ s32               unk_F0;
    /* 0xF4 */ s32               unk_F4;
    /* 0xF8 */ s32               unk_F8;
    /* 0xFC */ s32               unk_FC;
    /* 0x100 */ s32              unk_100;
    /* 0x104 */ s32              unk_104;
    /* 0x108 */ u32              unk_108;
    /* 0x10C */ u32              unk_10C;
    /* 0x110 */ s32              unk_110;
} Boss00Cross; // Size: 0x114

typedef struct Boss00DarkEye {
    /* 0x00 */ BattleSprite      sprite;
    /* 0x60 */ BattleEnemyActor* unk_60;
    /* 0x64 */ u16               unk_64;
    /* 0x66 */ u16               unk_66;
    /* 0x68 */ u16               unk_68;
    /* 0x6A */ u16               unk_6A;
    /* 0x6C */ Boss00AttackSpawn spawn;
    /* 0x7C */ u16               unk_7C;
    /* 0x7E */ u8                unk_7E[0x6];
    /* 0x84 */ s32               unk_84;
    /* 0x88 */ s32               unk_88;
    /* 0x8C */ s32               unk_8C;
    /* 0x90 */ s32               unk_90;
    /* 0x94 */ s32               unk_94;
} Boss00DarkEye; // Size: 0x98

typedef struct Boss00Darkness {
    /* 0x00 */ BattleSprite      sprite;
    /* 0x60 */ BattleEnemyActor* unk_60;
    /* 0x64 */ u16               unk_64;
    /* 0x66 */ u16               unk_66;
    /* 0x68 */ u16               unk_68;
    /* 0x6A */ u16               unk_6A;
    /* 0x6C */ Boss00AttackSpawn spawn;
    /* 0x7C */ u8                unk_7C[0x4];
    /* 0x80 */ s32               unk_80;
    /* 0x84 */ s32               unk_84;
    /* 0x88 */ s32               unk_88;
    /* 0x8C */ s32               unk_8C;
    /* 0x90 */ s32               unk_90;
    /* 0x94 */ s32               unk_94;
} Boss00Darkness; // Size: 0x98

typedef struct Boss00Glide {
    /* 0x00 */ BattleSprite      sprite;
    /* 0x60 */ BattleEnemyActor* unk_60;
    /* 0x64 */ u16               unk_64;
    /* 0x66 */ u16               unk_66;
    /* 0x68 */ u16               unk_68;
    /* 0x6A */ u16               unk_6A;
    /* 0x6C */ u8                unk_6C[0x4];
    /* 0x70 */ s32               unk_70;
    /* 0x74 */ s32               unk_74;
    /* 0x78 */ s32               unk_78;
    /* 0x7C */ s32               unk_7C;
    /* 0x80 */ u8                unk_80[0xC];
    /* 0x8C */ s32               unk_8C;
    /* 0x90 */ s32               unk_90;
} Boss00Glide; // Size: 0x94

typedef struct Boss00GlideTaskStages {
    /* 0x00 */ TaskStages stages;
    /* 0x10 */ u32        unused[1];
} Boss00GlideTaskStages; // Size: 0x14

/// Creation parameters of a Boss00 spotlight, copied whole into the task.
typedef struct Boss00LightArgs {
    /* 0x00 */ s32 x; // left or right half of the field (vs. 0x80000)
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} Boss00LightArgs; // Size: 0x10

typedef struct Boss00LightRG {
    /* 0x00 */ Boss00LightArgs args;
    /* 0x10 */ s32             active;
} Boss00LightRG; // Size: 0x14

typedef struct Boss00LightTaskStages {
    /* 0x00 */ TaskStages stages;
    /* 0x10 */ u32        unused[2];
} Boss00LightTaskStages; // Size: 0x18

struct Boss00Lrg;
typedef void (*Boss00LrgCallback)(struct Boss00Lrg*);

typedef struct Boss00Lrg {
    BattleEnemyActor;
    /* 0x1C0 */ BattleSprite      sprite_1C0;
    /* 0x220 */ Boss00Bounce      bounce;
    /* 0x226 */ s16               unk_226;
    /* 0x228 */ s16               unk_228;
    /* 0x22A */ s16               unk_22A;
    /* 0x22C */ s16               unk_22C;
    /* 0x22E */ s16               unk_22E;
    /* 0x230 */ s16               unk_230;
    /* 0x232 */ s16               unk_232;
    /* 0x234 */ s16               unk_234;
    /* 0x236 */ s16               unk_236;
    /* 0x238 */ s16               unk_238;
    /* 0x23A */ u8                unk_23A[0x2];
    /* 0x23C */ Boss00LrgCallback unk_23C;
    /* 0x240 */ s32               unk_240;
    /* 0x244 */ s32               unk_244;
    /* 0x248 */ u8                unk_248[0x8];
    /* 0x250 */ s32               unk_250;
    /* 0x254 */ s32               unk_254;
    /* 0x258 */ s32               unk_258;
    /* 0x25C */ s32               unk_25C;
    /* 0x260 */ s32               unk_260;
    /* 0x264 */ u16               unk_264;
    /* 0x266 */ u8                unk_266[0x2];
    /* 0x268 */ s32               unk_268;
    /* 0x26C */ u16               unk_26C;
    /* 0x26E */ u8                unk_26E[0x2];
    /* 0x270 */ s32               unk_270;
} Boss00Lrg; // Size: 0x274

typedef struct Boss00OBJUG {
    /* 0x00 */ BattleSprite      sprite;
    /* 0x60 */ s32               unk_60;
    /* 0x64 */ s32               unk_64;
    /* 0x68 */ s32               unk_68;
    /* 0x6C */ s32               bounceVelocity;
    /* 0x70 */ Boss00Bounce      bounce;
    /* 0x76 */ u8                unk_76[0x2];
    /* 0x78 */ void*             unk_78;
    /* 0x7C */ s16               unk_7C;
    /* 0x7E */ s16               unk_7E;
    /* 0x80 */ s16               unk_80;
    /* 0x82 */ u8                unk_82[0x2];
    /* 0x84 */ Boss00AttackSpawn spawn;
} Boss00OBJUG; // Size: 0x94

/// Creation arguments of Task_Boss00Sml_RG_Spl: the spawn record plus where the small Noise flies.
typedef struct Boss00SmlSplArgs {
    /* 0x00 */ BattleEnemySpawn spawn;
    /* 0x14 */ s32              unk_14;
    /* 0x18 */ s32              unk_18;
    /* 0x1C */ s32              unk_1C;
    /* 0x20 */ u16              unk_20;
    /* 0x22 */ s16              unk_22;
} Boss00SmlSplArgs; // Size: 0x24

struct Boss00Sml;
typedef void (*Boss00SmlCallback)(struct Boss00Sml*);

typedef struct Boss00Sml {
    BattleEnemyActor;
    /* 0x1C0 */ s16               unk_1C0;
    /* 0x1C2 */ s16               unk_1C2;
    /* 0x1C4 */ s16               unk_1C4;
    /* 0x1C6 */ u16               unk_1C6;
    /* 0x1C8 */ Boss00SmlCallback unk_1C8;
    /* 0x1CC */ s32               unk_1CC;
    /* 0x1D0 */ s32               unk_1D0;
    /* 0x1D4 */ s32               unk_1D4;
    /* 0x1D8 */ s32               unk_1D8;
    /* 0x1DC */ s32               unk_1DC;
    /* 0x1E0 */ s32               unk_1E0;
    /* 0x1E4 */ s32               unk_1E4;
    /* 0x1E8 */ s32               unk_1E8;
    /* 0x1EC */ s32               unk_1EC;
    /* 0x1F0 */ s32               unk_1F0;
    /* 0x1F4 */ s32               unk_1F4;
    /* 0x1F8 */ u8                unk_1F8[0xC];
    /* 0x204 */ s32               unk_204;
} Boss00Sml; // Size: 0x208

typedef struct Boss00Sonic {
    /* 0x00 */ BattleSprite      sprite;
    /* 0x60 */ BattleEnemyActor* unk_60;
    /* 0x64 */ u16               unk_64;
    /* 0x66 */ u16               unk_66;
    /* 0x68 */ u16               unk_68;
    /* 0x6A */ u16               unk_6A;
    /* 0x6C */ Boss00AttackSpawn spawn;
    /* 0x7C */ u8                unk_7C[0x4];
    /* 0x80 */ s32               unk_80;
    /* 0x84 */ s32               unk_84;
    /* 0x88 */ s32               unk_88;
    /* 0x8C */ s32               unk_8C;
    /* 0x90 */ s32               unk_90;
    /* 0x94 */ s32               unk_94;
    /* 0x98 */ s32               unk_98;
    /* 0x9C */ s32               unk_9C;
    /* 0xA0 */ s32               unk_A0;
} Boss00Sonic; // Size: 0xA4

typedef struct Boss00Spark {
    /* 0x00 */ BattleSprite      sprite;
    /* 0x60 */ Boss00AttackSpawn spawn;
    /* 0x70 */ BattleEnemyActor* owner;
} Boss00Spark; // Size: 0x74

typedef struct Boss00Supple {
    /* 0x00 */ BattleSprite      sprite;
    /* 0x60 */ Boss00AttackSpawn spawn;
    /* 0x70 */ void*             unk_70;
    /* 0x74 */ s32               unk_74;
    /* 0x78 */ s32               unk_78;
    /* 0x7C */ Vec               vec_7C;
    /* 0x88 */ s32               unk_88;
    /* 0x8C */ s32               unk_8C;
    /* 0x90 */ s32               unk_90;
    /* 0x94 */ u8                unk_94[0x4];
    /* 0x98 */ s32               unk_98;
    /* 0x9C */ s32               unk_9C;
    /* 0xA0 */ s32               unk_A0;
    /* 0xA4 */ s32               unk_A4;
} Boss00Supple; // Size: 0xA8

typedef struct Boss00SuppleTaskStages {
    /* 0x00 */ TaskStages stages;
    /* 0x10 */ u32        unused[5];
} Boss00SuppleTaskStages; // Size: 0x24

typedef struct Boss00fRG {
    BattleEnemyActor;
    /* 0x1C0 */ BattleSprite sprite_1C0[5];
    /* 0x3A0 */ s16          unk_3A0;
    /* 0x3A2 */ u8           unk_3A2[0x2];
    /* 0x3A4 */ s16          unk_3A4;
    /* 0x3A6 */ u8           unk_3A6[0x2];
    /* 0x3A8 */ void*        unk_3A8;
    /* 0x3AC */ s32          unk_3AC;
} Boss00fRG; // Size: 0x3B0

struct BtlFldBoss00;
typedef void (*BtlFldBoss00Callback)(struct BtlFldBoss00*);

typedef struct BtlFldBoss00 {
    /* 0x00 */ BgLayer              layer;
    /* 0xBC */ BattleStage*         camera;
    /* 0xC0 */ s16                  stateTimer;
    /* 0xC2 */ s16                  stateStep;
    /* 0xC4 */ BtlFldBoss00Callback state;
} BtlFldBoss00; // Size: 0xC8

typedef struct BtlObsBoss00 {
    /* 0x00 */ u8           unk_00[0x2];
    /* 0x02 */ u16          unk_02;
    /* 0x04 */ BattleActor  actor;
    /* 0x80 */ u8           unk_80[0x1C];
    /* 0x9C */ s32          unk_9C;
    /* 0xA0 */ s32          unk_A0;
    /* 0xA4 */ s32          unk_A4;
    /* 0xA8 */ u8           unk_A8[0x1C];
    /* 0xC4 */ BattleSprite sprites[2];
    /* 0x184 */ void*       unk_184;
    /* 0x188 */ s16         unk_188;
    /* 0x18A */ s16         unk_18A;
    /* 0x18C */ s32         unk_18C;
    /* 0x190 */ s32         unk_190;
} BtlObsBoss00; // Size: 0x194

void func_ov003_020cb0b4(void*, void*, s32);
s32  func_ov003_0208656c(void);

BgResource* func_ov018_020f1080(s32 arg0, s32 arg1, void* arg2, s32 arg3, u32 arg4, u32 arg5);
void        func_ov018_020f1118(BgLayer* bg, BgLayerParams* params);
void        func_ov018_020f16e0(BgLayer* bg);
void        func_ov018_020f176c(BgLayer* bg);
void        func_ov018_020f1860(BgLayer* bg, s32 offsetX, s32 offsetY);
void        func_ov018_020f186c(void);
void        func_ov018_020f1910(BtlFldBoss00* arg0, BtlFldBoss00Callback arg1);
void        func_ov018_020f1924(BtlFldBoss00* arg0);
void        func_ov018_020f19a0(BtlFldBoss00* arg0);
void        func_ov018_020f1a90(BattleStage* arg0);
void        func_ov018_020f1b94(BgLayerParams* params, s32 index);
s32         func_ov018_020f1be4(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020f1d68(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020f1db0(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020f1e58(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020f1e60(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020f1e90(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
BgResource* func_ov018_020f1ed8(s32 arg0, s32 arg1, void* arg2, s32 arg3, u32 arg4, u32 arg5);
void        func_ov018_020f1f70(BgLayer* bg, BgLayerParams* params);
void        func_ov018_020f2538(BgLayer* bg);
void        func_ov018_020f25c4(BgLayer* bg);
void        func_ov018_020f26b8(BgLayer* bg, s32 offsetX, s32 offsetY);
void        func_ov018_020f26c4(void);
void        func_ov018_020f2768(BtlFldBoss00* arg0, BtlFldBoss00Callback arg1);
void        func_ov018_020f277c(BattleStage* arg0);
void        func_ov018_020f2904(BtlFldBoss00* arg0);
void        func_ov018_020f296c(BgLayerParams* params, s32 index);
s32         func_ov018_020f29b0(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020f2b44(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020f2ba8(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020f2c5c(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020f2c64(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020f2c98(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
void        func_ov018_020f2ce0(Boss00Sml* arg0);
void        func_ov018_020f2d90(Boss00Sml* arg0, u16 arg1, s32 arg2);
void        func_ov018_020f2e48(Boss00Sml* arg0, void (*arg1)(Boss00Sml*));
void        func_ov018_020f2e70(Boss00Sml* arg0);
void        func_ov018_020f309c(Boss00Sml* arg0);
void        func_ov018_020f3284(Boss00Sml* arg0);
void        func_ov018_020f339c(Boss00Sml* arg0);
void        func_ov018_020f34ec(Boss00Sml* arg0);
void        func_ov018_020f37c4(Boss00Sml* arg0);
void        func_ov018_020f3be8(Boss00Sml* arg0);
void        func_ov018_020f40f0(Boss00Sml* arg0);
void        func_ov018_020f4220(Boss00Sml* arg0);
void        func_ov018_020f4520(Boss00Sml* arg0);
void        func_ov018_020f45c0(Boss00Sml* arg0);
s32         func_ov018_020f4668(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020f48f4(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020f4bf0(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020f4da4(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020f4ea0(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020f4ed4(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
s32         func_ov018_020f4f1c(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
void        func_ov018_020f4f64(Boss00Supple* arg0);
void        func_ov018_020f4f90(Boss00Supple* arg0, void (*arg1)(Boss00Supple*));
void        func_ov018_020f4fa4(Boss00Supple* arg0);
void        func_ov018_020f5070(Boss00Supple* arg0);
s32         func_ov018_020f53d8(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020f55c4(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020f5610(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020f5690(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020f56a4(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
void        func_ov018_020f56ec(Boss00Lrg* arg0);
void        func_ov018_020f573c(Boss00Lrg* arg0);
s32         func_ov018_020f574c(Boss00Lrg* arg0, u32 arg1, s32 arg2);
void        func_ov018_020f58e4(Boss00Lrg* arg0, s16 arg1, s32 arg2, s32 arg3);
void        func_ov018_020f58fc(Boss00Lrg* arg0, s16 arg1, s32 arg2, s32 arg3);
s32         func_ov018_020f596c(Boss00Lrg* arg0, s32 arg1);
void        func_ov018_020f599c(Boss00Lrg* arg0);
void        func_ov018_020f5b54(Boss00Lrg* arg0, s32 x, s32 y, s32 z, s32 arg4, s32 arg5, s32 arg6, u16 arg7, s16 arg8);
void        func_ov018_020f5be8(Boss00Lrg* arg0, s32 arg1, s32 arg2, s32 arg3);
void        func_ov018_020f5d6c(Boss00Lrg* arg0, s32 arg1, s32 arg2, s32 arg3);
void        func_ov018_020f5d8c(Boss00Lrg* arg0, s32 arg1, s32 arg2, s32 arg3);
void        func_ov018_020f5f08(Boss00Lrg* arg0, s32 arg1, s32 arg2, s32 arg3);
void        func_ov018_020f5f28(Boss00Lrg* arg0);
void        func_ov018_020f5f4c(Boss00Lrg* arg0, void (*arg1)(Boss00Lrg*));
void        func_ov018_020f5f98(Boss00Lrg* arg0, void (*arg1)(Boss00Lrg*));
void        func_ov018_020f5fac(Boss00Lrg* arg0);
void        func_ov018_020f60a0(Boss00Lrg* arg0);
void        func_ov018_020f6134(Boss00Lrg* arg0);
void        func_ov018_020f6194(Boss00Lrg* arg0);
void        func_ov018_020f637c(Boss00Lrg* arg0);
void        func_ov018_020f6498(Boss00Lrg* arg0);
void        func_ov018_020f6ac0(Boss00Lrg* arg0);
void        func_ov018_020f6dac(Boss00Lrg* arg0);
void        func_ov018_020f705c(Boss00Lrg* arg0);
void        func_ov018_020f755c(Boss00Lrg* arg0);
void        func_ov018_020f7b70(Boss00Lrg* arg0);
void        func_ov018_020f7f70(Boss00Lrg* arg0);
void        func_ov018_020f802c(Boss00Lrg* arg0);
s32         func_ov018_020f8150(Boss00Lrg* arg0);
void        func_ov018_020f8280(Boss00Lrg* arg0);
void        func_ov018_020f86e0(Boss00Lrg* arg0);
void        func_ov018_020f87c8(Boss00Lrg* arg0);
void        func_ov018_020f8980(Boss00Lrg* arg0);
void        func_ov018_020f8b48(Boss00Lrg* arg0);
void        func_ov018_020f8b70(Boss00Lrg* arg0);
void        func_ov018_020f90d0(Boss00Lrg* arg0);
void        func_ov018_020f9354(Boss00Lrg* arg0);
void        func_ov018_020fa234(Boss00Lrg* arg0);
void        func_ov018_020fa50c(Boss00Lrg* arg0);
s32         func_ov018_020fa924(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020faa78(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020faf00(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fafe4(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fb0b0(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
s32         func_ov018_020fb0f8(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fb1c8(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fb2ac(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fb548(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fb5cc(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fb660(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fb674(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
s32         func_ov018_020fb6bc(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
void        func_ov018_020fb704(Boss00Lrg* boss, Boss00AttackSpawn* spawn);
void        func_ov018_020fb73c(Boss00Lrg* boss, Boss00AttackSpawn* spawn);
s32         func_ov018_020fb774(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fb844(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fc028(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fc088(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fc09c(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
void        func_ov018_020fc0e4(Boss00Lrg* boss, Boss00AttackSpawn* spawn);
s32         func_ov018_020fc11c(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fc1c0(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fc2ac(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fc31c(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fc330(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
void        func_ov018_020fc378(Boss00Lrg* arg0);
s32         func_ov018_020fc3ac(TaskPool* arg0, Task* arg1, void* arg2);
void        func_ov018_020fc5fc(Boss00Cross* arg0);
s32         func_ov018_020fc898(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fcb28(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fcbbc(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fcbdc(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
void        func_ov018_020fcc24(Boss00Lrg* boss, Boss00AttackSpawn* spawn);
void        func_ov018_020fcc5c(Boss00fRG* arg0);
void        func_ov018_020fcda0(Boss00fRG* arg0);
void        func_ov018_020fcdc8(Boss00fRG* arg0, void (*arg1)(Boss00fRG*));
void        func_ov018_020fcdf0(Boss00fRG* arg0);
void        func_ov018_020fce78(Boss00fRG* arg0);
void        func_ov018_020fced0(Boss00fRG* arg0);
void        func_ov018_020fcee4(Boss00fRG* arg0);
s32         func_ov018_020fd024(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fd124(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fd1a0(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fd1ec(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fd22c(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
s32         func_ov018_020fd274(TaskPool* arg0, Task* arg1, Boss00BlinkParams* arg2, s32 arg3);
s32         func_ov018_020fd57c(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fd5a4(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fd5cc(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fd6c8(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fd738(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fd7a8(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fd7c8(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
s32         func_ov018_020fd810(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
void        func_ov018_020fd858(Boss00Lrg* arg0, s32 arg1);
s32         func_ov018_020fd9a0(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
s32         func_ov018_020fdbf8(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fdc38(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fde50(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fde58(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fde70(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
void        func_ov018_020fdeb8(Boss00OBJUG* arg0, void (*arg1)(Boss00OBJUG*));
s32         func_ov018_020fdecc(Boss00Bounce* bounce, s32* position, s32* velocity);
void        func_ov018_020fe090(Boss00OBJUG* arg0);
void        func_ov018_020fe18c(Boss00OBJUG* arg0);
s32         func_ov018_020fe1c0(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fe2bc(TaskPool* arg0, Task* arg1);
s32         func_ov018_020fe318(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fe360(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fe3c8(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fe3dc(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
void        func_ov018_020fe424(void);
void        func_ov018_020fe5d8(BtlObsBoss00* arg0, void (*arg1)(BtlObsBoss00*));
s32         func_ov018_020fe600(BattleActor* actor);
void        func_ov018_020fe62c(BtlObsBoss00* arg0);
void        func_ov018_020fe65c(BtlObsBoss00* arg0);
void        func_ov018_020fe668(BtlObsBoss00* arg0);
void        func_ov018_020fe6ac(BtlObsBoss00* arg0);
void        func_ov018_020fe730(BtlObsBoss00* arg0);
s32         func_ov018_020fe7c8(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fe8b8(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fe9a4(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fe9e8(TaskPool* arg0, Task* arg1, void* arg2);
s32         func_ov018_020fea10(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);

extern const BinIdentifier data_ov018_020fea58;
extern const TaskStages    data_ov018_020fea60;
extern const BgLayerParams data_ov018_020fea70[4];
extern const TaskHandle    data_ov018_020feb70;
/* Interior labels share storage so indexed tables retain their retail layout. */
extern char                         data_ov018_020ff3c0[24];
extern char                         data_ov018_020ff3d8[32];
extern u16                          data_ov018_020ff640;
extern u16                          data_ov018_020ff642;
extern u16                          data_ov018_020ff644;
extern u16                          data_ov018_020ff646;
extern u16                          data_ov018_020ff648[2];
extern const BinIdentifier          data_ov018_020feb7c;
extern const TaskStages             data_ov018_020feb84;
extern const BgLayerParams          data_ov018_020feb94[3];
extern const TaskHandle             data_ov018_020fec54;
extern char                         data_ov018_020ff3f8[20];
extern char                         data_ov018_020ff40c[32];
extern s32                          data_ov018_020ff64c;
extern s32                          data_ov018_020ff650;
extern s32                          data_ov018_020ff654;
extern Boss00SmlCallback const      data_ov018_020fec60[2];
extern const u32                    data_ov018_020fec68[3];
extern const u32                    data_ov018_020fec74[3];
extern const TaskStages             data_ov018_020fec80;
extern const BinIdentifier          data_ov018_020fec90[1];
extern const BinIdentifier          data_ov018_020fec98;
extern const TaskStages             data_ov018_020feca0;
extern const BattleSpriteDesc       data_ov018_020fecb0;
extern const BattleSpriteDesc       data_ov018_020fecc0;
extern const BattleSpriteDesc*      data_ov018_020ff42c[2];
extern char                         data_ov018_020ff434[20];
extern const u8                     data_ov018_020fecd0[2];
extern const u8                     data_ov018_020fecd2[2];
extern const u8                     data_ov018_020fecd4[2];
extern const u8                     data_ov018_020fecd6[146];
extern char                         data_ov018_020ff448[24];
extern char                         data_ov018_020ff460[28];
extern char                         data_ov018_020ff47c[28];
extern const TaskHandle             data_ov018_020fed68;
extern const TaskHandle             data_ov018_020fed74;
extern const TaskHandle             data_ov018_020fed80;
extern const Boss00SuppleTaskStages data_ov018_020fed8c;
extern char                         data_ov018_020ff498[20];
extern const TaskStages             data_ov018_020fedb0;
extern const BattleSpriteDesc       data_ov018_020fedc0;
extern const BattleSpriteDesc       data_ov018_020fedd0;
extern const BattleSpriteDesc       data_ov018_020fede0;
extern const BinIdentifier          data_ov018_020fedf0;
extern const BinIdentifier          data_ov018_020fedf8;
extern const BinIdentifier          data_ov018_020fee00;
extern const u8                     data_ov018_020fee08[2][6][7];
extern const u32                    data_ov018_020fee5c[34];
extern const BattleSpriteAnim       data_ov018_020feee4[68];
extern u32                          data_ov018_020ff4ac[1];
extern u32                          data_ov018_020ff4b0[2];
extern char                         data_ov018_020ff4b8[16];
extern char                         data_ov018_020ff4c8[24];
extern char                         data_ov018_020ff4e0[28];
extern char                         data_ov018_020ff4fc[28];
extern const TaskHandle             data_ov018_020ff104;
extern const TaskHandle             data_ov018_020ff110;
extern const TaskHandle             data_ov018_020ff11c;
extern const TaskStages             data_ov018_020ff128;
extern const TaskStages             data_ov018_020ff138;
extern const BattleSpriteAnim       data_ov018_020ff148[2];
extern char                         data_ov018_020ff518[20];
extern char                         data_ov018_020ff52c[20];
extern const TaskHandle             data_ov018_020ff158;
extern const TaskStages             data_ov018_020ff164;
extern const BattleSpriteAnim       data_ov018_020ff174[6];
extern char                         data_ov018_020ff540[20];
extern const BattleSpriteAnim       data_ov018_020ff1a4[1];
extern const TaskHandle             data_ov018_020ff1ac;
extern const Boss00GlideTaskStages  data_ov018_020ff1b8;
extern char                         data_ov018_020ff554[20];
extern const TaskHandle             data_ov018_020ff1cc;
extern const TaskStages             data_ov018_020ff1d8;
extern const BattleSpriteAnim       data_ov018_020ff1e8[2];
extern char                         data_ov018_020ff568[20];
extern const TaskHandle             data_ov018_020ff1f8;
extern const TaskStages             data_ov018_020ff204;
extern const s16                    data_ov018_020ff214[10][3];
extern char                         data_ov018_020ff57c[16];
extern const TaskHandle             data_ov018_020ff250;
extern const TaskHandle             data_ov018_020ff25c;
extern const TaskStages             data_ov018_020ff268;
extern const TaskStages             data_ov018_020ff278;
extern const BattleSpriteAnim       data_ov018_020ff288[2];
extern char                         data_ov018_020ff58c[20];
extern char                         data_ov018_020ff5a0[20];
extern const u32                    data_ov018_020ff298[2];
extern const BattleSpriteAnim       data_ov018_020ff2a0[4];
extern const TaskHandle             data_ov018_020ff2c0;
extern const TaskHandle             data_ov018_020ff2cc;
extern char                         data_ov018_020ff5b4[20];
extern char                         data_ov018_020ff5c8[20];
extern u8                           data_ov018_020ff658[8];
extern const Boss00LightTaskStages  data_ov018_020ff2d8;
extern const BinIdentifier          data_ov018_020ff2f0;
extern const TaskHandle             data_ov018_020ff2f8;
extern const u16                    data_ov018_020ff304[7];
extern const u16                    data_ov018_020ff312[7];
extern const TaskStages             data_ov018_020ff320;
extern const BattleSpriteAnim       data_ov018_020ff330[7];
extern char                         data_ov018_020ff5dc[20];
extern const u16                    data_ov018_020ff368[4];
extern const TaskStages             data_ov018_020ff370;
extern const BattleSpriteAnim       data_ov018_020ff380[4];
extern const TaskHandle             data_ov018_020ff3a0;
extern char                         data_ov018_020ff5f0[36];
extern char                         data_ov018_020ff614[44];

#endif
