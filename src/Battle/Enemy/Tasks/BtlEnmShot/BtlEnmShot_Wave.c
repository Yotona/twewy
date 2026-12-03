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

typedef struct BtlEnmShotWaveArgs {
    /* 0x00 */ BattleEnemyShotSource* source;
    /* 0x04 */ u16                    angle;
    /* 0x06 */ u16                    reserved;
    /* 0x08 */ s32                    speed;
    /* 0x0C */ s32                    amplitude;
    /* 0x10 */ u16                    phaseStep;
    /* 0x12 */ u16                    reserved12;
} BtlEnmShotWaveArgs; // Size: 0x14

typedef struct BtlEnmShotWave {
    /* 0x00 */ BattleEnemyShotSource source;
    /* 0x2C */ BattleSprite          sprite;
    /* 0x8C */ u16                   angle;
    /* 0x8E */ u16                   reserved;
    /* 0x90 */ s32                   velocityX;
    /* 0x94 */ s32                   velocityY;
    /* 0x98 */ s32                   amplitude;
    /* 0x9C */ u16                   phaseStep;
    /* 0x9E */ u16                   phase;
    /* 0xA0 */ s32                   offsetX;
    /* 0xA4 */ s32                   offsetY;
} BtlEnmShotWave; // Size: 0xA8

static const TaskHandle Tsk_BtlEnmShot_Wave;

s32 func_ov003_020d2fb0(BattleEnemyShotSource* source, u16 angle, s32 speed, s32 amplitude, u16 phaseStep) {
    BtlEnmShotWaveArgs args;

    MI_CpuSet(&args, 0, sizeof(args));
    args.source    = source;
    args.angle     = angle;
    args.speed     = speed;
    args.amplitude = amplitude;
    args.phaseStep = phaseStep;
    TaskPool* pool;
    if (source->core.owner->base.sprite.sprite.bits_0_1 == 0) {
        pool = &gBattle->mainPool;
    } else {
        pool = &gBattle->subPool;
    }
    return EasyTask_CreateTask(pool, &Tsk_BtlEnmShot_Wave, NULL, 0, NULL, &args);
}

static s32 BtlEnmShot_Wave_Init(BtlEnmShotWave* self, BtlEnmShotWaveArgs* args) {
    const BattleSpriteDesc* visual = args->source->visual;
    const BattleSpriteAnim* entry  = &visual->table[visual->entry];
    s32                     engine = args->source->core.owner->base.sprite.sprite.bits_0_1;

    MI_CpuSet(self, 0, sizeof(*self));
    MI_CpuCopyU8(args->source, &self->source, sizeof(self->source));
    self->angle     = args->angle;
    self->velocityX = FX_Mul(FX_CosIdx(args->angle), args->speed);
    self->velocityY = FX_Mul(FX_SinIdx(args->angle), args->speed);
    self->amplitude = args->amplitude;
    self->phaseStep = args->phaseStep;
    BtlSprite_LoadDirect(engine, &self->sprite, visual->iden, entry->charDataIndex, entry->animDataIndex, entry->cellDataIndex,
                         visual->paletteEntry, entry->animIndex);
    BtlSprite_SetAnim(&self->sprite, self->source.animation, self->source.animationMode);
    self->source.core.sprite = &self->sprite;
    func_ov003_020cdfbc(&self->source, args->source->core.owner->base.sprite.flags & BTL_SPRITE_FLAG_FLIPPED, 0);
    func_ov003_020cccf0(engine, &self->source);
    return 1;
}

static s32 BtlEnmShot_Wave_Update(BtlEnmShotWave* self) {
    s32 engine = BtlEnmMgr_IsSubScreen(&self->sprite) ? 1 : 0;

    if (func_ov003_020ccb9c(&self->source, &self->sprite)) {
        return 0;
    }
    func_ov003_020cdfbc(&self->source, 0, 1);
    s32 wave      = FX_Mul(self->amplitude, FX_SinIdx(self->phase));
    s32 offsetX   = FX_Mul(wave, FX_CosIdx((u16)(self->angle + 0x4000)));
    s32 offsetY   = FX_Mul(wave, FX_SinIdx((u16)(self->angle + 0x4000)));
    self->offsetX = offsetX;
    self->offsetY = offsetY;
    self->phase += self->phaseStep;
    self->source.core.position.x += self->velocityX;
    self->source.core.position.y += self->velocityY;
    s16 x, y;
    BtlStage_WorldToScreen(engine, &x, &y, self->source.core.position.x + self->offsetX,
                           self->source.core.position.y + self->offsetY, self->source.core.position.z);
    self->source.core.hitResult = BtlHit_AttackAtScreen(BtlHit_GetAttackInfo(self->source.core.attackId),
                                                        &self->source.core.owner->base.actor.baseArgs, x, y);
    BtlSprite_Update(&self->sprite);
    return 1;
}

static s32 BtlEnmShot_Wave_Render(BtlEnmShotWave* self) {
    s16 x, y;

    BtlStage_WorldToScreen(BtlEnmMgr_IsSubScreen(&self->sprite) ? 1 : 0, &x, &y, self->source.core.position.x + self->offsetX,
                           self->source.core.position.y + self->offsetY, self->source.core.position.z);
    BtlSprite_SetPosition(&self->sprite, x, y);
    BtlSprite_SetSortKey(&self->sprite, 0x7FFFFFFF - self->source.core.position.y);
    BtlSprite_Render(&self->sprite);
    return 1;
}

static s32 BtlEnmShot_Wave_Release(BtlEnmShotWave* self) {
    BtlSprite_Release(&self->sprite);
    return 1;
}

static s32 BtlEnmShot_Wave_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlEnmShotWave* self = task->data;

    switch (stage) {
        case 0:
            return BtlEnmShot_Wave_Init(self, args);
        case 1:
            return BtlEnmShot_Wave_Update(self);
        case 2:
            return BtlEnmShot_Wave_Render(self);
        case 3:
            return BtlEnmShot_Wave_Release(self);
        default:
            return 1;
    }
}

static const TaskHandle Tsk_BtlEnmShot_Wave = {"Tsk_BtlEnmShot_Wave", BtlEnmShot_Wave_RunTask, sizeof(BtlEnmShotWave)};
