#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Tasks/BtlInf.h"
#include "Engine/File/BinMgr.h"

#include <nitro/mi/cpumem.h>

typedef struct BtlInf_Star {
    /* 0x00 */ BattleSprite sprite;
    /* 0x60 */ s16          starAnim;   // 0 = filled, 1 = empty
    /* 0x62 */ s16          stepAnim;   // current charge step as an animation index
    /* 0x64 */ s16          progressLo; // progress digits as animation indices, least significant first
    /* 0x66 */ s16          progressHi;
    /* 0x68 */ s16          nextLo;     // next step length digits, least significant first
    /* 0x6A */ s16          nextHi;
    /* 0x6C */ s8           step;       // last seen charge step
    /* 0x6D */ s8           progress;   // last seen progress
    /* 0x6E */ s8           next;       // last seen step length
    /* 0x6F */ char         unk_6F;
    /* 0x70 */ BOOL         isComplete; // the charge step reached the step count
} BtlInf_Star;                          // Size: 0x74

static s32 BtlInf_Star_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlInf_Star = {"Tsk_BtlInf_Star", BtlInf_Star_RunTask, sizeof(BtlInf_Star)};

/// Splits `value` (clamped to 0..99) into two decimal digits, least significant first, and
/// returns how many digits are needed to show it.
static s32 BtlInf_Star_SplitDigits(s32* digits, s32 value) {
    if (value < 0) {
        value = 0;
    }
    if (value > 99) {
        value = 99;
    }

    digits[1] = value / 10;
    digits[0] = value % 10;

    if (value >= 10) {
        return 2;
    }
    return 1;
}

/// Draws `sprite` with animation `anim` at (`posX`, `posY`).
static void BtlInf_Star_DrawCell(BattleSprite* sprite, u16 anim, s32 posX, s32 posY) {
    BtlSprite_SetAnim(sprite, anim, 0);
    BtlSprite_SetPosition(sprite, posX, posY);
    BtlSprite_Update(sprite);
    BtlSprite_Render(sprite);
}

/// Writes the animation indices of `value`'s two decimal digits to `digits`.
static void BtlInf_Star_SetDigits(s16* digits, s32 value) {
    s32 split[2];

    BtlInf_Star_SplitDigits(split, value);
    digits[0] = split[0] + 2;
    digits[1] = split[1] + 2;
}

/// Refreshes every element of the panel whose charge-command value changed.
static void BtlInf_Star_Refresh(BtlInf_Star* star) {
    BattleCmdDeck* charge = gBattle->cmdDeck;

    if (star->step != charge->stars) {
        star->step     = charge->stars;
        star->stepAnim = star->step + 2;
        if (star->step >= charge->maxStars) {
            star->isComplete = TRUE;
            star->starAnim   = 1;
        } else {
            star->isComplete = FALSE;
            star->starAnim   = 0;
        }
    }
    if (charge->progress != star->progress) {
        star->progress = charge->progress;
        BtlInf_Star_SetDigits(&star->progressLo, star->progress);
    }
    if (charge->threshold != star->next) {
        star->next = charge->threshold;
        BtlInf_Star_SetDigits(&star->nextLo, star->next);
    }
}

/// Whether the charge command asked for the panel to be hidden.
static BOOL BtlInf_Star_IsHidden(void) {
    if (gBattle->cmdDeck->flags & BTL_CMD_DECK_FLAG_DISABLED) {
        return TRUE;
    }
    return FALSE;
}

static s32 BtlInf_Star_Init(TaskPool* pool, Task* task, void* args) {
    BtlInf_Star* star = task->data;

    MI_CpuSet(star, 0, sizeof(*star));
    star->step       = 0;
    star->progress   = 0;
    star->next       = 0;
    star->isComplete = FALSE;

    BtlSprite_LoadDirect(DISPLAY_SUB, &star->sprite, &Iden_BtlMenu, 25, 27, 26, 63, 0);
    BtlSprite_SetPriority(&star->sprite, 0);

    star->starAnim = 0;
    star->stepAnim = star->step + 2;
    BtlInf_Star_SetDigits(&star->progressLo, star->progress);
    BtlInf_Star_SetDigits(&star->nextLo, star->next);
    return 1;
}

static s32 BtlInf_Star_Update(TaskPool* pool, Task* task, void* args) {
    BtlInf_Star* star = task->data;

    if (BtlInf_Star_IsHidden()) {
        return 1;
    }
    BtlInf_Star_Refresh(star);
    return 1;
}

static s32 BtlInf_Star_Render(TaskPool* pool, Task* task, void* args) {
    BtlInf_Star* star = task->data;

    if (BtlInf_Star_IsHidden()) {
        return 1;
    }
    if (star->isComplete == FALSE) {
#ifdef REGION_USA
        BtlInf_Star_DrawCell(&star->sprite, star->progressHi, 110, 1);
        BtlInf_Star_DrawCell(&star->sprite, star->progressLo, 115, 1);
        BtlInf_Star_DrawCell(&star->sprite, star->nextHi, 126, 1);
        BtlInf_Star_DrawCell(&star->sprite, star->nextLo, 131, 1);
#else
        BtlInf_Star_DrawCell(&star->sprite, star->progressHi, 111, 1);
        BtlInf_Star_DrawCell(&star->sprite, star->progressLo, 116, 1);
        BtlInf_Star_DrawCell(&star->sprite, star->nextHi, 127, 1);
        BtlInf_Star_DrawCell(&star->sprite, star->nextLo, 132, 1);
#endif
    }
    BtlInf_Star_DrawCell(&star->sprite, star->stepAnim, 150, 1);
    BtlInf_Star_DrawCell(&star->sprite, star->starAnim, 128, 0);
    return 1;
}

static s32 BtlInf_Star_Release(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release(task->data);
    return 1;
}

static s32 BtlInf_Star_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlInf_Star_Init,
        .update     = BtlInf_Star_Update,
        .render     = BtlInf_Star_Render,
        .cleanup    = BtlInf_Star_Release,
    };
    if (BtlMgr_IsStageFrozen(stage)) {
        return 1;
    } else {
        return stages.iter[stage](pool, task, args);
    }
}
