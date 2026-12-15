#include "Interface/Phone/MenuScena.h"

typedef struct {
    /* 0x000 */ Sprite           sprites[4];
    /* 0x100 */ BOOL             visible[4];
    /* 0x110 */ MenuScenaObject* owner;
} MenuScena_sceStarU; // Size: 0x114

typedef struct {
    /* 0x0 */ s32              dataType;
    /* 0x4 */ s32              unk_4;
    /* 0x8 */ MenuScenaObject* owner;
} MenuScena_sceStarU_Args;

static SpriteFrameInfo* MenuScena_sceStarU_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
static s32              MenuScena_sceStarU_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_MenuScena_sceStarU = {"Tsk_MenuScena_sceStarU", MenuScena_sceStarU_RunTask,
                                                  sizeof(MenuScena_sceStarU)};

static const SpriteAnimation MenuScena_sceStarU_Anim = {
    .bits_0_1          = 1,
    .dataType          = 0,
    .bit_6             = 0,
    .bits_7_9          = 5,
    .bits_10_11        = 0,
    .bits_12_13        = 1,
    .bits_14_15        = 0,
    .unk_02.raw        = 0x800,
    .posX              = 80,
    .posY              = 80,
    .frameInfoCallback = MenuScena_sceStarU_GetFrameInfo,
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

static SpriteFrameInfo* MenuScena_sceStarU_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallback(sprite, mode);
}

static void MenuScena_sceStarU_Load(MenuScena_sceStarU* sceStarU, Sprite* sprite, MenuScena_sceStarU_Args* args) {
    MenuScenaObject* owner   = sceStarU->owner;
    SpriteAnimation  anim    = MenuScena_sceStarU_Anim;
    s16              posY[4] = {90, 118, 146, 174};

    anim.dataType = args->dataType;
    if (owner->cursor >= 22) {
        OS_WaitForever();
    }

    for (s16 i = 0; i < 4; i++) {
        MenuScenaChapter* chapter = &owner->chapters[owner->cursor];
        if (i >= chapter->starCount) {
            sceStarU->visible[i] = FALSE;
        } else if (chapter->starFlags & (1 << i)) {
            sceStarU->visible[i] = TRUE;
        } else {
            sceStarU->visible[i] = FALSE;
        }
        anim.animIndex = 1;
        anim.posX      = 24;
        anim.posY      = posY[i];
        _Sprite_Load(sprite, &anim);
        sprite++;
    }
}

static s32 MenuScena_sceStarU_Init(TaskPool* pool, Task* task, void* args) {
    MenuScena_sceStarU*      sceStarU = task->data;
    MenuScena_sceStarU_Args* initArgs = args;

    sceStarU->owner = initArgs->owner;
    MenuScena_sceStarU_Load(sceStarU, sceStarU->sprites, initArgs);
    return 1;
}

static s32 MenuScena_sceStarU_Update(TaskPool* pool, Task* task, void* args) {
    MenuScena_sceStarU* sceStarU = task->data;
    MenuScenaObject*    owner    = sceStarU->owner;

    for (u16 i = 0; i < 4; i++) {
        MenuScenaChapter* chapter = &owner->chapters[owner->cursor];
        if (i >= chapter->starCount) {
            sceStarU->visible[i] = FALSE;
        } else if (chapter->starFlags & (1 << i)) {
            sceStarU->visible[i] = TRUE;
        } else {
            sceStarU->visible[i] = FALSE;
        }
    }

    for (u16 i = 0; i < 4; i++) {
        Sprite_Update(&sceStarU->sprites[i]);
    }
    return 1;
}

static s32 MenuScena_sceStarU_Render(TaskPool* pool, Task* task, void* args) {
    MenuScena_sceStarU* sceStarU = task->data;

    for (s16 i = 0; i < 4; i++) {
        if (sceStarU->visible[i]) {
            Sprite_RenderFrame(&sceStarU->sprites[i]);
        }
    }
    return 1;
}

static s32 MenuScena_sceStarU_Release(TaskPool* pool, Task* task, void* args) {
    MenuScena_sceStarU* sceStarU = task->data;

    for (s16 i = 0; i < 4; i++) {
        Sprite_Release(&sceStarU->sprites[i]);
    }
    return 1;
}

static s32 MenuScena_sceStarU_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = MenuScena_sceStarU_Init,
        .update     = MenuScena_sceStarU_Update,
        .render     = MenuScena_sceStarU_Render,
        .cleanup    = MenuScena_sceStarU_Release,
    };
    return stages.iter[stage](pool, task, args);
}

s32 MenuScena_sceStarU_CreateTask(TaskPool* pool, s32 dataType, MenuScenaObject* menuScena) {
    MenuScena_sceStarU_Args args;

    args.dataType = dataType;
    args.owner    = menuScena;

    return EasyTask_CreateTask(pool, &Tsk_MenuScena_sceStarU, NULL, 0, NULL, &args);
}
