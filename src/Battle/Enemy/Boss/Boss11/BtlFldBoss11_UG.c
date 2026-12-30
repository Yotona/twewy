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
#include "Engine/Math/Random.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/ScreenMapper.h"
#include "Engine/Resources/TexVram.h"
#include "FixedPoint.h"
#include <nitro/gx/gx_bgcnt.h>
#include <nitro/math.h>
#include <nitro/mi/cpumem.h>

struct BtlFldBoss11_UG;

static const u8 data_ov023_020f7988[4] = {2, 1, 5, 0};

static const BinIdentifier BtlFldBoss11_UG_Idens[8] = {
    {3,        "Apl_Mor/Grp_BtlFldBoss11_UG_0.bin"},
    {3,        "Apl_Mor/Grp_BtlFldBoss11_UG_1.bin"},
    {3,    "Apl_Mor/Grp_BtlFldBoss11_UG_Water.bin"},
    {3,  "Apl_Mor/Grp_BtlFldBoss11_UG_Monitor.bin"},
    {3,   "Apl_Mor/Grp_BtlFldBoss11_UG_Water0.bin"},
    {3,   "Apl_Mor/Grp_BtlFldBoss11_UG_Water1.bin"},
    {3,   "Apl_Mor/Grp_BtlFldBoss11_UG_Water2.bin"},
    {3, "Apl_Mor/Grp_BtlFldBoss11_UG_Monitor0.bin"},
};

typedef void (*BtlFldBoss11UGCallback)(struct BtlFldBoss11_UG*);

typedef struct BtlFldBoss11_UG {
    /* 0x000 */ BattleStage*           camera;
    /* 0x004 */ Data*                  data;
    /* 0x008 */ BgResource*            charResources[2];
    /* 0x010 */ PaletteResource*       palette;
    /* 0x014 */ ScreenMapEntry         maps[2];
    /* 0x064 */ u8*                    tilePixels[2][4];
    /* 0x084 */ Data*                  animationData;
    /* 0x088 */ Data*                  stepData;
    /* 0x08C */ u16                    animationTimer;
    /* 0x08E */ u8                     unk_08E[2];
    /* 0x090 */ BattleSprite           scrollingSprites[2];
    /* 0x150 */ u16                    scrollTimer;
    /* 0x152 */ u8                     unk_152[2];
    /* 0x154 */ BattleSprite           extraSprites[3];
    /* 0x274 */ u8                     unk_274[4];
    /* 0x278 */ s32                    stepIndex;
    /* 0x27C */ s32                    highlightedSprite;
    /* 0x280 */ s16                    stateTimer;
    /* 0x282 */ s16                    stateStep;
    /* 0x284 */ BtlFldBoss11UGCallback state;
} BtlFldBoss11_UG; // Size: 0x288

static s32 BtlFldBoss11_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static void func_ov023_020f6434(BtlFldBoss11_UG* ug, BtlFldBoss11UGCallback state) {
    ug->state      = state;
    ug->stateStep  = 0;
    ug->stateTimer = 0;
}

static void func_ov023_020f644c(void) {
    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 0, 1, 0, 0x4004);
    Display_InitMainBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 2, 3, 1, 0x420C);
    g_DisplaySettings.engineState[0].bgSettings[1].priority = 3;
    g_DisplaySettings.engineState[0].bgSettings[2].priority = 2;
    g_DisplaySettings.controls[0].layers |= 6;
}

static void func_ov023_020f64f8(BattleStage* camera) {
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

    s32 minX = camera->left + I2F(112);
    s32 maxX = (camera->left - I2F(128)) + camera->width;
    if (camera->viewX < minX) {
        camera->viewX = minX;
    } else if (camera->viewX > maxX) {
        camera->viewX = maxX;
    }
    if (camera->viewY < I2F(288)) {
        camera->viewY = I2F(288);
    } else if (camera->viewY > I2F(400)) {
        camera->viewY = I2F(400);
    }
    camera->viewX += camera->shakeX;
    camera->viewY += camera->shakeY + camera->shakeZ;
}

static void func_ov023_020f6624(BtlFldBoss11_UG* ug) {
    Display_SetBGOffset(ug->maps[0].engineId, ug->maps[0].bgLayer, ug->camera->viewX - I2F(128), ug->camera->viewY - I2F(96));
    Display_SetBGOffset(ug->maps[1].engineId, ug->maps[1].bgLayer, ug->camera->viewX - I2F(128), ug->camera->viewY - I2F(96));
}

// Nonmatching
static void func_ov023_020f6718(BtlFldBoss11_UG* ug, s32 firstEntry, u8 tilesPerRow, s32 rowCount, u16 tileOffset, s32 speed) {
    const u16       waterTileStart = 0x200;
    s32             step           = F2I(speed * ug->animationTimer);
    s32             entryIndex     = firstEntry + ((step % 8) * 3 + 1);
    s32             scroll         = (step / 8) % rowCount;
    BgResourceData* tiles          = Data_GetPackEntryData(ug->animationData, entryIndex);

    // Retail still adds the four-byte resource header if the lookup fails.
    u8* pixels = (u8*)tiles + 4;
    if (scroll) {
        func_02001b44(7,
                      g_BgResourceManagers[0]->vramBase + (ug->charResources[0]->bitmapIndex << 8) +
                          ((tileOffset + waterTileStart) << 5),
                      &pixels[(rowCount - scroll) * (tilesPerRow << 5)], scroll * (tilesPerRow << 5));
    }
    if (scroll != rowCount) {
        func_02001b44(7,
                      g_BgResourceManagers[0]->vramBase + (ug->charResources[0]->bitmapIndex << 8) +
                          ((tileOffset + waterTileStart) << 5) + scroll * (tilesPerRow << 5),
                      pixels, (rowCount - scroll) * (tilesPerRow << 5));
    }
}

static const u32 data_ov023_020f78d8[3] = {
    1106,
    1106,
    1106,
};

static const u32 data_ov023_020f78d0[2];
static const u8  data_ov023_020f7984[4];

static void func_ov023_020f682c(BtlFldBoss11_UG* ug) {
    s32 i;

    for (i = 0; i < 3; i++) {
        func_ov023_020f6718(ug, i, data_ov023_020f7988[i], data_ov023_020f7984[i], ((const u16*)data_ov023_020f78d0)[i],
                            data_ov023_020f78d8[i]);
    }
}

static const u32 data_ov023_020f78d0[2] = {
    0x200000,
    384,
};

static void func_ov023_020f6898(BtlFldBoss11_UG* ug) {
    const s32 monitorInterval  = 14;
    const s32 monitorPackEntry = 1;

    if (ug->animationTimer % monitorInterval == 0) {
        ug->stepIndex = (ug->animationTimer / monitorInterval) % 2 + ((ug->animationTimer / monitorInterval) / 2 * 2) % 14;
        if (ug->stepIndex >= 12) {
            ug->stepIndex = ug->stepIndex + (((ug->animationTimer / monitorInterval) / 2 * 2) / 14 % 2) * 2;
        }
        if ((ug->animationTimer / monitorInterval) % 2 == 0) {
            ug->highlightedSprite = RNG_Next(3);
        }
        DatMgr_ReleaseData(ug->stepData);
        ug->stepData = DatMgr_LoadPackEntry(1, NULL, 0, &BtlFldBoss11_UG_Idens[7], ug->stepIndex + monitorPackEntry, 0);
        BgResourceData* tiles = Data_GetPackEntryData(ug->stepData, 1);
        func_02001b44(7, (*g_BgResourceManagers)->vramBase + (ug->charResources[1]->bitmapIndex << 8) + 0x4800, tiles->payload,
                      0x1000);
    }
}

static void func_ov023_020f6a20(BtlFldBoss11_UG* ug) {
    func_ov023_020f682c(ug);
    func_ov023_020f6898(ug);
    ug->animationTimer++;
}

const TaskHandle Tsk_BtlFldBoss11_UG = {"Task_BtlFldBoss11_UG", BtlFldBoss11_UG_RunTask, sizeof(BtlFldBoss11_UG)};

static const BattleSpriteAnim data_ov023_020f78f4[2] = {
    {1, 3, 2, 0},
    {4, 6, 5, 0},
};

static void func_ov023_020f6a44(BtlFldBoss11_UG* ug) {
    if (ug->stateTimer == 0) {
        ug->stateTimer = 100;
    }
    if (ug->stateTimer > 0) {
        func_02026590(&ug->camera->panOffsetY, 0, ug->stateTimer);
        ug->stateTimer--;
    }
    if (ug->stateTimer <= 0) {
        func_ov023_020f6434(ug, NULL);
    }
}

static void func_ov023_020f6ab8(BtlFldBoss11_UG* ug) {
    u32 i;

    for (i = 0; i < 2; i++) {
        BtlSprite_LoadFromTable(0, &ug->scrollingSprites[i], &BtlFldBoss11_UG_Idens[2], data_ov023_020f78f4, i, 7, 0);
        BtlSprite_SetPriority(&ug->scrollingSprites[i], 3);
    }
}

static void func_ov023_020f6b2c(BtlFldBoss11_UG* ug) {
    u32 i;

    ug->scrollTimer++;
    for (i = 0; i < 2; i++) {
        BtlSprite_Update(&ug->scrollingSprites[i]);
    }
}

static void func_ov023_020f6b64(BtlFldBoss11_UG* ug) {
    s16 screenX;
    s16 screenY;
    s32 screenY2 = F2I(ug->scrollTimer * 1106) % 80;

    BtlStage_WorldToScreen(0, &screenX, &screenY, 0xF3000, 0, -0x91000);
    screenY += screenY2;
    if (screenY2 < 80) {
        BtlSprite_SetPosition(&ug->scrollingSprites[0], screenX, screenY);
        BtlSprite_Render(&ug->scrollingSprites[0]);
    }
    if (screenY2 > 16) {
        BtlSprite_SetPosition(&ug->scrollingSprites[0], screenX, (s16)(screenY - 80));
        BtlSprite_Render(&ug->scrollingSprites[0]);
    }
    if (screenY2 < 16) {
        BtlSprite_SetPosition(&ug->scrollingSprites[1], screenX, (s16)(screenY + 64));
        BtlSprite_Render(&ug->scrollingSprites[1]);
    }
    if (screenY2 > 0) {
        BtlSprite_SetPosition(&ug->scrollingSprites[1], screenX, (s16)(screenY - 16));
        BtlSprite_Render(&ug->scrollingSprites[1]);
    }
    if (data_ov023_020f7c60) {
        BtlSprite_SetPaletteSource(&ug->scrollingSprites[0], 8);
    } else {
        BtlSprite_SetPaletteSource(&ug->scrollingSprites[0], 7);
    }
}

static void func_ov023_020f6cb0(BtlFldBoss11_UG* ug) {
    u32 i;

    for (i = 0; i < 2; i++) {
        BtlSprite_Release(&ug->scrollingSprites[i]);
    }
}

static const BattleSpriteAnim data_ov023_020f7904[8];

static void func_ov023_020f6cd8(BtlFldBoss11_UG* ug) {
    u32 i;

    for (i = 0; i < 3; i++) {
        BtlSprite_LoadFromTable(0, &ug->extraSprites[i], &BtlFldBoss11_UG_Idens[3], data_ov023_020f7904, 0, 4, 0);
        BtlSprite_SetPriority(&ug->extraSprites[i], 3);
    }
}

static void func_ov023_020f6d44(BtlFldBoss11_UG* ug) {
    u32 i;

    for (i = 0; i < 3; i++) {
        BtlSprite_Update(&ug->extraSprites[i]);
    }
}

static const BattleSpriteAnim data_ov023_020f7904[8] = {
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 2},
    {1, 3, 2, 3},
    {1, 3, 2, 4},
    {1, 3, 2, 5},
    {1, 3, 2, 6},
    {1, 3, 2, 7},
};

static void func_ov023_020f6d6c(BtlFldBoss11_UG* ug) {
    const s16 monitorZ       = -112;
    const u8  monitorX       = 42;
    const u8  monitorOffsetX = 41;
    const u8  monitorStepY   = 27;
    s16       screenX;
    s16       screenY;
    s32       i;
    s32       x;
    s32       y;

    if (ug->stepIndex < 12) {
        BtlStage_WorldToScreen(0, &screenX, &screenY, I2F(monitorX), 0, I2F(monitorZ));
        i                     = 0;
        s32           offsetY = 0;
        BattleSprite* sprite  = &ug->extraSprites[0];
        do {
            s32 animIndex = ug->stepIndex % 2;
            if (i == ug->highlightedSprite) {
                animIndex += 4;
            }
            if ((((ug->stepIndex % 4) < 2) && ((i % 2) == 0)) || (((ug->stepIndex % 4) >= 2) && ((i % 2) == 1))) {
                x = screenX;
            } else {
                animIndex += 2;
                x = screenX + monitorOffsetX;
            }
            y = screenY + offsetY;
            BtlSprite_SetAnimFromTable(sprite, animIndex, 0);
            BtlSprite_SetPosition(sprite, (s16)(x - 16), (s16)y);
            BtlSprite_SetSortKey(sprite, 0x7FFFFFFF);
            BtlSprite_Update(sprite);
            BtlSprite_Render(sprite);
            i++;
            offsetY += monitorStepY;
            sprite++;
        } while (i < 3U);
        if (data_ov023_020f7c60) {
            BtlSprite_SetPaletteSource(&ug->extraSprites[0], 5);
        } else {
            BtlSprite_SetPaletteSource(&ug->extraSprites[0], 4);
        }
    }
}

static void func_ov023_020f6ecc(BtlFldBoss11_UG* ug) {
    u32 i;

    for (i = 0; i < 3; i++) {
        BtlSprite_Release(&ug->extraSprites[i]);
    }
}

static s32 BtlFldBoss11_UG_Init(TaskPool* pool, Task* task, void* args) {
    BtlFldBoss11_UG* ug = task->data;

    MI_CpuSet(ug, 0, sizeof(*ug));
    func_ov023_020f644c();
    ug->camera = &gBattle->stages[0];
    ug->camera->flags |= 1;
    Data* data           = DatMgr_LoadPackEntry(1, NULL, 0, &BtlFldBoss11_UG_Idens[0], 1, 0);
    ug->data             = data;
    void* resource       = Data_GetPackEntryData(data, 1);
    void* resource2      = Data_GetPackEntryData(data, 2);
    ug->charResources[0] = BgResMgr_AllocChar32(*g_BgResourceManagers, resource,
                                                g_DisplaySettings.engineState[0].bgSettings[1].charBase, 0, 0x4000);
    ug->charResources[1] = BgResMgr_AllocChar32(*g_BgResourceManagers, resource2,
                                                g_DisplaySettings.engineState[0].bgSettings[2].charBase, 0, 0x4000);
    DMA_Flush();
    DatMgr_ReleaseData(ug->data);
    Data* data2             = DatMgr_LoadPackEntry(1, NULL, 0, &BtlFldBoss11_UG_Idens[0], 2, 0);
    ug->data                = data2;
    BgResourceData* tiles   = Data_GetPackEntryData(data2, 1);
    ug->tilePixels[0][0]    = tiles->payload;
    BgResourceData* bgData  = Data_GetPackEntryData(ug->data, 2);
    ug->tilePixels[0][1]    = bgData->payload;
    BgResourceData* bgData2 = Data_GetPackEntryData(ug->data, 3);
    ug->tilePixels[0][2]    = bgData2->payload;
    BgResourceData* bgData3 = Data_GetPackEntryData(ug->data, 4);
    ug->tilePixels[0][3]    = bgData3->payload;
    BgResourceData* bgData4 = Data_GetPackEntryData(ug->data, 5);
    ug->tilePixels[1][0]    = bgData4->payload;
    BgResourceData* bgData5 = Data_GetPackEntryData(ug->data, 6);
    ug->tilePixels[1][1]    = bgData5->payload;
    BgResourceData* bgData6 = Data_GetPackEntryData(ug->data, 7);
    ug->tilePixels[1][2]    = bgData6->payload;
    BgResourceData* bgData7 = Data_GetPackEntryData(ug->data, 8);
    ug->tilePixels[1][3]    = bgData7->payload;
    func_0200d1d8(&ug->maps[0], 0, 1, NULL, &ug->tilePixels[0][0], 2, 2);
    func_0200d1d8(&ug->maps[1], 0, 2, NULL, &ug->tilePixels[1][0], 2, 2);
    func_0200d858(&ug->maps[0], 0, 0, 0);
    func_0200d858(&ug->maps[1], 0, 0, 0);
    ug->palette       = PaletteMgr_AllocPalette(*g_PaletteManagers, Data_GetPackEntryData(ug->data, 9), 0, 0, 15);
    ug->animationData = DatMgr_LoadRawData(1, NULL, 0, &BtlFldBoss11_UG_Idens[1]);
    if (*(u16*)args == 0) {
        ug->camera->viewX  = ug->camera->targetX;
        ug->camera->focusY = ug->camera->targetY;
        ug->camera->focusZ = ug->camera->targetZ;
        func_ov023_020f6434(ug, func_ov023_020f6a44);
    } else {
        ug->camera->panOffsetY = 0;
        func_ov023_020f6434(ug, NULL);
    }
    func_ov023_020f6624(ug);
    func_ov023_020f6ab8(ug);
    func_ov023_020f6cd8(ug);
    return 1;
}

static s32 BtlFldBoss11_UG_Update(TaskPool* pool, Task* task, void* args) {
    BtlFldBoss11_UG* ug = task->data;

    if (gBattle->flags & BATTLE_FLAG_FIELDS_STOPPED) {
        return 0;
    }
    if (data_ov023_020f7c60) {
        return 1;
    }
    if (ug->state != NULL) {
        ug->state(ug);
    }
    func_ov023_020f64f8(ug->camera);
    func_ov023_020f6624(ug);
    func_ov023_020f6a20(ug);
    func_ov023_020f6b2c(ug);
    func_ov023_020f6d44(ug);
    return 1;
}

static s32 BtlFldBoss11_UG_Render(TaskPool* pool, Task* task, void* args) {
    BtlFldBoss11_UG* state = task->data;

    if (data_ov023_020f7c60) {
        PaletteMgr_SetSource(g_PaletteManagers[0], state->palette, Data_GetPackEntryData(state->data, 10));
    } else {
        PaletteMgr_SetSource(g_PaletteManagers[0], state->palette, Data_GetPackEntryData(state->data, 9));
    }
    func_ov023_020f6b64(state);
    func_ov023_020f6d6c(state);
    return 1;
}

static s32 BtlFldBoss11_UG_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlFldBoss11_UG* ug = task->data;

    BgResMgr_ReleaseChar(*g_BgResourceManagers, ug->charResources[0]);
    BgResMgr_ReleaseChar(*g_BgResourceManagers, ug->charResources[1]);
    PaletteMgr_ReleaseResource(*g_PaletteManagers, ug->palette);
    ScreenMapper_UnbindLayer(0, 1);
    ScreenMapper_UnbindLayer(0, 2);
    DatMgr_ReleaseData(ug->data);
    DatMgr_ReleaseData(ug->animationData);
    DatMgr_ReleaseData(ug->stepData);
    ug->camera->flags &= ~1;
    func_ov023_020f6cb0(ug);
    func_ov023_020f6ecc(ug);
    return 1;
}

static s32 BtlFldBoss11_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlFldBoss11_UG_Init,
        .update     = BtlFldBoss11_UG_Update,
        .render     = BtlFldBoss11_UG_Render,
        .cleanup    = BtlFldBoss11_UG_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}

static const u8 data_ov023_020f7984[4] = {15, 24, 6, 0};
