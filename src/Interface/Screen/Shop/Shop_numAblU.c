#include "Interface/Screen/Shop.h"

#ifdef REGION_USA
    #define SHOP_NUMABLU_DIGIT_SPACING 6
    #define SHOP_NUMABLU_POS_X         110
    #define SHOP_NUMABLU_SINGLE_SHIFT  -3
    #define SHOP_NUMABLU_SLASH_X       122
#else
    #define SHOP_NUMABLU_DIGIT_SPACING 8
    #define SHOP_NUMABLU_POS_X         100
    #define SHOP_NUMABLU_SINGLE_SHIFT  -4
    #define SHOP_NUMABLU_SLASH_X       116
#endif

typedef struct {
    /* 0x000 */ Sprite      sprites[5];
    /* 0x140 */ BOOL        visible[5];
    /* 0x154 */ ShopObject* shop;
} Shop_numAblU; // Size: 0x158

typedef struct {
    s32         dataType;
    ShopObject* shop;
} Shop_numAblU_Args;

SpriteFrameInfo* Shop_numAblU_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
s32              Shop_numAblU_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_Shop_numAblU = {"Tsk_Shop_numAblU", Shop_numAblU_RunTask, sizeof(Shop_numAblU)};

static const SpriteAnimation Shop_numAblU_Anim = {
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
    .frameInfoCallback = Shop_numAblU_GetFrameInfo,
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

SpriteFrameInfo* Shop_numAblU_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallback(sprite, mode);
}

void Shop_numAblU_UpdateDigits(Shop_numAblU* num) {
    ShopObject* shop = num->shop;
    u32         revealed[2];
    u32         revealable[2];
    s16         revealedX;
    s16         revealableX;
    u16         i;

    u32 revealedCount   = shop->revealedCount;
    u32 revealableCount = shop->revealableCount;

    revealed[0]   = revealedCount / 10;
    revealed[1]   = revealedCount % 10;
    revealable[0] = revealableCount / 10;
    revealable[1] = revealableCount % 10;

    for (i = 0; i < 5; i++) {
        num->visible[i] = TRUE;
    }

    if (revealed[0] == 0) {
        num->visible[0] = FALSE;
        num->visible[1] = TRUE;
        revealedX       = SHOP_NUMABLU_SINGLE_SHIFT;
    } else {
        num->visible[0] = TRUE;
        num->visible[1] = TRUE;
        revealedX       = 0;
    }

    if (revealable[0] == 0) {
        num->visible[3] = FALSE;
        num->visible[4] = TRUE;
        revealableX     = SHOP_NUMABLU_SINGLE_SHIFT;
    } else {
        num->visible[3] = TRUE;
        num->visible[4] = TRUE;
        revealableX     = 0;
    }

    for (i = 0; i < 2; i++) {
        num->sprites[i].posX = revealedX + (i * SHOP_NUMABLU_DIGIT_SPACING + SHOP_NUMABLU_POS_X);
        num->sprites[i].posY = 183;
        Shop_SetSpriteFrame(&num->sprites[i], revealed[i] + 10);
    }

    num->sprites[2].posX = SHOP_NUMABLU_SLASH_X;
    num->sprites[2].posY = 183;
    Shop_SetSpriteFrame(&num->sprites[2], 22);

    for (i = 0; i < 2; i++) {
        num->sprites[i + 3].posX = revealableX + ((i + 3) * SHOP_NUMABLU_DIGIT_SPACING + SHOP_NUMABLU_POS_X);
        num->sprites[i + 3].posY = 183;
        Shop_SetSpriteFrame(&num->sprites[i + 3], revealable[i] + 10);
    }
}

void Shop_numAblU_Load(Shop_numAblU* num, Sprite* sprites, Shop_numAblU_Args* numArgs) {
    ShopObject*     shop = num->shop;
    SpriteAnimation anim = Shop_numAblU_Anim;
    u32             revealed[2];
    u32             revealable[2];
    s32             revealableX;
    s32             revealedX;
    u16             i;

    anim.dataType = numArgs->dataType;

    u32 revealedCount   = shop->revealedCount;
    u32 revealableCount = shop->revealableCount;

    revealed[0]   = revealedCount / 10;
    revealed[1]   = revealedCount % 10;
    revealable[0] = revealableCount / 10;
    revealable[1] = revealableCount % 10;

    for (i = 0; i < 5; i++) {
        num->visible[i] = TRUE;
    }

    if (revealed[0] == 0) {
        num->visible[0] = FALSE;
        num->visible[1] = TRUE;
        revealedX       = SHOP_NUMABLU_SINGLE_SHIFT;
    } else {
        num->visible[0] = TRUE;
        num->visible[1] = TRUE;
        revealedX       = 0;
    }

    if (revealable[0] == 0) {
        num->visible[3] = FALSE;
        num->visible[4] = TRUE;
        revealableX     = SHOP_NUMABLU_SINGLE_SHIFT;
    } else {
        num->visible[3] = TRUE;
        num->visible[4] = TRUE;
        revealableX     = 0;
    }

    for (i = 0; i < 2; i++) {
        anim.animIndex = revealed[i] + 10;
        anim.posX      = revealedX + (i * SHOP_NUMABLU_DIGIT_SPACING + SHOP_NUMABLU_POS_X);
        anim.posY      = 183;
        _Sprite_Load(&sprites[i], &anim);
    }

    anim.animIndex = 22;
    anim.posX      = SHOP_NUMABLU_SLASH_X;
    anim.posY      = 183;
    _Sprite_Load(&sprites[2], &anim);

    for (i = 0; i < 2; i++) {
        anim.animIndex = revealable[i] + 10;
        anim.posX      = revealableX + ((i + 3) * SHOP_NUMABLU_DIGIT_SPACING + SHOP_NUMABLU_POS_X);
        anim.posY      = 183;
        _Sprite_Load(&sprites[i + 3], &anim);
    }
}

s32 Shop_numAblU_Init(TaskPool* pool, Task* task, void* args) {
    Shop_numAblU*      num     = task->data;
    Shop_numAblU_Args* numArgs = args;

    num->shop = numArgs->shop;
    Shop_numAblU_Load(num, num->sprites, numArgs);
    return 1;
}

s32 Shop_numAblU_Update(TaskPool* pool, Task* task, void* args) {
    Shop_numAblU* num = task->data;

    Shop_numAblU_UpdateDigits(num);
    for (s32 i = 0; i < 5; i++) {
        Sprite_Update(&num->sprites[i]);
    }
    return 1;
}

s32 Shop_numAblU_Render(TaskPool* pool, Task* task, void* args) {
    Shop_numAblU* num = task->data;

    for (s32 i = 0; i < 5; i++) {
        if (num->visible[i]) {
            Sprite_RenderFrame(&num->sprites[i]);
        }
    }
    return 1;
}

s32 Shop_numAblU_Destroy(TaskPool* pool, Task* task, void* args) {
    Shop_numAblU* num = task->data;

    for (s32 i = 0; i < 5; i++) {
        Sprite_Release(&num->sprites[i]);
    }
    return 1;
}

s32 Shop_numAblU_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = Shop_numAblU_Init,
        .update     = Shop_numAblU_Update,
        .render     = Shop_numAblU_Render,
        .cleanup    = Shop_numAblU_Destroy,
    };
    return stages.iter[stage](pool, task, args);
}

s32 Shop_numAblU_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop) {
    Shop_numAblU_Args args;
    args.dataType = dataType;
    args.shop     = shop;
    return EasyTask_CreateTask(pool, &Tsk_Shop_numAblU, NULL, 0, NULL, &args);
}
