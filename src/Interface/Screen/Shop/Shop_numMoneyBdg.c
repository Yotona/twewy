#include "Interface/Screen/Shop.h"

// JP has no thousands separators: only the yen sign and seven digits.
#ifdef REGION_USA
    #define SHOP_NUMMONEYBDG_SPRITE_COUNT 10
#else
    #define SHOP_NUMMONEYBDG_SPRITE_COUNT 8
#endif

typedef struct {
    /* 0x000 */ Sprite      sprites[SHOP_NUMMONEYBDG_SPRITE_COUNT];
    /* 0x280 */ BOOL        visible[SHOP_NUMMONEYBDG_SPRITE_COUNT];
    /* 0x2A8 */ ShopObject* shop;
    /* 0x2AC */ u8          digitCount;
    /* 0x2AD */ char        unk_2AD[0x2B0 - 0x2AD];
} Shop_numMoneyBdg; // Size: 0x2B0 (JP: 0x228)

typedef struct {
    /* 0x0 */ s32         dataType;
    /* 0x4 */ ShopObject* shop;
} Shop_numMoneyBdg_Args;

static SpriteFrameInfo* Shop_numMoneyBdg_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
static s32              Shop_numMoneyBdg_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_Shop_numMoneyBdg = {"Tsk_Shop_numMoneyBdg", Shop_numMoneyBdg_RunTask, sizeof(Shop_numMoneyBdg)};

static const SpriteAnimation Shop_numMoneyBdg_Anim = {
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
    .frameInfoCallback = Shop_numMoneyBdg_GetFrameInfo,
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

static void Shop_numMoneyBdg_CalcDigits(Shop_numMoneyBdg* numMoney, u32* digits) {
    ShopObject* shop = numMoney->shop;
    u32         remainder;
    s32         i;

    if (shop->slots[shop->selectedSlot].isQuest == FALSE) {
        remainder = shop->slots[shop->selectedSlot].cost;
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

        for (i = 0; i < SHOP_NUMMONEYBDG_SPRITE_COUNT; i++) {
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
        if (shop->slots[shop->selectedSlot].cost < 1000000) {
            numMoney->visible[8] = FALSE;
            if (shop->slots[shop->selectedSlot].cost < 1000) {
                numMoney->visible[9] = FALSE;
            }
        }
#endif
    } else {
        for (i = 0; i < SHOP_NUMMONEYBDG_SPRITE_COUNT; i++) {
            numMoney->visible[i] = FALSE;
        }

        for (i = 0; i < 7; i++) {
            digits[i] = 0;
        }
    }
}

static void Shop_numMoneyBdg_UpdateDigits(Shop_numMoneyBdg* numMoney) {
    u32 digits[7];

    Shop_numMoneyBdg_CalcDigits(numMoney, digits);
    for (u16 i = 0; i < 7; i++) {
        Shop_SetSpriteFrame(&numMoney->sprites[i + 1], (s16)(digits[i] + 0x12));
    }
#ifndef REGION_USA
    numMoney->sprites[0].posX = (7 - numMoney->digitCount) * 8 + 187;
#endif
}

static SpriteFrameInfo* Shop_numMoneyBdg_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallback(sprite, mode);
}

static void Shop_numMoneyBdg_Load(Shop_numMoneyBdg* numMoney, Sprite* sprites, Shop_numMoneyBdg_Args* args) {
    SpriteAnimation anim = Shop_numMoneyBdg_Anim;

    u32 digits[7];
#ifdef REGION_USA
    Point positions[5] = {
        {-10,  0},
        { 10, 16},
        { 22, 32},
        { 38, 44},
        {  5, 27},
    };
#endif

    anim.dataType = args->dataType;

    Shop_numMoneyBdg_CalcDigits(numMoney, digits);

#ifdef REGION_USA
    anim.animIndex = 0x1C;
    anim.posX      = positions[0].x + 202;
    anim.posY      = 0x77;
    _Sprite_Load(&sprites[0], &anim);

    for (u16 i = 0; i < 7; i++) {
        anim.animIndex = digits[i] + 18;
        anim.posX      = ((s16*)positions)[i + 1] + 202;
        anim.posY      = 0x77;
        _Sprite_Load(&sprites[i + 1], &anim);
    }

    anim.animIndex = 0x44;
    anim.posX      = positions[4].x + 202;
    anim.posY      = 0x77;
    _Sprite_Load(&sprites[8], &anim);

    anim.animIndex = 0x44;
    anim.posX      = positions[4].y + 202;
    anim.posY      = 0x77;
    _Sprite_Load(&sprites[9], &anim);
#else
    // The yen sign sits just left of the first visible digit.
    anim.animIndex = 28;
    anim.posX      = (7 - numMoney->digitCount) * 8 + 187;
    anim.posY      = 119;
    _Sprite_Load(&sprites[0], &anim);

    for (u16 i = 0; i < 7; i++) {
        anim.animIndex = digits[i] + 18;
        anim.posX      = i * 8 + 195;
        anim.posY      = 119;
        _Sprite_Load(&sprites[i + 1], &anim);
    }
#endif
}

static s32 Shop_numMoneyBdg_Init(TaskPool* pool, Task* task, void* args) {
    Shop_numMoneyBdg*      money     = task->data;
    Shop_numMoneyBdg_Args* moneyArgs = args;

    money->shop = moneyArgs->shop;
    Shop_numMoneyBdg_Load(money, money->sprites, moneyArgs);
    return 1;
}

static s32 Shop_numMoneyBdg_Update(TaskPool* pool, Task* task, void* args) {
    Shop_numMoneyBdg* money = task->data;
    s32               i;

    Shop_numMoneyBdg_UpdateDigits(money);
    for (i = 0; i < SHOP_NUMMONEYBDG_SPRITE_COUNT; i++) {
        Sprite_Update(&money->sprites[i]);
    }
    return 1;
}

static s32 Shop_numMoneyBdg_Render(TaskPool* pool, Task* task, void* args) {
    Shop_numMoneyBdg* money = task->data;
    s32               i;

    for (i = 0; i < SHOP_NUMMONEYBDG_SPRITE_COUNT; i++) {
        if (money->visible[i] != 0) {
            Sprite_RenderFrame(&money->sprites[i]);
        }
    }
    return 1;
}

static s32 Shop_numMoneyBdg_Destroy(TaskPool* pool, Task* task, void* args) {
    Shop_numMoneyBdg* money = task->data;

    for (s32 i = 0; i < SHOP_NUMMONEYBDG_SPRITE_COUNT; i++) {
        Sprite_Release(&money->sprites[i]);
    }
    return 1;
}

static s32 Shop_numMoneyBdg_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = Shop_numMoneyBdg_Init,
        .update     = Shop_numMoneyBdg_Update,
        .render     = Shop_numMoneyBdg_Render,
        .cleanup    = Shop_numMoneyBdg_Destroy,
    };
    return stages.iter[stage](pool, task, args);
}

s32 Shop_numMoneyBdg_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop) {
    Shop_numMoneyBdg_Args args;

    args.dataType = dataType;
    args.shop     = shop;
    return EasyTask_CreateTask(pool, &Tsk_Shop_numMoneyBdg, NULL, 0, NULL, &args);
}
