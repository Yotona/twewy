#ifndef TWEWY_BATTLE_ENEMY_BTLENMANIM_H
#define TWEWY_BATTLE_ENEMY_BTLENMANIM_H

#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/File/BinMgr.h"
#include "Engine/File/DatMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include "SpriteMgr.h"
#include "nitro/types.h"

typedef struct BattleBgTiles {
    /* 0x0 */ union {
        u32 header;

        struct {
            u8 format;
            u8 size[3];
        };
    };

    /* 0x4 */ u8 pixels[];
} BattleBgTiles;

static inline void* BtlEnmAnim_GetTiles(Data* pack, s32 index) {
    return ((BattleBgTiles*)Data_GetPackEntryData(pack, index))->pixels;
}

/// One frame of an animated BG tile slot. A frame with `entry` -2 is followed by a frame naming the
/// palette to switch to; both are consumed in one step.
typedef struct BattleBgAnimFrame {
    /* 0x00 */ u16 dataId;   // pack index of this frame's BG tile (or, after a -2 marker, palette) data
    /* 0x02 */ s16 entry;    // entry within that pack; -1: end of animation, -2: palette switch marker
    /* 0x04 */ s16 duration; // frames to show the tiles
} BattleBgAnimFrame;         // Size: 0x6

/// An animated block of BG tiles: each frame's tiles are copied over the same BG char VRAM range.
typedef struct BattleBgAnimSlot {
    /* 0x00 */ BinIdentifier*           charIden; // pack the tile data comes from
    /* 0x04 */ BinIdentifier*           palIden;  // pack the palette data comes from
    /* 0x08 */ Data*                    charData; // pack entry of the frame currently shown
    /* 0x0C */ Data*                    paletteData;
    /* 0x10 */ PaletteResource*         palette;
    /* 0x14 */ void*                    charDest; // BG char VRAM the frames are copied to
    /* 0x18 */ const BattleBgAnimFrame* anims;    // NULL = slot unused
    /* 0x1C */ s16                      dataId;   // pack index of the tiles currently loaded, -1 = none
    /* 0x1E */ s16                      animIndex;
    /* 0x20 */ s16                      timer;    // frames left on the current frame
    union {
        /* 0x22 */ struct {
            u16 palEngine : 2; // display engine the palette is allocated on
            u16 palStart  : 4; // first palette slot
            u16 palCount  : 4; // slots to allocate
            u16 _pad22    : 6;
        };

        u16 palFlags;
    };

    union {
        /* 0x24 */ struct {
            u16 loop     : 1; // restart at the end of the animation
            u16 disabled : 1; // never advances or uploads anything
            u16 hasPal   : 1; // the slot has its own palette, reloaded on palette switch markers
            u16 finished : 1; // animation reached its end marker
            u16 _pad24   : 12;
        };

        u16 flags;
    };
} BattleBgAnimSlot; // Size: 0x28

/// One 8-byte record of an `BattleAnimLayer`'s frame table.
typedef struct BattleAnimLayerFrame {
    /* 0x00 */ u16 dataId;
    /* 0x02 */ s16 entry;
    /* 0x04 */ u16 duration;
    /* 0x06 */ s16 randomRange;
} BattleAnimLayerFrame; // Size: 0x8

/// One layer of a layered sprite animation: a chain of slots that share a frame index.
typedef struct BattleAnimLayer {
    /* 0x00 */ BinIdentifier*              iden;
    /* 0x04 */ Data*                       data;
    /* 0x08 */ s32                         unk_08;
    /* 0x0C */ void**                      dest; // receives the current cell pointer
    /* 0x10 */ const BattleAnimLayerFrame* frames;
    /* 0x14 */ s16                         loadedId;
    /* 0x16 */ s16                         index;
    /* 0x18 */ s16                         duration;
    /* 0x1A */ s16                         timer;
    union {
        /* 0x1C */ struct {
            u16 loop    : 1; // restart from frame 0 at the end
            u16 oneShot : 1; // reached the end and stopped
            u16 random  : 1; // `duration` of 0 means "pick a random one in [1, randomRange]"
            u16 chained : 1; // driven by a parent layer
            u16 ended   : 1; // the end marker was already hit once
            u16 _pad1C  : 11;
        };

        u16 flags;
    };
    /* 0x1E */ s16                     unk_1E;
    /* 0x20 */ struct BattleAnimLayer* next;
} BattleAnimLayer; // Size: 0x24

/// Playback cursor over a 4-byte-per-entry animation script (`BtlEnmAnim_SeqUpdate`).
typedef struct BattleAnimSeq {
    /* 0x00 */ const struct BattleAnimSeqStep* steps;
    /* 0x04 */ u16                             index;
    /* 0x06 */ u16                             loop;
    /* 0x08 */ u16                             flags;
} BattleAnimSeq; // Size: 0xA

typedef struct BattleAnimSeqStep {
    /* 0x00 */ s16 dataId; // -1 terminates the script
    /* 0x02 */ u16 entry;
} BattleAnimSeqStep;       // Size: 0x4

/// Scripted translation stepping shared with overlays 017/020/021 (owned by those units).
typedef struct BattleShake {
    /* 0x00 */ s16                           frame; // frames spent on the current step
    /* 0x02 */ s16                           index;
    /* 0x04 */ const struct BattleShakeStep* steps;
    /* 0x08 */ s32                           offsetX;
    /* 0x0C */ s32                           offsetY;
} BattleShake; // Size: 0x10

// Each 12-byte step holds a duration and position. On rollover, the runtime reads
// the next step's position while advancing the current index.
typedef struct BattleShakeStep {
    /* 0x00 */ s16 duration;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s32 offsetX;
    /* 0x08 */ s32 offsetY;
} BattleShakeStep; // Size: 0xC

void             BtlEnmAnim_SeqStart(s32 engine, BattleEnemyActor* owner, const BattleSpriteDesc* cmd, BattleAnimSeq* script,
                                     const BattleAnimSeqStep* steps, void* paletteSrc, u16 palIdx, u16 flip);
s32              BtlEnmAnim_SeqUpdate(BattleEnemyActor* owner, const BattleSpriteDesc* cmd, BattleAnimSeq* script);
void             BtlEnmAnim_SeqRestart(BattleEnemyActor* owner, const BattleSpriteDesc* cmd, BattleAnimSeq* script,
                                       const BattleAnimSeqStep* steps, u16 loop);
s32              BtlEnmAnim_SeqIsFinished(BattleAnimSeq* script);
void             BtlEnmAnim_LayerInitLoaded(BattleAnimLayer*, Data*, s16, u32, u32, u32);
void             BtlEnmAnim_LayerInit(BattleAnimLayer*, BinIdentifier*, s32, void**, const BattleAnimLayerFrame*);
void             BtlEnmAnim_LayerSetFrames(BattleAnimLayer*, const BattleAnimLayerFrame*);
void             BtlEnmAnim_LayerChain(BattleAnimLayer*, BattleAnimLayer*);
void             BtlEnmAnim_LayerUpdate(BattleAnimLayer*);
void             BtlEnmAnim_LayerRelease(BattleAnimLayer*);
PaletteResource* BtlEnmAnim_SlotReloadPalette(BattleBgAnimSlot* slot);
void BtlEnmAnim_SlotInit(BattleBgAnimSlot* slot, BinIdentifier* iden, const BattleBgAnimFrame* anims, void* charDest, u32 loop,
                         u32 disabled);
void BtlEnmAnim_SlotSetPalette(BattleBgAnimSlot* slot, PaletteResource* palette, BinIdentifier* iden, u32 engine, u8 palStart,
                               u8 palCount);
void BtlEnmAnim_SlotSetAnims(BattleBgAnimSlot* slot, const BattleBgAnimFrame* anims);
void BtlEnmAnim_SlotUpdate(BattleBgAnimSlot* slot);
void BtlEnmAnim_SlotRelease(BattleBgAnimSlot* slot);
void BtlEnmAnim_ShakeStart(BattleShake* shake, const BattleShakeStep* steps);
void BtlEnmAnim_ShakeUpdate(BattleShake* shake);
void BtlEnmAnim_ShakeApply(BattleShake* shake, BattleActor* actor);
void BtlEnmAnim_ShakeStop(BattleShake* shake);

#endif // TWEWY_BATTLE_ENEMY_BTLENMANIM_H
