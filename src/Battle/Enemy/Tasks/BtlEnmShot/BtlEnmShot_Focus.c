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
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

static const TaskHandle Tsk_BtlEnmShot_Focus;

/// The task parameter: the shot to fire, the heading and speed it leaves with, and the point it turns toward.
typedef struct BtlEnmShotFocusArgs {
    /* 0x00 */ BattleEnemyShotSource* source;
    /* 0x04 */ u16                    angle;
    /* 0x06 */ u16                    reserved06;
    /* 0x08 */ s32                    speed;
    /* 0x0C */ s32                    spread; // deceleration, also sets how long the shot flies straight
    /* 0x10 */ s32                    accel;  // speed it picks up after turning toward the target
    /* 0x14 */ s32                    targetX;
    /* 0x18 */ s32                    targetY;
    /* 0x1C */ s32                    targetZ;
} BtlEnmShotFocusArgs; // Size: 0x20

typedef struct BtlEnmShotFocus {
    /* 0x00 */ BattleEnemyShotSource source;
    /* 0x2C */ BattleSprite          sprite;
    /* 0x8C */ s16                   phase;
    /* 0x8E */ s16                   turnTimer; // frames of slowing down left before the turn
    /* 0x90 */ s32                   velocityX;
    /* 0x94 */ s32                   velocityY;
    /* 0x98 */ s32                   brakeX;
    /* 0x9C */ s32                   brakeY;
    /* 0xA0 */ s32                   targetX;
    /* 0xA4 */ s32                   targetY;
    /* 0xA8 */ s32                   targetZ;
    /* 0xAC */ s32                   accel;
} BtlEnmShotFocus; // Size: 0xB0

static s32 func_ov003_020ce39c(BattleEnemyShotSource* source, u16 angle, s32 speed, s32 spread, s32 accel, s32 targetX,
                               s32 targetY, s32 targetZ) {
    BtlEnmShotFocusArgs args;
    MI_CpuSet(&args, 0, sizeof(args));
    args.source  = source;
    args.angle   = angle;
    args.speed   = speed;
    args.spread  = spread;
    args.accel   = accel;
    args.targetX = targetX;
    args.targetY = targetY;
    args.targetZ = targetZ;
    TaskPool* pool;
    if (source->core.owner->base.sprite.sprite.bits_0_1 == 0) {
        pool = &gBattle->mainPool;
    } else {
        pool = &gBattle->subPool;
    }
    return EasyTask_CreateTask(pool, &Tsk_BtlEnmShot_Focus, NULL, 0, NULL, &args);
}

/// Fires two fans of three focus shots, one on each side of the owner, each shot starting a step further out.
void func_ov003_020ce448(BattleEnemyShotSource* source, s32* ids, s32 offsetX, s32 offsetY, s32 speed, s32 spread, s32 accel,
                         s32 targetX, s32 targetY, s32 targetZ) {
    s32 i;
    s32 savedX = source->core.position.x;
    s32 savedY = source->core.position.y;
    u16 base   = (source->core.owner->base.sprite.flags & BTL_SPRITE_FLAG_FLIPPED) ? 0 : 0x8000;
    u16 angle;

    angle = base + 2048;
    for (i = 0; i < 3; i++) {
        source->core.position.x += FX_Mul(FX_CosIdx(angle), offsetX);
        source->core.position.y += FX_Mul(FX_Mul(FX_SinIdx(angle), offsetX), offsetY);
        if (ids) {
            *ids++ = func_ov003_020ce39c(source, (u16)((base ^ 0x8000) + (base - angle)), speed, spread, accel, targetX,
                                         targetY, targetZ);
        } else {
            func_ov003_020ce39c(source, (u16)((base ^ 0x8000) + (base - angle)), speed, spread, accel, targetX, targetY,
                                targetZ);
        }
        source->core.position.x = savedX;
        source->core.position.y = savedY;
        angle += 0x1000;
    }
    angle = base - 2048;
    for (i = 0; i < 3; i++) {
        source->core.position.x += FX_Mul(FX_CosIdx(angle), offsetX);
        source->core.position.y += FX_Mul(FX_Mul(FX_SinIdx(angle), offsetX), offsetY);
        if (ids) {
            *ids++ = func_ov003_020ce39c(source, (u16)((base ^ 0x8000) + (base - angle)), speed, spread, accel, targetX,
                                         targetY, targetZ);
        } else {
            func_ov003_020ce39c(source, (u16)((base ^ 0x8000) + (base - angle)), speed, spread, accel, targetX, targetY,
                                targetZ);
        }
        source->core.position.x = savedX;
        source->core.position.y = savedY;
        angle -= 0x1000;
    }
}

// Nonmatching: the compiled body is longer than the original.
static s32 BtlEnmShot_Focus_Init(BtlEnmShotFocus* self, BtlEnmShotFocusArgs* args) {
    const BattleSpriteDesc* visual = args->source->visual;
    const BattleSpriteAnim* entry  = &visual->table[visual->entry];
    s32                     engine = args->source->core.owner->base.sprite.sprite.bits_0_1;

    MI_CpuSet(self, 0, sizeof(*self));
    MI_CpuCopyU8(args->source, &self->source, sizeof(self->source));
    self->velocityX = FX_Mul(FX_CosIdx(args->angle), args->speed);
    self->velocityY = FX_Mul(FX_SinIdx(args->angle), args->speed);
    self->brakeX    = FX_Mul(FX_CosIdx(args->angle), args->spread);
    self->brakeY    = FX_Mul(FX_SinIdx(args->angle), args->spread);
    self->turnTimer = args->speed / args->spread;
    self->accel     = args->accel;
    self->targetX   = args->targetX;
    self->targetY   = args->targetY;
    self->targetZ   = args->targetZ;
    BtlSprite_LoadDirect(engine, &self->sprite, visual->iden, entry->charDataIndex, entry->animDataIndex, entry->cellDataIndex,
                         visual->paletteEntry, entry->animIndex);
    BtlSprite_SetAnim(&self->sprite, self->source.animation, self->source.animationMode);
    self->source.core.sprite = &self->sprite;
    func_ov003_020cdfbc(&self->source, args->source->core.owner->base.sprite.flags & BTL_SPRITE_FLAG_FLIPPED, 0);
    func_ov003_020cccf0(engine, &self->source);
    return 1;
}

// Nonmatching: the compiled body is longer than the original.
static s32 BtlEnmShot_Focus_Update(BtlEnmShotFocus* self) {
    s16 x, y;
    s16 targetX, targetY;
    s32 engine = BtlEnmMgr_IsSubScreen(&self->sprite) ? 1 : 0;

    if (func_ov003_020ccb9c(&self->source, &self->sprite)) {
        return 0;
    }
    func_ov003_020cdfbc(&self->source, 0, 1);
    switch (self->phase) {
        case 0:
            self->velocityX -= self->brakeX;
            self->velocityY -= self->brakeY;
            self->turnTimer--;
            if (self->turnTimer < 0) {
                BtlStage_WorldToScreen(engine, &x, &y, self->source.core.position.x, self->source.core.position.y,
                                       self->source.core.position.z);
                BtlStage_WorldToScreen(engine, &targetX, &targetY, self->targetX, self->targetY, self->targetZ);
                u16 angle    = (u16)(FX_Atan2Idx((s32)targetY - y, (s32)targetX - x) >> 4);
                self->brakeX = FX_Mul(self->accel, FX_CosIdx(angle));
                self->brakeY = FX_Mul(self->accel, FX_SinIdx(angle));
                self->phase++;
            }
            break;
        case 1:
            self->velocityX += self->brakeX;
            self->velocityY += self->brakeY;
            break;
    }
    self->source.core.position.x += self->velocityX;
    self->source.core.position.y += self->velocityY;
    BtlStage_WorldToScreen(engine, &x, &y, self->source.core.position.x, self->source.core.position.y,
                           self->source.core.position.z);
    self->source.core.hitResult = BtlHit_AttackAtScreen(BtlHit_GetAttackInfo(self->source.core.attackId),
                                                        &self->source.core.owner->base.actor.baseArgs, x, y);
    BtlSprite_Update(&self->sprite);
    return 1;
}

static s32 BtlEnmShot_Focus_Render(BtlEnmShotFocus* self) {
    s16 x, y;

    BtlStage_WorldToScreen(BtlEnmMgr_IsSubScreen(&self->sprite) ? 1 : 0, &x, &y, self->source.core.position.x,
                           self->source.core.position.y, self->source.core.position.z);
    BtlSprite_SetPosition(&self->sprite, x, y);
    BtlSprite_SetSortKey(&self->sprite, 0x7FFFFFFF - self->source.core.position.y);
    BtlSprite_Render(&self->sprite);
    return 1;
}

static s32 BtlEnmShot_Focus_Release(BtlEnmShotFocus* self) {
    BtlSprite_Release(&self->sprite);
    return 1;
}

static s32 BtlEnmShot_Focus_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlEnmShotFocus* self = task->data;

    switch (stage) {
        case 0:
            return BtlEnmShot_Focus_Init(self, args);
        case 1:
            return BtlEnmShot_Focus_Update(self);
        case 2:
            return BtlEnmShot_Focus_Render(self);
        case 3:
            return BtlEnmShot_Focus_Release(self);
        default:
            return 1;
    }
}

static char             BtlEnmShot_Focus_TaskName[24] = "Tsk_BtlEnmShot_Focus";
static const TaskHandle Tsk_BtlEnmShot_Focus = {BtlEnmShot_Focus_TaskName, BtlEnmShot_Focus_RunTask, sizeof(BtlEnmShotFocus)};
