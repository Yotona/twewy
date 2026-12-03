#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Tasks/BtlInf.h"
#include "Save/Savefile.h"

#include <nitro/mi/cpumem.h>

typedef struct BtlInf_Timer {
    /* 0x00 */ BattleSprite sprite;
    /* 0x60 */ u16          minutes[2]; // least significant digit first
    /* 0x64 */ u16          seconds[2];
    /* 0x68 */ u16          hundredths[2];
    /* 0x6C */ u16          unk_6C;
    /* 0x6E */ u16          pad_6E;
    /* 0x70 */ void (*update)(struct BtlInf_Timer* timer);
    /* 0x74 */ u16  state;
    /* 0x76 */ u16  count;
    /* 0x78 */ BOOL isVisible;
} BtlInf_Timer; // Size: 0x7C

static s32 BtlInf_Timer_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlInf_Timer = {"Tsk_BtlInf_Timer", BtlInf_Timer_RunTask, sizeof(BtlInf_Timer)};

static void BtlInf_Timer_SetUpdate(BtlInf_Timer* timer, void (*update)(BtlInf_Timer*)) {
    timer->update = update;
    timer->state  = 0;
    timer->count  = 0;
}

/// Splits the battle clear time into its displayed digits.
// Nonmatching: regswap, instruction reordering
static void BtlInf_Timer_SetDigits(BtlInf_Timer* timer) {
    u32 frames     = gSaveData.battleClearTime;
    u16 hundredths = frames * 100 / 60 % 100;
    u16 seconds    = frames / 60;
    u16 minutes    = seconds / 60;

    hundredths %= 100;
    seconds %= 60;
    minutes %= 100;

    if (frames >= 100 * 60 * 60) {
        timer->hundredths[0] = 9;
        timer->hundredths[1] = 9;
        timer->seconds[0]    = 9;
        timer->seconds[1]    = 5;
        timer->minutes[0]    = 9;
        timer->minutes[1]    = 9;
    } else {
        timer->hundredths[0] = hundredths % 10;
        timer->hundredths[1] = hundredths / 10;
        timer->seconds[0]    = seconds % 10;
        timer->seconds[1]    = seconds / 10;
        timer->minutes[0]    = minutes % 10;
        timer->minutes[1]    = minutes / 10;
    }
}

static s32 BtlInf_Timer_Init(TaskPool* pool, Task* task, void* args) {
    BtlInf_Timer* timer = task->data;

    MI_CpuSet(timer, 0, sizeof(*timer));
    gBattle->comboCount = 0;
    timer->isVisible    = TRUE;
    timer->count        = 0;
    timer->state        = 0;
    timer->unk_6C       = 0;
    BtlInf_Timer_SetUpdate(timer, BtlInf_Timer_SetDigits);
    BtlSprite_LoadDirect(DISPLAY_MAIN, &timer->sprite, &Iden_BtlMenu, 37, 39, 38, 61, 55);
    BtlSprite_SetPriority(&timer->sprite, 0);
    BtlSprite_SetSortKey(&timer->sprite, 0);
    return 1;
}

static s32 BtlInf_Timer_Update(TaskPool* pool, Task* task, void* args) {
    BtlInf_Timer* timer = task->data;

    if (timer->update) {
        timer->update(timer);
    }
    return 1;
}

static inline void BtlInf_Timer_DrawCell(BtlInf_Timer* timer, s16 anim, s16 x) {
    BtlSprite_SetAnim(&timer->sprite, anim, 0);
    BtlSprite_SetPosition(&timer->sprite, x, 170);
    BtlSprite_Update(&timer->sprite);
    BtlSprite_Render(&timer->sprite);
}

static s32 BtlInf_Timer_Render(TaskPool* pool, Task* task, void* args) {
    BtlInf_Timer* timer = task->data;

    if (timer->isVisible == FALSE) {
        return 1;
    }
    BtlInf_Timer_DrawCell(timer, timer->hundredths[0] + 20, 240);
    BtlInf_Timer_DrawCell(timer, timer->hundredths[1] + 20, 232);
    BtlInf_Timer_DrawCell(timer, timer->seconds[0] + 20, 221);
    BtlInf_Timer_DrawCell(timer, timer->seconds[1] + 20, 213);
    BtlInf_Timer_DrawCell(timer, timer->minutes[0] + 20, 204);
    if (timer->minutes[1]) {
        BtlInf_Timer_DrawCell(timer, timer->minutes[1] + 20, 196);
    }
    BtlInf_Timer_DrawCell(timer, 55, 196);
    return 1;
}

static s32 BtlInf_Timer_Release(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release(task->data);
    return 1;
}

static s32 BtlInf_Timer_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlInf_Timer_Init,
        .update     = BtlInf_Timer_Update,
        .render     = BtlInf_Timer_Render,
        .cleanup    = BtlInf_Timer_Release,
    };
    return stages.iter[stage](pool, task, args);
}
