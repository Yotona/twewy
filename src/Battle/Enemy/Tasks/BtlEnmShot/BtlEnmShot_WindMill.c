#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Engine/EasyTask.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlEnmShotWindMillArgs {
    /* 0x00 */ BattleEnemyShotSource* source;
    /* 0x04 */ s32                    speed;
    /* 0x08 */ u16                    angle;
    /* 0x0A */ u16                    angleStep;
    /* 0x0C */ u16                    count;
    /* 0x0E */ u16                    interval;
    /* 0x10 */ s16                    bursts;
    /* 0x12 */ u16                    reserved;
    /* 0x14 */ s32                    yScale;
} BtlEnmShotWindMillArgs; // Size: 0x18

typedef struct BtlEnmShotWindMill {
    /* 0x00 */ BattleEnemyShotSource source;
    /* 0x2C */ s32                   speed;
    /* 0x30 */ u16                   angle;
    /* 0x32 */ u16                   angleStep;
    /* 0x34 */ u16                   count;
    /* 0x36 */ u16                   interval;
    /* 0x38 */ s16                   bursts;
    /* 0x3A */ s16                   timer;
    /* 0x3C */ s32                   yScale;
} BtlEnmShotWindMill; // Size: 0x40

static const TaskHandle Tsk_BtlEnmShot_WindMill;

s32 func_ov003_020d33f0(BattleEnemyShotSource* source, s32 speed, u16 angle, u16 angleStep, u16 count, u16 interval,
                        u16 bursts, s32 yScale) {
    BtlEnmShotWindMillArgs args;
    MI_CpuSet(&args, 0, sizeof(args));
    args.source    = source;
    args.speed     = speed;
    args.angle     = angle;
    args.angleStep = angleStep;
    args.count     = count;
    args.interval  = interval;
    args.bursts    = bursts;
    args.yScale    = yScale;
    TaskPool* pool;
    if (source->core.owner->base.sprite.sprite.bits_0_1 == 0) {
        pool = &gBattle->mainPool;
    } else {
        pool = &gBattle->subPool;
    }
    return EasyTask_CreateTask(pool, &Tsk_BtlEnmShot_WindMill, NULL, 0, NULL, &args);
}

static s32 BtlEnmShot_WindMill_Init(BtlEnmShotWindMill* self, BtlEnmShotWindMillArgs* args) {
    MI_CpuSet(self, 0, sizeof(*self));
    MI_CpuCopyU8(args->source, &self->source, sizeof(self->source));
    self->speed     = args->speed;
    self->angle     = args->angle;
    self->angleStep = args->angleStep;
    self->count     = args->count;
    self->interval  = args->interval;
    self->bursts    = args->bursts;
    self->yScale    = args->yScale;
    self->timer     = 0;
    return 1;
}

static s32 BtlEnmShot_WindMill_Update(BtlEnmShotWindMill* self) {
    if (gBattle->flags & BATTLE_FLAG_ACTORS_FROZEN) {
        return 1;
    }
    if (func_ov003_020cce34(self->source.core.owner->base.sprite.sprite.bits_0_1) == 0) {
        return 0;
    }
    if (self->source.core.owner->base.actor.flags & ACTOR_FLAG_STAGGERED) {
        return 0;
    }
    if (self->source.core.owner->base.actor.flags & ACTOR_FLAG_DEFEATED) {
        return 0;
    }
    if (self->bursts <= 0) {
        return 0;
    }
    if (BtlEnmMgr_IsSpecialActive()) {
        return 0;
    }
    self->timer--;
    if (self->timer < 0) {
        self->bursts--;
        self->timer = self->interval;
        s32 count;
        s32 i;
        s32 step;
        count = self->count;
        step  = 0x10000 / count;
        i     = 0;
        if (count > 0) {
            s32 offset = 0;
            do {
                u16 angle = self->angle + offset;
                s32 x     = FX_Mul(self->speed, FX_CosIdx(angle));
                s32 y     = FX_Mul(self->speed, FX_SinIdx(angle));
                func_ov003_020d1ec4(&self->source, x, FX_Mul(y, self->yScale), 0, 1);
                i++;
                offset += step;
            } while (i < self->count);
        }
        self->angle += self->angleStep;
    }
    return 1;
}

static s32 BtlEnmShot_WindMill_Render(BtlEnmShotWindMill* self) {
    return 1;
}

static s32 BtlEnmShot_WindMill_Release(BtlEnmShotWindMill* self) {
    return 1;
}

static s32 BtlEnmShot_WindMill_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlEnmShotWindMill* self = task->data;

    switch (stage) {
        case 0:
            return BtlEnmShot_WindMill_Init(self, args);
        case 1:
            return BtlEnmShot_WindMill_Update(self);
        case 2:
            return BtlEnmShot_WindMill_Render(self);
        case 3:
            return BtlEnmShot_WindMill_Release(self);
        default:
            return 1;
    }
}

static const TaskHandle Tsk_BtlEnmShot_WindMill = {"Tsk_BtlEnmShot_WindMill", BtlEnmShot_WindMill_RunTask,
                                                   sizeof(BtlEnmShotWindMill)};
