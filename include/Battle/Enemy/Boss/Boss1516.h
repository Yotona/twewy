#ifndef TWEWY_BATTLE_ENEMY_BOSS_BOSS1516_H
#define TWEWY_BATTLE_ENEMY_BOSS_BOSS1516_H

#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlBoss.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnmAura.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Battle/Tasks/BtlCutIn.h"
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

typedef BtlVec2 Vec2;

struct BtlFeat30;
typedef s32 (*Boss16EffectStep)(struct BtlFeat30*);

typedef struct Boss1516TimelineRow {
    u16 packIndex;
    u16 duration;
    u16 animation;
} Boss1516TimelineRow;
typedef char Boss1516TimelineRowSizeCheck[sizeof(Boss1516TimelineRow) == 6 ? 1 : -1];

struct BtlBoss15;
typedef void (*BtlBoss15Callback)(struct BtlBoss15*);

typedef struct Boss15StatePair {
    BtlBoss15Callback steps[2];
} Boss15StatePair;

typedef struct Boss15StateTriple {
    BtlBoss15Callback steps[3];
} Boss15StateTriple;

typedef struct Boss15StateQuad {
    BtlBoss15Callback steps[4];
} Boss15StateQuad;

typedef struct BtlBoss15 {
    BattleEnemyActor;
    /* 0x1C0 */ BattleSpriteDesc  shotLoadParams;
    /* 0x1D0 */ u8                unk_1D0[0xC];
    /* 0x1DC */ s32               unk_1DC;
    /* 0x1E0 */ s32               unk_1E0;
    /* 0x1E4 */ s32               unk_1E4;
    /* 0x1E8 */ s32               unk_1E8;
    /* 0x1EC */ s32               unk_1EC;
    /* 0x1F0 */ s32               unk_1F0;
    /* 0x1F4 */ u32               unk_1F4;
    /* 0x1F8 */ BattleSpriteDesc  secondShotLoadParams;
    /* 0x208 */ s32               shotTaskIds[6];
    /* 0x220 */ s16               unk_220;
    /* 0x222 */ s16               unk_222;
    /* 0x224 */ s16               unk_224;
    /* 0x226 */ u8                unk_226[0x2];
    /* 0x228 */ BtlBoss15Callback unk_228;
    /* 0x22C */ s32               unk_22C;
    /* 0x230 */ u8                unk_230[0xC];
    /* 0x23C */ s32               unk_23C;
    /* 0x240 */ s32               unk_240;
    /* 0x244 */ u8                unk_244[0x4];
    /* 0x248 */ s32               unk_248;
} BtlBoss15; // Size: 0x24C

struct BtlBoss16;
typedef void (*BtlBoss16Callback)(struct BtlBoss16*);

typedef struct Boss16StatePair {
    BtlBoss16Callback steps[2];
} Boss16StatePair;

typedef struct Boss16StateTriple {
    BtlBoss16Callback steps[3];
} Boss16StateTriple;

/// The shared recovery countdown occupies the first word of this retail allocation.
typedef union BtlBoss16RecoveryState {
    s32 timer;
    u8  storage[32];
} BtlBoss16RecoveryState;

typedef char BtlBoss16RecoveryStateSizeCheck[sizeof(BtlBoss16RecoveryState) == 32 ? 1 : -1];

typedef struct BtlBoss16 {
    BattleEnemyActor;
    /* 0x1C0 */ BattleSpriteDesc shotLoadParams;
    /* 0x1D0 */ u8               unk_1D0[0xC];
    /* 0x1DC */ s32              unk_1DC;
    /* 0x1E0 */ s32              unk_1E0;
    /* 0x1E4 */ s32              unk_1E4;
    /* 0x1E8 */ s32              unk_1E8;
    /* 0x1EC */ s32              unk_1EC;
    /* 0x1F0 */ s32              unk_1F0;
    /* 0x1F4 */ s32              unk_1F4;
    /* 0x1F8 */ union {
        // UG stores five shot IDs followed by its state timers.
        struct {
            s32 shotTaskIds[5];
            s16 unk_20C;
            s16 unk_20E;
        };
        // RG uses the timer word as a sixth shot-ID slot.
        s32 rgShotTaskIds[6];
    };
    /* 0x210 */ union {
        s32 unk_210;        // RG target X
        struct {
            s16 stateTimer; // UG clears only the low halfword.
            s16 stateTimerHigh;
        };
    };
    /* 0x214 */ union {
        BtlBoss16Callback unk_214; // UG callback
        s32               targetY; // RG target Y
    };
    /* 0x218 */ s32               unk_218;
    /* 0x21C */ s16               unk_21C;
    /* 0x21E */ s16               unk_21E;
    /* 0x220 */ s16               unk_220;
    /* 0x222 */ u8                unk_222[0x2];
    /* 0x224 */ BtlBoss16Callback unk_224;
    /* 0x228 */ s32               unk_228;
} BtlBoss16; // Size: 0x22C

typedef struct BtlBoss16EffRecover {
    /* 0x00 */ BattleSprite      sprite;
    /* 0x60 */ BattleEnemyActor* owner;
    /* 0x64 */ s16               unk_64;
    /* 0x66 */ u8                unk_66[0x6];
} BtlBoss16EffRecover; // Size: 0x6C

typedef struct BtlFeat30AnimTables {
    const BattleSpriteAnim* tables[3];
} BtlFeat30AnimTables;

typedef struct BtlFeat30VariantIndices {
    u16 palettes[3];
    u16 bins[3];
} BtlFeat30VariantIndices;

/// A TaskHandle followed by its trailing state word, as laid out in the retail table.
typedef struct Boss1516TaskHandle {
    TaskHandle handle;
    u32        trailing;
} Boss1516TaskHandle;

typedef struct BtlFeat30 {
    /* 0x00 */ Boss16EffectStep* steps;
    /* 0x04 */ u8                unk_04[0x4];
    /* 0x08 */ const char*       stepName;
    /* 0x0C */ s16               unk_0C;
    /* 0x0E */ u8                unk_0E[0x2];
    /* 0x10 */ BattleSprite      sprite_10;
    /* 0x70 */ u8                unk_70[0x4];
    /* 0x74 */ s32               unk_74;
    /* 0x78 */ BattleSprite      sprite_78;
    /* 0xD8 */ u8                unk_D8[0x4];
    /* 0xDC */ s32               unk_DC;
    /* 0xE0 */ BattleSprite      sprite_E0;
    /* 0x140 */ s32              unk_140;
    /* 0x144 */ s32              unk_144;
    /* 0x148 */ BattleSprite     sprite_148;
    /* 0x1A8 */ s32              unk_1A8;
    /* 0x1AC */ s32              unk_1AC;
    /* 0x1B0 */ BattleSprite     sprite_1B0;
    /* 0x210 */ s32              unk_210;
    /* 0x214 */ s32              unk_214;
    /* 0x218 */ BattleSprite     sprite_218;
    /* 0x278 */ s32              unk_278;
    /* 0x27C */ s32              unk_27C;
    /* 0x280 */ s32              unk_280;
    /* 0x284 */ Data*            unk_284;
    /* 0x288 */ Data*            unk_288;
    /* 0x28C */ Data*            unk_28C;
    /* 0x290 */ Data*            unk_290;
    /* 0x294 */ BgResource*      unk_294;
    /* 0x298 */ BgResource*      unk_298;
    /* 0x29C */ BgResource*      unk_29C;
    /* 0x2A0 */ BgResource*      unk_2A0;
    /* 0x2A4 */ PaletteResource* unk_2A4;
    /* 0x2A8 */ PaletteResource* unk_2A8;
    /* 0x2AC */ s32              unk_2AC;
    /* 0x2B0 */ u8               unk_2B0[0xE];
    /* 0x2BE */ s16              unk_2BE;
    /* 0x2C0 */ s16              unk_2C0;
    /* 0x2C2 */ u8               unk_2C2[0x2];
    /* 0x2C4 */ void*            unk_2C4;
    /* 0x2C8 */ void*            unk_2C8;
    /* 0x2CC */ ScreenMapEntry   screenMapEntrys[2];
    /* 0x31C */ void*            unk_31C;
    /* 0x320 */ void*            unk_320;
    /* 0x324 */ u16              unk_324;
    /* 0x326 */ u16              unk_326;
    /* 0x328 */ u8               unk_328[0x4];
    /* 0x32C */ s32              unk_32C;
    /* 0x330 */ s32              unk_330;
    /* 0x334 */ s32              unk_334;
    /* 0x338 */ s16              unk_338;
    /* 0x33A */ s16              unk_33A;
    /* 0x33C */ s16              unk_33C;
    /* 0x33E */ u8               unk_33E[0x2];
} BtlFeat30; // Size: 0x340

s32  func_ov024_020f1080(BattleEnemyActor* arg0);
s32  func_ov024_020f10d8(void* arg0);
void func_ov024_020f10ec(s32 arg0, Vec* arg1, Vec* arg2);
void func_ov024_020f1118(BtlBoss15* arg0, BattleSpriteDesc* setup, s16 arg2);
s32  func_ov024_020f1168(BtlBoss15* arg0, u16 arg1, s32 arg2, u16 arg3, u16 arg4);
s32  func_ov024_020f15ec(BtlBoss15* arg0, u16 arg1, u16 arg2, s16 arg3, s16 arg4);
s32  func_ov024_020f17f8(BtlBoss15* arg0, s32* taskIds, u16 arg2, s32 arg3, s32 arg4, s32 arg5);
s32  func_ov024_020f1bac(BtlBoss15* arg0, BattleSpriteDesc* arg1, u16 arg2, u16 arg3, s32 arg4);
void func_ov024_020f2020(BtlBoss15* arg0, void (*arg1)(BtlBoss15*));
void func_ov024_020f2048(BtlBoss15* arg0);
void func_ov024_020f2070(BtlBoss15* arg0);
void func_ov024_020f2188(BtlBoss15* boss);
void func_ov024_020f229c(BtlBoss15* arg0);
void func_ov024_020f2324(BtlBoss15* arg0);
void func_ov024_020f2390(BtlBoss15* boss);
void func_ov024_020f23ec(BtlBoss15* boss);
void func_ov024_020f2450(BtlBoss15* boss);
void func_ov024_020f24b0(BtlBoss15* arg0);
void func_ov024_020f24cc(BtlBoss15* arg0);
s32  func_ov024_020f24fc(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov024_020f25ac(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov024_020f281c(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov024_020f2830(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov024_020f2844(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
void func_ov024_020f288c(BtlBoss15* arg0);
void func_ov024_020f28f4(BtlBoss15* arg0, void (*arg1)(BtlBoss15*));
void func_ov024_020f291c(BtlBoss15* arg0);
void func_ov024_020f29a0(BtlBoss15* arg0);
void func_ov024_020f2b08(BtlBoss15* arg0);
void func_ov024_020f2b70(BtlBoss15* arg0);
void func_ov024_020f2eec(BtlBoss15* arg0);
void func_ov024_020f2f74(BtlBoss15* arg0);
void func_ov024_020f2fd4(BtlBoss15* arg0);
void func_ov024_020f3034(BtlBoss15* arg0);
void func_ov024_020f309c(BtlBoss15* arg0);
void func_ov024_020f30fc(BtlBoss15* arg0);
void func_ov024_020f314c(BtlBoss15* arg0);
void func_ov024_020f3178(BtlBoss15* arg0);
void func_ov024_020f3194(BtlBoss15* arg0);
s32  func_ov024_020f3234(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov024_020f32dc(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov024_020f3588(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov024_020f359c(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov024_020f35b0(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
void func_ov024_020f35f8(BtlBoss16* arg0, BattleSpriteDesc* setup, s16 arg2);
s32  func_ov024_020f3634(BtlBoss16* arg0, u16 arg1, s32 arg2, u16 arg3, u16 arg4);
s32  func_ov024_020f38e4(BtlBoss16* arg0, s32* shotIds, u16 arg2);
s32  func_ov024_020f3b3c(BtlBoss16* arg0, u16 arg1, s32 arg2, s32 arg3, u16 arg4, s16 arg5);
s16  func_ov024_020f3e68(BtlBoss16* arg0);
s32  func_ov024_020f3e94(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov024_020f3f38(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov024_020f3f98(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov024_020f4010(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov024_020f4024(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
s32  func_ov024_020f406c(BtlBoss16* arg0);
void func_ov024_020f40a0(BtlBoss16* arg0, void (*arg1)(BtlBoss16*));
void func_ov024_020f40c8(BtlBoss16* arg0);
void func_ov024_020f40f0(BtlBoss16* arg0);
void func_ov024_020f4264(BtlBoss16* arg0);
void func_ov024_020f4378(BtlBoss16* arg0);
void func_ov024_020f445c(BtlBoss16* arg0);
void func_ov024_020f44c4(BtlBoss16* arg0);
void func_ov024_020f4524(BtlBoss16* arg0);
void func_ov024_020f46cc(BtlBoss16* arg0);
void func_ov024_020f4730(BtlBoss16* arg0);
void func_ov024_020f4854(BtlBoss16* arg0);
void func_ov024_020f4870(BtlBoss16* arg0);
s32  func_ov024_020f48a0(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov024_020f495c(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov024_020f4ccc(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov024_020f4ce0(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov024_020f4cf4(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
void func_ov024_020f4d3c(BtlBoss16* arg0);
void func_ov024_020f4da4(BtlBoss16* arg0, void (*arg1)(BtlBoss16*));
void func_ov024_020f4dcc(BtlBoss16* arg0);
void func_ov024_020f4e0c(BtlBoss16* arg0);
void func_ov024_020f4f70(BtlBoss16* arg0);
void func_ov024_020f4fd8(BtlBoss16* arg0);
void func_ov024_020f51a0(BtlBoss16* arg0);
void func_ov024_020f51fc(BtlBoss16* arg0);
void func_ov024_020f5244(BtlBoss16* arg0);
void func_ov024_020f52a8(BtlBoss16* arg0);
void func_ov024_020f5390(BtlBoss16* arg0);
void func_ov024_020f53bc(BtlBoss16* arg0);
void func_ov024_020f53d8(BtlBoss16* arg0);
s32  func_ov024_020f5408(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov024_020f54a8(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov024_020f5720(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov024_020f5734(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov024_020f5748(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
void func_ov024_020f5790(BtlFeat30* arg0);
void func_ov024_020f57bc(BtlFeat30* feat, Boss16EffectStep* steps, const char* name);
void func_ov024_020f57c8(BtlFeat30* arg0, u16 arg1);
s32  func_ov024_020f5984(BtlFeat30* feat);
s32  func_ov024_020f59a0(BtlFeat30* arg0);
s32  func_ov024_020f59dc(BtlFeat30* arg0);
s32  func_ov024_020f5a2c(BtlFeat30* arg0);
s32  func_ov024_020f5a3c(BtlFeat30* arg0);
void func_ov024_020f5b48(s32 arg0, BattleActor** arg1);
s32  func_ov024_020f5b9c(BtlFeat30* arg0);
s32  func_ov024_020f5d30(BtlFeat30* arg0);
s32  func_ov024_020f5d5c(BtlFeat30* arg0);
s32  func_ov024_020f5dd0(BtlFeat30* arg0);
s32  func_ov024_020f5e20(BtlFeat30* arg0);
void func_ov024_020f5eb4(BtlFeat30* arg0);
void func_ov024_020f6108(BtlFeat30* arg0);
s32  func_ov024_020f620c(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov024_020f62d8(TaskPool* arg0, Task* arg1, void* arg2);
void func_ov024_020f638c(BattleSprite* arg0, s32 arg1, s32 arg2);
s32  func_ov024_020f63b8(TaskPool* arg0, Task* arg1, void* arg2);
void func_ov024_020f6478(BtlFeat30* arg0);
s32  func_ov024_020f64b4(BtlFeat30* arg0);
s32  func_ov024_020f64d8(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov024_020f6528(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);

/* Interior labels share storage so table indexing preserves the retail layout. */
extern const s16                     data_ov024_020f6570[2];
extern const s16                     data_ov024_020f6574[3];
extern const s16                     data_ov024_020f657a[17];
extern const BattleSpriteDesc        data_ov024_020f659c;
extern const BattleSpriteDesc        data_ov024_020f65ac;
extern const BattleSpriteDesc        data_ov024_020f65bc;
extern const BattleSpriteAnim        data_ov024_020f65cc[5];
extern const BattleSpriteAnim        data_ov024_020f65f4[31];
extern const Boss15StatePair         data_ov024_020f66ec;
extern const Boss15StateTriple       data_ov024_020f66f4;
extern const TaskStages              data_ov024_020f6700;
extern const Boss1516TaskHandle      data_ov024_020f6710;
extern const BattleSpriteDesc*       data_ov024_020f6ba0[3];
extern char                          data_ov024_020f6bac[20];
extern const Boss15StateTriple       data_ov024_020f6720;
extern const Boss15StateQuad         data_ov024_020f672c;
extern const TaskStages              data_ov024_020f673c;
extern const TaskHandle              data_ov024_020f674c;
extern char                          data_ov024_020f6bc0[20];
extern const BattleSpriteDesc        data_ov024_020f6758;
extern const BattleSpriteDesc        data_ov024_020f6768;
extern const BattleSpriteDesc        data_ov024_020f6778;
extern const BattleSpriteAnim        data_ov024_020f6788[3];
extern const BattleSpriteAnim        data_ov024_020f67a0[24];
extern const BattleSpriteAnim        data_ov024_020f6860[1];
extern const TaskHandle              data_ov024_020f6868;
extern const TaskStages              data_ov024_020f6874;
extern const BattleSpriteDesc*       data_ov024_020f6bd4[3];
extern char                          data_ov024_020f6be0[28];
extern const Boss16StatePair         data_ov024_020f6884;
extern const Boss16StateTriple       data_ov024_020f688c;
extern const TaskStages              data_ov024_020f6898;
extern const TaskHandle              data_ov024_020f68a8;
extern char                          data_ov024_020f6bfc[20];
extern BtlBoss16RecoveryState        data_ov024_020f6c80;
extern const Boss16StatePair         data_ov024_020f68b4;
extern const Boss16StateTriple       data_ov024_020f68bc;
extern const TaskStages              data_ov024_020f68c8;
extern const TaskHandle              data_ov024_020f68d8;
extern char                          data_ov024_020f6c10[20];
extern const BtlFeat30VariantIndices data_ov024_020f68e4;
extern const BtlFeat30AnimTables     data_ov024_020f68f0;
extern const TaskStages              data_ov024_020f68fc;
extern const BattleSpriteAnim        data_ov024_020f690c[3];
extern const BattleSpriteAnim        data_ov024_020f6924[3];
extern const BattleSpriteAnim        data_ov024_020f693c[6];
extern const BattleSpriteAnim        data_ov024_020f696c[6];
extern const BattleSpriteAnim        data_ov024_020f699c[6];
extern const BattleSpriteAnim        data_ov024_020f69cc[6];
extern const TaskHandle              Tsk_BtlFeat30;
extern char                          data_ov024_020f6c24[16];
extern Boss16EffectStep              data_ov024_020f6c34[11];
extern char                          data_ov024_020f6c60[32];

extern const u16 data_ov024_020f6abc[1];
extern const u16 data_ov024_020f6abe[1];
extern const u16 data_ov024_020f6ac0[94];

extern const Boss1516TimelineRow data_ov024_020f69fc[32];

#endif
