#ifndef REGION_USA
    #define func_020242ac func_02024220
    #define func_02025a2c func_020259d8
#endif

#include "Display.h"
#include "Engine/File/DatMgr.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Interface/Phone/MenuScena.h"
#include "Save/Inventory.h"
#include "Save/Savefile.h"
#include "SpriteMgr.h"

s32 MenuScena_IsPointInRect(s32 x, s32 y, s32 left, s32 top, s16 width, s16 height) {
    if ((x >= left) && (x <= (left + width)) && (y >= top) && (y <= (top + height))) {
        return 1;
    }
    return 0;
}

void MenuScena_SetSpriteFrame(Sprite* sprite, s16 frame) {
    void* anim   = Data_GetPackEntryData(sprite->resourceData, 3);
    void* frames = Data_GetPackEntryData(sprite->resourceData, 2);

    Sprite_ChangeAnimation(sprite, anim, frame, frames);
}

s32 func_ov043_0209c308(s32 chapter) {
    if (func_02025a2c((s16)chapter) == 0) {
        return 1;
    }
    return 0;
}

s32 MenuScena_HasAllStars(s32 chapter) {
    u16 starCount;
    u16 i;
    u16 earned;

    starCount = func_020242ac(chapter);
    earned    = 0;
    for (i = 0; i < starCount; i++) {
        if (gSaveData.secretReports[chapter].completedStars[i] == 1) {
            earned++;
        }
    }
    if (earned == starCount) {
        return 1;
    }
    return 0;
}

s32 MenuScena_IsChapterComplete(MenuScenaObject* menuScena, u16 chapter) {
    MenuScenaChapter* entry = &menuScena->chapters[chapter];
    u16               i;
    u16               earned = 0;
    u16               count  = entry->starCount;

    for (i = 0; i < count; i++) {
        if (entry->starFlags & (1 << i)) {
            earned++;
        }
    }
    if (earned == count) {
        return 1;
    }
    return 0;
}

// Nonmatching: chapter/conds register swap
void MenuScena_UpdateStars(MenuScenaObject* menuScena) {
    for (u16 chapter = 0; chapter < 22; chapter++) {
        const MenuScenaStarCondition* conds = MenuScena_StarConditions[chapter];

        for (u16 i = 0; i < 4; i++) {
            u16 type = conds[i].type;
            u16 id   = conds[i].id;
            if (type != MENUSCENA_STAR_NONE) {
                if (type == MENUSCENA_STAR_ITEM) {
                    if (Inventory_GetOwnedCount(id) != 0) {
                        gSaveData.secretReports[chapter].completedStars[i] = 1;
                    }
                } else if (type == MENUSCENA_STAR_ENEMY) {
                    if (gSaveData.bestDefeatTimes[id] != 0) {
                        gSaveData.secretReports[chapter].completedStars[i] = 1;
                    }
                } else if (type == MENUSCENA_STAR_CHAPTER) {
                    if (MenuScena_HasAllStars(id) == 1) {
                        gSaveData.secretReports[chapter].completedStars[i] = 1;
                    }
                } else if (type == MENUSCENA_STAR_QUEST) {
                    if (func_ov043_0209c308(chapter) == 1) {
                        gSaveData.secretReports[chapter].completedStars[i] = 1;
                    }
                }
            }
        }
    }
    for (u16 chapter = 0; chapter < 22; chapter++) {
        for (u16 i = 0; i < 4; i++) {
            if (gSaveData.secretReports[chapter].completedStars[i] == 1) {
                menuScena->chapters[chapter].starFlags |= 1 << i;
            }
        }
    }
    for (u16 chapter = 0; chapter < 22; chapter++) {
        if (MenuScena_IsChapterComplete(menuScena, chapter) == 1) {
            menuScena->chapters[chapter].complete = 1;
        }
    }
}

void MenuScena_InitChapters(MenuScenaObject* menuScena) {
    for (u16 i = 0; i < 22; i++) {
        MenuScenaChapter* chapter = &menuScena->chapters[i];
        chapter->unk_0            = 0;
        chapter->week             = i / 7 + 1;
        chapter->starFlags        = 0;
        chapter->starCount        = func_020242ac(i);
        chapter->complete         = 0;
    }
#ifdef REGION_USA
    if (gSaveData.chapter > 21) {
        OS_WaitForever();
    }
    menuScena->cursor = gSaveData.chapter;
#endif
    MenuScena_UpdateStars(menuScena);
}

s16 MenuScena_GetButtonAtPoint(s16 x, s16 y) {
    s16 pos[2][2] = {
        {0xCD, 2},
        {0xE6, 2},
    };
    s16 size[2] = {0x17, 0x13};
    s16 i;

    for (i = 0; i < 2; i++) {
        if (MenuScena_IsPointInRect(x, y, pos[i][0], pos[i][1], size[0], size[1]) == 1) {
            return i;
        }
    }
    return -1;
}

s16 MenuScena_GetChapterAtPoint(s16 x, s16 y) {
    s16 size[2] = {0x50, 0x14};
    s16 i;

    for (i = 0; i < 22; i++) {
        if (MenuScena_IsPointInRect(x, y, MenuScena_ChapterPositions[i].x, MenuScena_ChapterPositions[i].y, size[0],
                                    size[1]) == 1)
        {
            return i;
        }
    }
    return -1;
}

s16 MenuScena_GetReportAtPoint(s16 x, s16 y) {
    s16 offset[2] = {0x43, 6};
    s16 size[2]   = {0xF, 0xF};
    s16 i;

    for (i = 0; i < 22; i++) {
        if (MenuScena_IsPointInRect(x, y, (s16)(u16)(MenuScena_ChapterPositions[i].x + offset[0]),
                                    (s16)(u16)(MenuScena_ChapterPositions[i].y + offset[1]), size[0], size[1]) == 1)
        {
            return i;
        }
    }
    return -1;
}

s16 MenuScena_GetHelpButtonAtPoint(s16 x, s16 y) {
    s16 pos[3][2] = {
        {0x20, 0x38},
        {0xC0, 0x38},
        {0x50, 0x73},
    };
    s16 size[3][2] = {
        {0x20, 0x40},
        {0x20, 0x40},
        {0x60, 0x14},
    };
    s16 i;

    for (i = 0; i < 3; i++) {
        if (MenuScena_IsPointInRect(x, y, pos[i][0], pos[i][1], size[i][0], size[i][1]) == 1) {
            return i;
        }
    }
    return -1;
}

void MenuScena_LoadBgResource(MenuBgResource* res, s32 engine, s32 layer, s32 binIndex, s32 palStart, u32 palCount) {
    res->data        = DatMgr_LoadRawData(1, NULL, 0, &MenuScena_BinIdentifiers[binIndex]);
    res->charData    = Data_GetPackEntryData(res->data, 1);
    res->screenMap   = Data_GetPackEntryData(res->data, 2);
    res->paletteData = Data_GetPackEntryData(res->data, 3);
    if (engine == DISPLAY_MAIN) {
        MenuBg_AllocResources(res, DISPLAY_MAIN, layer, palStart, palCount);
    } else {
        MenuBg_AllocResources(res, DISPLAY_SUB, layer, palStart, palCount);
    }
}

void MenuScena_LoadBgResourceIndexed(MenuBgResource* res, s32 engine, s32 layer, s32 binIndex, s32 screenIndex, s32 palStart,
                                     u32 palCount) {
    res->data        = DatMgr_LoadRawData(1, NULL, 0, &MenuScena_BinIdentifiers[binIndex]);
    res->charData    = Data_GetPackEntryData(res->data, 1);
    res->screenMap   = Data_GetPackEntryData(res->data, screenIndex + 2);
    res->paletteData = Data_GetPackEntryData(res->data, 3);
    if (engine == DISPLAY_MAIN) {
        MenuBg_AllocResources(res, DISPLAY_MAIN, layer, palStart, palCount);
    } else {
        MenuBg_AllocResources(res, DISPLAY_SUB, layer, palStart, palCount);
    }
}

void MenuScena_LoadBgScreen(MenuBgResource* res, Data* data, s32 engine, s32 layer, s32 screenIndex) {
    res->screenMap = Data_GetPackEntryData(data, screenIndex);
    if (engine == DISPLAY_MAIN) {
        MenuBg_AllocScreen(res, DISPLAY_MAIN, layer);
    } else {
        MenuBg_AllocScreen(res, DISPLAY_SUB, layer);
    }
}

void MenuScena_ReleaseBgResource(MenuBgResource* res, s32 engine) {
    if (engine == DISPLAY_MAIN) {
        MenuBg_ReleaseResources(res, DISPLAY_MAIN);
    } else {
        MenuBg_ReleaseResources(res, DISPLAY_SUB);
    }
    DatMgr_ReleaseData(res->data);
}

void MenuScena_ReleaseBgScreen(MenuBgResource* res, s32 engine) {
    if (engine == DISPLAY_MAIN) {
        BgResMgr_ReleaseScreen(g_BgResourceManagers[DISPLAY_MAIN], res->screenResource);
    } else {
        BgResMgr_ReleaseScreen(g_BgResourceManagers[DISPLAY_SUB], res->screenResource);
    }
}

void MenuScena_ReloadBgResource(MenuBgResource* res, s32 engine, s32 layer, s32 binIndex, s32 palStart, u32 palCount) {
    MenuScena_ReleaseBgResource(res, engine);
    MenuScena_LoadBgResource(res, engine, layer, binIndex, palStart, palCount);
}

void MenuScena_ReloadBgScreen(MenuBgResource* res, Data* data, s32 engine, s32 layer, s32 screenIndex) {
    MenuScena_ReleaseBgScreen(res, engine);
    MenuScena_LoadBgScreen(res, data, engine, layer, screenIndex);
}

void MenuScena_ClearBgResource(MenuBgResource* res) {
    res->data            = NULL;
    res->screenResource  = NULL;
    res->charResource    = NULL;
    res->paletteResource = NULL;
    res->screenMap       = NULL;
    res->charData        = NULL;
    res->paletteData     = NULL;
}

void MenuScena_LoadBackgrounds(MenuScenaObject* menuScena) {
    s32             screenIndex;
    s32             i;
    MenuBgResource* subRes  = &menuScena->resources[0];
    MenuBgResource* mainRes = &menuScena->resources[4];

    for (i = 0; i < 4; i++) {
        MenuScena_ClearBgResource(subRes);
        MenuScena_ClearBgResource(mainRes);
        subRes += 1;
        mainRes += 1;
    }

    MenuScena_LoadBgResource(&menuScena->resources[6], DISPLAY_MAIN, 2, 1, 1, 6);
    MenuScena_LoadBgResource(&menuScena->resources[7], DISPLAY_MAIN, 3, 2, 0, 1);
    MenuScena_LoadBgScreen(&menuScena->resources[5], menuScena->resources[6].data, DISPLAY_MAIN, 1, 4);
    MenuScena_LoadBgResource(&menuScena->resources[0], DISPLAY_SUB, 0, 11, 15, 1);

    u16 starCount = menuScena->chapters[menuScena->cursor].starCount;
    if (starCount == 1) {
        screenIndex = 0;
    } else if (starCount == 2) {
        screenIndex = 2;
    } else if (starCount == 3) {
        screenIndex = 3;
    } else {
        screenIndex = 4;
    }
    MenuScena_LoadBgResourceIndexed(&menuScena->resources[3], DISPLAY_SUB, 3, 7, screenIndex, 0, 1);
    MenuScena_LoadBgScreen(&menuScena->resources[1], menuScena->resources[3].data, DISPLAY_SUB, 1, 7);
    MenuScena_LoadBgScreen(&menuScena->resources[2], menuScena->resources[3].data, DISPLAY_SUB, 2, 8);
}

void MenuScena_UpdateBackgrounds(MenuScenaObject* menuScena) {
    return;
}

void MenuScena_ReleaseBackgrounds(MenuScenaObject* menuScena) {
    MenuScena_ReleaseBgScreen(&menuScena->resources[5], DISPLAY_MAIN);
    MenuScena_ReleaseBgResource(&menuScena->resources[6], DISPLAY_MAIN);
    MenuScena_ReleaseBgResource(&menuScena->resources[7], DISPLAY_MAIN);
    MenuScena_ReleaseBgResource(&menuScena->resources[0], DISPLAY_SUB);
    MenuScena_ReleaseBgScreen(&menuScena->resources[1], DISPLAY_SUB);
    MenuScena_ReleaseBgScreen(&menuScena->resources[2], DISPLAY_SUB);
    MenuScena_ReleaseBgResource(&menuScena->resources[3], DISPLAY_SUB);
}
