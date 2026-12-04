#include "Battle/Core/BtlList.h"
// Psych feat 22 "Awa" sub-task: the small projectiles the feat fires across the
// screen.  Each projectile owns one BattleSprite and its own chase parameters;
// the task is created by `func_ov006_020f0744` from BtlFeat22's update step.

#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Engine/EasyTask.h"
#include "Engine/Resources/ScreenMapper.h"
#include <nitro/mi/cpumem.h>

/// MARK: Local types

/// Sprite and motion parameters shared by the task data and its spawn argument
/// block; `Awa_Init` copies it in one go.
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
} AwaCore; // Size: 0x8C

typedef struct Awa {
    /* 0x00 */ s32 (**stateCallbacks)(struct Awa*);
    /* 0x04 */ s32     unk_04;
    /* 0x08 */ AwaCore core;
    /* 0x94 */ s16     unk_94;
    /* 0x96 */ s16     stateCounter;
    /* 0x98 */ u16     unk_98;
    /* 0x9A */ char    unk_9A[0xA0 - 0x9A];
    /* 0xA0 */ fx32    gravityScale;
    /* 0xA4 */ fx32    gravityStep;
    /* 0xA8 */ char    unk_A8[0xAC - 0xA8];
    /* 0xAC */ s16     unk_AC;
    /* 0xAE */ s16     unk_AE;
    /* 0xB0 */ s16     unk_B0;
} Awa; // Size: 0xB4

typedef struct {
    /* 0x00 */ s32     unk_00;
    /* 0x04 */ char    unk_04[0x08 - 0x04];
    /* 0x08 */ AwaCore core;
} AwaArgs; // Size: 0x94

/// MARK: Forward declarations

s32 func_ov006_020f048c(Awa* awa);
s32 func_ov006_020f0494(Awa* awa);
s32 func_ov006_020f04d4(Awa* awa);
s32 func_ov006_020f0558(TaskPool* pool, Task* task, void* args);
s32 func_ov006_020f061c(TaskPool* pool, Task* task, void* args);
s32 func_ov006_020f06a0(TaskPool* pool, Task* task, void* args);
s32 func_ov006_020f06e4(TaskPool* pool, Task* task, void* args);
s32 func_ov006_020f06fc(TaskPool* pool, Task* task, void* args, s32 stage);

/// MARK: External data

extern BinIdentifier Iden_BtlSpecialBito;
extern s32           BtlActSp00_Released;

/// Set once BtlFeat22 has torn the display down; the projectiles stop updating.
extern s32 data_ov006_020f1060[8];

/// MARK: Data

s32 (*data_ov006_020f1034[3])(Awa*) = {
    func_ov006_020f0494,
    func_ov006_020f04d4,
    func_ov006_020f048c,
};

char data_ov006_020f1040[0x20] = "Tsk_BtlFeat22_Awa";

const TaskHandle data_ov006_020f0e18 = {data_ov006_020f1040, func_ov006_020f06fc, sizeof(Awa)};

const TaskStages data_ov006_020f0e24 = {
    .initialize = func_ov006_020f0558,
    .update     = func_ov006_020f061c,
    .render     = func_ov006_020f06a0,
    .cleanup    = func_ov006_020f06e4,
};

/// MARK: Functions

void func_ov006_020f0464(Awa* awa) {
    awa->stateCounter++;
    awa->unk_AC = 0;
    awa->unk_AE = 0;
    awa->unk_B0 = 0;
}

void func_ov006_020f0484(Awa* awa, s32 (**callbacks)(Awa*)) {
    awa->stateCallbacks = callbacks;
}

s32 func_ov006_020f048c(Awa* awa) {
    return 1;
}

s32 func_ov006_020f0494(Awa* awa) {
    awa->unk_94       = 0x32 - (awa->core.unk_80 >> 12);
    awa->core.unk_7C  = 0x10000;
    awa->gravityScale = 0x3000;
    awa->gravityStep  = 0x29;
    awa->unk_98       = 0;
    func_ov006_020f0464(awa);
    return 2;
}

// Nonmatching: the 12.12 fixed-point multiply is instruction-identical but
// mwcc schedules the two field update halves the other way round.
s32 func_ov006_020f04d4(Awa* awa) {
    s32 delta;

    awa->core.posX += awa->core.horizontalStep;
    delta = (s32)(((s64)awa->core.verticalStep * awa->gravityScale + 0x800) >> 12);
    awa->unk_98++;
    awa->unk_98 &= 1;
    awa->core.posY += delta;
    awa->gravityScale += awa->gravityStep;
    if (awa->core.posY < -0x28000) {
        func_ov006_020f0464(awa);
    }
    return 0;
}

/// Sprite setup; the whole spawn parameter block is copied over the task data.
s32 func_ov006_020f0558(TaskPool* pool, Task* task, void* args) {
    Awa*     awa     = task->data;
    AwaArgs* awaArgs = args;

    MI_CpuSet(awa, 0, sizeof(Awa));
    awa->unk_04 = awaArgs->unk_00;
    awa->core   = awaArgs->core;

    BtlSprite_LoadDirect(DISPLAY_SUB, &awa->core.sprite, &Iden_BtlSpecialBito, 0x20, 0x22, 0x21, 0x13, 0);
    BtlSprite_SetAnim(&awa->core.sprite, 0, 0);
    BtlSprite_SetFlip(&awa->core.sprite, 0);
    BtlSprite_SetPriority(&awa->core.sprite, 0);
    func_ov006_020f0484(awa, data_ov006_020f1034);
    return 1;
}

s32 func_ov006_020f061c(TaskPool* pool, Task* task, void* args) {
    Awa* awa = task->data;
    s32  result;

    if (awa->stateCallbacks[awa->stateCounter] == NULL) {
        return 0;
    }
    do {
        result = awa->stateCallbacks[awa->stateCounter](awa);
    } while (result == 2);
    if (result == 1) {
        return 0;
    }
    if (data_ov006_020f1060[0] != 0) {
        return 0;
    }
    BtlSprite_Update(&awa->core.sprite);
    if (BtlActSp00_Released != 1) {
        return 1;
    }
    return 0;
}

s32 func_ov006_020f06a0(TaskPool* pool, Task* task, void* args) {
    Awa* awa = task->data;

    BtlSprite_SetPosition(&awa->core.sprite, (awa->core.posX * 0x10) >> 0x10, (awa->core.posY * 0x10) >> 0x10);
    BtlSprite_SetSortKey(&awa->core.sprite, 4);
    BtlSprite_Render(&awa->core.sprite);
    return 1;
}

s32 func_ov006_020f06e4(TaskPool* pool, Task* task, void* args) {
    Awa* awa = task->data;

    BtlSprite_Release(&awa->core.sprite);
    return 0;
}

/// Dispatches to the stage function selected by `stage`.
s32 func_ov006_020f06fc(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = data_ov006_020f0e24;

    return stages.iter[stage](pool, task, args);
}

// Nonmatching: two of the five argument stores are swapped relative to the
// retail build.
void func_ov006_020f0744(s32 x, s32 y, s32 horizontalStep) {
    AwaArgs args;

    args.core.horizontalStep = horizontalStep;
    args.core.unk_68         = 0;
    args.core.verticalStep   = -0x1000;
    args.core.posY           = y;
    args.core.posX           = x;

    EasyTask_CreateTask(&gBattle->specialPool, &data_ov006_020f0e18, NULL, 0, NULL, &args);
}
