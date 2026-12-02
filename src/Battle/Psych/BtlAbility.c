#include "Battle/Psych/BtlAbility.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Engine/File/DatMgr.h"
#include "Player/Inventory.h"
#include "Player/Inventory/Items.h"

static char Path_AbilityData[0x18] = "Data/AbilityData.bin";
static char Path_ItemData[0x18]    = "Apl_Tak/ItemData.bin";

const u32 data_ov003_020da738 = 4;

static const BinIdentifier Iden_AbilityData = {3, (char*)&Path_AbilityData};

const BinIdentifier Iden_ItemData = {3, (char*)&Path_ItemData};

void BtlAbility_Clear(void) {
    BattleActiveAbility* abilities = gBattle->abilities;

    for (s32 i = 0; i < 14; i++) {
        abilities[i].id = 255;
    }
}

void BtlAbility_AddThreads(const u16* items, s32 partner) {
    RawItemData item;

    for (s32 i = 0; i < 4; i++) {
        if (func_02023b7c(items[i])) {
            Data_LoadToBuffer(1, item, &Iden_ItemData, Inventory_GetCategorizedIndex(items[i]));
            if (item.unk_10 != 255) {
                BtlAbility_Add(item.unk_10, partner, -1);
            }
        }
    }
}

void BtlAbility_Add(s32 id, s32 partner, u32 badgeSlot) {
    u32                  forPlayer = 1;
    BattleActiveAbility* abilities;
    BattleAbility        ability;
    s32                  i;

    abilities = gBattle->abilities;
    func_020274ac(&ability, id, &Iden_AbilityData);
    if (partner >= 0 && partner <= 2) {
        forPlayer = 0;
        if (ability.users.partners[partner] == 0) {
            return;
        }
    } else if (ability.users.player == 0) {
        return;
    }
    for (i = 0; i < 14; i++) {
        if (abilities[i].id == 255) {
            abilities[i].id        = id;
            abilities[i].forPlayer = forPlayer;
            abilities[i].ability   = ability;
            abilities[i].badgeSlot = badgeSlot;
            return;
        }
    }
}

/// Whether an ability granted to the player (`forPlayer`) passes `filter`: 0 = either side, 1 = the player only,
/// 2 = the partner only.
static s32 BtlAbility_MatchesSide(s32 filter, s32 forPlayer) {
    switch (filter) {
        case 0:
            break;
        case 1:
            if (forPlayer == 0) {
                return 0;
            }
            break;
        case 2:
            if (forPlayer) {
                return 0;
            }
            break;
    }
    return 1;
}

/// Whether the badge granting an ability is still in play; abilities not granted by a badge always are.
// Nonmatching: the `state == 4 || state == 5` test is range-folded.
static s32 BtlAbility_IsSourceActive(s32 badgeSlot) {
    BattleBadgeActor* badge;

    if (badgeSlot == -1) {
        return 1;
    }
    for (badge = BtlList_GetHead(&gBattle->badges); badge != NULL; badge = BtlList_GetNext(&badge->node)) {
        if (badge->slot != badgeSlot) {
            continue;
        }
        if (badge->state == 4 || badge->state == 5) {
            return 0;
        }
        if (badge->state == 0 && (badge->request == 4 || badge->request == 6)) {
            return 0;
        }
        return 1;
    }
    return 0;
}

static s32 BtlAbility_IsActiveFor(s32 effect, s32 filter) {
    BattleActiveAbility* abilities = gBattle->abilities;
    const BattleAbility* ability;
    s32                  i;
    s32                  j;

    for (i = 0; i < 14; i++) {
        BattleActiveAbility* active = &abilities[i];

        if (active->id == 255 || BtlAbility_MatchesSide(filter, active->forPlayer) == 0 ||
            BtlAbility_IsSourceActive(active->badgeSlot) == 0)
        {
            continue;
        }
        ability = &active->ability;
        for (j = 0; j < 4; j++) {
            if (effect == ability->effects[j].effect) {
                return 1;
            }
        }
    }
    return 0;
}

s32 BtlAbility_IsActive(s32 effect) {
    return BtlAbility_IsActiveFor(effect, 0);
}

s32 BtlAbility_IsActiveForPlayer(s32 effect) {
    return BtlAbility_IsActiveFor(effect, 1);
}

s32 BtlAbility_IsActiveForPartner(s32 effect) {
    return BtlAbility_IsActiveFor(effect, 2);
}

// Nonmatching: register allocation differs.
static s32 BtlAbility_GetValueFor(s32 effect, s32 filter) {
    BattleActiveAbility* abilities = gBattle->abilities;
    const BattleAbility* ability;
    s32                  i;
    s32                  j;
    s32                  total = 0;

    for (i = 0; i < 14; i++) {
        BattleActiveAbility* active = &abilities[i];

        if (active->id == 255 || BtlAbility_MatchesSide(filter, active->forPlayer) == 0 ||
            BtlAbility_IsSourceActive(active->badgeSlot) == 0)
        {
            continue;
        }
        ability = &active->ability;
        for (j = 0; j < 4; j++) {
            if (effect != ability->effects[j].effect) {
                continue;
            }
            switch (effect) {
                case 6:
                case 10:
                case 11:
                case 15:
                case 33:
                    return ability->effects[j].amount;
                default:
                    total += ability->effects[j].amount;
                    break;
            }
        }
    }
    return total;
}

s32 BtlAbility_GetValue(s32 effect) {
    return BtlAbility_GetValueFor(effect, 0);
}

s32 BtlAbility_GetPlayerValue(s32 effect) {
    return BtlAbility_GetValueFor(effect, 1);
}

s32 BtlAbility_GetPartnerValue(s32 effect) {
    return BtlAbility_GetValueFor(effect, 2);
}
