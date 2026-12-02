#include "Battle/Psych/BtlMic.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlTouch.h"
#include "Engine/Core/System.h"
#include <nitro/mi/cpumem.h>

static s32  BtlMic_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);
static void BtlMic_OnSamplesReady(s32 result, BtlMicInput* input);

static const TaskHandle Tsk_BtlMic = {"Tsk_BtlMic", BtlMic_RunTask, sizeof(BtlMicInput*)};

// Nonmatching: loop entry test
void BtlMic_Init(void) {
    s32 i;

    func_020405d4();
    func_02040ac0();
    BtlMicInput* input = &gBattle->microphone;
    for (i = 0; i < 32; i++) {
        input->samples[i] = 0;
    }
    input->sampling.type        = 2;
    input->sampling.buffer      = input->samples;
    input->sampling.size        = 32;
    input->sampling.rate        = 4189;
    input->sampling.loop        = FALSE;
    input->sampling.callback    = BtlMic_OnSamplesReady;
    input->sampling.callbackArg = input;
    func_02041030(1);
    func_02041048(1);
    input->cooldown = 180;
}

void BtlMic_CreateTask(void) {
    BtlMicInput* input = &gBattle->microphone;

    EasyTask_CreateTask(&gBattle->commonPool, &Tsk_BtlMic, NULL, 0, NULL, &input);
}

s32 BtlMic_IsSoundDetected(void) {
    BtlMicInput* input = &gBattle->microphone;

    return input->cooldown ? FALSE : input->detected;
}

/// Sampling callback: flags whether any sample of the buffer is loud; only positive samples count.
// Nonmatching: loop entry test
static void BtlMic_OnSamplesReady(s32 result, BtlMicInput* input) {
    s32 i;

    input->detected = FALSE;
    for (i = 0; i < 32; i++) {
        if (input->samples[i] > 100) {
            input->detected = TRUE;
        }
    }
}

static inline BOOL BtlMic_IsSuppressed(void) {
    if (SystemStatusFlags.unk_10) {
        return TRUE;
    }
    return FALSE;
}

static s32 BtlMic_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    switch (stage) {
        default:
        case 0: {
            BtlMicInput** state  = task->data;
            BtlMicInput** source = args;
            *state               = *source;
            return 1;
        }
        case 1: {
            BtlMicInput** state = task->data;
            BtlMicInput*  input = *state;
            if (input->cooldown) {
                input->cooldown--;
            } else if (BtlMic_IsSuppressed()) {
                input->cooldown = 180;
            }
            func_02040770(&(*state)->sampling);
            return 1;
        }
        case 2:
            BtlMic_IsSoundDetected();
            return 1;
        case 3:
            return 1;
    }
}

BOOL BtlMic_HasFullPinSet(void) {
    s32 count = 0;

    s32 seen[6];
    MI_CpuSet(seen, 0, sizeof(seen));

    for (BattleBadgeActor* actor = BtlList_GetHead(&gBattle->badges); actor; actor = BtlList_GetNext(&actor->node)) {
        if (actor->kind >= 212 && actor->kind <= 217) {
            s32 index = actor->kind - 212;
            if (seen[index] == FALSE) {
                seen[index] = TRUE;
                count++;
            }
        }
    }
    return count == 6;
}
