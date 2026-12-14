#include "Interface/Screen/Shop.h"

typedef struct {
    /* 0x000 */ Sprite      sprites[7];
    /* 0x1C0 */ BOOL        visible[7];
    /* 0x1DC */ ShopObject* shop;
} Shop_itemPrice; // Size: 0x1E0

typedef struct {
    /* 0x00 */ s32         dataType;
    /* 0x04 */ ShopObject* shop;
    /* 0x08 */ u16         itemIndex;
    /* 0x0A */ u16         itemID;
    /* 0x0C */ u32         cost;
    /* 0x10 */ u8          repeatable;
    /* 0x14 */ s32         isQuest;
} Shop_itemPrice_Args; // Size: 0x18

static SpriteFrameInfo* Shop_itemPrice_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
static s32              Shop_itemPrice_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_Shop_itemPrice = {"Tsk_Shop_itemPrice", Shop_itemPrice_RunTask, sizeof(Shop_itemPrice)};

static const SpriteAnimation Shop_itemPrice_Anim = {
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
    .frameInfoCallback = Shop_itemPrice_GetFrameInfo,
    .callbackArg       = 0,
    .owner             = NULL,
    .binIden           = &Shop_BinIdentifiers[4],
    .unk_18            = 0,
    .packIndex         = 1,
    .unk_1C            = 1,
    .unk_1E            = 0,
    .unk_20            = 4,
    .unk_22            = 4,
    .unk_24            = 0,
    .unk_26            = 2,
    .unk_28            = 3,
    .animIndex         = 1,
};

static SpriteFrameInfo* Shop_itemPrice_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallbackSorted(sprite, mode, 0x398000);
}

static void Shop_itemPrice_Load(Shop_itemPrice* itemPrice, Sprite* sprites, Shop_itemPrice_Args* args) {
    s32             i;
    u32             digits[7];
    SpriteAnimation anim = Shop_itemPrice_Anim;
    s16             x;
    s16             y;

    anim.dataType = args->dataType;

    if (args->itemID == 0xFFFF) {
        for (i = 0; i < 7; i++) {
            itemPrice->visible[i] = FALSE;
            _Sprite_Load(&sprites[i], &anim);
        }
        return;
    }

    x = (s16)((args->itemIndex % 6) * 0x21 + 0x16);
    y = (s16)((args->itemIndex / 6) * 0x29 + 0x27);

    if (args->isQuest == 1) {
        anim.posX = x;
        anim.posY = y;
        if (args->repeatable == 1) {
            anim.animIndex = 13;
        } else {
            anim.animIndex = 14;
        }

        itemPrice->visible[0] = TRUE;
        for (i = 1; i < 7; i++) {
            itemPrice->visible[i] = FALSE;
        }

        for (i = 0; i < 7; i++) {
            _Sprite_Load(&sprites[i], &anim);
        }
        return;
    }

    for (i = 0; i < 7; i++) {
        itemPrice->visible[i] = TRUE;
    }

    {
        u32 value = args->cost;

        digits[0] = value / 1000000;
        value %= 1000000;
        digits[1] = value / 100000;
        value %= 100000;
        digits[2] = value / 10000;
        value %= 10000;
        digits[3] = value / 1000;
        value %= 1000;
        digits[4] = value / 100;
        value %= 100;
        digits[5] = value / 10;
        digits[6] = value % 10;
    }

    for (i = 0; i < 6; i++) {
        if (digits[i] != 0) {
            break;
        }
        itemPrice->visible[i] = FALSE;
    }

    for (i = 0; i < 7; i++) {
        anim.animIndex = digits[i] + 1;
        anim.posX      = x - 12 + i * 4;
        anim.posY      = y + 20;
        _Sprite_Load(&sprites[i], &anim);
    }
}

static s32 Shop_itemPrice_Init(TaskPool* pool, Task* task, void* args) {
    Shop_itemPrice*      itemPrice = task->data;
    Shop_itemPrice_Args* taskArgs  = args;

    Shop_itemPrice_Load(itemPrice, itemPrice->sprites, taskArgs);
    itemPrice->shop = taskArgs->shop;
    return 1;
}

static s32 Shop_itemPrice_Update(TaskPool* pool, Task* task, void* args) {
    Shop_itemPrice* itemPrice = task->data;

    for (s32 i = 0; i < 7; i++) {
        Sprite_Update(&itemPrice->sprites[i]);
    }
    return 1;
}

static s32 Shop_itemPrice_Render(TaskPool* pool, Task* task, void* args) {
    Shop_itemPrice* itemPrice = task->data;

    for (s32 i = 0; i < 7; i++) {
        if (itemPrice->visible[i] != 0) {
            Sprite_RenderFrame(&itemPrice->sprites[i]);
        }
    }
    return 1;
}

static s32 Shop_itemPrice_Destroy(TaskPool* pool, Task* task, void* args) {
    Shop_itemPrice* itemPrice = task->data;

    for (s32 i = 0; i < 7; i++) {
        Sprite_Release(&itemPrice->sprites[i]);
    }
    return 1;
}

static s32 Shop_itemPrice_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = Shop_itemPrice_Init,
        .update     = Shop_itemPrice_Update,
        .render     = Shop_itemPrice_Render,
        .cleanup    = Shop_itemPrice_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}

s32 Shop_itemPrice_CreateTask(TaskPool* pool, s32 dataType, u16 itemIndex, ShopObject* shop) {
    Shop_itemPrice_Args args;

    args.dataType = dataType;
    args.shop     = shop;

    args.itemIndex  = itemIndex;
    args.itemID     = shop->visibleSlots[itemIndex]->itemID;
    args.cost       = shop->visibleSlots[itemIndex]->cost;
    args.repeatable = shop->visibleSlots[itemIndex]->repeatable;
    args.isQuest    = shop->visibleSlots[itemIndex]->isQuest;
    return EasyTask_CreateTask(pool, &Tsk_Shop_itemPrice, NULL, 0, NULL, &args);
}
