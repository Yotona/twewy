#ifndef TWEWY_BATTLE_CORE_BTLSPRITESLOT_H
#define TWEWY_BATTLE_CORE_BTLSPRITESLOT_H

#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/File/BinMgr.h"
#include "Engine/File/DatMgr.h"
#include "Engine/Resources/PaletteMgr.h"

// Select an animation-table entry and a BinIdentifier from the actor's load
// template. Animation index -1 terminates the sequence.
typedef struct Ov003SpriteSequenceEntry {
    /* 0x0 */ s16 animationIndex;
    /* 0x2 */ u16 resourceIndex;
} Ov003SpriteSequenceEntry; // Size: 0x4

typedef struct Ov003SpriteSequence {
    /* 0x0 */ const Ov003SpriteSequenceEntry* entries;
    /* 0x4 */ u16                             frameIndex;
    /* 0x6 */ u16                             stopAtEnd;
    /* 0x8 */ u16                             flags; // bit 0: ended; bit 1: wrapped this update
    /* 0xA */ u16                             padding;
} Ov003SpriteSequence;                               // Size: 0xC

typedef struct Ov003SpriteAnim {
    /* 0x00 */ u16 dataId;   // DatMgr pack entry holding this frame's cell/palette data
    /* 0x02 */ s16 entry;    // -1: end of animation, -2: palette switch marker
    /* 0x04 */ s16 duration; // frames to show, or the random range for randomised slots
} Ov003SpriteAnim;           // Size: 0x6

typedef struct Ov003SpriteSlot {
    /* 0x00 */ BinIdentifier*         charIden; // pack the cell data comes from
    /* 0x04 */ BinIdentifier*         palIden;  // pack the palette data comes from
    /* 0x08 */ Data*                  charData;
    /* 0x0C */ Data*                  paletteData;
    /* 0x10 */ PaletteResource*       palette;
    /* 0x14 */ void*                  charDest; // BG VRAM destination for the cell data
    /* 0x18 */ const Ov003SpriteAnim* anims;
    /* 0x1C */ s16                    dataId;   // entry currently loaded, -1 = none
    /* 0x1E */ s16                    animIndex;
    /* 0x20 */ s16                    timer;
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
            u16 oneShot  : 1; // animation has ended and must not restart
            u16 hasPal   : 1; // `palette` is allocated and must be reloaded/released
            u16 finished : 1; // animation reached its end marker
            u16 _pad24   : 12;
        };
        u16 flags;
    };
} Ov003SpriteSlot; // Size: 0x28

void func_ov003_020d3858(s32 engine, BattleEnemyActor* actor, const BattleSpriteDesc* params, Ov003SpriteSequence* sequence,
                         const Ov003SpriteSequenceEntry* entries, void* palette, u16 paletteCount, u16 stopAtEnd);
s32  func_ov003_020d38ac(BattleEnemyActor* actor, const BattleSpriteDesc* params, Ov003SpriteSequence* sequence);
void func_ov003_020d3978(BattleEnemyActor* actor, const BattleSpriteDesc* params, Ov003SpriteSequence* sequence,
                         const Ov003SpriteSequenceEntry* entries, u16 stopAtEnd);
s32  func_ov003_020d39ac(const Ov003SpriteSequence* sequence);

void func_ov003_020d3eb4(Ov003SpriteSlot* slot, const BinIdentifier* identifier, const Ov003SpriteAnim* anims, void* charDest,
                         u32 loop, u32 oneShot);
void func_ov003_020d3fb0(Ov003SpriteSlot* slot, const Ov003SpriteAnim* anims);
void func_ov003_020d3fd8(Ov003SpriteSlot* slot);
void func_ov003_020d40fc(Ov003SpriteSlot* slot);

#endif // TWEWY_BATTLE_CORE_BTLSPRITESLOT_H
