#ifndef TWEWY_BATTLE_ENEMY_BOSS_OVERLAY022_H
#define TWEWY_BATTLE_ENEMY_BOSS_OVERLAY022_H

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

typedef struct BtlBoss10EffectParams {
    BattleEnemyActor* owner;
} BtlBoss10EffectParams;

typedef struct BtlBoss10Effect {
    /* 0x00 */ BattleSprite      sprite;
    /* 0x60 */ BattleEnemyActor* owner;
    /* 0x64 */ Vec               position;
    /* 0x70 */ s32               timer;
    /* 0x74 */ u8                unk_74[8];
} BtlBoss10Effect; // Size: 0x7C

struct BtlBoss10RG;
typedef void (*BtlBoss10RGCallback)(struct BtlBoss10RG*);

typedef struct BtlBoss10RG {
    BattleEnemyActor;
    /* 0x1C0 */ u8                  unk_1C0[0x2C];
    /* 0x1EC */ s32                 unk_1EC;
    /* 0x1F0 */ u8                  unk_1F0[0x4];
    /* 0x1F4 */ s32                 unk_1F4;
    /* 0x1F8 */ s16                 unk_1F8;
    /* 0x1FA */ s16                 unk_1FA;
    /* 0x1FC */ s16                 unk_1FC;
    /* 0x1FE */ u8                  unk_1FE[0x2];
    /* 0x200 */ BtlBoss10RGCallback unk_200;
    /* 0x204 */ s32                 unk_204;
    /* 0x208 */ s32                 unk_208;
    /* 0x20C */ s32                 unk_20C;
    /* 0x210 */ s32                 unk_210;
    /* 0x214 */ s32                 unk_214;
    /* 0x218 */ s32                 unk_218;
    /* 0x21C */ s32                 unk_21C;
    /* 0x220 */ Vec                 vec;
    /* 0x22C */ u8                  unk_22C[0x50];
    /* 0x27C */ s32                 unk_27C;
    /* 0x280 */ s32                 unk_280;
} BtlBoss10RG; // Size: 0x284

struct BtlBoss10UG;
typedef void (*BtlBoss10UGCallback)(struct BtlBoss10UG*);

typedef struct BtlBoss10SoundPair {
    s32 ids[2];
} BtlBoss10SoundPair;

typedef struct BtlBoss10SoundTriple {
    s32 ids[3];
} BtlBoss10SoundTriple;

typedef struct BtlBoss10SoundLeadPair {
    s32                lead;
    BtlBoss10SoundPair pair;
} BtlBoss10SoundLeadPair;

typedef struct BtlBoss10RGStateTable {
    BtlBoss10RGCallback steps[5];
} BtlBoss10RGStateTable;

typedef struct BtlBoss10UGStateTriple {
    BtlBoss10UGCallback steps[3];
} BtlBoss10UGStateTriple;

typedef struct BtlBoss10UGStateTable {
    BtlBoss10UGCallback steps[5];
} BtlBoss10UGStateTable;

typedef struct BtlBoss10UG {
    BattleEnemyActor;
    /* 0x1C0 */ u8                  unk_1C0[0x2C];
    /* 0x1EC */ s32                 unk_1EC;
    /* 0x1F0 */ u8                  unk_1F0[0x4];
    /* 0x1F4 */ s32                 unk_1F4;
    /* 0x1F8 */ s16                 unk_1F8;
    /* 0x1FA */ s16                 unk_1FA;
    /* 0x1FC */ s16                 unk_1FC;
    /* 0x1FE */ u8                  unk_1FE[0x2];
    /* 0x200 */ BtlBoss10UGCallback unk_200;
    /* 0x204 */ s32                 unk_204;
    /* 0x208 */ s32                 unk_208;
    /* 0x20C */ s32                 unk_20C;
    /* 0x210 */ s32                 unk_210;
    /* 0x214 */ Vec                 vecs[2];
    /* 0x22C */ u8                  unk_22C[0x50];
    /* 0x27C */ s32                 unk_27C;
    /* 0x280 */ s32                 unk_280;
    /* 0x284 */ s32                 unk_284;
} BtlBoss10UG; // Size: 0x288

void func_ov022_020f1080(void);
s32  func_ov022_020f10f0(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov022_020f119c(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov022_020f11d8(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov022_020f124c(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov022_020f1260(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
s32  func_ov022_020f12a8(BattleEnemyActor* arg0);
s32  func_ov022_020f12dc(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov022_020f1378(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov022_020f140c(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov022_020f1480(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov022_020f1494(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
s32  func_ov022_020f14dc(BattleEnemyActor* arg0);
s32  func_ov022_020f1510(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov022_020f15b4(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov022_020f15f0(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov022_020f1658(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov022_020f166c(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
s32  func_ov022_020f16b4(BattleEnemyActor* arg0);
s32  func_ov022_020f16e8(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov022_020f1784(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov022_020f1874(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov022_020f18e8(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov022_020f18fc(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
s32  func_ov022_020f1944(BattleEnemyActor* arg0);
void func_ov022_020f1978(s32 arg0, Vec* arg1, Vec* arg2);
void func_ov022_020f19a4(BtlBoss10RG* arg0, void (*arg1)(BtlBoss10RG*));
void func_ov022_020f19ec(BtlBoss10RG* arg0);
void func_ov022_020f1a14(BtlBoss10RG* arg0);
void func_ov022_020f1b4c(BtlBoss10RG* arg0);
void func_ov022_020f1d90(BtlBoss10RG* arg0);
void func_ov022_020f1e1c(BtlBoss10RG* arg0);
void func_ov022_020f1f50(BtlBoss10RG* arg0);
void func_ov022_020f21c4(BtlBoss10RG* arg0);
void func_ov022_020f24fc(BtlBoss10RG* arg0);
void func_ov022_020f2910(BtlBoss10RG* arg0);
void func_ov022_020f2dd8(BtlBoss10RG* arg0);
void func_ov022_020f30dc(BtlBoss10RG* arg0);
void func_ov022_020f30f8(BtlBoss10RG* arg0);
void func_ov022_020f316c(BtlBoss10RG* arg0);
s32  func_ov022_020f319c(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov022_020f3218(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov022_020f3480(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov022_020f34e8(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov022_020f34fc(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
void func_ov022_020f3544(s32 arg0, Vec* arg1, Vec* arg2);
void func_ov022_020f3570(BtlBoss10UG* arg0);
void func_ov022_020f35e0(BtlBoss10UG* arg0, void (*arg1)(BtlBoss10UG*));
void func_ov022_020f362c(BtlBoss10UG* arg0);
void func_ov022_020f3654(BtlBoss10UG* arg0);
void func_ov022_020f38d0(BtlBoss10UG* arg0);
void func_ov022_020f3a8c(BtlBoss10UG* arg0);
void func_ov022_020f3c88(BtlBoss10UG* arg0);
void func_ov022_020f3d14(BtlBoss10UG* arg0);
void func_ov022_020f3fa8(BtlBoss10UG* arg0);
void func_ov022_020f42dc(BtlBoss10UG* arg0);
void func_ov022_020f4790(BtlBoss10UG* arg0);
void func_ov022_020f4c60(BtlBoss10UG* arg0);
void func_ov022_020f4ecc(BtlBoss10UG* arg0);
void func_ov022_020f4ef8(BtlBoss10UG* arg0);
void func_ov022_020f4f14(BtlBoss10UG* arg0);
void func_ov022_020f4f88(BtlBoss10UG* arg0);
s32  func_ov022_020f4fb8(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov022_020f5028(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov022_020f52b8(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov022_020f5330(TaskPool* arg0, Task* arg1, void* arg2);
s32  func_ov022_020f5344(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);

extern const BinIdentifier          data_ov022_020f538c;
extern const BattleSpriteAnim       data_ov022_020f5394[1];
extern const BattleSpriteDesc       data_ov022_020f539c;
extern const BattleSpriteDesc       data_ov022_020f53ac;
extern const BattleSpriteAnim       data_ov022_020f53bc[32];
extern const BattleSpriteDesc       data_ov022_020f54bc;
extern const TaskHandle             data_ov022_020f54cc;
extern const TaskStages             data_ov022_020f54d8;
extern const BattleSpriteAnim       data_ov022_020f54e8[32];
extern const TaskHandle             data_ov022_020f55e8;
extern const TaskStages             data_ov022_020f55f4;
extern const BattleSpriteAnim       data_ov022_020f5604[32];
extern const TaskHandle             data_ov022_020f5704;
extern const TaskStages             data_ov022_020f5710;
extern const BattleSpriteAnim       data_ov022_020f5720[32];
extern const TaskHandle             data_ov022_020f5820;
extern const TaskStages             data_ov022_020f582c;
extern const BattleSpriteAnim       data_ov022_020f583c[32];
extern const BtlBoss10SoundPair     data_ov022_020f593c;
extern const BtlBoss10SoundTriple   data_ov022_020f5944;
extern const BtlBoss10SoundTriple   data_ov022_020f5950;
extern const TaskStages             data_ov022_020f595c;
extern const s32                    data_ov022_020f596c[5];
extern const BtlBoss10RGStateTable  data_ov022_020f5980;
extern const s16                    data_ov022_020f5994[1];
extern const s16                    data_ov022_020f5996[15];
extern const TaskHandle             data_ov022_020f59b4;
extern const BtlBoss10SoundLeadPair data_ov022_020f59c0;
extern const BtlBoss10UGStateTriple data_ov022_020f59cc;
extern const BtlBoss10SoundTriple   data_ov022_020f59d8;
extern const BtlBoss10SoundTriple   data_ov022_020f59e4;
extern const TaskStages             data_ov022_020f59f0;
extern const BtlBoss10UGStateTable  data_ov022_020f5a00;
extern const s32                    data_ov022_020f5a14[5];
extern const s16                    data_ov022_020f5a28[1];
extern const s16                    data_ov022_020f5a2a[15];
extern const TaskHandle             data_ov022_020f5a48;
extern const BattleSpriteDesc*      data_ov022_020f5a60[6];
extern char                         data_ov022_020f5a78[28];
extern char                         data_ov022_020f5a94[24];
extern char                         data_ov022_020f5aac[24];
extern char                         data_ov022_020f5ac4[24];
extern char                         data_ov022_020f5adc[24];
extern char                         data_ov022_020f5af4[20];
extern char                         data_ov022_020f5b08[24];

static inline s32 Overlay022_MultiplyHigh(s32 a, s32 b) {
    return (s32)(((s64)a * b) >> 32);
}
static inline u32 Overlay022_RotateRight(u32 value, u32 shift) {
    return (value >> shift) | (value << (32 - shift));
}

#endif
