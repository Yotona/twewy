#include "Interface/Screen/Shop.h"
#include "Save/Inventory.h"
#include "Util/SysFont.h"
#include "common_data.h"

typedef struct {
    /* 0x000 */ Sprite      sprites[3];
    /* 0x0C0 */ BOOL        visible;
    /* 0x0C4 */ ShopObject* shop;
    /* 0x0C8 */ SysFont     fonts[3];
    /* 0x23C */ char        unk_23C[0x23E - 0x23C];
#ifdef REGION_USA
    /* 0x23E */ SysCode textBuf[79];
#else
    /* 0x23E */ SysCode textBuf[49];
#endif
    /* 0x2DC */ u16 drawDelay;
    /* 0x2DE */ u16 unk_2DE;
} Shop_window1; // Size: 0x2E0 (JP: 0x2A4)

typedef struct {
    /* 0x0 */ s32         dataType;
    /* 0x4 */ ShopObject* shop;
    /* 0x8 */ char        unk_8[4];
} Shop_window1_Args;

SpriteFrameInfo* Shop_window1_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
void             Shop_window1_Load(Shop_window1* window, Sprite* sprites, Shop_window1_Args* args);
void             Shop_window1_InitFonts(Shop_window1* window);
void             Shop_window1_SetupText(Shop_window1* window);
void             Shop_window1_DrawTextDelayed(Shop_window1* window);
s32              Shop_window1_Init(TaskPool* pool, Task* task, void* args);
s32              Shop_window1_Update(TaskPool* pool, Task* task, void* args);
s32              Shop_window1_Render(TaskPool* pool, Task* task, void* args);
s32              Shop_window1_Destroy(TaskPool* pool, Task* task, void* args);
s32              Shop_window1_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_Shop_window1 = {"Tsk_Shop_window1", Shop_window1_RunTask, sizeof(Shop_window1)};

static const Point Shop_window1_FontPos[3] = {
    {0, 0x06},
    {0, 0x15},
    {0, 0x24},
};

static const SpriteAnimation Shop_window1_Anim = {
    .bits_0_1          = 0,
    .dataType          = 0,
    .bit_6             = 0,
    .bits_7_9          = 5,
    .bits_10_11        = 1,
    .bits_12_13        = 1,
    .bits_14_15        = 0,
    .unk_02            = 0,
    .posX              = 0x50,
    .posY              = 0x50,
    .frameInfoCallback = Shop_window1_GetFrameInfo,
    .callbackArg       = 0,
    .owner             = NULL,
    .binIden           = &Shop_BinIdentifiers[5],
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

SpriteFrameInfo* Shop_window1_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallbackSorted(sprite, mode, 0x3E8000);
}

void Shop_window1_Load(Shop_window1* window, Sprite* sprites, Shop_window1_Args* args) {
    SpriteAnimation anim = Shop_window1_Anim;

    window->visible   = TRUE;
    window->drawDelay = 2;

    anim.dataType  = (u16)args->dataType;
    anim.animIndex = 6;
    anim.posX      = 0x80;
    anim.posY      = 0x60;
    _Sprite_Load(sprites, &anim);

    anim.animIndex = 2;
    anim.posX      = 0x4B;
    anim.posY      = 0x75;
    _Sprite_Load(&sprites[1], &anim);

    anim.posX      = 0xB4;
    anim.posY      = 0x75;
    anim.animIndex = 4;
    _Sprite_Load(&sprites[2], &anim);
}

void Shop_window1_InitFonts(Shop_window1* window) {
    for (u16 i = 0; i < 3; i++) {
        SysFont_Init(&window->fonts[i]);
#ifdef REGION_USA
        SysFont_SetSpacing(&window->fonts[i], TRUE, 0);
#endif
    }
}

void Shop_window1_SetupText(Shop_window1* window) {
    ShopObject* shop       = window->shop;
    const Point fontPos[3] = {Shop_window1_FontPos[0], Shop_window1_FontPos[1], Shop_window1_FontPos[2]};

    for (u16 i = 0; i < 3; i++) {
        SysFont_SetPos(&window->fonts[i], fontPos[i].x, fontPos[i].y);
        SysFont_SetHAlign(&window->fonts[i], 0, 224);
    }

    u16          itemID    = shop->slots[shop->selectedSlot].itemID;
    u16          itemIndex = Inventory_GetCategorizedIndex(itemID);
    ItemCategory category  = Inventory_GetCategory(itemID);
    u32          itemCost  = shop->slots[shop->selectedSlot].cost;
    s32          msgBase;

    if (category == ITEM_CATEGORY_PIN) {
        msgBase = SYSMSG_PIN_NAMES_START;
    } else if (category == ITEM_CATEGORY_THREAD) {
        msgBase = SYSMSG_THREAD_NAMES_START;
    } else if (category == ITEM_CATEGORY_FOOD) {
        msgBase = SYSMSG_FOOD_NAMES_START;
    } else {
        msgBase = SYSMSG_SWAG_NAMES_START;
    }

    SysFont_SetMsg(&window->fonts[0], msgBase + itemIndex);

    if (shop->slots[shop->selectedSlot].isQuest == FALSE) {
        SysCode* fmt;

#ifdef REGION_USA
        if (itemCost < 1000) {
            fmt = SysFont_GetMsgBuf(&window->fonts[1], SYSMSG_SHOP_PRICE_FMT);
            SysFont_Format(window->textBuf, fmt, itemCost);
        } else if (itemCost < 1000000) {
            u32 remainder = itemCost;
            remainder %= 1000;
            u32 hundreds = remainder / 100;
            remainder %= 100;
            u32 tens = remainder / 10;
            remainder %= 10;

            fmt = SysFont_GetMsgBuf(&window->fonts[1], SYSMSG_SHOP_PRICE_THOUSANDS_FMT);
            SysFont_Format(window->textBuf, fmt, itemCost / 1000, hundreds, tens, remainder);
        } else {
            u32 thousands;
            u32 hundreds;
            u32 tens;
            u32 remainder = itemCost;
            u32 hundredThousands;
            u32 tenThousands;

            remainder %= 1000000;
            hundredThousands = remainder / 100000;
            remainder %= 100000;
            tenThousands = remainder / 10000;
            remainder %= 10000;
            thousands = remainder / 1000;
            remainder %= 1000;
            hundreds = remainder / 100;
            remainder %= 100;
            tens = remainder / 10;
            remainder %= 10;

            fmt = SysFont_GetMsgBuf(&window->fonts[1], SYSMSG_SHOP_PRICE_MILLIONS_FMT);
            SysFont_Format(window->textBuf, fmt, itemCost / 1000000, hundredThousands, tenThousands, thousands, hundreds, tens,
                           remainder);
        }
#else
        fmt = SysFont_GetMsgBuf(&window->fonts[1], SYSMSG_SHOP_PRICE_FMT);
        SysFont_Format(window->textBuf, fmt, itemCost);
#endif

        SysFont_SetMsgPtr(&window->fonts[1], window->textBuf);
        Mem_Free(&gDebugHeap, fmt);
        SysFont_SetMsg(&window->fonts[2], SYSMSG_SHOP_BUY_CONFIRM);
        return;
    }

    SysFont_SetMsg(&window->fonts[1], SYSMSG_SHOP_QUEST_ITEM);
    SysFont_SetMsg(&window->fonts[2], SYSMSG_SHOP_TRADE_CONFIRM);
}

void Shop_window1_DrawTextDelayed(Shop_window1* window) {
    if (window->drawDelay == 0) {
        return;
    }

    window->drawDelay--;
    if (window->drawDelay != 0) {
        return;
    }

    SysFont_DrawCurrentToSprite(&window->fonts[0], window->sprites, TRUE);
    SysFont_DrawCurrentToSprite(&window->fonts[1], window->sprites, TRUE);
    SysFont_DrawCurrentToSprite(&window->fonts[2], window->sprites, TRUE);
}

s32 Shop_window1_Init(TaskPool* pool, Task* task, void* args) {
    Shop_window1*      window   = task->data;
    Shop_window1_Args* taskArgs = args;

    window->shop = taskArgs->shop;
    Shop_window1_Load(window, window->sprites, taskArgs);
    Shop_window1_InitFonts(window);
    Shop_window1_SetupText(window);
    return 1;
}

s32 Shop_window1_Update(TaskPool* pool, Task* task, void* args) {
    Shop_window1* window = task->data;
    ShopObject*   shop   = window->shop;

    for (u16 i = 0; i < 2; i++) {
        if (shop->confirmButtons[i] == 1) {
            Shop_SetSpriteFrame(&window->sprites[i + 1], (s16)(i * 2 + 3));
            if (shop->buttonTimer != 0) {
                shop->buttonTimer--;
            } else {
                shop->confirmButtons[i] = 0;
            }
        } else {
            Shop_SetSpriteFrame(&window->sprites[i + 1], (s16)(i * 2 + 2));
        }
    }

    for (u16 i = 0; i < 3; i++) {
        Sprite_Update(&window->sprites[i]);
    }
    return 1;
}

s32 Shop_window1_Render(TaskPool* pool, Task* task, void* args) {
    Shop_window1* window = task->data;

    for (u16 i = 0; i < 3; i++) {
        if (window->visible != 0) {
            Sprite_RenderFrame(&window->sprites[i]);
        }
    }
    Shop_window1_DrawTextDelayed(window);
    return 1;
}

s32 Shop_window1_Destroy(TaskPool* pool, Task* task, void* args) {
    Shop_window1* window = task->data;

    for (u16 i = 0; i < 3; i++) {
        Sprite_Release(&window->sprites[i]);
    }
    SysFont_Destroy(&window->fonts[0]);
    SysFont_Destroy(&window->fonts[1]);
    SysFont_Destroy(&window->fonts[2]);
    return 1;
}

s32 Shop_window1_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = Shop_window1_Init,
        .update     = Shop_window1_Update,
        .render     = Shop_window1_Render,
        .cleanup    = Shop_window1_Destroy,
    };
    return stages.iter[stage](pool, task, args);
}

s32 Shop_window1_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop) {
    Shop_window1_Args args;
    args.dataType = dataType;
    args.shop     = shop;
    return EasyTask_CreateTask(pool, &Tsk_Shop_window1, NULL, 0, NULL, &args);
}