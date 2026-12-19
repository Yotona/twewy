#include "Battle/Enemy/Boss/Boss00.h"

const TaskStages data_ov018_020ff2d8 = {
    func_ov018_020fdbf8,
    func_ov018_020fdc38,
    func_ov018_020fde50,
    func_ov018_020fde58,
};

// Unreferenced retail words after the four task-stage callbacks.
const u32 data_ov018_020ff2e8[2] = {0x11, 0x8D};

s32 func_ov018_020fdbf8(TaskPool* pool, Task* task, void* arg2) {
    Boss00LightRG* boss;

    boss = task->data;
    MI_CpuSet((void*)boss, 0U, 0x14U);
    data_ov018_020ff646 = 0;
    boss->args          = *(const Boss00LightArgs*)arg2;
    boss->active        = 1;
    return 1;
}

s32 func_ov018_020fdc38(TaskPool* pool, Task* task, void* arg2) {
    Boss00LightRG* boss;

    boss = task->data;
    if (boss->active != 0) {
        if (!(data_ov018_020ff646 & 0x10)) {
            if ((s32)(boss->args.x) < 0x80000) {
                if (data_ov018_020ff644 != 0) {
                    data_ov018_020ff646 &= ~1;
                    data_ov018_020ff646 |= 0xC;
                    boss->active = 0;
                    if (EasyFade_IsFading() == 0) {
                        EasyFade_FadeBothDisplays(FADER_SMOOTH, -0xA, 0x1000);
                    }
                    BtlSe_PlayPanned(SEIDX_SE_SBAT_SPOTLIGHT, (s32)(boss->args.x * 0x10) >> 0x10);
                }
            } else if (data_ov018_020ff640 != 0) {
                data_ov018_020ff646 &= ~2;
                data_ov018_020ff646 |= 0xC;
                boss->active = 0;
                if (EasyFade_IsFading() == 0) {
                    EasyFade_FadeBothDisplays(FADER_SMOOTH, -0xA, 0x1000);
                }
                BtlSe_PlayPanned(SEIDX_SE_SBAT_SPOTLIGHT, (s32)(boss->args.x * 0x10) >> 0x10);
            }
        }
    } else if ((s32)(boss->args.x) < 0x80000) {
        if (data_ov018_020ff644 == 0) {
            data_ov018_020ff646 |= 0xD;
            boss->active = 1;
            if (EasyFade_IsFading() == 0) {
                EasyFade_FadeBothDisplays(FADER_SMOOTH, 0xD, 0x1000);
            }
            if (gBattle->state != 2) {
                data_ov018_020ff646 &= ~4;
            }
            BtlSe_PlayPanned(SEIDX_SE_SBAT_SPOTLIGHT, (s32)(boss->args.x * 0x10) >> 0x10);
        }
    } else if (data_ov018_020ff640 == 0) {
        data_ov018_020ff646 |= 0xE;
        boss->active = 1;
        if (EasyFade_IsFading() == 0) {
            EasyFade_FadeBothDisplays(FADER_SMOOTH, 0xD, 0x1000);
        }
        if (gBattle->state != 2) {
            data_ov018_020ff646 &= ~4;
        }
        BtlSe_PlayPanned(SEIDX_SE_SBAT_SPOTLIGHT, (s32)(boss->args.x * 0x10) >> 0x10);
    }
    return 1;
}

s32 func_ov018_020fde50(TaskPool* pool, Task* task, void* args) {
    return 1;
}

s32 func_ov018_020fde58(TaskPool* pool, Task* task, void* args) {
    data_ov018_020ff646 = 0;
    return 1;
}

s32 func_ov018_020fde70(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov018_020ff2d8;
    return stages.iter[arg3](pool, task, arg2);
}
