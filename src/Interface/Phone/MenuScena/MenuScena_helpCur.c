#include "Interface/Phone/MenuScena.h"
#include "Save/Inventory.h"

typedef struct {
    /* 0x00 */ Sprite           sprites[3];
    /* 0xC0 */ BOOL             visible[3];
    /* 0xCC */ MenuScenaObject* owner;
} MenuScena_helpCur; // Size: 0xD0

typedef struct {
    /* 0x0 */ s32              dataType;
    /* 0x4 */ MenuScenaObject* owner;
} MenuScena_helpCur_Args;

static SpriteFrameInfo* MenuScena_helpCur_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
static s32              MenuScena_helpCur_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_MenuScena_helpCur = {"Tsk_MenuScena_helpCur", MenuScena_helpCur_RunTask,
                                                 sizeof(MenuScena_helpCur)};

static const SpriteAnimation MenuScena_helpCur_Anim = {
    .bits_0_1          = 0,
    .dataType          = 0,
    .bit_6             = 0,
    .bits_7_9          = 5,
    .bits_10_11        = 0,
    .bits_12_13        = 1,
    .bits_14_15        = 0,
    .unk_02.raw        = 0x0,
    .posX              = 80,
    .posY              = 80,
    .frameInfoCallback = MenuScena_helpCur_GetFrameInfo,
    .callbackArg       = 0,
    .owner             = NULL,
    .binIden           = &MenuScena_BinIdentifiers[5],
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

static SpriteFrameInfo* MenuScena_helpCur_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallback(sprite, mode);
}

static void MenuScena_helpCur_Load(MenuScena_helpCur* helpCur, Sprite* sprites, MenuScena_helpCur_Args* args) {
    SpriteAnimation anim = MenuScena_helpCur_Anim;

    anim.dataType = args->dataType;

    for (u16 i = 0; i < 3; i++) {
        helpCur->visible[i] = TRUE;
    }

    anim.animIndex = 1;
    anim.posX      = 0x30;
    anim.posY      = 0x58;
    _Sprite_Load(&sprites[0], &anim);

    anim.animIndex = 3;
    anim.posX      = 0xD0;
    anim.posY      = 0x58;
    _Sprite_Load(&sprites[1], &anim);

    anim.animIndex = 5;
    anim.posX      = 0x80;
    anim.posY      = 0x7D;
    _Sprite_Load(&sprites[2], &anim);

    if (Inventory_IsHelpSeen(5) == 0) {
        helpCur->visible[2] = FALSE;
    }
}

static s32 MenuScena_helpCur_Init(TaskPool* pool, Task* task, void* args) {
    MenuScena_helpCur*      helpCur     = task->data;
    MenuScena_helpCur_Args* helpCurArgs = args;

    helpCur->owner = helpCurArgs->owner;
    MenuScena_helpCur_Load(helpCur, helpCur->sprites, helpCurArgs);
    return 1;
}

static s32 MenuScena_helpCur_Update(TaskPool* pool, Task* task, void* args) {
    MenuScena_helpCur* helpCur = task->data;
    MenuScenaObject*   owner   = helpCur->owner;
    s32                i;

    for (i = 0; i < 3; i++) {
        if (owner->helpPressed[i] == 1) {
            MenuScena_SetSpriteFrame(&helpCur->sprites[i], i * 2 + 2);
            if (owner->pressTimer != 0) {
                owner->pressTimer--;
            } else {
                owner->helpPressed[i] = 0;
            }
        } else {
            MenuScena_SetSpriteFrame(&helpCur->sprites[i], i * 2 + 1);
        }
    }

    if (owner->helpPage == 0) {
        helpCur->visible[0] = FALSE;
        helpCur->visible[1] = TRUE;
    } else if (owner->helpPage == owner->helpPageCount - 1) {
        helpCur->visible[0] = TRUE;
        helpCur->visible[1] = FALSE;
    } else {
        helpCur->visible[0] = TRUE;
        helpCur->visible[1] = TRUE;
    }

    if (Inventory_IsHelpSeen(5) == 1) {
        helpCur->visible[2] = TRUE;
    }

    for (i = 0; i < 3; i++) {
        Sprite_Update(&helpCur->sprites[i]);
    }
    return 1;
}

static s32 MenuScena_helpCur_Render(TaskPool* pool, Task* task, void* args) {
    MenuScena_helpCur* helpCur = task->data;

    for (s32 i = 0; i < 3; i++) {
        if (helpCur->visible[i] != 0) {
            Sprite_RenderFrame(&helpCur->sprites[i]);
        }
    }
    return 1;
}

static s32 MenuScena_helpCur_Release(TaskPool* pool, Task* task, void* args) {
    MenuScena_helpCur* helpCur = task->data;

    for (s32 i = 0; i < 3; i++) {
        Sprite_Release(&helpCur->sprites[i]);
    }
    return 1;
}

static s32 MenuScena_helpCur_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = MenuScena_helpCur_Init,
        .update     = MenuScena_helpCur_Update,
        .render     = MenuScena_helpCur_Render,
        .cleanup    = MenuScena_helpCur_Release,
    };
    return stages.iter[stage](pool, task, args);
}

s32 MenuScena_helpCur_CreateTask(TaskPool* pool, s32 dataType, MenuScenaObject* owner) {
    MenuScena_helpCur_Args args;

    args.dataType = dataType;
    args.owner    = owner;

    return EasyTask_CreateTask(pool, &Tsk_MenuScena_helpCur, NULL, 0, NULL, &args);
}
