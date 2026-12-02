#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Psych/BtlCameraShake.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlFieldShake {
    s32               state;
    BattleCameraShake camera;
    s32               timer;
} BtlFieldShake; // Size: 0x20

static s32 BtlPsyAbsorb_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);
static s32 BtlPsy_FldShake_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

// Nonmatching: the shake task data comes out before the absorb task data.
static char             BtlPsyAbsorb_TaskName[20]    = "Tsk_BtlPsyAbsorb";
static char             BtlPsy_FldShake_TaskName[20] = "Tsk_BtlPsy_FldShake";
const TaskHandle        Tsk_BtlPsyAbsorb             = {BtlPsyAbsorb_TaskName, BtlPsyAbsorb_RunTask, 0};
static const TaskHandle Tsk_BtlPsy_FldShake = {BtlPsy_FldShake_TaskName, BtlPsy_FldShake_RunTask, sizeof(BtlFieldShake)};

static s32 BtlPsyAbsorb_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsychAbsorber* slots = &gBattle->psychAbsorber;

    switch (stage) {
        case 0:
            slots->onAbsorb = NULL;
            slots->cooldown = 0;
            break;
        case 1:
            if (slots->cooldown) {
                slots->cooldown--;
            }
            break;
    }
    return 1;
}

void BtlPsy_FldShake_CreateTask(void) {
    s32 args;

    BtlPsyUtil_CreateTask(&Tsk_BtlPsy_FldShake, &args);
}

static s32 BtlPsy_FldShake_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlFieldShake* shake;

    switch (stage) {
        default:
        case 0:
            shake = task->data;
            MI_CpuSet(shake, 0, sizeof(*shake));
            BtlCameraShake_Bind(&shake->camera, 0, 0);
            BtlCameraShake_Start(&shake->camera, 3, 0);
            shake->state = 0;
            return 1;
        case 1: {
            BtlFieldShake* shake = task->data;
            s32            active;
            active = 1;
            switch (shake->state) {
                case 0:
                    if (BtlCameraShake_Update(&shake->camera, 0x4000, 0, 0x4000)) {
                        shake->state = 1;
                        shake->timer = 15;
                    }
                    break;
                case 1:
                    BtlCameraShake_Update(&shake->camera, 0, 0, 0x4000);
                    if (--shake->timer == 0) {
                        shake->state = 2;
                    }
                    break;
                case 2:
                    if (BtlCameraShake_Update(&shake->camera, 2048, 0, 0x4000)) {
                        active = 0;
                    }
                    break;
            }
            return active;
        }
        case 2:
            return 1;
        case 3:
            shake = task->data;
            BtlCameraShake_Reset(&shake->camera);
            return 1;
    }
}
