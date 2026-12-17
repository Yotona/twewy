#ifndef INTERFACE_PHONE_MENUSCENA_H
#define INTERFACE_PHONE_MENUSCENA_H

#include "Engine/EasyTask.h"
#include "Engine/File/DatMgr.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Interface/MenuCommon.h"
#include "SpriteMgr.h"

// One chapter (day) of the scenario select list
typedef struct {
    /* 0x0 */ u16  unk_0;     // Only ever written 0
    /* 0x2 */ u16  week;      // 1 Shiki, 2 Joshua, 3 Beat, 4 post-game
    /* 0x4 */ char unk_4[0x6 - 0x4];
    /* 0x6 */ u16  starFlags; // Bit per secret report star earned
    /* 0x8 */ u16  starCount; // Stars the chapter has
    /* 0xA */ u16  complete;  // Every star earned: the report can be read
} MenuScenaChapter;           // Size: 0xC

// MenuScenaStarCondition.type
typedef enum {
    MENUSCENA_STAR_NONE    = 0,
    MENUSCENA_STAR_ITEM    = 1, // Own item `id`
    MENUSCENA_STAR_ENEMY   = 2, // Defeated enemy `id`
    MENUSCENA_STAR_CHAPTER = 3, // Earned every star of chapter `id`
    MENUSCENA_STAR_QUEST   = 4, // Nothing left to unlock in this chapter
} MenuScenaStarType;

typedef struct {
    /* 0x0 */ u16 id;
    /* 0x2 */ u16 type;   // MenuScenaStarType
    /* 0x4 */ u16 unk_4;
} MenuScenaStarCondition; // Size: 0x6

// MenuScenaObject.dirtyFlags
#define MENUSCENA_FLAG_REDRAW  0x0001
#define MENUSCENA_FLAG_EXITING 0x1000

// MenuScenaObject.helpMode
#define MENUSCENA_HELP_NONE   0
#define MENUSCENA_HELP_MENU   1 // How to use this menu
#define MENUSCENA_HELP_REPORT 2 // The chapter's secret report

typedef struct {
    /* 0x000 */ MenuScenaChapter chapters[22];
    /* 0x108 */ u16              dirtyFlags;
    /* 0x10A */ u8               iconPressed[2];
    /* 0x10C */ u8               pressTimer;
    /* 0x10D */ u8               startChapter; // Leave for the field at the selected chapter
    /* 0x10E */ u16              cursor;       // Selected chapter
    /* 0x110 */ u8               helpPressed[3];
    /* 0x113 */ u8               helpPage;
    /* 0x114 */ u8               helpPageCount;
    /* 0x115 */ char             unk_115;
    /* 0x116 */ u16              helpMode;
    /* 0x118 */ MenuBgResource   resources[8]; // [0]-[3]: sub BG0-BG3, [4]-[7]: main BG0-BG3
} MenuScenaObject;                             // Size: 0x1F8

extern const VtxXY                  MenuScena_ChapterPositions[22];
extern const BinIdentifier          MenuScena_BinIdentifiers[13];
extern const MenuScenaStarCondition MenuScena_StarConditions[22][4];

// MenuScenaData.c
void MenuScena_SetSpriteFrame(Sprite* sprite, s16 frame);
void MenuScena_InitChapters(MenuScenaObject* menuScena);
s16  MenuScena_GetButtonAtPoint(s16 x, s16 y);
s16  MenuScena_GetChapterAtPoint(s16 x, s16 y);
s16  MenuScena_GetReportAtPoint(s16 x, s16 y);
s16  MenuScena_GetHelpButtonAtPoint(s16 x, s16 y);
void MenuScena_ReloadBgResource(MenuBgResource* res, s32 engine, s32 layer, s32 binIndex, s32 palStart, u32 palCount);
void MenuScena_ReloadBgScreen(MenuBgResource* res, Data* data, s32 engine, s32 layer, s32 screenIndex);
void MenuScena_LoadBackgrounds(MenuScenaObject* menuScena);
void MenuScena_UpdateBackgrounds(MenuScenaObject* menuScena);
void MenuScena_ReleaseBackgrounds(MenuScenaObject* menuScena);

// MenuScena/MenuScena_icon.c
#ifndef REGION_USA
extern u16 MenuScena_HideIcons;
#endif

// MenuScena/MenuScena_<task>.c
s32 MenuScena_cur_CreateTask(TaskPool* pool, s32 dataType, MenuScenaObject* menuScena);
s32 MenuScena_helpCur_CreateTask(TaskPool* pool, s32 dataType, MenuScenaObject* menuScena);
s32 MenuScena_helpCurU_CreateTask(TaskPool* pool, s32 dataType, MenuScenaObject* menuScena);
s32 MenuScena_icon_CreateTask(TaskPool* pool, s32 dataType, MenuScenaObject* menuScena);
s32 MenuScena_pointer_CreateTask(TaskPool* pool, s32 dataType, MenuScenaObject* menuScena);
s32 MenuScena_sceChr_CreateTask(TaskPool* pool, s32 dataType, u16 index, MenuScenaObject* menuScena);
s32 MenuScena_sceRep_CreateTask(TaskPool* pool, s32 dataType, u16 index, MenuScenaObject* menuScena);
s32 MenuScena_sceStar_CreateTask(TaskPool* pool, s32 dataType, u16 index, MenuScenaObject* menuScena);
s32 MenuScena_sceStarU_CreateTask(TaskPool* pool, s32 dataType, MenuScenaObject* menuScena);
s32 MenuScena_textScrU_CreateTask(TaskPool* pool, s32 dataType, MenuScenaObject* menuScena);

#endif // INTERFACE_PHONE_MENUSCENA_H
