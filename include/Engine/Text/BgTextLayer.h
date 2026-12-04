#ifndef ENGINE_TEXT_BGTEXTLAYER_H
#define ENGINE_TEXT_BGTEXTLAYER_H

#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Text/Text.h"

/**
 * A text layer drawn on a background: owns the BG character block and palette it allocates and
 * a TextObject set up from a template. Character tiles 0 and 1 are a blank tile and a tile filled
 * with the template's first color index.
 */
typedef struct BgText {
    /* 0x00 */ s32              engine;
    /* 0x04 */ BgResource*      chr;
    /* 0x08 */ PaletteResource* pal;
    /* 0x0C */ TextObject       text;
} BgText;

s32  BgText_Init(BgText* bgText, UnkStruct_usedby_02025b68* args);
void BgText_Free(BgText* bgText);

#endif
