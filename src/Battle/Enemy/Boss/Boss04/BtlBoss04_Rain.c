#include "Battle/BattleRegion.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss04.h"
#include "Display.h"
#include "Engine/Core/DMA.h"
#include "Engine/EasyTask.h"
#include "Engine/File/DatMgr.h"
#include "Engine/Math/Random.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Sound/SndMgr.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "FixedPoint.h"
#include <nitro/gx/gx_bgcnt.h>
#include <nitro/mi/cpumem.h>

typedef struct BtlBoss04_Rain {
    /* 0x00 */ Data*            unk_00;
    /* 0x04 */ Data*            unk_04;
    /* 0x08 */ BgResource*      unk_08;
    /* 0x0C */ BgResource*      unk_0C;
    /* 0x10 */ BgResource*      unk_10;
    /* 0x14 */ BgResource*      unk_14;
    /* 0x18 */ PaletteResource* unk_18;
    /* 0x1C */ PaletteResource* unk_1C;
    /* 0x20 */ s32              unk_20;
    /* 0x24 */ s32              unk_24;
    /* 0x28 */ s32              unk_28;
    /* 0x2C */ s32              unk_2C;
    /* 0x30 */ s32              unk_30;
    /* 0x34 */ s32              unk_34;
    /* 0x38 */ s32              unk_38;
} BtlBoss04_Rain; // Size: 0x3C

static s32 BtlBoss04_Rain_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

// Nonmatching
static s32 BtlBoss04_Rain_Init(TaskPool* pool, Task* task, void* args) {
    BtlBoss04_Rain* rain = task->data;

    MI_CpuSet(rain, 0, sizeof(*rain));
    if (gBattle->flags & BATTLE_FLAG_SANDSTORM) {
        return 0;
    }
    gBattle->flags |= BATTLE_FLAG_SANDSTORM;
    Display_InitMainBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 4, 4, 1, 1040);
    g_DisplaySettings.engineState[0].bgSettings[3].priority = 1;
    g_DisplaySettings.controls[0].layers |= 8;
    Display_InitSubBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 4, 5, 1, 1044);
    g_DisplaySettings.engineState[1].bgSettings[3].priority = 0;
    g_DisplaySettings.controls[1].layers |= 8;
    Display_SetBlendCoeffs(1, 16, 0);
    g_DisplaySettings.controls[0].windows &= ~4;
    g_DisplaySettings.controls[1].windows &= ~4;
    rain->unk_00    = DatMgr_LoadRawData(1, NULL, 0, &BtlBoss04_Idens[3]);
    rain->unk_04    = DatMgr_LoadRawData(1, NULL, 0, &BtlBoss04_Idens[2]);
    void* resource  = Data_GetPackEntryData(rain->unk_00, 3);
    void* resource2 = Data_GetPackEntryData(rain->unk_00, 1);
    void* resource3 = Data_GetPackEntryData(rain->unk_00, 2);
    rain->unk_10    = BgResMgr_AllocChar32(g_BgResourceManagers[0], resource2,
                                           g_DisplaySettings.engineState[0].bgSettings[3].charBase, 0, 0x1000);
    rain->unk_08 =
        BgResMgr_AllocScreen(g_BgResourceManagers[0], resource3, g_DisplaySettings.engineState[0].bgSettings[3].screenBase,
                             g_DisplaySettings.engineState[0].bgSettings[3].screenSizeText);
    rain->unk_18 = PaletteMgr_AllocPalette(g_PaletteManagers[0], resource, 0, 15, 1);
    PaletteMgr_Flush(g_PaletteManagers[0], rain->unk_18);
    resource     = Data_GetPackEntryData(rain->unk_04, 2);
    resource2    = Data_GetPackEntryData(rain->unk_04, 1);
    resource3    = Data_GetPackEntryData(rain->unk_04, 3);
    rain->unk_14 = BgResMgr_AllocChar32(g_BgResourceManagers[1], resource2,
                                        g_DisplaySettings.engineState[1].bgSettings[3].charBase, 0, 0x1000);
    rain->unk_0C =
        BgResMgr_AllocScreen(g_BgResourceManagers[1], resource, g_DisplaySettings.engineState[1].bgSettings[3].screenBase,
                             g_DisplaySettings.engineState[1].bgSettings[3].screenSizeText);
    rain->unk_1C = PaletteMgr_AllocPalette(g_PaletteManagers[1], resource3, 0, 15, 1);
    PaletteMgr_Flush(g_PaletteManagers[1], rain->unk_1C);
    rain->unk_38 = 1;
    BtlSe_Play(SEIDX_SE_B004_RAIN);
    return 1;
}

// Nonmatching
static void func_ov019_020f2cec(BtlBoss04_Rain* rain) {
    if (rain->unk_2C % 3 == 0) {
        s32 index = (rain->unk_2C / 3) % 4;
        u8* req   = ((BgResourceData*)Data_GetPackEntryData(rain->unk_00, 1))->payload;
        func_02001b44(7, g_BgResourceManagers[0]->vramBase + (rain->unk_10->bitmapIndex << 8), &req[index << 0xA],
                      (4 - index) << 0xA);
        func_02001b44(7, g_BgResourceManagers[0]->vramBase + (rain->unk_10->bitmapIndex << 8) + ((4 - index) << 0xA), req,
                      (index << 0xA));
        u8* req2 = ((BgResourceData*)Data_GetPackEntryData(rain->unk_04, 1))->payload;
        func_02001b44(7, g_BgResourceManagers[1]->vramBase + (rain->unk_14->bitmapIndex << 8), &req2[index << 0xA],
                      (4 - index) << 0xA);
        func_02001b44(7, g_BgResourceManagers[1]->vramBase + (rain->unk_14->bitmapIndex << 8) + ((4 - index) << 0xA), req2,
                      (index << 0xA));
    }
}

static void func_ov019_020f2e34(BtlBoss04_Rain* rain) {
    const s32    windSpeedMin = 0x19A;
    const s32    windSpeedMax = 0x1000;
    const s32    windAccelMin = 0;
    const s32    windAccelMax = 20;
    const s32    windTimeMin  = 30;
    const s32    windTimeMax  = 240;
    BattleStage* stage        = &gBattle->stages[0];
    BattleStage* camera       = &gBattle->stages[1];

    if (rain->unk_2C >= rain->unk_34) {
        rain->unk_2C = 0;
        rain->unk_34 = RNG_Next(windTimeMax - windTimeMin + 1) + windTimeMin;
        rain->unk_28 = RNG_Next(windAccelMax - windAccelMin + 1) + windAccelMin;
        if (RNG_Next(2)) {
            rain->unk_28 *= -1;
        }
        if ((rain->unk_24 == windSpeedMin) && RNG_Next(2)) {
            rain->unk_38 *= -1;
        }
    }
    rain->unk_24 += rain->unk_28;
    if (rain->unk_24 > windSpeedMax) {
        rain->unk_24 = windSpeedMax;
    }
    if (rain->unk_24 < windSpeedMin) {
        rain->unk_24 = windSpeedMin;
    }
    rain->unk_20 = (rain->unk_24 * rain->unk_38) + rain->unk_20;
    Display_SetBGOffset(0, 3, stage->viewX + rain->unk_20, stage->viewY - I2F(96));
    Display_SetBGOffset(1, 3, camera->viewX + rain->unk_20, camera->viewY - I2F(96));
}

static void func_ov019_020f2fc8(BtlBoss04_Rain* rain) {
    if ((rain->unk_30 % 2)) {
        g_DisplaySettings.controls[0].layers |= 8;
        g_DisplaySettings.controls[1].layers |= 8;
    } else {
        g_DisplaySettings.controls[0].layers &= ~8;
        g_DisplaySettings.controls[1].layers &= ~8;
    }
}

static s32 BtlBoss04_Rain_Update(TaskPool* pool, Task* task, void* args) {
    BtlBoss04_Rain* rain  = task->data;
    u32             flags = gBattle->flags;

    if (flags & BATTLE_FLAG_FIELDS_STOPPED) {
        return 0;
    }
    if (flags & BATTLE_FLAG_SANDSTORM_STOPPED) {
        return 0;
    }
    func_ov019_020f2cec(rain);
    func_ov019_020f2e34(rain);
    rain->unk_2C++;
    return 1;
}

const TaskHandle Tsk_BtlBoss04_Rain = {"Tsk_BtlBoss04_Rain", BtlBoss04_Rain_RunTask, sizeof(BtlBoss04_Rain)};

static s32 BtlBoss04_Rain_Render(TaskPool* pool, Task* task, void* args) {
    BtlBoss04_Rain* rain = task->data;

    func_ov019_020f2fc8(rain);
    rain->unk_30++;
    return 1;
}

static s32 BtlBoss04_Rain_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlBoss04_Rain* rain = task->data;

    Display_SetBlendCoeffs(1, 6, 10);
    g_DisplaySettings.controls[0].windows |= 4;
    g_DisplaySettings.controls[1].windows |= 4;
    BgResMgr_ReleaseScreen(g_BgResourceManagers[0], rain->unk_08);
    BgResMgr_ReleaseChar(g_BgResourceManagers[0], rain->unk_10);
    PaletteMgr_ReleaseResource(g_PaletteManagers[0], rain->unk_18);
    BgResMgr_ReleaseScreen(g_BgResourceManagers[1], rain->unk_0C);
    BgResMgr_ReleaseChar(g_BgResourceManagers[1], rain->unk_14);
    PaletteMgr_ReleaseResource(g_PaletteManagers[1], rain->unk_1C);
    DatMgr_ReleaseData(rain->unk_00);
    DatMgr_ReleaseData(rain->unk_04);
    gBattle->flags &= ~BATTLE_FLAG_SANDSTORM;
    SndMgr_StopPlayingSE(SEIDX_SE_B004_RAIN);
    return 1;
}

static s32 BtlBoss04_Rain_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlBoss04_Rain_Init,
        .update     = BtlBoss04_Rain_Update,
        .render     = BtlBoss04_Rain_Render,
        .cleanup    = BtlBoss04_Rain_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}
