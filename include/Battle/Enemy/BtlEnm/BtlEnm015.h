#ifndef TWEWY_BATTLE_ENEMY_BTLENM_BTLENM015_H
#define TWEWY_BATTLE_ENEMY_BTLENM_BTLENM015_H

#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"

typedef struct Enm015Spawn {
    /* 0x00 */ void* unk_00;
    /* 0x04 */ u16   unk_04;
    /* 0x06 */ u16   unk_06;
    /* 0x08 */ s32   unk_08;
    /* 0x0C */ s32   unk_0C;
    /* 0x10 */ s32   unk_10;
    /* 0x14 */ u16   unk_14;
    /* 0x16 */ u16   unk_16;
} Enm015Spawn; // Size: 0x18

typedef struct BtlEnm015 {
    /* 0x000 */ BattleEnemyActor base;
    /* 0x1C0 */ s16              unk_1C0;
    /* 0x1C2 */ s16              unk_1C2;
    /* 0x1C4 */ void (*unk_1C4)(struct BtlEnm015*);
    /* 0x1C8 */ s32 unk_1C8;
    /* 0x1CC */ s32 unk_1CC;
    /* 0x1D0 */ s16 unk_1D0;
    /* 0x1D2 */ s16 unk_1D2;
    /* 0x1D4 */ s16 unk_1D4;
    /* 0x1D6 */ s16 unk_1D6;
    /* 0x1D8 */ s16 unk_1D8;
    /* 0x1DA */ s16 unk_1DA;
    /* 0x1DC */ s32 unk_1DC;
    /* 0x1E0 */ s32 unk_1E0;
    /* 0x1E4 */ s32 unk_1E4;
    /* 0x1E8 */ u16 unk_1E8;
} BtlEnm015; // Size: 0x1EC

extern s32 data_ov013_02127640;
extern s32 data_ov013_02127644;

extern const TaskHandle Tsk_BtlEnm015_Eff;
extern const TaskHandle Tsk_BtlEnm015_EffStamp;
extern const TaskHandle Tsk_BtlEnm015_EffStampSub;
extern const TaskHandle Tsk_BtlEnm015_Shake;

BinIdentifier*    func_ov013_021256c0(s32 index);
u16               func_ov013_021256d0(s32 index);
BattleSpriteAnim* func_ov013_021256e4(void);
void              func_ov013_021256f0(BtlEnm015* arg0, u16 arg1, void* arg2, void* arg3, void* arg4);
void              func_ov013_021257a4(BtlEnm015* arg0, s32 arg1);
void              func_ov013_02125838(BtlEnm015* arg0);
s32               func_ov013_02125a04(BtlEnm015*, s32, s32, s32);
void              func_ov013_02125b64(BtlEnm015*, s32);
void              func_ov013_02125b8c(s32, BtlEnm015*, s32, s32);
s32               func_ov013_02125d24(BtlEnm015*);
void              func_ov013_02125e90(BtlEnm015*);
void              func_ov013_02125ed0(BtlEnm015*);
void              func_ov013_02125efc(BtlEnm015*);

s32 func_ov013_02127370(TaskPool* pool, Task* task, void* args, s32 stage);

#endif // TWEWY_BATTLE_ENEMY_BTLENM_BTLENM015_H
