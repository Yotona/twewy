#include "Battle/BattleRegion.h"
#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlCollision.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss06.h"
#include "Display.h"
#include "Engine/Core/DMA.h"
#include "Engine/Core/System.h"
#include "Engine/EasyTask.h"
#include "Engine/File/DatMgr.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/ScreenMapper.h"
#include "Engine/Resources/TexVram.h"
#include "FixedPoint.h"
#include <nitro/g3.h>
#include <nitro/gx/gx_bgcnt.h>
#include <nitro/math.h>
#include <nitro/mi/cpumem.h>

struct BtlFieldBoss06_UG;

typedef void (*BtlFieldBoss06UGCallback)(struct BtlFieldBoss06_UG*);

typedef struct BtlFieldBoss06_UG {
    /* 0x00 */ BattleStage*              unk_00;
    /* 0x04 */ Data*                     unk_04;
    /* 0x08 */ Data*                     unk_08;
    /* 0x0C */ Data*                     unk_0C;
    /* 0x10 */ void*                     unk_10;
    /* 0x14 */ void*                     unk_14;
    /* 0x18 */ PaletteResource*          palettes[4];
    /* 0x28 */ PaletteResource*          unk_28;
    /* 0x2C */ BgResource*               charResources[2];
    /* 0x34 */ ScreenMapEntry            screenMapEntrys[3];
    /* 0xAC */ void*                     tiles[3][4];
    /* 0xDC */ BattleCollider            motions[4];
    /* 0x1AC */ s16                      unk_1AC;
    /* 0x1AE */ s16                      unk_1AE;
    /* 0x1B0 */ BtlFieldBoss06UGCallback state;
    /* 0x1B4 */ s32                      paletteFlags[4];
} BtlFieldBoss06_UG; // Size: 0x1C4

static s32 BtlFieldBoss06_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlFieldBoss06_UG = {"Tsk_BtlFieldBoss06_UG", BtlFieldBoss06_UG_RunTask, sizeof(BtlFieldBoss06_UG)};

static BtlFieldBoss06_UG* gBoss06FieldUG;

void func_ov021_020f4d94(u16 index) {
    if (SysControl.frameCount & 1) {
        PaletteMgr_ReleaseResource(*g_PaletteManagers, gBoss06FieldUG->palettes[index]);
        gBoss06FieldUG->palettes[index] =
            PaletteMgr_AllocPaletteNoProto(*g_PaletteManagers, gBoss06FieldUG->unk_14, 0, index + 1, 1);
        gBoss06FieldUG->paletteFlags[index] = 1;
    } else {
        PaletteMgr_ReleaseResource(*g_PaletteManagers, gBoss06FieldUG->palettes[index]);
        gBoss06FieldUG->palettes[index] =
            PaletteMgr_AllocPaletteNoProto(*g_PaletteManagers, gBoss06FieldUG->unk_10, 0, index + 1, 1);
        gBoss06FieldUG->paletteFlags[index] = 0;
    }
}

void func_ov021_020f4e94(u16 index) {
    if (gBoss06FieldUG->paletteFlags[index]) {
        PaletteMgr_ReleaseResource(*g_PaletteManagers, gBoss06FieldUG->palettes[index]);
        gBoss06FieldUG->palettes[index] =
            PaletteMgr_AllocPaletteNoProto(*g_PaletteManagers, gBoss06FieldUG->unk_10, 0, index + 1, 1);
        gBoss06FieldUG->paletteFlags[index] = 0;
    }
}

static void func_ov021_020f4f24(void) {
    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 0, 1, 0, 0x4004);
    Display_InitMainBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 2, 1, 1, 0x4204);
    Display_InitMainBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 4, 3, 1, 0x440C);
    g_DisplaySettings.engineState[0].bgSettings[1].priority = 2;
    g_DisplaySettings.engineState[0].bgSettings[2].priority = 2;
    g_DisplaySettings.engineState[0].bgSettings[3].priority = 3;
    g_DisplaySettings.controls[0].layers |= 0xF;
    G3X_AlphaBlend(TRUE);
    g_DisplaySettings.engineState[0].blendMode = 1;
    Display_SetBlendLayers(0, 1, 62);
    Display_SetBlendCoeffs(0, 6, 10);
    g_DisplaySettings.engineState[0].windowOutside        = 31;
    g_DisplaySettings.engineState[0].windowOutsideEffects = 0;
    Display_Commit();
}

static void func_ov021_020f504c(BtlFieldBoss06_UG* ug, void (*state)(BtlFieldBoss06_UG*)) {
    ug->state   = state;
    ug->unk_1AE = 0;
    ug->unk_1AC = 0;
}

static void func_ov021_020f5064(BattleStage* camera) {
    s32 stepX;
    s32 stepY;
    s32 stepZ;

    if (gBoss06PatternStep < 8) {
        stepX = (camera->targetX - camera->viewX) >> 5;
        stepY = (camera->targetY - camera->focusY) >> 5;
        stepZ = (camera->targetZ - camera->focusZ) >> 2;
    } else {
        stepX = camera->targetX - camera->viewX;
        stepY = camera->targetY - camera->focusY;
        stepZ = camera->targetZ - camera->focusZ;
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

static void func_ov021_020f51e4(BtlFieldBoss06_UG* ug) {
    Display_SetBGOffset(ug->screenMapEntrys[0].engineId, ug->screenMapEntrys[0].bgLayer, ug->unk_00->viewX - I2F(176),
                        ug->unk_00->viewY - I2F(176));
    Display_SetBGOffset(ug->screenMapEntrys[1].engineId, ug->screenMapEntrys[1].bgLayer, ug->unk_00->viewX - I2F(176),
                        ug->unk_00->viewY - I2F(176));
    Display_SetBGOffset(ug->screenMapEntrys[2].engineId, ug->screenMapEntrys[2].bgLayer, ug->unk_00->viewX - I2F(128),
                        ug->unk_00->viewY - I2F(96));
}

static void func_ov021_020f534c(BtlFieldBoss06_UG* ug) {
    BattleList* list2 = BtlCollision_GetLayerList(4);
    BattleList* list  = BtlCollision_GetLayerList(0);

    BtlCollision_CollideAll(list2, list);
    BattleCollider* motion = BtlList_GetHead(list);
    while (motion != NULL) {
        if (motion->hitLayers & 0x10) {
            if (gBattle->player != NULL) {
                gBattle->player->position.x += motion->pushX;
                gBattle->player->position.y += motion->pushY;
            }
        }
        motion = BtlList_GetNext(&motion->node);
    }
}

static void func_ov021_020f53ec(BtlFieldBoss06_UG* ug) {
    if (ug->unk_1AC == 0) {
        ug->unk_1AC = 100;
    }
    if (ug->unk_1AC > 0) {
        func_02026590(&ug->unk_00->panOffsetY, 0, ug->unk_1AC);
        ug->unk_1AC--;
    }
    if (ug->unk_1AC <= 0) {
        func_ov021_020f504c(ug, NULL);
    }
}

// Nonmatching
static s32 BtlFieldBoss06_UG_Init(TaskPool* pool, Task* task, void* args) {
    BtlFieldBoss06_UG* ug = task->data;
    s32                i;
    BattleStage*       camera;
    s32                j;

    camera = &gBattle->stages[0];
    MI_CpuSet(ug, 0, sizeof(*ug));
    func_ov021_020f4f24();
    gBoss06FieldUG = ug;
    for (i = 0; i < 4; i++) {
        ug->paletteFlags[i] = 0;
    }
    ug->unk_00 = camera;
    camera->flags |= 1;
    Data* data           = DatMgr_LoadPackEntry(1, NULL, 0, &BtlBoss06_Idens[16], 1, 0);
    ug->unk_04           = data;
    ug->charResources[0] = BgResMgr_AllocChar32(*g_BgResourceManagers, Data_GetPackEntryData(data, 1),
                                                g_DisplaySettings.engineState[0].bgSettings[1].charBase, 0, 0x5F00);
    Data* data2          = DatMgr_LoadPackEntry(1, NULL, 0, &BtlBoss06_Idens[20], 1, 0);
    ug->unk_08           = data2;
    ug->charResources[1] = BgResMgr_AllocChar32(*g_BgResourceManagers, Data_GetPackEntryData(data2, 1),
                                                g_DisplaySettings.engineState[0].bgSettings[3].charBase, 0, 0x7F20);
    DMA_Flush();
    DatMgr_ReleaseData(ug->unk_04);
    DatMgr_ReleaseData(ug->unk_08);
    Data* data3    = DatMgr_LoadPackEntry(1, NULL, 0, &BtlBoss06_Idens[16], 2, 0);
    ug->unk_04     = data3;
    void* resource = Data_GetPackEntryData(data3, 9);
    ug->unk_10     = resource;
    for (j = 0; j < 4; j++) {
        PaletteResource** palettes = &ug->palettes[j];
        *palettes                  = PaletteMgr_AllocPaletteNoProto(*g_PaletteManagers, ug->unk_10, 0, j + 1, 1);
    }
    ug->unk_14      = Data_GetPackEntryData(ug->unk_04, 10);
    Data* data4     = DatMgr_LoadPackEntry(1, NULL, 0, &BtlBoss06_Idens[20], 3, 0);
    ug->unk_08      = data4;
    ug->unk_28      = PaletteMgr_AllocPalette(*g_PaletteManagers, Data_GetPackEntryData(data4, 1), 0, 0, 1);
    ug->tiles[0][0] = ((BgResourceData*)(Data_GetPackEntryData(ug->unk_04, 1)))->payload;
    ug->tiles[0][1] = ((BgResourceData*)(Data_GetPackEntryData(ug->unk_04, 2)))->payload;
    ug->tiles[0][2] = ((BgResourceData*)(Data_GetPackEntryData(ug->unk_04, 3)))->payload;
    ug->tiles[0][3] = ((BgResourceData*)(Data_GetPackEntryData(ug->unk_04, 4)))->payload;
    ug->tiles[1][0] = ((BgResourceData*)(Data_GetPackEntryData(ug->unk_04, 5)))->payload;
    ug->tiles[1][1] = ((BgResourceData*)(Data_GetPackEntryData(ug->unk_04, 6)))->payload;
    ug->tiles[1][2] = ((BgResourceData*)(Data_GetPackEntryData(ug->unk_04, 7)))->payload;
    ug->tiles[1][3] = ((BgResourceData*)(Data_GetPackEntryData(ug->unk_04, 8)))->payload;
    func_0200d1d8(&ug->screenMapEntrys[0], 0, 1, NULL, &ug->tiles[0][0], 2, 2);
    func_0200d1d8(&ug->screenMapEntrys[1], 0, 2, NULL, &ug->tiles[1][0], 2, 2);
    func_0200d858(&ug->screenMapEntrys[0], 0, 0, 0);
    func_0200d858(&ug->screenMapEntrys[1], 0, 0, 0);
    Data* data5     = DatMgr_LoadPackEntry(1, NULL, 0, &BtlBoss06_Idens[20], 2, 0);
    ug->unk_0C      = data5;
    ug->tiles[2][0] = ((BgResourceData*)(Data_GetPackEntryData(data5, 1)))->payload;
    ug->tiles[2][1] = ((BgResourceData*)(Data_GetPackEntryData(ug->unk_0C, 2)))->payload;
    ug->tiles[2][2] = ((BgResourceData*)(Data_GetPackEntryData(ug->unk_0C, 3)))->payload;
    ug->tiles[2][3] = ((BgResourceData*)(Data_GetPackEntryData(ug->unk_0C, 4)))->payload;
    func_0200d1d8(&ug->screenMapEntrys[2], 0, 3, NULL, &ug->tiles[2][0], 2, 2);
    func_0200d858(&ug->screenMapEntrys[2], 0, 0, 0);
    gBattle->stages[0].flags = 0;
    BtlStage_SetFieldRect(0, 64, 96, 448, 480);
    camera->floorTop   = I2F(128);
    camera->floorSlope = FX_Atan2Idx(0, 384);
    camera->viewTop    = 0;
    if ((args != NULL) && (*(u16*)args != 0)) {
        func_ov021_020f504c(ug, NULL);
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
        func_ov021_020f504c(ug, func_ov021_020f53ec);
    }
    func_ov021_020f51e4(ug);
    BtlCollision_Add(&ug->motions[0], 4, 136, 96);
    BtlCollision_SetPosition(&ug->motions[0], 0, camera->floorTop + I2F(48), 0);
    BtlCollision_Add(&ug->motions[1], 4, 136, 96);
    BtlCollision_SetPosition(&ug->motions[1], camera->width, camera->floorTop + I2F(48), 0);
    BtlCollision_Add(&ug->motions[2], 4, 96, 96);
    BtlCollision_SetPosition(&ug->motions[2], 0, camera->floorTop + I2F(104), 0);
    BtlCollision_Add(&ug->motions[3], 4, 96, 96);
    BtlCollision_SetPosition(&ug->motions[3], camera->width, camera->floorTop + I2F(104), 0);
    return 1;
}

static s32 BtlFieldBoss06_UG_Update(TaskPool* pool, Task* task, void* args) {
    BtlFieldBoss06_UG* ug = task->data;

    if (gBattle->flags & BATTLE_FLAG_FIELDS_STOPPED) {
        return 0;
    }
    if (ug->state != NULL) {
        ug->state(ug);
    }
    func_ov021_020f534c(ug);
    func_ov021_020f5064(ug->unk_00);
    func_ov021_020f51e4(ug);
    return 1;
}

static s32 BtlFieldBoss06_UG_Render(TaskPool* pool, Task* task, void* args) {
    return 1;
}

static s32 BtlFieldBoss06_UG_Destroy(TaskPool* pool, Task* task, void* args) {
    s32                i;
    BtlFieldBoss06_UG* ug;
    s32                j;

    ug = task->data;
    for (i = 0; i < 4; i++) {
        BtlCollision_Remove(&ug->motions[i]);
    }
    BgResMgr_ReleaseChar(*g_BgResourceManagers, ug->charResources[0]);
    BgResMgr_ReleaseChar(*g_BgResourceManagers, ug->charResources[1]);
    for (j = 0; j < 4; j++) {
        PaletteMgr_ReleaseResource(*g_PaletteManagers, ug->palettes[j]);
    }
    PaletteMgr_ReleaseResource(*g_PaletteManagers, ug->unk_28);
    ScreenMapper_UnbindLayer(0, 1);
    ScreenMapper_UnbindLayer(0, 2);
    ScreenMapper_UnbindLayer(0, 3);
    DatMgr_ReleaseData(ug->unk_04);
    DatMgr_ReleaseData(ug->unk_08);
    DatMgr_ReleaseData(ug->unk_0C);
    ug->unk_00->flags &= ~1;
    return 1;
}

static s32 BtlFieldBoss06_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlFieldBoss06_UG_Init,
        .update     = BtlFieldBoss06_UG_Update,
        .render     = BtlFieldBoss06_UG_Render,
        .cleanup    = BtlFieldBoss06_UG_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}
