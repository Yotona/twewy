#include "Interface/Screen/Depart.h"
#include "Util/SysFont.h"
#include "common_data.h"

typedef struct {
    /* 0x00 */ DepartObject* unk_00;
    /* 0x04 */ SysFont       font;
} DepartTextScrU; // Size: 0x80

typedef struct {
    /* 0x0 */ s32           dataType;
    /* 0x4 */ DepartObject* depart;
} DepartTextScrUArgs;

static s32 Depart_textScrU_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_Depart_textScrU = {"Tsk_Depart_textScrU", Depart_textScrU_RunTask, sizeof(DepartTextScrU)};

static void Depart_textScrU_InitFont(DepartTextScrU* textScrU) {
    SysFont_Init(&textScrU->font);
    SysFont_SetColor(&textScrU->font, 8);
}

static void Depart_textScrU_DrawShopName(DepartTextScrU* textScrU) {
    DepartObject* depart = textScrU->unk_00;

    u16* map      = depart->resources[2].screenMap;
    u16* charData = depart->resources[2].charData;

    if ((map == NULL) || (charData == NULL)) {
        OS_WaitForever();
    }

    SysFont_SetPos(&textScrU->font, 2, 6);
    SysFont_SetSpacing(&textScrU->font, TRUE, 0);
    SysFont_SetMsg(&textScrU->font, depart->unk_0A + SYSMSG_SHOP_NAMES_START);
    SysFont_DrawCurrentToScreen(&textScrU->font, map + 2, charData + 2, 0);
}

static s32 Depart_textScrU_Init(TaskPool* pool, Task* task, void* args) {
    DepartTextScrU*     textScrU     = task->data;
    DepartTextScrUArgs* textScrUArgs = args;

    textScrU->unk_00 = textScrUArgs->depart;
    Depart_textScrU_InitFont(textScrU);
    Depart_textScrU_DrawShopName(textScrU);
    return 1;
}

static s32 Depart_textScrU_Update(TaskPool* pool, Task* task, void* args) {
    return 1;
}

static s32 Depart_textScrU_Render(TaskPool* pool, Task* task, void* args) {
    return 1;
}

static s32 Depart_textScrU_Release(TaskPool* pool, Task* task, void* args) {
    DepartTextScrU* textScrU = task->data;

    SysFont_Destroy(&textScrU->font);
    return 1;
}

static s32 Depart_textScrU_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = Depart_textScrU_Init,
        .update     = Depart_textScrU_Update,
        .render     = Depart_textScrU_Render,
        .cleanup    = Depart_textScrU_Release,
    };
    return stages.iter[stage](pool, task, args);
}

s32 Depart_textScrU_CreateTask(TaskPool* pool, s32 dataType, DepartObject* depart) {
    DepartTextScrUArgs args;
    args.dataType = dataType;
    args.depart   = depart;
    return EasyTask_CreateTask(pool, &Tsk_Depart_textScrU, NULL, 0, NULL, &args);
}