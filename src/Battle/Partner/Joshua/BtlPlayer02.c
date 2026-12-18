#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlCmdDeck.h"
#include "Battle/Core/BtlCmdQueue.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlPlayerUtil.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Partner/Joshua.h"
#include "Battle/Partner/JoshuaCard.h"
#include "Battle/Psych/BtlAbility.h"
#include "Engine/EasyTask.h"
#include "Engine/IO/Input.h"
#include "Engine/Math/Random.h"
#include "Engine/Resources/TexVram.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "Save/Inventory.h"
#include "Save/Inventory/Items.h"
#include "Save/Savefile.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

#ifdef REGION_JP
    #define BTL_PLAYER02_VOICE_COOLDOWN 30
#else
    #define BTL_PLAYER02_VOICE_COOLDOWN 45
#endif

/// Joshua's battle task (retail allocation: 0x150 bytes).
typedef struct BtlPlayer02 {
    /* 0x000 */ BattleActor  actor;
    /* 0x07C */ BattleSprite body;
    /* 0x0DC */ BattleSprite effect;
    /* 0x13C */ u16          action;
    /* 0x13E */ s16          unk_13E;
    /* 0x140 */ s16          timer140;
    /* 0x142 */ s16          timer142;
    /* 0x144 */ s16          timer144;
    /* 0x146 */ s16          effectTimer;
    /* 0x148 */ void (*step)(void*);
    /* 0x14C */ s16 phase;
    /* 0x14E */ s16 timer;
} BtlPlayer02; // Size: 0x150

static s16  func_ov005_020e7360(u16 arg0);
static s32  func_ov005_020e73a4(u16 arg0, BtlNumberCardMgr* mgr);
static void func_ov005_020e758c(BtlPlayer02* player);
static void func_ov005_020e75b8(void* arg0, s32 arg1);
static void func_ov005_020e7634(void* arg0, s32 arg1);
static void func_ov005_020e7700(void* arg0, s32 arg1);
static void func_ov005_020e78dc(void* arg0, u32 arg1);
static void func_ov005_020e7a40(BtlPlayer02* player, u32 action);
static void func_ov005_020e7af0(void* arg0, s32 arg1);
static void func_ov005_020e7b58(void* arg0);
static void func_ov005_020e7bb8(void* arg0);
static void func_ov005_020e7d48(void* arg0);
static void func_ov005_020e8078(void* arg0);
static void func_ov005_020e81e8(void* arg0);
static void func_ov005_020e8288(void* arg0);
static void func_ov005_020e83c0(void* arg0);
static void func_ov005_020e84dc(void* arg0);
static void func_ov005_020e8584(void* arg0);
static void func_ov005_020e8630(void* arg0);
static void func_ov005_020e86c4(void* arg0);
static void func_ov005_020e8778(void* arg0);
static void func_ov005_020e882c(void* arg0);
static void func_ov005_020e88b8(void* arg0);
static void func_ov005_020e8998(void* arg0);
static void func_ov005_020e8a94(void* arg0);
static void func_ov005_020e8ae8(void* arg0);
static s32  BtlPlayer02_Init(TaskPool* pool, Task* task, void* args);
static s32  BtlPlayer02_Update(TaskPool* pool, Task* task, void* args);
static s32  BtlPlayer02_Render(TaskPool* pool, Task* task, void* args);
static s32  BtlPlayer02_Destroy(TaskPool* pool, Task* task, void* args);
static s32  BtlPlayer02_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

/// Per battle difficulty: the percentages func_ov005_020e7360 rolls against.
static const s16 data_ov005_020f00d0[4][10] = {
    {0,   0,   0,   0,   0, 100, 100, 100, 100, 100},
    {0,  10,  20,  30,  40,  60,  70,  80,  90, 100},
    {0,  90,  80,  70,  60,  40,  30,  20,  10, 100},
    {0, 100, 100, 100, 100,   0,   0,   0,   0, 100},
};

const TaskHandle Tsk_BtlPlayer02 = {"Tsk_BtlPlayer02", BtlPlayer02_RunTask, sizeof(BtlPlayer02)};

static const BattleSpriteAnim data_ov005_020f013c[32] = {
    { 1,  3,  2,  1},
    { 1,  3,  2,  2},
    { 1,  3,  2,  0},
    { 1,  3,  2,  3},
    { 1,  3,  2,  4},
    { 4,  6,  5,  0},
    { 4,  6,  5,  1},
    { 4,  6,  5,  2},
    { 4,  6,  5,  3},
    { 4,  6,  5,  4},
    { 4,  6,  5,  5},
    { 4,  6,  5,  6},
    { 4,  6,  5,  7},
    { 4,  6,  5,  8},
    { 4,  6,  5,  9},
    { 4,  6,  5, 10},
    { 4,  6,  5, 11},
    { 4,  6,  5, 12},
    { 4,  6,  5,  1},
    {13, 15, 14,  0},
    {16, 18, 17,  0},
    {19, 21, 20,  0},
    {22, 24, 23,  0},
    {25, 27, 26,  0},
    { 7,  9,  8,  0},
    { 7,  9,  8,  1},
    {10, 12, 11,  0},
    {10, 12, 11,  1},
    {10, 12, 11,  2},
    {10, 12, 11,  3},
    {10, 12, 11,  4},
    {28, 30, 29,  0},
};

static inline void BtlPlayer02_SetStep(BtlPlayer02* player, void (*step)(void*)) {
    player->step  = step;
    player->phase = 0;
    player->timer = 0;
}

static s16 func_ov005_020e7360(u16 arg0) {
    if (RNG_Next(100) < data_ov005_020f00d0[gSaveData.battleDifficulty][arg0]) {
        return 2;
    }
    return 0;
}

static s32 func_ov005_020e73a4(u16 number, BtlNumberCardMgr* mgr) {
    BtlNumberCard* card = BtlList_GetHead(&mgr->list);

    while (card != NULL) {
        if ((card->flags & NUMBER_CARD_ANSWERED) && card->number == number) {
            return 1;
        }
        card = BtlList_GetNext(&card->node);
    }
    return 0;
}

BOOL BtlPlayer02_HasFusionBoost(void) {
    return Inventory_GetOwnedCount(ITEM_STICKER_FUSION_BOOST_JOSHUA) != 0;
}

// Nonmatching
void BtlPlayer02_DealCards(BtlNumberCardMgr* mgr, s32 redeal) {
    u16               shuffledNumbers[10];
    BtlNumberCardMgr* board = mgr;
    u16               equalityCardIndex;
    BtlNumberCard*    card;
    s32               cardIndex;

    equalityCardIndex = RNG_Next(5);
    BtlCmdDeck_Shuffle(shuffledNumbers, 10);
    cardIndex = 0;
    card      = BtlList_GetHead(&board->list);
    if (card != NULL) {
        do {
            card->number = shuffledNumbers[cardIndex];
            if (cardIndex == equalityCardIndex) {
                card->variant = 1;
            } else {
                card->variant = func_ov005_020e7360(card->number);
            }
            card->flags   = 0;
            card->visible = (redeal == 0);
            card->phase   = 0;
            card->timer   = 0;
            cardIndex += 1;
            card = BtlList_GetNext(&card->node);
        } while (card != NULL);
    }
    board->index = 0;
}

BtlNumberCard* BtlPlayer02_FindCard(BtlNumberCardMgr* state, s16 index) {
    BtlNumberCard* card = BtlList_GetHead(&state->list);
    while (card != NULL) {
        if (card->index == index) {
            return card;
        }
        card = BtlList_GetNext(&card->node);
    }
    return card;
}

s32 BtlPlayer02_BuildDeck(u16* deck, u32 capacity, BtlNumberCardMgr* mgr) {
    s32 hasNext;
    s32 insertIndex;
    s32 shiftIndex;
    u16 number;
    s32 cardCount = 0;
    u16 nextNumber;
    u16 shiftedNumber;

    number = 0;
    if (capacity) {
        do {
            if (func_ov005_020e73a4(number, mgr) == 0) {
                insertIndex = RNG_Next(cardCount + 1);
                shiftIndex  = cardCount;
                if (cardCount > insertIndex) {
                    do {
                        shiftedNumber    = deck[shiftIndex - 1];
                        deck[shiftIndex] = shiftedNumber;
                        shiftIndex -= 1;
                    } while (shiftIndex > insertIndex);
                }
                deck[insertIndex] = number;
                cardCount         = (s16)(cardCount + 1);
            }
            nextNumber = number + 1;
            hasNext    = capacity > nextNumber;
            number     = nextNumber;
        } while (hasNext);
    }
    return cardCount;
}

static void func_ov005_020e758c(BtlPlayer02* player) {
    s16 temp_r1;
    s16 temp_r2;

    temp_r2 = player->timer140;
    if (temp_r2 > 0) {
        player->timer140 = (temp_r2 - 1);
    }
    temp_r1 = player->timer142;
    if (temp_r1 > 0) {
        player->timer142 = (temp_r1 - 1);
    }
}

static void func_ov005_020e75b8(void* arg0, s32 arg1) {
    BtlPlayer02* player = arg0;
    u16          var_r1;

    switch (arg1) {
        case 0:
            var_r1 = 5;
            break;
        case 1:
            var_r1 = 6;
            break;
        case 2:
            var_r1 = 7;
            break;
        default:
            var_r1 = 6;
            break;
    }
    if (player->actor.hit.fromBehind == 1) {
        var_r1 += 3;
    }
    BtlSprite_SetAnimFromTable((&player->body), var_r1, 1);
    if (arg1) {
        return;
    }
    BtlSprite_Restart((&player->body));
}

static void func_ov005_020e7634(void* arg0, s32 arg1) {

    if (arg1) {
        switch (RNG_Next(2)) {
            case 0:
                BtlSe_PlayAtSubX(SEIDX_YOSHUA_BTL_DMG_L01, ((BtlPlayer02*)arg0)->actor.position.x);
                return;
            case 1:
                BtlSe_PlayAtSubX(SEIDX_YOSHUA_BTL_DMG_L02, ((BtlPlayer02*)arg0)->actor.position.x);
                return;
        }
    } else {
        if (((BtlPlayer02*)arg0)->timer142 > 0) {
            return;
        }
        switch (RNG_Next(3)) {
            case 0:
                BtlSe_PlayAtSubX(SEIDX_YOSHUA_BTL_DMG01, ((BtlPlayer02*)arg0)->actor.position.x);
                break;
            case 1:
                BtlSe_PlayAtSubX(SEIDX_YOSHUA_BTL_DMG02, ((BtlPlayer02*)arg0)->actor.position.x);
                break;
            case 2:
                BtlSe_PlayAtSubX(SEIDX_YOSHUA_BTL_DMG03, ((BtlPlayer02*)arg0)->actor.position.x);
                break;
        }
        ((BtlPlayer02*)arg0)->timer142 = BTL_PLAYER02_VOICE_COOLDOWN;
    }
}

static void func_ov005_020e7700(void* arg0, s32 arg1) {

    if (arg1) {
        switch (RNG_Next(9)) {
            case 0:
                BtlSe_PlayAtSubX(SEIDX_YOSHUA_BTL_FB01, ((BtlPlayer02*)arg0)->actor.position.x);
                return;
            case 1:
                BtlSe_PlayAtSubX(SEIDX_YOSHUA_BTL_FB02, ((BtlPlayer02*)arg0)->actor.position.x);
                return;
            case 2:
                BtlSe_PlayAtSubX(SEIDX_YOSHUA_BTL_FB03, ((BtlPlayer02*)arg0)->actor.position.x);
                return;
            case 3:
                BtlSe_PlayAtSubX(SEIDX_YOSHUA_BTL_FB04, ((BtlPlayer02*)arg0)->actor.position.x);
                return;
            case 4:
                BtlSe_PlayAtSubX(SEIDX_YOSHUA_BTL_FB05, ((BtlPlayer02*)arg0)->actor.position.x);
                return;
            case 5:
                BtlSe_PlayAtSubX(SEIDX_YOSHUA_BTL_FB06, ((BtlPlayer02*)arg0)->actor.position.x);
                return;
            case 6:
                BtlSe_PlayAtSubX(SEIDX_YOSHUA_BTL_FB07, ((BtlPlayer02*)arg0)->actor.position.x);
                return;
            case 7:
                BtlSe_PlayAtSubX(SEIDX_YOSHUA_BTL_FB08, ((BtlPlayer02*)arg0)->actor.position.x);
                return;
            case 8:
                BtlSe_PlayAtSubX(SEIDX_YOSHUA_BTL_FB09, ((BtlPlayer02*)arg0)->actor.position.x);
                return;
        }
    } else {
        if (((BtlPlayer02*)arg0)->timer140 > 0) {
            return;
        }
        switch (RNG_Next(8)) {
            default:
                break;
            case 0:
                BtlSe_PlayAtSubX(SEIDX_YOSHUA_BTL_ATC01, ((BtlPlayer02*)arg0)->actor.position.x);
                break;
            case 1:
                BtlSe_PlayAtSubX(SEIDX_YOSHUA_BTL_ATC02, ((BtlPlayer02*)arg0)->actor.position.x);
                break;
            case 2:
                BtlSe_PlayAtSubX(SEIDX_YOSHUA_BTL_ATC03, ((BtlPlayer02*)arg0)->actor.position.x);
                break;
            case 3:
                BtlSe_PlayAtSubX(SEIDX_YOSHUA_BTL_ATC04, ((BtlPlayer02*)arg0)->actor.position.x);
                break;
            case 4:
                BtlSe_PlayAtSubX(SEIDX_YOSHUA_BTL_ATC05, ((BtlPlayer02*)arg0)->actor.position.x);
                break;
            case 5:
                BtlSe_PlayAtSubX(SEIDX_YOSHUA_BTL_ATC06, ((BtlPlayer02*)arg0)->actor.position.x);
                break;
            case 6:
                BtlSe_PlayAtSubX(SEIDX_YOSHUA_BTL_ATC07, ((BtlPlayer02*)arg0)->actor.position.x);
                break;
            case 7:
                BtlSe_PlayAtSubX(SEIDX_YOSHUA_BTL_ATC08, ((BtlPlayer02*)arg0)->actor.position.x);
                break;
        }
        ((BtlPlayer02*)arg0)->timer140 = BTL_PLAYER02_VOICE_COOLDOWN;
    }
}

static void func_ov005_020e78dc(void* arg0, u32 arg1) {
    BtlPlayer02* player = arg0;

    switch (arg1) {
        case 7:
            if (Inventory_GetOwnedCount(ITEM_STICKER_LEVITATE) == 0) {
                return;
            }
            player->step  = func_ov005_020e8a94;
            player->phase = 0;
            player->timer = 0;
            return;
        case 6:
            if (Inventory_GetOwnedCount(ITEM_STICKER_SIDESTEP) == 0) {
                return;
            }
            if (player->timer144 > 0) {
                return;
            }
            BtlCmdQueue_SetPartnerReady(0);
            player->step  = func_ov005_020e8998;
            player->phase = 0;
            player->timer = 0;
            return;
        case 3:
            if (Inventory_GetOwnedCount(ITEM_STICKER_PHONE_CAMERA)) {
                player->step  = func_ov005_020e88b8;
                player->phase = 0;
                player->timer = 0;
                return;
            }
            player->step  = func_ov005_020e84dc;
            player->phase = 0;
            player->timer = 0;
            return;
        case 8:
            player->step  = func_ov005_020e84dc;
            player->phase = 0;
            player->timer = 0;
            return;
        case 1:
        case 4:
        case 5:
            player->step  = func_ov005_020e8584;
            player->phase = 0;
            player->timer = 0;
            return;
        case 2:
            player->step  = func_ov005_020e8630;
            player->phase = 0;
            player->timer = 0;
            return;
        default:
            return;
    }
}

static void func_ov005_020e7a40(BtlPlayer02* player, u32 action) {
    switch (action) {
        case 6:
            BtlPlayer02_SetStep(player, func_ov005_020e8ae8);
            break;
        case 3:
        case 8:
            BtlPlayer02_SetStep(player, func_ov005_020e84dc);
            break;
        case 1:
        case 4:
        case 5:
            BtlPlayer02_SetStep(player, func_ov005_020e8778);
            break;
        case 2:
            BtlPlayer02_SetStep(player, func_ov005_020e882c);
            break;
    }
}

static void func_ov005_020e7af0(void* arg0, s32 arg1) {
    s32 var_r4;

    if (((BtlPlayer02*)arg0)->action == 0) {
        var_r4 = BtlCmdQueue_Pop();
    }
    switch (BtlCmdQueue_TakeDirection()) {
        case 2:
            ((BtlPlayer02*)arg0)->actor.isFlipped = 1;
            break;
        case 1:
            ((BtlPlayer02*)arg0)->actor.isFlipped = 0;
            break;
    }
    if (arg1) {
        func_ov005_020e7a40(arg0, var_r4);
        return;
    }
    func_ov005_020e78dc(arg0, var_r4);
}

static void func_ov005_020e7b58(void* arg0) {
    BtlPlayer02* player = arg0;

    if (BtlStage_ToScreenX(1, player->actor.position.x) < 128) {
        player->actor.isFlipped = 1;
    } else {
        player->actor.isFlipped = 0;
    }
    if (gBattle->state == BATTLE_STATE_FIGHT) {
        player->step  = func_ov005_020e83c0;
        player->phase = 0;
        player->timer = 0;
    }
}

static void func_ov005_020e7bb8(void* arg0) {
    BtlPlayer02* player = arg0;
    s16          temp_r1_2;

    switch (player->phase) {
        case 0:
            if (player->timer == 0) {
                gBattle->cmdCancelRequest = 1;
                player->action            = 8;
                player->actor.flags       = (player->actor.flags | 2);
                func_ov005_020e75b8(player, 0);
                func_ov005_020e7634(player, 0);
                player->timer = (player->timer + 1);
            }
            if (SpriteMgr_IsAnimationFinished(&player->body.sprite) == 0) {
                return;
            }
            player->phase = (player->phase + 1);
            player->timer = 0;
            return;
        case 1:
            if (player->timer == 0) {
                func_ov005_020e75b8(player, 1);
                player->timer = player->actor.hit.stunTimer;
            }
            temp_r1_2 = player->timer;
            if (temp_r1_2 > 0) {
                player->timer = (temp_r1_2 - 1);
            }
            if (player->timer > 0) {
                return;
            }
            if (player->actor.periodicEffectMode == 4) {
                return;
            }
            player->phase = (player->phase + 1);
            player->timer = 0;
            return;
        case 2:
            if (player->timer == 0) {
                func_ov005_020e75b8(player, 2);
                player->timer = (player->timer + 1);
            }
            if (SpriteMgr_IsAnimationFinished(&player->body.sprite) == 0) {
                return;
            }
            player->actor.flags      = (player->actor.flags & ~2);
            player->actor.position.x = gBattle->stages[1].centerX;
            player->step             = func_ov005_020e83c0;
            player->phase            = 0;
            player->timer            = 0;
            return;
    }
}

static void func_ov005_020e7d48(void* arg0) {
    BtlPlayer02* player = arg0;
    s32          temp_r1;

    switch (player->phase) {
        case 0:
            if (player->timer == 0) {
                gBattle->cmdCancelRequest = 1;
                player->action            = 8;
                player->actor.flags       = (player->actor.flags | 0x4002);
                temp_r1                   = player->actor.hit.sourceX;
                if (player->actor.position.x > temp_r1) {
                    player->actor.isFlipped = 0;
                }
                if (player->actor.position.x < temp_r1) {
                    player->actor.isFlipped = 1;
                }
                BtlSprite_SetAnimFromTable((&player->body), 11, 1);
                BtlSprite_Restart((&player->body));
                func_ov005_020e7634(player, 1);
                player->timer = (player->timer + 1);
            }
            if (SpriteMgr_IsAnimationFinished(&player->body.sprite)) {
                BtlSprite_SetAnimFromTable((&player->body), 12, 0);
                player->phase = (player->phase + 1);
                player->timer = 0;
            }
            break;
        case 1:
            if ((InputStatus.buttonState.pressedButtons & 0xCF3) && (player->actor.flags & ACTOR_FLAG_NO_RECOVERY) == 0 &&
                Inventory_GetOwnedCount(ITEM_STICKER_SAFE_LANDING_JOSHUA))
            {
                player->actor.flags |= ACTOR_FLAG_INTANGIBLE;
                player->actor.flags &= ~(ACTOR_FLAG_STAGGERED | ACTOR_FLAG_LAUNCHED);
                player->step  = func_ov005_020e8078;
                player->phase = 0;
                player->timer = 0;
                return;
            }
            if ((player->timer == 0) && (player->actor.zVelocity >= 0)) {
                BtlSprite_SetAnimFromTable((&player->body), 13, 0);
                player->timer = (player->timer + 1);
            }
            if (player->actor.position.z >= 0) {
                player->phase = (player->phase + 1);
                player->timer = 0;
            }
            break;
        case 2:
            if (player->timer == 0) {
                BtlSprite_SetAnimFromTable((&player->body), 14, 1);
                player->actor.flags = ((player->actor.flags | 0x10) & 0xFFFFBFFD);
                player->timer       = (player->timer + 1);
            }
            if (SpriteMgr_IsAnimationFinished(&player->body.sprite)) {
                player->phase = (player->phase + 1);
                player->timer = 0;
            }
            break;
        case 3:
            if (player->timer == 0) {
                BtlSprite_SetAnimFromTable((&player->body), 15, 0);
                player->timer = 30;
            }
            player->timer = (player->timer - 1);
            if (player->timer <= 0) {
                player->phase = (player->phase + 1);
                player->timer = 0;
            }
            break;
        case 4:
            if (player->timer == 0) {
                BtlSprite_SetAnimFromTable((&player->body), 16, 1);
                BtlSe_PlayAtMainX(SEIDX_NEKU_BTL_KIZUKAI01, gBattle->player->position.x);
                player->timer = (player->timer + 1);
            }
            if (SpriteMgr_IsAnimationFinished(&player->body.sprite)) {
                player->step  = func_ov005_020e8078;
                player->phase = 0;
                player->timer = 0;
            }
            break;
    }
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
}

static void func_ov005_020e8078(void* arg0) {
    BtlPlayer02* player = arg0;
    s16          temp_r1_2;
    s32          temp_r2;

    switch (player->phase) {
        case 0:
            if (player->timer == 0) {
                temp_r2 = gBattle->stages[1].centerX;
                if (player->actor.position.x > temp_r2) {
                    player->actor.isFlipped = 0;
                }
                if (player->actor.position.x < temp_r2) {
                    player->actor.isFlipped = 1;
                }
                BtlSprite_SetAnimFromTable(&player->body, 17, 1);
                player->actor.flags &= 0xFFFFBFFD;
                BtlActor_SetJumpDuration(&player->actor, 16);
                player->timer = 16;
            }
            temp_r1_2 = player->timer;
            if (temp_r1_2 > 0) {
                func_02026590(&player->actor.position.x, gBattle->stages[1].centerX, temp_r1_2);
                func_02026590(&player->actor.position.y, gBattle->stages[1].centerY, player->timer);
                player->timer = (player->timer - 1);
            }
            if (player->timer <= 0) {
                player->phase = (player->phase + 1);
                player->timer = 0;
            }
            break;
        case 1:
            if (player->actor.position.z >= 0) {
                player->actor.flags &= ~0x10;
                player->step  = func_ov005_020e83c0;
                player->phase = 0;
                player->timer = 0;
            }
            break;
    }
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
}

static void func_ov005_020e81e8(void* arg0) {
    BtlPlayer02* player = arg0;

    switch (player->phase) {
        case 0: {
            if (player->timer == 0) {
                BtlSprite_SetAnimFromTable(&player->body, 18, 1);
                BtlSprite_Restart(&player->body);
            }
            player->timer = 0;
            player->phase++;
        } break;

        case 1: {
            if (SpriteMgr_IsAnimationFinished(&player->body.sprite)) {
                player->timer = 0;
                player->phase++;
            } else {
                player->timer++;
            }
        } break;

        case 2:
            break;
    }
}

static void func_ov005_020e8288(void* arg0) {
    BtlPlayer02* player = arg0;

    switch (player->phase) {
        case 0:
            gBattle->cmdCancelRequest = 1;
            player->action            = 8;
            player->actor.flags       = (player->actor.flags | 0x10);
            BtlSprite_SetPaletteMode((&player->body), 2);
            BtlSprite_SetAnimFromTable((&player->body), 31, 1);
            player->actor.zVelocity = -0x2000;
            player->phase           = (player->phase + 1);
            break;
        case 1:
            if (player->actor.zVelocity > 0) {
                player->actor.zVelocity = 0;
            }
            if (SpriteMgr_IsAnimationFinished(&player->body.sprite)) {
                BtlSprite_SetAnimFromTable((&player->body), 0, 0);
                BtlSprite_SetPaletteMode((&player->body), 0);
                player->phase = (player->phase + 1);
            }
            break;
        case 2:
            if ((gBattle->flags & BATTLE_FLAG_LEVEL_UP) == 0) {
                player->actor.flags = (player->actor.flags & ~0x10);
                player->step        = func_ov005_020e83c0;
                player->phase       = 0;
                player->timer       = 0;
            }
            break;
    }
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
}

static void func_ov005_020e83c0(void* arg0) {
    BtlPlayer02* player = arg0;
    s16          temp_r1;

    if (player->actor.position.x != gBattle->stages[1].centerX) {
        player->step  = func_ov005_020e8078;
        player->phase = 0;
        player->timer = 0;
        return;
    }
    BtlCmdQueue_SetPartnerJumping(0);
    temp_r1 = player->phase;
    if (temp_r1 == 0) {
        player->phase = (temp_r1 + 1);
    } else {
        BtlCmdQueue_SetPartnerReady(1);
    }
    switch (BtlPlayerUtil_UpdateIdlePose(&player->unk_13E, gBattle->partnerDamage, player->timer)) {
        case 1:
            BtlSprite_SetAnimFromTable((&player->body), 0, 0);
            break;
        case 2:
            BtlSprite_SetAnimFromTable((&player->body), 1, 0);
            break;
        case 3:
            BtlSprite_SetAnimFromTable((&player->body), 2, 0);
            break;
    }
    player->timer = (player->timer + 1);
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
    func_ov005_020e7af0(player, 0);
}

static void func_ov005_020e84dc(void* arg0) {
    BtlPlayer02* player = arg0;
    s16          temp_r1;

    if (BtlCmdQueue_IsPartnerJumping()) {
        player->actor.zVelocity = 0;
    }
    if (player->timer == 0) {
        player->action = 8;
        player->timer  = 20;
    }
    temp_r1 = player->timer;
    if (temp_r1 > 0) {
        player->timer = (temp_r1 - 1);
    }
    if (player->timer > 0) {
        return;
    }
    if (BtlCmdQueue_IsPartnerJumping()) {
        player->step  = func_ov005_020e86c4;
        player->phase = 0;
        player->timer = 0;
        return;
    }
    player->step  = func_ov005_020e83c0;
    player->phase = 0;
    player->timer = 0;
}

static void func_ov005_020e8584(void* arg0) {
    BtlPlayer02* player = arg0;

    switch (player->phase) {
        case 0:
            if (player->timer == 0) {
                BtlSprite_SetAnimFromTable((&player->body), 19, 1);
                BtlSprite_Restart((&player->body));
                player->action = 1;
                func_ov005_020e7700(player, 0);
                player->timer = 10;
            }
            player->timer = (player->timer - 1);
            if (player->timer > 0) {
                return;
            }
            player->phase = (player->phase + 1);
            player->timer = 0;
            return;
        case 1:
            func_ov005_020e7af0(player, 0);
            return;
    }
}

static void func_ov005_020e8630(void* arg0) {
    BtlPlayer02* player = arg0;
    if (player->timer == 0) {
        BtlSprite_SetAnimFromTable((&player->body), 20, 1);
        BtlSe_PlayAtSubX(SEIDX_SE_JOSHUA_SWISH, player->actor.position.x);
        player->action = 2;
        func_ov005_020e7700(player, 1);
        player->timer = 70;
    }
    player->timer = (player->timer - 1);
    if (player->timer > 0) {
        return;
    }
    player->step  = func_ov005_020e84dc;
    player->phase = 0;
    player->timer = 0;
}

static void func_ov005_020e86c4(void* arg0) {
    BtlPlayer02* player = arg0;

    BtlCmdQueue_SetPartnerJumping(1);
    BtlCmdQueue_SetPartnerReady(1);
    switch (BtlPlayerUtil_UpdateIdlePose(&player->unk_13E, gBattle->partnerDamage, player->timer)) {
        case 1:
            BtlSprite_SetAnimFromTable((&player->body), 3, 0);
            break;
        case 2:
            BtlSprite_SetAnimFromTable((&player->body), 4, 0);
            break;
    }
    player->timer           = (player->timer + 1);
    player->actor.zVelocity = 0;
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
    func_ov005_020e7af0(player, 1);
}

static void func_ov005_020e8778(void* arg0) {
    BtlPlayer02* player = arg0;

    switch (player->phase) {
        case 0:
            if (player->timer == 0) {
                BtlSprite_SetAnimFromTable((&player->body), 21, 1);
                BtlSprite_Restart((&player->body));
                player->action = 1;
                func_ov005_020e7700(player, 0);
                player->timer = 15;
            }
            player->timer = (player->timer - 1);
            if (player->timer <= 0) {
                player->phase = (player->phase + 1);
                player->timer = 0;
            }
            break;
        case 1:
            func_ov005_020e7af0(player, 1);
            break;
    }
    player->actor.zVelocity = 0;
}

static void func_ov005_020e882c(void* arg0) {
    BtlPlayer02* player = arg0;
    if (player->timer == 0) {
        BtlSprite_SetAnimFromTable((&player->body), 22, 1);
        player->action = 2;
        func_ov005_020e7700(player, 1);
        player->timer = 80;
    }
    player->timer = (player->timer - 1);
    if (player->timer <= 0) {
        player->step  = func_ov005_020e86c4;
        player->phase = 0;
        player->timer = 0;
    }
    player->actor.zVelocity = 0;
}

static void func_ov005_020e88b8(void* arg0) {
    BtlPlayer02* player = arg0;

    switch (player->phase) {
        case 0:
            if (player->timer == 0) {
                BtlCmdQueue_SetPartnerReady(0);
                BtlSprite_SetAnimFromTable((&player->body), 23, 1);
                BtlSe_PlayAtSubX(SEIDX_YOSHUA_BTL_COUNTER01, player->actor.position.x);
                player->timer = (player->timer + 1);
            }
            if (SpriteMgr_IsAnimationFinished(&player->body.sprite) == 0) {
                return;
            }
            player->action = 3;
            player->phase  = (player->phase + 1);
            player->timer  = 0;
            return;
        case 1:
            if (player->timer == 0) {
                player->timer = 30;
            }
            player->timer = (player->timer - 1);
            if (player->timer > 0) {
                return;
            }
            player->step  = func_ov005_020e83c0;
            player->phase = 0;
            player->timer = 0;
            return;
    }
}

static void func_ov005_020e8998(void* arg0) {
    BtlPlayer02* player = arg0;

    switch (player->phase) {
        case 0:
            if (player->timer == 0) {
                BtlSprite_SetAnimFromTable((&player->body), 24, 1);
                player->actor.flags = (player->actor.flags | 0x10);
                player->timer       = 30;
            }
            player->timer = (player->timer - 1);
            if (player->timer > 0) {
                return;
            }
            player->phase = (player->phase + 1);
            player->timer = 0;
            return;
        case 1:
            if (player->timer == 0) {
                BtlSprite_SetAnimFromTable((&player->body), 25, 1);
                player->timer = (player->timer + 1);
            }
            if (SpriteMgr_IsAnimationFinished(&player->body.sprite) == 0) {
                return;
            }
            player->actor.flags = (player->actor.flags & ~0x10);
            player->timer144    = 5;
            player->step        = func_ov005_020e83c0;
            player->phase       = 0;
            player->timer       = 0;
            return;
    }
}

static void func_ov005_020e8a94(void* arg0) {
    BtlPlayer02* player = arg0;
    BtlPlayerUtil_WarpCharacter(1, player->actor.position.x, player->actor.position.y, -0x34000);
    BtlSe_PlayAtSubX(SEIDX_SE_JOSHUA_TELEPORT_UP, player->actor.position.x);
    BtlCmdQueue_SetPartnerJumping(1);
    player->step  = func_ov005_020e86c4;
    player->phase = 0;
    player->timer = 0;
}

static void func_ov005_020e8ae8(void* arg0) {
    BtlPlayer02* player = arg0;
    BtlPlayerUtil_WarpCharacter(1, player->actor.position.x, player->actor.position.y, 0);
    BtlSe_PlayAtSubX(SEIDX_SE_JOSHUA_TELEPORT_DOWN, player->actor.position.x);
    BtlCmdQueue_SetPartnerJumping(0);
    player->step  = func_ov005_020e83c0;
    player->phase = 0;
    player->timer = 0;
}

static s32 BtlPlayer02_Init(TaskPool* pool, Task* task, void* args) {
    BtlPlayer02* player;

    player = (BtlPlayer02*)(task->data);
    MI_CpuSet(player, 0, sizeof(BtlPlayer02));
    BtlActor_Init(&player->actor, 0);
    gBattle->partner           = &player->actor;
    player->unk_13E            = 0;
    player->timer144           = 0;
    player->effectTimer        = 0;
    player->timer140           = 0;
    player->timer142           = 0;
    player->actor.isFlipped    = 0;
    player->actor.position.x   = gBattle->stages[1].centerX;
    player->actor.position.y   = gBattle->stages[1].centerY;
    player->actor.position.z   = 0;
    player->actor.radius       = 12;
    player->actor.height       = 48;
    player->actor.centerHeight = 24;
    player->actor.attack       = BtlMgr_GetAttack(1);
    player->actor.defense      = BtlMgr_GetDefense(1);
    if (BtlAbility_IsActiveForPartner(1)) {
        player->actor.attack += (s16)BtlAbility_GetPartnerValue(1);
    }
    if (BtlAbility_IsActiveForPartner(2)) {
        player->actor.defense += (s16)BtlAbility_GetPartnerValue(2);
    }
    player->actor.baseArgs.power = player->actor.attack;
    *&player->action             = 0;
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
    player->step  = func_ov005_020e7b58;
    player->phase = 0;
    player->timer = 0;
    BtlSprite_LoadFromTable(1, (&player->body), &Iden_BtlPly02, data_ov005_020f013c, 2, 0x2BU, 100);
    BtlHit_LoadSparkForActor(1, &player->effect, &player->actor);
    EasyTask_CreateTask(&gBattle->subPool, &Tsk_BtlArm_LockOn, NULL, 0, NULL, &player->action);
    return 1;
}

static s32 BtlPlayer02_Update(TaskPool* pool, Task* task, void* args) {
    BtlPlayer02* player;
    s16          temp_r1;
    s32          temp_r0_2;
    void (*temp_r1_2)(void*);

    player = (BtlPlayer02*)(task->data);
    switch (BtlActor_PopPendingCommand(&player->actor)) {
        default:
            break;
        case 1:
            if ((player->actor.flags & 0x20000) == 0 && BtlAbility_IsActiveForPartner(0x37)) {
                player->actor.zVelocity = -0x3800;
                player->step            = func_ov005_020e7d48;
                player->phase           = 0;
                player->timer           = 0;
            } else {
                player->step  = func_ov005_020e7bb8;
                player->phase = 0;
                player->timer = 0;
            }
            break;
        case 2:
            temp_r0_2 = player->actor.flags;
            if ((temp_r0_2 & 0x20000) == 0 && (temp_r0_2 & 0x4000) == 0 && BtlAbility_IsActiveForPartner(0x36)) {
                player->actor.zVelocity = 0;
                player->step            = func_ov005_020e7bb8;
                player->phase           = 0;
                player->timer           = 0;
            } else {
                player->step  = func_ov005_020e7d48;
                player->phase = 0;
                player->timer = 0;
            }
            break;
        case 3:
            player->step  = func_ov005_020e81e8;
            player->phase = 0;
            player->timer = 0;
            break;
        case 8:
            player->step  = func_ov005_020e8288;
            player->phase = 0;
            player->timer = 0;
            break;
    }
    temp_r1 = player->timer144;
    if (temp_r1 > 0) {
        player->timer144 = (temp_r1 - 1);
    }
    temp_r1_2 = player->step;
    if (temp_r1_2 != NULL) {
        temp_r1_2(player);
    }
    BtlActor_UpdateEffects(1, &player->actor);
    BtlActor_UpdatePhysics(&player->actor);
    BtlPlayerUtil_UpdateRegen(1, &player->effectTimer);
    BtlPlayerUtil_UpdateAuraInvincibility(1);
    BtlSprite_Update((&player->body));
    BtlSprite_Update(&player->effect);
    func_ov005_020e758c(player);
    return 1;
}

static s32 BtlPlayer02_Render(TaskPool* pool, Task* task, void* args) {
    BtlPlayer02* player;

    player = (BtlPlayer02*)(task->data);
    BtlActor_Render(&player->actor, &player->body);
    BtlHit_DrawSparkOnActor(&player->effect, &player->actor);
    return 1;
}

static s32 BtlPlayer02_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlPlayer02* player = task->data;

    BtlSprite_Release(&player->body);
    BtlSprite_Release(&player->effect);
    return 1;
}

static s32 BtlPlayer02_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlPlayer02_Init,
        .update     = BtlPlayer02_Update,
        .render     = BtlPlayer02_Render,
        .cleanup    = BtlPlayer02_Destroy,
    };
    if (BtlMgr_IsStageFrozen(stage)) {
        return 1;
    }
    return stages.iter[stage](pool, task, args);
}
