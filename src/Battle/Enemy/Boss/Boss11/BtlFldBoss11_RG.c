#include "Battle/BattleRegion.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss11.h"
#include "Display.h"
#include "Engine/Core/DMA.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include "Engine/File/DatMgr.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/ScreenMapper.h"
#include "Engine/Resources/TexVram.h"
#include "FixedPoint.h"
#include <nitro/gx/gx_bgcnt.h>
#include <nitro/mi/cpumem.h>

static const BattleSpriteAnim data_ov023_020f788c[1] = {
    {1, 3, 2, 0},
};

struct BtlFldBoss11_RG;

typedef void (*BtlFldBoss11RGCallback)(struct BtlFldBoss11_RG*);

typedef struct BtlFldBoss11_RG {
    /* 0x00 */ BattleStage*           camera;
    /* 0x04 */ Data*                  data;
    /* 0x08 */ PaletteResource*       palette;
    /* 0x0C */ BgResource*            charResources[2];
    /* 0x14 */ ScreenMapEntry         maps[2];
    /* 0x64 */ u8*                    tilePixels[2];
    /* 0x6C */ BattleSprite           sprite;
    /* 0xCC */ u16                    scrollTimer;
    /* 0xCE */ s16                    stateTimer;
    /* 0xD0 */ s16                    stateStep;
    /* 0xD2 */ u8                     unk_D2[2];
    /* 0xD4 */ BtlFldBoss11RGCallback state;
} BtlFldBoss11_RG; // Size: 0xD8

static s32 BtlFldBoss11_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlFldBoss11_RG = {"Task_BtlFldBoss11_RG", BtlFldBoss11_RG_RunTask, sizeof(BtlFldBoss11_RG)};

static const BinIdentifier BtlFldBoss11_RG_Idens[2] = {
    {3,     "Apl_Mor/Grp_BtlFldBoss11_RG_0.bin"},
    {3, "Apl_Mor/Grp_BtlFldBoss11_RG_Water.bin"},
};

static void func_ov023_020f5ae8(BtlFldBoss11_RG* rg, BtlFldBoss11RGCallback state) {
    rg->state      = state;
    rg->stateStep  = 0;
    rg->stateTimer = 0;
}

static void func_ov023_020f5afc(void) {
    Display_InitSubBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_256, 0, 1, 0, 0x4084);
    Display_InitSubBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_256, 2, 3, 1, 0x428C);
    g_DisplaySettings.engineState[1].bgSettings[1].priority = 2;
    g_DisplaySettings.engineState[1].bgSettings[2].priority = 2;
    g_DisplaySettings.controls[1].layers |= 6;
}

static void func_ov023_020f5ba0(BtlFldBoss11_RG* rg) {
    if (rg->stateTimer == 0) {
        rg->camera->panOffsetY = -I2F(72);
        rg->stateTimer         = 100;
    }
    if (rg->stateTimer > 0) {
        func_02026590(&rg->camera->panOffsetY, 0, rg->stateTimer);
        rg->stateTimer--;
    }
    if (rg->stateTimer <= 0) {
        func_ov023_020f5ae8(rg, NULL);
    }
}

static void func_ov023_020f5c18(BattleStage* camera) {
    s32 stepX = (camera->targetX - camera->viewX) >> 2;
    s32 stepY = (camera->targetY - camera->focusY) >> 2;
    s32 stepZ = (camera->targetZ - camera->focusZ) >> 2;

    if (stepX > 0x2000) {
        stepX = 0x2000;
    } else if (stepX < -0x2000) {
        stepX = -0x2000;
    }
    if (stepY > 0x2000) {
        stepY = 0x2000;
    } else if (stepY < -0x2000) {
        stepY = -0x2000;
    }
    if (stepZ > 0x2000) {
        stepZ = 0x2000;
    } else if (stepZ < -0x2000) {
        stepZ = -0x2000;
    }
    camera->viewX += stepX;
    camera->focusY += stepY;
    camera->focusZ += stepZ;
    camera->viewY = camera->focusZ + (camera->panOffsetY + camera->focusY);

    s32 minX = camera->left + I2F(128);
    s32 maxX = camera->left + camera->width / 2;
    if (camera->viewX < minX) {
        camera->viewX = minX;
    } else if (camera->viewX > maxX) {
        camera->viewX = maxX;
    }
    if (camera->viewY < I2F(376)) {
        camera->viewY = I2F(376);
    } else if (camera->viewY > I2F(416)) {
        camera->viewY = I2F(416);
    }
}

static void func_ov023_020f5d24(BtlFldBoss11_RG* rg) {
    Display_SetBGOffset(rg->maps[0].engineId, rg->maps[0].bgLayer, rg->camera->viewX - I2F(128), rg->camera->viewY - I2F(96));
    Display_SetBGOffset(rg->maps[1].engineId, rg->maps[1].bgLayer, rg->camera->viewX - I2F(384), rg->camera->viewY - I2F(96));
}

static void func_ov023_020f5e18(BtlFldBoss11_RG* rg) {
    BtlSprite_LoadFromTable(1, &rg->sprite, &BtlFldBoss11_RG_Idens[1], data_ov023_020f788c, 0, 4, 0);
    BtlSprite_SetPriority(&rg->sprite, 3);
}

static void func_ov023_020f5e68(BtlFldBoss11_RG* rg) {
    rg->scrollTimer++;
    BtlSprite_Update(&rg->sprite);
}

static void func_ov023_020f5e84(BtlFldBoss11_RG* rg) {
    s16 screenX;
    s16 screenY;
    s32 screenY2 = F2I(rg->scrollTimer * 1106) % 48;

    BtlStage_WorldToScreen(1, &screenX, &screenY, rg->camera->width / 2, -I2F(128), 0);
    screenY += screenY2;
    BtlSprite_SetPosition(&rg->sprite, screenX, screenY);
    BtlSprite_Render(&rg->sprite);
    if (screenY2 > 0) {
        BtlSprite_SetPosition(&rg->sprite, screenX, (s16)(screenY - 48));
        BtlSprite_Render(&rg->sprite);
    }
    BtlSprite_SetPosition(&rg->sprite, screenX, screenY);
    BtlSprite_Render(&rg->sprite);
    if (screenY2 < 48) {
        BtlSprite_SetPosition(&rg->sprite, screenX, (s16)(screenY + 48));
        BtlSprite_Render(&rg->sprite);
    }
    if (data_ov023_020f7c60) {
        BtlSprite_SetPaletteSource(&rg->sprite, 5);
    } else {
        BtlSprite_SetPaletteSource(&rg->sprite, 4);
    }
}

static void func_ov023_020f5fc4(BtlFldBoss11_RG* rg) {
    BtlSprite_Release(&rg->sprite);
}

static s32 BtlFldBoss11_RG_Init(TaskPool* pool, Task* task, void* args) {
    BtlFldBoss11_RG* rg = task->data;

    MI_CpuSet(rg, 0, sizeof(*rg));
    func_ov023_020f5afc();
    rg->camera = &gBattle->stages[1];
    rg->camera->flags |= 1;
    Data* data           = DatMgr_LoadPackEntry(1, NULL, 0, &BtlFldBoss11_RG_Idens[0], 1, 0);
    rg->data             = data;
    void* resource       = Data_GetPackEntryData(data, 1);
    void* resource2      = Data_GetPackEntryData(data, 2);
    rg->charResources[0] = BgResMgr_AllocCharExtended(g_BgResourceManagers[1], resource,
                                                      g_DisplaySettings.engineState[1].bgSettings[1].charBase, 0, 0x6640);
    rg->charResources[1] = BgResMgr_AllocCharExtended(g_BgResourceManagers[1], resource2,
                                                      g_DisplaySettings.engineState[1].bgSettings[2].charBase, 0, 0x6240);
    DMA_Flush();
    DatMgr_ReleaseData(rg->data);
    Data* data2            = DatMgr_LoadPackEntry(1, NULL, 0, &BtlFldBoss11_RG_Idens[0], 2, 0);
    rg->data               = data2;
    BgResourceData* tiles  = Data_GetPackEntryData(data2, 1);
    rg->tilePixels[0]      = tiles->payload;
    BgResourceData* bgData = Data_GetPackEntryData(rg->data, 2);
    rg->tilePixels[1]      = bgData->payload;
    func_0200d1d8(&rg->maps[0], 1, 1, NULL, &rg->tilePixels[0], 1, 1);
    func_0200d1d8(&rg->maps[1], 1, 2, NULL, &rg->tilePixels[1], 1, 1);
    func_0200d858(&rg->maps[0], 0, 1, 0);
    func_0200d858(&rg->maps[1], 0, 1, 0);
    rg->palette = PaletteMgr_AllocPalette(g_PaletteManagers[1], Data_GetPackEntryData(rg->data, 3), 0, 0, 15);
    if (*(u16*)args == 0) {
        rg->camera->viewX  = rg->camera->targetX;
        rg->camera->focusY = rg->camera->targetY;
        rg->camera->focusZ = rg->camera->targetZ;
        func_ov023_020f5ae8(rg, func_ov023_020f5ba0);
    } else {
        func_ov023_020f5ae8(rg, NULL);
    }
    func_ov023_020f5d24(rg);
    func_ov023_020f5e18(rg);
    return 1;
}

static s32 BtlFldBoss11_RG_Update(TaskPool* pool, Task* task, void* args) {
    BtlFldBoss11_RG* rg = task->data;

    if (gBattle->flags & BATTLE_FLAG_FIELDS_STOPPED) {
        return 0;
    }
    if (data_ov023_020f7c60) {
        return 1;
    }
    if (rg->state != NULL) {
        rg->state(rg);
    }
    func_ov023_020f5c18(rg->camera);
    func_ov023_020f5d24(rg);
    func_ov023_020f5e68(rg);
    return 1;
}

static s32 BtlFldBoss11_RG_Render(TaskPool* pool, Task* task, void* args) {
    BtlFldBoss11_RG* state = task->data;

    if (data_ov023_020f7c60) {
        PaletteMgr_SetSource(g_PaletteManagers[1], state->palette, Data_GetPackEntryData(state->data, 4));
    } else {
        PaletteMgr_SetSource(g_PaletteManagers[1], state->palette, Data_GetPackEntryData(state->data, 3));
    }
    func_ov023_020f5e84(state);
    return 1;
}

static s32 BtlFldBoss11_RG_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlFldBoss11_RG* rg = task->data;

    BgResMgr_ReleaseChar(g_BgResourceManagers[1], rg->charResources[0]);
    BgResMgr_ReleaseChar(g_BgResourceManagers[1], rg->charResources[1]);
    PaletteMgr_ReleaseResource(g_PaletteManagers[1], rg->palette);
    ScreenMapper_UnbindLayer(1, 1);
    ScreenMapper_UnbindLayer(1, 2);
    DatMgr_ReleaseData(rg->data);
    rg->camera->flags &= ~1;
    func_ov023_020f5fc4(rg);
    return 1;
}

static s32 BtlFldBoss11_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlFldBoss11_RG_Init,
        .update     = BtlFldBoss11_RG_Update,
        .render     = BtlFldBoss11_RG_Render,
        .cleanup    = BtlFldBoss11_RG_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}
