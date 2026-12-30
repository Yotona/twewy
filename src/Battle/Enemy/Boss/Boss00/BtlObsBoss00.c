#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlCollision.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/Boss/Boss00.h"
#include "Battle/Psych/BtlAbility.h"
#include "Engine/EasyTask.h"
#include "FixedPoint.h"

struct BtlObsBoss00;

typedef void (*BtlObsBoss00Callback)(struct BtlObsBoss00*);

typedef struct BtlObsBoss00 {
    /* 0x000 */ BattleObsActor       base;
    /* 0x0C4 */ BattleSprite         sprites[2];
    /* 0x184 */ BtlObsBoss00Callback unk_184;
    /* 0x188 */ s16                  unk_188;
    /* 0x18A */ s16                  unk_18A;
    /* 0x18C */ s32                  unk_18C;
    /* 0x190 */ s32                  unk_190;
} BtlObsBoss00; // Size: 0x194

static s32 BtlObsBoss00_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const u16 data_ov018_020ff368[4] = {
    37,
    38,
    38,
    39,
};

static const BattleSpriteAnim data_ov018_020ff380[4] = {
    {22, 24, 23, 0},
    {25, 27, 26, 0},
    {25, 27, 26, 0},
    {28, 30, 29, 0},
};

const TaskHandle Tsk_BtlObsBoss00 = {"Tsk_BtlObsBoss00", BtlObsBoss00_RunTask, sizeof(BtlObsBoss00)};

static void func_ov018_020fe5d8(BtlObsBoss00* obs, void (*callback)(BtlObsBoss00*)) {
    obs->unk_184 = callback;
    obs->unk_188 = 0;
    obs->unk_18A = 0;
    obs->base.actor.flags &= ~0x200;
    obs->base.actor.flags &= ~0x400;
}

static s32 func_ov018_020fe600(BattleActor* actor) {
    if (actor->xVelocity || actor->yVelocity) {
        return 0;
    }
    return actor->position.z >= 0;
}

static void func_ov018_020fe62c(BtlObsBoss00* obs) {
    if (obs->base.body.collider.hitLayers) {
        obs->base.actor.position.x += obs->base.body.collider.pushX >> 5;
        obs->base.actor.position.y += obs->base.body.collider.pushY >> 5;
    }
}

static void func_ov018_020fe65c(BtlObsBoss00* obs) {
    obs->unk_190 = 0;
}

static void func_ov018_020fe668(BtlObsBoss00* obs) {
    if (obs->unk_188 == 0) {
        obs->base.actor.flags |= 0x200;
        BtlCollision_SetDisabled(&obs->base.body.collider, 1);
        obs->unk_188++;
    }
}

static void func_ov018_020fe6ac(BtlObsBoss00* obs) {
    if (obs->unk_188 == 0) {
        obs->base.actor.flags |= 0x400;
        obs->unk_188++;
    }
    if (func_ov018_020fe600(&obs->base.actor)) {
        BtlObsMgr_PlaySe(0, obs->base.configId, obs->base.actor.position.x);
        obs->base.actor.flags &= ~0x400;
        BtlCollision_SetDisabled(&obs->base.body.collider, 0);
        func_ov018_020fe5d8(obs, func_ov018_020fe62c);
    }
    BtlHit_ActorImpact(&obs->base.actor);
}

static void func_ov018_020fe730(BtlObsBoss00* obs) {
    if (obs->unk_18A == 0) {
        obs->base.actor.flags |= 0x10;
    }

    if (obs->unk_18A < 20) {
        obs->unk_18C = (obs->unk_18C == 0);
    } else if (obs->unk_18A % 3 == 0) {
        obs->unk_18C = 1;
    } else {
        obs->unk_18C = 0;
    }

    if (obs->unk_18A > 60) {
        obs->unk_18C = 0;
        obs->unk_190 = 0;
    } else {
        obs->unk_18A++;
    }
}

static s32 BtlObsBoss00_Init(TaskPool* pool, Task* task, void* args) {
    BattleSpriteAnimation animation;
    BtlObsBoss00*         boss = task->data;

    BtlObsMgr_Setup(&boss->base, args);
    boss->base.actor.position.x = I2F(100);
    boss->base.actor.position.y = I2F(100);
    BtlSprite_InitAnim(&animation.anim, 0, &data_ov018_020ff2f0);
    animation.anim.bits_10_11 = 1;
    animation.anim.unk_1C     = 25;
    animation.anim.unk_1E     = 0x400;
    animation.anim.unk_26     = 26;
    animation.anim.unk_28     = 27;
    animation.anim.unk_20     = 38;
    animation.anim.animIndex  = 1;
    animation.animTable       = data_ov018_020ff380;
    BtlSprite_Load(&boss->sprites[0], &animation);
    BtlObsMgr_LoadHitEffect(0, &boss->sprites[1], ((BattleObsSpawn*)args)->configId);
    boss->unk_18C = 1;
    boss->unk_190 = 1;
    func_ov018_020fe5d8(boss, func_ov018_020fe62c);
    if (BtlAbility_IsActive(13)) {
        boss->base.actor.currentHp *= (s16)BtlAbility_GetValue(13);
    }
    return 1;
}

static s32 BtlObsBoss00_Update(TaskPool* pool, Task* task, void* args) {
    BtlObsBoss00* boss = task->data;

    switch (BtlActor_PopPendingCommand(&boss->base.actor)) {
        default:
            break;
        case 1:
            func_ov018_020fe5d8(boss, func_ov018_020fe730);
            break;
        case 3:
            func_ov018_020fe5d8(boss, func_ov018_020fe65c);
            break;
        case 4:
            func_ov018_020fe5d8(boss, func_ov018_020fe668);
            break;
        case 5:
            func_ov018_020fe5d8(boss, func_ov018_020fe6ac);
            break;
    }
    if (boss->unk_184 != NULL) {
        boss->unk_184(boss);
    }
    u16 animTableIndex = data_ov018_020ff646 & 3;
    BtlSprite_SetAnimFromTable(&boss->sprites[0], animTableIndex, 0);
    BtlSprite_SetPaletteSource(&boss->sprites[0], data_ov018_020ff368[animTableIndex]);
    BtlObsMgr_Update(&boss->base);
    BtlSprite_Update(&boss->sprites[0]);
    BtlSprite_Update(&boss->sprites[1]);
    return boss->unk_190;
}

static s32 BtlObsBoss00_Render(TaskPool* pool, Task* task, void* args) {
    BtlObsBoss00* boss = task->data;

    if (func_ov003_0208656c() == 0) {
        return 1;
    }
    if (boss->unk_18C) {
        BtlActor_Render(&boss->base.actor, &boss->sprites[0]);
        BtlHit_DrawSparkOnActor(&boss->sprites[1], &boss->base.actor);
    }
    return 1;
}

static s32 BtlObsBoss00_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlObsBoss00* boss = task->data;

    BtlSprite_Release(&boss->sprites[0]);
    BtlSprite_Release(&boss->sprites[1]);
    BtlObsMgr_Remove(&boss->base);
    return 1;
}

static s32 BtlObsBoss00_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlObsBoss00_Init,
        .update     = BtlObsBoss00_Update,
        .render     = BtlObsBoss00_Render,
        .cleanup    = BtlObsBoss00_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}
