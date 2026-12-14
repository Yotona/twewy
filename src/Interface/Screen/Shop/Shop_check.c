#include "Engine/IO/TouchInput.h"
#include "Engine/Sound/SndMgr.h"
#include "Interface/Screen/Shop.h"
#include "SpriteMgr.h"

typedef struct {
    /* 0x00 */ Sprite      sprite;
    /* 0x40 */ BOOL        visible;
    /* 0x44 */ ShopObject* shop;
} Shop_check; // Size: 0x48

typedef struct {
    /* 0x0 */ s32         dataType;
    /* 0x4 */ ShopObject* shop;
} Shop_check_Args;

static SpriteFrameInfo* Shop_check_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
s32                     Shop_check_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_Shop_check = {"Tsk_Shop_check", Shop_check_RunTask, 0x48};

static const SpriteAnimation Shop_check_Anim = {
    .bits_0_1          = 0,
    .dataType          = 0,
    .bit_6             = 0,
    .bits_7_9          = 5,
    .bits_10_11        = 0,
    .bits_12_13        = 1,
    .bits_14_15        = 0,
    .unk_02.raw        = 0x800,
    .posX              = 0xF5,
    .posY              = 0x1B,
    .frameInfoCallback = Shop_check_GetFrameInfo,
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

static SpriteFrameInfo* Shop_check_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallback(sprite, mode);
}

void Shop_check_Load(Shop_check* check, Sprite* sprite, Shop_check_Args* args) {
    ShopObject*     shop = check->shop;
    SpriteAnimation anim = Shop_check_Anim;

    anim.dataType = args->dataType;
    if (shop->flags & 4) {
        check->visible = TRUE;
    } else {
        check->visible = FALSE;
    }
    anim.animIndex = 47;
    _Sprite_Load(sprite, &anim);
}

s32 Shop_check_Init(TaskPool* pool, Task* task, void* args) {
    Shop_check*      check     = task->data;
    Shop_check_Args* checkArgs = args;

    check->shop = checkArgs->shop;
    Shop_check_Load(check, &check->sprite, checkArgs);
    return 1;
}

s32 Shop_check_Update(TaskPool* pool, Task* task, void* args) {
    Shop_check* check = task->data;
    ShopObject* shop  = check->shop;

    if (shop->inputLocked != 0) {
        Sprite_Update(&check->sprite);
        return 1;
    }

    if (TouchInput_WasTouchPressed()) {
        TouchCoord coord;

        TouchInput_GetCoord(&coord);
        if (Shop_IsPointOnDropZone(coord.x, coord.y) == TRUE) {
            SndMgr_StartPlayingSE(0x11A);
            if (shop->flags & 4) {
                check->visible = FALSE;
                shop->flags &= ~4;
            } else {
                check->visible = TRUE;
                shop->flags |= 4;
            }
        }
    }

    Sprite_Update(&check->sprite);
    return 1;
}

s32 Shop_check_Render(TaskPool* pool, Task* task, void* args) {
    Shop_check* check = task->data;

    if (check->visible) {
        Sprite_RenderFrame(&check->sprite);
    }
    return 1;
}

s32 Shop_check_Destroy(TaskPool* pool, Task* task, void* args) {
    Shop_check* check = task->data;

    Sprite_Release(&check->sprite);
    return 1;
}

s32 Shop_check_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = Shop_check_Init,
        .update     = Shop_check_Update,
        .render     = Shop_check_Render,
        .cleanup    = Shop_check_Destroy,
    };
    return stages.iter[stage](pool, task, args);
}

s32 Shop_check_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop) {
    Shop_check_Args args;
    args.dataType = dataType;
    args.shop     = shop;
    return EasyTask_CreateTask(pool, &Tsk_Shop_check, NULL, 0, NULL, &args);
}
