#ifndef ENGINE_RESOURCES_BGLAYER_H
#define ENGINE_RESOURCES_BGLAYER_H

#include "Display.h"
#include "Engine/File/BinMgr.h"
#include "Engine/File/DatMgr.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/ScreenMapper.h"

/// What to load into one BG layer (or a pair of layers) from a single bin: the palette, up to two character blocks
/// and either a screen or up to four screen-mapper tiles. The `*Index` fields are entry numbers inside the bin.
/// The loader is duplicated per overlay: GrpCheck (ov038) and the Boss00 field tasks (ov018) each carry a copy.
typedef struct BgLayerParams {
    /* 0x00 */ s32            engine;
    /* 0x04 */ s32            bgLayer;
    /* 0x08 */ s32            subBgLayer; // second layer of the screen-mapper modes
    /* 0x0C */ s32            wrapH;
    /* 0x10 */ s32            wrapV;
    /* 0x14 */ s32            dataType;
    /* 0x18 */ BinIdentifier* binIden;
    /* 0x1C */ s16            packIndex; // 0: the bin itself is the data
    /* 0x1E */ s16            unk_1E;
    /* 0x20 */ s32            isCompressed;
    /* 0x24 */ s16            paletteIndex;
    /* 0x26 */ s16            charIndex;
    /* 0x28 */ s16            subCharIndex;
    /* 0x2A */ s16            screenIndex;
    /* 0x2C */ s16            unk_2C;
    /* 0x2E */ s16            unk_2E;
    /* 0x30 */ s16            unk_30;
    /* 0x32 */ s16            unk_32;
    /* 0x34 */ s32            paletteSlotType;
    /* 0x38 */ s16            paletteCount;
    /* 0x3A */ s16            charSize; // 0: taken from the character data header
    /* 0x3C */ s16            subCharSize;
    /* 0x3E */ s16            unk_3E;
} BgLayerParams; // Size: 0x40

/// A BG layer loaded from BgLayerParams, together with the resources it holds.
typedef struct BgLayer {
    /* 0x00 */ BgLayerParams    params;
    /* 0x40 */ s32              offsetX;
    /* 0x44 */ s32              offsetY;
    /* 0x48 */ Data*            data;
    /* 0x4C */ BgResource*      charRes;
    /* 0x50 */ BgResource*      subCharRes;
    /* 0x54 */ BgResource*      screenRes;
    /* 0x58 */ PaletteResource* paletteRes;
    /* 0x5C */ ScreenMapEntry   screenMap;
    /* 0x84 */ ScreenMapEntry   subScreenMap;
    /* 0xAC */ void*            tiles[4];
} BgLayer; // Size: 0xBC

#endif     // ENGINE_RESOURCES_BGLAYER_H
