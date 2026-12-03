#include "Interface/Phone/MenuBadge.h"
#include "common_data.h"

typedef struct {
    /* 0x00 */ Sprite           sprite;
    /* 0x40 */ BOOL             visible;
    /* 0x44 */ MenuBadgeObject* menuBadge;
} MenuBadge_shadow; // Size: 0x48

typedef struct {
    /* 0x0 */ s32              dataType;
    /* 0x4 */ MenuBadgeObject* menuBadge;
} MenuBadge_shadow_Args;

static SpriteFrameInfo* MenuBadge_shadow_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
static s32              MenuBadge_shadow_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_MenuBadge_shadow = {"Tsk_MenuBadge_shadow", MenuBadge_shadow_RunTask, sizeof(MenuBadge_shadow)};

static const SpriteAnimation MenuBadge_shadow_Anim = {
    .bits_0_1          = 2,
    .dataType          = 0,
    .bit_6             = 0,
    .bits_7_9          = 5,
    .bits_10_11        = 0,
    .bits_12_13        = 1,
    .bits_14_15        = 0,
    .unk_02.raw        = 0,
    .posX              = 0x50,
    .posY              = 0x50,
    .frameInfoCallback = MenuBadge_shadow_GetFrameInfo,
    .callbackArg       = 0,
    .owner             = NULL,
    .binIden           = &MenuBadge_BinIdentifiers[2],
    .unk_18            = 0,
    .packIndex         = 0,
    .unk_1C            = 4,
    .unk_1E            = 0,
    .unk_20            = 0xD,
    .unk_22            = 2,
    .unk_24            = 0,
    .unk_26            = 5,
    .unk_28            = 6,
    .animIndex         = 1,
};

static SpriteFrameInfo* MenuBadge_shadow_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallbackSorted(sprite, mode, 0x3CA000);
}

static void MenuBadge_shadow_Load(Sprite* sprite, MenuBadge_shadow_Args* args) {
    SpriteAnimation anim = MenuBadge_shadow_Anim;

    anim.dataType      = args->dataType;
    anim.animIndex     = 23;
    anim.bits_7_9      = 6;
    anim.unk_02.unk_02 = 1;

    data_0206a890.unk_0C = 10;

    _Sprite_Load(sprite, &anim);
}

static s32 MenuBadge_shadow_Init(TaskPool* pool, Task* task, void* args) {
    MenuBadge_shadow*      shadow     = task->data;
    MenuBadge_shadow_Args* shadowArgs = args;

    MenuBadge_shadow_Load(&shadow->sprite, shadowArgs);
    shadow->visible   = TRUE;
    shadow->menuBadge = shadowArgs->menuBadge;
    return 1;
}

static s32 MenuBadge_shadow_Update(TaskPool* pool, Task* task, void* args) {
    MenuBadge_shadow* shadow    = task->data;
    MenuBadgeObject*  menuBadge = shadow->menuBadge;

    shadow->sprite.posX = menuBadge->touchPos.x + 4;
    shadow->sprite.posY = menuBadge->touchPos.y + 6;
    Sprite_Update(&shadow->sprite);
    return 1;
}

static s32 MenuBadge_shadow_Render(TaskPool* pool, Task* task, void* args) {
    MenuBadge_shadow* shadow = task->data;

    if (shadow->visible) {
        Sprite_RenderFrame(&shadow->sprite);
    }
    return 1;
}

static s32 MenuBadge_shadow_Release(TaskPool* pool, Task* task, void* args) {
    MenuBadge_shadow* shadow = task->data;

    Sprite_Release(&shadow->sprite);
    return 1;
}

static s32 MenuBadge_shadow_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = MenuBadge_shadow_Init,
        .update     = MenuBadge_shadow_Update,
        .render     = MenuBadge_shadow_Render,
        .cleanup    = MenuBadge_shadow_Release,
    };
    return stages.iter[stage](pool, task, args);
}

s32 MenuBadge_shadow_CreateTask(TaskPool* pool, s32 dataType, MenuBadgeObject* menuBadge) {
    MenuBadge_shadow_Args args;

    args.dataType  = dataType;
    args.menuBadge = menuBadge;

    return EasyTask_CreateTask(pool, &Tsk_MenuBadge_shadow, NULL, 0, NULL, &args);
}
