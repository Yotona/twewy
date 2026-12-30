#include "Battle/BattleRegion.h"
#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss00.h"
#include "Display.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include "Engine/File/DatMgr.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/Resources/BgLayer.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/ScreenMapper.h"
#include "FixedPoint.h"
#include <nitro/gx/gx_bgcnt.h>
#include <nitro/math.h>
#include <nitro/mi/cpumem.h>

static s32 func_ov018_020f2b44(TaskPool* pool, Task* task, void* args);
static s32 BtlFldBoss00_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const BinIdentifier data_ov018_020feb7c = {3, "Apl_Mor/Grp_BtlFldBoss00_UG.bin"};

static const BgLayerParams data_ov018_020feb94[3] = {
    {0, 1, 2, 0, 0, 1, (BinIdentifier*)&data_ov018_020feb7c, 1, 0, 0, 7, 1, 4, 2, 3, 5, 6, 0, 0, 16, 0, 0, 0},
    {0, 1, 2, 0, 0, 1, (BinIdentifier*)&data_ov018_020feb7c, 2, 0, 0, 7, 1, 4, 2, 3, 5, 6, 0, 0, 16, 0, 0, 0},
    {0, 1, 2, 0, 0, 1, (BinIdentifier*)&data_ov018_020feb7c, 3, 0, 0, 7, 1, 4, 2, 3, 5, 6, 0, 0, 16, 0, 0, 0},
};

const TaskHandle Tsk_BtlFldBoss00_UG = {"Tsk_BtlFldBoss00_UG", BtlFldBoss00_UG_RunTask, sizeof(BtlFldBoss00)};

static BgResource* func_ov018_020f1ed8(s32 kind, s32 index, void* charData, s32 charBase, u32 offset, u32 size) {
    switch (kind) {
        case 0:
            return BgResMgr_AllocChar32(g_BgResourceManagers[index], charData, charBase, offset, size);
        case 1:
            return BgResMgr_AllocChar64(g_BgResourceManagers[index], charData, charBase, offset, size);
        case 2:
            return BgResMgr_AllocCharExtended(g_BgResourceManagers[index], charData, charBase, offset, size);
        default:
            return NULL;
    }
}

// Nonmatching
static void func_ov018_020f1f70(BgLayer* bg, BgLayerParams* params) {
    MI_CpuSet(bg, 0, sizeof(*bg));
    bg->params = *params;
    if (params->packIndex == 0) {
        if (params->isCompressed == 0) {
            bg->data = DatMgr_LoadRawData(params->dataType, NULL, 0, params->binIden);
        } else {
            bg->data = DatMgr_LoadCompressedBin(params->dataType, NULL, 0, params->binIden);
        }
    } else {
        bg->data = DatMgr_LoadPackEntry(params->dataType, NULL, 0, params->binIden, params->packIndex, params->isCompressed);
    }
    bg->paletteRes =
        PaletteMgr_AllocPalette(g_PaletteManagers[params->engine], Data_GetPackEntryData(bg->data, params->paletteIndex),
                                params->paletteSlotType, 0, params->paletteCount);
    {
        BgResourceData* charData = Data_GetPackEntryData(bg->data, params->charIndex);
        s32             charBase = g_DisplaySettings.engineState[params->engine].bgSettings[params->bgLayer].charBase;
        s32             charSize = params->charSize;
        if (charSize == 0) {
            charSize = (charData->header.raw & ~0xFF) >> 8;
            if ((charData->header.format & 0xF0) == 0) {
                charSize -= 4;
            }
        }
        bg->charRes =
            func_ov018_020f1ed8(g_DisplaySettings.engineState[bg->params.engine].bgSettings[bg->params.bgLayer].bgMode,
                                params->engine, charData, charBase, 0, charSize);
    }
    if (params->subCharIndex) {
        BgResourceData* charData = Data_GetPackEntryData(bg->data, params->subCharIndex);
        s32             charBase = g_DisplaySettings.engineState[params->engine].bgSettings[params->subBgLayer].charBase;
        s32             charSize = params->subCharSize;
        if (charSize == 0) {
            charSize = (charData->header.raw & ~0xFF) >> 8;
            if ((charData->header.format & 0xF0) == 0) {
                charSize -= 4;
            }
        }
        bg->subCharRes =
            func_ov018_020f1ed8(g_DisplaySettings.engineState[bg->params.engine].bgSettings[bg->params.subBgLayer].bgMode,
                                params->engine, charData, charBase, 0, charSize);
    }
    if ((params->unk_2C == 0) && (params->unk_2E == 0)) {
        Display_SetBGOffset(params->engine, params->bgLayer, 0, 0);
        bg->screenRes =
            BgResMgr_AllocScreen(g_BgResourceManagers[params->engine], Data_GetPackEntryData(bg->data, params->screenIndex),
                                 g_DisplaySettings.engineState[params->engine].bgSettings[params->bgLayer].screenBase,
                                 g_DisplaySettings.engineState[params->engine].bgSettings[params->bgLayer].screenSizeText);
    } else {
        if (params->subCharIndex && (params->unk_2C == 0) && params->unk_2E) {
            bg->tiles[0] = ((BgResourceData*)Data_GetPackEntryData(bg->data, params->screenIndex))->payload;
            bg->tiles[2] = ((BgResourceData*)Data_GetPackEntryData(bg->data, params->unk_2E))->payload;
            func_0200d1d8(&bg->screenMap, params->engine, params->bgLayer, 0, &bg->tiles[0], 1, 1);
            func_0200d1d8(&bg->subScreenMap, params->engine, params->subBgLayer, 0, &bg->tiles[2], 1, 1);
            func_0200d858(&bg->screenMap, params->wrapH, params->wrapV, 0);
            func_0200d858(&bg->subScreenMap, params->wrapH, params->wrapV, 0);
        } else {
            bg->tiles[0] = ((BgResourceData*)Data_GetPackEntryData(bg->data, params->screenIndex))->payload;
            bg->tiles[1] = ((BgResourceData*)Data_GetPackEntryData(bg->data, params->unk_2C))->payload;
            bg->tiles[2] = ((BgResourceData*)Data_GetPackEntryData(bg->data, params->unk_2E))->payload;
            bg->tiles[3] = ((BgResourceData*)Data_GetPackEntryData(bg->data, params->unk_30))->payload;
            func_0200d1d8(&bg->screenMap, params->engine, params->bgLayer, 0, &bg->tiles[0], 1, 2);
            func_0200d1d8(&bg->subScreenMap, params->engine, params->subBgLayer, 0, &bg->tiles[2], 1, 2);
            func_0200d858(&bg->screenMap, params->wrapH, params->wrapV, 0);
            func_0200d858(&bg->subScreenMap, params->wrapH, params->wrapV, 0);
        }
    }
}

static void func_ov018_020f2538(BgLayer* bg) {
    if (bg->screenRes == NULL) {
        ScreenMapper_UnbindLayer(bg->params.engine, bg->params.bgLayer);
        ScreenMapper_UnbindLayer(bg->params.engine, bg->params.subBgLayer);
    }
    PaletteMgr_ReleaseResource(g_PaletteManagers[bg->params.engine], bg->paletteRes);
    BgResMgr_ReleaseChar(g_BgResourceManagers[bg->params.engine], bg->charRes);
    BgResMgr_ReleaseChar(g_BgResourceManagers[bg->params.engine], bg->subCharRes);
    BgResMgr_ReleaseScreen(g_BgResourceManagers[bg->params.engine], bg->screenRes);
    DatMgr_ReleaseData(bg->data);
}

static void func_ov018_020f25c4(BgLayer* bg) {
    if (bg->params.subCharIndex && bg->params.unk_2E) {
        Display_SetBGOffset(bg->screenMap.engineId, bg->screenMap.bgLayer, bg->offsetX, bg->offsetY);
        Display_SetBGOffset(bg->subScreenMap.engineId, bg->subScreenMap.bgLayer, bg->offsetX - I2F(256), bg->offsetY);
    }
}

static void func_ov018_020f26b8(BgLayer* bg, s32 offsetX, s32 offsetY) {
    bg->offsetX = offsetX;
    bg->offsetY = offsetY;
}

static void func_ov018_020f26c4(void) {
    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 0, 1, 0, 0x4004);
    Display_InitMainBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 2, 3, 1, 0x420C);
    g_DisplaySettings.controls[0].layers |= 6;
    g_DisplaySettings.engineState[0].bgSettings[1].priority = 2;
    g_DisplaySettings.engineState[0].bgSettings[2].priority = 2;
}

static void func_ov018_020f2768(BtlFldBoss00* field, BtlFldBoss00Callback state) {
    field->state      = state;
    field->stateStep  = 0;
    field->stateTimer = 0;
}

// Nonmatching
static void func_ov018_020f277c(BattleStage* camera) {
    s32 dx    = camera->targetX - camera->viewX;
    s32 stepX = dx >> 5;
    s32 dz    = camera->targetZ - camera->focusZ;
    s32 dy    = camera->targetY - camera->focusY;
    s32 stepY = dy >> 5;
    s32 stepZ = dz >> 2;

    if (data_ov018_020ff646 & 0x20) {
        stepX = (data_ov018_020ff650 + dx) >> 4;
        stepY = (dy + data_ov018_020ff654 / 2) >> 4;
    }
    if (data_ov018_020ff646 & 0x40) {
        stepX = (data_ov018_020ff650 + dx) >> 4;
        stepY = (data_ov018_020ff64c + dy) >> 4;
        stepZ = (dz + 0x20000) >> 2;
    }
    if (ABS(stepX) < 0x666) {
        stepX = 0;
    }
    if (ABS(stepY) < 0x666) {
        stepY = 0;
    }
    if (ABS(stepZ) < 0x666) {
        stepZ = 0;
    }
    camera->viewX += stepX;
    camera->focusY += stepY;
    camera->focusZ += stepZ;
    camera->viewY = camera->focusZ + (camera->panOffsetY + camera->focusY);

    s32 minX = camera->left + I2F(128);
    s32 maxX = (camera->left - I2F(128)) + camera->width;
    s32 maxY = (camera->top - I2F(76)) + camera->height;
    if (camera->viewX < minX) {
        camera->viewX = minX;
    } else if (camera->viewX > maxX) {
        camera->viewX = maxX;
    }
    if (camera->viewY < I2F(224)) {
        camera->viewY = I2F(224);
    } else if (camera->viewY > maxY) {
        camera->viewY = maxY;
    }
}

static void func_ov018_020f2904(BtlFldBoss00* field) {
    if (field->stateTimer == 0) {
        field->camera->viewX   = gBattle->stages[0].width;
        field->camera->targetX = I2F(256);
    }
    field->stateTimer++;
    if (gBattle->state == 2) {
        func_ov018_020f2768(field, NULL);
    }
}

static void func_ov018_020f296c(BgLayerParams* params, s32 index) {
    *params = data_ov018_020feb94[index];

    params->paletteCount = 15;
}

static s32 BtlFldBoss00_UG_Init(TaskPool* pool, Task* task, void* args) {
    BgLayerParams params;
    BtlFldBoss00* boss  = task->data;
    BattleActor*  actor = gBattle->player;

    MI_CpuSet(boss, 0, sizeof(*boss));
    func_ov018_020f26c4();
    boss->camera = &gBattle->stages[0];
    gBattle->stages[0].flags |= 1;
    BtlStage_SetFieldRect(0, 32, 402, 480, 474);
    BtlStage_SetFieldRect(1, 112, 456, 400, 0x200);
    if ((args == NULL) || (*(u16*)args == 0)) {
        func_ov018_020f296c(&params, 1);
        func_ov018_020f1f70(&boss->layer, &params);
        actor->position.x    = gBattle->stages[0].width / 2;
        actor->position.y    = gBattle->stages[0].height / 2;
        boss->camera->viewX  = boss->camera->targetX;
        boss->camera->focusY = boss->camera->targetY;
        boss->camera->focusZ = boss->camera->targetZ;
        TaskBoss00OBJ_UG_CreateTask();
        func_ov018_020f2768(boss, func_ov018_020f2904);
    } else {
        func_ov018_020f2b44(pool, task, args);
        func_ov018_020f2768(boss, NULL);
    }
    func_ov018_020f26b8(&boss->layer, gBattle->stages[0].viewX - I2F(128), gBattle->stages[0].viewY - I2F(96));
    func_ov018_020f25c4(&boss->layer);
    return 1;
}

static s32 func_ov018_020f2b44(TaskPool* pool, Task* task, void* args) {
    BgLayerParams params;
    BtlFldBoss00* boss = task->data;

    data_ov018_020ff646 &= ~4;
    s32 index = data_ov018_020ff646 & 3;
    if (index >= 2) {
        index--;
    }
    func_ov018_020f296c(&params, index);
    func_ov018_020f1f70(&boss->layer, &params);
    EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 1229);
    return 1;
}

static s32 BtlFldBoss00_UG_Update(TaskPool* pool, Task* task, void* args) {
    BtlFldBoss00* boss = task->data;

    if (gBattle->flags & BATTLE_FLAG_FIELDS_STOPPED) {
        return 0;
    }
    if (boss->state != NULL) {
        boss->state(boss);
    }
    if (data_ov018_020ff646 & 4) {
        func_ov018_020f2538(&boss->layer);
        return func_ov018_020f2b44(pool, task, args);
    }
    func_ov018_020f277c(boss->camera);
    func_ov018_020f26b8(&boss->layer, gBattle->stages[0].viewX - I2F(128), gBattle->stages[0].viewY - I2F(96));
    func_ov018_020f25c4(&boss->layer);
    return 1;
}

static s32 BtlFldBoss00_UG_Render(TaskPool* pool, Task* task, void* args) {
    return 1;
}

static s32 BtlFldBoss00_UG_Destroy(TaskPool* pool, Task* task, void* args) {
    func_ov018_020f2538(&((BtlFldBoss00*)task->data)->layer);
    gBattle->stages[0].flags &= ~1;
    return 1;
}

static s32 BtlFldBoss00_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlFldBoss00_UG_Init,
        .update     = BtlFldBoss00_UG_Update,
        .render     = BtlFldBoss00_UG_Render,
        .cleanup    = BtlFldBoss00_UG_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}
