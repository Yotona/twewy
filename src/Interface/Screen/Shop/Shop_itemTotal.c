#include "Interface/Screen/Shop.h"

typedef struct {
    /* 0x000 */ Sprite      sprites[2];
    /* 0x080 */ BOOL        visible[2];
    /* 0x088 */ ShopObject* shop;
} Shop_itemTotal; // Size: 0x8C

typedef struct {
    /* 0x00 */ s32         dataType;
    /* 0x04 */ ShopObject* shop;
    /* 0x08 */ u16         itemID;
    /* 0x0A */ u16         category;
    /* 0x0C */ u16         iconIndex;
    /* 0x0E */ char        unk_0E[2];
} Shop_itemTotal_Args; // Size: 0x10

static SpriteFrameInfo* Shop_itemTotal_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
static s32              Shop_itemTotal_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_Shop_itemTotal = {"Tsk_Shop_itemTotal", Shop_itemTotal_RunTask, sizeof(Shop_itemTotal)};

static const SpriteAnimation Shop_itemTotal_Anim = {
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
    .frameInfoCallback = Shop_itemTotal_GetFrameInfo,
    .callbackArg       = 0,
    .owner             = NULL,
    .binIden           = &Shop_BinIdentifiers[4],
    .unk_18            = 0,
    .packIndex         = 1,
    .unk_1C            = 1,
    .unk_1E            = 0,
    .unk_20            = 4,
    .unk_22            = 1,
    .unk_24            = 0,
    .unk_26            = 2,
    .unk_28            = 3,
    .animIndex         = 1,
};

static SpriteFrameInfo* Shop_itemTotal_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallbackSorted(sprite, mode, 0x3B6000);
}

static void Shop_itemTotal_Load(Shop_itemTotal* itemTotal, Sprite* sprites, Shop_itemTotal_Args* args) {
    SpriteAnimation anim = Shop_itemTotal_Anim;

    anim.dataType = (u16)args->dataType;
    anim.bits_7_9 = 5;

    if (args->itemID == 0xFFFF) {
        anim.posX             = 0;
        anim.posY             = 0;
        itemTotal->visible[0] = FALSE;
        itemTotal->visible[1] = FALSE;
        _Sprite_Load(&sprites[0], &anim);
        _Sprite_Load(&sprites[1], &anim);
    } else {
        anim.posX = 0xEB;
        anim.posY = 0x54;

        if (args->category == 0) {
            itemTotal->visible[0] = TRUE;
            itemTotal->visible[1] = TRUE;
            anim.binIden          = &Shop_BinIdentifiers[11];
            anim.unk_18           = 2;
            anim.packIndex        = args->iconIndex + 1;
            anim.animIndex        = 1;
            anim.unk_22           = 1;
            _Sprite_Load(&sprites[0], &anim);

            anim.binIden   = &Shop_BinIdentifiers[4];
            anim.unk_18    = 0;
            anim.packIndex = 1;
            anim.animIndex = 0x17;
            anim.unk_22    = 4;
            _Sprite_Load(&sprites[1], &anim);
            return;
        } else {

            itemTotal->visible[0] = TRUE;
            itemTotal->visible[1] = FALSE;
            anim.binIden          = &Shop_BinIdentifiers[12];
            anim.unk_18           = 2;
            anim.packIndex        = args->iconIndex + 1;
            anim.animIndex        = 1;
            anim.unk_22           = 1;
            _Sprite_Load(&sprites[0], &anim);

            anim.unk_22 = 4;
            _Sprite_Load(&sprites[1], &anim);
        }
    }
}

static s32 Shop_itemTotal_Init(TaskPool* pool, Task* task, void* args) {
    Shop_itemTotal*      itemTotal = task->data;
    Shop_itemTotal_Args* taskArgs  = args;

    itemTotal->shop = taskArgs->shop;
    Shop_itemTotal_Load(itemTotal, itemTotal->sprites, taskArgs);
    return 1;
}

static s32 Shop_itemTotal_Update(TaskPool* pool, Task* task, void* args) {
    Shop_itemTotal* itemTotal = task->data;

    for (s32 i = 0; i < 2; i++) {
        Sprite_Update(&itemTotal->sprites[i]);
    }
    return 1;
}

static s32 Shop_itemTotal_Render(TaskPool* pool, Task* task, void* args) {
    Shop_itemTotal* itemTotal = task->data;

    for (s32 i = 0; i < 2; i++) {
        if (itemTotal->visible[i] != 0) {
            Sprite_RenderFrame(&itemTotal->sprites[i]);
        }
    }
    return 1;
}

static s32 Shop_itemTotal_Destroy(TaskPool* pool, Task* task, void* args) {
    Shop_itemTotal* itemTotal = task->data;

    for (s32 i = 0; i < 2; i++) {
        Sprite_Release(&itemTotal->sprites[i]);
    }
    return 1;
}

static s32 Shop_itemTotal_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = Shop_itemTotal_Init,
        .update     = Shop_itemTotal_Update,
        .render     = Shop_itemTotal_Render,
        .cleanup    = Shop_itemTotal_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}

s32 Shop_itemTotal_CreateTask(TaskPool* pool, s32 dataType, u16 cursor, ShopObject* shop) {
    Shop_itemTotal_Args args;

    args.dataType  = dataType;
    args.shop      = shop;
    args.itemID    = shop->slots[shop->selectedSlot].itemID;
    args.category  = shop->slots[shop->selectedSlot].category;
    args.iconIndex = shop->slots[shop->selectedSlot].iconIndex;
    return EasyTask_CreateTask(pool, &Tsk_Shop_itemTotal, NULL, 0, NULL, &args);
}
