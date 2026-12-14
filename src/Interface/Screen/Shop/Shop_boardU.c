#include "Interface/Screen/Shop.h"
#include "Save/Inventory.h"
#include "SpriteMgr.h"

typedef struct {
    /* 0x0 */ s32         dataType;
    /* 0x4 */ ShopObject* shop;
    /* 0x8 */ u16         itemID;
} Shop_boardU_Args;

typedef struct {
    /* 0x00 */ Sprite      sprite;
    /* 0x40 */ BOOL        visible;
    /* 0x44 */ ShopObject* shop;
} Shop_boardU; // Size: 0x48

static SpriteFrameInfo* Shop_boardU_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
static s32              Shop_boardU_RunTask(TaskPool*, Task* task, void* args, s32 stage);

static const SpriteAnimation Shop_boardU_Anim = {
    .bits_0_1          = 1,
    .dataType          = 0,
    .bit_6             = 0,
    .bits_7_9          = 5,
    .bits_10_11        = 0,
    .bits_12_13        = 1,
    .bits_14_15        = 0,
    .unk_02            = 0,
    .posX              = 0x50,
    .posY              = 0x50,
    .frameInfoCallback = Shop_boardU_GetFrameInfo,
    .callbackArg       = 0,
    .owner             = NULL,
    .binIden           = &Shop_BinIdentifiers[13],
    .unk_18            = 2,
    .packIndex         = 1,
    .unk_1C            = 1,
    .unk_1E            = 0,
    .unk_20            = 4,
    .unk_22            = 1,
    .unk_24            = 0,
    .unk_26            = 2,
    .unk_28            = 3,
    .animIndex         = 1,
};

static const TaskHandle Tsk_Shop_boardU = {"Tsk_Shop_boardU", Shop_boardU_RunTask, sizeof(Shop_boardU)};

static SpriteFrameInfo* Shop_boardU_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallback(sprite, mode);
}

static void Shop_boardU_LoadIconGraphics(Shop_boardU* board, Sprite* sprite, Shop_boardU_Args* args, u16 packIndex) {
    s32   dataType = args->dataType;
    Data* data;
    u8*   charData;
    u8*   palette;
    u8*   dst;
    s32   col;
    s32   row;
    s32   blockX;
    s32   blockY;

    if (BinMgr_FindById((s32)&Shop_BinIdentifiers[12]) == NULL) {
        data = DatMgr_LoadPackEntry(dataType, NULL, 0, &Shop_BinIdentifiers[12], packIndex, FALSE);
    } else {
        data = DatMgr_LoadPackEntryDirect(dataType, &Shop_BinIdentifiers[12], packIndex, 0);
    }

    charData = (u8*)Data_GetPackEntryData(data, 1) + 4;
    palette  = Data_GetPackEntryData(data, 4);

    dst = (u8*)sprite->unk34 + 4;
    MI_CpuCopyU8(palette, sprite->unk3C, 0x20);

    for (blockY = 0; blockY < 4; blockY++) {
        for (blockX = 0; blockX < 4; blockX++) {
            for (row = 0; row < 8; row++) {
                for (col = 0; col < 4; col++) {
                    *dst++ = charData[blockY * 0x80 + blockX * 4 + row * 0x10 + col];
                }
            }
        }
    }

    DatMgr_ReleaseData(data);
}

static void Shop_boardU_Load(Shop_boardU* board, Sprite* sprite, Shop_boardU_Args* args) {
    SpriteAnimation anim = Shop_boardU_Anim;
    u32             iconIndex;

    anim.dataType = args->dataType;
    anim.posX     = 17;
    anim.posY     = 19;

    if (args->itemID == 0xFFFF) {
        board->visible = FALSE;
        iconIndex      = 1;
    } else {
        ItemCategory category = Inventory_GetCategory(args->itemID);
        if (category == ITEM_CATEGORY_THREAD) {
            RawItemData itemData;
            Shop_LoadItemEntry(&itemData, Inventory_GetCategorizedIndex(args->itemID));
            iconIndex = itemData.unk_00;
        } else if (category == ITEM_CATEGORY_FOOD) {
            RawFoodData foodData;
            Shop_LoadFoodEntry(&foodData, Inventory_GetCategorizedIndex(args->itemID));
            iconIndex = foodData.unk_00;
        } else {
            RawTreasureData treasureData;
            Shop_LoadTreasureEntry(&treasureData, Inventory_GetCategorizedIndex(args->itemID));
            iconIndex = treasureData.unk_00;
        }
        board->visible = TRUE;
    }

    _Sprite_Load(sprite, &anim);
    Shop_boardU_LoadIconGraphics(board, sprite, args, iconIndex + 1 & 0xFFFF);
}

static s32 Shop_boardU_Init(TaskPool* pool, Task* task, void* args) {
    Shop_boardU*      board     = task->data;
    Shop_boardU_Args* boardArgs = args;

    board->shop = boardArgs->shop;
    Shop_boardU_Load(board, &board->sprite, boardArgs);
    return 1;
}

static s32 Shop_boardU_Update(TaskPool* pool, Task* task, void* args) {
    Shop_boardU* board = task->data;

    Sprite_Update(&board->sprite);
    return 1;
}

static s32 Shop_boardU_Render(TaskPool* pool, Task* task, void* args) {
    Shop_boardU* board = task->data;

    if (board->visible) {
        Sprite_RenderFrame(&board->sprite);
    }
    return 1;
}

static s32 Shop_boardU_Destroy(TaskPool* pool, Task* task, void* args) {
    Shop_boardU* board = task->data;

    Sprite_Release(&board->sprite);
    return 1;
}

static s32 Shop_boardU_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = Shop_boardU_Init,
        .update     = Shop_boardU_Update,
        .render     = Shop_boardU_Render,
        .cleanup    = Shop_boardU_Destroy,
    };
    return stages.iter[stage](pool, task, args);
}

s32 Shop_boardU_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop) {
    Shop_boardU_Args args;
    args.dataType = dataType;
    args.shop     = shop;
    args.itemID   = shop->unk_76E;
    return EasyTask_CreateTask(pool, &Tsk_Shop_boardU, NULL, 0, NULL, &args);
}
