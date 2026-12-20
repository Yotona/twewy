#include "Engine/IO/Input.h"
#include "Engine/IO/TouchInput.h"
#include "Engine/Sound/SndMgr.h"
#include "Interface/Phone/NoiseReport.h"
#include "Save/Inventory.h"
#include "Save/Savefile.h"
#include <nitro/mi/cpumem.h>

/// Sprites of the lower-screen controls, in NrepInterDPart table order.
typedef enum {
#ifdef REGION_USA
    NREP_INTERD_TOUCH_MARKER, // follows the stylus while it is down
#endif
    NREP_INTERD_TAB_FRAME,
    NREP_INTERD_TAB_0_SELECTED,
    NREP_INTERD_TAB_1_SELECTED,
    NREP_INTERD_CURSOR,
    NREP_INTERD_TAB_0_BUTTON,
    NREP_INTERD_TAB_1_BUTTON,
    NREP_INTERD_PAGE_UP,
    NREP_INTERD_PAGE_DOWN,
    NREP_INTERD_SCROLL_THUMB,
    NREP_INTERD_HELP_PREV,
    NREP_INTERD_HELP_NEXT,
    NREP_INTERD_HELP_CLOSE,
    NREP_INTERD_PART_COUNT
} NrepInterDPartId;

typedef struct {
    /* 0x000 */ Sprite sprites[NREP_INTERD_PART_COUNT];
    /* 0x340 */ BOOL   dragging;
    /* 0x344 */ s16    grabOffset;
    /* 0x346 */ s16    buttonTimer;
    /* 0x348 */ s16    helpPressed;
    /* 0x34A */ s16    page;
    /* 0x34C */ s16    cursor;
    /* 0x34E */ s16    selected;
    /* 0x350 */ s16    repeatTimer;
    /* 0x352 */ s16    scrollY;
#ifdef REGION_USA
    /* 0x354 */ BOOL touching;
#endif
} NrepInterD; // Size: 0x358

typedef struct {
    /* 0x0 */ s16 animIndex;
    /* 0x2 */ s16 x;
    /* 0x4 */ s16 y;
    /* 0x6 */ s16 hitX;
    /* 0x8 */ s16 hitY;
    /* 0xA */ s16 hitWidth;
    /* 0xC */ s16 hitHeight;
} NrepInterDPart; // Size: 0xE

static s32 NrepInterD_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

#ifdef REGION_USA
static const BinIdentifier NrepInterD_BinIdentifier = {43, "Apl_Hor/Grp_Nrep_PartsD.bin"};
#else
static const BinIdentifier NrepInterD_BinIdentifier = {42, "Apl_Hor/Grp_Nrep_PartsD.bin"};
#endif

static const TaskHandle Tsk_NrepInterD = {"Tsk_NrepInterD", NrepInterD_RunTask, sizeof(NrepInterD)};

static const NrepInterDPart NrepInterD_Parts[NREP_INTERD_PART_COUNT] = {
#ifdef REGION_USA
    {22,  80,  80,   0,   0,  0,  0},
     { 1,  88,  12,   0,   0,  0,  0},
     {16, 124,  12,   0,   0,  0,  0},
    {17, 175,  12,   0,   0,  0,  0},
     {18,  19,  52,   0,   0,  0,  0},
     { 2,  98,  12,   0,  -4, 52,  8},
    { 3, 153,  12,   0,  -4, 40,  8},
     {19, 249,  43,  -3, -12, 40, 12},
     {20, 249, 150,  -3,  -4, 40, 12},
    {21, 249,  86,  -3, -37, 40, 37},
#else
    {1, 88, 12, 0, 0, 0, 0},       {4, 124, 12, 0, 0, 0, 0},       {5, 175, 12, 0, 0, 0, 0},
    {6, 19, 52, 0, 0, 0, 0},       {2, 98, 12, 0, -4, 52, 8},      {3, 153, 12, 0, -4, 40, 8},
    {7, 249, 43, -3, -12, 40, 12}, {8, 249, 150, -3, -4, 40, 12},  {9, 249, 86, -3, -37, 40, 37},
#endif
    { 1,  48,  88, -16, -32, 32, 64},
     { 3, 208,  88, -16, -32, 32, 64},
     { 5, 128, 125, -48, -10, 96, 20},
};

static void NrepInterD_DragScrollThumb(NrepInterD* inter);

void NrepInterD_CreateTask(void) {
    EasyTask_CreateTask(gNoiseReport->pool, &Tsk_NrepInterD, NULL, 0, NULL, 0);
}

static BOOL NrepInterD_HandleScrollDrag(NrepInterD* inter) {
    if (inter->dragging || NoiseReportData_IsPointInRect(gNoiseReport->touch.x, gNoiseReport->touch.y, 245, 49, 40, 94)) {
        if (inter->dragging == FALSE &&
            NoiseReportData_IsPointInRect(gNoiseReport->touch.x, gNoiseReport->touch.y,
                                          inter->sprites[NREP_INTERD_SCROLL_THUMB].posX - 3,
                                          inter->sprites[NREP_INTERD_SCROLL_THUMB].posY - 37, 40, 37))
        {
            inter->grabOffset = gNoiseReport->touch.y - (inter->sprites[NREP_INTERD_SCROLL_THUMB].posY - 19);
            if (inter->grabOffset == 0) {
                inter->grabOffset = 1;
            }
        }
        if (inter->dragging == FALSE && inter->grabOffset == 0) {
            inter->scrollY    = gNoiseReport->touch.y + 18;
            inter->grabOffset = 1;
        }
        NrepInterD_DragScrollThumb(inter);
        inter->dragging = TRUE;
        return TRUE;
    }
    return FALSE;
}

static void NrepInterD_SyncPageAndScroll(NrepInterD* inter, BOOL fromScroll) {
    s16 oldPage = inter->page;

    if (fromScroll) {
        inter->page = (inter->scrollY - 86) * 100 / 57 * 9 / 100;
    } else {
        inter->scrollY = inter->page * 100 / 9 * 57 / 100 + 86;
    }
    inter->cursor += (gNoiseReport->status.page - inter->page) * 8;
    if (inter->page != oldPage) {
        SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_SCROLL);
    }
}

static void NrepInterD_DragScrollThumb(NrepInterD* inter) {
    s32 delta;
    s16 scrollY;
    s32 offset = inter->grabOffset - 19;

    if (inter->grabOffset != 0) {
        delta = gNoiseReport->touch.y - (inter->scrollY + offset);
        if (delta > 1 || delta < -1) {
            if (delta > 3) {
                delta = 3;
            } else if (delta < -3) {
                delta = -3;
            }
            inter->scrollY += delta;
        }
    }
    scrollY = inter->scrollY;
    if (scrollY > 143) {
        scrollY = 143;
    } else if (scrollY < 86) {
        scrollY = 86;
    }
    inter->scrollY = scrollY;
    NrepInterD_SyncPageAndScroll(inter, TRUE);
}

static void NrepInterD_TurnPage(NrepInterD* inter, s32 button) {
    s16 oldPage = inter->page;

    switch (button) {
        case NREP_INTERD_PAGE_UP:
            inter->page = oldPage - 1;
            if (inter->page < 0) {
                inter->page = 0;
            }
            NrepInterD_SyncPageAndScroll(inter, FALSE);
            break;
        case NREP_INTERD_PAGE_DOWN:
            inter->page = oldPage + 1;
            if (inter->page > 9) {
                inter->page = 9;
            }
            NrepInterD_SyncPageAndScroll(inter, FALSE);
            break;
    }
    if (inter->page != oldPage) {
        SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_SCROLL);
    }
}

static void NrepInterD_SelectTab(NrepInterD* inter, s32 button) {
    s16 oldTab = gNoiseReport->status.tab;

    switch (button) {
        case NREP_INTERD_TAB_0_BUTTON:
            gNoiseReportRequest->tab = 0;
            break;
        case NREP_INTERD_TAB_1_BUTTON:
            gNoiseReportRequest->tab = 1;
            break;
    }
    if (oldTab != gNoiseReportRequest->tab) {
        SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_CURSOR);
    }
}

static void NrepInterD_TurnHelpPage(NrepInterD* inter, s32 button) {
    s16 oldValue = gNoiseReportRequest->helpPage;

    switch (button) {
        case NREP_INTERD_HELP_PREV:
            gNoiseReportRequest->helpPage = oldValue - 1;
            if (gNoiseReportRequest->helpPage < 1) {
                gNoiseReportRequest->helpPage = 1;
            }
            NoiseReportData_SetAnimation(&inter->sprites[button], 2);
            break;
        case NREP_INTERD_HELP_NEXT:
            gNoiseReportRequest->helpPage = oldValue + 1;
            if (gNoiseReportRequest->helpPage >= 5) {
                gNoiseReportRequest->helpPage = 5;
#ifndef REGION_USA
                NoiseReportData_SetHelpSeen(TRUE);
#endif
            }
            NoiseReportData_SetAnimation(&inter->sprites[button], 4);
            break;
    }
    if (oldValue != gNoiseReportRequest->helpPage) {
        SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_CURSOR);
    }
}

static s16 NrepInterD_SelectTouchedEntry(NrepInterD* inter) {
    s32 row;
    s32 y;
    s32 col;
    s16 index;
    s32 rowStart;
    s32 x;

    for (row = 0, rowStart = 0, y = 38; row < 3; row++, rowStart += 8, y += 44) {
        for (col = 0, x = 5; col < 8; col++, x += 30) {
            if (NoiseReportData_IsPointInRect(gNoiseReport->touch.x, gNoiseReport->touch.y, x, y, 27, 27)) {
                index = (s16)(col + rowStart) + inter->page * 8;
                NoiseReportData_GetRecord(index);
                if (NoiseReportData_IsUnreported(index) == FALSE) {
                    s16 oldCursor = inter->cursor;

                    inter->cursor = col + row * 8;
                    if (oldCursor != inter->cursor) {
                        SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_CURSOR);
                        inter->selected = inter->cursor + inter->page * 8;
                    }
                    return inter->cursor;
                }
            }
        }
    }
    return -1;
}

static void NrepInterD_HandleButtons(NrepInterD* inter) {
    s16 oldCursor = inter->cursor;
    s16 oldPage   = inter->page;

    if ((gNoiseReport->currButtons & INPUT_ABXY) == 0 && (gNoiseReport->currButtons & INPUT_DPAD) == 0) {
        inter->repeatTimer = 0;
    }
    if ((gNoiseReport->pressedButtons & INPUT_BUTTON_L) || (gNoiseReport->pressedButtons & INPUT_BUTTON_R)) {
        gNoiseReportRequest->tab = (gNoiseReport->status.tab == 0) ? 1 : 0;
        SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_CURSOR);
    } else {
        if (inter->repeatTimer > 0) {
            inter->repeatTimer--;
            return;
        }
        if ((gNoiseReport->pressedButtons & INPUT_ABXY) || (gNoiseReport->pressedButtons & INPUT_DPAD)) {
            inter->repeatTimer = 20;
        } else if ((gNoiseReport->currButtons & INPUT_ABXY) || (gNoiseReport->currButtons & INPUT_DPAD)) {
            inter->repeatTimer = 1;
        }
        if ((gNoiseReport->currButtons & INPUT_BUTTON_UP) || (gNoiseReport->currButtons & INPUT_BUTTON_X)) {
            if (inter->sprites[NREP_INTERD_CURSOR].posY >= 192) {
                inter->cursor = 0;
            } else if (inter->cursor - 8 >= 0) {
                inter->cursor -= 8;
            } else {
                NrepInterD_TurnPage(inter, NREP_INTERD_PAGE_UP);
                if (inter->cursor - 8 >= 0) {
                    inter->cursor -= 8;
                }
            }
            inter->selected = inter->cursor + inter->page * 8;
        } else if ((gNoiseReport->currButtons & INPUT_BUTTON_DOWN) || (gNoiseReport->currButtons & INPUT_BUTTON_B)) {
            if (inter->sprites[NREP_INTERD_CURSOR].posY >= 192) {
                inter->cursor = 0;
            } else if (inter->cursor + 8 < 24) {
                inter->cursor += 8;
            } else {
                NrepInterD_TurnPage(inter, NREP_INTERD_PAGE_DOWN);
                if (inter->cursor + 8 < 24) {
                    inter->cursor += 8;
                }
            }
            inter->selected = inter->cursor + inter->page * 8;
        } else if ((gNoiseReport->currButtons & INPUT_BUTTON_LEFT) || (gNoiseReport->currButtons & INPUT_BUTTON_Y)) {
            if (inter->sprites[NREP_INTERD_CURSOR].posY >= 192) {
                inter->cursor = 0;
            } else {
                inter->cursor--;
                if (inter->cursor < 0) {
                    inter->page--;
                    if (inter->page < 0) {
                        inter->page = 9;
                        NrepInterD_SyncPageAndScroll(inter, FALSE);
                        inter->cursor = 23;
                    } else {
                        NrepInterD_SyncPageAndScroll(inter, FALSE);
                        inter->cursor = 7;
                    }
                }
            }
            inter->selected = inter->cursor + inter->page * 8;
        } else if ((gNoiseReport->currButtons & INPUT_BUTTON_RIGHT) || (gNoiseReport->currButtons & INPUT_BUTTON_A)) {
            if (inter->sprites[NREP_INTERD_CURSOR].posY >= 192) {
                inter->cursor = 0;
            } else {
                inter->cursor++;
                if (inter->cursor >= 24) {
                    inter->page++;
                    if (inter->page > 9) {
                        inter->page = 0;
                        NrepInterD_SyncPageAndScroll(inter, FALSE);
                        inter->cursor = 0;
                    } else {
                        NrepInterD_SyncPageAndScroll(inter, FALSE);
                        inter->cursor = 16;
                    }
                }
            }
            inter->selected = inter->cursor + inter->page * 8;
        }
    }
    if (oldCursor != inter->cursor || oldPage != inter->page) {
        SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_CURSOR);
    }
}

static void NrepInterD_UpdateCursorPos(NrepInterD* inter) {
    s16 selected = gNoiseReport->status.selected;
    s32 col      = selected % 8;
    s32 row      = selected / 8 - gNoiseReport->status.page;

    if (row < 0 || row > 2) {
        row = 5;
    }
    inter->sprites[NREP_INTERD_CURSOR].posX = (s16)(col * 30 + 5) + 14;
    inter->sprites[NREP_INTERD_CURSOR].posY = (s16)(row * 44 + 38) + 14;
}

static s32 NrepInterD_GetTouchedPart(NrepInterD* inter) {
    for (s32 i = 0; i < NREP_INTERD_PART_COUNT; i++) {
        const NrepInterDPart* part = &NrepInterD_Parts[i];

        if (NoiseReportData_IsPointInRect(gNoiseReport->touch.x, gNoiseReport->touch.y, part->x + part->hitX,
                                          part->y + part->hitY, part->hitWidth, part->hitHeight))
        {
            return i;
        }
    }
    return -1;
}

static s32 NrepInterD_Init(NrepInterD* inter, void* args) {
    SpriteAnimation anim;
    s32             i;

    NoiseReportData_InitAnim(&anim, 0, gNoiseReport->dataSlot, &NrepInterD_BinIdentifier, 1, 2, 3, 10);
    anim.unk_22 = 2;
    MI_CpuSet(inter, 0, sizeof(NrepInterD));
    for (i = 0; i < NREP_INTERD_PART_COUNT; i++) {
        if (i != NREP_INTERD_HELP_PREV && i != NREP_INTERD_HELP_NEXT && i != NREP_INTERD_HELP_CLOSE) {
            _Sprite_Load(&inter->sprites[i], &anim);
            NoiseReportData_SetAnimation(&inter->sprites[i], NrepInterD_Parts[i].animIndex);
            inter->sprites[i].posX          = NrepInterD_Parts[i].x;
            inter->sprites[i].posY          = NrepInterD_Parts[i].y;
            inter->sprites[i].unk_0A.unk_10 = 1;
        }
    }
#ifdef REGION_USA
    inter->sprites[NREP_INTERD_TOUCH_MARKER].unk_0A.unk_10 = 0;
#endif
    inter->sprites[NREP_INTERD_CURSOR].unk_0A.unk_10 = 0;
    NoiseReportData_InitAnim(&anim, 0, gNoiseReport->dataSlot, &NrepInterD_BinIdentifier, 7, 8, 9, 10);
    anim.unk_22 = 2;
    for (i = 0; i < NREP_INTERD_PART_COUNT; i++) {
        if (i == NREP_INTERD_HELP_PREV || i == NREP_INTERD_HELP_NEXT || i == NREP_INTERD_HELP_CLOSE) {
            _Sprite_Load(&inter->sprites[i], &anim);
            NoiseReportData_SetAnimation(&inter->sprites[i], NrepInterD_Parts[i].animIndex);
            inter->sprites[i].posX = NrepInterD_Parts[i].x;
            inter->sprites[i].posY = NrepInterD_Parts[i].y;
        }
    }
#ifdef REGION_USA
    inter->cursor             = gSaveData.unk_243A;
    inter->page               = gSaveData.unk_243C;
    gNoiseReportRequest->page = inter->page;
    NrepSeal_CreateTask(&NrepInterD_BinIdentifier);
    inter->selected = inter->cursor + inter->page * 8;
    NrepInterD_UpdateCursorPos(inter);
    inter->scrollY                                = inter->page * 100 / 9 * 57 / 100 + 86;
    inter->sprites[NREP_INTERD_SCROLL_THUMB].posY = inter->scrollY;
    for (i = 0; i < NREP_INTERD_PART_COUNT; i++) {
        Sprite_Update(&inter->sprites[i]);
    }
    inter->touching = FALSE;
#else
    NrepSeal_CreateTask(&NrepInterD_BinIdentifier);
    for (i = 0; i < NREP_INTERD_PART_COUNT; i++) {
        Sprite_Update(&inter->sprites[i]);
    }
    inter->scrollY = inter->sprites[NREP_INTERD_SCROLL_THUMB].posY;
#endif
    return 1;
}

static s32 NrepInterD_Update(NrepInterD* inter) {
    inter->sprites[NREP_INTERD_SCROLL_THUMB].posY = inter->scrollY;
    if (gNoiseReport->status.helpOpen == 0) {
        if (TouchInput_WasTouchReleased()) {
            inter->grabOffset = 0;
            inter->dragging   = FALSE;
        }
        if (gNoiseReport->touchPressed && inter->dragging == FALSE) {
            s32 button = NrepInterD_GetTouchedPart(inter);

            switch (button) {
                case NREP_INTERD_TAB_0_BUTTON:
                case NREP_INTERD_TAB_1_BUTTON:
                    NrepInterD_SelectTab(inter, button);
                    break;
                case NREP_INTERD_PAGE_UP:
                case NREP_INTERD_PAGE_DOWN:
                    NrepInterD_TurnPage(inter, button);
                    break;
#ifdef REGION_USA
                case NREP_INTERD_TOUCH_MARKER:
#endif
                case NREP_INTERD_TAB_FRAME:
                case NREP_INTERD_TAB_0_SELECTED:
                case NREP_INTERD_TAB_1_SELECTED:
                case NREP_INTERD_CURSOR:
                default:
                    NrepInterD_SelectTouchedEntry(inter);
                    break;
            }
        } else if (TouchInput_IsTouchActive()) {
            NrepInterD_HandleScrollDrag(inter);
        } else {
            NrepInterD_HandleButtons(inter);
        }
        NrepInterD_UpdateCursorPos(inter);
    } else if (inter->buttonTimer > 0) {
        inter->buttonTimer--;
        if (inter->buttonTimer <= 0) {
            inter->buttonTimer = 0;
            NoiseReportData_SetAnimation(&inter->sprites[NREP_INTERD_HELP_PREV], 1);
            NoiseReportData_SetAnimation(&inter->sprites[NREP_INTERD_HELP_NEXT], 3);
            NoiseReportData_SetAnimation(&inter->sprites[NREP_INTERD_HELP_CLOSE], 5);
            if (inter->helpPressed) {
                inter->helpPressed            = 0;
                gNoiseReportRequest->helpOpen = 0;
            }
        }
    } else if (gNoiseReport->touchPressed) {
        s32 button = NrepInterD_GetTouchedPart(inter);

        switch (button) {
            case NREP_INTERD_HELP_PREV:
            case NREP_INTERD_HELP_NEXT:
                NrepInterD_TurnHelpPage(inter, button);
                inter->buttonTimer = 12;
                break;
            case NREP_INTERD_HELP_CLOSE:
#ifdef REGION_USA
                inter->helpPressed = 1;
                inter->buttonTimer = 12;
                NoiseReportData_SetAnimation(&inter->sprites[button], 6);
                SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_RETURN);
                Inventory_SetHelpSeen(2);
#else
                // Help can only be closed once every page has been read
                if (NoiseReportData_IsHelpSeen()) {
                    inter->helpPressed = 1;
                    inter->buttonTimer = 12;
                    NoiseReportData_SetAnimation(&inter->sprites[button], 6);
                    SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_RETURN);
                }
#endif
                break;
        }
    }
#ifdef REGION_USA
    if (TouchInput_IsTouchActive() == FALSE) {
        inter->touching = FALSE;
    } else {
        TouchCoord pos;
        TouchCoord coord;

        TouchInput_GetCoord(&coord);
        pos                                           = coord;
        inter->sprites[NREP_INTERD_TOUCH_MARKER].posX = pos.x;
        inter->sprites[NREP_INTERD_TOUCH_MARKER].posY = pos.y;
        inter->touching                               = TRUE;
    }
#endif
    for (s32 i = 0; i < NREP_INTERD_PART_COUNT; i++) {
        Sprite_Update(&inter->sprites[i]);
    }
    gNoiseReportRequest->page     = inter->page;
    gNoiseReportRequest->selected = inter->selected;
    return 1;
}

// Nonmatching: register allocation of the status pointer (JP only)
static s32 NrepInterD_Render(NrepInterD* inter) {
#ifdef REGION_USA
    if (inter->touching == TRUE) {
        Sprite_RenderFrame(&inter->sprites[NREP_INTERD_TOUCH_MARKER]);
    }
#endif
    for (s32 i = NREP_INTERD_TAB_FRAME; i < NREP_INTERD_PART_COUNT; i++) {
        if (gNoiseReport->status.tab == 0 && i == NREP_INTERD_TAB_1_SELECTED) {
            continue;
        }
        if (gNoiseReport->status.tab == 1 && i == NREP_INTERD_TAB_0_SELECTED) {
            continue;
        }
        if (gNoiseReport->status.helpOpen == 0) {
            if (i == NREP_INTERD_HELP_PREV || i == NREP_INTERD_HELP_NEXT || i == NREP_INTERD_HELP_CLOSE) {
                continue;
            }
        } else {
            if (i == NREP_INTERD_TAB_0_SELECTED || i == NREP_INTERD_TAB_1_SELECTED || i == NREP_INTERD_CURSOR) {
                continue;
            }
#ifndef REGION_USA
            if (i == NREP_INTERD_HELP_CLOSE && NoiseReportData_IsHelpSeen() == FALSE) {
                continue;
            }
#endif
            if (i == NREP_INTERD_HELP_PREV && gNoiseReport->status.helpPage <= 1) {
                continue;
            }
            if (i == NREP_INTERD_HELP_NEXT && gNoiseReport->status.helpPage >= 5) {
                continue;
            }
        }
        Sprite_RenderFrame(&inter->sprites[i]);
    }
    return 1;
}

static s32 NrepInterD_Destroy(NrepInterD* inter) {
#ifdef REGION_USA
    gSaveData.unk_243A = inter->cursor;
    gSaveData.unk_243C = inter->page;
#endif
    for (s32 i = 0; i < NREP_INTERD_PART_COUNT; i++) {
        Sprite_Release(&inter->sprites[i]);
    }
    return 1;
}

static s32 NrepInterD_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    NrepInterD* inter = task->data;

    switch (stage) {
        case 0:
            return NrepInterD_Init(inter, args);
        case 1:
            return NrepInterD_Update(inter);
        case 2:
            return NrepInterD_Render(inter);
        case 3:
            return NrepInterD_Destroy(inter);
        default:
            return 0;
    }
}
