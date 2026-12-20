#ifndef TWEWY_BATTLE_ENEMY_BOSS_OVERLAY021_H
#define TWEWY_BATTLE_ENEMY_BOSS_OVERLAY021_H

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

struct BtlBoss06BindShot;
typedef void (*BtlBoss06BindShotCallback)(struct BtlBoss06BindShot*);

typedef struct BtlBoss06BindShot {
    BattleEnemyActor;
    /* 0x1C0 */ s16                       unk_1C0;
    /* 0x1C2 */ u8                        unk_1C2[0x2];
    /* 0x1C4 */ s16                       unk_1C4;
    /* 0x1C6 */ s16                       unk_1C6;
    /* 0x1C8 */ s32                       unk_1C8;
    /* 0x1CC */ u8                        unk_1CC[0x4];
    /* 0x1D0 */ s32                       unk_1D0;
    /* 0x1D4 */ BtlBoss06BindShotCallback unk_1D4;
    /* 0x1D8 */ s32                       unk_1D8;
    /* 0x1DC */ s32                       unk_1DC;
    /* 0x1E0 */ u16                       unk_1E0;
    /* 0x1E2 */ s16                       unk_1E2;
    /* 0x1E4 */ s32                       unk_1E4;
    /* 0x1E8 */ s32                       unk_1E8;
    /* 0x1EC */ s32                       unk_1EC;
} BtlBoss06BindShot; // Size: 0x1F0

struct BtlBoss06RG;
typedef void (*BtlBoss06RGCallback)(struct BtlBoss06RG*);

/// One step of a keyframed offset: show (x, y) for `duration` frames; a duration of -1 ends the list.
typedef struct BtlBoss06Keyframe {
    /* 0x0 */ s16 duration;
    /* 0x2 */ s16 x;
    /* 0x4 */ s16 y;
} BtlBoss06Keyframe;

/// Plays a BtlBoss06Keyframe list; x/y hold the current offset.
typedef struct BtlBoss06KeyframeAnim {
    /* 0x0 */ s16                      timer;
    /* 0x2 */ s16                      index;
    /* 0x4 */ const BtlBoss06Keyframe* frames;
    /* 0x8 */ s16                      x;
    /* 0xA */ s16                      y;
} BtlBoss06KeyframeAnim;

typedef struct BtlBoss06RG {
    BattleEnemyActor;
    /* 0x1C0 */ BattleSprite          sprite_1C0;
    /* 0x220 */ u8                    unk_220[4];
    /* 0x224 */ BattleAnimSeq         spriteSequence;
    /* 0x230 */ BattleSprite          sprite_230[3];
    /* 0x350 */ BtlBoss06KeyframeAnim offsetAnims[4];
    /* 0x380 */ s16                   unk_380;
    /* 0x382 */ u16                   unk_382;
    /* 0x384 */ s32                   unk_384;
    /* 0x388 */ s32                   unk_388;
    /* 0x38C */ u32                   unk_38C;
    /* 0x390 */ BtlBoss06RGCallback   unk_390;
    /* 0x394 */ s16                   unk_394;
    /* 0x396 */ s8                    unk_396;
    /* 0x397 */ s8                    unk_397;
    /* 0x398 */ s8                    unk_398;
    /* 0x399 */ s8                    unk_399;
    /* 0x39A */ s16                   unk_39A;
    /* 0x39C */ Data*                 unk_39C;
    /* 0x3A0 */ void*                 unk_3A0;
    /* 0x3A4 */ s32                   unk_3A4;
    /* 0x3A8 */ s32                   unk_3A8;
} BtlBoss06RG; // Size: 0x3AC

typedef struct BtlBoss06RGContext {
    u16          counter;
    u16          padding;
    BtlBoss06RG* boss;
} BtlBoss06RGContext;

typedef struct BtlBoss06PartOffsets {
    Vec offsets[3];
} BtlBoss06PartOffsets;

// Creation arguments read by func_ov021_020f5de8. Variant 5 uses speed,
// angle and phase; variants 0-4 select their own values for those fields.
typedef struct BtlBoss06ShotUGParams {
    /* 0x00 */ Vec position;
    /* 0x0C */ s32 speed;
    /* 0x10 */ u16 variant;
    /* 0x12 */ u16 angle;
    /* 0x14 */ u16 phase;
    /* 0x16 */ u16 padding_16;
} BtlBoss06ShotUGParams; // Size: 0x18

struct BtlBoss06ShotUG;
typedef void (*BtlBoss06ShotUGCallback)(struct BtlBoss06ShotUG*);

typedef struct BtlBoss06ShotUG {
    /* 0x00 */ BattleSprite            sprite;
    /* 0x60 */ s16                     unk_60;
    /* 0x62 */ u8                      unk_62[0x2];
    /* 0x64 */ s16                     unk_64;
    /* 0x66 */ s16                     unk_66;
    /* 0x68 */ Vec                     position;
    /* 0x74 */ u16                     unk_74;
    /* 0x76 */ u16                     unk_76;
    /* 0x78 */ u8                      unk_78[0x2];
    /* 0x7A */ u16                     unk_7A;
    /* 0x7C */ s16                     unk_7C;
    /* 0x7E */ u8                      unk_7E[0x2];
    /* 0x80 */ s32                     unk_80;
    /* 0x84 */ BtlBoss06ShotUGCallback state;
    /* 0x88 */ u16                     unk_88;
    /* 0x8A */ u8                      unk_8A[0x2];
    /* 0x8C */ s32                     unk_8C;
    /* 0x90 */ s32                     unk_90;
    /* 0x94 */ s32                     unk_94;
} BtlBoss06ShotUG; // Size: 0x98

struct BtlBoss06SwordBom;
typedef void (*BtlBoss06SwordBomCallback)(struct BtlBoss06SwordBom*);

typedef struct BtlBoss06SwordBom {
    /* 0x00 */ BattleSprite              sprite;
    /* 0x60 */ s16                       unk_60;
    /* 0x62 */ u8                        unk_62[0x2];
    /* 0x64 */ s16                       unk_64;
    /* 0x66 */ s16                       unk_66;
    /* 0x68 */ Vec                       position;
    /* 0x74 */ BtlBoss06SwordBomCallback state;
    /* 0x78 */ u16                       unk_78;
    /* 0x7A */ s16                       unk_7A;
    /* 0x7C */ s32                       unk_7C;
    /* 0x80 */ s32                       unk_80;
    /* 0x84 */ s32                       unk_84;
} BtlBoss06SwordBom; // Size: 0x88

/// The renderer uses 256 colors; retail reserves another 24 opaque bytes.
typedef union BtlBoss06BackdropPalette {
    u16 colors[256];
    u8  storage[536];
} BtlBoss06BackdropPalette;

typedef char BtlBoss06BackdropPaletteSizeCheck[sizeof(BtlBoss06BackdropPalette) == 536 ? 1 : -1];

/// Palette addresses, texture formats and texture addresses for the two backdrop layers.
typedef struct BtlBoss06BackdropDrawParams {
    u32      paletteBase[2];
    GXTexFmt textureFormat[2];
    u32      textureBase[2];
} BtlBoss06BackdropDrawParams; // Size: 0x18

typedef struct BtlBoss06Backdrop {
    /* 0x00 */ Data*   resources[2];
    /* 0x08 */ u8      unk_08[0x24];
    /* 0x2C */ BtlVec2 position;
} BtlBoss06Backdrop; // Size: 0x34

typedef struct BtlBoss06SharedState {
    /* 0x00 */ u16 soundTimer;
    /* 0x02 */ u16 patternIndex;
    /* 0x04 */ u16 bindShotCount;
    /* 0x06 */ u16 backdropIndex;
    /* 0x08 */ s32 scale;
    /* 0x0C */ s32 phaseStep;
    /* 0x10 */ s32 phase;
} BtlBoss06SharedState; // Size: 0x14

struct BtlBoss06UG;
typedef void (*BtlBoss06UGCallback)(struct BtlBoss06UG*);

/// State callbacks copied together before selecting the next UG state.
typedef struct BtlBoss06UGStateTable {
    BtlBoss06UGCallback steps[4];
} BtlBoss06UGStateTable;

typedef struct BtlBoss06UG {
    BattleEnemyActor;
    /* 0x1C0 */ BattleShake         scriptedMotion;
    /* 0x1D0 */ BattleSprite        sprite_1D0;
    /* 0x230 */ s16                 unk_230;
    /* 0x232 */ s16                 unk_232;
    /* 0x234 */ Data*               unk_234;
    /* 0x238 */ Data*               unk_238;
    /* 0x23C */ void*               unk_23C;
    /* 0x240 */ s32                 unk_240;
    /* 0x244 */ s32                 unk_244;
    /* 0x248 */ BattleBgAnimSlot    spriteSlot;
    /* 0x270 */ BtlBoss06Backdrop   backdrop;
    /* 0x2A4 */ s32                 unk_2A4;
    /* 0x2A8 */ s32                 unk_2A8;
    /* 0x2AC */ s32                 unk_2AC;
    /* 0x2B0 */ s32                 unk_2B0;
    /* 0x2B4 */ u32                 unk_2B4;
    /* 0x2B8 */ BtlBoss06UGCallback unk_2B8;
    /* 0x2BC */ s32                 unk_2BC;
    /* 0x2C0 */ s32                 unk_2C0;
    /* 0x2C4 */ s32                 unk_2C4;
    /* 0x2C8 */ s32                 unk_2C8;
} BtlBoss06UG; // Size: 0x2CC

typedef BtlBossFieldRG BtlFieldBoss06RG;

struct BtlFieldBoss06UG;
typedef void (*BtlFieldBoss06UGCallback)(struct BtlFieldBoss06UG*);

typedef struct BtlFieldBoss06UG {
    /* 0x00 */ BattleStage*              unk_00;
    /* 0x04 */ Data*                     unk_04;
    /* 0x08 */ Data*                     unk_08;
    /* 0x0C */ Data*                     unk_0C;
    /* 0x10 */ void*                     unk_10;
    /* 0x14 */ void*                     unk_14;
    /* 0x18 */ PaletteResource*          palettes[4];
    /* 0x28 */ PaletteResource*          unk_28;
    /* 0x2C */ BgResource*               charResources[2];
    /* 0x34 */ ScreenMapEntry            screenMapEntrys[3];
    /* 0xAC */ void*                     tiles[3][4];
    /* 0xDC */ BattleCollider            motions[4];
    /* 0x1AC */ s16                      unk_1AC;
    /* 0x1AE */ s16                      unk_1AE;
    /* 0x1B0 */ BtlFieldBoss06UGCallback state;
    /* 0x1B4 */ s32                      paletteFlags[4];
} BtlFieldBoss06UG; // Size: 0x1C4
BOOL          BtlTouch_IsGesture(u16);
NNSG3dResTex* func_0202bd5c(void*);
s16           func_ov021_020f1080(void);
s16           func_ov021_020f1174(void);
void          func_ov021_020f11bc(s16 part, s32* x, s32* y, s32* z);
void          func_ov021_020f1268(s32 arg0);
void          func_ov021_020f134c(void);
void          func_ov021_020f13b0(void);
void          func_ov021_020f142c(u8 arg0);
void          func_ov021_020f1474(BtlBoss06RG* arg0, void (*arg1)(BtlBoss06RG*));
void          func_ov021_020f1498(BtlBoss06KeyframeAnim* anim, const BtlBoss06Keyframe* frames);
void          func_ov021_020f14bc(BtlBoss06KeyframeAnim* anim);
void          func_ov021_020f1540(BtlBoss06KeyframeAnim* anim, s16* x, s16* y);
void          func_ov021_020f1570(BtlBoss06KeyframeAnim* anim);
void          func_ov021_020f1584(BtlBoss06RG* arg0);
void          func_ov021_020f1634(BtlBoss06RG* arg0);
void          func_ov021_020f1678(BtlBoss06RG* arg0);
void          func_ov021_020f16a8(BtlBoss06RG* arg0);
void          func_ov021_020f198c(BtlBoss06RG* arg0);
void          func_ov021_020f1bd8(BtlBoss06RG* arg0);
void          func_ov021_020f1cf0(BtlBoss06RG* arg0);
void          func_ov021_020f1d04(void);
void          func_ov021_020f1d08(BtlBoss06RG* arg0);
void          func_ov021_020f1d5c(BtlBoss06RG* arg0);
s32           func_ov021_020f1df8(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov021_020f2038(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov021_020f21c4(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov021_020f2344(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov021_020f23a0(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
void          func_ov021_020f23e8(void);
void          func_ov021_020f24e0(BtlBoss06UG* arg0, void (*arg1)(BtlBoss06UG*));
void          func_ov021_020f2504(BtlBoss06UG* arg0, s32 arg1);
void          func_ov021_020f253c(BtlBoss06UG* arg0);
void          func_ov021_020f278c(BtlBoss06UG* arg0, u16 arg1, s32 arg2);
void          func_ov021_020f2840(BtlBoss06UG* arg0, s32 arg1, s32 arg2);
void          func_ov021_020f28a4(BtlBoss06UG* arg0, s32 arg1, s32 arg2);
s32           func_ov021_020f28d0(BtlBoss06UG* arg0);
s32           func_ov021_020f2928(BtlBoss06UG* arg0);
s32           func_ov021_020f29c0(BtlBoss06UG* arg0);
void          func_ov021_020f2a48(BtlBoss06UG* arg0);
s32           func_ov021_020f2aa0(s32* arg0, s32* arg1, s32* arg2, s32* arg3);
void          func_ov021_020f2b74(u16 arg0, BtlBoss06ShotUGParams* arg1);
s32           func_ov021_020f2cb8(const BtlBoss06Backdrop* arg0, s16 arg1, s16 arg2);
s32           func_ov021_020f2d0c(BtlBoss06UG* arg0);
void          func_ov021_020f2de0(BtlBoss06UG* arg0);
void          func_ov021_020f2e24(BtlBoss06UG* arg0);
void          func_ov021_020f2f0c(BtlBoss06UG* arg0);
void          func_ov021_020f338c(BtlBoss06UG* arg0);
void          func_ov021_020f35c0(BtlBoss06UG* arg0);
void          func_ov021_020f37f4(BtlBoss06UG* arg0);
void          func_ov021_020f39cc(BtlBoss06UG* arg0);
void          func_ov021_020f3d30(BtlBoss06UG* arg0);
void          func_ov021_020f3d8c(void);
void          func_ov021_020f3d90(BtlBoss06UG* arg0);
s32           func_ov021_020f3e10(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov021_020f41a4(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov021_020f42d4(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov021_020f43fc(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov021_020f447c(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
void          func_ov021_020f44c4(BtlFieldBoss06RG* arg0, void (*arg1)(BtlFieldBoss06RG*));
void          func_ov021_020f44d8(void);
void          func_ov021_020f458c(BattleStage* arg0);
void          func_ov021_020f4630(BtlFieldBoss06RG* arg0);
void          func_ov021_020f4724(BtlFieldBoss06RG* arg0);
s32           func_ov021_020f479c(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov021_020f4c30(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov021_020f4c94(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov021_020f4c9c(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov021_020f4d4c(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
void          func_ov021_020f4d94(u16 arg0);
void          func_ov021_020f4e94(u16 arg0);
void          func_ov021_020f4f24(void);
void          func_ov021_020f504c(BtlFieldBoss06UG* arg0, void (*arg1)(BtlFieldBoss06UG*));
void          func_ov021_020f5064(BattleStage* arg0);
void          func_ov021_020f51e4(BtlFieldBoss06UG* arg0);
void          func_ov021_020f534c(BtlFieldBoss06UG* ug);
void          func_ov021_020f53ec(BtlFieldBoss06UG* arg0);
s32           func_ov021_020f5460(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov021_020f5b30(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov021_020f5b8c(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov021_020f5b94(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov021_020f5c6c(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
void          func_ov021_020f5cb4(BtlBoss06ShotUG* arg0, void (*arg1)(BtlBoss06ShotUG*));
void          func_ov021_020f5cc4(BtlBoss06ShotUG* arg0);
s32           func_ov021_020f5de8(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov021_020f5fc8(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov021_020f6004(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov021_020f6098(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov021_020f60ac(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
void          func_ov021_020f60f4(BtlBoss06SwordBom* arg0, void (*arg1)(BtlBoss06SwordBom*));
void          func_ov021_020f6108(BtlBoss06SwordBom* arg0);
void          func_ov021_020f6260(BtlBoss06SwordBom* arg0);
void          func_ov021_020f6288(BtlBoss06SwordBom* arg0);
void          func_ov021_020f62ec(BtlBoss06SwordBom* arg0);
void          func_ov021_020f6350(BtlBoss06SwordBom* arg0);
void          func_ov021_020f63fc(BtlBoss06SwordBom* arg0);
s32           func_ov021_020f6440(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov021_020f64e8(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov021_020f6524(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov021_020f65c8(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov021_020f65dc(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
void          func_ov021_020f6624(BtlBoss06BindShot* arg0, void (*arg1)(BtlBoss06BindShot*));
void          func_ov021_020f6648(BtlBoss06BindShot* arg0);
void          func_ov021_020f66a8(BtlBoss06BindShot* arg0, s32 arg1);
s32           func_ov021_020f6724(BtlBoss06BindShot* arg0);
void          func_ov021_020f67c0(BtlBoss06BindShot* arg0);
void          func_ov021_020f68ac(BtlBoss06BindShot* arg0);
void          func_ov021_020f694c(BtlBoss06BindShot* arg0);
void          func_ov021_020f69ec(BtlBoss06BindShot* arg0);
void          func_ov021_020f6a50(BtlBoss06BindShot* arg0);
s32           func_ov021_020f6ae8(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov021_020f6c24(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov021_020f6cd8(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov021_020f6d74(TaskPool* arg0, Task* arg1, void* arg2);
s32           func_ov021_020f6dd0(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
s32           func_ov021_020f6e18(BtlBoss06Backdrop* arg0, u16 arg1);
void          func_ov021_020f6ef4(BtlBoss06Backdrop* arg0, u32 arg1);
void          func_ov021_020f70f4(BtlBoss06Backdrop* backdrop, u16 arg1);
void          func_ov021_020f72c8(BtlBoss06Backdrop* arg0);

extern const BattleAnimSeqStep     data_ov021_020f72e4[2];
extern const BattleAnimSeqStep     data_ov021_020f72ec[2];
extern const BattleAnimSeqStep     data_ov021_020f72f4[2];
extern const BattleAnimSeqStep     data_ov021_020f72fc[3];
extern const BattleSpriteDesc      data_ov021_020f7308;
extern const BattleSpriteDesc      data_ov021_020f7318;
extern const BattleSpriteDesc      data_ov021_020f7328;
extern const BattleSpriteDesc      data_ov021_020f7338;
extern const BattleSpriteDesc      data_ov021_020f7348;
extern const BattleSpriteDesc      data_ov021_020f7358;
extern const BattleSpriteDesc      data_ov021_020f7368;
extern const BattleSpriteAnim      data_ov021_020f7378[3];
extern const BattleSpriteAnim      data_ov021_020f7390[19];
extern const BattleSpriteAnim      data_ov021_020f7428[21];
extern const BinIdentifier         data_ov021_020f74d0[12];
extern const BinIdentifier         data_ov021_020f7530;
extern const BinIdentifier         data_ov021_020f7538;
extern const BinIdentifier         data_ov021_020f7540;
extern const BinIdentifier         data_ov021_020f7548;
extern const BinIdentifier         data_ov021_020f7550;
extern const BinIdentifier         data_ov021_020f7558;
extern const BinIdentifier         data_ov021_020f7560;
extern const BinIdentifier         data_ov021_020f7568;
extern const BinIdentifier         data_ov021_020f7570;
extern const BinIdentifier         data_ov021_020f7578;
extern const BinIdentifier         data_ov021_020f7580;
extern const BinIdentifier         data_ov021_020f7588;
extern const BattleAnimSeqStep     data_ov021_020f7590[4];
extern const BattleAnimSeqStep     data_ov021_020f75a0[5];
extern const s16                   data_ov021_020f75b4[20];
extern const BattleSpriteAnim      data_ov021_020f75dc[10];
extern const TaskHandle            data_ov021_020f762c;
extern const BtlBoss06PartOffsets  data_ov021_020f7648;
extern const u16                   data_ov021_020f766c[24];
extern const TaskHandle            data_ov021_020f769c;
extern const u32                   data_ov021_020f76a8[3];
extern const u32                   data_ov021_020f76b4[3];
extern const TaskStages            data_ov021_020f76c0;
extern const BtlBoss06UGStateTable data_ov021_020f76d0;
extern const BattleBgAnimFrame     data_ov021_020f76e0[3];
extern const BattleBgAnimFrame     data_ov021_020f76f2[3];
extern const BattleBgAnimFrame     data_ov021_020f7704[3];
extern const BattleBgAnimFrame     data_ov021_020f7716[3];
extern const BattleBgAnimFrame     data_ov021_020f7728[3];
extern const BattleBgAnimFrame     data_ov021_020f773a[3];
extern const BattleBgAnimFrame     data_ov021_020f774c[3];
extern const BattleBgAnimFrame     data_ov021_020f775e[3];
extern const s16                   data_ov021_020f7770[1];
extern const s16                   data_ov021_020f7772[9];
extern const BattleBgAnimFrame     data_ov021_020f7784[5];
extern const BattleBgAnimFrame     data_ov021_020f77a2[5];
extern const BattleBgAnimFrame     data_ov021_020f77c0[5];
extern const BattleBgAnimFrame     data_ov021_020f77de[5];
extern const BtlVec2               data_ov021_020f77fc[5];
extern const TaskHandle            data_ov021_020f7824;
extern const TaskStages            data_ov021_020f7830;
typedef struct Overlay021AnimFrames3 {
    BattleAnimLayerFrame frames[3];
    u16                  nextDataId;
    s16                  nextEntry;
} Overlay021AnimFrames3;

typedef struct Overlay021AnimTail {
    u16 duration;
    s16 randomRange;
} Overlay021AnimTail;

extern const Overlay021AnimFrames3       data_ov021_020f7840;
extern const Overlay021AnimTail          data_ov021_020f785c;
extern const BattleAnimLayerFrame        data_ov021_020f7860[4];
extern const TaskHandle                  data_ov021_020f7880;
extern const TaskStages                  data_ov021_020f788c;
extern const TaskHandle                  data_ov021_020f789c;
extern const TaskHandle                  data_ov021_020f78b8;
extern const TaskStages                  data_ov021_020f78c4;
extern const u32                         data_ov021_020f78d4[2];
extern const TaskStages                  data_ov021_020f78dc;
extern const TaskHandle                  data_ov021_020f78ec;
extern const BtlBoss06BackdropDrawParams data_ov021_020f78f8;
extern const BinIdentifier               data_ov021_020f7910[2];
extern const BattleSpriteDesc*           data_ov021_020f7940[1];
extern const BattleSpriteDesc*           data_ov021_020f7944[5];
extern char                              data_ov021_020f7958[32];
extern char                              data_ov021_020f7978[20];
extern char                              data_ov021_020f798c[12];
extern char                              data_ov021_020f7998[8];
extern char                              data_ov021_020f79a0[24];
extern char                              data_ov021_020f79b8[32];
extern char                              data_ov021_020f79d8[36];
extern char                              data_ov021_020f79fc[36];
extern char                              data_ov021_020f7a20[4];
extern char                              data_ov021_020f7a24[32];
extern char                              data_ov021_020f7a44[36];
extern char                              data_ov021_020f7a68[40];
extern char                              data_ov021_020f7a90[40];
extern char                              data_ov021_020f7ab8[40];
extern char                              data_ov021_020f7ae0[40];
extern char                              data_ov021_020f7b08[40];
extern char                              data_ov021_020f7b30[40];
extern char                              data_ov021_020f7b58[40];
extern char                              data_ov021_020f7b80[40];
extern char                              data_ov021_020f7ba8[40];
extern char                              data_ov021_020f7bd0[40];
extern char                              data_ov021_020f7bf8[40];
extern char                              data_ov021_020f7c20[40];
extern char                              data_ov021_020f7c48[40];
extern char                              data_ov021_020f7c70[40];
extern char                              data_ov021_020f7c98[40];
extern char                              data_ov021_020f7cc0[40];
extern BtlBoss06Keyframe                 data_ov021_020f7ce8[];
extern BtlBoss06Keyframe                 data_ov021_020f7cf4[];
extern BtlBoss06Keyframe                 data_ov021_020f7d00[];
extern BtlBoss06Keyframe                 data_ov021_020f7d0c[];
extern BtlBoss06Keyframe                 data_ov021_020f7d18[];
extern BtlBoss06Keyframe                 data_ov021_020f7d24[];
extern BtlBoss06Keyframe                 data_ov021_020f7d30[];
extern BtlBoss06Keyframe                 data_ov021_020f7d3c[];
extern BtlBoss06Keyframe                 data_ov021_020f7d48[];
extern BtlBoss06Keyframe                 data_ov021_020f7d54[];
extern BtlBoss06Keyframe                 data_ov021_020f7d66[];
extern BtlBoss06Keyframe                 data_ov021_020f7d78[];
extern BtlBoss06Keyframe                 data_ov021_020f7d8a[];
extern BtlBoss06Keyframe                 data_ov021_020f7da2[];
extern BtlBoss06Keyframe                 data_ov021_020f7dba[];
extern BtlBoss06Keyframe                 data_ov021_020f7dd2[];
extern BtlBoss06Keyframe                 data_ov021_020f7df0[];
extern BtlBoss06Keyframe                 data_ov021_020f7e0e[5];
extern u32                               data_ov021_020f7e2c[8];
extern char                              data_ov021_020f7e4c[20];
extern u16                               data_ov021_020f7e60[6];
extern const BattleBgAnimFrame*          data_ov021_020f7e6c[5];
extern const BattleBgAnimFrame*          data_ov021_020f7e80[5];
extern const BattleBgAnimFrame*          data_ov021_020f7e94[5];
extern BattleShakeStep                   data_ov021_020f7ea8[3];
extern BattleShakeStep                   data_ov021_020f7ecc[4];
extern BattleShakeStep                   data_ov021_020f7efc[11];
extern char                              data_ov021_020f7f80[20];
extern char                              data_ov021_020f7f94[24];
extern char                              data_ov021_020f7fac[24];
extern char                              data_ov021_020f7fc4[24];
extern char                              data_ov021_020f7fdc[24];
extern char                              data_ov021_020f7ff4[24];
extern char                              data_ov021_020f800c[20];
extern char                              data_ov021_020f8020[32];
extern u8                                data_ov021_020f8040[4];
extern u8                                data_ov021_020f8044[4];
extern u8                                data_ov021_020f8048[8];
extern u8                                data_ov021_020f8050[20];
extern u8                                data_ov021_020f8064[4];
extern u8                                data_ov021_020f8068[64];
extern u8                                data_ov021_020f80a8[536];
static inline s32                        Overlay021_MultiplyHigh(s32 a, s32 b) {
    return (s32)(((s64)a * b) >> 32);
}
static inline u32 Overlay021_RotateRight(u32 value, u32 shift) {
    return (value >> shift) | (value << (32 - shift));
}

typedef struct Overlay021TaskStages3 {
    s32 (*iter[3])(TaskPool*, Task*, void*);
} Overlay021TaskStages3;

typedef struct Overlay021TaskStage {
    s32 (*iter)(TaskPool*, Task*, void*);
} Overlay021TaskStage;

extern const Overlay021TaskStages3 data_ov021_020f7638;
extern const Overlay021TaskStage   data_ov021_020f7644;

extern const Overlay021TaskStages3 data_ov021_020f78a8;
extern const Overlay021TaskStage   data_ov021_020f78b4;

// The two states are byte arrays because mwcc only gives byte arrays their own section, as retail addresses them.
#define gBoss06BindMode        (*(u16*)data_ov021_020f8040)
#define gBoss06PatternStep     (*(u16*)data_ov021_020f8044)
#define gBoss06RGContext       (*(BtlBoss06RGContext*)data_ov021_020f8048)
#define gBoss06SharedState     (*(BtlBoss06SharedState*)data_ov021_020f8050)
#define gBoss06FieldUG         (*(BtlFieldBoss06UG**)data_ov021_020f8064)
#define gBoss06Colors          ((u16*)data_ov021_020f8068)
#define gBoss06BackdropPalette (*(BtlBoss06BackdropPalette*)data_ov021_020f80a8)

#endif
