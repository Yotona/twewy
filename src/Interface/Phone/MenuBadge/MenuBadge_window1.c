#include "Interface/Phone/MenuBadge.h"

typedef struct {
    /* 0x000 */ Sprite           sprites[5];
    /* 0x140 */ BOOL             visible[5];
    /* 0x154 */ MenuBadgeObject* menuBadge;
} MenuBadge_window1; // Size: 0x158

typedef struct {
    /* 0x0 */ s32              dataType;
    /* 0x4 */ MenuBadgeObject* menuBadge;
} MenuBadge_window1_Args;

static SpriteFrameInfo* MenuBadge_window1_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
static s32              MenuBadge_window1_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_MenuBadge_window1 = {"Tsk_MenuBadge_window1", MenuBadge_window1_RunTask,
                                                 sizeof(MenuBadge_window1)};

static const SpriteAnimation MenuBadge_window1_Anim = {
    .bits_0_1          = 0,
    .dataType          = 0,
    .bit_6             = 0,
    .bits_7_9          = 5,
    .bits_10_11        = 0,
    .bits_12_13        = 1,
    .bits_14_15        = 0,
    .unk_02.raw        = 0x400,
    .posX              = 0x50,
    .posY              = 0x50,
    .frameInfoCallback = MenuBadge_window1_GetFrameInfo,
    .callbackArg       = 0,
    .owner             = NULL,
    .binIden           = &MenuBadge_BinIdentifiers[2],
    .unk_18            = 0,
    .packIndex         = 0,
    .unk_1C            = 7,
    .unk_1E            = 0,
    .unk_20            = 0xD,
    .unk_22            = 2,
    .unk_24            = 0,
    .unk_26            = 8,
    .unk_28            = 9,
    .animIndex         = 1,
};

static SpriteFrameInfo* MenuBadge_window1_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallback(sprite, mode);
}

static void MenuBadge_window1_Load(MenuBadge_window1* window1, Sprite* sprites, MenuBadge_window1_Args* args) {
    SpriteAnimation anim = MenuBadge_window1_Anim;

    anim.dataType = args->dataType;

    for (u16 i = 0; i < 5; i++) {
        window1->visible[i] = TRUE;
    }

    anim.animIndex = 1;
    anim.posX      = 0x3A;
    anim.posY      = 0x46;
    _Sprite_Load(&sprites[0], &anim);

    anim.animIndex = 3;
    anim.posX      = 0x3A;
    anim.posY      = 0x5D;
    _Sprite_Load(&sprites[1], &anim);

    anim.animIndex = 5;
    anim.posX      = 0x3A;
    anim.posY      = 0x7A;
    _Sprite_Load(&sprites[2], &anim);

    anim.animIndex = 0xD;
    anim.posX      = 0xD0;
    anim.posY      = 0x8D;
    _Sprite_Load(&sprites[3], &anim);

    anim.animIndex = 0xF;
    anim.posX      = 0x80;
    anim.posY      = 0x60;
    _Sprite_Load(&sprites[4], &anim);
}

static s16 func_ov043_020963ec(MenuBadgeObject* owner, u16 index, s32 sel) {
    if (index == 3) {
        return sel + 0xD;
    }
    return (owner->autoArrangeBy[index] * 6) + (sel + 1) + (index * 2);
}

static s32 MenuBadge_window1_Init(TaskPool* pool, Task* task, void* args) {
    MenuBadge_window1*      window1  = task->data;
    MenuBadge_window1_Args* initArgs = args;

    window1->menuBadge = initArgs->menuBadge;
    MenuBadge_window1_Load(window1, window1->sprites, initArgs);
    return 1;
}

// Nonmatching: regswap
static s32 MenuBadge_window1_Update(TaskPool* pool, Task* task, void* args) {
    MenuBadge_window1* window1 = task->data;
    MenuBadgeObject*   owner   = window1->menuBadge;

    for (u16 i = 0; i < 4; i++) {
        if (owner->arrangeButtonPressed[i] == 1) {
            MenuBadge_SetSpriteFrameFromPack(&window1->sprites[i], func_ov043_020963ec(owner, i, 1), 9, 8);
            if (owner->pressTimer == 0) {
                owner->arrangeButtonPressed[i] = 0;
            } else {
                owner->pressTimer -= 1;
            }
        } else {
            MenuBadge_SetSpriteFrameFromPack(&window1->sprites[i], func_ov043_020963ec(owner, i, 0), 9, 8);
        }
    }

    for (u16 i = 0; i < 5; i++) {
        Sprite_Update(&window1->sprites[i]);
    }
    return 1;
}

static s32 MenuBadge_window1_Render(TaskPool* pool, Task* task, void* args) {
    MenuBadge_window1* window1 = task->data;

    for (u16 i = 0; i < 5; i++) {
        if (window1->visible[i]) {
            Sprite_RenderFrame(&window1->sprites[i]);
        }
    }
    return 1;
}

static s32 MenuBadge_window1_Release(TaskPool* pool, Task* task, void* args) {
    MenuBadge_window1* window1 = task->data;

    for (u16 i = 0; i < 5; i++) {
        Sprite_Release(&window1->sprites[i]);
    }
    return 1;
}

static s32 MenuBadge_window1_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = MenuBadge_window1_Init,
        .update     = MenuBadge_window1_Update,
        .render     = MenuBadge_window1_Render,
        .cleanup    = MenuBadge_window1_Release,
    };
    return stages.iter[stage](pool, task, args);
}

s32 MenuBadge_window1_CreateTask(TaskPool* pool, s32 dataType, MenuBadgeObject* owner) {
    MenuBadge_window1_Args args;

    args.dataType  = dataType;
    args.menuBadge = owner;

    return EasyTask_CreateTask(pool, &Tsk_MenuBadge_window1, NULL, 0, NULL, &args);
}
