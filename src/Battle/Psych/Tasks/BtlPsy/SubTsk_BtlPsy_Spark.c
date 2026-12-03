#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include <nitro/math.h>
#include <nitro/mi/cpumem.h>

typedef struct BtlPsySparkArgs {
    /* 0x00 */ BattlePsychAttack* streak;
    /* 0x04 */ s32                animation;
    /* 0x08 */ Vec2p              position;
    /* 0x10 */ s32                angle;
    /* 0x14 */ s32                scale;
    /* 0x18 */ s32                speed;
    /* 0x1C */ s32                acceleration;
    /* 0x20 */ u32                lifetime;
    /* 0x24 */ s32                range;
} BtlPsySparkArgs; // Size: 0x28

typedef struct BtlPsySpark {
    /* 0x00 */ BattlePsychAttack* streak;
    /* 0x04 */ BattleSprite       sprite;
    /* 0x64 */ OamAffineParam     affine;
    /* 0x74 */ Vec2p              position;
    /* 0x7C */ s32                angle;
    /* 0x80 */ s32                scale;
    /* 0x84 */ s32                speed;
    /* 0x88 */ s32                acceleration;
    /* 0x8C */ u32                ticks; // retail tests this counter without incrementing it in this task
    /* 0x90 */ s32                traveled;
    /* 0x94 */ u32                lifetime;
    /* 0x98 */ s32                range;
    /* 0x9C */ u32                trailIds[3];
} BtlPsySpark; // Size: 0xA8

static const TaskHandle SubTsk_BtlPsy_Spark;

// Nonmatching: fixed-point product register allocation and argument-store scheduling differ.
s32 SubTsk_BtlPsy_Spark_CreateTask(BattlePsychAttack* streak, s32 x, s32 y, s32 angle, s32 speed, s32 scale) {
    BtlPsySparkArgs args;

    MI_CpuSet(&args, 0, sizeof(args));
    args.streak       = streak;
    args.angle        = angle;
    args.scale        = scale;
    args.speed        = speed;
    args.animation    = 112;
    args.position.x   = FX_Mul(0x20000, COS2(FX_SinCosTable_, angle)) + (s32)((u32)x << 12);
    args.position.y   = FX_Mul(0x20000, SIN2(FX_SinCosTable_, angle)) + (s32)((u32)y << 12);
    args.acceleration = 819;
    args.range        = 0x80000;
    return BtlPsyUtil_CreateTask(&SubTsk_BtlPsy_Spark, &args);
}

static s32 SubTsk_BtlPsy_Spark_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlPsySparkArgs* arg = args;
    BtlPsySpark*     self;

    switch (stage) {
        default:
        case 0:
            self = task->data;
            MI_CpuSet(self, 0, sizeof(*self));
            self->streak       = arg->streak;
            self->position.x   = arg->position.x;
            self->position.y   = arg->position.y;
            self->angle        = arg->angle;
            self->scale        = arg->scale;
            self->speed        = arg->speed;
            self->acceleration = arg->acceleration;
            self->lifetime     = arg->lifetime;
            self->range        = arg->range;
            self->ticks        = 0;
            self->traveled     = 0;
            BtlPsyAnim_Load(&self->sprite, 2, 1, arg->animation, 0);
            for (s32 i = 0; i < 3; i++) {
                self->trailIds[i] = CmnTsk_BtlPsy_EffBrilliant_CreateTask(self->position.x >> 12, self->position.y >> 12, 2,
                                                                          i + 113, 16, 0, -1);
            }
            return 1;
        case 1: {
            BtlPsySpark* self = task->data;
            self->position.x += FX_Mul(self->speed, COS2(FX_SinCosTable_, self->angle));
            self->position.y += FX_Mul(self->speed, SIN2(FX_SinCosTable_, self->angle));
            self->traveled += self->speed;
            self->speed += self->acceleration;
            BtlSprite_Update(&self->sprite);
            if (BtlPsyUtil_AttackAtScreen(self->streak, 348, (s16)(self->position.x >> 12), (s16)(self->position.y >> 12), 0,
                                          0) == 1)
            {
                return 0;
            }
            if (BtlPsyUtil_IsOnScreen(self->position.x >> 12, self->position.y >> 12, 32) == FALSE) {
                return 0;
            }
            if (self->range > 0 && self->traveled >= self->range) {
                return 0;
            }
            if (self->lifetime && self->ticks >= self->lifetime) {
                return 0;
            }
            for (s32 i = 0; i < 3; i++) {
                CmnTsk_BtlPsy_EffBrilliant_IsTaskValid(&self->trailIds[i]);
                s32 x = self->position.x - FX_Mul(self->speed, COS2(FX_SinCosTable_, self->angle));
                s32 y = self->position.y - FX_Mul(self->speed, SIN2(FX_SinCosTable_, self->angle));
                CmnTsk_BtlPsy_EffBrilliant_SetPosition(self->trailIds[i], x >> 12, y >> 12);
            }
            return 1;
        }
        case 2: {
            self = task->data;
            BtlSprite_SetPosition(&self->sprite, (s16)(self->position.x >> 12), (s16)(self->position.y >> 12));
            BtlSprite_SetSortKey(&self->sprite, 0x385000);
            s32 scale                         = self->scale;
            self->affine.rotation             = self->angle;
            self->affine.scaleX               = (self->sprite.flags & BTL_SPRITE_FLAG_FLIPPED) ? -scale : scale;
            self->affine.scaleY               = scale;
            self->affine.unk_0C               = 0;
            self->affine.unk_0E               = 0;
            self->sprite.affine               = &self->affine;
            self->sprite.sprite.unk_0A.unk_00 = 1;
            BtlSprite_Render(&self->sprite);
            return 1;
        }
        case 3: {
            BtlPsySpark* self = task->data;
            BtlSprite_Release(&self->sprite);
            for (s32 i = 0; i < 3; i++) {
                CmnTsk_BtlPsy_EffBrilliant_DeleteTask(self->trailIds[i]);
            }
            return 1;
        }
    }
}

static const TaskHandle SubTsk_BtlPsy_Spark = {"SubTsk_BtlPsy_Spark", SubTsk_BtlPsy_Spark_RunTask, sizeof(BtlPsySpark)};
