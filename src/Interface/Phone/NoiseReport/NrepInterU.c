#include "Interface/Phone/NoiseReport.h"
#include <nitro/mi/cpumem.h>

typedef struct {
    /* 0x000 */ Sprite sprites[15];
    /* 0x3C0 */ s32    unk_3C0;
} NrepInterU; // Size: 0x3C4

typedef struct {
    /* 0x0 */ s32 animIndex;
    /* 0x4 */ s16 x;
    /* 0x6 */ s16 y;
} NrepPartLayout; // Size: 0x8

static s32 NrepInterU_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

#ifdef REGION_USA
static const BinIdentifier NrepInterU_BinIdentifier = {43, "Apl_Hor/Grp_Nrep_PartsU.bin"};
#else
static const BinIdentifier NrepInterU_BinIdentifier = {42, "Apl_Hor/Grp_Nrep_PartsU.bin"};
#endif

static const NrepPartLayout NrepInterU_Parts[15] = {
    { 1,   5,  21},
    { 2,  48,  21},
    { 3,  92,  21},
    { 4, 131,  21},
    { 5, 170,  21},
    { 6, 203,  21},
    { 7,   5,  37},
    { 8,   5, 157},
    { 9,   5,  48},
    {10,   5,  74},
    {11,   5, 100},
    {12,   5, 126},
    {27, 165, 160},
    {25,   7,  96},
    {26, 249,  96},
};

void NrepInterU_CreateTask(void) {
    static const TaskHandle Tsk_NrepInterU = {"Tsk_NrepInterU", NrepInterU_RunTask, sizeof(NrepInterU)};

    EasyTask_CreateTask(gNoiseReport->pool, &Tsk_NrepInterU, NULL, 0, NULL, 0);
}

static s32 NrepInterU_Init(NrepInterU* inter, void* args) {
    SpriteAnimation anim;

    NoiseReportData_InitAnim(&anim, 1, gNoiseReport->dataSlot, &NrepInterU_BinIdentifier, 1, 2, 3, 4);
    MI_CpuSet(inter, 0, sizeof(NrepInterU));
    for (s32 i = 0; i < 15; i++) {
        _Sprite_Load(&inter->sprites[i], &anim);
        NoiseReportData_SetAnimation(&inter->sprites[i], NrepInterU_Parts[i].animIndex);
        inter->sprites[i].posX          = NrepInterU_Parts[i].x;
        inter->sprites[i].posY          = NrepInterU_Parts[i].y;
        inter->sprites[i].unk_0A.unk_10 = 2;
    }
    inter->sprites[13].unk_0A.unk_10 = 1;
    inter->sprites[14].unk_0A.unk_10 = 1;
    NrepPreview_CreateTask(&NrepInterU_BinIdentifier);
    return 1;
}

static s32 NrepInterU_Update(NrepInterU* inter) {
    for (s32 i = 0; i < 15; i++) {
        Sprite_Update(&inter->sprites[i]);
    }
    return 1;
}

static s32 NrepInterU_Render(NrepInterU* inter) {
    for (s32 i = 0; i < 15; i++) {
        if (i == 13 || i == 14) {
            if (gNoiseReport->status.helpOpen == 0) {
                continue;
            }
            if (i == 13 && gNoiseReport->status.helpPage <= 1) {
                continue;
            }
            if (i == 14 && gNoiseReport->status.helpPage >= 5) {
                continue;
            }
        }
        if (i == 12 && NoiseReportData_GetRecord(gNoiseReport->status.selected)->bestTime != 0) {
            continue;
        }
        Sprite_RenderFrame(&inter->sprites[i]);
    }
    return 1;
}

static s32 NrepInterU_Destroy(NrepInterU* inter) {
    for (s32 i = 0; i < 15; i++) {
        Sprite_Release(&inter->sprites[i]);
    }
    return 1;
}

static s32 NrepInterU_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    NrepInterU* inter = task->data;

    switch (stage) {
        case 0:
            return NrepInterU_Init(inter, args);
        case 1:
            return NrepInterU_Update(inter);
        case 2:
            return NrepInterU_Render(inter);
        case 3:
            return NrepInterU_Destroy(inter);
        default:
            return 0;
    }
}
