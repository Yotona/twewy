#include "Display.h"
#include "Engine/IO/TouchInput.h"
#include "Engine/Sound/SndMgr.h"
#include "Interface/Screen/Shop.h"

typedef struct {
    /* 0x000 */ Sprite      sprites[5];
    /* 0x140 */ s32         visible[5];
    /* 0x154 */ ShopObject* shop;
    /* 0x158 */ u16         prevSelectedSlot;
    /* 0x15A */ u16         unk_15A;
} Shop_tab; // Size: 0x15C

typedef struct {
    /* 0x00 */ s32         dataType;
    /* 0x04 */ ShopObject* shop;
} Shop_tab_Args;

SpriteFrameInfo* Shop_tab_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
s32              Shop_tab_Init(TaskPool* pool, Task* task, void* args);
s32              Shop_tab_Update(TaskPool* pool, Task* task, void* args);
s32              Shop_tab_Render(TaskPool* pool, Task* task, void* args);
s32              Shop_tab_Destroy(TaskPool* pool, Task* task, void* args);
s32              Shop_tab_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static s16 Shop_tab_Frames[4][5] = {
    {0x30, 0x34, 0x36, 0x3C, 0x3E},
    {0x30, 0x32, 0x3A, 0x00, 0x3E},
    {0x32, 0x38, 0x00, 0x00, 0x3E},
    {0x32, 0x00, 0x00, 0x00, 0x3E},
};

static const TaskHandle Tsk_Shop_tab = {"Tsk_Shop_tab", Shop_tab_RunTask, sizeof(Shop_tab)};

static const SpriteAnimation Shop_tab_Anim = {
    .bits_0_1          = 0,
    .dataType          = 0,
    .bit_6             = 0,
    .bits_7_9          = 5,
    .bits_10_11        = 0,
    .bits_12_13        = 1,
    .bits_14_15        = 0,
    .unk_02.raw        = 0x0C00,
    .posX              = 0x50,
    .posY              = 0x50,
    .frameInfoCallback = Shop_tab_GetFrameInfo,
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

void Shop_tab_ShowPage(ShopObject* shop, u32 tab, u16 category) {
    switch (tab) {
        case 0:
            if (category == 0) {
                tab = 8;
            } else if (category == 1) {
                tab = 0;
            } else {
                tab = 2;
            }
            break;

        case 1:
            tab = 3;
            break;

        case 2:
#ifdef REGION_USA
            if (category == 0) {
                tab = 9;
            } else {
                tab = 4;
            }
#else
            tab = 4;
#endif
            break;

        case 3:
            tab = 5;
            break;

        case 4:
            tab = 6;
            break;
    }

    Shop_ReloadBgScreen(&shop->resources[7], shop->resources[7].data, DISPLAY_MAIN, 3, tab + 2);
}

s32 Shop_tab_IsAvailable(u32 tab, u16 category, s32 isQuest) {
    if (Shop_tab_Frames[category][tab] != 0) {
        if (tab == 4) {
            if (isQuest == 1) {
                return 1;
            }
        } else {
            return 1;
        }
    }

    return 0;
}

SpriteFrameInfo* Shop_tab_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallback(sprite, mode);
}

void Shop_tab_Load(Shop_tab* tab, Sprite* sprites, Shop_tab_Args* args) {
    ShopObject*     shop    = tab->shop;
    SpriteAnimation anim    = Shop_tab_Anim;
    s16             xPos[5] = {31, 80, 129, 178, 227};

    anim.dataType = args->dataType;

    ShopItemSlot* slot     = &shop->slots[shop->selectedSlot];
    u16           category = slot->category;
    BOOL          isQuest  = slot->isQuest;

    if (slot->itemID == 0xFFFF) {
        for (u16 i = 0; i < 5; i++) {
            anim.animIndex = 48;
            anim.posX      = xPos[i];
            anim.posY      = 187;
            _Sprite_Load(&sprites[i], &anim);
            tab->visible[i] = FALSE;
        }
    } else {
        const s16* frames = Shop_tab_Frames[category];

        for (u16 i = 0; i < 5; i++) {
            if (frames[i] == 0) {
                anim.posX       = xPos[i];
                anim.animIndex  = 48;
                anim.posY       = 187;
                tab->visible[i] = FALSE;
            } else {
                anim.animIndex  = frames[i] + (s16)(i != 0);
                anim.posY       = 187;
                anim.posX       = xPos[i];
                tab->visible[i] = TRUE;
                if (i == 4 && isQuest == FALSE) {
                    tab->visible[4] = FALSE;
                }
            }
            _Sprite_Load(&sprites[i], &anim);
        }
    }

    tab->prevSelectedSlot = shop->selectedSlot;
}

s32 Shop_tab_Init(TaskPool* pool, Task* task, void* args) {
    Shop_tab*      tab      = task->data;
    Shop_tab_Args* taskArgs = args;

    tab->shop = taskArgs->shop;
    Shop_tab_Load(tab, tab->sprites, taskArgs);
    return 1;
}

s32 Shop_tab_Update(TaskPool* pool, Task* task, void* args) {
    Shop_tab*     tab  = task->data;
    ShopObject*   shop = tab->shop;
    ShopItemSlot* slot;
    u16           category;
    BOOL          isQuest;
    Sprite*       sprite;
    const s16*    frames;
    s32           i;

    if (shop->inputLocked) {
        for (i = 0; i < 5; i++) {
            Sprite_Update(&tab->sprites[i]);
        }
        return 1;
    }

    slot     = &shop->slots[shop->selectedSlot];
    category = slot->category;
    isQuest  = slot->isQuest;

    if (TouchInput_WasTouchPressed()) {
        TouchCoord coord;

        TouchInput_GetCoord(&coord);
        u32 touchedTab = Shop_GetTabAtPoint(coord.x, coord.y);

        if (touchedTab != -1 && Shop_tab_IsAvailable(touchedTab, category, isQuest) == 1 && touchedTab != shop->selectedTab) {
            SndMgr_StartPlayingSE(0x11A);
            shop->messageType = 0;
            shop->flags |= 0x40;
            Shop_tab_ShowPage(shop, touchedTab, category);
            shop->selectedTab = touchedTab;
        }
    }

    if (shop->selectedSlot != tab->prevSelectedSlot) {
        if (Shop_tab_Frames[category][shop->selectedTab] == 0) {
            shop->selectedTab = 0;
        }

        if (shop->selectedTab == 4 && isQuest == FALSE) {
            shop->selectedTab = 0;
        }

        shop->messageType = 0;
        shop->flags |= 0x40;
        Shop_tab_ShowPage(shop, shop->selectedTab, category);
    }

    frames                = Shop_tab_Frames[category];
    tab->prevSelectedSlot = shop->selectedSlot;

    sprite = tab->sprites;
    for (i = 0; i < 5; i++, sprite++) {
        if (i == 4) {
            if (isQuest == FALSE) {
                tab->visible[4] = FALSE;
            } else {
                tab->visible[4] = TRUE;
            }
        } else if (frames[i] == 0) {
            tab->visible[i] = FALSE;
        } else {
            tab->visible[i] = TRUE;
        }

        if (i == shop->selectedTab) {
            Shop_SetSpriteFrame(sprite, frames[i]);
        } else {
            Shop_SetSpriteFrame(sprite, frames[i] + 1);
        }
    }

    for (i = 0; i < 5; i++) {
        Sprite_Update(&tab->sprites[i]);
    }

    return 1;
}

s32 Shop_tab_Render(TaskPool* pool, Task* task, void* args) {
    Shop_tab* tab = task->data;
    s32       i;

    for (i = 0; i < 5; i++) {
        if (tab->visible[i] != 0) {
            Sprite_RenderFrame(&tab->sprites[i]);
        }
    }

    return 1;
}

s32 Shop_tab_Destroy(TaskPool* pool, Task* task, void* args) {
    Shop_tab* tab = task->data;
    s32       i;

    for (i = 0; i < 5; i++) {
        Sprite_Release(&tab->sprites[i]);
    }

    return 1;
}

s32 Shop_tab_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = Shop_tab_Init,
        .update     = Shop_tab_Update,
        .render     = Shop_tab_Render,
        .cleanup    = Shop_tab_Destroy,
    };
    return stages.iter[stage](pool, task, args);
}

s32 Shop_tab_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop) {
    Shop_tab_Args args;

    args.dataType = dataType;
    args.shop     = shop;
    return EasyTask_CreateTask(pool, &Tsk_Shop_tab, NULL, 0, NULL, &args);
}
