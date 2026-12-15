#include "Engine/Core/Memory.h"
#include "Interface/Phone/MenuScena.h"
#include "Util/SysFont.h"

typedef struct {
    /* 0x000 */ MenuScenaObject* owner;
    /* 0x004 */ SysFont          fonts[9];
} MenuScena_textScrU; // Size: 0x460

typedef struct {
    /* 0x0 */ s32              dataType;
    /* 0x4 */ MenuScenaObject* owner;
} MenuScena_textScrU_Args;

static s32 MenuScena_textScrU_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_MenuScena_textScrU = {"Tsk_MenuScena_textScrU", MenuScena_textScrU_RunTask,
                                                  sizeof(MenuScena_textScrU)};

static void MenuScena_textScrU_InitFonts(MenuScena_textScrU* textScrU) {
    for (s32 i = 0; i < 9; i++) {
        SysFont_Init(&textScrU->fonts[i]);
        SysFont_SetColor(&textScrU->fonts[i], 14);
    }
}

static void MenuScena_textScrU_DrawChapterPage(MenuScena_textScrU* textScrU) {
    MenuScenaObject* owner = textScrU->owner;
#ifdef REGION_USA
    SysCode buf[60];
#else
    SysCode buf[30];
#endif
    s16 positions[10][2] = {
        {16,   7},
        {20,  22},
        { 8,  35},
        {11,  64},
        {36,  77},
        {36, 105},
        {36, 133},
        {36, 161},
        { 0,   0},
        { 0,   0},
    };
    u16  i;
    u16* map      = owner->resources[0].screenMap;
    u16* charData = owner->resources[0].charData;

    if (map == NULL || charData == NULL) {
        OS_WaitForever();
    }

    for (i = 0; i < 9; i++) {
        SysFont_SetPos(&textScrU->fonts[i], positions[i][0], positions[i][1]);
        SysFont_SetSpacing(&textScrU->fonts[i], TRUE, 0);
    }

    if (owner->cursor <= 20) {
        u16 weekMsg;
        if (owner->cursor <= 6) {
            weekMsg = SYSMSG_PARTNER_SHIKI;
        } else if (owner->cursor <= 13) {
            weekMsg = SYSMSG_PARTNER_JOSHUA;
        } else if (owner->cursor <= 20) {
            weekMsg = SYSMSG_PARTNER_BEAT;
        }
        SysCode* fmt      = SysFont_GetMsgBuf(&textScrU->fonts[0], SYSMSG_PARTNER_DAY_FMT);
        SysCode* weekName = SysFont_GetMsgBuf(&textScrU->fonts[0], weekMsg);
        SysFont_Format(buf, fmt, weekName, owner->cursor % 7 + 1);
        SysFont_DrawToScreen(&textScrU->fonts[0], buf, map + 2, charData + 2, 0);
        Mem_Free(&gDebugHeap, fmt);
        Mem_Free(&gDebugHeap, weekName);
    } else {
        SysFont_SetMsg(&textScrU->fonts[0], SYSMSG_ANOTHER_DAY);
        SysFont_DrawCurrentToScreen(&textScrU->fonts[0], map + 2, charData + 2, 0);
    }

    SysFont_SetMsg(&textScrU->fonts[1], owner->cursor * 2 + SYSMSG_CHAPTER_TITLES_START);
    SysFont_SetHAlign(&textScrU->fonts[1], 0, 214);
    SysFont_DrawCurrentToScreen(&textScrU->fonts[1], map + 2, charData + 2, 0);

    SysFont_SetMsg(&textScrU->fonts[2], owner->cursor * 2 + SYSMSG_CHAPTER_SUMMARIES_START);
    SysFont_SetHAlign(&textScrU->fonts[2], 0, 238);
    SysFont_DrawCurrentToScreen(&textScrU->fonts[2], map + 2, charData + 2, 0);

    SysFont_SetMsg(&textScrU->fonts[3], SYSMSG_CHAPTER_REPORT_LOCKED);
    SysFont_SetHAlign(&textScrU->fonts[3], 0, 231);
    SysFont_DrawCurrentToScreen(&textScrU->fonts[3], map + 2, charData + 2, 0);

    for (i = 0; i < 4; i++) {
        SysFont_SetMsg(&textScrU->fonts[i + 4], i + (owner->cursor * 4 + SYSMSG_CHAPTER_STAR_CONDITIONS_START));
        SysFont_SetHAlign(&textScrU->fonts[i + 4], 0, 206);
        SysFont_SetVAlign(&textScrU->fonts[i + 4], 0, 25);
        SysFont_DrawCurrentToScreen(&textScrU->fonts[i + 4], map + 2, charData + 2, 0);
    }
}

static void MenuScena_textScrU_DrawMenuHelpPage(MenuScena_textScrU* textScrU) {
    MenuScenaObject* owner = textScrU->owner;
#ifdef REGION_USA
    SysCode buf[60];
#else
    SysCode buf[30];
#endif
    s16 positions[3][2] = {
        {24, 11},
        {24, 10},
        {14, 27},
    };
    u16  i;
    u16* map      = owner->resources[0].screenMap;
    u16* charData = owner->resources[0].charData;

    if (map == NULL || charData == NULL) {
        OS_WaitForever();
    }

    for (i = 0; i < 3; i++) {
        SysFont_SetPos(&textScrU->fonts[i], positions[i][0], positions[i][1]);
        SysFont_SetSpacing(&textScrU->fonts[i], TRUE, 0);
    }

    SysFont_SetMsg(&textScrU->fonts[0], owner->helpPage + SYSMSG_SCENAMENU_HELP_LABELS);
    SysFont_SetHAlign(&textScrU->fonts[0], 1, 224);
    SysFont_DrawCurrentToScreen(&textScrU->fonts[0], map + 2, charData + 2, 0);

    SysCode* fmt = SysFont_GetMsgBuf(&textScrU->fonts[1], SYSMSG_DIVIDED_U32S);

    SysFont_Format(buf, fmt, owner->helpPage + 1, 4);
    SysFont_SetHAlign(&textScrU->fonts[1], 2, 220);
    SysFont_DrawToScreen(&textScrU->fonts[1], buf, map + 2, charData + 2, 0);
    Mem_Free(&gDebugHeap, fmt);

    SysFont_SetMsg(&textScrU->fonts[2], owner->helpPage + SYSMSG_SCENAMENU_HELP_TEXT);
    SysFont_SetHAlign(&textScrU->fonts[2], 1, 224);
    SysFont_DrawCurrentToScreen(&textScrU->fonts[2], map + 2, charData + 2, 0);
}

static void MenuScena_textScrU_DrawReportHelpPage(MenuScena_textScrU* textScrU) {
    MenuScenaObject* owner = textScrU->owner;
#ifdef REGION_USA
    SysCode buf[60];
#else
    SysCode buf[30];
#endif
    s16 positions[3][2] = {
        {24, 11},
        {24, 10},
        {14, 27},
    };
    u16  i;
    u16* map      = owner->resources[0].screenMap;
    u16* charData = owner->resources[0].charData;

    if (map == NULL || charData == NULL) {
        OS_WaitForever();
    }

    for (i = 0; i < 3; i++) {
        SysFont_SetPos(&textScrU->fonts[i], positions[i][0], positions[i][1]);
        SysFont_SetSpacing(&textScrU->fonts[i], TRUE, 0);
    }

    SysFont_SetMsg(&textScrU->fonts[0], owner->cursor + SYSMSG_SECRET_REPORT_TITLES_START);
    SysFont_SetHAlign(&textScrU->fonts[0], 1, 224);
    SysFont_DrawCurrentToScreen(&textScrU->fonts[0], map + 2, charData + 2, 0);

    SysCode* fmt = SysFont_GetMsgBuf(&textScrU->fonts[1], SYSMSG_DIVIDED_U32S);

    SysFont_Format(buf, fmt, owner->helpPage + 1, owner->helpPageCount);
    SysFont_SetHAlign(&textScrU->fonts[1], 2, 220);
    SysFont_DrawToScreen(&textScrU->fonts[1], buf, map + 2, charData + 2, 0);
    Mem_Free(&gDebugHeap, fmt);

    SysFont_SetMsg(&textScrU->fonts[2], owner->helpPage + (owner->cursor * 8 + SYSMSG_SECRET_REPORT_TEXT_START));
    SysFont_SetHAlign(&textScrU->fonts[2], 1, 224);
    SysFont_DrawCurrentToScreen(&textScrU->fonts[2], map + 2, charData + 2, 0);
}

static s32 MenuScena_textScrU_Init(TaskPool* pool, Task* task, void* args) {
    MenuScena_textScrU*      textScrU = task->data;
    MenuScena_textScrU_Args* initArgs = args;

    textScrU->owner = initArgs->owner;
    MenuScena_textScrU_InitFonts(textScrU);
    MenuScena_textScrU_DrawChapterPage(textScrU);
    return 1;
}

static s32 MenuScena_textScrU_Update(TaskPool* pool, Task* task, void* args) {
    MenuScena_textScrU* textScrU = task->data;
    MenuScenaObject*    owner    = textScrU->owner;

    if (owner->dirtyFlags & MENUSCENA_FLAG_REDRAW) {
        MenuScena_ReloadBgResource(&owner->resources[0], DISPLAY_SUB, 0, 12, 15, 1);
        if (owner->helpMode == MENUSCENA_HELP_NONE) {
            MenuScena_textScrU_DrawChapterPage(textScrU);
        } else if (owner->helpMode == MENUSCENA_HELP_MENU) {
            MenuScena_textScrU_DrawMenuHelpPage(textScrU);
        } else {
            MenuScena_textScrU_DrawReportHelpPage(textScrU);
        }
        owner->dirtyFlags &= ~MENUSCENA_FLAG_REDRAW;
    }
    return 1;
}

static s32 MenuScena_textScrU_Render(TaskPool* pool, Task* task, void* args) {
    return 1;
}

static s32 MenuScena_textScrU_Release(TaskPool* pool, Task* task, void* args) {
    MenuScena_textScrU* textScrU = task->data;

    for (s32 i = 0; i < 9; i++) {
        SysFont_Destroy(&textScrU->fonts[i]);
    }
    return 1;
}

static s32 MenuScena_textScrU_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = MenuScena_textScrU_Init,
        .update     = MenuScena_textScrU_Update,
        .render     = MenuScena_textScrU_Render,
        .cleanup    = MenuScena_textScrU_Release,
    };
    return stages.iter[stage](pool, task, args);
}

s32 MenuScena_textScrU_CreateTask(TaskPool* pool, s32 dataType, MenuScenaObject* menuScena) {
    MenuScena_textScrU_Args args;

    args.dataType = dataType;
    args.owner    = menuScena;

    return EasyTask_CreateTask(pool, &Tsk_MenuScena_textScrU, NULL, 0, NULL, &args);
}
