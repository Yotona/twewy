#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Tasks/BtlCutIn.h"
#include "Display.h"
#include "Engine/Color.h"
#include "Engine/EasyTask.h"
#include "Engine/File/DatMgr.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/ScreenMapper.h"
#include "FixedPoint.h"
#include "SpriteMgr.h"
#include <nitro/gx/gx_bg.h>
#include <nitro/mi/cpumem.h>
#include <nitro/reg.h>

typedef struct BtlCutIn02 BtlCutIn02;
typedef s32 (*BtlCutIn02Step)(BtlCutIn02*);

typedef struct BtlCutIn02Point {
    u16 x, y;
} BtlCutIn02Point;

typedef struct BtlCutIn02Path {
    u32             size;
    BtlCutIn02Point points[];
} BtlCutIn02Path;

typedef struct BtlCutIn02Screen {
    ScreenMapEntry map;
    void*          tiles[6];
} BtlCutIn02Screen;

typedef struct BtlCutIn02Scene {
    /* 0x00 */ Data*                 pack;
    /* 0x04 */ const BtlCutIn02Path* path;
    /* 0x08 */ PaletteResource*      palettes[2]; // sub, main
    /* 0x10 */ BgResource*           characters[2];
    /* 0x18 */ BtlCutIn02Screen      screens[2];  // sub, main
    /* 0x98 */ u32                   reserved98[27];
} BtlCutIn02Scene;

struct BtlCutIn02 {
    /* 0x000 */ const BtlCutIn02Step* program;
    /* 0x004 */ u32                   reserved004;
    /* 0x008 */ s32                   active;
    /* 0x00C */ BtlCutIn02Scene       scenes[2];
    /* 0x214 */ u16                   kind;
    /* 0x216 */ u16                   elapsed;
    /* 0x218 */ Data*                 overlayPack;
    /* 0x21C */ u32                   reserved21C[2];
    /* 0x224 */ PaletteResource*      overlayPalettes[2]; // main, sub
    /* 0x22C */ void*                 overlayMainTiles[4];
    /* 0x23C */ void*                 overlaySubTiles[4];
    /* 0x24C */ ScreenMapEntry        overlaySubMap;
    /* 0x274 */ ScreenMapEntry        overlayMainMap;
    /* 0x29C */ s32                   overlaySubOffset;
    /* 0x2A0 */ s32                   overlayMainOffset;
    /* 0x2A4 */ s32                   firstX;
    /* 0x2A8 */ s32                   firstY;
    /* 0x2AC */ s32                   secondX;
    /* 0x2B0 */ s32                   secondY;
    /* 0x2B4 */ u32                   reserved2B4;
    /* 0x2B8 */ s16                   timer;
    /* 0x2BA */ s16                   programIndex;
    /* 0x2BC */ u16                   pathIndex;
    /* 0x2BE */ u16                   phase;
    /* 0x2C0 */ u16                   reserved2C0;
    /* 0x2C2 */ u16                   subPhase;
    /* 0x2C4 */ u16                   subDelay;
    /* 0x2C6 */ u8                    reserved2C6[14];
    /* 0x2D4 */ s16                   subTimer;
    /* 0x2D6 */ s16                   subState;
    /* 0x2D8 */ s16                   subActive;
    /* 0x2DA */ u16                   reserved2DA;
};

typedef struct BtlCutIn02Resources {
    u16 pack, palette, characters, tileEntries[5];
    u16 reserved[24];
} BtlCutIn02Resources;

static const BattleCutInPalettes BtlCutIn02_OverlayPalettes;
static const BtlCutIn02Resources BtlCutIn02_SceneResources[4];
static BtlCutIn02Step            BtlCutIn02_Program[15];

static void BtlCutIn02_NextStep(BtlCutIn02* self) {
    self->programIndex++;
    self->subTimer  = 0;
    self->subState  = 0;
    self->subActive = 0;
}

static void BtlCutIn02_SetProgram(BtlCutIn02* self, const BtlCutIn02Step* program) {
    self->program = program;
}

// Nonmatching: extra field reloads
static void BtlCutIn02_ApplyOffsets(BtlCutIn02* self) {
    ScreenMapEntry* map = &self->scenes[0].screens[0].map;

    Display_SetBGOffset(map->engineId, map->bgLayer, self->firstX, self->firstY);
    map = &self->scenes[0].screens[1].map;
    Display_SetBGOffset(map->engineId, map->bgLayer, self->firstX, self->firstY + I2F(288));
    map = &self->scenes[1].screens[0].map;
    Display_SetBGOffset(map->engineId, map->bgLayer, self->secondX, self->secondY);
    map = &self->scenes[1].screens[1].map;
    Display_SetBGOffset(map->engineId, map->bgLayer, self->secondX, self->secondY + I2F(288));
    map = &self->overlaySubMap;
    Display_SetBGOffset(map->engineId, map->bgLayer, self->overlaySubOffset, self->overlaySubOffset);
    map = &self->overlayMainMap;
    Display_SetBGOffset(map->engineId, map->bgLayer, self->overlayMainOffset, self->overlayMainOffset);
}

static s32 BtlCutIn02_StepFinish(BtlCutIn02* self) {
    EasyFade_FadeBothDisplays(0, 16, FX32_ONE);
    return 1;
}

// Nonmatching: store order
static s32 BtlCutIn02_StepInitDisplay(BtlCutIn02* self) {
    g_DisplaySettings.controls[0].windows |= 4;
    g_DisplaySettings.engineState[0].windowObj            = 8;
    g_DisplaySettings.engineState[0].windowObjEffects     = 0;
    g_DisplaySettings.engineState[0].windowOutside        = 0x1F;
    g_DisplaySettings.engineState[0].windowOutsideEffects = 0;
    g_DisplaySettings.controls[1].windows |= 4;
    g_DisplaySettings.engineState[1].windowObj            = 8;
    g_DisplaySettings.engineState[1].windowObjEffects     = 0;
    g_DisplaySettings.engineState[1].windowOutside        = 0x1F;
    g_DisplaySettings.engineState[1].windowOutsideEffects = 0;
    g_DisplaySettings.engineState[0].blendMode            = 1;
    Display_SetBlendLayers(0, 0, 0x21);
    g_DisplaySettings.engineState[1].blendMode = 1;
    Display_SetBlendLayers(1, 0, 0x21);
    Display_InitSubBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 0, 1, 0, 0x4004);
    Display_InitSubBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 2, 3, 1, 0x420C);
    Display_InitSubBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 4, 1, 1, 0x4404);
    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 0, 1, 0, 0x4004);
    Display_InitMainBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 2, 3, 1, 0x420C);
    Display_InitMainBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 4, 1, 1, 0x4404);
    g_DisplaySettings.engineState[0].bgSettings[0].priority = 0;
    g_DisplaySettings.engineState[0].bgSettings[1].priority = 1;
    g_DisplaySettings.engineState[0].bgSettings[2].priority = 2;
    g_DisplaySettings.engineState[0].bgSettings[3].priority = 3;
    g_DisplaySettings.engineState[1].bgSettings[0].priority = 0;
    g_DisplaySettings.engineState[1].bgSettings[1].priority = 1;
    g_DisplaySettings.engineState[1].bgSettings[2].priority = 2;
    g_DisplaySettings.engineState[1].bgSettings[3].priority = 3;
    Display_SetMainLayers(0x1E);
    Display_SetSubLayers(0x1E);
    Display_Commit();
    BtlCutIn02_NextStep(self);
    return 0;
}

static s32 BtlCutIn02_StepNop(BtlCutIn02* self) {
    BtlCutIn02_NextStep(self);
    return 2;
}

static s32 BtlCutIn02_StepRelease(BtlCutIn02* self) {
    PaletteMgr_ReleaseResource(g_PaletteManagers[0], self->scenes[0].palettes[1]);
    PaletteMgr_ReleaseResource(g_PaletteManagers[1], self->scenes[0].palettes[0]);
    PaletteMgr_ReleaseResource(g_PaletteManagers[0], self->scenes[1].palettes[1]);
    PaletteMgr_ReleaseResource(g_PaletteManagers[1], self->scenes[1].palettes[0]);
    PaletteMgr_ReleaseResource(g_PaletteManagers[0], self->overlayPalettes[0]);
    PaletteMgr_ReleaseResource(g_PaletteManagers[1], self->overlayPalettes[1]);
    BgResMgr_ReleaseChar(g_BgResourceManagers[0], self->scenes[0].characters[1]);
    BgResMgr_ReleaseChar(g_BgResourceManagers[1], self->scenes[0].characters[0]);
    BgResMgr_ReleaseChar(g_BgResourceManagers[0], self->scenes[1].characters[1]);
    BgResMgr_ReleaseChar(g_BgResourceManagers[1], self->scenes[1].characters[0]);
    ScreenMapper_UnbindLayer(0, 1);
    ScreenMapper_UnbindLayer(0, 2);
    ScreenMapper_UnbindLayer(0, 3);
    ScreenMapper_UnbindLayer(1, 1);
    ScreenMapper_UnbindLayer(1, 2);
    ScreenMapper_UnbindLayer(1, 3);
    DatMgr_ReleaseData(self->overlayPack);
    DatMgr_ReleaseData(self->scenes[1].pack);
    DatMgr_ReleaseData(self->scenes[0].pack);
    BtlCutIn02_NextStep(self);
    return 0;
}

static s32 BtlCutIn02_StepFadeIn(BtlCutIn02* self) {
    EasyFade_FadeBothDisplays(0, 0, 2048);
    BtlCutIn02_NextStep(self);
    return 0;
}

static s32 BtlCutIn02_StepFadeOut(BtlCutIn02* self) {
    EasyFade_FadeBothDisplays(0, 16, FX32_ONE);
    BtlCutIn02_NextStep(self);
    return 0;
}

static void BtlCutIn02_LoadOverlays(BtlCutIn02* self, u16 kind) {
    self->overlayPack           = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial3, 3, 0);
    BattleCutInPalettes entries = BtlCutIn02_OverlayPalettes;
    void*               palette = Data_GetPackEntryData(self->overlayPack, entries.entries[kind]);
    self->overlaySubTiles[0]    = BtlEnmAnim_GetTiles(self->overlayPack, 6);
    self->overlaySubTiles[1]    = BtlEnmAnim_GetTiles(self->overlayPack, 7);
    self->overlaySubTiles[2]    = BtlEnmAnim_GetTiles(self->overlayPack, 8);
    self->overlaySubTiles[3]    = BtlEnmAnim_GetTiles(self->overlayPack, 9);
    self->overlayPalettes[1]    = PaletteMgr_AllocPalette(g_PaletteManagers[1], palette, 0, 0xF, 1);
    func_0200d1d8(&self->overlaySubMap, 1, 3, NULL, self->overlaySubTiles, 2, 2);
    PaletteMgr_Flush(g_PaletteManagers[1], self->overlayPalettes[1]);
    func_0200d858(&self->overlaySubMap, 1, 1, 0);
    palette                   = Data_GetPackEntryData(self->overlayPack, 5);
    self->overlayMainTiles[0] = BtlEnmAnim_GetTiles(self->overlayPack, 1);
    self->overlayMainTiles[1] = BtlEnmAnim_GetTiles(self->overlayPack, 2);
    self->overlayMainTiles[2] = BtlEnmAnim_GetTiles(self->overlayPack, 3);
    self->overlayMainTiles[3] = BtlEnmAnim_GetTiles(self->overlayPack, 4);
    self->overlayPalettes[0]  = PaletteMgr_AllocPalette(g_PaletteManagers[0], palette, 0, 0xF, 1);
    func_0200d1d8(&self->overlayMainMap, 0, 3, NULL, self->overlayMainTiles, 2, 2);
    PaletteMgr_Flush(g_PaletteManagers[0], self->overlayPalettes[0]);
    func_0200d858(&self->overlayMainMap, 1, 1, 0);
    self->overlaySubOffset  = 0;
    self->overlayMainOffset = I2F(256);
}

static void BtlCutIn02_LoadScenes(BtlCutIn02* self, u16 kind) {
    const BtlCutIn02Resources* base    = &BtlCutIn02_SceneResources[0];
    const BtlCutIn02Resources* variant = &BtlCutIn02_SceneResources[kind + 1];
    BtlCutIn02Scene*           first   = &self->scenes[0];
    BtlCutIn02Scene*           second  = &self->scenes[1];

    first->pack                = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial3, 14, 0);
    void* palette              = Data_GetPackEntryData(first->pack, 7);
    void* characters           = Data_GetPackEntryData(first->pack, base->characters);
    first->screens[0].tiles[0] = BtlEnmAnim_GetTiles(first->pack, base->tileEntries[0]);
    first->screens[0].tiles[1] = BtlEnmAnim_GetTiles(first->pack, base->tileEntries[0]);
    first->screens[0].tiles[2] = BtlEnmAnim_GetTiles(first->pack, base->tileEntries[1]);
    first->screens[0].tiles[3] = BtlEnmAnim_GetTiles(first->pack, base->tileEntries[2]);
    first->screens[0].tiles[4] = BtlEnmAnim_GetTiles(first->pack, base->tileEntries[3]);
    first->screens[0].tiles[5] = BtlEnmAnim_GetTiles(first->pack, base->tileEntries[4]);
    first->palettes[0]         = PaletteMgr_AllocPalette(g_PaletteManagers[1], palette, 0, 0, 7);
    first->characters[0]       = BgResMgr_AllocChar32(g_BgResourceManagers[1], characters,
                                                      g_DisplaySettings.engineState[1].bgSettings[1].charBase, 0, 0x8000);
    PaletteMgr_Flush(g_PaletteManagers[1], first->palettes[0]);
    func_0200d1d8(&first->screens[0].map, 1, 1, NULL, first->screens[0].tiles, 2, 3);
    func_0200d858(&first->screens[0].map, 0, 0, 0);
    first->screens[1].tiles[0] = BtlEnmAnim_GetTiles(first->pack, base->tileEntries[0]);
    first->screens[1].tiles[1] = BtlEnmAnim_GetTiles(first->pack, base->tileEntries[0]);
    first->screens[1].tiles[2] = BtlEnmAnim_GetTiles(first->pack, base->tileEntries[1]);
    first->screens[1].tiles[3] = BtlEnmAnim_GetTiles(first->pack, base->tileEntries[2]);
    first->screens[1].tiles[4] = BtlEnmAnim_GetTiles(first->pack, base->tileEntries[3]);
    first->screens[1].tiles[5] = BtlEnmAnim_GetTiles(first->pack, base->tileEntries[4]);
    first->palettes[1]         = PaletteMgr_AllocPalette(g_PaletteManagers[0], palette, 0, 0, 7);
    first->characters[1]       = BgResMgr_AllocChar32(g_BgResourceManagers[0], characters,
                                                      g_DisplaySettings.engineState[0].bgSettings[1].charBase, 0, 0x8000);
    func_0200d1d8(&first->screens[1].map, 0, 1, NULL, first->screens[1].tiles, 2, 3);
    PaletteMgr_Flush(g_PaletteManagers[0], first->palettes[1]);
    func_0200d858(&first->screens[1].map, 0, 0, 0);
    second->pack                = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial3, variant->pack, 0);
    palette                     = Data_GetPackEntryData(second->pack, variant->palette);
    characters                  = Data_GetPackEntryData(second->pack, variant->characters);
    second->screens[0].tiles[0] = BtlEnmAnim_GetTiles(second->pack, base->tileEntries[0]);
    second->screens[0].tiles[1] = BtlEnmAnim_GetTiles(second->pack, base->tileEntries[0]);
    second->screens[0].tiles[2] = BtlEnmAnim_GetTiles(second->pack, base->tileEntries[1]);
    second->screens[0].tiles[3] = BtlEnmAnim_GetTiles(second->pack, base->tileEntries[2]);
    second->screens[0].tiles[4] = BtlEnmAnim_GetTiles(second->pack, base->tileEntries[3]);
    second->screens[0].tiles[5] = BtlEnmAnim_GetTiles(second->pack, base->tileEntries[4]);
    second->palettes[0]         = PaletteMgr_AllocPalette(g_PaletteManagers[1], palette, 0, 7, 7);
    second->characters[0]       = BgResMgr_AllocChar32(g_BgResourceManagers[1], characters,
                                                       g_DisplaySettings.engineState[1].bgSettings[2].charBase, 0, 0x8000);
    func_0200d1d8(&second->screens[0].map, 1, 2, NULL, second->screens[0].tiles, 2, 3);
    PaletteMgr_Flush(g_PaletteManagers[1], second->palettes[0]);
    func_0200d858(&second->screens[0].map, 0, 0, 0);
    second->screens[1].tiles[0] = BtlEnmAnim_GetTiles(second->pack, base->tileEntries[0]);
    second->screens[1].tiles[1] = BtlEnmAnim_GetTiles(second->pack, base->tileEntries[0]);
    second->screens[1].tiles[2] = BtlEnmAnim_GetTiles(second->pack, base->tileEntries[1]);
    second->screens[1].tiles[3] = BtlEnmAnim_GetTiles(second->pack, base->tileEntries[2]);
    second->screens[1].tiles[4] = BtlEnmAnim_GetTiles(second->pack, base->tileEntries[3]);
    second->screens[1].tiles[5] = BtlEnmAnim_GetTiles(second->pack, base->tileEntries[4]);
    second->palettes[1]         = PaletteMgr_AllocPalette(g_PaletteManagers[0], palette, 0, 7, 7);
    second->characters[1]       = BgResMgr_AllocChar32(g_BgResourceManagers[0], characters,
                                                       g_DisplaySettings.engineState[0].bgSettings[2].charBase, 0, 0x8000);
    func_0200d1d8(&second->screens[1].map, 0, 2, NULL, second->screens[1].tiles, 2, 3);
    PaletteMgr_Flush(g_PaletteManagers[0], second->palettes[1]);
    func_0200d858(&second->screens[1].map, 0, 0, 0);
    BtlCutIn02_LoadOverlays(self, kind);
    self->firstX  = -I2F(128);
    self->firstY  = I2F(288);
    self->secondX = I2F(256);
    self->secondY = 0;
    BtlCutIn02_ApplyOffsets(self);
}

static s32 BtlCutIn02_StepLoad(BtlCutIn02* self) {
    BtlCutIn02_LoadScenes(self, self->kind);
    BtlCutIn02_NextStep(self);
    return 2;
}

static s32 BtlCutIn02_StepStart(BtlCutIn02* self) {
    self->active            = TRUE;
    self->pathIndex         = 0;
    self->phase             = 0;
    self->subPhase          = 0;
    self->subDelay          = 0;
    self->overlaySubOffset  = 0;
    self->overlayMainOffset = I2F(256);
    self->firstX            = -I2F(128);
    self->firstY            = I2F(288);
    self->secondX           = I2F(256);
    self->secondY           = 0;
    func_0200d1d8(&self->scenes[1].screens[0].map, 1, 2, NULL, self->scenes[1].screens[0].tiles, 2, 3);
    BtlCutIn02_ApplyOffsets(self);
    self->scenes[0].path = Data_GetPackEntryData(self->overlayPack, 13);
    self->scenes[1].path = Data_GetPackEntryData(self->overlayPack, 14);
    BtlCutIn02_NextStep(self);
    return 2;
}

/// Path coordinates are a sign bit and a 15-bit magnitude.
static inline s32 BtlCutIn02_DecodeCoordinate(u16 value) {
    s32 sign = (value & 0x8000) ? -1 : 1;

    return (value & 0x7FFF) * sign;
}

// Nonmatching: index arithmetic
static s32 BtlCutIn02_StepFollowPath(BtlCutIn02* self) {
    const BtlCutIn02Point* first  = &self->scenes[0].path->points[self->pathIndex];
    const BtlCutIn02Point* second = &self->scenes[1].path->points[self->pathIndex];
    s16                    x1     = BtlCutIn02_DecodeCoordinate(first->x);
    s16                    y1     = BtlCutIn02_DecodeCoordinate(first->y);
    s32                    x2     = BtlCutIn02_DecodeCoordinate(second->x);
    s32                    y2     = BtlCutIn02_DecodeCoordinate(second->y);

    if (x1 || y1) {
        self->firstX = I2F(-x1);
        self->firstY = I2F(-y1);
        if (self->firstY < 0) {
            ScreenMapper_UnbindLayer(1, 1);
            func_0203aafc(3, G2S_GetBG1ScrPtr(), 0, 0x1000);
        }
    }
    if (x2 || y2) {
        self->secondX = I2F(-x2);
        self->secondY = I2F(-y2);
    }
    self->pathIndex++;
    if (x2 == 0 && y2 == 0 && x1 == 0 && y1 == 0) {
        BtlCutIn02_NextStep(self);
        return 0;
    }
    return 0;
}

static s32 BtlCutIn02_StepSetShortDelay(BtlCutIn02* self) {
    self->pathIndex = 10;
    BtlCutIn02_NextStep(self);
    return 2;
}

static s32 BtlCutIn02_StepSetLongDelay(BtlCutIn02* self) {
    self->pathIndex = 30;
    BtlCutIn02_NextStep(self);
    return 2;
}

static s32 BtlCutIn02_StepWaitDelay(BtlCutIn02* self) {
    if (self->pathIndex) {
        self->pathIndex--;
    } else {
        BtlCutIn02_NextStep(self);
    }
    return 0;
}

static void BtlCutIn02_Setup(BtlCutIn02* self) {
    MI_CpuSet(self, 0, sizeof(*self));
    BtlCutIn02_SetProgram(self, BtlCutIn02_Program);
    EasyFade_FadeBothDisplays(0, 0, 2048);
    switch (gBattle->partnerId) {
        case 2:
            self->kind = 2;
            break;
        case 1:
            self->kind = 1;
            break;
        default:
        case 0:
            self->kind = 0;
            break;
    }
}

static s32 BtlCutIn02_Init(TaskPool* pool, Task* task, void* args) {
    BtlCutIn02_Setup(task->data);
    return 1;
}

// Nonmatching: branches instead of predication
static s32 BtlCutIn02_Update(TaskPool* pool, Task* task, void* args) {
    BtlCutIn02* self = task->data;

    if (self->program[self->programIndex] == NULL) {
        return 0;
    }
    s32 result;
    do {
        result = self->program[self->programIndex](self);
    } while (result == 2);
    if (result == 1) {
        return 0;
    }
    if (self->active == FALSE) {
        return 1;
    }
    if (self->elapsed == 30) {
        BtlCutIn_PlayFirstVoice(self->kind, 2);
    }
    if (self->elapsed == 72) {
        BtlCutIn_PlaySecondVoice(self->kind, 2);
    }
    self->elapsed++;
    if (F2I(self->overlaySubOffset) >= 256) {
        self->overlaySubOffset  = I2F(256);
        self->overlayMainOffset = 0;
    } else {
        self->overlaySubOffset += I2F(4);
        self->overlayMainOffset -= I2F(4);
    }
    BtlCutIn02_ApplyOffsets(self);
    return 1;
}

static s32 BtlCutIn02_Render(TaskPool* pool, Task* task, void* args) {
    return 1;
}

static s32 BtlCutIn02_Release(TaskPool* pool, Task* task, void* args) {
    return 0;
}

static s32 BtlCutIn02_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlCutIn02_Init,
        .update     = BtlCutIn02_Update,
        .render     = BtlCutIn02_Render,
        .cleanup    = BtlCutIn02_Release,
    };

    return stages.iter[stage](pool, task, args);
}

const TaskHandle                 Tsk_BtlCutIn02             = {"Tsk_BtlCutIn02", BtlCutIn02_RunTask, sizeof(BtlCutIn02)};
static const BattleCutInPalettes BtlCutIn02_OverlayPalettes = {
    {10, 11, 12}
};
static const BtlCutIn02Resources BtlCutIn02_SceneResources[4] = {
    {14, 7, 1, {2, 3, 4, 5, 6}, {0}},
    {15, 7, 1, {2, 3, 4, 5, 6}, {0}},
    {16, 7, 1, {2, 3, 4, 5, 6}, {0}},
    {17, 7, 1, {2, 3, 4, 5, 6}, {0}}
};
static BtlCutIn02Step BtlCutIn02_Program[15] = {
    BtlCutIn02_StepInitDisplay,   BtlCutIn02_StepNop,        BtlCutIn02_StepLoad,          BtlCutIn02_StepFadeIn,
    BtlCutIn02_StepStart,         BtlCutIn02_StepFollowPath, BtlCutIn02_StepSetShortDelay, BtlCutIn02_StepWaitDelay,
    BtlCutIn02_StepSetShortDelay, BtlCutIn02_StepWaitDelay,  BtlCutIn02_StepFadeOut,       BtlCutIn02_StepSetLongDelay,
    BtlCutIn02_StepWaitDelay,     BtlCutIn02_StepRelease,    BtlCutIn02_StepFinish};
