#include "Interface/Screen/Shop.h"

// JP has no thousands separators: only the yen sign and seven digits.
#ifdef REGION_USA
    #define SHOP_NUMMONEYNEK_SPRITE_COUNT 10
#else
    #define SHOP_NUMMONEYNEK_SPRITE_COUNT 8
#endif

typedef struct {
    /* 0x000 */ Sprite      sprites[SHOP_NUMMONEYNEK_SPRITE_COUNT];
    /* 0x280 */ BOOL        visible[SHOP_NUMMONEYNEK_SPRITE_COUNT];
    /* 0x2A8 */ ShopObject* shop;
    /* 0x2AC */ u8          digitCount;
    /* 0x2AD */ char        unk_2AD[0x2B0 - 0x2AD];
} Shop_numMoneyNek; // Size: 0x2B0 (JP: 0x228)

typedef struct {
    /* 0x0 */ s32         dataType;
    /* 0x4 */ ShopObject* shop;
    /* 0x8 */ u32         money;
} Shop_numMoneyNek_Args;

SpriteFrameInfo* Shop_numMoneyNek_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
s32              Shop_numMoneyNek_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_Shop_numMoneyNek = {"Tsk_Shop_numMoneyNek", Shop_numMoneyNek_RunTask, sizeof(Shop_numMoneyNek)};

static const SpriteAnimation Shop_numMoneyNek_Anim = {
    .bits_0_1          = 0,
    .dataType          = 0,
    .bit_6             = 0,
    .bits_7_9          = 5,
    .bits_10_11        = 0,
    .bits_12_13        = 1,
    .bits_14_15        = 0,
    .unk_02.raw        = 0x800,
    .posX              = 0x50,
    .posY              = 0x50,
    .frameInfoCallback = Shop_numMoneyNek_GetFrameInfo,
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

void Shop_numMoneyNek_CalcDigits(Shop_numMoneyNek* numMoney, u32 value, u32* digits) {
    u32 remainder;
    s32 i;

    remainder = value;
    digits[0] = remainder / 1000000;
    remainder %= 1000000;
    digits[1] = remainder / 100000;
    remainder %= 100000;
    digits[2] = remainder / 10000;
    remainder %= 10000;
    digits[3] = remainder / 1000;
    remainder %= 1000;
    digits[4] = remainder / 100;
    remainder %= 100;
    digits[5] = remainder / 10;
    digits[6] = remainder % 10;

    for (i = 0; i < SHOP_NUMMONEYNEK_SPRITE_COUNT; i++) {
        numMoney->visible[i] = TRUE;
    }

    numMoney->digitCount = 7;
    for (i = 0; i < 6; i++) {
        if (digits[i] != 0) {
            break;
        }
        numMoney->visible[i + 1] = FALSE;
        numMoney->digitCount--;
    }

#ifdef REGION_USA
    if (value < 1000000) {
        numMoney->visible[8] = FALSE;
        if (value < 1000) {
            numMoney->visible[9] = FALSE;
        }
    }
#endif
}

void Shop_numMoneyNek_UpdateDigits(Shop_numMoneyNek* numMoney) {
    u32 digits[7];
    u16 i;

    Shop_numMoneyNek_CalcDigits(numMoney, numMoney->shop->money, digits);
    for (i = 0; i < 7; i++) {
        Shop_SetSpriteFrame(&numMoney->sprites[i + 1], (s16)(digits[i] + 0x1D));
    }
}

SpriteFrameInfo* Shop_numMoneyNek_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallback(sprite, mode);
}

void Shop_numMoneyNek_Load(Shop_numMoneyNek* numMoney, Sprite* sprites, Shop_numMoneyNek_Args* numMoneyArgs) {
    SpriteAnimation anim = Shop_numMoneyNek_Anim;

#ifdef REGION_USA
    Point positions[5] = {
        {-10,  0},
        { 10, 16},
        { 22, 32},
        { 38, 44},
        {  5, 27},
    };
#endif
    u32 digits[7];

    anim.dataType = numMoneyArgs->dataType;

    Shop_numMoneyNek_CalcDigits(numMoney, numMoneyArgs->money, digits);

#ifdef REGION_USA
    anim.animIndex = 39;
    anim.posX      = positions[0].x + 147;
    anim.posY      = 9;
    _Sprite_Load(&sprites[0], &anim);

    for (u16 i = 0; i < 7; i++) {
        anim.animIndex = digits[i] + 29;
        anim.posX      = ((s16*)positions)[i + 1] + 147;
        anim.posY      = 9;
        _Sprite_Load(&sprites[i + 1], &anim);
    }

    anim.animIndex = 69;
    anim.posX      = positions[4].x + 147;
    anim.posY      = 9;
    _Sprite_Load(&sprites[8], &anim);

    anim.animIndex = 69;
    anim.posX      = positions[4].y + 147;
    anim.posY      = 9;
    _Sprite_Load(&sprites[9], &anim);
#else
    anim.animIndex = 39;
    anim.posX      = 132;
    anim.posY      = 9;
    _Sprite_Load(&sprites[0], &anim);

    for (u16 i = 0; i < 7; i++) {
        anim.animIndex = digits[i] + 29;
        anim.posX      = i * 8 + 140;
        anim.posY      = 9;
        _Sprite_Load(&sprites[i + 1], &anim);
    }
#endif
}

s32 Shop_numMoneyNek_Init(TaskPool* pool, Task* task, void* args) {
    Shop_numMoneyNek*      numMoney = task->data;
    Shop_numMoneyNek_Args* taskArgs = args;

    numMoney->shop = taskArgs->shop;
    Shop_numMoneyNek_Load(numMoney, numMoney->sprites, taskArgs);
    return 1;
}

s32 Shop_numMoneyNek_Update(TaskPool* pool, Task* task, void* args) {
    Shop_numMoneyNek* numMoney = task->data;
    s32               i;

    Shop_numMoneyNek_UpdateDigits(numMoney);
    i = 0;
    do {
        Sprite_Update(&numMoney->sprites[i]);
        i += 1;
    } while (i < SHOP_NUMMONEYNEK_SPRITE_COUNT);
    return 1;
}

s32 Shop_numMoneyNek_Render(TaskPool* pool, Task* task, void* args) {
    Shop_numMoneyNek* numMoney = task->data;
    s32               i;

    i = 0;
    do {
        if (numMoney->visible[i] != 0) {
            Sprite_RenderFrame(&numMoney->sprites[i]);
        }
        i += 1;
    } while (i < SHOP_NUMMONEYNEK_SPRITE_COUNT);
    return 1;
}

s32 Shop_numMoneyNek_Destroy(TaskPool* pool, Task* task, void* args) {
    Shop_numMoneyNek* numMoney = task->data;
    s32               i;

    i = 0;
    do {
        Sprite_Release(&numMoney->sprites[i]);
        i += 1;
    } while (i < SHOP_NUMMONEYNEK_SPRITE_COUNT);
    return 1;
}

s32 Shop_numMoneyNek_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = Shop_numMoneyNek_Init,
        .update     = Shop_numMoneyNek_Update,
        .render     = Shop_numMoneyNek_Render,
        .cleanup    = Shop_numMoneyNek_Destroy,
    };
    return stages.iter[stage](pool, task, args);
}

s32 Shop_numMoneyNek_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop) {
    Shop_numMoneyNek_Args args;

    args.dataType = dataType;
    args.shop     = shop;
    args.money    = shop->money;
    return EasyTask_CreateTask(pool, &Tsk_Shop_numMoneyNek, NULL, 0, NULL, &args);
}
