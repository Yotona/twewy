#include "Battle/Core/BtlObsMgr.h"
#include "Display.h"
#include "Engine/Core/DMA.h"
#include "Engine/EasyTask.h"
#include "Engine/File/DatMgr.h"
#include "Engine/Math/Random.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include "FixedPoint.h"
#include "nitro/gx/gx_bgcnt.h"

#include <nitro/gx/gx_bg.h>

typedef struct BtlSandstorm {
    /* 0x00 */ Data*            data;
    /* 0x04 */ BgResource*      screen;
    /* 0x08 */ BgResource*      subScreen;
    /* 0x0C */ BgResource*      characters;
    /* 0x10 */ BgResource*      subCharacters;
    /* 0x14 */ PaletteResource* palette;
    /* 0x18 */ PaletteResource* subPalette;
    /* 0x1C */ s32              offsetX;
    /* 0x20 */ s32              offsetY;
} BtlSandstorm; // Size: 0x24

static s32 BtlSandstorm_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlSandstorm = {"Tsk_BtlSandstorm", BtlSandstorm_RunTask, sizeof(BtlSandstorm)};

static const BinIdentifier Iden_BtlFld_Noise = {3, "Apl_Fur/Grp_BtlFld_Noise.bin"};

// Nonmatching: regswap, instruction reordering
static s32 BtlSandstorm_Init(TaskPool* pool, Task* task, void* args) {
    BtlSandstorm* self = task->data;

    gBattle->flags |= BATTLE_FLAG_SANDSTORM;

    Display_InitMainBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 4, 1, 1, 0x404);
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG3].priority = 3;
    g_DisplaySettings.controls[DISPLAY_MAIN].windows |= 4;
    g_DisplaySettings.controls[DISPLAY_MAIN].layers |= LAYER_BG3;

    Display_InitSubBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_256, 4, 5, 1, 0x494);
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[DISPLAY_BG3].priority = 3;
    g_DisplaySettings.controls[DISPLAY_SUB].windows |= 4;
    g_DisplaySettings.controls[DISPLAY_SUB].layers |= LAYER_BG3;

    self->data       = DatMgr_LoadRawData(1, NULL, 0, &Iden_BtlFld_Noise);
    void* mainChar   = Data_GetPackEntryData(self->data, 1);
    void* mainScreen = Data_GetPackEntryData(self->data, 2);
    void* mainPal    = Data_GetPackEntryData(self->data, 3);
    self->characters =
        BgResMgr_AllocChar32(g_BgResourceManagers[DISPLAY_MAIN], mainChar,
                             g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG3].charBase, 992, 1024);
    self->screen  = BgResMgr_AllocScreen(g_BgResourceManagers[DISPLAY_MAIN], mainScreen,
                                         g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG3].screenBase,
                                         g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG3].screenSizeText);
    self->palette = PaletteMgr_AllocPalette(g_PaletteManagers[DISPLAY_MAIN], mainPal, 0, 15, 1);
    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_MAIN], self->palette);
    void* subChar   = Data_GetPackEntryData(self->data, 4);
    void* subScreen = Data_GetPackEntryData(self->data, 5);
    void* subPal    = Data_GetPackEntryData(self->data, 6);
    self->subCharacters =
        BgResMgr_AllocCharExtended(g_BgResourceManagers[DISPLAY_SUB], subChar,
                                   g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[DISPLAY_BG3].charBase, 480, 2048);
    self->subScreen  = BgResMgr_AllocScreen(g_BgResourceManagers[DISPLAY_SUB], subScreen,
                                            g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[DISPLAY_BG3].screenBase,
                                            g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[DISPLAY_BG3].screenSizeText);
    self->subPalette = PaletteMgr_AllocPalette(g_PaletteManagers[DISPLAY_SUB], subPal, 0, 15, 1);
    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_SUB], self->subPalette);

    DMA_Flush();
    DatMgr_ReleaseData(self->data);
    return 1;
}

static s32 BtlSandstorm_Update(TaskPool* pool, Task* task, void* args) {
    return (gBattle->flags & BATTLE_FLAG_SANDSTORM_STOPPED) == 0;
}

static s32 BtlSandstorm_Render(TaskPool* pool, Task* task, void* args) {
    BtlSandstorm* self = task->data;
    s32           dx   = RNG_Next(2049) - 1024;

    self->offsetX += I2F(dx);
    s32 dy = RNG_Next(2049) - 1024;
    self->offsetY += I2F(dy);
    Display_SetBGOffset(DISPLAY_MAIN, DISPLAY_BG3, self->offsetX, self->offsetY);
    Display_SetBGOffset(DISPLAY_SUB, DISPLAY_BG3, self->offsetX, self->offsetY);
    return 1;
}

static s32 BtlSandstorm_Release(TaskPool* pool, Task* task, void* args) {
    BtlSandstorm* self = task->data;

    BgResMgr_ReleaseScreen(g_BgResourceManagers[DISPLAY_MAIN], self->screen);
    BgResMgr_ReleaseChar(g_BgResourceManagers[DISPLAY_MAIN], self->characters);
    PaletteMgr_ReleaseResource(g_PaletteManagers[DISPLAY_MAIN], self->palette);
    BgResMgr_ReleaseScreen(g_BgResourceManagers[DISPLAY_SUB], self->subScreen);
    BgResMgr_ReleaseChar(g_BgResourceManagers[DISPLAY_SUB], self->subCharacters);
    PaletteMgr_ReleaseResource(g_PaletteManagers[DISPLAY_SUB], self->subPalette);
    gBattle->flags &= ~BATTLE_FLAG_SANDSTORM;
    return 1;
}

static s32 BtlSandstorm_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlSandstorm_Init,
        .update     = BtlSandstorm_Update,
        .render     = BtlSandstorm_Render,
        .cleanup    = BtlSandstorm_Release,
    };
    return stages.iter[stage](pool, task, args);
}
