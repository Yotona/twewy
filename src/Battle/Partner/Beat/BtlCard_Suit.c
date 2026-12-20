#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Partner/Beat.h"
#include "Battle/Partner/BeatCard.h"
#include "Battle/Tasks/BtlPop.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "Engine/Resources/TexVram.h"
#include "FixedPoint.h"
#include "Save/Savefile.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

/// The two sprites that sweep in from both edges of the board after cards are dealt.
typedef struct CardEffect {
    /* 0x00 */ BattleSprite sprite;
    /* 0x60 */ BattleSprite sprite2;
    /* 0xC0 */ u16          state;
    /* 0xC2 */ s16          timer;
    /* 0xC4 */ s32          x; // left sprite, 0x1000 = 1 pixel
    /* 0xC8 */ s32          y; // right sprite, 0x1000 = 1 pixel
    /* 0xCC */ u8           pad_CC[4];
} CardEffect;                  // Size: 0xD0

typedef struct BtlCard_Suit {
    /* 0x000 */ BattleCmdDeck   effectCmd;
    /* 0x030 */ BeatCardManager mgr;
    /* 0x90C */ CardEffect      effect;
    /* 0x9DC */ BattleSprite    icon;
    /* 0xA3C */ s16             state; // tally round, raises the score of each run
    /* 0xA3E */ s16             count;
    /* 0xA40 */ void (*tick)(struct BtlCard_Suit*);
    /* 0xA44 */ s16 phase;
    /* 0xA46 */ s16 timer;
} BtlCard_Suit; // Size: 0xA48

/// CardEffect::state
enum {
    CARD_SWEEP_HIDDEN  = 0,
    CARD_SWEEP_ENTER   = 1,
    CARD_SWEEP_WAIT    = 2,
    CARD_SWEEP_ADVANCE = 3,
    CARD_SWEEP_4       = 4,
};

static s32  BtlCard_Suit_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);
static void BtlCard_Suit_Tally(BtlCard_Suit* card);
static void BtlCard_Suit_Timeout(BtlCard_Suit* card);

const TaskHandle Tsk_BtlCard_Suit = {"Tsk_BtlCard_Suit", BtlCard_Suit_RunTask, sizeof(BtlCard_Suit)};

/// Per-frame speed of the sweep sprites, by battle difficulty.
static const u32 BtlCard_Suit_SweepSpeed[4] = {0xCD, 0xCD, 0x19A, 0x333};

/// Plays a command card: the finisher starts the tally, any other card deals one suit
/// (while jumping) or two suits, pushing the cards already on the board apart.
void BtlCard_Suit_PlayCard(s32 anim, s32 x, s32 y, s32 spacing) {
    BeatCardManager* mgr   = (BeatCardManager*)BtlCmdDeck_GetPartnerData();
    u16              flags = mgr->flags;
    BOOL             ok    = TRUE;

    if (anim == 16) {
        mgr->flags = flags | BEAT_CARD_FLAG_TALLY;
        return;
    }
    if (flags & (BEAT_CARD_FLAG_TALLY | BEAT_CARD_FLAG_TIMEOUT)) {
        ok = FALSE;
    }
    if (BtlCmdQueue_IsPartnerJumping()) {
        if (mgr->count + 1 >= 16) {
            ok = FALSE;
        }
        if (ok) {
            BtlCmd_Suit_MakeRoom(mgr->order, 1);
            mgr->count++;
        }
        BtlCmd_Suit_CreateTask(anim, x, y, mgr->order, mgr->count, ok);
        if (ok == FALSE) {
            return;
        }
        mgr->order = RNG_Next(mgr->count + 1);
        return;
    }

    s32 shiftedX = x + I2F(spacing);

    if (mgr->count + 2 >= 16) {
        ok = FALSE;
    }
    if (ok) {
        BtlCmd_Suit_MakeRoom(mgr->order, 2);
        mgr->count += 2;
    }
    if (spacing < 0) {
        BtlCmd_Suit_CreateTask((u16)(anim % 4), shiftedX, y, mgr->order, mgr->count, ok);
        BtlCmd_Suit_CreateTask((u16)(anim >> 2), x, y, mgr->order + 1, mgr->count, ok);
    } else {
        BtlCmd_Suit_CreateTask((u16)(anim >> 2), x, y, mgr->order, mgr->count, ok);
        BtlCmd_Suit_CreateTask((u16)(anim % 4), shiftedX, y, mgr->order + 1, mgr->count, ok);
    }
    if (ok) {
        mgr->order = RNG_Next(mgr->count + 1);
    }
}

/// Loads the suit card sprite resources and selects the initial animation.
static void BtlCard_Suit_LoadSprite(BattleSprite* sprite) {
    BattleSpriteAnimation anim;

    BtlSprite_InitAnim(&anim.anim, DISPLAY_SUB, &Iden_BtlCmd);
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

/// TRUE when the sweep has reached the front card.
static BOOL BtlCard_Suit_HasSweepArrived(BeatCardManager* mgr, s32 x) {
    BeatCard* entry = BtlList_GetHead(&mgr->active);

    if (entry != NULL && entry->x <= x + I2F(15)) {
        return TRUE;
    }
    return FALSE;
}

/// Moves every spent card back to the free list.
/// Returns FALSE while any card is still in `state`.
static BOOL BtlCard_Suit_RecycleSpent(BeatCardManager* mgr, s32 state) {
    BeatCard* entry;
    BeatCard* next;
    BOOL      result = TRUE;

    for (entry = BtlList_GetHead(&mgr->active); entry != NULL; entry = next) {
        next = BtlList_GetNext(&entry->node);
        if (entry->state == state) {
            result = FALSE;
        }
        if (entry->state == BEAT_CARD_SPENT) {
            BtlList_Remove(&mgr->active, &entry->node);
            BtlList_Append(&mgr->free, &entry->node, entry);
            mgr->count--;
        }
    }
    return result;
}

/// Scores a run of `count` same-suit cards: the progress gained is a triangular number
/// of the tally round, and every card of the run plays its match animation.
static void BtlCard_Suit_ScoreRun(BeatCard* entry, s32 count, s32 round, s16* total) {
    s32 i;
    s16 score;
    s32 x;
    s32 end;

    if (count >= 2 && entry != NULL) {
        score = 0;
        x     = F2Ix(entry->x + (count - 1) * I2F(15) / 2);
        end   = round + 2;
        for (i = 1; i < end; i++) {
            score += i;
        }
        BtlCmdDeck_AddProgress(score, (s16)(x - 7));
        for (i = 0; i < count; i++) {
            BtlSprite_SetAnim(&entry->sprite, entry->animId + 16, 1);
            entry->state = BEAT_CARD_SCORING;
            entry        = BtlList_GetNext(&entry->node);
        }
        *total += count;
    }
}

/// Groups the active cards into runs of the same suit and scores each run.
/// Returns how many cards were scored.
static s16 BtlCard_Suit_ScoreRuns(BeatCardManager* mgr, s32 round) {
    BeatCard* entry;
    BeatCard* group;
    u16       lastAnim;
    s16       count;
    s16       total;

    count    = 0;
    group    = NULL;
    total    = 0;
    lastAnim = 0xFFFF;
    for (entry = BtlList_GetHead(&mgr->active); entry != NULL; entry = BtlList_GetNext(&entry->node)) {
        if (entry->animId == lastAnim) {
            count++;
        } else {
            BtlCard_Suit_ScoreRun(group, count, round, &total);
            lastAnim = entry->animId;
            group    = entry;
            count    = 1;
        }
    }
    BtlCard_Suit_ScoreRun(group, count, round, &total);
    return total;
}

/// Re-numbers the active cards' stacking order and recomputes their target positions.
static void BtlCard_Suit_Reorder(BeatCardManager* mgr) {
    s16       order = 0;
    BeatCard* entry = BtlList_GetHead(&mgr->active);

    if (entry != NULL) {
        do {
            entry->order = order;
            s16 spread   = mgr->count;
            s32 sortKey  = (entry->order - spread / 2) * I2F(15) + I2F(128);
            if (spread % 2 == 0) {
                sortKey += 0x7800;
            }
            entry->sortKey = sortKey;
            entry          = BtlList_GetNext(&entry->node);
            order++;
        } while (entry != NULL);
    }
}

/// Steps every active card's x position towards its target position.
static void BtlCard_Suit_SlideCards(BeatCardManager* mgr, s32 frames) {
    BeatCard* entry = BtlList_GetHead(&mgr->active);

    if (entry != NULL) {
        u16 duration = frames;
        do {
            func_020265d4(&entry->x, entry->sortKey, duration);
            entry = BtlList_GetNext(&entry->node);
        } while (entry != NULL);
    }
}

/// Flings every active card off the board.
static void BtlCard_Suit_LaunchCards(BeatCardManager* mgr) {
    for (BeatCard* entry = BtlList_GetHead(&mgr->active); entry != NULL; entry = BtlList_GetNext(&entry->node)) {
        BtlSprite_SetAnim(&entry->sprite, entry->animId + 10, 0);
        entry->state = BEAT_CARD_LAUNCHED;
    }
}

/// Switches every active card to the "hit" animation.
static void BtlCard_Suit_HitCards(BeatCardManager* mgr) {
    for (BeatCard* entry = BtlList_GetHead(&mgr->active); entry != NULL; entry = BtlList_GetNext(&entry->node)) {
        BtlSprite_SetAnim(&entry->sprite, 21, 1);
        entry->state = BEAT_CARD_HIT;
    }
}

static void BtlCard_Suit_UpdateCard(BeatCard* entry) {
    switch (entry->state) {
        case BEAT_CARD_SLIDING:
            if (entry->timer == 0) {
                entry->timer = 16;
            }
            if (entry->timer > 0) {
                func_020265d4(&entry->x, entry->sortKey, entry->timer);
                entry->timer--;
            }
            if (entry->timer <= 0) {
                entry->state = BEAT_CARD_IDLE;
                entry->timer = 0;
            }
            break;

        case BEAT_CARD_SCORING:
            if (SpriteMgr_IsAnimationFinished(&entry->sprite.sprite)) {
                entry->state = BEAT_CARD_SPENT;
            }
            break;

        case BEAT_CARD_LAUNCHED:
            entry->yVelocity += 0x800;
            entry->offsetY += entry->yVelocity;
            if (entry->offsetY >= I2F(32)) {
                entry->state = BEAT_CARD_SPENT;
            }
            break;

        case BEAT_CARD_HIT:
            if (SpriteMgr_IsAnimationFinished(&entry->sprite.sprite)) {
                entry->state = BEAT_CARD_SPENT;
            }
            break;

        case BEAT_CARD_IDLE:
        case BEAT_CARD_SPENT:
        default:
            break;
    }
}

/// Seeds the card pool and prepares the selection icon.
static void BtlCard_Suit_InitCards(BeatCardManager* mgr, BattleSprite* icon) {
    s32       i;
    BeatCard* entry;

    mgr->flags      = 0;
    mgr->count      = 0;
    mgr->order      = 0;
    mgr->sweepSpeed = BtlCard_Suit_SweepSpeed[gSaveData.battleDifficulty];
    BtlList_Init(&mgr->active);
    BtlList_Init(&mgr->free);
    entry = mgr->entries;
    for (i = 0; i < 16; i++) {
        BtlCard_Suit_LoadSprite(&entry->sprite);
        BtlList_Append(&mgr->free, &entry->node, entry);
        entry++;
    }
    BtlCard_Suit_LoadSprite(icon);
    BtlSprite_SetAnim(icon, 20, 0);
}

static void BtlCard_Suit_UpdateCards(BeatCardManager* mgr, BattleSprite* icon) {
    for (BeatCard* entry = BtlList_GetHead(&mgr->active); entry != NULL; entry = BtlList_GetNext(&entry->node)) {
        BtlCard_Suit_UpdateCard(entry);
        BtlSprite_Update(&entry->sprite);
    }
    BtlSprite_Update(icon);
}

/// Renders every active card, with the icon marking where the next card goes in.
static void BtlCard_Suit_RenderCards(BeatCardManager* mgr, BattleSprite* icon) {
    BeatCard* entry = BtlList_GetHead(&mgr->active);
    s32       x;
    s32       y;

    if (entry != NULL) {
        do {
            s32 adjustedY = entry->y + entry->offsetY;
            x             = (s16)F2I(entry->x);
            y             = (s16)F2I(adjustedY);
            BtlSprite_SetPosition(&entry->sprite, x, y);
            BtlSprite_Render(&entry->sprite);
            if (entry->order == mgr->order) {
                BtlSprite_SetPosition(icon, (s16)(x - 8), y);
                BtlSprite_Render(icon);
            }
            entry = BtlList_GetNext(&entry->node);
        } while (entry != NULL);
    }
    if (mgr->order == mgr->count) {
        BtlSprite_SetPosition(icon, (s16)(x + 8), y);
        BtlSprite_Render(icon);
    }
}

/// Releases every card's sprite (both lists) and the icon.
static void BtlCard_Suit_ReleaseCards(BeatCardManager* mgr, BattleSprite* icon) {
    BeatCard* entry;

    for (entry = BtlList_GetHead(&mgr->active); entry != NULL; entry = BtlList_GetNext(&entry->node)) {
        BtlSprite_Release(&entry->sprite);
    }
    for (entry = BtlList_GetHead(&mgr->free); entry != NULL; entry = BtlList_GetNext(&entry->node)) {
        BtlSprite_Release(&entry->sprite);
    }
    BtlSprite_Release(icon);
}

static void BtlCard_Suit_InitSweep(CardEffect* effect) {
    effect->state = CARD_SWEEP_HIDDEN;
    effect->timer = 0;
    effect->x     = I2F(8);
    effect->y     = I2F(248);
    BtlCard_Suit_LoadSprite(&effect->sprite);
    BtlSprite_SetAnim(&effect->sprite, 14, 0);
    BtlCard_Suit_LoadSprite(&effect->sprite2);
    BtlSprite_SetAnim(&effect->sprite2, 14, 0);
}

/// Shows the sweep once cards are dealt; when it reaches the board it raises
/// BEAT_CARD_FLAG_TIMEOUT. Playing the finisher hides it again.
static void BtlCard_Suit_UpdateSweep(CardEffect* effect, BeatCardManager* mgr) {
    if (mgr->flags & BEAT_CARD_FLAG_MOVING) {
        effect->state = CARD_SWEEP_ENTER;
        effect->timer = 0;
    }
    if (mgr->flags & BEAT_CARD_FLAG_TALLY) {
        effect->state = CARD_SWEEP_HIDDEN;
    }
    switch (effect->state) {
        case CARD_SWEEP_HIDDEN:
            effect->x = I2F(8);
            effect->y = I2F(248);
            break;

        case CARD_SWEEP_ENTER:
            if (effect->timer == 0) {
                effect->timer = 8;
            }
            if (effect->timer > 0) {
                func_020265d4(&effect->x, I2F(8), effect->timer);
                func_020265d4(&effect->y, I2F(248), effect->timer);
                effect->timer--;
            }
            if (effect->timer <= 0) {
                effect->state = CARD_SWEEP_WAIT;
            }
            break;

        case CARD_SWEEP_WAIT:
            if ((mgr->flags & BEAT_CARD_FLAG_MOVING) == 0) {
                effect->state = CARD_SWEEP_ADVANCE;
            }
            break;

        case CARD_SWEEP_ADVANCE:
#ifdef REGION_JP
            if (gBattle->state == BATTLE_STATE_FIGHT) {
#else
            if ((gBattle->flags & BATTLE_FLAG_UNK_14) == 0) {
#endif
                effect->x += mgr->sweepSpeed;
                effect->y -= mgr->sweepSpeed;
                if (BtlCard_Suit_HasSweepArrived(mgr, effect->x)) {
                    mgr->flags |= BEAT_CARD_FLAG_TIMEOUT;
                    effect->state = CARD_SWEEP_HIDDEN;
                }
            }
            break;

        case CARD_SWEEP_4:
        default:
            break;
    }
    BtlSprite_Update(&effect->sprite);
    BtlSprite_Update(&effect->sprite2);
}

static void BtlCard_Suit_RenderSweep(CardEffect* effect) {
    if (effect->state != CARD_SWEEP_HIDDEN) {
        BtlSprite_SetPosition(&effect->sprite, F2Ix(effect->x), 15);
        BtlSprite_Render(&effect->sprite);
        BtlSprite_SetPosition(&effect->sprite2, F2Ix(effect->y), 15);
        BtlSprite_Render(&effect->sprite2);
    }
}

static void BtlCard_Suit_ReleaseSweep(CardEffect* effect) {
    BtlSprite_Release(&effect->sprite);
    BtlSprite_Release(&effect->sprite2);
}

/// Waits for the finisher (start the tally) or the sweep (start the timeout).
static void BtlCard_Suit_Idle(BtlCard_Suit* card) {
    if (card->mgr.flags & BEAT_CARD_FLAG_TALLY) {
        card->state = 0;
        card->count = 0;
        card->tick  = BtlCard_Suit_Tally;
        card->phase = 0;
        card->timer = 0;
    }
    if (card->mgr.flags & BEAT_CARD_FLAG_TIMEOUT) {
        card->tick  = BtlCard_Suit_Timeout;
        card->phase = 0;
        card->timer = 0;
    }
}

/// Scores runs of matching suits round by round, closing the gaps in between,
/// until no run is left; then the remaining cards are flung off the board.
static void BtlCard_Suit_Tally(BtlCard_Suit* card) {
    switch (card->phase) {
        case 0:
            card->count = BtlCard_Suit_ScoreRuns(&card->mgr, card->state);
            if (card->count > 0) {
                card->phase = 1;
            } else {
                BtlCard_Suit_LaunchCards(&card->mgr);
                card->phase = 3;
            }
            break;

        case 1:
            if (BtlCard_Suit_RecycleSpent(&card->mgr, BEAT_CARD_SCORING)) {
                card->state++;
                card->phase = 2;
                card->timer = 0;
            }
            break;

        case 2:
            if (card->timer == 0) {
                BtlCard_Suit_Reorder(&card->mgr);
                card->timer = 8;
            }
            if (card->timer > 0) {
                BtlCard_Suit_SlideCards(&card->mgr, card->timer);
                card->timer--;
            }
            if (card->timer <= 0) {
                card->phase = 0;
                card->timer = 0;
            }
            break;

        case 3:
            if (BtlCard_Suit_RecycleSpent(&card->mgr, BEAT_CARD_LAUNCHED)) {
                card->mgr.flags &= ~BEAT_CARD_FLAG_TALLY;
                card->mgr.order = 0;
                card->tick      = BtlCard_Suit_Idle;
                card->phase     = 0;
                card->timer     = 0;
            }
            break;
    }
}

/// The sweep reached the board: the team loses HP for every card left on it.
static void BtlCard_Suit_Timeout(BtlCard_Suit* card) {
    switch (card->phase) {
        case 0: {
            s16 hp     = gBattle->teamHp;
            s32 damage = (s16)(hp / 80);

            if (damage < 1) {
                damage = 1;
            }
            damage = damage * card->mgr.count;
            if (damage >= hp) {
                damage = (s16)(hp - 1);
            }
            BtlMgr_AddTeamHp(1, (s16)-damage);
            BtlPop_Num_Spawn(1, damage, gBattle->partner, 3);
            BtlCard_Suit_HitCards(&card->mgr);
            card->phase = 1;
            break;
        }

        case 1:
            if (BtlCard_Suit_RecycleSpent(&card->mgr, BEAT_CARD_HIT)) {
                card->mgr.flags &= ~BEAT_CARD_FLAG_TIMEOUT;
                card->mgr.order = 0;
                card->tick      = BtlCard_Suit_Idle;
                card->phase     = 0;
                card->timer     = 0;
            }
            break;
    }
}

static s32 BtlCard_Suit_Init(TaskPool* pool, Task* task, void* args) {
    BtlCard_Suit* card = task->data;

    MI_CpuSet(card, 0, sizeof(BtlCard_Suit));
    card->count = 0;
    card->state = 0;
    if (gBattle->encounterId == 12) {
        gSaveData.battleChargeProgress = 0;
    }
    BtlCmdDeck_Init(&card->effectCmd, PARTNER_BEAT, &card->mgr);
    BtlCmdDeck_DealBoard(0);
    if (BtlPlayer03_HasFusionBoost() == FALSE) {
        BtlCmdDeck_Disable();
    }
    BtlCard_Suit_InitCards(&card->mgr, &card->icon);
    BtlCard_Suit_InitSweep(&card->effect);
    card->tick  = BtlCard_Suit_Idle;
    card->phase = 0;
    card->timer = 0;
    return 1;
}

static s32 BtlCard_Suit_Update(TaskPool* pool, Task* task, void* args) {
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
    BtlCard_Suit_UpdateCards(&card->mgr, &card->icon);
    BtlCard_Suit_UpdateSweep(&card->effect, &card->mgr);
    return 1;
}

static s32 BtlCard_Suit_Render(TaskPool* pool, Task* task, void* args) {
    BtlCard_Suit* card = task->data;

    if ((card->effectCmd.flags & BTL_CMD_DECK_FLAG_DISABLED) == 0) {
        BtlCard_Suit_RenderCards(&card->mgr, &card->icon);
        BtlCard_Suit_RenderSweep(&card->effect);
    }
    return 1;
}

static s32 BtlCard_Suit_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlCard_Suit* card = task->data;

    BtlCard_Suit_ReleaseCards(&card->mgr, &card->icon);
    BtlCard_Suit_ReleaseSweep(&card->effect);
    BtlCmdDeck_Save(&card->effectCmd);
    return 1;
}

static s32 BtlCard_Suit_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlCard_Suit_Init,
        .update     = BtlCard_Suit_Update,
        .render     = BtlCard_Suit_Render,
        .cleanup    = BtlCard_Suit_Destroy,
    };

    if (BtlMgr_IsStageFrozen(stage)) {
        return 1;
    }
    return stages.iter[stage](pool, task, args);
}
