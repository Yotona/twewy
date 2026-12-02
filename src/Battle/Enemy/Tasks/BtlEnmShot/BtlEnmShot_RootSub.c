#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Engine/EasyTask.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlEnmShotRootArgs {
    /* 0x00 */ BattleEnemyShotSource* source;
    /* 0x04 */ BattleList*            list;
    /* 0x08 */ u16                    angle;
    /* 0x0A */ u16                    reserved;
    /* 0x0C */ Vec                    position;
    /* 0x18 */ s32                    scaleX;
    /* 0x1C */ s32                    scaleY;
} BtlEnmShotRootArgs; // Size: 0x20

static const TaskHandle Tsk_BtlEnmShot_RootSub;

s32 func_ov003_020d1228(BattleEnemyShotSource* source, BattleList* list, u16 angle, s32 x, s32 y, s32 z, s32 scaleX,
                        s32 scaleY) {
    BtlEnmShotRootArgs args;
    MI_CpuSet(&args, 0, sizeof(args));
    args.source     = source;
    args.list       = list;
    args.angle      = angle;
    args.position.x = x;
    args.position.y = y;
    args.position.z = z;
    args.scaleX     = scaleX;
    args.scaleY     = scaleY;
    return EasyTask_CreateTask(&gBattle->mainPool, &Tsk_BtlEnmShot_RootSub, NULL, 0, NULL, &args);
}

static s32 BtlEnmShot_RootSub_Init(BattleEnemyShotRoot* self, BtlEnmShotRootArgs* args) {
    const BattleSpriteDesc* visual = args->source->visual;

    MI_CpuSet(self, 0, sizeof(*self));
    self->angle      = args->angle;
    self->position.x = args->position.x;
    self->position.y = args->position.y;
    self->position.z = args->position.z;
    self->active     = 1;
    self->scaleX     = args->scaleX;
    self->scaleY     = args->scaleY;
    BtlList_Append(args->list, &self->node, self);
    if (visual) {
        const BattleSpriteAnim* entry = &visual->table[visual->entry];
        BtlSprite_LoadDirect(2, &self->sprite, visual->iden, entry->charDataIndex, entry->animDataIndex, entry->cellDataIndex,
                             visual->paletteEntry, entry->animIndex);
        BtlSprite_SetAnim(&self->sprite, args->source->animation, args->source->animationMode);
    }
    func_ov003_020cccf0(0, args->source);
    return 1;
}

static s32 BtlEnmShot_RootSub_Update(BattleEnemyShotRoot* self) {
    if (BtlEnmMgr_IsSpecialActive()) {
        return 0;
    }
    if (self->sprite.sprite.resourceData) {
        BtlSprite_Update(&self->sprite);
        if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
            BtlSprite_Release(&self->sprite);
            self->sprite.sprite.resourceData = NULL;
        }
    }
    return self->active;
}

static s32 BtlEnmShot_RootSub_Render(BattleEnemyShotRoot* self) {
    if (self->sprite.sprite.resourceData) {
        s32 scaleX  = self->scaleX;
        s32 xOffset = 0;
        s32 yOffset = 0;
        s32 scaleY  = self->scaleY;
        if (self->angle == 0x4000 || self->angle == 0xC000) {
            scaleX = self->scaleY;
            scaleY = self->scaleX;
        }
        switch (self->angle) {
            case 0x4000:
                xOffset = -1;
                break;
            case 0x8000:
                yOffset = -1;
                break;
        }
        s16 x, y;
        BtlStage_WorldToScreen(0, &x, &y, self->position.x, self->position.y, self->position.z);
        BtlSprite_SetPosition(&self->sprite, (s16)(x + xOffset), (s16)(y + yOffset));
        BtlSprite_SetAffineTransform(&self->sprite, self->angle, scaleX, scaleY, 1);
        BtlSprite_SetSortKey(&self->sprite, 0);
        BtlSprite_Render(&self->sprite);
    }
    return 1;
}

static s32 BtlEnmShot_RootSub_Release(BattleEnemyShotRoot* self) {
    if (self->sprite.sprite.resourceData) {
        BtlSprite_Release(&self->sprite);
    }
    return 1;
}

static s32 BtlEnmShot_RootSub_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattleEnemyShotRoot* self = task->data;

    switch (stage) {
        case 0:
            return BtlEnmShot_RootSub_Init(self, args);
        case 1:
            return BtlEnmShot_RootSub_Update(self);
        case 2:
            return BtlEnmShot_RootSub_Render(self);
        case 3:
            return BtlEnmShot_RootSub_Release(self);
        default:
            return 1;
    }
}

static char             BtlEnmShot_RootSub_TaskName[24] = "Tsk_BtlEnmShot_RootSub";
static const TaskHandle Tsk_BtlEnmShot_RootSub          = {BtlEnmShot_RootSub_TaskName, BtlEnmShot_RootSub_RunTask,
                                                           sizeof(BattleEnemyShotRoot)};
