#include "Interface/Phone/MenuEquip.h"

typedef struct {
    /* 0x00 */ Sprite           sprites[2];
    /* 0x80 */ char             unk_80[0x84 - 0x80];
    /* 0x84 */ MenuEquipObject* owner;
} MenuEquip_icon; // Size: 0x88

typedef struct {
    /* 0x0 */ s32              dataType;
    /* 0x4 */ MenuEquipObject* owner;
} MenuEquip_icon_Args;

static SpriteFrameInfo* MenuEquip_icon_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
static s32              MenuEquip_icon_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_MenuEquip_icon = {"Tsk_MenuEquip_icon", MenuEquip_icon_RunTask, sizeof(MenuEquip_icon)};

static const SpriteAnimation MenuEquip_icon_Anim = {
    .bits_0_1          = 0,
    .dataType          = 0,
    .bit_6             = 0,
    .bits_7_9          = 5,
    .bits_10_11        = 0,
    .bits_12_13        = 1,
    .bits_14_15        = 0,
    .unk_02.raw        = 0xC00,
    .pos               = {0xB6, 0x10},
    .frameInfoCallback = MenuEquip_icon_GetFrameInfo,
    .callbackArg       = 0,
    .owner             = NULL,
    .binIden           = &MenuEquip_BinIdentifiers[2],
    .unk_18            = 0,
    .packIndex         = 0,
    .unk_1C            = 1,
    .unk_1E            = 0,
    .unk_20            = 0xA,
    .unk_22            = 6,
    .unk_24            = 0,
    .unk_26            = 2,
    .unk_28            = 3,
    .animIndex         = 1,
};

static SpriteFrameInfo* MenuEquip_icon_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallback(sprite, mode);
}

static void MenuEquip_icon_Load(Sprite* sprites, MenuEquip_icon_Args* args) {
    SpriteAnimation anim = MenuEquip_icon_Anim;

    anim.dataType = args->dataType;

    anim.animIndex = 0x26;
    anim.pos.x     = 0xDA;
    anim.pos.y     = 0xC;
    _Sprite_Load(&sprites[0], &anim);

    anim.animIndex = 0x28;
    anim.pos.x     = 0xF3;
    anim.pos.y     = 0xC;
    _Sprite_Load(&sprites[1], &anim);
}

static s32 MenuEquip_icon_Init(TaskPool* pool, Task* task, void* args) {
    MenuEquip_icon*      icon     = task->data;
    MenuEquip_icon_Args* iconArgs = args;

    MenuEquip_icon_Load(icon->sprites, iconArgs);
    icon->owner = iconArgs->owner;
    return 1;
}

static s32 MenuEquip_icon_Update(TaskPool* pool, Task* task, void* args) {
    MenuEquip_icon*  icon  = task->data;
    MenuEquipObject* owner = icon->owner;

    for (s32 i = 0; i < 2; i++) {
        if (owner->iconPressed[i] == 1) {
            MenuEquip_SetSpriteFrameFromPack(&icon->sprites[i], 39 + i * 2, 3, 2);
            if (owner->pressTimer != 0) {
                owner->pressTimer--;
            } else {
                owner->iconPressed[i] = 0;
            }
        } else {
            MenuEquip_SetSpriteFrameFromPack(&icon->sprites[i], 38 + i * 2, 3, 2);
        }
    }

    for (s32 i = 0; i < 2; i++) {
        Sprite_Update(&icon->sprites[i]);
    }
    return 1;
}

static s32 MenuEquip_icon_Render(TaskPool* pool, Task* task, void* args) {
    MenuEquip_icon* icon = task->data;

    for (s32 i = 0; i < 2; i++) {
        Sprite_RenderFrame(&icon->sprites[i]);
    }
    return 1;
}

static s32 MenuEquip_icon_Destroy(TaskPool* pool, Task* task, void* args) {
    MenuEquip_icon* icon = task->data;

    for (s32 i = 0; i < 2; i++) {
        Sprite_Release(&icon->sprites[i]);
    }
    return 1;
}

static s32 MenuEquip_icon_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = MenuEquip_icon_Init,
        .update     = MenuEquip_icon_Update,
        .render     = MenuEquip_icon_Render,
        .cleanup    = MenuEquip_icon_Destroy,
    };
    return stages.iter[stage](pool, task, args);
}

s32 MenuEquip_icon_CreateTask(TaskPool* pool, s32 dataType, MenuEquipObject* owner) {
    MenuEquip_icon_Args args;

    args.dataType = dataType;
    args.owner    = owner;

    return EasyTask_CreateTask(pool, &Tsk_MenuEquip_icon, NULL, 0, NULL, &args);
}
