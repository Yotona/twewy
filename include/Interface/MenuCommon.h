#ifndef INTERFACE_MENUCOMMON_H
#define INTERFACE_MENUCOMMON_H

#include "Display.h"
#include "Engine/Core/Memory.h"
#include "Engine/EasyTask.h"
#include "Engine/File/DatMgr.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/ResourceMgr.h"

typedef struct Point {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
} Point; // Size: 0x4

typedef struct {
    /* 0x00 */ Data*            data;
    /* 0x04 */ BgResource*      screenResource;
    /* 0x08 */ BgResource*      charResource;
    /* 0x0C */ PaletteResource* paletteResource;
    /* 0x10 */ u16*             charData;
    /* 0x14 */ u16*             screenMap;
    /* 0x18 */ u8*              paletteData;
} MenuBgResource; // Size: 0x1C

typedef struct {
    /* 0x00000 */ ResourceManager  resMgr;
    /* 0x11580 */ ResourceManager* prevResMgr;
    /* 0x11584 */ s32              spareDataType;
    /* 0x11588 */ s32              dataType;
    /* 0x1158C */ Heap             heap;
    /* 0x11598 */ u8               heapBuffer[0x10000];
    /* 0x21598 */ TaskPool         taskPool;
} MenuStateBase; // Size: 0x21618

/**
 * @brief Upload a menu BG's loaded char data, screen map and palette to one engine.
 *
 * Expects @p res->charData, @p res->screenMap and @p res->paletteData to be set.
 *
 * @param res Resource whose charResource, screenResource and paletteResource are filled in.
 * @param engine Display engine to upload to (DISPLAY_MAIN or DISPLAY_SUB).
 * @param layer BG layer (0-3) whose char and screen bases receive the data.
 * @param palStart First palette slot to fill.
 * @param palCount Number of 16-colour palettes to upload.
 */
static inline void MenuBg_AllocResources(MenuBgResource* res, DisplayEngine engine, s32 layer, s32 palStart, u32 palCount) {
    // Size from the data header; uncompressed data also counts the 4-byte header
    u32 charSize = (*(u32*)res->charData & ~0xFF) >> 8;
    if ((*(u8*)res->charData & 0xF0) == 0) {
        charSize -= 4;
    }
    res->charResource    = BgResMgr_AllocChar32(g_BgResourceManagers[engine], res->charData,
                                                g_DisplaySettings.engineState[engine].bgSettings[layer].charBase, 0, charSize);
    res->screenResource  = BgResMgr_AllocScreen(g_BgResourceManagers[engine], res->screenMap,
                                                g_DisplaySettings.engineState[engine].bgSettings[layer].screenBase,
                                                g_DisplaySettings.engineState[engine].bgSettings[layer].screenSizeText);
    res->paletteResource = PaletteMgr_AllocPaletteNoProto(g_PaletteManagers[engine], res->paletteData, 0, palStart, palCount);
    PaletteMgr_Flush(g_PaletteManagers[engine], res->paletteResource);
}

/**
 * @brief Upload a menu BG's screen map to one engine.
 *
 * @param res Resource whose screenMap is uploaded and whose screenResource is filled in.
 * @param engine Display engine to upload to (DISPLAY_MAIN or DISPLAY_SUB).
 * @param layer BG layer (0-3) whose screen base receives the map.
 */
static inline void MenuBg_AllocScreen(MenuBgResource* res, DisplayEngine engine, s32 layer) {
    res->screenResource = BgResMgr_AllocScreen(g_BgResourceManagers[engine], res->screenMap,
                                               g_DisplaySettings.engineState[engine].bgSettings[layer].screenBase,
                                               g_DisplaySettings.engineState[engine].bgSettings[layer].screenSizeText);
}

/**
 * @brief Free a menu BG's char, screen and palette resources on one engine.
 *
 * @param res Resource to release; its loaded data is left alone.
 * @param engine Display engine the resources were uploaded to (DISPLAY_MAIN or DISPLAY_SUB).
 */
static inline void MenuBg_ReleaseResources(MenuBgResource* res, DisplayEngine engine) {
    BgResMgr_ReleaseChar(g_BgResourceManagers[engine], res->charResource);
    BgResMgr_ReleaseScreen(g_BgResourceManagers[engine], res->screenResource);
    PaletteMgr_ReleaseResource(g_PaletteManagers[engine], res->paletteResource);
}

#endif // INTERFACE_MENUCOMMON_H
