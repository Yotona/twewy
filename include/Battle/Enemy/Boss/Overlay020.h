#ifndef TWEWY_BATTLE_ENEMY_BOSS_OVERLAY020_H
#define TWEWY_BATTLE_ENEMY_BOSS_OVERLAY020_H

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
#include "Engine/Overlay/OverlayDispatcher.h"
#include "Engine/Overlay/OverlayManager.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/ResourceMgr.h"
#include "Engine/Resources/ScreenMapper.h"
#include <nitro/fx.h>
#include <nitro/gx.h>
#include <nitro/mi/cpumem.h>

struct BtlBoss05BindShot;
typedef void (*BtlBoss05BindShotCallback)(struct BtlBoss05BindShot*);

typedef struct BtlBoss05BindShot {
    BattleEnemyActor;
    /* 0x1C0 */ s16                       unk_1C0;
    /* 0x1C2 */ u8                        unk_1C2[0x2];
    /* 0x1C4 */ s16                       unk_1C4;
    /* 0x1C6 */ s16                       unk_1C6;
    /* 0x1C8 */ s32                       unk_1C8;
    /* 0x1CC */ u8                        unk_1CC[0x4];
    /* 0x1D0 */ s32                       unk_1D0;
    /* 0x1D4 */ BtlBoss05BindShotCallback unk_1D4;
    /* 0x1D8 */ s32                       unk_1D8;
    /* 0x1DC */ s32                       unk_1DC;
    /* 0x1E0 */ u16                       unk_1E0;
    /* 0x1E2 */ s16                       unk_1E2;
    /* 0x1E4 */ s32                       unk_1E4;
    /* 0x1E8 */ s32                       unk_1E8;
    /* 0x1EC */ s32                       unk_1EC;
} BtlBoss05BindShot; // Size: 0x1F0

struct BtlBoss05RG;
typedef void (*BtlBoss05RGCallback)(struct BtlBoss05RG*);

typedef struct BtlBoss05RG {
    BattleEnemyActor;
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
} BtlBoss05RG; // Size: 0x2B8

struct BtlBoss05ShotRG;
typedef void (*BtlBoss05ShotRGCallback)(struct BtlBoss05ShotRG*);

typedef struct BtlBoss05ShotRG {
    /* 0x00 */ BattleSprite            sprite;
    /* 0x60 */ s16                     unk_60;
    /* 0x62 */ u8                      unk_62[0x2];
    /* 0x64 */ s16                     unk_64;
    /* 0x66 */ s16                     unk_66;
    /* 0x68 */ Data*                   unk_68;
    /* 0x6C */ u8                      unk_6C[0x4];
    /* 0x70 */ Vec                     position;
    /* 0x7C */ BtlBoss05ShotRGCallback state;
    /* 0x80 */ u16                     unk_80;
    /* 0x82 */ u16                     unk_82;
    /* 0x84 */ s32                     unk_84;
    /* 0x88 */ s32                     unk_88;
} BtlBoss05ShotRG; // Size: 0x8C

struct BtlBoss05ShotUG;
typedef void (*BtlBoss05ShotUGCallback)(struct BtlBoss05ShotUG*);

typedef struct BtlBoss05ShotUG {
    /* 0x00 */ BattleSprite            sprite;
    /* 0x60 */ s16                     unk_60;
    /* 0x62 */ u8                      unk_62[0x2];
    /* 0x64 */ s16                     unk_64;
    /* 0x66 */ s16                     unk_66;
    /* 0x68 */ Data*                   unk_68;
    /* 0x6C */ u8                      unk_6C[0x4];
    /* 0x70 */ Vec                     position;
    /* 0x7C */ u16                     unk_7C;
    /* 0x7E */ u16                     unk_7E;
    /* 0x80 */ s32                     unk_80;
    /* 0x84 */ BtlBoss05ShotUGCallback state;
    /* 0x88 */ s16                     unk_88;
    /* 0x8A */ u16                     unk_8A;
    /* 0x8C */ s32                     unk_8C;
    /* 0x90 */ s32                     unk_90;
} BtlBoss05ShotUG; // Size: 0x94

struct BtlBoss05UG;
typedef void (*BtlBoss05UGCallback)(struct BtlBoss05UG*);

/// State callbacks copied together before selecting the next UG state.
typedef struct BtlBoss05UGStateTable {
    BtlBoss05UGCallback steps[3];
} BtlBoss05UGStateTable;

typedef struct BtlBoss05UG {
    BattleEnemyActor;
    /* 0x1C0 */ BattleShake scriptedMotion;
    /* 0x1D0 */ struct {
        s32            engine, x, y, z, scaleX, scaleY;
        u16            flags, unk_1A;
        s32            unk_1C, offsetX, offsetY;
        BattleListNode node;
    } subMotion;
    /* 0x204 */ BattleSprite        sprite_204;
    /* 0x264 */ s16                 unk_264;
    /* 0x266 */ s16                 unk_266;
    /* 0x268 */ s32                 unk_268;
    /* 0x26C */ s32                 unk_26C;
    /* 0x270 */ s32                 unk_270;
    /* 0x274 */ s32                 unk_274;
    /* 0x278 */ s32                 unk_278;
    /* 0x27C */ s32                 unk_27C;
    /* 0x280 */ s32                 unk_280;
    /* 0x284 */ BtlBoss05UGCallback unk_284;
    /* 0x288 */ BtlBoss05UGCallback unk_288;
    /* 0x28C */ Data*               unk_28C;
    /* 0x290 */ void*               unk_290;
    /* 0x294 */ s32                 unk_294;
    /* 0x298 */ s32                 unk_298;
    /* 0x29C */ s32                 unk_29C;
} BtlBoss05UG; // Size: 0x2A0

/// Spawn arguments of Boss05's shots.
typedef struct BtlBoss05ShotArgs {
    /* 0x0 */ Vec position;
    /* 0xC */ u16 unk_0C;
    /* 0xE */ u16 angle;
} BtlBoss05ShotArgs;

/// State shared by Boss05's two RG parts.
typedef struct BtlBoss05RGShared {
    /* 0x0 */ u16          unk_00;
    /* 0x2 */ u16          sfxTimer;
    /* 0x4 */ BtlBoss05RG* parts[2]; // by spriteIndex
} BtlBoss05RGShared;

/// State shared by Boss05's UG parts.
typedef struct BtlBoss05UGShared {
    /* 0x0 */ u16 sfxTimers[3];
    /* 0x6 */ u16 positionIndex; // into data_ov020_020f71a4
    /* 0x8 */ u16 unk_08;
    /* 0xA */ u16 unk_0A;
} BtlBoss05UGShared;

// The shared states are stored as byte arrays: retail addresses each of them on its own, which mwcc only does
// for byte arrays (other BSS objects of a unit are reached from one pooled base). These views name their fields.
#define gBoss05RGShared      (*(BtlBoss05RGShared*)data_ov020_020f7644)
#define gBoss05UGShared      (*(BtlBoss05UGShared*)data_ov020_020f7650)
#define gBoss05PendingScreen (*(s32*)data_ov020_020f765c)
#define gBoss05BindMode      (*(u16*)data_ov020_020f7640)

typedef BtlBossFieldRG BtlFieldBoss05RG;

struct BtlFieldBoss05UG;
typedef void (*BtlFieldBoss05UGCallback)(struct BtlFieldBoss05UG*);

typedef struct BtlFieldBoss05UG {
    /* 0x00 */ BattleStage*             unk_00;
    /* 0x04 */ Data*                    unk_04;
    /* 0x08 */ Data*                    unk_08;
    /* 0x0C */ PaletteResource*         unk_0C;
    /* 0x10 */ s32                      unk_10;
    /* 0x14 */ s32                      unk_14;
    /* 0x18 */ ScreenMapEntry           screenMapEntrys[2];
    /* 0x68 */ void*                    tiles[2][2];
    /* 0x78 */ s16                      unk_78;
    /* 0x7A */ s16                      unk_7A;
    /* 0x7C */ BtlFieldBoss05UGCallback state;
} BtlFieldBoss05UG; // Size: 0x80

void func_ov020_020f1080(BtlBoss05RG* arg0, void (*arg1)(BtlBoss05RG*));
void func_ov020_020f10a4(BtlBoss05RG* arg0, u16 arg1, s32 arg2);
void func_ov020_020f1158(BtlBoss05RG* arg0);
void func_ov020_020f1188(BtlBoss05RG* arg0);
void func_ov020_020f14c8(BtlBoss05RG* arg0);
void func_ov020_020f160c(BtlBoss05RG* arg0);
void func_ov020_020f1690(BtlBoss05RG* arg0);
void func_ov020_020f16e0(BtlBoss05RG* arg0);
void func_ov020_020f1708(BtlBoss05RG* arg0);
void func_ov020_020f17cc(BtlBoss05RG* arg0);
void func_ov020_020f17f0(BtlBoss05RG* arg0);
void func_ov020_020f1844(BtlBoss05RG* arg0);
void func_ov020_020f18b4(BtlBoss05RG* arg0);
s32  func_ov020_020f195c(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov020_020f1c90(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov020_020f1da0(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov020_020f1f28(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov020_020f1f6c(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
void func_ov020_020f1fb4(BtlBoss05UG* arg0, void (*arg1)(BtlBoss05UG*));
void func_ov020_020f1fd8(BtlBoss05UG* arg0, s32 arg1);
void func_ov020_020f2010(BtlBoss05UG* arg0, u16 arg1, s32 arg2);
void func_ov020_020f20c4(BtlBoss05UG* arg0);
s32  func_ov020_020f20f8(s32* arg0, s32* arg1, s32* arg2, s32* arg3);
s32  func_ov020_020f21cc(s32 arg0, BtlBoss05ShotArgs* shotArgs);
s32  func_ov020_020f2244(s32 arg0, BtlBoss05ShotArgs* shotArgs);
s32  func_ov020_020f22cc(BtlBoss05UG* arg0);
s32  func_ov020_020f2338(BtlBoss05UG* arg0);
void func_ov020_020f2394(BtlBoss05UG* arg0);
void func_ov020_020f2618(BtlBoss05UG* arg0);
void func_ov020_020f2668(BtlBoss05UG* arg0);
void func_ov020_020f27b4(BtlBoss05UG* arg0);
void func_ov020_020f2a08(BtlBoss05UG* arg0);
void func_ov020_020f2e58(BtlBoss05UG* arg0);
void func_ov020_020f31f4(BtlBoss05UG* arg0);
void func_ov020_020f3584(BtlBoss05UG* arg0);
void func_ov020_020f3634(BtlBoss05UG* arg0);
void func_ov020_020f38b0(BtlBoss05UG* arg0);
void func_ov020_020f3b1c(BtlBoss05UG* arg0);
void func_ov020_020f3c3c(BtlBoss05UG* arg0);
void func_ov020_020f3d5c(BtlBoss05UG* arg0);
void func_ov020_020f3da0(BtlBoss05UG* arg0);
void func_ov020_020f3e38(BtlBoss05UG* arg0);
void func_ov020_020f3ea0(BtlBoss05UG* arg0);
void func_ov020_020f3f24(BtlBoss05UG* arg0);
void func_ov020_020f3fb4(BtlBoss05UG* arg0);
void func_ov020_020f406c(BtlBoss05UG* arg0);
s32  func_ov020_020f4130(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov020_020f45e4(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov020_020f481c(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov020_020f49b8(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov020_020f4a04(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
void func_ov020_020f4a4c(BtlFieldBoss05RG* arg0, void (*arg1)(BtlFieldBoss05RG*));
void func_ov020_020f4a60(void);
void func_ov020_020f4b14(BtlFieldBoss05RG* arg0);
void func_ov020_020f4b8c(BattleStage* arg0);
void func_ov020_020f4c60(BtlFieldBoss05RG* arg0);
s32  func_ov020_020f4d54(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov020_020f535c(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov020_020f53c0(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov020_020f53c8(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov020_020f5478(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
void func_ov020_020f54c0(void);
void func_ov020_020f556c(BtlFieldBoss05UG* arg0, void (*arg1)(BtlFieldBoss05UG*));
void func_ov020_020f5580(BattleStage* arg0);
void func_ov020_020f56c0(BtlFieldBoss05UG* arg0);
void func_ov020_020f57b4(BtlFieldBoss05UG* arg0);
s32  func_ov020_020f5818(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov020_020f5d34(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov020_020f5d88(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov020_020f5d90(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov020_020f5e10(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
void func_ov020_020f5e58(BtlBoss05ShotRG* arg0, void (*arg1)(BtlBoss05ShotRG*));
void func_ov020_020f5e68(BtlBoss05ShotRG* arg0);
s32  func_ov020_020f5f74(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov020_020f6054(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov020_020f6090(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov020_020f60ec(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov020_020f610c(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
void func_ov020_020f6154(BtlBoss05ShotUG* arg0, void (*arg1)(BtlBoss05ShotUG*));
void func_ov020_020f6164(BtlBoss05ShotUG* arg0);
s32  func_ov020_020f6288(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov020_020f64c4(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov020_020f6500(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov020_020f655c(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov020_020f657c(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
void func_ov020_020f65c4(BtlBoss05BindShot* arg0, void (*arg1)(BtlBoss05BindShot*));
void func_ov020_020f65e8(BtlBoss05BindShot* arg0);
void func_ov020_020f6648(BtlBoss05BindShot* arg0, s32 arg1);
s32  func_ov020_020f66c4(BtlBoss05BindShot* arg0);
void func_ov020_020f6760(BtlBoss05BindShot* arg0);
void func_ov020_020f684c(BtlBoss05BindShot* arg0);
void func_ov020_020f68ec(BtlBoss05BindShot* arg0);
void func_ov020_020f698c(BtlBoss05BindShot* arg0);
void func_ov020_020f69f0(BtlBoss05BindShot* arg0);
s32  func_ov020_020f6a88(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov020_020f6b90(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov020_020f6c44(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov020_020f6ce0(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov020_020f6d3c(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);

extern const BattleSpriteDesc      data_ov020_020f6d84;
extern const BattleSpriteDesc      data_ov020_020f6d94;
extern const BattleSpriteDesc      data_ov020_020f6da4;
extern const BattleSpriteDesc      data_ov020_020f6db4;
extern const BattleSpriteAnim      data_ov020_020f6dc4[3];
extern const BinIdentifier         data_ov020_020f6ddc;
extern const BinIdentifier         data_ov020_020f6de4;
extern const BinIdentifier         data_ov020_020f6dec;
extern const BinIdentifier         data_ov020_020f6df4;
extern const BinIdentifier         data_ov020_020f6dfc;
extern const BinIdentifier         data_ov020_020f6e04;
extern const BattleSpriteAnim      data_ov020_020f6e0c[8];
extern const BattleSpriteAnim      data_ov020_020f6e4c[24];
extern const BattleSpriteDesc      data_ov020_020f6f0c;
extern const s16                   data_ov020_020f6f1c[8];
extern const s16                   data_ov020_020f6f2c[24];
extern const TaskHandle            data_ov020_020f6f5c;
extern const TaskStages            data_ov020_020f6f68;
extern const u32                   data_ov020_020f6f78[3];
extern const BtlBoss05UGStateTable data_ov020_020f6f84;
extern const TaskHandle            data_ov020_020f6f90;
extern const TaskStages            data_ov020_020f6f9c;
extern const s32                   data_ov020_020f6fac[5];
extern const TaskHandle            data_ov020_020f6fc0;
extern const TaskStages            data_ov020_020f6fcc;
extern const BattleAnimLayerFrame  data_ov020_020f6fdc[4];
extern const BattleAnimLayerFrame  data_ov020_020f6ffc[4];
extern const TaskHandle            data_ov020_020f701c;
extern const TaskStages            data_ov020_020f7028;
extern const TaskHandle            data_ov020_020f7038;
extern const TaskStages            data_ov020_020f7044;
extern const TaskHandle            data_ov020_020f7054;
extern const TaskStages            data_ov020_020f7060;
extern const TaskHandle            data_ov020_020f7070;
extern const TaskStages            data_ov020_020f707c;
extern const BattleSpriteDesc*     data_ov020_020f70a0[1];
extern const BattleSpriteDesc*     data_ov020_020f70a4[5];
extern char                        data_ov020_020f70b8[32];
extern char                        data_ov020_020f70d8[32];
extern char                        data_ov020_020f70f8[32];
extern char                        data_ov020_020f7118[32];
extern char                        data_ov020_020f7138[32];
extern char                        data_ov020_020f7158[36];
extern char                        data_ov020_020f717c[20];
extern char                        data_ov020_020f7190[20];
extern s32                         data_ov020_020f71a4[1];
extern s32                         data_ov020_020f71a8[7];
extern BattleShakeStep             data_ov020_020f71c4[3];
extern BattleShakeStep             data_ov020_020f71e8[3];
extern BattleShakeStep             data_ov020_020f720c[3];
extern BattleShakeStep             data_ov020_020f7230[3];
extern s32                         data_ov020_020f7254[1];
extern s32                         data_ov020_020f7258[9];
extern s32                         data_ov020_020f727c[1];
extern s32                         data_ov020_020f7280[9];
extern s32                         data_ov020_020f72a4[1];
extern s32                         data_ov020_020f72a8[9];
extern BattleShakeStep             data_ov020_020f72cc[4];
extern BattleShakeStep             data_ov020_020f72fc[4];
extern BattleShakeStep             data_ov020_020f732c[4];
extern BattleShakeStep             data_ov020_020f735c[4];
extern BattleShakeStep             data_ov020_020f738c[6];
extern BattleShakeStep             data_ov020_020f73d4[6];
extern BattleShakeStep             data_ov020_020f741c[6];
extern BattleShakeStep             data_ov020_020f7464[6];
extern BattleShakeStep             data_ov020_020f74ac[11];
extern BattleShakeStep             data_ov020_020f7530[11];
extern char                        data_ov020_020f75b4[24];
extern char                        data_ov020_020f75cc[24];
extern char                        data_ov020_020f75e4[24];
extern char                        data_ov020_020f75fc[24];
extern char                        data_ov020_020f7614[24];
extern u8                          data_ov020_020f762c[20];
extern u8                          data_ov020_020f7640[4];
extern u8                          data_ov020_020f7644[12];
extern u8                          data_ov020_020f7650[12];
extern u8                          data_ov020_020f765c[4];
static inline s32                  Overlay020_MultiplyHigh(s32 a, s32 b) {
    return (s32)(((s64)a * b) >> 32);
}
static inline u32 Overlay020_RotateRight(u32 value, u32 shift) {
    return (value >> shift) | (value << (32 - shift));
}

#endif
