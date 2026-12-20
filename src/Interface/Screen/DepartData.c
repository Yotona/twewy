#ifdef REGION_JP
    #define func_0202353c func_02023494
#endif

#include "Engine/File/DatMgr.h"
#include "Interface/Screen/Depart.h"
#include "Save/Inventory.h"
#include "Save/Savefile.h"
#include "SpriteMgr.h"
#include "common_data.h"

s32 Depart_IsPointInRect(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s16 arg4, s16 arg5) {
    if ((arg0 >= arg2) && (arg0 <= (s32)(arg2 + arg4)) && (arg1 >= arg3) && (arg1 <= (s32)(arg3 + arg5))) {
        return 1;
    }
    return 0;
}

void Depart_SetSpriteFrame(Sprite* sprite, s16 frame) {
    void* anim   = Data_GetPackEntryData(sprite->resourceData, 3);
    void* frames = Data_GetPackEntryData(sprite->resourceData, 2);

    Sprite_ChangeAnimation(sprite, anim, frame, frames);
}

void Depart_GetItemData(RawItemData* itemData, u16 itemID) {
    Data_LoadToBuffer(1, *itemData, &Depart_BinIdentifiers[10], itemID);
}

void Depart_GetFoodData(RawFoodData* foodData, u16 itemID) {
    Data_LoadToBuffer(1, *foodData, &Depart_BinIdentifiers[11], itemID);
}

void Depart_GetTreasureData(RawTreasureData* treasureData, u16 itemID) {
    Data_LoadToBuffer(1, *treasureData, &Depart_BinIdentifiers[12], itemID);
}

void Depart_GetShopData(RawShopData* shopData, u16 arg0) {
    Data_LoadToBuffer(1, *shopData, &Depart_BinIdentifiers[13], arg0);
}

u16 Depart_CountFloors(s32 arg0) {
    u16 var_r5;
    u16 i;
    u16 var_r7 = 0;
    switch (arg0) {
        case 0:
            var_r5 = 4;
            break;
        case 5:
            var_r5 = 3;
            break;
        case 13:
            var_r5 = 4;
            break;
        case 18:
            var_r5 = 4;
            break;
        case 25:
            var_r5 = 3;
            break;
        case 30:
            var_r5 = 3;
            break;
        case 42:
            var_r5 = 3;
            break;
        default:
            var_r5 = 4;
            break;
    }

    for (i = 1; i <= var_r5; i++) {
        if (func_0202353c((u8)(arg0 + i)) == 1) {
            var_r7 += 1;
        }
    }
    return var_r7;
}

s32 Depart_GetBrandBgIndex(u8 arg0) {
    return Depart_BrandBgOrder[arg0] - 1;
}

void Depart_SetupFloors(DepartObject* depart) {
    RawShopData shopData;
    RawShopData floorData;
    s32         bgIndex;
    u16         count = 0;
    u16         i;

    depart->unk_0A = gSaveData.unk_1AB2;
#ifdef REGION_USA
    depart->unk_04 = gSaveData.unk_1AB3;
#endif
    Depart_GetShopData(&shopData, depart->unk_0A);
    bgIndex = shopData.unk_02;
    if (bgIndex == 3) {
        Inventory_GetOwnedCount(ITEM_STICKER_GAME_CLEARED);
        bgIndex = Depart_GetBrandBgIndex(gSaveData.brandTrends[1].ranking[0]) + 107;
    }
    depart->unk_06 = bgIndex;
    depart->unk_08 = shopData.unk_04 + 31;
    depart->unk_0C = Depart_CountFloors(depart->unk_0A);

    for (i = 0; i < 5; i++) {
        depart->floors[i].shopId = 0xFFFF;
        depart->floors[i].itemID = 0;
        depart->floors[i].unk_4  = 0;
    }

    for (i = 0; i < depart->unk_0C; i++) {
        if (func_0202353c((u8)(depart->unk_0A + i + 1)) == 1) {
            depart->floors[count].shopId = depart->unk_0A + i + 1;
            Depart_GetShopData(&floorData, depart->floors[count].shopId);
            depart->floors[count].itemID = floorData.unk_06;
            depart->floors[count].unk_4  = 0;
            count++;
        }
    }
}

void Depart_DestroyObject(DepartObject*) {
    return;
}

static const VtxXY Depart_ExitRect[2] = {
    {207,  1},
    { 48, 16},
};

BOOL Depart_IsExitTouched(s16 x, s16 y) {
    VtxXY pos  = Depart_ExitRect[0];
    VtxXY size = Depart_ExitRect[1];

    if (Depart_IsPointInRect(x, y, pos.x, pos.y, size.x, size.y) == 1) {
        return TRUE;
    }
    return FALSE;
}

s16 Depart_GetTouchedFloor(s16 x, s16 y, s32 floorCount) {
    VtxXY size = {176, 34};
    s16   i;

    for (i = 0; i < floorCount; i++) {
        if (Depart_IsPointInRect(x, y, (s16)(Depart_FloorPositions[floorCount].x + i * 10 - 88),
                                 (s16)(Depart_FloorPositions[floorCount].y + i * 37 - 17), size.x, size.y) == 1)
        {
            return i;
        }
    }
    return -1;
}

void Depart_LoadBgResource(MenuBgResource* res, s32 engine, s32 layer, s32 binIndex, s32 palStart, u32 palCount) {
    res->data        = DatMgr_LoadRawData(1, NULL, 0, &Depart_BinIdentifiers[binIndex]);
    res->charData    = Data_GetPackEntryData(res->data, 1);
    res->screenMap   = Data_GetPackEntryData(res->data, 2);
    res->paletteData = Data_GetPackEntryData(res->data, 3);
    if (engine == DISPLAY_MAIN) {
        MenuBg_AllocResources(res, DISPLAY_MAIN, layer, palStart, palCount);
    } else {
        MenuBg_AllocResources(res, DISPLAY_SUB, layer, palStart, palCount);
    }
}

// Same as Depart_LoadBgResource, but the BG pack is entry `packIndex` of the archive.
void Depart_LoadBgResourcePacked(MenuBgResource* res, s32 engine, s32 layer, s32 binIndex, u16 packIndex, s32 palStart,
                                 u32 palCount) {
    res->data        = DatMgr_LoadPackEntry(1, NULL, 0, &Depart_BinIdentifiers[binIndex], packIndex, FALSE);
    res->charData    = Data_GetPackEntryData(res->data, 1);
    res->screenMap   = Data_GetPackEntryData(res->data, 2);
    res->paletteData = Data_GetPackEntryData(res->data, 3);
    if (engine == DISPLAY_MAIN) {
        MenuBg_AllocResources(res, DISPLAY_MAIN, layer, palStart, palCount);
    } else {
        MenuBg_AllocResources(res, DISPLAY_SUB, layer, palStart, palCount);
    }
}

void Depart_ReleaseBgResource(MenuBgResource* res, s32 engine) {
    if (engine == DISPLAY_MAIN) {
        MenuBg_ReleaseResources(res, DISPLAY_MAIN);
    } else {
        MenuBg_ReleaseResources(res, DISPLAY_SUB);
    }
    DatMgr_ReleaseData(res->data);
}

void Depart_ClearBgResource(MenuBgResource* res) {
    res->data            = NULL;
    res->screenResource  = NULL;
    res->charResource    = NULL;
    res->paletteResource = NULL;
    res->screenMap       = NULL;
    res->charData        = NULL;
    res->paletteData     = NULL;
}

void Depart_LoadBackgrounds(DepartObject* depart) {
    s32             i;
    MenuBgResource* subRes  = &depart->resources[0];
    MenuBgResource* mainRes = &depart->resources[4];

    for (i = 0; i < 4; i++) {
        Depart_ClearBgResource(subRes);
        Depart_ClearBgResource(mainRes);
        subRes += 1;
        mainRes += 1;
    }

    Depart_LoadBgResource(&depart->resources[6], DISPLAY_MAIN, 2, 2, 15, 1);
    Depart_LoadBgResource(&depart->resources[7], DISPLAY_MAIN, 3, 0, 0, 1);
    Depart_LoadBgResource(&depart->resources[2], DISPLAY_SUB, 2, 6, 15, 1);
    Depart_LoadBgResourcePacked(&depart->resources[3], DISPLAY_SUB, 3, 5, depart->unk_06, 0, 14);
}

void Depart_UpdateBackgrounds(DepartObject* depart) {
    return;
}

void Depart_ReleaseBackgrounds(DepartObject* depart) {
    Depart_ReleaseBgResource(&depart->resources[6], DISPLAY_MAIN);
    Depart_ReleaseBgResource(&depart->resources[7], DISPLAY_MAIN);
    Depart_ReleaseBgResource(&depart->resources[2], DISPLAY_SUB);
    Depart_ReleaseBgResource(&depart->resources[3], DISPLAY_SUB);
}
