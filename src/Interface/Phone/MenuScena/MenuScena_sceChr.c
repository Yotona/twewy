#include "Interface/Phone/MenuScena.h"

typedef struct {
    /* 0x00 */ Sprite sprite;
    /* 0x40 */ BOOL   visible;
    /* 0x44 */ s32    unk_44;
} MenuScena_sceChr; // Size: 0x48

typedef struct {
    /* 0x0 */ s32              dataType;
    /* 0x4 */ u16              index;
    /* 0x6 */ u16              week;
    /* 0x8 */ MenuScenaObject* owner;
} MenuScena_sceChr_Args;

static SpriteFrameInfo* MenuScena_sceChr_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
static s32              MenuScena_sceChr_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_MenuScena_sceChr = {"Tsk_MenuScena_sceChr", MenuScena_sceChr_RunTask, sizeof(MenuScena_sceChr)};

static const SpriteAnimation MenuScena_sceChr_Anim = {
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
    .frameInfoCallback = MenuScena_sceChr_GetFrameInfo,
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
static SpriteFrameInfo* MenuScena_sceChr_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallbackSorted(sprite, mode, 0x384000);
}

static void MenuScena_sceChr_Load(MenuScena_sceChr* sceChr, Sprite* sprite, MenuScena_sceChr_Args* args) {
    SpriteAnimation anim = MenuScena_sceChr_Anim;

    anim.dataType  = args->dataType;
    anim.animIndex = args->week + 6;
    anim.posX      = MenuScena_ChapterPositions[args->index].x + 9;
    anim.posY      = MenuScena_ChapterPositions[args->index].y + 14;
    anim.bits_7_9  = 6;
    _Sprite_Load(sprite, &anim);
    sceChr->visible = TRUE;
}

static s32 MenuScena_sceChr_Init(TaskPool* pool, Task* task, void* args) {
    MenuScena_sceChr* sceChr = task->data;

    MenuScena_sceChr_Load(sceChr, &sceChr->sprite, args);
    return 1;
}

static s32 MenuScena_sceChr_Update(TaskPool* pool, Task* task, void* args) {
    MenuScena_sceChr* sceChr = task->data;

    Sprite_Update(&sceChr->sprite);
    return 1;
}

static s32 MenuScena_sceChr_Render(TaskPool* pool, Task* task, void* args) {
    MenuScena_sceChr* sceChr = task->data;

    if (sceChr->visible) {
        Sprite_RenderFrame(&sceChr->sprite);
    }
    return 1;
}

static s32 MenuScena_sceChr_Release(TaskPool* pool, Task* task, void* args) {
    MenuScena_sceChr* sceChr = task->data;

    Sprite_Release(&sceChr->sprite);
    return 1;
}

static s32 MenuScena_sceChr_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = MenuScena_sceChr_Init,
        .update     = MenuScena_sceChr_Update,
        .render     = MenuScena_sceChr_Render,
        .cleanup    = MenuScena_sceChr_Release,
    };
    return stages.iter[stage](pool, task, args);
}

s32 MenuScena_sceChr_CreateTask(TaskPool* pool, s32 dataType, u16 index, MenuScenaObject* menuScena) {
    MenuScena_sceChr_Args args;

    args.index    = index;
    args.dataType = dataType;
    args.week     = menuScena->chapters[index].week;
    args.owner    = menuScena;

    return EasyTask_CreateTask(pool, &Tsk_MenuScena_sceChr, NULL, 0, NULL, &args);
}
