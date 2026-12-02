#ifndef TWEWY_BATTLE_ENEMY_TASKS_BTLENMSHOT_H
#define TWEWY_BATTLE_ENEMY_TASKS_BTLENMSHOT_H

#include "Battle/Enemy/BtlEnmMgr.h"

/// The part every live enemy shot shares: the noise that fired it, its sprite, attack and position.
typedef struct BattleEnemyShotCore {
    /* 0x00 */ BattleNoiseActor* owner;
    /* 0x04 */ BattleSprite*     sprite;
    /* 0x08 */ s8                hitResult;
    /* 0x09 */ u8                reserved09;
    /* 0x0A */ s16               attackId;
    /* 0x0C */ Vec               position;
    /* 0x18 */ s16               timer;
    /* 0x1A */ u16               flags;
} BattleEnemyShotCore; // Size: 0x1C

/// What a shot task fires: the shared shot state plus its hit box, animation, sprite and sound.
typedef struct BattleEnemyShotSource {
    /* 0x00 */ BattleEnemyShotCore     core;
    /* 0x1C */ s8                      radius; // hit box of the shots it spawns
    /* 0x1D */ s8                      height;
    /* 0x1E */ u16                     animation;
    /* 0x20 */ u16                     animationMode;
    /* 0x22 */ u16                     reserved;
    /* 0x24 */ const BattleSpriteDesc* visual;
    /* 0x28 */ SndMgrSeIdx             sound;
} BattleEnemyShotSource; // Size: 0x2C

/// One root of a root laser, kept in the laser's list.
typedef struct BattleEnemyShotRoot {
    /* 0x00 */ BattleSprite   sprite;
    /* 0x60 */ Vec            position;
    /* 0x6C */ s32            active;
    /* 0x70 */ BattleListNode node;
    /* 0x7C */ s32            scaleX;
    /* 0x80 */ s32            scaleY;
    /* 0x84 */ u16            angle;
    /* 0x86 */ u16            reserved;
} BattleEnemyShotRoot; // Size: 0x88

typedef struct BattleEnemyShotSplitPattern {
    /* 0x00 */ s16 delay;
    /* 0x02 */ u16 count;
    /* 0x04 */ s32 speed;
    /* 0x08 */ s32 velocityZ;
    /* 0x0C */ s32 damping;
} BattleEnemyShotSplitPattern; // Size: 0x10

typedef struct BattleEnemyShotSplitArgs {
    /* 0x00 */ BattleEnemyShotSource*      source;
    /* 0x04 */ BattleEnemyShotSource*      childSource;
    /* 0x08 */ s16                         travelFrames;
    /* 0x0A */ u16                         reserved;
    /* 0x0C */ Vec                         target;
    /* 0x18 */ BattleEnemyShotSplitPattern pattern;
    /* 0x28 */ s32                         yScale;
} BattleEnemyShotSplitArgs; // Size: 0x2C

typedef struct BattleEnemyShotChargeSplitArgs {
    /* 0x00 */ BattleEnemyShotSource*      source;
    /* 0x04 */ BattleEnemyShotSource*      childSource;
    /* 0x08 */ s16                         travelFrames;
    /* 0x0A */ u16                         reserved;
    /* 0x0C */ Vec                         target;
    /* 0x18 */ BattleEnemyShotSplitPattern patterns[2];
    /* 0x38 */ s32                         yScale;
} BattleEnemyShotChargeSplitArgs; // Size: 0x3C

s32 func_ov003_020d33f0(BattleEnemyShotSource*, s32, u16, u16, u16, u16, u16, s32);

s32 func_ov003_020cd6f4(BattleEnemyShotSource* source, s32 opacity, s32 decay);
s32 func_ov003_020d1228(BattleEnemyShotSource* source, BattleList* list, u16 angle, s32 x, s32 y, s32 z, s32 scaleX,
                        s32 scaleY);

s32 func_ov003_020d0518(BattleEnemyShotSource*, s32, u16, u16, u16, BattleEnemyShotSource*, s32, u16, u16, u16, s16);

s32 func_ov003_020d281c(BattleEnemyShotSource*, s32, s32, s32, s32);

s32 func_ov003_020d2bc0(BattleEnemyShotSplitArgs*);

s32 func_ov003_020d2fb0(BattleEnemyShotSource*, u16, s32, s32, u16);

s32 func_ov003_020d1eec(BattleEnemyShotSource*, s32, s32, s32, s32, s32, u16);

s32 func_ov003_020cdfbc(BattleEnemyShotSource*, s32, s32);
s32 func_ov003_020cdff4(BattleEnemyShotCore*, s32, s32);

s32 func_ov003_020cd988(BattleEnemyShotChargeSplitArgs*);
s32 func_ov003_020cda50(BattleEnemyShotSource*, BattleEnemyShotSource*, s32, s32, s32);

s32 func_ov003_020d23e8(BattleEnemyShotSource*, u16, s32, s32, u16, s32);

s32 func_ov003_020cf34c(BattleEnemyShotSource*, u16, s32, s32, u16, s16);

s32 func_ov003_020cf81c(BattleEnemyShotSource*, s32, u16, u16, s32, s32, u16, s32);

s32 func_ov003_020cfedc(BattleEnemyShotSource*, u16, s16, s16, s16, s16);

void                 func_ov003_020d07a8(BattleEnemyShotSource*, BattleList*, BattleEnemyShotRoot*, u16, s16, s16, s32, s16);
void                 func_ov003_020d117c(BattleList*);
BattleEnemyShotRoot* func_ov003_020d11b8(BattleEnemyShotRoot*, u16*, s32*, s32*, s32*, s32*, s32*);

void func_ov003_020cc8b0(BattleEnemyShotCore*, const BattleEnemyShotSource*);
s32  func_ov003_020ccb9c(BattleEnemyShotSource*, BattleSprite*);
s32  func_ov003_020ccc00(BattleEnemyShotCore*, BattleSprite*);
s32  func_ov003_020ccca4(s32, u32);
void func_ov003_020cccf0(s32, BattleEnemyShotSource*);
s32  func_ov003_020cce34(s32);
void func_ov003_020d1dc0(BattleEnemyShotSource*, s32, u16, u16, u16);
s32  func_ov003_020d1ec4(BattleEnemyShotSource*, s32, s32, s32, s32);

typedef s32 (*BtlActorFilter)(s32 count, BattleEnemyActor* actor, void* arg);

typedef struct BtlBinEntry {
    /* 0x0 */ u32 id;
    /* 0x4 */ s32 offset; // where the entry starts inside the shared buffer
} BtlBinEntry;            // Size: 0x8

/// A set of packed resources that live in one heap buffer.
typedef struct BtlBinSet {
    /* 0x00 */ void*              buffer;
    /* 0x04 */ s32                size;
    /* 0x08 */ const BtlBinEntry* entries;
    /* 0x0C */ u16                count;
    /* 0x0E */ u16                reserved0E;
    /* 0x10 */ const char*        tag; // name the buffer is registered under
} BtlBinSet;                           // Size: 0x14

typedef struct BtlVec2 {
    /* 0x0 */ s32 x;
    /* 0x4 */ s32 y;
} BtlVec2;

/// The task parameter: the shot to snapshot, the root shot it repeats and the placement ranges of the roots.
typedef struct BattleEnemyShotRootLaserArgs {
    /* 0x00 */ BattleEnemyShotSource* source;
    /* 0x04 */ u16                    ownerAnimation;
    /* 0x06 */ u16                    reserved06;
    /* 0x08 */ BattleEnemyShotSource* childSource;
    /* 0x0C */ u16                    childAnimation;
    /* 0x0E */ u16                    kind;
    /* 0x10 */ s16                    animation; // flash animation, < 0 for none
    /* 0x12 */ s16                    spacing;
    /* 0x14 */ s16                    horizontalMin;
    /* 0x16 */ s16                    horizontalMax;
    /* 0x18 */ s16                    verticalMin;
    /* 0x1A */ s16                    verticalMax;
    /* 0x1C */ s32                    speed;
    /* 0x20 */ s16                    delay;
    /* 0x22 */ s16                    length;
    /* 0x24 */ u16                    override;
    /* 0x26 */ u16                    reserved26;
    /* 0x28 */ SndMgrSeIdx            sound;
    /* 0x2C */ SndMgrSeIdx            sound2;
} BattleEnemyShotRootLaserArgs; // Size: 0x30

typedef s32 (*BtlItemFilter)(s32 count, void* item, s32 arg);

// BtlEnmShot_Focus.c
void func_ov003_020ce448(BattleEnemyShotSource* source, s32* ids, s32 offsetX, s32 offsetY, s32 speed, s32 spread, s32 accel,
                         s32 targetX, s32 targetY, s32 targetZ);

// BtlEnmShot_Generator.c
s32 func_ov003_020cec78(BattleEnemyShotSource* source, u16 moveAngle, s32 moveSpeed, s32 moveDecay,
                        BattleEnemyShotSource* paramSource, u16 angle, u16 angleStep, s32 shotSpeed, u16 delayFrames,
                        s16 lifetime, s32 speedScale);

// BtlEnmShot_RootLaser.c
void func_ov003_020d1538(BattleEnemyShotRootLaserArgs* args);

void              func_ov003_020cb128(s32*, s32, s32);
void              func_ov003_020cb130(BtlBinSet*, const BtlBinEntry*, u16, s32, const char*);
s32               func_ov003_020cb150(BtlBinSet*);
void              func_ov003_020cb194(BtlBinSet*);
u16               func_ov003_020cb3c4(s32, s32);
BattleEnemyActor* func_ov003_020cb42c(s32, s32, s32);
s32               func_ov003_020cb498(s32, s32, BtlActorFilter, void*);
void              func_ov003_020cb594(BattleEnemyActor*, s32);
s32               func_ov003_020cb764(s32);
s32               func_ov003_020cb7c4(s32 index, s32 x, s32 y);
s16               func_ov003_020cb888(u16*, s32, s32);
void              func_ov003_020cb8cc(s32* vx, s32* vy, s32 x0, s32 y0, s32 x1, s32 y1, s32 steps);
s32               func_ov003_020cb910(s32*, s32*, s32*, s32, s32, s32, s32, s32, s32, s32);
s32               func_ov003_020cba14(s32, s32, s32, s32);
s32               func_ov003_020cba2c(s32, s32, s32, s32);
s32               func_ov003_020cba54(s32, s32, s32, s32, s32, s32);
void              func_ov003_020cbab8(s32* vx, s32* vy, s32 x0, s32 y0, s32 x1, s32 y1, s32 speed);
void              func_ov003_020cbbd4(s32* mx, s32* my, s32 x0, s32 y0, s32 x1, s32 y1);
void              func_ov003_020cbd30(BtlVec2*, BtlVec2, BtlVec2, BtlVec2, s32);
void              func_ov003_020cbdd8(Vec* out, Vec p0, Vec p1, Vec p2, s32 t);
void              func_ov003_020cbf54(BtlVec2* out, BtlVec2 p0, BtlVec2 p1, BtlVec2 p2, BtlVec2 p3, s32 t);
void              func_ov003_020cc020(Vec* out, Vec p0, Vec p1, Vec p2, Vec p3, s32 t);
s32               func_ov003_020cc2d0(BattleActor* actor, s32 index);
void*             func_ov003_020cc644(s32 side, s32 id, s32 n);
s32               func_ov003_020cc6a4(s32 unused, s32 id, BtlItemFilter filter, s32 arg);
void              func_ov003_020cc71c(BattleActor* actor, s32 flag);
void func_ov003_020cc834(BattleEnemyShotSource* source, BattleNoiseActor* owner, const void* visual, u16 attackId);
s32  func_ov003_020ccc60(s32 side, s32 id);
s32  func_ov003_020cd134(BattleEnemyShotSource* source, u16 angle, s32 speed, s32 curveSpeed, s32 yScale);

s32   func_ov003_020cb200(BtlBinSet*, u16);
s32   func_ov003_020cb264(BtlBinSet*, u32);
void  func_ov003_020cb304(BtlBinSet*, u16);
s32   func_ov003_020cb32c(BtlBinSet*, BinIdentifier*);
s32   func_ov003_020cb348(BtlBinSet*, u16);
s32   func_ov003_020cb368(BinIdentifier*);
void  func_ov003_020cb520(BattleActor*, s32);
s32   func_ov003_020cb55c(BattleEnemyActor*);
void  func_ov003_020cb578(BattleActor*, s32);
void  func_ov003_020cb5b0(BattleEnemyActor*, s16, s32);
s32   func_ov003_020cb648(BattleEnemyActor*, s32);
s32   func_ov003_020cb744(s32);
s32   func_ov003_020cb784(s32);
s32   func_ov003_020cb7a4(s32);
s32   func_ov003_020cbafc(s32*, s32*, s32*, s32, s32, s32, s32, s32, s32, s32);
void  func_ov003_020cbc50(s32*, s32*, u16, s32);
void  func_ov003_020cbcb4(s32*, s32*, u16, s32, s32);
s32   func_ov003_020cc300(BattleEnemyActor*, s32);
s32   func_ov003_020cc354(BattleActor*);
s32   func_ov003_020cc38c(BattleActor*, s32, s32, s32, s32, s32, s32);
u32   func_ov003_020cc430(BattleNoiseActor*, s32, s32, s32);
s32   func_ov003_020cc5d0(BattleActor*);
s32   func_ov003_020cc5fc(s32, s32);
void* func_ov003_020cc750(s32);
void  func_ov003_020cc784(BattleActor*, s32);
s32   func_ov003_020cc7c0(s32, s32, s32);
s32   func_ov003_020cc7f4(s32, s32, s32, s32);
void  func_ov003_020ccea8(BattleActor*, BattleSprite*);
void  func_ov003_020ccec0(BattleActor*, s32);
s32   func_ov003_020ccedc(s32);
s32   func_ov003_020ccefc(s32);
void  func_ov003_020ccf1c(s32*, s32);
void  func_ov003_020ccf58(s32, BattleEnemyActor*);
void  func_ov003_020ccf94(s32, BattleSprite*, const BattleSpriteDesc*);
s32   func_ov003_020ccfc8(BattleEnemyActor*, u16);
s32   func_ov003_020ccfec(BattleEnemyActor*);
s32   func_ov003_020cd010(BattleEnemyActor*);
s32   func_ov003_020cd11c(s32);

#endif // TWEWY_BATTLE_ENEMY_TASKS_BTLENMSHOT_H
