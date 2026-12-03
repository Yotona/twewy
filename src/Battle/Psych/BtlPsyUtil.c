#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlPlayerUtil.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Psych/BtlBadgeActor.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Tasks/BtlEff.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "Save/Inventory.h"
#include "Save/MainData.h"
#include "Save/Savefile.h"
#include "SpriteMgr.h"

#include <nitro/fx.h>
#include <nitro/gx.h>
#include <nitro/mi/cpumem.h>

/// An encounter in which only one pin can deal damage.
typedef struct BtlPsyEncounterPin {
    /* 0x0 */ u32 encounterId;
    /* 0x4 */ u16 pin; // the only pin that keeps its power
    /* 0x6 */ u16 pad;
} BtlPsyEncounterPin;  // Size: 0x8

static void BtlPsyUtil_ApplyEncounterPinLock(BattleAttackArgs* args, BattleBadgeActor* actor);

/// Animation ids handed to `BtlPsyAnim_Load`, per sprite ring animation set.
static const u32 BtlPsyUtil_SpriteAnims[2] = {207, 163};

static const BtlPsyEncounterPin BtlPsyUtil_EncounterPins[11] = {
    {167,  86, 0},
    {168, 107, 0},
    {169,  99, 0},
    {170, 139, 0},
    {171, 186, 0},
    {172,  84, 0},
    {173, 200, 0},
    {174, 157, 0},
    {175, 265, 0},
    {176,   5, 0},
    {177,  61, 0},
};

// Nonmatching: regalloc
void BtlPsyUtil_UpdateSprites(BattlePsychSprite* sprites, s32 count, s32 animSet, s32 radius, s32 shrink, s32 shrinkStep) {
    s32                animId = BtlPsyUtil_SpriteAnims[animSet];
    BattlePsychSprite* sprite;
    BattlePsychSprite* end = sprites + count;

    for (sprite = sprites; sprite != end; sprite++) {
        if (sprite->timer > 0) {
            sprite->timer--;
            if (sprite->timer > 0) {
                continue;
            }
        }
        if (Sprite_HasAnimation(&sprite->sprite.sprite) == 0) {
            BtlPsyAnim_Load(&sprite->sprite, 2, 1, animId, 1);
            sprite->radius = radius;
            sprite->angle  = RNG_Next(0x10000);
            sprite->shrink = shrink;
        } else if (sprite->radius == 0) {
            sprite->radius = radius;
            sprite->angle  = RNG_Next(0x10000);
            sprite->shrink = shrink;
            BtlSprite_Restart(&sprite->sprite);
        } else {
            sprite->radius -= sprite->shrink;
            if (sprite->radius < 0) {
                sprite->radius = 0;
            }
            sprite->shrink += shrinkStep;
        }
    }
    for (sprite = sprites; sprite != end; sprite++) {
        if (Sprite_HasAnimation(&sprite->sprite.sprite)) {
            BtlSprite_Update(&sprite->sprite);
        }
    }
}

// Nonmatching: regalloc
void BtlPsyUtil_RenderSprites(BattlePsychSprite* sprites, s32 count, s32 x, s32 y) {
    BattlePsychSprite* sprite;
    BattlePsychSprite* end = sprites + count;

    for (sprite = sprites; sprite != end; sprite++) {
        if (Sprite_HasAnimation(&sprite->sprite.sprite)) {
            u16 angle  = sprite->angle;
            s32 radius = sprite->radius;

            BtlSprite_SetAffineTransform(&sprite->sprite, (u16)(angle + 0x4000), FX32_ONE, FX32_ONE, 1);
            BtlSprite_SetPosition(&sprite->sprite, (s16)(x + F2I(FX_Mul(FX_CosIdx(angle), radius))),
                                  (s16)(y + F2I(FX_Mul(FX_SinIdx(angle), radius))));
            BtlSprite_SetSortKey(&sprite->sprite, I2F(901));
            BtlSprite_Render(&sprite->sprite);
        }
    }
}

void BtlPsyUtil_ReleaseSprites(BattlePsychSprite* sprites, s32 count) {
    BattlePsychSprite* end = sprites + count;
    BattlePsychSprite* sprite;

    for (sprite = sprites; sprite != end; sprite++) {
        if (Sprite_HasAnimation(&sprite->sprite.sprite)) {
            BtlSprite_Release(&sprite->sprite);
        }
    }
}

s32 BtlPsyUtil_CreateTask(const TaskHandle* handle, void* arg) {
    return EasyTask_CreateTask(&gBattle->psychPool, handle, NULL, 0, NULL, arg);
}

BOOL BtlPsyUtil_IsTaskValid(u32* id) {
    return EasyTask_ValidateTaskId(&gBattle->psychPool, id);
}

void BtlPsyUtil_DeleteTask(u32 id) {
    EasyTask_DeleteTask(&gBattle->psychPool, id);
}

void* BtlPsyUtil_GetTaskData(u32 id) {
    return EasyTask_GetTaskData(&gBattle->psychPool, id);
}

s32 BtlPsyUtil_CanRelease(BattleEnemyActor* unit, s32 holderId) {
    s32 flags = unit->actor.flags;

    if ((flags & ACTOR_FLAG_STAGGERED) || (flags & ACTOR_FLAG_INTANGIBLE) || (flags & ACTOR_FLAG_DEFEATED)) {
        return 0;
    }
    if ((flags & ACTOR_FLAG_HELD) == 0) {
        return 0;
    }
    if ((u16)unit->actor.holderId == holderId) {
        return 1;
    }
    return 0;
}

s32 BtlPsyUtil_CanHold(BattleEnemyActor* unit, s32 holderId) {
    s32 flags = unit->actor.flags;

    if ((flags & ACTOR_FLAG_STAGGERED) || (flags & ACTOR_FLAG_INTANGIBLE) || (flags & ACTOR_FLAG_DEFEATED)) {
        return 0;
    }
    if (unit->actor.kind == ACTOR_KIND_ENEMY && (unit->flags196.bits.b0 || unit->flags196.bits.b8)) {
        return 0;
    }
    if ((flags & ACTOR_FLAG_HELD) == 0) {
        return 1;
    }
    if ((u16)unit->actor.holderId < holderId) {
        return 1;
    }
    return 0;
}

s32 BtlPsyUtil_Hold(BattleEnemyActor* unit, u16 holderId) {
    if (BtlPsyUtil_CanHold(unit, holderId) == 0) {
        return 0;
    }
    BtlActor_SetPendingCommand(&unit->actor, ACTOR_CMD_HOLD);
    unit->actor.holderId = holderId;
    return 1;
}

void BtlPsyUtil_Release(BattleEnemyActor* unit, s32 holderId) {
    if (BtlPsyUtil_CanRelease(unit, holderId)) {
        BtlActor_SetPendingCommand(&unit->actor, ACTOR_CMD_RELEASE);
        unit->actor.holderId = 0;
        BtlActor_ResetAttack(&unit->actor);
        unit->actor.xVelocity = 0;
        unit->actor.yVelocity = 0;
        unit->actor.zVelocity = 0;
        unit->actor.zGravity  = 1024;
    }
}

void BtlPsyUtil_Throw(BattleEnemyActor* unit, u16 holderId, s32 attackId, BattleAttackArgs* args, s32 angle, s32 speed,
                      s32 zVelocity) {
    s32 idx;

    if (BtlPsyUtil_CanHold(unit, holderId)) {
        BtlActor_SetPendingCommand(&unit->actor, ACTOR_CMD_RELEASE);
        unit->actor.holderId = 0;
        BtlHit_ArmActor(attackId, args, &unit->actor);
        idx                   = (angle >> 4) * 2;
        unit->actor.xVelocity = FX_Mul(FX_SinCosTable_[idx + 1], speed);
        unit->actor.yVelocity = FX_Mul(FX_SinCosTable_[idx], speed);
        unit->actor.zVelocity = 0;
        unit->actor.zGravity  = 1024;
        unit->actor.zVelocity = zVelocity;
    }
}

BattleTouch* BtlPsyUtil_GetTouch(void) {
    return &gBattle->touchWork;
}

s32 BtlPsyUtil_GetAngle(s32 x1, s32 y1, s32 x2, s32 y2) {
    return FX_Atan2Idx(y2 - y1, x2 - x1);
}

s32 BtlPsyUtil_GetAnglePx(s32 x1, s32 y1, s32 x2, s32 y2) {
    return FX_Atan2Idx(I2F(y2 - y1), I2F(x2 - x1));
}

s32 BtlPsyUtil_GetDistance(s32 x1, s32 y1, s32 x2, s32 y2) {
    s32 dx = x2 - x1;
    s32 dy = y2 - y1;

    return FX_Sqrt(FX_Mul(dx, dx) + FX_Mul(dy, dy));
}

s32 BtlPsyUtil_GetDistancePx(s32 x1, s32 y1, s32 x2, s32 y2) {
    s32 dx = I2F(x2 - x1);
    s32 dy = I2F(y2 - y1);

    return FX_Sqrt(FX_Mul(dx, dx) + FX_Mul(dy, dy));
}

s32 BtlPsyUtil_IsOnScreen(s32 x, s32 y, s32 margin) {
    s32 lo = -margin;

    if (x >= lo && y >= lo) {
        if (x <= margin + 256 && y <= margin + 192) {
            goto inside;
        }
    }
    return 0;
inside:
    return 1;
}

s32 BtlPsyUtil_ShouldStop(BattlePsych* effect) {
    BtlPsyUtil_GetPlayer();
    if (BtlBadgeActor_IsLrModeActive(BtlPsyMgr_FindBadge(effect)) == 0 || BtlPlayerUtil_IsPlayerDown()) {
        return 1;
    }
    return 0;
}

s32 BtlPsyUtil_IsDragHeldStill(void) {
    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_DRAG) == FALSE) {
        return 0;
    }
    if (BtlTouch_IsTargetKind(BTL_TOUCH_TARGET_PLAYER)) {
        return 0;
    }
    if (gBattle->touchWork.stillFrames > 11) {
        return 1;
    }
    return 0;
}

BattleActor* BtlPsyUtil_GetPlayer(void) {
    return gBattle->player;
}

void BtlPsyUtil_ShieldPlayer(void) {
    BtlPsyUtil_GetPlayer()->invincibleTimer = 10;
}

void BtlPsyUtil_SetCasting(s32 casting) {
    gBattle->psychCasting = casting;
}

void BtlPsyUtil_FaceX(s32 x) {
    gBattle->psychFacingX = x;
}

void BtlPsyUtil_FaceScreenX(s16 x) {
    BtlPsyUtil_FaceX(BtlStage_ToWorldX(DISPLAY_MAIN, x));
}

void BtlPsyUtil_KeepFacing(void) {
    gBattle->psychFacingX = BtlPsyUtil_GetPlayer()->position.x;
}

void BtlPsyUtil_InitPower(BattlePsych* effect, s16 powerPercent) {
    BattleActor*      player = BtlPsyUtil_GetPlayer();
    BattleBadgeActor* actor  = BtlPsyMgr_FindBadge(effect);

    effect->args.power         = (s16)(player->attack + BtlBadgeActor_CalcAttack(&actor->params, actor->level));
    effect->args.powerPercent  = powerPercent;
    effect->args.effectPercent = player->baseArgs.effectPercent;
    effect->args.comboFrames   = (s16)actor->params.unk_2F;
    BtlPsyUtil_ApplyEncounterPinLock(&effect->args, actor);
}

/// Forces a finisher and/or replaces the status effect of a copied attack info record.
static void BtlPsyUtil_OverrideInfo(BattleAttackInfo* info, s32 finisher, u16 statusEffect) {
    if (finisher) {
        info->flags.bits.finisher = finisher;
    }
    if (statusEffect) {
        info->flags.bits.statusEffect = statusEffect;
    }
}

s32 BtlPsyUtil_AttackUnit(BattlePsychAttack* streak, u16 attackId, BattleEnemyActor* unit, s32 x, s32 finisher,
                          u16 statusEffect) {
    BattleAttackInfo info = *BtlHit_GetAttackInfo(attackId);
    s32              result;

    if (streak->maxHits != 255 && streak->hits >= (s32)streak->maxHits) {
        finisher = 1;
    }
    BtlPsyUtil_OverrideInfo(&info, finisher, statusEffect);
    result = BtlHit_AttackActor(&info, &streak->args, &unit->actor, x);
    if (result == 1) {
        streak->hits++;
        if (info.flags.bits.finisher) {
            streak->hits = 0;
            BtlEff_Splash_Spawn(2, unit->actor.position.x, unit->actor.position.y, unit->actor.position.z, 16, 0);
        }
    }
    return result;
}

s32 BtlPsyUtil_AttackAt(BattlePsychAttack* streak, u16 attackId, s32 x, s32 y, s32 z, s32 finisher, u16 statusEffect) {
    BattleAttackInfo info = *BtlHit_GetAttackInfo(attackId);
    s32              result;

    if (streak->maxHits != 255 && streak->hits >= (s32)streak->maxHits) {
        finisher = 1;
    }
    BtlPsyUtil_OverrideInfo(&info, finisher, statusEffect);
    result = BtlHit_AttackAt(&info, &streak->args, x, y, z);
    if (result == 1) {
        streak->hits++;
        if (info.flags.bits.finisher) {
            streak->hits = 0;
            BtlEff_Splash_Spawn(2, x, y, z, 16, 0);
        }
    }
    return result;
}

s32 BtlPsyUtil_AttackAtScreen(BattlePsychAttack* streak, u16 attackId, s32 x, s32 y, s32 finisher, u16 statusEffect) {
    BattleAttackInfo info = *BtlHit_GetAttackInfo(attackId);
    s32              result;

    if (streak->maxHits != 255 && streak->hits >= (s32)streak->maxHits) {
        finisher = 1;
    }
    BtlPsyUtil_OverrideInfo(&info, finisher, statusEffect);
    result = BtlHit_AttackAtScreen(&info, &streak->args, x, y);
    if (result == 1) {
        streak->hits++;
        if (info.flags.bits.finisher) {
            streak->hits = 0;
            s32 posY     = BtlStage_ToWorldY(DISPLAY_MAIN, y, 0);
            s32 posX     = BtlStage_ToWorldX(DISPLAY_MAIN, x);

            BtlEff_Splash_Spawn(2, posX, posY, 0, 16, 0);
        }
    }
    return result;
}

/// Whether the segments (x1, y1)-(x2, y2) and (x3, y3)-(x4, y4) cross, bounding boxes first.
// Nonmatching: branch order
static s32 BtlPsyUtil_SegmentsCross(s32 x1, s32 y1, s32 x2, s32 y2, s32 x3, s32 y3, s32 x4, s32 y4) {
    s32 lo = (x3 < x4) ? (x3) : (x4);
    s32 hi = (x1 > x2) ? (x1) : (x2);
    if (hi < lo) {
        return 0;
    }
    lo = (x3 > x4) ? (x3) : (x4);
    hi = (x1 < x2) ? (x1) : (x2);
    if (hi > lo) {
        return 0;
    }
    lo = (y3 < y4) ? (y3) : (y4);
    hi = (y1 > y2) ? (y1) : (y2);
    if (hi < lo) {
        return 0;
    }
    lo = (y3 > y4) ? (y3) : (y4);
    hi = (y1 < y2) ? (y1) : (y2);
    if (hi > lo) {
        return 0;
    }
    s32 d = ((x2 - x1) * (y4 - y3)) - ((y2 - y1) * (x4 - x3));
    if (d == 0) {
        return 0;
    }
    s32 t1 = ((y1 - y3) * (x4 - x3)) - ((x1 - x3) * (y4 - y3));
    s32 t2 = ((y1 - y3) * (x2 - x1)) - ((x1 - x3) * (y2 - y1));
    if (((d <= 0) || (t1 < 0)) || (t1 > d)) {
        if (d < 0) {
            if ((d <= t1) && (t1 <= 0)) {
                if (((d <= 0) || (t2 < 0)) || (t2 > d)) {
                    if (d < 0) {
                        if ((d <= t2) && (t2 <= 0)) {
                            return 1;
                        }
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

/// Whether the screen segment (x1, y1)-(x2, y2) touches the screen box of a noise.
static BOOL BtlPsyUtil_UnitCrossesSegment(BattleEnemyActor* unit, s32 x1, s32 y1, s32 x2, s32 y2) {
    s16 halfW   = unit->actor.radius;
    s16 halfH   = unit->actor.height;
    s16 centerX = unit->actor.screenX;
    s16 centerY = unit->actor.screenY;
    s32 left    = centerX - halfW;
    s32 right   = centerX + halfW;
    s32 top     = centerY - halfH;

    if (left > x2 && left > x1) {
        return FALSE;
    }
    if (right < x2 && right < x1) {
        return FALSE;
    }
    if (top > y2 && top > y1) {
        return FALSE;
    }
    if (centerY < y2 && centerY < y1) {
        return FALSE;
    }
    if (left < (x1 < x2 ? x1 : x2)) {
        if ((x1 > x2 ? x1 : x2) < right) {
            if (top < (y1 < y2 ? y1 : y2)) {
                if ((y1 > y2 ? y1 : y2) < centerY) {
                    return TRUE;
                }
            }
        }
    }
    if (BtlPsyUtil_SegmentsCross(x1, y1, x2, y2, left, top, right, top)) {
        return TRUE;
    }
    if (BtlPsyUtil_SegmentsCross(x1, y1, x2, y2, left, centerY, right, centerY)) {
        return TRUE;
    }
    if (BtlPsyUtil_SegmentsCross(x1, y1, x2, y2, left, top, left, centerY)) {
        return TRUE;
    }
    if (BtlPsyUtil_SegmentsCross(x1, y1, x2, y2, right, top, right, centerY)) {
        return TRUE;
    }
    return FALSE;
}

BOOL BtlPsyUtil_AttackAlongSegment(BattlePsychAttack* streak, u16 attackId, s32 x1, s32 y1, s32 x2, s32 y2, s32 x) {
    BOOL hit = FALSE;

    for (BattleEnemyActor* unit = BtlList_GetHead(&gBattle->enemiesMain); unit != NULL; unit = BtlList_GetNext(&unit->node)) {
        if (BtlPsyUtil_UnitCrossesSegment(unit, x1, y1, x2, y2) && BtlPsyUtil_AttackUnit(streak, attackId, unit, x, 0, 0) == 1)
        {
            hit = TRUE;
        }
    }
    return hit;
}

s32 BtlPsyUtil_ImpactUnit(BattlePsychAttack* streak, u16 attackId, BattleEnemyActor* unit) {
    s32 velocity = unit->actor.xVelocity;

    unit->actor.xVelocity = FX32_ONE;
    BtlHit_ArmActor(attackId, &streak->args, &unit->actor);
    s32 result            = BtlHit_ActorImpact(&unit->actor);
    unit->actor.xVelocity = velocity;
    return result;
}

/// In the encounters where only one pin can hurt, zeroes the power of every other pin.
static void BtlPsyUtil_ApplyEncounterPinLock(BattleAttackArgs* args, BattleBadgeActor* actor) {
    for (u32 i = 0; i < 11; i++) {
        if (gBattle->encounterId == BtlPsyUtil_EncounterPins[i].encounterId && actor->kind != BtlPsyUtil_EncounterPins[i].pin)
        {
            args->power = 0;
            return;
        }
    }
}

s32 BtlPsyUtil_GetBrandMode(void) {
    switch (gSaveData.unk_3138) {
        case 40:
        case 42:
            return 0;
    }

    if (Inventory_GetOwnedCount(ITEM_STICKER_BRAND_AWARENESS)) {
        s32 area = gSaveData.currentArea;
        if (area < 21) {
            return 1;
        }
        if (area >= 22 && area <= 34) {
            return 2;
        }
    }
    return 0;
}

s32 BtlPsyUtil_GetBrandRank(s32 brand) {
    BrandTrend* trend = &gSaveData.brandTrends[gSaveData.currentArea];

    for (s32 i = 0; i <= 12; i++) {
        if (brand == trend->ranking[i]) {
            return i;
        }
    }
    return 12;
}

BOOL BtlPsyUtil_IsBrandSuppressed(s32 brand) {
    if (brand >= 13) {
        return FALSE;
    }
    switch (BtlPsyUtil_GetBrandMode()) {
        default:
        case 0:
            return FALSE;
        case 1:
            return FALSE;
        case 2:
            return brand != func_020243d4(gSaveData.currentArea);
    }
    return FALSE;
}
