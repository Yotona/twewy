#include "Battle/Core/BtlCmdQueue.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Partner/Joshua.h"
#include "Engine/EasyTask.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/Math/Random.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlArmLockOn BtlArmLockOn;

/// One lock-on marker of Joshua's lock-on arm; it sits in one of the lock-on's two lists.
typedef struct BtlArmLockOnMarker {
    /* 0x00 */ BattleEnemyActor* target;
    /* 0x04 */ BattleSprite      sprite;
    /* 0x64 */ s16               unk_64;
    /* 0x66 */ u8                unk_66[0x2];
    /* 0x68 */ BattleListNode    node;
} BtlArmLockOnMarker; // Size: 0x74

struct BtlArmLockOn {
    /* 0x000 */ u16* command; // shared command consumed and cleared by this task
    /* 0x004 */ u8   unk_04[0x6];
    /* 0x00A */ s16  unk_0A;
    /* 0x00C */ void (*step)(BtlArmLockOn*);
    /* 0x010 */ s16                phase;
    /* 0x012 */ s16                timer;
    /* 0x014 */ BtlArmLockOnMarker markers[8];
    /* 0x3B4 */ BattleList         lists[2];
}; // Size: 0x3C4

static s32   func_ov005_020e8f68(BattleEnemyActor* target, BattleList* list, s32 maxLocks);
static void* func_ov005_020e8fb8(BtlArmLockOn* lockOn);
static void  func_ov005_020e9088(BtlArmLockOnMarker* marker);
static void  func_ov005_020e90dc(BtlArmLockOn* lockOn);
static void  func_ov005_020e9204(BtlArmLockOn* lockOn);
static s32   func_ov005_020e925c(BtlArmLockOn* lockOn);
static u16   func_ov005_020e92a8(BtlArmLockOnMarker* marker);
static void  func_ov005_020e933c(BtlArmLockOnMarker* marker, s16 arg1);
static void  func_ov005_020e951c(BtlArmLockOn* lockOn);
static void  func_ov005_020e9560(BtlArmLockOn* lockOn);
static void  func_ov005_020e95e0(BtlArmLockOn* lockOn);
static void  func_ov005_020e969c(BtlArmLockOn* lockOn);
static void  func_ov005_020e9728(BtlArmLockOn* lockOn);
static void  func_ov005_020e9750(BtlArmLockOn* lockOn);
static void  func_ov005_020e9820(BtlArmLockOn* lockOn);
static void  func_ov005_020e9934(BtlArmLockOn* lockOn);
static void  func_ov005_020e997c(BtlArmLockOn* lockOn);
static void  func_ov005_020e9a18(BtlArmLockOn* lockOn);
static s32   BtlArm_LockOn_Init(TaskPool* pool, Task* task, void* args);
static s32   BtlArm_LockOn_Update(TaskPool* pool, Task* task, void* args);
static s32   BtlArm_LockOn_Render(TaskPool* pool, Task* task, void* args);
static s32   BtlArm_LockOn_Destroy(TaskPool* pool, Task* task, void* args);
static s32   BtlArm_LockOn_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlArm_LockOn = {"Tsk_BtlArm_LockOn", BtlArm_LockOn_RunTask, sizeof(BtlArmLockOn)};

static const u16 data_ov005_020f0258[5][2] = {
    {0, 0},
    {1, 0},
    {2, 5},
    {3, 6},
    {4, 7},
};

static s32 func_ov005_020e8f68(BattleEnemyActor* target, BattleList* list, s32 maxLocks) {
    BtlArmLockOnMarker* marker = BtlList_GetHead(list);

    while (marker != NULL) {
        if (target == marker->target && marker->unk_64 > maxLocks) {
            return 1;
        }
        marker = BtlList_GetNext(&marker->node);
    }
    return 0;
}

static void* func_ov005_020e8fb8(BtlArmLockOn* lockOn) {
    BattleEnemyActor* unit;
    void*             closest;
    s32               closestDistance = 0x100000;
    s32               facing;
    s32               delta;
    s32               distance;

    closest = NULL;
    unit    = BtlList_GetHead(&gBattle->enemiesSub);
    if (unit != NULL) {
        do {
            if (gBattle->partner->isFlipped == 0) {
                facing = 1;
            } else {
                facing = 0;
            }
            if (BtlMgr_IsTargetOnSide(unit, facing) && (func_ov005_020e8f68(unit, &lockOn->lists[1], lockOn->unk_0A) == 0)) {
                delta    = unit->actor.position.x - gBattle->partner->position.x;
                distance = delta < 0 ? -delta : delta;
                if (closestDistance > distance) {
                    closestDistance = delta < 0 ? -delta : delta;
                    closest         = unit;
                }
            }
            unit = BtlList_GetNext(&unit->node);
        } while (unit != NULL);
    }
    return closest;
}

static void func_ov005_020e9088(BtlArmLockOnMarker* marker) {
    if (BtlCmdQueue_IsPartnerJumping()) {
        BtlArm_Laser_CreateTask(marker->target);
    } else {
        BtlSprite_SetAnim((&marker->sprite), 1, 1);
        BtlSprite_Restart((&marker->sprite));
    }
    gBattle->lockOnTarget = marker->target;
}

static void func_ov005_020e90dc(BtlArmLockOn* lockOn) {
    struct {
        s32 x, y;
    } position;
    BtlArmLockOnMarker* next;
    BtlArmLockOnMarker* marker;
    BattleEnemyActor*   enemy;
    s32                 facing;

    marker = BtlList_GetHead((&lockOn->lists[1]));
    if (marker != NULL) {
        do {
            enemy = marker->target;
            if ((enemy->flags196.bits.b0 != 1) && (enemy->flags196.bits.b3 != 1)) {
                if ((gBattle->flags & BATTLE_FLAG_NO_GUARD_TURN) == 0) {
                    if (gBattle->partner->isFlipped == 0) {
                        facing = 1;
                    } else {
                        facing = 0;
                    }
                    if (BtlMgr_IsTargetOnSide(enemy, facing) && BtlEnmAi_FindSubSpotFromHome(enemy, &position.x)) {
                        enemy->actor.position.x = enemy->homeX = position.x;
                        enemy->actor.position.y = enemy->homeY = position.y;
                        BtlEnmAi_FacePartner(enemy);
                        BtlMgr_RecordDamageDealt(1, 0);
                        BtlHit_Stagger(1, &enemy->actor, 120);
                    }
                }
            }
            next = BtlList_GetNext(&marker->node);
            BtlList_Remove((&lockOn->lists[1]), &marker->node);
            BtlList_Append((&lockOn->lists[0]), &marker->node, marker);
            marker = next;
        } while (next != NULL);
    }
    lockOn->unk_0A = 0;
}

static void func_ov005_020e9204(BtlArmLockOn* lockOn) {
    BtlArmLockOnMarker* next;
    BtlArmLockOnMarker* marker;

    marker = BtlList_GetHead(&lockOn->lists[1]);
    if (marker != NULL) {
        do {
            next = BtlList_GetNext(&marker->node);
            BtlList_Remove(&lockOn->lists[1], &marker->node);
            BtlList_Append(&lockOn->lists[0], &marker->node, marker);
            marker = next;
        } while (next != NULL);
    }
    lockOn->unk_0A = 0;
}

static s32 func_ov005_020e925c(BtlArmLockOn* lockOn) {
    s16                 var_r4 = 0;
    BtlArmLockOnMarker* marker;

    marker = BtlList_GetHead(&lockOn->lists[1]);
    if (marker != NULL) {
        do {
            if ((marker->unk_64) >= 2) {
                var_r4 += 1;
            }
            marker = BtlList_GetNext((&marker->node));
        } while (marker != NULL);
    }
    if (var_r4 >= 3) {
        return 1;
    }
    return 0;
}

static u16 func_ov005_020e92a8(BtlArmLockOnMarker* marker) {
    s16 tier;
    u16 roll;

    roll = RNG_Next(2);
    tier = marker->unk_64;
    if (tier < 2) {
        return data_ov005_020f0258[0][roll];
    }
    if (tier < 3) {
        return data_ov005_020f0258[1][roll];
    }
    if (tier < 4) {
        return data_ov005_020f0258[2][roll];
    }
    if (tier < 5) {
        return data_ov005_020f0258[3][roll];
    }
    return data_ov005_020f0258[4][roll];
}

static void func_ov005_020e933c(BtlArmLockOnMarker* marker, s16 arg1) {
    s32 firstVariant;
    s16 count;
    s16 attackOffset = arg1;
    s32 i;
    s32 variant;

    switch (func_ov005_020e92a8(marker)) {
        case 0: {
            s32 loopOffset = attackOffset;
            count          = marker->unk_64;
            if (count > 5) {
                count = 5;
            }
            variant = RNG_Next(3);
            i       = 0;
            if (count <= 0) {
                return;
            }
            do {
                BtlArm_Obs_CreateOnEnemy(marker->target, 0, (s16)variant, loopOffset);
                i += 1;
                loopOffset += 16;
                variant += 1;
            } while (i < count);
            return;
        }
        case 1:
            BtlArm_Obs_CreateOnEnemy(marker->target, 1, (s16)RNG_Next(2), attackOffset);
            return;
        case 2:
            BtlArm_Obs_CreateOnEnemy(marker->target, 2, 0, attackOffset);
            return;
        case 3:
            BtlArm_Obs_CreateOnEnemy(marker->target, 3, 0, attackOffset);
            return;
        case 4:
            BtlArm_Obs_CreateOnEnemy(marker->target, 4, 0, attackOffset);
            return;
        case 5:
            BtlArm_Obs_CreateOnEnemy(marker->target, 0, (s16)RNG_Next(3), attackOffset);
            BtlArm_Obs_CreateOnEnemy(marker->target, 1, (s16)RNG_Next(2), (attackOffset + 16));
            return;
        case 6:
            firstVariant = RNG_Next(2);
            BtlArm_Obs_CreateOnEnemy(marker->target, 1, (s16)firstVariant, attackOffset);
            BtlArm_Obs_CreateOnEnemy(marker->target, 1, (s16)(firstVariant + 1), (attackOffset + 16));
            return;
        case 7:
            BtlArm_Obs_CreateOnEnemy(marker->target, 1, (s16)RNG_Next(2), attackOffset);
            BtlArm_Obs_CreateOnEnemy(marker->target, 2, 0, (attackOffset + 16));
            return;
        default:
            return;
    }
}

static void func_ov005_020e951c(BtlArmLockOn* lockOn) {
    BtlArmLockOnMarker* marker;
    s16                 attackOffset = 0;

    marker = BtlList_GetHead(&lockOn->lists[1]);
    if (marker == NULL) {
        return;
    }
    do {
        func_ov005_020e933c(marker, attackOffset);
        attackOffset += 8;
        marker = BtlList_GetNext(&marker->node);
    } while (marker != NULL);
}

static void func_ov005_020e9560(BtlArmLockOn* lockOn) {
    s32                 i      = 0;
    BtlArmLockOnMarker* marker = lockOn->markers;

    for (; i < 8; i++) {
        marker->target = NULL;
        marker->unk_64 = 0;
        BtlList_Append(&lockOn->lists[0], &marker->node, marker);
        BtlSprite_LoadDirect(1, &marker->sprite, &Iden_BtlMenu, 0x34, 0x36, 0x35, 0x3FU, 0);
        marker++;
    }
}

static void func_ov005_020e95e0(BtlArmLockOn* lockOn) {
    BtlArmLockOnMarker* marker;
    BtlArmLockOnMarker* next;
    s32                 facing;

    marker = BtlList_GetHead(&lockOn->lists[1]);
    if (marker == NULL) {
        return;
    }
    do {
        next = BtlList_GetNext(&marker->node);
        if (gBattle->partner->isFlipped == 0) {
            facing = 1;
        } else {
            facing = 0;
        }
        if (BtlMgr_IsTargetOnSide(marker->target, facing) == 0) {
            BtlList_Remove(&lockOn->lists[1], &marker->node);
            BtlList_Append(&lockOn->lists[0], &marker->node, marker);
        } else {
            if (SpriteMgr_IsAnimationFinished(&marker->sprite.sprite)) {
                BtlSprite_SetAnim(&marker->sprite, 0, 0);
            }
            BtlSprite_Update(&marker->sprite);
        }
        marker = next;
    } while (next != NULL);
}

static void func_ov005_020e969c(BtlArmLockOn* lockOn) {
    BtlArmLockOnMarker* marker;
    BattleEnemyActor*   target;

    marker = BtlList_GetHead(&lockOn->lists[1]);
    if (marker == NULL) {
        return;
    }
    do {
        target = marker->target;
        BtlSprite_SetPosition(
            &marker->sprite, BtlStage_ToScreenX(1, target->actor.position.x + (target->actor.centerOffsetX << 0xC)),
            BtlStage_ToScreenY(1, target->actor.position.y, target->actor.position.z - (target->actor.centerHeight << 0xC)));
        BtlSprite_SetSortKey(&marker->sprite, 11);
        BtlSprite_Render(&marker->sprite);
        marker = BtlList_GetNext(&marker->node);
    } while (marker != NULL);
}

static void func_ov005_020e9728(BtlArmLockOn* lockOn) {
    s32 i;

    for (i = 0; i < 8; i++) {
        BtlSprite_Release(&lockOn->markers[i].sprite);
    }
}

static void func_ov005_020e9750(BtlArmLockOn* lockOn) {
    u16* temp_r1;
    u16  temp_r2;

    temp_r1 = lockOn->command;
    temp_r2 = *temp_r1;
    if (temp_r2) {
        *temp_r1 = 0;
    }
    switch (temp_r2) {
        case 3:
            lockOn->step  = func_ov005_020e9a18;
            lockOn->phase = 0;
            lockOn->timer = 0;
            return;
        case 8:
            func_ov005_020e9204(lockOn);
            return;
        case 1:
        case 4:
        case 5:
            lockOn->step  = func_ov005_020e9820;
            lockOn->phase = 0;
            lockOn->timer = 0;
            return;
        case 2:
            if (BtlCmdQueue_IsPartnerJumping()) {
                lockOn->step  = func_ov005_020e997c;
                lockOn->phase = 0;
                lockOn->timer = 0;
                return;
            }
            lockOn->step  = func_ov005_020e9934;
            lockOn->phase = 0;
            lockOn->timer = 0;
            return;
        default:
            return;
    }
}

static void func_ov005_020e9820(BtlArmLockOn* lockOn) {
    BtlArmLockOnMarker* freeMarker;
    BtlArmLockOnMarker* marker;
    BattleEnemyActor*   target;

    target = func_ov005_020e8fb8(lockOn);
    if (target == NULL) {
        lockOn->unk_0A = (lockOn->unk_0A + 1);
        target         = func_ov005_020e8fb8(lockOn);
    }
    if (target == NULL) {
        lockOn->unk_0A            = 0;
        gBattle->cmdCancelRequest = 1;
        lockOn->step              = func_ov005_020e9750;
        lockOn->phase             = 0;
        lockOn->timer             = 0;
        return;
    }
    marker = BtlList_GetHead(&lockOn->lists[1]);
    while (marker != NULL) {
        if (target == marker->target) {
            marker->unk_64 = (marker->unk_64 + 1);
            func_ov005_020e9088(marker);
            lockOn->step  = func_ov005_020e9750;
            lockOn->phase = 0;
            lockOn->timer = 0;
            return;
        }
        marker = BtlList_GetNext(&marker->node);
    }
    freeMarker = BtlList_GetHead(&lockOn->lists[0]);
    if (freeMarker != NULL) {
        freeMarker->target = target;
        freeMarker->unk_64 = 1;
        func_ov005_020e9088(freeMarker);
        BtlList_Remove(&lockOn->lists[0], &freeMarker->node);
        BtlList_Append(&lockOn->lists[1], &freeMarker->node, freeMarker);
    }
    lockOn->step  = func_ov005_020e9750;
    lockOn->phase = 0;
    lockOn->timer = 0;
}

static void func_ov005_020e9934(BtlArmLockOn* lockOn) {
    if (func_ov005_020e925c(lockOn)) {
        BtlArm_Obs_CreateTask();
    } else {
        func_ov005_020e951c(lockOn);
    }
    func_ov005_020e9204(lockOn);
    lockOn->step  = func_ov005_020e9750;
    lockOn->phase = 0;
    lockOn->timer = 0;
}

static void func_ov005_020e997c(BtlArmLockOn* lockOn) {

    switch (lockOn->phase) {
        case 0:
            if (lockOn->timer == 0) {
                lockOn->timer = 24;
            }
            lockOn->timer = (lockOn->timer - 1);
            if ((lockOn->timer) > 0) {
                return;
            }
            lockOn->phase = (lockOn->phase + 1);
            lockOn->timer = 0;
            return;
        case 1:
            if ((lockOn->unk_0A) < 5) {
                BtlArm_Element_CreateTask();
            } else {
                BtlArm_Angel_CreateTask();
            }
            func_ov005_020e9204(lockOn);
            lockOn->step  = func_ov005_020e9750;
            lockOn->phase = 0;
            lockOn->timer = 0;
            return;
    }
}

static void func_ov005_020e9a18(BtlArmLockOn* lockOn) {

    switch (lockOn->phase) {
        case 0:
            BtlSe_PlayAtSubX(SEIDX_SE_JOSHUA_GEKISHA, gBattle->partner->position.x);
#ifdef REGION_USA
            if (EasyFade_IsFading() == 0) {
                EasyFade_FadeBothDisplays(FADER_SMOOTH, 16, 0x1000);
            }
#else
            EasyFade_FadeBothDisplays(FADER_SMOOTH, 16, 0x1000);
#endif
            lockOn->phase = (lockOn->phase + 1);
            return;
        case 1:
            if (lockOn->timer == 0) {
#ifdef REGION_USA
                if (EasyFade_IsFading() == 0) {
                    EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x800);
                }
#else
                EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x800);
#endif
                func_ov005_020e90dc(lockOn);
                lockOn->timer = (lockOn->timer + 1);
            }
            if (EasyFade_IsFading()) {
                return;
            }
            lockOn->step  = func_ov005_020e9750;
            lockOn->phase = 0;
            lockOn->timer = 0;
            return;
    }
}

static s32 BtlArm_LockOn_Init(TaskPool* pool, Task* task, void* args) {
    BtlArmLockOn* lockOn = task->data;

    MI_CpuSet(lockOn, 0, sizeof(BtlArmLockOn));
    lockOn->command = args;
    lockOn->unk_0A  = 0;
    BtlList_Init(&lockOn->lists[0]);
    BtlList_Init(&lockOn->lists[1]);
    func_ov005_020e9560(lockOn);
    lockOn->step  = func_ov005_020e9750;
    lockOn->phase = 0;
    lockOn->timer = 0;
    return 1;
}

static s32 BtlArm_LockOn_Update(TaskPool* pool, Task* task, void* args) {
    BtlArmLockOn* lockOn = task->data;

    if (lockOn->step != NULL) {
        lockOn->step(lockOn);
    }
    func_ov005_020e95e0(lockOn);
    return 1;
}

static s32 BtlArm_LockOn_Render(TaskPool* pool, Task* task, void* args) {
    BtlArmLockOn* lockOn = task->data;

    if (gBattle->flags & BATTLE_FLAG_FEAT) {
        return 1;
    }
    if (BtlCmdQueue_IsPartnerJumping() == 0) {
        func_ov005_020e969c(lockOn);
    }
    return 1;
}

static s32 BtlArm_LockOn_Destroy(TaskPool* pool, Task* task, void* args) {
    func_ov005_020e9728(task->data);
    return 1;
}

static s32 BtlArm_LockOn_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlArm_LockOn_Init,
        .update     = BtlArm_LockOn_Update,
        .render     = BtlArm_LockOn_Render,
        .cleanup    = BtlArm_LockOn_Destroy,
    };
    if (BtlMgr_IsStageFrozen(stage)) {
        return 1;
    }
    return stages.iter[stage](pool, task, args);
}
