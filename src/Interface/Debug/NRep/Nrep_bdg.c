#include "Interface/Debug/NRep.h"
#include "SpriteMgr.h"
#include <nitro/fs/overlay.h>
#include <nitro/os/cache.h>
#include <nitro/reg.h>
#include <nitro/types.h>

typedef struct {
    /* 0x00 */ Sprite       sprite;
    /* 0x40 */ s32          unk_40;
    /* 0x44 */ NRepContext* context;
} NRepCursor;

typedef struct {
    /* 0x00 */ s32          unk_0;
    /* 0x04 */ NRepContext* context;
    /* 0x08 */ u16          unk_8;
} NRepCursorTaskArgs;

static SpriteFrameInfo* NRepCursor_GetAnimInfo(Sprite* sprite, s32 arg, s32 mode);
static void             NRepCursor_Load(NRepCursor* arg0, Sprite* arg1, NRepCursorTaskArgs* args);
static s32              NRepCursor_Init(TaskPool* pool, Task* task, void* args);
static s32              NRepCursor_Update(TaskPool* pool, Task* task, void* args);
static s32              NRepCursor_Render(TaskPool* pool, Task* task, void* args);
static s32              NRepCursor_Release(TaskPool* pool, Task* task, void* args);
static s32              NrepCursor_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const SpriteAnimation data_ov043_020cb540 = {
    .bits_0_1          = 2,
    .dataType          = 0,
    .bit_6             = 0,
    .bits_7_9          = 5,
    .bits_10_11        = 0,
    .bits_12_13        = 1,
    .bits_14_15        = 0,
    .unk_02            = 0,
    .pos               = {80, 80},
    .frameInfoCallback = NRepCursor_GetAnimInfo,
    .callbackArg       = 0,
    .owner             = NULL,
    .binIden           = &NRep_BinIdentifiers[7],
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

SpriteFrameInfo* NRepCursor_GetAnimInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallbackSorted(sprite, mode, 0x384000);
}

void NRepCursor_Load(NRepCursor* cursor, Sprite* sprite, NRepCursorTaskArgs* args) {
    SpriteAnimation anim = data_ov043_020cb540;

    anim.dataType = args->unk_0;
    anim.pos.x    = ((args->unk_8 % 8) * 26) + 40;
    anim.pos.y    = ((args->unk_8 / 8) * 26) + 40;

    if (args->unk_8 < 16) {
        anim.bits_7_9 = 5;
    } else {
        anim.bits_7_9 = 6;
    }

    anim.packIndex = args->unk_8 + 1;
    cursor->unk_40 = 1;
    _Sprite_Load(sprite, &anim);
}

s32 NRepCursor_Init(TaskPool* pool, Task* task, void* args) {
    NRepCursor*         cursor   = task->data;
    NRepCursorTaskArgs* taskArgs = args;

    cursor->context = taskArgs->context;
    NRepCursor_Load(cursor, &cursor->sprite, taskArgs);
    return 1;
}

s32 NRepCursor_Update(TaskPool* pool, Task* task, void* args) {
    NRepCursor* cursor = task->data;

    Sprite_Update(&cursor->sprite);
    return 1;
}

s32 NRepCursor_Render(TaskPool* pool, Task* task, void* args) {
    NRepCursor* cursor = task->data;

    if (cursor->unk_40 != 0) {
        Sprite_RenderFrame(&cursor->sprite);
    }
    return 1;
}

s32 NRepCursor_Release(TaskPool* pool, Task* task, void* args) {
    NRepCursor* cursor = task->data;

    Sprite_Release(&cursor->sprite);
    return 1;
}

s32 NrepCursor_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages data_ov043_020cb530 = {
        .initialize = NRepCursor_Init,
        .update     = NRepCursor_Update,
        .render     = NRepCursor_Render,
        .cleanup    = NRepCursor_Release,
    };
    return data_ov043_020cb530.iter[stage](pool, task, args);
}

static const TaskHandle Tsk_Nrep_bdg = {"Tsk_Nrep_bdg", NrepCursor_RunTask, sizeof(NRepCursor)};

s32 NRepCursor_CreateTask(TaskPool* pool, s32 arg1, u16 arg2, NRepContext* context) {
    NRepCursorTaskArgs args;
    args.unk_0   = arg1;
    args.unk_8   = arg2;
    args.context = context;
    return EasyTask_CreateTask(pool, &Tsk_Nrep_bdg, NULL, 0, NULL, &args);
}
