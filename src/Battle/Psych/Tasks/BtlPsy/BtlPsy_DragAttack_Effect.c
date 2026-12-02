#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlPlayerUtil.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyDragAttack {
    /* 0x00 */ BattlePsych* effect;
    /* 0x04 */ s32          phase;
    /* 0x08 */ BattleSprite sprite;
    /* 0x68 */ s32          angle;
    /* 0x6C */ s32          opacity;
    /* 0x70 */ s32          opacityStep;
    /* 0x74 */ s32          attackId;
} BtlPsyDragAttack; // Size: 0x78

static const TaskHandle Tsk_BtlPsy_DragAttack_Effect;

// Nonmatching: the argument goes through a different stack slot.
s32 BtlPsy_DragAttack_Effect_CreateTask(BattlePsych* effect) {
    BattlePsych* arg = effect;

    return BtlPsyUtil_CreateTask(&Tsk_BtlPsy_DragAttack_Effect, &arg);
}

void BtlPsy_DragAttack_Effect_Finish(s32 taskId) {
    BtlPsyDragAttack* self = BtlPsyUtil_GetTaskData(taskId);

    if (self) {
        self->phase = 2;
    }
}

void BtlPsy_DragAttack_Effect_SetAngle(s32 taskId, u16 angle) {
    BtlPsyDragAttack* self = BtlPsyUtil_GetTaskData(taskId);

    if (self) {
        self->angle = angle;
    }
}

static s32 BtlPsy_DragAttack_Effect_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsych**     arg = args;
    BtlPsyDragAttack* self;

    switch (stage) {
        default:
        case 0: {
            self                = task->data;
            BattleActor* player = gBattle->player;
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect      = *arg;
            self->phase       = 0;
            self->opacity     = 0xF000;
            self->opacityStep = 0x3000;
            self->angle       = 0;
            s32 animation;
            switch (self->effect->state) {
                case 28:
                    animation      = self->effect->index + 166;
                    self->attackId = 331;
                    break;
                case 29:
                    animation      = self->effect->index + 168;
                    self->attackId = 332;
                    break;
                default:
                    return 0;
            }
            BtlPsyAnim_Load(&self->sprite, 2, 1, animation, 0);
            BtlSe_PlayAtMainX(100, player->position.x);
            BtlPlayerUtil_PlayAttackVoice(0);
            return 1;
        }
        case 1: {
            BtlPsyDragAttack* self = task->data;
            BattleEnemyActor* unit;
            BattleActor*      player = gBattle->player;
            BtlSprite_Update(&self->sprite);
            switch (self->phase) {
                case 0:
                    self->opacity += self->opacityStep;
                    if (self->opacity > 0x1F000) {
                        self->opacity = 0x1F000;
                        self->phase   = 1;
                    }
                    break;
                case 1:
                    switch (self->effect->state) {
                        case 28:
                            if (BtlPsyUtil_AttackAt(&self->effect->streak, (u16)self->attackId, player->position.x,
                                                    player->position.y, player->position.z, 0, 0) == 1)
                            {
                                BtlSe_PlayAtMainX(101, player->position.x);
                            }
                            break;
                        case 29: {
                            unit = BtlList_GetHead(&gBattle->enemiesMain);
                            while (unit) {
                                s32 dz = player->position.z - unit->actor.position.z;
                                if (dz < 0) {
                                    dz = -dz;
                                }
                                if (dz <= 0x3C000 && BtlPsyUtil_GetDistance(player->position.x, player->position.y,
                                                                            unit->actor.position.x, unit->actor.position.y) <=
                                                         (unit->actor.radius / 2) * 4096 + 0x18000)
                                {
                                    if (BtlPsyUtil_AttackUnit(&self->effect->streak, (u16)self->attackId, unit,
                                                              player->position.x, 0, 0) == 1)
                                    {
                                        s32 angle = BtlPsyUtil_GetAngle(player->position.x, player->position.y,
                                                                        unit->actor.position.x, unit->actor.position.y);
                                        BtlPsyUtil_Throw(unit, 1, self->attackId, &self->effect->streak.args, angle,
                                                         self->effect->params[0], self->effect->params[1]);
                                    }
                                }
                                unit = BtlList_GetNext(&unit->node);
                            }
                            break;
                        }
                    }
                    break;
                case 2:
                    self->opacity -= self->opacityStep;
                    if (self->opacity < 0) {
                        self->opacity = 0;
                        return 0;
                    }
                    break;
            }
            return 1;
        }
        case 2: {
            self                = task->data;
            BattleActor* player = gBattle->player;
            BtlSprite_SetPosition(&self->sprite, player->screenX, (s16)(player->screenY - 24));
            BtlSprite_SetAffineTransform(&self->sprite, self->angle, 0x1000, 0x1000, 1);
            if (self->opacity >= 0x1000) {
                BtlSprite_RenderTranslucent(&self->sprite, self->opacity >> 12);
            }
            return 1;
        }
        case 3:
            self = task->data;
            BtlSprite_Release(&self->sprite);
            return 1;
    }
}

static char             BtlPsy_DragAttack_Effect_TaskName[32] = "Tsk_BtlPsy_DragAttack_Effect";
static const TaskHandle Tsk_BtlPsy_DragAttack_Effect = {BtlPsy_DragAttack_Effect_TaskName, BtlPsy_DragAttack_Effect_RunTask,
                                                        sizeof(BtlPsyDragAttack)};
