#include "Interface/Phone/NoiseReport/NrepFont.h"
#include "Save/Savefile.h"
#include <nitro/mi/cpumem.h>

static const BinIdentifier NrepFontPage_BinIdentifierMain = {28, "Apl_Tak/Grp_Menu_fontSCR.bin"};
static const BinIdentifier NrepFontPage_BinIdentifierSub  = {28, "Apl_Tak/Grp_Menu_fontSCR.bin"};

// Upper screen: one row per noise in the list
static const NrepTextItem NrepFontPage_SummaryItems[6] = {
    { 12,  26, 8,   SYSMSG_NREP_NUMBER_FMT},
    {165,  26, 8,      SYSMSG_NREP_UNKNOWN},
    { 16, 177, 8, SYSMSG_NREP_LOWEST_LEVEL},
    { 97, 177, 8, SYSMSG_NREP_LOWEST_LEVEL},
    {142, 177, 8,     SYSMSG_NREP_DEFEATED},
    {224, 177, 8,     SYSMSG_NREP_DEFEATED},
};

static const NrepBgDesc NrepFontPage_LayerDescs[2] = {
    {&NrepFontPage_BinIdentifierMain, 0, 1, 2, 3, 0x8000, 15, 1, DISPLAY_MAIN, 1, 1},
    { &NrepFontPage_BinIdentifierSub, 0, 1, 2, 3, 0x8000, 15, 1,  DISPLAY_SUB, 1, 1},
};

// Lower screen: the selected noise's details, then the help page title and text
static const NrepTextItem NrepFontPage_DetailItems[20] = {
    { 12,   4,  8,      SYSMSG_NREP_NUMBER_FMT},
    {160,   4,  8,         SYSMSG_NREP_UNKNOWN},
#ifdef REGION_USA
    { 67,  42,  8,   SYSMSG_NREP_DROP_RATE_FMT},
    { 87,  42,  8,   SYSMSG_NREP_DROP_RATE_FMT},
#else
    {54, 42, 8, SYSMSG_NREP_DROP_RATE_FMT},  {88, 42, 8, SYSMSG_NREP_DROP_RATE_FMT},
#endif
    { 63,  55, 14,         SYSMSG_NREP_UNKNOWN},
#ifdef REGION_USA
    { 67,  68,  8,   SYSMSG_NREP_DROP_RATE_FMT},
    { 87,  68,  8,   SYSMSG_NREP_DROP_RATE_FMT},
#else
    {54, 68, 8, SYSMSG_NREP_DROP_RATE_FMT},  {88, 68, 8, SYSMSG_NREP_DROP_RATE_FMT},
#endif
    { 63,  81, 14,         SYSMSG_NREP_UNKNOWN},
#ifdef REGION_USA
    { 67,  94,  8,   SYSMSG_NREP_DROP_RATE_FMT},
    { 87,  94,  8,   SYSMSG_NREP_DROP_RATE_FMT},
#else
    {54, 94, 8, SYSMSG_NREP_DROP_RATE_FMT},  {88, 94, 8, SYSMSG_NREP_DROP_RATE_FMT},
#endif
    { 63, 107, 14,         SYSMSG_NREP_UNKNOWN},
#ifdef REGION_USA
    { 67, 120,  8,   SYSMSG_NREP_DROP_RATE_FMT},
    { 87, 120,  8,   SYSMSG_NREP_DROP_RATE_FMT},
#else
    {54, 120, 8, SYSMSG_NREP_DROP_RATE_FMT}, {88, 120, 8, SYSMSG_NREP_DROP_RATE_FMT},
#endif
    { 63, 133, 14,         SYSMSG_NREP_UNKNOWN},
    { 88, 152, 14,       SYSMSG_NREP_BEST_TIME},
    {160, 152, 14,      SYSMSG_NREP_NUMBER_FMT},
    {  8, 164, 14,     SYSMSG_NOISE_DESC_START},
    { 24,  11, 14, SYSMSG_NREPMENU_HELP_LABELS},
    { 24,  10, 14,         SYSMSG_DIVIDED_U32S},
    { 14,  27, 14,   SYSMSG_NREPMENU_HELP_TEXT},
};

static void NrepFontPage_DrawBestTime(NrepFont* owner, SysFont* font, const NrepTextItem* item, u16* map, u16* chars) {
    SysCode text[20];
#ifdef REGION_USA
    SysCode format[9] = {SYSFONT_CODE_FMT_U32, SYSFONT_CODE_FMT_U32, 7,
                         SYSFONT_CODE_FMT_U32, SYSFONT_CODE_FMT_U32, 2,
                         SYSFONT_CODE_FMT_U32, SYSFONT_CODE_FMT_U32, SYSFONT_CODE_STR_END};
#else
    SysCode format[9] = {SYSFONT_CODE_FMT_U32, SYSFONT_CODE_FMT_U32, 292,
                         SYSFONT_CODE_FMT_U32, SYSFONT_CODE_FMT_U32, 294,
                         SYSFONT_CODE_FMT_U32, SYSFONT_CODE_FMT_U32, SYSFONT_CODE_STR_END};
#endif
    s16 index = gNoiseReport->status.selected;

    if (index >= 96) {
        return;
    }
    u32 time = NoiseReportData_GetRecord(index)->bestTime;
    if (time == 0) {
        return;
    }
    u32 minutes    = time / 3600;
    u32 seconds    = time % 3600 / 60;
    u32 hundredths = time % 3600 % 60 * 100 / 60;
    if (minutes > 99) {
        seconds    = 59;
        minutes    = 99;
        hundredths = minutes;
    }
    SysFont_Format(text, format, (u16)(minutes / 10), (u16)(minutes % 10), (u16)(seconds / 10), (u16)(seconds % 10),
                   (u16)(hundredths / 10), (u16)(hundredths % 10));
    SysFont_DrawToScreen(font, text, map + 2, chars + 2, 0);
}

static void NrepFontPage_DrawHelpTitle(NrepFont* owner, SysFont* font, const NrepTextItem* item, u16* map, u16* chars) {
    SysFont_SetSpacing(font, TRUE, 0);
    SysFont_SetMsg(font, item->msgIndex + gNoiseReport->status.helpPage - 1);
    SysFont_SetHAlign(font, 1, 224);
    SysFont_DrawCurrentToScreen(font, map + 2, chars + 2, 0);
}

static void NrepFontPage_DrawHelpPageNumber(NrepFont* owner, SysFont* font, const NrepTextItem* item, u16* map, u16* chars) {
    SysCode text[30];

    SysFont_SetSpacing(font, TRUE, 0);
    SysCode* format = SysFont_GetMsgBuf(font, item->msgIndex);
    SysFont_Format(text, format, gNoiseReport->status.helpPage, 5);
    SysFont_SetHAlign(font, 2, 220);
    SysFont_DrawToScreen(font, text, map + 2, chars + 2, 0);
    Mem_Free(&gDebugHeap, format);
}

static void NrepFontPage_DrawHelpText(NrepFont* owner, SysFont* font, const NrepTextItem* item, u16* map, u16* chars) {
    SysFont_SetSpacing(font, TRUE, 0);
    SysFont_SetMsg(font, item->msgIndex + gNoiseReport->status.helpPage - 1);
    SysFont_SetHAlign(font, 1, 224);
    SysFont_DrawCurrentToScreen(font, map + 2, chars + 2, 0);
}

static BOOL NrepFontPage_CheckSelectionChanged(NrepFont* nrepFont) {
    if (nrepFont->shownIndex != gNoiseReport->status.selected) {
        nrepFont->shownIndex = gNoiseReport->status.selected;
        return TRUE;
    }
    return FALSE;
}

static BOOL NrepFontPage_CheckViewChanged(NrepFont* nrepFont) {
    if (nrepFont->shownTab != gNoiseReport->status.tab || nrepFont->shownHelpPage != gNoiseReport->status.helpPage ||
        nrepFont->shownHelpOpen != gNoiseReport->status.helpOpen)
    {
        nrepFont->shownTab      = gNoiseReport->status.tab;
        nrepFont->shownHelpPage = gNoiseReport->status.helpPage;
        nrepFont->shownHelpOpen = gNoiseReport->status.helpOpen;
        return TRUE;
    }
    return FALSE;
}

static void NrepFontPage_ReloadLayer(NrepFont* nrepFont, s32 engine) {
    NrepBgLayer*      layer = &nrepFont->layers[engine];
    const NrepBgDesc* desc  = &NrepFontPage_LayerDescs[engine];
    if (layer->data != NULL) {
        NoiseReport_ReleaseBgLayer(layer);
        nrepFont->chars[engine] = nrepFont->maps[engine] = NULL;
    }
    layer->engine   = desc->engine;
    layer->layer    = desc->layer;
    layer->priority = desc->priority;
    layer->hOffset = layer->vOffset = 0;
    layer->visible                  = TRUE;
    NoiseReport_LoadBgLayer(layer, desc);
    nrepFont->maps[engine]  = Data_GetPackEntryData(layer->data, NrepFontPage_LayerDescs[engine].screenIndex);
    nrepFont->chars[engine] = Data_GetPackEntryData(nrepFont->layers[engine].data, NrepFontPage_LayerDescs[engine].charIndex);
}

static void NrepFontPage_DrawDetails(NrepFont* nrepFont) {
    s32 i;
    s32 index = gNoiseReport->status.selected;

    NrepFontPage_ReloadLayer(nrepFont, DISPLAY_SUB);
    if (gNoiseReport->status.helpOpen != 0) {
        NrepFontPage_DrawHelpTitle(nrepFont, &nrepFont->details[17], &NrepFontPage_DetailItems[17], nrepFont->maps[1],
                                   nrepFont->chars[1]);
        NrepFontPage_DrawHelpPageNumber(nrepFont, &nrepFont->details[18], &NrepFontPage_DetailItems[18], nrepFont->maps[1],
                                        nrepFont->chars[1]);
        NrepFontPage_DrawHelpText(nrepFont, &nrepFont->details[19], &NrepFontPage_DetailItems[19], nrepFont->maps[1],
                                  nrepFont->chars[1]);
        return;
    }
    if (index >= 96) {
        return;
    }
    for (i = 0; i < 20; i++) {
        SysFont*            font = &nrepFont->details[i];
        const NrepTextItem* item = &NrepFontPage_DetailItems[i];

        switch (i) {
            case 0:
                NrepFont_DrawNoiseNumber(nrepFont, font, item, nrepFont->maps[1], nrepFont->chars[1]);
                break;
            case 1:
                NrepFont_DrawNoiseName(nrepFont, font, item, nrepFont->maps[1], nrepFont->chars[1]);
                break;
            case 2:
            case 5:
            case 8:
            case 11:
                NrepFont_DrawDropRatePercent(nrepFont, font, item, nrepFont->maps[1], nrepFont->chars[1], i);
                break;
            case 3:
            case 6:
            case 9:
            case 12:
                NrepFont_DrawDropRateDecimals(nrepFont, font, item, nrepFont->maps[1], nrepFont->chars[1], i);
                break;
            case 4:
            case 7:
            case 10:
            case 13:
                NrepFont_DrawDropName(nrepFont, font, item, nrepFont->maps[1], nrepFont->chars[1], i);
                break;
            case 14:
                if (NoiseReportData_GetRecord(index)->bestTime != 0) {
                    NrepFont_DrawMessage(nrepFont, font, item, nrepFont->maps[1], nrepFont->chars[1]);
                }
                break;
            case 15:
                NrepFontPage_DrawBestTime(nrepFont, font, item, nrepFont->maps[1], nrepFont->chars[1]);
                break;
            case 16:
                NrepFont_DrawDescription(nrepFont, font, item, nrepFont->maps[1], nrepFont->chars[1]);
                break;
            case 17:
            case 18:
            case 19:
                break;
            default:
                NrepFont_DrawMessage(nrepFont, font, item, nrepFont->maps[1], nrepFont->chars[1]);
                break;
        }
    }
}

static void NrepFontPage_DrawSummary(NrepFont* nrepFont) {
    s16 index = gNoiseReport->status.selected;

    NrepFontPage_ReloadLayer(nrepFont, DISPLAY_MAIN);
    if (index >= 96) {
        return;
    }
    for (s32 i = 0; i < 6; i++) {
        SysFont*            font = &nrepFont->summary[i];
        const NrepTextItem* item = &NrepFontPage_SummaryItems[i];

        switch (i) {
            case 0:
                NrepFont_DrawNoiseNumber(nrepFont, font, item, nrepFont->maps[0], nrepFont->chars[0]);
                break;
            case 1:
                NrepFont_DrawNoiseName(nrepFont, font, item, nrepFont->maps[0], nrepFont->chars[0]);
                break;
            case 3:
                NrepFont_DrawLowestLevel(nrepFont, font, item, nrepFont->maps[0], nrepFont->chars[0]);
                break;
            case 5:
                NrepFont_DrawDefeatCount(nrepFont, font, item, nrepFont->maps[0], nrepFont->chars[0]);
                break;
            default:
                NrepFont_DrawMessage(nrepFont, font, item, nrepFont->maps[0], nrepFont->chars[0]);
                break;
        }
    }
}

static s32 NrepFontPage_Init(NrepFont* nrepFont, void* args) {
    s32 i;

    MI_CpuSet(nrepFont, 0, sizeof(NrepFont));
    for (i = 0; i < 6; i++) {
        SysFont_Init(&nrepFont->summary[i]);
        SysFont_SetColor(&nrepFont->summary[i], NrepFontPage_SummaryItems[i].color);
        SysFont_SetPos(&nrepFont->summary[i], NrepFontPage_SummaryItems[i].x, NrepFontPage_SummaryItems[i].y);
#ifdef REGION_USA
        SysFont_SetSpacing(&nrepFont->summary[i], TRUE, 0);
#else
        SysFont_SetSpacing(&nrepFont->summary[i], FALSE, 0);
#endif
    }
    for (i = 0; i < 20; i++) {
        SysFont_Init(&nrepFont->details[i]);
        SysFont_SetColor(&nrepFont->details[i], NrepFontPage_DetailItems[i].color);
        SysFont_SetPos(&nrepFont->details[i], NrepFontPage_DetailItems[i].x, NrepFontPage_DetailItems[i].y);
#ifdef REGION_USA
        SysFont_SetSpacing(&nrepFont->details[i], TRUE, 0);
#else
        SysFont_SetSpacing(&nrepFont->details[i], FALSE, 0);
#endif
    }
    NrepFontPage_DrawDetails(nrepFont);
    NrepFontPage_DrawSummary(nrepFont);
    NrepFontPage_CheckSelectionChanged(nrepFont);
    NrepFontPage_CheckViewChanged(nrepFont);
    return 1;
}

static s32 NrepFontPage_Update(NrepFont* nrepFont) {
    if (NrepFontPage_CheckSelectionChanged(nrepFont)) {
        NrepFontPage_DrawDetails(nrepFont);
        NrepFontPage_DrawSummary(nrepFont);
    } else if (NrepFontPage_CheckViewChanged(nrepFont)) {
        NrepFontPage_DrawDetails(nrepFont);
    }
    return 1;
}

static s32 NrepFontPage_Render(NrepFont* nrepFont) {
    return 1;
}

static s32 NrepFontPage_Destroy(NrepFont* nrepFont) {
    s32 i;

    for (i = 0; i < 20; i++) {
        SysFont_Destroy(&nrepFont->details[i]);
    }
    for (i = 0; i < 6; i++) {
        SysFont_Destroy(&nrepFont->summary[i]);
    }
    for (i = 0; i < 2; i++) {
        NoiseReport_ReleaseBgLayer(&nrepFont->layers[i]);
    }
    return 1;
}

s32 NrepFontPage_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    NrepFont* nrepFont = task->data;

    switch (stage) {
        case 0:
            return NrepFontPage_Init(nrepFont, args);
        case 1:
            return NrepFontPage_Update(nrepFont);
        case 2:
            return NrepFontPage_Render(nrepFont);
        case 3:
            return NrepFontPage_Destroy(nrepFont);
        default:
            return 0;
    }
}
