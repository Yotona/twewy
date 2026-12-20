#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlCmdDeck.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Partner/Joshua.h"
#include "Battle/Partner/JoshuaCard.h"
#include "Engine/EasyTask.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlCardNumberTask {
    /* 0x000 */ BattleSprite     sprite;
    /* 0x060 */ u32              unk_060;
    /* 0x064 */ BattleCmdDeck    effectCmd;
    /* 0x094 */ BtlNumberCardMgr manager;
} BtlCardNumberTask; // Size: 0x528

static void func_ov005_020eb2ec(BattleSprite* arg0, s32 arg1, s32 arg2);
static void func_ov005_020eb3b0(BtlNumberCardMgr* mgr, s16 arg1, s16 arg2, s16 arg3);
static void func_ov005_020eb4a4(BtlNumberCard* card);
static void func_ov005_020eb5d0(BtlNumberCard* card);
static void func_ov005_020eb6a8(BtlNumberCardMgr* mgr);
static void func_ov005_020eb6fc(BtlNumberCardMgr* mgr);
static void func_ov005_020eb798(BtlNumberCardMgr* mgr);
static void func_ov005_020eb7d0(BtlCardNumberTask* cards);
static s32  BtlCard_Num_Init(TaskPool* pool, Task* task, void* args);
static s32  BtlCard_Num_Update(TaskPool* pool, Task* task, void* args);
static s32  BtlCard_Num_Render(TaskPool* pool, Task* task, void* args);
static s32  BtlCard_Num_Destroy(TaskPool* pool, Task* task, void* args);
static s32  BtlCard_Num_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlCard_Num = {"Tsk_BtlCard_Num", BtlCard_Num_RunTask, sizeof(BtlCardNumberTask)};

static const BattleSpriteAnim data_ov005_020f03b0[56] = {
    {1, 3, 2, 33},
    {1, 3, 2, 34},
    {1, 3, 2, 35},
    {1, 3, 2, 36},
    {1, 3, 2, 37},
    {1, 3, 2, 38},
    {1, 3, 2, 39},
    {1, 3, 2, 40},
    {1, 3, 2, 41},
    {1, 3, 2, 42},
    {1, 3, 2, 43},
    {1, 3, 2, 44},
    {1, 3, 2, 45},
    {1, 3, 2, 46},
    {1, 3, 2, 47},
    {1, 3, 2, 48},
    {1, 3, 2, 49},
    {1, 3, 2, 50},
    {1, 3, 2, 51},
    {1, 3, 2, 52},
    {1, 3, 2, 53},
    {1, 3, 2, 54},
    {1, 3, 2, 55},
    {1, 3, 2, 11},
    {1, 3, 2, 12},
    {1, 3, 2, 13},
    {1, 3, 2, 14},
    {1, 3, 2, 15},
    {1, 3, 2, 16},
    {1, 3, 2, 17},
    {1, 3, 2, 18},
    {1, 3, 2, 19},
    {1, 3, 2, 20},
    {1, 3, 2,  1},
    {1, 3, 2,  2},
    {1, 3, 2,  3},
    {1, 3, 2,  4},
    {1, 3, 2,  5},
    {1, 3, 2,  6},
    {1, 3, 2,  7},
    {1, 3, 2,  8},
    {1, 3, 2,  9},
    {1, 3, 2, 10},
    {1, 3, 2, 23},
    {1, 3, 2, 24},
    {1, 3, 2, 25},
    {1, 3, 2, 26},
    {1, 3, 2, 27},
    {1, 3, 2, 28},
    {1, 3, 2, 29},
    {1, 3, 2, 30},
    {1, 3, 2, 31},
    {1, 3, 2, 32},
    {1, 3, 2,  0},
    {1, 3, 2, 21},
    {1, 3, 2, 22},
};

static void func_ov005_020eb2ec(BattleSprite* sprite, s32 arg1, s32 arg2) {
    BattleSpriteAnimation animation;

    BtlSprite_InitAnim(&animation.anim, 1, &Iden_BtlCmd);
    animation.anim.unk_18     = 2;
    animation.anim.packIndex  = 3;
    animation.anim.bits_10_11 = 1;
    animation.anim.unk_1C     = data_ov005_020f03b0[arg1].charDataIndex;
    animation.anim.unk_1E     = arg2 << 5;
    animation.anim.unk_26     = data_ov005_020f03b0[arg1].cellDataIndex;
    animation.anim.unk_28     = data_ov005_020f03b0[arg1].animDataIndex;
    animation.anim.unk_20     = 7;
    animation.anim.animIndex  = data_ov005_020f03b0[arg1].animIndex + 1;
    animation.animTable       = data_ov005_020f03b0;
    BtlSprite_Load(sprite, &animation);
    BtlSprite_SetPriority(sprite, 0);
}

static void func_ov005_020eb3b0(BtlNumberCardMgr* mgr, s16 arg1, s16 arg2, s16 arg3) {
    BtlNumberCard* card;

    card          = &mgr->cards[arg1];
    card->number  = 0xFFFF;
    card->x       = arg2;
    card->y       = arg3;
    card->index   = arg1;
    card->visible = 1;
    card->phase   = 0;
    card->timer   = 0;
    card->z       = 0;
    card->delay   = (card->index * 16);
    func_ov005_020eb2ec(&card->face, 0, 16);
    func_ov005_020eb2ec(&card->back, 10, 20);
    BtlSprite_SetAnimFromTable(&card->face, 0, 0);
    BtlSprite_SetPosition(&card->face, arg2, arg3);
    BtlSprite_SetSortKey(&card->face, 4);
    BtlSprite_SetAnimFromTable(&card->back, 10, 0);
    BtlSprite_SetPosition(&card->back, (s16)(arg2 + 7), (s16)(arg3 + 7));
    BtlSprite_SetSortKey(&card->back, 2);
    BtlList_Append(&mgr->list, &card->node, card);
}

// Nonmatching
static void func_ov005_020eb4a4(BtlNumberCard* card) {

    switch (card->visible) {
        case 0:
            if (card->timer == 0) {
                BtlSprite_SetAnimFromTable(&card->face, 13, 1);
                card->timer = (card->timer + 1);
            }
            if (SpriteMgr_IsAnimationFinished(&card->face.sprite) == 0) {
                return;
            }
            card->visible = 1;
            card->timer   = 0;
            return;
        case 1:
            if (card->timer == 0) {
                // Add one u16 range before narrowing to retain the retail add and truncation.
                BtlSprite_SetAnimFromTable(&card->face, (card->number + (1 << 16)), 0);
                card->timer = (card->timer + 1);
            }
            if ((card->flags & NUMBER_CARD_ANSWERED) == 0) {
                return;
            }
            BtlSprite_SetAnimFromTable(&card->face, (card->number + 23), 1);
            card->visible = 2;
            card->timer   = 0;
            return;
        case 2:
            if (SpriteMgr_IsAnimationFinished(&card->face.sprite) == 0) {
                return;
            }
            BtlSprite_SetAnimFromTable(&card->face, (card->number + 33), 1);
            card->flags   = (card->flags | NUMBER_CARD_ANSWER_ANIM_DONE);
            card->visible = 3;
            return;
        case 3:
        case 4:
        default:
            return;
    }
}

static void func_ov005_020eb5d0(BtlNumberCard* card) {
    u16 flags;

    switch (card->phase) {
        case 0:
            BtlSprite_SetAnimFromTable(&card->back, (card->variant + 10), 0);
            card->flags = (card->flags | NUMBER_CARD_SHOW_BACK);
            card->phase = (card->phase + 1);
            return;
        case 1:
            flags = card->flags;
            if ((flags & NUMBER_CARD_ANSWERED) == 0) {
                return;
            }
            if (flags & NUMBER_CARD_CORRECT) {
                BtlSprite_SetAnimFromTable(&card->back, 54, 1);
                card->phase = (card->phase + 1);
                return;
            }
            card->flags = (flags & ~NUMBER_CARD_SHOW_BACK);
            card->phase = 3;
            return;
        case 2:
            if (SpriteMgr_IsAnimationFinished(&card->back.sprite) == 0) {
                return;
            }
            BtlSprite_SetAnimFromTable(&card->back, 55, 0);
            card->phase = (card->phase + 1);
            return;
        case 3:
        default:
            return;
    }
}

static void func_ov005_020eb6a8(BtlNumberCardMgr* mgr) {
    BtlNumberCard* card;

    card = BtlList_GetHead(&mgr->list);
    if (card == NULL) {
        return;
    }
    do {
        func_ov005_020eb4a4(card);
        func_ov005_020eb5d0(card);
        BtlSprite_Update(&card->face);
        BtlSprite_Update(&card->back);
        BtlCmdDeck_EaseToSine(&card->z, &card->delay);
        card = BtlList_GetNext(&card->node);
    } while (card != NULL);
}

static void func_ov005_020eb6fc(BtlNumberCardMgr* mgr) {
    s16            var_r5;
    BtlNumberCard* card;

    card = BtlList_GetHead(&mgr->list);
    if (card == NULL) {
        return;
    }
    do {
        if (card->flags & NUMBER_CARD_ANSWERED) {
            var_r5 = card->y;
        } else {
            var_r5 = card->y + ((card->z) >> 0xC);
        }
        BtlSprite_SetPosition(&card->face, card->x, var_r5);
        BtlSprite_Render(&card->face);
        if (card->flags & NUMBER_CARD_SHOW_BACK) {
            BtlSprite_SetPosition(&card->back, (s16)(card->x + 7), (s16)(var_r5 + 7));
            BtlSprite_Render(&card->back);
        }
        card = BtlList_GetNext(&card->node);
    } while (card != NULL);
}

static void func_ov005_020eb798(BtlNumberCardMgr* mgr) {
    BtlNumberCard* card;

    card = BtlList_GetHead(&mgr->list);
    if (card == NULL) {
        return;
    }
    do {
        BtlSprite_Release(&card->face);
        BtlSprite_Release(&card->back);
        card = BtlList_GetNext(&card->node);
    } while (card != NULL);
}

static void func_ov005_020eb7d0(BtlCardNumberTask* task) {
    BtlNumberCard* card;
    card = BtlPlayer02_FindCard(&task->manager, task->manager.index);
    if (card == 0) {
        return;
    }
    BtlSprite_SetPosition(&task->sprite, card->x, (s16)(card->y + ((card->z) >> 0xC)));
    BtlSprite_Render(&task->sprite);
}

static s32 BtlCard_Num_Init(TaskPool* pool, Task* task, void* args) {
    BtlCardNumberTask* cards = task->data;

    MI_CpuSet(cards, 0, sizeof(*cards));
    BtlCmdDeck_Init(&cards->effectCmd, 1, &cards->manager);
    if (BtlPlayer02_HasFusionBoost() == 0) {
        BtlCmdDeck_Disable();
    }
    BtlList_Init(&cards->manager.list);
    func_ov005_020eb3b0(&cards->manager, 0, 178, 18);
    func_ov005_020eb3b0(&cards->manager, 1, 153, 18);
    func_ov005_020eb3b0(&cards->manager, 2, 128, 18);
    func_ov005_020eb3b0(&cards->manager, 3, 103, 18);
    func_ov005_020eb3b0(&cards->manager, 4, 78, 18);
    BtlCmdDeck_DealBoard(0);
    func_ov005_020eb2ec(&cards->sprite, 53, 4);
    BtlSprite_SetAnimFromTable(&cards->sprite, 53, 0);
    BtlSprite_SetSortKey(&cards->sprite, 3);
    return 1;
}

static s32 BtlCard_Num_Update(TaskPool* pool, Task* task, void* args) {
    BtlCardNumberTask* cards = task->data;

    if ((cards->effectCmd.flags & 1) == 0) {
        func_ov005_020eb6a8(&cards->manager);
        BtlSprite_Update(&cards->sprite);
    }
    return 1;
}

static s32 BtlCard_Num_Render(TaskPool* pool, Task* task, void* args) {
    BtlCardNumberTask* cards = task->data;

    if ((cards->effectCmd.flags & 1) == 0) {
        func_ov005_020eb6fc(&cards->manager);
        func_ov005_020eb7d0(cards);
    }
    return 1;
}

static s32 BtlCard_Num_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlCardNumberTask* cards = task->data;

    func_ov005_020eb798(&cards->manager);
    BtlSprite_Release(&cards->sprite);
    BtlCmdDeck_Save(&cards->effectCmd);
    return 1;
}

static s32 BtlCard_Num_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlCard_Num_Init,
        .update     = BtlCard_Num_Update,
        .render     = BtlCard_Num_Render,
        .cleanup    = BtlCard_Num_Destroy,
    };
    if (BtlMgr_IsStageFrozen(stage)) {
        return 1;
    }
    return stages.iter[stage](pool, task, args);
}
