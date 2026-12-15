#include "Interface/Phone/MenuScena.h"

typedef struct {
    /* 0x00 */ Sprite           sprite;
    /* 0x40 */ BOOL             visible;
    /* 0x44 */ MenuScenaObject* owner;
} MenuScena_sceRep; // Size: 0x48

typedef struct {
    /* 0x0 */ s32              dataType;
    /* 0x4 */ u16              index;
    /* 0x6 */ u16              complete;
    /* 0x8 */ MenuScenaObject* owner;
} MenuScena_sceRep_Args;

static SpriteFrameInfo* MenuScena_sceRep_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
static s32              MenuScena_sceRep_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_MenuScena_sceRep = {"Tsk_MenuScena_sceRep", MenuScena_sceRep_RunTask, sizeof(MenuScena_sceRep)};

static const SpriteAnimation MenuScena_sceRep_Anim = {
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
    .frameInfoCallback = MenuScena_sceRep_GetFrameInfo,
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
static SpriteFrameInfo* MenuScena_sceRep_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallbackSorted(sprite, mode, 0x398000);
}

static void MenuScena_sceRep_Load(MenuScena_sceRep* sceRep, Sprite* sprite, MenuScena_sceRep_Args* args) {
    SpriteAnimation anim = MenuScena_sceRep_Anim;

    anim.dataType  = args->dataType;
    anim.animIndex = 1;
    anim.posX      = MenuScena_ChapterPositions[args->index].x + 74;
    anim.posY      = MenuScena_ChapterPositions[args->index].y + 14;
    anim.bits_7_9  = 6;
    _Sprite_Load(sprite, &anim);
    if (args->complete == 0) {
        sceRep->visible = FALSE;
    } else {
        sceRep->visible = TRUE;
    }
}

static s32 MenuScena_sceRep_Init(TaskPool* pool, Task* task, void* args) {
    MenuScena_sceRep*      sceRep   = task->data;
    MenuScena_sceRep_Args* initArgs = args;

    MenuScena_sceRep_Load(sceRep, &sceRep->sprite, initArgs);
    sceRep->owner = initArgs->owner;
    return 1;
}

static s32 MenuScena_sceRep_Update(TaskPool* pool, Task* task, void* args) {
    MenuScena_sceRep* sceRep = task->data;

    Sprite_Update(&sceRep->sprite);
    return 1;
}

static s32 MenuScena_sceRep_Render(TaskPool* pool, Task* task, void* args) {
    MenuScena_sceRep* sceRep = task->data;

    if (sceRep->visible) {
        Sprite_RenderFrame(&sceRep->sprite);
    }
    return 1;
}

static s32 MenuScena_sceRep_Release(TaskPool* pool, Task* task, void* args) {
    MenuScena_sceRep* sceRep = task->data;

    Sprite_Release(&sceRep->sprite);
    return 1;
}

static s32 MenuScena_sceRep_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = MenuScena_sceRep_Init,
        .update     = MenuScena_sceRep_Update,
        .render     = MenuScena_sceRep_Render,
        .cleanup    = MenuScena_sceRep_Release,
    };
    return stages.iter[stage](pool, task, args);
}

s32 MenuScena_sceRep_CreateTask(TaskPool* pool, s32 dataType, u16 index, MenuScenaObject* menuScena) {
    MenuScena_sceRep_Args args;

    args.index    = index;
    args.dataType = dataType;
    args.complete = menuScena->chapters[index].complete;
    args.owner    = menuScena;

    return EasyTask_CreateTask(pool, &Tsk_MenuScena_sceRep, NULL, 0, NULL, &args);
}
