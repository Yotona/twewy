#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Enemy/Boss/Boss04.h"
#include "Engine/EasyTask.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/Math/Random.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include <nitro/mi/cpumem.h>

/// Boss04's screen flicker task: every `interval` frames it toggles a flash faded in over `fadeSpeed`.
typedef struct BtlBoss04_Lightning {
    /* 0x0 */ s32 timer;
    /* 0x4 */ s32 interval;
    /* 0x8 */ s32 fadeSpeed;
    /* 0xC */ s32 unk_0C;
} BtlBoss04_Lightning;

static s32 BtlBoss04_Lightning_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlBoss04_Lightning = {"Tsk_BtlBoss04_Lightning", BtlBoss04_Lightning_RunTask,
                                            sizeof(BtlBoss04_Lightning)};

static BtlBoss04_Lightning* gBoss04Lightning;

static s32 BtlBoss04_Lightning_Init(TaskPool* pool, Task* task, void* args) {
    BtlBoss04_Lightning* flicker = task->data;

    MI_CpuSet(flicker, 0, sizeof(*flicker));
    if (gBoss04Lightning != NULL) {
        return 0;
    }
    gBoss04Lightning        = flicker;
    flicker->unk_0C         = gBoss04IsAltForm;
    gBoss04LightningEnabled = 1;
    return 1;
}

static s32 BtlBoss04_Lightning_Update(TaskPool* pool, Task* task, void* args) {
    const s32            flashStyleCount = 5;
    s32                  gBoss04LightningFlash2;
    BtlBoss04_Lightning* flicker = task->data;

    if (gBattle->flags & BATTLE_FLAG_FIELDS_STOPPED) {
        return 0;
    }
    if (gBoss04LightningEnabled == 0) {
        return 1;
    }
    if (flicker->timer > flicker->interval) {
        if (gBoss04LightningFlash == 0) {
            gBoss04LightningFlash2 = 1;
        } else {
            gBoss04LightningFlash2 = 0;
        }
        gBoss04LightningFlash = gBoss04LightningFlash2;
        flicker->timer        = 0;
        if (gBoss04LightningFlash) {
            u16 roll           = RNG_Next(flashStyleCount);
            flicker->interval  = (s16)(RNG_Next(3) + 1);
            flicker->fadeSpeed = RNG_Next(0x1801) + 0x800;
            EasyFade_FadeBothDisplays(FADER_SMOOTH, roll + 1, flicker->fadeSpeed);
            BtlSe_Play(SEIDX_SE_B004_THUNDER01);
        } else if (RNG_Next(2)) {
            flicker->interval = (s16)(RNG_Next(18) + 3);
        } else {
            flicker->interval = (s16)(RNG_Next(181) + 120);
        }
    }
    if (flicker->timer > 0) {
        EasyFade_FadeBothDisplays(FADER_LINEAR, 0, flicker->fadeSpeed);
    }
    flicker->timer++;
    return 1;
}

static s32 BtlBoss04_Lightning_Render(TaskPool* pool, Task* task, void* args) {
    return 1;
}

static s32 BtlBoss04_Lightning_Destroy(TaskPool* pool, Task* task, void* args) {
    gBoss04Lightning        = NULL;
    gBoss04LightningFlash   = 0;
    gBoss04LightningEnabled = 0;
    return 1;
}

static s32 BtlBoss04_Lightning_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlBoss04_Lightning_Init,
        .update     = BtlBoss04_Lightning_Update,
        .render     = BtlBoss04_Lightning_Render,
        .cleanup    = BtlBoss04_Lightning_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}
