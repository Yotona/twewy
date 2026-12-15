#include "Interface/Phone/MenuScena.h"

typedef struct {
    /* 0x000 */ Sprite           sprites[4];
    /* 0x100 */ BOOL             visible[4];
    /* 0x110 */ MenuScenaObject* owner;
} MenuScena_sceStar; // Size: 0x114

typedef struct {
    /* 0x0 */ s32              dataType;
    /* 0x4 */ u16              index;
    /* 0x6 */ u16              starFlags;
    /* 0x8 */ u16              starCount;
    /* 0xC */ MenuScenaObject* owner;
} MenuScena_sceStar_Args;

static SpriteFrameInfo* MenuScena_sceStar_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
static s32              MenuScena_sceStar_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_MenuScena_sceStar = {"Tsk_MenuScena_sceStar", MenuScena_sceStar_RunTask,
                                                 sizeof(MenuScena_sceStar)};

static const SpriteAnimation MenuScena_sceStar_Anim = {
    .bits_0_1          = 2,
    .dataType          = 0,
    .bit_6             = 0,
    .bits_7_9          = 5,
    .bits_10_11        = 0,
    .bits_12_13        = 1,
    .bits_14_15        = 0,
    .unk_02.raw        = 0x0,
    .posX              = 80,
    .posY              = 80,
    .frameInfoCallback = MenuScena_sceStar_GetFrameInfo,
    .callbackArg       = 0,
    .owner             = NULL,
    .binIden           = &MenuScena_BinIdentifiers[4],
    .unk_18            = 0,
    .packIndex         = 0,
    .unk_1C            = 1,
    .unk_1E            = 0,
    .unk_20            = 4,
    .unk_22            = 5,
    .unk_24            = 0,
    .unk_26            = 2,
    .unk_28            = 3,
    .animIndex         = 1,
};
static SpriteFrameInfo* MenuScena_sceStar_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallbackSorted(sprite, mode, 0x38E000);
}

static void MenuScena_sceStar_Load(MenuScena_sceStar* sceStar, Sprite* sprites, MenuScena_sceStar_Args* args) {
    SpriteAnimation anim = MenuScena_sceStar_Anim;
    u16             frames[4];
    s16             i;

    anim.dataType = args->dataType;
    anim.bits_7_9 = 6;
    for (i = 0; i < 4; i++) {
        frames[i] = args->index / 7 + 1;
    }
    for (i = 0; i < args->starCount; i++) {
        if (args->starFlags & (1 << i)) {
            frames[i] = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        if (i >= args->starCount) {
            sceStar->visible[i] = FALSE;
            anim.animIndex      = frames[i] + 2;
        } else {
            sceStar->visible[i] = TRUE;
            anim.animIndex      = frames[i] + 2;
        }
        anim.posX = MenuScena_ChapterPositions[args->index].x + (i * 12 + 25);
        anim.posY = MenuScena_ChapterPositions[args->index].y + 14;
        _Sprite_Load(&sprites[i], &anim);
    }
}

static s32 MenuScena_sceStar_Init(TaskPool* pool, Task* task, void* args) {
    MenuScena_sceStar*      sceStar  = task->data;
    MenuScena_sceStar_Args* initArgs = args;

    MenuScena_sceStar_Load(sceStar, sceStar->sprites, initArgs);
    sceStar->owner = initArgs->owner;
    return 1;
}

static s32 MenuScena_sceStar_Update(TaskPool* pool, Task* task, void* args) {
    MenuScena_sceStar* sceStar = task->data;

    for (s16 i = 0; i < 4; i++) {
        Sprite_Update(&sceStar->sprites[i]);
    }
    return 1;
}

static s32 MenuScena_sceStar_Render(TaskPool* pool, Task* task, void* args) {
    MenuScena_sceStar* sceStar = task->data;

    for (s16 i = 0; i < 4; i++) {
        if (sceStar->visible[i]) {
            Sprite_RenderFrame(&sceStar->sprites[i]);
        }
    }
    return 1;
}

static s32 MenuScena_sceStar_Release(TaskPool* pool, Task* task, void* args) {
    MenuScena_sceStar* sceStar = task->data;

    for (s16 i = 0; i < 4; i++) {
        Sprite_Release(&sceStar->sprites[i]);
    }
    return 1;
}

static s32 MenuScena_sceStar_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = MenuScena_sceStar_Init,
        .update     = MenuScena_sceStar_Update,
        .render     = MenuScena_sceStar_Render,
        .cleanup    = MenuScena_sceStar_Release,
    };
    return stages.iter[stage](pool, task, args);
}

s32 MenuScena_sceStar_CreateTask(TaskPool* pool, s32 dataType, u16 index, MenuScenaObject* menuScena) {
    MenuScena_sceStar_Args args;

    args.index     = index;
    args.dataType  = dataType;
    args.starFlags = menuScena->chapters[index].starFlags;
    args.starCount = menuScena->chapters[index].starCount;
    args.owner     = menuScena;

    return EasyTask_CreateTask(pool, &Tsk_MenuScena_sceStar, NULL, 0, NULL, &args);
}
