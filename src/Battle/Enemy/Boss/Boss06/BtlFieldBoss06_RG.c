#include "Battle/BattleRegion.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss06.h"
#include "Battle/Enemy/Boss/BossField.h"
#include "Battle/Enemy/BtlEnmAnim.h"
#include "Display.h"
#include "Engine/Core/DMA.h"
#include "Engine/EasyTask.h"
#include "Engine/File/DatMgr.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/ScreenMapper.h"
#include "Engine/Resources/TexVram.h"
#include "FixedPoint.h"
#include <nitro/gx/gx_bgcnt.h>
#include <nitro/mi/cpumem.h>

typedef BtlBossFieldRG BtlFieldBoss06_RG;

static s32 BtlFieldBoss06_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlFieldBoss06_RG = {"Tsk_BtlFieldBoss06_RG", BtlFieldBoss06_RG_RunTask, sizeof(BtlFieldBoss06_RG)};

static const BattleAnimLayerFrame data_ov021_020f7840[4] = {
    {2,  1, 22, 0},
    {2,  3, 23, 0},
    {2,  5, 24, 0},
    {0, -1,  0, 0},
};

static const BattleAnimLayerFrame data_ov021_020f7860[4] = {
    {2,  2, 22, 0},
    {2,  4, 23, 0},
    {2,  6, 24, 0},
    {0, -1,  0, 0},
};

static void func_ov021_020f44c4(BtlFieldBoss06_RG* rg, void (*callback)(BtlFieldBoss06_RG*)) {
    rg->unk_D4 = callback;
    rg->unk_D2 = 0;
    rg->unk_D0 = 0;
}

static void func_ov021_020f44d8(void) {
    Display_InitSubBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 0, 1, 0, 0x4004);
    Display_InitSubBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 2, 3, 1, 0x420C);
    g_DisplaySettings.engineState[1].bgSettings[1].priority = 2;
    g_DisplaySettings.engineState[1].bgSettings[2].priority = 3;
    g_DisplaySettings.controls[1].layers                    = ((g_DisplaySettings.controls[1].layers & ~1) | 6) & ~8;
}

static void func_ov021_020f458c(BattleStage* camera) {
    s32 stepY = (camera->targetY - camera->focusY) >> 2;
    s32 stepZ = (camera->targetZ - camera->focusZ) >> 2;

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
    camera->focusY += stepY;
    camera->focusZ += stepZ;
    camera->viewY = camera->focusZ + (camera->panOffsetY + camera->focusY);
    if (camera->viewY < I2F(376)) {
        camera->viewY = I2F(376);
    } else if (camera->viewY > I2F(408)) {
        camera->viewY = I2F(408);
    }
}

static void func_ov021_020f4630(BtlFieldBoss06_RG* rg) {
    Display_SetBGOffset(rg->screenMapEntrys[0].engineId, rg->screenMapEntrys[0].bgLayer, rg->unk_00->viewX - I2F(128),
                        rg->unk_00->viewY - I2F(336));
    Display_SetBGOffset(rg->screenMapEntrys[1].engineId, rg->screenMapEntrys[1].bgLayer, rg->unk_00->viewX - I2F(128),
                        rg->unk_00->viewY - I2F(312));
}

static void func_ov021_020f4724(BtlFieldBoss06_RG* rg) {
    if (rg->unk_D0 == 0) {
        rg->unk_00->panOffsetY = -0x48000;
        rg->unk_D0             = 100;
    }
    if (rg->unk_D0 > 0) {
        func_02026590(&rg->unk_00->panOffsetY, 0, rg->unk_D0);
        rg->unk_D0--;
    }
    if (rg->unk_D0 <= 0) {
        func_ov021_020f44c4(rg, NULL);
    }
}

// Nonmatching
static s32 BtlFieldBoss06_RG_Init(TaskPool* pool, Task* task, void* args) {
    BtlFieldBoss06_RG* rg = task->data;
    Data*              data;
    Data*              data2;
    BattleStage*       camera = &gBattle->stages[1];

    func_ov021_020f44d8();
    MI_CpuSet(rg, 0, sizeof(*rg));
    rg->unk_00 = &gBattle->stages[1];
    gBattle->stages[1].flags |= 1;
    rg->unk_CC = 0;
    data       = DatMgr_LoadPackEntry(1, NULL, 0, &BtlBoss06_Idens[15], 1, 0);
    rg->unk_1C = BgResMgr_AllocChar32(g_BgResourceManagers[1], Data_GetPackEntryData(data, 1),
                                      g_DisplaySettings.engineState[1].bgSettings[1].charBase, 0, 0x7FC0);
    data2      = DatMgr_LoadPackEntry(1, NULL, 0, &BtlBoss06_Idens[19], 1, 0);
    rg->unk_20 = BgResMgr_AllocChar32(g_BgResourceManagers[1], Data_GetPackEntryData(data2, 1),
                                      g_DisplaySettings.engineState[1].bgSettings[2].charBase, 0, 0x78A0);
    DMA_Flush();
    DatMgr_ReleaseData(data);
    DatMgr_ReleaseData(data2);
    Data* data3     = DatMgr_LoadPackEntry(1, NULL, 0, &BtlBoss06_Idens[15], 2, 0);
    rg->unk_0C      = data3;
    rg->unk_14      = PaletteMgr_AllocPalette(g_PaletteManagers[1], Data_GetPackEntryData(data3, 7), 0, 15, 1);
    Data* data4     = DatMgr_LoadPackEntry(1, NULL, 0, &BtlBoss06_Idens[19], 3, 0);
    rg->unk_10      = data4;
    rg->unk_18      = PaletteMgr_AllocPalette(g_PaletteManagers[1], Data_GetPackEntryData(data4, 1), 0, 0, 15);
    Data* data5     = DatMgr_LoadPackEntry(1, NULL, 0, &BtlBoss06_Idens[15], 2, 0);
    rg->unk_04      = data5;
    rg->tiles[0][0] = ((BgResourceData*)(Data_GetPackEntryData(data5, 1)))->payload;
    rg->tiles[0][1] = ((BgResourceData*)(Data_GetPackEntryData(rg->unk_04, 2)))->payload;
    func_0200d1d8(&rg->screenMapEntrys[0], 1, 1, NULL, &rg->tiles[0][0], 2, 1);
    func_0200d858(&rg->screenMapEntrys[0], 1, 1, 0);
    BtlEnmAnim_LayerInitLoaded(&rg->animations[0], NULL, 0, 1, 0, 0);
    BtlEnmAnim_LayerInitLoaded(&rg->animations[1], NULL, 0, 1, 0, 0);
    BtlEnmAnim_LayerInit(&rg->animations[0], &BtlBoss06_Idens[15], &rg->screenMapEntrys[0], &rg->tiles[0][0],
                         data_ov021_020f7840);
    BtlEnmAnim_LayerInit(&rg->animations[1], &BtlBoss06_Idens[15], &rg->screenMapEntrys[0], &rg->tiles[0][1],
                         data_ov021_020f7860);
    Data* data6     = DatMgr_LoadPackEntry(1, NULL, 0, &BtlBoss06_Idens[19], 2, 0);
    rg->unk_08      = data6;
    rg->tiles[1][0] = ((BgResourceData*)(Data_GetPackEntryData(data6, 1)))->payload;
    rg->tiles[1][1] = ((BgResourceData*)(Data_GetPackEntryData(rg->unk_08, 2)))->payload;
    func_0200d1d8(&rg->screenMapEntrys[1], 1, 2, NULL, &rg->tiles[1][0], 2, 1);
    func_0200d858(&rg->screenMapEntrys[1], 0, 0, 0);
    gBattle->stages[1].flags = 0;
    BtlStage_SetFieldRect(1, 112, 280, 400, 504);
    if ((args != NULL) && (*(u16*)args != 0)) {
        func_ov021_020f44c4(rg, NULL);
    } else {
        BtlStage_SetCameraTarget(1, camera->width / 2, camera->height / 2, 0);
        camera->panOffsetY = 0;
        camera->viewX      = camera->targetX;
        camera->focusY     = camera->targetY;
        camera->focusZ     = camera->targetZ;
        camera->viewY      = camera->focusZ + (camera->panOffsetY + camera->focusY);
        func_ov021_020f44c4(rg, func_ov021_020f4724);
    }
    func_ov021_020f4630(rg);
    return 1;
}

static s32 BtlFieldBoss06_RG_Update(TaskPool* pool, Task* task, void* args) {
    BtlFieldBoss06_RG* rg = task->data;

    if (gBattle->flags & BATTLE_FLAG_FIELDS_STOPPED) {
        return 0;
    }
    if (rg->unk_D4 != NULL) {
        rg->unk_D4(rg);
    }
    BtlEnmAnim_LayerUpdate(&rg->animations[0]);
    BtlEnmAnim_LayerUpdate(&rg->animations[1]);
    func_ov021_020f458c(rg->unk_00);
    func_ov021_020f4630(rg);
    return 1;
}

static s32 BtlFieldBoss06_RG_Render(TaskPool* pool, Task* task, void* args) {
    return 1;
}

static s32 BtlFieldBoss06_RG_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlFieldBoss06_RG* rg = task->data;

    BgResMgr_ReleaseChar(g_BgResourceManagers[1], rg->unk_1C);
    BgResMgr_ReleaseChar(g_BgResourceManagers[1], rg->unk_20);
    PaletteMgr_ReleaseResource(g_PaletteManagers[1], rg->unk_14);
    PaletteMgr_ReleaseResource(g_PaletteManagers[1], rg->unk_18);
    ScreenMapper_UnbindLayer(1, 1);
    ScreenMapper_UnbindLayer(1, 2);
    BtlEnmAnim_LayerRelease(&rg->animations[0]);
    BtlEnmAnim_LayerRelease(&rg->animations[1]);
    DatMgr_ReleaseData(rg->unk_04);
    DatMgr_ReleaseData(rg->unk_08);
    DatMgr_ReleaseData(rg->unk_0C);
    DatMgr_ReleaseData(rg->unk_10);
    rg->unk_00->flags &= ~1;
    return 1;
}

static s32 BtlFieldBoss06_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlFieldBoss06_RG_Init,
        .update     = BtlFieldBoss06_RG_Update,
        .render     = BtlFieldBoss06_RG_Render,
        .cleanup    = BtlFieldBoss06_RG_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}
