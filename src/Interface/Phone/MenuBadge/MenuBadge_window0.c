#include "Interface/Phone/MenuBadge.h"

typedef struct {
    /* 0x000 */ Sprite           sprites[5];
    /* 0x140 */ BOOL             visible[5];
    /* 0x154 */ MenuBadgeObject* menuBadge;
} MenuBadge_window0; // Size: 0x158

typedef struct {
    /* 0x0 */ s32              dataType;
    /* 0x4 */ MenuBadgeObject* menuBadge;
} MenuBadge_window0_Args;

static SpriteFrameInfo* MenuBadge_window0_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
static s32              MenuBadge_window0_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_MenuBadge_window0 = {"Tsk_MenuBadge_window0", MenuBadge_window0_RunTask,
                                                 sizeof(MenuBadge_window0)};

static const SpriteAnimation MenuBadge_window0_Anim = {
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
    .frameInfoCallback = MenuBadge_window0_GetFrameInfo,
    .callbackArg       = 0,
    .owner             = NULL,
    .binIden           = &MenuBadge_BinIdentifiers[2],
    .unk_18            = 0,
    .packIndex         = 0,
    .unk_1C            = 0xA,
    .unk_1E            = 0,
    .unk_20            = 0xD,
    .unk_22            = 2,
    .unk_24            = 0,
    .unk_26            = 0xB,
    .unk_28            = 0xC,
    .animIndex         = 1,
};

static SpriteFrameInfo* MenuBadge_window0_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallback(sprite, mode);
}

static void MenuBadge_window0_Load(MenuBadge_window0* window0, Sprite* sprites, MenuBadge_window0_Args* args) {
    MenuBadgeObject* owner = window0->menuBadge;
    SpriteAnimation  anim  = MenuBadge_window0_Anim;
    u16              i;

    anim.dataType = args->dataType;

    for (i = 0; i < 5; i++) {
        window0->visible[i] = TRUE;
    }

    anim.animIndex = 5;
    anim.posX      = 0x4B;
    anim.posY      = 0x75;
    _Sprite_Load(&sprites[0], &anim);

    anim.animIndex = 7;
    anim.posX      = 0xB4;
    anim.posY      = 0x75;
    _Sprite_Load(&sprites[1], &anim);

    anim.animIndex = 1;
    anim.posX      = 0xE0;
    anim.posY      = 0x49;
    _Sprite_Load(&sprites[2], &anim);

    anim.animIndex = 3;
    anim.posX      = 0xE0;
    anim.posY      = 0x5C;
    _Sprite_Load(&sprites[3], &anim);

    anim.animIndex = 9;
    anim.posX      = 0x80;
    anim.posY      = 0x60;
    _Sprite_Load(&sprites[4], &anim);

    if (MenuBadge_IsSlotMastered(owner, owner->dragSrc) == 0) {
        window0->visible[2] = FALSE;
        window0->visible[3] = FALSE;
    }
}

static s32 MenuBadge_window0_Init(TaskPool* pool, Task* task, void* args) {
    MenuBadge_window0*      window0  = task->data;
    MenuBadge_window0_Args* initArgs = args;

    window0->menuBadge = initArgs->menuBadge;
    MenuBadge_window0_Load(window0, window0->sprites, initArgs);
    return 1;
}

// Nonmatching: regswap
static s32 MenuBadge_window0_Update(TaskPool* pool, Task* task, void* args) {
    MenuBadge_window0* window0 = task->data;
    MenuBadgeObject*   owner   = window0->menuBadge;

    for (u16 i = 0; i < 2; i++) {
        if (owner->sellButtonPressed[i] == 1) {
            MenuBadge_SetSpriteFrameFromPack(&window0->sprites[i], i * 2 + 6, 0xC, 0xB);
            if (owner->pressTimer == 0) {
                owner->sellButtonPressed[i] = 0;
            } else {
                owner->pressTimer--;
            }
        } else {
            MenuBadge_SetSpriteFrameFromPack(&window0->sprites[i], i * 2 + 5, 0xC, 0xB);
        }
    }

    for (u16 i = 0; i < 2; i++) {
        if (owner->sellArrowPressed[i] == 1) {
            MenuBadge_SetSpriteFrameFromPack(&window0->sprites[i + 2], i * 2 + 2, 0xC, 0xB);
            if (owner->pressTimer == 0) {
                owner->sellArrowPressed[i] = 0;
            } else {
                owner->pressTimer--;
            }
        } else {
            MenuBadge_SetSpriteFrameFromPack(&window0->sprites[i + 2], i * 2 + 1, 0xC, 0xB);
        }
    }

    for (u16 i = 0; i < 5; i++) {
        Sprite_Update(&window0->sprites[i]);
    }
    return 1;
}

static s32 MenuBadge_window0_Render(TaskPool* pool, Task* task, void* args) {
    MenuBadge_window0* window0 = task->data;

    for (u16 i = 0; i < 5; i++) {
        if (window0->visible[i]) {
            Sprite_RenderFrame(&window0->sprites[i]);
        }
    }
    return 1;
}

static s32 MenuBadge_window0_Release(TaskPool* pool, Task* task, void* args) {
    MenuBadge_window0* window0 = task->data;

    window0->menuBadge->pressTimer = 0;
    for (u16 i = 0; i < 5; i++) {
        Sprite_Release(&window0->sprites[i]);
    }
    return 1;
}

static s32 MenuBadge_window0_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = MenuBadge_window0_Init,
        .update     = MenuBadge_window0_Update,
        .render     = MenuBadge_window0_Render,
        .cleanup    = MenuBadge_window0_Release,
    };
    return stages.iter[stage](pool, task, args);
}

s32 MenuBadge_window0_CreateTask(TaskPool* pool, s32 dataType, MenuBadgeObject* owner) {
    MenuBadge_window0_Args args;

    args.dataType  = dataType;
    args.menuBadge = owner;

    return EasyTask_CreateTask(pool, &Tsk_MenuBadge_window0, NULL, 0, NULL, &args);
}
