#include "Interface/Screen/Shop.h"

#include "Engine/IO/TouchInput.h"
#include "Engine/Sound/SndMgr.h"

typedef struct {
    /* 0x00 */ Sprite      sprites[3];
    /* 0xC0 */ char        unk_C0[0xC4 - 0xC0];
    /* 0xC4 */ ShopObject* shop;
    /* 0xC8 */ u16         prevValue;
    /* 0xCA */ u16         unk_C6;
    /* 0xCC */ u32         unk_C8;
} Shop_sbar; // Size: 0xCC

typedef struct {
    /* 0x00 */ s32         dataType;
    /* 0x04 */ ShopObject* shop;
} Shop_sbar_Args;

s32 FX_Divide(s32, s32);

static SpriteFrameInfo* Shop_sbar_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
static s32              Shop_sbar_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_Shop_sbar = {"Tsk_Shop_sbar", Shop_sbar_RunTask, 0xCC};

static const SpriteAnimation data_ov043_020ca4e4 = {
    .bits_0_1          = 0,
    .dataType          = 0,
    .bit_6             = 0,
    .bits_7_9          = 5,
    .bits_10_11        = 0,
    .bits_12_13        = 1,
    .bits_14_15        = 0,
    .unk_02.raw        = 0,
    .posX              = 0xD1,
    .posY              = 0x38,
    .frameInfoCallback = Shop_sbar_GetFrameInfo,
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

#ifdef REGION_USA
// Nonmatching: regswap
u16 func_ov043_020b3f68(ShopObject* shop, u16 arg1) {
    u32 y = arg1;
    if (y < 56) {
        y = 56;
    }

    u32 tmp    = FX_Divide((y - 0x38) << 0xC, 0x27000 / (shop->maxScrollRow + 1)) * 0x10;
    u32 scroll = tmp >> 0x10;

    if (shop->maxScrollRow < scroll) {
        scroll = shop->maxScrollRow;
    }
    return scroll * 6;
}

// Nonmatching: casting difference
u16 func_ov043_020b3fcc(ShopObject* shop, u16 arg1) {
    u16 y = ((((arg1 / 6)) * 39) / shop->unk_872 + 56);
    if (y > 95) {
        y = 95;
    }
    return y;
}
#else
// JP always shows 42 slots, so the bar spans a fixed 5 rows of scrolling.
u16 func_ov043_020b3f68(u16 y) {
    if (y < 56) {
        y = 56;
    }

    u16 scroll = (u16)(y - 56) * 5 / 39;
    if (scroll > 5) {
        scroll = 5;
    }
    return scroll * 6;
}

u16 func_ov043_020b3fcc(u16 offset) {
    u16 y = (u16)(offset / 6) * 39 / 5 + 56;
    if (y > 95) {
        y = 95;
    }
    return y;
}
#endif

static SpriteFrameInfo* Shop_sbar_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallback(sprite, mode);
}

static void Shop_sbar_Load(Sprite* sprite, Shop_sbar_Args* args) {
    SpriteAnimation anim = data_ov043_020ca4e4;

    anim.dataType = args->dataType;

    anim.animIndex = 45;
    anim.posX      = 209;
    anim.posY      = 56;
    _Sprite_Load(&sprite[0], &anim);

    anim.animIndex = 43;
    anim.posX      = 209;
    anim.posY      = 29;
    _Sprite_Load(&sprite[1], &anim);

    anim.animIndex = 44;
    anim.posX      = 209;
    anim.posY      = 102;
    _Sprite_Load(&sprite[2], &anim);
}

static s32 Shop_sbar_Init(TaskPool* pool, Task* task, void* args) {
    Shop_sbar_Args* taskArgs = args;
    ShopObject*     shop     = taskArgs->shop;
    Shop_sbar*      sbar     = task->data;

    sbar->shop      = shop;
    sbar->prevValue = shop->scrollTop;
    Shop_sbar_Load(sbar->sprites, taskArgs);
    return 1;
}

static s32 Shop_sbar_Update(TaskPool* pool, Task* task, void* args) {
    Shop_sbar*  sbar = task->data;
    ShopObject* shop = sbar->shop;

    TouchCoord coord;

    if (shop->inputLocked != 0) {
        for (s32 i = 0; i < 3; i++) {
            Sprite_Update(&sbar->sprites[i]);
        }
        return 1;
    }

    if (shop->flags & 0x10) {
        TouchInput_GetCoord(&coord);
#ifdef REGION_USA
        shop->scrollTop = func_ov043_020b3f68(shop, coord.y + 10);
#else
        shop->scrollTop = func_ov043_020b3f68(coord.y + 10);
#endif
        shop->flags &= ~0x10;
        shop->flags |= 0x20;
#ifdef REGION_USA
        sbar->sprites[0].posY = func_ov043_020b3fcc(shop, shop->scrollTop);
#else
        sbar->sprites[0].posY = func_ov043_020b3fcc(shop->scrollTop);
#endif
    }

    if (shop->flags & 0x20) {

        TouchInput_GetCoord(&coord);

        s16 currentY = sbar->sprites[0].posY;
        s16 targetY  = coord.y + 10;

        s16 diff = (s16)(((s32)(targetY - currentY)) >> 2);

        if (diff != 0) {
            sbar->sprites[0].posY = currentY + diff;
        } else {
            sbar->sprites[0].posY = targetY;
        }

        if (sbar->sprites[0].posY < 56) {
            sbar->sprites[0].posY = 56;
        } else if (sbar->sprites[0].posY > 95) {
            sbar->sprites[0].posY = 95;
        }

#ifdef REGION_USA
        shop->scrollTop = func_ov043_020b3f68(shop, sbar->sprites[0].posY);
#else
        shop->scrollTop = func_ov043_020b3f68(sbar->sprites[0].posY);
#endif

        if (TouchInput_WasTouchReleased()) {
            shop->flags &= ~0x20;
        }

        s32 delta = shop->selectedSlot - shop->scrollTop;
        if (delta < 0) {
            shop->cursor = shop->selectedSlot % 6;
        } else if (delta < 12) {
            shop->cursor = delta;
        } else {
            shop->cursor = (delta % 6) + 6;
        }
    } else {
        if (TouchInput_WasTouchPressed() != 0) {
            TouchInput_GetCoord(&coord);
            if (Shop_IsPointOnSbar(coord.x, coord.y) == TRUE) {
                if (Shop_IsPointOnSbarKnob(coord.x, coord.y, sbar->sprites[0].posX, sbar->sprites[0].posY) == TRUE) {
                    shop->flags |= 0x20;
                } else {
                    shop->flags |= 0x10;
                }
            } else {
                s32 touchResult = Shop_GetSbarArrowAtPoint(coord.x, coord.y);

                if (touchResult == 0) {
                    if (shop->scrollTop >= 6) {
                        shop->scrollTop -= 6;
                        if (shop->cursor < 6) {
                            shop->cursor += 6;
                        }
                    }
                } else if (touchResult == 1) {
#ifdef REGION_USA
                    if (shop->scrollTop <= ((1 - shop->maxScrollRow) * -6)) {
#else
                    if (shop->scrollTop <= 24) {
#endif
                        shop->scrollTop += 6;
                        if (shop->cursor >= 6 && shop->cursor < 12) {
                            shop->cursor -= 6;
                        }
                    }
                }
            }
        }
#ifdef REGION_USA
        sbar->sprites[0].posY = func_ov043_020b3fcc(shop, shop->scrollTop);
#else
        sbar->sprites[0].posY = func_ov043_020b3fcc(shop->scrollTop);
#endif
    }

    if (sbar->prevValue != shop->scrollTop) {
        SndMgr_StartPlayingSE(0x119);
    }

    sbar->prevValue = shop->scrollTop;

    for (s32 i = 0; i < 3; i++) {
        Sprite_Update(&sbar->sprites[i]);
    }

    return 1;
}

static s32 Shop_sbar_Render(TaskPool* pool, Task* task, void* args) {
    Shop_sbar* sbar = task->data;

    for (s32 i = 0; i < 3; i++) {
        Sprite_RenderFrame(&sbar->sprites[i]);
    }
    return 1;
}

static s32 Shop_sbar_Destroy(TaskPool* pool, Task* task, void* args) {
    Shop_sbar* sbar = task->data;

    for (s32 i = 0; i < 3; i++) {
        Sprite_Release(&sbar->sprites[i]);
    }
    return 1;
}

static s32 Shop_sbar_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = Shop_sbar_Init,
        .update     = Shop_sbar_Update,
        .render     = Shop_sbar_Render,
        .cleanup    = Shop_sbar_Destroy,
    };
    return stages.iter[stage](pool, task, args);
}

s32 Shop_sbar_CreateTask(TaskPool* arg0, s32 dataType, ShopObject* shop) {
    Shop_sbar_Args args;
    args.dataType = dataType;
    args.shop     = shop;
    return EasyTask_CreateTask(arg0, &Tsk_Shop_sbar, NULL, 0, NULL, &args);
}
