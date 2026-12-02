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

typedef struct BtlEnmShotSpiralArgs {
    /* 0x00 */ BattleEnemyShotSource* source;
    /* 0x04 */ u16                    angle;
    /* 0x06 */ u16                    reserved06;
    /* 0x08 */ s32                    speed;
    /* 0x0C */ s32                    acceleration;
    /* 0x10 */ u16                    angleStep;
    /* 0x12 */ u16                    reserved12;
    /* 0x14 */ s32                    yScale;
} BtlEnmShotSpiralArgs; // Size: 0x18

typedef struct BtlEnmShotSpiral {
    /* 0x00 */ BattleEnemyShotSource source;
    /* 0x2C */ BattleSprite          sprite;
    /* 0x8C */ u16                   angle;
    /* 0x8E */ u16                   angleStep;
    /* 0x90 */ s32                   speed;
    /* 0x94 */ s32                   acceleration;
    /* 0x98 */ s32                   yScale;
    /* 0x9C */ s32                   velocityX;
    /* 0xA0 */ s32                   velocityY;
} BtlEnmShotSpiral; // Size: 0xA4

static const TaskHandle Tsk_BtlEnmShot_Spiral;

s32 func_ov003_020d23e8(BattleEnemyShotSource* source, u16 angle, s32 speed, s32 acceleration, u16 angleStep, s32 yScale) {
    BtlEnmShotSpiralArgs args;

    MI_CpuSet(&args, 0, sizeof(args));
    args.source       = source;
    args.angle        = angle;
    args.speed        = speed;
    args.acceleration = acceleration;
    args.angleStep    = angleStep;
    args.yScale       = yScale;
    TaskPool* pool;
    if (source->core.owner->base.sprite.sprite.bits_0_1 == 0) {
        pool = &gBattle->mainPool;
    } else {
        pool = &gBattle->subPool;
    }
    return EasyTask_CreateTask(pool, &Tsk_BtlEnmShot_Spiral, NULL, 0, NULL, &args);
}

static s32 BtlEnmShot_Spiral_Init(BtlEnmShotSpiral* self, BtlEnmShotSpiralArgs* args) {
    const BattleSpriteDesc* visual = args->source->visual;
    const BattleSpriteAnim* entry  = &visual->table[visual->entry];
    s32                     engine = args->source->core.owner->base.sprite.sprite.bits_0_1;

    MI_CpuSet(self, 0, sizeof(*self));
    MI_CpuCopyU8(args->source, &self->source, sizeof(self->source));
    self->angle        = args->angle;
    self->angleStep    = args->angleStep;
    self->yScale       = args->yScale;
    self->speed        = args->speed;
    self->acceleration = args->acceleration;
    self->velocityX    = FX_Mul(FX_CosIdx(self->angle), self->speed);
    self->velocityY    = FX_Mul(FX_SinIdx(self->angle), self->speed);
    BtlSprite_LoadDirect(engine, &self->sprite, visual->iden, entry->charDataIndex, entry->animDataIndex, entry->cellDataIndex,
                         visual->paletteEntry, entry->animIndex);
    BtlSprite_SetAnim(&self->sprite, self->source.animation, self->source.animationMode);
    self->source.core.sprite = &self->sprite;
    func_ov003_020cdfbc(&self->source, args->source->core.owner->base.sprite.flags & BTL_SPRITE_FLAG_FLIPPED, 0);
    func_ov003_020cccf0(engine, &self->source);
    return 1;
}

static s32 BtlEnmShot_Spiral_Update(BtlEnmShotSpiral* self) {
    if (func_ov003_020ccb9c(&self->source, &self->sprite)) {
        return 0;
    }
    func_ov003_020cdfbc(&self->source, 0, 1);
    self->source.core.position.x += self->velocityX;
    self->source.core.position.y += FX_Mul(self->velocityY, self->yScale);
    self->angle += self->angleStep;
    self->speed += self->acceleration;
    self->velocityX = FX_Mul(FX_CosIdx(self->angle), self->speed);
    self->velocityY = FX_Mul(FX_SinIdx(self->angle), self->speed);
    s16 x, y;
    BtlStage_WorldToScreen(BtlEnmMgr_IsSubScreen(&self->sprite) ? 1 : 0, &x, &y, self->source.core.position.x,
                           self->source.core.position.y, self->source.core.position.z);
    self->source.core.hitResult = BtlHit_AttackAtScreen(BtlHit_GetAttackInfo(self->source.core.attackId),
                                                        &self->source.core.owner->base.actor.baseArgs, x, y);
    BtlSprite_Update(&self->sprite);
    return 1;
}

static s32 BtlEnmShot_Spiral_Render(BtlEnmShotSpiral* self) {
    s16 x, y;

    BtlStage_WorldToScreen(BtlEnmMgr_IsSubScreen(&self->sprite) ? 1 : 0, &x, &y, self->source.core.position.x,
                           self->source.core.position.y, self->source.core.position.z);
    BtlSprite_SetPosition(&self->sprite, x, y);
    BtlSprite_SetSortKey(&self->sprite, 0x7FFFFFFF - self->source.core.position.y);
    BtlSprite_Render(&self->sprite);
    return 1;
}

static s32 BtlEnmShot_Spiral_Release(BtlEnmShotSpiral* self) {
    BtlSprite_Release(&self->sprite);
    return 1;
}

static s32 BtlEnmShot_Spiral_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlEnmShotSpiral* self = task->data;

    switch (stage) {
        case 0:
            return BtlEnmShot_Spiral_Init(self, args);
        case 1:
            return BtlEnmShot_Spiral_Update(self);
        case 2:
            return BtlEnmShot_Spiral_Render(self);
        case 3:
            return BtlEnmShot_Spiral_Release(self);
        default:
            return 1;
    }
}

static char             BtlEnmShot_Spiral_TaskName[24] = "Tsk_BtlEnmShot_Spiral";
static const TaskHandle Tsk_BtlEnmShot_Spiral          = {BtlEnmShot_Spiral_TaskName, BtlEnmShot_Spiral_RunTask,
                                                          sizeof(BtlEnmShotSpiral)};
