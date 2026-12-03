#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Tasks/BtlInf.h"
#include "Save/Savefile.h"

typedef struct BtlInf_Exp {
    /* 0x000 */ BattleSprite label;
    /* 0x060 */ BattleSprite digits[5]; // least significant first
    /* 0x240 */ s32          value;     // exp to the next level currently displayed
    /* 0x244 */ s16          digitCount;
    /* 0x246 */ s16          timer;     // frames left to show the panel
} BtlInf_Exp;                           // Size: 0x248

static s32 BtlInf_Exp_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlInf_Exp = {"Tsk_BtlInf_Exp", BtlInf_Exp_RunTask, sizeof(BtlInf_Exp)};

/// Splits `value` (clamped to 0..99999) into decimal digits, least significant first, and returns
/// how many digits are needed to show it.
static s32 BtlInf_Exp_SplitDigits(s32* digits, s32 value) {
    if (value < 0) {
        value = 0;
    }
    if (value > 99999) {
        value = 99999;
    }

    s32 remainder = value % 10000;
    digits[4]     = value / 10000;
    digits[3]     = remainder / 1000;
    remainder %= 1000;
    digits[2] = remainder / 100;
    remainder %= 100;
    digits[1] = remainder / 10;
    digits[0] = remainder % 10;

    if (value >= 10000) {
        return 5;
    }
    if (value >= 1000) {
        return 4;
    }
    if (value >= 100) {
        return 3;
    }
    return value >= 10 ? 2 : 1;
}

/// Latches the current exp to the next level and points the digit sprites at its digits.
static void BtlInf_Exp_Refresh(BtlInf_Exp* exp) {
    s32 digits[5];

    exp->value      = gSaveData.battleExpToNextLevel;
    exp->digitCount = BtlInf_Exp_SplitDigits(digits, exp->value);
    for (s32 i = 0; i < exp->digitCount; i++) {
        BtlSprite_SetAnim(&exp->digits[i], (s16)digits[i], 0);
    }
}

static s32 BtlInf_Exp_Init(TaskPool* pool, Task* task, void* args) {
    BtlInf_Exp* exp = task->data;

    BtlSprite_LoadDirect(DISPLAY_SUB, &exp->label, &Iden_BtlMenu, 7, 9, 8, 63, 0);
    BtlSprite_SetPosition(&exp->label, 6, 15);
    BtlSprite_SetPriority(&exp->label, 0);
    for (s32 i = 0; i < 5; i++) {
        BtlSprite_LoadDirect(DISPLAY_SUB, &exp->digits[i], &Iden_BtlMenu, 37, 39, 38, 63, 0);
        BtlSprite_SetPriority(&exp->digits[i], 0);
    }
    BtlInf_Exp_Refresh(exp);
    exp->timer = 0;
    return 1;
}

static s32 BtlInf_Exp_Update(TaskPool* pool, Task* task, void* args) {
    BtlInf_Exp* exp = task->data;

    if (gSaveData.battleMaxLevel < 100 && exp->value != gSaveData.battleExpToNextLevel) {
        exp->timer = 180;
        BtlInf_Exp_Refresh(exp);
    }
    if (exp->timer > 0) {
        exp->timer--;
    }
    BtlSprite_Update(&exp->label);
    for (s32 i = 0; i < exp->digitCount; i++) {
        BtlSprite_Update(&exp->digits[i]);
    }
    return 1;
}

static s32 BtlInf_Exp_Render(TaskPool* pool, Task* task, void* args) {
    BtlInf_Exp* exp = task->data;

    if (exp->timer <= 0) {
        return 1;
    }
    BtlSprite_Render(&exp->label);
    s16 x = 6 + (exp->digitCount - 1) * 7;
    for (s32 i = 0; i < exp->digitCount; i++) {
        BtlSprite_SetPosition(&exp->digits[i], (s16)(x - i * 7), 15);
        BtlSprite_Render(&exp->digits[i]);
    }
    return 1;
}

static s32 BtlInf_Exp_Release(TaskPool* pool, Task* task, void* args) {
    BtlInf_Exp* exp = task->data;

    BtlSprite_Release(&exp->label);
    for (s32 i = 0; i < 5; i++) {
        BtlSprite_Release(&exp->digits[i]);
    }
    return 1;
}

static s32 BtlInf_Exp_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlInf_Exp_Init,
        .update     = BtlInf_Exp_Update,
        .render     = BtlInf_Exp_Render,
        .cleanup    = BtlInf_Exp_Release,
    };
    if (BtlMgr_IsStageFrozen(stage)) {
        return 1;
    } else {
        return stages.iter[stage](pool, task, args);
    }
}
