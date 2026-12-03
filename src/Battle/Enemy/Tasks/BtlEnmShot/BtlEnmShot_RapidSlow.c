#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Engine/EasyTask.h"
#include <nitro/mi/cpumem.h>

// A source snapshot and the parameters used to emit a fan of shots.
typedef struct BtlEnmShotFan {
    /* 0x00 */ BattleEnemyShotSource source;
    /* 0x2C */ s32                   speed;
    /* 0x30 */ u16                   angle;
    /* 0x32 */ u16                   spread;
    /* 0x34 */ u16                   count;
    /* 0x36 */ s16                   delay;
} BtlEnmShotFan; // Size: 0x38

typedef struct BtlEnmShotRapidSlowArgs {
    /* 0x00 */ BattleEnemyShotSource* finalSource;
    /* 0x04 */ s32                    finalSpeed;
    /* 0x08 */ u16                    finalAngle;
    /* 0x0A */ u16                    finalSpread;
    /* 0x0C */ u16                    finalCount;
    /* 0x0E */ u16                    reserved;
    /* 0x10 */ BattleEnemyShotSource* initialSource;
    /* 0x14 */ s32                    initialSpeed;
    /* 0x18 */ u16                    initialAngle;
    /* 0x1A */ u16                    initialSpread;
    /* 0x1C */ u16                    initialCount;
    /* 0x1E */ s16                    delay;
} BtlEnmShotRapidSlowArgs; // Size: 0x20

typedef struct BtlEnmShotRapidSlow {
    /* 0x00 */ BtlEnmShotFan finalShot;
    /* 0x38 */ BtlEnmShotFan initialShot;
    /* 0x70 */ s16           timer;
    /* 0x72 */ u16           reserved;
} BtlEnmShotRapidSlow; // Size: 0x74

static const TaskHandle Tsk_BtlEnmShot_RapidSlow;

s32 func_ov003_020d0518(BattleEnemyShotSource* finalSource, s32 finalSpeed, u16 finalAngle, u16 finalSpread, u16 finalCount,
                        BattleEnemyShotSource* initialSource, s32 initialSpeed, u16 initialAngle, u16 initialSpread,
                        u16 initialCount, s16 delay) {
    BtlEnmShotRapidSlowArgs args;
    MI_CpuSet(&args, 0, sizeof(args));
    args.finalSource   = finalSource;
    args.finalSpeed    = finalSpeed;
    args.finalAngle    = finalAngle;
    args.finalSpread   = finalSpread;
    args.finalCount    = finalCount;
    args.initialSource = initialSource;
    args.initialSpeed  = initialSpeed;
    args.initialAngle  = initialAngle;
    args.initialSpread = initialSpread;
    args.initialCount  = initialCount;
    args.delay         = delay;
    TaskPool* pool;
    if (finalSource->core.owner->base.sprite.sprite.bits_0_1 == 0) {
        pool = &gBattle->mainPool;
    } else {
        pool = &gBattle->subPool;
    }
    return EasyTask_CreateTask(pool, &Tsk_BtlEnmShot_RapidSlow, NULL, 0, NULL, &args);
}

static s32 BtlEnmShot_RapidSlow_Init(BtlEnmShotRapidSlow* self, BtlEnmShotRapidSlowArgs* args) {
    MI_CpuSet(self, 0, sizeof(*self));
    MI_CpuCopyU8(args->finalSource, &self->finalShot.source, sizeof(self->finalShot.source));
    MI_CpuCopyU8(args->initialSource, &self->initialShot.source, sizeof(self->initialShot.source));
    self->finalShot.speed    = args->finalSpeed;
    self->finalShot.angle    = args->finalAngle;
    self->finalShot.spread   = args->finalSpread;
    self->finalShot.count    = args->finalCount;
    self->initialShot.speed  = args->initialSpeed;
    self->initialShot.angle  = args->initialAngle;
    self->initialShot.spread = args->initialSpread;
    self->initialShot.count  = args->initialCount;
    self->initialShot.delay  = args->delay;
    return 1;
}

static s32 BtlEnmShot_RapidSlow_Update(BtlEnmShotRapidSlow* self) {
    if (func_ov003_020cce34(self->finalShot.source.core.owner->base.sprite.sprite.bits_0_1) == 0) {
        return 0;
    }
    if (self->finalShot.source.core.owner->base.actor.flags & ACTOR_FLAG_STAGGERED) {
        return 0;
    }
    if (self->finalShot.source.core.owner->base.actor.flags & ACTOR_FLAG_DEFEATED) {
        return 0;
    }
    if (BtlEnmMgr_IsSpecialActive()) {
        return 0;
    }
    if (self->timer == 0) {
        func_ov003_020d1dc0(&self->initialShot.source, self->initialShot.speed, self->initialShot.angle,
                            self->initialShot.spread, self->initialShot.count);
    } else if (self->timer == self->initialShot.delay) {
        func_ov003_020d1dc0(&self->finalShot.source, self->finalShot.speed, self->finalShot.angle, self->finalShot.spread,
                            self->finalShot.count);
        return 0;
    }
    self->timer++;
    return 1;
}

static s32 BtlEnmShot_RapidSlow_Render(BtlEnmShotRapidSlow* self) {
    return 1;
}

static s32 BtlEnmShot_RapidSlow_Release(BtlEnmShotRapidSlow* self) {
    return 1;
}

static s32 BtlEnmShot_RapidSlow_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlEnmShotRapidSlow* self = task->data;

    switch (stage) {
        case 0:
            return BtlEnmShot_RapidSlow_Init(self, args);
        case 1:
            return BtlEnmShot_RapidSlow_Update(self);
        case 2:
            return BtlEnmShot_RapidSlow_Render(self);
        case 3:
            return BtlEnmShot_RapidSlow_Release(self);
        default:
            return 1;
    }
}

static char             BtlEnmShot_RapidSlow_TaskName[28] = "Tsk_BtlEnmShot_RapidSlow";
static const TaskHandle Tsk_BtlEnmShot_RapidSlow          = {BtlEnmShot_RapidSlow_TaskName, BtlEnmShot_RapidSlow_RunTask,
                                                             sizeof(BtlEnmShotRapidSlow)};
