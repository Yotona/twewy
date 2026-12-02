#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyObsBomb {
    /* 0x00 */ s32                 phase;
    /* 0x04 */ BattlePsychUnitArgs args;
    /* 0x0C */ BattleSprite        sprite;
    /* 0x6C */ s32                 timer;
} BtlPsyObsBomb; // Size: 0x70

static const TaskHandle SubTsk_BtlPsy_ObsBomb;
static s32              SubTsk_BtlPsy_ObsBomb_Explode(BtlPsyObsBomb* self);

void SubTsk_BtlPsy_ObsBomb_CreateTask(BattlePsych* effect, BattleEnemyActor* unit) {
    BattlePsychUnitArgs args;

    args.effect = effect;
    args.unit   = unit;
    BtlPsyUtil_CreateTask(&SubTsk_BtlPsy_ObsBomb, &args);
}

static s32 SubTsk_BtlPsy_ObsBomb_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsychUnitArgs* arg = args;
    BtlPsyObsBomb*       self;

    switch (stage) {
        default:
        case 0:
            self = task->data;
            MI_CpuSet(self, 0, sizeof(*self));
            self->args.effect = arg->effect;
            self->args.unit   = arg->unit;
            self->phase       = 0;
            BtlPsyAnim_Load(&self->sprite, 2, 1, 159, 1);
            return 1;
        case 1: {
            BtlPsyObsBomb* self = task->data;
            switch (self->phase) {
                case 0:
                    if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                        self->phase = 1;
                        self->timer = 0;
                        BtlPsyAnim_SetAnim(&self->sprite, 160, 1);
                        BtlSe_PlayAtMainX(67, self->args.unit->actor.position.x);
                    }
                    break;
                case 1:
                    s32 limit = self->args.effect->params[0];
                    self->timer++;
                    if (self->timer == limit) {
                        return 0;
                    }
                    if ((self->args.unit->actor.flags & ACTOR_FLAG_INTANGIBLE) ||
                        (self->args.unit->actor.flags & ACTOR_FLAG_DEFEATED))
                    {
                        return 0;
                    }
                    if (SubTsk_BtlPsy_ObsBomb_Explode(self)) {
                        BattlePsychAnimArgs effect;
                        CmnTsk_BtlPsy_Anm_Init(&effect, self->args.unit->actor.position.x, self->args.unit->actor.position.y,
                                               self->args.unit->actor.position.z, 2, 161);
                        CmnTsk_BtlPsy_Anm_SetSortKey(&effect, 0);
                        CmnTsk_BtlPsy_Anm_CreateTask(&effect);
                        BtlPsyUtil_Throw(self->args.unit, 0, 10, &self->args.effect->streak.args, RNG_Next(0xFFFF), 0x7000,
                                         -0x2000);
                        BtlSe_PlayAtMainX(68, self->args.unit->actor.position.x);
                        return 0;
                    }
                    if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                        BtlSe_PlayAtMainX(67, self->args.unit->actor.position.x);
                        BtlSprite_Restart(&self->sprite);
                    }
                    break;
            }
            BtlSprite_Update(&self->sprite);
            return 1;
        }
        case 2: {
            BtlPsyObsBomb*    self = task->data;
            BattleEnemyActor* unit = self->args.unit;
            BtlSprite_SetPosition(&self->sprite, unit->actor.screenX, (s16)(unit->actor.screenY - unit->actor.centerHeight));
            BtlSprite_SetSortKey(&self->sprite, unit->actor.position.y + 0x1F4000);
            BtlSprite_Render(&self->sprite);
            return 1;
        }
        case 3:
            self = task->data;
            BtlSprite_Release(&self->sprite);
            return 1;
    }
}

/// Adjusts the contact attack's dimensions to the selected object's dimensions.
static s32 SubTsk_BtlPsy_ObsBomb_Explode(BtlPsyObsBomb* self) {
    BattleAttackInfo info  = *BtlHit_GetAttackInfo(400);
    s16              depth = self->args.unit->actor.height;
    s16              width = self->args.unit->actor.radius;

    info.halfWidth  = width;
    info.halfHeight = width / 2;
    info.halfDepth  = depth;
    return BtlHit_AttackAt(&info, &self->args.effect->streak.args, self->args.unit->actor.position.x,
                           self->args.unit->actor.position.y, self->args.unit->actor.position.z) == BTL_HIT_RESULT_LANDED;
}

static char             SubTsk_BtlPsy_ObsBomb_TaskName[24] = "SubTsk_BtlPsy_ObsBomb";
static const TaskHandle SubTsk_BtlPsy_ObsBomb              = {SubTsk_BtlPsy_ObsBomb_TaskName, SubTsk_BtlPsy_ObsBomb_RunTask,
                                                              sizeof(BtlPsyObsBomb)};
