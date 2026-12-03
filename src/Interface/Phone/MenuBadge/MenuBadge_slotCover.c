#include "Interface/Phone/MenuBadge.h"

typedef struct {
    /* 0x00 */ Sprite           sprite;
    /* 0x40 */ BOOL             visible;
    /* 0x44 */ MenuBadgeObject* menuBadge;
} MenuBadge_slotCover; // Size: 0x48

typedef struct {
    /* 0x0 */ s32              dataType;
    /* 0x4 */ MenuBadgeObject* menuBadge;
    /* 0x8 */ u16              slot;
} MenuBadge_slotCover_Args;

static SpriteFrameInfo* MenuBadge_slotCover_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
static s32              MenuBadge_slotCover_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_MenuBadge_slotCover = {"Tsk_MenuBadge_slotCover", MenuBadge_slotCover_RunTask,
                                                   sizeof(MenuBadge_slotCover)};

static const SpriteAnimation MenuBadge_slotCover_Anim = {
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
    .frameInfoCallback = MenuBadge_slotCover_GetFrameInfo,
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

static SpriteFrameInfo* MenuBadge_slotCover_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallback(sprite, mode);
}

static void MenuBadge_slotCover_Load(MenuBadge_slotCover* slotCover, Sprite* sprite, MenuBadge_slotCover_Args* args) {
    SpriteAnimation anim = MenuBadge_slotCover_Anim;

    slotCover->visible = TRUE;
    anim.dataType      = args->dataType;
    anim.animIndex     = 0x39;
    anim.posX          = MenuBadge_SlotPositions[args->slot].x;
    anim.posY          = MenuBadge_SlotPositions[args->slot].y;

    _Sprite_Load(sprite, &anim);
}

static s32 MenuBadge_slotCover_Init(TaskPool* pool, Task* task, void* args) {
    MenuBadge_slotCover*      slotCover = task->data;
    MenuBadge_slotCover_Args* initArgs  = args;

    slotCover->menuBadge = initArgs->menuBadge;
    MenuBadge_slotCover_Load(slotCover, &slotCover->sprite, initArgs);
    return 1;
}

static s32 MenuBadge_slotCover_Update(TaskPool* pool, Task* task, void* args) {
    MenuBadge_slotCover* slotCover = task->data;

    Sprite_Update(&slotCover->sprite);
    return 1;
}

static s32 MenuBadge_slotCover_Render(TaskPool* pool, Task* task, void* args) {
    MenuBadge_slotCover* slotCover = task->data;

    Sprite_RenderFrame(&slotCover->sprite);
    return 1;
}

static s32 MenuBadge_slotCover_Release(TaskPool* pool, Task* task, void* args) {
    MenuBadge_slotCover* slotCover = task->data;

    Sprite_Release(&slotCover->sprite);
    return 1;
}

static s32 MenuBadge_slotCover_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = MenuBadge_slotCover_Init,
        .update     = MenuBadge_slotCover_Update,
        .render     = MenuBadge_slotCover_Render,
        .cleanup    = MenuBadge_slotCover_Release,
    };
    return stages.iter[stage](pool, task, args);
}

s32 MenuBadge_slotCover_CreateTask(TaskPool* pool, s32 dataType, u16 index, MenuBadgeObject* owner) {
    MenuBadge_slotCover_Args args;

    args.dataType  = dataType;
    args.slot      = index;
    args.menuBadge = owner;

    return EasyTask_CreateTask(pool, &Tsk_MenuBadge_slotCover, NULL, 0, NULL, &args);
}
