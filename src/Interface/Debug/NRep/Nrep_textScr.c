#include "Engine/IO/Input.h"
#include "Interface/Debug/NRep.h"
#include "Util/SysFont.h"
#include <nitro/fs/overlay.h>
#include <nitro/os/cache.h>
#include <nitro/reg.h>
#include <nitro/types.h>

typedef struct {
    /* 0x00 */ NRepContext* context;
    /* 0x04 */ SysFont      font;
    /* 0x80 */ u16          msgIndex;
    /* 0x82 */ u8           pad_82[0x2];
} NRepText;

typedef struct {
    /* 0x00 */ s32          unk_0;
    /* 0x04 */ NRepContext* context;
} NRepTextTaskArgs;

static s32 NRepText_Init(TaskPool* pool, Task* task, void* args);
static s32 NRepText_Update(TaskPool* pool, Task* task, void* args);
static s32 NRepText_Render(TaskPool* pool, Task* task, void* args);
static s32 NRepText_Release(TaskPool* pool, Task* task, void* args);
static s32 NRepText_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

void func_ov043_020c7420(NRepText* text) {
    SysFont_Init(&text->font);
    SysFont_SetColor(&text->font, 14);
}

void func_ov043_020c7440(NRepText* text) {
    NRepContext* ctx = text->context;
    VtxXY        pos = {8, 163};

    u16* map      = ctx->mainRes[1].screenMap;
    u16* charData = ctx->mainRes[1].charData;

    if ((map == NULL) || (charData == NULL)) {
        OS_WaitForever();
    }

    SysFont_SetPos(&text->font, pos.x, pos.y);
    SysFont_SetSpacing(&text->font, TRUE, 0);
    SysFont_SetMsg(&text->font, text->msgIndex);
    SysFont_DrawCurrentToScreen(&text->font, map + 2, charData + 2, 0);
}

s32 NRepText_Init(TaskPool* pool, Task* task, void* args) {
    NRepText*         text     = task->data;
    NRepTextTaskArgs* taskArgs = args;

    text->context  = taskArgs->context;
    text->msgIndex = 0x3388;
    func_ov043_020c7420(text);
    func_ov043_020c7440(text);
    return 1;
}

s32 NRepText_Update(TaskPool* pool, Task* task, void* args) {
    NRepText*    text = task->data;
    NRepContext* ctx  = text->context;

    if (InputStatus.buttonState.pressedButtons & INPUT_BUTTON_A) {
        text->msgIndex++;
        func_ov043_020c6f30(&ctx->mainRes[1], 0, 1, 2, 15, 1);
        func_ov043_020c7440(text);
    }
    return 1;
}

s32 NRepText_Render(TaskPool* pool, Task* task, void* args) {
    return 1;
}

s32 NRepText_Release(TaskPool* pool, Task* task, void* args) {
    NRepText* text = task->data;

    SysFont_Destroy(&text->font);
    return 1;
}

s32 NRepText_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages data_ov043_020cb514 = {
        .initialize = NRepText_Init,
        .update     = NRepText_Update,
        .render     = NRepText_Render,
        .cleanup    = NRepText_Release,
    };
    return data_ov043_020cb514.iter[stage](pool, task, args);
}

static const TaskHandle Tsk_Nrep_textScr = {"Tsk_Nrep_textScr", NRepText_RunTask, sizeof(NRepText)};

s32 NRepText_CreateTask(TaskPool* pool, s32 arg1, void* arg2) {
    NRepTextTaskArgs args;
    args.unk_0   = arg1;
    args.context = arg2;
    return EasyTask_CreateTask(pool, &Tsk_Nrep_textScr, NULL, 0, NULL, &args);
}
