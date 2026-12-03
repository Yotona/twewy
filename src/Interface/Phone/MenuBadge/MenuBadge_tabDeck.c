#include "Interface/Phone/MenuBadge.h"

typedef struct {
    /* 0x000 */ Sprite           sprites[4];
    /* 0x100 */ BOOL             visible;
    /* 0x104 */ MenuBadgeObject* menuBadge;
} MenuBadge_tabDeck; // Size: 0x108

typedef struct {
    /* 0x0 */ s32              dataType;
    /* 0x4 */ MenuBadgeObject* menuBadge;
} MenuBadge_tabDeck_Args;

static SpriteFrameInfo* MenuBadge_tabDeck_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
static s32              MenuBadge_tabDeck_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_MenuBadge_tabDeck = {"Tsk_MenuBadge_tabDeck", MenuBadge_tabDeck_RunTask,
                                                 sizeof(MenuBadge_tabDeck)};

static const SpriteAnimation MenuBadge_tabDeck_Anim = {
    .bits_0_1          = 0,
    .dataType          = 0,
    .bit_6             = 0,
    .bits_7_9          = 5,
    .bits_10_11        = 0,
    .bits_12_13        = 1,
    .bits_14_15        = 0,
    .unk_02.raw        = 0xC00,
    .posX              = 0x50,
    .posY              = 0x50,
    .frameInfoCallback = MenuBadge_tabDeck_GetFrameInfo,
    .callbackArg       = 0,
    .owner             = NULL,
    .binIden           = &MenuBadge_BinIdentifiers[2],
    .unk_18            = 0,
    .packIndex         = 0,
    .unk_1C            = 1,
    .unk_1E            = 0,
    .unk_20            = 0xD,
    .unk_22            = 2,
    .unk_24            = 0,
    .unk_26            = 2,
    .unk_28            = 3,
    .animIndex         = 1,
};

static SpriteFrameInfo* MenuBadge_tabDeck_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallback(sprite, mode);
}

static void MenuBadge_tabDeck_Load(MenuBadge_tabDeck* tabDeck, Sprite* sprites, MenuBadge_tabDeck_Args* args) {
    MenuBadgeObject* menuBadge = tabDeck->menuBadge;
    SpriteAnimation  anim      = MenuBadge_tabDeck_Anim;
    u16              sel[4]    = {0};

    Point positions[4] = {
        {0x85, 0x14},
        {0x90, 0x14},
        {0x9B, 0x14},
        {0xA6, 0x14},
    };

    anim.dataType = args->dataType;

    sel[menuBadge->currentDeck] = 1;

    for (u16 i = 0; i < 4; i++) {
        anim.animIndex = i * 2 + 0x31 + sel[i];
        anim.posX      = positions[i].x;
        anim.posY      = positions[i].y;
        _Sprite_Load(&sprites[i], &anim);
    }
}

static s32 MenuBadge_tabDeck_Init(TaskPool* pool, Task* task, void* args) {
    MenuBadge_tabDeck*      tabDeck  = task->data;
    MenuBadge_tabDeck_Args* initArgs = args;

    tabDeck->visible   = TRUE;
    tabDeck->menuBadge = initArgs->menuBadge;
    MenuBadge_tabDeck_Load(tabDeck, tabDeck->sprites, initArgs);
    return 1;
}

static s32 MenuBadge_tabDeck_Update(TaskPool* pool, Task* task, void* args) {
    MenuBadge_tabDeck* tabDeck   = task->data;
    MenuBadgeObject*   menuBadge = tabDeck->menuBadge;

    u16 sel[4] = {0};

    sel[menuBadge->currentDeck] = 1;

    for (u16 i = 0; i < 4; i++) {
        MenuBadge_SetSpriteFrameFromPack(&tabDeck->sprites[i], i * 2 + 0x31 + sel[i], 3, 2);
    }

    for (u16 i = 0; i < 4; i++) {
        Sprite_Update(&tabDeck->sprites[i]);
    }
    return 1;
}

static s32 MenuBadge_tabDeck_Render(TaskPool* pool, Task* task, void* args) {
    MenuBadge_tabDeck* tabDeck = task->data;

    for (u16 i = 0; i < 4; i++) {
        Sprite_RenderFrame(&tabDeck->sprites[i]);
    }
    return 1;
}

static s32 MenuBadge_tabDeck_Release(TaskPool* pool, Task* task, void* args) {
    MenuBadge_tabDeck* tabDeck = task->data;

    for (s16 i = 0; i < 4; i++) {
        Sprite_Release(&tabDeck->sprites[i]);
    }
    return 1;
}

static s32 MenuBadge_tabDeck_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = MenuBadge_tabDeck_Init,
        .update     = MenuBadge_tabDeck_Update,
        .render     = MenuBadge_tabDeck_Render,
        .cleanup    = MenuBadge_tabDeck_Release,
    };
    return stages.iter[stage](pool, task, args);
}

s32 MenuBadge_tabDeck_CreateTask(TaskPool* pool, s32 dataType, MenuBadgeObject* owner) {
    MenuBadge_tabDeck_Args args;

    args.dataType  = dataType;
    args.menuBadge = owner;

    return EasyTask_CreateTask(pool, &Tsk_MenuBadge_tabDeck, NULL, 0, NULL, &args);
}
