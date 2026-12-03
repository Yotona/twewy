#include "Battle/BattleRegion.h"

#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Psych/BtlBadgeActor.h"
#include "Battle/Psych/BtlBadgeMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlBadge.h"
#include "Engine/EasyTask.h"
#include "Engine/IO/Input.h"
#include "FixedPoint.h"
#include "Save/Savefile.h"

#include <nitro/mi/cpumem.h>

static void BtlBadgeMgr_UpdateAll(void);

void BtlBadgeMgr_Clear(void) {
    gBattle->touchActorCount = 0;
    BtlList_Init(&gBattle->badges);
}

void BtlBadgeMgr_SaveSlots(void) {
    BattleBadgeActor*  actor;
    BattleBadgeLayout* table = &gSaveData.battleTouchSlots;

    actor = BtlList_GetHead(&gBattle->badges);
    MI_CpuSet(table->state, 0, 6);
    if (actor && actor->kind == BTL_BADGE_KIND_PLAYER) {
        table->playerX = F2I(actor->x);
        table->playerY = F2I(actor->y);
        actor          = BtlList_GetNext(&actor->node);
    }
    while (actor) {
#ifdef REGION_USA
        if (actor->effect.state != 60 || actor->state != 3) {
            table->x[actor->slot] = F2I(actor->x);
            table->y[actor->slot] = F2I(actor->y);
        }
#else
        table->x[actor->slot] = F2I(actor->x);
        table->y[actor->slot] = F2I(actor->y);
#endif
        if (gBattle->musicId != 13) {
            table->state[actor->slot] = 0;
        } else {
            table->state[actor->slot]     = actor->state;
            table->remaining[actor->slot] = actor->remaining;
            table->bootTimer[actor->slot] = actor->bootTimer;
        }
        actor = BtlList_GetNext(&actor->node);
    }
}

void BtlBadgeMgr_QueueAbilities(s32 deck) {
    RawPinData pin;

    for (u16 i = 0; i < 6; i++) {
        u16 pinId = BtlBadgeActor_GetEquippedPin(deck, i)->pinID;

        if (pinId != 0xFFFF) {
            BtlBadgeActor_LoadPinData(pinId, &pin);
            if (BtlPsyUtil_IsBrandSuppressed(pin.brand) == 0 && pin.abilityId != 255) {
                BtlAbility_Add(pin.abilityId, -1, i);
            }
        }
    }
}

void BtlBadgeMgr_SpawnBadges(s32 deck) {
    EasyTask_CreateTask(&gBattle->commonPool, &Tsk_BtlBadge_Special, NULL, 0, NULL, NULL);
    for (u16 i = 0; i < 6; i++) {
        const EquippedPin* equipped = BtlBadgeActor_GetEquippedPin(deck, i);

        if (equipped->pinID == 0xFFFF) {
            continue;
        }

        BattleBadgeSpawn spawn;
        RawPinData       pin;
        BtlBadgeActor_LoadPinData(equipped->pinID, &pin);
        spawn.pinId  = equipped->pinID;
        spawn.level  = equipped->flags.bits.level;
        spawn.lrMode = equipped->unk_08;
        spawn.pin    = &pin;
        spawn.slot   = i;
        switch (pin.durationType) {
            case 2:
                BtlBadge_Stock_Spawn(&spawn);
                break;
            case 1:
            case 3:
                BtlBadge_Gauge_Spawn(&spawn);
                break;
            default:
                BtlBadge_Spawn(&spawn);
                break;
        }
        switch (pin.psychId) {
            case 9:
            case 14:
            case 18:
            case 40:
                gBattle->touchWork.flags |= BTL_TOUCH_ALLOW_RAPID_TAP;
                break;
            case 15:
            case 17:
            case 26:
                gBattle->touchWork.flags |= BTL_TOUCH_ALLOW_SCRIBBLE;
                break;
        }
    }
    BtlBadgeMgr_UpdateAll();
}

/// Separates the new badges and picks the state every pin badge starts in.
static void BtlBadgeMgr_UpdateAll(void) {
    BattleBadgeActor* actor = BtlList_GetHead(&gBattle->badges);

    BtlBadgeActor_SeparateAll();
    while (actor) {
        if (actor->kind != BTL_BADGE_KIND_PLAYER) {
            BtlBadgeActor_PickRequest(actor);
        }
        actor = BtlList_GetNext(&actor->node);
    }
}

BOOL BtlBadgeMgr_AnyActive(void) {
    for (BattleBadgeActor* actor = BtlList_GetHead(&gBattle->badges); actor != NULL; actor = BtlList_GetNext(&actor->node)) {
        if (actor->kind != BTL_BADGE_KIND_PLAYER && actor->lrMode != 2) {
            return TRUE;
        }
    }
    return FALSE;
}

/// Puts every badge back on the start position of its deck slot.
static void BtlBadgeMgr_ResetPositions(void) {
    for (BattleBadgeActor* actor = BtlList_GetHead(&gBattle->badges); actor != NULL; actor = BtlList_GetNext(&actor->node)) {
        actor->x = I2F(data_0205c19d[actor->slot * 2]);
        actor->y = I2F(data_0205c19d[actor->slot * 2 + 1]);
    }
}

void BtlBadgeMgr_ClearDrag(void) {
    for (BattleBadgeActor* actor = BtlList_GetHead(&gBattle->badges); actor != NULL; actor = BtlList_GetNext(&actor->node)) {
        actor->dragged = FALSE;
    }
}

void BtlBadgeMgr_DebugDrag(void) {
    BattleBadgeActor* actor;
    BattleBadgeActor* selected = NULL;

    if (InputStatus.buttonState.pressedButtons & INPUT_BUTTON_SELECT) {
        BtlBadgeMgr_ResetPositions();
    } else {
        for (actor = BtlList_GetHead(&gBattle->badges); actor != NULL; actor = BtlList_GetNext(&actor->node)) {
            BOOL movable = BtlBadgeActor_IsMovable(actor);

            if (actor->dragged) {
                if (movable && BtlTouch_IsGesture(BTL_TOUCH_GESTURE_DRAG)) {
                    selected = actor;
                } else {
                    actor->dragged = FALSE;
                }
            }
            if (selected == NULL && BtlTouch_IsGesture(BTL_TOUCH_GESTURE_DRAG) && movable) {
                if (BtlBadgeActor_HitTest(actor, gBattle->touchWork.x, gBattle->touchWork.y)) {
                    selected       = actor;
                    actor->dragged = TRUE;
                }
            }
        }
        if (selected) {
            selected->x = I2F(gBattle->touchWork.x);
            selected->y = I2F(gBattle->touchWork.y);
        }
        BtlBadgeActor_SeparateAll();
    }
}
