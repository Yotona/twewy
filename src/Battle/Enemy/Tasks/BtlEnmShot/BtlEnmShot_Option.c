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
#include "Engine/Math/Random.h"
#include "FixedPoint.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlEnmShotOptionArgs {
    /* 0x00 */ BattleEnemyShotSource* source;
    /* 0x04 */ u16                    angleStep;
    /* 0x06 */ s16                    lifetime;
    /* 0x08 */ s16                    radius;
    /* 0x0A */ s16                    heightRange;
    /* 0x0C */ s16                    minHeight;
    /* 0x0E */ u16                    reserved;
} BtlEnmShotOptionArgs; // Size: 0x10

typedef struct BtlEnmShotOption {
    /* 0x00 */ BattleEnemyShotSource source;
    /* 0x2C */ BattleSprite          sprite;
    /* 0x8C */ s32                   zVelocity;
    /* 0x90 */ s32                   zOffset;
    /* 0x94 */ u16                   angle;
    /* 0x96 */ u16                   angleStep;
    /* 0x98 */ s16                   periodTimer;
    /* 0x9A */ s16                   radius;
    /* 0x9C */ s16                   heightRange;
    /* 0x9E */ s16                   minHeight;
} BtlEnmShotOption; // Size: 0xA0

static const TaskHandle Tsk_BtlEnmShot_Option;

s32 func_ov003_020cfedc(BattleEnemyShotSource* source, u16 angleStep, s16 lifetime, s16 radius, s16 heightRange,
                        s16 minHeight) {
    BtlEnmShotOptionArgs args;
    MI_CpuSet(&args, 0, sizeof(args));
    args.source      = source;
    args.angleStep   = angleStep;
    args.lifetime    = lifetime;
    args.radius      = radius;
    args.heightRange = heightRange;
    args.minHeight   = minHeight;
    source->core.flags &= ~1;
    source->core.flags |= 0x40;
    TaskPool* pool;
    if (source->core.owner->base.sprite.sprite.bits_0_1 == 0) {
        pool = &gBattle->mainPool;
    } else {
        pool = &gBattle->subPool;
    }
    return EasyTask_CreateTask(pool, &Tsk_BtlEnmShot_Option, NULL, 0, NULL, &args);
}

static s32 BtlEnmShot_Option_Init(BtlEnmShotOption* self, BtlEnmShotOptionArgs* args) {
    const BattleSpriteDesc* visual = args->source->visual;
    const BattleSpriteAnim* entry  = &visual->table[visual->entry];

    MI_CpuSet(self, 0, sizeof(*self));
    MI_CpuCopyU8(args->source, &self->source, sizeof(self->source));
    self->angleStep         = args->angleStep;
    self->radius            = args->radius;
    self->heightRange       = args->heightRange;
    self->minHeight         = args->minHeight;
    self->source.core.timer = args->lifetime;
    self->zOffset           = self->source.core.position.z;
    BtlSprite_LoadDirect(self->source.core.owner->base.sprite.sprite.bits_0_1, &self->sprite, visual->iden,
                         entry->charDataIndex, entry->animDataIndex, entry->cellDataIndex, visual->paletteEntry,
                         entry->animIndex);
    BtlSprite_SetAnim(&self->sprite, self->source.animation, self->source.animationMode);
    self->source.core.sprite = &self->sprite;
    func_ov003_020cdfbc(&self->source, args->source->core.owner->base.sprite.flags & BTL_SPRITE_FLAG_FLIPPED, 0);
    return 1;
}

static s32 BtlEnmShot_Option_Update(BtlEnmShotOption* self) {
    s32 radius    = FX32_CONVERT(self->radius);
    s16 minHeight = self->minHeight;
    s16 maxHeight = minHeight + self->heightRange;

    if (func_ov003_020ccb9c(&self->source, &self->sprite)) {
        return 0;
    }
    func_ov003_020cccf0(self->sprite.sprite.bits_0_1, &self->source);
    func_ov003_020cdfbc(&self->source, 0, 1);
    self->source.core.position.x = self->source.core.owner->base.actor.position.x + FX_Mul(FX_CosIdx(self->angle), radius);
    self->source.core.position.y =
        self->source.core.owner->base.actor.position.y + FX_Mul(FX_SinIdx(self->angle), radius >> 1);
    self->angle += self->angleStep;
    self->periodTimer--;
    if (self->periodTimer < 0) {
        self->periodTimer = 0x10000 / self->angleStep;
        self->zVelocity   = FX32_CONVERT(RNG_Next(self->heightRange) - (self->heightRange >> 1));
        if (self->zVelocity) {
            self->zVelocity /= self->periodTimer;
        }
        f32 minBound = I2F_RND(minHeight);
        s32 offset   = self->zOffset;
        if ((offset >= -(s32)minBound && self->zVelocity > 0) || (offset <= -FX32_CONVERT(maxHeight) && self->zVelocity < 0)) {
            self->zVelocity = -self->zVelocity;
        }
    }
    self->zOffset += self->zVelocity;
    if (self->zOffset > -FX32_CONVERT(minHeight)) {
        self->zOffset = -FX32_CONVERT(minHeight);
    } else if (self->zOffset < -FX32_CONVERT(maxHeight)) {
        self->zOffset = -FX32_CONVERT(maxHeight);
    }
    self->source.core.position.z = self->zOffset + self->source.core.owner->base.actor.position.z;
    self->source.core.hitResult =
        BtlHit_AttackAt(BtlHit_GetAttackInfo(self->source.core.attackId), &self->source.core.owner->base.actor.baseArgs,
                        self->source.core.position.x, self->source.core.position.y, self->source.core.position.z);
    BtlSprite_Update(&self->sprite);
    return 1;
}

static s32 BtlEnmShot_Option_Render(BtlEnmShotOption* self) {
    s16 x, y;

    BtlStage_WorldToScreen(BtlEnmMgr_IsSubScreen(&self->sprite) ? 1 : 0, &x, &y, self->source.core.position.x,
                           self->source.core.position.y, self->source.core.position.z);
    BtlSprite_SetPosition(&self->sprite, x, y);
    BtlSprite_SetSortKey(&self->sprite, 0x7FFFFFFF - self->source.core.position.y);
    BtlSprite_Render(&self->sprite);
    return 1;
}

static s32 BtlEnmShot_Option_Release(BtlEnmShotOption* self) {
    BtlSprite_Release(&self->sprite);
    return 1;
}

static s32 BtlEnmShot_Option_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlEnmShotOption* self = task->data;

    switch (stage) {
        case 0:
            return BtlEnmShot_Option_Init(self, args);
        case 1:
            return BtlEnmShot_Option_Update(self);
        case 2:
            return BtlEnmShot_Option_Render(self);
        case 3:
            return BtlEnmShot_Option_Release(self);
        default:
            return 0;
    }
}

static char             BtlEnmShot_Option_TaskName[24] = "Tsk_BtlEnmShot_Option";
static const TaskHandle Tsk_BtlEnmShot_Option          = {BtlEnmShot_Option_TaskName, BtlEnmShot_Option_RunTask,
                                                          sizeof(BtlEnmShotOption)};
