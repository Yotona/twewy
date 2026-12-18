#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Partner/Beat.h"
#include "Battle/Tasks/BtlCutIn.h"
#include "Engine/EasyTask.h"
#include "FixedPoint.h"
#include <nitro/fx.h>
#include <nitro/mi/cpumem.h>

/// Sprite and motion parameters shared by the task data and its spawn arguments,
/// copied over in one go by Init.
typedef struct {
    /* 0x00 */ BattleSprite sprite;
    /* 0x60 */ fx32         posX;
    /* 0x64 */ fx32         posY;
    /* 0x68 */ s32          unk_68;
    /* 0x6C */ fx32         verticalStep; // scaled by gravityScale
    /* 0x70 */ fx32         horizontalStep;
    /* 0x74 */ char         unk_74[0x7C - 0x74];
    /* 0x7C */ s32          unk_7C;
    /* 0x80 */ s32          unk_80;
    /* 0x84 */ char         unk_84[0x8C - 0x84];
} BtlFeat22_Awa_Core; // Size: 0x8C

/// A bubble that floats up the sub screen during the third fusion.
typedef struct BtlFeat22_Awa {
    /* 0x00 */ s32 (**stateCallbacks)(struct BtlFeat22_Awa*);
    /* 0x04 */ s32                unk_04;
    /* 0x08 */ BtlFeat22_Awa_Core core;
    /* 0x94 */ s16                unk_94;
    /* 0x96 */ s16                stateCounter;
    /* 0x98 */ u16                unk_98;
    /* 0x9A */ char               unk_9A[0xA0 - 0x9A];
    /* 0xA0 */ fx32               gravityScale;
    /* 0xA4 */ fx32               gravityStep;
    /* 0xA8 */ char               unk_A8[0xAC - 0xA8];
    /* 0xAC */ s16                unk_AC;
    /* 0xAE */ s16                unk_AE;
    /* 0xB0 */ s16                unk_B0;
} BtlFeat22_Awa; // Size: 0xB4

typedef struct {
    /* 0x00 */ s32                unk_00;
    /* 0x04 */ char               unk_04[0x08 - 0x04];
    /* 0x08 */ BtlFeat22_Awa_Core core;
} BtlFeat22_Awa_Args; // Size: 0x94

static s32 BtlFeat22_Awa_End(BtlFeat22_Awa* awa);
static s32 BtlFeat22_Awa_Start(BtlFeat22_Awa* awa);
static s32 BtlFeat22_Awa_Rise(BtlFeat22_Awa* awa);
static s32 BtlFeat22_Awa_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

/// State steps: 0 = keep running, 1 = end the task, 2 = run the next state this frame.
static s32 (*BtlFeat22_Awa_States[3])(BtlFeat22_Awa*) = {
    BtlFeat22_Awa_Start,
    BtlFeat22_Awa_Rise,
    BtlFeat22_Awa_End,
};

static const TaskHandle Tsk_BtlFeat22_Awa = {"Tsk_BtlFeat22_Awa", BtlFeat22_Awa_RunTask, sizeof(BtlFeat22_Awa)};

static void BtlFeat22_Awa_NextState(BtlFeat22_Awa* awa) {
    awa->stateCounter++;
    awa->unk_AC = 0;
    awa->unk_AE = 0;
    awa->unk_B0 = 0;
}

static void BtlFeat22_Awa_SetStates(BtlFeat22_Awa* awa, s32 (**callbacks)(BtlFeat22_Awa*)) {
    awa->stateCallbacks = callbacks;
}

static s32 BtlFeat22_Awa_End(BtlFeat22_Awa* awa) {
    return 1;
}

static s32 BtlFeat22_Awa_Start(BtlFeat22_Awa* awa) {
    awa->unk_94       = 50 - F2I(awa->core.unk_80);
    awa->core.unk_7C  = I2F(16);
    awa->gravityScale = I2F(3);
    awa->gravityStep  = 41;
    awa->unk_98       = 0;
    BtlFeat22_Awa_NextState(awa);
    return 2;
}

/// Floats up, speeding up, until the bubble leaves the top of the screen.
static s32 BtlFeat22_Awa_Rise(BtlFeat22_Awa* awa) {
    s32 delta = FX_Mul(awa->core.verticalStep, awa->gravityScale);

    awa->core.posX += awa->core.horizontalStep;
    awa->unk_98++;
    awa->unk_98 &= 1;
    awa->core.posY += delta;
    awa->gravityScale += awa->gravityStep;
    if (awa->core.posY < -I2F(40)) {
        BtlFeat22_Awa_NextState(awa);
    }
    return 0;
}

static s32 BtlFeat22_Awa_Init(TaskPool* pool, Task* task, void* args) {
    BtlFeat22_Awa*      awa     = task->data;
    BtlFeat22_Awa_Args* awaArgs = args;

    MI_CpuSet(awa, 0, sizeof(BtlFeat22_Awa));
    awa->unk_04 = awaArgs->unk_00;
    awa->core   = awaArgs->core;

    BtlSprite_LoadDirect(DISPLAY_SUB, &awa->core.sprite, &Iden_BtlSpecialBito, 32, 34, 33, 19, 0);
    BtlSprite_SetAnim(&awa->core.sprite, 0, 0);
    BtlSprite_SetFlip(&awa->core.sprite, FALSE);
    BtlSprite_SetPriority(&awa->core.sprite, 0);
    BtlFeat22_Awa_SetStates(awa, BtlFeat22_Awa_States);
    return 1;
}

static s32 BtlFeat22_Awa_Update(TaskPool* pool, Task* task, void* args) {
    BtlFeat22_Awa* awa = task->data;
    s32            result;

    if (awa->stateCallbacks[awa->stateCounter] == NULL) {
        return 0;
    }
    do {
        result = awa->stateCallbacks[awa->stateCounter](awa);
    } while (result == 2);
    if (result == 1) {
        return 0;
    }
    if (BtlFeat22_Ended[0]) {
        return 0;
    }
    BtlSprite_Update(&awa->core.sprite);
    if (BtlActSp00_Released != 1) {
        return 1;
    }
    return 0;
}

static s32 BtlFeat22_Awa_Render(TaskPool* pool, Task* task, void* args) {
    BtlFeat22_Awa* awa = task->data;

    BtlSprite_SetPosition(&awa->core.sprite, F2Ix(awa->core.posX), F2Ix(awa->core.posY));
    BtlSprite_SetSortKey(&awa->core.sprite, 4);
    BtlSprite_Render(&awa->core.sprite);
    return 1;
}

static s32 BtlFeat22_Awa_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlFeat22_Awa* awa = task->data;

    BtlSprite_Release(&awa->core.sprite);
    return 0;
}

static s32 BtlFeat22_Awa_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlFeat22_Awa_Init,
        .update     = BtlFeat22_Awa_Update,
        .render     = BtlFeat22_Awa_Render,
        .cleanup    = BtlFeat22_Awa_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}

void BtlFeat22_Awa_CreateTask(s32 x, s32 y, s32 horizontalStep) {
    BtlFeat22_Awa_Args args;

    args.core.horizontalStep = horizontalStep;
    args.core.unk_68         = 0;
    args.core.posX           = x;
    args.core.posY           = y;
    args.core.verticalStep   = -FX32_ONE;

    EasyTask_CreateTask(&gBattle->specialPool, &Tsk_BtlFeat22_Awa, NULL, 0, NULL, &args);
}
