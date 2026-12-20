#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Partner/BeatCard.h"
#include "Engine/EasyTask.h"
#include "Engine/Resources/TexVram.h"
#include "FixedPoint.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

/// Task data of a single suit command.
typedef struct BtlCmd_Suit {
    /* 0x00 */ BattleSprite sprite;
    /* 0x60 */ u16          animId;
    /* 0x62 */ s16          startOrder;
    /* 0x64 */ s16          order;
    /* 0x68 */ s32          x;
    /* 0x6C */ s32          y;
    /* 0x70 */ s32          offsetY;
    /* 0x74 */ s32          yVelocity;
    /* 0x78 */ s32          targetX;
    /* 0x7C */ void (*tick)(struct BtlCmd_Suit*);
    /* 0x80 */ s16  timer;
    /* 0x82 */ s16  phase;
    /* 0x84 */ BOOL active;   // FALSE when the deck was full and the card is dropped unseen
    /* 0x88 */ BOOL finished; // inverted: the task ends once this turns FALSE
} BtlCmd_Suit;                // Size: 0x8C

typedef struct BtlCmd_Suit_Args {
    /* 0x00 */ u16  animId;
    /* 0x02 */ s16  startOrder;
    /* 0x04 */ s16  order;
    /* 0x08 */ s32  x;
    /* 0x0C */ s32  y;
    /* 0x10 */ BOOL active;
} BtlCmd_Suit_Args; // Size: 0x14

static s32  BtlCmd_Suit_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);
static void BtlCmd_Suit_Finish(BtlCmd_Suit* cmd);

static const TaskHandle Tsk_BtlCmd_Suit = {"Tsk_BtlCmd_Suit", BtlCmd_Suit_RunTask, sizeof(BtlCmd_Suit)};

/// Loads the suit sprite resources and selects the initial animation.
static void BtlCmd_Suit_LoadSprite(BattleSprite* sprite, u16 animId) {
    BattleSpriteAnimation anim;

    BtlSprite_InitAnim(&anim.anim, DISPLAY_SUB, &Iden_BtlCmd);
    anim.anim.bits_10_11 = 0;
    anim.anim.unk_18     = 2;
    anim.anim.packIndex  = 4;
    anim.anim.unk_1C     = 1;
    anim.anim.unk_26     = 2;
    anim.anim.unk_20     = 4;
    anim.anim.unk_28     = 3;
    anim.anim.animIndex  = animId + 1;
    anim.animTable       = 0;
    BtlSprite_Load(sprite, &anim);
    BtlSprite_SetAnim(sprite, animId, 0);
    BtlSprite_SetPriority(sprite, 0);
    BtlSprite_SetSortKey(sprite, 2);
}

/// Re-targets the cards already on screen when another card layer is added:
/// every card at `minOrder` or deeper is pushed back by `delta`.
void BtlCmd_Suit_MakeRoom(s16 minOrder, s32 delta) {
    BeatCardManager* state = (BeatCardManager*)BtlCmdDeck_GetPartnerData();
    BeatCard*        entry = BtlList_GetHead(&state->active);

    if (entry != NULL) {
        do {
            s16 spread;
            s32 x;

            if (entry->order >= minOrder) {
                entry->order += delta;
            }
            entry->state = 1;
            entry->timer = 0;
            spread       = state->count + delta;
            x            = (entry->order - spread / 2) * I2F(15) + I2F(128);
            if (spread % 2 == 0) {
                x += 0x7800;
            }
            entry->sortKey = x;
            entry          = BtlList_GetNext(&entry->node);
        } while (entry != NULL);
    }
    state->flags |= 4;
}

/// Moves a card from the free list to the active list and starts its animation.
static void BtlCmd_Suit_DealCard(u16 animId, s16 order, s32 x, s32 y) {
    BeatCardManager* state = (BeatCardManager*)BtlCmdDeck_GetPartnerData();
    BeatCard*        entry = BtlList_GetHead(&state->free);

    if (entry != NULL) {
        BtlList_Remove(&state->free, &entry->node);
        entry->animId    = animId;
        entry->order     = order;
        entry->state     = 0;
        entry->timer     = 0;
        entry->x         = x;
        entry->y         = y;
        entry->offsetY   = 0;
        entry->yVelocity = 0;
        BtlSprite_SetAnim(&entry->sprite, animId * 2, 0);
        BeatCard* after = BtlPlayer03_FindCard(&state->active, (s16)(order + 1));
        if (after != NULL) {
            BtlList_InsertBefore(&state->active, &after->node, &entry->node, entry);
        } else {
            BtlList_Append(&state->active, &entry->node, entry);
        }
    }
}

/// Slides the command into its slot over 16 frames, then deals the card.
static void BtlCmd_Suit_Slide(BtlCmd_Suit* cmd) {
    if (cmd->timer == 0) {
        s16 spread = cmd->startOrder;
        s32 x      = (cmd->order - spread / 2) * I2F(15) + I2F(128);

        if (spread % 2 == 0) {
            x += 0x7800;
        }
        cmd->targetX = x;
        cmd->timer   = 16;
    }
    if (cmd->timer > 0) {
        func_020265d4(&cmd->x, cmd->targetX, cmd->timer);
        func_020265d4(&cmd->y, I2F(15), cmd->timer);
        cmd->timer--;
    }
    if (cmd->timer <= 0) {
        BtlCmd_Suit_DealCard(cmd->animId, cmd->order, cmd->x, cmd->y);
        cmd->tick  = BtlCmd_Suit_Finish;
        cmd->phase = 0;
        cmd->timer = 0;
    }
}

/// Clears the "cards are moving" flag once the command is done.
static void BtlCmd_Suit_Finish(BtlCmd_Suit* cmd) {
    BeatCardManager* state = (BeatCardManager*)BtlCmdDeck_GetPartnerData();

    state->flags &= ~4;
    cmd->finished = FALSE;
}

/// Command that found the deck full: plays the launch animation and falls away.
static void BtlCmd_Suit_Discard(BtlCmd_Suit* cmd) {
    switch (cmd->phase) {
        case 0:
            BtlSprite_SetAnim(&cmd->sprite, cmd->animId + 10, 0);
            cmd->phase++;
            break;

        case 1: {
            s32 velocity = cmd->yVelocity + 0x800;

            cmd->yVelocity = velocity;
            cmd->offsetY += velocity;
            if (cmd->offsetY >= I2F(32)) {
                cmd->finished = FALSE;
            }
            break;
        }
    }
}

static s32 BtlCmd_Suit_Init(TaskPool* pool, Task* task, void* args) {
    BtlCmd_Suit*      cmd     = task->data;
    BtlCmd_Suit_Args* cmdArgs = args;

    MI_CpuSet(cmd, 0, sizeof(BtlCmd_Suit));
    cmd->active     = TRUE;
    cmd->finished   = TRUE;
    cmd->animId     = cmdArgs->animId;
    cmd->startOrder = cmdArgs->startOrder;
    cmd->order      = cmdArgs->order;
    cmd->x          = cmdArgs->x;
    cmd->y          = cmdArgs->y;
    cmd->offsetY    = 0;
    cmd->yVelocity  = 0;
    BtlCmd_Suit_LoadSprite(&cmd->sprite, cmdArgs->animId * 2);
    cmd->tick  = cmdArgs->active ? BtlCmd_Suit_Slide : BtlCmd_Suit_Discard;
    cmd->timer = cmd->phase = 0;
    return 1;
}

static s32 BtlCmd_Suit_Update(TaskPool* pool, Task* task, void* args) {
    BtlCmd_Suit* cmd = task->data;

    if (gBattle->flags & BATTLE_FLAG_ACTORS_FROZEN) {
        return 1;
    }
    if (cmd->tick != NULL) {
        cmd->tick(cmd);
    }
    BtlSprite_Update(&cmd->sprite);
    return cmd->finished;
}

static s32 BtlCmd_Suit_Render(TaskPool* pool, Task* task, void* args) {
    BtlCmd_Suit* cmd = task->data;

    if (cmd->active) {
        BtlSprite_SetPosition(&cmd->sprite, F2Ix(cmd->x), F2Ix(cmd->y + cmd->offsetY));
        BtlSprite_Render(&cmd->sprite);
    }
    return 1;
}

static s32 BtlCmd_Suit_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlCmd_Suit* cmd = task->data;

    BtlSprite_Release(&cmd->sprite);
    return 1;
}

static s32 BtlCmd_Suit_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlCmd_Suit_Init,
        .update     = BtlCmd_Suit_Update,
        .render     = BtlCmd_Suit_Render,
        .cleanup    = BtlCmd_Suit_Destroy,
    };

    if (BtlMgr_IsStageFrozen(stage)) {
        return 1;
    }
    return stages.iter[stage](pool, task, args);
}

/// Creates one suit command task with the given sprite animation and depth.
void BtlCmd_Suit_CreateTask(s32 animId, s32 x, s32 y, s16 order, s16 startOrder, BOOL active) {
    BtlCmd_Suit_Args args;

    args.animId     = animId;
    args.order      = order;
    args.startOrder = startOrder;
    args.x          = x;
    args.y          = y;
    args.active     = active;
    EasyTask_CreateTask(&gBattle->commonPool, &Tsk_BtlCmd_Suit, NULL, 0, NULL, &args);
}
