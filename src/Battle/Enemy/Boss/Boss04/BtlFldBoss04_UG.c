#include "Battle/BattleRegion.h"
#include "Battle/Core/BtlActor.h"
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
#include <nitro/fx.h>
#include <nitro/fx/fx_division.h>
#include <nitro/fx/fx_matrix.h>
#include <nitro/gx/gx_bgcnt.h>
#include <nitro/math.h>
#include <nitro/mi/cpumem.h>

struct BtlFldBoss04_UG;

typedef void (*BtlFldBoss04UGCallback)(struct BtlFldBoss04_UG*);

typedef struct BtlFldBoss04_UG {
    /* 0x00 */ BattleStage*           unk_00;
    /* 0x04 */ Data*                  unk_04;
    /* 0x08 */ PaletteResource*       unk_08;
    /* 0x0C */ BgResource*            unk_0C;
    /* 0x10 */ ScreenMapEntry         screenMapEntry;
    /* 0x38 */ void*                  unk_38;
    /* 0x3C */ void*                  unk_3C;
    /* 0x40 */ void*                  unk_40;
    /* 0x44 */ void*                  unk_44;
    /* 0x48 */ void*                  unk_48;
    /* 0x4C */ s16                    unk_4C;
    /* 0x4E */ s16                    unk_4E;
    /* 0x50 */ BtlFldBoss04UGCallback unk_50;
} BtlFldBoss04_UG; // Size: 0x54

static s32 BtlFldBoss04_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlFldBoss04_UG = {"Tsk_BtlFldBoss04_UG", BtlFldBoss04_UG_RunTask, sizeof(BtlFldBoss04_UG)};

static BtlFldBoss04_UG* gBoss04FieldUG;

static void func_ov019_020f98fc(BtlFldBoss04_UG* ug, void (*callback)(BtlFldBoss04_UG*)) {
    ug->unk_50 = callback;
    ug->unk_4E = 0;
    ug->unk_4C = 0;
}

static void func_ov019_020f9910(void) {
    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 0, 1, 0, 0x4004);
    g_DisplaySettings.engineState[0].bgSettings[1].priority = 3;
    g_DisplaySettings.controls[0].layers |= 2;
}

static void func_ov019_020f9974(void) {
    g_DisplaySettings.controls[0].layers |= 0xE;
}

// Nonmatching
static void func_ov019_020f998c(BattleStage* camera) {
    BattleActor* gauge      = gBattle->player;
    s32          gaugeY     = gauge->position.y;
    fx32         scale      = FX_Divide(0x40000, camera->height);
    s32          targetZ    = FX_Mul(scale, gaugeY) - 0x40000;
    s32          halfHeight = gauge->radius / 2;

    if (camera->targetY < camera->top + FX32_CONVERT(halfHeight)) {
        camera->targetY = camera->top + FX32_CONVERT(halfHeight);
    }
    camera->targetZ = -I2F(40);
    s32 stepY       = camera->targetY - camera->focusY;
    s32 stepX       = camera->targetX - camera->viewX;
    s32 stepZ       = targetZ + (camera->targetZ - camera->focusZ);
    if (stepY > 0) {
        stepY >>= 3;
    } else {
        stepY >>= 5;
    }
    stepX >>= 5;
    if (stepZ > 0) {
        stepZ >>= 3;
    } else {
        stepZ >>= 5;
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
    s32 maxY = (camera->top - I2F(96)) + camera->height;
    if (camera->viewX < minX) {
        camera->viewX = minX;
    } else if (camera->viewX > maxX) {
        camera->viewX = maxX;
    }
    if (camera->viewY < I2F(336)) {
        camera->viewY = I2F(336);
    } else if (camera->viewY > maxY) {
        camera->viewY = maxY;
    }
    camera->viewX += camera->shakeX;
    camera->viewY += camera->shakeY + camera->shakeZ;
}

static void func_ov019_020f9bb0(BtlFldBoss04_UG* ug) {
    Display_SetBGOffset(ug->screenMapEntry.engineId, ug->screenMapEntry.bgLayer, ug->unk_00->viewX - I2F(128),
                        ug->unk_00->viewY - I2F(96));
}

static void func_ov019_020f9c30(BtlFldBoss04_UG* ug) {
    if (ug->unk_4C == 0) {
        ug->unk_4C = 100;
    }
    if (ug->unk_4C > 0) {
        func_02026590(&ug->unk_00->panOffsetY, 0, ug->unk_4C);
        ug->unk_4C--;
    }
    if (ug->unk_4C <= 0) {
        EasyTask_CreateTask(&gBattle->commonPool, &Tsk_BtlBoss04_Lightning, NULL, 0, NULL, NULL);
        func_ov019_020f98fc(ug, NULL);
    }
}

static s32 BtlFldBoss04_UG_Init(TaskPool* pool, Task* task, void* args) {
    BtlFldBoss04_UG* ug = task->data;

    MI_CpuSet(ug, 0, sizeof(*ug));
    ug->unk_00     = &gBattle->stages[0];
    gBoss04FieldUG = ug;
    func_ov019_020f9910();
    Data* data      = DatMgr_LoadRawData(1, NULL, 0, &BtlBoss04_Idens[1]);
    ug->unk_04      = data;
    void* resource  = Data_GetPackEntryData(data, 6);
    void* resource2 = Data_GetPackEntryData(data, 1);
    ug->unk_38      = ((BgResourceData*)Data_GetPackEntryData(data, 2))->payload;
    ug->unk_3C      = ((BgResourceData*)Data_GetPackEntryData(ug->unk_04, 3))->payload;
    ug->unk_40      = ((BgResourceData*)Data_GetPackEntryData(ug->unk_04, 4))->payload;
    ug->unk_44      = ((BgResourceData*)Data_GetPackEntryData(ug->unk_04, 5))->payload;
    ug->unk_08      = PaletteMgr_AllocPalette(*g_PaletteManagers, resource, 0, 0, 13);
    ug->unk_0C      = BgResMgr_AllocChar32(*g_BgResourceManagers, resource2,
                                           g_DisplaySettings.engineState[0].bgSettings[1].charBase, 0, 0x6CE0);
    func_0200d1d8(&ug->screenMapEntry, 0, 1, NULL, &ug->unk_38, 2, 2);
    func_0200d858(&ug->screenMapEntry, 0, 0, 0);
    if (*(u16*)args == 0) {
        ug->unk_00->viewX  = ug->unk_00->targetX;
        ug->unk_00->focusY = ug->unk_00->targetY;
        ug->unk_00->focusZ = ug->unk_00->targetZ;
        func_ov019_020f98fc(ug, func_ov019_020f9c30);
    } else {
        ug->unk_00->panOffsetY = 0;
        func_ov019_020f98fc(ug, NULL);
        if (!(gBattle->flags & BATTLE_FLAG_SANDSTORM)) {
            EasyTask_CreateTask(&gBattle->commonPool, &Tsk_BtlBoss04_Lightning, NULL, 0, NULL, NULL);
        }
    }
    func_ov019_020f9bb0(ug);
    EasyTask_CreateTask(&gBattle->commonPool, &Tsk_BtlBoss04_Rain, NULL, 0, NULL, NULL);
    return 1;
}

static s32 BtlFldBoss04_UG_Update(TaskPool* pool, Task* task, void* args) {
    BtlFldBoss04_UG* ug = task->data;

    if (gBattle->flags & BATTLE_FLAG_FIELDS_STOPPED) {
        return 0;
    }
    if (ug->unk_50 != NULL) {
        ug->unk_50(ug);
    }
    func_ov019_020f998c(ug->unk_00);
    return 1;
}

static s32 BtlFldBoss04_UG_Render(TaskPool* pool, Task* task, void* args) {
    BtlFldBoss04_UG* ug = task->data;

    func_ov019_020f9bb0(ug);
    if (gBoss04LightningFlash) {
        PaletteMgr_SetSource(*g_PaletteManagers, ug->unk_08, ug->unk_48);
    } else {
        void* resource = Data_GetPackEntryData(ug->unk_04, 6);
        ug->unk_48     = Data_GetPackEntryData(ug->unk_04, RNG_Next(4) + 7);
        PaletteMgr_SetSource(*g_PaletteManagers, ug->unk_08, resource);
    }
    return 1;
}

static s32 BtlFldBoss04_UG_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlFldBoss04_UG* ug = task->data;

    gBoss04FieldUG = NULL;
    func_ov019_020f9974();
    BgResMgr_ReleaseChar(*g_BgResourceManagers, ug->unk_0C);
    PaletteMgr_ReleaseResource(*g_PaletteManagers, ug->unk_08);
    ScreenMapper_UnbindLayer(0, 1);
    DatMgr_ReleaseData(ug->unk_04);
    return 1;
}

static s32 BtlFldBoss04_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlFldBoss04_UG_Init,
        .update     = BtlFldBoss04_UG_Update,
        .render     = BtlFldBoss04_UG_Render,
        .cleanup    = BtlFldBoss04_UG_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}

s32 func_ov019_020fa11c(void) {
    if (gBoss04FieldUG != NULL) {
        return 1;
    }
    return 0;
}
