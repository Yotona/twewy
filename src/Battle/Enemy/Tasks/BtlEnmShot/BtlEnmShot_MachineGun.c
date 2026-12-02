#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Engine/EasyTask.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlEnmShotMachineGunArgs {
    /* 0x00 */ BattleEnemyShotSource* source;
    /* 0x04 */ s32                    speed;
    /* 0x08 */ u16                    count;
    /* 0x0A */ u16                    interval;
    /* 0x0C */ s32                    fixedAim;
    /* 0x10 */ s32                    rotate;
    /* 0x14 */ u16                    angle;
    /* 0x16 */ u16                    reserved;
    /* 0x18 */ s32                    stopOnCrossing;
} BtlEnmShotMachineGunArgs; // Size: 0x1C

typedef struct BtlEnmShotMachineGun {
    /* 0x00 */ BattleEnemyShotSource source;
    /* 0x2C */ s32                   speed;
    /* 0x30 */ s16                   remaining;
    /* 0x32 */ s16                   lastTask;
    /* 0x34 */ s16                   interval;
    /* 0x36 */ s16                   timer;
    /* 0x38 */ Vec                   velocity;
    /* 0x44 */ u32                   taskIds[10];
    /* 0x6C */ s16                   hitCount;
    /* 0x6E */ u16                   reserved6E;
    /* 0x70 */ s32                   fixedAim;
    /* 0x74 */ s32                   rotate;
    /* 0x78 */ u16                   angle;
    /* 0x7A */ u16                   reserved7A;
    /* 0x7C */ s32                   crossing;
} BtlEnmShotMachineGun; // Size: 0x80

static const TaskHandle Tsk_BtlEnmShot_MachineGun;

s32 func_ov003_020cf81c(BattleEnemyShotSource* source, s32 speed, u16 count, u16 interval, s32 fixedAim, s32 rotate, u16 angle,
                        s32 stopOnCrossing) {
    BtlEnmShotMachineGunArgs args;
    MI_CpuSet(&args, 0, sizeof(args));
    args.source         = source;
    args.speed          = speed;
    args.count          = count;
    args.interval       = interval;
    args.fixedAim       = fixedAim;
    args.rotate         = rotate;
    args.angle          = angle;
    args.stopOnCrossing = stopOnCrossing;
    TaskPool* pool;
    if (source->core.owner->base.sprite.sprite.bits_0_1 == 0) {
        pool = &gBattle->mainPool;
    } else {
        pool = &gBattle->subPool;
    }
    source->core.flags &= ~4;
    return EasyTask_CreateTask(pool, &Tsk_BtlEnmShot_MachineGun, NULL, 0, NULL, &args);
}

static void func_ov003_020cf8d4(BtlEnmShotMachineGun* self) {
    TaskPool* pool;

    if (self->source.core.owner->base.sprite.sprite.bits_0_1 == 0) {
        pool = &gBattle->mainPool;
    } else {
        pool = &gBattle->subPool;
    }
    s32 i;
    for (i = self->lastTask; i >= 0; i--) {
        s32 result = func_ov003_020ccca4(self->source.core.owner->base.sprite.sprite.bits_0_1, self->taskIds[i]);
        if (result) {
            if (self->source.core.hitResult != 1) {
                self->source.core.hitResult = 2;
            }
            if (result == 1) {
                self->hitCount++;
                self->source.core.hitResult = 1;
            }
            EasyTask_DeleteTask(pool, self->taskIds[i]);
            self->taskIds[i] = -1;
        }
    }
}

static s32 func_ov003_020cf990(BtlEnmShotMachineGun* self) {
    if (func_ov003_020cce34(self->source.core.owner->base.sprite.sprite.bits_0_1) == 0) {
        return 1;
    }
    if (self->source.core.owner->base.actor.flags & ACTOR_FLAG_STAGGERED) {
        return 1;
    }
    if (self->source.core.owner->base.actor.flags & ACTOR_FLAG_DEFEATED) {
        return 1;
    }
    if (self->crossing) {
        BattleActor* target;
        if (BtlEnmMgr_IsSubScreen(&self->source.core.owner->base.sprite)) {
            target = gBattle->partner;
        } else {
            target = gBattle->player;
        }
        if (self->crossing == 2) {
            if (target->position.x <= self->source.core.position.x) {
                return 1;
            }
        }
        if (self->crossing == 1) {
            if (target->position.x >= self->source.core.position.x) {
                return 1;
            }
        }
    }
    if (self->remaining < 0) {
        TaskPool* pool;
        if (self->source.core.owner->base.sprite.sprite.bits_0_1 == 0) {
            pool = &gBattle->mainPool;
        } else {
            pool = &gBattle->subPool;
        }
        s32 empty = 1;
        s32 i;
        for (i = self->lastTask; i >= 0; i--) {
            if (EasyTask_GetTaskById(pool, self->taskIds[i])) {
                empty = 0;
                break;
            }
        }
        if (empty) {
            return 1;
        }
    }
    return 0;
}

static s32 BtlEnmShot_MachineGun_Init(BtlEnmShotMachineGun* self, BtlEnmShotMachineGunArgs* args) {
    MI_CpuSet(self, 0, sizeof(*self));
    MI_CpuCopyU8(args->source, &self->source, sizeof(self->source));
    self->speed     = args->speed;
    self->remaining = args->count - 1;
    self->lastTask  = self->remaining;
    self->interval  = args->interval;
    self->timer     = 0;
    self->fixedAim  = args->fixedAim;
    self->rotate    = args->rotate;
    self->angle     = args->angle;
    s32 i;
    for (i = 0; i < 10; i++) {
        self->taskIds[i] = -1;
    }
    BattleActor* target;
    if (BtlEnmMgr_IsSubScreen(&self->source.core.owner->base.sprite)) {
        target = gBattle->partner;
    } else {
        target = gBattle->player;
    }
    s32 height       = FX32_CONVERT(target->height);
    s32 targetZ      = target->position.z - (height >> 1);
    s32 dx           = target->position.x - self->source.core.position.x;
    s32 dz           = targetZ - self->source.core.position.z;
    s32 dy           = target->position.y - self->source.core.position.y;
    self->velocity.x = dx;
    self->velocity.y = dy;
    self->velocity.z = dz;
    Vec_Normalize(&self->velocity, &self->velocity);
    self->velocity.x = FX_Mul(self->velocity.x, self->speed);
    self->velocity.y = FX_Mul(self->velocity.y, self->speed);
    self->velocity.z = FX_Mul(self->velocity.z, self->speed);
    self->crossing   = 0;
    if (args->stopOnCrossing) {
        self->crossing = self->velocity.x > 0 ? 2 : 1;
    }
    return 1;
}

static s32 BtlEnmShot_MachineGun_Update(BtlEnmShotMachineGun* self) {
    if (func_ov003_020cf990(self)) {
        return 0;
    }
    if (BtlEnmMgr_IsSpecialActive()) {
        return 0;
    }
    self->timer--;
    if (self->timer < 0 && self->remaining >= 0) {
        s8 result = self->source.core.hitResult;
        if (self->fixedAim == 0) {
            BattleActor* target;
            if (BtlEnmMgr_IsSubScreen(&self->source.core.owner->base.sprite)) {
                target = gBattle->partner;
            } else {
                target = gBattle->player;
            }
            s32 height       = FX32_CONVERT(target->height);
            s32 targetZ      = target->position.z - (height >> 1);
            s32 dx           = target->position.x - self->source.core.position.x;
            s32 dz           = targetZ - self->source.core.position.z;
            s32 dy           = target->position.y - self->source.core.position.y;
            self->velocity.x = dx;
            self->velocity.y = dy;
            self->velocity.z = dz;
            Vec_Normalize(&self->velocity, &self->velocity);
            self->velocity.x = FX_Mul(self->velocity.x, self->speed);
            self->velocity.y = FX_Mul(self->velocity.y, self->speed);
            self->velocity.z = FX_Mul(self->velocity.z, self->speed);
        }
        self->source.core.hitResult    = 0;
        self->taskIds[self->remaining] = func_ov003_020d1eec(&self->source, self->velocity.x, self->velocity.y,
                                                             self->velocity.z, 0, self->rotate, self->angle);
        self->source.core.hitResult    = result;
        self->remaining--;
        self->timer = self->interval;
    }
    func_ov003_020cf8d4(self);
    return 1;
}

static s32 BtlEnmShot_MachineGun_Render(BtlEnmShotMachineGun* self) {
    return 1;
}

static s32 BtlEnmShot_MachineGun_Release(BtlEnmShotMachineGun* self) {
    return 1;
}

static s32 BtlEnmShot_MachineGun_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlEnmShotMachineGun* self = task->data;

    switch (stage) {
        case 0:
            return BtlEnmShot_MachineGun_Init(self, args);
        case 1:
            return BtlEnmShot_MachineGun_Update(self);
        case 2:
            return BtlEnmShot_MachineGun_Render(self);
        case 3:
            return BtlEnmShot_MachineGun_Release(self);
        default:
            return 1;
    }
}

static char             BtlEnmShot_MachineGun_TaskName[28] = "Tsk_BtlEnmShot_MachineGun";
static const TaskHandle Tsk_BtlEnmShot_MachineGun          = {BtlEnmShot_MachineGun_TaskName, BtlEnmShot_MachineGun_RunTask,
                                                              sizeof(BtlEnmShotMachineGun)};
