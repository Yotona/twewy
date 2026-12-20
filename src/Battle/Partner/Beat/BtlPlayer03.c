#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlPlayerUtil.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Partner/Beat.h"
#include "Battle/Partner/BeatCard.h"
#include "Battle/Psych/BtlAbility.h"
#include "Battle/Tasks/BtlEff.h"
#include "Engine/EasyTask.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/IO/Input.h"
#include "Engine/Math/Random.h"
#include "Engine/Resources/TexVram.h"
#include "Save/Savefile.h"
#include <nitro/mi/cpumem.h>

// Beat uses different animation and movement durations in the two releases.
#ifdef REGION_JP
    #define BEAT_TIMING(usa, jp) (jp)
#else
    #define BEAT_TIMING(usa, jp) (usa)
#endif

typedef enum {
    BTL_PLAYER03_FLAG_FINISHER = (1 << 1),  // the queued attack is the dash finisher
    BTL_PLAYER03_FLAG_ALT_ANIM = (1 << 15), // uses the alternate animation set (encounters 10-12)
} BtlPlayer03Flags;

/// Per-frame player state of the third playable character.
typedef struct BtlPlayer03 {
    /* 0x000 */ BattleActor       actor;
    /* 0x07C */ BattleSprite      sprite;    // body sprite
    /* 0x0DC */ BattleSprite      hitEffect; // attack-hit effect sprite
    /* 0x13C */ u16               flags;     // BtlPlayer03Flags
    /* 0x13E */ s16               unk_13E;
    /* 0x140 */ BattleEnemyActor* target;    // enemy selected for the next attack
    /* 0x144 */ s32               approachX;
    /* 0x148 */ s32               approachY;
    /* 0x14C */ s32               approachZ;
    /* 0x150 */ s16               comboCount;
    /* 0x152 */ s16               unk_152;
    /* 0x154 */ s32               airborne;
    /* 0x158 */ u16               gaugeState;
    /* 0x15A */ s16               attackVoiceCooldown;
    /* 0x15C */ s16               hurtVoiceCooldown;
    /* 0x15E */ s16               blockCooldown;
    /* 0x160 */ s16               gaugeTimer;
    /* 0x164 */ void (*action)(struct BtlPlayer03* player);
    /* 0x168 */ s16 actionStep;
    /* 0x16A */ s16 actionTimer;
} BtlPlayer03; // Size: 0x16C

static s32 BtlPlayer03_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static void BtlPlayer03_WaitForStart(BtlPlayer03* player);
static void BtlPlayer03_Hurt(BtlPlayer03* player);
static void BtlPlayer03_KnockedDown(BtlPlayer03* player);
static void BtlPlayer03_Recover(BtlPlayer03* player);
static void BtlPlayer03_Guard(BtlPlayer03* player);
static void BtlPlayer03_Defeated(BtlPlayer03* player);
static void BtlPlayer03_LevelUp(BtlPlayer03* player);
static void BtlPlayer03_Idle(BtlPlayer03* player);
static void BtlPlayer03_Approach(BtlPlayer03* player);
static void BtlPlayer03_ReturnToCenter(BtlPlayer03* player);
static void BtlPlayer03_Combo(BtlPlayer03* player);
static void BtlPlayer03_Finisher(BtlPlayer03* player);
static void BtlPlayer03_AirAttack(BtlPlayer03* player);
static void BtlPlayer03_AirFinisher(BtlPlayer03* player);
static void BtlPlayer03_AirCancel(BtlPlayer03* player);
static void BtlPlayer03_Block(BtlPlayer03* player);
static void BtlPlayer03_Jump(BtlPlayer03* player);
static void BtlPlayer03_Hover(BtlPlayer03* player);
static void BtlPlayer03_Land(BtlPlayer03* player);

const TaskHandle Tsk_BtlPlayer03 = {"Tsk_BtlPlayer03", BtlPlayer03_RunTask, sizeof(BtlPlayer03)};

/// Default animation table.
static const BattleSpriteAnim BtlPlayer03_Anim[39] = {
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
    {13, 15, 14,  2},
    {13, 15, 14,  1},
    {13, 15, 14,  3},
    {16, 18, 17,  1},
    {19, 21, 20,  0},
    {19, 21, 20,  1},
    {19, 21, 20,  2},
    {19, 21, 20,  3},
    {22, 24, 23,  0},
    {22, 24, 23,  1},
    {22, 24, 23,  2},
    { 7,  9,  8,  0},
    {10, 12, 11,  0},
    {10, 12, 11,  1},
    {10, 12, 11,  2},
    {10, 12, 11,  3},
    {10, 12, 11,  4},
    {25, 27, 26,  0},
    {25, 27, 26,  1},
    {25, 27, 26,  3},
    {28, 30, 29,  0},
};

/// Alternate animation table, used with BTL_PLAYER03_FLAG_ALT_ANIM.
static const BattleSpriteAnim BtlPlayer03_AnimAlt[39] = {
    { 1,  3,  2,  2},
    { 1,  3,  2,  5},
    { 1,  3,  2,  2},
    { 4,  6,  5, 14},
    { 4,  6,  5, 15},
    { 4,  6,  5, 16},
    { 4,  6,  5, 17},
    { 4,  6,  5, 18},
    { 4,  6,  5, 19},
    { 4,  6,  5,  6},
    { 4,  6,  5,  7},
    { 4,  6,  5,  8},
    { 4,  6,  5,  9},
    { 4,  6,  5, 10},
    { 4,  6,  5, 11},
    { 4,  6,  5, 12},
    { 4,  6,  5,  1},
    {13, 15, 14,  0},
    {13, 15, 14,  2},
    {13, 15, 14,  1},
    {13, 15, 14,  3},
    {16, 18, 17,  1},
    {19, 21, 20,  0},
    {19, 21, 20,  1},
    {19, 21, 20,  2},
    {19, 21, 20,  3},
    {22, 24, 23,  0},
    {22, 24, 23,  1},
    {22, 24, 23,  2},
    { 7,  9,  8,  0},
    {10, 12, 11,  0},
    {10, 12, 11,  1},
    {10, 12, 11,  2},
    {10, 12, 11,  3},
    {10, 12, 11,  4},
    {25, 27, 26,  0},
    {25, 27, 26,  1},
    {25, 27, 26,  3},
    {28, 30, 29,  0},
};

/// Sprite animation of card `anim`: each card has a plain and a flipped animation.
static u16 BtlPlayer03_CardAnim(u32 anim, s32 flipped) {
    u16 index = anim * 2;

    if (flipped) {
        index++;
    }
    return index;
}

/// Switches the card sprite to `anim`, then steps, positions and draws it.
static void BtlPlayer03_DrawCardSprite(BattleSprite* sprite, u16 anim, s32 posX, s32 posY) {
    BtlSprite_SetAnim(sprite, anim, 0);
    BtlSprite_Update(sprite);
    BtlSprite_SetPosition(sprite, posX, posY);
    BtlSprite_Render(sprite);
}

/// Draws a deck card: one sprite while the partner is airborne, otherwise the card's two halves
/// `spacing` pixels apart. Card 16 is the combo card.
void BtlPlayer03_DrawCard(BattleSprite* sprite, s32 anim, s32 flipped, s32 posX, s32 posY, s16 spacing) {
    if (anim == 16) {
        BtlPlayer03_DrawCardSprite(sprite, BtlPlayer03_CardAnim(4, flipped), posX, posY);
        return;
    }
    if (BtlCmdQueue_IsPartnerJumping()) {
        BtlPlayer03_DrawCardSprite(sprite, BtlPlayer03_CardAnim(anim, flipped), posX, posY);
        return;
    }
    BtlPlayer03_DrawCardSprite(sprite, BtlPlayer03_CardAnim((u16)((u32)anim >> 2), flipped), posX, posY);
    posX = (s16)(posX + spacing);
    BtlPlayer03_DrawCardSprite(sprite, BtlPlayer03_CardAnim((u16)(anim % 4), flipped), posX, posY);
}

/// TRUE when the Fusion Boost sticker is equipped.
BOOL BtlPlayer03_HasFusionBoost(void) {
    return Inventory_GetOwnedCount(ITEM_STICKER_FUSION_BOOST_BEAT) != 0;
}

/// Rolls how many more cards are drawn before the combo card.
void BtlPlayer03_ResetComboDelay(BeatCardManager* cards, s32 redeal) {
    cards->comboDelay = RNG_Next(3);
}

/// Finds the suit entry with id `suitId` in the player's attack list.
BeatCard* BtlPlayer03_FindCard(BattleList* list, s32 suitId) {
    BeatCard* suit = BtlList_GetHead(list);

    while (suit != NULL) {
        if (suit->order == suitId) {
            return suit;
        }
        suit = BtlList_GetNext(&suit->node);
    }
    return suit;
}

/// TRUE when at least five cards are out and the combo delay just ran out.
static BOOL BtlPlayer03_IsComboReady(BeatCardManager* cards) {
    if (cards->count < 5) {
        return FALSE;
    }
    if (cards->comboDelay < 0) {
        return FALSE;
    }
    cards->comboDelay--;
    if (cards->comboDelay < 0) {
        return TRUE;
    }
    return FALSE;
}

/// Draws the next card of the command deck: the combo card when it is due, otherwise a suit
/// card, which gets one of four random ranks while the partner is on the ground.
u16 BtlPlayer03_DrawNextCard(BeatCardManager* cards) {
    BattleCmdDeck* queue = gBattle->cmdDeck;
    u16            anim;

    if (BtlPlayer03_IsComboReady(cards)) {
        return 16;
    }
    if (queue->remaining == 0) {
        BtlCmdDeck_Refill();
    }
    queue->remaining--;
    anim                           = queue->cards[queue->remaining];
    queue->cards[queue->remaining] = 0xFFFF;
    if (BtlCmdQueue_IsPartnerJumping() == 0) {
        anim = RNG_Next(4) + anim * 4;
    }
    return anim;
}

/// Installs the per-frame action callback and restarts its step/timer.
static void BtlPlayer03_SetAction(BtlPlayer03* player, void (*action)(BtlPlayer03*)) {
    player->action      = action;
    player->actionStep  = 0;
    player->actionTimer = 0;
}

/// Sets up the body and hit-effect sprites of the player.
static void BtlPlayer03_LoadSprites(BtlPlayer03* player) {
    switch (gBattle->encounterId) {
        case 10:
        case 11:
        case 12:
            player->flags |= BTL_PLAYER03_FLAG_ALT_ANIM;
            break;
    }
    BtlSprite_LoadFromTable(DISPLAY_SUB, &player->sprite, &Iden_BtlPly03,
                            (player->flags & BTL_PLAYER03_FLAG_ALT_ANIM) ? BtlPlayer03_AnimAlt : BtlPlayer03_Anim, 2, 31, 100);
    BtlSprite_SetAnimFromTable(&player->sprite, 2, 0);
    BtlHit_LoadSparkForActor(DISPLAY_SUB, &player->hitEffect, &player->actor);
}

static void BtlPlayer03_TickVoiceCooldowns(BtlPlayer03* player) {
    if (player->attackVoiceCooldown > 0) {
        player->attackVoiceCooldown--;
    }
    if (player->hurtVoiceCooldown > 0) {
        player->hurtVoiceCooldown--;
    }
}

static void BtlPlayer03_SetHurtAnim(BtlPlayer03* player, s32 step) {
    u16 anim;

    switch (step) {
        case 0:
            anim = 3;
            break;
        case 1:
            anim = 4;
            break;
        case 2:
            anim = 5;
            break;
        default:
            anim = 4;
            break;
    }
    if (player->actor.hit.fromBehind == 1) {
        anim += 3;
    }
    BtlSprite_SetAnimFromTable(&player->sprite, anim, 1);
    if (step) {
        return;
    }
    BtlSprite_Restart(&player->sprite);
}

/// Plays one of the short "landing/combo" voice clips.
static void BtlPlayer03_PlayHurtVoice(BtlPlayer03* player, s32 heavy) {
    if (heavy) {
        switch (RNG_Next(2)) {
            case 0:
                BtlSe_PlayAtSubX(SEIDX_BIITO_BTL_DMG_L01, player->actor.position.x);
                return;
            case 1:
                BtlSe_PlayAtSubX(SEIDX_BIITO_BTL_DMG_L02, player->actor.position.x);
                return;
        }
    } else {
        if (player->hurtVoiceCooldown > 0) {
            return;
        }
        switch (RNG_Next(3)) {
            case 0:
                BtlSe_PlayAtSubX(SEIDX_BIITO_BTL_DMG01, player->actor.position.x);
                break;
            case 1:
                BtlSe_PlayAtSubX(SEIDX_BIITO_BTL_DMG02, player->actor.position.x);
                break;
            case 2:
                BtlSe_PlayAtSubX(SEIDX_BIITO_BTL_DMG03, player->actor.position.x);
                break;
        }
        player->hurtVoiceCooldown = BEAT_TIMING(45, 30);
    }
}

/// Plays one of the longer attack voice clips.
static void BtlPlayer03_PlayAttackVoice(BtlPlayer03* player, s32 finisher) {
    if (finisher) {
        switch (RNG_Next(9)) {
            case 0:
                BtlSe_PlayAtSubX(SEIDX_BIITO_BTL_FB01, player->actor.position.x);
                return;
            case 1:
                BtlSe_PlayAtSubX(SEIDX_BIITO_BTL_FB02, player->actor.position.x);
                return;
            case 2:
                BtlSe_PlayAtSubX(SEIDX_BIITO_BTL_FB03, player->actor.position.x);
                return;
            case 3:
                BtlSe_PlayAtSubX(SEIDX_BIITO_BTL_FB04, player->actor.position.x);
                return;
            case 4:
                BtlSe_PlayAtSubX(SEIDX_BIITO_BTL_FB05, player->actor.position.x);
                return;
            case 5:
                BtlSe_PlayAtSubX(SEIDX_BIITO_BTL_FB06, player->actor.position.x);
                return;
            case 6:
                BtlSe_PlayAtSubX(SEIDX_BIITO_BTL_FB07, player->actor.position.x);
                return;
            case 7:
                BtlSe_PlayAtSubX(SEIDX_BIITO_BTL_FB08, player->actor.position.x);
                return;
            case 8:
                BtlSe_PlayAtSubX(SEIDX_BIITO_BTL_FB09, player->actor.position.x);
                return;
        }
    } else if (player->attackVoiceCooldown <= 0) {
        switch (RNG_Next(8)) {
            case 0:
                BtlSe_PlayAtSubX(SEIDX_BIITO_BTL_ATC01, player->actor.position.x);
                break;
            case 1:
                BtlSe_PlayAtSubX(SEIDX_BIITO_BTL_ATC02, player->actor.position.x);
                break;
            case 2:
                BtlSe_PlayAtSubX(SEIDX_BIITO_BTL_ATC03, player->actor.position.x);
                break;
            case 3:
                BtlSe_PlayAtSubX(SEIDX_BIITO_BTL_ATC04, player->actor.position.x);
                break;
            case 4:
                BtlSe_PlayAtSubX(SEIDX_BIITO_BTL_ATC05, player->actor.position.x);
                break;
            case 5:
                BtlSe_PlayAtSubX(SEIDX_BIITO_BTL_ATC06, player->actor.position.x);
                break;
            case 6:
                BtlSe_PlayAtSubX(SEIDX_BIITO_BTL_ATC07, player->actor.position.x);
                break;
            case 7:
                BtlSe_PlayAtSubX(SEIDX_BIITO_BTL_ATC08, player->actor.position.x);
                break;
        }
        player->attackVoiceCooldown = BEAT_TIMING(45, 30);
    }
}

/// Spawns the suit actor the player attacks with.
static s32 BtlPlayer03_PickTarget(BtlPlayer03* player) {
    BattleEnemyActor* target;
    s32               result;
    s32               facing;

    if (player->actor.isFlipped == 0) {
        facing = 1;
    } else {
        facing = 0;
    }

    result = 1;
    if (player->airborne) {
        target = BtlMgr_FindNearestTarget(player->actor.position.x, facing, result);
        if (target == NULL) {
            target = BtlMgr_FindFarthestTarget(player->actor.position.x, facing, 0);
        }
        if (target == NULL) {
            result = 0;
        }
    } else {
        target = BtlMgr_FindNearestTarget(player->actor.position.x, facing, 0);
        if (target == NULL) {
            target = BtlMgr_FindNearestTarget(player->actor.position.x, facing, result);
            result = 0;
        }
    }
    player->target        = target;
    gBattle->lockOnTarget = target;
    if (player->target == NULL) {
        player->actor.flags |= 0x10000;
        gBattle->cmdCancelRequest = 1;
    }
    return result;
}

/// Places the player at `distance`/`height` in front of the partner it attacks.
static void BtlPlayer03_SetApproachPoint(BtlPlayer03* player, s32 distance, s32 height) {
    s32 offset;

#ifndef REGION_JP
    if (player->target->actor.flags & ACTOR_FLAG_INTANGIBLE) {
        return;
    }
#endif
    offset = player->target->actor.radius + 16 + distance;
    if (player->actor.isFlipped == 0) {
        player->approachX = player->target->actor.position.x + I2F(offset);
    } else {
        player->approachX = player->target->actor.position.x - I2F(offset);
    }
    player->approachY = player->target->actor.position.y;
    player->approachZ = player->target->actor.position.z - I2F(player->target->actor.centerHeight + height);
}

/// Applies a hit of attack `attackId` from the partner to the current target.
static s32 BtlPlayer03_HitTarget(BtlPlayer03* player, u16 attackId) {
    s32 result = 0;
    s32 facing;

    if (player->actor.isFlipped == 0) {
        facing = 1;
    } else {
        facing = 0;
    }
    if (BtlMgr_IsTargetOnSide(player->target, facing)) {
        result = BtlHit_AttackActor(BtlHit_GetAttackInfo(attackId), &player->actor.baseArgs, &player->target->actor,
                                    player->actor.position.x);
    }
    if (result == 1) {
        return 1;
    }
    return 0;
}

/// Same as the un-scaled variant, but scales the hit by the equipped item level.
static s32 BtlPlayer03_HitTargetWithStatus(BtlPlayer03* player, u16 attackId) {
    s32              result = 0;
    s32              facing;
    BattleAttackInfo hit;

    if (player->actor.isFlipped == 0) {
        facing = 1;
    } else {
        facing = 0;
    }
    if (BtlMgr_IsTargetOnSide(player->target, facing)) {
        hit = *BtlHit_GetAttackInfo(attackId);
        if (BtlAbility_IsActive(33)) {
            hit.flags.bits.statusEffect = BtlAbility_GetValue(33);
        }
        result = BtlHit_AttackActor(&hit, &player->actor.baseArgs, &player->target->actor, player->actor.position.x);
    }
    if (result == 1) {
        return 1;
    }
    return 0;
}

/// Spawns the player's dash/impact effect `distance` behind and `height` above it.
static void BtlPlayer03_SpawnSplash(BtlPlayer03* player, s32 distance, s32 height) {
    s32 x;

    if (player->actor.isFlipped == 0) {
        x = player->actor.position.x - I2F(distance);
    } else {
        x = player->actor.position.x + I2F(distance);
    }
    BtlEff_Splash_Spawn(DISPLAY_SUB, x, player->actor.position.y, player->actor.position.z + I2F(height), 16, 0);
}

/// Picks the main-screen action for a pending command.
static void BtlPlayer03_StartMainCommand(BtlPlayer03* player, u32 command) {
    switch (command) {
        case 7:
            BtlPlayer03_SetAction(player, BtlPlayer03_Jump);
            return;
        case 6:
            if (player->flags & BTL_PLAYER03_FLAG_ALT_ANIM) {
                return;
            }
            if (Inventory_GetOwnedCount(ITEM_STICKER_BLOCK_BEAT) == 0) {
                return;
            }
            if (player->blockCooldown > 0) {
                return;
            }
            BtlCmdQueue_SetPartnerReady(0);
            BtlPlayer03_SetAction(player, BtlPlayer03_Block);
            return;
        case 3:
            if (Inventory_GetOwnedCount(ITEM_STICKER_AIR_CANCEL)) {
                BtlPlayer03_SetAction(player, BtlPlayer03_AirCancel);
                return;
            }
            BtlPlayer03_SetAction(player, BtlPlayer03_ReturnToCenter);
            return;
        case 8:
            BtlPlayer03_SetAction(player, BtlPlayer03_ReturnToCenter);
            return;
        case 1:
        case 4:
        case 5:
            player->flags &= ~BTL_PLAYER03_FLAG_FINISHER;
            if (player->comboCount == 0) {
                BtlPlayer03_SetAction(player, BtlPlayer03_Approach);
                return;
            }
            BtlPlayer03_SetAction(player, BtlPlayer03_Combo);
            return;
        case 2:
            player->flags |= BTL_PLAYER03_FLAG_FINISHER;
            BtlPlayer03_SetAction(player, BtlPlayer03_Approach);
            return;
    }
}

/// Picks the sub-screen action for a pending command.
static void BtlPlayer03_StartSubCommand(BtlPlayer03* player, u32 command) {
    switch (command) {
        case 8:
            BtlPlayer03_SetAction(player, BtlPlayer03_ReturnToCenter);
            return;
        case 3:
            BtlPlayer03_SetAction(player, BtlPlayer03_Land);
            return;
        case 1:
        case 4:
        case 5:
            BtlPlayer03_SetAction(player, BtlPlayer03_AirAttack);
            return;
        case 2:
            BtlPlayer03_SetAction(player, BtlPlayer03_AirFinisher);
            return;
    }
}

/// Reacts to a new command becoming active.
static void BtlPlayer03_HandleCommand(BtlPlayer03* player, s32 airborne, s32 resetCombo) {
    s32 cmd = BtlCmdQueue_Pop();

    switch (BtlCmdQueue_TakeDirection()) {
        case 2:
            player->actor.isFlipped = 1;
            break;
        case 1:
            player->actor.isFlipped = 0;
            break;
    }
    if (cmd) {
        player->airborne = airborne;
        if (resetCombo) {
            player->comboCount = 0;
        }
    }
    if (airborne) {
        BtlPlayer03_StartSubCommand(player, cmd);
        return;
    }
    BtlPlayer03_StartMainCommand(player, cmd);
}

/// Idle action: keeps the player facing the middle of its screen.
static void BtlPlayer03_WaitForStart(BtlPlayer03* player) {
    if (BtlStage_ToScreenX(1, player->actor.position.x) < 128) {
        player->actor.isFlipped = 1;
    } else {
        player->actor.isFlipped = 0;
    }
    if (gBattle->state != 2) {
        return;
    }
    BtlPlayer03_SetAction(player, BtlPlayer03_Idle);
}

static void BtlPlayer03_Hurt(BtlPlayer03* player) {
    switch (player->actionStep) {
        case 0:
            if (player->actionTimer == 0) {
                gBattle->cmdCancelRequest = 1;
                player->actor.flags |= ACTOR_FLAG_STAGGERED;
                BtlPlayer03_SetHurtAnim(player, 0);
                BtlPlayer03_PlayHurtVoice(player, 0);
                player->actor.zGravity = 0x800;
                player->actionTimer++;
            }
            if (SpriteMgr_IsAnimationFinished(&player->sprite.sprite) == 0) {
                return;
            }
            player->actionStep++;
            player->actionTimer = 0;
            return;
        case 1:
            if (player->actionTimer == 0) {
                BtlPlayer03_SetHurtAnim(player, 1);
                player->actionTimer = player->actor.hit.stunTimer;
            }
            if (player->actionTimer > 0) {
                player->actionTimer--;
            }
            if (player->actionTimer > 0) {
                return;
            }
            if (player->actor.periodicEffectMode == 4) {
                return;
            }
            player->actionStep++;
            player->actionTimer = 0;
            return;
        case 2:
            if (player->actionTimer == 0) {
                BtlPlayer03_SetHurtAnim(player, 2);
                player->actionTimer++;
            }
            if (SpriteMgr_IsAnimationFinished(&player->sprite.sprite) == 0) {
                return;
            }
            player->actor.flags &= ~ACTOR_FLAG_STAGGERED;
            player->actor.position.x = gBattle->stages[1].centerX;
            BtlPlayer03_SetAction(player, BtlPlayer03_Idle);
            return;
    }
}

/// Knockdown: launched into the air, with a quick recovery when Safe Landing is equipped.
static void BtlPlayer03_KnockedDown(BtlPlayer03* player) {
    switch (player->actionStep) {
        case 0: {
            s32 midX;

            if (player->actionTimer == 0) {
                gBattle->cmdCancelRequest = 1;
                player->actor.flags |= ACTOR_FLAG_STAGGERED | ACTOR_FLAG_LAUNCHED;
                midX = player->actor.hit.sourceX;
                if (player->actor.position.x > midX) {
                    player->actor.isFlipped = 0;
                }
                if (player->actor.position.x < midX) {
                    player->actor.isFlipped = 1;
                }
                BtlSprite_SetAnimFromTable(&player->sprite, 9, 1);
                BtlSprite_Restart(&player->sprite);
                BtlPlayer03_PlayHurtVoice(player, 1);
                player->actor.zGravity = 0x800;
                player->actionTimer++;
            }
            if (SpriteMgr_IsAnimationFinished(&player->sprite.sprite)) {
                BtlSprite_SetAnimFromTable(&player->sprite, 10, 0);
                player->actionStep++;
                player->actionTimer = 0;
            }
            break;
        }
        case 1:
            if ((InputStatus.buttonState.pressedButtons & 0xCF3) && (player->actor.flags & ACTOR_FLAG_NO_RECOVERY) == 0 &&
                Inventory_GetOwnedCount(ITEM_STICKER_SAFE_LANDING_BEAT))
            {
                player->actor.flags |= ACTOR_FLAG_INTANGIBLE;
                player->actor.flags &= ~(ACTOR_FLAG_STAGGERED | ACTOR_FLAG_LAUNCHED);
                BtlPlayer03_SetAction(player, BtlPlayer03_Recover);
                return;
            }
            if (player->actionTimer == 0 && player->actor.zVelocity >= 0) {
                BtlSprite_SetAnimFromTable(&player->sprite, 11, 0);
                player->actionTimer++;
            }
            if (player->actor.position.z >= 0) {
                player->actionStep++;
                player->actionTimer = 0;
            }
            break;
        case 2:
            if (player->actionTimer == 0) {
                BtlSprite_SetAnimFromTable(&player->sprite, 12, 1);
                player->actor.flags |= ACTOR_FLAG_INTANGIBLE;
                player->actor.flags &= ~(ACTOR_FLAG_STAGGERED | ACTOR_FLAG_LAUNCHED);
                player->actionTimer++;
            }
            if (SpriteMgr_IsAnimationFinished(&player->sprite.sprite)) {
                player->actionStep++;
                player->actionTimer = 0;
            }
            break;
        case 3:
            if (player->actionTimer == 0) {
                BtlSprite_SetAnimFromTable(&player->sprite, 13, 0);
                player->actionTimer = 30;
            }
            player->actionTimer--;
            if (player->actionTimer <= 0) {
                player->actionStep++;
                player->actionTimer = 0;
            }
            break;
        case 4:
            if (player->actionTimer == 0) {
                BtlSprite_SetAnimFromTable(&player->sprite, 14, 1);
                BtlSe_PlayAtMainX(SEIDX_NEKU_BTL_KIZUKAI01, gBattle->player->position.x);
                player->actionTimer++;
            }
            if (SpriteMgr_IsAnimationFinished(&player->sprite.sprite)) {
                BtlPlayer03_SetAction(player, BtlPlayer03_Recover);
            }
            break;
    }
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
}

static void BtlPlayer03_Recover(BtlPlayer03* player) {
    switch (player->actionStep) {
        case 0:
            if (player->actionTimer == 0) {
                s32 midX;

                player->actor.zGravity = 0x800;
                midX                   = gBattle->stages[1].centerX;
                if (player->actor.position.x > midX) {
                    player->actor.isFlipped = 0;
                }
                if (player->actor.position.x < midX) {
                    player->actor.isFlipped = 1;
                }
                BtlSprite_SetAnimFromTable(&player->sprite, 15, 1);
                player->actor.flags &= ~(ACTOR_FLAG_LAUNCHED | ACTOR_FLAG_STAGGERED);
                BtlActor_SetJumpDuration(&player->actor, 16);
                player->actionTimer = 16;
            }
            if (player->actionTimer > 0) {
                func_02026590(&player->actor.position.x, gBattle->stages[1].centerX, (u16)player->actionTimer);
                func_02026590(&player->actor.position.y, gBattle->stages[1].centerY, (u16)player->actionTimer);
                player->actionTimer--;
            }
            if (player->actionTimer <= 0) {
                player->actionStep++;
                player->actionTimer = 0;
            }
            break;
        case 1:
            if (player->actor.position.z >= 0) {
                player->actor.flags &= ~ACTOR_FLAG_INTANGIBLE;
                BtlPlayer03_SetAction(player, BtlPlayer03_Idle);
            }
            break;
    }
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
}

static void BtlPlayer03_Guard(BtlPlayer03* player) {
    switch (player->actionStep) {
        case 0:
            BtlSe_PlayAtSubX(SEIDX_SE_PARTNER_GUARD, player->actor.position.x);
            BtlSprite_SetAnimFromTable(&player->sprite, 29, 1);
            BtlSprite_Restart(&player->sprite);
            player->actionStep++;
            return;
        case 1:
            if (player->actor.xVelocity == 0) {
                player->actionStep++;
            }
            return;
        case 2:
            if (player->actionTimer == 0) {
                player->actionTimer = 8;
            }
            if (player->actionTimer > 0) {
                func_02026590(&player->actor.position.x, gBattle->stages[1].centerX, (u16)player->actionTimer);
                player->actionTimer--;
            }
            if (player->actionTimer > 0) {
                return;
            }
            player->actionStep++;
            player->actionTimer = 0;
            return;
        case 3:
            if (SpriteMgr_IsAnimationFinished(&player->sprite.sprite) == 0) {
                return;
            }
            player->actor.position.x = gBattle->stages[1].centerX;
            player->actor.flags &= ~ACTOR_FLAG_GUARDING;
            BtlPlayer03_SetAction(player, BtlPlayer03_Idle);
            return;
    }
}

static void BtlPlayer03_Defeated(BtlPlayer03* player) {
    switch (player->actionStep) {
        case 0:
            if (player->actionTimer == 0) {
                BtlSprite_SetAnimFromTable(&player->sprite, 16, 1);
                BtlSprite_Restart(&player->sprite);
            }
            player->actionTimer = 0;
            player->actionStep++;
            return;
        case 1:
            if (SpriteMgr_IsAnimationFinished(&player->sprite.sprite)) {
                player->actionTimer = 0;
                player->actionStep++;
            } else {
                player->actionTimer++;
            }
            return;
        case 2:
            break;
    }
}

static void BtlPlayer03_LevelUp(BtlPlayer03* player) {
    switch (player->actionStep) {
        case 0:
            gBattle->cmdCancelRequest = 1;
            player->actor.flags |= ACTOR_FLAG_INTANGIBLE;
            BtlSprite_SetPaletteMode(&player->sprite, 2);
            BtlSprite_SetAnimFromTable(&player->sprite, 38, 1);
            player->actor.zVelocity = -I2F(2);
            player->actionStep++;
            break;
        case 1:
            if (player->actor.zVelocity > 0) {
                player->actor.zVelocity = 0;
            }
            if (SpriteMgr_IsAnimationFinished(&player->sprite.sprite)) {
                BtlSprite_SetAnimFromTable(&player->sprite, 0, 0);
                BtlSprite_SetPaletteMode(&player->sprite, 0);
                player->actionStep++;
            }
            break;
        case 2:
            if ((gBattle->flags & BATTLE_FLAG_LEVEL_UP) == 0) {
                player->actor.flags &= ~ACTOR_FLAG_INTANGIBLE;
                BtlPlayer03_SetAction(player, BtlPlayer03_Idle);
            }
            break;
    }
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
}

static void BtlPlayer03_Idle(BtlPlayer03* player) {
    if (player->actor.position.x != gBattle->stages[1].centerX) {
        BtlPlayer03_SetAction(player, BtlPlayer03_Recover);
        return;
    }
    BtlCmdQueue_SetPartnerJumping(0);
    if (player->actionStep == 0) {
        player->actionStep++;
    } else {
        BtlCmdQueue_SetPartnerReady(1);
    }
    switch (BtlPlayerUtil_UpdateIdlePose(&player->gaugeState, gBattle->partnerDamage, player->actionTimer)) {
        case 1:
            BtlSprite_SetAnimFromTable(&player->sprite, 0, 0);
            break;
        case 2:
            BtlSprite_SetAnimFromTable(&player->sprite, 1, 0);
            break;
        case 3:
            BtlSprite_SetAnimFromTable(&player->sprite, 2, 0);
            break;
    }
    player->actionTimer++;
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
    BtlPlayer03_HandleCommand(player, 0, 1);
}

static void BtlPlayer03_Approach(BtlPlayer03* player) {
    if (player->actionTimer == 0) {
        if (BtlPlayer03_PickTarget(player) == 0) {
            if (player->target == NULL) {
                BtlPlayer03_SetAction(player, BtlPlayer03_ReturnToCenter);
                return;
            }
            player->airborne = 1;
            if (player->flags & BTL_PLAYER03_FLAG_FINISHER) {
                BtlPlayer03_SetAction(player, BtlPlayer03_AirFinisher);
                return;
            }
            BtlPlayer03_SetAction(player, BtlPlayer03_AirAttack);
            return;
        }
        BtlSprite_SetAnimFromTable(&player->sprite, 17, 1);
        BtlSprite_Restart(&player->sprite);
        if (player->flags & BTL_PLAYER03_FLAG_FINISHER) {
            BtlPlayer03_SetApproachPoint(player, 90, 0);
            player->actionTimer = 16;
        } else {
            BtlPlayer03_SetApproachPoint(player, 16, 0);
            player->actionTimer = 10;
        }
    }
    if (player->actionTimer > 0) {
        func_020265d4(&player->actor.position.x, player->approachX, (u16)player->actionTimer);
        func_020265d4(&player->actor.position.y, player->approachY, (u16)player->actionTimer);
        player->actionTimer--;
    }
    if (player->actionTimer <= 0) {
        if (player->flags & BTL_PLAYER03_FLAG_FINISHER) {
            BtlPlayer03_SetAction(player, BtlPlayer03_Finisher);
        } else {
            BtlPlayer03_SetAction(player, BtlPlayer03_Combo);
        }
    }
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, 0);
}

static void BtlPlayer03_ReturnToCenter(BtlPlayer03* player) {
    if (player->actionTimer == 0) {
        player->actor.zGravity = 0x800;
        if (player->actor.position.x == gBattle->stages[1].centerX && player->actor.position.y == gBattle->stages[1].centerY) {
            if (player->actor.position.z >= 0) {
                BtlPlayer03_SetAction(player, BtlPlayer03_Idle);
                return;
            }
            BtlPlayer03_SetAction(player, BtlPlayer03_Land);
            return;
        }
        BtlSprite_SetAnimFromTable(&player->sprite, 18, 1);
        BtlSprite_Restart(&player->sprite);
        enum {
            RETURN_FRAMES = BEAT_TIMING(8, 15)
        };
        BtlActor_SetJumpDuration(&player->actor, RETURN_FRAMES);
        player->actionTimer = RETURN_FRAMES;
    }
    if (player->actionTimer > 0) {
        func_020265d4(&player->actor.position.x, gBattle->stages[1].centerX, (u16)player->actionTimer);
        func_020265d4(&player->actor.position.y, gBattle->stages[1].centerY, (u16)player->actionTimer);
        player->actionTimer--;
    }
    if (player->actionTimer <= 0) {
        if (player->actor.position.z >= 0) {
            BtlPlayer03_SetAction(player, BtlPlayer03_Idle);
        } else {
            BtlPlayer03_SetAction(player, BtlPlayer03_Land);
        }
    }
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, 0);
}

static void BtlPlayer03_Combo(BtlPlayer03* player) {
    switch (player->actionStep) {
        case 0: {
            s16 half = player->comboCount % 2;

            if (player->actionTimer == 0) {
                if (BtlPlayer03_PickTarget(player) == 0) {
                    if (player->target == NULL) {
                        BtlPlayer03_SetAction(player, BtlPlayer03_ReturnToCenter);
                        return;
                    }
                    player->airborne = 1;
                    if (player->flags & BTL_PLAYER03_FLAG_FINISHER) {
                        BtlPlayer03_SetAction(player, BtlPlayer03_AirFinisher);
                        return;
                    }
                    BtlPlayer03_SetAction(player, BtlPlayer03_AirAttack);
                    return;
                }
                BtlSprite_SetAnimFromTable(&player->sprite, (u16)(half + 19), 1);
                BtlSprite_Restart(&player->sprite);
                BtlEff_Board_CreateTask(0);
                BtlPlayer03_PlayAttackVoice(player, 0);
                player->comboCount++;
                player->actionTimer = 0;
                if (half == 0) {
                    BtlPlayer03_SetApproachPoint(player, 0, 0);
                } else {
                    player->actor.zVelocity = -0x2800;
                    BtlPlayer03_SetApproachPoint(player, 16, 0);
                }
            }
            func_02026590(&player->actor.position.x, player->approachX, (u16)(s16)(12 - player->actionTimer));
            player->actionTimer++;
            if (half == 0) {
                if (player->actionTimer == 8) {
                    BtlPlayer03_HitTarget(player, 27);
                }
            } else if (player->actionTimer == 3) {
                BtlPlayer03_HitTarget(player, 27);
            }
            if (player->actionTimer >= 12) {
                player->actionStep++;
                player->actionTimer = 0;
            }
            break;
        }
        case 1:
            if (SpriteMgr_IsAnimationFinished(&player->sprite.sprite)) {
                player->actionStep++;
            }
            break;
        case 2:
            if (player->actionTimer == 0) {
                BtlSprite_SetAnimFromTable(&player->sprite, 18, 1);
                BtlPlayer03_SetApproachPoint(player, 40, 0);
                BtlActor_SetJumpDuration(&player->actor, 13);
                player->actionTimer = 13;
                player->comboCount  = 0;
            }
            if (player->actionTimer > 0) {
                func_020265d4(&player->actor.position.x, player->approachX, (u16)player->actionTimer);
                func_020265d4(&player->actor.position.y, player->approachY, (u16)player->actionTimer);
                player->actionTimer--;
            }
            if (player->actionTimer <= 0) {
                player->actionStep++;
                player->actionTimer = 0;
            }
            break;
        case 3:
            break;
    }
    if (player->actionStep >= 1) {
        BtlPlayer03_HandleCommand(player, 0, 0);
    }
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, 0);
}

static void BtlPlayer03_Finisher(BtlPlayer03* player) {
    if (player->actionTimer == 0) {
        BtlSprite_SetAnimFromTable(&player->sprite, 21, 1);
        BtlEff_Board_CreateTask(1);
        BtlPlayer03_SetApproachPoint(player, 10, 0);
    }
    if (player->actionTimer == 16) {
        player->actor.zGravity = I2F(5);
        BtlActor_SetJumpDuration(&player->actor, 5);
    }
    if (player->actionTimer >= 15) {
        s16 weight = 22 - player->actionTimer;

        if (weight > 0) {
            func_020265d4(&player->actor.position.x, player->approachX, (u16)weight);
        }
    }
    if (player->actionTimer == 20) {
        BtlPlayer03_PlayAttackVoice(player, 1);
        if (BtlPlayer03_HitTargetWithStatus(player, 28)) {
            player->actor.zGravity = 0x800;
            BtlPlayer03_SpawnSplash(player, 64, -30);
        }
    }
    player->actionTimer++;
    if (SpriteMgr_IsAnimationFinished(&player->sprite.sprite)) {
        BtlPlayer03_SetAction(player, BtlPlayer03_ReturnToCenter);
    }
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, 0);
}

static void BtlPlayer03_AirAttack(BtlPlayer03* player) {
    switch (player->actionStep) {
        case 0:
            if (player->actionTimer == 0) {
                if (BtlPlayer03_PickTarget(player) == 0) {
                    BtlPlayer03_SetAction(player, BtlPlayer03_ReturnToCenter);
                    return;
                }
                BtlPlayer03_SetApproachPoint(player, 32, 32);
                BtlSprite_SetAnimFromTable(&player->sprite, 22, 1);
                player->actionTimer = BEAT_TIMING(11, 15);
            }
            if (player->actionTimer > 0) {
                func_020265d4(&player->actor.position.x, player->approachX, (u16)player->actionTimer);
                func_020265d4(&player->actor.position.y, player->approachY, (u16)player->actionTimer);
                func_02026590(&player->actor.position.z, player->approachZ, (u16)player->actionTimer);
                player->actionTimer--;
            }
            if (player->actionTimer <= 0) {
                player->actionStep++;
                player->actionTimer = 0;
            }
            player->actor.zVelocity = 0;
            break;
        case 1:
            if (player->actionTimer == 0) {
                BtlSprite_SetAnimFromTable(&player->sprite, 23, 1);
                BtlEff_Board_CreateTask(2);
                BtlPlayer03_PlayAttackVoice(player, 0);
                BtlPlayer03_SetApproachPoint(player, -8, -8);
                player->actionTimer = 3;
            }
            if (player->actionTimer > 0) {
                func_02026590(&player->actor.position.x, player->approachX, (u16)player->actionTimer);
                func_02026590(&player->actor.position.z, player->approachZ, (u16)player->actionTimer);
                player->actionTimer--;
            }
            if (player->actionTimer == 1) {
                BtlPlayer03_HitTarget(player, 29);
            }
            if (player->actionTimer <= 0) {
                player->actionStep++;
                player->actionTimer = 0;
            }
            player->actor.zVelocity = 0;
            break;
        case 2:
            if (player->actionTimer == 0) {
                BtlSprite_SetAnimFromTable(&player->sprite, 24, 1);
                BtlPlayer03_SetApproachPoint(player, 40, 0);
                BtlActor_SetJumpDuration(&player->actor, 15);
                player->actionTimer = 15;
            }
            if (player->actionTimer > 0) {
                func_020265d4(&player->actor.position.x, player->approachX, (u16)player->actionTimer);
                player->actionTimer--;
            }
            if (player->actionTimer <= 0) {
                player->actionStep++;
                player->actionTimer = 0;
            }
            break;
        case 3:
            if (player->actionTimer == 0) {
                BtlSprite_SetAnimFromTable(&player->sprite, 25, 0);
                player->actionTimer++;
            }
            player->actor.zVelocity = 0;
            break;
    }
    if (player->actionStep >= 2) {
        BtlPlayer03_HandleCommand(player, 1, 0);
    }
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
}

static void BtlPlayer03_AirFinisher(BtlPlayer03* player) {
    switch (player->actionStep) {
        case 0:
            if (player->actionTimer == 0) {
                if (BtlPlayer03_PickTarget(player) == 0) {
                    BtlPlayer03_SetAction(player, BtlPlayer03_ReturnToCenter);
                    return;
                }
                BtlPlayer03_SetApproachPoint(player, 100, 50);
                BtlSprite_SetAnimFromTable(&player->sprite, 26, 1);
                player->actionTimer = BEAT_TIMING(18, 25);
            }
            if (player->actionTimer > 0) {
                func_020265d4(&player->actor.position.x, player->approachX, (u16)player->actionTimer);
                func_020265d4(&player->actor.position.y, player->approachY, (u16)player->actionTimer);
                func_02026590(&player->actor.position.z, player->approachZ, (u16)player->actionTimer);
                player->actionTimer--;
            }
            if (player->actionTimer <= 0) {
                player->actionStep++;
                player->actionTimer = 0;
            }
            player->actor.zVelocity = 0;
            break;
        case 1:
            if (player->actionTimer == 0) {
                BtlSprite_SetAnimFromTable(&player->sprite, 27, 1);
                BtlPlayer03_SetApproachPoint(player, -8, -8);
                player->actionTimer = 6;
            }
            if (player->actionTimer == 4) {
                BtlEff_Board_CreateTask(2);
            }
            if (player->actionTimer > 0) {
                func_02026590(&player->actor.position.x, player->approachX, (u16)player->actionTimer);
                func_02026590(&player->actor.position.z, player->approachZ, (u16)player->actionTimer);
                player->actionTimer--;
            }
            if (player->actionTimer == 1) {
                BtlPlayer03_PlayAttackVoice(player, 1);
                if (BtlPlayer03_HitTargetWithStatus(player, 30)) {
                    BtlPlayer03_SpawnSplash(player, 12, -8);
                }
            }
            if (player->actionTimer <= 0) {
                player->actionStep++;
                player->actionTimer = 0;
            }
            player->actor.zVelocity = 0;
            break;
        case 2:
            if (player->actionTimer == 0) {
                BtlCmdQueue_SetPartnerJumping(0);
                BtlSprite_SetAnimFromTable(&player->sprite, 28, 1);
                BtlPlayer03_SetApproachPoint(player, 64, 0);
                BtlActor_SetJumpDuration(&player->actor, 20);
                player->actionTimer = BEAT_TIMING(15, 20);
            }
            if (player->actionTimer > 0) {
                func_020265d4(&player->actor.position.x, gBattle->stages[1].centerX, (u16)player->actionTimer);
                func_020265d4(&player->actor.position.y, gBattle->stages[1].centerY, (u16)player->actionTimer);
                player->actionTimer--;
            }
            if (player->actionTimer <= 0) {
                BtlPlayer03_SetAction(player, BtlPlayer03_ReturnToCenter);
            }
            break;
    }
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
}

static void BtlPlayer03_AirCancel(BtlPlayer03* player) {
    switch (player->actionStep) {
        case 0:
            if (player->actionTimer == 0) {
                BtlSprite_SetAnimFromTable(&player->sprite, 35, 1);
                BtlSe_PlayAtSubX(SEIDX_BIITO_BTL_COUNTER01, player->actor.position.x);
                player->actionTimer++;
            }
            if (SpriteMgr_IsAnimationFinished(&player->sprite.sprite)) {
                player->actionStep++;
                player->actionTimer = 0;
            }
            break;
        case 1:
            if (player->actionTimer == 0) {
                BtlCmdQueue_SetPartnerJumping(1);
                BtlCmdQueue_SetPartnerReady(1);
                BtlSprite_SetAnimFromTable(&player->sprite, 36, 0);
                BtlActor_SetJumpDuration(&player->actor, 34);
                player->actionTimer = BEAT_TIMING(20, 28);
            }
            if (player->actionTimer <= 20) {
                BtlSprite_SetAnimFromTable(&player->sprite, 37, 1);
            }
            if (player->actionTimer > 0) {
                func_020265d4(&player->actor.position.x, gBattle->stages[1].centerX, (u16)player->actionTimer);
                func_020265d4(&player->actor.position.y, gBattle->stages[1].centerY, (u16)player->actionTimer);
                player->actionTimer--;
            }
            if (player->actionTimer <= 0) {
                player->actor.zVelocity = 0;
                player->actionStep++;
                player->actionTimer = 0;
            }
            break;
        case 2:
            player->actor.zVelocity = 0;
            BtlPlayer03_SetAction(player, BtlPlayer03_Hover);
            break;
    }
    BtlStage_SetCameraTarget(1, gBattle->stages[1].centerX, player->actor.position.y, player->actor.position.z);
}

static void BtlPlayer03_Block(BtlPlayer03* player) {
    if (player->actionTimer == 0) {
        BtlSe_PlayAtSubX(SEIDX_SE_BEAT_SKATE, player->actor.position.x);
        player->actor.flags |= ACTOR_FLAG_GUARDING;
        BtlSprite_SetAnimFromTable(&player->sprite, 29, 1);
        BtlSprite_Restart(&player->sprite);
        player->actionTimer = 30;
    }
    player->actionTimer--;
    if (player->actionTimer > 0) {
        return;
    }
    player->actor.flags &= ~ACTOR_FLAG_GUARDING;
    player->blockCooldown = 5;
    BtlPlayer03_SetAction(player, BtlPlayer03_Idle);
}

static void BtlPlayer03_Jump(BtlPlayer03* player) {
    switch (player->actionStep) {
        case 0:
            if (player->actionTimer == 0) {
                BtlSe_PlayAtSubX(SEIDX_SE_BEAT_SKATE, player->actor.position.x);
                BtlCmdQueue_SetPartnerJumping(1);
                BtlSprite_SetAnimFromTable(&player->sprite, 30, 1);
                player->actionTimer++;
            }
            if (SpriteMgr_IsAnimationFinished(&player->sprite.sprite)) {
                player->actionStep++;
                player->actionTimer = 0;
            }
            break;
        case 1:
            if (player->actionTimer == 0) {
                BtlSprite_SetAnimFromTable(&player->sprite, 31, 1);
                BtlActor_SetJumpDuration(&player->actor, 32);
                player->actionTimer = 8;
            }
            player->actionTimer--;
            if (player->actionTimer <= 0) {
                player->actionStep++;
                player->actionTimer = 0;
            }
            break;
        case 2:
            if (player->actor.zVelocity >= 0) {
                BtlPlayer03_SetAction(player, BtlPlayer03_Hover);
            }
            break;
    }
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
}

static void BtlPlayer03_Hover(BtlPlayer03* player) {
    if (player->actionTimer == 0) {
        BtlSprite_SetAnimFromTable(&player->sprite, 32, 0);
        player->actionTimer = BEAT_TIMING(30, 22);
    }
    player->actionTimer--;
    if (player->actionTimer <= 0) {
        BtlPlayer03_SetAction(player, BtlPlayer03_Land);
        return;
    }
    player->actor.zVelocity = 0;
    BtlPlayer03_HandleCommand(player, 1, 1);
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
}

static void BtlPlayer03_Land(BtlPlayer03* player) {
    switch (player->actionStep) {
        case 0:
            BtlCmdQueue_SetPartnerJumping(0);
            BtlSprite_SetAnimFromTable(&player->sprite, 33, 1);
            player->actionStep++;
            break;
        case 1:
            if (player->actor.position.z >= 0) {
                player->actionStep++;
            }
            break;
        case 2:
            if (player->actionTimer == 0) {
                BtlSe_PlayAtSubX(SEIDX_SE_BEAT_SKATE, player->actor.position.x);
                BtlSprite_SetAnimFromTable(&player->sprite, 34, 1);
                player->actionTimer++;
            }
            if (SpriteMgr_IsAnimationFinished(&player->sprite.sprite)) {
                BtlPlayer03_SetAction(player, BtlPlayer03_Idle);
            }
            break;
    }
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
}

static s32 BtlPlayer03_Init(TaskPool* pool, Task* task, void* args) {
    BtlPlayer03* player = task->data;

    MI_CpuSet(player, 0, sizeof(BtlPlayer03));
    BtlActor_Init(&player->actor, 0);
    gBattle->partner            = &player->actor;
    player->flags               = 0;
    player->comboCount          = 0;
    player->airborne            = 0;
    player->gaugeState          = 0;
    player->blockCooldown       = 0;
    player->gaugeTimer          = 0;
    player->attackVoiceCooldown = 0;
    player->hurtVoiceCooldown   = 0;
    player->actor.isFlipped     = 0;
    player->actor.position.x    = gBattle->stages[1].centerX;
    player->actor.position.y    = gBattle->stages[1].centerY;
    player->actor.position.z    = 0;
    player->actor.zGravity      = 0x800;
    player->actor.radius        = 12;
    player->actor.height        = 48;
    player->actor.centerHeight  = 24;
    player->actor.attack        = BtlMgr_GetAttack(1);
    player->actor.defense       = BtlMgr_GetDefense(1);
    if (BtlAbility_IsActiveForPartner(1)) {
        player->actor.attack += (s16)BtlAbility_GetPartnerValue(1);
    }
    if (BtlAbility_IsActiveForPartner(2)) {
        player->actor.defense += (s16)BtlAbility_GetPartnerValue(2);
    }
    player->actor.baseArgs.power = player->actor.attack;
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
    BtlPlayer03_SetAction(player, BtlPlayer03_WaitForStart);
    BtlPlayer03_LoadSprites(player);
    return 1;
}

static s32 BtlPlayer03_Update(TaskPool* pool, Task* task, void* args) {
    BtlPlayer03* player = task->data;

    if (gBattle->flags & BATTLE_FLAG_ACTORS_FROZEN) {
        return 1;
    }
    switch (BtlActor_PopPendingCommand(&player->actor)) {
        default:
            break;
        case ACTOR_CMD_HIT:
            if ((player->flags & BTL_PLAYER03_FLAG_ALT_ANIM) == 0 && (BtlAbility_IsActiveForPartner(0x37))) {
                player->actor.zVelocity = -0x3800;
                BtlPlayer03_SetAction(player, BtlPlayer03_KnockedDown);
            } else {
                BtlPlayer03_SetAction(player, BtlPlayer03_Hurt);
            }
            break;
        case ACTOR_CMD_KNOCKDOWN:
            if (player->flags & BTL_PLAYER03_FLAG_ALT_ANIM) {
                player->actor.zVelocity = 0;
                BtlPlayer03_SetAction(player, BtlPlayer03_Hurt);
            } else if ((player->actor.flags & ACTOR_FLAG_NO_RECOVERY) == 0 &&
                       (player->actor.flags & ACTOR_FLAG_LAUNCHED) == 0 && (BtlAbility_IsActiveForPartner(54)))
            {
                player->actor.zVelocity = 0;
                BtlPlayer03_SetAction(player, BtlPlayer03_Hurt);
            } else {
                BtlPlayer03_SetAction(player, BtlPlayer03_KnockedDown);
            }
            break;
        case ACTOR_CMD_GUARD:
            BtlPlayer03_SetAction(player, BtlPlayer03_Guard);
            break;
        case ACTOR_CMD_DEFEAT:
            BtlPlayer03_SetAction(player, BtlPlayer03_Defeated);
            break;
        case ACTOR_CMD_LEVEL_UP:
            BtlPlayer03_SetAction(player, BtlPlayer03_LevelUp);
            break;
    }
    if (player->blockCooldown > 0) {
        player->blockCooldown--;
    }
    player->actor.flags &= ~0x10000;
    if (player->action != NULL) {
        player->action(player);
    }
    BtlActor_UpdateEffects(1, &player->actor);
    BtlActor_UpdatePhysics(&player->actor);
    BtlPlayerUtil_UpdateRegen(1, &player->gaugeTimer);
    BtlPlayerUtil_UpdateAuraInvincibility(1);
    BtlSprite_Update(&player->sprite);
    BtlSprite_Update(&player->hitEffect);
    BtlPlayer03_TickVoiceCooldowns(player);
    return 1;
}

static s32 BtlPlayer03_Render(TaskPool* pool, Task* task, void* args) {
    BtlPlayer03* player = task->data;

    BtlActor_Render(&player->actor, &player->sprite);
    if ((player->flags & BTL_PLAYER03_FLAG_ALT_ANIM) == 0) {
        BtlHit_DrawSparkOnActor(&player->hitEffect, &player->actor);
    }
    return 1;
}

static s32 BtlPlayer03_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlPlayer03* player = task->data;

    BtlSprite_Release(&player->sprite);
    BtlSprite_Release(&player->hitEffect);
    return 1;
}

static s32 BtlPlayer03_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages stages = {
        .initialize = BtlPlayer03_Init,
        .update     = BtlPlayer03_Update,
        .render     = BtlPlayer03_Render,
        .cleanup    = BtlPlayer03_Destroy,
    };

    if (BtlMgr_IsStageFrozen(stage)) {
        return 1;
    }
    return stages.iter[stage](pool, task, args);
}
