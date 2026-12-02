#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include <nitro/math.h>
#include <nitro/mi/cpumem.h>

typedef struct BtlPsySnowArgs {
    s32   kind;
    Vec2p position;
    s32   angle;
    s32   speed;
} BtlPsySnowArgs; // Size: 0x14

typedef struct BtlPsySnow {
    /* 0x00 */ s32            kind;
    /* 0x04 */ BattleSprite   sprite;
    /* 0x64 */ OamAffineParam affine;
    /* 0x74 */ Vec2p          position;
    /* 0x7C */ s32            angle;
    /* 0x80 */ s32            rotation;
    /* 0x84 */ s32            speed;
    /* 0x88 */ s32            acceleration;
    /* 0x8C */ s32            ticks;
} BtlPsySnow; // Size: 0x90

static const TaskHandle SubTsk_BtlPsy_Snow;

s32 SubTsk_BtlPsy_Snow_CreateTask(s32 kind, s32 x, s32 y, s32 angle, s32 speed) {
    BtlPsySnowArgs args;

    MI_CpuSet(&args, 0, sizeof(args));
    args.kind       = kind;
    args.position.x = x * 4096;
    args.position.y = y * 4096;
    args.angle      = angle;
    args.speed      = speed;
    return BtlPsyUtil_CreateTask(&SubTsk_BtlPsy_Snow, &args);
}

static s32 SubTsk_BtlPsy_Snow_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlPsySnowArgs* arg = args;
    BtlPsySnow*     self;

    switch (stage) {
        default:
        case 0:
            self = task->data;
            MI_CpuSet(self, 0, sizeof(*self));
            self->kind         = arg->kind;
            self->position.x   = arg->position.x;
            self->position.y   = arg->position.y;
            self->angle        = arg->angle;
            self->speed        = arg->speed;
            self->acceleration = 287;
            self->ticks        = 0;
            self->rotation     = 0;
            BtlPsyAnim_Load(&self->sprite, 2, 1, self->kind + 252, 0);
            return 1;
        case 1:
            self = task->data;
            if (self->ticks++ >= 30) {
                return 0;
            }
            self->position.x += FX_Mul(self->speed, COS2(FX_SinCosTable_, self->angle));
            self->position.y += FX_Mul(self->speed, SIN2(FX_SinCosTable_, self->angle));
            self->speed += self->acceleration;
            if (self->angle != 0x4000) {
                if ((u32)self->angle < 0x4000) {
                    self->angle += 800;
                    if ((u32)self->angle > 0x4000) {
                        self->angle = 0x4000;
                    }
                } else {
                    self->angle -= 800;
                    if ((u32)self->angle < 0x4000) {
                        self->angle = 0x4000;
                    }
                }
            }
            BtlSprite_Update(&self->sprite);
            return 1;
        case 2:
            self = task->data;
            BtlSprite_SetPosition(&self->sprite, (s16)(self->position.x >> 12), (s16)(self->position.y >> 12));
            BtlSprite_SetSortKey(&self->sprite, 0x385000);
            self->affine.rotation             = self->rotation;
            self->affine.scaleX               = (self->sprite.flags & BTL_SPRITE_FLAG_FLIPPED) ? -0x1000 : 0x1000;
            self->affine.scaleY               = 0x1000;
            self->affine.unk_0C               = 0;
            self->affine.unk_0E               = 0;
            self->sprite.affine               = &self->affine;
            self->sprite.sprite.unk_0A.unk_00 = 1;
            BtlSprite_Render(&self->sprite);
            return 1;
        case 3:
            self = task->data;
            BtlSprite_Release(&self->sprite);
            return 1;
    }
}

static char             SubTsk_BtlPsy_Snow_TaskName[20];
static const TaskHandle SubTsk_BtlPsy_Snow = {SubTsk_BtlPsy_Snow_TaskName, SubTsk_BtlPsy_Snow_RunTask, sizeof(BtlPsySnow)};
static char             SubTsk_BtlPsy_Snow_TaskName[20] = "SubTsk_BtlPsy_Snow";
