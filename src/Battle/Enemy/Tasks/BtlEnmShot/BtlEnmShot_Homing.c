#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Engine/EasyTask.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlEnmShotHomingArgs {
    /* 0x00 */ BattleEnemyShotSource* source;
    /* 0x04 */ u16                    angle;
    /* 0x06 */ u16                    reserved;
    /* 0x08 */ s32                    initialSpeed;
    /* 0x0C */ s32                    targetSpeed;
    /* 0x10 */ u16                    turnFrames;
    /* 0x12 */ s16                    lifetime;
} BtlEnmShotHomingArgs; // Size: 0x14

typedef struct BtlEnmShotHoming {
    /* 0x00 */ BattleEnemyShotSource source;
    /* 0x2C */ BattleSprite          sprite;
    /* 0x8C */ s32                   targetSpeed;
    /* 0x90 */ u16                   turnFrames;
    /* 0x92 */ u16                   reserved;
    /* 0x94 */ s32                   velocityX;
    /* 0x98 */ s32                   velocityY;
} BtlEnmShotHoming; // Size: 0x9C

static const TaskHandle Tsk_BtlEnmShot_Homing;

s32 func_ov003_020cf34c(BattleEnemyShotSource* source, u16 angle, s32 initialSpeed, s32 targetSpeed, u16 turnFrames,
                        s16 lifetime) {
    BtlEnmShotHomingArgs args;
    MI_CpuSet(&args, 0, sizeof(args));
    args.source       = source;
    args.angle        = angle;
    args.initialSpeed = initialSpeed;
    args.targetSpeed  = targetSpeed;
    args.turnFrames   = turnFrames;
    args.lifetime     = lifetime;
    source->core.flags &= ~1;
    source->core.flags |= 0x44;
    TaskPool* pool;
    if (source->core.owner->base.sprite.sprite.bits_0_1 == 0) {
        pool = &gBattle->mainPool;
    } else {
        pool = &gBattle->subPool;
    }
    return EasyTask_CreateTask(pool, &Tsk_BtlEnmShot_Homing, NULL, 0, NULL, &args);
}

static s32 BtlEnmShot_Homing_Init(BtlEnmShotHoming* self, BtlEnmShotHomingArgs* args) {
    const BattleSpriteDesc* visual = args->source->visual;
    const BattleSpriteAnim* entry  = &visual->table[visual->entry];
    s32                     engine = args->source->core.owner->base.sprite.sprite.bits_0_1;

    MI_CpuSet(self, 0, sizeof(*self));
    MI_CpuCopyU8(args->source, &self->source, sizeof(self->source));
    self->targetSpeed       = args->targetSpeed;
    self->turnFrames        = args->turnFrames;
    self->source.core.timer = args->lifetime;
    self->velocityX         = FX_Mul(FX_CosIdx(args->angle), args->initialSpeed);
    self->velocityY         = FX_Mul(FX_SinIdx(args->angle), args->initialSpeed);
    BtlSprite_LoadDirect(engine, &self->sprite, visual->iden, entry->charDataIndex, entry->animDataIndex, entry->cellDataIndex,
                         visual->paletteEntry, entry->animIndex);
    BtlSprite_SetAnim(&self->sprite, self->source.animation, self->source.animationMode);
    self->source.core.sprite = &self->sprite;
    func_ov003_020cdfbc(&self->source, args->source->core.owner->base.sprite.flags & BTL_SPRITE_FLAG_FLIPPED, 0);
    func_ov003_020cccf0(engine, &self->source);
    return 1;
}

static s32 BtlEnmShot_Homing_Update(BtlEnmShotHoming* self) {
    BattleActor* target;

    if (BtlEnmMgr_IsSubScreen(&self->sprite)) {
        target = gBattle->partner;
    } else {
        target = gBattle->player;
    }
    s32 engine = BtlEnmMgr_IsSubScreen(&self->sprite) ? 1 : 0;
    if (func_ov003_020ccb9c(&self->source, &self->sprite)) {
        return 0;
    }
    func_ov003_020cdfbc(&self->source, 0, 1);
    s16 x, y, targetX, targetY;
    BtlStage_WorldToScreen(engine, &x, &y, self->source.core.position.x, self->source.core.position.y,
                           self->source.core.position.z);
    BtlStage_WorldToScreen(engine, &targetX, &targetY, target->position.x, target->position.y, target->position.z);
    u16 angle     = FX_Atan2Idx(targetY - y, targetX - x);
    s32 velocityY = FX_Mul(FX_SinIdx(angle), self->targetSpeed);
    s32 velocityX = FX_Mul(FX_CosIdx(angle), self->targetSpeed);
    s32 dx        = velocityX - self->velocityX;
    if (dx) {
        self->velocityX += dx / self->turnFrames;
    }
    s32 dy = velocityY - self->velocityY;
    if (dy) {
        self->velocityY += dy / self->turnFrames;
    }
    self->source.core.position.x += self->velocityX;
    self->source.core.position.y += self->velocityY;
    BtlStage_WorldToScreen(engine, &x, &y, self->source.core.position.x, self->source.core.position.y,
                           self->source.core.position.z);
    self->source.core.hitResult = BtlHit_AttackAtScreen(BtlHit_GetAttackInfo(self->source.core.attackId),
                                                        &self->source.core.owner->base.actor.baseArgs, x, y);
    BtlSprite_Update(&self->sprite);
    return 1;
}

static s32 BtlEnmShot_Homing_Render(BtlEnmShotHoming* self) {
    s16 x, y;

    BtlStage_WorldToScreen(BtlEnmMgr_IsSubScreen(&self->sprite) ? 1 : 0, &x, &y, self->source.core.position.x,
                           self->source.core.position.y, self->source.core.position.z);
    BtlSprite_SetPosition(&self->sprite, x, y);
    BtlSprite_SetSortKey(&self->sprite, 0x7FFFFFFF - self->source.core.position.y);
    BtlSprite_Render(&self->sprite);
    return 1;
}

static s32 BtlEnmShot_Homing_Release(BtlEnmShotHoming* self) {
    BtlSprite_Release(&self->sprite);
    return 1;
}

static s32 BtlEnmShot_Homing_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlEnmShotHoming* self = task->data;

    switch (stage) {
        case 0:
            return BtlEnmShot_Homing_Init(self, args);
        case 1:
            return BtlEnmShot_Homing_Update(self);
        case 2:
            return BtlEnmShot_Homing_Render(self);
        case 3:
            return BtlEnmShot_Homing_Release(self);
        default:
            return 1;
    }
}

static char             BtlEnmShot_Homing_TaskName[24] = "Tsk_BtlEnmShot_Homing";
static const TaskHandle Tsk_BtlEnmShot_Homing          = {BtlEnmShot_Homing_TaskName, BtlEnmShot_Homing_RunTask,
                                                          sizeof(BtlEnmShotHoming)};
