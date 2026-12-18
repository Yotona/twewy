#ifndef INTERFACE_DEBUG_CHKBTLENM_H
#define INTERFACE_DEBUG_CHKBTLENM_H

#include "Interface/Debug/ChkBtl.h"

enum {
    CHKBTLENM_GROUP_COUNT = 3, // noise that can be picked in the enemy select
};

/// Values kept for each of the three noise picked in the enemy select, in gBattleEnemySave.slots.
typedef enum ChkBtlEnmField {
    CHKBTLENM_FIELD_ID      = 0, // index into ChkBtlEnm_Catalog.types
    CHKBTLENM_FIELD_VERSION = 1, // variant of that enemy
    CHKBTLENM_FIELD_NUM     = 2, // how many of that enemy appear, 0 = slot unused
    CHKBTLENM_FIELD_COUNT   = 3,
} ChkBtlEnmField;

/// An enemy that can be picked in the enemy select.
typedef struct ChkBtlEnemyType {
    /* 0x00 */ u32         category; // 0 = ENM, 1 = BOSS, 2 = Shiki
    /* 0x04 */ u16         id;
    /* 0x06 */ u16         variantCount;
    /* 0x08 */ const char* name;
} ChkBtlEnemyType; // Size: 0x0C

/// Every enemy the enemy select offers.
typedef struct ChkBtlEnemyCatalog {
    /* 0x000 */ ChkBtlEnemyType types[60];
    /* 0x2D0 */ u32             unk_2D0;
    /* 0x2D4 */ const char*     categoryLabels[2];
} ChkBtlEnemyCatalog; // Size: 0x2DC

/// The enemy select's heap sequence name, followed by an unused template for its top screen sprite.
typedef struct ChkBtlEnmSelectorTemplate {
    /* 0x00 */ const char*     sequenceName;
    /* 0x04 */ SpriteAnimation animation;
} ChkBtlEnmSelectorTemplate; // Size: 0x30

/// State of the enemy select (Seq_ChkBtlEnm), which edits gBattleEnemySave.
typedef struct ChkBtlEnmState {
    /* 0x00000 */ ResourceManager resources;
    /* 0x11580 */ s32             dataSlot;
    /* 0x11584 */ Data*           selectorData;  // Apl_Fur/Grp_Selector.bin
    /* 0x11588 */ s32             selectedRow;   // the highlighted slot of gBattleEnemySave.slots
    /* 0x1158C */ s32             topRow;        // the first visible slot
    /* 0x11590 */ BOOL            exitRequested;
    /* 0x11594 */ BOOL            touchReleased; // whether the stylus was lifted since the menu opened
    /* 0x11598 */ u8              unk_11598[0x40];
    /* 0x115D8 */ BattleSprite    topSprite;
    /* 0x11638 */ u8              unk_11638[0x41C];
    /* 0x11A54 */ BgText          text;
} ChkBtlEnmState; // Size: 0x11E70

/**
 * @brief Resets interrupts, VRAM banks, OAM and both palettes for the enemy select
 */
void ChkBtlEnm_InitDisplay(void);

/**
 * @brief Uploads the display registers, OAM and palettes on vertical blank
 */
void ChkBtlEnm_VBlank(void);

/**
 * @brief Resets the display and installs ChkBtlEnm_VBlank
 */
void ChkBtlEnm_RegisterVBlank(void);

/**
 * @brief Resets the display and removes the vertical blank callback
 */
void ChkBtlEnm_UnregisterVBlank(void);

/**
 * @brief Formats the value of one enemy slot for display
 *
 * @param output Buffer for the text
 * @param slot Index into gBattleEnemySave.slots; CHKBTLENM_FIELD_ID slots show the enemy's id and name
 */
void ChkBtlEnm_FormatSlot(char* output, s32 slot);

/**
 * @brief Redraws every visible slot and the list of noise that can't be picked together
 *
 * @param state The enemy select
 */
void ChkBtlEnm_DrawSettings(ChkBtlEnmState* state);

/**
 * @brief Creates the text layer, then draws the slots and the cursor
 *
 * @param state The enemy select
 */
void ChkBtlEnm_InitText(ChkBtlEnmState* state);

/**
 * @brief Frees the text layer
 *
 * @param state The enemy select
 */
void ChkBtlEnm_FreeText(ChkBtlEnmState* state);

/**
 * @brief Moves the cursor with up/down, scrolling and redrawing as needed
 *
 * @param state The enemy select
 */
void ChkBtlEnm_MoveCursor(ChkBtlEnmState* state);

/**
 * @brief Clamps one enemy slot to a range
 *
 * @param slot Index into gBattleEnemySave.slots
 * @param min Smallest allowed value
 * @param max Largest allowed value
 */
void ChkBtlEnm_ClampSlot(s32 slot, s32 min, s32 max);

/**
 * @brief Clamps every enemy slot: id 0-31, version below the enemy's variant count, num 0-50
 */
void ChkBtlEnm_ClampSlots(void);

/**
 * @brief Changes the selected slot with left/right (by 8 while A is held) and redraws the slots
 *
 * @param state The enemy select
 */
void ChkBtlEnm_AdjustSlot(ChkBtlEnmState* state);

/**
 * @brief Restores the cursor, sets up both screens and input, and loads the menu backgrounds
 *
 * @param state The enemy select
 */
void ChkBtlEnm_Setup(ChkBtlEnmState* state);

/**
 * @brief Frame info callback of the top screen sprite template
 *
 * @param sprite The sprite
 * @param unused Unused
 * @param mode SPRITE_FRAME_UPDATE or SPRITE_FRAME_RENDER
 * @return The shared frame info, or NULL for any other mode
 */
SpriteFrameInfo* ChkBtlEnm_GetFrameInfo(Sprite* sprite, s32 unused, s32 mode);

/**
 * @brief Loads the top screen sprite
 *
 * @param state The enemy select
 */
void ChkBtlEnm_LoadSprites(ChkBtlEnmState* state);

/**
 * @brief Finds which exclusive group an enemy belongs to
 *
 * @param state Unused
 * @param enemyType Index into ChkBtlEnm_Catalog.types
 * @return 0-4 for the first five ChkBtlEnm_ExclusiveTypes, 5 for the rest, -1 if the enemy is in none
 */
s8 ChkBtlEnm_GetExclusiveGroup(ChkBtlEnmState* state, s32 enemyType);

/**
 * @brief Checks that the picked noise don't come from different exclusive groups
 *
 * On success the shared group is stored with BtlDebug_SetCurrent (-1 = none of the noise is exclusive).
 *
 * @param state The enemy select
 * @return TRUE if the noise can be fought together, FALSE otherwise
 */
BOOL ChkBtlEnm_CheckParty(ChkBtlEnmState* state);

/**
 * @brief Runs one frame of the enemy select
 *
 * A new touch saves the cursor and, if the party is valid, returns to the battle settings menu.
 * SELECT leaves the enemy select.
 *
 * @param state The enemy select
 */
void ChkBtlEnm_UpdateMenu(ChkBtlEnmState* state);

/**
 * @brief Allocates (if needed) and sets up the enemy select, then starts ChkBtlEnm_UpdateMenu
 *
 * @param state The enemy select, or NULL to allocate it from the debug heap
 */
void ChkBtlEnm_Init(ChkBtlEnmState* state);

/**
 * @brief Runs one frame and leaves once the enemy select's debug overlay stack is empty
 *
 * @param state The enemy select
 */
void ChkBtlEnm_Update(ChkBtlEnmState* state);

/**
 * @brief Frees everything ChkBtlEnm_Init allocated
 *
 * @param state The enemy select, or NULL to do nothing
 */
void ChkBtlEnm_Exit(ChkBtlEnmState* state);

/**
 * @brief Overlay process of the enemy select
 *
 * @param state The enemy select, or NULL on the first call
 */
void ProcessOverlay_ChkBtlEnm(void* state);

/// MARK: Data

/// Heap sequence name of the enemy select.
extern char ChkBtlEnm_SequenceName[];
/// Category names shown for ChkBtlEnemyType.category.
extern char ChkBtlEnm_CategoryEnm[];
extern char ChkBtlEnm_CategoryBoss[];
/// Row labels of ChkBtlEnm_Settings.
extern char ChkBtlEnm_Label0Id[];
extern char ChkBtlEnm_Label0Ver[];
extern char ChkBtlEnm_Label0Num[];
extern char ChkBtlEnm_Label1Id[];
extern char ChkBtlEnm_Label1Ver[];
extern char ChkBtlEnm_Label1Num[];
extern char ChkBtlEnm_Label2Id[];
extern char ChkBtlEnm_Label2Ver[];
extern char ChkBtlEnm_Label2Num[];

extern ChkBtlEnmSelectorTemplate ChkBtlEnm_SelectorTemplate;
extern ChkBtlSetting             ChkBtlEnm_Settings[CHKBTLENM_GROUP_COUNT * CHKBTLENM_FIELD_COUNT];
extern const ChkBtlEnemyCatalog  ChkBtlEnm_Catalog;

extern const OverlayProcess OvlProc_ChkBtlEnm;
/// Enemy types that can't be fought alongside an enemy from another of these groups.
extern const u32 ChkBtlEnm_ExclusiveTypes[18];

#endif // INTERFACE_DEBUG_CHKBTLENM_H
