#include "Field/FieldRegion.h"

#include "Engine/Core/Memory.h"
#include "Engine/Core/System.h"
#include "Engine/File/DatMgr.h"
#include "Save/FriendData.h"
#include "Save/Inventory.h"
#include "Save/MainData.h"
#include "Save/Savefile.h"
#include "Save/Stats.h"
#include "common_data.h"

#include <math.h>
#include <nitro/mi/cpumem.h>
#include <nitro/os.h>
#include <nitro/types.h>

typedef struct {
    f64 unk_00;
    f64 unk_08;
    f64 unk_10;
} data_0205c2dc_t;

struct SaveState gSaveState = {0};

const s32           data_0205c120;
const BinIdentifier data_0205c128 = {30, "Apl_Tak/ItemData.bin"};
const BinIdentifier data_0205c130 = {30, "Apl_Tak/TreasureData.bin"};
const BinIdentifier data_0205c138 = {3, "Apl_Tak/ItemData.bin"};
const BinIdentifier data_0205c140 = {30, "Apl_Tak/ItemData.bin"};
const BinIdentifier data_0205c148;
const BinIdentifier data_0205c150 = {43, "../Data/BadgeData.bin"};
const BinIdentifier data_0205c158 = {30, "../Data/BadgeData.bin"};
const BinIdentifier data_0205c160;
const BinIdentifier data_0205c168 = {30, "../Data/BadgeData.bin"};
const BinIdentifier data_0205c170 = {3, "Apl_Tak/ItemData.bin"};
const BinIdentifier data_0205c178 = {30, "Apl_Tak/FoodData.bin"};
const BinIdentifier data_0205c180 = {3, "Apl_Tak/ItemData.bin"};
const BinIdentifier data_0205c188 = {30, "../Data/BadgeData.bin"};
const s32           data_0205c1e4;

const u16 SecretReportStarRequirements[22] = {
    1, 3, 4, 4, 4, 4, 4, 1, 4, 4, 4, 4, 4, 4, 4, 4, 4, 3, 4, 4, 4, 4,
};

const s32             data_0205c270[13];
const data_0205c2dc_t data_0205c2dc[8];

static void Stats_ResetPlayerStats(PlayerStats* stats) {
    stats->unk_00         = 0;
    stats->baseHealth     = 0;
    stats->currentLevel   = 1;
    stats->maxLevel       = stats->currentLevel;
    stats->expToNextLevel = stats->maxLevel * 100;
    stats->money          = 0;
    stats->attack         = 10;
    stats->defense        = 0;
    stats->dropRate       = 1;
    stats->bravery        = 15;
    stats->activePartner  = 255;

    stats->difficulty   = 1;
    stats->partnerAI    = 2;
    stats->pinDeck      = 0;
    stats->unk_19_6     = 0;
    stats->pinQuickSell = 0;

    stats->pinAutoArrange   = 0;
    stats->pinAutoArrangeBy = 2;

    for (s32 i = 0; i < 4; i++) {
        stats->equippedThreads[i] = 0xFFFF;
        stats->unk_24[i]          = 0;
    }

    stats->foodItem         = 0xffff;
    stats->foodBytesLeft    = 0;
    stats->foodCapacityLeft = 24;
}

static void Stats_ResetFriendStats(FriendStats* stats) {
    for (s32 friendIdx = 0; friendIdx < 3; friendIdx++) {
        stats->attack  = 10;
        stats->defense = 0;
        stats->sync    = 500;

        if (friendIdx == 0) {
            stats->bravery = 110; // Shiki
        } else if (friendIdx == 1) {
            stats->bravery = 40;  // Joshua
        } else {
            stats->bravery = 5;   // Beat
        }

        for (s32 j = 0; j < 4; j++) {
            stats->equippedThreads[j] = 0xFFFF;
            stats->unk_10[j]          = 0;
        }

        stats->foodItem         = 0xFFFF;
        stats->foodBytesLeft    = 0;
        stats->foodCapacityLeft = 24;
        stats++;
    }
}

static void Inventory_ResetEquippedPins(EquippedPin* equippedPins) {
    for (s32 i = 0; i < 6; i++) {
        equippedPins[i].pinID             = 0xFFFF;
        equippedPins[i].flags.bits.level  = 1;
        equippedPins[i].battlePP          = 0;
        equippedPins[i].minglePP          = 0;
        equippedPins[i].shutdownPP        = 0;
        equippedPins[i].unk_08            = 0;
        equippedPins[i].flags.bits.unk_07 = 1;
    }
}

static void Inventory_ResetStockpilePins(StockpilePin* stockpilePins) {
    for (s32 i = 0; i < 256; i++) {
        stockpilePins[i].pinID             = 0xFFFF;
        stockpilePins[i].flags.bits.level  = 1;
        stockpilePins[i].battlePP          = 0;
        stockpilePins[i].minglePP          = 0;
        stockpilePins[i].shutdownPP        = 0;
        stockpilePins[i].flags.bits.unk_07 = 1;
    }
}

static void Inventory_ResetMasteredPins(MasteredPin* masteredPins) {
    s32          i;
    MasteredPin* pMVar1 = masteredPins;

    for (i = 0; i < 304; i++) {
        masteredPins[i].pinID     = 0xffff;
        pMVar1->flags.bits.level  = 100;
        masteredPins[i].count     = 0;
        pMVar1->flags.bits.unk_07 = 1;
        pMVar1++;
    }
}

static void Inventory_ResetStoredItems(InventoryItem* items) {
    s32            i;
    InventoryItem* item = items;
    for (i = 0; i < 472; i++) {
        items[i].itemID                  = 0xFFFF;
        item->flags.bits.count           = 0;
        item->flags.bits.unk_04          = 1;
        item->flags.bits.abilityUnlocked = 0;
        item++;
    }
}

static void func_02022284(void*) {
    // Not yet implemented
}

static void func_02022424(s32* arg0) {
    for (s32 i = 0; i < 35; i++) {
        arg0[i] = 0;
    }
}

static void Stats_ResetExperience(Experience* experience) {
    experience->unk_0   = (experience->unk_0 & ~0x7F);
    experience->unk_0   = (experience->unk_0 & 0xFFFF007F);
    experience->unk_2   = (experience->unk_2 & (s16)(0xFFFF007F >> 7));
    experience->unk_2   = (experience->unk_2 & ~0xE00);
    experience->current = 0;
    experience->unk_8   = 0;
}

static void func_02022488(void*) {
    // Not yet implemented
}

static void func_020224f4(void*) {
    // Not yet implemented
}

static void func_02022534(void*) {
    // Not yet implemented
}

static void func_0202254c(void*) {
    // Not yet implemented
}

static void func_0202255c(ThreadFlags* flags) {
    for (u16 i = 0; i < 280; i++) {
        flags[i].abilityRevealed = 0;
        flags[i].unk_01          = 0;
    }
}

static void func_0202258c(void*) {
    // Not yet implemented
}

static void func_020225c4(void*) {
    // Not yet implemented
}

static void func_020225ec(void*) {
    // Not yet implemented
}

static void Savefile_ResetSecretReports(SecretReport* report) {
    for (s32 i = 0; i < 22; i++) {
        for (s32 j = 0; j < 4; j++) {
            report[i].completedStars[j] = 0;
        }
    }
}

static void func_02022640(void*) {
    // Not yet implemented
}

// Nonmatching: Major differences in data access and instruction order
void Savefile_ResetAllGameplay(MainData* arg0) {
    Stats_ResetPlayerStats(&arg0->playerStats);
    Stats_ResetFriendStats(arg0->friendStats);
    Inventory_ResetEquippedPins(arg0->equippedPins);
    Inventory_ResetStockpilePins(arg0->stockpilePins);
    Inventory_ResetMasteredPins(arg0->masteredPins);
    Inventory_ResetStoredItems(arg0->inventoryItems);
    func_02022284(arg0->brandTrends);
    func_02022424(arg0->unk_1A18);
    Stats_ResetExperience(&arg0->experience);
    arg0->chapter     = 0;
    arg0->currentArea = 0;
    arg0->unk_1AB2    = 1;
    arg0->unk_1AB3    = 0;
    arg0->unk_1AB4    = 1;
    arg0->unk_1AB6    = 0;
    arg0->unk_1AB8    = 0;

    for (u16 i = 0; i < ARRAY_LEN(arg0->unk_1ABA); i++) {
        arg0->unk_1ABA[i] = -1;
    }

    arg0->unk_1AC0 = 0;
    arg0->unk_1AB9 = 0;
    func_02022488(&arg0->mingleShop);
    func_02022488(&arg0->unk_1AF2);
    func_020224f4(&arg0->mingleFriends);
    func_02022534(&arg0->civviesMet);
    func_0202254c(&arg0->unk_1D84);

    arg0->unk_1D94 = 0;

    for (u16 i = 0; i < ARRAY_LEN(arg0->unk_1D98); i++) {
        arg0->unk_1D98[i] = 0;
    }

    for (u16 deck = 0; deck < 4; deck++) {
        for (u16 slot = 0; slot < 6; slot++) {
            arg0->pinLayouts[deck][slot].pinID      = 0xFFFF;
            arg0->pinLayouts[deck][slot].battlePP   = 0;
            arg0->pinLayouts[deck][slot].minglePP   = 0;
            arg0->pinLayouts[deck][slot].shutdownPP = 0;
            arg0->pinLayouts[deck][slot].unk_08     = 0;
            arg0->pinLayouts[deck][slot].flags.raw  = (arg0->pinLayouts[deck][slot].flags.raw & 0x80) | 0x81;
        }
    }

    func_0202255c(arg0->threadFlags);
    func_0202258c(&arg0->battleTouchSlots);
    func_020225c4(arg0->noiseRecords);
    func_020225ec(arg0->bestDefeatTimes);
    Savefile_ResetSecretReports(arg0->secretReports);

    gSaveData.unk_2324 = 0;

    for (u16 i = 0; i < ARRAY_LEN(arg0->unk_2326); i++) {
        arg0->unk_2326[i] = 0;
    }

    func_02022640(&arg0->lastNickName);
    arg0->unk_242C = 0;
    arg0->bgmFile  = 0;
    arg0->unk_2432 = 0;
    arg0->unk_2434 = 0;
    arg0->unk_2436 = 0;
    arg0->unk_2438 = 0;
    arg0->unk_243A = 0;
    arg0->unk_243C = 0;
    arg0->unk_243E = 0;
}

u16 Inventory_GetCategorizedIndex(u16 itemIndex) {
    if (itemIndex == 0xffff) {
        return 0xffff;
    }
    if (itemIndex < 304) {
        return itemIndex;
    }
    if (itemIndex < 584) {
        return itemIndex - 304;
    }
    if (itemIndex < 626) {
        return itemIndex - 584;
    }
    return itemIndex - 626;
}

ItemCategory Inventory_GetCategory(u16 itemIndex) {
    ItemCategory category = ITEM_CATEGORY_INVALID;

    if (itemIndex != 0xffff) {
        if (itemIndex < 304) {
            category = ITEM_CATEGORY_PIN;
        } else if (itemIndex < 584) {
            category = ITEM_CATEGORY_THREAD;
        } else if (itemIndex < 626) {
            category = ITEM_CATEGORY_FOOD;
        } else {
            category = ITEM_CATEGORY_SWAG;
        }
    }
    return category;
}

// Nonmatching: Regswaps
u16 Inventory_GetOpenPinStockpileCapacity(void) {
    RawPinData pinData;

    u16 var_r7 = 0;
    for (u16 deck = 0; deck < 4; deck++) {
        for (u16 slot = 0; slot < 6; slot++) {
            u32 deckOff = deck * 0x3C;
            u32 slotOff = slot * 0xA;
            u16 pinID   = gSaveData.pinLayouts[deck][slot].pinID;

            if (pinID != 0xFFFF) {
                Data_LoadToBuffer(1, pinData, &data_0205c188, pinID);
                if (pinData.maxLevel != gSaveData.pinLayouts[deck][slot].flags.bits.level) {
                    var_r7 += 1;
                }
            }
        }
    }

    for (u16 i = 0; i < 256; i++) {
        if (gSaveData.stockpilePins[i].pinID != 0xFFFF) {
            var_r7++;
        }
    }

    if (var_r7 > 256) {
        return 0;
    }
    return 256 - var_r7;
}

BOOL Inventory_CanAddPin(u16 itemID, s32 arg1) {
    RawPinData pinData;

    ItemCategory category = Inventory_GetCategory(itemID);

    if (itemID >= 776) {
        return FALSE;
    }

    if (arg1 == 1) {
        Data_LoadToBuffer(1, pinData, &data_0205c158, itemID);
        if (pinData.maxLevel == 1) {
            arg1 = 2;
        }
    }

    if (category == ITEM_CATEGORY_PIN) {
        if (arg1 == 1) {
            if (Inventory_GetOpenPinStockpileCapacity() != 0) {
                return TRUE;
            }
        } else if (arg1 == 2) {
            for (u16 i = 0; i < 304; i++) {
                if (itemID == gSaveData.masteredPins[i].pinID) {
                    return gSaveData.masteredPins[i].count < 99;
                }
            }

            for (u16 i = 0; i < 304; i++) {
                if (gSaveData.masteredPins[i].pinID == 0xFFFF) {
                    return TRUE;
                }
            }
        }
    } else if (Inventory_GetOwnedCount(itemID) < 9) {
        return TRUE;
    }
    return FALSE;
}

static void Inventory_AddStockpiledPin(u16 pinIdx, s32 pinID, u8 flag) {
    gSaveData.stockpilePins[pinIdx].pinID             = pinID;
    gSaveData.stockpilePins[pinIdx].battlePP          = 0;
    gSaveData.stockpilePins[pinIdx].minglePP          = 0;
    gSaveData.stockpilePins[pinIdx].shutdownPP        = 0;
    gSaveData.stockpilePins[pinIdx].flags.bits.level  = 1;
    gSaveData.stockpilePins[pinIdx].flags.bits.unk_07 = flag;
}

static void Inventory_AddMasteredPin(u16 pinIdx, s32 pinID, u8 flag) {
    gSaveData.masteredPins[pinIdx].pinID             = pinID;
    gSaveData.masteredPins[pinIdx].flags.bits.unk_07 = flag;

    gSaveData.masteredPins[pinIdx].count++;
    if (gSaveData.masteredPins[pinIdx].count > 99) {
        gSaveData.masteredPins[pinIdx].count = 99;
    }
}

static void Inventory_AddStockItem(u16 arg0, s32 arg1, u8 arg2) {
    gSaveData.inventoryItems[arg0].itemID                     = arg1;
    gSaveData.inventoryItems[arg0].flags.bits.unk_04          = arg2;
    gSaveData.inventoryItems[arg0].flags.bits.abilityUnlocked = 0;
    gSaveData.inventoryItems[arg0].flags.bits.count++;

    if (gSaveData.inventoryItems[arg0].flags.bits.count > 9) {
        gSaveData.inventoryItems[arg0].flags.bits.count = 9;
    }
}

// Nonmatching: Difference in arg1 arithmetic
BOOL Inventory_AddItem(u16 itemID, s32 arg1) {
    RawPinData   pinData;
    ItemCategory category = Inventory_GetCategory(itemID);
    u8           flag;
    s32          temp_r0_2;

    if (itemID >= 776) {
        return FALSE;
    }
    if (arg1 == 1) {
        Data_LoadToBuffer(1, pinData, &data_0205c160, itemID);
        if (pinData.maxLevel == 1) {
            arg1 = 2;
        }
    }

    temp_r0_2 = arg1 & 0xF;
    flag      = (arg1 & 0xF000) != 0x1000;

    if (category == ITEM_CATEGORY_PIN) {
        if (temp_r0_2 == 1) {
            if (Inventory_GetOpenPinStockpileCapacity() == 0) {
                return FALSE;
            }
            for (u16 i = 0; i < 256; i++) {
                if (gSaveData.stockpilePins[i].pinID == 0xFFFF) {
                    Inventory_AddStockpiledPin(i, itemID, flag);
                    return TRUE;
                }
            }
        } else if (temp_r0_2 == 2) {
            for (u16 i = 0; i < 304; i++) {
                if (itemID == gSaveData.masteredPins[i].pinID) {
                    Inventory_AddMasteredPin(i, itemID, flag);
                    return TRUE;
                }
            }

            for (u16 i = 0; i < 304; i++) {
                if (gSaveData.masteredPins[i].pinID == 0xFFFF) {
                    Inventory_AddMasteredPin(i, itemID, flag);
                    return TRUE;
                }
            }
        }
        return FALSE;
    } else {
        for (u16 i = 0; i < 472; i++) {
            if (itemID == gSaveData.inventoryItems[i].itemID) {
                Inventory_AddStockItem(i, itemID, flag);
                return TRUE;
            }
        }

        for (u16 i = 0; i < 472; i++) {
            if (gSaveData.inventoryItems[i].itemID == 0xFFFF) {
                Inventory_AddStockItem(i, itemID, flag);
                return TRUE;
            }
        }
        return FALSE;
    }
}

// Nonmatching: Regswaps
u32 Inventory_GetOwnedCount(u16 arg0) {

    ItemCategory category = Inventory_GetCategory(arg0);

    u16 var_r3 = 0;

    if (arg0 >= 776) {
        return 0;
    }

    if (category == ITEM_CATEGORY_PIN) {
        for (u16 deck = 0; deck < 4; deck++) {
            for (u16 slot = 0; slot < 6; slot++) {
                if (arg0 == gSaveData.pinLayouts[deck][slot].pinID) {
                    var_r3++;
                }
            }
        }

        for (u16 i = 0; i < 256; i++) {
            if (arg0 == gSaveData.stockpilePins[i].pinID) {
                var_r3++;
            }
        }

        for (u16 i = 0; i < 304; i++) {
            if (arg0 == gSaveData.masteredPins[i].pinID) {
                var_r3 += gSaveData.masteredPins[i].count;
                break;
            }
        }
    } else {
        for (u16 i = 0; i < 4; i++) {
            if (arg0 == gSaveData.playerStats.equippedThreads[i]) {
                var_r3 += 1;
            }
        }

        for (u16 friendIdx = 0; friendIdx < 3; friendIdx++) {
            for (u16 slot = 0; slot < 4; slot++) {
                if (arg0 == gSaveData.friendStats[friendIdx].equippedThreads[slot]) {
                    var_r3++;
                }
            }
        }

        for (u16 i = 0; i < 472; i++) {
            if (arg0 == gSaveData.inventoryItems[i].itemID) {
                var_r3 += gSaveData.inventoryItems[i].flags.bits.count;
                break;
            }
        }
    }
    return var_r3;
}

// Nonmatching: Some missing/reordered instructions, data access differences
s32 Inventory_HasRequiredQuantity(u16 itemID, u32 arg1, s32 arg2) {
    ItemCategory category = Inventory_GetCategory(itemID);
    u32          owned    = 0;

    if (itemID >= 776) {
        return 0;
    }

    if (category == ITEM_CATEGORY_PIN) {
        for (u16 deck = 0; deck < 4; deck++) {
            for (u16 slot = 0; slot < 6; slot++) {
                u32 deckOff = deck * 0x3C;
                u32 slotOff = slot * 0xA;

                if ((gSaveData.pinLayouts[deck][slot].pinID == itemID) &&
                    (arg2 <= gSaveData.pinLayouts[deck][slot].flags.bits.level))
                {
                    owned = (owned + 1) & 0xFFFF;
                }
            }
        }

        for (u16 i = 0; i < 256; i++) {
            if ((gSaveData.stockpilePins[i].pinID == itemID) && (arg2 <= gSaveData.stockpilePins[i].flags.bits.level)) {
                owned = (owned + 1) & 0xFFFF;
            }
        }

        for (u16 i = 0; i < 304; i++) {
            if ((gSaveData.masteredPins[i].pinID == itemID) && (gSaveData.masteredPins[i].flags.bits.level >= arg2)) {
                owned = (owned + gSaveData.masteredPins[i].count) & 0xFFFF;
                break;
            }
        }

        return owned >= arg1;
    } else {
        for (u16 i = 0; i < 4; i++) {
            if (gSaveData.playerStats.equippedThreads[i] == itemID) {
                owned = (owned + 1) & 0xFFFF;
            }
        }

        for (u16 ch = 0; ch < 3; ch++) {
            for (u16 slot = 0; slot < 4; slot++) {
                if (gSaveData.friendStats[ch].equippedThreads[slot] == itemID) {
                    owned = (owned + 1) & 0xFFFF;
                }
            }
        }

        for (u16 i = 0; i < 472; i++) {
            if (gSaveData.inventoryItems[i].itemID == itemID) {
                owned = (owned + gSaveData.inventoryItems[i].flags.bits.count) & 0xFFFF;
                break;
            }
        }

        return owned >= arg1;
    }
}

// Nonmatching: Significant differences, needs reworked
s32 func_02023480(u32 arg0, s32 arg1) {
    u32  buffer[48]; // 0xc0 bytes = 192 bytes = 48 words
    u32* src;
    u32* dst;
    s32  i;
    s32  offset;
    f64  temp;
    f64  val0;
    f64  val1;
    f64  val2;
    u32  temp0, temp1, temp2, temp3;

    // Copy data using a loop to match original assembly
    src = (u32*)&data_0205c2dc;
    dst = buffer;

    for (i = 12; i != 0; i--) {
        temp0  = src[0];
        temp1  = src[1];
        temp2  = src[2];
        temp3  = src[3];
        dst[0] = temp0;
        dst[1] = temp1;
        dst[2] = temp2;
        dst[3] = temp3;
        src += 4;
        dst += 4;
    }

    if (arg0 <= 1) {
        return 0;
    }

    temp   = (f64)(arg0 - 1);
    offset = arg1 * 0x18;

    val0 = temp * *(f64*)((u8*)buffer + 0x10 + offset);
    val1 = temp * *(f64*)((u8*)buffer + 0x8 + offset);
    val2 = temp * *(f64*)((u8*)buffer + 0x0 + offset);

    return (u32)(val2 + pow(val0, val1));
}

// Nonmatching: Arithmetic differences
s32 func_0202353c(u16 arg0) {
    u16 temp_r5 = (u16)((arg0 >> 0x1F) + (((arg0 << 0x1C) - (arg0 >> 0x1F)) >> 0x1C));

    if (arg0 >= 0x2F) {
        OS_WaitForever();
    }

    return (gSaveData.unk_1ABA[arg0] & (1 << temp_r5)) != 0;
}

u16 func_02023588(void) {
    return gSaveState.unk_20.unk_1AC0;
}

void func_02023598(s16 arg0) {
    gSaveState.unk_20.unk_1AC0 = arg0;
}

void func_020235a8(void) {
    if (gSaveState.unk_20.unk_1D94 < 216000000) {
        gSaveState.unk_20.unk_1D94++;
    }
}

void func_020235cc(u32 arg0, s32 arg1) {
    if (arg0 >= 41) {
        OS_WaitForever();
    }
    gSaveData.unk_1D98[arg0] |= arg1;
}

void func_020235fc(u32 arg0, s32 arg1) {
    if (arg0 >= 41) {
        OS_WaitForever();
    }
    gSaveData.unk_1D98[arg0] &= ~arg1;
}

void func_02023630(s32 arg0) {
    for (u16 i = 0; i < 41; i++) {
        gSaveData.unk_1D98[i] &= ~arg0;
    }
}

s32 func_0202366c(u32 arg0, s32 arg1) {
    if (arg0 >= 41) {
        OS_WaitForever();
    }
    if (arg1 & gSaveData.unk_1D98[arg0]) {
        return 1;
    }
    return 0;
}

s32 func_020236a0(void) {
    for (u16 i = 0; i < 41; i++) {
        if ((gSaveData.unk_1D98[i] & 0x6) != 0) {
            return 1;
        }
    }
    return 0;
}

s16 Stats_GetEffectiveValue(ActivePartner activePartner, StatType statType) {
    RawItemData  itemData;
    u16          itemID;
    ItemCategory itemCategory;

    s16 stat = 0;

    if (statType == STAT_ATTACK) {
        stat += gSaveData.playerStats.attack;
    } else if (statType == STAT_DEFENSE) {
        stat += gSaveData.playerStats.defense;
    } else {
        stat += gSaveData.playerStats.baseHealth;
    }

    u16 i;
    for (i = 0; i < 4; i++) {
        itemID       = gSaveData.playerStats.equippedThreads[i];
        itemCategory = Inventory_GetCategory(itemID);

        if ((itemID != 0xFFFF) && (itemCategory == ITEM_CATEGORY_THREAD)) {
            Data_LoadToBuffer(1, itemData, &data_0205c170, Inventory_GetCategorizedIndex(itemID));

            if (statType == STAT_ATTACK) {
                stat += itemData.attack;
            } else if (statType == STAT_DEFENSE) {
                stat += itemData.defense;
            } else {
                stat += itemData.health;
            }
        }
    }

    if ((statType == STAT_HEALTH) && (activePartner != PARTNER_NONE)) {
        for (i = 0; i < 4; i++) {
            itemID       = gSaveData.friendStats[activePartner].equippedThreads[i];
            itemCategory = Inventory_GetCategory(itemID);

            if ((itemID != 0xFFFF) && (itemCategory == ITEM_CATEGORY_THREAD)) {
                Data_LoadToBuffer(1, itemData, &data_0205c170, Inventory_GetCategorizedIndex(itemID));
                stat += itemData.health;
            }
        }
    }
    if (stat < 0) {
        stat = 0;
    }
    return stat;
}

// Nonmatching: Differences in arithmetic, data access, and instruction order
u32 Stats_GetMaxHealth(ActivePartner activePartner, u16 playerLevel) {
    RawItemData itemData;

    u16 health = (((playerLevel - 1) * 50) + 200 + gSaveData.playerStats.baseHealth);

    for (u16 i = 0; i < 4; i++) {
        u16          itemID       = gSaveData.playerStats.equippedThreads[i];
        ItemCategory itemCategory = Inventory_GetCategory(itemID);
        if ((itemID != 0xFFFF) && (itemCategory == ITEM_CATEGORY_THREAD)) {
            Data_LoadToBuffer(1, itemData, &data_0205c180, Inventory_GetCategorizedIndex(itemID));
            health += itemData.health;
        }
    }

    if (activePartner != PARTNER_NONE) {
        for (u16 i = 0; i < 4; i++) {
            u16          itemID       = gSaveData.friendStats[activePartner].equippedThreads[i];
            ItemCategory itemCategory = Inventory_GetCategory(itemID);
            if ((itemID != 0xFFFF) && (itemCategory == ITEM_CATEGORY_THREAD)) {
                Data_LoadToBuffer(1, itemData, &data_0205c180, Inventory_GetCategorizedIndex(itemID));
                health += itemData.health;
            }
        }
    }
    if (health < 1) {
        health = 1;
    }
    return health;
}

s16 Stats_GetEffectiveFriendValue(ActivePartner activePartner, StatType statType) {
    RawItemData  itemData;
    u16          itemID;
    ItemCategory itemCategory;

    s16 stat = 0;

    if ((statType != STAT_HEALTH) && (activePartner != PARTNER_NONE)) {
        if (statType == STAT_ATTACK) {
            stat += gSaveData.friendStats[activePartner].attack;
        } else if (statType == STAT_DEFENSE) {
            stat += gSaveData.friendStats[activePartner].defense;
        }

        for (u16 i = 0; i < 4; i++) {
            itemID       = gSaveData.friendStats[activePartner].equippedThreads[i];
            itemCategory = Inventory_GetCategory(itemID);

            if ((itemID != 0xFFFF) && (itemCategory == ITEM_CATEGORY_THREAD)) {
                Data_LoadToBuffer(1, itemData, &data_0205c138, Inventory_GetCategorizedIndex(itemID));
                if (statType == STAT_ATTACK) {
                    stat += itemData.attack;
                } else if (statType == STAT_DEFENSE) {
                    stat += itemData.defense;
                }
            }
        }
    }

    if (stat < 0) {
        stat = 0;
    }
    return stat;
}

s32 func_02023b7c(u16 itemID) {
    u32          itemIdx  = Inventory_GetCategorizedIndex(itemID);
    ItemCategory category = Inventory_GetCategory(itemID);

    if ((itemID == 0xFFFF) || (category != ITEM_CATEGORY_THREAD)) {
        return 0;
    }
    if (itemIdx > 279) {
        return 0;
    }
    return gSaveData.threadFlags[itemIdx].abilityRevealed != 0;
}

s32 func_02023be8(u16 itemID, s32 arg1) {
    RawPinData      pinData;
    RawItemData     itemData;
    RawFoodData     foodData;
    RawTreasureData treasureData;

    u32 itemIdx = Inventory_GetCategorizedIndex(itemID);

    s32 var_r5;
    switch (Inventory_GetCategory(itemID)) {
        case ITEM_CATEGORY_PIN: {
            Data* data = Data_Load(1, pinData, &data_0205c168, itemIdx);
            if (arg1 == 1) {
                var_r5 = pinData.price;
            } else {
                var_r5 = ((pinData.maxLevel - 1) * pinData.priceGrowth) + pinData.price;
            }
            DatMgr_ReleaseData(data);
        } break;

        case ITEM_CATEGORY_THREAD: {
            Data* data = Data_Load(1, itemData, &data_0205c128, itemIdx);
            var_r5     = itemData.unk_04;
            DatMgr_ReleaseData(data);
        } break;

        case ITEM_CATEGORY_FOOD: {
            Data* data = Data_Load(1, foodData, &data_0205c178, itemIdx);
            var_r5     = foodData.unk_04;
            DatMgr_ReleaseData(data);
        } break;

        case ITEM_CATEGORY_SWAG: {
            Data* data = Data_Load(1, treasureData, &data_0205c130, itemIdx);
            var_r5     = treasureData.unk_04;
            DatMgr_ReleaseData(data);
        } break;

        default:
            OS_WaitForever();
            break;
    }
    return var_r5;
}

void Inventory_SetHelpSeen(s32 arg0) {
    gSaveState.unk_20.unk_2324 |= (1 << arg0);
}

s32 Inventory_IsHelpSeen(s32 arg0) {
    s32 var_r2 = 1;
    if ((gSaveState.unk_20.unk_2324 & (1 << arg0)) == 0) {
        var_r2 = 0;
    }
    return var_r2;
}

// Nonmatching: Arithmetic differences
void func_02023d3c(u32 arg0) {
    u32 temp_r2 = arg0 >> 0x1F;
    u16 temp_r5 = temp_r5 >> 0x10;
    u32 temp_r4 = temp_r5 = arg0 << 0xC;
    temp_r5               = (temp_r2 + (((arg0 << 0x1C) - (s16)temp_r2) >> 0x1C));
    if (arg0 >= 0x100) {
        OS_WaitForever();
    }
    gSaveData.unk_2326[temp_r4] |= (1 << temp_r5);
}

// Nonmatching: Arithmetic differences
s32 func_02023d88(u32 arg0) {
    u32 temp_r2  = arg0 << 0x1C;
    u32 new_var  = temp_r2;
    temp_r2      = arg0 >> 0x1F;
    u32 new_var2 = (arg0 << 0xC) >> 0x10;
    u16 temp_r5  = (temp_r2 + ((new_var - temp_r2) >> 0x1C));
    if (arg0 >= 0x100) {
        OS_WaitForever();
    }
    s32 var_r0 = 1;
    if (!(gSaveData.unk_2326[(arg0 << 0xC) >> 0x10] & (1 << temp_r5))) {
        var_r0 = 0;
    }
    return var_r0;
}

BOOL func_02023dd4(u32 arg0) {
    u16 i;

    // Check if all player equipped slots are empty
    for (i = 0; i < 4; i++) {
        if (gSaveData.playerStats.equippedThreads[i] != 0xFFFF) {
            return FALSE;
        }
    }

    // If character index valid, check if all friend equipped slots are empty
    if (arg0 < 3) {
        for (i = 0; i < 4; i++) {
            if (gSaveData.friendStats[arg0].equippedThreads[i] != 0xFFFF) {
                return FALSE;
            }
        }
    }

    return TRUE;
}

// Nonmatching: Unknown local stack object differences
s32 func_02023e58(u32 arg0) {
    RawItemData itemData;
    u8          sp4[4];
    sp4[0] = *((u8*)(((s32)(&data_0205c120)) + 4));
    sp4[1] = *((u8*)(((s32)(&data_0205c120)) + 5));
    sp4[2] = *((u8*)(((s32)(&data_0205c120)) + 6));
    sp4[3] = *((u8*)(((s32)(&data_0205c120)) + 7));
    if (arg0 >= 13) {
        return 0;
    }

    for (u16 i = 0; i < 4; i++) {
        u16          equippedID   = gSaveData.playerStats.equippedThreads[i];
        u32          itemIdx      = Inventory_GetCategorizedIndex(equippedID);
        ItemCategory itemCategory = Inventory_GetCategory(equippedID);

        if ((equippedID != 0xFFFF) && (itemCategory == ITEM_CATEGORY_THREAD)) {
            Data_LoadToBuffer(1, itemData, &data_0205c140, itemIdx);
            sp4[i] = itemData.brand;
        }
    }

    for (u16 i = 0; i < 4; i++) {
        if (sp4[i] != arg0) {
            return 0;
        }
    }
    return 1;
}

// Nonmatching: Unknown local stack object differences
s32 func_02023f60(u32 arg0, u32 arg1) {
    RawItemData itemData;

    u8 sp4[4];
    sp4[0] = *(u8*)((s32)&data_0205c120 + 0);
    sp4[1] = *(u8*)((s32)&data_0205c120 + 1);
    sp4[2] = *(u8*)((s32)&data_0205c120 + 2);
    sp4[3] = *(u8*)((s32)&data_0205c120 + 3);

    if (arg1 >= 0xD) {
        return 0;
    }
    if (arg0 >= 3) {
        return 0;
    }

    for (u16 i = 0; i < 4; i++) {
        u16          equippedID   = gSaveData.friendStats[arg0].equippedThreads[i];
        u32          itemIdx      = Inventory_GetCategorizedIndex(equippedID);
        ItemCategory itemCategory = Inventory_GetCategory(equippedID);

        if ((equippedID != 0xFFFF) && (itemCategory == ITEM_CATEGORY_THREAD)) {
            Data_LoadToBuffer(1, itemData, &data_0205c148, itemIdx);
            sp4[i] = itemData.brand;
        }
    }

    for (u16 i = 0; i < 4; i++) {
        if (sp4[i] != arg1) {
            return 0;
        }
    }
    return 1;
}

u16 Inventory_GetNoiseReportCount(void) {
    MainData* mainData = &gSaveState.unk_20;

    u32 var_r0 = 0;
    for (u16 i = 0; i < 96; i++) {
        if (mainData->noiseRecords[i].unk_2 > 0) {
            var_r0 = (u16)(var_r0 + 1);
        }
    }

    u32 temp_r1 = gSaveState.unk_20.experience.unk_0 << 0x19;
    if (var_r0 <= (temp_r1 >> 0x19)) {
        var_r0 = temp_r1 >> 0x19;
    }

    return var_r0;
}

// Nonmatching
static s32 func_020240e0(u16 arg0, void* arg1) {
    for (u16 deck = 0; deck < 4; deck++) {
        for (u16 slot = 0; slot < 6; slot++) {
            if ((arg0 == gSaveData.pinLayouts[deck][slot].pinID) &&
                (*(u8*)((u32)arg1 + 0x25) == gSaveData.pinLayouts[deck][slot].flags.bits.level))
            {
                return 1;
            }
        }
    }

    for (u16 i = 0; i < 304; i++) {
        if (arg0 == gSaveData.masteredPins[i].pinID) {
            return 1;
        }
    }

    return 0;
}

u16 Inventory_GetMasteredPinCount(void) {
    u16 i;

    u16   var_r5    = 0;
    void* badgeData = Mem_AllocHeapTail(&gDebugHeap, 0x3DC0);

    Mem_SetSequence(&gDebugHeap, badgeData, "badge_data");
    DatMgr_ReleaseData(DatMgr_LoadRawData(1, badgeData, 0x3DC0, &data_0205c150));

    for (i = 0; i < 304; i++) {
        if (func_020240e0(i, badgeData) == 1) {
            var_r5++;
        }
    }

    Mem_Free(&gDebugHeap, badgeData);
    return var_r5;
}

u16 Inventory_GetCollectedItemCount(void) {
    u16       var_r0   = 0;
    MainData* mainData = &gSaveState.unk_20;
    u16       i;
    for (i = 0; i < 472; i++) {
        if (mainData->inventoryItems[i].itemID != 0xFFFF) {
            var_r0 = (u16)(var_r0 + 1);
        }
    }

    u32 temp_r1 = gSaveState.unk_20.experience.unk_2 << 23;
    if (var_r0 <= (temp_r1 >> 23)) {
        var_r0 = temp_r1;
        var_r0 >>= 23;
    }
    return var_r0;
}

// Nonmatching
u16 func_020242ac(s32 arg0) {
    u16 sp0[0x16];

    for (s32 i = 0; i < 0x16; i++) {
        sp0[i] = *((u16*)((s32)(&data_0205c1e4) + (i * 2)));
    }

    return sp0[arg0 + 1];
}

BOOL Savefile_AcquiredAllSecretReports(void) {
    u16 starsRequired[22];
    starsRequired = SecretReportStarRequirements;

    for (u16 reportIdx = 0; reportIdx < 22; reportIdx++) {
        for (u16 starIdx = 0; starIdx < starsRequired[reportIdx]; starIdx++) {
            if (gSaveData.secretReports[reportIdx].completedStars[starIdx] == 0) {
                return FALSE;
            }
        }
    }

    return TRUE;
}

void Stats_AddExperience(s32 exp) {
    gSaveState.unk_20.experience.current += exp;
    if (gSaveState.unk_20.experience.current > 65535) {
        gSaveState.unk_20.experience.current = 65535;
    }
}

s32 func_020243d4(u32 arg0) {
    s32 sp0[13];
    sp0 = data_0205c270;

    if ((arg0 < 22) || (arg0 > 34)) {
        OS_WaitForever();
    }
    return sp0[arg0 - 22];
}

// Nonmatching: Significant order differences
s32 func_02024434(s32 arg0) {
    s32 val = 0;
    switch (arg0) {
        case 226:
            val = 100;
            break;

        case 9:
        case 53:
        case 130:
            val = 70;
            break;

        case 100:
        case 127:
        case 147:
        case 175:
        case 267:
            val = 50;
            break;

        case 131:
        case 132:
        case 133:
        case 176:
        case 272:
            val = 30;
            break;

        case 134:
            val = 10;
            break;
    }

    return val;
}

void func_02024558(void) {
    // Stock 4 of every item except the partners' attack/defense boost stickers, which are cleared
    for (u16 i = 0; i < 472; i++) {
        u16 itemID = i + ITEM_THREAD_M_CAP;
        if ((itemID == ITEM_STICKER_ATK_BOOST_SHIKI) || (itemID == ITEM_STICKER_DEF_BOOST_SHIKI) ||
            (itemID == ITEM_STICKER_ATK_BOOST_JOSHUA) || (itemID == ITEM_STICKER_DEF_BOOST_JOSHUA) ||
            (itemID == ITEM_STICKER_ATK_BOOST_BEAT) || (itemID == ITEM_STICKER_DEF_BOOST_BEAT))
        {
            gSaveData.inventoryItems[i].itemID                     = 0xFFFF;
            gSaveData.inventoryItems[i].flags.bits.count           = 0;
            gSaveData.inventoryItems[i].flags.bits.unk_04          = 1;
            gSaveData.inventoryItems[i].flags.bits.abilityUnlocked = 0;
        } else {
            gSaveData.inventoryItems[i].itemID                     = itemID;
            gSaveData.inventoryItems[i].flags.bits.count           = 4;
            gSaveData.inventoryItems[i].flags.bits.unk_04          = 1;
            gSaveData.inventoryItems[i].flags.bits.abilityUnlocked = 0;
        }
    }
}

void Inventory_SetStarterPins(void) {
    gSaveState.unk_20.equippedPins[0].pinID  = PIN_PYROKINESIS;
    gSaveState.unk_20.equippedPins[0].unk_08 = 0;
    gSaveState.unk_20.equippedPins[1].pinID  = PIN_SHOCKWAVE;
    gSaveState.unk_20.equippedPins[1].unk_08 = 0;
    gSaveState.unk_20.equippedPins[2].pinID  = PIN_CURE_DRINK;
    gSaveState.unk_20.equippedPins[2].unk_08 = 0;
    gSaveState.unk_20.equippedPins[3].pinID  = PIN_FORCE_ROUNDS;
    gSaveState.unk_20.equippedPins[3].unk_08 = 0;
    gSaveState.unk_20.equippedPins[4].pinID  = PIN_PSYCHOKINESIS;
    gSaveState.unk_20.equippedPins[4].unk_08 = 1;
    gSaveState.unk_20.equippedPins[5].pinID  = PIN_THUNDERBOLT;
    gSaveState.unk_20.equippedPins[5].unk_08 = 1;
}

BOOL Inventory_AreAllEquippedPinSlotsEmpty(void) {
    for (u16 i = 0; i < 6; i++) {
        if (gSaveData.equippedPins[i].pinID != 0xFFFF) {
            return FALSE;
        }
    }
    return TRUE;
}

extern void func_020389c0(u16);
extern s64  func_0203a444(void);
extern s32  func_02042330(void);
extern void func_0204237c(u16);
extern void func_0204238c(u16);
extern u8   func_02042944(void);
extern void func_0204296c(s32);
extern void func_02042aa4(void);
extern s32  func_02042ab0(void);

void        Savefile_InitNewGameDefaults(void);
static BOOL SaveIO_HasValidFooter(u8* buffer, const u8* magic, s32 magicLength, s32 arg3);
static u16  SaveIO_GetChecksum16(void*, s16);

extern s32 data_0205c23c;

/**
 * Magic string used to validate the save file footer.
 */
const u8 SaveFooterSignature[27] = "SubarAsikiKonosEkai070613b";

/**
 * @param size Size of the buffer to allocate, in bytes.
 * @returns Pointer to allocated temporary backup data buffer, aligned to 8 bytes.
 */
static void* SaveIO_AllocTempAlignedBuffer(s32 size) {
    void* backupData = Mem_AllocHeapTail(&gMainHeap, (size + 7) & ~7);
    Mem_SetSequence(&gMainHeap, backupData, "BackUpData_Tmp");
    return backupData;
}

/**
 * @param buffer Pointer to the temporary backup data buffer to free.
 */
static void SaveIO_FreeTempBuffer(void* buffer) {
    Mem_Free(&gMainHeap, buffer);
}

static s32 Savefile_ValidMainSlotAtOffset(u16 offset) {
    s32 result;

    MainSaveImage* image = SaveIO_AllocTempAlignedBuffer(sizeof(MainSaveImage));

    func_0204285c(offset, image, sizeof(MainSaveImage), 0, 0, 1, 6, 1, 0);
    func_02042aa4();
    func_02042330();
    if (SaveIO_HasValidFooter(image->footer.magic, SaveFooterSignature, sizeof(SaveFooterSignature), sizeof(MainData))) {
        if (SaveIO_GetChecksum16(image, sizeof(MainSaveImage)) != 0) {
            result = 8;
        } else {
            result                     = 0;
            gSaveState.unk_20.unk_1AB6 = image->mainData.unk_1AB6;
        }
    } else {
        result = 1;
    }
    Mem_Free(&gMainHeap, image);
    return result;
}

s32 Savefile_ValidateMainSlots(void) {
    s32 result;

    gSaveState.lockID = OS_GetLockID();
    if (gSaveState.lockID == -3) {
        OS_WaitForever();
    }
    func_0204237c(gSaveState.lockID);

    func_0204296c(0x1001);
    if (func_02042330() != 0) {
        result = 2;
    } else if ((func_02042944() & 0xFF) == 1) {
        s32 slot0Status = Savefile_ValidMainSlotAtOffset(0);
        if (slot0Status != 0) {

            s32 slot1Status = Savefile_ValidMainSlotAtOffset(0x5470);
            if (slot1Status != 0) {
                if ((slot0Status == 1) && (slot1Status == 1)) {
                    result = 1;
                } else if ((slot0Status == 2) || (slot1Status == 2)) {
                    result = 2;
                } else {
                    result = 8;
                }
            } else {
                result = 0;
            }
        } else {
            result = 0;
        }
    } else {
        result = 2;
    }

    func_0204238c(gSaveState.lockID);
    func_020389c0(gSaveState.lockID);
    return result;
}

s32 Savefile_ValidateFriendSlotAtOffset(s32 arg0) {
    FriendSaveImage* friendImage = SaveIO_AllocTempAlignedBuffer(sizeof(FriendSaveImage));

    func_0204285c(arg0, friendImage, sizeof(FriendSaveImage), 0, 0, 1, 6, 1, 0);
    func_02042aa4();
    func_02042330();
    s32 result;
    if (SaveIO_HasValidFooter(friendImage->footer.magic, SaveFooterSignature, sizeof(SaveFooterSignature),
                              sizeof(GlobalFriendData)))
    {
        if (SaveIO_GetChecksum16(friendImage, sizeof(FriendSaveImage)) == 0) {
            result = 0;
        } else {
            result = 8;
        }
    } else {
        result = 1;
    }
    Mem_Free(&gMainHeap, friendImage);
    return result;
}

s32 Savefile_ValidateFriendSlots(void) {
    s32 result;

    gSaveState.lockID = OS_GetLockID();
    if (gSaveState.lockID == -3) {
        OS_WaitForever();
    }
    func_0204237c(gSaveState.lockID);

    func_0204296c(0x1001);
    if (func_02042330() != 0) {
        result = 2;
    } else if ((func_02042944() & 0xFF) == 1) {
        s32 slot1Status = Savefile_ValidateFriendSlotAtOffset(sizeof(MainSaveImage));
        if (slot1Status != 0) {
            s32 slot2Status = Savefile_ValidateFriendSlotAtOffset(0x88B4);
            if (slot2Status != 0) {
                if ((slot1Status == 1) && (slot2Status == 1)) {
                    result = 1;
                } else if ((slot1Status == 2) || (slot2Status == 2)) {
                    result = 2;
                } else {
                    result = 8;
                }
            } else if (!(gSaveState.unk_20.unk_1AB6 & 1)) {
                result = 8;
            } else {
                result = 0;
            }
        } else {
            result = 0;
        }
    } else {
        result = 2;
    }
    func_0204238c(gSaveState.lockID);
    func_020389c0(gSaveState.lockID);
    return result;
}

s32 Savefile_ValidateAllSlots(void) {
    SystemStatusFlags;
    SystemStatusFlags.unk_05 = 0;
    SystemStatusFlags;
    SystemStatusFlags.unk_07 = 0;

    s32 validation = 0;
    validation |= Savefile_ValidateMainSlots();
    validation |= Savefile_ValidateFriendSlots();

    SystemStatusFlags;
    SystemStatusFlags.unk_05 = 1;
    SystemStatusFlags;
    SystemStatusFlags.unk_07 = 1;

    return validation;
}

static s32 FriendData_InitAllEntriesEmpty(GlobalFriendData* friendData) {
    u16 i, j;
    for (i = 0; i < 50; i++) {
        for (j = 0; j < 6; j++) {
            friendData->unk_0000[i].unk_00[j] = -1;
        }

        friendData->unk_0000[i].shop.giftItemId = -1;

        for (j = 0; j < 6; j++) {
            friendData->unk_0000[i].shop.unk_04[j] = 0xFFFF;
        }

        for (j = 0; j < 16; j++) {
            friendData->unk_0000[i].shop.unk_10[j] = 0xFFFF;
        }
    }

    for (i = 0; i < 50; i++) {
        for (j = 0; j < 6; j++) {
            friendData->unk_1DB0[i].unk_0[j] = 0xFF;
        }
    }
    return 0;
}

void Savefile_InitNewGameMainData(void) {
    Savefile_InitNewGameDefaults();
    gSaveState.unk_20.unk_1AB6 &= ~1;
}

static void FriendData_Alloc(void) {
    GlobalFriendData* globalFriendData = Mem_AllocHeapTail(&gMainHeap, sizeof(GlobalFriendData));
    Mem_SetSequence(&gMainHeap, globalFriendData, "GlobalFriendData");
    MI_CpuFill(0, globalFriendData, Mem_GetBlockSize(&gMainHeap, globalFriendData));
    gSaveState.globalFriendData = globalFriendData;
    FriendData_InitAllEntriesEmpty(globalFriendData);
}

static void FriendData_Free(void) {
    Mem_Free(&gMainHeap, gSaveState.globalFriendData);
}

s32 SavePipeline_PrepareNewGame(void) {
    Savefile_InitNewGameMainData();
    FriendData_Alloc();
    gSaveState.savePipelineStepIndex++;
    return 0;
}

s32 SavePipeline_FreeFriendData(void) {
    FriendData_Free();
    SystemStatusFlags;
    SystemStatusFlags.unk_05 = TRUE;
    SystemStatusFlags;
    SystemStatusFlags.unk_07 = TRUE;
    return 1;
}

// Nonmatching
void Savefile_ResetIOPipeline(void) {
    gSaveState.savePipelineStepIndex = 0;
    gSaveState.saveIoErrorFlags      = 0;
    gSaveState.unk_08                = 0;
    SystemStatusFlags;
    SystemStatusFlags.unk_05 = 0;
    SystemStatusFlags;
    SystemStatusFlags.unk_07 = 0;
}

s32 Savefile_BuildMainSaveImage(void) {
    MI_CpuSet(gSaveState.mainImage, 0, sizeof(MainSaveImage));

    MainSaveImage* image = gSaveState.mainImage;
    for (u16 i = 0; i < 27; ++i) {
        image->footer.magic[i] = SaveFooterSignature[i];
    }

    for (u16 i = 0; i < 4; ++i) {
        image->footer.nibbles[i] = (u8)((s8)((u32)(0x3420 & (0xF << (i * 4))) >> (i * 4)));
    }

    image->mainData = gSaveData;
    return 0;
}

s32 Savefile_BuildFriendSaveImage(GlobalFriendData* friendData) {
    MI_CpuSet(gSaveState.friendImage, 0, sizeof(FriendSaveImage));

    FriendSaveImage* image = gSaveState.friendImage;

    for (u16 i = 0; i < 27; ++i) {
        image->footer.magic[i] = SaveFooterSignature[i];
    }

    for (u16 i = 0; i < 4; ++i) {
        image->footer.nibbles[i] = (u8)((s8)((u32)(0x2008 & (0xF << (i * 4))) >> (i * 4)));
    }

    image->friendData = *friendData;

    return 0;
}

void Savefile_ReleaseLockAndFree(void* buffer) {
    func_0204238c(gSaveState.lockID);
    func_020389c0(gSaveState.lockID);
    SaveIO_FreeTempBuffer(buffer);
}

static s32 SavePipeline_PrepareMainImageWrite(void) {
    MainSaveImage* image = SaveIO_AllocTempAlignedBuffer(sizeof(MainSaveImage));

    gSaveState.mainImage = image;
    Savefile_BuildMainSaveImage();

    image->footer.checksum = 0;
    image->footer.checksum = SaveIO_GetChecksum16(image, sizeof(MainSaveImage));

    gSaveState.lockID = OS_GetLockID();
    if (gSaveState.lockID == -3) {
        OS_WaitForever();
    }
    func_0204237c(gSaveState.lockID);

    func_0204296c(0x1001);

    if (func_02042330() != 0) {
        gSaveState.saveIoErrorFlags = 4;
        Savefile_ReleaseLockAndFree(gSaveState.mainImage);
        return 1;
    }

    gSaveState.savePipelineStepIndex++;
    return 0;
}

s32 SavePipeline_StartPrimaryMainImageWrite(void) {
    MainSaveImage* image = gSaveState.mainImage;

    gSaveState.unk_08 = 0;
    if ((func_02042944() & 0xFF) == 1) {
        gSaveState.unk_18 = func_0203a444();
        func_0204285c(image, 0, sizeof(MainSaveImage), 0, 0, 1, 8, 10, 2);
    } else {
        OS_WaitForever();
    }
    gSaveState.savePipelineStepIndex++;
    return 0;
}

s32 SavePipeline_StartBackupMainImageWrite(void) {
    MainSaveImage* image = gSaveState.mainImage;

    gSaveState.unk_08 = 0;
    if ((func_02042944() & 0xFF) == 1) {
        func_0204285c(image, 0x5470, sizeof(MainSaveImage), 0, 0, 1, 8, 10, 2);
    } else {
        OS_WaitForever();
    }
    gSaveState.savePipelineStepIndex++;
    return 0;
}

s32 SavePipeline_PollMainImageWriteCompletion(void) {
    if (func_02042ab0() != 0) {
        if (func_02042330() != 0) {
            gSaveState.saveIoErrorFlags |= 4;
        } else {
            gSaveState.saveIoErrorFlags = 0;
        }
        gSaveState.savePipelineStepIndex++;
    }
    return 0;
}

s32 SavePipeline_FinalizeMainImageWrite(void) {
    Savefile_ReleaseLockAndFree(gSaveState.mainImage);
    gSaveState.unk_18 = func_0203a444() - gSaveState.unk_18;
    gSaveState.savePipelineStepIndex++;
    return 0;
}

s32 SavePipeline_FinalizeFriendImageWrite(void) {
    Savefile_ReleaseLockAndFree(gSaveState.friendImage);
    gSaveState.unk_18 = func_0203a444() - gSaveState.unk_18;
    gSaveState.savePipelineStepIndex++;
    return 0;
}

void FriendData_Set(GlobalFriendData* globalFriendData) {
    gSaveState.globalFriendData = globalFriendData;
}

s32 SavePipeline_PrepareFriendImageWrite(void) {
    s32 ioStatus;

    FriendSaveImage* image = SaveIO_AllocTempAlignedBuffer(sizeof(FriendSaveImage));
    gSaveState.friendImage = image;

    Savefile_BuildFriendSaveImage(gSaveState.globalFriendData);

    image->footer.checksum = 0;
    image->footer.checksum = SaveIO_GetChecksum16(image, sizeof(FriendSaveImage));

    gSaveState.lockID = OS_GetLockID();
    if (gSaveState.lockID == -3) {
        OS_WaitForever();
    }
    func_0204237c(gSaveState.lockID);

    func_0204296c(0x1001);
    if (func_02042330() != 0) {
        gSaveState.saveIoErrorFlags = 4;
        Savefile_ReleaseLockAndFree(gSaveState.friendImage);
        return 1;
    }
    gSaveState.savePipelineStepIndex++;
    return 0;
}

s32 SavePipeline_StartPrimaryFriendImageWrite(void) {
    FriendSaveImage* image = gSaveState.friendImage;

    gSaveState.unk_08 = 0;
    if ((func_02042944() & 0xFF) == 1) {
        gSaveState.unk_18 = func_0203a444();
        func_0204285c(image, 0x3444, sizeof(FriendSaveImage), 0, 0, 1, 8, 10, 2);
    } else {
        OS_WaitForever();
    }

    gSaveState.savePipelineStepIndex++;
    return 0;
}

s32 SavePipeline_StartBackupFriendImageWrite(void) {
    FriendSaveImage* image = gSaveState.friendImage;

    gSaveState.unk_08 = 0;
    if ((func_02042944() & 0xFF) == 1) {
        func_0204285c(image, 0x88B4, sizeof(FriendSaveImage), 0, 0, 1, 8, 0xA, 2);
    } else {
        OS_WaitForever();
    }

    gSaveState.savePipelineStepIndex++;
    return 0;
}

s32 SavePipeline_PollFriendImageWriteCompletion(void) {
    if (func_02042ab0() != 0) {
        if (func_02042330() != 0) {
            gSaveState.saveIoErrorFlags = 4;
        } else {
            gSaveState.saveIoErrorFlags = 0;
        }
        gSaveState.savePipelineStepIndex++;
    }
    return 0;
}

s32 func_02025414(void) {
    SystemStatusFlags;
    SystemStatusFlags.unk_05 = 1;
    SystemStatusFlags;
    SystemStatusFlags.unk_07 = 1;
    return 1;
}

typedef s32 (*SavePipelineFunc)(void);

s32 Savefile_RunSavePipelineStep(void) {
    const SavePipelineFunc steps[14] = {
        SavePipeline_PrepareNewGame,
        SavePipeline_PrepareMainImageWrite,
        SavePipeline_StartPrimaryMainImageWrite,
        SavePipeline_PollMainImageWriteCompletion,
        SavePipeline_StartBackupMainImageWrite,
        SavePipeline_PollMainImageWriteCompletion,
        SavePipeline_FinalizeMainImageWrite,
        SavePipeline_PrepareFriendImageWrite,
        SavePipeline_StartPrimaryFriendImageWrite,
        SavePipeline_StartBackupFriendImageWrite,
        SavePipeline_PollFriendImageWriteCompletion,
        SavePipeline_FinalizeFriendImageWrite,
        SavePipeline_FreeFriendData,
    };
    return steps[gSaveState.savePipelineStepIndex]();
}

s32 Savefile_RunAlternatePipelineStep(void) {
    const SavePipelineFunc steps[13] = {
        SavePipeline_PrepareMainImageWrite,
        SavePipeline_StartPrimaryMainImageWrite,
        SavePipeline_PollMainImageWriteCompletion,
        SavePipeline_StartBackupMainImageWrite,
        SavePipeline_PollMainImageWriteCompletion,
        SavePipeline_FinalizeMainImageWrite,
        SavePipeline_PrepareFriendImageWrite,
        SavePipeline_StartPrimaryFriendImageWrite,
        SavePipeline_PollFriendImageWriteCompletion,
        SavePipeline_StartBackupFriendImageWrite,
        SavePipeline_PollFriendImageWriteCompletion,
        SavePipeline_FinalizeFriendImageWrite,
        func_02025414,
    };
    return steps[gSaveState.savePipelineStepIndex]();
}

s32 Savefile_TryLoadMainImage(s32 saveSlot) {
    func_0204285c(saveSlot, gSaveState.mainImage, sizeof(MainSaveImage), 0, 0, 1, 6, 1, 0);
    func_02042aa4();
    func_02042330();

    MainSaveImage* image = gSaveState.mainImage;

    if (SaveIO_HasValidFooter(image->footer.magic, SaveFooterSignature, sizeof(SaveFooterSignature), sizeof(MainData))) {
        if (SaveIO_GetChecksum16(image, sizeof(MainSaveImage)) == 0) {
            gSaveData = image->mainData;
            return 0;
        }
        return 8;
    }
    return 1;
}

s32 Savefile_LoadMainImage(void) {
    s32 slot0Status;
    s32 slot1Status;
    s32 loadResult;

    gSaveState.mainImage = SaveIO_AllocTempAlignedBuffer(sizeof(MainSaveImage));

    gSaveState.lockID = OS_GetLockID();
    if (gSaveState.lockID == -3) {
        OS_WaitForever();
    }
    func_0204237c(gSaveState.lockID);

    func_0204296c(0x1001);
    if (func_02042330() != 0) {
        loadResult = 2;
    } else if ((func_02042944() & 0xFF) == 1) {
        slot0Status = Savefile_TryLoadMainImage(0);
        if (slot0Status != 0) {
            slot1Status = Savefile_TryLoadMainImage(0x5470);
            if (slot1Status != 0) {
                if ((slot0Status == 2) || (slot1Status == 2)) {
                    loadResult = 2;
                } else {
                    loadResult = 8;
                }
            } else {
                loadResult = 0;
            }
        } else {
            loadResult = 0;
        }
    } else {
        loadResult = 2;
    }
    func_0204238c(gSaveState.lockID);
    func_020389c0(gSaveState.lockID);
    SaveIO_FreeTempBuffer(gSaveState.mainImage);
    return loadResult;
}

s32 Savefile_Load(void) {
    return Savefile_LoadMainImage();
}

s32 Savefile_TryLoadFriendImage(GlobalFriendData* outputBuffer, s32 saveSlot) {
    func_0204285c(saveSlot, gSaveState.friendImage, sizeof(FriendSaveImage), 0, 0, 1, 6, 1, 0);
    func_02042aa4();
    func_02042330();

    FriendSaveImage* image = gSaveState.friendImage;
    if (SaveIO_HasValidFooter(image->footer.magic, SaveFooterSignature, sizeof(SaveFooterSignature), sizeof(GlobalFriendData)))
    {
        if (SaveIO_GetChecksum16(image, sizeof(FriendSaveImage)) == 0) {
            *outputBuffer = image->friendData;
            return 0;
        }
        return 8;
    }
    return 1;
}

s32 Savefile_LoadFriendImage(GlobalFriendData* outputBuffer) {
    s32 loadResult;

    gSaveState.friendImage = SaveIO_AllocTempAlignedBuffer(sizeof(FriendSaveImage));

    gSaveState.lockID = OS_GetLockID();
    if (gSaveState.lockID == -3) {
        OS_WaitForever();
    }
    func_0204237c(gSaveState.lockID);

    func_0204296c(0x1001);
    if (func_02042330() != 0) {
        loadResult = 2;
    } else if ((func_02042944() & 0xFF) == 1) {
        s32 slot1Status = Savefile_TryLoadFriendImage(outputBuffer, sizeof(MainSaveImage));
        if (slot1Status != 0) {
            s32 slot2Status = Savefile_TryLoadFriendImage(outputBuffer, 0x88B4);
            if (slot2Status != 0) {
                if ((slot1Status == 2) || (slot2Status == 2)) {
                    loadResult = 2;
                } else {
                    loadResult = 8;
                }
            } else {
                loadResult = 0;
            }
        } else {
            loadResult = 0;
        }
    } else {
        loadResult = 2;
    }
    func_0204238c(gSaveState.lockID);
    func_020389c0(gSaveState.lockID);
    SaveIO_FreeTempBuffer(gSaveState.friendImage);
    return loadResult;
}

u16 Savefile_GetWriteErrorFlags(void) {
    return gSaveState.saveIoErrorFlags;
}

static BOOL SaveIO_HasValidFooter(u8* buffer, const u8* magic, s32 magicLength, s32 expectedSize) {
    // Verify checksums match
    for (u16 i = 0; i < magicLength; i++) {
        if (buffer[i] != magic[i]) {
            return FALSE;
        }
    }

    // Verify nibble flags match
    u32 mask = 0xF;

    for (u16 i = 0; i < 4; i++) {
        u32 shift    = i * 4;
        u32 expected = expectedSize & (mask << shift);
        u8  actual   = buffer[i + 27];

        expected >>= shift;
        if ((expected & 0xFF) != actual) {
            return FALSE;
        }
    }

    return TRUE;
}

/**
 * @brief Calculates the 16-bit ones-complement checksum for the given data.
 * @param data Pointer to the data
 * @param size Size of the data in bytes
 * @return 16-bit checksum
 */
static u16 SaveIO_GetChecksum16(void* data, s16 size) {
    u32  checksum = 0;
    u16* ptr      = (u16*)data;

    while (size > 1) {
        checksum += *ptr;
        ptr++;
        size -= 2;
    }

    if (size > 0) {
        checksum += (u8)*ptr;
    }

    checksum = (checksum & 0xFFFF) + (checksum >> 16);
    checksum = (checksum & 0xFFFF) + (checksum >> 16);

    return ~checksum;
}

s32 func_0202599c(s32 flagIndex) {
    return (gSaveState.unk_20.unk_246C & (1LL << flagIndex)) != 0;
}

// Nonmatching
s32 func_020259e4(s32 itemId) {
    s32  addressOffset = (itemId + ((u32)(itemId >> 4) >> 0x1B)) >> 5;
    u32* flagPtr       = &gSaveData.unk_2474;

    if (addressOffset > 1) {
        flagPtr = &gSaveData.unk_247C;
        addressOffset -= 2;
    }
    {
        s32 mask = 1 << (itemId % 32);
        if (addressOffset != 0) {
            flagPtr += addressOffset;
        }
        return (*flagPtr) & mask;
    }
}

s32 func_02025a2c(s32 playTime) {
    s16 unlockedCount = 0;
    for (u32 itemIndex = 0; itemIndex < 67; itemIndex++) {
        u16 flags = data_0205c5be[itemIndex].flags;
        if ((flags & 2) || ((flags & 1) && (Inventory_HasRequiredQuantity(ITEM_STICKER_GAME_CLEARED, 1, 0) == 0))) {
            continue;
        }
        if (data_0205c5be[itemIndex].firstChapter <= playTime) {
            if (playTime <= data_0205c5be[itemIndex].lastChapter) {
                if (func_020259e4(itemIndex) == 0) {
                    unlockedCount += 1;
                }
            }
        }
    }

    return unlockedCount;
}

void func_02025ac4(MainData* arg0) {
    arg0->unk_246C            = 0;
    arg0->unk_2474            = 0;
    arg0->unk_2478            = 0;
    arg0->unk_247C            = 0;
    arg0->unk_2480            = 0;
    arg0->unk_3106            = 0;
    arg0->unk_3108            = -1;
    arg0->encounterCursors[0] = 0;
    arg0->encounterCursors[1] = 0;
    arg0->encounterCursors[2] = 0;
    arg0->encounterCursors[3] = 0;
    arg0->encounterCursors[4] = 0;
    arg0->encounterCursors[5] = 0;
    arg0->flashSequence       = -1;
    arg0->unk_312C            = 1;
}

void Savefile_InitNewGameDefaults(void) {
    gSaveState.unk_20.unk_2484 = 1;
    gSaveState.unk_20.unk_3130 = 0;
    gSaveState.unk_20.unk_3238 = 127;
    gSaveState.unk_20.unk_3234 = 0;
    gSaveState.unk_20.unk_313C = 0;
    Savefile_ResetAllGameplay(&gSaveState.unk_20);
    func_02025ac4(&gSaveState.unk_20);
}