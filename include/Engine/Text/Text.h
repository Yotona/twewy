#ifndef TEXT_H
#define TEXT_H

#include "Engine/File/DatMgr.h"
#include "Engine/Text/BgText.h"
#include "common_data.h"
#include <nitro/types.h>

typedef struct {
    /* 0x00 */ u32                 unk_00;
    /* 0x04 */ u32                 unk_04;
    /* 0x08 */ u32                 unk_08;
    /* 0x0C */ u32                 unk_0C;
    /* 0x10 */ u16                 unk_10[2];
    /* 0x14 */ u16                 unk_14[2];
    /* 0x18 */ u16                 unk_18[2];
    /* 0x1C */ u32                 unk_1C;
    /* 0x20 */ u32                 unk_20;
    /* 0x24 */ const TextFontInfo* font;
    /* 0x28 */ u32                 unk_28;
    /* 0x2C */ u16                 unk_2C;
    /* 0x2E */ u16                 unk_2E;
    /* 0x30 */ u16                 unk_30[16];
} UnkSmallText; // Size: 0x50

typedef struct {
    /* 0x00 */ u16   unk_00;
    /* 0x02 */ u16   unk_02;
    /* 0x04 */ u32   unk_04;
    /* 0x08 */ u32   unk_08;
    /* 0x0C */ u32   unk_0C;
    /* 0x10 */ u32   unk_10;
    /* 0x14 */ u32   unk_14;
    /* 0x18 */ void* unk_18;
    /* 0x1C */ void* unk_1C;
    /* 0x20 */ u32   unk_20;
} UnkMedText;

typedef struct {
    /* 0x000 */ u32   unk_00;
    /* 0x004 */ u16   unk_04;
    /* 0x006 */ u16   unk_06;
    /* 0x008 */ s32   xOffset;
    /* 0x00C */ s32   yOffset;
    /* 0x010 */ u16   unk_10[2];
    /* 0x014 */ u16   unk_14[2];
    /* 0x018 */ u16   unk_18[2];
    /* 0x01C */ u16   unk_1C;
    /* 0x01E */ u16   unk_1E;
    /* 0x020 */ u16   unk_20;
    /* 0x022 */ u16   unk_22;
    /* 0x024 */ u32   unk_24;
    /* 0x028 */ u32   unk_28;
    /* 0x02C */ u32   unk_2C;
    /* 0x030 */ u32   unk_30;
    /* 0x034 */ u16   unk_34;
    /* 0x036 */ u16   unk_36;
    /* 0x038 */ u32   unk_38;
    /* 0x03C */ u32   unk_3C;
    /* 0x040 */ Data* data;
    /* 0x044 */ u16   unk_44;
    /* 0x046 */ u16   unk_46;
    /* 0x048 */ u16   unk_48;
    /* 0x04A */ u16   unk_4A;
    /* 0x04C */ u16   unk_4C;
    /* 0x04E */ u16   unk_4E;
    /* 0x050 */ u8*   unk_50;
    /* 0x054 */ u32   unk_54;
    /* 0x058 */ u8*   unk_58;
    /* 0x05C */ u32   unk_5C;
    /* 0x060 */ u16   unk_60;
    /* 0x062 */ u16   unk_62;
    /* 0x064 */ u16   unk_64;
    /* 0x066 */ u16   unk_66;
    /* 0x068 */ u16*  unk_68;
    /* 0x06C */ u16   unk_6C;
    /* 0x06E */ u16   unk_6E;
    /* 0x070 */ u16*  unk_70;
    /* 0x074 */ char  unk_74[0x1C];
    /* 0x090 */ u32   unk_90;
    /* 0x094 */ u32   unk_94;
    /* 0x098 */ u32   unk_98;
    /* 0x09C */ u32   unk_9C;
    /* 0x0A0 */ char  unk_A0[0x70];
    /* 0x110 */ u32   unk_110;
} TextObject;

/**
 * A text layer drawn on a background: owns the BG character block and palette it allocates and
 * a TextObject set up from a template. Character tiles 0 and 1 are a blank tile and a tile filled
 * with the template's first color index.
 */
typedef struct {
    /* 0x00 */ s32                     engine;
    /* 0x04 */ struct BgResource*      chr;
    /* 0x08 */ struct PaletteResource* pal;
    /* 0x0C */ TextObject              text;
    /* 0x120 */ char                   unk_120[0x2FC];
} BgText; // Size: 0x41C

void Text_RenderToScreen(TextObject* textObj, s32 x, s32 y, const char* string);

#endif
