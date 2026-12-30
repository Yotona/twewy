#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Enemy/Boss/Boss00.h"
#include "Engine/EasyTask.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "FixedPoint.h"
#include <nitro/mi/cpumem.h>

/// Creation parameters of a Boss00 spotlight, copied whole into the task.
typedef struct Boss00LightArgs {
    /* 0x00 */ s32 x; // left or right half of the field (vs. 0x80000)
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} Boss00LightArgs; // Size: 0x10

typedef struct Boss00Light_RG {
    /* 0x00 */ Boss00LightArgs args;
    /* 0x10 */ s32             active;
} Boss00Light_RG; // Size: 0x14

static s32 Boss00Light_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_Boss00Light_RG = {"Task_Boss00Light_RG", Boss00Light_RG_RunTask, sizeof(Boss00Light_RG)};

static s32 Boss00Light_RG_Init(TaskPool* pool, Task* task, void* args) {
    Boss00Light_RG* boss = task->data;

    MI_CpuSet(boss, 0, sizeof(*boss));
    data_ov018_020ff646 = 0;
    boss->args          = *(const Boss00LightArgs*)args;
    boss->active        = 1;
    return 1;
}

static s32 Boss00Light_RG_Update(TaskPool* pool, Task* task, void* args) {
    Boss00Light_RG* boss = task->data;

    if (boss->active) {
        if (!(data_ov018_020ff646 & 0x10)) {
            if (boss->args.x < I2F(128)) {
                if (data_ov018_020ff644) {
                    data_ov018_020ff646 &= ~1;
                    data_ov018_020ff646 |= 0xC;
                    boss->active = 0;
                    if (EasyFade_IsFading() == 0) {
                        EasyFade_FadeBothDisplays(FADER_SMOOTH, -10, 0x1000);
                    }
                    BtlSe_PlayPanned(SEIDX_SE_SBAT_SPOTLIGHT, (boss->args.x * 16) >> 0x10);
                }
            } else if (data_ov018_020ff640) {
                data_ov018_020ff646 &= ~2;
                data_ov018_020ff646 |= 0xC;
                boss->active = 0;
                if (EasyFade_IsFading() == 0) {
                    EasyFade_FadeBothDisplays(FADER_SMOOTH, -10, 0x1000);
                }
                BtlSe_PlayPanned(SEIDX_SE_SBAT_SPOTLIGHT, (boss->args.x * 16) >> 0x10);
            }
        }
    } else if (boss->args.x < I2F(128)) {
        if (data_ov018_020ff644 == 0) {
            data_ov018_020ff646 |= 0xD;
            boss->active = 1;
            if (EasyFade_IsFading() == 0) {
                EasyFade_FadeBothDisplays(FADER_SMOOTH, 13, 0x1000);
            }
            if (gBattle->state != 2) {
                data_ov018_020ff646 &= ~4;
            }
            BtlSe_PlayPanned(SEIDX_SE_SBAT_SPOTLIGHT, (boss->args.x * 16) >> 0x10);
        }
    } else if (data_ov018_020ff640 == 0) {
        data_ov018_020ff646 |= 0xE;
        boss->active = 1;
        if (EasyFade_IsFading() == 0) {
            EasyFade_FadeBothDisplays(FADER_SMOOTH, 13, 0x1000);
        }
        if (gBattle->state != 2) {
            data_ov018_020ff646 &= ~4;
        }
        BtlSe_PlayPanned(SEIDX_SE_SBAT_SPOTLIGHT, (boss->args.x * 16) >> 0x10);
    }
    return 1;
}

static s32 Boss00Light_RG_Render(TaskPool* pool, Task* task, void* args) {
    return 1;
}

static s32 Boss00Light_RG_Destroy(TaskPool* pool, Task* task, void* args) {
    data_ov018_020ff646 = 0;
    return 1;
}

static s32 Boss00Light_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = Boss00Light_RG_Init,
        .update     = Boss00Light_RG_Update,
        .render     = Boss00Light_RG_Render,
        .cleanup    = Boss00Light_RG_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}
