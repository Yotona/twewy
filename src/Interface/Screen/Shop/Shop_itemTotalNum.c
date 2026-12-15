#include "Interface/Screen/Shop.h"
#include "Save/Inventory.h"

typedef struct {
    /* 0x000 */ Sprite      sprites[4];
    /* 0x100 */ BOOL        visible[4];
    /* 0x110 */ ShopObject* shop;
    /* 0x114 */ u8          digitCount;
    /* 0x115 */ char        unk_115[0x118 - 0x115];
} Shop_itemTotalNum; // Size: 0x118

typedef struct {
    /* 0x00 */ s32         dataType;
    /* 0x04 */ ShopObject* shop;
} Shop_itemTotalNum_Args;

static SpriteFrameInfo* Shop_itemTotalNum_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
static s32              Shop_itemTotalNum_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_Shop_itemTotalNum = {"Tsk_Shop_itemTotalNum", Shop_itemTotalNum_RunTask,
                                                 sizeof(Shop_itemTotalNum)};

static const SpriteAnimation Shop_itemTotalNum_Anim = {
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
    .frameInfoCallback = Shop_itemTotalNum_GetFrameInfo,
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

static void Shop_itemTotalNum_CalcDigits(Shop_itemTotalNum* totalNum, s32 count, u16* digits) {
    s32 value = count;
    u16 remainder;

    digits[0] = value / 100;
    remainder = value % 100;
    digits[1] = remainder / 10;
    digits[2] = remainder % 10;

    for (s32 i = 0; i < 4; i++) {
        totalNum->visible[i] = TRUE;
    }

    totalNum->digitCount = 3;

    for (s32 i = 0; i < 2; i++) {
        if (digits[i] != 0) {
            return;
        }
        totalNum->visible[i + 1] = FALSE;
        totalNum->digitCount--;
    }
}

static SpriteFrameInfo* Shop_itemTotalNum_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallbackSorted(sprite, mode, 0x398000);
}

static void Shop_itemTotalNum_Load(Shop_itemTotalNum* totalNum, Sprite* sprites, Shop_itemTotalNum_Args* args) {
    ShopObject* shop = totalNum->shop;

    SpriteAnimation anim = Shop_itemTotalNum_Anim;
    u16             digits[3];

    anim.dataType = args->dataType;

    Shop_itemTotalNum_CalcDigits(totalNum, Inventory_GetOwnedCount(shop->slots[shop->selectedSlot].itemID), digits);

    anim.animIndex = 0x0C;
    anim.posX      = ((3 - totalNum->digitCount) * 4) + 0xEF;
    anim.posY      = 0x67;
    _Sprite_Load(&sprites[0], &anim);

    for (s32 i = 0, posX = 0xEF; i < 3; i++, posX += 4) {
        anim.animIndex = digits[i] + 1;
        anim.posX      = posX;
        anim.posY      = 0x67;
        _Sprite_Load(&sprites[i + 1], &anim);
    }
}

static s32 Shop_itemTotalNum_Init(TaskPool* pool, Task* task, void* args) {
    Shop_itemTotalNum*      totalNum = task->data;
    Shop_itemTotalNum_Args* taskArgs = args;

    totalNum->shop = taskArgs->shop;
    Shop_itemTotalNum_Load(totalNum, totalNum->sprites, taskArgs);
    return 1;
}

static s32 Shop_itemTotalNum_Update(TaskPool* pool, Task* task, void* args) {
    Shop_itemTotalNum* totalNum = task->data;

    for (s32 i = 0; i < 4; i++) {
        Sprite_Update(&totalNum->sprites[i]);
    }
    return 1;
}

static s32 Shop_itemTotalNum_Render(TaskPool* pool, Task* task, void* args) {
    Shop_itemTotalNum* totalNum = task->data;

    for (s32 i = 0; i < 4; i++) {
        if (totalNum->visible[i] != 0) {
            Sprite_RenderFrame(&totalNum->sprites[i]);
        }
    }
    return 1;
}

static s32 Shop_itemTotalNum_Destroy(TaskPool* pool, Task* task, void* args) {
    Shop_itemTotalNum* totalNum = task->data;

    for (s32 i = 0; i < 4; i++) {
        Sprite_Release(&totalNum->sprites[i]);
    }
    return 1;
}

static s32 Shop_itemTotalNum_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = Shop_itemTotalNum_Init,
        .update     = Shop_itemTotalNum_Update,
        .render     = Shop_itemTotalNum_Render,
        .cleanup    = Shop_itemTotalNum_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}

s32 Shop_itemTotalNum_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop) {
    Shop_itemTotalNum_Args args;

    args.dataType = dataType;
    args.shop     = shop;
    return EasyTask_CreateTask(pool, &Tsk_Shop_itemTotalNum, NULL, 0, NULL, &args);
}
