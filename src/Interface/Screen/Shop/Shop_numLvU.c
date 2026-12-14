#include "Interface/Screen/Shop.h"

#ifdef REGION_USA
    #define SHOP_NUMLVU_DIGIT_SPACING 6
    #define SHOP_NUMLVU_POS_X         31
    #define SHOP_NUMLVU_SINGLE_SHIFT  -3
#else
    #define SHOP_NUMLVU_DIGIT_SPACING 8
    #define SHOP_NUMLVU_POS_X         32
    #define SHOP_NUMLVU_SINGLE_SHIFT  -4
#endif

typedef struct {
    /* 0x00 */ Sprite      sprites[2];
    /* 0x80 */ BOOL        visible[2];
    /* 0x88 */ ShopObject* shop;
} Shop_numLvU; // Size: 0x8C

typedef struct {
    /* 0x0 */ s32         dataType;
    /* 0x4 */ ShopObject* shop;
    /* 0x8 */ u16         level;
} Shop_numLvU_Args;

static SpriteFrameInfo* Shop_numLvU_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
static s32              Shop_numLvU_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_Shop_numLvU = {"Tsk_Shop_numLvU", Shop_numLvU_RunTask, sizeof(Shop_numLvU)};

static const SpriteAnimation Shop_numLvU_Anim = {
    .bits_0_1          = 1,
    .dataType          = 0,
    .bit_6             = 0,
    .bits_7_9          = 5,
    .bits_10_11        = 0,
    .bits_12_13        = 1,
    .bits_14_15        = 0,
    .unk_02.raw        = 0x400,
    .posX              = 0x50,
    .posY              = 0x50,
    .frameInfoCallback = Shop_numLvU_GetFrameInfo,
    .callbackArg       = 0,
    .owner             = NULL,
    .binIden           = &Shop_BinIdentifiers[8],
    .unk_18            = 0,
    .packIndex         = 0,
    .unk_1C            = 1,
    .unk_1E            = 0,
    .unk_20            = 4,
    .unk_22            = 2,
    .unk_24            = 0,
    .unk_26            = 2,
    .unk_28            = 3,
    .animIndex         = 1,
};

static void Shop_numLvU_UpdateDigits(Shop_numLvU* num) {
    u32 value = num->shop->level;
    u32 digit[2];
    s16 offsetX;
    u16 i;

    digit[0] = value / 10;
    digit[1] = value % 10;

    for (i = 0; i < 2; i++) {
        num->visible[i] = TRUE;
    }

    if (digit[0] == 0) {
        num->visible[0] = FALSE;
        num->visible[1] = TRUE;
        offsetX         = SHOP_NUMLVU_SINGLE_SHIFT;
    } else {
        num->visible[0] = TRUE;
        num->visible[1] = TRUE;
        offsetX         = 0;
    }

    for (i = 0; i < 2; i++) {
        num->sprites[i].posX = offsetX + (i * SHOP_NUMLVU_DIGIT_SPACING + SHOP_NUMLVU_POS_X);
        num->sprites[i].posY = 183;
        Shop_SetSpriteFrame(&num->sprites[i], digit[i] + 10);
    }
}

static SpriteFrameInfo* Shop_numLvU_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallback(sprite, mode);
}

static void Shop_numLvU_Load(Shop_numLvU* num, Sprite* sprites, Shop_numLvU_Args* args) {
    SpriteAnimation anim = Shop_numLvU_Anim;
    anim.dataType        = args->dataType;

    u32 digit[2];
    s32 offsetX;
    u32 value = args->level;

    digit[0] = value / 10;
    digit[1] = value % 10;

    for (u16 i = 0; i < 2; i++) {
        num->visible[i] = TRUE;
    }

    if (digit[0] == 0) {
        num->visible[0] = FALSE;
        num->visible[1] = TRUE;
        offsetX         = SHOP_NUMLVU_SINGLE_SHIFT;
    } else {
        num->visible[0] = TRUE;
        num->visible[1] = TRUE;
        offsetX         = 0;
    }

    for (u16 i = 0; i < 2; i++) {
        anim.animIndex = digit[i] + 10;
        anim.posX      = offsetX + (i * SHOP_NUMLVU_DIGIT_SPACING + SHOP_NUMLVU_POS_X);
        anim.posY      = 183;
        _Sprite_Load(&sprites[i], &anim);
    }
}

static s32 Shop_numLvU_Init(TaskPool* pool, Task* task, void* args) {
    Shop_numLvU*      num     = task->data;
    Shop_numLvU_Args* numArgs = args;

    num->shop = numArgs->shop;
    Shop_numLvU_Load(num, num->sprites, numArgs);
    return 1;
}

static s32 Shop_numLvU_Update(TaskPool* pool, Task* task, void* args) {
    Shop_numLvU* num = task->data;

    Shop_numLvU_UpdateDigits(num);
    for (s32 i = 0; i < 2; i++) {
        Sprite_Update(&num->sprites[i]);
    }
    return 1;
}

static s32 Shop_numLvU_Render(TaskPool* pool, Task* task, void* args) {
    Shop_numLvU* num = task->data;

    for (s32 i = 0; i < 2; i++) {
        if (num->visible[i]) {
            Sprite_RenderFrame(&num->sprites[i]);
        }
    }
    return 1;
}

static s32 Shop_numLvU_Destroy(TaskPool* pool, Task* task, void* args) {
    Shop_numLvU* num = task->data;

    for (s32 i = 0; i < 2; i++) {
        Sprite_Release(&num->sprites[i]);
    }
    return 1;
}

static s32 Shop_numLvU_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = Shop_numLvU_Init,
        .update     = Shop_numLvU_Update,
        .render     = Shop_numLvU_Render,
        .cleanup    = Shop_numLvU_Destroy,
    };
    return stages.iter[stage](pool, task, args);
}

s32 Shop_numLvU_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop) {
    Shop_numLvU_Args args;

    args.dataType = dataType;
    args.shop     = shop;
    args.level    = shop->level;

    return EasyTask_CreateTask(pool, &Tsk_Shop_numLvU, NULL, 0, NULL, &args);
}
