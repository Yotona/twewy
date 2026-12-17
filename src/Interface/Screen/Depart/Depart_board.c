#include "Interface/Screen/Depart.h"
#include "Save/Inventory.h"

typedef struct {
    /* 0x00 */ Sprite        sprites[2];
    /* 0x80 */ s32           unk_80[2];
    /* 0x88 */ DepartObject* depart;
} DepartBoard; // Size: 0x8C

typedef struct {
    /* 0x00 */ s32           dataType;
    /* 0x04 */ DepartObject* depart;
    /* 0x08 */ u16           floor;
    /* 0x0A */ u16           itemID;
    /* 0x0C */ u16           unk_0C;
} DepartBoardArgs;

static SpriteFrameInfo* Depart_board_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
static s32              DepartBoard_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_Depart_board = {"Tsk_Depart_board", DepartBoard_RunTask, sizeof(DepartBoard)};

static const SpriteAnimation Depart_board_Anim = {
    .bits_0_1          = 2,
    .dataType          = 0,
    .bit_6             = 0,
    .bits_7_9          = 5,
    .bits_10_11        = 0,
    .bits_12_13        = 1,
    .bits_14_15        = 0,
    .unk_02.raw        = 0xC00,
    .pos               = {0x50, 0x50},
    .frameInfoCallback = Depart_board_GetFrameInfo,
    .callbackArg       = 0,
    .owner             = NULL,
    .binIden           = &Depart_BinIdentifiers[8],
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

SpriteFrameInfo* Depart_board_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallbackSorted(sprite, mode, 0x352000);
}

static void Depart_board_Load(DepartBoard* board, Sprite* sprite, DepartBoardArgs* args) {
    DepartObject* depart = board->depart;

    SpriteAnimation anim = Depart_board_Anim;

    anim.dataType  = args->dataType;
    anim.bits_7_9  = 5;
    anim.pos.x     = Depart_FloorPositions[depart->unk_0C].x + args->floor * 10 - 54;
    anim.pos.y     = Depart_FloorPositions[depart->unk_0C].y + args->floor * 37;
    anim.packIndex = args->unk_0C + 1;

    board->unk_80[0] = 1;
    board->unk_80[1] = 0;

    _Sprite_Load(&sprite[0], &anim);
    _Sprite_Load(&sprite[1], &anim);
}

static s32 DepartBoard_Init(TaskPool* pool, Task* task, void* args) {
    DepartBoard*     board     = task->data;
    DepartBoardArgs* boardArgs = args;

    board->depart = boardArgs->depart;
    Depart_board_Load(board, board->sprites, boardArgs);
    return 1;
}

static s32 DepartBoard_Update(TaskPool* pool, Task* task, void* args) {
    DepartBoard* board = task->data;

    for (s32 i = 0; i < 2; i++) {
        Sprite_Update(&board->sprites[i]);
    }
    return 1;
}

static s32 DepartBoard_Render(TaskPool* pool, Task* task, void* args) {
    DepartBoard* board = task->data;

    for (s32 i = 0; i < 2; i++) {
        if (board->unk_80[i] != 0) {
            Sprite_RenderFrame(&board->sprites[i]);
        }
    }
    return 1;
}

static s32 DepartBoard_Release(TaskPool* pool, Task* task, void* args) {
    DepartBoard* board = task->data;

    for (s32 i = 0; i < 2; i++) {
        Sprite_Release(&board->sprites[i]);
    }
    return 1;
}

s32 DepartBoard_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages data_ov043_020cae88 = {
        .initialize = DepartBoard_Init,
        .update     = DepartBoard_Update,
        .render     = DepartBoard_Render,
        .cleanup    = DepartBoard_Release,
    };
    return data_ov043_020cae88.iter[stage](pool, task, args);
}

s32 DepartBoard_CreateTask(TaskPool* pool, s32 dataType, u16 arg2, DepartObject* depart) {
    DepartBoardArgs args;

    args.dataType = dataType;
    args.depart   = depart;
    args.floor    = arg2;
    args.itemID   = depart->floors[arg2].itemID;

    ItemCategory category = Inventory_GetCategory(args.itemID);

    if (category == ITEM_CATEGORY_THREAD) {
        RawItemData itemData;
        Depart_GetItemData(&itemData, Inventory_GetCategorizedIndex(args.itemID));
        args.unk_0C = itemData.unk_00;
    } else if (category == ITEM_CATEGORY_FOOD) {
        RawFoodData foodData;
        Depart_GetFoodData(&foodData, Inventory_GetCategorizedIndex(args.itemID));
        args.unk_0C = foodData.unk_00;
    } else {
        RawTreasureData treasureData;
        Depart_GetTreasureData(&treasureData, Inventory_GetCategorizedIndex(args.itemID));
        args.unk_0C = treasureData.unk_00;
    }
    EasyTask_CreateTask(pool, &Tsk_Depart_board, NULL, 0, NULL, &args);
}
