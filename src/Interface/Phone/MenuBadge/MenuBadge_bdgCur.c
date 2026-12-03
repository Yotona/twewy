#include "Interface/Phone/MenuBadge.h"

typedef struct {
    /* 0x00 */ Sprite           sprite;
    /* 0x40 */ BOOL             visible;
    /* 0x44 */ MenuBadgeObject* menuBadge;
} MenuBadge_bdgCur; // Size: 0x48

typedef struct {
    /* 0x0 */ s32              dataType;
    /* 0x4 */ MenuBadgeObject* menuBadge;
} MenuBadge_bdgCur_Args;

static SpriteFrameInfo* MenuBadge_bdgCur_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
static s32              MenuBadge_bdgCur_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_MenuBadge_bdgCur = {"Tsk_MenuBadge_bdgCur", MenuBadge_bdgCur_RunTask, sizeof(MenuBadge_bdgCur)};

static const SpriteAnimation MenuBadge_bdgCur_Anim = {
    .bits_0_1          = 0,
    .dataType          = 0,
    .bit_6             = 0,
    .bits_7_9          = 5,
    .bits_10_11        = 0,
    .bits_12_13        = 1,
    .bits_14_15        = 0,
    .unk_02.raw        = 0x800,
    .posX              = 0x50,
    .posY              = 0x50,
    .frameInfoCallback = MenuBadge_bdgCur_GetFrameInfo,
    .callbackArg       = 0,
    .owner             = NULL,
    .binIden           = &MenuBadge_BinIdentifiers[2],
    .unk_18            = 0,
    .packIndex         = 0,
    .unk_1C            = 1,
    .unk_1E            = 0,
    .unk_20            = 0xD,
    .unk_22            = 2,
    .unk_24            = 0,
    .unk_26            = 2,
    .unk_28            = 3,
    .animIndex         = 1,
};

static SpriteFrameInfo* MenuBadge_bdgCur_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallbackSorted(sprite, mode, 0x3C0000);
}

static void MenuBadge_bdgCur_Load(MenuBadge_bdgCur* bdgCur, Sprite* sprite, MenuBadge_bdgCur_Args* args) {
    SpriteAnimation anim = MenuBadge_bdgCur_Anim;

    bdgCur->visible = TRUE;

    anim.dataType  = args->dataType;
    anim.animIndex = 46;
    anim.posX      = MenuBadge_SlotPositions[0].x;
    anim.posY      = MenuBadge_SlotPositions[0].y;

    _Sprite_Load(sprite, &anim);
}

static s32 MenuBadge_bdgCur_Init(TaskPool* pool, Task* task, void* args) {
    MenuBadge_bdgCur*      bdgCur   = task->data;
    MenuBadge_bdgCur_Args* initArgs = args;

    bdgCur->menuBadge = initArgs->menuBadge;
    MenuBadge_bdgCur_Load(bdgCur, &bdgCur->sprite, initArgs);
    return 1;
}

// Nonmatching
static s32 MenuBadge_bdgCur_Update(TaskPool* pool, Task* task, void* args) {
    MenuBadge_bdgCur* bdgCur    = task->data;
    MenuBadgeObject*  menuBadge = bdgCur->menuBadge;

    if (menuBadge->flags & MENUBADGE_FLAG_DRAGGING) {
        bdgCur->visible = FALSE;
    } else {
        u16 cursorPos = menuBadge->cursorListIndex;

        if (cursorPos == 0xFFFF) {
            bdgCur->sprite.posX = MenuBadge_SlotPositions[menuBadge->cursorSlot].x;
            bdgCur->sprite.posY = MenuBadge_SlotPositions[menuBadge->cursorSlot].y;
            bdgCur->visible     = TRUE;
        } else if (cursorPos >= menuBadge->listTop && cursorPos < menuBadge->listTop + 24) {
            s32 slot = (u16)(cursorPos - menuBadge->listTop) + 6;

            bdgCur->sprite.posX = MenuBadge_SlotPositions[slot].x;
            bdgCur->sprite.posY = MenuBadge_SlotPositions[slot].y;
            bdgCur->visible     = TRUE;
        } else {
            bdgCur->visible = FALSE;
        }
    }

    if (menuBadge->windowMessage != 0) {
        bdgCur->visible = FALSE;
    }

    Sprite_Update(&bdgCur->sprite);
    return 1;
}

static s32 MenuBadge_bdgCur_Render(TaskPool* pool, Task* task, void* args) {
    MenuBadge_bdgCur* bdgCur = task->data;

    if (bdgCur->visible) {
        Sprite_RenderFrame(&bdgCur->sprite);
    }
    return 1;
}

static s32 MenuBadge_bdgCur_Release(TaskPool* pool, Task* task, void* args) {
    MenuBadge_bdgCur* bdgCur = task->data;

    Sprite_Release(&bdgCur->sprite);
    return 1;
}

static s32 MenuBadge_bdgCur_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = MenuBadge_bdgCur_Init,
        .update     = MenuBadge_bdgCur_Update,
        .render     = MenuBadge_bdgCur_Render,
        .cleanup    = MenuBadge_bdgCur_Release,
    };
    return stages.iter[stage](pool, task, args);
}

s32 MenuBadge_bdgCur_CreateTask(TaskPool* pool, s32 dataType, MenuBadgeObject* owner) {
    MenuBadge_bdgCur_Args args;

    args.dataType  = dataType;
    args.menuBadge = owner;

    return EasyTask_CreateTask(pool, &Tsk_MenuBadge_bdgCur, NULL, 0, NULL, &args);
}
