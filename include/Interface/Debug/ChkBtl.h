#ifndef INTERFACE_DEBUG_CHKBTL_H
#define INTERFACE_DEBUG_CHKBTL_H

#include "Battle/Core/BtlDebug.h"
#include "Battle/Core/BtlSprite.h"
#include "Engine/File/DatMgr.h"
#include "Engine/Overlay/OverlayDispatcher.h"
#include "Engine/Resources/ResourceMgr.h"
#include "Engine/Text/BgText.h"
#include "Engine/Text/Text.h"

enum {
    CHKBTL_VISIBLE_ROWS = 18, // settings rows that fit on the screen at once
};

/// Touch buttons of the battle settings menu.
typedef enum ChkBtlButton {
    CHKBTL_BUTTON_NONE   = -1,
    CHKBTL_BUTTON_BADGES = 0, // opens the badge (pin) select
    CHKBTL_BUTTON_ENEMY  = 1, // opens the enemy select
    CHKBTL_BUTTON_COUNT  = 5, // the remaining buttons start the battle
} ChkBtlButton;

/// One row of a settings menu.
typedef struct ChkBtlSetting {
    /* 0x00 */ const char* label;
    /* 0x04 */ BOOL        isBoolean; // TRUE = shown as ON/OFF, FALSE = shown as a number
} ChkBtlSetting;                      // Size: 0x08

/// State of the battle settings menu (Seq_ChkBtl), which edits gBattleDebugSettings.
typedef struct ChkBtlState {
    /* 0x00000 */ ResourceManager resources;
    /* 0x11580 */ s32             dataSlot;
    /* 0x11584 */ Data*           selectorData;   // Apl_Fur/Grp_Selector.bin
    /* 0x11588 */ s32             selectedRow;    // the highlighted BattleDebugSetting
    /* 0x1158C */ s32             topRow;         // the first visible BattleDebugSetting
    /* 0x11590 */ s32             pressedButton;  // ChkBtlButton held down
    /* 0x11594 */ s32             releasedButton; // ChkBtlButton released this frame
    /* 0x11598 */ BOOL            exitRequested;
    /* 0x1159C */ BOOL            touchReleased;  // whether the stylus was lifted since the menu opened
    /* 0x115A0 */ BattleSprite    topSprite;
    /* 0x11600 */ BattleSprite    buttons[CHKBTL_BUTTON_COUNT];
    /* 0x117E0 */ u8              unk_117E0[0x41C];
    /* 0x11BFC */ BgText          text;
} ChkBtlState; // Size: 0x12018

/**
 * @brief Clears a rectangle of a text layer
 *
 * @param textObj The text layer
 * @param x Left edge in pixels
 * @param y Top edge in pixels
 * @param width Width in pixels
 * @param height Height in pixels
 */
void func_02010b84(TextObject* textObj, s32 x, s32 y, s32 width, s32 height);

/**
 * @brief Allocates a text layer and its font resources
 *
 * @param bgText The text layer to set up
 * @param args The engine, data slot, font and tile area to use
 * @return Unused
 */
s32 BgText_Init(BgText* bgText, UnkStruct_usedby_02025b68* args);

/**
 * @brief Releases the resources of a text layer
 *
 * @param bgText The text layer to free
 */
void BgText_Free(BgText* bgText);

/// MARK: Battle settings menu

/**
 * @brief Resets interrupts, VRAM banks, OAM and both palettes for the menu
 */
void ChkBtl_InitDisplay(void);

/**
 * @brief Uploads the display registers, OAM and palettes on vertical blank
 */
void ChkBtl_VBlank(void);

/**
 * @brief Resets the display and installs ChkBtl_VBlank
 */
void ChkBtl_RegisterVBlank(void);

/**
 * @brief Resets the display and removes the vertical blank callback
 */
void ChkBtl_UnregisterVBlank(void);

/**
 * @brief Redraws the label and value of every visible setting
 *
 * @param state The menu
 */
void ChkBtl_DrawSettings(ChkBtlState* state);

/**
 * @brief Creates the text layer, then draws the settings and the cursor
 *
 * @param state The menu
 */
void ChkBtl_InitText(ChkBtlState* state);

/**
 * @brief Frees the text layer
 *
 * @param state The menu
 */
void ChkBtl_FreeText(ChkBtlState* state);

/**
 * @brief Moves the cursor with up/down and pages with L/R, scrolling and redrawing as needed
 *
 * @param state The menu
 */
void ChkBtl_MoveCursor(ChkBtlState* state);

/**
 * @brief Changes the selected setting with left/right (by 8 while A is held) and redraws its value
 *
 * @param state The menu
 */
void ChkBtl_AdjustSetting(ChkBtlState* state);

/**
 * @brief Tracks which touch button is held and which was released this frame, and animates them
 *
 * @param state The menu
 */
void ChkBtl_UpdateButtons(ChkBtlState* state);

/**
 * @brief Restores the cursor, sets up both screens and input, and loads the menu backgrounds
 *
 * @param state The menu
 */
void ChkBtl_Setup(ChkBtlState* state);

/**
 * @brief Loads the top screen sprite and the touch buttons
 *
 * @param state The menu
 */
void ChkBtl_LoadSprites(ChkBtlState* state);

/**
 * @brief Releases the top screen sprite and the touch buttons
 *
 * @param state The menu
 */
void ChkBtl_ReleaseSprites(ChkBtlState* state);

/**
 * @brief Runs one frame of the menu
 *
 * Releasing a touch button saves the cursor and copies the debug settings into gSaveData, then opens
 * the badge select, the enemy select or the battle. SELECT leaves the menu.
 *
 * @param state The menu
 */
void ChkBtl_UpdateMenu(ChkBtlState* state);

/**
 * @brief Allocates (if needed) and sets up the menu, then starts ChkBtl_UpdateMenu
 *
 * @param state The menu, or NULL to allocate it from the debug heap
 */
void ChkBtl_Init(ChkBtlState* state);

/**
 * @brief Runs one frame and leaves once the menu's debug overlay stack is empty
 *
 * @param state The menu
 */
void ChkBtl_Update(ChkBtlState* state);

/**
 * @brief Frees everything ChkBtl_Init allocated
 *
 * @param state The menu, or NULL to do nothing
 */
void ChkBtl_Exit(ChkBtlState* state);

/**
 * @brief Overlay process of the battle settings menu
 *
 * @param state The menu, or NULL on the first call
 */
void ProcessOverlay_ChkBtl(void* state);

/// MARK: Data

extern const BinIdentifier  ChkBtl_SelectorBin;
extern const OverlayProcess OvlProc_ChkBtl;

extern ChkBtlSetting ChkBtl_Settings[BTL_DEBUG_SETTING_COUNT];

#endif // INTERFACE_DEBUG_CHKBTL_H
