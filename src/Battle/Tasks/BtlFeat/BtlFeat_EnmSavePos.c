#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Psych/BtlMic.h"
#include "Battle/Tasks/BtlFeat.h"
#include "Engine/Core/Memory.h"
#include "SpriteMgr.h"

/// The enemies saved for each screen.
typedef struct BtlFeatEnmSnapshots {
    /* 0x00 */ u16                 subCount;
    /* 0x02 */ u16                 mainCount;
    /* 0x04 */ BtlFeatEnmSnapshot* main;
    /* 0x08 */ BtlFeatEnmSnapshot* sub;
} BtlFeatEnmSnapshots; // Size: 0xC

static BtlFeatEnmSnapshots sFeatEnmSnapshots;

/// Count the number of active enemy units in the list.
static u16 BtlFeat_CountActiveEnm(BattleList* list) {
    u16               count = 0;
    BattleEnemyActor* unit  = BtlList_GetHead(list);
    while (unit) {
#ifdef REGION_USA
        if ((unit->actor.flags & ACTOR_FLAG_DEFEATED) == 0)
#endif
            count++;
        unit = BtlList_GetNext(&unit->node);
    }
    return count;
}

/// Save the current state of all active enemy units in the list.
static u16 BtlFeat_SaveEnmList(BattleList* list, BtlFeatEnmSnapshot** snapshots) {
    u16                 index   = 0;
    u16                 count   = BtlFeat_CountActiveEnm(list);
    BtlFeatEnmSnapshot* entries = Mem_AllocHeapTail(&gDebugHeap, count * sizeof(*entries));
    Mem_SetSequence(&gDebugHeap, entries, "S_FeatEnm_SavePos");
    *snapshots             = entries;
    BattleEnemyActor* unit = BtlList_GetHead(list);
    while (unit) {
#ifdef REGION_USA
        if ((unit->actor.flags & ACTOR_FLAG_DEFEATED) == 0) {
            entries[index].actor = unit->actor;
            entries[index].unit  = unit;
            index++;
        }
        unit = BtlList_GetNext(&unit->node);
#else
        entries[index].actor = unit->actor;
        entries[index].unit  = unit;
        unit                 = BtlList_GetNext(&unit->node);
        index++;
#endif
    }
    return count;
}

/// Set a pending command for all active enemy units in the list.
static void BtlFeat_SetEnmListCommand(BattleList* list, BattleActorCommand command) {
    BattleEnemyActor* unit = BtlList_GetHead(list);
    while (unit) {
        BtlActor_SetPendingCommand(&unit->actor, command);
        unit = BtlList_GetNext(&unit->node);
    }
}

/// Restore the state of enemy units from snapshots.
static void BtlFeat_RestoreEnmList(BattleList* list, BtlFeatEnmSnapshot* snapshots, u32 count) {
    for (u16 i = 0; i < count; i++) {
        BattleEnemyActor* unit = BtlList_GetHead(list);
        while (unit) {
            if (snapshots[i].unit == unit) {
                unit->actor = snapshots[i].actor;
                break;
            }
            unit = BtlList_GetNext(&unit->node);
        }
    }
}

void BtlFeat_SaveEnmPos(void) {
    sFeatEnmSnapshots.subCount  = BtlFeat_SaveEnmList(&gBattle->enemiesSub, &sFeatEnmSnapshots.sub);
    sFeatEnmSnapshots.mainCount = BtlFeat_SaveEnmList(&gBattle->enemiesMain, &sFeatEnmSnapshots.main);
}

void BtlFeat_RestoreEnmPos(void) {
    if (sFeatEnmSnapshots.sub) {
        BtlFeat_RestoreEnmList(&gBattle->enemiesSub, sFeatEnmSnapshots.sub, sFeatEnmSnapshots.subCount);
        Mem_Free(&gDebugHeap, sFeatEnmSnapshots.sub);
        sFeatEnmSnapshots.sub = NULL;
    }

    if (sFeatEnmSnapshots.main) {
        BtlFeat_RestoreEnmList(&gBattle->enemiesMain, sFeatEnmSnapshots.main, sFeatEnmSnapshots.mainCount);
        Mem_Free(&gDebugHeap, sFeatEnmSnapshots.main);
        sFeatEnmSnapshots.main = NULL;
    }
}

void BtlFeat_HaltEnm(void) {
    BtlFeat_SetEnmListCommand(&gBattle->enemiesSub, ACTOR_CMD_FEAT);
    BtlFeat_SetEnmListCommand(&gBattle->enemiesMain, ACTOR_CMD_FEAT);
}

void BtlFeat_ForEachEnmSnapshot(s32 mode, BtlFeatEnmSnapshotCallback callback, void* args) {
    BtlFeatEnmSnapshot* entries;
    u16                 count;
    if (mode == 1) {
        count   = sFeatEnmSnapshots.subCount;
        entries = sFeatEnmSnapshots.sub;
    } else {
        count   = sFeatEnmSnapshots.mainCount;
        entries = sFeatEnmSnapshots.main;
    }
    for (u16 i = 0; i < count; i++)
        callback(mode, &entries[i], args);
}
