#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Tasks/BtlPop.h"
#include "Engine/File/BinMgr.h"
#include "Engine/Resources/TexVram.h"
#include "FixedPoint.h"
#include "Save/Savefile.h"

#include <nitro/mi/cpumem.h>

typedef struct BtlPop_Combo {
    /* 0x00 */ BattleSprite sprite;
    /* 0x60 */ u16          digits[4];     // current combo digits, least significant first
    /* 0x68 */ u16          prevDigits[4]; // digits of the combo shown when the popup was last
                                           // refreshed; they slide in as the "gain" digits
    /* 0x70 */ u16 shownCombo;             // combo the popup was last refreshed with
    /* 0x72 */ u16 combo;                  // current combo count
    /* 0x74 */ s16 digitCount;
    /* 0x76 */ s16 prevDigitCount;
    /* 0x78 */ s32 x;                                      // slide offset of the digits
    /* 0x7C */ s32 y;                                      // unused outside the initialiser
    /* 0x80 */ s32 z;                                      // slide offset of the second digit row
    /* 0x84 */ s32 unk84;
    /* 0x88 */ void (*update)(struct BtlPop_Combo* combo); // per-state-frame callback
    /* 0x8C */ s16  state;                                 // BTL_POP_COMBO_STATE_*
    /* 0x8E */ s16  timer;
    /* 0x90 */ BOOL isVisible;
    /* 0x94 */ u16  flashTimer;
    /* 0x96 */ s16  holdFrames; // combo + the per-psych bonus, in frames
    /* 0x98 */ BOOL isActive;
} BtlPop_Combo;                 // Size: 0x9C

/// `BtlPop_Combo::state`
enum {
    BTL_POP_COMBO_STATE_SLIDE_IN    = 0, // the plate slides in and overshoots
    BTL_POP_COMBO_STATE_SETTLE      = 1, // the plate settles at its resting place
    BTL_POP_COMBO_STATE_BOUNCE      = 2, // the combo grew: the digits jump
    BTL_POP_COMBO_STATE_BOUNCE_BACK = 3, // the digits land again
    BTL_POP_COMBO_STATE_HOLD        = 4, // shows the combo until the hold time runs out
    BTL_POP_COMBO_STATE_SLIDE_OUT   = 5, // the plate slides away
};

/// `BtlPop_ComboCmd::type`
enum {
    BTL_POP_COMBO_CMD_NONE = 0,
    BTL_POP_COMBO_CMD_ADD  = 1, // add to the combo
    BTL_POP_COMBO_CMD_HIDE = 2, // hide the popup
};

/// The combo command mailbox at `BtlPop_Combo_Mailbox`: `BtlPop_Combo_Post` posts a combo
/// increase into it and the popup task consumes it the next frame.
typedef struct BtlPop_ComboCmd {
    /* 0x0 */ s16 type;  // BTL_POP_COMBO_CMD_*
    /* 0x2 */ s16 value; // combo increase, or the combo the popup should show
} BtlPop_ComboCmd;       // Size: 0x4

static s32 BtlPop_Combo_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlPop_Combo = {"Tsk_BtlPop_Combo", BtlPop_Combo_RunTask, sizeof(BtlPop_Combo)};

static BtlPop_ComboCmd BtlPop_Combo_Mailbox;

static void BtlPop_Combo_WaitReset(BtlPop_Combo* combo);
static void BtlPop_Combo_Animate(BtlPop_Combo* combo);

/// Installs the per-state-frame callback and restarts the state machine.
static void BtlPop_Combo_SetUpdate(BtlPop_Combo* combo, void (*update)(BtlPop_Combo* combo)) {
    combo->update = update;
    combo->state  = 0;
    combo->timer  = 0;
}

/// Splits `value` (clamped to 0..9999) into decimal digits, least significant first, and
/// returns how many digits are needed to show it.
static s16 BtlPop_Combo_SplitDigits(s32* digits, s32 value) {
    if (value > 9999) {
        value = 9999;
    }

    digits[3] = value / 1000;
    s32 rest  = value % 1000;
    digits[2] = rest / 100;
    rest      = rest % 100;
    digits[1] = rest / 10;
    digits[0] = rest % 10;

    if (value >= 1000) {
        return 4;
    }
    if (value >= 100) {
        return 3;
    }
    if (value >= 10) {
        return 2;
    }
    return 1;
}

/// Re-splits `combo` into the digit row the popup draws.
static void BtlPop_Combo_SetDigits(BtlPop_Combo* combo, s32 value) {
    s32 digits[4];
    combo->digitCount = BtlPop_Combo_SplitDigits(digits, value);
    for (s32 i = 0; i < combo->digitCount; i++) {
        combo->digits[i] = digits[i];
    }
}

/// Re-splits the previous combo into the row that slides in behind the current one. A combo of
/// zero clears the row instead.
static void BtlPop_Combo_SetPrevDigits(BtlPop_Combo* combo, s32 value) {
    if (value == 0) {
        combo->prevDigitCount = 0;
    } else {
        s32 digits[4];
        combo->prevDigitCount = BtlPop_Combo_SplitDigits(digits, value);
        for (s32 i = 0; i < combo->prevDigitCount; i++) {
            combo->prevDigits[i] = digits[i];
        }
    }
}

/// Restarts the popup on the current combo.
static void BtlPop_Combo_Restart(BtlPop_Combo* combo) {
    combo->x          = 0;
    combo->z          = -I2F(22);
    combo->isActive   = TRUE;
    combo->shownCombo = 0;
    combo->combo      = gBattle->comboCount;
    BtlPop_Combo_SetUpdate(combo, BtlPop_Combo_Animate);
}

/// Consumes a combo command from the shared mailbox: a type-1 command banks the combo increase
/// and (re)starts the popup, a type-2 command hides it.
static void BtlPop_Combo_ReadMailbox(BtlPop_Combo* combo, BtlPop_ComboCmd* cmd) {
    switch (cmd->type) {
        case BTL_POP_COMBO_CMD_HIDE:
            cmd->type       = BTL_POP_COMBO_CMD_NONE;
            combo->isActive = FALSE;
            break;

        case BTL_POP_COMBO_CMD_ADD:
            cmd->type         = BTL_POP_COMBO_CMD_NONE;
            combo->holdFrames = cmd->value;
            if (BtlAbility_IsActive(34)) {
                combo->holdFrames += (s16)BtlAbility_GetValue(34);
            }

            if (combo->isActive == FALSE) {
                if (gBattle->comboCount > 1) {
                    BtlPop_Combo_Restart(combo);
                } else {
                    combo->timer = 0;
                    BtlPop_Combo_SetUpdate(combo, BtlPop_Combo_WaitReset);
                }
            } else if (combo->state == BTL_POP_COMBO_STATE_HOLD) {
                combo->combo = gBattle->comboCount;
                combo->timer = 0;

                if (combo->combo != 1) {
                    combo->state = BTL_POP_COMBO_STATE_BOUNCE;
                } else {
                    BtlPop_Combo_SetPrevDigits(combo, 0);
                    combo->state = BTL_POP_COMBO_STATE_SLIDE_IN;
                }
            }
            break;
    }
}

/// Idle state: waits out the combo hold time, then resets the shared combo counter and hides
/// the popup.
static void BtlPop_Combo_WaitReset(BtlPop_Combo* combo) {
    if (combo->timer == 0) {
        combo->timer = combo->holdFrames + 20;
    }
    combo->timer--;
    if (combo->timer <= 0) {
        gBattle->comboCount = 0;
        combo->timer        = 0;
        BtlPop_Combo_SetUpdate(combo, NULL);
    }
}

/// The popup's state machine: slide the digits in, flash on a combo increase, hold, then fade.
static void BtlPop_Combo_Animate(BtlPop_Combo* combo) {
    switch (combo->state) {
        case BTL_POP_COMBO_STATE_SLIDE_IN:
            if (combo->timer == 0) {
                combo->isVisible  = TRUE;
                combo->flashTimer = 0;
                BtlPop_Combo_SetDigits(combo, combo->combo);
                combo->timer = 8;
            }
            if (combo->timer > 0) {
                combo->timer--;
                func_020265d4(&combo->x, I2F(37), combo->timer);
            }
            if (combo->timer <= 0) {
                combo->x     = I2F(37);
                combo->state = BTL_POP_COMBO_STATE_SETTLE;
            }
            break;

        case BTL_POP_COMBO_STATE_SETTLE:
            if (combo->timer == 0) {
                combo->timer = 2;
            }
            if (combo->timer > 0) {
                combo->timer--;
                func_020265d4(&combo->x, I2F(32), combo->timer);
            }
            if (combo->timer <= 0) {
                combo->x     = I2F(32);
                combo->state = BTL_POP_COMBO_STATE_HOLD;
            }
            break;

        case BTL_POP_COMBO_STATE_BOUNCE:
            if (combo->timer == 0) {
                combo->isVisible = TRUE;
                BtlPop_Combo_SetDigits(combo, combo->combo);
                combo->timer = 10;
                combo->x     = I2F(30);
                combo->z     = 0;
            }
            if (combo->timer > 0) {
                func_020265d4(&combo->z, -I2F(24), combo->timer);
            }
            combo->timer--;
            if (combo->timer <= 0) {
                combo->state = BTL_POP_COMBO_STATE_BOUNCE_BACK;
                combo->timer = 0;
            }
            break;

        case BTL_POP_COMBO_STATE_BOUNCE_BACK:
            if (combo->timer == 0) {
                BtlPop_Combo_SetDigits(combo, combo->combo);
                combo->timer = 2;
                combo->x     = I2F(30);
            }
            if (combo->timer > 0) {
                func_020265d4(&combo->z, -I2F(22), combo->timer);
            }
            combo->timer--;
            if (combo->timer <= 0) {
                combo->state = BTL_POP_COMBO_STATE_HOLD;
                combo->timer = 0;
            }
            break;

        case BTL_POP_COMBO_STATE_HOLD:
            if (combo->timer == 0) {
                combo->x          = I2F(32);
                combo->shownCombo = combo->combo;
                BtlPop_Combo_SetPrevDigits(combo, combo->shownCombo);
                combo->timer = combo->holdFrames + 20;
            }
            combo->isVisible = (combo->timer > combo->holdFrames + 5);
            if (combo->isVisible == FALSE) {
                combo->flashTimer = 0;
            }
            if ((gBattle->flags & BATTLE_FLAG_LEVEL_UP) == 0) {
                combo->timer--;
                if (combo->timer <= 0) {
                    combo->state = BTL_POP_COMBO_STATE_SLIDE_OUT;
                }
            }
            if (gBattle->comboCount > combo->combo) {
                combo->state = BTL_POP_COMBO_STATE_BOUNCE;
                combo->timer = 0;
                combo->combo = gBattle->comboCount;
            }
            break;

        case BTL_POP_COMBO_STATE_SLIDE_OUT:
            if (combo->timer == 0) {
                BtlPop_Tech_Spawn();
                gBattle->comboCount = 0;
                combo->timer        = 5;
                BtlPop_Combo_SetPrevDigits(combo, 0);
            }
            if (combo->timer > 0) {
                func_020265d4(&combo->x, 0, combo->timer);
            }
            combo->timer--;
            if (combo->timer <= 0) {
                if (gBattle->comboCount > 1) {
                    BtlPop_Combo_Restart(combo);
                } else {
                    combo->isActive = FALSE;
                    BtlPop_Combo_SetUpdate(combo, NULL);
                }
            }
            break;
    }
}

// Nonmatching: instruction reordering
static s32 BtlPop_Combo_Init(TaskPool* pool, Task* task, void* args) {
    BtlPop_Combo* combo = task->data;

    MI_CpuSet(combo, 0, sizeof(*combo));
    gBattle->comboCount = 0;
    combo->x            = 0;
    combo->y            = I2F(180);
    combo->z            = 0;
    combo->unk84        = 0;
    combo->timer        = 0;
    combo->state        = 0;
    combo->digitCount   = 0;
    combo->isActive     = FALSE;

    BtlSprite_LoadDirect(DISPLAY_MAIN, &combo->sprite, &Iden_BtlMenu, 37, 39, 38, 61, 54);
    BtlSprite_SetPriority(&combo->sprite, 0);
    BtlSprite_SetSortKey(&combo->sprite, 0);
    return 1;
}

static s32 BtlPop_Combo_Update(TaskPool* pool, Task* task, void* args) {
    BtlPop_Combo* combo = task->data;

    BtlPop_Combo_ReadMailbox(combo, &BtlPop_Combo_Mailbox);
    if (combo->update) {
        combo->update(combo);
    }
    return 1;
}

/// Draws the old digit row at the fixed "gain" position and the current row at the popup's
/// screen position, plus the plate sprite behind them.
static s32 BtlPop_Combo_Render(TaskPool* pool, Task* task, void* args) {
    BtlPop_Combo* combo = task->data;
    s32           posY;
    s16           posX;
    s16           animOffset;
    s32           i;

    if (combo->isActive == FALSE) {
        return 1;
    }

    if (combo->prevDigitCount > 0) {
        BtlSprite_SetAnim(&combo->sprite, 54, 0);
        BtlSprite_SetPosition(&combo->sprite, 32, 170);
        BtlSprite_Update(&combo->sprite);
        BtlSprite_Render(&combo->sprite);
    }
    for (i = 0; i < combo->prevDigitCount; i++) {
        BtlSprite_SetAnim(&combo->sprite, (s16)(combo->prevDigits[i] + 20), 0);
        BtlSprite_SetPosition(&combo->sprite, (s16)(32 - (i + 1) * 7), 170);
        BtlSprite_Update(&combo->sprite);
        BtlSprite_Render(&combo->sprite);
    }

    posX = F2I(combo->x);
    posY = (s16)(F2I(combo->z) + 192);
    if (combo->isVisible) {
        if (combo->flashTimer & 17) {
            animOffset = 0;
        } else {
            animOffset = 20;
        }
        combo->flashTimer++;
    } else {
        animOffset = 20;
    }

    if (combo->state != BTL_POP_COMBO_STATE_BOUNCE && combo->state != BTL_POP_COMBO_STATE_BOUNCE_BACK &&
        (combo->state != BTL_POP_COMBO_STATE_HOLD || combo->timer))
    {
        BtlSprite_SetAnim(&combo->sprite, 54, 0);
        BtlSprite_SetPosition(&combo->sprite, posX, posY);
        BtlSprite_Update(&combo->sprite);
        BtlSprite_Render(&combo->sprite);
    }
    for (i = 0; i < combo->digitCount; i++) {
        BtlSprite_SetAnim(&combo->sprite, (s16)(animOffset + combo->digits[i]), 0);
        BtlSprite_SetPosition(&combo->sprite, (s16)(posX - (i + 1) * 7), posY);
        BtlSprite_Update(&combo->sprite);
        BtlSprite_Render(&combo->sprite);
    }
    return 1;
}

static s32 BtlPop_Combo_Release(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release(task->data);
    return 1;
}

static s32 BtlPop_Combo_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlPop_Combo_Init,
        .update     = BtlPop_Combo_Update,
        .render     = BtlPop_Combo_Render,
        .cleanup    = BtlPop_Combo_Release,
    };
    if (BtlMgr_IsStageFrozen(stage)) {
        return 1;
    } else {
        return stages.iter[stage](pool, task, args);
    }
}

void BtlPop_Combo_Post(s16 combo) {
    BtlPop_Combo_Mailbox.type  = BTL_POP_COMBO_CMD_ADD;
    BtlPop_Combo_Mailbox.value = combo;
    gBattle->comboCount++;
    if (gSaveData.battleMaxHits < gBattle->comboCount) {
        gSaveData.battleMaxHits = gBattle->comboCount;
    }
}
