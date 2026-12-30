#ifndef FIELD_EVENT_EVENTMANAGER_H
#define FIELD_EVENT_EVENTMANAGER_H

#include "Engine/EasyTask.h"
#include "Engine/Resources/ResourceMgr.h"
#include "Field/Event/Events.h"
#include "Field/FieldTypes.h"

// Event script opcodes. A script is an s16 stream: each opcode is followed by its
// operands (listed per entry) and the script ends with EVOP_END. "Dialog" windows use
// message slots 0-15, speech "bubble" windows slots 16-31. Fades target black (-16)
// or white (16) master brightness. Bust shots are addressed by pose id.
typedef enum {
    EVOP_BEGIN_SCENE_BLACK       = 0,  // fade out to black, set up the event scene, fade back in
    EVOP_BEGIN_SCENE_WHITE       = 1,  // as above through white
    EVOP_BEGIN_SCENE_BLACK_2     = 2,  // same as EVOP_BEGIN_SCENE_BLACK
    EVOP_BEGIN_SCENE_WHITE_TIMED = 3,  // frames
    EVOP_BEGIN_SCENE_BLACK_TIMED = 4,  // frames
    EVOP_SET_FADE_WHITE          = 5,  // fade target for the next scene change
    EVOP_SET_FADE_BLACK          = 6,
    EVOP_SET_FADE_WHITE_TIMED    = 7,  // frames
    EVOP_SET_FADE_BLACK_TIMED    = 8,  // frames
    EVOP_SET_FADE_WHITE_TIMED_2  = 9,  // frames; unlike 7, skipped while fast-forwarding
    EVOP_SET_FADE_BLACK_TIMED_2  = 10, // frames; unlike 8, skipped while fast-forwarding
    EVOP_BUST_ENTER_RIGHT        = 11, // pose: slide a bust shot in from the right
    EVOP_BUST_ENTER_LEFT         = 12, // pose: slide a bust shot in from the left
    EVOP_BUST_ENTER_RIGHT_TIMED  = 13, // pose, frames
    EVOP_BUST_ENTER_LEFT_TIMED   = 14, // pose, frames
    EVOP_BUST_ENTER              = 15, // pose, frames, startX, startY, endX, endY
    EVOP_WAIT_TAP                = 16, // wait for text and bust moves, then for a tap
    EVOP_MSG_MOVE                = 17, // x, y: move the current window
    EVOP_SET_GATE                = 18, // gate
    EVOP_DIALOG_SCROLL_OTHERS    = 19, // scroll the dialog windows except the current one up
    EVOP_WINDOWS_SCROLL          = 20, // scroll every window up
    EVOP_BUBBLE_SCROLL_OTHERS    = 21, // scroll the bubble windows except the current one up
    EVOP_BUBBLE_SCROLL           = 22, // scroll every bubble window up
    EVOP_WINDOWS_SCROLL_OUT      = 23, // scroll every window off screen
    EVOP_BUBBLE_SCROLL_OUT       = 24, // scroll every bubble window off screen
    EVOP_CLEAR_WINDOWS           = 25, // delete every window
    EVOP_MSG_KIND8               = 26, // x, y, message
    EVOP_MSG_KIND8_EX            = 27, // x, y, message, unknown window parameter
    EVOP_MSG_KIND2_CLEAR         = 28, // x, y, message; deletes every window first
    EVOP_MSG_KIND12              = 29, // x, y, message
    EVOP_MSG_KIND12_EX           = 30, // x, y, message, unknown window parameter
    EVOP_MSG_KIND14              = 31, // x, y, message
    EVOP_MSG_KIND10              = 32, // x, y, message
    EVOP_MSG_KIND10_EX           = 33, // x, y, message, unknown window parameter
    EVOP_MSG                     = 34, // tailX, tailY, x, y, message, window kind, unknown, unknown
    EVOP_MSG_BUBBLE              = 35, // x, unused, tailX, unused, message, kind (not 2: by the speaker), unknown, unused
    EVOP_MSG_KIND                = 36, // x, y, message, window kind
    EVOP_MSG_PAGE_RETURN         = 37, // end of the page-turn subroutine: return to the calling script
#ifdef REGION_USA
    EVOP_MSG_NEXT_PAGE_RETURN,         // wait for a tap, turn the page and return to the calling script
#endif
    EVOP_SKIP_STOP,                    // unused operand; stops fast-forwarding
    EVOP_BUST_HIDE,                    // pose: slide a bust shot out past the edge nearest to it
    EVOP_BUST_HIDE_LAST,               // as EVOP_BUST_HIDE, for the bust shot used last
    EVOP_BUST_HIDE_MODE0,              // pose: slide a bust shot out past the opposite edge
    EVOP_BUST_SLIDE_OUT,               // pose, direction
    EVOP_BUST_SWAP_SIDE,               // pose, frames
    EVOP_BATTLE,                       // scripted battle id
    EVOP_EXIT_FIELD,                   // leave the field and return to the previous process
    EVOP_SHIFT_WINDOWS_LEFT,           // move the windows of speakers on the right further left
    EVOP_SET_KEYWORD,                  // value for gSaveData.selectedKeyword
    EVOP_SUB_FADE_WHITE,               // fade the sub screen to white
    EVOP_SUB_FADE_CLEAR,               // fade the sub screen back in
    EVOP_SCREEN_FADE_SETUP,            // ScreenFadeScreens, ScreenFadeTarget, frames
    EVOP_SCREEN_FADE_SETUP_20,         // screens, target; 20 frames
    EVOP_SCREEN_FADE_RUN,              // run the fade set up above to completion
    EVOP_FOCUS_BUST_BEGIN,             // pose: bring a bust in front of the sub screen background
    EVOP_FOCUS_BUST_END,               // pose: undo EVOP_FOCUS_BUST_BEGIN through a subroutine script
    EVOP_FOCUS_RETURN,                 // end of that subroutine: return to the calling script
    EVOP_MSG_CLOSE,                    // close the current window
    EVOP_PLAY_SE,                      // sound effect
    EVOP_PLAY_SE_PAN,                  // sound effect, pan
    EVOP_BADGE_ANIM,                   // unused, animation
    EVOP_SKIP_STOP_2,                  // same as EVOP_SKIP_STOP
    EVOP_PLAY_BGM,                     // track
    EVOP_STOP_ADX,                     // stop the streamed music
    EVOP_WAIT_RESET,                   // restart the wait counter for EVOP_WAIT_FRAMES
    EVOP_WAIT_FRAMES,                  // frames
    EVOP_WAIT_CLEAR,                   // wait until every window and bust shot is gone
    EVOP_SHOW_KEYWORD_GET,
    EVOP_HIDE_KEYWORD_GET,
    EVOP_SHOW_ITEM_GET,
    EVOP_HIDE_ITEM_GET,
    EVOP_BUST_WAIT_MOVE,   // pose
    EVOP_BUST_FLIP,        // pose
    EVOP_BUST_NUDGE,       // pose, unknown
    EVOP_BUST_MOVE_CENTER, // pose, unknown
    EVOP_BUST_SORT,        // pose, sort key
    EVOP_BUST_MOVE,        // pose, x, y, frames
    EVOP_BUST_POSE,        // pose
    EVOP_BUST_POSE_EX,     // pose, unknown
    EVOP_BUST_CROSSFADE,   // pose, unknown
    EVOP_BUST_SHAKE,       // pose
    EVOP_SHOW_PICTURE,     // event picture
    EVOP_CLOSE_TOUCH_EVENT,
    EVOP_LOAD_AREA_BG,     // area (73 = the current one)
    EVOP_NOP,
    EVOP_END,              // end of the script
    EVOP_END_SCENE,        // tear down the event scene and fade back to the field
} EventScriptOp;

// Touch-screen minigames opened from the event scripts. PAT and POLISH each have a variant
// that opens with fewer of the tool seals available.
typedef enum {
    TOUCH_KIND_NONE             = 0,
    TOUCH_KIND_PAT              = 1, // pat or examine the areas of an object
    TOUCH_KIND_PAT_EXAMINE_ONLY = 2, // as above without the pat seal
    TOUCH_KIND_COIN             = 3, // slide the coin over the Reaper divination board
    TOUCH_KIND_POLISH           = 4, // polish the marks off, without the examine seal
    TOUCH_KIND_POLISH_NO_TOOLS  = 5, // as above without the polish seal either
} TouchEventKind;

// What the running touch event reported to the event manager.
typedef enum {
    TOUCH_RESULT_NONE         = 0, // nothing pending
    TOUCH_RESULT_COMPLETE     = 1, // finished: continue with touchEventCompleteEvent
    TOUCH_RESULT_COMPLETE_ALT = 2, // finished another way: continue with touchEventCompleteAltEvent
    TOUCH_RESULT_QUIT         = 3, // the player closed it
    TOUCH_RESULT_SCRIPT       = 4, // run the script touchEventTarget (FieldEvent)
    TOUCH_RESULT_COIN         = 5, // pass touchEventTarget (CoinCue) to touchEventCallback
} TouchEventResult;

// Coin movements that TOUCH_KIND_COIN reports. The board has a White, a Black and a Gate region.
typedef enum {
    COIN_CUE_MOVE         = 0, // started moving
    COIN_CUE_FLICK        = 1, // moved fast
    COIN_CUE_IDLE         = 2, // left alone for a while
    COIN_CUE_ENTER_WHITE  = 3, // held on a region
    COIN_CUE_ENTER_BLACK  = 4,
    COIN_CUE_ENTER_GATE   = 5,
    COIN_CUE_LEAVE_WHITE  = 6, // taken off a region before it was chosen
    COIN_CUE_LEAVE_BLACK  = 7,
    COIN_CUE_LEAVE_GATE   = 8,
    COIN_CUE_CHOOSE_WHITE = 9, // held on a region long enough to choose it
    COIN_CUE_CHOOSE_BLACK = 10,
    COIN_CUE_CHOOSE_GATE  = 11,
    COIN_CUE_FLICK_END    = 12, // the delay after COIN_CUE_FLICK ran out
    COIN_CUE_EXAMINE      = 13, // the examine seal was selected
} CoinCue;

// Screens and target of EVOP_SCREEN_FADE_SETUP.
typedef enum {
    SCREEN_FADE_SUB  = 0,
    SCREEN_FADE_MAIN = 1,
    SCREEN_FADE_BOTH = 2,
} ScreenFadeScreens;

typedef enum {
    SCREEN_FADE_TO_WHITE  = 0,
    SCREEN_FADE_TO_BLACK  = 1,
    SCREEN_FADE_TO_NORMAL = 2,
} ScreenFadeTarget;

// Kind of an entry the player collects for conversations.
typedef enum {
    KEYWORD_MEME  = 0,
    KEYWORD_PHOTO = 1,
    KEYWORD_MAIL  = 2,
} KeywordCategory;

// Why the field is being left.
typedef enum {
    FIELD_EXIT_NONE       = 0,
    FIELD_EXIT_PHONE_MENU = 1,
    FIELD_EXIT_BATTLE     = 2,
    FIELD_EXIT_RETURN     = 3, // back to the previous process
    FIELD_EXIT_FLASH      = 4, // play gSaveData.flashSequence
    FIELD_EXIT_SHOP       = 5,
} FieldExitRequest;

// Bust shot poses are grouped by character; each character has one slot.
enum {
    BUST_POSE_AUTO  = -1,  // the next pose in turn
    BUST_POSE_COUNT = 280,
    BUST_POSE_LAST  = 280, // stands for the slot used last
    BUST_SLOT_COUNT = 35,
};

// Message window slots: dialog windows first, then speech bubbles.
enum {
    MES_SLOT_DIALOG = 0,
    MES_SLOT_BUBBLE = 16,
    MES_SLOT_COUNT  = 32,
};

typedef struct FieldEventManager {
    /* 0x00000 */ ResourceManager resources;
    /* 0x11580 */ char            unk_11580[0x11584 - 0x11580];
    /* 0x11584 */ TaskPool        taskPool;
    /* 0x11604 */ char            unk_11604[0x21610 - 0x11604];
    /* 0x21610 */ s32             unk_21610;
    /* 0x21614 */ s32             dataType;
    /* 0x21618 */ s32             unk_21618;
    /* 0x2161C */ char            unk_2161C[0x21620 - 0x2161C];
    /* 0x21620 */ struct Data*    unk_21620;
    /* 0x21624 */ FieldPos        origin;      // camera origin on the field map
    /* 0x2162C */ s32             unk_2162C;
    /* 0x21630 */ s32             exitRequest; // FieldExitRequest
    /* 0x21634 */ char            unk_21634[0x216B0 - 0x21634];
    /* 0x216B0 */ s32             taskId_Badge;
    /* 0x216B4 */ s32             taskId_ScanArea;
    /* 0x216B8 */ s32             taskId_KeywordMenu;
    /* 0x216BC */ s32             taskId_TalkBadge;     // scan badge shown on the speaker
    /* 0x216C0 */ u32             taskId_KeywordDecide; // animation played on the chosen keyword
    /* 0x216C4 */ s32          taskId_TalkMarker; // touch prompt around taskId_TalkBadge, or the badge of the chosen keyword
    /* 0x216C8 */ s32          taskId_TalkTitle;
    /* 0x216CC */ u32          taskId_SpeakerDecide; // animation played on the speaker before the badge appears
    /* 0x216D0 */ s32          unk_216D0;
    /* 0x216D4 */ s32          taskId_Player;
    /* 0x216D8 */ s32          taskId_Partner;
    /* 0x216DC */ s32          taskId_UGFade;
    /* 0x216E0 */ s32          unk_216E0;
    /* 0x216E4 */ s32          unk_216E4;
    /* 0x216E8 */ s32          unk_216E8;
    /* 0x216EC */ s32          unk_216EC;
    /* 0x216F0 */ s32          taskId_Watch;
    /* 0x216F4 */ s32          taskId_Phone;
    /* 0x216F8 */ s32          unk_216F8;
    /* 0x216FC */ s32          taskId_EventMail;
    /* 0x21700 */ s32          unk_21700;
    /* 0x21704 */ s32          taskId_GetPlate;
    /* 0x21708 */ s32          taskId_Mess;  // Task ID for message
    /* 0x2170C */ s32          taskId_Plate; // Task ID for string plate
    /* 0x21710 */ s32          taskId_Item;  // Task ID for items
    /* 0x21714 */ s32          taskId_Arrow; // Task ID for which arrow
    /* 0x21718 */ u16          newKeywords[8];
    /* 0x21728 */ u16          newKeywordDescs[8];
    /* 0x21738 */ u16          newKeywordNames[8];
    /* 0x21748 */ u16          newKeywordCategories[8];
    /* 0x21758 */ u16          newKeywordCount;
    /* 0x2175A */ u16          newItems[8];
    /* 0x2176A */ u16          newItemCount;
    /* 0x2176C */ u16          choiceMessages[8]; // message of each option
    /* 0x2177C */ s16          choiceResult;      // index into choiceMessages, negative while undecided
    /* 0x2177E */ char         unk_2177E[0x21780 - 0x2177E];
    /* 0x21780 */ u32          taskId_Choice;
    /* 0x21784 */ s32          taskId_ChoiceWindow; // window with the question
    /* 0x21788 */ u32          taskId_Humans[2];
    /* 0x21790 */ char         unk_21790[0x21918 - 0x21790];
    /* 0x21918 */ s32          humanCount;
    /* 0x2191C */ s32          unk_2191C;
    /* 0x21920 */ u16          unk_21920;
    /* 0x21922 */ u16          unk_21922;
    /* 0x21924 */ u32          unk_21924[64];
    /* 0x21A24 */ s32          taskId_TouchNext; // "touch to continue" prompt
    /* 0x21A28 */ struct Data* unk_21A28;
    /* 0x21A2C */ void*        unk_21A2C;
    /* 0x21A30 */ struct PaletteResource* humanPalette;
    /* 0x21A34 */ s32                     taskId_MapJumpArrows[8];
    /* 0x21A54 */ s32                     mapJumpArrowCount;
    /* 0x21A58 */ FieldExit*              activeExit;
    /* 0x21A5C */ s32                     topBgMode; // FieldTopBgMode
    /* 0x21A60 */ struct BgResource*      unk_21A60;
    /* 0x21A64 */ struct BgResource*      unk_21A64;
    /* 0x21A68 */ struct PaletteResource* unk_21A68;
    /* 0x21A6C */ s32                     unk_21A6C;
    /* 0x21A70 */ struct BgResource*      unk_21A70;
    /* 0x21A74 */ struct PaletteResource* unk_21A74;
    /* 0x21A78 */ s32                     unk_21A78;
    /* 0x21A7C */ struct BgResource*      unk_21A7C;
    /* 0x21A80 */ struct PaletteResource* unk_21A80;
    /* 0x21A84 */ struct BgResource*      eventPicScreen;
    /* 0x21A88 */ struct BgResource*      eventPicChar;
    /* 0x21A8C */ struct PaletteResource* eventPicPalette;
    /* 0x21A90 */ s32                     unk_21A90;
    /* 0x21A94 */ s32                     unk_21A94;
    /* 0x21A98 */ s32                     scanBgLevel;
    /* 0x21A9C */ struct ObjResource*     unk_21A9C;
    /* 0x21AA0 */ u32                     unk_21AA0;
    /* 0x21AA4 */ u32                     unk_21AA4;
    /* 0x21AA8 */ u32                     unk_21AA8;
    /* 0x21AAC */ u16                     unk_21AAC;
    /* 0x21AAE */ u16                     blendTimer;
    /* 0x21AB0 */ s32                     blendEva;
    /* 0x21AB4 */ s32                     blendEvb;
    /* 0x21AB8 */ s32                     canSpawnHumans;
    /* 0x21ABC */ s32                     unk_21ABC;
    /* 0x21AC0 */ s32                     unk_21AC0;
    /* 0x21AC4 */ s32                     fieldObjectsLoaded; // player, NPCs and HUD exist
    /* 0x21AC8 */ s32                     unk_21AC8;
    /* 0x21ACC */ s32                     unk_21ACC;
    /* 0x21AD0 */ s32                     unk_21AD0;
    /* 0x21AD4 */ s32                     unk_21AD4;
    /* 0x21AD8 */ s32                     talkPromptOpen;   // the speaker can be scanned
    /* 0x21ADC */ s32                     canFastForward;
    /* 0x21AE0 */ s32                     isFastForwarding; // skip every opcode without a lasting effect
    /* 0x21AE4 */ s32                     unk_21AE4;
    /* 0x21AE8 */ s32                     unk_21AE8;
    /* 0x21AEC */ u16                     unk_21AEC;
    /* 0x21AEE */ char                    unk_21AEE[0x21AF0 - 0x21AEE];
    /* 0x21AF0 */ s32                     unk_21AF0;
    /* 0x21AF4 */ s16                     unk_21AF4;
    /* 0x21AF6 */ char                    unk_21AF6[0x21AF8 - 0x21AF6];
    /* 0x21AF8 */ FieldExit               unk_21AF8; // scripted exit
    /* 0x21B08 */ s32                     unk_21B08;
    /* 0x21B0C */ s32                     unk_21B0C;
    /* 0x21B10 */ s32                     scanActive;
    /* 0x21B14 */ s32                     scanPhase;
    /* 0x21B18 */ s32                     unk_21B18;
    /* 0x21B1C */ s32                     scanTimer;
    /* 0x21B20 */ s32                     unk_21B20;
    /* 0x21B24 */ s32                     unk_21B24;
    /* 0x21B28 */ s32                     taskId_LargeGingo;
    /* 0x21B2C */ s32                     taskId_Raster;
    /* 0x21B30 */ s32                     taskId_NSymbolUGMgr;
    /* 0x21B34 */ s16                     chainedEncounters;
    /* 0x21B36 */ char                    unk_21B36[2];
    /* 0x21B38 */ s32                     scanSlideY;
    /* 0x21B3C */ s32                     scanSeenIds[32];
    /* 0x21BBC */ u32                     taskId_BustShots[35];      // by character
    /* 0x21C48 */ u32                     taskId_MesWindows[32];     // dialogs 0-15, bubbles 16-31
    /* 0x21CC8 */ char                    unk_21CC8[0x21CD0 - 0x21CC8];
    /* 0x21CD0 */ u32*                    lastBustSlot;              // entry of taskId_BustShots used last
    /* 0x21CD4 */ s32                     currentWindow;             // index into taskId_MesWindows
    /* 0x21CD8 */ s32                     screenFadeTarget;          // brightness
    /* 0x21CDC */ s32                     screenFadeMain;            // current brightness, fx32
    /* 0x21CE0 */ s32                     screenFadeSub;             // current brightness, fx32
    /* 0x21CE4 */ s32                     screenFadeScreens;         // ScreenFadeScreens
    /* 0x21CE8 */ u16                     screenFadeFrames;          // frames left
    /* 0x21CEA */ u16                     messagePage;               // page of a multi-page message
    /* 0x21CEC */ s32                     shiftWindowsLeft;
    /* 0x21CF0 */ s32                     sceneSoundPending;         // play the opening sound with the next scene
    /* 0x21CF4 */ s32                     talkEventActive;
    /* 0x21CF8 */ s32                     respawnHumans;             // replace the NPCs when the scene ends
    /* 0x21CFC */ s32                     humansRespawned;
    /* 0x21D00 */ s32                     speakerPose;               // pose of the character being talked to
    /* 0x21D04 */ s16                     talkBadgeEvent;            // event to run when the badge is touched
    /* 0x21D06 */ s16                     talkSkipEvent;             // event to run when the player moves on instead
    /* 0x21D08 */ s32 (*keywordCallback)(struct FieldEventManager*); // runs once a keyword was chosen
    /* 0x21D0C */ BOOL             shopEventActive;                  // Enabled when active event script ors `EVENTFLAG_SHOP`
    /* 0x21D10 */ s16              targetBrightness;                 // Target fade brightness
    /* 0x21D12 */ s16              fadeFrames;                       // duration of the fade to targetBrightness
    /* 0x21D14 */ s32              eventPictureId;
    /* 0x21D18 */ TouchEventResult touchEventResult;
    /* 0x21D1C */ s16              touchEventTarget;           // FieldEvent or CoinCue, depending on touchEventResult
    /* 0x21D1E */ s16              touchEventCompleteEvent;    // event to run on TOUCH_RESULT_COMPLETE
    /* 0x21D20 */ s16              touchEventCompleteAltEvent; // event to run on TOUCH_RESULT_COMPLETE_ALT
    /* 0x21D22 */ s16              touchEventKind;             // TouchEventKind
    /* 0x21D24 */ s32 (*touchEventCallback)(struct FieldEventManager*);
    /* 0x21D28 */ s16          touchEventMessage;
    /* 0x21D2A */ s16          highlightedKeyword;
    /* 0x21D2C */ struct Data* unk_21D2C;
    /* 0x21D30 */ s32          humanSpriteCache; // start of the NPC sprite cache
    /* 0x21D34 */ char         unk_21D34[0x22E14 - 0x21D34];
    /* 0x22E14 */ s16          unk_22E14;
    /* 0x22E16 */ char         unk_22E16[2];
    /* 0x22E18 */ s32          unk_22E18;
    /* 0x22E1C */ s16          encounterHumanCount;
    /* 0x22E1E */ char         unk_22E1E[2];
    /* 0x22E20 */ s32          taskId_DebugText;
    /* 0x22E24 */ char         debugAreaName[0x22E2C - 0x22E24];
    /* 0x22E2C */ s32          nextAutoPose; // pose used for the next BUST_POSE_AUTO
    /* 0x22E30 */ char         unk_22E30[4];
    /* 0x22E34 */ s32          unk_22E34;
    /* 0x22E38 */ s32          drawnHumanCount;
    /* 0x22E3C */ s32          lightLevel;
} FieldEventManager;

void FldEvent_SetCurrent(FieldEvent event);
void FldEvent_AdvanceScript(FieldEventManager* eventMgr);
void FldEvent_DeleteBubbles(FieldEventManager* eventMgr);
void FldEvent_InitState(FieldEventManager* eventMgr);
BOOL FldEvent_ClearScene(FieldEventManager* eventMgr);
void FldEvent_RunScript(FieldEventManager* eventMgr);
void FldEvent_BeginScript(FieldEventManager* eventMgr, FieldEvent event, s32 humanIndex);
BOOL FldEvent_FadeToEvent(FieldEventManager* eventMgr, FieldEvent event);
void FldEvent_FinishTouchEvent(FieldEventManager* eventMgr, FieldEvent event);
// Creates a choice window from count promoted integer message IDs.
s32  FldEvent_RunChoice(FieldEventManager* eventMgr, s32 (*callback)(FieldEventManager*), s32 question, u16 count, ...);
s32  FldEvent_RunTalkPrompt(FieldEventManager* eventMgr, s32 speakerPose, s16 badgeEvent, s16 skipEvent,
                            s32 (*keywordCallback)(FieldEventManager*));
void FldEvent_AddKeyword(FieldEventManager* eventMgr, s16 keyword, s16 desc, s16 category);
u8   Field_GetTopBrand(void);
void FldEvent_GrantItem(FieldEventManager* eventMgr, u16 itemID);
void FldEvent_GrantMasteredPin(FieldEventManager* eventMgr, u16 itemID);
void FldEvent_GrantStockpiledPin(FieldEventManager* eventMgr, u16 itemID);

#endif // FIELD_EVENT_EVENTMANAGER_H
