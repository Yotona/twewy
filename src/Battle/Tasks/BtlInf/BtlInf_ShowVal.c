#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Tasks/BtlInf.h"
#include "Engine/File/DatMgr.h"

#include <nitro/mi/cpumem.h>
#include <stdarg.h>

typedef struct BtlInf_ShowValArgs {
    /* 0x00 */ const u16* mainValues[6]; // NULL leaves the row empty
    /* 0x18 */ const u16* subValues[6];
    /* 0x30 */ u16        count;
    /* 0x32 */ u16        reserved;
} BtlInf_ShowValArgs; // Size: 0x34

typedef struct BtlInf_ShowVal {
    /* 0x000 */ BattleSprite       mainSprite;
    /* 0x060 */ BattleSprite       subSprite;
    /* 0x0C0 */ BtlInf_ShowValArgs args;
    /* 0x0F4 */ s32                mainDigits[6][4]; // least significant first
    /* 0x154 */ u16                mainLengths[6];
    /* 0x160 */ s32                subDigits[6][4];
    /* 0x1C0 */ u16                subLengths[6];
    /* 0x1CC */ u16                state;
    /* 0x1CE */ u16                reserved;
    /* 0x1D0 */ void (*update)(struct BtlInf_ShowVal*);
    /* 0x1D4 */ s16  timer;
    /* 0x1D6 */ s16  phase;
    /* 0x1D8 */ BOOL isVisible;
} BtlInf_ShowVal; // Size: 0x1DC

static s32 BtlInf_ShowVal_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlInf_ShowVal = {"Tsk_BtlInf_ShowVal", BtlInf_ShowVal_RunTask, sizeof(BtlInf_ShowVal)};

static void BtlInf_ShowVal_SetUpdate(BtlInf_ShowVal* showVal, void (*update)(BtlInf_ShowVal*)) {
    showVal->update = update;
    showVal->timer  = 0;
    showVal->phase  = 0;
}

/// Splits `value` into four decimal digits, least significant first, and returns how many digits
/// are needed to show it.
static s32 BtlInf_ShowVal_SplitDigits(s32* digits, s32 value) {
    s32 remainder = value;

    digits[3] = remainder / 1000;
    remainder %= 1000;
    digits[2] = remainder / 100;
    remainder %= 100;
    digits[1] = remainder / 10;
    digits[0] = remainder % 10;

    if (value >= 1000) {
        return 4;
    }
    if (value >= 100) {
        return 3;
    }
    return value >= 10 ? 2 : 1;
}

/// Re-reads every watched value into its digits.
static void BtlInf_ShowVal_Refresh(BtlInf_ShowVal* showVal) {
    for (u16 i = 0; i < showVal->args.count; i++) {
        const u16* mainValue = showVal->args.mainValues[i];
        const u16* subValue  = showVal->args.subValues[i];

        if (mainValue) {
            showVal->mainLengths[i] = BtlInf_ShowVal_SplitDigits(showVal->mainDigits[i], *mainValue);
        }
        if (subValue) {
            showVal->subLengths[i] = BtlInf_ShowVal_SplitDigits(showVal->subDigits[i], *subValue);
        }
    }
}

static s32 BtlInf_ShowVal_Init(TaskPool* pool, Task* task, void* args) {
    BtlInf_ShowVal*     showVal = task->data;
    BtlInf_ShowValArgs* init    = args;

    MI_CpuSet(showVal, 0, sizeof(*showVal));
    showVal->args       = *init;
    gBattle->comboCount = 0;
    showVal->isVisible  = TRUE;
    showVal->phase      = 0;
    showVal->timer      = 0;
    showVal->state      = 0;
    BtlInf_ShowVal_SetUpdate(showVal, BtlInf_ShowVal_Refresh);
    BtlSprite_LoadDirect(DISPLAY_SUB, &showVal->mainSprite, &Iden_BtlMenu, 37, 39, 38, 61, 20);
    BtlSprite_SetPriority(&showVal->mainSprite, 0);
    BtlSprite_SetSortKey(&showVal->mainSprite, 0);
    BtlSprite_LoadDirect(DISPLAY_MAIN, &showVal->subSprite, &Iden_BtlMenu, 37, 39, 38, 61, 20);
    BtlSprite_SetPriority(&showVal->subSprite, 0);
    BtlSprite_SetSortKey(&showVal->subSprite, 0);
    return 1;
}

static s32 BtlInf_ShowVal_Update(TaskPool* pool, Task* task, void* args) {
    BtlInf_ShowVal* showVal = task->data;

    if (showVal->update) {
        showVal->update(showVal);
    }
    return 1;
}

// Nonmatching: regswap
static s32 BtlInf_ShowVal_Render(TaskPool* pool, Task* task, void* args) {
    BtlInf_ShowVal* showVal = task->data;

    if (showVal->isVisible == FALSE) {
        return 1;
    }
    s16 y = 170;
    for (u16 i = 0; i < showVal->args.count; i++) {
        if (showVal->args.mainValues[i] == NULL) {
            y -= 16;
            continue;
        }
        s16 x = 236;
        for (u16 digit = 0; digit < showVal->mainLengths[i]; digit++) {
            BtlSprite_SetAnim(&showVal->mainSprite, (s16)(showVal->mainDigits[i][digit] + 20), 0);
            BtlSprite_SetPosition(&showVal->mainSprite, x, y);
            BtlSprite_Update(&showVal->mainSprite);
            BtlSprite_Render(&showVal->mainSprite);
            x -= 8;
        }
        y -= 16;
    }
    s16 subY = 154;
    for (u16 i = 0; i < showVal->args.count; i++) {
        if (showVal->args.subValues[i] == NULL) {
            subY -= 16;
            continue;
        }
        s16 x = 236;
        for (u16 digit = 0; digit < showVal->subLengths[i]; digit++) {
            BtlSprite_SetAnim(&showVal->subSprite, (s16)(showVal->subDigits[i][digit] + 20), 0);
            BtlSprite_SetPosition(&showVal->subSprite, x, subY);
            BtlSprite_Update(&showVal->subSprite);
            BtlSprite_Render(&showVal->subSprite);
            x -= 8;
        }
        subY -= 16;
    }
    return 1;
}

static s32 BtlInf_ShowVal_Release(TaskPool* pool, Task* task, void* args) {
    BtlInf_ShowVal* showVal = task->data;

    BtlSprite_Release(&showVal->mainSprite);
    BtlSprite_Release(&showVal->subSprite);
    return 1;
}

static s32 BtlInf_ShowVal_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlInf_ShowVal_Init,
        .update     = BtlInf_ShowVal_Update,
        .render     = BtlInf_ShowVal_Render,
        .cleanup    = BtlInf_ShowVal_Release,
    };
    return stages.iter[stage](pool, task, args);
}

s32 BtlInf_ShowVal_Spawn(TaskPool* pool, ...) {
    BtlInf_ShowValArgs args;
    const u16*         mainValue;
    const u16*         subValue;
    u16                count;
    va_list            values;

    va_start(values, pool);
    mainValue = va_arg(values, const u16*);
    subValue  = va_arg(values, const u16*);
    count     = 0;
    while (mainValue || subValue) {
        args.mainValues[count] = mainValue;
        args.subValues[count]  = subValue;
        count++;
        mainValue = va_arg(values, const u16*);
        subValue  = va_arg(values, const u16*);
    }
    va_end(values);
    args.count = count;
    return EasyTask_CreateTask(pool, &Tsk_BtlInf_ShowVal, NULL, 0, NULL, &args);
}
