#include "Interface/Phone/MenuBadge.h"

typedef struct {
    /* 0x000 */ Sprite           sprites[4];
    /* 0x100 */ BOOL             visible[3];
    /* 0x10C */ MenuBadgeObject* menuBadge;
    /* 0x110 */ u16              slot;
} MenuBadge_bdgNum; // Size: 0x114

typedef struct {
    /* 0x0 */ s32              dataType;
    /* 0x4 */ MenuBadgeObject* menuBadge;
    /* 0x8 */ u16              slot;
    /* 0xA */ u16              pinId;
    /* 0xC */ u16              count;
} MenuBadge_bdgNum_Args;

static SpriteFrameInfo* MenuBadge_bdgNum_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
static s32              MenuBadge_bdgNum_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const struct BadgeCountDigits {
    u16 tens;
    u16 ones;
} data_ov043_020c8900 = {1, 1};

static const TaskHandle Tsk_MenuBadge_bdgNum = {"Tsk_MenuBadge_bdgNum", MenuBadge_bdgNum_RunTask, sizeof(MenuBadge_bdgNum)};

static const SpriteAnimation MenuBadge_bdgNum_Anim = {
    .bits_0_1          = 2,
    .dataType          = 0,
    .bit_6             = 0,
    .bits_7_9          = 5,
    .bits_10_11        = 0,
    .bits_12_13        = 1,
    .bits_14_15        = 0,
    .unk_02.raw        = 0xC00,
    .pos               = {0x50, 0x50},
    .frameInfoCallback = MenuBadge_bdgNum_GetFrameInfo,
    .callbackArg       = 0,
    .owner             = NULL,
    .binIden           = &MenuBadge_BinIdentifiers[2],
    .unk_18            = 0,
    .packIndex         = 0,
    .unk_1C            = 4,
    .unk_1E            = 0,
    .unk_20            = 0xD,
    .unk_22            = 2,
    .unk_24            = 0,
    .unk_26            = 5,
    .unk_28            = 6,
    .animIndex         = 1,
};

static SpriteFrameInfo* MenuBadge_bdgNum_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallbackSorted(sprite, mode, 0x3A2000);
}

// Nonmatching: scheduling of the badge frame sprite fields
static void MenuBadge_bdgNum_Load(MenuBadge_bdgNum* bdgNum, Sprite* sprites, MenuBadge_bdgNum_Args* args) {
    SpriteAnimation anim = MenuBadge_bdgNum_Anim;

    struct BadgeCountDigits digits  = data_ov043_020c8900;
    s32                     xOffset = 0;

    anim.dataType = args->dataType;

    if (args->pinId == 0xFFFF) {
        bdgNum->visible[0] = FALSE;
        bdgNum->visible[1] = FALSE;
        bdgNum->visible[2] = FALSE;
    } else {
        u16 count = args->count;

        if (count < 10) {
            digits.tens = count;
            digits.ones = 0;

            bdgNum->visible[0] = TRUE;
            bdgNum->visible[1] = TRUE;
            bdgNum->visible[2] = FALSE;
        } else {
            digits.tens = count / 10;
            digits.ones = count % 10;
            xOffset     = -2;

            bdgNum->visible[0] = TRUE;
            bdgNum->visible[1] = TRUE;
            bdgNum->visible[2] = TRUE;
        }
    }

    anim.bits_0_1  = 2;
    anim.bits_7_9  = 6;
    anim.binIden   = &MenuBadge_BinIdentifiers[2];
    anim.unk_22    = 2;
    anim.unk_1C    = 4;
    anim.unk_20    = 13;
    anim.unk_26    = 5;
    anim.unk_28    = 6;
    anim.animIndex = 24;
    anim.pos.x     = MenuBadge_SlotPositions[args->slot].x + xOffset;
    anim.pos.y     = MenuBadge_SlotPositions[args->slot].y + 19;
    _Sprite_Load(&sprites[0], &anim);

    anim.animIndex = digits.tens + 25;
    anim.pos.x     = MenuBadge_SlotPositions[args->slot].x + xOffset;
    anim.pos.y     = MenuBadge_SlotPositions[args->slot].y + 19;
    _Sprite_Load(&sprites[1], &anim);

    anim.animIndex = digits.ones + 25;
    anim.pos.x     = MenuBadge_SlotPositions[args->slot].x + 4 + xOffset;
    anim.pos.y     = MenuBadge_SlotPositions[args->slot].y + 19;
    _Sprite_Load(&sprites[2], &anim);

    anim.bits_0_1  = 0;
    anim.bits_7_9  = 5;
    anim.binIden   = &MenuBadge_BinIdentifiers[2];
    anim.unk_22    = 2;
    anim.unk_1C    = 1;
    anim.unk_20    = 13;
    anim.unk_26    = 2;
    anim.unk_28    = 3;
    anim.animIndex = 3;
    anim.pos.x     = MenuBadge_SlotPositions[args->slot].x;
    anim.pos.y     = MenuBadge_SlotPositions[args->slot].y + 19;
    _Sprite_Load(&bdgNum->sprites[3], &anim);
}

static s32 MenuBadge_bdgNum_Init(TaskPool* pool, Task* task, void* args) {
    MenuBadge_bdgNum*      bdgNum   = task->data;
    MenuBadge_bdgNum_Args* initArgs = args;

    bdgNum->menuBadge = initArgs->menuBadge;
    MenuBadge_bdgNum_Load(bdgNum, bdgNum->sprites, initArgs);
    bdgNum->slot = initArgs->slot;
    return 1;
}

static s32 MenuBadge_bdgNum_Update(TaskPool* pool, Task* task, void* args) {
    MenuBadge_bdgNum* bdgNum = task->data;
    s32               i;

    Sprite_Update(&bdgNum->sprites[3]);
    for (i = 0; i < 3; i++) {
        Sprite_Update(&bdgNum->sprites[i]);
    }
    return 1;
}

static s32 MenuBadge_bdgNum_Render(TaskPool* pool, Task* task, void* args) {
    MenuBadge_bdgNum* bdgNum = task->data;
    s32               i;

    if (bdgNum->menuBadge->slotVisible[bdgNum->slot] == 1) {
        if (bdgNum->visible[0] != 0) {
            Sprite_RenderFrame(&bdgNum->sprites[3]);
        }
        for (i = 0; i < 3; i++) {
            if (bdgNum->visible[i] != 0) {
                Sprite_RenderFrame(&bdgNum->sprites[i]);
            }
        }
    }
    return 1;
}

static s32 MenuBadge_bdgNum_Release(TaskPool* pool, Task* task, void* args) {
    MenuBadge_bdgNum* bdgNum = task->data;
    s32               i;

    Sprite_Release(&bdgNum->sprites[3]);
    for (i = 0; i < 3; i++) {
        Sprite_Release(&bdgNum->sprites[i]);
    }
    return 1;
}

static s32 MenuBadge_bdgNum_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = MenuBadge_bdgNum_Init,
        .update     = MenuBadge_bdgNum_Update,
        .render     = MenuBadge_bdgNum_Render,
        .cleanup    = MenuBadge_bdgNum_Release,
    };
    return stages.iter[stage](pool, task, args);
}

s32 MenuBadge_bdgNum_CreateTask(TaskPool* pool, s32 dataType, u16 index, MenuBadgeObject* owner) {
    MenuBadge_bdgNum_Args args;

    args.slot      = index;
    args.menuBadge = owner;
    args.dataType  = dataType;
    args.pinId     = owner->slots[index]->pinId;
    args.count     = owner->slots[index]->count;

    return EasyTask_CreateTask(pool, &Tsk_MenuBadge_bdgNum, NULL, 0, NULL, &args);
}
