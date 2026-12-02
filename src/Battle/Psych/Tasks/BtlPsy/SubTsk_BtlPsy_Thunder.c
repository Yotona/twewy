#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

static const TaskHandle SubTsk_BtlPsy_Thunder;

void SubTsk_BtlPsy_Thunder_RemoveEntry(BattleList* list, BattlePsychTarget* entry) {
    if (entry == NULL) {
        return;
    }
    BtlPsyUtil_DeleteTask(entry->taskId);
    BtlList_Remove(list, &entry->node);
}

void SubTsk_BtlPsy_Thunder_RemoveFirst(BattleList* list) {
    BattlePsychTarget* entry = SubTsk_BtlPsy_Thunder_GetFirst(list);

    SubTsk_BtlPsy_Thunder_RemoveEntry(list, entry);
}

BattlePsychTarget* SubTsk_BtlPsy_Thunder_GetFirst(BattleList* list) {
    return BtlList_GetHead(list);
}

BattlePsychTarget* SubTsk_BtlPsy_Thunder_Find(BattleList* list, BattleActor* actor) {
    BattlePsychTarget* entry = BtlList_GetHead(list);

    while (entry) {
        if (entry->actor == actor) {
            return entry;
        }
        entry = BtlList_GetNext(&entry->node);
    }
    return NULL;
}

s32 SubTsk_BtlPsy_Thunder_IsEmpty(BattleList* list) {
    return SubTsk_BtlPsy_Thunder_GetFirst(list) == NULL;
}

s32 SubTsk_BtlPsy_Thunder_Contains(BattleList* list, BattleActor* actor) {
    return SubTsk_BtlPsy_Thunder_Find(list, actor) != NULL;
}

s32 SubTsk_BtlPsy_Thunder_CreateTask(BattlePsych* effect, BattleList* targets, s32* finished) {
    BattlePsychThunderArgs args;

    args.effect   = effect;
    args.targets  = targets;
    args.finished = finished;
    return BtlPsyUtil_CreateTask(&SubTsk_BtlPsy_Thunder, &args);
}

static s32 SubTsk_BtlPsy_Thunder_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsychThunderArgs* arg = args;
    BattlePsychThunder*     self;

    switch (stage) {
        default:
        case 0:
            self = task->data;
            MI_CpuSet(self, 0, sizeof(*self));
            self->args.effect   = arg->effect;
            self->args.targets  = arg->targets;
            self->args.finished = arg->finished;
            self->speed         = self->args.effect->params[3];
            BtlPsy_LockOnThunder_D_StartDrop(self);
            return 1;
        case 1:
            self = task->data;
            switch (self->phase) {
                case 4:
                    return 0;
                case 0:
                    BtlPsy_LockOnThunder_D_UpdateDrop(self);
                    break;
                case 3:
                    BtlPsy_LockOnThunder_D_UpdateExit(self);
                    break;
                case 1:
                    BtlPsy_LockOnThunder_D_UpdateChase(self);
                    break;
                case 2:
                    BtlPsy_LockOnThunder_D_UpdateRestrike(self);
                    break;
            }
            BtlSprite_Update(&self->sprite);
            return 1;
        case 2:
            self = task->data;
            BtlSprite_SetPosition(&self->sprite, (s16)(self->position.x >> 12), (s16)(self->position.y >> 12));
            BtlSprite_SetAffineTransform(&self->sprite, (u16)(self->angle - 0x4000), 0x1000, 0x1000, 0);
            BtlSprite_Render(&self->sprite);
            return 1;
        case 3:
            self = task->data;
            BtlSprite_Release(&self->sprite);
            *self->args.finished = 1;
            return 1;
    }
}

static char             SubTsk_BtlPsy_Thunder_TaskName[24] = "SubTsk_BtlPsy_Thunder";
static const TaskHandle SubTsk_BtlPsy_Thunder              = {SubTsk_BtlPsy_Thunder_TaskName, SubTsk_BtlPsy_Thunder_RunTask,
                                                              sizeof(BattlePsychThunder)};
