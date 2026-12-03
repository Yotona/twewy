#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Tasks/BtlBar.h"
#include "Engine/EasyTask.h"
#include "Engine/Resources/TexVram.h"
#include "FixedPoint.h"

#include <nitro/mi/cpumem.h>

typedef struct BtlBarBS {
    /* 0x000 */ BtlBar bar;
    /* 0x3FC */ s32    unk_3FC;
} BtlBarBS; // Size: 0x400

static s32 BtlBarBS_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlBarBS = {"Tsk_BtlBarBS", BtlBarBS_RunTask, sizeof(BtlBarBS)};

/// Picks the animations of the six bar sprites: the low-HP set while the boss is below a quarter of its HP.
static void BtlBarBS_SetAnims(BtlBar* bar) {
    if (bar->alert) {
        BtlSprite_SetAnim(&bar->sprites[6], 1, 0);
        BtlSprite_SetAnim(&bar->sprites[5], 6, 0);
        BtlSprite_SetAnim(&bar->sprites[9], 2, 0);
        BtlSprite_SetAnim(&bar->sprites[1], 1, 0);
        BtlSprite_SetAnim(&bar->sprites[0], 6, 0);
        BtlSprite_SetAnim(&bar->sprites[4], 2, 0);
    } else {
        BtlSprite_SetAnim(&bar->sprites[6], 8, 0);
        BtlSprite_SetAnim(&bar->sprites[5], 10, 0);
        BtlSprite_SetAnim(&bar->sprites[9], 11, 0);
        BtlSprite_SetAnim(&bar->sprites[1], 8, 0);
        BtlSprite_SetAnim(&bar->sprites[0], 10, 0);
        BtlSprite_SetAnim(&bar->sprites[4], 11, 0);
    }
}

/// Splits the damage dealt so far between the two screens again when the boss drops to a quarter of its HP: each
/// side keeps half of the first three quarters, and the player's side takes its part of the rest.
// Nonmatching: regswap
static void BtlBarBS_EnterLowHp(BtlBar* bar) {
    s32 oldB    = bar->playerValue;
    s32 oldA    = bar->partnerValue;
    s32 bankedB = gBattle->bossDamageByPlayer;
    s32 bankedA = gBattle->bossDamageByPartner;
    s32 delta   = (bankedB - oldB) + (bankedA - oldA);
    s32 free    = (bankedB + bankedA) - gBattle->bossMaxHp * 3 / 4;

    bar->playerValue            = gBattle->bossMaxHp * 3 / 4 / 2;
    bar->partnerValue           = gBattle->bossMaxHp * 3 / 4 / 2;
    gBattle->bossDamageByPlayer = gBattle->bossMaxHp * 3 / 4 / 2;

    if (delta > 0) {
        gBattle->bossDamageByPlayer += (s16)(free * (bankedB - oldB) / delta);
    }
    gBattle->bossDamageByPartner = gBattle->bossMaxHp - gBattle->bossHp - gBattle->bossDamageByPlayer;
}

/// Splits the damage dealt so far between the two screens again when the boss heals back above a quarter of its HP.
// Nonmatching: regswap
static void BtlBarBS_LeaveLowHp(BtlBar* bar) {
    s32 oldB    = bar->playerValue;
    s32 oldA    = bar->partnerValue;
    s32 bankedB = gBattle->bossDamageByPlayer;
    s32 bankedA = gBattle->bossDamageByPartner;
    s32 delta   = (oldB - bankedB) + (oldA - bankedA);
    s32 free    = gBattle->bossMaxHp * 3 / 4 - (bankedB + bankedA);

    bar->playerValue            = gBattle->bossMaxHp * 3 / 4 / 2;
    bar->partnerValue           = gBattle->bossMaxHp * 3 / 4 / 2;
    gBattle->bossDamageByPlayer = gBattle->bossMaxHp * 3 / 4 / 2;

    if (delta > 0) {
        gBattle->bossDamageByPlayer -= (s16)(free * (oldB - bankedB) / delta);
    }
    gBattle->bossDamageByPartner = gBattle->bossMaxHp - gBattle->bossHp - gBattle->bossDamageByPlayer;
}

/// Keeps both sides' damage at 3/8 of the boss's HP or more while the boss is below a quarter of its HP.
static void BtlBarBS_ClampShares(void) {
    s32 span    = gBattle->bossMaxHp * 3 / 4;
    s32 width   = span / 2;
    s32 bankedB = gBattle->bossDamageByPlayer;

    if (bankedB < width) {
        gBattle->bossDamageByPlayer = width;
        gBattle->bossDamageByPartner -= (s16)(width - bankedB);
    }
    {
        s32 bankedA = gBattle->bossDamageByPartner;

        if (bankedA < width) {
            gBattle->bossDamageByPartner = width;
            gBattle->bossDamageByPlayer -= (s16)(width - bankedA);
        }
    }
}

/// Converts one side's damage to a bar width in pixels while the boss is below a quarter of its HP.
static s32 BtlBarBS_ToLowHpWidth(s16 value) {
    s32 span  = gBattle->bossMaxHp * 3 / 4;
    s16 local = value - (s16)(span / 2);
    s32 unit  = gBattle->bossMaxHp / 4;

    if (local > unit) {
        local = unit;
    }
    return F2Ix((I2F(local) / unit) * 160 + 2);
}

/// Converts one side's damage to a bar width in pixels (160 pixels for three quarters of the boss's HP).
static s32 BtlBarBS_ToWidth(s16 value) {
    s32 span  = gBattle->bossMaxHp * 3 / 4;
    s16 local = value;

    if (local > span) {
        local = span;
    }
    return F2Ix((I2F(local) / span) * 160 + 2);
}

/// Makes `actor` the boss the bar shows and snaps the bar to its HP.
static void BtlBarBS_Reset(BtlBarBS* bs, BattleActor* actor) {
    BtlBar* bar = &bs->bar;

    gBattle->bossHp    = actor->currentHp;
    gBattle->bossMaxHp = actor->maxHp;
    actor->flags |= ACTOR_FLAG_BOSS_GAUGE_HP;
    if (actor->linkedActor) {
        actor->linkedActor->flags |= ACTOR_FLAG_BOSS_GAUGE_HP;
    }

    bar->flags        = 0;
    bar->partnerValue = gBattle->bossDamageByPartner;
    bar->playerValue  = gBattle->bossDamageByPlayer;

    if (gBattle->bossHp <= gBattle->bossMaxHp / 4) {
        BtlBarBS_EnterLowHp(bar);
        bar->alert        = TRUE;
        bar->partnerWidth = BtlBarBS_ToLowHpWidth(gBattle->bossDamageByPartner);
        bar->playerWidth  = BtlBarBS_ToLowHpWidth(gBattle->bossDamageByPlayer);
    } else {
        bar->alert        = FALSE;
        bar->partnerWidth = BtlBarBS_ToWidth(gBattle->bossDamageByPartner);
        bar->playerWidth  = BtlBarBS_ToWidth(gBattle->bossDamageByPlayer);
    }

    BtlBarBS_SetAnims(bar);
    bar->partnerShownWidth = I2F(bar->partnerWidth);
    bar->playerShownWidth  = I2F(bar->playerWidth);
    bar->partnerTimer      = 0;
    bar->playerTimer       = 0;
    bs->unk_3FC            = 0;
}

/// Per-frame bar state machine: rebalances the two sides when the boss crosses a quarter of its HP, starts the width
/// animations and publishes the widths and visibility flags for the render stage.
// Nonmatching: regswap, instruction reordering
static void BtlBarBS_Animate(BtlBar* bar) {
    s32 width;
    s32 target;
    s32 fixed;
    s32 other;

    bar->flags = 0;
    if (bar->alert == FALSE) {
        if (gBattle->bossHp <= gBattle->bossMaxHp / 4) {
            BtlBarBS_EnterLowHp(bar);
            bar->alert             = TRUE;
            bar->partnerWidth      = 0;
            bar->playerWidth       = 0;
            bar->partnerShownWidth = 0;
            bar->playerShownWidth  = 0;
            bar->partnerOffset     = 0;
            bar->playerOffset      = 0;
            BtlBarBS_SetAnims(bar);
        }
    } else if (gBattle->bossHp > gBattle->bossMaxHp / 4) {
        BtlBarBS_LeaveLowHp(bar);
        bar->alert             = FALSE;
        bar->partnerWidth      = BtlBarBS_ToWidth(gBattle->bossDamageByPartner);
        bar->playerWidth       = BtlBarBS_ToWidth(gBattle->bossDamageByPlayer);
        bar->partnerShownWidth = I2F(bar->partnerWidth);
        bar->playerShownWidth  = I2F(bar->playerWidth);
        bar->partnerOffset     = 0;
        bar->playerOffset      = 0;
        BtlBarBS_SetAnims(bar);
    } else {
        BtlBarBS_ClampShares();
    }

    if (bar->partnerValue < gBattle->bossDamageByPartner) {
        bar->partnerTimer      = 30;
        bar->partnerShownWidth = I2F(bar->partnerWidth);
        bar->partnerDrainState = 1;
    } else if (bar->partnerValue > gBattle->bossDamageByPartner) {
        bar->partnerTimer      = 30;
        bar->partnerShownWidth = I2F(bar->partnerWidth);
        bar->partnerDrainState = 2;
    } else if (bar->partnerTimer <= 0) {
        bar->partnerDrainState = 0;
    }
    if (bar->playerValue < gBattle->bossDamageByPlayer) {
        bar->playerTimer      = 30;
        bar->playerShownWidth = I2F(bar->playerWidth);
        bar->playerDrainState = 1;
    } else if (bar->playerValue > gBattle->bossDamageByPlayer) {
        bar->playerTimer      = 30;
        bar->playerShownWidth = I2F(bar->playerWidth);
        bar->playerDrainState = 2;
    } else if (bar->playerTimer <= 0) {
        bar->playerDrainState = 0;
    }

    bar->partnerValue = gBattle->bossDamageByPartner;
    bar->playerValue  = gBattle->bossDamageByPlayer;

    if (bar->alert) {
        bar->partnerWidth = BtlBarBS_ToLowHpWidth(gBattle->bossDamageByPartner);
    } else {
        bar->partnerWidth = BtlBarBS_ToWidth(gBattle->bossDamageByPartner);
    }
    fixed = F2Ix(bar->partnerShownWidth);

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

    if (bar->alert) {
        bar->playerWidth = BtlBarBS_ToLowHpWidth(gBattle->bossDamageByPlayer);
    } else {
        bar->playerWidth = BtlBarBS_ToWidth(gBattle->bossDamageByPlayer);
    }
    fixed = F2Ix(bar->playerShownWidth);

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
        func_02026590(&bar->partnerShownWidth, I2F(bar->partnerWidth), (u16)bar->partnerTimer);
        bar->partnerTimer--;
    }
    if (bar->playerTimer > 0) {
        func_02026590(&bar->playerShownWidth, I2F(bar->playerWidth), (u16)bar->playerTimer);
        bar->playerTimer--;
    }

    if (gBattle->bossHp <= 0) {
        bar->flags &= ~0x400;
        bar->flags &= ~0x800;
    }
}

/// Loads the ten bar sprites, then makes the actor in `args` the boss the bar shows.
static s32 BtlBarBS_Init(TaskPool* pool, Task* task, void* args) {
    BtlBarBS* bs  = task->data;
    BtlBar*   bar = &bs->bar;

    MI_CpuSet(bs, 0, sizeof(*bs));

    BtlSprite_LoadDirect(DISPLAY_SUB, &bar->sprites[5], &Iden_BtlMenu, 46, 48, 47, 63, 6);
    BtlSprite_LoadDirect(DISPLAY_SUB, &bar->sprites[6], &Iden_BtlMenu, 46, 48, 47, 63, 1);
    BtlSprite_LoadDirect(DISPLAY_SUB, &bar->sprites[9], &Iden_BtlMenu, 46, 48, 47, 63, 2);
    BtlSprite_LoadDirect(DISPLAY_SUB, &bar->sprites[8], &Iden_BtlMenu, 46, 48, 47, 63, 3);
    BtlSprite_LoadDirect(DISPLAY_SUB, &bar->sprites[7], &Iden_BtlMenu, 46, 48, 47, 63, 4);
    BtlSprite_LoadDirect(DISPLAY_MAIN, &bar->sprites[0], &Iden_BtlMenu, 43, 45, 44, 61, 6);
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

    BtlBarBS_Reset(bs, args);
    BtlBarBS_SetAnims(bar);
    return 1;
}

static s32 BtlBarBS_Update(TaskPool* pool, Task* task, void* args) {
    BtlBar* bar = task->data;

    BtlBarBS_Animate(bar);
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

static s32 BtlBarBS_Render(TaskPool* pool, Task* task, void* args) {
    BtlBar* bar = task->data;

    BtlSprite_SetPosition(&bar->sprites[5], 8, 192);
    BtlSprite_Render(&bar->sprites[5]);

    if (bar->flags & 0x400) {
        BtlSprite_SetPosition(&bar->sprites[6], 8, (s16)(bar->partnerOffset + 192));
        BtlSprite_Render(&bar->sprites[6]);
    }
    if (bar->flags & 1) {
        BtlSprite_SetPosition(&bar->sprites[9], 8, (s16)(bar->playerOverflowOffset + 192));
        BtlSprite_Render(&bar->sprites[9]);
    }
    if (bar->flags & 4) {
        BtlSprite_SetSortKey(&bar->sprites[8], 8);
        BtlSprite_SetPosition(&bar->sprites[8], 8, (s16)(bar->partnerFillOffset + 192));
        BtlSprite_Render(&bar->sprites[8]);
    }
    if (bar->flags & 8) {
        BtlSprite_SetSortKey(&bar->sprites[8], 6);
        BtlSprite_SetPosition(&bar->sprites[8], 8, (s16)(bar->playerFillOverflowOffset + 272));
        BtlSprite_Render(&bar->sprites[8]);
    }
    if (bar->flags & 0x40) {
        BtlSprite_SetSortKey(&bar->sprites[7], 8);
        BtlSprite_SetPosition(&bar->sprites[7], 8, (s16)(bar->partnerDrainOffset + 192));
        BtlSprite_Render(&bar->sprites[7]);
    }
    if (bar->flags & 0x80) {
        BtlSprite_SetSortKey(&bar->sprites[7], 6);
        BtlSprite_SetPosition(&bar->sprites[7], 8, (s16)(bar->playerDrainOverflowOffset + 272));
        BtlSprite_Render(&bar->sprites[7]);
    }

    BtlSprite_SetPosition(&bar->sprites[0], 8, 0);
    BtlSprite_Render(&bar->sprites[0]);

    if (bar->flags & 0x800) {
        BtlSprite_SetPosition(&bar->sprites[1], 8, bar->playerOffset);
        BtlSprite_Render(&bar->sprites[1]);
    }
    if (bar->flags & 2) {
        BtlSprite_SetPosition(&bar->sprites[4], 8, bar->partnerOverflowOffset);
        BtlSprite_Render(&bar->sprites[4]);
    }
    if (bar->flags & 0x10) {
        BtlSprite_SetSortKey(&bar->sprites[3], 8);
        BtlSprite_SetPosition(&bar->sprites[3], 8, bar->playerFillOffset);
        BtlSprite_Render(&bar->sprites[3]);
    }
    if (bar->flags & 0x20) {
        BtlSprite_SetSortKey(&bar->sprites[3], 6);
        BtlSprite_SetPosition(&bar->sprites[3], 8, (s16)(bar->partnerFillOverflowOffset - 80));
        BtlSprite_Render(&bar->sprites[3]);
    }
    if (bar->flags & 0x100) {
        BtlSprite_SetSortKey(&bar->sprites[2], 8);
        BtlSprite_SetPosition(&bar->sprites[2], 8, bar->playerDrainOffset);
        BtlSprite_Render(&bar->sprites[2]);
    }
    if (bar->flags & 0x200) {
        BtlSprite_SetSortKey(&bar->sprites[2], 6);
        BtlSprite_SetPosition(&bar->sprites[2], 8, (s16)(bar->partnerDrainOverflowOffset - 80));
        BtlSprite_Render(&bar->sprites[2]);
    }
    return 1;
}

static s32 BtlBarBS_Release(TaskPool* pool, Task* task, void* args) {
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

static s32 BtlBarBS_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlBarBS_Init,
        .update     = BtlBarBS_Update,
        .render     = BtlBarBS_Render,
        .cleanup    = BtlBarBS_Release,
    };

    if (BtlMgr_IsStageFrozen(stage)) {
        return 1;
    } else {
        return stages.iter[stage](pool, task, args);
    }
}

void BtlBarBS_Spawn(BattleActor* actor) {
    EasyTask_CreateTask(&gBattle->commonPool, &Tsk_BtlBarBS, NULL, 0, NULL, actor);
}
