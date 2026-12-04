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

extern void BtlEff_Splash_Spawn(s32 engine, s32 x, s32 y, s32 z, s32 kind, s32 arg5);
extern s32  BtlAbility_IsActive(s32 item);
extern s32  BtlAbility_IsActiveForPartner(s32 item);
extern s32  BtlAbility_GetValue(s32 item);
extern s32  BtlAbility_GetPartnerValue(s32 item);

extern void func_ov006_020ea0e8(s16 playerIndex);

/// Per-frame player state of the third playable character.
typedef struct BtlPlayer03 {
    /* 0x000 */ BattleActor       actor;
    /* 0x07C */ BattleSprite      sprite;    // body sprite
    /* 0x0DC */ BattleSprite      hitEffect; // attack-hit effect sprite
    /* 0x13C */ u16               flags13C;
    /* 0x13E */ s16               unk_13E;
    /* 0x140 */ BattleEnemyActor* target; // enemy selected for the next attack
    /* 0x144 */ s32               unk_144;
    /* 0x148 */ s32               unk_148;
    /* 0x14C */ s32               unk_14C;
    /* 0x150 */ s16               unk_150;
    /* 0x152 */ s16               unk_152;
    /* 0x154 */ s32               unk_154;
    /* 0x158 */ u16               gaugeState;
    /* 0x15A */ s16               unk_15A;
    /* 0x15C */ s16               unk_15C;
    /* 0x15E */ s16               unk_15E;
    /* 0x160 */ s16               gaugeTimer;
    /* 0x164 */ void (*action)(struct BtlPlayer03* player);
    /* 0x168 */ s16 actionStep;
    /* 0x16A */ s16 actionTimer;
} BtlPlayer03; // Size: 0x16C

s32 func_ov006_020e9a90(TaskPool* pool, Task* task, void* args);
s32 func_ov006_020e9bdc(TaskPool* pool, Task* task, void* args);
s32 func_ov006_020e9dbc(TaskPool* pool, Task* task, void* args);
s32 func_ov006_020e9df4(TaskPool* pool, Task* task, void* args);
s32 func_ov006_020e9e14(TaskPool* pool, Task* task, void* args, s32 stage);

void func_ov006_020e7e60(BtlPlayer03* player);
void func_ov006_020e7eb4(BtlPlayer03* player);
void func_ov006_020e8038(BtlPlayer03* player);
void func_ov006_020e834c(BtlPlayer03* player);
void func_ov006_020e84b8(BtlPlayer03* player);
void func_ov006_020e85f0(BtlPlayer03* player);
void func_ov006_020e8690(BtlPlayer03* player);
void func_ov006_020e87b4(BtlPlayer03* player);
void func_ov006_020e88c0(BtlPlayer03* player);
void func_ov006_020e8a40(BtlPlayer03* player);
void func_ov006_020e8b98(BtlPlayer03* player);
void func_ov006_020e8e78(BtlPlayer03* player);
void func_ov006_020e8fa4(BtlPlayer03* player);
void func_ov006_020e92a0(BtlPlayer03* player);
void func_ov006_020e959c(BtlPlayer03* player);
void func_ov006_020e9758(BtlPlayer03* player);
void func_ov006_020e97f0(BtlPlayer03* player);
void func_ov006_020e9920(BtlPlayer03* player);
void func_ov006_020e99b4(BtlPlayer03* player);

const TaskStages data_ov006_020f07ac = {
    .initialize = func_ov006_020e9a90,
    .update     = func_ov006_020e9bdc,
    .render     = func_ov006_020e9dbc,
    .cleanup    = func_ov006_020e9df4,
};

char data_ov006_020f0e40[0x10] = "Tsk_BtlPlayer03";

const TaskHandle data_ov006_020f07a0 = {data_ov006_020f0e40, func_ov006_020e9e14, sizeof(BtlPlayer03)};

// Nonmatching: `data_ov006_020f07bc` + `data_ov006_020f0847` are one contiguous
// 39-entry BattleSpriteAnim table (one entry per line in the first half); the
// delinker's symbol boundary at 0x8B falls three bytes inside entry 17, so both
// halves are emitted as raw bytes to keep the exact object sizes.
const u8 data_ov006_020f07bc[0x8B] = {
    0x01, 0x00, 0x03, 0x00, 0x02, 0x00, 0x00, 0x00, 0x01, 0x00, 0x03, 0x00, 0x02, 0x00, 0x03, 0x00, 0x01, 0x00, 0x03, 0x00,
    0x02, 0x00, 0x04, 0x00, 0x04, 0x00, 0x06, 0x00, 0x05, 0x00, 0x00, 0x00, 0x04, 0x00, 0x06, 0x00, 0x05, 0x00, 0x01, 0x00,
    0x04, 0x00, 0x06, 0x00, 0x05, 0x00, 0x02, 0x00, 0x04, 0x00, 0x06, 0x00, 0x05, 0x00, 0x03, 0x00, 0x04, 0x00, 0x06, 0x00,
    0x05, 0x00, 0x04, 0x00, 0x04, 0x00, 0x06, 0x00, 0x05, 0x00, 0x05, 0x00, 0x04, 0x00, 0x06, 0x00, 0x05, 0x00, 0x06, 0x00,
    0x04, 0x00, 0x06, 0x00, 0x05, 0x00, 0x07, 0x00, 0x04, 0x00, 0x06, 0x00, 0x05, 0x00, 0x08, 0x00, 0x04, 0x00, 0x06, 0x00,
    0x05, 0x00, 0x09, 0x00, 0x04, 0x00, 0x06, 0x00, 0x05, 0x00, 0x0A, 0x00, 0x04, 0x00, 0x06, 0x00, 0x05, 0x00, 0x0B, 0x00,
    0x04, 0x00, 0x06, 0x00, 0x05, 0x00, 0x0C, 0x00, 0x04, 0x00, 0x06, 0x00, 0x05, 0x00, 0x01, 0x00, 0x0D, 0x00, 0x0F,
};

const u8 data_ov006_020f0847[0xAD] = {
    0x00, 0x0E, 0x00, 0x00, 0x00, 0x0D, 0x00, 0x0F, 0x00, 0x0E, 0x00, 0x02, 0x00, 0x0D, 0x00, 0x0F, 0x00, 0x0E, 0x00, 0x01,
    0x00, 0x0D, 0x00, 0x0F, 0x00, 0x0E, 0x00, 0x03, 0x00, 0x10, 0x00, 0x12, 0x00, 0x11, 0x00, 0x01, 0x00, 0x13, 0x00, 0x15,
    0x00, 0x14, 0x00, 0x00, 0x00, 0x13, 0x00, 0x15, 0x00, 0x14, 0x00, 0x01, 0x00, 0x13, 0x00, 0x15, 0x00, 0x14, 0x00, 0x02,
    0x00, 0x13, 0x00, 0x15, 0x00, 0x14, 0x00, 0x03, 0x00, 0x16, 0x00, 0x18, 0x00, 0x17, 0x00, 0x00, 0x00, 0x16, 0x00, 0x18,
    0x00, 0x17, 0x00, 0x01, 0x00, 0x16, 0x00, 0x18, 0x00, 0x17, 0x00, 0x02, 0x00, 0x07, 0x00, 0x09, 0x00, 0x08, 0x00, 0x00,
    0x00, 0x0A, 0x00, 0x0C, 0x00, 0x0B, 0x00, 0x00, 0x00, 0x0A, 0x00, 0x0C, 0x00, 0x0B, 0x00, 0x01, 0x00, 0x0A, 0x00, 0x0C,
    0x00, 0x0B, 0x00, 0x02, 0x00, 0x0A, 0x00, 0x0C, 0x00, 0x0B, 0x00, 0x03, 0x00, 0x0A, 0x00, 0x0C, 0x00, 0x0B, 0x00, 0x04,
    0x00, 0x19, 0x00, 0x1B, 0x00, 0x1A, 0x00, 0x00, 0x00, 0x19, 0x00, 0x1B, 0x00, 0x1A, 0x00, 0x01, 0x00, 0x19, 0x00, 0x1B,
    0x00, 0x1A, 0x00, 0x03, 0x00, 0x1C, 0x00, 0x1E, 0x00, 0x1D, 0x00, 0x00, 0x00,
};

/// Alternate animation table, used when `flags13C` bit 15 is set.
const BattleSpriteAnim data_ov006_020f08f4[39] = {
    {   1,    3,    2,    2},
    {   1,    3,    2,    5},
    {   1,    3,    2,    2},
    {   4,    6,    5,  0xE},
    {   4,    6,    5,  0xF},
    {   4,    6,    5, 0x10},
    {   4,    6,    5, 0x11},
    {   4,    6,    5, 0x12},
    {   4,    6,    5, 0x13},
    {   4,    6,    5,    6},
    {   4,    6,    5,    7},
    {   4,    6,    5,    8},
    {   4,    6,    5,    9},
    {   4,    6,    5,  0xA},
    {   4,    6,    5,  0xB},
    {   4,    6,    5,  0xC},
    {   4,    6,    5,    1},
    { 0xD,  0xF,  0xE,    0},
    { 0xD,  0xF,  0xE,    2},
    { 0xD,  0xF,  0xE,    1},
    { 0xD,  0xF,  0xE,    3},
    {0x10, 0x12, 0x11,    1},
    {0x13, 0x15, 0x14,    0},
    {0x13, 0x15, 0x14,    1},
    {0x13, 0x15, 0x14,    2},
    {0x13, 0x15, 0x14,    3},
    {0x16, 0x18, 0x17,    0},
    {0x16, 0x18, 0x17,    1},
    {0x16, 0x18, 0x17,    2},
    {   7,    9,    8,    0},
    { 0xA,  0xC,  0xB,    0},
    { 0xA,  0xC,  0xB,    1},
    { 0xA,  0xC,  0xB,    2},
    { 0xA,  0xC,  0xB,    3},
    { 0xA,  0xC,  0xB,    4},
    {0x19, 0x1B, 0x1A,    0},
    {0x19, 0x1B, 0x1A,    1},
    {0x19, 0x1B, 0x1A,    3},
    {0x1C, 0x1E, 0x1D,    0},
};

/// Picks the animation index of `anim` for the current battle difficulty.
/// `variant` collapses duplicate anims for the simpler enemy sets.
u16 func_ov006_020e7360(u32 anim, s32 variant) {
    u16 index = anim * 2;

    if (variant != 0) {
        index++;
    }
    return index;
}

/// Retargets, steps, positions and renders one player sprite.
void func_ov006_020e737c(BattleSprite* sprite, u16 anim, s32 posX, s32 posY) {
    BtlSprite_SetAnim(sprite, anim, 0);
    BtlSprite_Update(sprite);
    BtlSprite_SetPosition(sprite, posX, posY);
    BtlSprite_Render(sprite);
}

// Nonmatching: (u16)(anim << 14) is folded to a single `lsl #30` instead of
// the target's `lsl #14` + `lsr #16`; every other instruction matches.
void func_ov006_020e73b8(BattleSprite* sprite, s32 anim, s32 variant, s32 posX, s32 posY, s16 spacing) {
    if (anim == 0x10) {
        func_ov006_020e737c(sprite, func_ov006_020e7360(4, variant), posX, posY);
        return;
    }
    if (BtlCmdQueue_IsPartnerJumping() != 0) {
        func_ov006_020e737c(sprite, func_ov006_020e7360(anim, variant), posX, posY);
        return;
    }
    func_ov006_020e737c(sprite, func_ov006_020e7360((u16)((u32)anim >> 2), variant), posX, posY);
    posX = (s16)(posX + spacing);
    func_ov006_020e737c(sprite, func_ov006_020e7360((u16)(anim % 4), variant), posX, posY);
}

s32 func_ov006_020e7494(void) {
    return Inventory_GetOwnedCount(0x2C0) != 0;
}

void func_ov006_020e74b0(BeatCardManager* cards, s32 redeal) {
    cards->comboDelay = RNG_Next(3);
}

/// Finds the suit entry with id `suitId` in the player's attack list.
BeatCard* func_ov006_020e74c8(BattleList* list, s32 suitId) {
    BeatCard* suit = BtlList_GetHead(list);

    while (suit != NULL) {
        if (suit->order == suitId) {
            return suit;
        }
        suit = BtlList_GetNext(&suit->node);
    }
    return suit;
}

/// TRUE when the player has built up enough combo to fire and just ran out of delay.
s32 func_ov006_020e74fc(BeatCardManager* cards) {
    if (cards->count < 5) {
        return 0;
    }
    if (cards->comboDelay < 0) {
        return 0;
    }
    cards->comboDelay--;
    if (cards->comboDelay < 0) {
        return 1;
    }
    return 0;
}

/// Pops the next attack animation id of the shared queue.
u16 func_ov006_020e7538(BeatCardManager* cards) {
    BattleCmdDeck* queue = gBattle->cmdDeck;
    u16            anim;

    if (func_ov006_020e74fc(cards) != 0) {
        return 0x10;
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
void func_ov006_020e75bc(BtlPlayer03* player, void (*action)(BtlPlayer03*)) {
    player->action      = action;
    player->actionStep  = 0;
    player->actionTimer = 0;
}

/// Sets up the body and hit-effect sprites of the player.
void func_ov006_020e75d4(BtlPlayer03* player) {
    switch (gBattle->encounterId) {
        case 0xA:
        case 0xB:
        case 0xC:
            player->flags13C |= 0x8000;
            break;
    }
    BtlSprite_LoadFromTable(1, &player->sprite, &Iden_BtlPly03,
                            (player->flags13C & 0x8000) ? data_ov006_020f08f4 : (const BattleSpriteAnim*)data_ov006_020f07bc,
                            2, 0x1F, 0x64);
    BtlSprite_SetAnimFromTable(&player->sprite, 2, 0);
    BtlHit_LoadSparkForActor(1, &player->hitEffect, &player->actor);
}

void func_ov006_020e7684(BtlPlayer03* player) {
    if (player->unk_15A > 0) {
        player->unk_15A--;
    }
    if (player->unk_15C > 0) {
        player->unk_15C--;
    }
}

// Nonmatching: Instruction matching remains.
void func_ov006_020e76b0(BtlPlayer03* player, s32 step) {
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
    if (player->actor.hit.fromBehind) {
        anim += 3;
    }
    BtlSprite_SetAnimFromTable(&player->sprite, anim, 1);
    if (step != 0) {
        return;
    }
    BtlSprite_Restart(&player->sprite);
}

/// Plays one of the short "landing/combo" voice clips.
void func_ov006_020e772c(BtlPlayer03* player, s32 arg1) {
    if (arg1 != 0) {
        switch (RNG_Next(2)) {
            case 0:
                BtlSe_PlayAtSubX(0x3E5, player->actor.position.x);
                return;
            case 1:
                BtlSe_PlayAtSubX(0x3E6, player->actor.position.x);
                return;
        }
    } else {
        if (player->unk_15C > 0) {
            return;
        }
        switch (RNG_Next(3)) {
            case 0:
                BtlSe_PlayAtSubX(0x3E2, player->actor.position.x);
                break;
            case 1:
                BtlSe_PlayAtSubX(0x3E3, player->actor.position.x);
                break;
            case 2:
                BtlSe_PlayAtSubX(0x3E4, player->actor.position.x);
                break;
        }
        player->unk_15C = BEAT_TIMING(45, 30);
    }
}

/// Plays one of the longer attack voice clips.
// Nonmatching: the out-of-range path branches to the last body epilogue instead
// of emitting its own pop next to the jump table.
void func_ov006_020e77f8(BtlPlayer03* player, s32 arg1) {
    if (arg1 != 0) {
        switch (RNG_Next(9)) {
            case 0:
                BtlSe_PlayAtSubX(0x3D3, player->actor.position.x);
                return;
            case 1:
                BtlSe_PlayAtSubX(0x3D4, player->actor.position.x);
                return;
            case 2:
                BtlSe_PlayAtSubX(0x3D5, player->actor.position.x);
                return;
            case 3:
                BtlSe_PlayAtSubX(0x3D6, player->actor.position.x);
                return;
            case 4:
                BtlSe_PlayAtSubX(0x3D7, player->actor.position.x);
                return;
            case 5:
                BtlSe_PlayAtSubX(0x3D8, player->actor.position.x);
                return;
            case 6:
                BtlSe_PlayAtSubX(0x3D9, player->actor.position.x);
                return;
            case 7:
                BtlSe_PlayAtSubX(0x3DA, player->actor.position.x);
                return;
            case 8:
                BtlSe_PlayAtSubX(0x3DB, player->actor.position.x);
                return;
        }
        return;
    }
    if (player->unk_15A > 0) {
        return;
    }
    switch (RNG_Next(8)) {
        case 0:
            BtlSe_PlayAtSubX(0x3CB, player->actor.position.x);
            break;
        case 1:
            BtlSe_PlayAtSubX(0x3CC, player->actor.position.x);
            break;
        case 2:
            BtlSe_PlayAtSubX(0x3CD, player->actor.position.x);
            break;
        case 3:
            BtlSe_PlayAtSubX(0x3CE, player->actor.position.x);
            break;
        case 4:
            BtlSe_PlayAtSubX(0x3CF, player->actor.position.x);
            break;
        case 5:
            BtlSe_PlayAtSubX(0x3D0, player->actor.position.x);
            break;
        case 6:
            BtlSe_PlayAtSubX(0x3D1, player->actor.position.x);
            break;
        case 7:
            BtlSe_PlayAtSubX(0x3D2, player->actor.position.x);
            break;
    }
    player->unk_15A = 0x2D;
}

/// Spawns the suit actor the player attacks with.
// Nonmatching: moveq r6, r4 reuses the live result (1) where the target
// materialises a fresh #1.
s32 func_ov006_020e79d4(BtlPlayer03* player) {
    BattleEnemyActor* target;
    s32               result = 1;
    s32               facing;

    if (player->actor.isFlipped == 0) {
        facing = 1;
    } else {
        facing = 0;
    }

    if (player->unk_154 != 0) {
        target = BtlMgr_FindNearestTarget(player->actor.position.x, facing, 1);
        if (target == NULL) {
            target = BtlMgr_FindFarthestTarget(player->actor.position.x, facing, 0);
        }
        if (target == NULL) {
            result = 0;
        }
    } else {
        target = BtlMgr_FindNearestTarget(player->actor.position.x, facing, 0);
        if (target == NULL) {
            target = BtlMgr_FindNearestTarget(player->actor.position.x, facing, 1);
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
void func_ov006_020e7a9c(BtlPlayer03* player, s32 distance, s32 height) {
    s32 offset;

#ifndef REGION_JP
    if (player->target->actor.flags & 0x10) {
        return;
    }
#endif
    offset = player->target->actor.radius + 0x10 + distance;
    if (player->actor.isFlipped == 0) {
        player->unk_144 = player->target->actor.position.x + (offset << 0xC);
    } else {
        player->unk_144 = player->target->actor.position.x - (offset << 0xC);
    }
    player->unk_148 = player->target->actor.position.y;
    player->unk_14C = player->target->actor.position.z - ((player->target->actor.centerHeight + height) << 0xC);
}

/// Applies a hit of attack `attackId` from the partner to the current target.
// Nonmatching: Instruction matching remains.
s32 func_ov006_020e7afc(BtlPlayer03* player, s32 attackId) {
    s32 result = 0;
    s32 facing;

    if (player->actor.isFlipped == 0) {
        facing = 1;
    } else {
        facing = 0;
    }
    if (BtlMgr_IsTargetOnSide(player->target, facing) != 0) {
        result = BtlHit_AttackActor(BtlHit_GetAttackInfo(attackId), &player->actor.baseArgs, &player->target->actor,
                                    player->actor.position.x);
    }
    if (result == 1) {
        return 1;
    }
    return 0;
}

/// Same as the un-scaled variant, but scales the hit by the equipped item level.
// Nonmatching: Instruction matching remains.
s32 func_ov006_020e7b58(BtlPlayer03* player, s32 attackId) {
    s32              result = 0;
    s32              facing;
    BattleAttackInfo hit;

    if (player->actor.isFlipped == 0) {
        facing = 1;
    } else {
        facing = 0;
    }
    if (BtlMgr_IsTargetOnSide(player->target, facing) != 0) {
        hit = *BtlHit_GetAttackInfo(attackId);
        if (BtlAbility_IsActive(0x21) != 0) {
            hit.flags.bits.statusEffect = BtlAbility_GetValue(0x21);
        }
        result = BtlHit_AttackActor(&hit, &player->actor.baseArgs, &player->target->actor, player->actor.position.x);
    }
    if (result == 1) {
        return 1;
    }
    return 0;
}

/// Spawns the player's dash/impact effect `distance` behind and `height` above it.
void func_ov006_020e7bf8(BtlPlayer03* player, s32 distance, s32 height) {
    s32 x;

    if (player->actor.isFlipped == 0) {
        x = player->actor.position.x - (distance << 0xC);
    } else {
        x = player->actor.position.x + (distance << 0xC);
    }
    BtlEff_Splash_Spawn(1, x, player->actor.position.y, player->actor.position.z + (height << 0xC), 0x10, 0);
}

/// Picks the main-screen action for a pending command.
void func_ov006_020e7c44(BtlPlayer03* player, u32 command) {
    switch (command) {
        case 7:
            func_ov006_020e75bc(player, func_ov006_020e97f0);
            return;
        case 6:
            if (player->flags13C & 0x8000) {
                return;
            }
            if (Inventory_GetOwnedCount(0x2C5) == 0) {
                return;
            }
            if (player->unk_15E > 0) {
                return;
            }
            BtlCmdQueue_SetPartnerReady(0);
            func_ov006_020e75bc(player, func_ov006_020e9758);
            return;
        case 3:
            if (Inventory_GetOwnedCount(0x2C4) != 0) {
                func_ov006_020e75bc(player, func_ov006_020e959c);
                return;
            }
            func_ov006_020e75bc(player, func_ov006_020e8a40);
            return;
        case 8:
            func_ov006_020e75bc(player, func_ov006_020e8a40);
            return;
        case 1:
        case 4:
        case 5:
            player->flags13C &= ~2;
            if (player->unk_150 == 0) {
                func_ov006_020e75bc(player, func_ov006_020e88c0);
                return;
            }
            func_ov006_020e75bc(player, func_ov006_020e8b98);
            return;
        case 2:
            player->flags13C |= 2;
            func_ov006_020e75bc(player, func_ov006_020e88c0);
            return;
    }
}

/// Picks the sub-screen action for a pending command.
void func_ov006_020e7d78(BtlPlayer03* player, u32 command) {
    switch (command) {
        case 8:
            func_ov006_020e75bc(player, func_ov006_020e8a40);
            return;
        case 3:
            func_ov006_020e75bc(player, func_ov006_020e99b4);
            return;
        case 1:
        case 4:
        case 5:
            func_ov006_020e75bc(player, func_ov006_020e8fa4);
            return;
        case 2:
            func_ov006_020e75bc(player, func_ov006_020e92a0);
            return;
    }
}

/// Reacts to a new command becoming active.
void func_ov006_020e7dec(BtlPlayer03* player, s32 changed, s32 arg2) {
    s32 cmd = BtlCmdQueue_Pop();

    switch (BtlCmdQueue_TakeDirection()) {
        case 2:
            player->actor.isFlipped = 1;
            break;
        case 1:
            player->actor.isFlipped = 0;
            break;
    }
    if (cmd != 0) {
        player->unk_154 = changed;
        if (arg2 != 0) {
            player->unk_150 = 0;
        }
    }
    if (changed != 0) {
        func_ov006_020e7d78(player, cmd);
        return;
    }
    func_ov006_020e7c44(player, cmd);
}

/// Idle action: keeps the player facing the middle of its screen.
void func_ov006_020e7e60(BtlPlayer03* player) {
    if (BtlStage_ToScreenX(1, player->actor.position.x) < 0x80) {
        player->actor.isFlipped = 1;
    } else {
        player->actor.isFlipped = 0;
    }
    if (gBattle->state != 2) {
        return;
    }
    func_ov006_020e75bc(player, func_ov006_020e87b4);
}

void func_ov006_020e7eb4(BtlPlayer03* player) {
    switch (player->actionStep) {
        case 0:
            if (player->actionTimer == 0) {
                gBattle->cmdCancelRequest = 1;
                player->actor.flags |= 2;
                func_ov006_020e76b0(player, 0);
                func_ov006_020e772c(player, 0);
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
                func_ov006_020e76b0(player, 1);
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
                func_ov006_020e76b0(player, 2);
                player->actionTimer++;
            }
            if (SpriteMgr_IsAnimationFinished(&player->sprite.sprite) == 0) {
                return;
            }
            player->actor.flags &= ~2;
            player->actor.position.x = gBattle->stages[1].centerX;
            func_ov006_020e75bc(player, func_ov006_020e87b4);
            return;
    }
}

// Nonmatching: register allocation of the flags read-modify-write
// temporary (r3 vs r1) only.
void func_ov006_020e8038(BtlPlayer03* player) {
    switch (player->actionStep) {
        case 0: {
            s32 midX;

            if (player->actionTimer == 0) {
                gBattle->cmdCancelRequest = 1;
                player->actor.flags |= 0x4002;
                midX = player->actor.hit.sourceX;
                if (player->actor.position.x > midX) {
                    player->actor.isFlipped = 0;
                }
                if (player->actor.position.x < midX) {
                    player->actor.isFlipped = 1;
                }
                BtlSprite_SetAnimFromTable(&player->sprite, 9, 1);
                BtlSprite_Restart(&player->sprite);
                func_ov006_020e772c(player, 1);
                player->actor.zGravity = 0x800;
                player->actionTimer++;
            }
            if (SpriteMgr_IsAnimationFinished(&player->sprite.sprite) != 0) {
                BtlSprite_SetAnimFromTable(&player->sprite, 0xA, 0);
                player->actionStep++;
                player->actionTimer = 0;
            }
            break;
        }
        case 1:
            if ((InputStatus.buttonState.pressedButtons & 0xCF3) && !(player->actor.flags & 0x20000) &&
                (Inventory_GetOwnedCount(0x2C1) != 0))
            {
                player->actor.flags = (player->actor.flags | 0x10) & 0xFFFFBFFD;
                func_ov006_020e75bc(player, func_ov006_020e834c);
                return;
            }
            if (player->actionTimer == 0 && player->actor.zVelocity >= 0) {
                BtlSprite_SetAnimFromTable(&player->sprite, 0xB, 0);
                player->actionTimer++;
            }
            if (player->actor.position.z >= 0) {
                player->actionStep++;
                player->actionTimer = 0;
            }
            break;
        case 2:
            if (player->actionTimer == 0) {
                BtlSprite_SetAnimFromTable(&player->sprite, 0xC, 1);
                player->actor.flags = (player->actor.flags | 0x10) & 0xFFFFBFFD;
                player->actionTimer++;
            }
            if (SpriteMgr_IsAnimationFinished(&player->sprite.sprite) != 0) {
                player->actionStep++;
                player->actionTimer = 0;
            }
            break;
        case 3:
            if (player->actionTimer == 0) {
                BtlSprite_SetAnimFromTable(&player->sprite, 0xD, 0);
                player->actionTimer = 0x1E;
            }
            player->actionTimer--;
            if (player->actionTimer <= 0) {
                player->actionStep++;
                player->actionTimer = 0;
            }
            break;
        case 4:
            if (player->actionTimer == 0) {
                BtlSprite_SetAnimFromTable(&player->sprite, 0xE, 1);
                BtlSe_PlayAtMainX(0x369, gBattle->player->position.x);
                player->actionTimer++;
            }
            if (SpriteMgr_IsAnimationFinished(&player->sprite.sprite) != 0) {
                func_ov006_020e75bc(player, func_ov006_020e834c);
            }
            break;
    }
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
}

void func_ov006_020e834c(BtlPlayer03* player) {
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
                BtlSprite_SetAnimFromTable(&player->sprite, 0xF, 1);
                player->actor.flags &= 0xFFFFBFFD;
                BtlActor_SetJumpDuration(&player->actor, 0x10);
                player->actionTimer = 0x10;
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
                player->actor.flags &= ~0x10;
                func_ov006_020e75bc(player, func_ov006_020e87b4);
            }
            break;
    }
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
}

void func_ov006_020e84b8(BtlPlayer03* player) {
    switch (player->actionStep) {
        case 0:
            BtlSe_PlayAtSubX(0x85, player->actor.position.x);
            BtlSprite_SetAnimFromTable(&player->sprite, 0x1D, 1);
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
            player->actor.flags &= ~8;
            func_ov006_020e75bc(player, func_ov006_020e87b4);
            return;
    }
}

void func_ov006_020e85f0(BtlPlayer03* player) {
    switch (player->actionStep) {
        case 0:
            if (player->actionTimer == 0) {
                BtlSprite_SetAnimFromTable(&player->sprite, 0x10, 1);
                BtlSprite_Restart(&player->sprite);
            }
            player->actionTimer = 0;
            player->actionStep++;
            return;
        case 1:
            if (SpriteMgr_IsAnimationFinished(&player->sprite.sprite) != 0) {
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

void func_ov006_020e8690(BtlPlayer03* player) {
    switch (player->actionStep) {
        case 0:
            gBattle->cmdCancelRequest = 1;
            player->actor.flags |= 0x10;
            BtlSprite_SetPaletteMode(&player->sprite, 2);
            BtlSprite_SetAnimFromTable(&player->sprite, 0x26, 1);
            player->actor.zVelocity = -0x2000;
            player->actionStep++;
            break;
        case 1:
            if (player->actor.zVelocity > 0) {
                player->actor.zVelocity = 0;
            }
            if (SpriteMgr_IsAnimationFinished(&player->sprite.sprite) != 0) {
                BtlSprite_SetAnimFromTable(&player->sprite, 0, 0);
                BtlSprite_SetPaletteMode(&player->sprite, 0);
                player->actionStep++;
            }
            break;
        case 2:
            if (!(gBattle->flags & BATTLE_FLAG_LEVEL_UP)) {
                player->actor.flags &= ~0x10;
                func_ov006_020e75bc(player, func_ov006_020e87b4);
            }
            break;
    }
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
}

void func_ov006_020e87b4(BtlPlayer03* player) {
    if (player->actor.position.x != gBattle->stages[1].centerX) {
        func_ov006_020e75bc(player, func_ov006_020e834c);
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
    func_ov006_020e7dec(player, 0, 1);
}

void func_ov006_020e88c0(BtlPlayer03* player) {
    if (player->actionTimer == 0) {
        if (func_ov006_020e79d4(player) == 0) {
            if (player->target == NULL) {
                func_ov006_020e75bc(player, func_ov006_020e8a40);
                return;
            }
            player->unk_154 = 1;
            if (player->flags13C & 2) {
                func_ov006_020e75bc(player, func_ov006_020e92a0);
                return;
            }
            func_ov006_020e75bc(player, func_ov006_020e8fa4);
            return;
        }
        BtlSprite_SetAnimFromTable(&player->sprite, 0x11, 1);
        BtlSprite_Restart(&player->sprite);
        if (player->flags13C & 2) {
            func_ov006_020e7a9c(player, 0x5A, 0);
            player->actionTimer = 0x10;
        } else {
            func_ov006_020e7a9c(player, 0x10, 0);
            player->actionTimer = 0xA;
        }
    }
    if (player->actionTimer > 0) {
        func_020265d4(&player->actor.position.x, player->unk_144, (u16)player->actionTimer);
        func_020265d4(&player->actor.position.y, player->unk_148, (u16)player->actionTimer);
        player->actionTimer--;
    }
    if (player->actionTimer <= 0) {
        if (player->flags13C & 2) {
            func_ov006_020e75bc(player, func_ov006_020e8e78);
        } else {
            func_ov006_020e75bc(player, func_ov006_020e8b98);
        }
    }
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, 0);
}

void func_ov006_020e8a40(BtlPlayer03* player) {
    if (player->actionTimer == 0) {
        player->actor.zGravity = 0x800;
        if (player->actor.position.x == gBattle->stages[1].centerX && player->actor.position.y == gBattle->stages[1].centerY) {
            if (player->actor.position.z >= 0) {
                func_ov006_020e75bc(player, func_ov006_020e87b4);
                return;
            }
            func_ov006_020e75bc(player, func_ov006_020e99b4);
            return;
        }
        BtlSprite_SetAnimFromTable(&player->sprite, 0x12, 1);
        BtlSprite_Restart(&player->sprite);
        const s16 returnFrames = BEAT_TIMING(8, 15);
        BtlActor_SetJumpDuration(&player->actor, returnFrames);
        player->actionTimer = returnFrames;
    }
    if (player->actionTimer > 0) {
        func_020265d4(&player->actor.position.x, gBattle->stages[1].centerX, (u16)player->actionTimer);
        func_020265d4(&player->actor.position.y, gBattle->stages[1].centerY, (u16)player->actionTimer);
        player->actionTimer--;
    }
    if (player->actionTimer <= 0) {
        if (player->actor.position.z >= 0) {
            func_ov006_020e75bc(player, func_ov006_020e87b4);
        } else {
            func_ov006_020e75bc(player, func_ov006_020e99b4);
        }
    }
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, 0);
}

void func_ov006_020e8b98(BtlPlayer03* player) {
    switch (player->actionStep) {
        case 0: {
            s16 half = player->unk_150 % 2;

            if (player->actionTimer == 0) {
                if (func_ov006_020e79d4(player) == 0) {
                    if (player->target == NULL) {
                        func_ov006_020e75bc(player, func_ov006_020e8a40);
                        return;
                    }
                    player->unk_154 = 1;
                    if (player->flags13C & 2) {
                        func_ov006_020e75bc(player, func_ov006_020e92a0);
                        return;
                    }
                    func_ov006_020e75bc(player, func_ov006_020e8fa4);
                    return;
                }
                BtlSprite_SetAnimFromTable(&player->sprite, (u16)(half + 0x13), 1);
                BtlSprite_Restart(&player->sprite);
                func_ov006_020ea0e8(0);
                func_ov006_020e77f8(player, 0);
                player->unk_150++;
                player->actionTimer = 0;
                if (half == 0) {
                    func_ov006_020e7a9c(player, 0, 0);
                } else {
                    player->actor.zVelocity = -0x2800;
                    func_ov006_020e7a9c(player, 0x10, 0);
                }
            }
            func_02026590(&player->actor.position.x, player->unk_144, (u16)(s16)(0xC - player->actionTimer));
            player->actionTimer++;
            if (half == 0) {
                if (player->actionTimer == 8) {
                    func_ov006_020e7afc(player, 0x1B);
                }
            } else if (player->actionTimer == 3) {
                func_ov006_020e7afc(player, 0x1B);
            }
            if (player->actionTimer >= 0xC) {
                player->actionStep++;
                player->actionTimer = 0;
            }
            break;
        }
        case 1:
            if (SpriteMgr_IsAnimationFinished(&player->sprite.sprite) != 0) {
                player->actionStep++;
            }
            break;
        case 2:
            if (player->actionTimer == 0) {
                BtlSprite_SetAnimFromTable(&player->sprite, 0x12, 1);
                func_ov006_020e7a9c(player, 0x28, 0);
                BtlActor_SetJumpDuration(&player->actor, 0xD);
                player->actionTimer = 0xD;
                player->unk_150     = 0;
            }
            if (player->actionTimer > 0) {
                func_020265d4(&player->actor.position.x, player->unk_144, (u16)player->actionTimer);
                func_020265d4(&player->actor.position.y, player->unk_148, (u16)player->actionTimer);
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
        func_ov006_020e7dec(player, 0, 0);
    }
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, 0);
}

void func_ov006_020e8e78(BtlPlayer03* player) {
    if (player->actionTimer == 0) {
        BtlSprite_SetAnimFromTable(&player->sprite, 0x15, 1);
        func_ov006_020ea0e8(1);
        func_ov006_020e7a9c(player, 0xA, 0);
    }
    if (player->actionTimer == 0x10) {
        player->actor.zGravity = 0x5000;
        BtlActor_SetJumpDuration(&player->actor, 5);
    }
    if (player->actionTimer >= 0xF) {
        s16 weight = 0x16 - player->actionTimer;

        if (weight > 0) {
            func_020265d4(&player->actor.position.x, player->unk_144, (u16)weight);
        }
    }
    if (player->actionTimer == 0x14) {
        func_ov006_020e77f8(player, 1);
        if (func_ov006_020e7b58(player, 0x1C) != 0) {
            player->actor.zGravity = 0x800;
            func_ov006_020e7bf8(player, 0x40, -0x1E);
        }
    }
    player->actionTimer++;
    if (SpriteMgr_IsAnimationFinished(&player->sprite.sprite) != 0) {
        func_ov006_020e75bc(player, func_ov006_020e8a40);
    }
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, 0);
}

void func_ov006_020e8fa4(BtlPlayer03* player) {
    switch (player->actionStep) {
        case 0:
            if (player->actionTimer == 0) {
                if (func_ov006_020e79d4(player) == 0) {
                    func_ov006_020e75bc(player, func_ov006_020e8a40);
                    return;
                }
                func_ov006_020e7a9c(player, 0x20, 0x20);
                BtlSprite_SetAnimFromTable(&player->sprite, 0x16, 1);
                player->actionTimer = BEAT_TIMING(11, 15);
            }
            if (player->actionTimer > 0) {
                func_020265d4(&player->actor.position.x, player->unk_144, (u16)player->actionTimer);
                func_020265d4(&player->actor.position.y, player->unk_148, (u16)player->actionTimer);
                func_02026590(&player->actor.position.z, player->unk_14C, (u16)player->actionTimer);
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
                BtlSprite_SetAnimFromTable(&player->sprite, 0x17, 1);
                func_ov006_020ea0e8(2);
                func_ov006_020e77f8(player, 0);
                func_ov006_020e7a9c(player, -8, -8);
                player->actionTimer = 3;
            }
            if (player->actionTimer > 0) {
                func_02026590(&player->actor.position.x, player->unk_144, (u16)player->actionTimer);
                func_02026590(&player->actor.position.z, player->unk_14C, (u16)player->actionTimer);
                player->actionTimer--;
            }
            if (player->actionTimer == 1) {
                func_ov006_020e7afc(player, 0x1D);
            }
            if (player->actionTimer <= 0) {
                player->actionStep++;
                player->actionTimer = 0;
            }
            player->actor.zVelocity = 0;
            break;
        case 2:
            if (player->actionTimer == 0) {
                BtlSprite_SetAnimFromTable(&player->sprite, 0x18, 1);
                func_ov006_020e7a9c(player, 0x28, 0);
                BtlActor_SetJumpDuration(&player->actor, 0xF);
                player->actionTimer = 0xF;
            }
            if (player->actionTimer > 0) {
                func_020265d4(&player->actor.position.x, player->unk_144, (u16)player->actionTimer);
                player->actionTimer--;
            }
            if (player->actionTimer <= 0) {
                player->actionStep++;
                player->actionTimer = 0;
            }
            break;
        case 3:
            if (player->actionTimer == 0) {
                BtlSprite_SetAnimFromTable(&player->sprite, 0x19, 0);
                player->actionTimer++;
            }
            player->actor.zVelocity = 0;
            break;
    }
    if (player->actionStep >= 2) {
        func_ov006_020e7dec(player, 1, 0);
    }
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
}

void func_ov006_020e92a0(BtlPlayer03* player) {
    switch (player->actionStep) {
        case 0:
            if (player->actionTimer == 0) {
                if (func_ov006_020e79d4(player) == 0) {
                    func_ov006_020e75bc(player, func_ov006_020e8a40);
                    return;
                }
                func_ov006_020e7a9c(player, 0x64, 0x32);
                BtlSprite_SetAnimFromTable(&player->sprite, 0x1A, 1);
                player->actionTimer = BEAT_TIMING(18, 25);
            }
            if (player->actionTimer > 0) {
                func_020265d4(&player->actor.position.x, player->unk_144, (u16)player->actionTimer);
                func_020265d4(&player->actor.position.y, player->unk_148, (u16)player->actionTimer);
                func_02026590(&player->actor.position.z, player->unk_14C, (u16)player->actionTimer);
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
                BtlSprite_SetAnimFromTable(&player->sprite, 0x1B, 1);
                func_ov006_020e7a9c(player, -8, -8);
                player->actionTimer = 6;
            }
            if (player->actionTimer == 4) {
                func_ov006_020ea0e8(2);
            }
            if (player->actionTimer > 0) {
                func_02026590(&player->actor.position.x, player->unk_144, (u16)player->actionTimer);
                func_02026590(&player->actor.position.z, player->unk_14C, (u16)player->actionTimer);
                player->actionTimer--;
            }
            if (player->actionTimer == 1) {
                func_ov006_020e77f8(player, 1);
                if (func_ov006_020e7b58(player, 0x1E) != 0) {
                    func_ov006_020e7bf8(player, 0xC, -8);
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
                BtlSprite_SetAnimFromTable(&player->sprite, 0x1C, 1);
                func_ov006_020e7a9c(player, 0x40, 0);
                BtlActor_SetJumpDuration(&player->actor, 0x14);
                player->actionTimer = BEAT_TIMING(15, 20);
            }
            if (player->actionTimer > 0) {
                func_020265d4(&player->actor.position.x, gBattle->stages[1].centerX, (u16)player->actionTimer);
                func_020265d4(&player->actor.position.y, gBattle->stages[1].centerY, (u16)player->actionTimer);
                player->actionTimer--;
            }
            if (player->actionTimer <= 0) {
                func_ov006_020e75bc(player, func_ov006_020e8a40);
            }
            break;
    }
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
}

void func_ov006_020e959c(BtlPlayer03* player) {
    switch (player->actionStep) {
        case 0:
            if (player->actionTimer == 0) {
                BtlSprite_SetAnimFromTable(&player->sprite, 0x23, 1);
                BtlSe_PlayAtSubX(0x3DC, player->actor.position.x);
                player->actionTimer++;
            }
            if (SpriteMgr_IsAnimationFinished(&player->sprite.sprite) != 0) {
                player->actionStep++;
                player->actionTimer = 0;
            }
            break;
        case 1:
            if (player->actionTimer == 0) {
                BtlCmdQueue_SetPartnerJumping(1);
                BtlCmdQueue_SetPartnerReady(1);
                BtlSprite_SetAnimFromTable(&player->sprite, 0x24, 0);
                BtlActor_SetJumpDuration(&player->actor, 0x22);
                player->actionTimer = BEAT_TIMING(20, 28);
            }
            if (player->actionTimer <= 0x14) {
                BtlSprite_SetAnimFromTable(&player->sprite, 0x25, 1);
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
            func_ov006_020e75bc(player, func_ov006_020e9920);
            break;
    }
    BtlStage_SetCameraTarget(1, gBattle->stages[1].centerX, player->actor.position.y, player->actor.position.z);
}

void func_ov006_020e9758(BtlPlayer03* player) {
    if (player->actionTimer == 0) {
        BtlSe_PlayAtSubX(0x180, player->actor.position.x);
        player->actor.flags |= 8;
        BtlSprite_SetAnimFromTable(&player->sprite, 0x1D, 1);
        BtlSprite_Restart(&player->sprite);
        player->actionTimer = 0x1E;
    }
    player->actionTimer--;
    if (player->actionTimer > 0) {
        return;
    }
    player->actor.flags &= ~8;
    player->unk_15E = 5;
    func_ov006_020e75bc(player, func_ov006_020e87b4);
}

void func_ov006_020e97f0(BtlPlayer03* player) {
    switch (player->actionStep) {
        case 0:
            if (player->actionTimer == 0) {
                BtlSe_PlayAtSubX(0x180, player->actor.position.x);
                BtlCmdQueue_SetPartnerJumping(1);
                BtlSprite_SetAnimFromTable(&player->sprite, 0x1E, 1);
                player->actionTimer++;
            }
            if (SpriteMgr_IsAnimationFinished(&player->sprite.sprite) != 0) {
                player->actionStep++;
                player->actionTimer = 0;
            }
            break;
        case 1:
            if (player->actionTimer == 0) {
                BtlSprite_SetAnimFromTable(&player->sprite, 0x1F, 1);
                BtlActor_SetJumpDuration(&player->actor, 0x20);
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
                func_ov006_020e75bc(player, func_ov006_020e9920);
            }
            break;
    }
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
}

void func_ov006_020e9920(BtlPlayer03* player) {
    if (player->actionTimer == 0) {
        BtlSprite_SetAnimFromTable(&player->sprite, 0x20, 0);
        player->actionTimer = BEAT_TIMING(30, 22);
    }
    player->actionTimer--;
    if (player->actionTimer <= 0) {
        func_ov006_020e75bc(player, func_ov006_020e99b4);
        return;
    }
    player->actor.zVelocity = 0;
    func_ov006_020e7dec(player, 1, 1);
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
}

void func_ov006_020e99b4(BtlPlayer03* player) {
    switch (player->actionStep) {
        case 0:
            BtlCmdQueue_SetPartnerJumping(0);
            BtlSprite_SetAnimFromTable(&player->sprite, 0x21, 1);
            player->actionStep++;
            break;
        case 1:
            if (player->actor.position.z >= 0) {
                player->actionStep++;
            }
            break;
        case 2:
            if (player->actionTimer == 0) {
                BtlSe_PlayAtSubX(0x180, player->actor.position.x);
                BtlSprite_SetAnimFromTable(&player->sprite, 0x22, 1);
                player->actionTimer++;
            }
            if (SpriteMgr_IsAnimationFinished(&player->sprite.sprite) != 0) {
                func_ov006_020e75bc(player, func_ov006_020e87b4);
            }
            break;
    }
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
}

s32 func_ov006_020e9a90(TaskPool* pool, Task* task, void* args) {
    BtlPlayer03* player = task->data;

    MI_CpuSet(player, 0, sizeof(BtlPlayer03));
    BtlActor_Init(&player->actor, 0);
    gBattle->partner           = &player->actor;
    player->flags13C           = 0;
    player->unk_150            = 0;
    player->unk_154            = 0;
    player->gaugeState         = 0;
    player->unk_15E            = 0;
    player->gaugeTimer         = 0;
    player->unk_15A            = 0;
    player->unk_15C            = 0;
    player->actor.isFlipped    = 0;
    player->actor.position.x   = gBattle->stages[1].centerX;
    player->actor.position.y   = gBattle->stages[1].centerY;
    player->actor.position.z   = 0;
    player->actor.zGravity     = 0x800;
    player->actor.radius       = 0xC;
    player->actor.height       = 0x30;
    player->actor.centerHeight = 0x18;
    player->actor.attack       = BtlMgr_GetAttack(1);
    player->actor.defense      = BtlMgr_GetDefense(1);
    if (BtlAbility_IsActiveForPartner(1) != 0) {
        player->actor.attack += (s16)BtlAbility_GetPartnerValue(1);
    }
    if (BtlAbility_IsActiveForPartner(2) != 0) {
        player->actor.defense += (s16)BtlAbility_GetPartnerValue(2);
    }
    player->actor.baseArgs.power = player->actor.attack;
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
    func_ov006_020e75bc(player, func_ov006_020e7e60);
    func_ov006_020e75d4(player);
    return 1;
}

s32 func_ov006_020e9bdc(TaskPool* pool, Task* task, void* args) {
    BtlPlayer03* player = task->data;

    if (gBattle->flags & BATTLE_FLAG_ACTORS_FROZEN) {
        return 1;
    }
    switch (BtlActor_PopPendingCommand(&player->actor)) {
        default:
            break;
        case 1:
            if (!(player->flags13C & 0x8000) && (BtlAbility_IsActiveForPartner(0x37) != 0)) {
                player->actor.zVelocity = -0x3800;
                func_ov006_020e75bc(player, func_ov006_020e8038);
            } else {
                func_ov006_020e75bc(player, func_ov006_020e7eb4);
            }
            break;
        case 2:
            if (player->flags13C & 0x8000) {
                player->actor.zVelocity = 0;
                func_ov006_020e75bc(player, func_ov006_020e7eb4);
            } else if (!(player->actor.flags & 0x20000) && !(player->actor.flags & 0x4000) &&
                       (BtlAbility_IsActiveForPartner(0x36) != 0))
            {
                player->actor.zVelocity = 0;
                func_ov006_020e75bc(player, func_ov006_020e7eb4);
            } else {
                func_ov006_020e75bc(player, func_ov006_020e8038);
            }
            break;
        case 9:
            func_ov006_020e75bc(player, func_ov006_020e84b8);
            break;
        case 3:
            func_ov006_020e75bc(player, func_ov006_020e85f0);
            break;
        case 8:
            func_ov006_020e75bc(player, func_ov006_020e8690);
            break;
    }
    if (player->unk_15E > 0) {
        player->unk_15E--;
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
    func_ov006_020e7684(player);
    return 1;
}

s32 func_ov006_020e9dbc(TaskPool* pool, Task* task, void* args) {
    BtlPlayer03* player = task->data;

    BtlActor_Render(&player->actor, &player->sprite);
    if (!(player->flags13C & 0x8000)) {
        BtlHit_DrawSparkOnActor(&player->hitEffect, &player->actor);
    }
    return 1;
}

s32 func_ov006_020e9df4(TaskPool* pool, Task* task, void* args) {
    BtlPlayer03* player = task->data;

    BtlSprite_Release(&player->sprite);
    BtlSprite_Release(&player->hitEffect);
    return 1;
}

s32 func_ov006_020e9e14(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages stages = data_ov006_020f07ac;

    if (BtlMgr_IsStageFrozen(stage) != 0) {
        return 1;
    }
    return stages.iter[stage](pool, task, args);
}
