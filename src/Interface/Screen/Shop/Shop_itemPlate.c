#include "Engine/EasyTask.h"
#include "Interface/Screen/Shop.h"

typedef struct {
    /* 0x00 */ Sprite      sprite;
    /* 0x40 */ BOOL        visible;
    /* 0x44 */ ShopObject* shop;
} Shop_itemPlate; // Size: 0x48

typedef struct {
    /* 0x00 */ s32         dataType;
    /* 0x04 */ ShopObject* shop;
    /* 0x08 */ u16         itemIndex;
    /* 0x0A */ u16         itemID;
    /* 0x0C */ u8          repeatable;
    /* 0x0E */ s16         unk_0E;
    /* 0x10 */ s32         isQuest;
} Shop_itemPlate_Args;

static SpriteFrameInfo* Shop_itemPlate_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
static s32              Shop_itemPlate_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_Shop_itemPlate = {"Tsk_Shop_itemPlate", Shop_itemPlate_RunTask, sizeof(Shop_itemPlate)};

static const SpriteAnimation Shop_itemPlate_Anim = {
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
    .frameInfoCallback = Shop_itemPlate_GetFrameInfo,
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

static SpriteFrameInfo* Shop_itemPlate_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallbackSorted(sprite, mode, 0x320000);
}

static void Shop_itemPlate_Load(Shop_itemPlate* itemPlate, Sprite* sprite, Shop_itemPlate_Args* args) {
    SpriteAnimation anim = Shop_itemPlate_Anim;

    anim.dataType = args->dataType;
    anim.posX     = ((args->itemIndex % 6) * 33) + 22;
    anim.posY     = ((args->itemIndex / 6) * 41) + 39;

    if (args->itemID == 0xFFFF) {
        itemPlate->visible = FALSE;
    } else {
        itemPlate->visible = TRUE;
        if (args->isQuest == 0) {
            anim.animIndex = 0x14;
        } else if (args->repeatable == 1) {
            anim.animIndex = 0x15;
        } else {
            anim.animIndex = 0x16;
        }
    }

    _Sprite_Load(sprite, &anim);
}

static s32 Shop_itemPlate_Init(TaskPool* pool, Task* task, void* args) {
    Shop_itemPlate*      itemPlate = task->data;
    Shop_itemPlate_Args* itemArgs  = args;

    itemPlate->shop = itemArgs->shop;
    Shop_itemPlate_Load(itemPlate, &itemPlate->sprite, itemArgs);
    return 1;
}

static s32 Shop_itemPlate_Update(TaskPool* pool, Task* task, void* args) {
    Shop_itemPlate* itemPlate = task->data;

    Sprite_Update(&itemPlate->sprite);
    return 1;
}

static s32 Shop_itemPlate_Render(TaskPool* pool, Task* task, void* args) {
    Shop_itemPlate* itemPlate = task->data;

    if (itemPlate->visible) {
        Sprite_RenderFrame(&itemPlate->sprite);
    }
    return 1;
}

static s32 Shop_itemPlate_Destroy(TaskPool* pool, Task* task, void* args) {
    Shop_itemPlate* itemPlate = task->data;

    Sprite_Release(&itemPlate->sprite);
    return 1;
}

static s32 Shop_itemPlate_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = Shop_itemPlate_Init,
        .update     = Shop_itemPlate_Update,
        .render     = Shop_itemPlate_Render,
        .cleanup    = Shop_itemPlate_Destroy,
    };
    return stages.iter[stage](pool, task, args);
}

s32 Shop_itemPlate_CreateTask(TaskPool* pool, s32 dataType, u16 itemIndex, ShopObject* shop) {
    Shop_itemPlate_Args args;

    args.dataType   = dataType;
    args.shop       = shop;
    args.itemIndex  = itemIndex;
    args.itemID     = shop->visibleSlots[itemIndex]->itemID;
    args.repeatable = shop->visibleSlots[itemIndex]->repeatable;
    args.isQuest    = shop->visibleSlots[itemIndex]->isQuest;

    return EasyTask_CreateTask(pool, &Tsk_Shop_itemPlate, NULL, 0, NULL, &args);
}
