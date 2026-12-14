#include "Interface/Screen/Shop.h"

typedef struct {
    /* 0x00 */ Sprite      sprites[2];
    /* 0x80 */ BOOL        visible[2];
    /* 0x88 */ ShopObject* shop;
} Shop_mov; // Size: 0x8C

typedef struct {
    /* 0x00 */ s32         dataType;
    /* 0x04 */ ShopObject* shop;
    /* 0x08 */ u16         itemID;
    /* 0x0A */ u16         category;
    /* 0x0C */ u16         iconIndex;
} Shop_mov_Args;

static SpriteFrameInfo* Shop_mov_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
static s32              Shop_mov_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_Shop_mov = {"Tsk_Shop_mov", Shop_mov_RunTask, sizeof(Shop_mov)};

static const SpriteAnimation Shop_mov_Anim = {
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
    .frameInfoCallback = Shop_mov_GetFrameInfo,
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

static SpriteFrameInfo* Shop_mov_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallbackSorted(sprite, mode, 0x3E8000);
}

static void Shop_mov_Load(Shop_mov* mov, Sprite* sprites, Shop_mov_Args* args) {
    ShopObject* shop = mov->shop;

    SpriteAnimation anim = Shop_mov_Anim;

    if (args->itemID == 0xFFFF) {
        OS_WaitForever();
        return;
    }

    anim.dataType = args->dataType;
    anim.bits_7_9 = 6;
    anim.posX     = shop->touchX;
    anim.posY     = shop->touchY;

    if (args->category == 0) {
        mov->visible[0] = TRUE;
        mov->visible[1] = TRUE;

        anim.binIden   = &Shop_BinIdentifiers[11];
        anim.unk_18    = 2;
        anim.packIndex = args->iconIndex + 1;
        anim.animIndex = 1;
        anim.unk_22    = 1;
        _Sprite_Load(sprites, &anim);

        anim.binIden   = &Shop_BinIdentifiers[4];
        anim.unk_18    = 0;
        anim.packIndex = 1;
        anim.animIndex = 0x17;
        anim.unk_22    = 4;
        _Sprite_Load(&sprites[1], &anim);
    } else {
        mov->visible[0] = TRUE;
        mov->visible[1] = FALSE;

        anim.binIden   = &Shop_BinIdentifiers[12];
        anim.unk_18    = 2;
        anim.packIndex = args->iconIndex + 1;
        anim.animIndex = 1;
        anim.unk_22    = 1;
        _Sprite_Load(sprites, &anim);

        anim.unk_22 = 4;
        _Sprite_Load(&sprites[1], &anim);
    }
}

static s32 Shop_mov_Init(TaskPool* pool, Task* task, void* args) {
    Shop_mov*      mov      = task->data;
    Shop_mov_Args* taskArgs = args;

    mov->shop = taskArgs->shop;
    Shop_mov_Load(mov, mov->sprites, taskArgs);
    return 1;
}

static s32 Shop_mov_Update(TaskPool* pool, Task* task, void* args) {
    Shop_mov*   mov  = task->data;
    ShopObject* shop = mov->shop;

    for (s32 i = 0; i < 2; i++) {
        mov->sprites[i].posX = shop->touchX;
        mov->sprites[i].posY = shop->touchY;
        Sprite_Update(&mov->sprites[i]);
    }

    return 1;
}

static s32 Shop_mov_Render(TaskPool* pool, Task* task, void* args) {
    Shop_mov* mov = task->data;

    for (s32 i = 0; i < 2; i++) {
        if (mov->visible[i] != 0) {
            Sprite_RenderFrame(&mov->sprites[i]);
        }
    }

    return 1;
}

static s32 Shop_mov_Destroy(TaskPool* pool, Task* task, void* args) {
    Shop_mov* mov = task->data;

    for (s32 i = 0; i < 2; i++) {
        Sprite_Release(&mov->sprites[i]);
    }

    return 1;
}

static s32 Shop_mov_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = Shop_mov_Init,
        .update     = Shop_mov_Update,
        .render     = Shop_mov_Render,
        .cleanup    = Shop_mov_Destroy,
    };
    return stages.iter[stage](pool, task, args);
}

s32 Shop_mov_CreateTask(TaskPool* pool, s32 dataType, s32 itemIndex, ShopObject* shop) {
    Shop_mov_Args args;

    args.dataType  = dataType;
    args.shop      = shop;
    args.itemID    = shop->visibleSlots[itemIndex]->itemID;
    args.category  = shop->visibleSlots[itemIndex]->category;
    args.iconIndex = shop->visibleSlots[itemIndex]->iconIndex;

    return EasyTask_CreateTask(pool, &Tsk_Shop_mov, NULL, 0, NULL, &args);
}
