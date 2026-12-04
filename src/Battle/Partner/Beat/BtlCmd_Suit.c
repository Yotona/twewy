#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Partner/BeatCard.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

extern s16* BtlCmdDeck_GetPartnerData(void);
extern s32  BtlCmdQueue_IsPartnerJumping(void);
extern s32  BtlMgr_IsStageFrozen(u16 stage);
extern s32  func_ov006_020e74c8(void* state, s16 order);
extern void func_020265d4(void* value, s32 target, u16 frames);

extern void BtlList_InsertBefore(BattleList*, BattleListNode*, BattleListNode*, void*);

/// One card spawned by the suit command. Lives either on the free list or on
/// the active list of `BeatCardManager`.

/// Mode-2 ("suit") effect state; `BtlCmdDeck_GetPartnerData` returns this. Owned by
/// BtlPlayer03, only the fields read/written here are modelled.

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
    /* 0x80 */ s16 timer;
    /* 0x82 */ s16 phase;
    /* 0x84 */ s32 active;
    /* 0x88 */ s32 finished;
} BtlCmd_Suit; // Size: 0x8C

/// Parameters the creator hands to `BtlCmd_Suit_Init`.
typedef struct BtlCmd_SuitArgs {
    /* 0x00 */ u16 animId;
    /* 0x02 */ s16 startOrder;
    /* 0x04 */ s16 order;
    /* 0x08 */ s32 x;
    /* 0x0C */ s32 y;
    /* 0x10 */ s32 active;
} BtlCmd_SuitArgs; // Size: 0x14

s32  func_ov006_020ea4a8(TaskPool* pool, Task* task, void* args);
s32  func_ov006_020ea548(TaskPool* pool, Task* task, void* args);
s32  func_ov006_020ea594(TaskPool* pool, Task* task, void* args);
s32  func_ov006_020ea5e0(TaskPool* pool, Task* task, void* args);
s32  func_ov006_020ea5f4(TaskPool* pool, Task* task, void* args, s32 stage);
void func_ov006_020ea350(BtlCmd_Suit* cmd);
void func_ov006_020ea414(BtlCmd_Suit* cmd);
void func_ov006_020ea438(BtlCmd_Suit* cmd);

char data_ov006_020f0e64[16] = "Tsk_BtlCmd_Suit";

const TaskHandle data_ov006_020f0a78 = {data_ov006_020f0e64, func_ov006_020ea5f4, 0x8C};

const TaskStages data_ov006_020f0a84 = {
    func_ov006_020ea4a8,
    func_ov006_020ea548,
    func_ov006_020ea594,
    func_ov006_020ea5e0,
};

/// Loads the suit sprite resources and selects the initial animation.
void func_ov006_020ea160(BattleSprite* sprite, u16 animId) {
    BattleSpriteAnimation anim;

    BtlSprite_InitAnim(&anim.anim, 1, &Iden_BtlCmd);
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
void func_ov006_020ea204(s16 minOrder, s32 delta) {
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
            x            = (entry->order - spread / 2) * 0xF000 + 0x80000;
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
void func_ov006_020ea2a0(u16 animId, s16 order, s32 x, s32 y) {
    BeatCardManager* state = (BeatCardManager*)BtlCmdDeck_GetPartnerData();
    BeatCard*        entry = BtlList_GetHead(&state->free);

    if (entry == NULL) {
        return;
    }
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
    {
        BeatCard* after = func_ov006_020e74c8(state, order + 1);

        if (after != NULL) {
            BtlList_InsertBefore(&state->active, &after->node, &entry->node, entry);
            return;
        }
    }
    BtlList_Append(&state->active, &entry->node, entry);
}

/// Sliding phase of a command: interpolate x/y over 16 frames, then spawn the card.
void func_ov006_020ea350(BtlCmd_Suit* cmd) {
    if (cmd->timer == 0) {
        s16 spread = cmd->startOrder;
        s32 x      = (cmd->order - spread / 2) * 0xF000 + 0x80000;

        if (spread % 2 == 0) {
            x += 0x7800;
        }
        cmd->targetX = x;
        cmd->timer   = 0x10;
    }
    if (cmd->timer > 0) {
        func_020265d4(&cmd->x, cmd->targetX, cmd->timer);
        func_020265d4(&cmd->y, 0xF000, cmd->timer);
        cmd->timer--;
    }
    if (cmd->timer > 0) {
        return;
    }
    func_ov006_020ea2a0(cmd->animId, cmd->order, cmd->x, cmd->y);
    cmd->tick  = func_ov006_020ea414;
    cmd->phase = 0;
    cmd->timer = 0;
}

/// Clears the "cards are moving" flag once the command is done.
void func_ov006_020ea414(BtlCmd_Suit* cmd) {
    BeatCardManager* state = (BeatCardManager*)BtlCmdDeck_GetPartnerData();

    state->flags &= ~4;
    cmd->finished = 0;
}

/// Non-sliding command variant: play the spawn animation, then drift up.
void func_ov006_020ea438(BtlCmd_Suit* cmd) {
    switch (cmd->phase) {
        case 0:
            BtlSprite_SetAnim(&cmd->sprite, cmd->animId + 0xA, 0);
            cmd->phase++;
            break;

        case 1: {
            s32 velocity = cmd->yVelocity + 0x800;

            cmd->yVelocity = velocity;
            cmd->offsetY += velocity;
            if (cmd->offsetY >= 0x20000) {
                cmd->finished = 0;
            }
            break;
        }
    }
}

// Nonmatching: the selected tick pointer lands in r0 instead of r1 (register allocation).
s32 func_ov006_020ea4a8(TaskPool* pool, Task* task, void* args) {
    BtlCmd_Suit*     cmd     = task->data;
    BtlCmd_SuitArgs* cmdArgs = args;

    MI_CpuSet(cmd, 0, sizeof(BtlCmd_Suit));
    cmd->active     = 1;
    cmd->finished   = 1;
    cmd->animId     = cmdArgs->animId;
    cmd->startOrder = cmdArgs->startOrder;
    cmd->order      = cmdArgs->order;
    cmd->x          = cmdArgs->x;
    cmd->y          = cmdArgs->y;
    cmd->offsetY    = 0;
    cmd->yVelocity  = 0;
    func_ov006_020ea160(&cmd->sprite, cmdArgs->animId * 2);
    cmd->tick  = cmdArgs->active ? func_ov006_020ea350 : func_ov006_020ea438;
    cmd->phase = 0;
    cmd->timer = 0;
    return 1;
}

s32 func_ov006_020ea548(TaskPool* pool, Task* task, void* args) {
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

s32 func_ov006_020ea594(TaskPool* pool, Task* task, void* args) {
    BtlCmd_Suit* cmd = task->data;

    if (cmd->active != 0) {
        BtlSprite_SetPosition(&cmd->sprite, (s32)(cmd->x * 0x10) >> 0x10, (s32)((cmd->y + cmd->offsetY) * 0x10) >> 0x10);
        BtlSprite_Render(&cmd->sprite);
    }
    return 1;
}

s32 func_ov006_020ea5e0(TaskPool* pool, Task* task, void* args) {
    BtlCmd_Suit* cmd = task->data;

    BtlSprite_Release(&cmd->sprite);
    return 1;
}

s32 func_ov006_020ea5f4(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = data_ov006_020f0a84;

    if (BtlMgr_IsStageFrozen(stage) != 0) {
        return 1;
    }
    return stages.iter[stage](pool, task, args);
}

/// Creates one suit command task with the given sprite animation and depth.
void func_ov006_020ea65c(s16 animId, s32 x, s32 y, s16 order, s16 startOrder, s32 active) {
    BtlCmd_SuitArgs cmdArgs;

    cmdArgs.animId     = animId;
    cmdArgs.order      = order;
    cmdArgs.startOrder = startOrder;
    cmdArgs.x          = x;
    cmdArgs.y          = y;
    cmdArgs.active     = active;
    EasyTask_CreateTask(&gBattle->commonPool, &data_ov006_020f0a78, NULL, 0, NULL, &cmdArgs);
}
