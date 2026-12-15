#include "Interface/Phone/MenuScena.h"

typedef struct {
    /* 0x00 */ Sprite           sprite;
    /* 0x40 */ BOOL             visible;
    /* 0x44 */ MenuScenaObject* owner;
} MenuScena_cur; // Size: 0x48

typedef struct {
    /* 0x0 */ s32              dataType;
    /* 0x4 */ MenuScenaObject* owner;
} MenuScena_cur_Args;

static SpriteFrameInfo* MenuScena_cur_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
static s32              MenuScena_cur_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_MenuScena_cur = {"Tsk_MenuScena_cur", MenuScena_cur_RunTask, sizeof(MenuScena_cur)};

static const SpriteAnimation MenuScena_cur_Anim = {
    .bits_0_1          = 0,
    .dataType          = 0,
    .bit_6             = 0,
    .bits_7_9          = 5,
    .bits_10_11        = 0,
    .bits_12_13        = 1,
    .bits_14_15        = 0,
    .unk_02.raw        = 0x400,
    .posX              = 80,
    .posY              = 80,
    .frameInfoCallback = MenuScena_cur_GetFrameInfo,
    .callbackArg       = 0,
    .owner             = NULL,
    .binIden           = &MenuScena_BinIdentifiers[3],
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

static SpriteFrameInfo* MenuScena_cur_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallback(sprite, mode);
}

static void MenuScena_cur_Load(Sprite* sprite, MenuScena_cur_Args* args) {
    SpriteAnimation anim = MenuScena_cur_Anim;

    anim.dataType  = args->dataType;
    anim.animIndex = 11;
    anim.posX      = MenuScena_ChapterPositions[0].x + 40;
    anim.posY      = MenuScena_ChapterPositions[0].y + 11;
    _Sprite_Load(sprite, &anim);
}

static s32 MenuScena_cur_Init(TaskPool* pool, Task* task, void* args) {
    MenuScena_cur*      cur      = task->data;
    MenuScena_cur_Args* initArgs = args;

    cur->owner   = initArgs->owner;
    cur->visible = TRUE;
    MenuScena_cur_Load(&cur->sprite, initArgs);
    return 1;
}

static s32 MenuScena_cur_Update(TaskPool* pool, Task* task, void* args) {
    MenuScena_cur*   cur   = task->data;
    MenuScenaObject* owner = cur->owner;

    if (owner->helpMode != MENUSCENA_HELP_NONE) {
        cur->visible = FALSE;
    } else {
        cur->visible = TRUE;
    }
    cur->sprite.posX = MenuScena_ChapterPositions[owner->cursor].x + 40;
    cur->sprite.posY = MenuScena_ChapterPositions[owner->cursor].y + 11;
    Sprite_Update(&cur->sprite);
    return 1;
}

static s32 MenuScena_cur_Render(TaskPool* pool, Task* task, void* args) {
    MenuScena_cur* cur = task->data;

    if (cur->visible) {
        Sprite_RenderFrame(&cur->sprite);
    }
    return 1;
}

static s32 MenuScena_cur_Release(TaskPool* pool, Task* task, void* args) {
    MenuScena_cur* cur = task->data;

    Sprite_Release(&cur->sprite);
    return 1;
}

static s32 MenuScena_cur_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = MenuScena_cur_Init,
        .update     = MenuScena_cur_Update,
        .render     = MenuScena_cur_Render,
        .cleanup    = MenuScena_cur_Release,
    };
    return stages.iter[stage](pool, task, args);
}

s32 MenuScena_cur_CreateTask(TaskPool* pool, s32 dataType, MenuScenaObject* menuScena) {
    MenuScena_cur_Args args;

    args.dataType = dataType;
    args.owner    = menuScena;

    return EasyTask_CreateTask(pool, &Tsk_MenuScena_cur, NULL, 0, NULL, &args);
}
