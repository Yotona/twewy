#ifndef INTERFACE_SCREEN_SHOP_H
#define INTERFACE_SCREEN_SHOP_H

#include "Engine/EasyTask.h"
#include "Engine/File/DatMgr.h"
#include "Interface/MenuCommon.h"
#include "Save/Inventory/Items.h"
#include "Save/Inventory/Pins.h"
#include "SpriteMgr.h"

typedef struct {
    /* 0x00 */ u16  itemID;
    /* 0x02 */ u16  iconIndex;
    /* 0x04 */ u16  category;
    /* 0x06 */ u16  brand;
    /* 0x08 */ u32  cost;
    /* 0x0C */ u8   repeatable; // 0: a one-time item that leaves the stock once bought
    /* 0x0D */ u8   unk_0D[3];
    /* 0x10 */ BOOL isQuest;    // sold through a ShopQuest.bin record
    /* 0x14 */ u16  questIndex;
    // Trade-in slots ask for these items instead of money.
    /* 0x16 */ u16  tradeInItemIDs[3];
    /* 0x1C */ u8   tradeInCounts[3];
    /* 0x1F */ u8   unk_1F;
    /* 0x20 */ BOOL abilityRevealed; // threads only: the clerk has revealed its hidden ability
#ifdef REGION_USA
    /* 0x24 */ u8 slammerStats[7];   // Pin slammer stats: weight, spin, KO length, then the four whammies
    /* 0x2B */ u8 unk_2B;
#endif
} ShopItemSlot; // Size: 0x2C (JP: 0x24)

// A ShopCastData.bin record
typedef struct {
    /* 0x00 */ u16 portraitIndex;
    /* 0x02 */ u16 moodThreshold;
    /* 0x04 */ u32 maxFriendship;
    /* 0x08 */ u16 levelThresholds[9]; // friendship percent needed for each level
    // 800 + the ShopQuest.bin index of the item each level adds; 980 and up: the level unlocks ability reveals instead
    /* 0x1A */ u16 levelRewards[9];
} ShopCastData; // Size: 0x2C

// A ShopItem.bin record
typedef struct {
    /* 0x0 */ u16 shopId;
    /* 0x2 */ u16 itemID;
    /* 0x4 */ u16 priceRate; // percent of the item's base price
    /* 0x6 */ u16 chapter;   // first chapter it is sold in, counted from 1
} ShopItemData;              // Size: 0x8

// A ShopQuest.bin record: an item traded for other items
typedef struct {
    /* 0x0 */ u16  unk_0;
    /* 0x2 */ u16  itemID;
    /* 0x4 */ u16  tradeInItemIDs[3];
    /* 0xA */ u8   tradeInCounts[3];
    /* 0xD */ u8   repeatable;
    /* 0xE */ char unk_E[0x10 - 0xE];
} ShopQuestData; // Size: 0x10

// A thread whose hidden ability this shop's clerk can reveal
typedef struct {
    /* 0x0 */ u16 itemID;
    /* 0x2 */ u8  abilityID;
    /* 0x3 */ u8  requiredLevel;
} ShopRevealItem; // Size: 0x4

typedef struct {
    /* 0x000 */ ShopItemSlot   slots[42];
    /* 0x738 */ ShopItemSlot*  visibleSlots[12];
    /* 0x768 */ u16            shopId;
    /* 0x76A */ s16            bgPackIndex;
    /* 0x76C */ u16            musicId; // ADX track played while the shop is open
    /* 0x76E */ u16            unk_76E;
    /* 0x770 */ u16            unk_770;
    /* 0x772 */ char           unk_772[0x774 - 0x772];
    /* 0x774 */ u16            clerkId;
    /* 0x776 */ u16            portraitIndex;
    /* 0x778 */ u16            level;
    /* 0x77A */ u16            maxLevel;
    /* 0x77C */ u32            friendship;
    /* 0x780 */ u32            nextLevelFriendship;
    /* 0x784 */ u32            maxFriendship;
    /* 0x788 */ u16            friendshipPermille; // friendship out of maxFriendship
    /* 0x78A */ u16            nextLevelPermille;
    /* 0x78C */ u16            mood;               // 0-2, picks the clerk's lines
    /* 0x78E */ u16            moodThreshold;
    /* 0x790 */ u16            levelThresholds[9];
    /* 0x7A2 */ u16            levelRewards[9];
    /* 0x7B4 */ u8             revealedCount;
    /* 0x7B5 */ u8             revealableCount;
    /* 0x7B6 */ u8             hasMaxFriendship;
    /* 0x7B7 */ u8             voiceSet;
    /* 0x7B8 */ u8             revealLevel; // levels reached that unlock ability reveals
    /* 0x7B9 */ u8             revealItemCount;
    /* 0x7BA */ char           unk_7BA[0x7BC - 0x7BA];
    /* 0x7BC */ ShopRevealItem revealItems[30];
    /* 0x834 */ u16            flags;
    /* 0x836 */ u8             inputLocked;
    /* 0x837 */ u8             exitTarget; // 1: field, 2: department store floor list, 3: friend list
    /* 0x838 */ u8             exitPressed;
    /* 0x839 */ u8             buttonTimer;
    /* 0x83A */ u16            timer;
    /* 0x83C */ s16            touchedSlot;
    /* 0x83E */ char           unk_83E[0x840 - 0x83E];
    /* 0x840 */ s16            touchX;
    /* 0x842 */ s16            touchY;
    /* 0x844 */ u16            cursor;
    /* 0x846 */ u16            unk_846;
    /* 0x848 */ u16            selectedSlot;
    /* 0x84A */ u16            revealIndex;
    /* 0x84C */ u16            revealedItemID;
#ifdef REGION_USA
    /* 0x84E */ u16 rewardItemID;
#endif
    /* 0x850 */ u16 scrollTop;
    /* 0x852 */ u16 shownScrollTop;
    /* 0x854 */ u8  selectedTab;
#ifdef REGION_USA
    /* 0x855 */ u8   pendingInputLocked; // pending inputLocked, applied once per frame
    /* 0x856 */ char unk_856[0x858 - 0x856];
#endif
    /* 0x858 */ u32  money;
    /* 0x85C */ char unk_85C[0x85E - 0x85C];
    /* 0x85E */ u16  messageType;
    /* 0x860 */ u16  slotCount;
#ifdef REGION_USA
    /* 0x862 */ u16 paddedSlotCount;
#endif
    /* 0x864 */ u8   confirmButtons[3]; // [0]/[1]: yes/no pressed, [2]: the button chosen
    /* 0x867 */ char unk_867[0x868 - 0x867];
    /* 0x868 */ u32  friendShopSpent;   // money spent in a friend's shop this visit
    /* 0x86C */ u32  seed;              // sum of the console's MAC address bytes, picks item colour variants
#ifdef REGION_USA
    /* 0x870 */ u16 maxScrollRow;
    /* 0x872 */ u16 unk_872;
#endif
    /* 0x874 */ MenuBgResource resources[8]; // [0]-[3]: sub BG0-BG3, [4]-[7]: main BG0-BG3
} ShopObject;                                // Size: 0x954 (JP: 0x7FC)

#ifdef REGION_USA
extern const BinIdentifier Shop_BinIdentifiers[25];
#else
extern const BinIdentifier Shop_BinIdentifiers[23];
#endif

// Shop task TUs
s32  Shop_boardU_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop);
s32  Shop_brdLogo_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop);
s32  Shop_castU_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop);
s32  Shop_check_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop);
s32  Shop_exit_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop);
s32  Shop_fsgGaugeU_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop);
s32  Shop_item2_CreateTask(TaskPool* pool, s32 dataType, u16 itemID, s16 isAbilityReveal, ShopObject* shop);
s32  Shop_itemAbl_CreateTask(TaskPool* pool, s32 dataType, u16 itemIndex, ShopObject* shop);
s32  Shop_itemCur_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop);
s32  Shop_itemMask_CreateTask(TaskPool* pool, s32 dataType, u16 itemIndex, ShopObject* shop);
s32  Shop_itemPlate_CreateTask(TaskPool* pool, s32 dataType, u16 itemIndex, ShopObject* shop);
s32  Shop_itemPrice_CreateTask(TaskPool* pool, s32 dataType, u16 itemIndex, ShopObject* shop);
s32  Shop_itemStar_CreateTask(TaskPool* pool, s32 dataType, u16 itemIndex, ShopObject* shop);
s32  Shop_itemTotalNum_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop);
s32  Shop_itemTotal_CreateTask(TaskPool* pool, s32 dataType, u16 cursor, ShopObject* shop);
s32  Shop_item_CreateTask(TaskPool* pool, s32 dataType, u16 itemIndex, ShopObject* shop);
s32  Shop_movShadow_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop);
s32  Shop_mov_CreateTask(TaskPool* pool, s32 dataType, s32 itemIndex, ShopObject* shop);
s32  Shop_nameD_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop);
s32  Shop_nameU_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop);
s32  Shop_numAblU_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop);
s32  Shop_numFsgU_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop);
s32  Shop_numLvU_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop);
s32  Shop_numMoneyBdg_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop);
s32  Shop_numMoneyNek_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop);
s32  Shop_pointer_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop);
s32  Shop_sbar2_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop);
s32  Shop_sbar_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop);
s32  Shop_tab_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop);
s32  Shop_textScrU_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop);
s32  Shop_textScr_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop);
s32  Shop_window0_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop);
s32  Shop_window1_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop);
s32  Shop_windowU_CreateTask(TaskPool* pool, s32 dataType, u16 msgIndex, ShopObject* shop);
void Shop_item_ReleaseSprites(TaskPool* pool, u32 taskId);

// ShopData.c
BOOL Shop_IsPointInRect(s32 x, s32 y, s32 left, s32 top, s16 width, s16 height);
void Shop_SetSpriteFrame(Sprite* sprite, s16 frame);
void Shop_SetCastSpriteFrame(Sprite* sprite, s16 frame);
void Shop_LoadPinEntry(RawPinData* buffer, s32 index);
void Shop_LoadItemEntry(RawItemData* buffer, s32 index);
void Shop_LoadFoodEntry(RawFoodData* buffer, s32 index);
void Shop_LoadTreasureEntry(RawTreasureData* buffer, u16 index);
void Shop_LoadShopEntry(RawShopData* buffer, u16 index);
void Shop_LoadCastEntry(ShopCastData* buffer, u16 index);
void Shop_LoadQuestEntry(ShopQuestData* buffer, u16 index);
void Shop_LoadPinParmEntry(RawPinParmData* buffer, u16 index);
void Shop_LoadPinData(RawPinData* buffer);
void Shop_LoadItemData(RawItemData* buffer);
void Shop_LoadFoodData(RawFoodData* buffer);
void Shop_LoadTreasureData(RawTreasureData* buffer);
void Shop_LoadShopItemData(ShopItemData* buffer);
void Shop_LoadQuestData(ShopQuestData* buffer);
void Shop_LoadPinParmData(RawPinParmData* buffer);
void Shop_InitSeed(ShopObject* shop);
u16  Shop_PickItemVariant(u16 itemID, u32 seed);
u16  Shop_ToPermille(ShopObject* shop, u32 value, u32 max);
u16  Shop_CalcLevel(ShopObject* shop);
u16  Shop_CalcMaxLevel(ShopObject* shop);
u32  Shop_CalcNextLevelFriendship(ShopObject* shop);
u16  Shop_CalcMood(ShopObject* shop);
void Shop_UpdateFriendship(ShopObject* shop);
u16  Shop_CountRevealLevels(ShopObject* shop);
u8   Shop_CountRevealedAbilities(ShopObject* shop);
u8   Shop_CountRevealableAbilities(ShopObject* shop);
void Shop_RefreshAbilityFlags(ShopObject* shop);
BOOL Shop_RevealOwnedAbility(ShopObject* shop, s32 start);
BOOL Shop_RevealSelectedAbility(ShopObject* shop);
void Shop_AddLevelReward(ShopObject* shop);
u16  Shop_GetOwnedCount(u16 itemID);
void Shop_TakePins(u16 index, u8 count);
void Shop_TakeItems(u16 index, u8 count);
void Shop_TakeTradeInItems(ShopObject* shop, s32 index);
u16  Shop_PadSlotCount(u16 count);
void Shop_BuildStock(ShopObject* shop);
void func_ov043_020b0d18(ShopObject* shop);
void Shop_LoadFromSave(ShopObject* shop);
void Shop_BuildFriendStock(ShopObject* shop);
void Shop_LoadFriendShop(ShopObject* shop);
void Shop_WriteToSave(ShopObject* shop);
void Shop_WriteToSaveForFriendShop(ShopObject* shop);
BOOL Shop_GiveItem(ShopObject* shop, s32 index);
BOOL Shop_CanGiveItem(ShopObject* shop, s32 index);
BOOL Shop_IsPointOnExit(s16 x, s16 y);
s16  Shop_GetTabAtPoint(s16 x, s16 y);
BOOL Shop_IsPointOnDropZone(s16 x, s16 y);
s16  Shop_GetSlotAtPoint(s16 x, s16 y);
BOOL Shop_HasTradeInItems(ShopObject* shop, s32 index);
BOOL Shop_CanBuy(ShopObject* shop, s16 index);
BOOL Shop_IsPointOnSbar(s16 x, s16 y);
BOOL Shop_IsPointOnSbarKnob(s16 x, s16 y, s16 knobX, s16 knobY);
s16  Shop_GetSbarArrowAtPoint(s16 x, s16 y);
s16  Shop_GetConfirmBtnAtPoint(s16 x, s16 y);
s32  Shop_GetDepartmentStoreId(u8 shopId);
BOOL Shop_HasMaxFriendship(ShopObject* shop);
u8   Shop_GetVoiceSet(ShopObject* shop, u16 clerkId);
void Shop_PlayVoice(ShopObject* shop, u8 voiceSet, u16 kind);
void Shop_LoadBgResource(MenuBgResource* res, s32 engine, s32 layer, s32 binIndex, s32 palStart, u32 palCount);
void Shop_LoadBgScreen(MenuBgResource* res, Data* data, s32 engine, s32 layer, s32 screenIndex);
void Shop_LoadBgResourcePacked(MenuBgResource* res, s32 engine, s32 layer, s32 binIndex, u16 packIndex, s32 palStart,
                               u32 palCount);
void Shop_ReleaseBgResource(MenuBgResource* res, s32 engine);
void Shop_ReleaseBgScreen(MenuBgResource* res, s32 engine);
void Shop_ReloadBgResource(MenuBgResource* res, s32 engine, s32 layer, s32 binIndex, s32 palStart, u32 palCount);
void Shop_ReloadBgScreen(MenuBgResource* res, Data* data, s32 engine, s32 layer, s32 screenIndex);
void Shop_ClearBgResource(MenuBgResource* res);
void Shop_LoadBackgrounds(ShopObject* shop);
void Shop_UpdateBackgrounds(ShopObject* shop);
void Shop_ReleaseBackgrounds(ShopObject* shop);

#endif // INTERFACE_SCREEN_SHOP_H
