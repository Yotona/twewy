#include "Interface/Screen/Shop.h"
#include "Save/Inventory.h"
#include "Util/SysFont.h"

typedef struct {
    /* 0x000 */ Sprite      sprite;
    /* 0x040 */ BOOL        visible;
    /* 0x044 */ ShopObject* shop;
    /* 0x048 */ SysFont     fonts[2];
    /* 0x140 */ char        unk_140[0x142 - 0x140];
#ifdef REGION_USA
    /* 0x142 */ SysCode textBuf[199];
#else
    /* 0x142 */ SysCode textBuf[79];
#endif
    /* 0x2D0 */ u16 drawDelay;
    /* 0x2D2 */ u16 textMode; // 1: both fonts draw their messages, 2: the second font draws textBuf
} Shop_window0;               // Size: 0x2D4 (JP: 0x1E4)

typedef struct {
    /* 0x0 */ s32         dataType;
    /* 0x4 */ ShopObject* shop;
    /* 0x8 */ char        unk_8[4];
} Shop_window0_Args;

SpriteFrameInfo* Shop_window0_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
s32              Shop_window0_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const SpriteAnimation Shop_window0_Anim = {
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
    .frameInfoCallback = Shop_window0_GetFrameInfo,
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

SpriteFrameInfo* Shop_window0_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallbackSorted(sprite, mode, 0x3E8000);
}

void Shop_window0_Load(Shop_window0* window, Sprite* sprite, Shop_window0_Args* windowArgs) {
    SpriteAnimation anim = Shop_window0_Anim;

    window->visible   = TRUE;
    window->drawDelay = 2;
    window->textMode  = 2;

    anim.dataType = windowArgs->dataType;
    anim.posX     = 0x80;
#ifdef REGION_USA
    anim.posY = 0x98;
#else
    anim.posY = 0x60;
#endif
    anim.animIndex = 1;
    _Sprite_Load(sprite, &anim);
}

void Shop_window0_InitFonts(Shop_window0* window) {
    SysFont_Init(&window->fonts[0]);
    SysFont_Init(&window->fonts[1]);
#ifdef REGION_USA
    SysFont_SetSpacing(&window->fonts[0], TRUE, 0);
    SysFont_SetSpacing(&window->fonts[1], TRUE, 0);
#endif
}

void Shop_window0_SetupLevelUpText(Shop_window0* window) {
    ShopObject* shop       = window->shop;
    const Point fontPos[2] = {
        {24, 27},
        { 0, 42}
    };

    for (u16 i = 0; i < 2; i++) {
        SysFont_SetPos(&window->fonts[i], fontPos[i].x, fontPos[i].y);
    }

    SysFont_SetMsg(&window->fonts[0], SYSMSG_SHOP_FRIENDSHIP_UP);
    SysFont_SetHAlign(&window->fonts[0], 1, SYSFONT_NO_LIMIT);

#ifdef REGION_USA
    if (shop->rewardItemID == 0xFFFF) {
        SysCode* fmt = SysFont_GetMsgBuf(&window->fonts[1], SYSMSG_SHOP_FRIENDSHIP_UP_TIPS);
        SysFont_Format(window->textBuf, fmt, shop->revealableCount);
        SysFont_SetHAlign(&window->fonts[1], 0, 240);
        SysFont_SetVAlign(&window->fonts[1], 0, 46);
        Mem_Free(&gDebugHeap, fmt);
        return;
    }

    s32          itemIndex = Inventory_GetCategorizedIndex(shop->rewardItemID);
    ItemCategory category  = Inventory_GetCategory(shop->rewardItemID);
#else
    u16 level = shop->level;
    if (level < 2) {
        return;
    }
    if (shop->levelRewards[level - 2] >= 980) {
        SysCode* fmt = SysFont_GetMsgBuf(&window->fonts[1], SYSMSG_SHOP_FRIENDSHIP_UP_TIPS);
        SysFont_Format(window->textBuf, fmt, shop->revealableCount);
        SysFont_SetHAlign(&window->fonts[1], 0, 240);
        Mem_Free(&gDebugHeap, fmt);
        return;
    }

    ShopQuestData questData;
    Shop_LoadQuestEntry(&questData, shop->levelRewards[level - 2] - 800);
    u16          itemID    = Shop_PickItemVariant(questData.itemID, shop->seed);
    s32          itemIndex = Inventory_GetCategorizedIndex(itemID);
    ItemCategory category  = Inventory_GetCategory(itemID);
#endif
    s32 nameBase;

    if (category == ITEM_CATEGORY_PIN) {
        nameBase = SYSMSG_PIN_NAMES_START;
    } else if (category == ITEM_CATEGORY_THREAD) {
        nameBase = SYSMSG_THREAD_NAMES_START;
    } else if (category == ITEM_CATEGORY_FOOD) {
        nameBase = SYSMSG_FOOD_NAMES_START;
    } else {
        nameBase = SYSMSG_SWAG_NAMES_START;
    }

    SysCode* fmt      = SysFont_GetMsgBuf(&window->fonts[1], SYSMSG_SHOP_FRIENDSHIP_UP_ITEM);
    SysCode* itemName = SysFont_GetMsgBuf(&window->fonts[1], nameBase + itemIndex);
    SysFont_Format(window->textBuf, fmt, itemName);
    SysFont_SetHAlign(&window->fonts[1], 0, 228);
#ifdef REGION_USA
    SysFont_SetVAlign(&window->fonts[1], 0, 46);
#endif
    Mem_Free(&gDebugHeap, fmt);
    Mem_Free(&gDebugHeap, itemName);
}

void Shop_window0_SetupStyleAbilityText(Shop_window0* window) {
    ShopObject* shop       = window->shop;
    const Point fontPos[2] = {
        {24, 27},
        { 0, 42}
    };

    for (u16 i = 0; i < 2; i++) {
        SysFont_SetPos(&window->fonts[i], fontPos[i].x, fontPos[i].y);
    }

    SysFont_SetMsg(&window->fonts[0], SYSMSG_SHOP_ABILITY_UNLOCKED);
    SysFont_SetHAlign(&window->fonts[0], 1, SYSFONT_NO_LIMIT);

    SysCode*     fmt       = SysFont_GetMsgBuf(&window->fonts[1], SYSMSG_SHOP_ABILITY_TIP_STYLE);
    ItemCategory category  = Inventory_GetCategory(shop->revealedItemID);
    s32          itemIndex = Inventory_GetCategorizedIndex(shop->revealedItemID);
    SysCode*     itemName;

    if (category == ITEM_CATEGORY_PIN) {
        itemName = SysFont_GetMsgBuf(&window->fonts[1], itemIndex + SYSMSG_PIN_NAMES_START);
    } else if (category == ITEM_CATEGORY_THREAD) {
        itemName = SysFont_GetMsgBuf(&window->fonts[1], itemIndex + SYSMSG_THREAD_NAMES_START);
    } else {
        OS_WaitForever();
    }

    SysFont_Format(window->textBuf, fmt, itemName);
    SysFont_SetHAlign(&window->fonts[1], 0, 228);
#ifdef REGION_USA
    SysFont_SetVAlign(&window->fonts[1], 0, 46);
#endif
    Mem_Free(&gDebugHeap, fmt);
    Mem_Free(&gDebugHeap, itemName);
}

void Shop_window0_SetupBrowseAbilityText(Shop_window0* window) {
    ShopObject* shop       = window->shop;
    const Point fontPos[2] = {
        {24, 27},
#ifdef REGION_USA
        { 0, 42}
#else
        {0, 47}
#endif
    };

    for (u16 i = 0; i < 2; i++) {
        SysFont_SetPos(&window->fonts[i], fontPos[i].x, fontPos[i].y);
    }

    SysFont_SetMsg(&window->fonts[0], SYSMSG_SHOP_ABILITY_UNLOCKED);
    SysFont_SetHAlign(&window->fonts[0], 1, SYSFONT_NO_LIMIT);

    SysCode*     fmt       = SysFont_GetMsgBuf(&window->fonts[1], SYSMSG_SHOP_ABILITY_TIP_BROWSE);
    ItemCategory category  = Inventory_GetCategory(shop->revealedItemID);
    s32          itemIndex = Inventory_GetCategorizedIndex(shop->revealedItemID);
    SysCode*     itemName;

    if (category == ITEM_CATEGORY_PIN) {
        itemName = SysFont_GetMsgBuf(&window->fonts[1], itemIndex + SYSMSG_PIN_NAMES_START);
    } else if (category == ITEM_CATEGORY_THREAD) {
        itemName = SysFont_GetMsgBuf(&window->fonts[1], itemIndex + SYSMSG_THREAD_NAMES_START);
    } else {
        OS_WaitForever();
    }

    SysFont_Format(window->textBuf, fmt, itemName);
    SysFont_SetHAlign(&window->fonts[1], 0, 228);
#ifdef REGION_USA
    SysFont_SetVAlign(&window->fonts[1], 0, 46);
#endif
    Mem_Free(&gDebugHeap, fmt);
    Mem_Free(&gDebugHeap, itemName);
}

void Shop_window0_SetupBagFullText(Shop_window0* window) {
    const Point fontPos[2] = {
        {24, 27},
#ifdef REGION_USA
        { 0, 42}
#else
        {0, 51}
#endif
    };

    for (u16 i = 0; i < 2; i++) {
        SysFont_SetPos(&window->fonts[i], fontPos[i].x, fontPos[i].y);
    }

    window->textMode = 1;
    SysFont_SetMsg(&window->fonts[0], SYSMSG_SHOP_BAG_FULL_TITLE);
    SysFont_SetHAlign(&window->fonts[0], 1, SYSFONT_NO_LIMIT);
    SysFont_SetMsg(&window->fonts[1], SYSMSG_SHOP_BAG_FULL_TEXT);
    SysFont_SetHAlign(&window->fonts[1], 0, 228);
#ifdef REGION_USA
    SysFont_SetVAlign(&window->fonts[1], 0, 46);
#endif
}

void Shop_window0_DrawTextDelayed(Shop_window0* window) {
    if (window->drawDelay == 0) {
        return;
    }

    window->drawDelay--;
    if (window->drawDelay == 0) {
        if (window->textMode == 1) {
            SysFont_DrawCurrentToSprite(&window->fonts[0], &window->sprite, TRUE);
            SysFont_DrawCurrentToSprite(&window->fonts[1], &window->sprite, TRUE);
        } else {
            SysFont_DrawCurrentToSprite(&window->fonts[0], &window->sprite, TRUE);
            SysFont_DrawToSprite(&window->fonts[1], window->textBuf, &window->sprite, TRUE);
        }
    }
}

s32 Shop_window0_Init(TaskPool* pool, Task* task, void* args) {
    Shop_window0*      window     = task->data;
    Shop_window0_Args* windowArgs = args;

    window->shop = windowArgs->shop;
    Shop_window0_Load(window, &window->sprite, windowArgs);
    Shop_window0_InitFonts(window);

    switch (window->shop->messageType) {
        case 1:
            Shop_window0_SetupLevelUpText(window);
            break;
        case 2:
            Shop_window0_SetupStyleAbilityText(window);
            break;
        case 3:
            Shop_window0_SetupBrowseAbilityText(window);
            break;
        case 4:
            Shop_window0_SetupBagFullText(window);
            break;
    }
    return 1;
}

s32 Shop_window0_Update(TaskPool* pool, Task* task, void* args) {
    Shop_window0* window = task->data;

    Sprite_Update(&window->sprite);
    return 1;
}

s32 Shop_window0_Render(TaskPool* pool, Task* task, void* args) {
    Shop_window0* window = task->data;

    if (window->visible) {
        Sprite_RenderFrame(&window->sprite);
    }
    Shop_window0_DrawTextDelayed(window);
    return 1;
}

s32 Shop_window0_Destroy(TaskPool* pool, Task* task, void* args) {
    Shop_window0* window = task->data;

    Sprite_Release(&window->sprite);
    SysFont_Destroy(&window->fonts[0]);
    SysFont_Destroy(&window->fonts[1]);
    return 1;
}

s32 Shop_window0_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = Shop_window0_Init,
        .update     = Shop_window0_Update,
        .render     = Shop_window0_Render,
        .cleanup    = Shop_window0_Destroy,
    };
    return stages.iter[stage](pool, task, args);
}

static const TaskHandle Tsk_Shop_window0 = {"Tsk_Shop_window0", Shop_window0_RunTask, sizeof(Shop_window0)};

s32 Shop_window0_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop) {
    Shop_window0_Args args;
    args.dataType = dataType;
    args.shop     = shop;
    return EasyTask_CreateTask(pool, &Tsk_Shop_window0, NULL, 0, NULL, &args);
}
