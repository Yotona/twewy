#include "Interface/Phone/MenuScena.h"

typedef struct {
    /* 0x00 */ Sprite           sprites[2];
    /* 0x80 */ BOOL             visible[2];
    /* 0x88 */ MenuScenaObject* owner;
} MenuScena_helpCurU; // Size: 0x8C

typedef struct {
    /* 0x0 */ s32              dataType;
    /* 0x4 */ MenuScenaObject* owner;
} MenuScena_helpCurU_Args;

static SpriteFrameInfo* MenuScena_helpCurU_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
static s32              MenuScena_helpCurU_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_MenuScena_helpCurU = {"Tsk_MenuScena_helpCurU", MenuScena_helpCurU_RunTask,
                                                  sizeof(MenuScena_helpCurU)};

static const SpriteAnimation MenuScena_helpCurU_Anim = {
    .bits_0_1          = 1,
    .dataType          = 0,
    .bit_6             = 0,
    .bits_7_9          = 5,
    .bits_10_11        = 0,
    .bits_12_13        = 1,
    .bits_14_15        = 0,
    .unk_02.raw        = 0x0,
    .posX              = 80,
    .posY              = 80,
    .frameInfoCallback = MenuScena_helpCurU_GetFrameInfo,
    .callbackArg       = 0,
    .owner             = NULL,
    .binIden           = &MenuScena_BinIdentifiers[9],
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

static SpriteFrameInfo* MenuScena_helpCurU_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallback(sprite, mode);
}

static void MenuScena_helpCurU_Load(Sprite* sprites, MenuScena_helpCurU_Args* args) {
    SpriteAnimation anim = MenuScena_helpCurU_Anim;

    anim.dataType = args->dataType;

    anim.animIndex = 2;
    anim.posX      = 7;
    anim.posY      = 0x60;
    _Sprite_Load(&sprites[0], &anim);

    anim.animIndex = 3;
    anim.posX      = 0xF9;
    anim.posY      = 0x60;
    _Sprite_Load(&sprites[1], &anim);
}

static s32 MenuScena_helpCurU_Init(TaskPool* pool, Task* task, void* args) {
    MenuScena_helpCurU*      helpCurU     = task->data;
    MenuScena_helpCurU_Args* helpCurUArgs = args;

    helpCurU->owner = helpCurUArgs->owner;
    MenuScena_helpCurU_Load(helpCurU->sprites, helpCurUArgs);
    return 1;
}

static s32 MenuScena_helpCurU_Update(TaskPool* pool, Task* task, void* args) {
    MenuScena_helpCurU* helpCurU = task->data;

    if (helpCurU->owner->helpPage == 0) {
        helpCurU->visible[0] = FALSE;
        helpCurU->visible[1] = TRUE;
    } else if (helpCurU->owner->helpPage == helpCurU->owner->helpPageCount - 1) {
        helpCurU->visible[0] = TRUE;
        helpCurU->visible[1] = FALSE;
    } else {
        helpCurU->visible[0] = TRUE;
        helpCurU->visible[1] = TRUE;
    }

    for (u16 i = 0; i < 2; i++) {
        Sprite_Update(&helpCurU->sprites[i]);
    }
    return 1;
}

static s32 MenuScena_helpCurU_Render(TaskPool* pool, Task* task, void* args) {
    MenuScena_helpCurU* helpCurU = task->data;

    for (u16 i = 0; i < 2; i++) {
        if (helpCurU->visible[i] != 0) {
            Sprite_RenderFrame(&helpCurU->sprites[i]);
        }
    }
    return 1;
}

static s32 MenuScena_helpCurU_Release(TaskPool* pool, Task* task, void* args) {
    MenuScena_helpCurU* helpCurU = task->data;

    for (u16 i = 0; i < 2; i++) {
        Sprite_Release(&helpCurU->sprites[i]);
    }
    return 1;
}

static s32 MenuScena_helpCurU_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = MenuScena_helpCurU_Init,
        .update     = MenuScena_helpCurU_Update,
        .render     = MenuScena_helpCurU_Render,
        .cleanup    = MenuScena_helpCurU_Release,
    };
    return stages.iter[stage](pool, task, args);
}

s32 MenuScena_helpCurU_CreateTask(TaskPool* pool, s32 dataType, MenuScenaObject* owner) {
    MenuScena_helpCurU_Args args;

    args.dataType = dataType;
    args.owner    = owner;

    return EasyTask_CreateTask(pool, &Tsk_MenuScena_helpCurU, NULL, 0, NULL, &args);
}
