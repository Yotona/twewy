#ifndef INTERFACE_PHONE_NOISEREPORT_NREPFONT_H
#define INTERFACE_PHONE_NOISEREPORT_NREPFONT_H

#include "Interface/Phone/NoiseReport.h"
#include "Util/SysFont.h"

/// One line of text on a Noise Report screen.
typedef struct {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ u8  color;
    /* 0x8 */ s32 msgIndex;
} NrepTextItem; // Size: 0xC

/// Text layer of the Noise Report: a font BG per screen plus one SysFont per text line.
typedef struct {
    /* 0x000 */ u16*        maps[2];
    /* 0x008 */ u16*        chars[2];
    /* 0x010 */ NrepBgLayer layers[2];
    /* 0x078 */ SysFont     details[20];
    /* 0xA28 */ SysFont     summary[6];
    /* 0xD10 */ s32         shownHelpOpen;
    /* 0xD14 */ s16         shownTab;
    /* 0xD16 */ s16         shownIndex;
    /* 0xD18 */ s32         shownHelpPage;
} NrepFont; // Size: 0xD1C

/**
 * @brief Draws an item's message as is.
 * @param owner Text task.
 * @param font Font of this line.
 * @param item Line layout and message index.
 * @param map Screen map of the font BG.
 * @param chars Character data of the font BG.
 */
void NrepFont_DrawMessage(NrepFont* owner, SysFont* font, const NrepTextItem* item, u16* map, u16* chars);

/**
 * @brief Draws the selected noise's name centred on the item, or the item's message while it is unknown.
 * @param owner Text task.
 * @param font Font of this line.
 * @param item Line layout and placeholder message.
 * @param map Screen map of the font BG.
 * @param chars Character data of the font BG.
 */
void NrepFont_DrawNoiseName(NrepFont* owner, SysFont* font, const NrepTextItem* item, u16* map, u16* chars);

/**
 * @brief Draws the selected noise's number through the item's format message.
 * @param owner Text task.
 * @param font Font of this line.
 * @param item Line layout and format message.
 * @param map Screen map of the font BG.
 * @param chars Character data of the font BG.
 */
void NrepFont_DrawNoiseNumber(NrepFont* owner, SysFont* font, const NrepTextItem* item, u16* map, u16* chars);

/**
 * @brief Draws the selected noise's lowest defeated level centred on the item (0 while unknown).
 * @param owner Text task.
 * @param font Font of this line.
 * @param item Line layout.
 * @param map Screen map of the font BG.
 * @param chars Character data of the font BG.
 */
void NrepFont_DrawLowestLevel(NrepFont* owner, SysFont* font, const NrepTextItem* item, u16* map, u16* chars);

/**
 * @brief Draws how many times the selected noise was defeated, centred on the item.
 * @param owner Text task.
 * @param font Font of this line.
 * @param item Line layout.
 * @param map Screen map of the font BG.
 * @param chars Character data of the font BG.
 */
void NrepFont_DrawDefeatCount(NrepFont* owner, SysFont* font, const NrepTextItem* item, u16* map, u16* chars);

/**
 * @brief Draws the selected noise's description once it is known.
 * @param owner Text task.
 * @param font Font of this line.
 * @param item Line layout and first description message.
 * @param map Screen map of the font BG.
 * @param chars Character data of the font BG.
 */
void NrepFont_DrawDescription(NrepFont* owner, SysFont* font, const NrepTextItem* item, u16* map, u16* chars);

/**
 * @brief Draws the name of one of the selected noise's drop pins, or "unknown" until it has dropped.
 * @param owner Text task.
 * @param font Font of this line.
 * @param item Line layout.
 * @param map Screen map of the font BG.
 * @param chars Character data of the font BG.
 * @param slot Detail line index: 4, 7, 10 or 13 for the drop pins of difficulty Easy to Ultimate.
 */
void NrepFont_DrawDropName(NrepFont* owner, SysFont* font, const NrepTextItem* item, u16* map, u16* chars, s32 slot);

/**
 * @brief Draws the whole-percent part of a drop rate.
 * @param owner Text task.
 * @param font Font of this line.
 * @param item Line layout and color.
 * @param map Screen map of the font BG.
 * @param chars Character data of the font BG.
 * @param slot Detail line index: 2, 5, 8 or 11.
 */
void NrepFont_DrawDropRatePercent(NrepFont* owner, SysFont* font, const NrepTextItem* item, u16* map, u16* chars, s32 slot);

/**
 * @brief Draws the fractional digits of a drop rate.
 * @param owner Text task.
 * @param font Font of this line.
 * @param item Line layout and color.
 * @param map Screen map of the font BG.
 * @param chars Character data of the font BG.
 * @param slot Detail line index: 3, 6, 9 or 12.
 */
void NrepFont_DrawDropRateDecimals(NrepFont* owner, SysFont* font, const NrepTextItem* item, u16* map, u16* chars, s32 slot);

/**
 * @brief Task procedure of the text task.
 * @param pool Task pool.
 * @param task This task.
 * @param args Creation arguments (unused).
 * @param stage 0 init, 1 update, 2 render, 3 destroy.
 * @return 1 when the stage is done.
 */
s32 NrepFontPage_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

#endif // INTERFACE_PHONE_NOISEREPORT_NREPFONT_H
