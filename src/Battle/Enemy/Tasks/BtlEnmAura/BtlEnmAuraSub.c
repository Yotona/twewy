#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BossExp1.h"
#include "Battle/Enemy/Tasks/BtlEnmAura.h"
#include "Battle/Tasks/BtlAura.h"
#include "Display.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include "Engine/Math/Random.h"
#include "Engine/Resources/TexVram.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "Field/FieldRegion.h"
#include "FixedPoint.h"
#include "SpriteMgr.h"

#include <nitro/mi/cpumem.h>

static s32 BtlEnmAuraSub_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlEnmAuraSub = {"Tsk_BtlEnmAuraSub", BtlEnmAuraSub_RunTask, sizeof(BtlAuraSub)};

static const BinIdentifier Iden_BtlEnmAuraSub = {3, "Apl_Mor/Grp_BtlEnmAura.bin"};

/// The animation of the flash.
static const BattleSpriteAnim BtlEnmAuraSub_FlashAnims[1] = {
    {1, 3, 2, 1},
};

void BtlEnmAura_RequestPass(BattleNoiseActor* unit) {
    if (gBtlEnmAura.passCooldown <= 0) {
        if (BtlEnmMgr_IsSubScreen(&unit->base.sprite)) {
            if (gBtlEnmAura.passCount == 0 || gBtlEnmAura.activeMain) {
                gBtlEnmAura.request = 2;
            }
        } else if (gBtlEnmAura.passCount == 0 || gBtlEnmAura.activeSub) {
            gBtlEnmAura.request = 1;
        }
    }
}

s16 BtlEnmAura_GetAttack(BattleNoiseActor* unit) {
    s16 value;

    if ((BtlEnmMgr_IsSubScreen(&unit->base.sprite) && gBtlEnmAura.activeMain) ||
        (BtlEnmMgr_IsSubScreen(&unit->base.sprite) == 0 && gBtlEnmAura.activeSub))
    {
        value = BtlEnmAi_RollIdleTime(&unit->base);
        return (s16)(gBtlEnmAura.scale * value / 100);
    }
    return BtlEnmAi_RollIdleTime(&unit->base);
}

/// Spreads the sparks evenly around a ring 24..32 px from the catch point, starting at a random angle. Every other
/// spark flies outward at 1..3 px a frame; the rest stay where they spawned.
// Nonmatching: regswap
static void BtlEnmAuraSub_SpawnSparks(s32 engine, BtlAuraSub* aura) {
    s32           i;
    s32           palette;
    u32           spread;
    s16           anim;
    BtlAuraSpark* spark;

    i      = 0;
    spread = RNG_Next(256) << 8;
    if (engine == DISPLAY_MAIN) {
        palette = 7;
    } else {
        palette = 8;
    }
    spark = aura->sparks;
    do {
        spark->x     = aura->x;
        spark->y     = aura->y;
        spark->angle = spread + (RNG_Next(256) << 8) / 32;
        BtlMgr_MoveByAngle(&spark->x, &spark->y, spark->angle, I2F(RNG_Next(9) + 24));
        if (i & 1) {
            spark->speed = 0;
            anim         = RNG_Next(3) + 2;
        } else {
            spark->speed = I2F(RNG_Next(3) + 1);
            anim         = RNG_Next(2);
        }
        BtlSprite_LoadDirectNoProto(engine, &spark->sprite, &Iden_BtlEnmAura, 4, 6, 5, palette, anim);
        BtlSprite_SetAnim(&spark->sprite, (u16)anim, 1);
        i++;
        spread += 0x1000;
        spark++;
    } while (i < 16);
}

/// Moves and animates the still-running sparks, and records whether any of them is left.
static void BtlEnmAuraSub_UpdateSparks(BtlAuraSub* aura) {
    BOOL alive = FALSE;

    for (s32 i = 0; i < 16; i++) {
        BtlAuraSpark* spark = &aura->sparks[i];

        if (SpriteMgr_IsAnimationFinished(&spark->sprite.sprite) == 0) {
            if (spark->speed) {
                BtlMgr_MoveByAngle(&spark->x, &spark->y, spark->angle, spark->speed);
            }
            BtlSprite_Update(&spark->sprite);
            alive = TRUE;
        }
    }
    aura->alive = alive;
}

/// Draws every still-running spark, depth-sorted against the owner of its screen.
// Nonmatching: instruction reordering
static void BtlEnmAuraSub_RenderSparks(BtlAuraSub* aura) {
    s32               i;
    BattleNoiseActor* owner;
    BtlAuraSpark*     spark;
    s32               sortKey;

    i     = 0;
    spark = aura->sparks;
    do {
        if (spark->sprite.sprite.bits_0_1 == DISPLAY_MAIN) {
            owner = gBtlEnmAura.ownerMain;
        } else {
            owner = gBtlEnmAura.ownerSub;
        }
        sortKey = 0x80000000 - owner->base.actor.position.y;
        if (SpriteMgr_IsAnimationFinished(&spark->sprite.sprite) == 0) {
            BtlSprite_SetPosition(&spark->sprite, F2Ix(spark->x), F2Ix(spark->y));
            BtlSprite_SetSortKey(&spark->sprite, sortKey);
            BtlSprite_Render(&spark->sprite);
        }
        i++;
        spark++;
    } while (i < 16);
}

/// Releases the sixteen spark sprites.
static void BtlEnmAuraSub_ReleaseSparks(BtlAuraSub* aura) {
    for (s32 i = 0; i < 16; i++) {
        BtlAuraSpark* spark = &aura->sparks[i];

        BtlSprite_Release(&spark->sprite);
    }
}

/// Puts the burst on the screen the catch point is on and spawns the flash and the sparks.
static s32 BtlEnmAuraSub_Init(TaskPool* pool, Task* task, void* args) {
    BtlAuraSub*     aura   = task->data;
    BtlAuraSubArgs* params = args;
    s32             engine;
    s32             palette;

    MI_CpuSet(aura, 0, sizeof(BtlAuraSub));
    engine           = DISPLAY_SUB;
    aura->alive      = TRUE;
    aura->x          = params->x;
    aura->y          = params->y;
    aura->flashTimer = 20;
    aura->flashScale = 0;
    if (aura->y < I2F(192)) {
        palette = 8;
    } else {
        engine = DISPLAY_MAIN;
        aura->y -= I2F(192);
        palette = 7;
    }
    BtlSprite_LoadFromTableNoProto(engine, &aura->flash, &Iden_BtlEnmAuraSub, BtlEnmAuraSub_FlashAnims, 0, palette, 144);
    BtlSprite_SetPosition(&aura->flash, F2Ix(aura->x), F2Ix(aura->y));
    BtlEnmAuraSub_SpawnSparks(engine, aura);
    BtlSe_PlayPanned(SEIDX_SE_GREEN_LIGHT, F2Ix(aura->x));
    return 1;
}

/// Grows the flash in until its timer runs out, then hides it; the task lives while any spark does.
// Nonmatching: instruction reordering
static s32 BtlEnmAuraSub_Update(TaskPool* pool, Task* task, void* args) {
    BtlAuraSub* aura = task->data;

    if (BossExp1_IsRunning()) {
        return 0;
    }
    if (BtlEnmMgr_IsSpecialActive()) {
        return 1;
    }
    if ((s32)aura->flashTimer <= 0) {
        aura->flashScale = 0;
    } else {
        func_020265d4(&aura->flashScale, FX32_ONE, (u16)aura->flashTimer);
        aura->flashTimer = (s16)(aura->flashTimer - 1);
    }
    BtlSprite_Update(&aura->flash);
    BtlEnmAuraSub_UpdateSparks(aura);
    return aura->alive;
}

/// Draws the flash while it is visible, then the sparks.
static s32 BtlEnmAuraSub_Render(TaskPool* pool, Task* task, void* args) {
    BtlAuraSub*       aura = task->data;
    BattleNoiseActor* owner;

    if (BtlEnmMgr_IsSpecialActive()) {
        return 1;
    }
    if (aura->flashScale > 0) {
        if (aura->flash.sprite.bits_0_1 == DISPLAY_MAIN) {
            owner = gBtlEnmAura.ownerMain;
        } else {
            owner = gBtlEnmAura.ownerSub;
        }
        BtlSprite_SetAffineTransform(&aura->flash, 0, aura->flashScale, aura->flashScale, 1);
        BtlSprite_SetSortKey(&aura->flash, 0x80000000 - owner->base.actor.position.y);
        BtlSprite_Render(&aura->flash);
    }
    BtlEnmAuraSub_RenderSparks(aura);
    return 1;
}

/// Releases the flash and the sparks.
static s32 BtlEnmAuraSub_Release(TaskPool* pool, Task* task, void* args) {
    BtlAuraSub* aura = task->data;

    BtlSprite_Release(&aura->flash);
    BtlEnmAuraSub_ReleaseSparks(aura);
    return 1;
}

static s32 BtlEnmAuraSub_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlEnmAuraSub_Init,
        .update     = BtlEnmAuraSub_Update,
        .render     = BtlEnmAuraSub_Render,
        .cleanup    = BtlEnmAuraSub_Release,
    };

    return stages.iter[stage](pool, task, args);
}

void BtlEnmAuraSub_Spawn(s32 x, s32 y) {
    BtlAuraSubArgs args;

    args.x = x;
    args.y = y;
    EasyTask_CreateTask(&gBattle->commonPool, &Tsk_BtlEnmAuraSub, NULL, 0, NULL, &args);
}
