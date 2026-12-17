#include "Interface/Phone/MenuBadge.h"

#ifdef REGION_USA
    #define NUMMONEY_SPRITE_COUNT 10 // label, 7 digits and two thousands separators
#else
    #define NUMMONEY_SPRITE_COUNT 8  // label and 7 digits
#endif

typedef struct {
    /* 0x000 */ Sprite           sprites[NUMMONEY_SPRITE_COUNT];
    /* 0x280 */ BOOL             visible[NUMMONEY_SPRITE_COUNT];
    /* 0x2A8 */ MenuBadgeObject* menuBadge;
    /* 0x2AC */ u8               digitCount;
} MenuBadge_numMoney; // Size: 0x2B0

typedef struct {
    /* 0x0 */ s32              dataType;
    /* 0x4 */ MenuBadgeObject* menuBadge;
    /* 0x8 */ u32              money;
} MenuBadge_numMoney_Args;

static SpriteFrameInfo* MenuBadge_numMoney_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
static s32              MenuBadge_numMoney_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_MenuBadge_numMoney = {"Tsk_MenuBadge_numMoney", MenuBadge_numMoney_RunTask,
                                                  sizeof(MenuBadge_numMoney)};

static const SpriteAnimation MenuBadge_numMoney_Anim = {
    .bits_0_1          = 0,
    .dataType          = 0,
    .bit_6             = 0,
    .bits_7_9          = 5,
    .bits_10_11        = 0,
    .bits_12_13        = 1,
    .bits_14_15        = 0,
    .unk_02.raw        = 0xC00,
    .pos               = {0x50, 0x50},
    .frameInfoCallback = MenuBadge_numMoney_GetFrameInfo,
    .callbackArg       = 0,
    .owner             = NULL,
    .binIden           = &MenuBadge_BinIdentifiers[2],
    .unk_18            = 0,
    .packIndex         = 0,
    .unk_1C            = 1,
    .unk_1E            = 0,
    .unk_20            = 0xD,
    .unk_22            = 2,
    .unk_24            = 0,
    .unk_26            = 2,
    .unk_28            = 3,
    .animIndex         = 1,
};

static void MenuBadge_numMoney_SplitDigits(MenuBadge_numMoney* numMoney, u32 money, u32* digits) {
    digits[0] = money / 1000000;
    u32 value = money % 1000000;

    digits[1] = value / 100000;
    value %= 100000;

    digits[2] = value / 10000;
    value %= 10000;

    digits[3] = value / 1000;
    value %= 1000;

    digits[4] = value / 100;
    value %= 100;

    digits[5] = value / 10;
    digits[6] = value % 10;

    for (s32 i = 0; i < NUMMONEY_SPRITE_COUNT; i++) {
        numMoney->visible[i] = TRUE;
    }

    numMoney->digitCount = 7;
    for (s32 i = 0; i < 6; i++) {
        if (digits[i] != 0) {
            break;
        }
        numMoney->visible[i + 1] = FALSE;
        numMoney->digitCount--;
    }

#ifdef REGION_USA
    if (money < 1000000) {
        numMoney->visible[8] = FALSE;
        if (money < 1000) {
            numMoney->visible[9] = FALSE;
        }
    }
#endif
}

static void MenuBadge_numMoney_UpdateFrames(MenuBadge_numMoney* numMoney) {
    u16              i;
    MenuBadgeObject* owner = numMoney->menuBadge;

    s16 labelFrame;
    s32 digitBase;
    s16 suffixFrame;

    u32 digits[7];
    MenuBadge_numMoney_SplitDigits(numMoney, owner->money, digits);

    if (MenuBadge_ClampMoney(owner, owner->moneyCapLevel) == 0) {
        labelFrame  = 0x49;
        digitBase   = 0x3F;
        suffixFrame = 0x5E;
    } else {
        labelFrame  = 0x54;
        digitBase   = 0x4A;
        suffixFrame = 0x5F;
    }

    MenuBadge_SetSpriteFrameFromPack(&numMoney->sprites[0], labelFrame, 3, 2);

    for (i = 0; i < 7; i++) {
        MenuBadge_SetSpriteFrameFromPack(&numMoney->sprites[i + 1], digitBase + digits[i], 3, 2);
    }

#ifdef REGION_USA
    MenuBadge_SetSpriteFrameFromPack(&numMoney->sprites[8], suffixFrame, 3, 2);
    MenuBadge_SetSpriteFrameFromPack(&numMoney->sprites[9], suffixFrame, 3, 2);
#endif
}

static SpriteFrameInfo* MenuBadge_numMoney_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallback(sprite, mode);
}

static void MenuBadge_numMoney_Load(MenuBadge_numMoney* numMoney, Sprite* sprites, MenuBadge_numMoney_Args* args) {
    u16              i;
    MenuBadgeObject* menuBadge = numMoney->menuBadge;
    SpriteAnimation  anim      = MenuBadge_numMoney_Anim;

#ifdef REGION_USA
    // Label, the 7 digits, then the two thousands separators
    s16 offsetX[10] = {-10, 0, 10, 16, 22, 32, 38, 44, 5, 27};
#endif

    s16 labelFrame;
    s32 digitBase;
    s16 suffixFrame;

    anim.dataType = args->dataType;

    u32 digits[7];
    MenuBadge_numMoney_SplitDigits(numMoney, args->money, digits);

    if (MenuBadge_ClampMoney(menuBadge, menuBadge->moneyCapLevel) == 0) {
        labelFrame  = 0x49;
        digitBase   = 0x3F;
        suffixFrame = 0x5E;
    } else {
        labelFrame  = 0x54;
        digitBase   = 0x4A;
        suffixFrame = 0x5F;
    }

    anim.animIndex = labelFrame;
#ifdef REGION_USA
    anim.pos.x = offsetX[0] + 37;
#else
    anim.pos.x = 22;
#endif
    anim.pos.y = 0xB9;
    _Sprite_Load(&sprites[0], &anim);

    for (i = 0; i < 7; i++) {
        anim.animIndex = digitBase + digits[i];
#ifdef REGION_USA
        anim.pos.x = offsetX[i + 1] + 37;
#else
        anim.pos.x = i * 8 + 30;
#endif
        anim.pos.y = 0xB9;
        _Sprite_Load(&sprites[i + 1], &anim);
    }

#ifdef REGION_USA
    anim.animIndex = suffixFrame;
    anim.pos.x     = offsetX[8] + 37;
    anim.pos.y     = 0xB9;
    _Sprite_Load(&sprites[8], &anim);

    anim.animIndex = suffixFrame;
    anim.pos.x     = offsetX[9] + 37;
    anim.pos.y     = 0xB9;
    _Sprite_Load(&sprites[9], &anim);
#endif
}

static s32 MenuBadge_numMoney_Init(TaskPool* pool, Task* task, void* args) {
    MenuBadge_numMoney*      numMoney = task->data;
    MenuBadge_numMoney_Args* initArgs = args;

    numMoney->menuBadge = initArgs->menuBadge;
    MenuBadge_numMoney_Load(numMoney, numMoney->sprites, initArgs);
    return 1;
}

static s32 MenuBadge_numMoney_Update(TaskPool* pool, Task* task, void* args) {
    MenuBadge_numMoney* numMoney = task->data;

    MenuBadge_numMoney_UpdateFrames(numMoney);
    for (s32 i = 0; i < NUMMONEY_SPRITE_COUNT; i++) {
        Sprite_Update(&numMoney->sprites[i]);
    }
    return 1;
}

static s32 MenuBadge_numMoney_Render(TaskPool* pool, Task* task, void* args) {
    MenuBadge_numMoney* numMoney = task->data;

    for (s32 i = 0; i < NUMMONEY_SPRITE_COUNT; i++) {
        if (numMoney->visible[i] != 0) {
            Sprite_RenderFrame(&numMoney->sprites[i]);
        }
    }
    return 1;
}

static s32 MenuBadge_numMoney_Release(TaskPool* pool, Task* task, void* args) {
    MenuBadge_numMoney* numMoney = task->data;

    for (s32 i = 0; i < NUMMONEY_SPRITE_COUNT; i++) {
        Sprite_Release(&numMoney->sprites[i]);
    }
    return 1;
}

static s32 MenuBadge_numMoney_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = MenuBadge_numMoney_Init,
        .update     = MenuBadge_numMoney_Update,
        .render     = MenuBadge_numMoney_Render,
        .cleanup    = MenuBadge_numMoney_Release,
    };
    return stages.iter[stage](pool, task, args);
}

s32 MenuBadge_numMoney_CreateTask(TaskPool* pool, s32 dataType, MenuBadgeObject* owner) {
    MenuBadge_numMoney_Args args;

    args.dataType  = dataType;
    args.menuBadge = owner;
    args.money     = owner->money;

    return EasyTask_CreateTask(pool, &Tsk_MenuBadge_numMoney, NULL, 0, NULL, &args);
}
