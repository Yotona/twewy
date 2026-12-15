#include "Interface/Screen/Shop.h"
#include "common_data.h"

typedef struct {
    /* 0x00 */ Sprite      sprite;
    /* 0x40 */ s32         visible;
    /* 0x44 */ ShopObject* shop;
} Shop_movShadow; // Size: 0x48

typedef struct {
    /* 0x00 */ s32         dataType;
    /* 0x04 */ ShopObject* shop;
} Shop_movShadow_Args;

static SpriteFrameInfo* Shop_movShadow_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
static s32              Shop_movShadow_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_Shop_movShadow = {"Tsk_Shop_movShadow", Shop_movShadow_RunTask, sizeof(Shop_movShadow)};

static const SpriteAnimation Shop_movShadow_Anim = {
    .bits_0_1          = 2,
    .dataType          = 0,
    .bit_6             = 0,
    .bits_7_9          = 5,
    .bits_10_11        = 0,
    .bits_12_13        = 1,
    .bits_14_15        = 0,
    .unk_02            = 0,
    .posX              = 0x50,
    .posY              = 0x50,
    .frameInfoCallback = Shop_movShadow_GetFrameInfo,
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

static SpriteFrameInfo* Shop_movShadow_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallbackSorted(sprite, mode, 0x3D4000);
}

static void Shop_movShadow_Load(Shop_movShadow* shadow, Sprite* sprite, Shop_movShadow_Args* args) {
    ShopObject*     shop = shadow->shop;
    SpriteAnimation anim = Shop_movShadow_Anim;

    anim.dataType      = args->dataType;
    anim.animIndex     = 36;
    anim.posX          = shop->touchX + 4;
    anim.posY          = shop->touchY + 6;
    anim.unk_02.unk_02 = 1;

    data_0206a890.unk_0C = 20;
    _Sprite_Load(sprite, &anim);
    shadow->visible = 1;
}

static s32 Shop_movShadow_Init(TaskPool* pool, Task* task, void* args) {
    Shop_movShadow*      shadow     = task->data;
    Shop_movShadow_Args* shadowArgs = args;

    shadow->shop = shadowArgs->shop;
    Shop_movShadow_Load(shadow, &shadow->sprite, shadowArgs);
    return 1;
}

static s32 Shop_movShadow_Update(TaskPool* pool, Task* task, void* args) {
    Shop_movShadow* shadow = task->data;
    ShopObject*     shop   = shadow->shop;

    shadow->sprite.posX = shop->touchX + 4;
    shadow->sprite.posY = shop->touchY + 6;
    Sprite_Update(&shadow->sprite);
    return 1;
}

static s32 Shop_movShadow_Render(TaskPool* pool, Task* task, void* args) {
    Shop_movShadow* shadow = task->data;

    if (shadow->visible != 0) {
        Sprite_RenderFrame(&shadow->sprite);
    }
    return 1;
}

static s32 Shop_movShadow_Destroy(TaskPool* pool, Task* task, void* args) {
    Shop_movShadow* shadow = task->data;

    Sprite_Release(&shadow->sprite);
    return 1;
}

static s32 Shop_movShadow_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = Shop_movShadow_Init,
        .update     = Shop_movShadow_Update,
        .render     = Shop_movShadow_Render,
        .cleanup    = Shop_movShadow_Destroy,
    };
    return stages.iter[stage](pool, task, args);
}

s32 Shop_movShadow_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop) {
    Shop_movShadow_Args args;

    args.dataType = dataType;
    args.shop     = shop;
    return EasyTask_CreateTask(pool, &Tsk_Shop_movShadow, NULL, 0, NULL, &args);
}
