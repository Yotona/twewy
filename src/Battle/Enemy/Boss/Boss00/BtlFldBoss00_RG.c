#include "Battle/Enemy/Boss/Boss00.h"
#include "Engine/Resources/BgResMgr.h"

const BinIdentifier data_ov018_020fea58 = {3, data_ov018_020ff3d8};

const TaskStages data_ov018_020fea60 = {
    func_ov018_020f1be4,
    func_ov018_020f1db0,
    func_ov018_020f1e58,
    func_ov018_020f1e60,
};

const BgLayerParams data_ov018_020fea70[4] = {
    {0, 1, 2, 0, 0, 1, (BinIdentifier*)&data_ov018_020fea58, 1, 0, 0, 5, 1, 3, 2, 0, 4, 0, 0, 0, 0x10, 0, 0, 0},
    {0, 1, 2, 0, 0, 1, (BinIdentifier*)&data_ov018_020fea58, 2, 0, 0, 5, 1, 3, 2, 0, 4, 0, 0, 0, 0x10, 0, 0, 0},
    {0, 1, 2, 0, 0, 1, (BinIdentifier*)&data_ov018_020fea58, 3, 0, 0, 5, 1, 3, 2, 0, 4, 0, 0, 0, 0x10, 0, 0, 0},
    {0, 1, 2, 0, 0, 1, (BinIdentifier*)&data_ov018_020fea58, 4, 0, 0, 5, 1, 3, 2, 0, 4, 0, 0, 0, 0x10, 0, 0, 0},
};

const TaskHandle data_ov018_020feb70 = {data_ov018_020ff3c0, func_ov018_020f1e90, 0xC8};

char data_ov018_020ff3c0[24] = "Task_BtlFldBoss00_RG";

char data_ov018_020ff3d8[32] = "Apl_Mor/Grp_BtlFldBoss00_RG.bin";

u16 data_ov018_020ff640;
u16 data_ov018_020ff646;
u16 data_ov018_020ff642;
u16 data_ov018_020ff644;
u16 data_ov018_020ff648[2];

BgResource* func_ov018_020f1080(s32 arg0, s32 arg1, void* arg2, s32 arg3, u32 arg4, u32 arg5) {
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

void func_ov018_020f1118(BgLayer* bg, BgLayerParams* params) {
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
            func_ov018_020f1080(g_DisplaySettings.engineState[bg->params.engine].bgSettings[bg->params.bgLayer].bgMode,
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
            func_ov018_020f1080(g_DisplaySettings.engineState[bg->params.engine].bgSettings[bg->params.subBgLayer].bgMode,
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

void func_ov018_020f16e0(BgLayer* bg) {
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

void func_ov018_020f176c(BgLayer* bg) {
    if ((bg->params.subCharIndex != 0) && (bg->params.unk_2E != 0)) {
        Display_SetBGOffset(bg->screenMap.engineId, bg->screenMap.bgLayer, bg->offsetX, bg->offsetY);
        Display_SetBGOffset(bg->subScreenMap.engineId, bg->subScreenMap.bgLayer, bg->offsetX - 0x100000, bg->offsetY);
    }
}

void func_ov018_020f1860(BgLayer* bg, s32 offsetX, s32 offsetY) {
    bg->offsetX = offsetX;
    bg->offsetY = offsetY;
}

void func_ov018_020f186c(void) {
    Display_InitSubBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_256, 0, 1, 0, 0x4084);
    Display_InitSubBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_256, 2, 3, 1, 0x428C);
    g_DisplaySettings.controls[1].layers |= 6;
    g_DisplaySettings.engineState[1].bgSettings[1].priority = 2;
    g_DisplaySettings.engineState[1].bgSettings[2].priority = 2;
}

void func_ov018_020f1910(BtlFldBoss00* arg0, BtlFldBoss00Callback arg1) {
    arg0->state      = arg1;
    arg0->stateStep  = 0;
    arg0->stateTimer = 0;
}

void func_ov018_020f1924(BtlFldBoss00* arg0) {
    s16 temp_r1;

    if (arg0->stateTimer == 0) {
        arg0->camera->panOffsetY = -0x48000;
        arg0->stateTimer         = 0x64;
    }
    temp_r1 = arg0->stateTimer;
    if ((s32)temp_r1 > 0) {
        func_02026590(&arg0->camera->panOffsetY, 0, (u16)temp_r1);
        arg0->stateTimer = (s16)(arg0->stateTimer - 1);
    }
    if ((s32)(arg0->stateTimer) > 0) {
        return;
    }
    func_ov018_020f1910((void*)arg0, func_ov018_020f19a0);
}

void func_ov018_020f19a0(BtlFldBoss00* arg0) {
    Boss00AttackSpawn spawn;

    s16 temp_r0_2;

    switch (arg0->stateStep) {
        case 0:
            if (RNG_Next(0xB4U) != 0) {
                return;
            }
            if (RNG_Next(2U) != 0) {
                spawn.position.x = -0x10000;
                spawn.position.y = 0x1C000;
            } else {
                spawn.position.x = 0xC6000;
                spawn.position.y = -0x4000;
            }
            spawn.position.z = 0;
            spawn.direction  = 0;
            spawn.unk_0E     = 0;
            EasyTask_CreateTask(&gBattle->subPool, &data_ov018_020ff2c0, NULL, 0, NULL, &spawn);
            arg0->stateStep = 1;
            return;
        case 1:
            temp_r0_2 = arg0->stateTimer;
            if ((s32)temp_r0_2 <= 0xC) {
                arg0->stateTimer = (s16)(temp_r0_2 + 1);
                return;
            }
            arg0->stateStep  = 0;
            arg0->stateTimer = 0;
            return;
    }
}

void func_ov018_020f1a90(BattleStage* camera) {
    s32 stepX = (camera->targetX - camera->viewX) >> 2;
    s32 stepY = (camera->targetY - camera->focusY) >> 2;
    s32 stepZ = (camera->targetZ - camera->focusZ) >> 2;
    s32 minX;
    s32 maxX;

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

    minX = camera->left + 0x80000;
    maxX = 0x180000 - camera->left;
    if (camera->viewX < minX) {
        camera->viewX = minX;
    } else if (camera->viewX > maxX) {
        camera->viewX = maxX;
    }
    if (camera->viewY < 0x180000) {
        camera->viewY = 0x180000;
    } else if (camera->viewY > 0x1A0000) {
        camera->viewY = 0x1A0000;
    }
}

void func_ov018_020f1b94(BgLayerParams* params, s32 index) {
    *params              = data_ov018_020fea70[index];
    params->engine       = 1;
    params->wrapV        = 1;
    params->paletteCount = 0xF;
}

s32 func_ov018_020f1be4(TaskPool* pool, Task* task, void* args) {
    BgLayerParams     params;
    Boss00AttackSpawn spawn;

    BattleStage*  temp_ip;
    BattleStage*  temp_ip_2;
    BattleStage*  temp_r2;
    BattleStage*  temp_r3;
    BtlFldBoss00* boss;

    boss = task->data;
    MI_CpuSet((void*)boss, 0U, 0xC8U);
    func_ov018_020f186c();
    boss->camera = &gBattle->stages[1];
    gBattle->stages[1].flags |= 1;
    if ((args == NULL) || (*(u16*)args == 0)) {
        func_ov018_020f1b94(&params, 3);
        func_ov018_020f1118(&boss->layer, &params);
        *(s16*)&data_ov018_020ff644 = 0;
        data_ov018_020ff640         = 0;
        *(s16*)&data_ov018_020ff642 = 0;
        temp_r3                     = boss->camera;
        temp_r3->viewX              = (s32)(temp_r3->targetX);
        temp_ip                     = boss->camera;
        temp_ip->focusY             = (s32)(temp_ip->targetY);
        temp_ip_2                   = boss->camera;
        temp_ip_2->focusZ           = (s32)(temp_ip_2->targetZ);
        spawn.position.x            = 0x40000;
        EasyTask_CreateTask(&gBattle->subPool, &data_ov018_020ff2cc, NULL, 0, NULL, &spawn);
        spawn.position.x = 0xC0000;
        EasyTask_CreateTask(&gBattle->subPool, &data_ov018_020ff2cc, NULL, 0, NULL, &spawn);
        func_ov018_020f1910((void*)boss, func_ov018_020f1924);
    } else {
        func_ov018_020f1d68(pool, task, args);
        func_ov018_020f1910((void*)boss, func_ov018_020f19a0);
    }
    temp_r2 = boss->camera;
    func_ov018_020f1860(&boss->layer, temp_r2->viewX - 0x80000, temp_r2->viewY - 0x60000);
    func_ov018_020f176c(&boss->layer);
    return 1;
}

s32 func_ov018_020f1d68(TaskPool* pool, Task* task, void* args) {
    BgLayerParams params;

    BtlFldBoss00* boss;

    boss                = task->data;
    data_ov018_020ff646 = (u16)(data_ov018_020ff646 & ~8);
    func_ov018_020f1b94(&params, data_ov018_020ff646 & 3);
    func_ov018_020f1118(&boss->layer, &params);
    return 1;
}

s32 func_ov018_020f1db0(TaskPool* pool, Task* task, void* args) {
    BtlFldBoss00Callback temp_r1;
    BattleStage*         temp_r2;
    BtlFldBoss00*        boss;

    boss = task->data;
    if (gBattle->flags & 0x1000) {
        return 0;
    }
    temp_r1 = boss->state;
    if (temp_r1 != NULL) {
        temp_r1(boss);
    }
    if (data_ov018_020ff646 & 8) {
        func_ov018_020f16e0(&boss->layer);
        func_ov018_020f1d68(pool, task, args);
    }
    func_ov018_020f1a90(boss->camera);
    temp_r2 = boss->camera;
    func_ov018_020f1860(&boss->layer, temp_r2->viewX - 0x80000, temp_r2->viewY - 0x60000);
    func_ov018_020f176c(&boss->layer);
    return 1;
}

s32 func_ov018_020f1e58(TaskPool* pool, Task* task, void* args) {
    return 1;
}

s32 func_ov018_020f1e60(TaskPool* pool, Task* task, void* args) {
    func_ov018_020f16e0(&((BtlFldBoss00*)task->data)->layer);
    gBattle->stages[1].flags &= ~1;
    return 1;
}

s32 func_ov018_020f1e90(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov018_020fea60;
    return stages.iter[arg3](pool, task, arg2);
}
