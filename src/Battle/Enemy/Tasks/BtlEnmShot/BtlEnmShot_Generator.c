#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Engine/EasyTask.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

// The generator owner: an enemy actor block that also carries the shot emitter state.
typedef struct BtlEnmShotGenerator {
    /* 0x000 */ BattleEnemyActor      actor;
    /* 0x1C0 */ BattleEnemyShotCore   core;        // shot state of the generator itself
    /* 0x1DC */ BattleEnemyShotSource paramSource; // the shot it emits
    /* 0x208 */ u16                   angle;       // rotation of the emitted shot
    /* 0x20A */ u16                   angleStep;   // added to `angle` per shot
    /* 0x20C */ s16                   shotSpeed;   // per-shot speed
    /* 0x20E */ u16                   delayFrames; // re-fire delay
    /* 0x210 */ s8                    delayTimer;
    /* 0x211 */ s8                    phase;
    /* 0x212 */ s16                   spreadStep;  // per-frame offset along x while it moves out
    /* 0x214 */ s16                   speedYStep;  // per-frame offset along y while it moves out
    /* 0x216 */ s16                   spreadDecay; // per-frame decay of `spreadStep`
    /* 0x218 */ s16                   speedYDecay; // per-frame decay of `speedYStep`
    /* 0x21A */ s16                   speedScale;  // per-shot scale of `speedYStep`
} BtlEnmShotGenerator;                             // Size: 0x21C

typedef struct BtlEnmShotGeneratorArgs {
    /* 0x00 */ BattleEnemyShotSource* source;
    /* 0x04 */ u16                    moveAngle;
    /* 0x06 */ u16                    reserved06;
    /* 0x08 */ s32                    moveSpeed;
    /* 0x0C */ s32                    moveDecay;
    /* 0x10 */ BattleEnemyShotSource* paramSource;
    /* 0x14 */ u16                    angle;
    /* 0x16 */ u16                    angleStep;
    /* 0x18 */ s32                    shotSpeed;
    /* 0x1C */ u16                    delayFrames;
    /* 0x1E */ s16                    lifetime;
    /* 0x20 */ s32                    speedScale;
} BtlEnmShotGeneratorArgs; // Size: 0x24

static const TaskHandle Tsk_BtlEnmShot_Generator;

s32 func_ov003_020cec78(BattleEnemyShotSource* source, u16 moveAngle, s32 moveSpeed, s32 moveDecay,
                        BattleEnemyShotSource* paramSource, u16 angle, u16 angleStep, s32 shotSpeed, u16 delayFrames,
                        s16 lifetime, s32 speedScale) {
    BtlEnmShotGeneratorArgs args;
    MI_CpuSet(&args, 0, sizeof(args));
    args.source      = source;
    args.moveAngle   = moveAngle;
    args.moveSpeed   = moveSpeed;
    args.moveDecay   = moveDecay;
    args.paramSource = paramSource;
    args.angle       = angle;
    args.angleStep   = angleStep;
    args.shotSpeed   = shotSpeed;
    args.delayFrames = delayFrames;
    args.lifetime    = lifetime;
    args.speedScale  = speedScale;
    source->core.flags |= 0x40;
    TaskPool* pool;
    if (source->core.owner->base.sprite.sprite.bits_0_1 == 0) {
        pool = &gBattle->mainPool;
    } else {
        pool = &gBattle->subPool;
    }
    return EasyTask_CreateTask(pool, &Tsk_BtlEnmShot_Generator, NULL, 0, NULL, &args);
}

static s32 BtlEnmShot_Generator_Init(BtlEnmShotGenerator* self, BtlEnmShotGeneratorArgs* args) {
    const BattleSpriteDesc* visual = args->source->visual;
    const BattleSpriteAnim* entry  = &visual->table[visual->entry];
    BattleSprite*           sprite = &self->actor.sprite;
    s32                     engine = args->source->core.owner->base.sprite.sprite.bits_0_1;

    MI_CpuSet(self, 0, sizeof(*self));
    func_ov003_020cc8b0(&self->core, args->source);
    MI_CpuCopyU8(args->paramSource, &self->paramSource, sizeof(BattleEnemyShotSource));
    self->angle       = args->angle;
    self->angleStep   = args->angleStep;
    self->shotSpeed   = args->shotSpeed;
    self->delayFrames = args->delayFrames;
    self->speedScale  = args->speedScale;
    BtlEnmAi_InitEmpty((BattleNoiseActor*)self);
    self->actor.actor.radius    = args->source->radius;
    self->actor.actor.height    = args->source->height;
    self->actor.actor.maxHp     = 1;
    self->actor.actor.currentHp = 1;
    if (engine == 0) {
        BtlEnmAi_AddToMainList(&self->actor);
    } else {
        BtlEnmAi_AddToSubList(&self->actor);
    }
    self->spreadStep  = FX_Mul(FX_CosIdx(args->moveAngle), args->moveSpeed);
    self->speedYStep  = FX_Mul(FX_SinIdx(args->moveAngle), args->moveSpeed);
    self->spreadDecay = FX_Mul(FX_CosIdx(args->moveAngle), args->moveDecay);
    self->speedYDecay = FX_Mul(FX_SinIdx(args->moveAngle), args->moveDecay);
    self->core.timer  = args->lifetime;
    BtlSprite_LoadDirect(engine, sprite, visual->iden, entry->charDataIndex, entry->animDataIndex, entry->cellDataIndex,
                         visual->paletteEntry, entry->animIndex);
    BtlSprite_SetAnim(sprite, args->source->animation, args->source->animationMode);
    self->core.sprite = sprite;
    func_ov003_020cdff4(&self->core, self->spreadStep > 0, 0);
    func_ov003_020cccf0(engine, args->source);
    return 1;
}

// Nonmatching: instruction selection differs.
static s32 BtlEnmShot_Generator_Update(BtlEnmShotGenerator* self) {
    if (gBattle->flags & BATTLE_FLAG_ACTORS_FROZEN) {
        return 1;
    }
    switch (((u32(*)())BtlActor_PopPendingCommand)()) {
        default:
            break;
        case 1:
        case 3:
        case 4:
        case 5:
            return 0;
    }
    if (func_ov003_020ccc00(&self->core, &self->actor.sprite)) {
        return 0;
    }
    func_ov003_020cdff4(&self->core, 0, 1);
    switch (self->phase) {
        case 0:
            self->core.position.x += self->spreadStep;
            if (self->spreadStep > 0) {
                self->spreadStep -= self->spreadDecay;
                if (self->spreadStep < 0) {
                    self->spreadStep = 0;
                }
            } else if (self->spreadStep < 0) {
                self->spreadStep -= self->spreadDecay;
                if (self->spreadStep > 0) {
                    self->spreadStep = 0;
                }
            }
            self->core.position.y += self->speedYStep;
            if (self->speedYStep > 0) {
                self->speedYStep -= self->speedYDecay;
                if (self->speedYStep < 0) {
                    self->speedYStep = 0;
                }
            } else if (self->speedYStep < 0) {
                self->speedYStep -= self->speedYDecay;
                if (self->speedYStep > 0) {
                    self->speedYStep = 0;
                }
            }
            if (self->spreadStep == 0 && self->speedYStep == 0) {
                self->delayTimer = 0;
                self->phase++;
            }
            break;
        case 1:
            self->delayTimer--;
            if (self->delayTimer < 0) {
                self->delayTimer                  = self->delayFrames;
                self->paramSource.core.position.x = self->core.position.x;
                self->paramSource.core.position.y = self->core.position.y;
                self->paramSource.core.position.z = self->core.position.z;
                self->spreadStep                  = FX_Mul(FX_CosIdx(self->angle), self->shotSpeed);
                self->speedYStep                  = FX_Mul(FX_SinIdx(self->angle), self->shotSpeed);
                self->speedYStep                  = FX_Mul(self->speedYStep, self->speedScale);
                func_ov003_020d1ec4(&self->paramSource, self->spreadStep, self->speedYStep, 0, 1);
                self->angle += self->angleStep;
            }
            break;
    }
    self->actor.actor.position.x = self->core.position.x;
    self->actor.actor.position.y = self->core.position.y;
    self->actor.actor.position.z = self->core.position.z;
    BtlSprite_Update(&self->actor.sprite);
    return 1;
}

static s32 BtlEnmShot_Generator_Render(BtlEnmShotGenerator* self) {
    s16 x, y;

    BtlStage_WorldToScreen(BtlEnmMgr_IsSubScreen(&self->actor.sprite) ? 1 : 0, &x, &y, self->core.position.x,
                           self->core.position.y, self->core.position.z);
    BtlSprite_SetPosition(&self->actor.sprite, x, y);
    BtlSprite_SetSortKey(&self->actor.sprite, 0x7FFFFFFF - self->core.position.y);
    BtlSprite_Render(&self->actor.sprite);
    return 1;
}

static s32 BtlEnmShot_Generator_Release(BtlEnmShotGenerator* self) {
    self->actor.flags18C = (self->actor.flags18C | 0x40) & ~0x20;
    self->actor.actor.flags |= ACTOR_FLAG_DEFEATED;
    BtlEnmAi_RemoveFromList((BattleNoiseActor*)self);
    if (gBattle->lockOnTarget == self) {
        gBattle->lockOnTarget = NULL;
    }
    BtlSprite_Release(&self->actor.sprite);
    return 1;
}

static s32 BtlEnmShot_Generator_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlEnmShotGenerator* self = task->data;

    switch (stage) {
        case 0:
            return BtlEnmShot_Generator_Init(self, args);
        case 1:
            return BtlEnmShot_Generator_Update(self);
        case 2:
            return BtlEnmShot_Generator_Render(self);
        case 3:
            return BtlEnmShot_Generator_Release(self);
        default:
            return 1;
    }
}

static char             BtlEnmShot_Generator_TaskName[28] = "Tsk_BtlEnmShot_Generator";
static const TaskHandle Tsk_BtlEnmShot_Generator          = {BtlEnmShot_Generator_TaskName, BtlEnmShot_Generator_RunTask,
                                                             sizeof(BtlEnmShotGenerator)};
