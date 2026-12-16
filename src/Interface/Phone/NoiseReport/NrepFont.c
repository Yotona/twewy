#include "Interface/Phone/NoiseReport/NrepFont.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/Core/Memory.h"
#include "Save/Savefile.h"

static const TaskHandle Tsk_Font = {"Tsk_Font", NrepFontPage_RunTask, sizeof(NrepFont)};

void NrepFont_CreateTask(void) {
    EasyTask_CreateTask(gNoiseReport->pool, &Tsk_Font, NULL, 0, NULL, 0);
}

void NrepFont_DrawMessage(NrepFont* owner, SysFont* font, const NrepTextItem* item, u16* map, u16* chars) {
    SysFont_SetMsg(font, item->msgIndex);
    SysFont_DrawCurrentToScreen(font, map + 2, chars + 2, 0);
}

void NrepFont_DrawNoiseName(NrepFont* owner, SysFont* font, const NrepTextItem* item, u16* map, u16* chars) {
    s16 index = gNoiseReport->status.selected;

    if (index >= 96) {
        return;
    }
    NoiseReportData_GetRecord(index);
    if (NoiseReportData_IsUnreported(index)) {
        SysFont_SetMsg(font, item->msgIndex);
        SysFont_SetPos(font, (s16)(item->x - ((s32)SysFont_MeasureCurrentWidth(font) >> 1)), item->y);
        SysFont_DrawCurrentToScreen(font, map + 2, chars + 2, 0);
        return;
    }
    SysFont_SetMsg(font, index + SYSMSG_NOISE_NAMES_START);
    SysFont_SetPos(font, (s16)(item->x - ((s32)SysFont_MeasureCurrentWidth(font) >> 1)), item->y);
    SysFont_DrawCurrentToScreen(font, map + 2, chars + 2, 0);
}

// Nonmatching: the local format templates are laid out in a different order
void NrepFont_DrawNoiseNumber(NrepFont* owner, SysFont* font, const NrepTextItem* item, u16* map, u16* chars) {
    SysCode  text[20];
    s16      index  = gNoiseReport->status.selected;
    SysCode* format = SysFont_GetMsgBuf(font, item->msgIndex);

    if (index + 1 >= 97) {
        SysCode unknown[2] = {SYSFONT_CODE_FMT_STR, SYSFONT_CODE_STR_END};

        SysFont_Format(text, unknown, format);
    } else {
        SysCode number[3] = {SYSFONT_CODE_FMT_STR, SYSFONT_CODE_FMT_U32, SYSFONT_CODE_STR_END};

        SysFont_Format(text, number, format, index + 1);
    }
    SysFont_DrawToScreen(font, text, map + 2, chars + 2, 0);
    Mem_Free(&gDebugHeap, format);
}

void NrepFont_DrawLowestLevel(NrepFont* owner, SysFont* font, const NrepTextItem* item, u16* map, u16* chars) {
    SysCode text[20];
    s16     index     = gNoiseReport->status.selected;
    SysCode format[2] = {SYSFONT_CODE_FMT_U32, SYSFONT_CODE_STR_END};

    if (index >= 96) {
        return;
    }
    NrepRecord* record = NoiseReportData_GetRecord(index);
    SysFont_Format(text, format, (u16)(NoiseReportData_IsUnreported(index) ? 0 : record->level));
    SysFont_SetPos(font, (s16)(item->x - ((s32)SysFont_MeasureWidth(font, text) >> 1)), item->y);
    SysFont_DrawToScreen(font, text, map + 2, chars + 2, 0);
}

// Nonmatching: the local format templates are laid out in a different order
void NrepFont_DrawDefeatCount(NrepFont* owner, SysFont* font, const NrepTextItem* item, u16* map, u16* chars) {
    SysCode text[20];
    s16     index = gNoiseReport->status.selected;

    if (index >= 96) {
        return;
    }
    NrepRecord* record    = NoiseReportData_GetRecord(index);
    SysCode     format[2] = {SYSFONT_CODE_FMT_U32, SYSFONT_CODE_STR_END};
    SysFont_Format(text, format, record->count);
    SysFont_SetPos(font, (s16)(item->x - ((s32)SysFont_MeasureWidth(font, text) >> 1)), item->y);
    SysFont_DrawToScreen(font, text, map + 2, chars + 2, 0);
}

void NrepFont_DrawDescription(NrepFont* owner, SysFont* font, const NrepTextItem* item, u16* map, u16* chars) {
    s16 index = gNoiseReport->status.selected;

    if (NoiseReportData_IsUnreported(index)) {
        return;
    }
    NoiseReportData_GetRecord(index);
    SysFont_SetMsg(font, item->msgIndex + index);
    SysFont_DrawCurrentToScreen(font, map + 2, chars + 2, 0);
}

void NrepFont_DrawDropName(NrepFont* owner, SysFont* font, const NrepTextItem* item, u16* map, u16* chars, s32 slot) {
#ifdef REGION_USA
    SysCode text[40];
#else
    SysCode text[20];
#endif
    s32      index = gNoiseReport->status.selected;
    SysCode* name  = NULL;
    s32      pin;
    s32      msg;

    if (index >= 96) {
        return;
    }
    NrepRecord*                     record = NoiseReportData_GetRecord(index);
    const struct BattleEnemyParams* params = NoiseReport_GetEnemyParams(index);

    switch (slot) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 5:
        case 6:
        case 8:
        case 9:
        case 11:
        case 12:
            break;
        case 4:
            pin = (s16)params->dropItems[3];
            if ((record->dropFlags & 1) && ((pin < 304 && pin >= 0) || (pin < 1304 && pin >= 1000))) {
                if (pin >= 1000) {
                    pin -= 1000;
                }
                msg = pin + SYSMSG_PIN_NAMES_START;
            } else {
                msg = SYSMSG_NREP_UNKNOWN;
            }
            name = SysFont_GetMsgBuf(font, msg);
            break;
        case 7:
            pin = (s16)params->dropItems[2];
            if ((record->dropFlags & 2) && ((pin < 304 && pin >= 0) || (pin < 1304 && pin >= 1000))) {
                if (pin >= 1000) {
                    pin -= 1000;
                }
                msg = pin + SYSMSG_PIN_NAMES_START;
            } else {
                msg = SYSMSG_NREP_UNKNOWN;
            }
            name = SysFont_GetMsgBuf(font, msg);
            break;
        case 10:
            pin = (s16)params->dropItems[1];
            if ((record->dropFlags & 4) && ((pin < 304 && pin >= 0) || (pin < 1304 && pin >= 1000))) {
                if (pin >= 1000) {
                    pin -= 1000;
                }
                msg = pin + SYSMSG_PIN_NAMES_START;
            } else {
                msg = SYSMSG_NREP_UNKNOWN;
            }
            name = SysFont_GetMsgBuf(font, msg);
            break;
        case 13:
            pin = (s16)params->dropItems[0];
            if ((record->dropFlags & 8) && ((pin < 304 && pin >= 0) || (pin < 1304 && pin >= 1000))) {
                if (pin >= 1000) {
                    pin -= 1000;
                }
                msg = pin + SYSMSG_PIN_NAMES_START;
            } else {
                msg = SYSMSG_NREP_UNKNOWN;
            }
            name = SysFont_GetMsgBuf(font, msg);
            break;
    }
    SysFont_Format(text, name);
    SysFont_SetPos(font, (s16)(item->x - ((s32)SysFont_MeasureWidth(font, text) >> 1)), item->y);
    SysFont_DrawToScreen(font, text, map + 2, chars + 2, 0);
    Mem_Free(&gDebugHeap, name);
}

// Nonmatching: the local format templates are laid out in a different order
static void NrepFont_FormatPercent(NrepFont* owner, SysFont* font, SysCode* text, s32 percent) {
    if (percent >= 100) {
#ifdef REGION_USA
        SysCode format[5] = {SYSFONT_CODE_FMT_U32, SYSFONT_CODE_FMT_U32, SYSFONT_CODE_FMT_U32, 14, SYSFONT_CODE_STR_END};
#else
        SysCode format[5] = {SYSFONT_CODE_FMT_U32, SYSFONT_CODE_FMT_U32, SYSFONT_CODE_FMT_U32, 267, SYSFONT_CODE_STR_END};
#endif

        SysFont_Format(text, format, 1, 0, 0);
    } else if (percent >= 10) {
#ifdef REGION_USA
        SysCode format[5] = {SYSFONT_GLYPH_SPACE, SYSFONT_CODE_FMT_U32, SYSFONT_CODE_FMT_U32, 14, SYSFONT_CODE_STR_END};
#else
        SysCode format[5] = {SYSFONT_GLYPH_WIDE_SPACE, SYSFONT_CODE_FMT_U32, SYSFONT_CODE_FMT_U32, 267, SYSFONT_CODE_STR_END};
#endif

        SysFont_Format(text, format, percent / 10, percent % 10);
    } else {
#ifdef REGION_USA
        SysCode format[5] = {SYSFONT_GLYPH_SPACE, SYSFONT_GLYPH_SPACE, SYSFONT_CODE_FMT_U32, 14, SYSFONT_CODE_STR_END};
#else
        SysCode format[5] = {SYSFONT_GLYPH_WIDE_SPACE, SYSFONT_GLYPH_WIDE_SPACE, SYSFONT_CODE_FMT_U32, 267,
                             SYSFONT_CODE_STR_END};
#endif

        SysFont_Format(text, format, percent);
    }
}

static s32 NrepFont_GetDropRate(NrepFont* owner, s16 index, s32 slot) {
    s32 rate;

    if (NoiseReportData_IsUnreported(index)) {
        return 0;
    }
    const struct BattleEnemyParams* params = NoiseReport_GetEnemyParams(index);

    switch (slot) {
        case 2:
        case 3:
            rate = params->dropRates[3];
            break;
        case 5:
        case 6:
            rate = params->dropRates[2];
            break;
        case 8:
        case 9:
            rate = params->dropRates[1];
            break;
        case 11:
        case 12:
            rate = params->dropRates[0];
            break;
    }
    if (gNoiseReport->status.tab == 0) {
        rate *= gSaveData.playerStats.dropRate;
    }
    if (rate > 10000) {
        rate = 10000;
    } else if (rate < 0) {
        rate = 0;
    }
    return rate;
}

void NrepFont_DrawDropRatePercent(NrepFont* owner, SysFont* font, const NrepTextItem* item, u16* map, u16* chars, s32 slot) {
    SysCode text[20];
    s32     color;
    s16     index = gNoiseReport->status.selected;

    if (index >= 96) {
        return;
    }
    if (gNoiseReport->status.tab == 0) {
        color = item->color;
    } else {
        color = 4;
    }
    NrepFont_FormatPercent(owner, font, text, NrepFont_GetDropRate(owner, index, slot) / 100);
    SysFont_SetColor(font, (u8)color);
#ifdef REGION_USA
    SysFont_SetSpacing(font, TRUE, 1);
#endif
    SysFont_DrawToScreen(font, text, map + 2, chars + 2, 0);
}

// Nonmatching: the local format templates are laid out in a different order
void NrepFont_DrawDropRateDecimals(NrepFont* owner, SysFont* font, const NrepTextItem* item, u16* map, u16* chars, s32 slot) {
    SysCode text[20];
#ifdef REGION_USA
    SysCode format[5] = {SYSFONT_CODE_FMT_U32, SYSFONT_CODE_FMT_U32, SYSFONT_GLYPH_SPACE, 5, SYSFONT_CODE_STR_END};
#else
    SysCode format[4] = {SYSFONT_CODE_FMT_U32, SYSFONT_CODE_FMT_U32, 525, SYSFONT_CODE_STR_END};
#endif
    s32 color;
    s16 index = gNoiseReport->status.selected;

    if (index >= 96) {
        return;
    }
    if (gNoiseReport->status.tab == 0) {
        color = item->color;
    } else {
        color = 4;
    }
    s32 rate = NrepFont_GetDropRate(owner, index, slot);
    SysFont_Format(text, format, rate / 10 % 10, rate % 10);
    SysFont_SetColor(font, (u8)color);
#ifdef REGION_USA
    SysFont_SetSpacing(font, TRUE, 1);
#endif
    SysFont_DrawToScreen(font, text, map + 2, chars + 2, 0);
}
