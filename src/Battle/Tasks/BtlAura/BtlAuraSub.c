#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Tasks/BtlAura.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "Engine/Resources/TexVram.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "FixedPoint.h"
#include "SpriteMgr.h"
#include "nitro/types.h"

#include <nitro/mi/cpumem.h>

static s32 BtlAuraSub_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlAuraSub = {"Tsk_BtlAuraSub", BtlAuraSub_RunTask, sizeof(BtlAuraSub)};

/// The animation of the flash.
static const BattleSpriteAnim BtlAuraSub_FlashAnims[1] = {
    {16, 18, 17, 1},
};

/// Spreads the sparks evenly around a ring 24..32 px from the catch point, starting at a random angle. Every other
/// spark flies outward at 1..3 px a frame; the rest stay where they spawned.
static void BtlAuraSub_SpawnSparks(s32 engine, BtlAuraSub* burst) {
    u32 baseAngle = RNG_Next(256) << 8;
    s32 palette   = (engine == DISPLAY_MAIN) ? 62 : 64;

    for (s32 i = 0; i < 16; i++) {
        BtlAuraSpark* spark = &burst->sparks[i];
        spark->x            = burst->x;
        spark->y            = burst->y;
        spark->angle        = baseAngle + (RNG_Next(256) << 8) / 32;
        BtlMgr_MoveByAngle(&spark->x, &spark->y, spark->angle, I2F(RNG_Next(9) + 24));

        s16 anim;
        if (i & 1) {
            spark->speed = 0;
            anim         = RNG_Next(3) + 2;
        } else {
            spark->speed = I2F(RNG_Next(3) + 1);
            anim         = RNG_Next(2);
        }
        BtlSprite_LoadDirectNoProto(engine, &spark->sprite, &Iden_BtlMenu, 19, 21, 20, palette, (u16)anim);
        BtlSprite_SetAnim(&spark->sprite, anim, 1);
        baseAngle += 0x1000;
    }
}

/// Moves and animates the still-running sparks, and records whether any of them is left.
static void BtlAuraSub_UpdateSparks(BtlAuraSub* burst) {
    BOOL alive = FALSE;
    for (s32 i = 0; i < 16; i++) {
        BtlAuraSpark* spark = &burst->sparks[i];
        if (SpriteMgr_IsAnimationFinished(&spark->sprite.sprite) == FALSE) {
            if (spark->speed) {
                BtlMgr_MoveByAngle(&spark->x, &spark->y, spark->angle, spark->speed);
            }
            BtlSprite_Update(&spark->sprite);
            alive = TRUE;
        }
    }
    burst->alive = alive;
}

/// Draws every still-running spark, depth-sorted against the character of its screen.
// Nonmatching: instruction reordering
static void BtlAuraSub_RenderSparks(BtlAuraSub* burst) {
    BtlAuraSpark* spark;
    BattleActor*  owner;
    s32           sortKey;
    s32           i;

    for (i = 0; i < 16; i++) {
        spark = &burst->sparks[i];
        if (spark->sprite.sprite.bits_0_1 == 0) {
            owner = gBattle->player;
        } else {
            owner = gBattle->partner;
        }
        sortKey = 0x80000000 - owner->position.y;
        if (SpriteMgr_IsAnimationFinished(&spark->sprite.sprite) == FALSE) {
            BtlSprite_SetPosition(&spark->sprite, F2Ix(spark->x), F2Ix(spark->y));
            BtlSprite_SetSortKey(&spark->sprite, sortKey);
            BtlSprite_Render(&spark->sprite);
        }
    }
}

/// Releases the sixteen spark sprites.
static void BtlAuraSub_ReleaseSparks(BtlAuraSub* burst) {
    for (s32 i = 0; i < 16; i++) {
        BtlAuraSpark* spark = &burst->sparks[i];
        BtlSprite_Release(&spark->sprite);
    }
}

/// Puts the burst on the screen the catch point is on and spawns the flash and the sparks.
static s32 BtlAuraSub_Init(TaskPool* pool, Task* task, void* args) {
    BtlAuraSub*     burst  = task->data;
    BtlAuraSubArgs* params = args;
    s32             engine;
    s32             palette;

    MI_CpuSet(burst, NULL, sizeof(BtlAuraSub));
    engine            = 1;
    burst->alive      = 1;
    burst->x          = params->x;
    burst->y          = params->y;
    burst->flashTimer = 20;
    burst->flashScale = 0;
    if (burst->y < I2F(192)) {
        palette = 64;
    } else {
        engine = 0;
        burst->y -= I2F(192);
        palette = 62;
    }
    BtlSprite_LoadFromTableNoProto(engine, &burst->flash, &Iden_BtlMenu, BtlAuraSub_FlashAnims, 0, palette, 144);
    BtlSprite_SetPosition(&burst->flash, F2Ix(burst->x), F2Ix(burst->y));
    BtlAuraSub_SpawnSparks(engine, burst);
    BtlSe_PlayPanned(SEIDX_SE_GREEN_LIGHT, F2Ix(burst->x));
    return 1;
}

/// Grows the flash in until its timer runs out, then hides it; the task lives while any spark does.
static s32 BtlAuraSub_Update(TaskPool* pool, Task* task, void* args) {
    BtlAuraSub* burst = task->data;

    if (gBattle->flags & BATTLE_FLAG_ACTORS_FROZEN) {
        return 1;
    }
    if (burst->flashTimer > 0) {
        func_020265d4(&burst->flashScale, FX32_ONE, burst->flashTimer);
        burst->flashTimer--;
    } else {
        burst->flashScale = 0;
    }
    BtlSprite_Update(&burst->flash);
    BtlAuraSub_UpdateSparks(burst);
    return burst->alive;
}

/// Draws the flash while it is visible, then the sparks.
static s32 BtlAuraSub_Render(TaskPool* pool, Task* task, void* args) {
    BtlAuraSub*  burst = task->data;
    BattleActor* owner;

    if (burst->flashScale > 0) {
        if (burst->flash.sprite.bits_0_1 == 0) {
            owner = gBattle->player;
        } else {
            owner = gBattle->partner;
        }
        BtlSprite_SetAffineTransform(&burst->flash, 0, burst->flashScale, burst->flashScale, 1);
        BtlSprite_SetSortKey(&burst->flash, 0x80000000 - owner->position.y);
        BtlSprite_Render(&burst->flash);
    }
    BtlAuraSub_RenderSparks(burst);
    return 1;
}

/// Releases the flash and the sparks.
static s32 BtlAuraSub_Release(TaskPool* pool, Task* task, void* args) {
    BtlAuraSub* burst = task->data;

    BtlSprite_Release(&burst->flash);
    BtlAuraSub_ReleaseSparks(burst);
    return 1;
}

static s32 BtlAuraSub_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlAuraSub_Init,
        .update     = BtlAuraSub_Update,
        .render     = BtlAuraSub_Render,
        .cleanup    = BtlAuraSub_Release,
    };

    if (BtlMgr_IsStageFrozen(stage)) {
        return 1;
    } else {
        return stages.iter[stage](pool, task, args);
    }
}

void BtlAuraSub_CreateTask(s32 x, s32 y) {
    BtlAuraSubArgs args;

    args.x = x;
    args.y = y;
    EasyTask_CreateTask(&gBattle->commonPool, &Tsk_BtlAuraSub, NULL, 0, NULL, &args);
}
