#include "Engine/Core/OamMgr.h"
#include "Interface/Phone/MenuBadge.h"
#include <nitro/fx/fx_division.h>

// Sprites of the PP gauge; the battle, shutdown and mingle bars are stacked cumulatively.
enum {
#ifdef REGION_USA
    BPGAUGE_LABEL,
#endif
    BPGAUGE_BATTLE,
    BPGAUGE_SHUTDOWN,
    BPGAUGE_MINGLE,
    BPGAUGE_MASTERED,
    BPGAUGE_COUNT
};

typedef struct {
    /* 0x000 */ Sprite           sprites[BPGAUGE_COUNT];
    /* 0x140 */ BOOL             visible[BPGAUGE_COUNT];
    /* 0x154 */ MenuBadgeObject* menuBadge;
    /* 0x158 */ u16              rotation[BPGAUGE_COUNT];
    /* 0x164 */ s32              scaleX[BPGAUGE_COUNT];
    /* 0x178 */ s32              scaleY[BPGAUGE_COUNT];
} MenuBadge_bpGaugeU; // Size: 0x18C

typedef struct {
    /* 0x0 */ s32              dataType;
    /* 0x4 */ MenuBadgeObject* menuBadge;
} MenuBadge_bpGaugeU_Args;

static SpriteFrameInfo* MenuBadge_bpGaugeU_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
static s32              MenuBadge_bpGaugeU_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_MenuBadge_bpGaugeU = {"Tsk_MenuBadge_bpGaugeU", MenuBadge_bpGaugeU_RunTask,
                                                  sizeof(MenuBadge_bpGaugeU)};

static const SpriteAnimation MenuBadge_bpGaugeU_Anim = {
    .bits_0_1   = 1,
    .dataType   = 0,
    .bit_6      = 0,
    .bits_7_9   = 5,
    .bits_10_11 = 0,
    .bits_12_13 = 1,
    .bits_14_15 = 0,
    .unk_02.raw = 0xC00,
#ifdef REGION_USA
    .pos = {0, 0},
#else
    .pos = {41, 170},
#endif
    .frameInfoCallback = MenuBadge_bpGaugeU_GetFrameInfo,
    .callbackArg       = 0,
    .owner             = NULL,
    .binIden           = &MenuBadge_BinIdentifiers[5],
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

static void MenuBadge_bpGaugeU_SetSegment(MenuBadge_bpGaugeU* gauge, s32 index, s32 value, u32 max) {
    if (value == 0) {
        gauge->scaleX[index]  = 41;
        gauge->visible[index] = FALSE;
    } else {
#ifdef REGION_USA
        s32 scale = FX_Divide(value << 0xC, (max >> 1) << 0xC);
#else
        s32 scale = FX_Divide(value << 0xC, max << 0xC);
#endif

        if (scale < 41) {
            gauge->scaleX[index]  = 41;
            gauge->visible[index] = FALSE;
        } else {
            gauge->scaleX[index]  = scale;
            gauge->visible[index] = TRUE;
        }
    }
}

// Nonmatching: JP register allocation of the weighted PP values
static void MenuBadge_bpGaugeU_UpdateSegments(MenuBadge_bpGaugeU* gauge) {
    MenuBadgeObject* menuBadge = gauge->menuBadge;

    if (menuBadge->cursorBadge.level == menuBadge->cursorBadge.maxLevel) {
        gauge->visible[BPGAUGE_BATTLE]   = FALSE;
        gauge->visible[BPGAUGE_SHUTDOWN] = FALSE;
        gauge->visible[BPGAUGE_MINGLE]   = FALSE;
        gauge->visible[BPGAUGE_MASTERED] = TRUE;
        gauge->scaleX[BPGAUGE_MASTERED]  = 0x1000;
        return;
    }

    s32 a   = menuBadge->cursorBadge.battlePP;
    s32 b   = menuBadge->cursorBadge.shutdownPP;
    s32 c   = menuBadge->cursorBadge.minglePP;
    u32 max = menuBadge->cursorBadge.maxPP;

    s32 total = (c + (a + b)) << 0xC;
    if (total > 0) {
#ifdef REGION_USA
        s32 cWeighted = (c << 0xC) * 20;
        s32 bWeighted = (b << 0xC) * 9;
        s32 aWeighted = a << 0xC;
#else
        s32 bWeighted = (b << 0xC) * 9;
        s32 cWeighted = (c << 0xC) * 9;
        s32 aWeighted = a << 0xC;
#endif
        s32 ratio = FX_Divide(total, cWeighted + (bWeighted + (a << 0xC)));

        a = (s32)(((s64)aWeighted * ratio + 0x800) >> 0xC) >> 0xC;
        b = (s32)(((s64)bWeighted * ratio + 0x800) >> 0xC) >> 0xC;
        c = (s32)(((s64)cWeighted * ratio + 0x800) >> 0xC) >> 0xC;
    }

    MenuBadge_bpGaugeU_SetSegment(gauge, BPGAUGE_BATTLE, a, max);
    MenuBadge_bpGaugeU_SetSegment(gauge, BPGAUGE_SHUTDOWN, b + a, max);
    MenuBadge_bpGaugeU_SetSegment(gauge, BPGAUGE_MINGLE, a + (c + b), max);
    gauge->visible[BPGAUGE_MASTERED] = FALSE;
}

static SpriteFrameInfo* MenuBadge_bpGaugeU_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallback(sprite, mode);
}

static void MenuBadge_bpGaugeU_Load(MenuBadge_bpGaugeU* gauge, Sprite* sprites, MenuBadge_bpGaugeU_Args* args) {
    SpriteAnimation anim = MenuBadge_bpGaugeU_Anim;

    anim.dataType = (u16)args->dataType;
#ifdef REGION_USA
    anim.pos.x     = 0x8E;
    anim.pos.y     = 0x4D;
    anim.animIndex = 0x24;
    anim.unk_02.raw |= 2;
    _Sprite_Load(&sprites[BPGAUGE_LABEL], &anim);

    anim.pos.x     = 0x8F;
    anim.pos.y     = 0x49;
    anim.animIndex = 0x1C;
#else
    anim.pos.x     = 0x8F;
    anim.pos.y     = 0x49;
    anim.animIndex = 0x1C;
    anim.unk_02.raw &= ~2;
#endif
    _Sprite_Load(&sprites[BPGAUGE_BATTLE], &anim);

    anim.animIndex = 0x1D;
    _Sprite_Load(&sprites[BPGAUGE_SHUTDOWN], &anim);

    anim.animIndex = 0x1B;
    _Sprite_Load(&sprites[BPGAUGE_MINGLE], &anim);

    anim.animIndex = 0x23;
    _Sprite_Load(&sprites[BPGAUGE_MASTERED], &anim);

    for (s32 i = 0; i < BPGAUGE_COUNT; i++) {
        gauge->rotation[i] = 0;
        gauge->scaleX[i]   = 0x1000;
        gauge->scaleY[i]   = 0x1000;
        gauge->visible[i]  = TRUE;
    }

#ifdef REGION_USA
    gauge->visible[BPGAUGE_LABEL] = TRUE;
#endif
    gauge->visible[BPGAUGE_MASTERED] = FALSE;
    MenuBadge_bpGaugeU_UpdateSegments(gauge);
}

static s32 MenuBadge_bpGaugeU_Init(TaskPool* pool, Task* task, void* args) {
    MenuBadge_bpGaugeU*      gauge     = task->data;
    MenuBadge_bpGaugeU_Args* gaugeArgs = args;

    gauge->menuBadge = gaugeArgs->menuBadge;
    MenuBadge_bpGaugeU_Load(gauge, gauge->sprites, gaugeArgs);
    return 1;
}

static s32 MenuBadge_bpGaugeU_Update(TaskPool* pool, Task* task, void* args) {
    MenuBadge_bpGaugeU* gauge = task->data;

    MenuBadge_bpGaugeU_UpdateSegments(gauge);

    for (s32 i = 0; i < BPGAUGE_COUNT; i++) {
        Sprite_Update(&gauge->sprites[i]);
    }
    return 1;
}

static s32 MenuBadge_bpGaugeU_Render(TaskPool* pool, Task* task, void* args) {
    MenuBadge_bpGaugeU* gauge = task->data;

    for (s32 i = 0; i < BPGAUGE_COUNT; i++) {
        Sprite* sprite = &gauge->sprites[i];
        u32     affine = OamMgr_AllocAffineGroup(&g_OamMgr[1], gauge->rotation[i], gauge->scaleX[i], gauge->scaleY[i], 0);

        sprite->unk_0A.unk_00 = 1;
        sprite->unk_0A.unk_05 = affine;

        if (gauge->visible[i] != 0) {
            Sprite_RenderFrame(sprite);
        }
    }
    return 1;
}

static s32 MenuBadge_bpGaugeU_Release(TaskPool* pool, Task* task, void* args) {
    MenuBadge_bpGaugeU* gauge = task->data;

    for (s32 i = 0; i < BPGAUGE_COUNT; i++) {
        Sprite_Release(&gauge->sprites[i]);
    }
    return 1;
}

static s32 MenuBadge_bpGaugeU_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = MenuBadge_bpGaugeU_Init,
        .update     = MenuBadge_bpGaugeU_Update,
        .render     = MenuBadge_bpGaugeU_Render,
        .cleanup    = MenuBadge_bpGaugeU_Release,
    };
    return stages.iter[stage](pool, task, args);
}

s32 MenuBadge_bpGaugeU_CreateTask(TaskPool* pool, s32 dataType, MenuBadgeObject* badge) {
    MenuBadge_bpGaugeU_Args args;

    args.dataType  = dataType;
    args.menuBadge = badge;

    return EasyTask_CreateTask(pool, &Tsk_MenuBadge_bpGaugeU, NULL, 0, NULL, &args);
}
