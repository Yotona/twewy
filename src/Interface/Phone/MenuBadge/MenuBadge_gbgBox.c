#include "Engine/IO/TouchInput.h"
#include "Engine/Sound/SndMgr.h"
#include "Interface/Phone/MenuBadge.h"

typedef struct {
    /* 0x00 */ Sprite           sprite;
    /* 0x40 */ BOOL             visible;
    /* 0x44 */ MenuBadgeObject* menuBadge;
} MenuBadge_gbgBox; // Size: 0x48

typedef struct {
    /* 0x0 */ s32              dataType;
    /* 0x4 */ MenuBadgeObject* menuBadge;
} MenuBadge_gbgBox_Args;

static SpriteFrameInfo* MenuBadge_gbgBox_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
static s32              MenuBadge_gbgBox_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_MenuBadge_gbgBox = {"Tsk_MenuBadge_gbgBox", MenuBadge_gbgBox_RunTask, sizeof(MenuBadge_gbgBox)};

static const SpriteAnimation data_ov043_020c89b0 = {
    .bits_0_1          = 0,
    .dataType          = 0,
    .bit_6             = 0,
    .bits_7_9          = 5,
    .bits_10_11        = 0,
    .bits_12_13        = 1,
    .bits_14_15        = 0,
    .unk_02.raw        = 0xC00,
    .posX              = 0xF1,
    .posY              = 0x1D,
    .frameInfoCallback = MenuBadge_gbgBox_GetFrameInfo,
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

static SpriteFrameInfo* MenuBadge_gbgBox_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallback(sprite, mode);
}

static void MenuBadge_gbgBox_Load(Sprite* sprite, MenuBadge_gbgBox_Args* args) {
    SpriteAnimation anim = data_ov043_020c89b0;

    anim.dataType  = args->dataType;
    anim.animIndex = 33;

    _Sprite_Load(sprite, &anim);
}

static s32 MenuBadge_gbgBox_Init(TaskPool* pool, Task* task, void* args) {
    MenuBadge_gbgBox*      gbgBox     = task->data;
    MenuBadge_gbgBox_Args* gbgBoxArgs = args;

    MenuBadge_gbgBox_Load(&gbgBox->sprite, gbgBoxArgs);
    gbgBox->menuBadge = gbgBoxArgs->menuBadge;

    if (gbgBox->menuBadge->flags & MENUBADGE_FLAG_QUICK_SELL) {
        gbgBox->visible = TRUE;
    } else {
        gbgBox->visible = FALSE;
    }
    return 1;
}

static s32 MenuBadge_gbgBox_Update(TaskPool* pool, Task* task, void* args) {
    MenuBadge_gbgBox* gbgBox    = task->data;
    MenuBadgeObject*  menuBadge = gbgBox->menuBadge;
    TouchCoord        coord;

    if (menuBadge->windowMessage != 0) {
        return 1;
    }

    if (TouchInput_WasTouchPressed() != 0) {
        TouchInput_GetCoord(&coord);
        if (MenuBadge_IsPointOnSellBox(coord.x, coord.y) == 1) {
            SndMgr_StartPlayingSE(0x11A);
            if (menuBadge->flags & MENUBADGE_FLAG_QUICK_SELL) {
                gbgBox->visible = FALSE;
                menuBadge->flags &= ~MENUBADGE_FLAG_QUICK_SELL;
            } else {
                gbgBox->visible = TRUE;
                menuBadge->flags |= MENUBADGE_FLAG_QUICK_SELL;
            }
        }
    }

    Sprite_Update(&gbgBox->sprite);
    return 1;
}

static s32 MenuBadge_gbgBox_Render(TaskPool* pool, Task* task, void* args) {
    MenuBadge_gbgBox* gbgBox = task->data;

    if (gbgBox->visible != 0) {
        Sprite_RenderFrame(&gbgBox->sprite);
    }
    return 1;
}

static s32 MenuBadge_gbgBox_Release(TaskPool* pool, Task* task, void* args) {
    MenuBadge_gbgBox* gbgBox = task->data;

    Sprite_Release(&gbgBox->sprite);
    return 1;
}

static s32 MenuBadge_gbgBox_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = MenuBadge_gbgBox_Init,
        .update     = MenuBadge_gbgBox_Update,
        .render     = MenuBadge_gbgBox_Render,
        .cleanup    = MenuBadge_gbgBox_Release,
    };
    return stages.iter[stage](pool, task, args);
}

s32 MenuBadge_gbgBox_CreateTask(TaskPool* pool, s32 dataType, MenuBadgeObject* menuBadge) {
    MenuBadge_gbgBox_Args args;

    args.dataType  = dataType;
    args.menuBadge = menuBadge;

    return EasyTask_CreateTask(pool, &Tsk_MenuBadge_gbgBox, NULL, 0, NULL, &args);
}
