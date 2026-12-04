#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Partner/Beat.h"
#include "Battle/Partner/BeatCard.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "Save/Savefile.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

extern s16* BtlCmdDeck_GetPartnerData(void);
extern s32  BtlCmdQueue_IsPartnerJumping(void);
extern s32  BtlCmdDeck_AddProgress(s32 arg0, s32 arg1);
extern s32  BtlMgr_IsStageFrozen(u16 stage);
extern void BtlMgr_AddTeamHp(s32 arg0, s16 arg1);
extern void BtlPop_Num_Spawn(s32 arg0, s32 arg1, void* arg2, s32 arg3);
extern void BtlCmdDeck_DealBoard(s32 arg0);
extern void BtlCmdDeck_Disable(void);
extern s32  func_ov006_020e7494(void);
extern void func_ov006_020ea204(s16 minOrder, s32 delta);
extern void func_ov006_020ea65c(s32 animId, s32 x, s32 y, s16 order, s16 startOrder, s32 active);
extern void func_020265d4(void* value, s32 target, u16 frames);

/// One suit card sprite. Shared layout with the cards spawned by `BtlCmd_Suit`.

/// Card pool plus the shuffle state driven by `BtlCard_Suit`'s tick functions.
/// `BtlCmdDeck_GetPartnerData` returns this (as the ov003 effect command's handle).

/// The pair of sprites that fly up when the cards are launched.
typedef struct CardEffect {
    /* 0x00 */ BattleSprite sprite;
    /* 0x60 */ BattleSprite sprite2;
    /* 0xC0 */ u16          state;
    /* 0xC2 */ s16          timer;
    /* 0xC4 */ s32          x;
    /* 0xC8 */ s32          y;
    /* 0xCC */ u8           pad_CC[4];
} CardEffect; // Size: 0xD0

typedef struct BtlCard_Suit {
    /* 0x000 */ BattleCmdDeck   effectCmd;
    /* 0x030 */ BeatCardManager mgr;
    /* 0x90C */ CardEffect      effect;
    /* 0x9DC */ BattleSprite    icon;
    /* 0xA3C */ s16             state;
    /* 0xA3E */ s16             count;
    /* 0xA40 */ void (*tick)(struct BtlCard_Suit*);
    /* 0xA44 */ s16 phase;
    /* 0xA46 */ s16 timer;
} BtlCard_Suit; // Size: 0xA48

s32  func_ov006_020eb420(TaskPool* pool, Task* task, void* args);
s32  func_ov006_020eb4d8(TaskPool* pool, Task* task, void* args);
s32  func_ov006_020eb54c(TaskPool* pool, Task* task, void* args);
s32  func_ov006_020eb584(TaskPool* pool, Task* task, void* args);
s32  func_ov006_020eb5b8(TaskPool* pool, Task* task, void* args, s32 stage);
void func_ov006_020ea88c(BattleSprite* sprite);
void func_ov006_020ead58(BeatCardManager* mgr, BattleSprite* icon);
void func_ov006_020eade8(BeatCardManager* mgr, BattleSprite* icon);
void func_ov006_020eae28(BeatCardManager* mgr, BattleSprite* icon);
void func_ov006_020eaeec(BeatCardManager* mgr, BattleSprite* icon);
void func_ov006_020eaf50(CardEffect* effect);
void func_ov006_020eafa4(CardEffect* effect, BeatCardManager* mgr);
void func_ov006_020eb100(CardEffect* effect);
void func_ov006_020eb154(CardEffect* effect);
void func_ov006_020eb16c(BtlCard_Suit* card);
void func_ov006_020eb1c8(BtlCard_Suit* card);
void func_ov006_020eb318(BtlCard_Suit* card);

char data_ov006_020f0e74[20] = "Tsk_BtlCard_Suit";

const TaskHandle data_ov006_020f0a94 = {data_ov006_020f0e74, func_ov006_020eb5b8, 0xA48};

/// Per-battle-difficulty delay applied to the flying sprites.
const u32 data_ov006_020f0ab0[4] = {0xCD, 0xCD, 0x19A, 0x333};

const TaskStages data_ov006_020f0aa0 = {
    func_ov006_020eb420,
    func_ov006_020eb4d8,
    func_ov006_020eb54c,
    func_ov006_020eb584,
};

/// Spawns one or two cards, re-targeting the cards already on screen.
void func_ov006_020ea6c0(s32 anim, s32 x, s32 y, s32 spacing) {
    BeatCardManager* mgr   = (BeatCardManager*)BtlCmdDeck_GetPartnerData();
    u16              flags = mgr->flags;
    s32              ok    = 1;

    if (anim == 0x10) {
        mgr->flags = flags | 1;
        return;
    }
    if (flags & 3) {
        ok = 0;
    }
    if (BtlCmdQueue_IsPartnerJumping() != 0) {
        if (mgr->count + 1 >= 0x10) {
            ok = 0;
        }
        if (ok != 0) {
            func_ov006_020ea204(mgr->order, 1);
            mgr->count++;
        }
        func_ov006_020ea65c(anim, x, y, mgr->order, mgr->count, ok);
        if (ok == 0) {
            return;
        }
        mgr->order = RNG_Next(mgr->count + 1);
        return;
    }

    {
        s32 shiftedX = x + (spacing * (1 << 12));

        if (mgr->count + 2 >= 0x10) {
            ok = 0;
        }
        if (ok != 0) {
            func_ov006_020ea204(mgr->order, 2);
            mgr->count += 2;
        }
        if (spacing < 0) {
            func_ov006_020ea65c((u16)(anim % 4), shiftedX, y, mgr->order, mgr->count, ok);
            func_ov006_020ea65c((u16)(anim >> 2), x, y, mgr->order + 1, mgr->count, ok);
        } else {
            func_ov006_020ea65c((u16)(anim >> 2), x, y, mgr->order, mgr->count, ok);
            func_ov006_020ea65c((u16)(anim % 4), shiftedX, y, mgr->order + 1, mgr->count, ok);
        }
    }
    if (ok == 0) {
        return;
    }
    mgr->order = RNG_Next(mgr->count + 1);
}

/// Loads the suit card sprite resources and selects the initial animation.
void func_ov006_020ea88c(BattleSprite* sprite) {
    BattleSpriteAnimation anim;

    BtlSprite_InitAnim(&anim.anim, 1, &Iden_BtlCmd);
    anim.anim.unk_18     = 2;
    anim.anim.packIndex  = 4;
    anim.anim.bits_10_11 = 0;
    anim.anim.unk_1C     = 1;
    anim.anim.unk_26     = 2;
    anim.anim.unk_28     = 3;
    anim.anim.unk_20     = 4;
    anim.anim.animIndex  = 1;
    anim.animTable       = 0;
    BtlSprite_Load(sprite, &anim);
    BtlSprite_SetPriority(sprite, 0);
    BtlSprite_SetSortKey(sprite, 2);
}

/// TRUE when the front card has reached (roughly) the given x position.
s32 func_ov006_020ea918(BeatCardManager* mgr, s32 x) {
    BeatCard* entry = BtlList_GetHead(&mgr->active);

    if (entry != NULL && entry->x <= x + 0xF000) {
        return 1;
    }
    return 0;
}

/// Removes every card in `state`, recycling it into the free list. Returns 0 if
/// a card was found in that state (i.e. the state is still busy).
s32 func_ov006_020ea948(BeatCardManager* mgr, s32 state) {
    BeatCard* entry;
    BeatCard* next;
    s32       result = 1;
    entry            = BtlList_GetHead(&mgr->active);
    if (entry != NULL) {
        do {
            next = BtlList_GetNext(&entry->node);
            if (entry->state == state) {
                result = 0;
            }
            if (entry->state == 5) {
                BtlList_Remove(&mgr->active, &entry->node);
                BtlList_Append(&mgr->free, &entry->node, entry);
                mgr->count--;
            }
            entry = next;
        } while (entry != NULL);
    }
    return result;
}

/// Lays out a run of `count` cards with the same animation, offset by a
/// triangular number derived from `level`.
void func_ov006_020ea9c4(BeatCard* entry, s32 count, s32 level, s16* total) {
    s32 i;
    s32 offset;
    s32 x;
    s32 end;
    if (count < 2) {
        return;
    }
    if (entry == NULL) {
        return;
    }
    offset = 0;
    x      = (entry->x + (count - 1) * 0xF000 / 2) * 0x10 >> 0x10;
    end    = level + 2;
    for (i = 1; i < end; i++) {
        offset = (s16)(offset + i);
    }
    BtlCmdDeck_AddProgress(offset, (s16)(x - 7));
    for (i = 0; i < count; i++) {
        BtlSprite_SetAnim(&entry->sprite, entry->animId + 0x10, 1);
        entry->state = 2;
        entry        = BtlList_GetNext(&entry->node);
    }
    *total += count;
}

/// Groups the active cards by animation id, then lays out and starts each run.
s16 func_ov006_020eaa9c(BeatCardManager* mgr, s32 level) {
    BeatCard* entry;
    BeatCard* group;
    u16       lastAnim;
    s16       count;
    s16       total;

    count    = 0;
    group    = NULL;
    total    = 0;
    lastAnim = 0xFFFF;
    entry    = BtlList_GetHead(&mgr->active);
    if (entry != NULL) {
        do {
            if (entry->animId == lastAnim) {
                count++;
            } else {
                func_ov006_020ea9c4(group, count, level, &total);
                lastAnim = entry->animId;
                group    = entry;
                count    = 1;
            }
            entry = BtlList_GetNext(&entry->node);
        } while (entry != NULL);
    }
    func_ov006_020ea9c4(group, count, level, &total);
    return total;
}

/// Re-numbers the active cards' stacking order and recomputes their depth sort key.
void func_ov006_020eab3c(BeatCardManager* mgr) {
    s16       order = 0;
    BeatCard* entry = BtlList_GetHead(&mgr->active);

    if (entry == NULL) {
        return;
    }
    do {
        s16 spread;
        s32 sortKey;

        entry->order = order;
        spread       = mgr->count;
        sortKey      = (entry->order - spread / 2) * 0xF000 + 0x80000;
        if (spread % 2 == 0) {
            sortKey += 0x7800;
        }
        entry->sortKey = sortKey;
        entry          = BtlList_GetNext(&entry->node);
        order++;
    } while (entry != NULL);
}

/// Steps every active card's x position towards its sort key.
// Nonmatching: entry and the frame count are allocated to each other's callee-saved registers.
void func_ov006_020eaba8(BeatCardManager* mgr, s32 frames) {
    BeatCard* entry = BtlList_GetHead(&mgr->active);

    if (entry == NULL) {
        return;
    }
    do {
        func_020265d4(&entry->x, entry->sortKey, frames);
        entry = BtlList_GetNext(&entry->node);
    } while (entry != NULL);
}

/// Switches every active card to the "launched" animation.
void func_ov006_020eabe8(BeatCardManager* mgr) {
    BeatCard* entry = BtlList_GetHead(&mgr->active);

    if (entry == NULL) {
        return;
    }
    do {
        BtlSprite_SetAnim(&entry->sprite, entry->animId + 0xA, 0);
        entry->state = 3;
        entry        = BtlList_GetNext(&entry->node);
    } while (entry != NULL);
}

/// Switches every active card to the "hit" animation.
void func_ov006_020eac34(BeatCardManager* mgr) {
    BeatCard* entry = BtlList_GetHead(&mgr->active);

    if (entry == NULL) {
        return;
    }
    do {
        BtlSprite_SetAnim(&entry->sprite, 0x15, 1);
        entry->state = 4;
        entry        = BtlList_GetNext(&entry->node);
    } while (entry != NULL);
}

/// Per-card state machine.
void func_ov006_020eac78(BeatCard* entry) {
    switch (entry->state) {
        case 1:
            if (entry->timer == 0) {
                entry->timer = 0x10;
            }
            if (entry->timer > 0) {
                func_020265d4(&entry->x, entry->sortKey, entry->timer);
                entry->timer--;
            }
            if (entry->timer > 0) {
                return;
            }
            entry->state = 0;
            entry->timer = 0;
            return;

        case 2:
            if (SpriteMgr_IsAnimationFinished(&entry->sprite.sprite) != 0) {
                entry->state = 5;
            }
            return;

        case 3:
            entry->yVelocity += 0x800;
            entry->offsetY += entry->yVelocity;
            if (entry->offsetY >= 0x20000) {
                entry->state = 5;
            }
            return;

        case 4:
            if (SpriteMgr_IsAnimationFinished(&entry->sprite.sprite) != 0) {
                entry->state = 5;
            }
            return;

        case 0:
        case 5:
        default:
            return;
    }
}

/// Seeds the card pool and prepares the two icon sprites.
void func_ov006_020ead58(BeatCardManager* mgr, BattleSprite* icon) {
    s32       i;
    BeatCard* entry;

    mgr->flags = 0;
    mgr->count = 0;
    mgr->order = 0;
    mgr->delay = data_ov006_020f0ab0[gSaveData.battleDifficulty];
    BtlList_Init(&mgr->active);
    BtlList_Init(&mgr->free);
    entry = mgr->entries;
    for (i = 0; i < 16; i++) {
        func_ov006_020ea88c(&entry->sprite);
        BtlList_Append(&mgr->free, &entry->node, entry);
        entry++;
    }
    func_ov006_020ea88c(icon);
    BtlSprite_SetAnim(icon, 0x14, 0);
}

/// Advances and renders the active cards, then the icon sprite.
void func_ov006_020eade8(BeatCardManager* mgr, BattleSprite* icon) {
    BeatCard* entry = BtlList_GetHead(&mgr->active);

    if (entry != NULL) {
        do {
            func_ov006_020eac78(entry);
            BtlSprite_Update(&entry->sprite);
            entry = BtlList_GetNext(&entry->node);
        } while (entry != NULL);
    }
    BtlSprite_Update(icon);
}

/// Renders every active card plus the icon sprite used by the face-off marker.
// Nonmatching: x/y intermediate registers are swapped (pure register allocation).
void func_ov006_020eae28(BeatCardManager* mgr, BattleSprite* icon) {
    BeatCard* entry = BtlList_GetHead(&mgr->active);
    s32       x;
    s32       y;
    if (entry != NULL) {
        do {
            x = (s32)(entry->x * 0x10) >> 0x10;
            y = (s32)(entry->y + entry->offsetY) * 0x10 >> 0x10;
            BtlSprite_SetPosition(&entry->sprite, x, y);
            BtlSprite_Render(&entry->sprite);
            if (entry->order == mgr->order) {
                BtlSprite_SetPosition(icon, (s16)(x - 8), y);
                BtlSprite_Render(icon);
            }
            entry = BtlList_GetNext(&entry->node);
        } while (entry != NULL);
    }
    if (mgr->order != mgr->count) {
        return;
    }
    BtlSprite_SetPosition(icon, (s16)(x + 8), y);
    BtlSprite_Render(icon);
}

/// Releases every card's sprites (both lists) and the icon.
void func_ov006_020eaeec(BeatCardManager* mgr, BattleSprite* icon) {
    BeatCard* entry = BtlList_GetHead(&mgr->active);

    if (entry != NULL) {
        do {
            BtlSprite_Release(&entry->sprite);
            entry = BtlList_GetNext(&entry->node);
        } while (entry != NULL);
    }
    entry = BtlList_GetHead(&mgr->free);
    if (entry != NULL) {
        do {
            BtlSprite_Release(&entry->sprite);
            entry = BtlList_GetNext(&entry->node);
        } while (entry != NULL);
    }
    BtlSprite_Release(icon);
}

/// Prepares the two sprites that fly out when the card chain completes.
void func_ov006_020eaf50(CardEffect* effect) {
    effect->state = 0;
    effect->timer = 0;
    effect->x     = 0x8000;
    effect->y     = 0xF8000;
    func_ov006_020ea88c(&effect->sprite);
    BtlSprite_SetAnim(&effect->sprite, 0xE, 0);
    func_ov006_020ea88c(&effect->sprite2);
    BtlSprite_SetAnim(&effect->sprite2, 0xE, 0);
}

/// Drives the flying sprites: pop in, wait for the card state, then fly apart.
void func_ov006_020eafa4(CardEffect* effect, BeatCardManager* mgr) {
    if (mgr->flags & 4) {
        effect->state = 1;
        effect->timer = 0;
    }
    if (mgr->flags & 1) {
        effect->state = 0;
    }
    switch (effect->state) {
        case 0:
            effect->x = 0x8000;
            effect->y = 0xF8000;
            break;

        case 1:
            if (effect->timer == 0) {
                effect->timer = 8;
            }
            if (effect->timer > 0) {
                func_020265d4(&effect->x, 0x8000, effect->timer);
                func_020265d4(&effect->y, 0xF8000, effect->timer);
                effect->timer--;
            }
            if (effect->timer <= 0) {
                effect->state = 2;
            }
            break;

        case 2:
            if (!(mgr->flags & 4)) {
                effect->state = 3;
            }
            break;

        case 3:
            if (!(gBattle->flags & BATTLE_FLAG_UNK_14)) {
                effect->x += mgr->delay;
                effect->y -= mgr->delay;
                if (func_ov006_020ea918(mgr, effect->x) != 0) {
                    mgr->flags |= 2;
                    effect->state = 0;
                }
            }
            break;

        case 4:
        default:
            break;
    }
    BtlSprite_Update(&effect->sprite);
    BtlSprite_Update(&effect->sprite2);
}

/// Renders the flying sprites.
void func_ov006_020eb100(CardEffect* effect) {
    if (effect->state == 0) {
        return;
    }
    BtlSprite_SetPosition(&effect->sprite, (s32)(effect->x * 0x10) >> 0x10, 0xF);
    BtlSprite_Render(&effect->sprite);
    BtlSprite_SetPosition(&effect->sprite2, (s32)(effect->y * 0x10) >> 0x10, 0xF);
    BtlSprite_Render(&effect->sprite2);
}

void func_ov006_020eb154(CardEffect* effect) {
    BtlSprite_Release(&effect->sprite);
    BtlSprite_Release(&effect->sprite2);
}

/// Idle tick: dispatches to the normal or the special card sequence.
void func_ov006_020eb16c(BtlCard_Suit* card) {
    if (card->mgr.flags & 1) {
        card->state = 0;
        card->count = 0;
        card->tick  = func_ov006_020eb1c8;
        card->phase = 0;
        card->timer = 0;
    }
    if (!(card->mgr.flags & 2)) {
        return;
    }
    card->tick  = func_ov006_020eb318;
    card->phase = 0;
    card->timer = 0;
}

/// Normal suit sequence: gather cards, expand them into a fan, then launch.
void func_ov006_020eb1c8(BtlCard_Suit* card) {
    switch (card->phase) {
        case 0:
            card->count = func_ov006_020eaa9c(&card->mgr, card->state);
            if (card->count > 0) {
                card->phase = 1;
                return;
            }
            func_ov006_020eabe8(&card->mgr);
            card->phase = 3;
            return;

        case 1:
            if (func_ov006_020ea948(&card->mgr, 2) == 0) {
                return;
            }
            card->state++;
            card->phase = 2;
            card->timer = 0;
            return;

        case 2:
            if (card->timer == 0) {
                func_ov006_020eab3c(&card->mgr);
                card->timer = 8;
            }
            if (card->timer > 0) {
                func_ov006_020eaba8(&card->mgr, card->timer);
                card->timer--;
            }
            if (card->timer > 0) {
                return;
            }
            card->phase = 0;
            card->timer = 0;
            return;

        case 3:
            if (func_ov006_020ea948(&card->mgr, 3) == 0) {
                return;
            }
            card->mgr.flags &= ~1;
            card->mgr.order = 0;
            card->tick      = func_ov006_020eb16c;
            card->phase     = 0;
            card->timer     = 0;
            return;
    }
}

/// Special suit sequence: one big card whose strength scales with the gauge.
void func_ov006_020eb318(BtlCard_Suit* card) {
    switch (card->phase) {
        case 0: {
            s16 value  = gBattle->teamHp;
            s32 amount = (s16)(value / 80);

            if (amount < 1) {
                amount = 1;
            }
            amount = amount * card->mgr.count;
            if (amount >= value) {
                amount = (s16)(value - 1);
            }
            BtlMgr_AddTeamHp(1, (s16)-amount);
            BtlPop_Num_Spawn(1, amount, gBattle->partner, 3);
            func_ov006_020eac34(&card->mgr);
            card->phase = 1;
        }
            return;

        case 1:
            if (func_ov006_020ea948(&card->mgr, 4) == 0) {
                return;
            }
            card->mgr.flags &= ~2;
            card->mgr.order = 0;
            card->tick      = func_ov006_020eb16c;
            card->phase     = 0;
            card->timer     = 0;
            return;
    }
}

s32 func_ov006_020eb420(TaskPool* pool, Task* task, void* args) {
    BtlCard_Suit* card = task->data;

    MI_CpuSet(card, 0, sizeof(BtlCard_Suit));
    card->count = 0;
    card->state = 0;
    if (gBattle->encounterId == 0xC) {
        gSaveData.battleChargeProgress = 0;
    }
    BtlCmdDeck_Init(&card->effectCmd, 2, &card->mgr);
    BtlCmdDeck_DealBoard(0);
    if (func_ov006_020e7494() == 0) {
        BtlCmdDeck_Disable();
    }
    func_ov006_020ead58(&card->mgr, &card->icon);
    func_ov006_020eaf50(&card->effect);
    card->tick  = func_ov006_020eb16c;
    card->phase = 0;
    card->timer = 0;
    return 1;
}

s32 func_ov006_020eb4d8(TaskPool* pool, Task* task, void* args) {
    BtlCard_Suit* card = task->data;

    if (gBattle->flags & BATTLE_FLAG_ACTORS_FROZEN) {
        return 1;
    }
    if (card->effectCmd.flags & BTL_CMD_DECK_FLAG_DISABLED) {
        return 1;
    }
    if (card->tick != NULL) {
        card->tick(card);
    }
    func_ov006_020eade8(&card->mgr, &card->icon);
    func_ov006_020eafa4(&card->effect, &card->mgr);
    return 1;
}

s32 func_ov006_020eb54c(TaskPool* pool, Task* task, void* args) {
    BtlCard_Suit* card = task->data;

    if (!(card->effectCmd.flags & BTL_CMD_DECK_FLAG_DISABLED)) {
        func_ov006_020eae28(&card->mgr, &card->icon);
        func_ov006_020eb100(&card->effect);
    }
    return 1;
}

s32 func_ov006_020eb584(TaskPool* pool, Task* task, void* args) {
    BtlCard_Suit* card = task->data;

    func_ov006_020eaeec(&card->mgr, &card->icon);
    func_ov006_020eb154(&card->effect);
    BtlCmdDeck_Save(&card->effectCmd);
    return 1;
}

s32 func_ov006_020eb5b8(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = data_ov006_020f0aa0;

    if (BtlMgr_IsStageFrozen(stage) != 0) {
        return 1;
    }
    return stages.iter[stage](pool, task, args);
}
