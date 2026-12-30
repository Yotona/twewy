#include "Battle/BattleRegion.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss00.h"
#include "Display.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include "Engine/File/DatMgr.h"
#include "Engine/Math/Random.h"
#include "Engine/Resources/BgLayer.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/ScreenMapper.h"
#include "Engine/Resources/TexVram.h"
#include "FixedPoint.h"
#include <nitro/gx/gx_bgcnt.h>
#include <nitro/mi/cpumem.h>

static void func_ov018_020f19a0(BtlFldBoss00* field);
static s32  func_ov018_020f1d68(TaskPool* pool, Task* task, void* args);
static s32  BtlFldBoss00_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const BinIdentifier data_ov018_020fea58 = {3, "Apl_Mor/Grp_BtlFldBoss00_RG.bin"};

static const BgLayerParams data_ov018_020fea70[4] = {
    {0, 1, 2, 0, 0, 1, (BinIdentifier*)&data_ov018_020fea58, 1, 0, 0, 5, 1, 3, 2, 0, 4, 0, 0, 0, 16, 0, 0, 0},
    {0, 1, 2, 0, 0, 1, (BinIdentifier*)&data_ov018_020fea58, 2, 0, 0, 5, 1, 3, 2, 0, 4, 0, 0, 0, 16, 0, 0, 0},
    {0, 1, 2, 0, 0, 1, (BinIdentifier*)&data_ov018_020fea58, 3, 0, 0, 5, 1, 3, 2, 0, 4, 0, 0, 0, 16, 0, 0, 0},
    {0, 1, 2, 0, 0, 1, (BinIdentifier*)&data_ov018_020fea58, 4, 0, 0, 5, 1, 3, 2, 0, 4, 0, 0, 0, 16, 0, 0, 0},
};

const TaskHandle Tsk_BtlFldBoss00_RG = {"Task_BtlFldBoss00_RG", BtlFldBoss00_RG_RunTask, sizeof(BtlFldBoss00)};

u16 data_ov018_020ff646 = 0;
u16 data_ov018_020ff644 = 0;
u16 data_ov018_020ff642 = 0;
u16 data_ov018_020ff640 = 0;

static BgResource* func_ov018_020f1080(s32 kind, s32 index, void* charData, s32 charBase, u32 offset, u32 size) {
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
static void func_ov018_020f1118(BgLayer* bg, BgLayerParams* params) {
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
            func_ov018_020f1080(g_DisplaySettings.engineState[bg->params.engine].bgSettings[bg->params.bgLayer].bgMode,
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
            func_ov018_020f1080(g_DisplaySettings.engineState[bg->params.engine].bgSettings[bg->params.subBgLayer].bgMode,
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

static void func_ov018_020f16e0(BgLayer* bg) {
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

static void func_ov018_020f176c(BgLayer* bg) {
    if (bg->params.subCharIndex && bg->params.unk_2E) {
        Display_SetBGOffset(bg->screenMap.engineId, bg->screenMap.bgLayer, bg->offsetX, bg->offsetY);
        Display_SetBGOffset(bg->subScreenMap.engineId, bg->subScreenMap.bgLayer, bg->offsetX - I2F(256), bg->offsetY);
    }
}

static void func_ov018_020f1860(BgLayer* bg, s32 offsetX, s32 offsetY) {
    bg->offsetX = offsetX;
    bg->offsetY = offsetY;
}

static void func_ov018_020f186c(void) {
    Display_InitSubBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_256, 0, 1, 0, 0x4084);
    Display_InitSubBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_256, 2, 3, 1, 0x428C);
    g_DisplaySettings.controls[1].layers |= 6;
    g_DisplaySettings.engineState[1].bgSettings[1].priority = 2;
    g_DisplaySettings.engineState[1].bgSettings[2].priority = 2;
}

static void func_ov018_020f1910(BtlFldBoss00* field, BtlFldBoss00Callback state) {
    field->state      = state;
    field->stateStep  = 0;
    field->stateTimer = 0;
}

static void func_ov018_020f1924(BtlFldBoss00* field) {
    if (field->stateTimer == 0) {
        field->camera->panOffsetY = -I2F(72);
        field->stateTimer         = 100;
    }
    if (field->stateTimer > 0) {
        func_02026590(&field->camera->panOffsetY, 0, (u16)field->stateTimer);
        field->stateTimer--;
    }
    if (field->stateTimer <= 0) {
        func_ov018_020f1910(field, func_ov018_020f19a0);
    }
}

static void func_ov018_020f19a0(BtlFldBoss00* field) {
    Boss00AttackSpawn spawn;

    switch (field->stateStep) {
        case 0:
            if (RNG_Next(180) == 0) {
                if (RNG_Next(2)) {
                    spawn.position.x = -I2F(16);
                    spawn.position.y = I2F(28);
                } else {
                    spawn.position.x = I2F(198);
                    spawn.position.y = -I2F(4);
                }
                spawn.position.z = 0;
                spawn.direction  = 0;
                spawn.unk_0E     = 0;
                EasyTask_CreateTask(&gBattle->subPool, &Tsk_TaskBoss00_Spark, NULL, 0, NULL, &spawn);
                field->stateStep = 1;
            }
            break;
        case 1:
            if (field->stateTimer <= 12) {
                field->stateTimer++;
                return;
            }
            field->stateStep  = 0;
            field->stateTimer = 0;
            return;
    }
}

static void func_ov018_020f1a90(BattleStage* camera) {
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
    s32 maxX = I2F(384) - camera->left;
    if (camera->viewX < minX) {
        camera->viewX = minX;
    } else if (camera->viewX > maxX) {
        camera->viewX = maxX;
    }
    if (camera->viewY < I2F(384)) {
        camera->viewY = I2F(384);
    } else if (camera->viewY > I2F(416)) {
        camera->viewY = I2F(416);
    }
}

static void func_ov018_020f1b94(BgLayerParams* params, s32 index) {
    *params              = data_ov018_020fea70[index];
    params->engine       = 1;
    params->wrapV        = 1;
    params->paletteCount = 15;
}

static s32 BtlFldBoss00_RG_Init(TaskPool* pool, Task* task, void* args) {
    BgLayerParams     params;
    Boss00AttackSpawn spawn;
    BtlFldBoss00*     boss = task->data;

    MI_CpuSet(boss, 0, sizeof(*boss));
    func_ov018_020f186c();
    boss->camera = &gBattle->stages[1];
    gBattle->stages[1].flags |= 1;
    if ((args == NULL) || (*(u16*)args == 0)) {
        func_ov018_020f1b94(&params, 3);
        func_ov018_020f1118(&boss->layer, &params);
        data_ov018_020ff644  = 0;
        data_ov018_020ff640  = 0;
        data_ov018_020ff642  = 0;
        boss->camera->viewX  = boss->camera->targetX;
        boss->camera->focusY = boss->camera->targetY;
        boss->camera->focusZ = boss->camera->targetZ;
        spawn.position.x     = I2F(64);
        EasyTask_CreateTask(&gBattle->subPool, &Tsk_Boss00Light_RG, NULL, 0, NULL, &spawn);
        spawn.position.x = I2F(192);
        EasyTask_CreateTask(&gBattle->subPool, &Tsk_Boss00Light_RG, NULL, 0, NULL, &spawn);
        func_ov018_020f1910(boss, func_ov018_020f1924);
    } else {
        func_ov018_020f1d68(pool, task, args);
        func_ov018_020f1910(boss, func_ov018_020f19a0);
    }
    func_ov018_020f1860(&boss->layer, boss->camera->viewX - I2F(128), boss->camera->viewY - I2F(96));
    func_ov018_020f176c(&boss->layer);
    return 1;
}

static s32 func_ov018_020f1d68(TaskPool* pool, Task* task, void* args) {
    BgLayerParams params;
    BtlFldBoss00* boss = task->data;

    data_ov018_020ff646 &= ~8;
    func_ov018_020f1b94(&params, data_ov018_020ff646 & 3);
    func_ov018_020f1118(&boss->layer, &params);
    return 1;
}

static s32 BtlFldBoss00_RG_Update(TaskPool* pool, Task* task, void* args) {
    BtlFldBoss00* boss = task->data;

    if (gBattle->flags & BATTLE_FLAG_FIELDS_STOPPED) {
        return 0;
    }
    if (boss->state != NULL) {
        boss->state(boss);
    }
    if (data_ov018_020ff646 & 8) {
        func_ov018_020f16e0(&boss->layer);
        func_ov018_020f1d68(pool, task, args);
    }
    func_ov018_020f1a90(boss->camera);
    func_ov018_020f1860(&boss->layer, boss->camera->viewX - I2F(128), boss->camera->viewY - I2F(96));
    func_ov018_020f176c(&boss->layer);
    return 1;
}

static s32 BtlFldBoss00_RG_Render(TaskPool* pool, Task* task, void* args) {
    return 1;
}

static s32 BtlFldBoss00_RG_Destroy(TaskPool* pool, Task* task, void* args) {
    func_ov018_020f16e0(&((BtlFldBoss00*)task->data)->layer);
    gBattle->stages[1].flags &= ~1;
    return 1;
}

static s32 BtlFldBoss00_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlFldBoss00_RG_Init,
        .update     = BtlFldBoss00_RG_Update,
        .render     = BtlFldBoss00_RG_Render,
        .cleanup    = BtlFldBoss00_RG_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}
