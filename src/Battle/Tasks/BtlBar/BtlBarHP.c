#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Tasks/BtlBar.h"
#include "Engine/EasyTask.h"
#include "Engine/Resources/TexVram.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "FixedPoint.h"
#include "Save/Savefile.h"
#include "Save/Stats.h"

#include <nitro/mi/cpumem.h>

static s32 BtlBarHP_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlBarHP = {"Tsk_BtlBarHP", BtlBarHP_RunTask, sizeof(BtlBar)};

static const TaskHandle* const sBtlBarHpHandle = &Tsk_BtlBarHP;

/// Plays the hurt voice of the player (`side` 0) or the partner, once its share of the bar is past
/// 80 pixels, while the battle is being fought.
static void BtlBarHP_PlayHurtVoice(s32 side, s32 offset) {
    if (gBattle->state == BATTLE_STATE_FIGHT) {
        if (side == 0) {
            if (offset < -80) {
                BtlSe_PlayAtMainX(SEIDX_NEKU_BTL_PNC01, gBattle->player->position.x);
            }
        } else if (offset > 80) {
            switch (gBattle->partnerId) {
                case PARTNER_SHIKI:
                    BtlSe_PlayAtSubX(SEIDX_SHIKI_BTL_PNC01, gBattle->partner->position.x);
                    break;
                case PARTNER_JOSHUA:
                    BtlSe_PlayAtSubX(SEIDX_YOSHUA_BTL_PNC01, gBattle->partner->position.x);
                    break;
                case PARTNER_BEAT:
                    BtlSe_PlayAtSubX(SEIDX_BIITO_BTL_PNC01, gBattle->partner->position.x);
                    break;
            }
        }
    }
}

/// Converts a gauge value to a bar width in pixels (a full bar is 162 pixels wide).
static s32 BtlBarHP_ToWidth(s16 value) {
    s32 width = (I2F(value) / gBattle->teamMaxHp) * 162;

    return F2Ix(width);
}

/// Resets a freshly created bar to the gauges' current values.
static void BtlBarHP_Reset(BtlBar* bar) {
    bar->flags             = 0;
    bar->partnerValue      = gBattle->partnerDamage;
    bar->playerValue       = gBattle->playerDamage;
    bar->partnerWidth      = BtlBarHP_ToWidth(bar->partnerValue);
    bar->playerWidth       = BtlBarHP_ToWidth(bar->playerValue);
    bar->partnerShownWidth = I2F(bar->partnerWidth);
    bar->playerShownWidth  = I2F(bar->playerWidth);
    bar->partnerTimer      = 0;
    bar->playerTimer       = 0;
    bar->alert             = FALSE;
}

/// Per-frame bar state machine: samples the two gauges into the banked values, starts draining or
/// filling the interpolated widths, and publishes the widths and visibility flags for the render
/// stage. Also runs the low-HP warning blink on the two bar backgrounds.
// Nonmatching: instruction reordering
static void BtlBarHP_Animate(BtlBar* bar) {
    s32 width;
    s32 target;
    s16 fixed;
    s32 other;

    bar->flags = 0;
    if (gBattle->teamHp > 0 && gBattle->teamHp <= gBattle->teamMaxHp >> 2) {
        if (bar->alert == FALSE) {
            BtlSprite_SetAnim(&bar->sprites[0], 5, 1);
            BtlSprite_SetAnim(&bar->sprites[5], 5, 1);
            BtlSe_Play(SEIDX_SE_WARNING);
            bar->alert = TRUE;
        } else if (SpriteMgr_IsAnimationFinished(&bar->sprites[0].sprite)) {
            BtlSprite_Restart(&bar->sprites[0]);
            BtlSprite_Restart(&bar->sprites[5]);
            BtlSe_Play(SEIDX_SE_WARNING);
        }
    } else {
        BtlSprite_SetAnim(&bar->sprites[0], 0, 0);
        BtlSprite_SetAnim(&bar->sprites[5], 0, 0);
        bar->alert = FALSE;
    }

    if (bar->partnerValue < gBattle->partnerDamage) {
        bar->partnerTimer      = 30;
        bar->partnerShownWidth = I2F(bar->partnerWidth);
        bar->partnerDrainState = 1;
    } else if (bar->partnerValue > gBattle->partnerDamage) {
        bar->partnerTimer      = 30;
        bar->partnerShownWidth = I2F(bar->partnerWidth);
        bar->partnerDrainState = 2;
    } else if (bar->partnerTimer <= 0) {
        bar->partnerDrainState = 0;
    }
    if (bar->playerValue < gBattle->playerDamage) {
        bar->playerTimer      = 30;
        bar->playerShownWidth = I2F(bar->playerWidth);
        bar->playerDrainState = 1;
    } else if (bar->playerValue > gBattle->playerDamage) {
        bar->playerTimer      = 30;
        bar->playerShownWidth = I2F(bar->playerWidth);
        bar->playerDrainState = 2;
    } else if (bar->playerTimer <= 0) {
        bar->playerDrainState = 0;
    }

    bar->partnerValue = gBattle->partnerDamage;
    bar->playerValue  = gBattle->playerDamage;
    bar->partnerWidth = BtlBarHP_ToWidth(gBattle->partnerDamage);
    fixed             = F2I(bar->partnerShownWidth);

    width              = (bar->partnerDrainState == 2) ? fixed : bar->partnerWidth;
    bar->partnerOffset = width;
    if (width > 80) {
        bar->flags &= ~0x400;
    } else {
        bar->flags |= 0x400;
    }

    other = (bar->partnerDrainState == 2) ? bar->partnerWidth : fixed;
    if (other > 80) {
        bar->flags |= 2;
        bar->partnerOverflowOffset = other - 80;
    } else {
        bar->flags &= ~2;
    }

    if (bar->partnerDrainState == 1) {
        bar->flags |= 4;
        bar->partnerFillOffset = fixed;
        bar->flags |= 0x20;
        bar->partnerFillOverflowOffset = bar->partnerWidth - 80;
    } else if (bar->partnerDrainState == 2) {
        bar->flags |= 0x40;
        bar->partnerDrainOffset = bar->partnerWidth;
        bar->flags |= 0x200;
        bar->partnerDrainOverflowOffset = fixed - 80;
    }

    bar->playerWidth = BtlBarHP_ToWidth(gBattle->playerDamage);
    fixed            = F2I(bar->playerShownWidth);

    target            = (bar->playerDrainState == 2) ? fixed : bar->playerWidth;
    bar->playerOffset = -target;
    if (target > 80) {
        bar->flags &= ~0x800;
    } else {
        bar->flags |= 0x800;
    }

    other = (bar->playerDrainState == 2) ? bar->playerWidth : fixed;
    if (other > 80) {
        bar->flags |= 1;
        bar->playerOverflowOffset = -(other - 80);
    } else {
        bar->flags &= ~1;
    }

    if (bar->playerDrainState == 1) {
        bar->flags |= 0x10;
        bar->playerFillOffset = -fixed;
        bar->flags |= 8;
        bar->playerFillOverflowOffset = -(bar->playerWidth - 80);
    } else if (bar->playerDrainState == 2) {
        bar->flags |= 0x100;
        bar->playerDrainOffset = -bar->playerWidth;
        bar->flags |= 0x80;
        bar->playerDrainOverflowOffset = -(fixed - 80);
    }

    if (bar->partnerTimer > 0) {
        func_02026590(&bar->partnerShownWidth, I2F(bar->partnerWidth), bar->partnerTimer);
        bar->partnerTimer--;
    }
    if (bar->playerTimer > 0) {
        func_02026590(&bar->playerShownWidth, I2F(bar->playerWidth), bar->playerTimer);
        bar->playerTimer--;
    }

    if (gBattle->teamHp <= 0) {
        bar->flags &= ~0x400;
        bar->flags &= ~0x800;
    }
}

/// Loads the ten bar sprites and snaps them to the current gauges.
static s32 BtlBarHP_Init(TaskPool* pool, Task* task, void* args) {
    BtlBar* bar = task->data;

    MI_CpuSet(bar, 0, sizeof(*bar));

    BtlSprite_LoadDirect(DISPLAY_SUB, &bar->sprites[5], &Iden_BtlMenu, 46, 48, 47, 63, 0);
    BtlSprite_LoadDirect(DISPLAY_SUB, &bar->sprites[6], &Iden_BtlMenu, 46, 48, 47, 63, 1);
    BtlSprite_LoadDirect(DISPLAY_SUB, &bar->sprites[9], &Iden_BtlMenu, 46, 48, 47, 63, 2);
    BtlSprite_LoadDirect(DISPLAY_SUB, &bar->sprites[8], &Iden_BtlMenu, 46, 48, 47, 63, 3);
    BtlSprite_LoadDirect(DISPLAY_SUB, &bar->sprites[7], &Iden_BtlMenu, 46, 48, 47, 63, 4);
    BtlSprite_LoadDirect(DISPLAY_MAIN, &bar->sprites[0], &Iden_BtlMenu, 43, 45, 44, 61, 0);
    BtlSprite_LoadDirect(DISPLAY_MAIN, &bar->sprites[1], &Iden_BtlMenu, 43, 45, 44, 61, 1);
    BtlSprite_LoadDirect(DISPLAY_MAIN, &bar->sprites[4], &Iden_BtlMenu, 43, 45, 44, 61, 2);
    BtlSprite_LoadDirect(DISPLAY_MAIN, &bar->sprites[3], &Iden_BtlMenu, 43, 45, 44, 61, 3);
    BtlSprite_LoadDirect(DISPLAY_MAIN, &bar->sprites[2], &Iden_BtlMenu, 43, 45, 44, 61, 4);

    BtlSprite_SetSortKey(&bar->sprites[5], 9);
    BtlSprite_SetSortKey(&bar->sprites[6], 7);
    BtlSprite_SetSortKey(&bar->sprites[9], 5);
    BtlSprite_SetSortKey(&bar->sprites[0], 9);
    BtlSprite_SetSortKey(&bar->sprites[1], 7);
    BtlSprite_SetSortKey(&bar->sprites[4], 5);

    BtlSprite_SetPriority(&bar->sprites[5], 0);
    BtlSprite_SetPriority(&bar->sprites[6], 0);
    BtlSprite_SetPriority(&bar->sprites[7], 0);
    BtlSprite_SetPriority(&bar->sprites[8], 0);
    BtlSprite_SetPriority(&bar->sprites[9], 0);
    BtlSprite_SetPriority(&bar->sprites[0], 0);
    BtlSprite_SetPriority(&bar->sprites[1], 0);
    BtlSprite_SetPriority(&bar->sprites[2], 0);
    BtlSprite_SetPriority(&bar->sprites[3], 0);
    BtlSprite_SetPriority(&bar->sprites[4], 0);

    BtlBarHP_Reset(bar);
    return 1;
}

/// Runs the state machine, plays the half-HP voice samples and updates the sprites.
static s32 BtlBarHP_Update(TaskPool* pool, Task* task, void* args) {
    BtlBar* bar              = task->data;
    s32     playerBelowHalf  = bar->playerOffset > -80;
    s32     partnerBelowHalf = bar->partnerOffset < 80;

    BtlBarHP_Animate(bar);
    if (playerBelowHalf) {
        BtlBarHP_PlayHurtVoice(0, bar->playerOffset);
    }
    if (partnerBelowHalf) {
        BtlBarHP_PlayHurtVoice(1, bar->partnerOffset);
    }

    BtlSprite_Update(&bar->sprites[5]);
    BtlSprite_Update(&bar->sprites[6]);
    BtlSprite_Update(&bar->sprites[7]);
    BtlSprite_Update(&bar->sprites[8]);
    BtlSprite_Update(&bar->sprites[9]);
    BtlSprite_Update(&bar->sprites[0]);
    BtlSprite_Update(&bar->sprites[1]);
    BtlSprite_Update(&bar->sprites[2]);
    BtlSprite_Update(&bar->sprites[3]);
    BtlSprite_Update(&bar->sprites[4]);
    return 1;
}

static s32 BtlBarHP_Render(TaskPool* pool, Task* task, void* args) {
    BtlBar* bar = task->data;

    if (gSaveData.unk_3130 == 1) {
        return 1;
    }

    BtlSprite_SetPosition(&bar->sprites[0], 248, 0);
    BtlSprite_Render(&bar->sprites[0]);

    if (bar->flags & 0x800) {
        BtlSprite_SetPosition(&bar->sprites[1], 248, bar->playerOffset);
        BtlSprite_Render(&bar->sprites[1]);
    }
    if (bar->flags & 2) {
        BtlSprite_SetPosition(&bar->sprites[4], 248, bar->partnerOverflowOffset);
        BtlSprite_Render(&bar->sprites[4]);
    }
    if (bar->flags & 0x10) {
        BtlSprite_SetSortKey(&bar->sprites[3], 8);
        BtlSprite_SetPosition(&bar->sprites[3], 248, bar->playerFillOffset);
        BtlSprite_Render(&bar->sprites[3]);
    }
    if (bar->flags & 0x20) {
        BtlSprite_SetSortKey(&bar->sprites[3], 6);
        BtlSprite_SetPosition(&bar->sprites[3], 248, (s16)(bar->partnerFillOverflowOffset - 80));
        BtlSprite_Render(&bar->sprites[3]);
    }
    if (bar->flags & 0x100) {
        BtlSprite_SetSortKey(&bar->sprites[2], 8);
        BtlSprite_SetPosition(&bar->sprites[2], 248, bar->playerDrainOffset);
        BtlSprite_Render(&bar->sprites[2]);
    }
    if (bar->flags & 0x200) {
        BtlSprite_SetSortKey(&bar->sprites[2], 6);
        BtlSprite_SetPosition(&bar->sprites[2], 248, (s16)(bar->partnerDrainOverflowOffset - 80));
        BtlSprite_Render(&bar->sprites[2]);
    }

    BtlSprite_SetPosition(&bar->sprites[5], 248, 192);
    BtlSprite_Render(&bar->sprites[5]);

    if (bar->flags & 0x400) {
        BtlSprite_SetPosition(&bar->sprites[6], 248, (s16)(bar->partnerOffset + 192));
        BtlSprite_Render(&bar->sprites[6]);
    }
    if (bar->flags & 1) {
        BtlSprite_SetPosition(&bar->sprites[9], 248, (s16)(bar->playerOverflowOffset + 192));
        BtlSprite_Render(&bar->sprites[9]);
    }
    if (bar->flags & 4) {
        BtlSprite_SetSortKey(&bar->sprites[8], 8);
        BtlSprite_SetPosition(&bar->sprites[8], 248, (s16)(bar->partnerFillOffset + 192));
        BtlSprite_Render(&bar->sprites[8]);
    }
    if (bar->flags & 8) {
        BtlSprite_SetSortKey(&bar->sprites[8], 6);
        BtlSprite_SetPosition(&bar->sprites[8], 248, (s16)(bar->playerFillOverflowOffset + 272));
        BtlSprite_Render(&bar->sprites[8]);
    }
    if (bar->flags & 0x40) {
        BtlSprite_SetSortKey(&bar->sprites[7], 8);
        BtlSprite_SetPosition(&bar->sprites[7], 248, (s16)(bar->partnerDrainOffset + 192));
        BtlSprite_Render(&bar->sprites[7]);
    }
    if (bar->flags & 0x80) {
        BtlSprite_SetSortKey(&bar->sprites[7], 6);
        BtlSprite_SetPosition(&bar->sprites[7], 248, (s16)(bar->playerDrainOverflowOffset + 272));
        BtlSprite_Render(&bar->sprites[7]);
    }
    return 1;
}

static s32 BtlBarHP_Release(TaskPool* pool, Task* task, void* args) {
    BtlBar* bar = task->data;

    BtlSprite_Release(&bar->sprites[5]);
    BtlSprite_Release(&bar->sprites[6]);
    BtlSprite_Release(&bar->sprites[9]);
    BtlSprite_Release(&bar->sprites[8]);
    BtlSprite_Release(&bar->sprites[7]);
    BtlSprite_Release(&bar->sprites[0]);
    BtlSprite_Release(&bar->sprites[1]);
    BtlSprite_Release(&bar->sprites[2]);
    BtlSprite_Release(&bar->sprites[3]);
    BtlSprite_Release(&bar->sprites[4]);
    return 1;
}

static s32 BtlBarHP_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlBarHP_Init,
        .update     = BtlBarHP_Update,
        .render     = BtlBarHP_Render,
        .cleanup    = BtlBarHP_Release,
    };

    if (BtlMgr_IsStageFrozen(stage)) {
        return 1;
    } else {
        return stages.iter[stage](pool, task, args);
    }
}
