#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include <nitro/math.h>
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyBombArgs {
    /* 0x00 */ BattlePsychAttack* streak;
    /* 0x04 */ s32                kind;
    /* 0x08 */ Vec                position;
    /* 0x14 */ s32                angle;
    /* 0x18 */ s32                speed;
} BtlPsyBombArgs; // Size: 0x1C

typedef struct BtlPsyBomb {
    /* 0x00 */ BtlPsyBombArgs args;
    /* 0x1C */ BattleSprite   sprite;
} BtlPsyBomb; // Size: 0x7C

typedef struct BtlBombKind {
    s32 attackId;
    s32 animation;
    s32 burstAnimation;
} BtlBombKind;

static const BtlBombKind SubTsk_BtlPsy_Bomb_Kinds[1] = {
    {399, 157, 158}
};

static const TaskHandle SubTsk_BtlPsy_Bomb;

void SubTsk_BtlPsy_Bomb_CreateTask(BattlePsychAttack* streak, s32 kind, s32 x, s32 y, s32 z, s32 angle, s32 speed) {
    BtlPsyBombArgs args;

    args.streak     = streak;
    args.kind       = kind;
    args.position.x = x;
    args.position.y = y;
    args.position.z = z;
    args.angle      = angle;
    args.speed      = speed;
    BtlPsyUtil_CreateTask(&SubTsk_BtlPsy_Bomb, &args);
}

static s32 SubTsk_BtlPsy_Bomb_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlPsyBombArgs* arg = args;
    BtlPsyBomb*     self;

    switch (stage) {
        default:
        case 0:
            self = task->data;
            MI_CpuSet(self, 0, sizeof(*self));
            self->args.streak     = arg->streak;
            self->args.kind       = arg->kind;
            self->args.position.x = arg->position.x;
            self->args.position.y = arg->position.y;
            self->args.position.z = arg->position.z;
            self->args.angle      = arg->angle;
            self->args.speed      = arg->speed;
            BtlPsyAnim_Load(&self->sprite, 2, 1, SubTsk_BtlPsy_Bomb_Kinds[self->args.kind].animation, 0);
            return 1;
        case 1: {
            BtlPsyBomb* self = task->data;
            s32         x    = BtlStage_ToScreenX(0, self->args.position.x);
            s32         y    = BtlStage_ToScreenY(0, self->args.position.y, self->args.position.z);
            if (BtlPsyUtil_IsOnScreen(x, y, 32) == FALSE) {
                return 0;
            }
            if (BtlPsyUtil_AttackAtScreen(self->args.streak, (u16)SubTsk_BtlPsy_Bomb_Kinds[self->args.kind].attackId, x, y, 0,
                                          0) == 1)
            {
                BattlePsychAnimArgs effect;
                CmnTsk_BtlPsy_Anm_Init(&effect, self->args.position.x, self->args.position.y, self->args.position.z, 2,
                                       SubTsk_BtlPsy_Bomb_Kinds[self->args.kind].burstAnimation);
                CmnTsk_BtlPsy_Anm_CreateTask(&effect);
                BtlSe_PlayAtMainX(86, self->args.position.x);
                return 0;
            }
            self->args.position.x += FX_Mul(self->args.speed, COS2(FX_SinCosTable_, self->args.angle));
            self->args.position.y += FX_Mul(self->args.speed, SIN2(FX_SinCosTable_, self->args.angle));
            BtlSprite_Update(&self->sprite);
            return 1;
        }
        case 2: {
            BtlPsyBomb* self = task->data;
            s32         x    = BtlStage_ToScreenX(0, self->args.position.x);
            s32         y    = BtlStage_ToScreenY(0, self->args.position.y, self->args.position.z);
            BtlSprite_SetPosition(&self->sprite, x, y);
            BtlSprite_SetSortKey(&self->sprite, 0x38E000);
            BtlSprite_Render(&self->sprite);
            return 1;
        }
        case 3:
            self = task->data;
            BtlSprite_Release(&self->sprite);
            return 1;
    }
}

static char             SubTsk_BtlPsy_Bomb_TaskName[20] = "SubTsk_BtlPsy_Bomb";
static const TaskHandle SubTsk_BtlPsy_Bomb              = {SubTsk_BtlPsy_Bomb_TaskName, SubTsk_BtlPsy_Bomb_RunTask, 124};
