#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Engine/EasyTask.h"
#include "FixedPoint.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlEnmShotSingleArgs {
    /* 0x00 */ BattleEnemyShotSource* source;
    /* 0x04 */ Vec                    velocity;
    /* 0x10 */ s32                    screenHit;
    /* 0x14 */ s32                    rotate;
    /* 0x18 */ u16                    angle;
    /* 0x1A */ u16                    reserved;
} BtlEnmShotSingleArgs; // Size: 0x1C

typedef struct BtlEnmShotSingle {
    /* 0x00 */ BattleEnemyShotCore source;
    /* 0x1C */ BattleSprite        sprite;
    /* 0x7C */ Vec                 velocity;
    /* 0x88 */ u8                  flags;
    /* 0x89 */ u8                  reserved;
    /* 0x8A */ u16                 angle;
} BtlEnmShotSingle; // Size: 0x8C

static const TaskHandle Tsk_BtlEnmShot_Single;

s32 func_ov003_020d1eec(BattleEnemyShotSource* source, s32 x, s32 y, s32 z, s32 screenHit, s32 rotate, u16 angle) {
    BtlEnmShotSingleArgs args;

    MI_CpuSet(&args, 0, sizeof(args));
    args.source     = source;
    args.velocity.x = x;
    args.velocity.y = y;
    args.velocity.z = z;
    args.screenHit  = screenHit;
    args.rotate     = rotate;
    args.angle      = angle;
    TaskPool* pool;
    if (source->core.owner->base.sprite.sprite.bits_0_1 == 0) {
        pool = &gBattle->mainPool;
    } else {
        pool = &gBattle->subPool;
    }
    return EasyTask_CreateTask(pool, &Tsk_BtlEnmShot_Single, NULL, 0, NULL, &args);
}

// Nonmatching: the two mutually exclusive projection-engine moves are emitted in reverse order.
static s32 BtlEnmShot_Single_Init(BtlEnmShotSingle* self, BtlEnmShotSingleArgs* args) {
    const BattleSpriteDesc* visual = args->source->visual;
    const BattleSpriteAnim* entry  = &visual->table[visual->entry];
    s32                     engine = args->source->core.owner->base.sprite.sprite.bits_0_1;

    MI_CpuSet(self, 0, sizeof(*self));
    func_ov003_020cc8b0(&self->source, args->source);
    self->velocity.x = args->velocity.x;
    self->velocity.y = args->velocity.y;
    self->velocity.z = args->velocity.z;
    if (args->screenHit) {
        self->flags |= 1;
    }
    BtlSprite_LoadDirect(engine, &self->sprite, visual->iden, entry->charDataIndex, entry->animDataIndex, entry->cellDataIndex,
                         visual->paletteEntry, entry->animIndex);
    BtlSprite_SetAnim(&self->sprite, args->source->animation, args->source->animationMode);
    self->source.sprite = &self->sprite;
    self->angle         = args->angle;
    if (args->rotate) {
        s16 nextX, nextY, x, y;
        s32 projectionEngine = !!self->source.owner->base.sprite.sprite.bits_0_1;
        self->flags |= 2;
        BtlStage_WorldToScreen(projectionEngine, &nextX, &nextY, self->source.position.x + args->velocity.x,
                               self->source.position.y + args->velocity.y, self->source.position.z + args->velocity.z);
        BtlStage_WorldToScreen(projectionEngine, &x, &y, self->source.position.x, self->source.position.y,
                               self->source.position.z);
        f32 dx = I2F_RND(nextX - x);
        f32 dy = I2F_RND(nextY - y);
        self->angle += FX_Atan2Idx((s32)dy, (s32)dx);
    }
    func_ov003_020cdff4(&self->source, args->source->core.owner->base.sprite.flags & BTL_SPRITE_FLAG_FLIPPED, 0);
    func_ov003_020cccf0(engine, args->source);
    return 1;
}

static s32 BtlEnmShot_Single_Update(BtlEnmShotSingle* self) {
    if (gBattle->flags & BATTLE_FLAG_ACTORS_FROZEN) {
        return 1;
    }
    if (func_ov003_020ccc00(&self->source, &self->sprite)) {
        return 0;
    }
    func_ov003_020cdff4(&self->source, 0, 1);
    self->source.position.x += self->velocity.x;
    self->source.position.y += self->velocity.y;
    self->source.position.z += self->velocity.z;
    if (self->flags & 1) {
        s16 x, y;
        BtlStage_WorldToScreen(BtlEnmMgr_IsSubScreen(&self->sprite) ? 1 : 0, &x, &y, self->source.position.x,
                               self->source.position.y, self->source.position.z);
        self->source.hitResult =
            BtlHit_AttackAtScreen(BtlHit_GetAttackInfo(self->source.attackId), &self->source.owner->base.actor.baseArgs, x, y);
    } else {
        self->source.hitResult =
            BtlHit_AttackAt(BtlHit_GetAttackInfo(self->source.attackId), &self->source.owner->base.actor.baseArgs,
                            self->source.position.x, self->source.position.y, self->source.position.z);
    }
    BtlSprite_Update(&self->sprite);
    return 1;
}

static s32 BtlEnmShot_Single_Render(BtlEnmShotSingle* self) {
    s16 x, y;

    BtlStage_WorldToScreen(BtlEnmMgr_IsSubScreen(&self->sprite) ? 1 : 0, &x, &y, self->source.position.x,
                           self->source.position.y, self->source.position.z);
    if (self->flags & 2) {
        BtlSprite_SetAffineTransform(&self->sprite, self->angle, 0x1000, 0x1000, 0);
    }
    BtlSprite_SetPosition(&self->sprite, x, y);
    BtlSprite_SetSortKey(&self->sprite, 0x7FFFFFFF - self->source.position.y);
    BtlSprite_Render(&self->sprite);
    return 1;
}

static s32 BtlEnmShot_Single_Release(BtlEnmShotSingle* self) {
    BtlSprite_Release(&self->sprite);
    return 1;
}

static s32 BtlEnmShot_Single_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlEnmShotSingle* self = task->data;

    switch (stage) {
        case 0:
            return BtlEnmShot_Single_Init(self, args);
        case 1:
            return BtlEnmShot_Single_Update(self);
        case 2:
            return BtlEnmShot_Single_Render(self);
        case 3:
            return BtlEnmShot_Single_Release(self);
        default:
            return 1;
    }
}

static char             BtlEnmShot_Single_TaskName[24] = "Tsk_BtlEnmShot_Single";
static const TaskHandle Tsk_BtlEnmShot_Single          = {BtlEnmShot_Single_TaskName, BtlEnmShot_Single_RunTask,
                                                          sizeof(BtlEnmShotSingle)};
