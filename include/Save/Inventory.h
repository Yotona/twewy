#ifndef SAVE_INVENTORY_H
#define SAVE_INVENTORY_H

#include "Save/Inventory/Items.h"
#include "Save/Inventory/Pins.h"

typedef enum {
    ITEM_CATEGORY_PIN     = 0,
    ITEM_CATEGORY_THREAD  = 1,
    ITEM_CATEGORY_FOOD    = 2,
    ITEM_CATEGORY_SWAG    = 3,
    ITEM_CATEGORY_INVALID = 0xFFFF,
} ItemCategory;

/**
 * @brief Get the index of an item within its category (pin, thread, food, swag) based on its global item ID.
 *
 * @param itemID The global item ID of the item to look up.
 * @return The index of the item within its category, or 0xFFFF if the item ID is invalid.
 */
u16 Inventory_GetCategorizedIndex(u16 itemID);

/**
 * @brief Get the category of an item based on its global item ID.
 *
 * @param itemID The global item ID of the item to look up.
 * @return The category of the item or ITEM_CATEGORY_INVALID if the item ID is invalid.
 */
ItemCategory Inventory_GetCategory(u16 itemID);

/**
 * @brief Get the remaining capacity of the pin stockpile, accounting for currently equipped and stockpiled pins.
 *
 * @return The number of additional pins that can be added to the stockpile, or 0 if the stockpile is full.
 */
u16 Inventory_GetOpenPinStockpileCapacity(void);

/**
 * @brief How a pin is stored when it is added. Other items ignore it.
 */
enum {
    ITEM_ADD_DEFAULT    = 0,
    ITEM_ADD_STOCKPILED = 1, ///< Into the stockpile, at its base level
    ITEM_ADD_MASTERED   = 2, ///< As a mastered pin
};

/**
 * @brief Check if a pin can be added to the inventory.
 *
 * @param itemID The global item ID of the pin to check.
 * @param arg1 How the pin would be stored (ITEM_ADD_*).
 * @return TRUE if the pin can be added, FALSE otherwise.
 */
BOOL Inventory_CanAddPin(u16 itemID, s32 arg1);

/**
 * @brief Add an item to the inventory if space is available.
 *
 * @param itemID The global item ID of the item to add.
 * @param arg1 How the item is stored if it is a pin (ITEM_ADD_*).
 * @return TRUE if the item was successfully added, FALSE otherwise.
 */
BOOL Inventory_AddItem(u16 itemID, s32 arg1);

/**
 * @brief Check if the inventory contains the required quantity of an item.
 *
 * @param itemID The global item ID of the item to check.
 * @param reqQuantity The required quantity of the item.
 * @param minPinLevel The minimum pin level required to count towards the quantity (only applicable for pins).
 * @return The quantity of the item that the player has, or 0 if they do not have enough.
 */
s32 Inventory_HasRequiredQuantity(u16 itemID, u32 reqQuantity, s32 minPinLevel);

/**
 * @brief Marks a menu's help pages as seen, so the menu stops opening them on entry.
 */
void Inventory_SetHelpSeen(s32 menu);

/**
 * @brief Checks whether a menu's help pages have been seen.
 */
s32 Inventory_IsHelpSeen(s32 menu);

/**
 * @brief Counts how many of an item the player owns.
 *
 * Pins are counted across the decks, the stockpile and the mastered-pin list; other items across
 * the equipped threads of the player and partners, plus the inventory stack.
 *
 * @param itemID The global item ID of the item to count.
 * @return The number owned, or 0 for an invalid item ID.
 */
u32 Inventory_GetOwnedCount(u16 itemID);

// TODO: Below functions need named and organized into correct headers

s32 func_02023480(u32 arg0, s32 arg1);

s32 func_0202353c(u16 arg0);

u16 func_02023588(void);

void func_02023598(s16 arg0);
s32  func_02023e58(u32 arg0);
s32  func_02023f60(u32 arg0, u32 arg1);

void func_020235a8(void);

void func_020235cc(u32 arg0, s32 arg1);

void func_020235fc(u32 arg0, s32 arg1);

void func_02023630(s32 arg0);

s32 func_0202366c(u32 arg0, s32 arg1);

s32 func_020236a0(void);

BOOL Inventory_AreAllEquippedPinSlotsEmpty(void);
u16  Inventory_GetCollectedItemCount(void);
u16  Inventory_GetMasteredPinCount(void);
u16  Inventory_GetNoiseReportCount(void);
void Inventory_SetStarterPins(void);
BOOL Savefile_AcquiredAllSecretReports(void);
void Stats_AddExperience(s32 exp);
s32  func_02023b7c(u16 itemID);
s32  func_02023be8(u16 itemID, s32 arg1);
void func_02023d3c(u32 arg0);
s32  func_02023d88(u32 arg0);
BOOL func_02023dd4(u32 arg0);
u16  func_020242ac(s32 arg0);
s32  func_020243d4(u32 arg0);
s32  func_02024434(s32 arg0);
void func_02024558(void);

#endif // SAVE_INVENTORY_H