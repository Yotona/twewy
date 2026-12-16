#include "Interface/Phone/NoiseReport.h"
#include <nitro/mi/cpumem.h>

typedef struct {
    /* 0x00 */ NrepBgLayer layers[4];
} NrepBG; // Size: 0xD0

static s32 NrepBG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const BinIdentifier NrepBG_BinIdentifier = {28, "Apl_Hor/Grp_Nrep_Back.bin"};

static const TaskHandle Tsk_NrepBG = {"Tsk_NrepBG", NrepBG_RunTask, sizeof(NrepBG)};

static const NrepBgDesc NrepBG_LayerDescs[4] = {
    {&NrepBG_BinIdentifier, 0, 1, 2, 8, 0x8000, 0, 4, DISPLAY_MAIN, 2, 2},
    {&NrepBG_BinIdentifier, 0, 1, 3, 8, 0x8000, 0, 0, DISPLAY_MAIN, 3, 0},
    {&NrepBG_BinIdentifier, 0, 4, 5, 9, 0x8000, 0, 2,  DISPLAY_SUB, 3, 2},
    {&NrepBG_BinIdentifier, 0, 4, 6, 9, 0x8000, 0, 0,  DISPLAY_SUB, 2, 3},
};

void NrepBG_CreateTask(void) {
    EasyTask_CreateTask(gNoiseReport->pool, &Tsk_NrepBG, NULL, 0, NULL, 0);
}

static s32 NrepBG_Init(NrepBG* bg, void* args) {
    s32               i;
    NrepBgLayer*      layer;
    const NrepBgDesc* desc;

    MI_CpuSet(bg, 0, sizeof(NrepBG));
    layer = bg->layers;
    desc  = NrepBG_LayerDescs;
    for (i = 0; i < 4; i++) {
        layer->engine   = desc->engine;
        layer->layer    = desc->layer;
        layer->priority = desc->priority;
        layer->hOffset = layer->vOffset = 0;
        layer->visible                  = TRUE;
        NoiseReport_LoadBgLayer(layer, desc);
        layer++;
        desc++;
    }
    NrepFont_CreateTask();
    bg->layers[1].blendCoeff0 = 6;
    bg->layers[1].blendCoeff1 = 10;
    bg->layers[1].blendLayer1 = 0x3F;
    bg->layers[2].blendCoeff0 = 31;
    bg->layers[2].blendCoeff1 = 31;
    bg->layers[2].blendLayer1 = 0x30;
    return 1;
}

static s32 NrepBG_Update(NrepBG* bg) {
    if (gNoiseReport->status.helpOpen != 0) {
        bg->layers[3].priority    = 1;
        bg->layers[1].visible     = TRUE;
        bg->layers[2].blendCoeff0 = 6;
        bg->layers[2].blendCoeff1 = 0;
        bg->layers[2].priority    = 1;
    } else {
        bg->layers[3].priority    = 3;
        bg->layers[1].visible     = FALSE;
        bg->layers[2].blendCoeff0 = 31;
        bg->layers[2].blendCoeff1 = 31;
        bg->layers[2].priority    = 2;
    }
    return 1;
}

static s32 NrepBG_Render(NrepBG* bg) {
    NoiseReport_ApplyBgLayer(&bg->layers[3]);
    NoiseReport_ApplyBgLayer(&bg->layers[2]);
    NoiseReport_ApplyBgLayer(&bg->layers[1]);
    return 1;
}

static s32 NrepBG_Destroy(NrepBG* bg) {
    NrepBgLayer* layer = bg->layers;
    for (s32 i = 0; i < 4; i++) {
        NoiseReport_ReleaseBgLayer(layer);
        layer++;
    }
    return 1;
}

static s32 NrepBG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    NrepBG* bg = task->data;
    switch (stage) {
        case 0:
            return NrepBG_Init(bg, args);
        case 1:
            return NrepBG_Update(bg);
        case 2:
            return NrepBG_Render(bg);
        case 3:
            return NrepBG_Destroy(bg);
        default:
            return 0;
    }
}
