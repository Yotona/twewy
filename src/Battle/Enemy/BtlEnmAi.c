#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlCollision.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlEnmGroup.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BossExp1.h"
#include "Battle/Enemy/Tasks/BtlEff_SideMove.h"
#include "Battle/Psych/BtlAbility.h"
#include "Battle/Tasks/BtlCutIn.h"
#include "Battle/Tasks/BtlEff.h"
#include "Battle/Tasks/BtlPrizeItem.h"
#include "Engine/Core/Memory.h"
#include "Engine/Core/OamMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/Math/Random.h"
#include "Engine/Math/Rect.h"
#include "Engine/Resources/TexVram.h"
#include "Engine/Sound/SndMgr.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "Field/FieldRegion.h"
#include "FixedPoint.h"
#include "Save/Savefile.h"
#include "SpriteMgr.h"

#include <nitro/fx.h>
#include <nitro/mi/cpumem.h>

/// Sound effects a noise group plays; 1388 means none.
typedef struct BtlEnmGroupSounds {
    /* 0x0 */ s32 entrance;
    /* 0x4 */ s32 hurt;
    /* 0x8 */ s32 death;
} BtlEnmGroupSounds; // Size: 0xC

static s32 BtlEnmAi_IsBusySub(BattleEnemyActor* actor);
static s32 BtlEnmAi_IsBusyMain(BattleEnemyActor* actor);

static const BtlEnmGroupSounds BtlEnmAi_GroupSounds[61] = {
    {1388,  399,  401},
    { 385,  392,  393},
    { 402,  409,  410},
    { 411,  416,  417},
    { 433,  425,  426},
    { 454,  455,  456},
    { 466,  468,  469},
    { 486,  487,  488},
    { 502,  503,  504},
    { 516,  518,  519},
    { 533,  534,  535},
    { 543,  545,  546},
    { 553,  554,  555},
    { 568,  570,  571},
    {1388,  579,  580},
    { 596,  597,  598},
    { 614,  615,  616},
    { 629,  630,  631},
    { 629,  630,  631},
    { 629,  630,  631},
    { 629,  630,  631},
    { 629,  630,  631},
    { 629,  630,  631},
    { 629,  630,  631},
    { 629,  630,  631},
    { 629,  630,  631},
    { 629,  630,  631},
    { 629,  630,  631},
    { 629,  630,  631},
    { 629,  630,  631},
    { 663, 1388, 1388},
    { 642,  643,  644},
    {1388,  425,  426},
    {1388,  441,  442},
    {1388, 1388, 1388},
    { 754, 1388, 1388},
    { 754, 1388, 1388},
    { 754, 1388, 1388},
    { 754, 1388, 1388},
    { 754, 1388, 1388},
    { 754, 1388, 1388},
    { 754, 1388, 1388},
    { 754, 1388, 1388},
    { 726, 1388, 1388},
    { 726, 1388, 1388},
    { 749, 1388, 1388},
    { 750, 1388, 1388},
    { 749, 1388, 1388},
    {1388, 1388,  709},
    {1388, 1388, 1388},
    {1388, 1388, 1388},
    {1388, 1388, 1388},
    {1388, 1388, 1388},
    { 695, 1388, 1388},
    { 772, 1388, 1388},
    { 670, 1388, 1388},
    { 670, 1388, 1388},
    { 684, 1388, 1388},
    { 684, 1388, 1388},
    { 357, 1388, 1388},
    {1388, 1388, 1388},
};

s32 BtlEnmAi_MainAttackers[10];
s32 BtlEnmAi_SubAttackers[10];

/// Initialises an empty noise slot: no group, 1 HP and no hit effects.
void BtlEnmAi_InitEmpty(BattleNoiseActor* actor) {
    MI_CpuSet(actor, 0, sizeof(actor->base));
    BtlActor_Init(&actor->base.actor, ACTOR_KIND_ENEMY);
    actor->base.actor.flags |= ACTOR_FLAG_NO_HIT_EFFECT;
    actor->base.actor.maxHp     = 1;
    actor->base.actor.currentHp = 1;
    actor->base.group           = 60;
    actor->base.unk_192         = 100;
    actor->base.unk_194         = 100;
    actor->base.flags196.raw    = (u16)((actor->base.flags196.raw & ~1) | 1);
    actor->base.flags196.raw    = (u16)(actor->base.flags196.raw | 0x3C);
    actor->base.scaleX          = 0x1000;
    actor->base.scaleY          = 0x1000;
}

static void func_ov003_020c4264(BattleEnemyActor* actor) {}

/// Restores the sprite's own palette.
void BtlEnmAi_ResetPalette(BattleNoiseActor* actor) {
    BtlSprite_SetPaletteMode(&actor->base.sprite, BTL_SPRITE_PALETTE_OWN);
}

void BtlEnmAi_ResetState(BattleEnemyActor* actor) {
    BtlEnmMgr_ResetState(actor);
}

static void BtlEnmAi_ResetLook(BattleEnemyActor* actor) {
    actor->actor.flags &= ~ACTOR_FLAG_HIDDEN;
    if (actor->sprite.paletteMode == BTL_SPRITE_PALETTE_FLASH) {
        BtlSprite_SetPaletteMode(&actor->sprite, BTL_SPRITE_PALETTE_OWN);
    }
    actor->flags18C &= ~1;
    actor->scaleX = 0x1000;
    actor->scaleY = 0x1000;
}

void BtlEnmAi_ClearHitSource(BattleNoiseActor* actor) {
    MI_CpuSet(&actor->base.actor.hit.sourceX, 0, 8);
}

/// Rolls `base + rand(range)` from the actor's per-screen timing pair.
s16 BtlEnmAi_RollIdleTime(BattleEnemyActor* actor) {
    if (BtlEnmMgr_IsSubScreen(&actor->sprite)) {
        return actor->subIdleBase + RNG_Next(actor->subIdleRange);
    }
    return actor->idleBase + RNG_Next(actor->idleRange);
}

/// Rolls the actor's per-screen percentage chance.
s32 BtlEnmAi_RollAttack(BattleEnemyActor* actor) {
    if (BtlEnmMgr_IsSubScreen(&actor->sprite)) {
        if (RNG_Next(100) < actor->subAttackChance) {
            return 1;
        }
        return 0;
    }
    if (RNG_Next(100) < actor->attackChance) {
        return 1;
    }
    return 0;
}

/// Fills the sprite-load template `anim` from the actor's load parameters.
// Nonmatching: the compiled body is longer than the original.
void BtlEnmAi_FillSpriteAnim(BattleEnemyActor* actor, BattleSpriteAnimation* anim) {
    const BattleSpriteDesc* params = BtlEnmMgr_GetSpriteDesc(actor);
    const BattleSpriteAnim* entry;

    BtlSprite_InitAnim(&anim->anim, actor->sprite.sprite.bits_0_1, params->iden);
    entry                 = &params->table[params->entry];
    anim->anim.bits_10_11 = 1;
    anim->anim.unk_1C     = entry->charDataIndex;
    anim->anim.unk_1E     = params->charTiles << 5;
    anim->anim.unk_26     = entry->cellDataIndex;
    anim->anim.unk_28     = entry->animDataIndex;
    anim->anim.unk_20     = params->paletteEntry;
    anim->anim.animIndex  = entry->animIndex + 1;
    anim->animTable       = params->table;
}

/// Same as `BtlEnmAi_FillSpriteAnim`, but loading the sprite directly instead of from its table.
// Nonmatching: the compiled body is longer than the original.
static void BtlEnmAi_FillSpriteAnimDirect(BattleNoiseActor* actor, BattleSpriteAnimation* anim) {
    const BattleSpriteDesc* params = BtlEnmMgr_GetSpriteDesc(&actor->base);
    const BattleSpriteAnim* entry  = &params->table[params->entry];

    BtlSprite_InitAnim(&anim->anim, actor->base.sprite.sprite.bits_0_1, params->iden);
    anim->anim.bits_10_11 = 0;
    anim->anim.unk_1C     = entry->charDataIndex;
    anim->anim.unk_26     = entry->cellDataIndex;
    anim->anim.unk_28     = entry->animDataIndex;
    anim->anim.unk_20     = params->paletteEntry;
    anim->anim.animIndex  = entry->animIndex + 1;
    anim->animTable       = NULL;
}

static s32 func_ov003_020c44a4(BattleEnemyActor* actor) {
    return 1;
}

/// Loads the main sprite; returns the sprite-load result (0 on failure).
s32 BtlEnmAi_LoadSubSprite(BattleEnemyActor* actor) {
    BattleSpriteAnimation anim;
    s32                   result;

    BtlEnmAi_FillSpriteAnim(actor, &anim);
    anim.anim.bits_0_1 = 1;
    result             = BtlSprite_Load(&actor->sprite, &anim);
    if (result == 0) {
        return 0;
    }
    func_ov003_020c4264(actor);
    BtlHit_LoadSparkForActor(1, &actor->subSprite, &actor->actor);
    BtlEnmAi_AddToSubList(actor);
    func_ov003_020c44a4(actor);
    return result;
}

/// Loads the main sprite and seeds the actor's motion track.
s32 BtlEnmAi_LoadMainSprite(BattleEnemyActor* actor) {
    BattleEnemyParams*    params = BtlEnmMgr_GetParams(actor);
    BattleSpriteAnimation anim;
    s32                   result;

    BtlEnmAi_FillSpriteAnim(actor, &anim);
    anim.anim.bits_0_1 = 0;
    result             = BtlSprite_Load(&actor->sprite, &anim);
    if (result == 0) {
        return 0;
    }
    BtlHit_LoadSparkForActor(0, &actor->subSprite, &actor->actor);
    BtlEnmAi_AddToMainList(actor);
    BtlCollision_Add(&actor->collider, 1, params->collisionRadius, params->collisionHeight);
    func_ov003_020c44a4(actor);
    return result;
}

/// Same as `BtlEnmAi_LoadMainSprite`, loading the sprite directly instead of from its table.
s32 BtlEnmAi_LoadMainSpriteDirect(BattleNoiseActor* actor) {
    BattleEnemyParams*    params = BtlEnmMgr_GetParams(&actor->base);
    BattleSpriteAnimation anim;
    s32                   result;

    BtlEnmAi_FillSpriteAnimDirect(actor, &anim);
    anim.anim.bits_0_1 = 0;
    result             = BtlSprite_Load(&actor->base.sprite, &anim);
    if (result == 0) {
        return 0;
    }
    BtlHit_LoadSparkForActor(0, &actor->base.subSprite, &actor->base.actor);
    BtlEnmAi_AddToMainList(&actor->base);
    BtlCollision_Add(&actor->base.collider, 1, params->collisionRadius, params->collisionHeight);
    func_ov003_020c44a4(&actor->base);
    return result;
}

void BtlEnmAi_UpdateSub(BattleEnemyActor* actor) {
    BtlActor_UpdateEffects(1, &actor->actor);
    if (actor->actor.zGravity == 0) {
        actor->actor.zVelocity = 0;
    }
    BtlActor_UpdatePhysics(&actor->actor);
    BtlSprite_Update(&actor->sprite);
    BtlSprite_Update(&actor->subSprite);
}

// Nonmatching: the compiled body is longer than the original.
void BtlEnmAi_UpdateMain(BattleEnemyActor* actor) {
    s16 half;

    BtlActor_UpdateEffects(0, &actor->actor);
    if (actor->actor.zGravity == 0) {
        actor->actor.zVelocity = 0;
    }
    BtlActor_UpdatePhysics(&actor->actor);
    if ((actor->flags18C & 4) == 0 && (actor->collider.flags)) {
        BtlCollision_ApplyPush(&actor->collider, &actor->actor.position.x, &actor->actor.position.y, &actor->actor.position.z);
    }
    if (BtlEnmAi_IsHeld(actor) == 0) {
        if (actor->actor.flags & ACTOR_FLAG_UNCLAMPED_X) {
            s16 v = actor->actor.radius;
            BtlStage_ClampYToFloor(&actor->actor.position.y, I2F(v / 2), actor->actor.position.x);
        } else {
            s16 v = actor->actor.radius;
            BtlStage_ClampToFloor(&actor->actor.position.x, &actor->actor.position.y, I2F(v), I2F(v / 2));
        }
    }
    half = 0;
    BtlCollision_SetPosition(&actor->collider, actor->actor.position.x, actor->actor.position.y, actor->actor.position.z);
    BtlSprite_Update(&actor->sprite);
    BtlSprite_Update(&actor->subSprite);
}

/// Registers (or re-budgets) the sprite's OAM affine group from the actor's scale fields.
// Nonmatching: the compiled body is longer than the original.
void BtlEnmAi_UpdateAffine(BattleEnemyActor* actor) {
    s32 scaleX = actor->scaleX;
    s32 flip;

    if ((scaleX != 0x1000) || (actor->scaleY != 0x1000)) {
        flip = (actor->sprite.flags & BTL_SPRITE_FLAG_FLIPPED) ? 1 : 0;
        actor->sprite.sprite.unk_0A.raw =
            (u16)((actor->sprite.sprite.unk_0A.raw & ~0x3E0) |
                  ((u32)(u16)OamMgr_AllocAffineGroup(&g_OamMgr[actor->sprite.sprite.bits_0_1], 0U, scaleX, actor->scaleY, flip)
                   << 0x1B) >>
                      22);
        actor->sprite.sprite.unk_0A.raw = (u16)((actor->sprite.sprite.unk_0A.raw & ~1) | 1);
        actor->sprite.sprite.unk_0A.raw = (u16)(actor->sprite.sprite.unk_0A.raw & ~2);
        return;
    }
    actor->sprite.sprite.unk_0A.raw &= ~0x3E0;
    actor->sprite.sprite.unk_0A.raw &= ~1;
    if (actor->sprite.flags & BTL_SPRITE_FLAG_FLIPPED) {
        BtlSprite_SetFlip(&actor->sprite, 1);
    } else {
        BtlSprite_SetFlip(&actor->sprite, 0);
    }
}

/// True while the actor is hidden or either scale is (nearly) zero.
s32 BtlEnmAi_IsInvisible(BattleEnemyActor* actor) {
    s32 scale;

    if (actor->flags18C & 1) {
        return 1;
    }
    scale = actor->scaleX;
    if (scale < 0) {
        scale = -scale;
    }
    if (scale < 16) {
        return 1;
    }
    scale = actor->scaleY;
    if (scale < 0) {
        scale = -scale;
    }
    if (scale < 16) {
        return 1;
    }
    return 0;
}

void BtlEnmAi_RenderNoise(void* arg) {
    BattleNoiseActor* actor = arg;

    if (BtlEnmAi_IsInvisible(&actor->base)) {
        return;
    }
    BtlEnmAi_UpdateAffine(&actor->base);
    BtlActor_Render(&actor->base.actor, &actor->base.sprite);
    BtlHit_DrawSparkOnActor(&actor->base.subSprite, &actor->base.actor);
}

void BtlEnmAi_Render(BattleEnemyActor* actor) {
    s32 flags = actor->actor.flags;

    if (flags & ACTOR_FLAG_TOUCHED) {
        actor->actor.flags = flags & ~ACTOR_FLAG_TOUCHED;
    }
    if (BtlEnmAi_IsInvisible(actor)) {
        return;
    }
    BtlEnmAi_UpdateAffine(actor);
    BtlActor_Render(&actor->actor, &actor->sprite);
    BtlHit_DrawSparkOnActor(&actor->subSprite, &actor->actor);
}

void BtlEnmAi_ReleaseNoise(void* arg) {
    BattleNoiseActor* actor = arg;

    BtlEnmAi_ReleaseSubAttackSlot(&actor->base);
    BtlEnmAi_RemoveFromSubList(&actor->base);
    BtlEnmAi_ResetPalette(actor);
    BtlSprite_Release(&actor->base.sprite);
    BtlSprite_Release(&actor->base.subSprite);
}

void BtlEnmAi_ReleaseMain(BattleEnemyActor* actor) {
    BtlEnmAi_ReleaseMainAttackSlot(actor);
    BtlEnmAi_RemoveFromMainList(actor);
    BtlSprite_Release(&actor->sprite);
    BtlSprite_Release(&actor->subSprite);
    BtlCollision_Remove(&actor->collider);
}

void BtlEnmAi_AddToList(BattleEnemyActor* actor) {
    if (BtlEnmMgr_IsSubScreen(&actor->sprite)) {
        BtlEnmAi_AddToSubList(actor);
        return;
    }
    BtlEnmAi_AddToMainList(actor);
}

void BtlEnmAi_AddToSubList(BattleEnemyActor* actor) {
    if (actor->flags18C & 2) {
        return;
    }
    actor->flags18C |= 2;
    BtlList_Append(&gBattle->enemiesSub, &actor->node, actor);
}

void BtlEnmAi_AddToMainList(BattleEnemyActor* actor) {
    if (actor->flags18C & 2) {
        return;
    }
    actor->flags18C |= 2;
    BtlList_Append(&gBattle->enemiesMain, &actor->node, actor);
}

void BtlEnmAi_RemoveFromList(BattleNoiseActor* actor) {
    if (BtlEnmMgr_IsSubScreen(&actor->base.sprite)) {
        BtlEnmAi_RemoveFromSubList(&actor->base);
        return;
    }
    BtlEnmAi_RemoveFromMainList(&actor->base);
}

s32 BtlEnmAi_RemoveFromSubList(BattleEnemyActor* actor) {
    if ((actor->flags18C & 2) == 0) {
        return 0;
    }
    actor->flags18C &= ~2;
    return BtlList_Remove(&gBattle->enemiesSub, &actor->node);
}

s32 BtlEnmAi_RemoveFromMainList(BattleEnemyActor* actor) {
    if ((actor->flags18C & 2) == 0) {
        return 0;
    }
    actor->flags18C &= ~2;
    return BtlList_Remove(&gBattle->enemiesMain, &actor->node);
}

/// Faces the main sprite towards (1) or away from (0) the sub screen.
void BtlEnmAi_SetFacing(BattleEnemyActor* actor, s32 flip) {
    if (flip) {
        BtlSprite_SetFlip(&actor->sprite, 1);
        actor->actor.isFlipped = 1;
        return;
    }
    BtlSprite_SetFlip(&actor->sprite, 0);
    actor->actor.isFlipped = 0;
}

void BtlEnmAi_FaceTarget(BattleEnemyActor* actor) {
    if (BtlEnmMgr_IsSubScreen(&actor->sprite)) {
        BtlEnmAi_FacePartner(actor);
        return;
    }
    BtlEnmAi_FacePlayer(actor);
}

s32 BtlEnmAi_FacePartner(BattleEnemyActor* actor) {
    if (actor->actor.position.x < gBattle->partner->position.x) {
        BtlEnmAi_SetFacing(actor, 1);
        return;
    }
    BtlEnmAi_SetFacing(actor, 0);
}

void BtlEnmAi_FacePlayer(BattleEnemyActor* actor) {
    if (actor->actor.position.x < gBattle->player->position.x) {
        BtlEnmAi_SetFacing(actor, 1);
        return;
    }
    BtlEnmAi_SetFacing(actor, 0);
}

void BtlEnmAi_FaceAwayFromPartner(BattleNoiseActor* actor) {
    if (actor->base.actor.position.x < gBattle->partner->position.x) {
        BtlEnmAi_SetFacing(&actor->base, 0);
        return;
    }
    BtlEnmAi_SetFacing(&actor->base, 1);
}

void BtlEnmAi_FaceAwayFromPlayer(BattleNoiseActor* actor) {
    if (actor->base.actor.position.x < gBattle->player->position.x) {
        BtlEnmAi_SetFacing(&actor->base, 0);
        return;
    }
    BtlEnmAi_SetFacing(&actor->base, 1);
}

void BtlEnmAi_FaceSubCentre(BattleEnemyActor* actor) {
    if (actor->actor.position.x < gBattle->stages[1].width / 2) {
        BtlEnmAi_SetFacing(actor, 1);
        return;
    }
    BtlEnmAi_SetFacing(actor, 0);
}

void BtlEnmAi_FaceMainCentre(BattleEnemyActor* actor) {
    if (actor->actor.position.x < gBattle->stages[0].width / 2) {
        BtlEnmAi_SetFacing(actor, 1);
        return;
    }
    BtlEnmAi_SetFacing(actor, 0);
}

void BtlEnmAi_TurnAround(BattleEnemyActor* actor) {
    if (actor->sprite.flags & BTL_SPRITE_FLAG_FLIPPED) {
        BtlEnmAi_SetFacing(actor, 0);
        return;
    }
    BtlEnmAi_SetFacing(actor, 1);
}

/// Plays a noise sound effect at the actor; 1388 means none.
void BtlEnmAi_PlaySe(BattleEnemyActor* actor, s32 seIdx) {
    if (seIdx == 1388) {
        return;
    }
    BtlEnmMgr_PlaySe(actor->sprite.sprite.bits_0_1, seIdx, actor->actor.position.x);
}

/// Returns 1 if `value` is already in `table`.
static s32 BtlEnmAi_SlotsContain(s32 value, s32* table, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        if (value == table[i]) {
            return 1;
        }
    }
    return 0;
}

/// Stores `value` into the first free slot of `table`.
static s32 BtlEnmAi_SlotsAdd(s32 value, s32* table, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        if (table[i] == 0) {
            table[i] = value;
            return 1;
        }
    }
    return 0;
}

/// Clears every slot of `table` holding `value`.
static void BtlEnmAi_SlotsRemove(s32 value, s32* table, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        if (value == table[i]) {
            table[i] = 0;
        }
    }
}

void BtlEnmAi_HasFreeSubAttackSlot(void) {
    BtlEnmAi_SlotsContain(0, BtlEnmAi_SubAttackers, gBattleEnemyMgr->maxSubAttackers);
}

void BtlEnmAi_HasFreeMainAttackSlot(void) {
    BtlEnmAi_SlotsContain(0, BtlEnmAi_MainAttackers, gBattleEnemyMgr->maxMainAttackers);
}

static s32 BtlEnmAi_HasSubAttackSlot(s32 value) {
    BtlEnmAi_SlotsContain(value, BtlEnmAi_SubAttackers, gBattleEnemyMgr->maxSubAttackers);
}

static s32 BtlEnmAi_HasMainAttackSlot(s32 value) {
    return BtlEnmAi_SlotsContain(value, BtlEnmAi_MainAttackers, gBattleEnemyMgr->maxMainAttackers);
}

// Nonmatching: the compiled body is shorter than the original.
s32 BtlEnmAi_ClaimSubAttackSlot(s32 actor) {
    u8 partner = gBattle->partnerId;

    if ((partner) && (partner != 1) && (partner != 2)) {
        return 0;
    }
    if (BtlEnmAi_HasSubAttackSlot(actor)) {
        return 1;
    }
    return BtlEnmAi_SlotsAdd(actor, BtlEnmAi_SubAttackers, gBattleEnemyMgr->maxSubAttackers);
}

s32 BtlEnmAi_ClaimMainAttackSlot(s32 actor) {
    if (BtlEnmAi_HasMainAttackSlot(actor)) {
        return 1;
    }
    return BtlEnmAi_SlotsAdd(actor, BtlEnmAi_MainAttackers, gBattleEnemyMgr->maxMainAttackers);
}

void BtlEnmAi_ReleaseAttackSlot(BattleNoiseActor* actor) {
    if (BtlEnmMgr_IsSubScreen(&actor->base.sprite)) {
        BtlEnmAi_ReleaseSubAttackSlot(&actor->base);
        return;
    }
    BtlEnmAi_ReleaseMainAttackSlot(&actor->base);
}

/// Releases the actor's sub-screen attack slot.
void BtlEnmAi_ReleaseSubAttackSlot(BattleEnemyActor* actor) {
    BtlEnmAi_SlotsRemove((s32)actor, BtlEnmAi_SubAttackers, gBattleEnemyMgr->maxSubAttackers);
}

/// Releases the actor's main-screen attack slot.
void BtlEnmAi_ReleaseMainAttackSlot(BattleEnemyActor* actor) {
    BtlEnmAi_SlotsRemove((s32)actor, BtlEnmAi_MainAttackers, gBattleEnemyMgr->maxMainAttackers);
}

/// True if any actor on `list` has noise instance id `id`.
static s32 BtlEnmAi_ListHasGroup(s32 id, BattleList* list) {
    BattleNoiseActor* entry = BtlList_GetHead(list);

    while (entry) {
        if (entry->base.group == id) {
            return 1;
        }
        entry = BtlList_GetNext(&entry->base.node);
    }
    return 0;
}

void BtlEnmAi_SubListHasGroup(s32 group) {
    BtlEnmAi_ListHasGroup(group, &gBattle->enemiesSub);
}

void BtlEnmAi_MainListHasGroup(s32 group) {
    BtlEnmAi_ListHasGroup(group, &gBattle->enemiesMain);
}

/// Knocks the actor out: zero HP, defeat command, "defeated" flag.
static void BtlEnmAi_Knockout(BattleEnemyActor* actor) {
    actor->actor.currentHp = 0;
    BtlActor_SetPendingCommand(&actor->actor, ACTOR_CMD_DEFEAT);
    actor->actor.flags |= ACTOR_FLAG_DEFEATED;
}

void BtlEnmAi_Defeat(BattleEnemyActor* actor) {
    if (BtlEnmMgr_IsSubScreen(&actor->sprite)) {
        BtlEnmAi_DefeatSub(actor);
        return;
    }
    BtlEnmAi_DefeatMain(actor);
}

s32 BtlEnmAi_DefeatSub(BattleEnemyActor* actor) {
    if (actor->actor.flags & ACTOR_FLAG_DEFEATED) {
        return 0;
    }
    BtlEnmAi_Knockout(actor);
    BtlEnmAi_ReleaseSubAttackSlot(actor);
    if (actor->partner) {
        BtlEnmAi_Knockout(actor->partner);
        BtlEnmAi_ReleaseMainAttackSlot(actor->partner);
    }
    actor->actor.invincibleTimer = 5;
    gBattle->hitStopSubNext      = 5;
    return 1;
}

s32 BtlEnmAi_DefeatMain(BattleEnemyActor* actor) {
    if (actor->actor.flags & ACTOR_FLAG_DEFEATED) {
        return 0;
    }
    BtlEnmAi_Knockout(actor);
    BtlEnmAi_ReleaseMainAttackSlot(actor);
    if (actor->partner) {
        BtlEnmAi_Knockout(actor->partner);
        BtlEnmAi_ReleaseSubAttackSlot(actor->partner);
    }
    actor->actor.invincibleTimer = 5;
    gBattle->hitStopMainNext     = 5;
    return 1;
}

void BtlEnmAi_DefeatAll(void) {
    BattleNoiseActor* entry;
    BattleNoiseActor* next;

    entry = BtlList_GetHead(&gBattle->enemiesMain);
    while (entry) {
        BtlEnmAi_DefeatMain(&entry->base);
        entry = BtlList_GetNext(&entry->base.node);
    }
    next = BtlList_GetHead(&gBattle->enemiesSub);
    while (next) {
        BtlEnmAi_DefeatSub(&next->base);
        next = BtlList_GetNext(&next->base.node);
    }
}

/// Pushes the actor's hit effects to the combo counters.
void BtlEnmAi_GrantRewards(BattleEnemyActor* actor) {
    if (gSaveData.unk_3130 == 1) {
        return;
    }
    BtlMgr_GainExp(actor->sprite.sprite.bits_0_1, actor->exp);
    BtlMgr_GainPP(actor->sprite.sprite.bits_0_1, actor->pp);
    if (BtlMgr_HasAbility(actor->sprite.sprite.bits_0_1, 29)) {
        return;
    }
    func_ov003_020bb580(actor);
}

/// Nudges the actor one eighth of the way towards (x, y), clamped to +/-0x8000.
void BtlEnmAi_EaseTowards(BattleNoiseActor* actor, s32 x, s32 y) {
    s32 stepX = (x - actor->base.actor.position.x) / 8;
    s32 stepY = (y - actor->base.actor.position.y) / 8;

    if (stepX > 0x8000) {
        stepX = 0x8000;
    } else if (stepX < -0x8000) {
        stepX = -0x8000;
    }
    if (stepY > 0x8000) {
        stepY = 0x8000;
    } else if (stepY < -0x8000) {
        stepY = -0x8000;
    }
    actor->base.actor.position.x += stepX;
    actor->base.actor.position.y += stepY;
}

/// True if the actor and its partner swapped sides of the sub-screen centre.
s32 BtlEnmAi_HasCrossedCentre(BattleEnemyActor* actor) {
    s32 centre = gBattle->stages[1].width / 2;
    s32 x      = actor->actor.position.x;
    s32 lower  = centre - 0x10000;

    if ((x < lower) && (actor->homeX > centre + 0x10000)) {
        return 1;
    }
    if ((x > centre + 0x10000) && (actor->homeX < lower)) {
        return 1;
    }
    return 0;
}

/// True if the actor's box does not overlap any actor on the sub-screen list.
// Nonmatching: the compiled body is longer than the original.
static s32 BtlEnmAi_IsSpotFree(BattleEnemyActor* actor, s32 x, s32 y) {
    s32               hitbox[4];
    s32               other[4];
    s32               result;
    BattleNoiseActor* entry;
    s16               width;
    s16               width2;

    width     = actor->actor.radius;
    hitbox[3] = FX32_CONVERT(width);
    hitbox[2] = FX32_CONVERT(width) * 2;
    hitbox[1] = y - FX32_CONVERT(width) / 2;
    hitbox[0] = x - FX32_CONVERT(width);

    entry = BtlList_GetHead(&gBattle->enemiesSub);
    while (entry) {
        width2   = entry->base.actor.radius;
        other[3] = FX32_CONVERT(width2);
        other[2] = FX32_CONVERT(width2) * 2;
        other[1] = entry->base.homeY - FX32_CONVERT(width2) / 2;
        other[0] = entry->base.homeX - FX32_CONVERT(width2);
        if (Rect_Intersect(&result, hitbox, other)) {
            return 0;
        }
        entry = BtlList_GetNext(&entry->base.node);
    }
    return 1;
}

/// Counts the sub-screen noise, and how many of them are taller than 64.
static void BtlEnmAi_CountSubNoise(s32* over, s32* total) {
    BattleNoiseActor* entry;

    *over  = 0;
    *total = 0;
    entry  = BtlList_GetHead(&gBattle->enemiesSub);
    while (entry) {
        if (entry->base.actor.height > 64) {
            (*over)++;
        }
        (*total)++;
        entry = BtlList_GetNext(&entry->base.node);
    }
}

/// Picks a random sub-screen spot: x towards one side, y further back the more tall noise crowd the screen.
// Nonmatching: the compiled body is shorter than the original.
static void BtlEnmAi_PickSubSpot(BattleEnemyActor* actor, s32* outX, s32* outY, u16 side) {
    s32 over;
    s32 total;
    s32 maxSpeed;
    s32 minSpeed;
    s32 speed;
    s32 centre;
    s32 size;
    u16 flags196;

    if (side) {
        maxSpeed = (gBattle->stages[1].width / 4) >> 12;
    } else {
        maxSpeed = (gBattle->stages[1].width / 4 * 3) >> 12;
    }
    flags196 = actor->flags196.raw;
    if ((((u32)flags196 << 25) >> 31) && (((u32)flags196 << 24) >> 31) == 0) {
        if (side) {
            *outX = FX32_CONVERT(maxSpeed + RNG_Next(20));
        } else {
            *outX = FX32_CONVERT(maxSpeed - RNG_Next(20));
        }
    } else if ((((u32)flags196 << 25) >> 31) == 0 && (((u32)actor->flags196.raw << 24) >> 31)) {
        if (side) {
            *outX = FX32_CONVERT(maxSpeed - RNG_Next(20));
        } else {
            *outX = FX32_CONVERT(maxSpeed + RNG_Next(20));
        }
    } else {
        *outX = FX32_CONVERT((maxSpeed + RNG_Next(40)) - 20);
    }

    BtlEnmAi_CountSubNoise(&over, &total);
    size     = gBattle->stages[1].height;
    centre   = actor->actor.radius / 2;
    speed    = ((size * over) / total) >> 12;
    minSpeed = size >> 12;
    if (speed < centre) {
        speed = centre;
    }
    if (speed > minSpeed) {
        speed = minSpeed;
    }
    if (actor->actor.height > 64) {
        *outY = (centre + RNG_Next((speed - centre) + 1)) << 12;
        return;
    }
    *outY = (speed + RNG_Next((minSpeed - speed) + 1)) << 12;
}

s32 BtlEnmAi_FindSubSpot(BattleNoiseActor* actor, s32* outX, s32* outY) {
    s32 attempts = 0;

    while (TRUE) {
        BtlEnmAi_PickSubSpot(&actor->base, outX, outY, RNG_Next(2));
        if (BtlEnmAi_IsSpotFree(&actor->base, *outX, *outY)) {
            return 1;
        }
        attempts++;
        if (attempts >= 100) {
            return 0;
        }
    }
}

s32 BtlEnmAi_FindSubSpotOnSide(BattleNoiseActor* actor, s32* outX, s32* outY, u16 side) {
    s32 attempts = 0;

    while (TRUE) {
        BtlEnmAi_PickSubSpot(&actor->base, outX, outY, side);
        if (BtlEnmAi_IsSpotFree(&actor->base, *outX, *outY)) {
            return 1;
        }
        attempts++;
        if (attempts >= 100) {
            return 0;
        }
    }
}

// Nonmatching: the compiled body is longer than the original.
s32 BtlEnmAi_FindSubSpotFromHome(BattleEnemyActor* actor, s32* out) {
    s32 attempts = 0;
    u16 dir;

    while (TRUE) {
        dir = actor->homeX > gBattle->stages[1].width / 2;
        BtlEnmAi_PickSubSpot(actor, out, out + 1, dir);
        if (BtlEnmAi_IsSpotFree(actor, out[0], out[1])) {
            return 1;
        }
        attempts++;
        if (attempts >= 100) {
            return 0;
        }
    }
}

s32 BtlEnmAi_IsBusy(BattleEnemyActor* actor) {
    if (BtlEnmMgr_IsSubScreen(&actor->sprite)) {
        return BtlEnmAi_IsBusySub(actor);
    }
    return BtlEnmAi_IsBusyMain(actor);
}

static s32 BtlEnmAi_IsBusySub(BattleEnemyActor* actor) {
    return actor->actor.flags & (ACTOR_FLAG_STAGGERED | ACTOR_FLAG_DEFEATED | ACTOR_FLAG_LAUNCHED);
}

static s32 BtlEnmAi_IsBusyMain(BattleEnemyActor* actor) {
    return actor->actor.flags &
           (ACTOR_FLAG_STAGGERED | ACTOR_FLAG_DEFEATED | ACTOR_FLAG_HELD | ACTOR_FLAG_THROWN | ACTOR_FLAG_LAUNCHED);
}

s32 BtlEnmAi_IsHeld(BattleEnemyActor* actor) {
    return actor->actor.flags & ACTOR_FLAG_HELD;
}

s32 BtlEnmAi_SetHeld(BattleActor* target) {
    target->flags |= ACTOR_FLAG_HELD;
    return target->flags;
}

s32 BtlEnmAi_ClearHeld(BattleActor* target) {
    target->flags &= ~ACTOR_FLAG_HELD;
    return target->flags;
}

s32 func_ov003_020c5a28(BattleEnemyActor* self, BattleActor* target) {
    if ((target->invincibleTimer > 0) || (target->flags & ACTOR_FLAG_HELD) || (target->flags & ACTOR_FLAG_DEFEATED) ||
        (target->flags & ACTOR_FLAG_INTANGIBLE))
    {
        return 0;
    }
    return 1;
}

s32 func_ov003_020c5a60(BattleEnemyActor* self, BattleActor* target) {
    if ((target->invincibleTimer > 0) || (target->flags & ACTOR_FLAG_HELD) || (target->flags & ACTOR_FLAG_DEFEATED) ||
        (target->flags & ACTOR_FLAG_INTANGIBLE))
    {
        return 0;
    }
    return 1;
}

void BtlEnmAi_Drop(BattleEnemyActor* self, BattleActor* target) {
    target->holderId = 0;
    BtlActor_SetPendingCommand(target, ACTOR_CMD_RELEASE);
    BtlActor_ResetAttack(target);
}

void BtlEnmAi_Throw(BattleEnemyActor* self, u16 attackId, BattleActor* target, s32 xVelocity, s32 yVelocity, s32 zVelocity) {
    target->xVelocity = xVelocity;
    target->yVelocity = yVelocity;
    target->zVelocity = zVelocity;
    target->holderId  = 0;
    BtlActor_SetPendingCommand(target, ACTOR_CMD_RELEASE);
    BtlHit_ArmActor(attackId, &self->actor.baseArgs, target);
}

s32 BtlEnmAi_AttackCharacter(u16 id, BattleEnemyActor* owner, s32 originX) {
    return BtlHit_AttackCharacter(BtlHit_GetAttackInfo(id), &owner->actor.baseArgs, originX);
}

s32 BtlEnmAi_AttackAt(u16 id, BattleEnemyActor* owner, s32 x, s32 y, s32 z) {
    return BtlHit_AttackAt(BtlHit_GetAttackInfo(id), &owner->actor.baseArgs, x, y, z);
}

s32 BtlEnmAi_AttackAtScreen(u16 id, BattleEnemyActor* owner, s32 x, s32 y) {
    return BtlHit_AttackAtScreen(BtlHit_GetAttackInfo(id), &owner->actor.baseArgs, x, y);
}

s32 BtlEnmAi_AttackAtWithInfo(const BattleAttackInfo* info, BattleEnemyActor* owner, s32 x, s32 y, s32 z) {
    return BtlHit_AttackAt(info, &owner->actor.baseArgs, x, y, z);
}

s32 BtlEnmAi_AttackCharacterWithArgs(u16 id, BattleAttackArgs* args, s32 originX) {
    return BtlHit_AttackCharacter(BtlHit_GetAttackInfo(id), args, originX);
}

s32 BtlEnmAi_AttackAtWithArgs(u16 id, BattleAttackArgs* args, s32 x, s32 y, s32 z) {
    return BtlHit_AttackAt(BtlHit_GetAttackInfo(id), args, x, y, z);
}

/// Noise state machine: the actor swoops in, alternates facing, then fires its command.
// Nonmatching: the compiled body is longer than the original.
s32 BtlEnmAi_UpdateEntrance(BattleEnemyActor* actor) {
    switch (actor->seqPhase) {
        default:
            return 1;

        case 0:
            if (actor->seqTimer == 0) {
                actor->sprite.flags |= BTL_SPRITE_FLAG_OBJ_WINDOW;
                actor->actor.flags |= ACTOR_FLAG_HIDDEN;
                if ((BtlEnmMgr_IsSubScreen(&actor->sprite)) && (actor->partner)) {
                    actor->seqLength = actor->partner->seqLength;
                } else {
                    actor->seqLength = RNG_Next(51) + 100;
                }
                actor->scaleX = 0;
                actor->scaleY = 0x1000;
                if ((actor->flags196.raw << 23) >> 31) {
                    BtlEnmMgr_SpawnBossBar(&actor->actor);
                    actor->actor.flags |= ACTOR_FLAG_BOSS_GAUGE_HP;
                }
            }
            if (actor->seqTimer < actor->seqLength) {
                actor->seqTimer++;
            } else {
                actor->seqTimer  = 0;
                actor->seqLength = 20;
                actor->seqPhase++;
                BtlEnmAi_PlaySe(actor, BtlEnmAi_GroupSounds[actor->group].entrance);
            }
            return 1;

        case 1:
            if (actor->seqLength > 0) {
                func_02026590(&actor->scaleX, 0x1000, actor->seqLength);
                actor->seqLength--;
            }
            if (actor->seqLength <= 0) {
                actor->seqTimer = 0;
                actor->seqPhase++;
            }
            return 1;

        case 2:
            if (actor->seqTimer < 10) {
                actor->actor.flags ^= ACTOR_FLAG_HIDDEN;
                actor->sprite.flags ^= BTL_SPRITE_FLAG_OBJ_WINDOW;
            } else {
                s32 flags = actor->actor.flags;
                if (actor->seqTimer % 3 == 0) {
                    actor->actor.flags = flags | ACTOR_FLAG_HIDDEN;
                    actor->sprite.flags |= BTL_SPRITE_FLAG_OBJ_WINDOW;
                } else {
                    actor->actor.flags = flags & ~ACTOR_FLAG_HIDDEN;
                    actor->sprite.flags &= ~BTL_SPRITE_FLAG_OBJ_WINDOW;
                }
            }
            if (actor->seqTimer <= 20) {
                actor->seqTimer++;
            } else {
                actor->seqTimer = 0;
                actor->seqPhase++;
                actor->actor.flags &= ~ACTOR_FLAG_HIDDEN;
                actor->sprite.flags &= ~BTL_SPRITE_FLAG_OBJ_WINDOW;
            }
            return 1;

        case 3:
            if (gBattle->state == BATTLE_STATE_FIGHT) {
                if (BtlAbility_IsActive(15)) {
                    BtlHit_FlinchWithStatus(actor->sprite.sprite.bits_0_1, &actor->actor, BtlAbility_GetValue(15));
                }
                return 0;
            }
            return 1;
    }
}

/// Second noise state machine: launch, rise, track the partner, then finish.
// Nonmatching: the compiled body is longer than the original.
s32 BtlEnmAi_UpdateWarp(BattleEnemyActor* actor) {
    s32 target[2];
    u8  partner;

    if ((gBattleEnemyMgr->flags.raw << 30) >> 31) {
        return 0;
    }
    partner = gBattle->partnerId;
    if ((partner) && (partner != 1) && (partner != 2)) {
        return 0;
    }
    switch (actor->seqPhase) {
        default:
            return 1;

        case 0:
            if (actor->seqTimer == 0) {
                BtlEnmAi_PlaySe(actor, 25);
            }
            if (actor->seqTimer <= 20) {
                actor->seqTimer++;
            } else {
                actor->seqTimer  = 0;
                actor->seqLength = 10;
                actor->seqPhase++;
                actor->actor.flags |= ACTOR_FLAG_INTANGIBLE | ACTOR_FLAG_HIDDEN;
            }
            return 1;

        case 1:
            if (actor->seqLength > 0) {
                func_02026590(&actor->scaleX, 64, actor->seqLength / 5);
                func_02026590(&actor->scaleY, 0, actor->seqLength);
                actor->seqLength--;
            }
            if (actor->seqLength <= 0) {
                actor->seqTimer  = 0;
                actor->seqLength = 20;
                actor->seqPhase++;
                actor->flags18C |= 0x11;
            }
            return 1;

        case 2:
            if (actor->seqTimer == 0) {
                BtlEnmAi_FindSubSpotFromHome(actor, target);
                actor->homeX = target[0];
                actor->homeY = target[1];
                EasyTask_CreateTask(&gBattle->subPool, &BtlEff_SideMove, NULL, 0, NULL, actor);
                BtlEnmAi_PlaySe(actor, 26);
            }
            if (actor->seqTimer < actor->seqLength) {
                func_02026590(&actor->actor.position.x, actor->homeX, actor->seqLength);
                func_02026590(&actor->actor.position.y, actor->homeY, actor->seqLength);
                SndMgr_UpdateSEPan(SEIDX_SE_QUICKJUMP02, BtlStage_ToScreenX(1, actor->actor.position.x));
                actor->seqTimer++;
                return 1;
            }
            actor->actor.position.x = actor->homeX;
            actor->actor.position.y = actor->homeY;
            BtlEnmAi_FacePartner(actor);
            actor->seqTimer  = 0;
            actor->seqLength = 10;
            actor->seqPhase++;
            actor->scaleX = 0;
            actor->scaleY = 0;
            actor->flags18C &= ~0x10;
            if (actor->flags18C & 0x20) {
                return 0;
            }
            BtlEnmAi_PlaySe(actor, 27);
            return 1;

        case 3:
            if (actor->seqLength > 0) {
                func_02026590(&actor->scaleY, 0x1000, actor->seqLength);
                func_02026590(&actor->scaleX, 0x1000, actor->seqLength);
                actor->flags18C &= ~1;
                actor->seqLength--;
            }
            if (actor->seqLength <= 0) {
                actor->actor.flags &= ~ACTOR_FLAG_INTANGIBLE;
                actor->actor.flags &= ~ACTOR_FLAG_HIDDEN;
                actor->seqTimer = 0;
                actor->seqPhase++;
            }
            return 1;

        case 4:
            if (actor->seqTimer <= 20) {
                actor->seqTimer++;
            } else {
                BtlSprite_SetPaletteMode(&actor->sprite, BTL_SPRITE_PALETTE_OWN);
                actor->seqTimer = 0;
                actor->seqPhase++;
            }
            return 1;

        case 5:
            if (gBattle->state == BATTLE_STATE_FIGHT) {
                return 0;
            }
            return 1;
    }
}

/// Blinks the main sprite while the noise counts down.
s32 BtlEnmAi_UpdateFlash(BattleEnemyActor* actor) {
    if (actor->seqTimer == 0) {
        BtlEnmAi_PlaySe(actor, 28);
    }
    if ((actor->seqTimer / 5) % 2 == 0) {
        BtlSprite_SetPaletteMode(&actor->sprite, BTL_SPRITE_PALETTE_FLASH);
    } else {
        BtlSprite_SetPaletteMode(&actor->sprite, BTL_SPRITE_PALETTE_OWN);
    }
    if (actor->seqTimer > 19) {
        BtlSprite_SetPaletteMode(&actor->sprite, BTL_SPRITE_PALETTE_OWN);
        return 0;
    }
    actor->seqTimer++;
    return 1;
}

/// Attack noise state machine (main actor).
// Nonmatching: the compiled body is longer than the original.
s32 BtlEnmAi_UpdateSubStagger(BattleEnemyActor* actor, u16 anim) {
    s32                target[2];
    BattleEnemyParams* params;
    s32                scale;

    params = BtlEnmMgr_GetParams(actor);
    switch (actor->seqPhase) {
        default:
            return 1;

        case 0:
            if (actor->seqTimer == 0) {
                BtlEnmAi_PlaySe(actor, BtlEnmAi_GroupSounds[actor->group].hurt);
                BtlEnmAi_ResetLook(actor);
                BtlEnmMgr_SetAnim(&actor->sprite, anim, 1);
                BtlSprite_Restart(&actor->sprite);
                actor->actor.flags |= ACTOR_FLAG_STAGGERED;
                BtlEnmAi_ReleaseSubAttackSlot(actor);
                if (BtlEnmAi_HasCrossedCentre(actor)) {
                    BtlEnmAi_FindSubSpotFromHome(actor, target);
                    actor->homeX = target[0];
                    actor->homeY = target[1];
                }
                actor->seqTimer++;
            }
            scale = params->floatHeight - actor->seqTimer;
            if (scale < 0) {
                scale = 0;
            }
            func_02026590(&actor->actor.position.x, actor->homeX, scale);
            func_02026590(&actor->actor.position.y, actor->homeY, scale);
            func_02026590(&actor->actor.position.z, actor->homeZ, scale);
            if (SpriteMgr_IsAnimationFinished(&actor->sprite.sprite)) {
                actor->seqTimer = 0;
                actor->seqPhase++;
            } else {
                actor->seqTimer++;
            }
            return 1;

        case 1:
            if (actor->seqTimer == 0) {
                BtlEnmMgr_SetAnim(&actor->sprite, anim + 1, 1);
            }
            scale = params->floatHeight - actor->seqTimer;
            if (scale < 0) {
                scale = 0;
            }
            func_02026590(&actor->actor.position.x, actor->homeX, scale);
            func_02026590(&actor->actor.position.y, actor->homeY, scale);
            func_02026590(&actor->actor.position.z, actor->homeZ, scale);
            if ((actor->actor.position.x == actor->homeX) && (actor->actor.position.y == actor->homeY) &&
                (actor->actor.position.z == actor->homeZ) && (actor->actor.hit.stunTimer == 0))
            {
                actor->seqTimer = 0;
                if (actor->actor.periodicEffectMode == 4) {
                    actor->seqPhase++;
                } else {
                    actor->seqPhase += 2;
                }
            } else {
                actor->seqTimer++;
            }
            return 1;

        case 2:
            if (actor->seqTimer == 0) {
                actor->actor.flags &= ~ACTOR_FLAG_STAGGERED;
            }
            if (actor->actor.periodicEffectMode != 4) {
                actor->seqTimer = 0;
                actor->seqPhase++;
            } else {
                actor->seqTimer++;
            }
            return 1;

        case 3:
            if (actor->seqTimer == 0) {
                BtlEnmMgr_SetAnim(&actor->sprite, anim + 2, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&actor->sprite.sprite)) {
                actor->actor.flags &= ~ACTOR_FLAG_STAGGERED;
                return 0;
            }
            actor->seqTimer++;
            return 1;
    }
}

/// Attack noise state machine with the trailing command/sound wiring.
// Nonmatching: the compiled body is longer than the original.
s32 BtlEnmAi_UpdateMainStagger(BattleEnemyActor* actor, u16 anim) {
    BattleEnemyParams* params;
    s32                scale;

    params = BtlEnmMgr_GetParams(actor);
    switch (actor->seqPhase) {
        default:
            return 1;

        case 0:
            if (actor->seqTimer == 0) {
                BtlEnmAi_PlaySe(actor, BtlEnmAi_GroupSounds[actor->group].hurt);
                BtlEnmMgr_SetAnim(&actor->sprite, anim, 1);
                BtlSprite_Restart(&actor->sprite);
                actor->actor.flags |= ACTOR_FLAG_STAGGERED;
                if (actor->actor.xVelocity < 0) {
                    BtlEnmAi_SetFacing(actor, 1);
                }
                if (actor->actor.xVelocity > 0) {
                    BtlEnmAi_SetFacing(actor, 0);
                }
                actor->homeZ = actor->actor.position.z;
                if (actor->actor.zVelocity == 0) {
                    actor->actor.linearDampingStep = 410;
                    actor->actor.zGravity          = 1024;
                    if (params->floatHeight > 0) {
                        scale = I2F(params->floatHeight);
                        scale = (s32)(scale > 0 ? 0.5f + (f32)scale : (f32)scale - 0.5f);
                        if (actor->actor.position.z >= -scale) {
                            actor->actor.zGravity = 0;
                        }
                    }
                } else {
                    actor->actor.linearDampingStep = 0;
                    actor->actor.zGravity          = 1024;
                }
                BtlEnmAi_ReleaseMainAttackSlot(actor);
                BtlEnmMgr_ClampOnceInside(actor);
            }
            if (SpriteMgr_IsAnimationFinished(&actor->sprite.sprite)) {
                actor->seqTimer = 0;
                actor->seqPhase++;
            } else {
                actor->seqTimer++;
            }
            return 1;

        case 1:
            if (actor->seqTimer == 0) {
                BtlEnmMgr_SetAnim(&actor->sprite, anim + 1, 1);
            }
            if (actor->actor.linearDampingStep) {
                if ((actor->actor.xVelocity) || (actor->actor.yVelocity)) {
                    goto advancing;
                }
                goto landed;
            }
            if (actor->actor.zGravity) {
                scale = actor->actor.position.z;
                if (scale >= actor->homeZ) {
                    scale = I2F(params->floatHeight);
                    scale = (s32)(scale > 0 ? 0.5f + (f32)scale : (f32)scale - 0.5f);
                    if (actor->actor.position.z >= -scale) {
                        goto grounded;
                    }
                }
                goto advancing;
            }
        grounded:
            if (actor->actor.hit.stunTimer == 0) {
                actor->seqTimer = 0;
                if (actor->actor.periodicEffectMode == 4) {
                    actor->seqPhase++;
                } else {
                    actor->seqPhase += 2;
                }
            } else {
                goto advancing;
            }
            return 1;

        landed:
            if (actor->actor.zGravity) {
                scale = actor->actor.position.z;
                if (scale >= actor->homeZ) {
                    scale = I2F(params->floatHeight);
                    scale = (s32)(scale > 0 ? 0.5f + (f32)scale : (f32)scale - 0.5f);
                    if (actor->actor.position.z >= -scale) {
                        goto grounded;
                    }
                }
            }
        advancing:
            actor->seqTimer++;
            return 1;

        case 2:
            if (actor->seqTimer == 0) {
                actor->actor.flags &= ~ACTOR_FLAG_STAGGERED;
            }
            if (actor->actor.periodicEffectMode != 4) {
                actor->seqTimer = 0;
                actor->seqPhase++;
            } else {
                actor->seqTimer++;
            }
            return 1;

        case 3:
            if (actor->seqTimer == 0) {
                BtlEnmMgr_SetAnim(&actor->sprite, anim + 2, 1);
                actor->actor.linearDampingStep = 410;
                if (params->floatHeight > 0) {
                    actor->actor.zGravity = 0;
                } else {
                    actor->actor.zGravity = 1024;
                }
            }
            if (SpriteMgr_IsAnimationFinished(&actor->sprite.sprite)) {
                actor->actor.flags &= ~ACTOR_FLAG_STAGGERED;
                return 0;
            }
            actor->seqTimer++;
            return 1;
    }
}

/// Third noise state machine: dash in, bounce and recover.
// Nonmatching: the compiled body is longer than the original.
s32 BtlEnmAi_UpdateLaunchEx(BattleEnemyActor* actor, u16 anim, s32 animCount) {
    switch (actor->seqPhase) {
        case 0:
            if (actor->seqTimer == 0) {
                BtlEnmAi_PlaySe(actor, BtlEnmAi_GroupSounds[actor->group].hurt);
                actor->actor.flags |= ACTOR_FLAG_STAGGERED | ACTOR_FLAG_LAUNCHED;
                if (actor->actor.position.x > actor->actor.hit.sourceX) {
                    actor->actor.isFlipped = 0;
                }
                if (actor->actor.position.x < actor->actor.hit.sourceX) {
                    actor->actor.isFlipped = 1;
                }
                if (actor->actor.xVelocity < 0) {
                    BtlEnmAi_SetFacing(actor, 1);
                }
                if (actor->actor.xVelocity > 0) {
                    BtlEnmAi_SetFacing(actor, 0);
                }
                BtlEnmMgr_SetAnim(&actor->sprite, anim, 1);
                BtlSprite_Restart(&actor->sprite);
                BtlEnmAi_ReleaseMainAttackSlot(actor);
                BtlEnmMgr_ClampOnceInside(actor);
                actor->actor.linearDampingStep = 410;
                actor->actor.zGravity          = 1024;
            }
            if (SpriteMgr_IsAnimationFinished(&actor->sprite.sprite)) {
                BtlEnmMgr_SetAnim(&actor->sprite, anim + animCount - 2, 0);
                actor->sprite.sprite.animationMode = 1;
            }
            if ((actor->seqTimer > 0) && (actor->actor.position.z >= 0)) {
                actor->seqTimer = 0;
                if (actor->actor.periodicEffectMode == 4) {
                    actor->seqPhase++;
                } else {
                    actor->seqPhase += 2;
                }
            } else {
                actor->seqTimer++;
            }
            return 1;

        case 1:
            if (actor->seqTimer == 0) {
                actor->actor.flags &= ~(ACTOR_FLAG_STAGGERED | ACTOR_FLAG_LAUNCHED);
            }
            if (actor->actor.periodicEffectMode != 4) {
                actor->seqTimer = 0;
                actor->seqPhase++;
            } else {
                actor->seqTimer++;
            }
            return 1;

        case 2:
            if (actor->seqTimer == 0) {
                BtlEnmMgr_SetAnim(&actor->sprite, anim + animCount - 1, 1);
                actor->actor.flags &= ~(ACTOR_FLAG_STAGGERED | ACTOR_FLAG_LAUNCHED);
            }
            if ((SpriteMgr_IsAnimationFinished(&actor->sprite.sprite)) && (actor->actor.xVelocity == 0) &&
                (actor->actor.yVelocity == 0))
            {
                return 0;
            }
            actor->seqTimer++;
            return 1;

        default:
            return 1;
    }
}

s32 BtlEnmAi_UpdateLaunch(BattleEnemyActor* actor, u16 anim) {
    return BtlEnmAi_UpdateLaunchEx(actor, anim, 2);
}

void BtlEnmAi_UpdateNoiseLaunch(BattleNoiseActor* actor, u16 anim) {
    BtlEnmAi_UpdateLaunchEx(&actor->base, anim, 2);
}

s32 BtlEnmAi_UpdateLaunchLong(BattleEnemyActor* actor, u16 anim) {
    return BtlEnmAi_UpdateLaunchEx(actor, anim, 3);
}

void BtlEnmAi_UpdateNoiseMainStagger(BattleNoiseActor* actor, u16 anim) {
    BtlEnmAi_UpdateMainStagger(&actor->base, anim);
}

s32 BtlEnmAi_UpdateHeld(BattleEnemyActor* actor, u16 anim) {
    if (actor->seqTimer == 0) {
        BtlEnmMgr_SetAnim(&actor->sprite, anim, 0);
        actor->actor.flags |= ACTOR_FLAG_HELD;
        BtlEnmAi_ReleaseMainAttackSlot(actor);
        if (actor->actor.periodicEffectMode == 4) {
            BtlActor_ClearPeriodicEffect(&actor->actor);
        }
        actor->seqTimer++;
    }
    return 1;
}

// Nonmatching: the compiled body is longer than the original.
s32 BtlEnmAi_UpdateThrown(BattleEnemyActor* actor, u16 anim) {
    BattleEnemyParams* params;

    params = BtlEnmMgr_GetParams(actor);
    switch (actor->seqPhase) {
        default:
            return 1;

        case 0:
            if (actor->seqTimer == 0) {
                BtlEnmMgr_SetAnim(&actor->sprite, anim, 0);
                actor->actor.flags |= ACTOR_FLAG_THROWN;
                BtlEnmAi_ReleaseMainAttackSlot(actor);
                BtlEnmMgr_ClampOnceInside(actor);
            }
            BtlHit_ActorImpact(&actor->actor);
            if ((actor->seqTimer > 0) && (actor->actor.position.z >= 0)) {
                actor->seqTimer = 0;
                actor->seqPhase++;
            } else {
                actor->seqTimer++;
            }
            return 1;

        case 1:
            if (actor->seqTimer == 0) {
                BtlEnmMgr_SetAnim(&actor->sprite, anim + 1, 1);
                actor->actor.linearDampingStep = 410;
                actor->actor.zGravity          = 1024;
            }
            BtlHit_ActorImpact(&actor->actor);
            if ((actor->actor.xVelocity == 0) && (actor->actor.yVelocity == 0)) {
                actor->actor.flags &= ~ACTOR_FLAG_THROWN;
                actor->seqTimer = 0;
                if (actor->actor.periodicEffectMode == 4) {
                    actor->seqPhase++;
                } else {
                    actor->seqPhase += 2;
                }
            } else {
                actor->seqTimer++;
            }
            return 1;

        case 2:
            if (actor->actor.periodicEffectMode != 4) {
                actor->seqTimer = 0;
                actor->seqPhase++;
            } else {
                actor->seqTimer++;
            }
            return 1;

        case 3:
            if (SpriteMgr_IsAnimationFinished(&actor->sprite.sprite)) {
                if (params->floatHeight > 0) {
                    actor->actor.zGravity = 0;
                }
                return 0;
            }
            actor->seqTimer++;
            return 1;
    }
}

static void BtlEnmAi_RetireSub(BattleEnemyActor* actor) {
    actor->flags18C = (u16)((actor->flags18C | 0x40) & ~0x20);
    BtlEnmAi_ReleaseSubAttackSlot(actor);
    BtlEnmAi_RemoveFromSubList(actor);
    if (gBattle->lockOnTarget == actor) {
        gBattle->lockOnTarget = NULL;
    }
}

static void BtlEnmAi_RetireMain(BattleEnemyActor* actor) {
    BtlEnmAi_ReleaseMainAttackSlot(actor);
}

/// Death sequence: spawns the death effect, grants rewards when killed and hides the actor after one frame.
static s32 BtlEnmAi_UpdateDeath(BattleEnemyActor* actor) {
    if (actor->seqTimer == 0) {
        if ((actor->flags18C & 0x1000) == 0) {
            s32 hasPartner = ((actor->actor.flags & ACTOR_FLAG_KILLED) && (actor->partner != NULL)) ? 1 : 0;
            BtlEff_Dead_Spawn(actor->sprite.sprite.bits_0_1, actor->actor.position.x, actor->actor.position.y,
                              actor->actor.position.z, hasPartner);
            actor->sprite.flags |= BTL_SPRITE_FLAG_OBJ_WINDOW;
        }
        if (actor->actor.flags & ACTOR_FLAG_KILLED) {
            BtlEnmAi_GrantRewards(actor);
        }
        BtlEnmAi_PlaySe(actor, BtlEnmAi_GroupSounds[actor->group].death);
    }
    if (actor->seqTimer == 1) {
        actor->flags18C |= 1;
    }
    if (actor->seqTimer == 60) {
        return 0;
    }
    actor->seqTimer++;
    return 1;
}

s32 BtlEnmAi_UpdateSubDeath(BattleEnemyActor* actor) {
    if (actor->seqTimer == 0) {
        BtlEnmAi_RetireSub(actor);
    }
    return BtlEnmAi_UpdateDeath(actor);
}

s32 BtlEnmAi_UpdateMainDeath(BattleEnemyActor* actor) {
    if (actor->seqTimer == 0) {
        BtlEnmAi_RetireMain(actor);
    }
    return BtlEnmAi_UpdateDeath(actor);
}

/// Drives the end-of-noise teardown task until the fade completes.
// Nonmatching: the compiled body is longer than the original.
s32 BtlEnmAi_UpdateBossDeath(BattleEnemyActor* actor) {
    s32 result;

    if (actor->seqTimer == 0) {
        BossExp1_SetAnimsFromEnemy(actor);
        data_ov003_020e6a30[4] = 1;
    }
    result = BossExp1_Play(actor);
    if ((BossExp1_IsRunning()) && (data_ov003_020e6a30[4])) {
        BtlSprite_Release(&actor->sprite);
        BtlSprite_Release(&actor->partner->sprite);
        data_ov003_020e6a30[4] = 0;
    }
    if (result == 0) {
        BtlEnmAi_DefeatAll();
    }
    if ((result == 0) && (EasyFade_IsFading() == 0)) {
        return 0;
    }
    actor->seqTimer++;
    return 1;
}

s32 BtlEnmAi_UpdateSubDefeat(BattleEnemyActor* actor) {
    if (actor->flags196.bits.b8 && (actor->actor.flags & ACTOR_FLAG_KILLED)) {
        return BtlEnmAi_UpdateBossDeath(actor);
    } else {
        return BtlEnmAi_UpdateSubDeath(actor);
    }
}

s32 BtlEnmAi_UpdateMainDefeat(BattleEnemyActor* actor) {
    if (actor->flags196.bits.b8 && (actor->actor.flags & ACTOR_FLAG_KILLED)) {
        return BtlEnmAi_UpdateBossDeath(actor);
    } else {
        return BtlEnmAi_UpdateMainDeath(actor);
    }
}

/// Guard sequence: plays `anim`, holds `anim + 1` for `seqLength` frames, then plays `anim + 2`.
// Nonmatching: the compiled body is longer than the original.
s32 BtlEnmAi_UpdateGuard(BattleNoiseActor* actor, s32 anim) {
    switch (actor->base.seqPhase) {
        case 0:
            if (actor->base.seqTimer == 0) {
                BtlSprite_SetAnimFromTable(&actor->base.sprite, anim, 1);
                BtlSprite_Restart(&actor->base.sprite);
                if (actor->base.actor.hit.sourceX == 0) {
                    BtlEnmAi_FaceTarget(&actor->base);
                } else {
                    if (actor->base.actor.position.x > actor->base.actor.hit.sourceX) {
                        actor->base.actor.isFlipped = 0;
                    }
                    if (actor->base.actor.position.x < actor->base.actor.hit.sourceX) {
                        actor->base.actor.isFlipped = 1;
                    }
                }
                actor->base.actor.flags |= ACTOR_FLAG_GUARDING;
            }
            if (SpriteMgr_IsAnimationFinished(&actor->base.sprite.sprite)) {
                actor->base.seqTimer = 0;
                actor->base.seqPhase++;
            } else {
                actor->base.seqTimer++;
            }
            break;
        case 1:
            if (actor->base.seqTimer == 0) {
                BtlSprite_SetAnimFromTable(&actor->base.sprite, anim + 1, 0);
            }
            if (actor->base.seqTimer <= actor->base.seqLength) {
                actor->base.seqTimer++;
            } else {
                actor->base.seqTimer = 0;
                actor->base.seqPhase++;
            }
            break;
        case 2:
            if (actor->base.seqTimer == 0) {
                BtlSprite_SetAnimFromTable(&actor->base.sprite, anim + 2, 1);
                actor->base.actor.flags &= ~ACTOR_FLAG_GUARDING;
            }
            if (SpriteMgr_IsAnimationFinished(&actor->base.sprite.sprite)) {
                return 0;
            }
            actor->base.seqTimer++;
            break;
    }
    return 1;
}

/// Puts an actor back into its idle state after its defeat animation.
static void BtlEnmAi_ResetPose(BattleEnemyActor* actor) {
    BattleEnemyParams* params = BtlEnmMgr_GetParams(actor);

    actor->flags18C &= ~1;
    actor->flags18C &= ~0x10;
    actor->scaleX = 0x1000;
    actor->scaleY = 0x1000;
    BtlSprite_SetPaletteMode(&actor->sprite, BTL_SPRITE_PALETTE_OWN);
    actor->sprite.flags &= ~BTL_SPRITE_FLAG_OBJ_WINDOW;
    actor->actor.flags &= ~ACTOR_FLAG_INTANGIBLE;
    actor->actor.flags &= ~ACTOR_FLAG_HIDDEN;
    actor->actor.zVelocity = 0;
    if (params->floatHeight > 0) {
        actor->actor.zGravity = 0;
    }
    actor->actor.xVelocity         = 0;
    actor->actor.yVelocity         = 0;
    actor->actor.linearDampingStep = 410;
}

/// Holds pose `a` (or `b` for special kind 2) while a special attack runs, then restores the actor.
// Nonmatching: the compiled body is longer than the original.
s32 BtlEnmAi_UpdateSpecialWait(BattleEnemyActor* actor, s32 anim, s32 altAnim) {
    if (actor->seqTimer == 0) {
        switch (BtlCutIn_GetSpecialKind()) {
            case 1:
                BtlEnmMgr_SetAnim(&actor->sprite, anim, 0);
                break;
            case 2:
                BtlEnmMgr_SetAnim(&actor->sprite, altAnim, 0);
                break;
            default:
                BtlEnmMgr_SetAnim(&actor->sprite, anim, 0);
                break;
        }
        BtlEnmAi_ResetPose(actor);
        actor->seqTimer++;
    }
    if (gBattle->flags & BATTLE_FLAG_SPECIAL) {
        return 1;
    }
    BtlEnmAi_ResetPose(actor);
    if (BtlEnmMgr_IsSubScreen(&actor->sprite)) {
        actor->actor.position.x = actor->homeX;
        actor->actor.position.y = actor->homeY;
        actor->actor.position.z = actor->homeZ;
    }
    BtlEnmAi_FaceTarget(actor);
    return 0;
}
