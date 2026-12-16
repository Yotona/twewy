#include "Interface/Phone/NoiseReport.h"
#include "Battle/Enemy/BtlEnmParam.h"
#include "Display.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/IO/Input.h"
#include "Engine/Overlay/OverlayManager.h"
#include "Engine/Sound/CriSndMgr.h"
#include "Engine/Sound/SndMgr.h"
#include "Save/Savefile.h"
#include <nitro/mi/cpumem.h>

/// Maps noise report indices to BtlEnmParam_Table groups.
typedef struct {
    /* 0x0 */ s32 index; // first report index of the group
    /* 0x4 */ s32 group;
} NrepGroupRange;        // Size: 0x8

#pragma explicit_zero_data on
NoiseReport* gNoiseReport = NULL;
#pragma explicit_zero_data off

NoiseReportStatus* gNoiseReportRequest;

static const NrepGroupRange NoiseReport_Group17Overrides[13] = {
    {66, 17},
    {67, 18},
    {66, 19},
    {66, 20},
    {68, 21},
    {69, 23},
    {69, 22},
    {70, 24},
    {71, 25},
    {72, 26},
    {73, 27},
    {74, 28},
    {75, 29},
};

static const NrepGroupRange NoiseReport_EnemyGroupStarts[39] = {
    { 0,  1},
    { 9,  0},
    {11,  2},
    {14,  3},
    {17,  4},
    {19,  8},
    {23, 14},
    {25, 13},
    {28, 12},
    {32,  9},
    {38, 16},
    {41, 15},
    {44,  6},
    {48, 10},
    {52, 31},
    {57,  7},
    {60,  5},
    {63, 11},
    {66, 17},
    {76, 30},
    {77, 30},
    {78, 30},
    {79, 53},
    {80, 57},
    {81, 57},
    {82, 55},
    {83, 55},
    {84, 43},
    {85, 44},
    {86, 54},
    {87, 33},
    {88, 33},
    {89, 34},
    {90, 48},
    {91, 45},
    {92, 35},
    {93, 49},
    {94, 51},
    {95, 47},
};

static void NoiseReport_GetEnemyTableIndex(s16 index, s32* group, s16* variant);

const BattleEnemyParams* NoiseReport_GetEnemyParams(s16 index) {
    s32 group;
    s16 variant;

    if (index >= 96) {
        return NULL;
    }
    NoiseReport_GetEnemyTableIndex(index, &group, &variant);
    return BtlEnmParam_Table[group][variant];
}

static void NoiseReport_GetEnemyTableIndex(s16 index, s32* group, s16* variant) {
    *group   = 0;
    *variant = 0;
    for (s32 i = 38; i >= 0; i--) {
        if (index >= NoiseReport_EnemyGroupStarts[i].index) {
            *group   = NoiseReport_EnemyGroupStarts[i].group;
            *variant = index - NoiseReport_EnemyGroupStarts[i].index;
            switch (*group) {
                case 1:
                    switch (*variant) {
                        case 5:
                            *variant = 6;
                            return;
                        case 6:
                            *variant = 7;
                            return;
                        case 7:
                            *variant = 8;
                            return;
                        case 8:
                            *variant = 5;
                            return;
                    }
                    break;
                case 6:
                    if (*variant == 2) {
                        *variant = 3;
                        return;
                    }
                    if (*variant == 3) {
                        *variant = 2;
                    }
                    return;
                case 8:
                    if (*variant == 3) {
                        *variant = 4;
                    }
                    return;
                case 9:
                    if (*variant == 4) {
                        *variant = 5;
                        return;
                    }
                    if (*variant == 5) {
                        *variant = 4;
                    }
                    return;
                case 10:
                    if (*variant == 2) {
                        *variant = 3;
                        return;
                    }
                    if (*variant == 3) {
                        *variant = 2;
                    }
                    return;
                case 11:
                    if (*variant == 1) {
                        *variant = 2;
                        return;
                    }
                    if (*variant == 2) {
                        *variant = 1;
                    }
                    return;
                case 12:
                    if (*variant == 2) {
                        *variant = 1;
                        return;
                    }
                    if (*variant == 1) {
                        *variant = 2;
                    }
                    return;
                case 17:
                    for (s32 j = 0; j < 13; j++) {
                        if (index == NoiseReport_Group17Overrides[j].index) {
                            *group   = NoiseReport_Group17Overrides[j].group;
                            *variant = 0;
                            break;
                        }
                    }
                    switch (*group) {
                        case 17:
                            *variant = 1;
                            return;
                        case 18:
                            *variant = 1;
                            return;
                        case 21:
#ifdef REGION_USA
                            *variant = 5;
#else
                            *variant = 3;
#endif
                            return;
                        case 23:
                            *variant = 0;
                            return;
                        case 24:
                            *variant = 1;
                            return;
                        case 25:
                            *variant = 0;
                            return;
                        case 26:
                            *variant = 1;
                            return;
                        case 27:
                            *variant = 1;
                            return;
                        case 28:
                            *variant = 0;
                            return;
                        case 29:
                            *variant = 0;
                            return;
                    }
                    break;
                case 33:
                    *variant = index - 87;
                    break;
                case 30:
                    *variant = index - 76;
                    return;
                case 53:
                    *variant = 0;
                    return;
                case 57:
                    *variant = (index == 81) ? 2 : 0;
                    return;
                case 55:
                    *variant = (index == 83) ? 2 : 0;
                    return;
                case 44:
                    *variant = 1;
                    return;
                case 43:
                case 54:
                    *variant = 0;
                    return;
                case 34:
                case 35:
                case 48:
                case 49:
                case 51:
                    *variant = 0;
                    break;
            }
            return;
        }
    }
}

static void NoiseReport_LoadBgScreen(NrepBgLayer* layer, const NrepBgDesc* desc);
static void NoiseReport_LoadBgChar(NrepBgLayer* layer, const NrepBgDesc* desc);
static void NoiseReport_LoadBgPalette(NrepBgLayer* layer, const NrepBgDesc* desc);

void NoiseReport_LoadBgLayer(NrepBgLayer* layer, const NrepBgDesc* desc) {
    NoiseReport_LoadBgScreen(layer, desc);
    NoiseReport_LoadBgChar(layer, desc);
    NoiseReport_LoadBgPalette(layer, desc);
}

// Nonmatching: register allocation in the screen-base address
static void NoiseReport_LoadBgScreen(NrepBgLayer* layer, const NrepBgDesc* desc) {
    if (layer->data == NULL) {
        if (desc->packIndex <= 0) {
            layer->data = DatMgr_LoadRawData(1, NULL, 0, desc->binIden);
        } else {
            layer->data = DatMgr_LoadPackEntry(1, NULL, 0, desc->binIden, desc->packIndex, 0);
        }
    }
    void* screenMap = Data_GetPackEntryData(layer->data, desc->screenIndex);
    if (layer->screenResource == NULL) {
        layer->screenResource =
            BgResMgr_AllocScreen(g_BgResourceManagers[layer->engine], screenMap,
                                 g_DisplaySettings.engineState[layer->engine].bgSettings[layer->layer].screenBase,
                                 g_DisplaySettings.engineState[layer->engine].bgSettings[layer->layer].screenSizeText);
    }
}

// Nonmatching: scheduling of the char-base and size loads
static void NoiseReport_LoadBgChar(NrepBgLayer* layer, const NrepBgDesc* desc) {
    if (layer->data == NULL) {
        if (desc->packIndex <= 0) {
            layer->data = DatMgr_LoadRawData(1, NULL, 0, desc->binIden);
        } else {
            layer->data = DatMgr_LoadPackEntry(1, NULL, 0, desc->binIden, desc->packIndex, 0);
        }
    }
    void* charData = Data_GetPackEntryData(layer->data, desc->charIndex);
    if (layer->charResource == NULL) {
        s32 charBase        = g_DisplaySettings.engineState[layer->engine].bgSettings[layer->layer].charBase;
        layer->charResource = BgResMgr_AllocChar32(g_BgResourceManagers[layer->engine], charData, charBase, 0, desc->charSize);
    }
}

// Nonmatching: scheduling of the engine reload before PaletteMgr_Flush
static void NoiseReport_LoadBgPalette(NrepBgLayer* layer, const NrepBgDesc* desc) {
    if (layer->data == NULL) {
        if (desc->packIndex <= 0) {
            layer->data = DatMgr_LoadRawData(1, NULL, 0, desc->binIden);
        } else {
            layer->data = DatMgr_LoadPackEntry(1, NULL, 0, desc->binIden, desc->packIndex, 0);
        }
    }
    void* paletteData = Data_GetPackEntryData(layer->data, desc->paletteIndex);
    if (layer->paletteResource == NULL) {
        layer->paletteResource =
            PaletteMgr_AllocPaletteNoProto(g_PaletteManagers[layer->engine], paletteData, 0, desc->palStart, desc->palCount);
        PaletteMgr_Flush(g_PaletteManagers[layer->engine], layer->paletteResource);
    }
}

static u32 NoiseReport_GetBlendLayerMask(s32 layer);
static u32 NoiseReport_GetDisplayLayerMask(s32 layer);

// Nonmatching: register allocation of the layer-control pointer
void NoiseReport_ApplyBgLayer(NrepBgLayer* layer) {
    Display_SetBGOffset(layer->engine, layer->layer, layer->hOffset, layer->vOffset);

    if (layer->visible) {
        s32                     mask     = NoiseReport_GetDisplayLayerMask(layer->layer);
        DisplayControlSettings* controls = &g_DisplaySettings.controls[layer->engine];
        if (mask < 0) {
            controls->layers = 0x1F;
        } else {
            controls->layers |= mask;
        }
    } else {
        s32                     mask     = NoiseReport_GetDisplayLayerMask(layer->layer);
        DisplayControlSettings* controls = &g_DisplaySettings.controls[layer->engine];
        if (mask < 0) {
            controls->layers = 0;
        } else {
            controls->layers &= ~mask;
        }
    }
    g_DisplaySettings.engineState[layer->engine].bgSettings[layer->layer].priority = layer->priority;

    if (layer->blendLayer1 != 0) {
        g_DisplaySettings.engineState[layer->engine].blendMode = 1;
        Display_SetBlendLayers(layer->engine, NoiseReport_GetBlendLayerMask(layer->layer), layer->blendLayer1);
        Display_SetBlendCoeffs(layer->engine, layer->blendCoeff0, layer->blendCoeff1);
    }
}

void NoiseReport_ReleaseBgLayer(NrepBgLayer* layer) {
    if (layer->paletteResource != NULL) {
        PaletteMgr_ReleaseResource(g_PaletteManagers[layer->engine], layer->paletteResource);
        layer->paletteResource = NULL;
    }
    if (layer->screenResource != NULL) {
        BgResMgr_ReleaseScreen(g_BgResourceManagers[layer->engine], layer->screenResource);
        layer->screenResource = NULL;
    }
    if (layer->charResource != NULL) {
        BgResMgr_ReleaseChar(g_BgResourceManagers[layer->engine], layer->charResource);
        layer->charResource = NULL;
    }
    if (layer->data != NULL) {
        DatMgr_ReleaseData(layer->data);
        layer->data = NULL;
    }
}

static u32 NoiseReport_GetBlendLayerMask(s32 layer) {
    switch (layer) {
        case 0:
            return LAYER_BG0;
        case 1:
            return LAYER_BG1;
        case 2:
            return LAYER_BG2;
        case 3:
            return LAYER_BG3;
        default:
            return 0;
    }
}

static u32 NoiseReport_GetDisplayLayerMask(s32 layer) {
    switch (layer) {
        case 0:
            return LAYER_BG0;
        case 1:
            return LAYER_BG1;
        case 2:
            return LAYER_BG2;
        case 3:
            return LAYER_BG3;
        default:
            return 0;
    }
}

void NoiseReport_Init(TaskPool* pool, NoiseReport* report) {
    MI_CpuSet(report, 0, sizeof(NoiseReport));
    gNoiseReport        = report;
    gNoiseReportRequest = &report->request;
    OvlMgr_LoadOverlay(3, (u32)&OVERLAY_3_ID);
    OvlMgr_LoadOverlay(4, (u32)&OVERLAY_31_ID);
    NoiseReportData_LoadRecords(report);
    report->pool     = pool;
    report->dataSlot = DatMgr_AllocateSlot();
    NrepIcon_CreateTask();
    NrepBG_CreateTask();
    NrepInterU_CreateTask();
    NrepInterD_CreateTask();
    if (NoiseReportData_IsHelpSeen() == FALSE) {
        report->inputDelay = 30;
    }
    gNoiseReportRequest->helpPage = 1;
    report->status.helpPage       = 1;
    CriSndMgr_PlayFile(gSaveData.bgmFile);
}

BOOL NoiseReport_Update(TaskPool* pool, NoiseReport* report) {
    TouchCoord touch;

    if (EasyFade_IsFading()) {
        report->pressedButtons = 0;
        report->currButtons    = 0;
        report->touchPressed   = FALSE;
        report->touch.x        = 0;
        report->touch.y        = 0;
    } else if (report->inputDelay > 0) {
        report->pressedButtons = 0;
        report->currButtons    = 0;
        report->touchPressed   = FALSE;
        report->touch.x        = 0;
        report->touch.y        = 0;
        report->inputDelay--;
        if (report->inputDelay <= 0 && NoiseReportData_IsHelpSeen() == FALSE) {
            gNoiseReportRequest->helpOpen = 1;
            gNoiseReportRequest->helpPage = 1;
            report->status.helpPage       = 1;
            SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_EXECUTE);
        }
    } else {
        report->pressedButtons = InputStatus.buttonState.pressedButtons;
        report->currButtons    = InputStatus.buttonState.currButtons;
        report->touchPressed   = TouchInput_WasTouchPressed();
        TouchInput_GetCoord(&touch);
        report->touch = touch;
    }
    report->status.exitRequested = gNoiseReportRequest->exitRequested;
    report->status.helpOpen      = gNoiseReportRequest->helpOpen;
    report->status.helpPage      = gNoiseReportRequest->helpPage;
    report->status.tab           = gNoiseReportRequest->tab;
    report->status.page          = gNoiseReportRequest->page;
    report->status.selected      = gNoiseReportRequest->selected;
    return report->status.exitRequested != 0;
}

void NoiseReport_Destroy(TaskPool* pool, NoiseReport* report) {
    CriSndMgr_Stop(ADX_TITLE);
    DatMgr_ClearSlot(report->dataSlot);
    OvlMgr_UnloadOverlay(4);
    OvlMgr_UnloadOverlay(3);
}
