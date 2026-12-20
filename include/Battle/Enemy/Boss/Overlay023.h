#ifndef TWEWY_BATTLE_ENEMY_BOSS_OVERLAY023_H
#define TWEWY_BATTLE_ENEMY_BOSS_OVERLAY023_H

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

struct BtlBoss11UG;
typedef void (*BtlBoss11UGCallback)(struct BtlBoss11UG*);

typedef struct BtlBoss11UG {
    BattleEnemyActor;
    /* 0x1C0 */ u8                  unk_1C0[0x38];
    /* 0x1F8 */ s16                 unk_1F8;
    /* 0x1FA */ s16                 unk_1FA;
    /* 0x1FC */ s16                 unk_1FC;
    /* 0x1FE */ u8                  unk_1FE[0x2];
    /* 0x200 */ BtlBoss11UGCallback unk_200;
    /* 0x204 */ s32                 unk_204;
    /* 0x208 */ s32                 unk_208;
    /* 0x20C */ s32                 unk_20C;
    /* 0x210 */ u8                  unk_210[0x4];
    /* 0x214 */ s32                 unk_214;
    /* 0x218 */ s32                 unk_218;
    /* 0x21C */ u8                  unk_21C[0x4];
    /* 0x220 */ s32                 unk_220;
    /* 0x224 */ s32                 unk_224;
    /* 0x228 */ s32                 unk_228;
    /* 0x22C */ s32                 unk_22C;
    /* 0x230 */ union {
        s32 arcPhase;
        struct {
            u16 arcAngle;
            u16 arcPhaseHigh;
        };
    };
    /* 0x234 */ u32 shotTaskIds[2];
    /* 0x23C */ Vec shotPositions[2];
    /* 0x254 */ u8  unk_254;
    /* 0x255 */ u8  unk_255;
    /* 0x256 */ s16 unk_256;
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ s32 unk_25C;
} BtlBoss11UG; // Size: 0x260

typedef struct BtlBossDollParams {
    BattleActor* owner;
    u16*         command;
} BtlBossDollParams;

struct BtlBossDollRG;
typedef void (*BtlBossDollRGCallback)(struct BtlBossDollRG*);

typedef struct BtlBossDollRG {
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
} BtlBossDollRG; // Size: 0x188

typedef struct BtlBossDollEffParams {
    /* 0x00 */ u16            animIndex;
    /* 0x02 */ u16            padding;
    /* 0x04 */ BtlBossDollRG* owner;
} BtlBossDollEffParams; // Size: 0x8

typedef struct BtlBossDollEff {
    /* 0x00 */ BattleSprite   sprite;
    /* 0x60 */ BtlBossDollRG* owner;
} BtlBossDollEff; // Size: 0x64

struct BtlBossPlayer01RG;
typedef void (*BtlBossPlayer01RGCallback)(struct BtlBossPlayer01RG*);

typedef struct BtlBossPlayer01RG {
    BattleEnemyActor;
    /* 0x1C0 */ s16                       unk_1C0;
    /* 0x1C2 */ s16                       unk_1C2;
    /* 0x1C4 */ s16                       unk_1C4;
    /* 0x1C6 */ u8                        unk_1C6[0x2];
    /* 0x1C8 */ s16                       unk_1C8;
    /* 0x1CA */ u8                        unk_1CA[0x2];
    /* 0x1CC */ s16                       unk_1CC;
    /* 0x1CE */ s16                       unk_1CE;
    /* 0x1D0 */ s16                       unk_1D0;
    /* 0x1D2 */ u8                        unk_1D2[0x2];
    /* 0x1D4 */ BtlBossPlayer01RGCallback unk_1D4;
    /* 0x1D8 */ s32                       unk_1D8;
} BtlBossPlayer01RG; // Size: 0x1DC

typedef struct BtlBossPly01Eff {
    /* 0x00 */ BattleSprite      sprite;
    /* 0x60 */ BattleEnemyActor* owner;
    /* 0x64 */ s16               unk_64;
    /* 0x66 */ s16               unk_66;
    /* 0x68 */ s16               unk_68;
    /* 0x6A */ u8                unk_6A[0x2];
    /* 0x6C */ s32               unk_6C;
} BtlBossPly01Eff; // Size: 0x70

struct BtlFldBoss11RG;
typedef void (*BtlFldBoss11RGCallback)(struct BtlFldBoss11RG*);
typedef struct BtlFldBoss11RG {
    /* 0x00 */ BattleStage*           camera;
    /* 0x04 */ Data*                  data;
    /* 0x08 */ PaletteResource*       palette;
    /* 0x0C */ BgResource*            charResources[2];
    /* 0x14 */ ScreenMapEntry         maps[2];
    /* 0x64 */ u8*                    tilePixels[2];
    /* 0x6C */ BattleSprite           sprite;
    /* 0xCC */ u16                    scrollTimer;
    /* 0xCE */ s16                    stateTimer;
    /* 0xD0 */ s16                    stateStep;
    /* 0xD2 */ u8                     unk_D2[2];
    /* 0xD4 */ BtlFldBoss11RGCallback state;
} BtlFldBoss11RG; // Size: 0xD8

struct BtlFldBoss11UG;
typedef void (*BtlFldBoss11UGCallback)(struct BtlFldBoss11UG*);
typedef struct BtlFldBoss11UG {
    /* 0x000 */ BattleStage*           camera;
    /* 0x004 */ Data*                  data;
    /* 0x008 */ BgResource*            charResources[2];
    /* 0x010 */ PaletteResource*       palette;
    /* 0x014 */ ScreenMapEntry         maps[2];
    /* 0x064 */ u8*                    tilePixels[2][4];
    /* 0x084 */ Data*                  animationData;
    /* 0x088 */ Data*                  stepData;
    /* 0x08C */ u16                    animationTimer;
    /* 0x08E */ u8                     unk_08E[2];
    /* 0x090 */ BattleSprite           scrollingSprites[2];
    /* 0x150 */ u16                    scrollTimer;
    /* 0x152 */ u8                     unk_152[2];
    /* 0x154 */ BattleSprite           extraSprites[3];
    /* 0x274 */ u8                     unk_274[4];
    /* 0x278 */ s32                    stepIndex;
    /* 0x27C */ s32                    highlightedSprite;
    /* 0x280 */ s16                    stateTimer;
    /* 0x282 */ s16                    stateStep;
    /* 0x284 */ BtlFldBoss11UGCallback state;
} BtlFldBoss11UG; // Size: 0x288

typedef struct BtlPiranha {
    /* 0x00 */ BattleSprite sprite;
    /* 0x60 */ BtlVec2      position;
    /* 0x68 */ u8           index;
    /* 0x69 */ u8           moveTimer;
    /* 0x6A */ u16          angle;
} BtlPiranha; // Size: 0x6C

void BtlPlayerUtil_WarpCharacter(s32, s32, s32, s32);
void func_ov023_020f1080(BtlBoss11UG* arg0, s32* arg1, s32* arg2);
void func_ov023_020f10e8(BtlBoss11UG* arg0, s32* arg1, s32* arg2);
void func_ov023_020f1160(BtlBoss11UG* arg0);
void func_ov023_020f11bc(BtlBoss11UG* arg0, void (*arg1)(BtlBoss11UG*));
void func_ov023_020f11e4(BtlBoss11UG* arg0);
void func_ov023_020f120c(BtlBoss11UG* arg0);
void func_ov023_020f1370(BtlBoss11UG* arg0);
void func_ov023_020f13dc(BtlBoss11UG* arg0);
void func_ov023_020f146c(BtlBoss11UG* arg0);
void func_ov023_020f14d4(BtlBoss11UG* arg0);
void func_ov023_020f17c4(BtlBoss11UG* arg0);
void func_ov023_020f1aac(BtlBoss11UG* arg0);
void func_ov023_020f1c18(BtlBoss11UG* arg0);
void func_ov023_020f1d44(BtlBoss11UG* arg0, s32 arg1, u16 arg2);
void func_ov023_020f1e8c(BtlBoss11UG* arg0);
void func_ov023_020f213c(BtlBoss11UG* arg0, const Vec* position);
void func_ov023_020f21d8(BtlBoss11UG* arg0);
void func_ov023_020f2534(BtlBoss11UG* arg0);
void func_ov023_020f2818(BtlBoss11UG* arg0);
void func_ov023_020f2b28(BtlBoss11UG* arg0);
void func_ov023_020f2e3c(BtlBoss11UG* arg0);
void func_ov023_020f2e68(BtlBoss11UG* arg0);
void func_ov023_020f2e84(BtlBoss11UG* arg0);
void func_ov023_020f2eb4(void);
void func_ov023_020f2f14(void);
void func_ov023_020f2f5c(BtlBoss11UG* ug);
void func_ov023_020f2f94(BtlBoss11UG* arg0);
s32  func_ov023_020f2fbc(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov023_020f3048(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov023_020f3274(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov023_020f3288(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov023_020f329c(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
s32  func_ov023_020f32e4(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov023_020f335c(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov023_020f33a0(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov023_020f3428(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov023_020f343c(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
s32  func_ov023_020f34a4(u16 arg0, BtlBossDollRG* arg1);
void func_ov023_020f34f0(BtlBossDollRG* arg0, BtlBossDollRGCallback arg1);
void func_ov023_020f3510(BtlBossDollRG* arg0);
s32  func_ov023_020f3550(BtlBossDollRG* arg0, s32 arg1, s32 arg2);
void func_ov023_020f3658(BtlBossDollRG* arg0);
s32  func_ov023_020f36a0(BtlBossDollRG* arg0, const BattleAttackInfo* arg1, s32 arg2, s32 arg3);
void func_ov023_020f36e8(BtlBossDollRG* arg0, s32 arg1, s32 arg2);
void func_ov023_020f3734(BtlBossDollRG* arg0);
void func_ov023_020f3768(BtlBossDollRG* arg0);
void func_ov023_020f37ec(BtlBossDollRG* arg0);
void func_ov023_020f3978(BtlBossDollRG* arg0);
void func_ov023_020f3a40(BtlBossDollRG* arg0);
void func_ov023_020f3b28(BtlBossDollRG* arg0);
void func_ov023_020f3c74(BtlBossDollRG* arg0);
void func_ov023_020f3e74(BtlBossDollRG* arg0);
void func_ov023_020f4164(BtlBossDollRG* arg0);
s32  func_ov023_020f4328(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov023_020f4458(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov023_020f44bc(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov023_020f4524(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov023_020f4544(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
s32  func_ov023_020f458c(BtlBossPlayer01RG* arg0, void* arg1);
void func_ov023_020f45c4(BtlBossPly01Eff* arg0);
void func_ov023_020f45f4(BtlBossPly01Eff* arg0);
s32  func_ov023_020f461c(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov023_020f4690(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov023_020f4870(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov023_020f48fc(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov023_020f491c(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
s32  func_ov023_020f4964(BtlBossPlayer01RG* arg0);
void func_ov023_020f4998(BtlBossPlayer01RG* arg0);
void func_ov023_020f4a54(BtlBossPlayer01RG* arg0, s32 arg1, s32 arg2, s32 arg3);
void func_ov023_020f4aa8(BtlBossPlayer01RG* arg0);
void func_ov023_020f4af4(BtlBossPlayer01RG* arg0);
void func_ov023_020f4b10(BtlBossPlayer01RG* arg0);
void func_ov023_020f4c3c(BtlBossPlayer01RG* arg0);
void func_ov023_020f4cb8(BtlBossPlayer01RG* arg0);
void func_ov023_020f4d68(BtlBossPlayer01RG* arg0);
void func_ov023_020f4f28(BtlBossPlayer01RG* arg0);
void func_ov023_020f500c(BtlBossPlayer01RG* arg0);
void func_ov023_020f519c(BtlBossPlayer01RG* arg0);
void func_ov023_020f5230(BtlBossPlayer01RG* arg0);
void func_ov023_020f52bc(BtlBossPlayer01RG* arg0);
s32  func_ov023_020f5308(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov023_020f5410(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov023_020f550c(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov023_020f5520(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov023_020f5534(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
u16  func_ov023_020f557c(s32 arg0);
u16  func_ov023_020f55c8(BtlPiranha* arg0);
s32  func_ov023_020f5600(BtlPiranha* arg0, BtlPiranha* arg1);
s32  func_ov023_020f5644(BtlPiranha* arg0);
s32  func_ov023_020f56ac(TaskPool* arg0, Task* arg1, void* arg2);
u16  func_ov023_020f57ec(BattleSprite* arg0);
s32  func_ov023_020f580c(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov023_020f59bc(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov023_020f5a44(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov023_020f5a58(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
s32  func_ov023_020f5aa0(s32 unused0, s32 arg1);
void func_ov023_020f5ae8(BtlFldBoss11RG* arg0, BtlFldBoss11RGCallback arg1);
void func_ov023_020f5afc(void);
void func_ov023_020f5ba0(BtlFldBoss11RG* arg0);
void func_ov023_020f5c18(BattleStage* arg0);
void func_ov023_020f5d24(BtlFldBoss11RG* arg0);
void func_ov023_020f5e18(BtlFldBoss11RG* arg0);
void func_ov023_020f5e68(BtlFldBoss11RG* arg0);
void func_ov023_020f5e84(BtlFldBoss11RG* arg0);
void func_ov023_020f5fc4(BtlFldBoss11RG* arg0);
s32  func_ov023_020f5fd4(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov023_020f6268(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov023_020f62dc(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov023_020f636c(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov023_020f63ec(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
void func_ov023_020f6434(BtlFldBoss11UG* arg0, BtlFldBoss11UGCallback arg1);
void func_ov023_020f644c(void);
void func_ov023_020f64f8(BattleStage* arg0);
void func_ov023_020f6624(BtlFldBoss11UG* arg0);
void func_ov023_020f6718(BtlFldBoss11UG* arg0, s32 arg1, u8 arg2, s32 arg3, u16 arg4, s32 arg5);
void func_ov023_020f682c(BtlFldBoss11UG* arg0);
void func_ov023_020f6898(BtlFldBoss11UG* arg0);
void func_ov023_020f6a20(BtlFldBoss11UG* arg0);
void func_ov023_020f6a44(BtlFldBoss11UG* arg0);
void func_ov023_020f6ab8(BtlFldBoss11UG* arg0);
void func_ov023_020f6b2c(BtlFldBoss11UG* arg0);
void func_ov023_020f6b64(BtlFldBoss11UG* arg0);
void func_ov023_020f6cb0(BtlFldBoss11UG* arg0);
void func_ov023_020f6cd8(BtlFldBoss11UG* arg0);
void func_ov023_020f6d44(BtlFldBoss11UG* arg0);
void func_ov023_020f6d6c(BtlFldBoss11UG* arg0);
void func_ov023_020f6ecc(BtlFldBoss11UG* arg0);
s32  func_ov023_020f6ef4(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov023_020f72a4(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov023_020f7328(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov023_020f73c0(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov023_020f7458(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);

typedef struct Overlay023Anim34Word {
    BattleSpriteAnim anims[34];
    u32              word;
} Overlay023Anim34Word;

typedef struct Overlay023TaskHead {
    const char* taskName;
    s32 (*taskFunc)(struct TaskPool*, struct Task*, void*, s32);
} Overlay023TaskHead;

typedef struct Overlay023TaskStages1 {
    s32 (*iter[1])(TaskPool*, Task*, void*);
} Overlay023TaskStages1;

typedef struct Overlay023TaskStages2 {
    s32 (*iter[2])(TaskPool*, Task*, void*);
} Overlay023TaskStages2;

typedef struct Overlay023TaskStages3 {
    s32 (*iter[3])(TaskPool*, Task*, void*);
} Overlay023TaskStages3;

typedef struct Overlay023TaskWithParams {
    TaskHandle task;
    u32        params[4];
} Overlay023TaskWithParams;

typedef struct Overlay023Anim7Half {
    BattleSpriteAnim anims[7];
    u16              lastCharDataIndex;
    u16              lastAnimDataIndex;
} Overlay023Anim7Half;

extern const BinIdentifier            data_ov023_020f74a0;
extern const BattleSpriteDesc         data_ov023_020f74a8;
extern const BattleSpriteDesc         data_ov023_020f74b8;
extern const BattleSpriteDesc         data_ov023_020f74c8;
extern const BattleSpriteDesc         data_ov023_020f74d8;
extern const BattleSpriteDesc         data_ov023_020f74e8;
extern const BattleSpriteAnim         data_ov023_020f74f8[4];
extern const Overlay023Anim34Word     data_ov023_020f7518;
extern const u32                      data_ov023_020f762c[2];
extern const TaskStages               data_ov023_020f7634;
extern const TaskHandle               data_ov023_020f7644;
extern const TaskHandle               data_ov023_020f7650;
extern const TaskStages               data_ov023_020f765c;
extern const BattleSpriteAnim         data_ov023_020f766c[5];
extern const Overlay023TaskHead       data_ov023_020f7694;
extern const u32                      data_ov023_020f769c;
extern const TaskStages               data_ov023_020f76a0;
extern const BattleSpriteAnim         data_ov023_020f76b0[17];
extern const TaskHandle               data_ov023_020f7738;
extern const TaskStages               data_ov023_020f7744;
extern const BattleSpriteAnim         data_ov023_020f7754[3];
extern const BinIdentifier            data_ov023_020f776c;
extern const TaskStages               data_ov023_020f7774;
extern const BattleSpriteDesc         data_ov023_020f7784;
extern const BattleSpriteAnim         data_ov023_020f7794[18];
extern const u32                      data_ov023_020f7824[14];
extern const TaskHandle               data_ov023_020f785c;
extern const BinIdentifier            data_ov023_020f7868;
extern const TaskHandle               data_ov023_020f7870;
extern const Overlay023TaskStages1    data_ov023_020f787c;
extern const Overlay023TaskStages3    data_ov023_020f7880;
extern const BattleSpriteAnim         data_ov023_020f788c[1];
extern const TaskStages               data_ov023_020f7894;
extern const BinIdentifier            data_ov023_020f78a4;
extern const BinIdentifier            data_ov023_020f78ac;
extern const Overlay023TaskWithParams data_ov023_020f78b4;
extern const u32                      data_ov023_020f78d0[2];
extern const u32                      data_ov023_020f78d8[3];
extern const Overlay023TaskStages2    data_ov023_020f78e4;
extern const Overlay023TaskStages2    data_ov023_020f78ec;
extern const BattleSpriteAnim         data_ov023_020f78f4[2];
extern const Overlay023Anim7Half      data_ov023_020f7904;
extern const u16                      data_ov023_020f7940[2];
extern const BinIdentifier            data_ov023_020f7944;
extern const BinIdentifier            data_ov023_020f794c;
extern const BinIdentifier            data_ov023_020f7954;
extern const BinIdentifier            data_ov023_020f795c[4];
extern const BinIdentifier            data_ov023_020f797c;
extern const u8                       data_ov023_020f7984[4];
extern const u8                       data_ov023_020f7988[4];
extern const TaskHandle               data_ov023_020f798c;
extern const BattleSpriteDesc*        data_ov023_020f79a0[1];
extern const BattleSpriteDesc*        data_ov023_020f79a4[4];
extern char                           data_ov023_020f79b4[28];
extern char                           data_ov023_020f79d0[20];
extern char                           data_ov023_020f79e4[20];
extern char                           data_ov023_020f79f8[20];
extern char                           data_ov023_020f7a0c[24];
extern const BattleSpriteDesc*        data_ov023_020f7a24[1];
extern char                           data_ov023_020f7a28[24];
extern char                           data_ov023_020f7a40[32];
extern char                           data_ov023_020f7a60[16];
extern char                           data_ov023_020f7a70[28];
extern char                           data_ov023_020f7a8c[24];
extern char                           data_ov023_020f7aa4[36];
extern char                           data_ov023_020f7ac8[40];
extern char                           data_ov023_020f7af0[24];
extern char                           data_ov023_020f7b08[36];
extern char                           data_ov023_020f7b2c[36];
extern char                           data_ov023_020f7b50[40];
extern char                           data_ov023_020f7b78[40];
extern char                           data_ov023_020f7ba0[40];
extern char                           data_ov023_020f7bc8[40];
extern char                           data_ov023_020f7bf0[40];
extern char                           data_ov023_020f7c18[72];
extern s32                            data_ov023_020f7c60;
extern BtlPiranha*                    data_ov023_020f7c64[31];
static inline s32                     Overlay023_MultiplyHigh(s32 a, s32 b) {
    return (s32)(((s64)a * b) >> 32);
}
static inline u32 Overlay023_RotateRight(u32 value, u32 shift) {
    return (value >> shift) | (value << (32 - shift));
}

#endif
