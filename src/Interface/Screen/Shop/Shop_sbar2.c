#include "Interface/Screen/Shop.h"

#include "Engine/EasyTask.h"

typedef struct {
    /* 0x00 */ Sprite      sprites[3];
    /* 0xC0 */ char        unk_C0[0xC4 - 0xC0];
    /* 0xC4 */ ShopObject* shop;
    /* 0xC8 */ u16         prevValue;
    /* 0xCA */ u16         unk_CA;
} Shop_sbar2; // Size: 0xCC

typedef struct {
    /* 0x0 */ s32         dataType;
    /* 0x4 */ ShopObject* shop;
} Shop_sbar2_Args;

static SpriteFrameInfo* Shop_sbar2_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
static s32              Shop_sbar2_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_Shop_sbar2 = {"Tsk_Shop_sbar2", Shop_sbar2_RunTask, sizeof(Shop_sbar2)};

static const SpriteAnimation Shop_sbar2_Anim = {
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
    .frameInfoCallback = Shop_sbar2_GetFrameInfo,
    .callbackArg       = 0,
    .owner             = NULL,
    .binIden           = &Shop_BinIdentifiers[3],
    .unk_18            = 0,
    .packIndex         = 0,
    .unk_1C            = 1,
    .unk_1E            = 0,
    .unk_20            = 4,
    .unk_22            = 3,
    .unk_24            = 0,
    .unk_26            = 2,
    .unk_28            = 3,
    .animIndex         = 1,
};

static SpriteFrameInfo* Shop_sbar2_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallback(sprite, mode);
}

static void Shop_sbar2_Load(Sprite* sprites, Shop_sbar2_Args* args) {
    SpriteAnimation anim = Shop_sbar2_Anim;

    anim.dataType = args->dataType;

    anim.animIndex = 0x2E;
    anim.posX      = 0xD1;
    anim.posY      = 0x5F;
    _Sprite_Load(&sprites[0], &anim);

    anim.animIndex = 0x2B;
    anim.posX      = 0xD1;
    anim.posY      = 0x1D;
    _Sprite_Load(&sprites[1], &anim);

    anim.animIndex = 0x2C;
    anim.posX      = 0xD1;
    anim.posY      = 0x66;
    _Sprite_Load(&sprites[2], &anim);
}

static s32 Shop_sbar2_Init(TaskPool* pool, Task* task, void* args) {
    Shop_sbar2_Args* sbarArgs = args;
    ShopObject*      shop     = sbarArgs->shop;

    Shop_sbar2* sbar = task->data;

    sbar->shop      = shop;
    sbar->prevValue = shop->scrollTop;
    Shop_sbar2_Load(sbar->sprites, sbarArgs);
    return 1;
}

static s32 Shop_sbar2_Update(TaskPool* pool, Task* task, void* args) {
    Shop_sbar2* sbar = task->data;

    for (s32 i = 0; i < 3; i++) {
        Sprite_Update(&sbar->sprites[i]);
    }
    return 1;
}

static s32 Shop_sbar2_Render(TaskPool* pool, Task* task, void* args) {
    Shop_sbar2* sbar = task->data;

    for (s32 i = 0; i < 3; i++) {
        Sprite_RenderFrame(&sbar->sprites[i]);
    }
    return 1;
}

static s32 Shop_sbar2_Destroy(TaskPool* pool, Task* task, void* args) {
    Shop_sbar2* sbar = task->data;

    for (s32 i = 0; i < 3; i++) {
        Sprite_Release(&sbar->sprites[i]);
    }
    return 1;
}

static s32 Shop_sbar2_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = Shop_sbar2_Init,
        .update     = Shop_sbar2_Update,
        .render     = Shop_sbar2_Render,
        .cleanup    = Shop_sbar2_Destroy,
    };
    return stages.iter[stage](pool, task, args);
}

s32 Shop_sbar2_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop) {
    Shop_sbar2_Args args;

    args.dataType = dataType;
    args.shop     = shop;
    return EasyTask_CreateTask(pool, &Tsk_Shop_sbar2, NULL, 0, NULL, &args);
}
