#include "Battle/Enemy/Boss/Boss00.h"
#include "Engine/Resources/BgResMgr.h"
#include <nitro/math.h>

const BinIdentifier data_ov018_020feb7c = {3, data_ov018_020ff40c};

const TaskStages data_ov018_020feb84 = {
    func_ov018_020f29b0,
    func_ov018_020f2ba8,
    func_ov018_020f2c5c,
    func_ov018_020f2c64,
};

const BgLayerParams data_ov018_020feb94[3] = {
    {0, 1, 2, 0, 0, 1, (BinIdentifier*)&data_ov018_020feb7c, 1, 0, 0, 7, 1, 4, 2, 3, 5, 6, 0, 0, 0x10, 0, 0, 0},
    {0, 1, 2, 0, 0, 1, (BinIdentifier*)&data_ov018_020feb7c, 2, 0, 0, 7, 1, 4, 2, 3, 5, 6, 0, 0, 0x10, 0, 0, 0},
    {0, 1, 2, 0, 0, 1, (BinIdentifier*)&data_ov018_020feb7c, 3, 0, 0, 7, 1, 4, 2, 3, 5, 6, 0, 0, 0x10, 0, 0, 0},
};

const TaskHandle data_ov018_020fec54 = {data_ov018_020ff3f8, func_ov018_020f2c98, 0xC8};

char data_ov018_020ff3f8[20] = "Tsk_BtlFldBoss00_UG";

char data_ov018_020ff40c[32] = "Apl_Mor/Grp_BtlFldBoss00_UG.bin";

s32 data_ov018_020ff650;
s32 data_ov018_020ff654;
s32 data_ov018_020ff64c;

BgResource* func_ov018_020f1ed8(s32 arg0, s32 arg1, void* arg2, s32 arg3, u32 arg4, u32 arg5) {
    switch (arg0) {
        case 0:
            return BgResMgr_AllocChar32(g_BgResourceManagers[arg1], arg2, arg3, arg4, arg5);
        case 1:
            return BgResMgr_AllocChar64(g_BgResourceManagers[arg1], arg2, arg3, arg4, arg5);
        case 2:
            return BgResMgr_AllocCharExtended(g_BgResourceManagers[arg1], arg2, arg3, arg4, arg5);
        default:
            return NULL;
    }
}

void func_ov018_020f1f70(BgLayer* bg, BgLayerParams* params) {
    MI_CpuSet(bg, 0, sizeof(BgLayer));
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
                                params->engine, charData, charBase, 0, (u32)charSize);
    }
    if (params->subCharIndex != 0) {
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
                                params->engine, charData, charBase, 0, (u32)charSize);
    }

    if ((params->unk_2C == 0) && (params->unk_2E == 0)) {
        Display_SetBGOffset(params->engine, params->bgLayer, 0, 0);
        bg->screenRes =
            BgResMgr_AllocScreen(g_BgResourceManagers[params->engine], Data_GetPackEntryData(bg->data, params->screenIndex),
                                 g_DisplaySettings.engineState[params->engine].bgSettings[params->bgLayer].screenBase,
                                 g_DisplaySettings.engineState[params->engine].bgSettings[params->bgLayer].screenSizeText);
        return;
    }

    if ((params->subCharIndex != 0) && (params->unk_2C == 0) && (params->unk_2E != 0)) {
        bg->tiles[0] = ((BgResourceData*)Data_GetPackEntryData(bg->data, params->screenIndex))->payload;
        bg->tiles[2] = ((BgResourceData*)Data_GetPackEntryData(bg->data, params->unk_2E))->payload;
        func_0200d1d8(&bg->screenMap, params->engine, params->bgLayer, 0, &bg->tiles[0], 1, 1);
        func_0200d1d8(&bg->subScreenMap, params->engine, params->subBgLayer, 0, &bg->tiles[2], 1, 1);
        func_0200d858(&bg->screenMap, params->wrapH, params->wrapV, 0);
        func_0200d858(&bg->subScreenMap, params->wrapH, params->wrapV, 0);
        return;
    }

    bg->tiles[0] = ((BgResourceData*)Data_GetPackEntryData(bg->data, params->screenIndex))->payload;
    bg->tiles[1] = ((BgResourceData*)Data_GetPackEntryData(bg->data, params->unk_2C))->payload;
    bg->tiles[2] = ((BgResourceData*)Data_GetPackEntryData(bg->data, params->unk_2E))->payload;
    bg->tiles[3] = ((BgResourceData*)Data_GetPackEntryData(bg->data, params->unk_30))->payload;
    func_0200d1d8(&bg->screenMap, params->engine, params->bgLayer, 0, &bg->tiles[0], 1, 2);
    func_0200d1d8(&bg->subScreenMap, params->engine, params->subBgLayer, 0, &bg->tiles[2], 1, 2);
    func_0200d858(&bg->screenMap, params->wrapH, params->wrapV, 0);
    func_0200d858(&bg->subScreenMap, params->wrapH, params->wrapV, 0);
}

void func_ov018_020f2538(BgLayer* bg) {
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

void func_ov018_020f25c4(BgLayer* bg) {
    if ((bg->params.subCharIndex != 0) && (bg->params.unk_2E != 0)) {
        Display_SetBGOffset(bg->screenMap.engineId, bg->screenMap.bgLayer, bg->offsetX, bg->offsetY);
        Display_SetBGOffset(bg->subScreenMap.engineId, bg->subScreenMap.bgLayer, bg->offsetX - 0x100000, bg->offsetY);
    }
}

void func_ov018_020f26b8(BgLayer* bg, s32 offsetX, s32 offsetY) {
    bg->offsetX = offsetX;
    bg->offsetY = offsetY;
}

void func_ov018_020f26c4(void) {
    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 0, 1, 0, 0x4004);
    Display_InitMainBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 2, 3, 1, 0x420C);
    g_DisplaySettings.controls[0].layers |= 6;
    g_DisplaySettings.engineState[0].bgSettings[1].priority = 2;
    g_DisplaySettings.engineState[0].bgSettings[2].priority = 2;
}

void func_ov018_020f2768(BtlFldBoss00* arg0, BtlFldBoss00Callback arg1) {
    arg0->state      = arg1;
    arg0->stateStep  = 0;
    arg0->stateTimer = 0;
}

void func_ov018_020f277c(BattleStage* camera) {
    s32 dx    = camera->targetX - camera->viewX;
    s32 dy    = camera->targetY - camera->focusY;
    s32 dz    = camera->targetZ - camera->focusZ;
    s32 stepX = dx >> 5;
    s32 stepY = dy >> 5;
    s32 stepZ = dz >> 2;
    s32 minX;
    s32 maxX;
    s32 maxY;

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

    minX = camera->left + 0x80000;
    maxX = (camera->left - 0x80000) + camera->width;
    maxY = (camera->top - 0x4C000) + camera->height;
    if (camera->viewX < minX) {
        camera->viewX = minX;
    } else if (camera->viewX > maxX) {
        camera->viewX = maxX;
    }
    if (camera->viewY < 0xE0000) {
        camera->viewY = 0xE0000;
    } else if (camera->viewY > maxY) {
        camera->viewY = maxY;
    }
}

void func_ov018_020f2904(BtlFldBoss00* arg0) {
    if (arg0->stateTimer == 0) {
        arg0->camera->viewX   = (s32)gBattle->stages[0].width;
        arg0->camera->targetX = 0x100000;
    }
    arg0->stateTimer = (s16)(arg0->stateTimer + 1);
    if (gBattle->state != 2) {
        return;
    }
    func_ov018_020f2768((void*)arg0, NULL);
}

void func_ov018_020f296c(BgLayerParams* params, s32 index) {
    *params = data_ov018_020feb94[index];

    params->paletteCount = 0xF;
}

s32 func_ov018_020f29b0(TaskPool* pool, Task* task, void* args) {
    BgLayerParams params;

    BattleStage*  temp_r1;
    BattleStage*  temp_r1_2;
    BattleStage*  temp_r1_3;
    BtlFldBoss00* boss;
    BattleActor*  actor;

    boss  = task->data;
    actor = gBattle->player;
    MI_CpuSet((void*)boss, 0U, 0xC8U);
    func_ov018_020f26c4();
    boss->camera = &gBattle->stages[0];
    gBattle->stages[0].flags |= 1;
    BtlStage_SetFieldRect(0, 0x20, 0x192, 0x1E0, 0x1DA);
    BtlStage_SetFieldRect(1, 0x70, 0x1C8, 0x190, 0x200);
    if ((args == NULL) || (*(u16*)args == 0)) {
        func_ov018_020f296c(&params, 1);
        func_ov018_020f1f70(&boss->layer, &params);
        actor->position.x = (s32)((gBattle->stages[0].width / 2));
        actor->position.y = (s32)((gBattle->stages[0].height / 2));
        temp_r1           = boss->camera;
        temp_r1->viewX    = (s32)(temp_r1->targetX);
        temp_r1_2         = boss->camera;
        temp_r1_2->focusY = (s32)(temp_r1_2->targetY);
        temp_r1_3         = boss->camera;
        temp_r1_3->focusZ = (s32)(temp_r1_3->targetZ);
        func_ov018_020fe424();
        func_ov018_020f2768((void*)boss, func_ov018_020f2904);
    } else {
        func_ov018_020f2b44(pool, task, args);
        func_ov018_020f2768((void*)boss, NULL);
    }
    func_ov018_020f26b8(&boss->layer, gBattle->stages[0].viewX - 0x80000, gBattle->stages[0].viewY - 0x60000);
    func_ov018_020f25c4(&boss->layer);
    return 1;
}

s32 func_ov018_020f2b44(TaskPool* pool, Task* task, void* args) {
    BgLayerParams params;

    s32           var_r1;
    BtlFldBoss00* boss;

    boss = task->data;
    data_ov018_020ff646 &= ~4;
    var_r1 = data_ov018_020ff646 & 3;
    if (var_r1 >= 2) {
        var_r1 -= 1;
    }
    func_ov018_020f296c(&params, var_r1);
    func_ov018_020f1f70(&boss->layer, &params);
    EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x4CD);
    return 1;
}

s32 func_ov018_020f2ba8(TaskPool* pool, Task* task, void* args) {
    BtlFldBoss00Callback temp_r1;
    BtlFldBoss00*        boss;

    boss = task->data;
    if (gBattle->flags & 0x1000) {
        return 0;
    }
    temp_r1 = boss->state;
    if (temp_r1 != NULL) {
        temp_r1(boss);
    }
    if (data_ov018_020ff646 & 4) {
        func_ov018_020f2538(&boss->layer);
        return func_ov018_020f2b44(pool, task, args);
    }
    func_ov018_020f277c(boss->camera);
    func_ov018_020f26b8(&boss->layer, gBattle->stages[0].viewX - 0x80000, gBattle->stages[0].viewY - 0x60000);
    func_ov018_020f25c4(&boss->layer);
    return 1;
}

s32 func_ov018_020f2c5c(TaskPool* pool, Task* task, void* args) {
    return 1;
}

s32 func_ov018_020f2c64(TaskPool* pool, Task* task, void* args) {
    func_ov018_020f2538(&((BtlFldBoss00*)task->data)->layer);
    gBattle->stages[0].flags &= ~1;
    return 1;
}

s32 func_ov018_020f2c98(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov018_020feb84;
    return stages.iter[arg3](pool, task, arg2);
}
