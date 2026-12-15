#ifndef REGION_USA
    #define func_02023b7c func_02023ad4
    #define func_02023d88 func_02023ce0
    #define func_0203a96c func_0203b2d0
#endif

#include "Display.h"
#include "Engine/Core/Memory.h"
#include "Engine/File/DatMgr.h"
#include "Engine/Math/Random.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Sound/SndMgr.h"
#include "Interface/Screen/Shop.h"
#include "Save/Inventory.h"
#include "Save/Inventory/Items.h"
#include "Save/Inventory/Pins.h"
#include "Save/Savefile.h"
#include "SpriteMgr.h"
#include "common_data.h"

void func_0203a96c(u8* macAddress);

BOOL Shop_HasMaxFriendship(ShopObject* shop);
u8   Shop_GetVoiceSet(ShopObject* shop, u16 clerkId);

BOOL Shop_IsPointInRect(s32 x, s32 y, s32 left, s32 top, s16 width, s16 height) {
    if ((x >= left) && (x <= (left + width)) && (y >= top) && (y <= (top + height))) {
        return TRUE;
    }
    return FALSE;
}

void Shop_SetSpriteFrame(Sprite* sprite, s16 frame) {
    void* anim   = Data_GetPackEntryData(sprite->resourceData, 3);
    void* frames = Data_GetPackEntryData(sprite->resourceData, 2);

    Sprite_ChangeAnimation(sprite, anim, frame, frames);
}

void Shop_SetCastSpriteFrame(Sprite* sprite, s16 frame) {
    void* anim   = Data_GetPackEntryData(sprite->resourceData, 4);
    void* frames = Data_GetPackEntryData(sprite->resourceData, 3);

    Sprite_ChangeAnimation(sprite, anim, frame, frames);
}

void Shop_LoadPinEntry(RawPinData* buffer, s32 index) {
    Data_LoadToBuffer(1, *buffer, &Shop_BinIdentifiers[15], index);
}

void Shop_LoadItemEntry(RawItemData* buffer, s32 index) {
    Data_LoadToBuffer(1, *buffer, &Shop_BinIdentifiers[16], index);
}

void Shop_LoadFoodEntry(RawFoodData* buffer, s32 index) {
    Data_LoadToBuffer(1, *buffer, &Shop_BinIdentifiers[17], index);
}

void Shop_LoadTreasureEntry(RawTreasureData* buffer, u16 index) {
    Data_LoadToBuffer(1, *buffer, &Shop_BinIdentifiers[18], index);
}

void Shop_LoadShopEntry(RawShopData* buffer, u16 index) {
    Data_LoadToBuffer(1, *buffer, &Shop_BinIdentifiers[19], index);
}

void Shop_LoadCastEntry(ShopCastData* buffer, u16 index) {
    Data_LoadToBuffer(1, *buffer, &Shop_BinIdentifiers[20], index);
}

void Shop_LoadQuestEntry(ShopQuestData* buffer, u16 index) {
    Data_LoadToBuffer(1, *buffer, &Shop_BinIdentifiers[22], index);
}

#ifdef REGION_USA
void Shop_LoadPinParmEntry(RawPinParmData* buffer, u16 index) {
    Data_LoadToBuffer(1, *buffer, &Shop_BinIdentifiers[23], index);
}
#endif

void Shop_LoadPinData(RawPinData* buffer) {
    DatMgr_ReleaseData(DatMgr_LoadRawData(1, buffer, 304 * sizeof(RawPinData), &Shop_BinIdentifiers[15]));
}

void Shop_LoadItemData(RawItemData* buffer) {
    DatMgr_ReleaseData(DatMgr_LoadRawData(1, buffer, 280 * sizeof(RawItemData), &Shop_BinIdentifiers[16]));
}

void Shop_LoadFoodData(RawFoodData* buffer) {
    DatMgr_ReleaseData(DatMgr_LoadRawData(1, buffer, 42 * sizeof(RawFoodData), &Shop_BinIdentifiers[17]));
}

void Shop_LoadTreasureData(RawTreasureData* buffer) {
    DatMgr_ReleaseData(DatMgr_LoadRawData(1, buffer, 150 * sizeof(RawTreasureData), &Shop_BinIdentifiers[18]));
}

void Shop_LoadShopItemData(ShopItemData* buffer) {
    DatMgr_ReleaseData(DatMgr_LoadRawData(1, buffer, 570 * sizeof(ShopItemData), &Shop_BinIdentifiers[21]));
}

void Shop_LoadQuestData(ShopQuestData* buffer) {
    DatMgr_ReleaseData(DatMgr_LoadRawData(1, buffer, 186 * sizeof(ShopQuestData), &Shop_BinIdentifiers[22]));
}

#ifdef REGION_USA
void Shop_LoadPinParmData(RawPinParmData* buffer) {
    DatMgr_ReleaseData(DatMgr_LoadRawData(1, buffer, 304 * sizeof(RawPinParmData), &Shop_BinIdentifiers[23]));
}
#endif

void Shop_InitSeed(ShopObject* shop) {
    u8  macAddress[6];
    u16 i;

    func_0203a96c(macAddress);
    shop->seed = 0;
    for (i = 0; i < 6; i++) {
        shop->seed += macAddress[i];
    }
}

u16 Shop_PickItemVariant(u16 itemID, u32 seed) {
    if (itemID == PIN_BIG_BANG) {
        if ((u16)(seed % 2) == 0) {
            return PIN_BIG_BANG;
        } else {
            return PIN_BIG_CRUNCH;
        }
    } else if (itemID == PIN_SWIFT_AS_THE_WIND) {
        switch ((u16)(seed % 4)) {
            case 0:
                return PIN_SWIFT_AS_THE_WIND;
            case 1:
                return PIN_HUSHED_AS_THE_WOOD;
            case 2:
                return PIN_FIERCE_AS_THE_FLAME;
            default:
                return PIN_STALWART_AS_THE_MOUNT;
        }
    } else if (itemID == PIN_BLACK_MARS) {
        switch ((u16)(seed % 6)) {
            case 0:
                return PIN_BLACK_MARS;
            case 1:
                return PIN_BLACK_JUPITER;
            case 2:
                return PIN_BLACK_URANUS;
            case 3:
                return PIN_BLACK_VENUS;
            case 4:
                return PIN_BLACK_SATURN;
            default:
                return PIN_BLACK_MERCURY;
        }
    } else if (itemID == PIN_RIGHTY_CAT) {
        switch ((u16)(seed % 3)) {
            case 0:
                return PIN_RIGHTY_CAT;
            case 1:
                return PIN_BRAINY_CAT;
            default:
                return PIN_LEFTY_CAT;
        }
    }
    return itemID;
}

u16 Shop_ToPermille(ShopObject* shop, u32 value, u32 max) {
    u64 permille = (u64)value * 1000 / max;

    if (permille > 1000) {
        permille = 1000;
    }
    return permille;
}

u16 Shop_CalcLevel(ShopObject* shop) {
    u16 permille = shop->friendshipPermille;
    u16 i;

    for (i = 0; i < 9; i++) {
        if (permille < shop->levelThresholds[i] * 10) {
            return i + 1;
        }
        if (permille == shop->levelThresholds[i] * 10) {
            return i + 2;
        }
    }
    return 10;
}

u16 Shop_CalcMaxLevel(ShopObject* shop) {
    u16 i;

    for (i = 0; i < 9; i++) {
        if (shop->levelThresholds[i] == 100) {
            return i + 2;
        }
    }
    return 10;
}

u32 Shop_CalcNextLevelFriendship(ShopObject* shop) {
    u64 percent;

    if (shop->level >= shop->maxLevel) {
        percent = 100;
    } else {
        percent = shop->levelThresholds[shop->level - 1];
    }
    return shop->maxFriendship * percent / 100;
}

u16 Shop_CalcMood(ShopObject* shop) {
    u16 permille = shop->friendshipPermille;

    if (permille >= 1000) {
        return 2;
    }
    if (permille >= shop->moodThreshold * 10) {
        return 1;
    } else {
        return 0;
    }
}

void Shop_UpdateFriendship(ShopObject* shop) {
    shop->friendshipPermille = Shop_ToPermille(shop, shop->friendship, shop->maxFriendship);
    shop->nextLevelPermille  = Shop_ToPermille(shop, shop->nextLevelFriendship, shop->maxFriendship);
    shop->mood               = Shop_CalcMood(shop);
}

u16 Shop_CountRevealLevels(ShopObject* shop) {
    u16 count = 0;
    u16 i;

    for (i = 0; i < shop->level - 1; i++) {
        if (shop->levelRewards[i] >= 980) {
            count++;
        }
    }
    return count;
}

u8 Shop_CountRevealedAbilities(ShopObject* shop) {
    u16 i;
    u8  count = 0;

    for (i = 0; i < shop->revealItemCount; i++) {
        if (func_02023b7c(shop->revealItems[i].itemID) == 1) {
            count++;
        }
    }
    return count;
}

u8 Shop_CountRevealableAbilities(ShopObject* shop) {
    u8  total = shop->revealItemCount;
    u8  count = 0;
    u16 i;

    for (i = 0; i < total; i++) {
        if (shop->revealLevel >= shop->revealItems[i].requiredLevel) {
            count++;
        }
    }
    return count;
}

void Shop_RefreshAbilityFlags(ShopObject* shop) {
    u16 i;

    for (i = 0; i < shop->slotCount; i++) {
        if (shop->slots[i].category == ITEM_CATEGORY_THREAD) {
            if (gSaveData.threadFlags[Inventory_GetCategorizedIndex(shop->slots[i].itemID)].abilityRevealed == TRUE) {
                shop->slots[i].abilityRevealed = TRUE;
            }
        }
    }
}

BOOL Shop_RevealOwnedAbility(ShopObject* shop, s32 start) {
    s32 i;
    u16 j;

    for (i = start; i < shop->revealItemCount; i = (u16)(i + 1)) {
        u16 itemID = shop->revealItems[i].itemID;
        u16 index  = Inventory_GetCategorizedIndex(itemID);
        for (j = 0; j < 472; j++) {
            if ((itemID == gSaveData.inventoryItems[j].itemID) && (shop->revealLevel >= shop->revealItems[i].requiredLevel) &&
                (func_02023b7c(itemID) == 0))
            {
                gSaveData.threadFlags[index].abilityRevealed = TRUE;
                Shop_RefreshAbilityFlags(shop);
                shop->revealedItemID = itemID;
                return TRUE;
            }
        }
    }
    return FALSE;
}

BOOL Shop_RevealSelectedAbility(ShopObject* shop) {
    u16 i;
    u16 itemID = shop->slots[shop->selectedSlot].itemID;
    u16 index  = Inventory_GetCategorizedIndex(itemID);

    for (i = 0; i < shop->revealItemCount; i++) {
        if ((itemID == shop->revealItems[i].itemID) && (shop->revealLevel >= shop->revealItems[i].requiredLevel) &&
            (func_02023b7c(itemID) == 0))
        {
            gSaveData.threadFlags[index].abilityRevealed = TRUE;
            Shop_RefreshAbilityFlags(shop);
            shop->revealedItemID = itemID;
            return TRUE;
        }
    }
    return FALSE;
}

void Shop_AddLevelReward(ShopObject* shop) {
    ShopQuestData questData;
    RawPinData    pinData;
#ifdef REGION_USA
    RawPinParmData parmData;
#endif
    RawItemData     itemData;
    RawFoodData     foodData;
    RawTreasureData treasureData;
    u16             level = shop->level;
    u16             count = shop->slotCount;
    u16             questIndex;
    u16             itemID;
    u16             index;
    s32             category;
    u16             i;
    u16             j;

    if (level < 2) {
        return;
    }
    if (shop->levelRewards[level - 2] >= 980) {
        return;
    }
    if (shop->levelRewards[level - 2] < 800) {
        OS_WaitForever();
    }

    questIndex = shop->levelRewards[level - 2] - 800;
    Shop_LoadQuestEntry(&questData, questIndex);
    itemID = Shop_PickItemVariant(questData.itemID, shop->seed);
#ifdef REGION_USA
    shop->rewardItemID = itemID;
    index              = Inventory_GetCategorizedIndex(shop->rewardItemID);
    category           = Inventory_GetCategory(shop->rewardItemID);
#else
    index    = Inventory_GetCategorizedIndex(itemID);
    category = Inventory_GetCategory(itemID);
#endif

    shop->slots[count].itemID   = itemID;
    shop->slots[count].category = category;
    shop->slots[count].cost     = 0;
    switch (category) {
        case ITEM_CATEGORY_PIN:
            Shop_LoadPinEntry(&pinData, index);
#ifdef REGION_USA
            Shop_LoadPinParmEntry(&parmData, index);
#endif
            shop->slots[count].iconIndex       = pinData.iconIndex;
            shop->slots[count].brand           = pinData.brand;
            shop->slots[count].abilityRevealed = FALSE;
#ifdef REGION_USA
            shop->slots[count].slammerStats[0] = parmData.weight + 1;
            shop->slots[count].slammerStats[1] = parmData.spin / 409;
            shop->slots[count].slammerStats[2] = parmData.koLength / 60;
            shop->slots[count].slammerStats[3] = parmData.whammyStinger;
            shop->slots[count].slammerStats[4] = parmData.whammyBomber;
            shop->slots[count].slammerStats[5] = parmData.whammyHammer;
            // Bug: overwrites the hammer whammy and never fills in [6]
            shop->slots[count].slammerStats[5] = parmData.whammyHand;
#endif
            break;
        case ITEM_CATEGORY_THREAD:
            Shop_LoadItemEntry(&itemData, index);
            shop->slots[count].iconIndex = itemData.unk_00;
            shop->slots[count].brand     = itemData.brand;
            if (gSaveData.threadFlags[index].abilityRevealed == TRUE) {
                shop->slots[count].abilityRevealed = TRUE;
            } else {
                shop->slots[count].abilityRevealed = FALSE;
            }
#ifdef REGION_USA
            for (i = 0; i < 7; i++) {
                shop->slots[count].slammerStats[i] = 0;
            }
#endif
            break;
        case ITEM_CATEGORY_FOOD:
            Shop_LoadFoodEntry(&foodData, index);
            shop->slots[count].iconIndex       = foodData.unk_00;
            shop->slots[count].brand           = 14;
            shop->slots[count].abilityRevealed = FALSE;
#ifdef REGION_USA
            for (i = 0; i < 7; i++) {
                shop->slots[count].slammerStats[i] = 0;
            }
#endif
            break;
        case ITEM_CATEGORY_SWAG:
            Shop_LoadTreasureEntry(&treasureData, index);
            shop->slots[count].iconIndex       = treasureData.unk_00;
            shop->slots[count].brand           = 14;
            shop->slots[count].abilityRevealed = FALSE;
#ifdef REGION_USA
            for (i = 0; i < 7; i++) {
                shop->slots[count].slammerStats[i] = 0;
            }
#endif
            break;
    }

    shop->slots[count].isQuest    = TRUE;
    shop->slots[count].questIndex = questIndex;
    shop->slots[count].repeatable = questData.repeatable;
    for (j = 0; j < 3; j++) {
        shop->slots[count].tradeInItemIDs[j] = questData.tradeInItemIDs[j];
        shop->slots[count].tradeInCounts[j]  = questData.tradeInCounts[j];
    }
    shop->slotCount++;
}

u16 Shop_GetOwnedCount(u16 itemID) {
    s32 category = Inventory_GetCategory(itemID);
    u16 count    = 0;
    u16 i;

    if (itemID >= 776) {
        return 0;
    }
    if (category == ITEM_CATEGORY_PIN) {
        for (i = 0; i < 304; i++) {
            if (itemID == gSaveData.masteredPins[i].pinID) {
                count += gSaveData.masteredPins[i].count;
                break;
            }
        }
    } else {
        for (i = 0; i < 472; i++) {
            if (itemID == gSaveData.inventoryItems[i].itemID) {
                count = gSaveData.inventoryItems[i].flags.bits.count;
                break;
            }
        }
    }
    return count;
}

void Shop_TakePins(u16 index, u8 count) {
    gSaveData.masteredPins[index].count -= count;
    if (gSaveData.masteredPins[index].count == 0) {
        gSaveData.masteredPins[index].pinID             = 0xFFFF;
        gSaveData.masteredPins[index].flags.bits.level  = 100;
        gSaveData.masteredPins[index].flags.bits.unk_07 = 1;
    }
}

void Shop_TakeItems(u16 index, u8 count) {
    gSaveData.inventoryItems[index].flags.bits.count -= count;
}

void Shop_TakeTradeInItems(ShopObject* shop, s32 index) {
    u16 i;
    u16 j;

    for (i = 0; i < 3; i++) {
        ShopItemSlot* slot     = shop->visibleSlots[index];
        u16           itemID   = slot->tradeInItemIDs[i];
        u8            count    = slot->tradeInCounts[i];
        s32           category = Inventory_GetCategory(itemID);

        if (count != 0) {
            if (category == ITEM_CATEGORY_PIN) {
                for (j = 0; j < 304; j++) {
                    if (itemID == gSaveData.masteredPins[j].pinID) {
                        Shop_TakePins(j, count);
                        break;
                    }
                }
            } else {
                for (j = 0; j < 472; j++) {
                    if (itemID == gSaveData.inventoryItems[j].itemID) {
                        Shop_TakeItems(j, count);
                        break;
                    }
                }
            }
        }
    }
}

#ifdef REGION_USA
u16 Shop_PadSlotCount(u16 count) {
    if (count < 12) {
        return 12;
    }
    if (count % 6 == 0) {
        return count;
    }
    return (count / 6 + 1) * 6;
}
#endif

void Shop_BuildStock(ShopObject* shop) {
    u16              index;
    u16              itemID;
    RawPinData*      pinData;
    RawItemData*     itemData;
    RawFoodData*     foodData;
    RawTreasureData* treasureData;
    ShopItemData*    shopItemData;
    ShopQuestData*   questData;
    u16              count;
#ifdef REGION_USA
    RawPinParmData* parmData;
#endif
    u16 j;
    u16 i;

    pinData = Mem_AllocHeapTail(&gDebugHeap, 304 * sizeof(RawPinData));
    Mem_SetSequence(&gDebugHeap, pinData, "badge_data");
    itemData = Mem_AllocHeapTail(&gDebugHeap, 280 * sizeof(RawItemData));
    Mem_SetSequence(&gDebugHeap, itemData, "item_data");
    foodData = Mem_AllocHeapTail(&gDebugHeap, 42 * sizeof(RawFoodData));
    Mem_SetSequence(&gDebugHeap, foodData, "food_data");
    treasureData = Mem_AllocHeapTail(&gDebugHeap, 150 * sizeof(RawTreasureData));
    Mem_SetSequence(&gDebugHeap, treasureData, "treasure_data");
    shopItemData = Mem_AllocHeapTail(&gDebugHeap, 570 * sizeof(ShopItemData));
    Mem_SetSequence(&gDebugHeap, shopItemData, "shopitem_data");
    questData = Mem_AllocHeapTail(&gDebugHeap, 186 * sizeof(ShopQuestData));
    Mem_SetSequence(&gDebugHeap, questData, "shopQuest_data");
#ifdef REGION_USA
    parmData = Mem_AllocHeapTail(&gDebugHeap, 304 * sizeof(RawPinParmData));
    Mem_SetSequence(&gDebugHeap, parmData, "beBadge_data");
#endif
    Shop_LoadPinData(pinData);
    Shop_LoadItemData(itemData);
    Shop_LoadFoodData(foodData);
    Shop_LoadTreasureData(treasureData);
    Shop_LoadShopItemData(shopItemData);
    Shop_LoadQuestData(questData);
#ifdef REGION_USA
    Shop_LoadPinParmData(parmData);
#endif

    for (j = 0; j < 42; j++) {
        ShopItemSlot* slot    = &shop->slots[j];
        shop->slots[j].itemID = 0xFFFF;
        slot->iconIndex       = 0;
        slot->category        = ITEM_CATEGORY_PIN;
        slot->brand           = 14;
        slot->cost            = 0;
        slot->repeatable      = 1;
        slot->isQuest         = FALSE;
        slot->questIndex      = 0xFFFF;
        slot->abilityRevealed = FALSE;
#ifdef REGION_USA
        for (i = 0; i < 7; i++) {
            slot->slammerStats[i] = 0;
        }
#endif
        for (i = 0; i < 3; i++) {
            slot->tradeInItemIDs[i] = 0xFFFF;
            slot->tradeInCounts[i]  = 0;
        }
    }

    count = 0;
    for (i = 0; i < 570; i++) {
        if (shop->shopId == shopItemData[i].shopId) {
            itemID        = Shop_PickItemVariant(shopItemData[i].itemID, shop->seed);
            u16 priceRate = shopItemData[i].priceRate;

            if ((Inventory_GetOwnedCount(ITEM_STICKER_GAME_CLEARED) == 0) && (gSaveData.chapter + 1 < shopItemData[i].chapter))
            {
                continue;
            }
            if (itemID < 800) {
                s32           category;
                ShopItemSlot* slot;

                index                     = Inventory_GetCategorizedIndex(itemID);
                category                  = Inventory_GetCategory(itemID);
                shop->slots[count].itemID = itemID;
                slot                      = &shop->slots[count];
                slot->category            = category;
                switch (category) {
                    case ITEM_CATEGORY_PIN:
                        slot->iconIndex       = pinData[index].iconIndex;
                        slot->brand           = pinData[index].brand;
                        slot->cost            = priceRate * pinData[index].price / 100;
                        slot->abilityRevealed = FALSE;
#ifdef REGION_USA
                        slot->slammerStats[0] = parmData[index].weight + 1;
                        slot->slammerStats[1] = parmData[index].spin / 409;
                        slot->slammerStats[2] = parmData[index].koLength / 60;
                        slot->slammerStats[3] = parmData[index].whammyStinger;
                        slot->slammerStats[4] = parmData[index].whammyBomber;
                        slot->slammerStats[5] = parmData[index].whammyHammer;
                        slot->slammerStats[6] = parmData[index].whammyHand;
#endif
                        break;
                    case ITEM_CATEGORY_THREAD:
                        slot->iconIndex = itemData[index].unk_00;
                        slot->brand     = itemData[index].brand;
                        slot->cost      = priceRate * itemData[index].unk_04 / 100;
                        if (gSaveData.threadFlags[index].abilityRevealed == TRUE) {
                            slot->abilityRevealed = TRUE;
                        } else {
                            slot->abilityRevealed = FALSE;
                        }
                        break;
                    case ITEM_CATEGORY_FOOD:
                        slot->iconIndex       = foodData[index].unk_00;
                        slot->brand           = 14;
                        slot->cost            = priceRate * foodData[index].unk_04 / 100;
                        slot->abilityRevealed = FALSE;
                        break;
                    case ITEM_CATEGORY_SWAG:
                        slot->iconIndex       = treasureData[index].unk_00;
                        slot->brand           = 14;
                        slot->cost            = priceRate * treasureData[index].unk_04 / 100;
                        slot->abilityRevealed = FALSE;
                        break;
                }
                slot->repeatable = 1;
                slot->isQuest    = FALSE;
                slot->questIndex = 0xFFFF;
            } else {
                u16           questIndex  = itemID - 800;
                u16           questItemID = questData[questIndex].itemID;
                s32           category;
                ShopItemSlot* slot;

                index                     = Inventory_GetCategorizedIndex(questItemID);
                category                  = Inventory_GetCategory(questItemID);
                shop->slots[count].itemID = questItemID;
                slot                      = &shop->slots[count];
                slot->category            = category;
                slot->cost                = 0;
                switch (category) {
                    case ITEM_CATEGORY_PIN:
                        slot->iconIndex       = pinData[index].iconIndex;
                        slot->brand           = pinData[index].brand;
                        slot->abilityRevealed = FALSE;
#ifdef REGION_USA
                        slot->slammerStats[0] = parmData[index].weight + 1;
                        slot->slammerStats[1] = parmData[index].spin / 409;
                        slot->slammerStats[2] = parmData[index].koLength / 60;
                        slot->slammerStats[3] = parmData[index].whammyStinger;
                        slot->slammerStats[4] = parmData[index].whammyBomber;
                        slot->slammerStats[5] = parmData[index].whammyHammer;
                        slot->slammerStats[6] = parmData[index].whammyHand;
#endif
                        break;
                    case ITEM_CATEGORY_THREAD:
                        slot->iconIndex = itemData[index].unk_00;
                        slot->brand     = itemData[index].brand;
                        if (gSaveData.threadFlags[index].abilityRevealed == TRUE) {
                            slot->abilityRevealed = TRUE;
                        } else {
                            slot->abilityRevealed = FALSE;
                        }
                        break;
                    case ITEM_CATEGORY_FOOD:
                        slot->iconIndex       = foodData[index].unk_00;
                        slot->brand           = 14;
                        slot->abilityRevealed = FALSE;
                        break;
                    case ITEM_CATEGORY_SWAG:
                        slot->iconIndex       = treasureData[index].unk_00;
                        slot->brand           = 14;
                        slot->abilityRevealed = FALSE;
                        break;
                }
                shop->slots[count].isQuest    = TRUE;
                shop->slots[count].questIndex = questIndex;
                shop->slots[count].repeatable = questData[questIndex].repeatable;
                for (j = 0; j < 3; j++) {
                    shop->slots[count].tradeInItemIDs[j] = questData[questIndex].tradeInItemIDs[j];
                    shop->slots[count].tradeInCounts[j]  = questData[questIndex].tradeInCounts[j];
                }
            }
            count++;
            if (count >= 42) {
                OS_WaitForever();
            }
        }
    }

    for (i = 0; i < shop->level - 1; i++) {
        if (shop->levelRewards[i] < 980) {
            u16           questIndex;
            u16           rewardIndex;
            s32           category;
            ShopItemSlot* slot;

            if (shop->levelRewards[i] < 800) {
                OS_WaitForever();
            }
            questIndex  = shop->levelRewards[i] - 800;
            itemID      = Shop_PickItemVariant(questData[questIndex].itemID, shop->seed);
            rewardIndex = Inventory_GetCategorizedIndex(itemID);
            category    = Inventory_GetCategory(itemID);

            shop->slots[count].itemID = itemID;
            slot                      = &shop->slots[count];
            slot->category            = category;
            slot->cost                = 0;
            switch (category) {
                case ITEM_CATEGORY_PIN:
                    slot->iconIndex       = pinData[rewardIndex].iconIndex;
                    slot->brand           = pinData[rewardIndex].brand;
                    slot->abilityRevealed = FALSE;
#ifdef REGION_USA
                    slot->slammerStats[0] = parmData[rewardIndex].weight + 1;
                    slot->slammerStats[1] = parmData[rewardIndex].spin / 409;
                    slot->slammerStats[2] = parmData[rewardIndex].koLength / 60;
                    slot->slammerStats[3] = parmData[rewardIndex].whammyStinger;
                    slot->slammerStats[4] = parmData[rewardIndex].whammyBomber;
                    slot->slammerStats[5] = parmData[rewardIndex].whammyHammer;
                    slot->slammerStats[6] = parmData[rewardIndex].whammyHand;
#endif
                    break;
                case ITEM_CATEGORY_THREAD:
                    slot->iconIndex = itemData[rewardIndex].unk_00;
                    slot->brand     = itemData[rewardIndex].brand;
                    if (gSaveData.threadFlags[rewardIndex].abilityRevealed == TRUE) {
                        slot->abilityRevealed = TRUE;
                    } else {
                        slot->abilityRevealed = FALSE;
                    }
                    break;
                case ITEM_CATEGORY_FOOD:
                    slot->iconIndex       = foodData[rewardIndex].unk_00;
                    slot->brand           = 14;
                    slot->abilityRevealed = FALSE;
                    break;
                case ITEM_CATEGORY_SWAG:
                    slot->iconIndex       = treasureData[rewardIndex].unk_00;
                    slot->brand           = 14;
                    slot->abilityRevealed = FALSE;
                    break;
            }
            shop->slots[count].isQuest    = TRUE;
            shop->slots[count].questIndex = questIndex;
            shop->slots[count].repeatable = questData[questIndex].repeatable;
            for (j = 0; j < 3; j++) {
                shop->slots[count].tradeInItemIDs[j] = questData[questIndex].tradeInItemIDs[j];
                shop->slots[count].tradeInCounts[j]  = questData[questIndex].tradeInCounts[j];
            }
            count++;
        }
    }

    shop->slotCount = count;
#ifdef REGION_USA
    shop->paddedSlotCount = Shop_PadSlotCount(shop->slotCount);
    shop->maxScrollRow    = shop->paddedSlotCount / 6 - 2;
    shop->unk_872         = shop->maxScrollRow;
#endif

    count = 0;
    for (i = 0; i < 30; i++) {
        shop->revealItems[i].itemID        = 0xFFFF;
        shop->revealItems[i].abilityID     = 0;
        shop->revealItems[i].requiredLevel = 10;
    }
    for (i = 0; i < 280; i++) {
        if (shop->clerkId == itemData[i].unk_12) {
            shop->revealItems[count].itemID        = i + 304;
            shop->revealItems[count].abilityID     = itemData[i].unk_10;
            shop->revealItems[count].requiredLevel = itemData[i].unk_14;
            count++;
        }
    }
    shop->revealItemCount = count;

    Mem_Free(&gDebugHeap, pinData);
    Mem_Free(&gDebugHeap, itemData);
    Mem_Free(&gDebugHeap, foodData);
    Mem_Free(&gDebugHeap, treasureData);
    Mem_Free(&gDebugHeap, shopItemData);
    Mem_Free(&gDebugHeap, questData);
#ifdef REGION_USA
    Mem_Free(&gDebugHeap, parmData);
#endif
}

void func_ov043_020b0d18(ShopObject* shop) {}

void Shop_LoadFromSave(ShopObject* shop) {
    RawShopData  shopData;
    ShopCastData castData;
    s32          i;

    Shop_InitSeed(shop);
    shop->money = gSaveData.playerStats.money;
    if (gSaveData.playerStats.unk_19_6 == 1) {
        shop->flags |= 4;
    } else {
        shop->flags = 0;
    }
    shop->shopId = gSaveData.unk_1AB2;
    Shop_LoadShopEntry(&shopData, shop->shopId);
    shop->bgPackIndex = shopData.unk_02 + 63;
    shop->musicId     = shopData.unk_04 + 31;
    shop->unk_76E     = shopData.unk_06;
    shop->unk_770     = shopData.unk_0A;
    shop->clerkId     = shopData.unk_08;
    Shop_LoadCastEntry(&castData, shop->clerkId);
    shop->portraitIndex = castData.portraitIndex;
    shop->friendship    = gSaveData.unk_1A18[shop->clerkId];
    shop->maxFriendship = castData.maxFriendship;
    shop->moodThreshold = castData.moodThreshold;
    if (shop->friendship > shop->maxFriendship) {
        shop->friendship = shop->maxFriendship;
    }
    for (i = 0; i < 9; i++) {
        shop->levelThresholds[i] = castData.levelThresholds[i];
        shop->levelRewards[i]    = castData.levelRewards[i];
    }
    shop->friendshipPermille  = Shop_ToPermille(shop, shop->friendship, shop->maxFriendship);
    shop->level               = Shop_CalcLevel(shop);
    shop->maxLevel            = Shop_CalcMaxLevel(shop);
    shop->nextLevelFriendship = Shop_CalcNextLevelFriendship(shop);
    shop->mood                = Shop_CalcMood(shop);
    shop->nextLevelPermille   = Shop_ToPermille(shop, shop->nextLevelFriendship, shop->maxFriendship);
    if (Shop_HasMaxFriendship(shop) == FALSE) {
        shop->hasMaxFriendship = FALSE;
    } else {
        shop->hasMaxFriendship = TRUE;
    }
    shop->voiceSet = Shop_GetVoiceSet(shop, shop->clerkId);
    Shop_BuildStock(shop);
    shop->revealLevel     = Shop_CountRevealLevels(shop);
    shop->revealedCount   = Shop_CountRevealedAbilities(shop);
    shop->revealableCount = Shop_CountRevealableAbilities(shop);
    for (i = 0; i < 12; i++) {
        shop->visibleSlots[i] = &shop->slots[i];
    }
    func_ov043_020b0d18(shop);
}

void Shop_BuildFriendStock(ShopObject* shop) {
    u16              count;
    RawPinData*      pinData;
    RawItemData*     itemData;
    RawFoodData*     foodData;
    RawTreasureData* treasureData;
    ShopItemData*    shopItemData;
#ifdef REGION_USA
    RawPinParmData* parmData;
#endif
    u16 i;
    u16 j;
    u16 k;

    pinData = Mem_AllocHeapTail(&gDebugHeap, 304 * sizeof(RawPinData));
    Mem_SetSequence(&gDebugHeap, pinData, "badge_data");
    itemData = Mem_AllocHeapTail(&gDebugHeap, 280 * sizeof(RawItemData));
    Mem_SetSequence(&gDebugHeap, itemData, "item_data");
    foodData = Mem_AllocHeapTail(&gDebugHeap, 42 * sizeof(RawFoodData));
    Mem_SetSequence(&gDebugHeap, foodData, "food_data");
    treasureData = Mem_AllocHeapTail(&gDebugHeap, 150 * sizeof(RawTreasureData));
    Mem_SetSequence(&gDebugHeap, treasureData, "treasure_data");
    shopItemData = Mem_AllocHeapTail(&gDebugHeap, 570 * sizeof(ShopItemData));
    Mem_SetSequence(&gDebugHeap, shopItemData, "shopitem_data");
#ifdef REGION_USA
    parmData = Mem_AllocHeapTail(&gDebugHeap, 304 * sizeof(RawPinParmData));
    Mem_SetSequence(&gDebugHeap, parmData, "beBadge_data");
#endif
    Shop_LoadPinData(pinData);
    Shop_LoadItemData(itemData);
    Shop_LoadFoodData(foodData);
    Shop_LoadTreasureData(treasureData);
    Shop_LoadShopItemData(shopItemData);
#ifdef REGION_USA
    Shop_LoadPinParmData(parmData);
#endif

    for (i = 0; i < 42; i++) {
        ShopItemSlot* slot    = &shop->slots[i];
        shop->slots[i].itemID = 0xFFFF;
        slot->iconIndex       = 0;
        slot->category        = ITEM_CATEGORY_PIN;
        slot->brand           = 14;
        slot->cost            = 0;
        slot->repeatable      = 1;
        slot->isQuest         = FALSE;
#ifdef REGION_USA
        for (j = 0; j < 7; j++) {
            slot->slammerStats[j] = 0;
        }
#endif
        for (j = 0; j < 3; j++) {
            slot->tradeInItemIDs[j] = 0xFFFF;
            slot->tradeInCounts[j]  = 0;
        }
    }

    count = 0;
    for (i = 0; i < 6; i++) {
        u16 itemID = gSaveData.unk_1AF2.unk_04[i];
        u16 index  = Inventory_GetCategorizedIndex(itemID);

        if (itemID != 0xFFFF) {
            RawPinData* pin = &pinData[index];
            if ((pin->price != 0) && (pin->price != 10000000)) {
                ShopItemSlot* slot;
#ifdef REGION_USA
                RawPinParmData* parm;
#endif

                shop->slots[count].itemID = itemID;
#ifdef REGION_USA
                parm = &parmData[index];
#endif
                slot            = &shop->slots[count];
                slot->iconIndex = pin->iconIndex;
                slot->category  = ITEM_CATEGORY_PIN;
                count++;
                slot->brand           = pin->brand;
                slot->cost            = pin->price;
                slot->abilityRevealed = FALSE;
#ifdef REGION_USA
                slot->slammerStats[0] = parm->weight + 1;
                slot->slammerStats[1] = parm->spin / 409;
                slot->slammerStats[2] = parm->koLength / 60;
                slot->slammerStats[3] = parm->whammyStinger;
                slot->slammerStats[4] = parm->whammyBomber;
                slot->slammerStats[5] = parm->whammyHammer;
                slot->slammerStats[6] = parm->whammyHand;
#endif
            }
        }
    }

    for (k = 0; k < 16; k++) {
        u16 itemID   = gSaveData.unk_1AF2.unk_10[k];
        u16 index    = Inventory_GetCategorizedIndex(itemID);
        s32 category = Inventory_GetCategory(itemID);

        if (itemID != 0xFFFF) {
            RawItemData* item = &itemData[index];
            if ((item->unk_04 != 0) && (item->unk_04 != 10000000)) {
                switch (category) {
                    case ITEM_CATEGORY_THREAD: {
                        ShopItemSlot* slot;

                        shop->slots[count].itemID = itemID;
                        slot                      = &shop->slots[count];
                        slot->iconIndex           = item->unk_00;
                        slot->category            = ITEM_CATEGORY_THREAD;
                        slot->brand               = item->brand;
                        slot->cost                = item->unk_04;
                        if (gSaveData.threadFlags[index].abilityRevealed == TRUE) {
                            slot->abilityRevealed = TRUE;
                        } else {
                            slot->abilityRevealed = FALSE;
                        }
                    } break;
                    case ITEM_CATEGORY_FOOD: {
                        ShopItemSlot* slot;

                        shop->slots[count].itemID = itemID;
                        slot                      = &shop->slots[count];
                        slot->iconIndex           = foodData[index].unk_00;
                        slot->category            = ITEM_CATEGORY_FOOD;
                        slot->brand               = 14;
                        slot->cost                = foodData[index].unk_04;
                        slot->abilityRevealed     = FALSE;
                    } break;
                    case ITEM_CATEGORY_SWAG: {
                        ShopItemSlot* slot;

                        shop->slots[count].itemID = itemID;
                        slot                      = &shop->slots[count];
                        slot->iconIndex           = treasureData[index].unk_00;
                        slot->category            = ITEM_CATEGORY_SWAG;
                        slot->brand               = 14;
                        slot->cost                = treasureData[index].unk_04;
                        slot->abilityRevealed     = FALSE;
                    } break;
                    default:
                        OS_WaitForever();
                        break;
                }
                count++;
            }
        }
    }

    shop->slotCount = count;
#ifdef REGION_USA
    shop->paddedSlotCount = Shop_PadSlotCount(shop->slotCount);
    shop->maxScrollRow    = shop->paddedSlotCount / 6 - 2;
    shop->unk_872         = shop->maxScrollRow;
#endif
    Mem_Free(&gDebugHeap, pinData);
    Mem_Free(&gDebugHeap, itemData);
    Mem_Free(&gDebugHeap, foodData);
    Mem_Free(&gDebugHeap, treasureData);
    Mem_Free(&gDebugHeap, shopItemData);
#ifdef REGION_USA
    Mem_Free(&gDebugHeap, parmData);
#endif
}

void Shop_LoadFriendShop(ShopObject* shop) {
    RawShopData  shopData;
    ShopCastData castData;
    s32          i;

    shop->money = gSaveData.playerStats.money;
    if (gSaveData.playerStats.unk_19_6 == 1) {
        shop->flags |= 4;
    } else {
        shop->flags = 0;
    }
    shop->shopId = gSaveData.unk_1AF2.shopId;
    Shop_LoadShopEntry(&shopData, shop->shopId);
    shop->bgPackIndex = shopData.unk_02 + 63;
    shop->musicId     = gSaveData.unk_1AF2.musicId + 31;
    shop->unk_76E     = gSaveData.unk_1AF2.giftItemId;
    shop->unk_770     = shopData.unk_0A;
    shop->clerkId     = gSaveData.unk_1AF2.clerkId;
    Shop_LoadCastEntry(&castData, shop->clerkId);
    shop->portraitIndex = castData.portraitIndex;
    shop->friendship    = castData.maxFriendship;
    shop->maxFriendship = castData.maxFriendship;
    shop->moodThreshold = castData.moodThreshold;
    for (i = 0; i < 9; i++) {
        shop->levelThresholds[i] = castData.levelThresholds[i];
        shop->levelRewards[i]    = castData.levelRewards[i];
    }
    shop->friendshipPermille  = Shop_ToPermille(shop, shop->friendship, shop->maxFriendship);
    shop->level               = Shop_CalcLevel(shop);
    shop->maxLevel            = Shop_CalcMaxLevel(shop);
    shop->nextLevelFriendship = Shop_CalcNextLevelFriendship(shop);
    shop->mood                = Shop_CalcMood(shop);
    shop->nextLevelPermille   = Shop_ToPermille(shop, shop->nextLevelFriendship, shop->maxFriendship);
    shop->revealedCount       = 0;
#ifdef REGION_USA
    shop->revealableCount = 0;
#else
    shop->revealableCount = 9;
#endif
    shop->hasMaxFriendship = FALSE;
    shop->voiceSet         = Shop_GetVoiceSet(shop, shop->clerkId);
    Shop_BuildFriendStock(shop);
    for (i = 0; i < 12; i++) {
        shop->visibleSlots[i] = &shop->slots[i];
    }
}

void Shop_WriteToSave(ShopObject* shop) {
    gSaveData.playerStats.money       = shop->money;
    gSaveData.unk_1A18[shop->clerkId] = shop->friendship;
    if (shop->flags & 4) {
        gSaveData.playerStats.unk_19_6 = 1;
    } else {
        gSaveData.playerStats.unk_19_6 = 0;
    }
}

void Shop_WriteToSaveForFriendShop(ShopObject* shop) {
    u8 friendIndex = gSaveData.unk_1AB9;

    gSaveData.playerStats.money = shop->money;
    if (shop->friendShopSpent != 0) {
        u32 value  = gSaveData.mingleFriends[friendIndex].unk_8;
        u32 money  = (value & ~0xFF000000) + shop->friendShopSpent;
        u32 visits = ((value & 0xFF000000) >> 24) + 1;

        if (money > 9999999) {
            money = 9999999;
        }
        if (visits > 255) {
            visits = 0;
        }
        gSaveData.mingleFriends[friendIndex].unk_8 = (money & ~0xFF000000) + (visits << 24);
    }
    if (shop->flags & 4) {
        gSaveData.playerStats.unk_19_6 = 1;
    } else {
        gSaveData.playerStats.unk_19_6 = 0;
    }
}

BOOL Shop_GiveItem(ShopObject* shop, s32 index) {
    ShopItemSlot* entry  = shop->visibleSlots[index];
    u16           itemID = entry->itemID;
    BOOL          quest  = entry->isQuest;

    if (entry->category == ITEM_CATEGORY_PIN) {
        if (Inventory_AddItem(itemID, 1) == TRUE) {
            if (quest == TRUE) {
                Shop_TakeTradeInItems(shop, index);
                shop->flags |= 0x40;
            }
            return TRUE;
        }
    } else if ((Inventory_GetOwnedCount(itemID) < 9) && (Inventory_AddItem(itemID, 0) == TRUE)) {
        if (quest == TRUE) {
            Shop_TakeTradeInItems(shop, index);
            shop->flags |= 0x40;
        }
        return TRUE;
    }
    return FALSE;
}

BOOL Shop_CanGiveItem(ShopObject* shop, s32 index) {
    ShopItemSlot* entry  = shop->visibleSlots[index];
    u16           itemID = entry->itemID;

    if (entry->category == ITEM_CATEGORY_PIN) {
        if (Inventory_CanAddPin(itemID, 1) == TRUE) {
            return TRUE;
        }
    } else if (Inventory_CanAddPin(itemID, 0) == TRUE) {
        return TRUE;
    }
    return FALSE;
}

BOOL Shop_IsPointOnExit(s16 x, s16 y) {
    s16 pos[2]  = {207, 1};
    s16 size[2] = {48, 16};

    if (Shop_IsPointInRect(x, y, pos[0], pos[1], size[0], size[1]) == TRUE) {
        return TRUE;
    }
    return FALSE;
}

s16 Shop_GetTabAtPoint(s16 x, s16 y) {
    s16 posX[5] = {7, 56, 105, 154, 203};
    s16 size[2] = {48, 16};
    s16 i;

    for (i = 0; i < 5; i++) {
        if (Shop_IsPointInRect(x, y, posX[i], 176, size[0], size[1]) == TRUE) {
            return i;
        }
    }
    return -1;
}

BOOL Shop_IsPointOnDropZone(s16 x, s16 y) {
    s16 pos[2]  = {220, 20};
    s16 size[2] = {32, 36};

    if (Shop_IsPointInRect(x, y, pos[0], pos[1], size[0], size[1]) == TRUE) {
        return TRUE;
    }
    return FALSE;
}

s16 Shop_GetSlotAtPoint(s16 x, s16 y) {
    s16 size[2] = {32, 40};
    s16 i;

    for (i = 0; i < 12; i++) {
        s16 left = (i % 6) * 33 + 6;
        s16 top  = (i / 6) * 41 + 23;
#ifdef REGION_USA
        s32 shrink;
        if (left == 171) {
            shrink = 2;
        } else {
            shrink = 0;
        }
        if (Shop_IsPointInRect(x, y, left, top, size[0] - shrink, size[1]) == TRUE) {
            return i;
        }
#else
        if (Shop_IsPointInRect(x, y, left, top, size[0], size[1]) == TRUE) {
            return i;
        }
#endif
    }
    return -1;
}

BOOL Shop_HasTradeInItems(ShopObject* shop, s32 index) {
    u16 i;

    for (i = 0; i < 3; i++) {
        ShopItemSlot* slot   = shop->visibleSlots[index];
        u16           itemID = slot->tradeInItemIDs[i];
        u8            count  = slot->tradeInCounts[i];
        if ((count != 0) && (Shop_GetOwnedCount(itemID) < count)) {
            return FALSE;
        }
    }
    return TRUE;
}

BOOL Shop_CanBuy(ShopObject* shop, s16 index) {
    ShopItemSlot* entry;

    if (index == -1) {
        return FALSE;
    }
    entry = shop->visibleSlots[index];
    if (entry->repeatable == 1) {
        if (entry->isQuest == FALSE) {
            if (entry->cost <= shop->money) {
                return TRUE;
            }
        } else if (Shop_HasTradeInItems(shop, index) == TRUE) {
            return TRUE;
        }
    } else if ((entry->isQuest == TRUE) && (func_02023d88(entry->questIndex) == 0) &&
               (Shop_HasTradeInItems(shop, index) == TRUE))
    {
        return TRUE;
    }
    return FALSE;
}

BOOL Shop_IsPointOnSbar(s16 x, s16 y) {
#ifdef REGION_USA
    s16 pos[2]  = {203, 34};
    s16 size[2] = {15, 61};
#else
    s16 pos[2]  = {205, 34};
    s16 size[2] = {13, 61};
#endif

    if (Shop_IsPointInRect(x, y, pos[0], pos[1], size[0], size[1]) == TRUE) {
        return TRUE;
    }
    return FALSE;
}

BOOL Shop_IsPointOnSbarKnob(s16 x, s16 y, s16 knobX, s16 knobY) {
#ifdef REGION_USA
    s16 size[2] = {15, 21};
#else
    s16 size[2] = {13, 21};
#endif

#ifdef REGION_USA
    if (Shop_IsPointInRect(x, y, (s16)(knobX - 8), (s16)(knobY - 21), size[0], size[1]) == TRUE) {
        return TRUE;
    }
#else
    if (Shop_IsPointInRect(x, y, (s16)(knobX - 6), (s16)(knobY - 21), size[0], size[1]) == TRUE) {
        return TRUE;
    }
#endif
    return FALSE;
}

s16 Shop_GetSbarArrowAtPoint(s16 x, s16 y) {
#ifdef REGION_USA
    s16 pos[2][2] = {
        {201, 21},
        {201, 98},
    };
    s16 size[2] = {17, 9};
#else
    s16 pos[2][2] = {
        {203, 21},
        {203, 98},
    };
    s16 size[2] = {15, 9};
#endif
    s16 i;

    for (i = 0; i < 2; i++) {
        if (Shop_IsPointInRect(x, y, pos[i][0], pos[i][1], size[0], size[1]) == TRUE) {
            return i;
        }
    }
    return -1;
}

s16 Shop_GetConfirmBtnAtPoint(s16 x, s16 y) {
    s16 pos[2][2] = {
        { 44, 108},
        {149, 108},
    };
    s16 size[2] = {63, 19};
    s16 i;

    for (i = 0; i < 2; i++) {
        if (Shop_IsPointInRect(x, y, pos[i][0], pos[i][1], size[0], size[1]) == TRUE) {
            return i;
        }
    }
    return -1;
}

s32 Shop_GetDepartmentStoreId(u8 shopId) {
    switch (shopId) {
        case 1:
        case 2:
        case 3:
        case 4:
            return 0;
        case 6:
        case 7:
        case 8:
        case 9:
            return 5;
        case 14:
        case 15:
        case 16:
        case 17:
            return 13;
        case 19:
        case 20:
        case 21:
        case 22:
            return 18;
        case 26:
        case 27:
        case 28:
        case 29:
            return 25;
        case 31:
        case 32:
        case 33:
        case 34:
            return 30;
        case 43:
        case 44:
        case 45:
        case 46:
            return 42;
        default:
            return -1;
    }
}

BOOL Shop_HasMaxFriendship(ShopObject* shop) {
    switch (shop->portraitIndex) {
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 22:
        case 29:
            return FALSE;
        default:
            if (shop->friendshipPermille >= 1000) {
                return TRUE;
            }
            return FALSE;
    }
}

u8 Shop_GetVoiceSet(ShopObject* shop, u16 clerkId) {
    switch (clerkId) {
        case 18:
        case 28:
            return 0;
        case 2:
        case 8:
        case 9:
        case 10:
        case 11:
        case 22:
        case 23:
        case 30:
        case 31:
        case 34:
            return 1;
        case 15:
        case 16:
        case 17:
        case 26:
            return 2;
        case 29:
            return 3;
        case 20:
            return 4;
        case 5:
        case 12:
        case 19:
        case 27:
            return 5;
        case 3:
        case 4:
        case 6:
        case 21:
        case 32:
            return 6;
        case 0:
        case 1:
        case 13:
        case 14:
            return 7;
        case 7:
        case 33:
            return 8;
        case 25:
            return 9;
        case 24:
            return 10;
        default:
            return 11;
    }
}

void Shop_PlayVoice(ShopObject* shop, u8 voiceSet, u16 kind) {
    s32 voices[10][4] = {
        {1062, 1063, 1064, 1065},
        {1066, 1067, 1068, 1069},
        {1070, 1071, 1072, 1073},
        {1074, 1075, 1076, 1077},
        {1084, 1085, 1086, 1087},
        {1088, 1089, 1090, 1091},
        {1092, 1093, 1094, 1095},
        {1096, 1097, 1098, 1099},
        {1100, 1101, 1102, 1103},
        {1104, 1105, 1106, 1107},
    };
    s32 extraVoices[6] = {1078, 1079, 1080, 1081, 1082, 1083};
    u16 index;

    if (voiceSet == 11) {
        return;
    }
    if (voiceSet == 10) {
        if (kind > 5) {
            OS_WaitForever();
        }
        if (kind == 0) {
            index = RNG_Next(0xFFFF) % 3;
        } else if (kind == 2) {
            index = RNG_Next(0xFFFF) % 2 + 4;
        } else {
            index = kind + 2;
        }
        SndMgr_StartPlayingSE(extraVoices[index]);
        return;
    }
    if (kind > 3) {
        OS_WaitForever();
    }
    if (kind == 2) {
        kind += RNG_Next(0xFFFF) % 2;
    }
    SndMgr_StartPlayingSE(voices[voiceSet][kind]);
}

void Shop_LoadBgResource(MenuBgResource* res, s32 engine, s32 layer, s32 binIndex, s32 palStart, u32 palCount) {
    res->data        = DatMgr_LoadRawData(1, NULL, 0, &Shop_BinIdentifiers[binIndex]);
    res->charData    = Data_GetPackEntryData(res->data, 1);
    res->screenMap   = Data_GetPackEntryData(res->data, 2);
    res->paletteData = Data_GetPackEntryData(res->data, 3);
    if (engine == DISPLAY_MAIN) {
        MenuBg_AllocResources(res, DISPLAY_MAIN, layer, palStart, palCount);
    } else {
        MenuBg_AllocResources(res, DISPLAY_SUB, layer, palStart, palCount);
    }
}

void Shop_LoadBgResourceWithScreen(MenuBgResource* res, s32 engine, s32 layer, s32 binIndex, s32 screenIndex, s32 palStart,
                                   u32 palCount) {
    res->data        = DatMgr_LoadRawData(1, NULL, 0, &Shop_BinIdentifiers[binIndex]);
    res->charData    = Data_GetPackEntryData(res->data, 1);
    res->screenMap   = Data_GetPackEntryData(res->data, screenIndex + 2);
    res->paletteData = Data_GetPackEntryData(res->data, 3);
    if (engine == DISPLAY_MAIN) {
        MenuBg_AllocResources(res, DISPLAY_MAIN, layer, palStart, palCount);
    } else {
        MenuBg_AllocResources(res, DISPLAY_SUB, layer, palStart, palCount);
    }
}

void Shop_LoadBgScreen(MenuBgResource* res, Data* data, s32 engine, s32 layer, s32 screenIndex) {
    res->screenMap = Data_GetPackEntryData(data, screenIndex);
    if (engine == DISPLAY_MAIN) {
        MenuBg_AllocScreen(res, DISPLAY_MAIN, layer);
    } else {
        MenuBg_AllocScreen(res, DISPLAY_SUB, layer);
    }
}

void Shop_LoadBgResourcePacked(MenuBgResource* res, s32 engine, s32 layer, s32 binIndex, u16 packIndex, s32 palStart,
                               u32 palCount) {
    res->data        = DatMgr_LoadPackEntry(1, NULL, 0, &Shop_BinIdentifiers[binIndex], packIndex, 0);
    res->charData    = Data_GetPackEntryData(res->data, 1);
    res->screenMap   = Data_GetPackEntryData(res->data, 2);
    res->paletteData = Data_GetPackEntryData(res->data, 3);
    if (engine == DISPLAY_MAIN) {
        MenuBg_AllocResources(res, DISPLAY_MAIN, layer, palStart, palCount);
    } else {
        MenuBg_AllocResources(res, DISPLAY_SUB, layer, palStart, palCount);
    }
}

void Shop_ReleaseBgResource(MenuBgResource* res, s32 engine) {
    if (engine == DISPLAY_MAIN) {
        MenuBg_ReleaseResources(res, DISPLAY_MAIN);
    } else {
        MenuBg_ReleaseResources(res, DISPLAY_SUB);
    }
    DatMgr_ReleaseData(res->data);
}

void Shop_ReleaseBgScreen(MenuBgResource* res, s32 engine) {
    if (engine == DISPLAY_MAIN) {
        BgResMgr_ReleaseScreen(g_BgResourceManagers[DISPLAY_MAIN], res->screenResource);
    } else {
        BgResMgr_ReleaseScreen(g_BgResourceManagers[DISPLAY_SUB], res->screenResource);
    }
}

void Shop_ReloadBgResource(MenuBgResource* res, s32 engine, s32 layer, s32 binIndex, s32 palStart, u32 palCount) {
    Shop_ReleaseBgResource(res, engine);
    Shop_LoadBgResource(res, engine, layer, binIndex, palStart, palCount);
}

void Shop_ReloadBgScreen(MenuBgResource* res, Data* data, s32 engine, s32 layer, s32 screenIndex) {
    Shop_ReleaseBgScreen(res, engine);
    Shop_LoadBgScreen(res, data, engine, layer, screenIndex);
}

void Shop_ClearBgResource(MenuBgResource* res) {
    res->data            = NULL;
    res->screenResource  = NULL;
    res->charResource    = NULL;
    res->paletteResource = NULL;
    res->screenMap       = NULL;
    res->charData        = NULL;
    res->paletteData     = NULL;
}

void Shop_LoadBackgrounds(ShopObject* shop) {
    s32             i;
    MenuBgResource* subRes  = &shop->resources[0];
    MenuBgResource* mainRes = &shop->resources[4];

    for (i = 0; i < 4; i++) {
        Shop_ClearBgResource(subRes);
        Shop_ClearBgResource(mainRes);
        subRes += 1;
        mainRes += 1;
    }

    Shop_LoadBgResource(&shop->resources[5], DISPLAY_MAIN, 1, 0, 15, 1);
    if (shop->slots[shop->selectedSlot].itemID == 0xFFFF) {
        Shop_LoadBgResourceWithScreen(&shop->resources[7], DISPLAY_MAIN, 3, 1, 0, 0, 6);
    } else {
        s32 category = Inventory_GetCategory(shop->slots[shop->selectedSlot].itemID);
#ifdef REGION_USA
        if (category == ITEM_CATEGORY_PIN) {
            Shop_LoadBgResourceWithScreen(&shop->resources[7], DISPLAY_MAIN, 3, 1, 8, 0, 6);
        } else if (category == ITEM_CATEGORY_THREAD) {
#else
        if (category == ITEM_CATEGORY_PIN || category == ITEM_CATEGORY_THREAD) {
#endif
            Shop_LoadBgResourceWithScreen(&shop->resources[7], DISPLAY_MAIN, 3, 1, 0, 0, 6);
        } else {
            Shop_LoadBgResourceWithScreen(&shop->resources[7], DISPLAY_MAIN, 3, 1, 2, 0, 6);
        }
    }
    Shop_LoadBgScreen(&shop->resources[6], shop->resources[7].data, DISPLAY_MAIN, 2, 9);
    Shop_LoadBgResource(&shop->resources[1], DISPLAY_SUB, 1, 6, 15, 1);
    Shop_LoadBgResourcePacked(&shop->resources[3], DISPLAY_SUB, 3, 7, shop->bgPackIndex, 0, 14);
}

void Shop_UpdateBackgrounds(ShopObject* shop) {
    return;
}

void Shop_ReleaseBackgrounds(ShopObject* shop) {
    Shop_ReleaseBgResource(&shop->resources[5], DISPLAY_MAIN);
    Shop_ReleaseBgScreen(&shop->resources[6], DISPLAY_MAIN);
    Shop_ReleaseBgResource(&shop->resources[7], DISPLAY_MAIN);
    Shop_ReleaseBgResource(&shop->resources[1], DISPLAY_SUB);
    Shop_ReleaseBgResource(&shop->resources[3], DISPLAY_SUB);
}
