#include "Interface/Screen/Depart.h"
#include "Util/SysFont.h"
#include "common_data.h"

typedef struct {
    /* 0x000 */ DepartObject* depart;
    /* 0x004 */ SysFont       unk_004[5];
    /* 0x270 */ SysFont       unk_270[5];
} DepartTextScr; // Size: 0x4DC

typedef struct {
    /* 0x0 */ s32           dataType;
    /* 0x4 */ DepartObject* depart;
} DepartTextScrArgs;

s32 DepartTextScr_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_Depart_textScr = {"Tsk_Depart_textScr", DepartTextScr_RunTask, sizeof(DepartTextScr)};

void Depart_textScr_InitFonts(DepartTextScr* textScr) {
    s32 i;
    for (i = 0; i < 5; i++) {
        SysFont_Init(&textScr->unk_004[i]);
        SysFont_Init(&textScr->unk_270[i]);
    }

    for (i = 0; i < 5; i++) {
        SysFont_SetColor(&textScr->unk_004[i], 14);
        SysFont_SetColor(&textScr->unk_270[i], 14);
    }
}

void Depart_textScr_DrawFloors(DepartTextScr* textScr) {
    DepartObject* depart = textScr->depart;
    u16           i;

    u16* map      = depart->resources[6].screenMap;
    u16* charData = depart->resources[6].charData;

    if ((map == NULL) || (charData == NULL)) {
        OS_WaitForever();
    }

    for (i = 0; i < 5; i++) {
        if (depart->floors[i].shopId != 0xFFFF) {
            s16 y = i * 37 + Depart_FloorPositions[depart->unk_0C].y;
            s16 x = i * 10 + Depart_FloorPositions[depart->unk_0C].x;

            SysFont_SetPos(&textScr->unk_004[i], x - 35, y - 11);
            SysFont_SetPos(&textScr->unk_270[i], x - 35, y + 3);
            SysFont_SetSpacing(&textScr->unk_004[i], TRUE, 0);
            SysFont_SetSpacing(&textScr->unk_270[i], TRUE, 0);
            SysFont_SetMsg(&textScr->unk_004[i], depart->floors[i].shopId + SYSMSG_SHOP_GENRES_START);
            SysFont_SetMsg(&textScr->unk_270[i], depart->floors[i].shopId + SYSMSG_SHOP_NAMES_START);
            SysFont_SetHAlign(&textScr->unk_004[i], 0, 106);
            SysFont_SetHAlign(&textScr->unk_270[i], 0, 106);
            SysFont_DrawCurrentToScreen(&textScr->unk_004[i], map + 2, charData + 2, 0);
            SysFont_DrawCurrentToScreen(&textScr->unk_270[i], map + 2, charData + 2, 0);
        }
    }
}

s32 DepartTextScr_Init(TaskPool* pool, Task* task, void* args) {
    DepartTextScr*     textScr     = task->data;
    DepartTextScrArgs* textScrArgs = args;

    textScr->depart = textScrArgs->depart;
    Depart_textScr_InitFonts(textScr);
    Depart_textScr_DrawFloors(textScr);
    return 1;
}

s32 DepartTextScr_Update(TaskPool* pool, Task* task, void* args) {
    return 1;
}

s32 DepartTextScr_Render(TaskPool* pool, Task* task, void* args) {
    return 1;
}

s32 DepartTextScr_Release(TaskPool* pool, Task* task, void* args) {
    DepartTextScr* textScr = task->data;

    for (s32 i = 0; i < 5; i++) {
        SysFont_Destroy(&textScr->unk_004[i]);
        SysFont_Destroy(&textScr->unk_270[i]);
    }
    return 1;
}

s32 DepartTextScr_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = DepartTextScr_Init,
        .update     = DepartTextScr_Update,
        .render     = DepartTextScr_Render,
        .cleanup    = DepartTextScr_Release,
    };
    return stages.iter[stage](pool, task, args);
}

s32 DepartTextScr_CreateTask(TaskPool* pool, s32 dataType, DepartObject* depart) {
    DepartTextScrArgs args;
    args.dataType = dataType;
    args.depart   = depart;
    return EasyTask_CreateTask(pool, &Tsk_Depart_textScr, NULL, 0, NULL, &args);
}