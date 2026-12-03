#include "Battle/Psych/BtlBadgeActor.h"
#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlDebug.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Psych/BtlAbility.h"
#include "Battle/Psych/BtlBadgeMgr.h"
#include "Battle/Psych/BtlMic.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlBadge.h"
#include "Engine/Color.h"
#include "Engine/File/BinMgr.h"
#include "Engine/File/DatMgr.h"
#include "Engine/Math/Random.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "FixedPoint.h"
#include "Save/Inventory/Pins.h"
#include "Save/MainData.h"
#include "Save/Savefile.h"
#include "SpriteMgr.h"

#include <nitro/fx.h>
#include <nitro/math.h>

static s32                BtlBadgeActor_CalcDuration(RawPinData* params, u16 level);
static s32                BtlBadgeActor_CalcBootTime(RawPinData* params, u16 level);
static s32                BtlBadgeActor_CalcRebootTime(RawPinData* params, u16 level);
static const EquippedPin* BtlBadgeActor_GetDeckLayout(s32 deck);

static const EquippedPin BtlBadgeActor_Deck261[6];
static const EquippedPin BtlBadgeActor_DeckEmpty[6];
static const EquippedPin BtlBadgeActor_Deck270_268[6];
static const EquippedPin BtlBadgeActor_Deck266[6];
static const EquippedPin BtlBadgeActor_Deck265[6];
static const EquippedPin BtlBadgeActor_Deck265_269[6];
static const EquippedPin BtlBadgeActor_Deck34_99[6];

static const BinIdentifier Iden_BadgeData      = {3, "Data/BadgeData.bin"};
const BinIdentifier        Iden_BtlBadgeEffect = {3, "Apl_Hir/Grp_BtlBadge.bin"};
static const BinIdentifier Iden_Badge          = {3, "Apl_Tak/Grp_Badge.bin"};

/// The fixed decks of the battles that do not use the equipped pins, by deck index.
static const EquippedPin* const BtlBadgeActor_DeckLayouts[12] = {
    BtlBadgeActor_DeckEmpty,   BtlBadgeActor_Deck265,   BtlBadgeActor_Deck265, BtlBadgeActor_Deck265,
    BtlBadgeActor_Deck265,     BtlBadgeActor_Deck265,   BtlBadgeActor_Deck266, BtlBadgeActor_Deck270_268,
    BtlBadgeActor_Deck265_269, BtlBadgeActor_DeckEmpty, BtlBadgeActor_Deck261, BtlBadgeActor_Deck34_99,
};

static const EquippedPin BtlBadgeActor_Deck261[6] = {
    {   261, 0, 0, 0, 0, {.raw = 1}},
    {0xFFFF, 0, 0, 0, 1, {.raw = 1}},
    {0xFFFF, 0, 0, 0, 1, {.raw = 1}},
    {0xFFFF, 0, 0, 0, 1, {.raw = 1}},
    {0xFFFF, 0, 0, 0, 1, {.raw = 1}},
    {0xFFFF, 0, 0, 0, 1, {.raw = 1}},
};

static const EquippedPin BtlBadgeActor_DeckEmpty[6] = {
    {0xFFFF, 0, 0, 0, 1, {.raw = 1}},
    {0xFFFF, 0, 0, 0, 1, {.raw = 1}},
    {0xFFFF, 0, 0, 0, 1, {.raw = 1}},
    {0xFFFF, 0, 0, 0, 1, {.raw = 1}},
    {0xFFFF, 0, 0, 0, 1, {.raw = 1}},
    {0xFFFF, 0, 0, 0, 1, {.raw = 1}},
};

static const EquippedPin BtlBadgeActor_Deck270_268[6] = {
    {   270, 0, 0, 0, 0, {.raw = 1}},
    {   268, 0, 0, 0, 0, {.raw = 1}},
    {0xFFFF, 0, 0, 0, 1, {.raw = 1}},
    {0xFFFF, 0, 0, 0, 1, {.raw = 1}},
    {0xFFFF, 0, 0, 0, 1, {.raw = 1}},
    {0xFFFF, 0, 0, 0, 1, {.raw = 1}},
};

static const EquippedPin BtlBadgeActor_Deck266[6] = {
    {   266, 0, 0, 0, 0, {.raw = 1}},
    {0xFFFF, 0, 0, 0, 1, {.raw = 1}},
    {0xFFFF, 0, 0, 0, 1, {.raw = 1}},
    {0xFFFF, 0, 0, 0, 1, {.raw = 1}},
    {0xFFFF, 0, 0, 0, 1, {.raw = 1}},
    {0xFFFF, 0, 0, 0, 1, {.raw = 1}},
};

static const EquippedPin BtlBadgeActor_Deck265[6] = {
    {   265, 0, 0, 0, 0, {.raw = 1}},
    {0xFFFF, 0, 0, 0, 1, {.raw = 1}},
    {0xFFFF, 0, 0, 0, 1, {.raw = 1}},
    {0xFFFF, 0, 0, 0, 1, {.raw = 1}},
    {0xFFFF, 0, 0, 0, 1, {.raw = 1}},
    {0xFFFF, 0, 0, 0, 1, {.raw = 1}},
};

static const EquippedPin BtlBadgeActor_Deck265_269[6] = {
    {   265, 0, 0, 0, 0, {.raw = 1}},
    {   269, 0, 0, 0, 0, {.raw = 1}},
    {0xFFFF, 0, 0, 0, 1, {.raw = 1}},
    {0xFFFF, 0, 0, 0, 1, {.raw = 1}},
    {0xFFFF, 0, 0, 0, 1, {.raw = 1}},
    {0xFFFF, 0, 0, 0, 1, {.raw = 1}},
};

static const EquippedPin BtlBadgeActor_Deck34_99[6] = {
    {    34, 0, 0, 0, 0, {.raw = 1}},
    {    99, 0, 0, 0, 0, {.raw = 1}},
    {0xFFFF, 0, 0, 0, 1, {.raw = 1}},
    {0xFFFF, 0, 0, 0, 1, {.raw = 1}},
    {0xFFFF, 0, 0, 0, 1, {.raw = 1}},
    {0xFFFF, 0, 0, 0, 1, {.raw = 1}},
};

// Nonmatching: ldrh vs ldrsh
void BtlBadgeActor_Init(BattleBadgeActor* actor, const BattleBadgeSpawn* spawn) {
    BattleSpriteAnimation anim;
    s32                   angle;

    actor->state         = 0;
    actor->request       = 0;
    actor->slot          = spawn->slot;
    actor->kind          = spawn->pinId;
    actor->level         = spawn->level;
    actor->lrMode        = spawn->lrMode;
    actor->params        = *spawn->pin;
    actor->remaining     = 0;
    actor->total         = 0;
    actor->dragged       = FALSE;
    actor->useFlashTimer = 0;
    actor->hitFlashTimer = 0;
    actor->startFlash    = FALSE;
    BtlSprite_InitAnim(&anim.anim, 2, &Iden_Badge);
    anim.anim.bits_10_11 = 0;
    anim.anim.unk_1C     = 1;
    anim.anim.animIndex  = 1;
    anim.anim.unk_28     = 3;
    anim.anim.unk_20     = 4;
    anim.animTable       = NULL;
    anim.anim.unk_18     = 2;
    anim.anim.unk_26     = 2;
    anim.anim.packIndex  = actor->params.iconIndex + 1;
    BtlSprite_Load(&actor->sprite, &anim);
    BtlSprite_SetPriority(&actor->sprite, 0);
    BtlSprite_SetSortKey(&actor->sprite, I2F(1000));
    actor->radius    = 16;
    actor->x         = I2F(gSaveData.battleTouchSlots.x[actor->slot]);
    actor->y         = I2F(gSaveData.battleTouchSlots.y[actor->slot]);
    angle            = RNG_Next(0x10000);
    actor->velocityX = FX_Mul(COS2(FX_SinCosTable_, angle), FX32_ONE);
    actor->velocityY = FX_Mul(SIN2(FX_SinCosTable_, angle), FX32_ONE);
    BtlPsyMgr_Init(&actor->effect, actor->params.psychId, actor->params.unk_04);
    BtlBadge_ExecEffect_Spawn(actor);
    BtlBadge_RankingEffect_Spawn(actor);
    gBattle->touchActorCount++;
    BtlList_Append(&gBattle->badges, &actor->node, actor);
}

void BtlBadgeActor_UpdateEffect(BattleBadgeActor* actor) {
    BtlPsyMgr_Poll(&actor->effect, actor);
}

void BtlBadgeActor_ReleaseEffect(BattleBadgeActor* actor) {
    BtlPsyMgr_ReleaseArg(&actor->effect);
}

// Nonmatching: flag test codegen
BOOL BtlBadgeActor_IsVisible(BattleBadgeActor* actor) {
    s32 waiting;

    if (BtlDebug_GetSetting(BTL_DEBUG_SETTING_MODE) == BTL_DEBUG_MODE_PLAYER_ONLY) {
        return FALSE;
    }
    waiting = gBattle->flags & (BATTLE_FLAG_SPECIAL | BATTLE_FLAG_FEAT);
    if (waiting || gBattle->specialFreeze) {
        return FALSE;
    }
    if (actor->kind == BTL_BADGE_KIND_PLAYER) {
        return actor->remaining > 0;
    }
    if (actor->state == 1 || actor->state == 2 || actor->state == 4) {
        return FALSE;
    }
    return TRUE;
}

// Nonmatching: flag test codegen
BOOL BtlBadgeActor_IsMovable(BattleBadgeActor* actor) {
    s32 waiting;

    if (BtlDebug_GetSetting(BTL_DEBUG_SETTING_MODE) == BTL_DEBUG_MODE_PLAYER_ONLY) {
        return FALSE;
    }
    waiting = gBattle->flags & (BATTLE_FLAG_SPECIAL | BATTLE_FLAG_FEAT);
    if (waiting || gBattle->specialFreeze) {
        return FALSE;
    }
    if (actor->kind == BTL_BADGE_KIND_PLAYER) {
        return actor->remaining > 0;
    }
    return actor->state != 4;
}

// Nonmatching: branch layout
BOOL BtlBadgeActor_IsLrModeActive(BattleBadgeActor* actor) {
    u8  mode   = actor->lrMode;
    s32 lrHeld = gBattle->lrHeld;

    if (mode == 0) {
        return lrHeld == FALSE;
    }
    if (mode == 1) {
        return lrHeld;
    }
    return TRUE;
}

BOOL BtlBadgeActor_IsTouched(BattleBadgeActor* actor) {
    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_TAP) && BtlBadgeActor_HitTest(actor, gBattle->touchWork.x, gBattle->touchWork.y))
    {
        return TRUE;
    }
    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_DRAG) &&
        BtlBadgeActor_HitTest(actor, gBattle->touchWork.startX, gBattle->touchWork.startY) &&
        BtlBadgeActor_HitTest(actor, gBattle->touchWork.x, gBattle->touchWork.y))
    {
        return TRUE;
    }
    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_RAPID_TAP) &&
        BtlBadgeActor_HitTest(actor, gBattle->touchWork.endX, gBattle->touchWork.endY))
    {
        return TRUE;
    }
    return FALSE;
}

BOOL BtlBadgeActor_IsReleasedOn(BattleBadgeActor* actor) {
    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_TAP) && BtlBadgeActor_HitTest(actor, gBattle->touchWork.x, gBattle->touchWork.y))
    {
        return TRUE;
    }
    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_RAPID_TAP) &&
        BtlBadgeActor_HitTest(actor, gBattle->touchWork.endX, gBattle->touchWork.endY))
    {
        return TRUE;
    }
    return FALSE;
}

void BtlBadgeActor_StartUseFlash(BattleBadgeActor* actor) {
    actor->useFlashTimer = 15;
}

s16 BtlBadgeActor_UseOnce(BattleBadgeActor* actor) {
    return BtlBadgeActor_Use(actor, 1);
}

// Nonmatching: extra s16 narrowing
s16 BtlBadgeActor_Use(BattleBadgeActor* actor, s32 amount) {
    if (BtlDebug_GetSetting(BTL_DEBUG_SETTING_BADGE_FREE) == FALSE && actor->params.durationType) {
        s16 remaining = actor->remaining - amount;

        if (remaining < 0) {
            remaining = 0;
        }
        actor->remaining = remaining;
    }
    return actor->remaining;
}

BOOL BtlBadgeActor_HitTest(BattleBadgeActor* actor, s16 x, s16 y) {
    s16 radius = actor->radius;
    s32 posX   = F2I(actor->x);
    s32 posY   = F2I(actor->y);

    if (x >= posX - radius && x <= posX + radius && y >= posY - radius && y <= posY + radius) {
        return TRUE;
    }
    return FALSE;
}

// Nonmatching: loop codegen
void BtlBadgeActor_SeparateAll(void) {
    BattleBadgeActor* a;
    BattleBadgeActor* b;

    for (a = BtlList_GetHead(&gBattle->badges); a != NULL; a = BtlList_GetNext(&a->node)) {
        BOOL aMovable = BtlBadgeActor_IsMovable(a);

        for (b = BtlList_GetTail(&gBattle->badges); b != NULL; b = BtlList_GetPrev(&b->node)) {
            BOOL bMovable = BtlBadgeActor_IsMovable(b);
            s32  radius;
            s32  dx;
            s32  dy;
            s32  push;

            if (a == b) {
                continue;
            }
            if (aMovable == FALSE || bMovable == FALSE) {
                continue;
            }
            radius = (a->radius + b->radius) - 6;
            dx     = a->x - b->x;
            dy     = a->y - b->y;
            if (ABS(dx) >= I2F(radius) || ABS(dy) >= I2F(radius)) {
                continue;
            }
            push = I2F(radius) - FX_Sqrt(FX_Mul(dx, dx) + FX_Mul(dy, dy));
            if (push > 0) {
                u16 angle = FX_Atan2Idx(dy, dx);
                s32 pushX = FX_Mul(FX_CosIdx(angle), push);
                s32 pushY = FX_Mul(FX_SinIdx(angle), push);

                a->x += pushX;
                a->y += pushY;
                b->x -= pushX;
                b->y -= pushY;
            }
        }
    }
    for (a = BtlList_GetHead(&gBattle->badges); a != NULL; a = BtlList_GetNext(&a->node)) {
        s32 radius;

        if (BtlBadgeActor_IsMovable(a) == FALSE) {
            continue;
        }
        radius = a->radius;
        if (a->x < I2F(radius)) {
            a->x = I2F(radius);
        } else if (a->x > I2F(256 - radius)) {
            a->x = I2F(256 - radius);
        }
        if (a->y < I2F(radius)) {
            a->y = I2F(radius);
        } else if (a->y > I2F(192 - radius)) {
            a->y = I2F(192 - radius);
        }
    }
}

void BtlBadgeActor_Request(BattleBadgeActor* actor, s32 request) {
    if (request == 5) {
        BtlBadgeActor_PickRequest(actor);
        BtlSe_Play(SEIDX_SE_PSY_FULL);
    } else if (request == 2 && actor->params.rebootType == 0) {
        actor->request = 6;
    } else {
        actor->request = request;
    }
}

// Nonmatching: extra s16 narrowing
u32 BtlBadgeActor_RunRequest(BattleBadgeActor* actor) {
    u32                request = actor->request;
    BattleBadgeLayout* slots   = &gSaveData.battleTouchSlots;

    switch (request) {
        case 1:
            if (actor->params.bootType) {
                if (actor->params.bootType == 1) {
                    s16 bootTime = BtlBadgeActor_CalcBootTime(&actor->params, actor->level);

                    BtlBadge_TimeBoot_Spawn(actor, bootTime, bootTime);
                } else {
                    BtlBadge_ConditionBoot_Spawn(actor, actor->params.bootType);
                }
            }
            actor->state = 1;
            break;
        case 8:
            if (actor->params.bootType) {
                if (actor->params.bootType == 1) {
                    BtlBadge_TimeBoot_Spawn(actor, slots->bootTimer[actor->slot],
                                            BtlBadgeActor_CalcBootTime(&actor->params, actor->level));
                } else {
                    BtlBadge_ConditionBoot_Spawn(actor, actor->params.bootType);
                }
            }
            actor->state = 1;
            break;
        case 2:
            if (actor->params.rebootType == 1) {
                s16 rebootTime = BtlBadgeActor_CalcRebootTime(&actor->params, actor->level);

                BtlBadge_TimeBoot_Spawn(actor, rebootTime, rebootTime);
            }
            actor->state = 2;
            break;
        case 9:
            if (actor->params.rebootType == 1) {
                BtlBadge_TimeBoot_Spawn(actor, slots->bootTimer[actor->slot],
                                        BtlBadgeActor_CalcRebootTime(&actor->params, actor->level));
            }
            actor->state = 2;
            break;
        case 3:
            actor->total     = BtlBadgeActor_CalcDuration(&actor->params, actor->level);
            actor->remaining = actor->total;
            actor->state     = 3;
            break;
        case 7:
            actor->total     = BtlBadgeActor_CalcDuration(&actor->params, actor->level);
            actor->remaining = slots->remaining[actor->slot];
            actor->state     = 3;
            break;
        case 4:
            actor->state = 4;
            break;
        case 6:
            actor->state = 5;
            break;
    }
    actor->request = 0;
    return request;
}

/// Whether abilities 70, 71 and 72 are all active, which skips the boot time of every pin.
static BOOL BtlBadgeActor_HasInstantBoot(void) {
    if (BtlAbility_IsActive(70) && BtlAbility_IsActive(71) && BtlAbility_IsActive(72)) {
        return TRUE;
    }
    return FALSE;
}

void BtlBadgeActor_PickRequest(BattleBadgeActor* actor) {
    u16 bootType = actor->params.bootType;

    switch (bootType) {
        case 2:
            actor->request = 1;
            break;
        case 0:
            actor->request = 3;
            break;
        case 1:
            if (BtlBadgeActor_HasInstantBoot() || BtlBadgeActor_CalcBootTime(&actor->params, actor->level) == 0) {
                actor->request = 3;
            } else {
                actor->request = 1;
            }
            break;
    }
    if (gSaveData.unk_3142 > 1 && gBattle->musicId == 13) {
        switch (gSaveData.battleTouchSlots.state[actor->slot]) {
            case 3:
                actor->request = 7;
                break;
            case 1:
                actor->request = 8;
                break;
            case 2:
                actor->request = 9;
                break;
            case 5:
                actor->request = 6;
                break;
        }
    }
    if (gBattle->partnerId == 5) {
        actor->request = 6;
    }
    if (BtlPsyUtil_IsBrandSuppressed(actor->params.brand)) {
        actor->request = 6;
    }
    if (BtlDebug_GetSetting(BTL_DEBUG_SETTING_BADGE_SET) == 59) {
        actor->request = 6;
    }
}

const EquippedPin* BtlBadgeActor_GetEquippedPin(s32 deck, s32 slot) {
    if (deck == BTL_BADGE_DECK_EQUIPPED) {
        return &gSaveData.equippedPins[slot];
    }
    return &BtlBadgeActor_GetDeckLayout(deck)[slot];
}

BOOL BtlBadgeActor_LoadPinData(u16 pinId, RawPinData* out) {
    DatMgr_ReleaseData(DatMgr_LoadRawDataWithOffset(1, out, sizeof(RawPinData), &Iden_BadgeData, pinId * sizeof(RawPinData)));
    return TRUE;
}

// Nonmatching: branch layout
s32 BtlBadgeActor_CalcAttack(RawPinData* params, s32 level) {
    s32 attack = (params->attackGrowth * (level - 1)) + params->attack;
    u8  brand  = params->brand;

    if (brand < 13 && BtlAbility_IsActive(brand + 36)) {
        s32 scale = FX_Divide(I2F(BtlAbility_GetValue(brand + 36)), I2F(100)) + FX32_ONE;

        attack = F2I(FX_Mul(I2F(attack), scale));
    }
    switch (BtlPsyUtil_GetBrandMode()) {
        case 1:
            if (brand < 13) {
                switch (BtlPsyUtil_GetBrandRank(brand)) {
                    case 0:
                        attack = F2I(FX_Mul(I2F(attack), I2F(2)));
                        break;
                    case 1:
                        attack = F2I(FX_Mul(I2F(attack), 0x1800));
                        break;
                    case 2:
                        attack = F2I(FX_Mul(I2F(attack), 0x1333));
                        break;
                    case 12:
                        attack = F2I(FX_Mul(I2F(attack), 2048));
                        break;
                }
            }
            break;
    }
    return (s16)attack;
}

/// The uses or frames a pin lasts at a level, raised by abilities 16 and 17.
// Nonmatching: signed compare
static s32 BtlBadgeActor_CalcDuration(RawPinData* params, u16 level) {
    s32 duration = (params->durationGrowth * (level - 1)) + params->duration;

    switch (params->durationType) {
        case 2:
            if (BtlAbility_IsActive(16)) {
                duration += BtlAbility_GetValue(16);
            }
            if (duration > 10) {
                duration = 10;
            }
            break;
        case 1:
        case 3:
            if (BtlAbility_IsActive(17)) {
                s32 bonus = FX_Mul(I2F(BtlAbility_GetValue(17)), I2F(duration));

                bonus = FX_Divide(bonus, I2F(100));
                if (bonus < FX32_ONE) {
                    bonus = FX32_ONE;
                }
                duration += F2I(bonus);
            }
            break;
    }
    return (s16)duration;
}

/// The boot time of a pin at a level, in frames.
static s32 BtlBadgeActor_CalcBootTime(RawPinData* params, u16 level) {
    return (params->bootTimeGrowth * (level - 1)) + params->bootTime;
}

/// The reboot time of a pin at a level, in frames, shortened by ability 73.
// Nonmatching: extra s16 narrowing
static s32 BtlBadgeActor_CalcRebootTime(RawPinData* params, u16 level) {
    s16 rebootTime = (params->rebootTimeGrowth * (level - 1)) + params->rebootTime;

    if (BtlAbility_IsActive(73)) {
        rebootTime -= F2I(FX_Divide(FX_Mul(I2F(rebootTime), I2F(BtlAbility_GetValue(73))), I2F(100)));
    }
    return rebootTime;
}

static const EquippedPin* BtlBadgeActor_GetDeckLayout(s32 deck) {
    return BtlBadgeActor_DeckLayouts[deck];
}
