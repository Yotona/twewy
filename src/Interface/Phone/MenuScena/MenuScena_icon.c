#include "Interface/Phone/MenuScena.h"

typedef struct {
    /* 0x00 */ Sprite           sprites[2];
    /* 0x80 */ s32              unk_80;
    /* 0x84 */ MenuScenaObject* owner;
} MenuScena_icon; // Size: 0x88

typedef struct {
    /* 0x0 */ s32              dataType;
    /* 0x4 */ MenuScenaObject* owner;
} MenuScena_icon_Args;

static SpriteFrameInfo* MenuScena_icon_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
static s32              MenuScena_icon_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

#ifndef REGION_USA
u16 MenuScena_HideIcons;
#endif

static const TaskHandle Tsk_MenuScena_icon = {"Tsk_MenuScena_icon", MenuScena_icon_RunTask, sizeof(MenuScena_icon)};

static const SpriteAnimation MenuScena_icon_Anim = {
    .bits_0_1          = 0,
    .dataType          = 0,
    .bit_6             = 0,
    .bits_7_9          = 5,
    .bits_10_11        = 0,
    .bits_12_13        = 1,
    .bits_14_15        = 0,
    .unk_02.raw        = 0x400,
    .posX              = 0,
    .posY              = 0,
    .frameInfoCallback = MenuScena_icon_GetFrameInfo,
    .callbackArg       = 0,
    .owner             = NULL,
    .binIden           = &MenuScena_BinIdentifiers[10],
    .unk_18            = 0,
    .packIndex         = 0,
    .unk_1C            = 1,
    .unk_1E            = 0,
    .unk_20            = 4,
    .unk_22            = 1,
    .unk_24            = 0,
    .unk_26            = 2,
    .unk_28            = 3,
    .animIndex         = 1,
};
static SpriteFrameInfo* MenuScena_icon_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallback(sprite, mode);
}

static void MenuScena_icon_Load(Sprite* sprites, MenuScena_icon_Args* args) {
    SpriteAnimation anim = MenuScena_icon_Anim;

    anim.dataType = args->dataType;

    anim.animIndex = 3;
    anim.posX      = 218;
    anim.posY      = 12;
    _Sprite_Load(&sprites[0], &anim);

    anim.animIndex = 5;
    anim.posX      = 243;
    anim.posY      = 12;
    _Sprite_Load(&sprites[1], &anim);
}

static s32 MenuScena_icon_Init(TaskPool* pool, Task* task, void* args) {
    MenuScena_icon*      icon     = task->data;
    MenuScena_icon_Args* initArgs = args;

    MenuScena_icon_Load(icon->sprites, initArgs);
    icon->owner = initArgs->owner;
    return 1;
}

static s32 MenuScena_icon_Update(TaskPool* pool, Task* task, void* args) {
    MenuScena_icon*  icon      = task->data;
    MenuScenaObject* menuScena = icon->owner;
    s32              i;

    for (i = 0; i < 2; i++) {
        if (menuScena->iconPressed[i] == 1) {
            MenuScena_SetSpriteFrame(&icon->sprites[i], i * 2 + 4);
            if (menuScena->pressTimer != 0) {
                menuScena->pressTimer--;
            } else {
                menuScena->iconPressed[i] = 0;
            }
        } else {
            MenuScena_SetSpriteFrame(&icon->sprites[i], i * 2 + 3);
        }
    }

    for (i = 0; i < 2; i++) {
        Sprite_Update(&icon->sprites[i]);
    }
    return 1;
}

static s32 MenuScena_icon_Render(TaskPool* pool, Task* task, void* args) {
    MenuScena_icon* icon = task->data;

#ifndef REGION_USA
    if (MenuScena_HideIcons == TRUE) {
        return 1;
    }
#endif
    for (s32 i = 0; i < 2; i++) {
        Sprite_RenderFrame(&icon->sprites[i]);
    }
    return 1;
}

static s32 MenuScena_icon_Release(TaskPool* pool, Task* task, void* args) {
    MenuScena_icon* icon = task->data;

    for (s32 i = 0; i < 2; i++) {
        Sprite_Release(&icon->sprites[i]);
    }
    return 1;
}

static s32 MenuScena_icon_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = MenuScena_icon_Init,
        .update     = MenuScena_icon_Update,
        .render     = MenuScena_icon_Render,
        .cleanup    = MenuScena_icon_Release,
    };
    return stages.iter[stage](pool, task, args);
}

s32 MenuScena_icon_CreateTask(TaskPool* pool, s32 dataType, MenuScenaObject* menuScena) {
    MenuScena_icon_Args args;

    args.dataType = dataType;
    args.owner    = menuScena;

    return EasyTask_CreateTask(pool, &Tsk_MenuScena_icon, NULL, 0, NULL, &args);
}
