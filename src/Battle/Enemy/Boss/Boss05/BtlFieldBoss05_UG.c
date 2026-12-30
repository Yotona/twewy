#include "Battle/BattleRegion.h"
#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss05.h"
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
#include <nitro/math.h>
#include <nitro/mi/cpumem.h>

struct BtlFieldBoss05_UG;

typedef void (*BtlFieldBoss05UGCallback)(struct BtlFieldBoss05_UG*);

typedef struct BtlFieldBoss05_UG {
    /* 0x00 */ BattleStage*             unk_00;
    /* 0x04 */ Data*                    unk_04;
    /* 0x08 */ Data*                    unk_08;
    /* 0x0C */ PaletteResource*         unk_0C;
    /* 0x10 */ s32                      unk_10;
    /* 0x14 */ s32                      unk_14;
    /* 0x18 */ ScreenMapEntry           screenMapEntrys[2];
    /* 0x68 */ void*                    tiles[2][2];
    /* 0x78 */ s16                      unk_78;
    /* 0x7A */ s16                      unk_7A;
    /* 0x7C */ BtlFieldBoss05UGCallback state;
} BtlFieldBoss05_UG; // Size: 0x80

static s32 BtlFieldBoss05_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlFieldBoss05_UG = {"Tsk_BtlFieldBoss05_UG", BtlFieldBoss05_UG_RunTask, sizeof(BtlFieldBoss05_UG)};

static void func_ov020_020f54c0(void) {
    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 0, 1, 0, 0x4004);
    Display_InitMainBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 2, 3, 1, 0x420C);
    g_DisplaySettings.engineState[0].bgSettings[1].priority = 2;
    g_DisplaySettings.engineState[0].bgSettings[2].priority = 2;
    g_DisplaySettings.controls[0].layers                    = (g_DisplaySettings.controls[0].layers | 6) & ~8;
    Display_Commit();
}

static void func_ov020_020f556c(BtlFieldBoss05_UG* ug, void (*state)(BtlFieldBoss05_UG*)) {
    ug->state  = state;
    ug->unk_7A = 0;
    ug->unk_78 = 0;
}

static void func_ov020_020f5580(BattleStage* camera) {
    s32 stepX = (camera->targetX - camera->viewX) >> 5;
    s32 stepY = (camera->targetY - camera->focusY) >> 5;
    s32 stepZ = (camera->targetZ - camera->focusZ) >> 2;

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
    s32 minY = camera->top + I2F(96) + camera->viewTop;
    s32 maxY = (camera->top - I2F(96)) + camera->height;
    if (camera->viewX < minX) {
        camera->viewX = minX;
    } else if (camera->viewX > maxX) {
        camera->viewX = maxX;
    }
    if (camera->viewY < minY) {
        camera->viewY = minY;
    } else if (camera->viewY > maxY) {
        camera->viewY = maxY;
    }
    camera->viewX += camera->shakeX;
    camera->viewY += camera->shakeY + camera->shakeZ;
}

static void func_ov020_020f56c0(BtlFieldBoss05_UG* ug) {
    Display_SetBGOffset(ug->screenMapEntrys[0].engineId, ug->screenMapEntrys[0].bgLayer, ug->unk_00->viewX - I2F(128),
                        ug->unk_00->viewY - I2F(96));
    Display_SetBGOffset(ug->screenMapEntrys[1].engineId, ug->screenMapEntrys[1].bgLayer, ug->unk_00->viewX - I2F(384),
                        ug->unk_00->viewY - I2F(96));
}

static void func_ov020_020f57b4(BtlFieldBoss05_UG* ug) {
    if (ug->unk_78 == 0) {
        ug->unk_78 = 100;
    }
    if (ug->unk_78 > 0) {
        func_02026590(&ug->unk_00->panOffsetY, 0, ug->unk_78);
        ug->unk_78--;
    }
    if (ug->unk_78 <= 0) {
        func_ov020_020f556c(ug, NULL);
    }
}

// Nonmatching
static s32 BtlFieldBoss05_UG_Init(TaskPool* pool, Task* task, void* args) {
    s32                charBlock;
    BtlFieldBoss05_UG* ug     = task->data;
    BattleStage*       camera = &gBattle->stages[0];

    MI_CpuSet(ug, 0, sizeof(*ug));
    func_ov020_020f54c0();
    ug->unk_00 = camera;
    camera->flags |= 1;
    Data* data      = DatMgr_LoadPackEntry(1, NULL, 0, &BtlBoss05_Idens[4], 1, 0);
    Data* data2     = DatMgr_LoadPackEntry(1, NULL, 0, &BtlBoss05_Idens[4], 2, 0);
    void* resource  = Data_GetPackEntryData(data, 1);
    void* resource2 = Data_GetPackEntryData(data2, 1);
    if (gBattle->encounterId == 20) {
        ug->unk_10 = BgResMgr_AllocChar32(*g_BgResourceManagers, resource,
                                          g_DisplaySettings.engineState[0].bgSettings[2].charBase, 0, 0x7FC0);
        charBlock  = BgResMgr_AllocChar32(*g_BgResourceManagers, resource2,
                                          g_DisplaySettings.engineState[0].bgSettings[1].charBase, 0, 0x8000);
    } else {
        ug->unk_10 = BgResMgr_AllocChar32(*g_BgResourceManagers, resource,
                                          g_DisplaySettings.engineState[0].bgSettings[1].charBase, 0, 0x7FC0);
        charBlock  = BgResMgr_AllocChar32(*g_BgResourceManagers, resource2,
                                          g_DisplaySettings.engineState[0].bgSettings[2].charBase, 0, 0x8000);
    }
    ug->unk_14 = charBlock;
    DMA_Flush();
    DatMgr_ReleaseData(data2);
    DatMgr_ReleaseData(data);
    Data* data3 = DatMgr_LoadPackEntry(1, NULL, 0, &BtlBoss05_Idens[4], 5, 0);
    ug->unk_08  = data3;
    ug->unk_0C  = PaletteMgr_AllocPalette(*g_PaletteManagers, Data_GetPackEntryData(data3, 1), 0, 0, 1);
    if (gBattle->encounterId == 20) {
        Data* data4     = DatMgr_LoadPackEntry(1, NULL, 0, &BtlBoss05_Idens[4], 4, 0);
        ug->unk_04      = data4;
        ug->tiles[0][0] = ((BgResourceData*)(Data_GetPackEntryData(data4, 2)))->payload;
        ug->tiles[0][1] = ((BgResourceData*)(Data_GetPackEntryData(ug->unk_04, 4)))->payload;
        ug->tiles[1][0] = ((BgResourceData*)(Data_GetPackEntryData(ug->unk_04, 1)))->payload;
        ug->tiles[1][1] = ((BgResourceData*)(Data_GetPackEntryData(ug->unk_04, 3)))->payload;
    } else {
        Data* data5     = DatMgr_LoadPackEntry(1, NULL, 0, &BtlBoss05_Idens[4], 3, 0);
        ug->unk_04      = data5;
        ug->tiles[0][0] = ((BgResourceData*)(Data_GetPackEntryData(data5, 1)))->payload;
        ug->tiles[0][1] = ((BgResourceData*)(Data_GetPackEntryData(ug->unk_04, 3)))->payload;
        ug->tiles[1][0] = ((BgResourceData*)(Data_GetPackEntryData(ug->unk_04, 2)))->payload;
        ug->tiles[1][1] = ((BgResourceData*)(Data_GetPackEntryData(ug->unk_04, 4)))->payload;
    }
    func_0200d1d8(&ug->screenMapEntrys[0], 0, 1, NULL, &ug->tiles[0][0], 1, 2);
    func_0200d1d8(&ug->screenMapEntrys[1], 0, 2, NULL, &ug->tiles[1][0], 1, 2);
    func_0200d858(&ug->screenMapEntrys[0], 0, 0, 0);
    func_0200d858(&ug->screenMapEntrys[1], 0, 0, 0);
    gBattle->stages[0].flags = 0;
    BtlStage_SetFieldRect(0, 64, 96, 448, 480);
    camera->floorTop   = I2F(128);
    camera->floorSlope = FX_Atan2Idx(0, 384);
    camera->viewTop    = 0;
    if ((args != NULL) && (*(u16*)args != 0)) {
        func_ov020_020f556c(ug, NULL);
    } else {
        BattleActor* mainActor = gBattle->player;
        mainActor->position.x  = gBattle->stages[0].width / 2;
        mainActor->position.y  = (gBattle->stages[0].height / 2) + I2F(128);
        mainActor->position.z  = 0;
        BtlStage_SetCameraTarget(0, mainActor->position.x, mainActor->position.y, 0);
        camera->panOffsetY = -I2F(128);
        camera->viewX      = camera->targetX;
        camera->focusY     = camera->targetY;
        camera->focusZ     = camera->targetZ;
        camera->viewY      = camera->focusZ + (camera->panOffsetY + camera->focusY);
        func_ov020_020f556c(ug, func_ov020_020f57b4);
    }
    func_ov020_020f56c0(ug);
    return 1;
}

static s32 BtlFieldBoss05_UG_Update(TaskPool* pool, Task* task, void* args) {
    BtlFieldBoss05_UG* ug = task->data;

    if (gBattle->flags & BATTLE_FLAG_FIELDS_STOPPED) {
        return 0;
    }
    if (ug->state != NULL) {
        ug->state(ug);
    }
    func_ov020_020f5580(ug->unk_00);
    func_ov020_020f56c0(ug);
    return 1;
}

static s32 BtlFieldBoss05_UG_Render(TaskPool* pool, Task* task, void* args) {
    return 1;
}

static s32 BtlFieldBoss05_UG_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlFieldBoss05_UG* ug = task->data;

    BgResMgr_ReleaseChar(*g_BgResourceManagers, ug->unk_10);
    BgResMgr_ReleaseChar(*g_BgResourceManagers, ug->unk_14);
    PaletteMgr_ReleaseResource(*g_PaletteManagers, ug->unk_0C);
    ScreenMapper_UnbindLayer(0, 1);
    ScreenMapper_UnbindLayer(0, 2);
    DatMgr_ReleaseData(ug->unk_04);
    DatMgr_ReleaseData(ug->unk_08);
    ug->unk_00->flags &= ~1;
    return 1;
}

static s32 BtlFieldBoss05_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlFieldBoss05_UG_Init,
        .update     = BtlFieldBoss05_UG_Update,
        .render     = BtlFieldBoss05_UG_Render,
        .cleanup    = BtlFieldBoss05_UG_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}
