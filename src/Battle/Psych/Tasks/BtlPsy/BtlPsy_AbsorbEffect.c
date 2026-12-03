#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsy_AbsorbEffect_Args {
    /* 0x00 */ BattlePsychAbsorber* slots;
    /* 0x04 */ s32                  value;
} BtlPsy_AbsorbEffect_Args; // Size: 0x8

typedef struct BtlPsy_AbsorbEffect {
    /* 0x00 */ BattlePsychAbsorber* slots;
    /* 0x04 */ BattleSprite         sprite;
    /* 0x64 */ Vec                  position;
} BtlPsy_AbsorbEffect; // Size: 0x70

static const TaskHandle Tsk_BtlPsy_AbsorbEffect;

void BtlPsy_AbsorbEffect_CreateTask(BattlePsychAbsorber* slots, s32 value) {
    BtlPsy_AbsorbEffect_Args args;

    args.slots = slots;
    args.value = value;
    BtlPsyUtil_CreateTask(&Tsk_BtlPsy_AbsorbEffect, &args);
}

// Nonmatching: temporary vector stack slots and register allocation differ.
s32 BtlPsy_AbsorbEffect_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlPsy_AbsorbEffect* effect;

    switch (stage) {
        default:
        case 0: {
            BtlPsy_AbsorbEffect_Args* arg = args;
            BattleTouch*              touch;
            effect = task->data;
            MI_CpuSet(effect, 0, sizeof(*effect));
            effect->slots      = arg->slots;
            touch              = &gBattle->touchWork;
            effect->position.x = BtlStage_ToWorldX(0, touch->x);
            effect->position.y = BtlStage_ToWorldY(0, touch->y, 0x1000);
            effect->position.z = 0x1000;
            effect->slots->liveSparks++;
            // FX32_CONVERT rolls RNG_Next twice per axis.
            effect->position.x += FX32_CONVERT((RNG_Next(5) - 2) << 3);
            effect->position.y += FX32_CONVERT((RNG_Next(5) - 2) << 3);
            BtlPsyAnim_Load(&effect->sprite, 2, 1, RNG_Next(5) + 176, 0);
            return 1;
        }
        case 1: {
            Vec current;
            Vec target;
            Vec direction;
            s32 distance;
            effect   = task->data;
            current  = (Vec) {effect->position.x, effect->position.y, effect->position.z};
            target   = effect->slots->position;
            distance = Vec_Distance(&current, &target);
            if (distance <= 0x1000) {
                return 0;
            }
            if (effect->slots->onAbsorb == NULL) {
                return 0;
            }
            Vec_Sub(&target, &current, &direction);
            Vec_Normalize(&direction, &direction);
            effect->position.x += FX_Mul(direction.x, 0x5000);
            effect->position.y += FX_Mul(direction.y, 0x5000);
            effect->position.z += FX_Mul(direction.z, 0x5000);
            if (distance < 0x5000) {
                effect->position.x = effect->slots->position.x;
                effect->position.y = effect->slots->position.y;
                effect->position.z = effect->slots->position.z;
            }
            BtlSprite_Update(&effect->sprite);
            return 1;
        }
        case 2: {
            s32 x, y;
            effect = task->data;
            x      = BtlStage_ToScreenX(0, effect->position.x);
            y      = BtlStage_ToScreenY(0, effect->position.y, effect->position.z);
            BtlSprite_SetPosition(&effect->sprite, x, y);
            BtlSprite_SetSortKey(&effect->sprite, effect->position.y + 0x1F4000);
            BtlSprite_Render(&effect->sprite);
            return 1;
        }
        case 3:
            effect = task->data;
            BtlSprite_Release(&effect->sprite);
            if (effect->slots->onAbsorb) {
                effect->slots->onAbsorb(effect->slots->arg);
            }
            effect->slots->liveSparks--;
            return 1;
    }
}

static const TaskHandle Tsk_BtlPsy_AbsorbEffect = {"Tsk_BtlPsy_AbsorbEffect", BtlPsy_AbsorbEffect_RunTask,
                                                   sizeof(BtlPsy_AbsorbEffect)};
