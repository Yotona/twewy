// todo: regional names, region-agnostic overlay # management
#ifdef REGION_USA
    #define SHOP_OVL_SELF       43
    #define SHOP_OVL_DEPART     OVERLAY_43_ID
    #define SHOP_OVL_FRIENDLIST OVERLAY_45_ID
#else
    #define SHOP_OVL_SELF       42
    #define SHOP_OVL_DEPART     OVERLAY_42_ID
    #define SHOP_OVL_FRIENDLIST OVERLAY_44_ID

    #define data_0206aa78 data_0206b2d8
    #define data_0206aa7c data_0206b2dc
    #define func_02001b44 func_02001ae0
    #define func_02023d3c func_02023c94
    #define func_0202b878 func_0202b820
#endif

#include "Interface/Screen/Shop.h"
#include "Display.h"
#include "Engine/Core/DMA.h"
#include "Engine/Core/HBlank.h"
#include "Engine/Core/Interrupts.h"
#include "Engine/Core/Memory.h"
#include "Engine/Core/OamMgr.h"
#include "Engine/Core/System.h"
#include "Engine/File/DatMgr.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/IO/Input.h"
#include "Engine/IO/TouchInput.h"
#include "Engine/Overlay/OverlayDispatcher.h"
#include "Engine/Overlay/OverlayManager.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/ResourceMgr.h"
#include "Engine/Sound/CriSndMgr.h"
#include "Engine/Sound/SndMgr.h"
#include "Field/Scene/FieldSeq.h"
#include "Save/Inventory.h"
#include "Save/Savefile.h"
#include "Util/SysFontMsgs.h"
#include <nitro/fs/overlay.h>
#include <nitro/mi/cpumem.h>
#include <nitro/reg.h>

typedef struct {
    /* 0x00000 */ MenuStateBase base;
    /* 0x21618 */ s32           taskId_NameD;
    /* 0x2161C */ s32           taskId_Exit;
    /* 0x21620 */ s32           unk_21620;
    /* 0x21624 */ s32           taskId_NumMoneyNek;
    /* 0x21628 */ s32           taskId_NumMoneyBdg;
    /* 0x2162C */ s32           taskId_Sbar;
    /* 0x21630 */ s32           taskId_Check;
    /* 0x21634 */ s32           taskId_Tab;
    /* 0x21638 */ s32           taskId_TextScr;
    /* 0x2163C */ s32           taskId_Item[12];
    /* 0x2166C */ s32           taskId_ItemPlate[12];
    /* 0x2169C */ s32           taskId_ItemPrice[12];
    /* 0x216CC */ s32           taskId_ItemAbl[12];
    /* 0x216FC */ s32           taskId_ItemMask[12];
    /* 0x2172C */ s32           taskId_ItemStar[12];
    /* 0x2175C */ s32           taskId_ItemCur;
    /* 0x21760 */ s32           taskId_ItemTotal;
    /* 0x21764 */ s32           taskId_ItemTotalNum;
    /* 0x21768 */ s32           taskId_Mov;
    /* 0x2176C */ s32           taskId_MovShadow;
    /* 0x21770 */ s32           taskId_BrdLogo;
    /* 0x21774 */ s32           taskId_Window0;
    /* 0x21778 */ s32           taskId_Window1;
#ifdef REGION_USA
    /* 0x2177C */ s32 taskId_Item2;
    /* 0x21780 */ s32 taskId_Pointer;
#endif
    /* 0x21784 */ s32        taskId_NameU;
    /* 0x21788 */ s32        unk_21788;
    /* 0x2178C */ s32        taskId_NumLvU;
    /* 0x21790 */ s32        taskId_NumAblU;
    /* 0x21794 */ s32        taskId_NumFsgU;
    /* 0x21798 */ s32        taskId_FsgGaugeU;
    /* 0x2179C */ s32        taskId_TextScrU;
    /* 0x217A0 */ s32        taskId_WindowU;
    /* 0x217A4 */ s32        taskId_CastU;
    /* 0x217A8 */ s32        taskId_BoardU;
    /* 0x217AC */ s32        exitRequested;
    /* 0x217B0 */ u16        inputDelay;
    /* 0x217B2 */ u16        repeatDelay;
    /* 0x217B4 */ ShopObject shop;
} ShopState; // Size: 0x22108

static ShopState* Shop_State;

void        func_0202b878(void);
extern void ProcessOverlay_FriendList(void* state);
extern void ProcessOverlay_Depart(void* state);

void Shop_StageFadeIn(ShopState* state);
void Shop_StageMain(ShopState* state);
void Shop_StageGreet(ShopState* state);
void Shop_StageGreetWait(ShopState* state);
void Shop_StageRevealOwned(ShopState* state);
void Shop_StageOwnedRevealed(ShopState* state);
void Shop_StageOwnedRevealWait(ShopState* state);
void Shop_StageRevealSelected(ShopState* state);
void Shop_StageSelectedRevealed(ShopState* state);
void Shop_StageSelectedRevealWait(ShopState* state);
void Shop_StageLevelUp(ShopState* state);
void Shop_StageLevelUpWait(ShopState* state);
void Shop_StageFarewell(ShopState* state);
void Shop_StageFarewellWait(ShopState* state);
void Shop_StageBuy(ShopState* state);
void Shop_StageConfirm(ShopState* state);
void Shop_StageConfirmClose(ShopState* state);
void Shop_StageCannotBuy(ShopState* state);
void Shop_StageCannotBuyWait(ShopState* state);
void Shop_StageFriendGreet(ShopState* state);
void Shop_StageFriendMain(ShopState* state);
void Shop_StageFriendFarewell(ShopState* state);
void Shop_StageFriendFarewellWait(ShopState* state);
void Shop_StageFriendBuy(ShopState* state);
void Shop_StageFriendConfirm(ShopState* state);
void Shop_StageFriendConfirmClose(ShopState* state);
void Shop_StageFriendCannotBuy(ShopState* state);
void Shop_StageFriendCannotBuyWait(ShopState* state);
void Shop_StageFadeOut(ShopState* state);
void Shop_Init(ShopState* state);
void Shop_Update(ShopState* state);
void Shop_Destroy(ShopState* state);
void Shop_RegisterVBlank(void);
void Shop_DeregisterVBlank(void);

static const char* Shop_SequenceName = "Seq_Shop()";

static const OverlayProcess OvlProc_Shop = {
    .init = Shop_Init,
    .main = Shop_Update,
    .exit = Shop_Destroy,
};

#ifdef REGION_USA
const BinIdentifier Shop_BinIdentifiers[25] = {
    [0] = {SHOP_OVL_SELF, "Apl_Tak/Grp_Menu_fontSCR.bin"},
      [6] = {SHOP_OVL_SELF, "Apl_Tak/Grp_Menu_fontSCR.bin"},
    [1] = {SHOP_OVL_SELF,   "Apl_Tak/Grp_Shop_BGD00.bin"},
      [20] = {SHOP_OVL_SELF,     "Apl_Tak/ShopCastData.bin"},
    [3] = {SHOP_OVL_SELF,   "Apl_Tak/Grp_Shop_OBD00.bin"},
      [4] = {SHOP_OVL_SELF,   "Apl_Tak/Grp_Shop_OBD01.bin"},
    [5] = {SHOP_OVL_SELF,   "Apl_Tak/Grp_Shop_OBD02.bin"},
      [22] = {SHOP_OVL_SELF,        "Apl_Tak/ShopQuest.bin"},
    [8] = {SHOP_OVL_SELF,   "Apl_Tak/Grp_Shop_OBU00.bin"},
      [9] = {SHOP_OVL_SELF,   "Apl_Fuk/Grp_FldMessWin.bin"},
    [14] = {SHOP_OVL_SELF,    "Apl_Tak/Grp_BrandLogo.bin"},
      [11] = {SHOP_OVL_SELF,        "Apl_Tak/Grp_Badge.bin"},
    [16] = {SHOP_OVL_SELF,         "Apl_Tak/ItemData.bin"},
      [10] = {SHOP_OVL_SELF,    "Apl_Kit/Grp_FldEveNpc.bin"},
    [13] = {SHOP_OVL_SELF,    "Apl_Tak/Grp_DummyItem.bin"},
      [24] = {SHOP_OVL_SELF,    "Apl_Tak/Grp_DummyItem.bin"},
    [15] = {SHOP_OVL_SELF,           "Data/BadgeData.bin"},
      [19] = {SHOP_OVL_SELF,         "Apl_Tak/ShopData.bin"},
    [21] = {SHOP_OVL_SELF,         "Apl_Tak/ShopItem.bin"},
      [23] = {SHOP_OVL_SELF,     "Apl_Tak/BeBadge_Parm.bin"},
    [17] = {SHOP_OVL_SELF,         "Apl_Tak/FoodData.bin"},
      [18] = {SHOP_OVL_SELF,     "Apl_Tak/TreasureData.bin"},
    [12] = {SHOP_OVL_SELF,         "Apl_Tak/Grp_Item.bin"},
      [7] = {SHOP_OVL_SELF,        "Apl_Kit/Grp_FldBG.bin"},
    [2] = {SHOP_OVL_SELF,     "Apl_Tak/Grp_Menu_BGD.bin"},
};
#else
const BinIdentifier Shop_BinIdentifiers[23] = {
    [0] = {SHOP_OVL_SELF, "Apl_Tak/Grp_Menu_fontSCR.bin"},
      [6] = {SHOP_OVL_SELF, "Apl_Tak/Grp_Menu_fontSCR.bin"},
    [9] = {SHOP_OVL_SELF,   "Apl_Fuk/Grp_FldMessWin.bin"},
      [20] = {SHOP_OVL_SELF,     "Apl_Tak/ShopCastData.bin"},
    [1] = {SHOP_OVL_SELF,   "Apl_Tak/Grp_Shop_BGD00.bin"},
      [3] = {SHOP_OVL_SELF,   "Apl_Tak/Grp_Shop_OBD00.bin"},
    [4] = {SHOP_OVL_SELF,   "Apl_Tak/Grp_Shop_OBD01.bin"},
      [22] = {SHOP_OVL_SELF,        "Apl_Tak/ShopQuest.bin"},
    [5] = {SHOP_OVL_SELF,   "Apl_Tak/Grp_Shop_OBD02.bin"},
      [8] = {SHOP_OVL_SELF,   "Apl_Tak/Grp_Shop_OBU00.bin"},
    [10] = {SHOP_OVL_SELF,    "Apl_Kit/Grp_FldEveNpc.bin"},
      [11] = {SHOP_OVL_SELF,        "Apl_Tak/Grp_Badge.bin"},
    [12] = {SHOP_OVL_SELF,         "Apl_Tak/Grp_Item.bin"},
      [14] = {SHOP_OVL_SELF,    "Apl_Tak/Grp_BrandLogo.bin"},
    [13] = {SHOP_OVL_SELF,    "Apl_Tak/Grp_DummyItem.bin"},
      [15] = {SHOP_OVL_SELF,           "Data/BadgeData.bin"},
    [21] = {SHOP_OVL_SELF,         "Apl_Tak/ShopItem.bin"},
      [17] = {SHOP_OVL_SELF,         "Apl_Tak/FoodData.bin"},
    [16] = {SHOP_OVL_SELF,         "Apl_Tak/ItemData.bin"},
      [18] = {SHOP_OVL_SELF,     "Apl_Tak/TreasureData.bin"},
    [19] = {SHOP_OVL_SELF,         "Apl_Tak/ShopData.bin"},
      [7] = {SHOP_OVL_SELF,        "Apl_Kit/Grp_FldBG.bin"},
    [2] = {SHOP_OVL_SELF,     "Apl_Tak/Grp_Menu_BGD.bin"},
};
#endif

void Shop_InitState(ShopState* state) {
    ShopObject* shop = &state->shop;

    state->exitRequested = 0;
    state->inputDelay    = 0;
    shop->flags          = 0;
    shop->timer          = 0;
    shop->inputLocked    = 1;
#ifdef REGION_USA
    shop->pendingInputLocked = 1;
#endif
    shop->exitTarget  = 0;
    shop->touchX      = 0;
    shop->touchY      = 0;
    shop->selectedTab = 0;
    shop->messageType = 0;
#ifdef REGION_USA
    shop->revealedItemID = 0xFFFF;
    shop->rewardItemID   = 0xFFFF;
#else
    shop->revealedItemID = 0;
#endif
    if (gSaveData.unk_1AB4 & 4) {
        Shop_LoadFriendShop(shop);
    } else {
        Shop_LoadFromSave(shop);
    }
    shop->cursor            = 0;
    shop->selectedSlot      = 0;
    shop->scrollTop         = 0;
    shop->shownScrollTop    = 0;
    shop->friendShopSpent   = 0;
    shop->exitPressed       = 0;
    shop->buttonTimer       = 0;
    shop->revealIndex       = 0;
    shop->confirmButtons[0] = 0;
    shop->confirmButtons[1] = 0;
    shop->confirmButtons[2] = 0;
    state->repeatDelay      = 0;
}

void Shop_ShowClerkLine(ShopState* state, s32 clerkId, s32 mood, s32 line) {
    state->taskId_WindowU =
        Shop_windowU_CreateTask(&state->base.taskPool, state->base.dataType,
                                line + (clerkId * 21 + SYSMSG_SHOP_CLERK_LINES_START + mood * 7), &state->shop);
}

void Shop_CreateTasks(ShopState* state) {
    ShopObject* shop = &state->shop;

    EasyTask_CreateTask(&state->base.taskPool, &Task_EasyFade, NULL, 0, NULL, NULL);
    EasyFade_FadeBothDisplays(FADER_SMOOTH, -16, 0x1000);
#ifdef REGION_USA
    state->taskId_Pointer = Shop_pointer_CreateTask(&state->base.taskPool, state->base.dataType, shop);
#endif
    state->taskId_NameD       = Shop_nameD_CreateTask(&state->base.taskPool, state->base.dataType, shop);
    state->taskId_Exit        = Shop_exit_CreateTask(&state->base.taskPool, state->base.dataType, shop);
    state->taskId_NumMoneyNek = Shop_numMoneyNek_CreateTask(&state->base.taskPool, state->base.dataType, shop);
    state->taskId_NumMoneyBdg = Shop_numMoneyBdg_CreateTask(&state->base.taskPool, state->base.dataType, shop);
#ifdef REGION_USA
    if (shop->slotCount <= 12) {
        state->taskId_Sbar = Shop_sbar2_CreateTask(&state->base.taskPool, state->base.dataType, shop);
    } else {
        state->taskId_Sbar = Shop_sbar_CreateTask(&state->base.taskPool, state->base.dataType, shop);
    }
#else
    state->taskId_Sbar = Shop_sbar_CreateTask(&state->base.taskPool, state->base.dataType, shop);
#endif
    state->taskId_Check   = Shop_check_CreateTask(&state->base.taskPool, state->base.dataType, shop);
    state->taskId_Tab     = Shop_tab_CreateTask(&state->base.taskPool, state->base.dataType, shop);
    state->taskId_TextScr = Shop_textScr_CreateTask(&state->base.taskPool, state->base.dataType, shop);
    for (u16 i = 0; i < 12; i++) {
        state->taskId_Item[i]      = Shop_item_CreateTask(&state->base.taskPool, state->base.dataType, i, shop);
        state->taskId_ItemPlate[i] = Shop_itemPlate_CreateTask(&state->base.taskPool, state->base.dataType, i, shop);
        state->taskId_ItemPrice[i] = Shop_itemPrice_CreateTask(&state->base.taskPool, state->base.dataType, i, shop);
        state->taskId_ItemMask[i]  = Shop_itemMask_CreateTask(&state->base.taskPool, state->base.dataType, i, shop);
        state->taskId_ItemAbl[i]   = Shop_itemAbl_CreateTask(&state->base.taskPool, state->base.dataType, i, shop);
        state->taskId_ItemStar[i]  = Shop_itemStar_CreateTask(&state->base.taskPool, state->base.dataType, i, shop);
    }
    state->taskId_ItemCur      = Shop_itemCur_CreateTask(&state->base.taskPool, state->base.dataType, shop);
    state->taskId_ItemTotal    = Shop_itemTotal_CreateTask(&state->base.taskPool, state->base.dataType, shop->cursor, shop);
    state->taskId_ItemTotalNum = Shop_itemTotalNum_CreateTask(&state->base.taskPool, state->base.dataType, shop);
    state->taskId_BrdLogo      = Shop_brdLogo_CreateTask(&state->base.taskPool, state->base.dataType, shop);
    state->taskId_NameU        = Shop_nameU_CreateTask(&state->base.taskPool, state->base.dataType, shop);
    state->taskId_NumLvU       = Shop_numLvU_CreateTask(&state->base.taskPool, state->base.dataType, shop);
    state->taskId_NumAblU      = Shop_numAblU_CreateTask(&state->base.taskPool, state->base.dataType, shop);
    state->taskId_NumFsgU      = Shop_numFsgU_CreateTask(&state->base.taskPool, state->base.dataType, shop);
    state->taskId_FsgGaugeU    = Shop_fsgGaugeU_CreateTask(&state->base.taskPool, state->base.dataType, shop);
    state->taskId_TextScrU     = Shop_textScrU_CreateTask(&state->base.taskPool, state->base.dataType, shop);
    state->taskId_BoardU       = Shop_boardU_CreateTask(&state->base.taskPool, state->base.dataType, shop);
    state->taskId_CastU        = Shop_castU_CreateTask(&state->base.taskPool, state->base.dataType, shop);
    Shop_ShowClerkLine(state, shop->clerkId, shop->mood, 0);
}

void Shop_RefreshSelectionTasks(ShopState* state) {
    ShopObject* shop = &state->shop;

    EasyTask_DeleteTask(&state->base.taskPool, state->taskId_ItemTotal);
    EasyTask_DeleteTask(&state->base.taskPool, state->taskId_ItemTotalNum);
    EasyTask_DeleteTask(&state->base.taskPool, state->taskId_BrdLogo);
    shop->messageType = 0;
    shop->flags |= 0x40;
    state->taskId_ItemTotal    = Shop_itemTotal_CreateTask(&state->base.taskPool, state->base.dataType, shop->cursor, shop);
    state->taskId_ItemTotalNum = Shop_itemTotalNum_CreateTask(&state->base.taskPool, state->base.dataType, shop);
    state->taskId_BrdLogo      = Shop_brdLogo_CreateTask(&state->base.taskPool, state->base.dataType, shop);
}

void Shop_ReloadItemTasks(ShopObject* shop, s32 start) {
    ShopState* state = Shop_State;
    s16        i;

    for (i = 0; i < 12; i++) {
        Shop_item_ReleaseSprites(&state->base.taskPool, state->taskId_Item[i]);
        EasyTask_DeleteTask(&state->base.taskPool, state->taskId_Item[i]);
    }
    for (i = 0; i < 12; i++) {
        EasyTask_DeleteTask(&state->base.taskPool, state->taskId_ItemPlate[i]);
        EasyTask_DeleteTask(&state->base.taskPool, state->taskId_ItemPrice[i]);
        EasyTask_DeleteTask(&state->base.taskPool, state->taskId_ItemMask[i]);
        EasyTask_DeleteTask(&state->base.taskPool, state->taskId_ItemAbl[i]);
    }
    for (i = 0; i < 12; i++) {
        shop->visibleSlots[i] = &shop->slots[(u32)start];
        start++;
    }
    for (i = 0; i < 12; i++) {
        state->taskId_Item[i]      = Shop_item_CreateTask(&state->base.taskPool, state->base.dataType, i, shop);
        state->taskId_ItemPlate[i] = Shop_itemPlate_CreateTask(&state->base.taskPool, state->base.dataType, i, shop);
        state->taskId_ItemPrice[i] = Shop_itemPrice_CreateTask(&state->base.taskPool, state->base.dataType, i, shop);
        state->taskId_ItemMask[i]  = Shop_itemMask_CreateTask(&state->base.taskPool, state->base.dataType, i, shop);
        state->taskId_ItemAbl[i]   = Shop_itemAbl_CreateTask(&state->base.taskPool, state->base.dataType, i, shop);
    }
}

void Shop_CompletePurchase(ShopState* state, ShopObject* shop) {
    BOOL levelUp = FALSE;

    shop->money -= shop->visibleSlots[shop->cursor]->cost;
    if (shop->visibleSlots[shop->cursor]->cost >= 10000) {
        Stats_AddExperience(1);
    }
    if (shop->friendship < shop->maxFriendship) {
        shop->friendship += shop->visibleSlots[shop->cursor]->cost;
        if (shop->friendship > shop->maxFriendship) {
            shop->friendship = shop->maxFriendship;
        }
        if (shop->friendship >= shop->nextLevelFriendship) {
            shop->friendship = shop->nextLevelFriendship;
            shop->level++;
            if (shop->level > shop->maxLevel) {
                shop->level = shop->maxLevel;
            }
            shop->nextLevelFriendship = Shop_CalcNextLevelFriendship(shop);
            DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageLevelUp, state, PROCESS_STAGE_INIT);
            levelUp = TRUE;
        }
    }
    Shop_UpdateFriendship(shop);
    if (Shop_HasMaxFriendship(shop) == TRUE) {
        shop->hasMaxFriendship = 1;
    }
    if (shop->visibleSlots[shop->cursor]->isQuest == TRUE) {
        func_02023d3c(shop->visibleSlots[shop->cursor]->questIndex);
    }
    EasyTask_DeleteTask(&state->base.taskPool, state->taskId_WindowU);
    EasyTask_DeleteTask(&state->base.taskPool, state->taskId_ItemTotalNum);
    Shop_ShowClerkLine(state, shop->clerkId, shop->mood, 2);
    state->taskId_ItemTotalNum = Shop_itemTotalNum_CreateTask(&state->base.taskPool, state->base.dataType, shop);
    shop->timer                = 300;
    shop->flags |= 8;
    if ((shop->flags & 4) && (levelUp == FALSE)) {
        SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_EXECUTE);
    }
    if (levelUp == FALSE) {
#ifdef REGION_USA
        shop->pendingInputLocked = 0;
#else
        shop->inputLocked = 0;
#endif
        DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageMain, state, PROCESS_STAGE_INIT);
    }
}

void Shop_HandleButtons(ShopState* state) {
    ShopObject* shop = &state->shop;

    if (!(InputStatus.buttonState.currButtons & INPUT_ABXY) && !(InputStatus.buttonState.currButtons & INPUT_DPAD)) {
        state->repeatDelay = 0;
    }
    if (!(InputStatus.buttonState.pressedButtons & (INPUT_BUTTON_L | INPUT_BUTTON_R))) {
        if (state->repeatDelay != 0) {
            state->repeatDelay--;
            return;
        }
        if ((InputStatus.buttonState.pressedButtons & INPUT_ABXY) || (InputStatus.buttonState.pressedButtons & INPUT_DPAD)) {
            state->repeatDelay = 20;
        } else if ((InputStatus.buttonState.currButtons & INPUT_ABXY) || (InputStatus.buttonState.currButtons & INPUT_DPAD)) {
            state->repeatDelay = 1;
        }
        if ((InputStatus.buttonState.currButtons & INPUT_BUTTON_UP) || (InputStatus.buttonState.currButtons & INPUT_BUTTON_X))
        {
            if ((shop->selectedSlot >= shop->scrollTop) && (shop->selectedSlot < shop->scrollTop + 12)) {
                if (shop->selectedSlot >= 6) {
                    SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_CURSOR);
                    if (shop->cursor < 6) {
                        shop->scrollTop -= 6;
                        shop->selectedSlot -= 6;
                    } else {
                        shop->cursor -= 6;
                        shop->selectedSlot -= 6;
                    }
                }
            } else {
                SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_CURSOR);
                shop->cursor       = 0;
                shop->selectedSlot = shop->scrollTop;
            }
            Shop_RefreshSelectionTasks(state);
        } else if ((InputStatus.buttonState.currButtons & INPUT_BUTTON_DOWN) ||
                   (InputStatus.buttonState.currButtons & INPUT_BUTTON_B))
        {
            if ((shop->selectedSlot >= shop->scrollTop) && (shop->selectedSlot < shop->scrollTop + 12)) {
#ifdef REGION_USA
                if (shop->selectedSlot < shop->paddedSlotCount - 6) {
#else
                if (shop->selectedSlot < 42 - 6) {
#endif
                    SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_CURSOR);
                    if ((shop->cursor >= 6) && (shop->cursor < 12)) {
                        shop->scrollTop += 6;
                        shop->selectedSlot += 6;
                    } else {
                        shop->cursor += 6;
                        shop->selectedSlot += 6;
                    }
                }
            } else {
                SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_CURSOR);
                shop->cursor       = 0;
                shop->selectedSlot = shop->scrollTop;
            }
            Shop_RefreshSelectionTasks(state);
        } else if ((InputStatus.buttonState.currButtons & INPUT_BUTTON_LEFT) ||
                   (InputStatus.buttonState.currButtons & INPUT_BUTTON_Y))
        {
            SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_CURSOR);
            if ((shop->selectedSlot >= shop->scrollTop) && (shop->selectedSlot < shop->scrollTop + 12)) {
                if (shop->selectedSlot == 0) {
#ifdef REGION_USA
                    shop->scrollTop    = shop->maxScrollRow * 6;
                    shop->cursor       = 11;
                    shop->selectedSlot = shop->paddedSlotCount - 1;
#else
                    shop->scrollTop    = 30;
                    shop->cursor       = 11;
                    shop->selectedSlot = 42 - 1;
#endif
                } else if (shop->cursor == 0) {
                    shop->scrollTop -= 6;
                    shop->cursor = 5;
                    shop->selectedSlot--;
                } else {
                    shop->cursor--;
                    shop->selectedSlot--;
                }
            } else {
                shop->cursor       = 0;
                shop->selectedSlot = shop->scrollTop;
            }
            Shop_RefreshSelectionTasks(state);
        } else if ((InputStatus.buttonState.currButtons & INPUT_BUTTON_RIGHT) ||
                   (InputStatus.buttonState.currButtons & INPUT_BUTTON_A))
        {
            SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_CURSOR);
            if ((shop->selectedSlot >= shop->scrollTop) && (shop->selectedSlot < shop->scrollTop + 12)) {
#ifdef REGION_USA
                if (shop->selectedSlot == shop->paddedSlotCount - 1) {
#else
                if (shop->selectedSlot == 42 - 1) {
#endif
                    shop->scrollTop    = 0;
                    shop->cursor       = 0;
                    shop->selectedSlot = 0;
                } else if (shop->cursor == 11) {
                    shop->scrollTop += 6;
                    shop->cursor = 6;
                    shop->selectedSlot++;
                } else {
                    shop->cursor++;
                    shop->selectedSlot++;
                }
            } else {
                shop->cursor       = 0;
                shop->selectedSlot = shop->scrollTop;
            }
            Shop_RefreshSelectionTasks(state);
        }
    }
    if (!(gSaveData.unk_1AB4 & 4)) {
        if (Shop_RevealSelectedAbility(shop) == TRUE) {
            DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageRevealSelected, state, PROCESS_STAGE_INIT);
        }
    }
}

void Shop_StageFadeIn(ShopState* state) {
    ShopObject* shop = &state->shop;

    EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x1000);
    if (EasyFade_IsFading() == FALSE) {
        shop->timer = 300;
        if (gSaveData.unk_1AB4 & 4) {
            DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageFriendGreet, state, PROCESS_STAGE_INIT);
        } else {
            DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageGreet, state, PROCESS_STAGE_INIT);
        }
    }
}

void Shop_StageMain(ShopState* state) {
    ShopObject* shop = &state->shop;
    TouchCoord  touch;

    if (shop->flags & 1) {
        TouchInput_GetCoord(&touch);
        shop->touchX = touch.x;
        shop->touchY = touch.y;
        if (TouchInput_WasTouchReleased()) {
            shop->flags &= ~1;
            EasyTask_DeleteTask(&state->base.taskPool, state->taskId_Mov);
            EasyTask_DeleteTask(&state->base.taskPool, state->taskId_MovShadow);
            if (Shop_IsPointOnDropZone(touch.x, touch.y) == TRUE) {
                SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_CLICK02);
                if (shop->money >= shop->visibleSlots[shop->cursor]->cost) {
#ifdef REGION_USA
                    shop->pendingInputLocked = 1;
#else
                    shop->inputLocked = 1;
#endif
                    DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageBuy, state, PROCESS_STAGE_INIT);
                }
            }
        }
    } else if (TouchInput_WasTouchPressed()) {
        TouchInput_GetCoord(&touch);
        shop->touchedSlot = Shop_GetSlotAtPoint(touch.x, touch.y);
        if ((shop->touchedSlot != -1) && (shop->visibleSlots[shop->touchedSlot]->itemID != 0xFFFF)) {
            SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_CURSOR);
            shop->cursor       = shop->touchedSlot;
            shop->selectedSlot = shop->scrollTop + shop->cursor;
            Shop_RefreshSelectionTasks(state);
            if (Shop_RevealSelectedAbility(shop) == TRUE) {
#ifdef REGION_USA
                shop->pendingInputLocked = 1;
#else
                shop->inputLocked = 1;
#endif
                DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageRevealSelected, state, PROCESS_STAGE_INIT);
                return;
            }
            if (Shop_CanBuy(shop, shop->touchedSlot) == TRUE) {
                SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_CLICK01);
                shop->touchX = touch.x;
                shop->touchY = touch.y;
                shop->flags |= 1;
                state->taskId_Mov       = Shop_mov_CreateTask(&state->base.taskPool, state->base.dataType, shop->cursor, shop);
                state->taskId_MovShadow = Shop_movShadow_CreateTask(&state->base.taskPool, state->base.dataType, shop);
            }
            return;
        }
        if (Shop_IsPointOnExit(touch.x, touch.y) == TRUE) {
            s32 nextShop;

            shop->exitPressed = 1;
            shop->buttonTimer = 12;
            shop->flags |= 0x1000;
#ifdef REGION_USA
            shop->pendingInputLocked = 1;
#else
            shop->inputLocked = 1;
#endif
            SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_RETURN);
            nextShop = Shop_GetDepartmentStoreId(gSaveData.unk_1AB2);
            if (nextShop == -1) {
                shop->exitTarget = 1;
            } else {
                gSaveData.unk_1AB2 = nextShop;
                shop->exitTarget   = 2;
            }
            DebugOvlDisp_Pop();
            return;
        }
    } else if (TouchInput_IsTouchActive() == FALSE) {
        Shop_HandleButtons(state);
    }
    if (shop->timer != 0) {
        shop->timer--;
        if (shop->timer == 0) {
            EasyTask_DeleteTask(&state->base.taskPool, state->taskId_WindowU);
            Shop_ShowClerkLine(state, shop->clerkId, shop->mood, 1);
        }
    }
    if (shop->shownScrollTop != shop->scrollTop) {
        Shop_ReloadItemTasks(shop, shop->scrollTop);
        shop->shownScrollTop = shop->scrollTop;
    }
}

void Shop_StageGreet(ShopState* state) {
    ShopObject* shop = &state->shop;

    Shop_PlayVoice(shop, shop->voiceSet, 0);
    DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageGreetWait, state, PROCESS_STAGE_INIT);
}

void Shop_StageGreetWait(ShopState* state) {
    if (SndMgr_IsSEPlaying(SEIDX_NEKU_BTL_RIZALT01) == FALSE) {
        DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageRevealOwned, state, PROCESS_STAGE_INIT);
    }
}

void Shop_StageRevealOwned(ShopState* state) {
    ShopObject* shop = &state->shop;

    if (Shop_RevealOwnedAbility(shop, shop->revealIndex) == TRUE) {
        if (shop->revealIndex == 0) {
            EasyTask_DeleteTask(&state->base.taskPool, state->taskId_WindowU);
            Shop_ShowClerkLine(state, shop->clerkId, shop->mood, 4);
            Shop_PlayVoice(shop, shop->voiceSet, 2);
            g_DisplaySettings.controls[DISPLAY_MAIN].layers |= LAYER_BG2;
        } else {
            EasyTask_DeleteTask(&state->base.taskPool, state->taskId_Window0);
        }
        shop->messageType     = 2;
        state->taskId_Window0 = Shop_window0_CreateTask(&state->base.taskPool, state->base.dataType, shop);
#ifdef REGION_USA
        state->taskId_Item2 =
            Shop_item2_CreateTask(&state->base.taskPool, state->base.dataType, shop->revealedItemID, 1, shop);
#endif
        DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageOwnedRevealed, state, PROCESS_STAGE_INIT);
    } else {
        if (shop->revealIndex != 0) {
            shop->messageType = 0;
            shop->flags |= 0x40;
            g_DisplaySettings.controls[DISPLAY_MAIN].layers &= ~LAYER_BG2;
            EasyTask_DeleteTask(&state->base.taskPool, state->taskId_Window0);
        }
#ifdef REGION_USA
        shop->pendingInputLocked = 0;
#else
        shop->inputLocked = 0;
#endif
        DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageMain, state, PROCESS_STAGE_INIT);
    }
}

void Shop_StageOwnedRevealed(ShopState* state) {
    SndMgr_StartPlayingSE(SEIDX_MENU_SHOP_ABILITY);
    state->shop.revealedCount++;
    state->inputDelay = 10;
    DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageOwnedRevealWait, state, PROCESS_STAGE_INIT);
}

void Shop_StageOwnedRevealWait(ShopState* state) {
    ShopObject* shop = &state->shop;

    if (state->inputDelay != 0) {
        state->inputDelay--;
    } else if (TouchInput_WasTouchPressed()) {
        if (SndMgr_IsSEPlaying(SEIDX_NEKU_BTL_RIZALT01) == FALSE) {
            shop->revealIndex++;
#ifdef REGION_USA
            EasyTask_DeleteTask(&state->base.taskPool, state->taskId_Item2);
#endif
            DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageRevealOwned, state, PROCESS_STAGE_INIT);
        }
    }
}

void Shop_StageRevealSelected(ShopState* state) {
    ShopObject* shop = &state->shop;

    EasyTask_DeleteTask(&state->base.taskPool, state->taskId_WindowU);
    Shop_ShowClerkLine(state, shop->clerkId, shop->mood, 3);
    shop->messageType     = 3;
    state->taskId_Window0 = Shop_window0_CreateTask(&state->base.taskPool, state->base.dataType, shop);
#ifdef REGION_USA
    state->taskId_Item2 = Shop_item2_CreateTask(&state->base.taskPool, state->base.dataType, shop->revealedItemID, 1, shop);
#endif
    SndMgr_StartPlayingSE(SEIDX_MENU_SHOP_ABILITY);
    Shop_PlayVoice(shop, shop->voiceSet, 2);
    DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageSelectedRevealed, state, PROCESS_STAGE_INIT);
}

void Shop_StageSelectedRevealed(ShopState* state) {
    state->shop.revealedCount++;
    state->inputDelay = 10;
    g_DisplaySettings.controls[DISPLAY_MAIN].layers |= LAYER_BG2;
    DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageSelectedRevealWait, state, PROCESS_STAGE_INIT);
}

void Shop_StageSelectedRevealWait(ShopState* state) {
    ShopObject* shop = &state->shop;

    if (state->inputDelay != 0) {
        state->inputDelay--;
    } else if (TouchInput_WasTouchPressed()) {
        if (SndMgr_IsSEPlaying(SEIDX_NEKU_BTL_RIZALT01) == FALSE) {
            shop->messageType = 0;
            shop->flags |= 0x40;
            g_DisplaySettings.controls[DISPLAY_MAIN].layers &= ~LAYER_BG2;
            EasyTask_DeleteTask(&state->base.taskPool, state->taskId_Window0);
#ifdef REGION_USA
            EasyTask_DeleteTask(&state->base.taskPool, state->taskId_Item2);
#endif
#ifdef REGION_USA
            shop->pendingInputLocked = 0;
#else
            shop->inputLocked = 0;
#endif
            DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageMain, state, PROCESS_STAGE_INIT);
        }
    }
}

void Shop_StageLevelUp(ShopState* state) {
    ShopObject* shop = &state->shop;

    state->inputDelay = 10;
    if (shop->levelRewards[shop->level - 2] >= 980) {
        shop->revealLevel++;
        shop->revealableCount = Shop_CountRevealableAbilities(shop);
#ifdef REGION_USA
        shop->rewardItemID = 0xFFFF;
#endif
    } else {
        Shop_AddLevelReward(shop);
#ifdef REGION_USA
        if (shop->slotCount == 13) {
            EasyTask_DeleteTask(&state->base.taskPool, state->taskId_Sbar);
            state->taskId_Sbar = Shop_sbar_CreateTask(&state->base.taskPool, state->base.dataType, shop);
        }
        shop->paddedSlotCount = Shop_PadSlotCount(shop->slotCount);
        shop->maxScrollRow    = shop->paddedSlotCount / 6 - 2;
        shop->unk_872         = shop->maxScrollRow;
#endif
        Shop_ReloadItemTasks(shop, shop->scrollTop);
    }
    shop->messageType     = 1;
    state->taskId_Window0 = Shop_window0_CreateTask(&state->base.taskPool, state->base.dataType, shop);
#ifdef REGION_USA
    if (shop->rewardItemID != 0xFFFF) {
        state->taskId_Item2 = Shop_item2_CreateTask(&state->base.taskPool, state->base.dataType, shop->rewardItemID, 0, shop);
    }
#endif
    SndMgr_StartPlayingSE(SEIDX_MENU_SHOP_LVUP);
    g_DisplaySettings.controls[DISPLAY_MAIN].layers |= LAYER_BG2;
    DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageLevelUpWait, state, PROCESS_STAGE_INIT);
}

void Shop_StageLevelUpWait(ShopState* state) {
    ShopObject* shop = &state->shop;

    if (state->inputDelay != 0) {
        state->inputDelay--;
    } else if (TouchInput_WasTouchPressed()) {
        shop->messageType = 0;
        shop->flags |= 0x40;
        g_DisplaySettings.controls[DISPLAY_MAIN].layers &= ~LAYER_BG2;
        EasyTask_DeleteTask(&state->base.taskPool, state->taskId_Window0);
#ifdef REGION_USA
        if (shop->rewardItemID != 0xFFFF) {
            EasyTask_DeleteTask(&state->base.taskPool, state->taskId_Item2);
        }
#endif
#ifdef REGION_USA
        shop->pendingInputLocked = 0;
#else
        shop->inputLocked = 0;
#endif
        DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageMain, state, PROCESS_STAGE_INIT);
    }
}

void Shop_StageFarewell(ShopState* state) {
    ShopObject* shop = &state->shop;

    EasyTask_DeleteTask(&state->base.taskPool, state->taskId_WindowU);
    if (shop->flags & 8) {
        Shop_ShowClerkLine(state, shop->clerkId, shop->mood, 6);
    } else {
        Shop_ShowClerkLine(state, shop->clerkId, shop->mood, 5);
    }
    Shop_PlayVoice(shop, shop->voiceSet, 1);
    shop->timer = 180;
    DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageFarewellWait, state, PROCESS_STAGE_INIT);
}

void Shop_StageFarewellWait(ShopState* state) {
    ShopObject* shop = &state->shop;

    if (shop->timer != 0) {
        shop->timer--;
    }
    if (TouchInput_WasTouchPressed()) {
        shop->timer = 0;
    }
    if (shop->timer == 0) {
        if (SndMgr_IsSEPlaying(SEIDX_NEKU_BTL_RIZALT01) == FALSE) {
            DebugOvlDisp_Pop();
        }
    }
}

void Shop_StageBuy(ShopState* state) {
    ShopObject* shop = &state->shop;

    if (shop->flags & 4) {
#ifdef REGION_USA
        if (Shop_CanGiveItem(shop, shop->cursor) == TRUE) {
            Shop_GiveItem(shop, shop->cursor);
            Shop_CompletePurchase(state, shop);
#else
        if (Shop_GiveItem(shop, shop->cursor) == TRUE) {
            Shop_CompletePurchase(state, shop);
#endif
        } else {
            DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageCannotBuy, state, PROCESS_STAGE_INIT);
        }
    } else if (Shop_CanGiveItem(shop, shop->cursor) == TRUE) {
        state->taskId_Window1 = Shop_window1_CreateTask(&state->base.taskPool, state->base.dataType, shop);
        g_DisplaySettings.controls[DISPLAY_MAIN].layers |= LAYER_BG2;
        DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageConfirm, state, PROCESS_STAGE_INIT);
    } else {
        DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageCannotBuy, state, PROCESS_STAGE_INIT);
    }
}

void Shop_StageConfirm(ShopState* state) {
    ShopObject* shop = &state->shop;

    if (TouchInput_WasTouchPressed()) {
        TouchCoord touch;
        s16        button;

        TouchInput_GetCoord(&touch);
        button = Shop_GetConfirmBtnAtPoint(touch.x, touch.y);
        if (button != -1) {
            shop->confirmButtons[button] = 1;
            shop->buttonTimer            = 12;
            shop->confirmButtons[2]      = button;
            if (button == 0) {
                Shop_GiveItem(shop, shop->cursor);
                SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_EXECUTE);
                shop->timer = 20;
                DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageConfirmClose, state, PROCESS_STAGE_INIT);
            } else {
                SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_RETURN);
                shop->timer = 20;
                DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageConfirmClose, state, PROCESS_STAGE_INIT);
            }
        }
    }
}

void Shop_StageConfirmClose(ShopState* state) {
    ShopObject* shop = &state->shop;

    if (shop->timer != 0) {
        shop->timer--;
    } else {
        EasyTask_DeleteTask(&state->base.taskPool, state->taskId_Window1);
        g_DisplaySettings.controls[DISPLAY_MAIN].layers &= ~LAYER_BG2;
        if (shop->confirmButtons[2] == 0) {
            Shop_CompletePurchase(state, shop);
        } else {
#ifdef REGION_USA
            shop->pendingInputLocked = 0;
#else
            shop->inputLocked = 0;
#endif
            DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageMain, state, PROCESS_STAGE_INIT);
        }
    }
}

void Shop_StageCannotBuy(ShopState* state) {
    ShopObject* shop = &state->shop;

    state->inputDelay     = 10;
    shop->messageType     = 4;
    state->taskId_Window0 = Shop_window0_CreateTask(&state->base.taskPool, state->base.dataType, shop);
    SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_KINSHI);
    g_DisplaySettings.controls[DISPLAY_MAIN].layers |= LAYER_BG2;
    DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageCannotBuyWait, state, PROCESS_STAGE_INIT);
}

void Shop_StageCannotBuyWait(ShopState* state) {
    ShopObject* shop = &state->shop;

    if (state->inputDelay != 0) {
        state->inputDelay--;
    } else if (TouchInput_WasTouchPressed()) {
        shop->messageType = 0;
        shop->flags |= 0x40;
        g_DisplaySettings.controls[DISPLAY_MAIN].layers &= ~LAYER_BG2;
        EasyTask_DeleteTask(&state->base.taskPool, state->taskId_Window0);
#ifdef REGION_USA
        shop->pendingInputLocked = 0;
#else
        shop->inputLocked = 0;
#endif
        DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageMain, state, PROCESS_STAGE_INIT);
    }
}

void Shop_StageFriendGreet(ShopState* state) {
    ShopObject* shop = &state->shop;

#ifdef REGION_USA
    shop->pendingInputLocked = 0;
#else
    shop->inputLocked = 0;
#endif
    Shop_PlayVoice(shop, shop->voiceSet, 0);
    DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageFriendMain, state, PROCESS_STAGE_INIT);
}

void Shop_StageFriendMain(ShopState* state) {
    ShopObject* shop = &state->shop;
    TouchCoord  touch;

    if (shop->flags & 1) {
        TouchInput_GetCoord(&touch);
        shop->touchX = touch.x;
        shop->touchY = touch.y;
        if (TouchInput_WasTouchReleased()) {
            shop->flags &= ~1;
            EasyTask_DeleteTask(&state->base.taskPool, state->taskId_Mov);
            EasyTask_DeleteTask(&state->base.taskPool, state->taskId_MovShadow);
            if (Shop_IsPointOnDropZone(touch.x, touch.y) == TRUE) {
                SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_CLICK02);
                if (shop->money >= shop->visibleSlots[shop->cursor]->cost) {
#ifdef REGION_USA
                    shop->pendingInputLocked = 1;
#else
                    shop->inputLocked = 1;
#endif
                    DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageFriendBuy, state, PROCESS_STAGE_INIT);
                }
            }
        }
    } else if (TouchInput_WasTouchPressed()) {
        TouchInput_GetCoord(&touch);
        shop->touchedSlot = Shop_GetSlotAtPoint(touch.x, touch.y);
        if ((shop->touchedSlot != -1) && (shop->visibleSlots[shop->touchedSlot]->itemID != 0xFFFF)) {
            shop->cursor       = shop->touchedSlot;
            shop->selectedSlot = shop->scrollTop + shop->cursor;
            Shop_RefreshSelectionTasks(state);
            if (Shop_CanBuy(shop, shop->touchedSlot) == TRUE) {
                SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_CLICK01);
                shop->touchX = touch.x;
                shop->touchY = touch.y;
                shop->flags |= 1;
                state->taskId_Mov       = Shop_mov_CreateTask(&state->base.taskPool, state->base.dataType, shop->cursor, shop);
                state->taskId_MovShadow = Shop_movShadow_CreateTask(&state->base.taskPool, state->base.dataType, shop);
            }
            return;
        }
        if (Shop_IsPointOnExit(touch.x, touch.y) == TRUE) {
            shop->exitPressed = 1;
            shop->buttonTimer = 12;
            shop->flags |= 0x1000;
#ifdef REGION_USA
            shop->pendingInputLocked = 1;
#else
            shop->inputLocked = 1;
#endif
            SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_RETURN);
            shop->exitTarget = 3;
            DebugOvlDisp_Pop();
            return;
        }
    } else if (TouchInput_IsTouchActive() == FALSE) {
        Shop_HandleButtons(state);
    }
    if (shop->timer != 0) {
        shop->timer--;
        if (shop->timer == 0) {
            EasyTask_DeleteTask(&state->base.taskPool, state->taskId_WindowU);
            Shop_ShowClerkLine(state, shop->clerkId, shop->mood, 1);
        }
    }
    if (shop->shownScrollTop != shop->scrollTop) {
        Shop_ReloadItemTasks(shop, shop->scrollTop);
        shop->shownScrollTop = shop->scrollTop;
    }
}

void Shop_StageFriendFarewell(ShopState* state) {
    ShopObject* shop = &state->shop;

    EasyTask_DeleteTask(&state->base.taskPool, state->taskId_WindowU);
    if (shop->flags & 8) {
        Shop_ShowClerkLine(state, shop->clerkId, shop->mood, 6);
    } else {
        Shop_ShowClerkLine(state, shop->clerkId, shop->mood, 5);
    }
    Shop_PlayVoice(shop, shop->voiceSet, 1);
    shop->timer = 180;
    DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageFriendFarewellWait, state, PROCESS_STAGE_INIT);
}

void Shop_StageFriendFarewellWait(ShopState* state) {
    ShopObject* shop = &state->shop;

    if (shop->timer != 0) {
        shop->timer--;
    }
    if (TouchInput_WasTouchPressed()) {
        shop->timer = 0;
    }
    if (shop->timer == 0) {
        if (SndMgr_IsSEPlaying(SEIDX_NEKU_BTL_RIZALT01) == FALSE) {
            DebugOvlDisp_Pop();
        }
    }
}

void Shop_CompleteFriendPurchase(ShopState* state, ShopObject* shop) {
    shop->money -= shop->visibleSlots[shop->cursor]->cost;
    shop->friendShopSpent += shop->visibleSlots[shop->cursor]->cost;
    if (shop->friendShopSpent > 9999999) {
        shop->friendShopSpent = 9999999;
    }
#ifdef REGION_USA
    if (shop->visibleSlots[shop->cursor]->cost >= 10000) {
#else
    if (shop->visibleSlots[shop->cursor]->cost > 10000) {
#endif
        Stats_AddExperience(1);
    }
    EasyTask_DeleteTask(&state->base.taskPool, state->taskId_WindowU);
    EasyTask_DeleteTask(&state->base.taskPool, state->taskId_ItemTotalNum);
    Shop_ShowClerkLine(state, shop->clerkId, shop->mood, 2);
    state->taskId_ItemTotalNum = Shop_itemTotalNum_CreateTask(&state->base.taskPool, state->base.dataType, shop);
    shop->timer                = 300;
    shop->flags |= 8;
    if (shop->flags & 4) {
        SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_EXECUTE);
    }
#ifdef REGION_USA
    shop->pendingInputLocked = 0;
#else
    shop->inputLocked = 0;
#endif
    DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageFriendMain, state, PROCESS_STAGE_INIT);
}

void Shop_StageFriendBuy(ShopState* state) {
    ShopObject* shop = &state->shop;

    if (shop->flags & 4) {
#ifdef REGION_USA
        if (Shop_CanGiveItem(shop, shop->cursor) == TRUE) {
            Shop_GiveItem(shop, shop->cursor);
            Shop_CompleteFriendPurchase(state, shop);
#else
        if (Shop_GiveItem(shop, shop->cursor) == TRUE) {
            Shop_CompleteFriendPurchase(state, shop);
#endif
        } else {
            DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageFriendCannotBuy, state, PROCESS_STAGE_INIT);
        }
    } else if (Shop_CanGiveItem(shop, shop->cursor) == TRUE) {
        state->taskId_Window1 = Shop_window1_CreateTask(&state->base.taskPool, state->base.dataType, shop);
        g_DisplaySettings.controls[DISPLAY_MAIN].layers |= LAYER_BG2;
        DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageFriendConfirm, state, PROCESS_STAGE_INIT);
    } else {
        DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageFriendCannotBuy, state, PROCESS_STAGE_INIT);
    }
}

void Shop_StageFriendConfirm(ShopState* state) {
    ShopObject* shop = &state->shop;

    if (TouchInput_WasTouchPressed()) {
        TouchCoord touch;
        s16        button;

        TouchInput_GetCoord(&touch);
        button = Shop_GetConfirmBtnAtPoint(touch.x, touch.y);
        if (button != -1) {
            shop->confirmButtons[button] = 1;
            shop->buttonTimer            = 12;
            shop->confirmButtons[2]      = button;
            if (button == 0) {
                Shop_GiveItem(shop, shop->cursor);
                SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_EXECUTE);
                shop->timer = 20;
                DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageFriendConfirmClose, state, PROCESS_STAGE_INIT);
            } else {
                SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_RETURN);
                shop->timer = 20;
                DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageFriendConfirmClose, state, PROCESS_STAGE_INIT);
            }
        }
    }
}

void Shop_StageFriendConfirmClose(ShopState* state) {
    ShopObject* shop = &state->shop;

    if (shop->timer != 0) {
        shop->timer--;
    } else {
        EasyTask_DeleteTask(&state->base.taskPool, state->taskId_Window1);
        g_DisplaySettings.controls[DISPLAY_MAIN].layers &= ~LAYER_BG2;
        if (shop->confirmButtons[2] == 0) {
            Shop_CompleteFriendPurchase(state, shop);
        } else {
#ifdef REGION_USA
            shop->pendingInputLocked = 0;
#else
            shop->inputLocked = 0;
#endif
            DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageFriendMain, state, PROCESS_STAGE_INIT);
        }
    }
}

void Shop_StageFriendCannotBuy(ShopState* state) {
    ShopObject* shop = &state->shop;

    state->inputDelay     = 10;
    shop->messageType     = 4;
    state->taskId_Window0 = Shop_window0_CreateTask(&state->base.taskPool, state->base.dataType, shop);
    SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_KINSHI);
    g_DisplaySettings.controls[DISPLAY_MAIN].layers |= LAYER_BG2;
    DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageFriendCannotBuyWait, state, PROCESS_STAGE_INIT);
}

void Shop_StageFriendCannotBuyWait(ShopState* state) {
    ShopObject* shop = &state->shop;

    if (state->inputDelay != 0) {
        state->inputDelay--;
    } else if (TouchInput_WasTouchPressed()) {
        shop->messageType = 0;
        shop->flags |= 0x40;
        g_DisplaySettings.controls[DISPLAY_MAIN].layers &= ~LAYER_BG2;
        EasyTask_DeleteTask(&state->base.taskPool, state->taskId_Window0);
#ifdef REGION_USA
        shop->pendingInputLocked = 0;
#else
        shop->inputLocked = 0;
#endif
        DebugOvlDisp_ReplaceTop((OverlayCB)Shop_StageFriendMain, state, PROCESS_STAGE_INIT);
    }
}

void Shop_StageFadeOut(ShopState* state) {
    EasyFade_FadeBothDisplays(FADER_LINEAR, 16, 0x1000);
    if (EasyFade_IsFading() == FALSE) {
        DebugOvlDisp_Pop();
    }
}

void Shop_Init(ShopState* state) {
    ShopObject* shop;

    if (state == NULL) {
        const char* sequence = Shop_SequenceName;
        state                = Mem_AllocHeapTail(&gDebugHeap, sizeof(ShopState));
        Mem_SetSequence(&gDebugHeap, state, sequence);
        Shop_State = state;
        MainOvlDisp_SetCbArg(state);
    }
    shop                      = &state->shop;
    state->base.spareDataType = DatMgr_AllocateSlot();
    state->base.dataType      = DatMgr_AllocateSlot();
    Shop_RegisterVBlank();
    state->base.prevResMgr = ResourceMgr_ReinitManagers(&state->base.resMgr);
    TouchInput_Init();
    Mem_InitializeHeap(&state->base.heap, state->base.heapBuffer, sizeof(state->base.heapBuffer));
    EasyTask_InitializePool(&state->base.taskPool, &state->base.heap, 0x100, NULL, NULL);
    FS_LoadOverlay(0, (u32)&OVERLAY_31_ID);
    g_PaletteBuffers[DISPLAY_MAIN].bg[0] = 0;
    g_PaletteBuffers[DISPLAY_SUB].bg[0]  = 0;
    Shop_InitState(state);
    Shop_LoadBackgrounds(shop);
    Shop_CreateTasks(state);
    DebugOvlDisp_Init();
    DebugOvlDisp_Push((OverlayCB)Shop_StageFadeOut, state, PROCESS_STAGE_INIT);
    if (gSaveData.unk_1AB4 & 4) {
        DebugOvlDisp_Push((OverlayCB)Shop_StageFriendFarewell, state, PROCESS_STAGE_INIT);
    } else {
        DebugOvlDisp_Push((OverlayCB)Shop_StageFarewell, state, PROCESS_STAGE_INIT);
    }
    DebugOvlDisp_Push((OverlayCB)Shop_StageFadeIn, state, PROCESS_STAGE_INIT);
    MainOvlDisp_NextProcessStage();
    CriSndMgr_PlayFile(shop->musicId);
}

void Shop_Update(ShopState* state) {
    ShopObject* shop = &state->shop;

    TouchInput_Update();
    OamMgr_Reset3DState();
    OamMgr_Reset(&g_OamMgr[DISPLAY_MAIN], 0, 0);
    OamMgr_Reset(&g_OamMgr[DISPLAY_SUB], 0, 0);
    OamMgr_SetAffineCount(&g_OamMgr[DISPLAY_EXTENDED], 0);
    OamMgr_ResetCommandQueues(&g_OamMgr[DISPLAY_MAIN]);
    OamMgr_ResetCommandQueues(&g_OamMgr[DISPLAY_SUB]);
    Shop_UpdateBackgrounds(shop);
    DebugOvlDisp_Run();
    EasyTask_UpdatePool(&state->base.taskPool);
    if (DebugOvlDisp_IsStackAtBase() == TRUE) {
        state->exitRequested = 1;
    }
    OamMgr_Swap3DBuffers();
    OamMgr_FlushCommands(&g_OamMgr[DISPLAY_MAIN]);
    OamMgr_FlushCommands(&g_OamMgr[DISPLAY_SUB]);
    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_MAIN], NULL);
    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_SUB], NULL);
    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_EXTENDED], NULL);

    if (state->exitRequested != 0) {
        switch (shop->exitTarget) {
            case 1: {
                OverlayTag tag;
                MainOvlDisp_ReplaceTop(&tag, (s32)&OVERLAY_30_ID, func_ov030_020ae92c, NULL, PROCESS_STAGE_INIT);
            } break;
            case 2: {
                OverlayTag tag;
                MainOvlDisp_ReplaceTop(&tag, (s32)&SHOP_OVL_DEPART, ProcessOverlay_Depart, NULL, PROCESS_STAGE_INIT);
            } break;
            case 3: {
                OverlayTag tag;
                MainOvlDisp_ReplaceTop(&tag, (s32)&SHOP_OVL_FRIENDLIST, ProcessOverlay_FriendList, NULL, PROCESS_STAGE_INIT);
            } break;
            default: {
                OverlayTag tag;
                MainOvlDisp_Pop(&tag);
            } break;
        }
    }
#ifdef REGION_USA
    if (shop->inputLocked != shop->pendingInputLocked) {
        shop->inputLocked = shop->pendingInputLocked;
    }
#endif
}

void Shop_Destroy(ShopState* state) {
    ShopObject* shop = &state->shop;

    CriSndMgr_Stop(ADX_TITLE);
    if (gSaveData.unk_1AB4 & 4) {
        gSaveData.unk_1AB4 &= ~4;
        Shop_WriteToSaveForFriendShop(shop);
    } else {
        Shop_WriteToSave(shop);
    }
    Shop_ReleaseBackgrounds(shop);
    EasyTask_DestroyPool(&state->base.taskPool);
    ResourceMgr_ReinitManagers(NULL);
    DatMgr_ClearSlot(state->base.spareDataType);
    DatMgr_ClearSlot(state->base.dataType);
    Shop_DeregisterVBlank();
    FS_UnloadOverlay(0, &OVERLAY_31_ID);
    Mem_Free(&gDebugHeap, state);
    Mem_ValidateSequences(&gMainHeap);
    Mem_ValidateSequences(&gDebugHeap);
}

void ProcessOverlay_Shop(ShopState* state) {
    s32 stage = MainOvlDisp_GetProcessStage();
    if (stage == PROCESS_STAGE_EXIT) {
        Shop_Destroy(state);
    } else {
        OvlProc_Shop.funcs[stage](state);
    }
}

void Shop_InitDisplay(void) {
    Interrupts_Init();
    HBlank_Init();
    GX_Init();
    func_0202b878();
    DMA_Init(0x100);
    Display_Init();
    GX_DisableBankForLCDC();
    GX_SetBankForLCDC(GX_VRAM_ALL);
    GX_SetBankForTex(GX_VRAM_A);
    GX_SetBankForTexPltt(GX_VRAM_G);
    GX_SetBankForBG(GX_VRAM_B);
    GX_SetBankForOBJ(GX_VRAM_E);
    GX_SetBankForBGExtPltt(GX_VRAM_NONE);
    GX_SetBankForOBJExtPltt(GX_VRAM_NONE);
    GX_SetBankForSubBG(GX_VRAM_C);
    GX_SetBankForSubOBJ(GX_VRAM_D);
    GX_SetBankForSubBGExtPltt(GX_VRAM_NONE);
    GX_SetBankForSubOBJExtPltt(GX_VRAM_I);
    MI_CpuFill(0, (void*)0x06800000, 0xA4000);
    MI_CpuFill(0, (void*)0x06000000, 0x80000);
    MI_CpuFill(0, (void*)0x06200000, 0x20000);
    MI_CpuFill(0, (void*)0x06400000, 0x40000);
    MI_CpuFill(0, (void*)0x06600000, 0x20000);
    REG_POWER_CNT &= ~0x8000;
    Display_CommitSynced();
    g_DisplaySettings.controls[DISPLAY_MAIN].dispMode  = GX_DISPMODE_GRAPHICS;
    g_DisplaySettings.controls[DISPLAY_MAIN].bgMode    = GX_BGMODE_0;
    g_DisplaySettings.controls[DISPLAY_MAIN].dimension = GX2D3D_MODE_3D;
    g_DisplaySettings.controls[DISPLAY_MAIN].dimension &= 0xFF;
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX2D3D_MODE_3D);

    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 0, 1, 0, 0x4);
    Display_InitMainBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 1, 3, 1, 0x10C);
    Display_InitMainBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 2, 3, 1, 0x20C);

    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[0].priority = 1;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[1].priority = 2;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[2].priority = 0;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[3].priority = 3;

    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[0].mosaic = 0;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[1].mosaic = 0;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[2].mosaic = 0;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[3].mosaic = 0;

    g_DisplaySettings.controls[DISPLAY_MAIN].objTileMode = GX_OBJTILEMODE_1D_128K;
    g_DisplaySettings.controls[DISPLAY_MAIN].objBmpMode  = GX_OBJBMPMODE_1D_128K;
    g_DisplaySettings.controls[DISPLAY_SUB].objTileMode  = GX_OBJTILEMODE_1D_128K;
    g_DisplaySettings.controls[DISPLAY_SUB].objBmpMode   = GX_OBJBMPMODE_1D_128K;
    g_DisplaySettings.controls[DISPLAY_SUB].objBmpMode   = GX_OBJBMPMODE_1D_128K; // intentionally duplicated line for match
    data_0206aa78                                        = 0x300010;
    data_0206aa7c                                        = 0x400040;
    g_DisplaySettings.controls[DISPLAY_MAIN].layers &= 0xFF;
    Display_SetMainLayers(LAYER_BG0 | LAYER_BG1 | LAYER_BG3 | LAYER_OBJ);
    g_DisplaySettings.controls[DISPLAY_MAIN].brightness = 16;

    g_DisplaySettings.controls[DISPLAY_SUB].bgMode = GX_BGMODE_0;
    GXs_SetGraphicsMode(GX_BGMODE_0);

    Display_InitSubBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 0, 1, 0, 0x4);
    Display_InitSubBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 1, 3, 1, 0x10C);

    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[0].priority = 0;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[1].priority = 1;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[2].priority = 2;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[3].priority = 3;

    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[0].mosaic = 0;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[1].mosaic = 0;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[2].mosaic = 0;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[3].mosaic = 0;

    g_DisplaySettings.controls[DISPLAY_SUB].objTileMode = GX_OBJTILEMODE_1D_128K;
    g_DisplaySettings.controls[DISPLAY_SUB].objBmpMode  = GX_OBJBMPMODE_1D_128K;
    Display_SetSubLayers(LAYER_BG1 | LAYER_BG3 | LAYER_OBJ);
    g_DisplaySettings.controls[DISPLAY_SUB].brightness = 16;
    OamMgr_Init3DSpritePipeline();
    OamMgr_Swap3DBuffers();

    g_DisplaySettings.engineState[DISPLAY_MAIN].blendMode = 1;
    Display_SetBlendLayers(DISPLAY_MAIN, 4, 59);
    Display_SetBlendCoeffs(DISPLAY_MAIN, 6, 10);
    OamMgr_InitExtended();
}

void Shop_VBlank(void) {
    if (SystemStatusFlags.vblank) {
        Display_Commit();
        DMA_Flush();
        OamMgr_Commit();
        DC_PurgeRange(g_PaletteBuffers[DISPLAY_MAIN].bg, 0x400);
        GX_LoadBgPltt(g_PaletteBuffers[DISPLAY_MAIN].bg, 0, 0x200);
        GX_LoadObjPltt(g_PaletteBuffers[DISPLAY_MAIN].obj, 0, 0x200);
        DC_PurgeRange(g_PaletteBuffers[DISPLAY_SUB].bg, 0x400);
        GXs_LoadBgPltt(g_PaletteBuffers[DISPLAY_SUB].bg, 0, 0x200);
        GXs_LoadObjPltt(g_PaletteBuffers[DISPLAY_SUB].obj, 0, 0x200);
        func_02001b44(2, 0, &g_PaletteBuffers[DISPLAY_EXTENDED], 0x400);
    }
}

void Shop_RegisterVBlank(void) {
    Shop_InitDisplay();
    Interrupts_RegisterVBlankCallback(Shop_VBlank, 1);
}

void Shop_DeregisterVBlank(void) {
    Interrupts_RegisterVBlankCallback(NULL, 1);
}
