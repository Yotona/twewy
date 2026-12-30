#include "Battle/BattleRegion.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss04.h"
#include "Display.h"
#include "Engine/EasyTask.h"
#include "Engine/File/DatMgr.h"
#include "Engine/Math/Random.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/ScreenMapper.h"
#include "Engine/Resources/TexVram.h"
#include "FixedPoint.h"
#include <nitro/gx/gx_bgcnt.h>
#include <nitro/mi/cpumem.h>

struct BtlFldBoss04_RG;

typedef void (*BtlFldBoss04RGCallback)(struct BtlFldBoss04_RG*);

typedef struct BtlFldBoss04_RG {
    /* 0x00 */ BattleStage*           unk_00;
    /* 0x04 */ Data*                  unk_04;
    /* 0x08 */ PaletteResource*       unk_08;
    /* 0x0C */ BgResource*            unk_0C;
    /* 0x10 */ ScreenMapEntry         screenMapEntry;
    /* 0x38 */ void*                  unk_38;
    /* 0x3C */ void*                  unk_3C;
    /* 0x40 */ void*                  unk_40;
    /* 0x44 */ s16                    unk_44;
    /* 0x46 */ s16                    unk_46;
    /* 0x48 */ BtlFldBoss04RGCallback unk_48;
} BtlFldBoss04_RG; // Size: 0x4C

static s32 BtlFldBoss04_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlFldBoss04_RG = {"Tsk_BtlFldBoss04_RG", BtlFldBoss04_RG_RunTask, sizeof(BtlFldBoss04_RG)};

static BtlFldBoss04_RG* gBoss04FieldRG;

static void func_ov019_020f9284(BtlFldBoss04_RG* rg, void (*callback)(BtlFldBoss04_RG*)) {
    rg->unk_48 = callback;
    rg->unk_46 = 0;
    rg->unk_44 = 0;
}

static void func_ov019_020f9298(void) {
    Display_InitSubBG0(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 0, 1, 0, 0x4004);
    g_DisplaySettings.engineState[1].bgSettings[0].priority = 3;
    g_DisplaySettings.controls[1].layers |= 1;
}

static void func_ov019_020f92fc(void) {
    g_DisplaySettings.controls[1].layers |= 0xF;
}

static void func_ov019_020f9314(BattleStage* camera) {
    BattleStage* mainCamera = &gBattle->stages[0];
    s32          stepX      = (camera->targetX - camera->viewX) >> 2;
    s32          stepY      = (camera->targetY - camera->focusY) >> 2;
    s32          stepZ      = (camera->targetZ - camera->focusZ) >> 2;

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
    camera->viewX += mainCamera->shakeX + (stepX + camera->shakeX);
    camera->focusY += mainCamera->shakeY + (stepY + camera->shakeY);
    camera->focusZ += mainCamera->shakeZ + (stepZ + camera->shakeZ);
    camera->viewY = camera->focusZ + (camera->panOffsetY + camera->focusY);

    s32 minX = camera->left + I2F(112);
    s32 maxX = (camera->left - I2F(112)) + camera->width;
    s32 maxY = camera->height + (camera->top - I2F(88));
    if (camera->viewX < minX) {
        camera->viewX = minX;
    } else if (camera->viewX > maxX) {
        camera->viewX = maxX;
    }
    if (camera->viewY < I2F(392)) {
        camera->viewY = I2F(392);
    } else if (camera->viewY > maxY) {
        camera->viewY = maxY;
    }
}

static void func_ov019_020f9474(BtlFldBoss04_RG* rg) {
    Display_SetBGOffset(rg->screenMapEntry.engineId, rg->screenMapEntry.bgLayer, rg->unk_00->viewX - I2F(128),
                        rg->unk_00->viewY - I2F(96));
}

static void func_ov019_020f94f4(BtlFldBoss04_RG* rg) {
    if (rg->unk_44 == 0) {
        rg->unk_44 = 100;
    }
    if (rg->unk_44 > 0) {
        func_02026590(&rg->unk_00->panOffsetY, 0, rg->unk_44);
        rg->unk_44--;
    }
    if (rg->unk_44 <= 0) {
        func_ov019_020f9284(rg, NULL);
    }
}

static s32 BtlFldBoss04_RG_Init(TaskPool* pool, Task* task, void* args) {
    BtlFldBoss04_RG* rg = task->data;

    MI_CpuSet(rg, 0, sizeof(*rg));
    rg->unk_00     = &gBattle->stages[1];
    gBoss04FieldRG = rg;
    func_ov019_020f9298();
    Data* data      = DatMgr_LoadRawData(1, NULL, 0, &BtlBoss04_Idens[0]);
    rg->unk_04      = data;
    void* resource  = Data_GetPackEntryData(data, 4);
    void* resource2 = Data_GetPackEntryData(data, 1);
    rg->unk_38      = ((BgResourceData*)Data_GetPackEntryData(data, 2))->payload;
    rg->unk_3C      = ((BgResourceData*)Data_GetPackEntryData(rg->unk_04, 3))->payload;
    rg->unk_08      = PaletteMgr_AllocPalette(g_PaletteManagers[1], resource, 0, 0, 13);
    rg->unk_0C      = BgResMgr_AllocChar32(g_BgResourceManagers[1], resource2,
                                           g_DisplaySettings.engineState[1].bgSettings[0].charBase, 0, 0x7E00);
    func_0200d1d8(&rg->screenMapEntry, 1, 0, NULL, &rg->unk_38, 2, 1);
    func_0200d858(&rg->screenMapEntry, 0, 1, 0);
    if (*(u16*)args == 0) {
        rg->unk_00->viewX  = rg->unk_00->targetX;
        rg->unk_00->focusY = rg->unk_00->targetY;
        rg->unk_00->focusZ = rg->unk_00->targetZ;
        func_ov019_020f9284(rg, func_ov019_020f94f4);
    } else {
        func_ov019_020f9284(rg, NULL);
    }
    func_ov019_020f9474(rg);
    return 1;
}

static s32 BtlFldBoss04_RG_Update(TaskPool* pool, Task* task, void* args) {
    BtlFldBoss04_RG* rg = task->data;

    if (gBattle->flags & BATTLE_FLAG_FIELDS_STOPPED) {
        return 0;
    }
    if (rg->unk_48 != NULL) {
        rg->unk_48(rg);
    }
    func_ov019_020f9314(rg->unk_00);
    return 1;
}

static s32 BtlFldBoss04_RG_Render(TaskPool* pool, Task* task, void* args) {
    BtlFldBoss04_RG* rg = task->data;

    func_ov019_020f9474(rg);
    if (gBoss04LightningFlash) {
        PaletteMgr_SetSource(g_PaletteManagers[1], rg->unk_08, rg->unk_40);
    } else {
        void* resource = Data_GetPackEntryData(rg->unk_04, 4);
        rg->unk_40     = Data_GetPackEntryData(rg->unk_04, RNG_Next(4) + 5);
        PaletteMgr_SetSource(g_PaletteManagers[1], rg->unk_08, resource);
    }
    return 1;
}

static s32 BtlFldBoss04_RG_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlFldBoss04_RG* rg = task->data;

    gBoss04FieldRG = NULL;
    func_ov019_020f92fc();
    BgResMgr_ReleaseChar(g_BgResourceManagers[1], rg->unk_0C);
    PaletteMgr_ReleaseResource(g_PaletteManagers[1], rg->unk_08);
    ScreenMapper_UnbindLayer(1, 0);
    DatMgr_ReleaseData(rg->unk_04);
    return 1;
}

static s32 BtlFldBoss04_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlFldBoss04_RG_Init,
        .update     = BtlFldBoss04_RG_Update,
        .render     = BtlFldBoss04_RG_Render,
        .cleanup    = BtlFldBoss04_RG_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}

s32 func_ov019_020f98e0(void) {
    if (gBoss04FieldRG != NULL) {
        return 1;
    }
    return 0;
}
