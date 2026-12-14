#include "Engine/EasyTask.h"
#include "Interface/Screen/Shop.h"

typedef struct {
    /* 0x00 */ Sprite      sprite;
    /* 0x40 */ BOOL        visible;
    /* 0x44 */ ShopObject* shop;
    /* 0x48 */ u16         unk_48;
    /* 0x4A */ u16         unk_4A;
} Shop_itemCur; // Size: 0x4C

typedef struct {
    /* 0x00 */ s32         dataType;
    /* 0x04 */ ShopObject* shop;
} Shop_itemCur_Args;

static SpriteFrameInfo* Shop_itemCur_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
static s32              Shop_itemCur_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_Shop_itemCur = {"Tsk_Shop_itemCur", Shop_itemCur_RunTask, sizeof(Shop_itemCur)};

static const SpriteAnimation Shop_itemCur_Anim = {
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
    .frameInfoCallback = Shop_itemCur_GetFrameInfo,
    .callbackArg       = 0,
    .owner             = NULL,
    .binIden           = &Shop_BinIdentifiers[4],
    .unk_18            = 0,
    .packIndex         = 0,
    .unk_1C            = 1,
    .unk_1E            = 0,
    .unk_20            = 4,
    .unk_22            = 4,
    .unk_24            = 0,
    .unk_26            = 2,
    .unk_28            = 3,
    .animIndex         = 1,
};

static SpriteFrameInfo* Shop_itemCur_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallbackSorted(sprite, mode, 0x3C0000);
}

static void Shop_itemCur_Load(Shop_itemCur* taskData, Sprite* sprites, Shop_itemCur_Args* args) {
    SpriteAnimation anim = Shop_itemCur_Anim;

    taskData->visible = TRUE;
    taskData->unk_48  = 0;

    anim.dataType  = args->dataType;
    anim.animIndex = 0x12;
    anim.posX      = 0x16;
    anim.posY      = 0x27;

    _Sprite_Load(sprites, &anim);
}

static s32 Shop_itemCur_Init(TaskPool* pool, Task* task, void* args) {
    Shop_itemCur*      itemCur  = task->data;
    Shop_itemCur_Args* itemArgs = args;

    itemCur->shop = itemArgs->shop;
    Shop_itemCur_Load(itemCur, &itemCur->sprite, itemArgs);
    return 1;
}

static s32 Shop_itemCur_Update(TaskPool* pool, Task* task, void* args) {
    Shop_itemCur* itemCur = task->data;
    u16           start   = itemCur->shop->scrollTop;
    u16           cursor  = itemCur->shop->selectedSlot;

    if (cursor >= start && cursor < start + 0xC) {
        u16 index = cursor - start;

        itemCur->sprite.posX = ((index % 6) * 0x21) + 0x16;
        itemCur->sprite.posY = ((index / 6) * 0x29) + 0x27;
        itemCur->visible     = TRUE;
    } else {
        itemCur->visible = FALSE;
    }

    Sprite_Update(&itemCur->sprite);
    return 1;
}

static s32 Shop_itemCur_Render(TaskPool* pool, Task* task, void* args) {
    Shop_itemCur* itemCur = task->data;

    if (itemCur->visible) {
        Sprite_RenderFrame(&itemCur->sprite);
    }
    return 1;
}

static s32 Shop_itemCur_Destroy(TaskPool* pool, Task* task, void* args) {
    Shop_itemCur* itemCur = task->data;

    Sprite_Release(&itemCur->sprite);
    return 1;
}

static s32 Shop_itemCur_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = Shop_itemCur_Init,
        .update     = Shop_itemCur_Update,
        .render     = Shop_itemCur_Render,
        .cleanup    = Shop_itemCur_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}

s32 Shop_itemCur_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop) {
    Shop_itemCur_Args args;

    args.dataType = dataType;
    args.shop     = shop;

    return EasyTask_CreateTask(pool, &Tsk_Shop_itemCur, NULL, 0, NULL, &args);
}
