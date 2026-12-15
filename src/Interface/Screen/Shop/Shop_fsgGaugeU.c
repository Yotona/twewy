#include "Engine/Core/OamMgr.h"
#include "Interface/Screen/Shop.h"
#include <nitro/fx/fx_division.h>

// JP has no gauge frame sprite: only the two bars.
#ifdef REGION_USA
    #define SHOP_FSGGAUGEU_SPRITE_COUNT 3
#else
    #define SHOP_FSGGAUGEU_SPRITE_COUNT 2
#endif

typedef struct {
    /* 0x00 */ Sprite      sprites[SHOP_FSGGAUGEU_SPRITE_COUNT]; // the last two are the friendship and next-level bars
    /* 0xC0 */ BOOL        visible[SHOP_FSGGAUGEU_SPRITE_COUNT];
    /* 0xCC */ ShopObject* shop;
    /* 0xD0 */ u16         rotation[SHOP_FSGGAUGEU_SPRITE_COUNT];
    /* 0xD8 */ s32         scaleX[SHOP_FSGGAUGEU_SPRITE_COUNT];
    /* 0xE4 */ s32         scaleY[SHOP_FSGGAUGEU_SPRITE_COUNT];
} Shop_fsgGaugeU; // Size: 0xF0 (JP: 0xA0)

typedef struct {
    /* 0x0 */ s32         dataType;
    /* 0x4 */ ShopObject* shop;
} Shop_fsgGaugeU_Args;

SpriteFrameInfo* Shop_fsgGaugeU_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
static s32       Shop_fsgGaugeU_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_Shop_fsgGaugeU = {"Tsk_Shop_fsgGaugeU", Shop_fsgGaugeU_RunTask, sizeof(Shop_fsgGaugeU)};

static const SpriteAnimation Shop_fsgGaugeU_Anim = {
    .bits_0_1   = 1,
    .dataType   = 0,
    .bit_6      = 0,
    .bits_7_9   = 5,
    .bits_10_11 = 0,
    .bits_12_13 = 1,
    .bits_14_15 = 0,
    .unk_02.raw = 0x400,
#ifdef REGION_USA
    .posX = 0,
    .posY = 0,
#else
    .posX = 41,
    .posY = 170,
#endif
    .frameInfoCallback = Shop_fsgGaugeU_GetFrameInfo,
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

static void Shop_fsgGaugeU_SetBarScale(Shop_fsgGaugeU* gauge, s32 index, u32 permille) {
    if (permille <= 10) {
        gauge->scaleX[index]  = 41;
        gauge->visible[index] = FALSE;
    } else {
        gauge->scaleX[index]  = FX_Divide(permille << 12, 1000 << 12);
        gauge->visible[index] = TRUE;
    }
}

SpriteFrameInfo* Shop_fsgGaugeU_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallback(sprite, mode);
}

static void Shop_fsgGaugeU_Load(Shop_fsgGaugeU* gauge, Sprite* sprites, Shop_fsgGaugeU_Args* gaugeArgs) {
    ShopObject*     shop = gauge->shop;
    SpriteAnimation anim = Shop_fsgGaugeU_Anim;

#ifdef REGION_USA
    anim.dataType  = gaugeArgs->dataType;
    anim.posX      = 40;
    anim.posY      = 171;
    anim.animIndex = 25;
    anim.unk_02.raw |= 2;
    _Sprite_Load(&sprites[0], &anim);

    anim.posX      = 41;
    anim.posY      = 170;
    anim.animIndex = 4;
    _Sprite_Load(&sprites[1], &anim);

    anim.animIndex = 5;
    _Sprite_Load(&sprites[2], &anim);
#else
    anim.dataType  = gaugeArgs->dataType;
    anim.animIndex = 4;
    anim.unk_02.raw |= 2;
    _Sprite_Load(&sprites[0], &anim);

    anim.unk_02.raw |= 2;
    anim.animIndex = 5;
    _Sprite_Load(&sprites[1], &anim);
#endif

    for (s32 i = 0; i < SHOP_FSGGAUGEU_SPRITE_COUNT; i++) {
        gauge->rotation[i] = 0;
        gauge->scaleX[i]   = 0x1000;
        gauge->scaleY[i]   = 0x1000;
        gauge->visible[i]  = TRUE;
    }

    Shop_fsgGaugeU_SetBarScale(gauge, SHOP_FSGGAUGEU_SPRITE_COUNT - 2, shop->friendshipPermille);
    Shop_fsgGaugeU_SetBarScale(gauge, SHOP_FSGGAUGEU_SPRITE_COUNT - 1, shop->nextLevelPermille);
}

static s32 Shop_fsgGaugeU_Init(TaskPool* pool, Task* task, void* args) {
    Shop_fsgGaugeU*      gauge     = task->data;
    Shop_fsgGaugeU_Args* gaugeArgs = args;

    gauge->shop = gaugeArgs->shop;
    Shop_fsgGaugeU_Load(gauge, gauge->sprites, gaugeArgs);
    return 1;
}

static s32 Shop_fsgGaugeU_Update(TaskPool* pool, Task* task, void* args) {
    Shop_fsgGaugeU* gauge = task->data;
    ShopObject*     shop  = gauge->shop;

    Shop_fsgGaugeU_SetBarScale(gauge, SHOP_FSGGAUGEU_SPRITE_COUNT - 2, shop->friendshipPermille);
    Shop_fsgGaugeU_SetBarScale(gauge, SHOP_FSGGAUGEU_SPRITE_COUNT - 1, shop->nextLevelPermille);

    for (s32 i = 0; i < SHOP_FSGGAUGEU_SPRITE_COUNT; i++) {
        Sprite_Update(&gauge->sprites[i]);
    }
    return 1;
}

static s32 Shop_fsgGaugeU_Render(TaskPool* pool, Task* task, void* args) {
    Shop_fsgGaugeU* gauge = task->data;

    for (s32 i = 0; i < SHOP_FSGGAUGEU_SPRITE_COUNT; i++) {
        Sprite* sprite = &gauge->sprites[i];
        u32     affine = OamMgr_AllocAffineGroup(&g_OamMgr[1], gauge->rotation[i], gauge->scaleX[i], gauge->scaleY[i], 0);

        sprite->unk_0A.unk_00 = 1;
        sprite->unk_0A.unk_05 = affine;

        if (gauge->visible[i]) {
            Sprite_RenderFrame(sprite);
        }
    }
    return 1;
}

static s32 Shop_fsgGaugeU_Destroy(TaskPool* pool, Task* task, void* args) {
    Shop_fsgGaugeU* gauge = task->data;

    for (s32 i = 0; i < SHOP_FSGGAUGEU_SPRITE_COUNT; i++) {
        Sprite_Release(&gauge->sprites[i]);
    }
    return 1;
}

static s32 Shop_fsgGaugeU_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = Shop_fsgGaugeU_Init,
        .update     = Shop_fsgGaugeU_Update,
        .render     = Shop_fsgGaugeU_Render,
        .cleanup    = Shop_fsgGaugeU_Destroy,
    };
    return stages.iter[stage](pool, task, args);
}

s32 Shop_fsgGaugeU_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop) {
    Shop_fsgGaugeU_Args args;
    args.dataType = dataType;
    args.shop     = shop;
    return EasyTask_CreateTask(pool, &Tsk_Shop_fsgGaugeU, NULL, 0, NULL, &args);
}
