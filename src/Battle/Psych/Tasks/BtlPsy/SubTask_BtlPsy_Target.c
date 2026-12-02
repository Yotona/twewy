#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

// List payload shared by target markers and psych target lookup helpers.
typedef struct BtlPsyTargetArgs {
    BattleList*  list;
    BattleActor* actor;
} BtlPsyTargetArgs; // Size: 0x8

typedef struct BtlPsyTarget {
    /* 0x00 */ BattleList*       list;
    /* 0x04 */ BattlePsychTarget entry;
    /* 0x18 */ BattleSprite      sprite;
} BtlPsyTarget; // Size: 0x78

static const TaskHandle SubTask_BtlPsy_Target;

static s32 SubTask_BtlPsy_Target_CreateTask(BattleList* list, BattleActor* actor) {
    BtlPsyTargetArgs args;

    args.list  = list;
    args.actor = actor;
    return BtlPsyUtil_CreateTask(&SubTask_BtlPsy_Target, &args);
}

static s32 SubTask_BtlPsy_Target_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlPsyTargetArgs* arg = args;
    BtlPsyTarget*     self;

    switch (stage) {
        default:
        case 0:
            self = task->data;
            MI_CpuSet(self, 0, sizeof(*self));
            self->list         = arg->list;
            self->entry.taskId = ((u32)task->generation << 16) | (u32)task->id;
            self->entry.actor  = arg->actor;
            BtlList_Append(self->list, &self->entry.node, &self->entry);
            BtlSe_PlayAtMainX(332, self->entry.actor->position.x);
            BtlPsyAnim_Load(&self->sprite, 2, 1, 16, 1);
            return 1;
        case 1:
            self = task->data;
            if (self->entry.actor == NULL) {
                BtlList_Remove(self->list, &self->entry.node);
                return 0;
            }
            if ((self->entry.actor->flags & ACTOR_FLAG_DEFEATED) || (self->entry.actor->flags & ACTOR_FLAG_INTANGIBLE)) {
                BtlList_Remove(self->list, &self->entry.node);
                return 0;
            }
            if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                BtlPsyAnim_SetAnim(&self->sprite, 17, 0);
            }
            BtlSprite_Update(&self->sprite);
            return 1;
        case 2:
            self = task->data;
            BtlSprite_SetPosition(&self->sprite, self->entry.actor->screenX,
                                  (s16)(self->entry.actor->screenY - self->entry.actor->centerHeight));
            BtlSprite_Render(&self->sprite);
            return 1;
        case 3:
            self = task->data;
            BtlSprite_Release(&self->sprite);
            return 1;
    }
}

void SubTask_BtlPsy_Target_InitList(BattleList* list) {
    BtlList_Init(list);
}

void SubTask_BtlPsy_Target_ClearList(BattleList* list) {
    if (SubTsk_BtlPsy_Thunder_IsEmpty(list)) {
        return;
    }
    do {
        SubTsk_BtlPsy_Thunder_RemoveFirst(list);
    } while (SubTsk_BtlPsy_Thunder_IsEmpty(list) == 0);
}

void SubTask_BtlPsy_Target_Add(BattleList* list, BattleActor* actor) {
    if (actor->flags & ACTOR_FLAG_DEFEATED) {
        return;
    }
    if (actor->flags & ACTOR_FLAG_INTANGIBLE) {
        return;
    }
    SubTask_BtlPsy_Target_CreateTask(list, actor);
}

void SubTask_BtlPsy_Target_Remove(BattleList* list, BattleActor* actor) {
    BattlePsychTarget* entry = SubTsk_BtlPsy_Thunder_Find(list, actor);

    SubTsk_BtlPsy_Thunder_RemoveEntry(list, entry);
}

static char             SubTask_BtlPsy_Target_TaskName[24] = "SubTask_BtlPsy_Target";
static const TaskHandle SubTask_BtlPsy_Target              = {SubTask_BtlPsy_Target_TaskName, SubTask_BtlPsy_Target_RunTask,
                                                              sizeof(BtlPsyTarget)};
