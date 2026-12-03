#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlCollision.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Enemy/BtlEnm/BtlEnm006.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"

#include <nitro/mi/cpumem.h>

typedef struct Enm006Swlo {
    /* 0x00 */ BtlEnm006* unk_00; // mode: non-zero selects unk_0C
    /* 0x04 */ BtlEnm006* unk_04;
    /* 0x08 */ BtlEnm006* unk_08;
    /* 0x0C */ BtlEnm006* unk_0C;
    /* 0x10 */ s32        unk_10;
    /* 0x14 */ s32        unk_14;
    /* 0x18 */ s32        unk_18;
    /* 0x1C */ s32        unk_1C;
    u8                    pad20[0x2C - 0x20];
    /* 0x2C */ u16        unk_2C; // clamped to 0xC000
    /* 0x2E */ u16        unk_2E;
    /* 0x30 */ u8         unk_30;
    u8                    pad31[0x34 - 0x31];
} Enm006Swlo; // Size: 0x34 (from the Tsk_BtlEnm006_Swlo TaskHandle)

static s32  func_ov010_02127178(TaskPool* pool, Task* task, void* args, s32 stage);
static s32  func_ov010_021271c0(Enm006Swlo*, Enm006Spawn*);
static s32  func_ov010_021272e0(Enm006Swlo*);
static char data_ov010_021293cc[20];
static s32  func_ov010_02127458(void);

static const TaskHandle Tsk_BtlEnm006_Swlo      = {data_ov010_021293cc, func_ov010_02127178, 0x34};
static char             data_ov010_021293cc[20] = "Tsk_BtlEnm006_Swlo";

s32 func_ov010_021270a8(BtlEnm006* owner, BtlEnm006* target) {
    TaskPool*   pool;
    Enm006Spawn args;
    args.unk_04 = owner;
    args.unk_00 = NULL;
    args.unk_08 = target;
    if (BtlEnmMgr_IsSubScreen(&owner->base.sprite) == 0) {
        pool = &gBattle->mainPool;
    } else {
        pool = &gBattle->subPool;
    }
    return EasyTask_CreateTask(pool, &Tsk_BtlEnm006_Swlo, 0, 0, 0, &args);
}

void func_ov010_02127110(BtlEnm006* owner, BtlEnm006* target) {
    TaskPool*   pool;
    Enm006Spawn args;
    args.unk_04 = owner;
    args.unk_00 = (BtlEnm006*)1;
    args.unk_0C = target;
    if (BtlEnmMgr_IsSubScreen(&owner->base.sprite) == 0) {
        pool = &gBattle->mainPool;
    } else {
        pool = &gBattle->subPool;
    }
    EasyTask_CreateTask(pool, &Tsk_BtlEnm006_Swlo, 0, 0, 0, &args);
}

static s32 func_ov010_02127178(TaskPool* pool, Task* task, void* args, s32 stage) {
    void* data = task->data;
    switch (stage) {
        case 0:
            return func_ov010_021271c0(data, args);
        case 1:
            return func_ov010_021272e0((Enm006Swlo*)data);
        case 3:
            return func_ov010_02127458();
    }
    return 1;
}

static s32 func_ov010_021271c0(Enm006Swlo* data, Enm006Spawn* args) {
    BtlEnm006* target;
    MI_CpuSet(data, 0, 0x34);
    data->unk_00 = args->unk_00;
    data->unk_04 = args->unk_04;
    if (data->unk_00 == NULL) {
        target       = args->unk_08;
        data->unk_08 = target;
        if (BtlEnmAi_AttackCharacter(BtlEnmMgr_IsSubScreen(&data->unk_04->base.sprite) != 0 ? 0x52 : 0x4D, &data->unk_04->base,
                                     data->unk_08->base.actor.position.x) != 1)
        {
            return 0;
        }
    } else {
        target       = args->unk_0C;
        data->unk_0C = target;
        BtlCollision_SetDisabled(&target->base.collider, 1);
        BtlActor_SetPendingCommand(&target->base.actor, ACTOR_CMD_HIT);
        func_ov010_021256d0(data->unk_04, data->unk_0C);
    }
    data->unk_30 = (data->unk_30 & ~1) | 1;
    target->base.actor.flags |= ACTOR_FLAG_UNCLAMPED_X;
    target->base.actor.hit.stunTimer = 600;
    data->unk_10                     = args->unk_04->base.actor.position.x;
    data->unk_14                     = args->unk_04->base.actor.position.y;
    data->unk_2C                     = 0x4000;
    data->unk_2E                     = 0;
    data->unk_18                     = (RNG_Next(9) - 4) << 12;
    data->unk_1C                     = (RNG_Next(9) - 4) << 12;
    return 1;
}

static s32 func_ov010_021272e0(Enm006Swlo* data) {
    data->unk_2C = data->unk_2C + 0x600;
    s32 result   = 1;
    if (data->unk_2C >= 0xC000) {
        data->unk_2C = 0xC000;
        result       = 0;
    }
    s32 x;
    s32 y;
    func_ov003_020cbcb4(&x, &y, data->unk_2C, 0x20000, 0x400);
    if (data->unk_04->base.actor.isFlipped == 0) {
        x = -x;
    }
    if (data->unk_00 == NULL) {
        data->unk_08->base.actor.position.x = x + data->unk_10 + data->unk_18;
        data->unk_08->base.actor.position.y = y + data->unk_14;
        data->unk_08->base.actor.position.z = data->unk_1C - 0x8000;
    } else {
        data->unk_0C->base.actor.position.x = x + data->unk_10 + data->unk_18;
        data->unk_0C->base.actor.position.y = y + data->unk_14;
        data->unk_0C->base.actor.position.z = data->unk_1C - 0x8000;
    }
    if (result == 0) {
        BtlEnm006* self;
        if (data->unk_00 == NULL) {
            self                           = data->unk_08;
            self->base.actor.hit.stunTimer = 0;
            if (data->unk_08->base.actor.isFlipped == 0) {
                data->unk_08->base.actor.xVelocity = 0x1800;
            } else {
                data->unk_08->base.actor.xVelocity = -0x1800;
            }
            data->unk_08->base.actor.zVelocity = -0x5000;
            BtlActor_SetPendingCommand(&data->unk_08->base.actor, ACTOR_CMD_KNOCKDOWN);
        } else {
            self = data->unk_0C;
            self->base.flags18C |= 0x1000;
            BtlEnmAi_Defeat(&data->unk_0C->base);
        }
        self->base.actor.flags &= ~ACTOR_FLAG_UNCLAMPED_X;
    }
    return result;
}

static s32 func_ov010_02127458(void) {
    return 1;
}
