#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Engine/EasyTask.h"
#include <nitro/fx.h>
#include <nitro/mi/cpumem.h>

typedef struct BtlEnmShotSplitChildArgs {
    /* 0x00 */ BattleEnemyShotSource* source;
    /* 0x04 */ Vec                    velocity;
    /* 0x10 */ s32                    damping;
} BtlEnmShotSplitChildArgs; // Size: 0x14

typedef struct BtlEnmShotSplitChild {
    /* 0x00 */ BattleEnemyShotSource source;
    /* 0x2C */ BattleSprite          sprite;
    /* 0x8C */ Vec                   velocity;
    /* 0x98 */ Vec                   dampingStep;
} BtlEnmShotSplitChild; // Size: 0xA4

static const TaskHandle Tsk_BtlEnmShot_SplitChild;

s32 func_ov003_020d281c(BattleEnemyShotSource* source, s32 x, s32 y, s32 z, s32 damping) {
    BtlEnmShotSplitChildArgs args;

    MI_CpuSet(&args, 0, sizeof(args));
    args.source     = source;
    args.velocity.x = x;
    args.velocity.y = y;
    args.velocity.z = z;
    args.damping    = damping;
    TaskPool* pool;
    if (source->core.owner->base.sprite.sprite.bits_0_1 == 0) {
        pool = &gBattle->mainPool;
    } else {
        pool = &gBattle->subPool;
    }
    return EasyTask_CreateTask(pool, &Tsk_BtlEnmShot_SplitChild, NULL, 0, NULL, &args);
}

static s32 BtlEnmShot_SplitChild_Init(BtlEnmShotSplitChild* self, BtlEnmShotSplitChildArgs* args) {
    const BattleSpriteDesc* visual = args->source->visual;
    const BattleSpriteAnim* entry  = &visual->table[visual->entry];
    s32                     engine = args->source->core.owner->base.sprite.sprite.bits_0_1;

    MI_CpuSet(self, 0, sizeof(*self));
    MI_CpuCopyU8(args->source, &self->source, sizeof(self->source));
    self->velocity.x    = args->velocity.x;
    self->velocity.y    = args->velocity.y;
    self->velocity.z    = args->velocity.z;
    self->dampingStep.x = FX_Mul(args->velocity.x, args->damping);
    self->dampingStep.y = FX_Mul(args->velocity.y, args->damping);
    self->dampingStep.z = FX_Mul(args->velocity.z, args->damping);
    BtlSprite_LoadDirect(engine, &self->sprite, visual->iden, entry->charDataIndex, entry->animDataIndex, entry->cellDataIndex,
                         visual->paletteEntry, entry->animIndex);
    BtlSprite_SetAnim(&self->sprite, self->source.animation, self->source.animationMode);
    self->source.core.sprite = &self->sprite;
    return 1;
}

static s32 BtlEnmShot_SplitChild_Update(BtlEnmShotSplitChild* self) {
    if (func_ov003_020ccb9c(&self->source, &self->sprite)) {
        return 0;
    }
    self->source.core.position.x += self->velocity.x;
    self->source.core.position.y += self->velocity.y;
    self->source.core.position.z += self->velocity.z;
    if (self->velocity.x > 0) {
        if (self->velocity.x - self->dampingStep.x > 0) {
            self->velocity.x -= self->dampingStep.x;
        }
    } else if (self->velocity.x - self->dampingStep.x < 0) {
        self->velocity.x -= self->dampingStep.x;
    }
    if (self->velocity.y > 0) {
        if (self->velocity.y - self->dampingStep.y > 0) {
            self->velocity.y -= self->dampingStep.y;
        }
    } else if (self->velocity.y - self->dampingStep.y < 0) {
        self->velocity.y -= self->dampingStep.y;
    }
    if (self->velocity.z > 0) {
        if (self->velocity.z - self->dampingStep.z > 0) {
            self->velocity.z -= self->dampingStep.z;
        }
    } else if (self->velocity.z - self->dampingStep.z < 0) {
        self->velocity.z -= self->dampingStep.z;
    }
    self->source.core.hitResult =
        BtlHit_AttackAt(BtlHit_GetAttackInfo(self->source.core.attackId), &self->source.core.owner->base.actor.baseArgs,
                        self->source.core.position.x, self->source.core.position.y, self->source.core.position.z);
    BtlSprite_Update(&self->sprite);
    return 1;
}

static s32 BtlEnmShot_SplitChild_Render(BtlEnmShotSplitChild* self) {
    s16 x, y;

    BtlStage_WorldToScreen(BtlEnmMgr_IsSubScreen(&self->sprite) ? 1 : 0, &x, &y, self->source.core.position.x,
                           self->source.core.position.y, self->source.core.position.z);
    BtlSprite_SetPosition(&self->sprite, x, y);
    BtlSprite_SetSortKey(&self->sprite,
                         self->source.core.position.y <= 0 ? 0x7FFFFFFF : 0x7FFFFFFF - self->source.core.position.y);
    BtlSprite_Render(&self->sprite);
    return 1;
}

static s32 BtlEnmShot_SplitChild_Release(BtlEnmShotSplitChild* self) {
    BtlSprite_Release(&self->sprite);
    return 1;
}

static s32 BtlEnmShot_SplitChild_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlEnmShotSplitChild* self = task->data;

    switch (stage) {
        case 0:
            return BtlEnmShot_SplitChild_Init(self, args);
        case 1:
            return BtlEnmShot_SplitChild_Update(self);
        case 2:
            return BtlEnmShot_SplitChild_Render(self);
        case 3:
            return BtlEnmShot_SplitChild_Release(self);
        default:
            return 1;
    }
}

static char             BtlEnmShot_SplitChild_TaskName[28] = "Tsk_BtlEnmShot_SplitChild";
static const TaskHandle Tsk_BtlEnmShot_SplitChild          = {BtlEnmShot_SplitChild_TaskName, BtlEnmShot_SplitChild_RunTask,
                                                              sizeof(BtlEnmShotSplitChild)};
