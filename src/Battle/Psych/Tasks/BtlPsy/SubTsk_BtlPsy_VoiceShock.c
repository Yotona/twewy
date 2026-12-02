#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyVoiceShockArgs {
    BattlePsych* effect;
    s32          x;
    s32          y;
} BtlPsyVoiceShockArgs; // Size: 0xC

typedef struct BtlPsyVoiceShock {
    /* 0x00 */ BattlePsych* effect;
    /* 0x04 */ Vec          position;
    /* 0x10 */ s32          scale;
    /* 0x14 */ BattleSprite sprite;
} BtlPsyVoiceShock; // Size: 0x74

static const TaskHandle SubTsk_BtlPsy_VoiceShock;

s32 SubTsk_BtlPsy_VoiceShock_CreateTask(BattlePsych* effect, s32 x, s32 y) {
    BtlPsyVoiceShockArgs args;

    args.effect = effect;
    args.x      = x;
    args.y      = y;
    return BtlPsyUtil_CreateTask(&SubTsk_BtlPsy_VoiceShock, &args);
}

static s32 SubTsk_BtlPsy_VoiceShock_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlPsyVoiceShockArgs* arg = args;
    BtlPsyVoiceShock*     self;

    switch (stage) {
        default:
        case 0:
            self = task->data;
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect     = arg->effect;
            self->position.x = arg->x;
            self->position.y = arg->y;
            self->position.z = 0;
            self->scale      = 0;
            BtlPsyAnim_Load(&self->sprite, 2, 1, self->effect->index + 229, 0);
            return 1;
        case 1: {
            BtlPsyVoiceShock* shock = task->data;
            BattleEnemyActor* unit;
            s32               y;
            s32               x = BtlStage_ToScreenX(0, shock->position.x);
            y                   = BtlStage_ToScreenY(0, shock->position.y, shock->position.z);
            shock->scale += 1229;
            if (shock->scale >= 0xA000) {
                return 0;
            }
            unit = BtlList_GetHead(&gBattle->enemiesMain);
            while (unit) {
                s32 distance =
                    BtlPsyUtil_GetDistancePx(x, y, unit->actor.screenX, unit->actor.screenY - unit->actor.centerHeight);
                s32 radius = FX_Mul(shock->scale, 0x10000);
                if (radius + (unit->actor.radius / 2) * 0x1000 >= distance) {
                    BtlPsyUtil_AttackUnit(&shock->effect->streak, (u16)(shock->effect->index + 369), unit, shock->position.x,
                                          0, 0);
                }
                unit = BtlList_GetNext(&unit->node);
            }
            BtlSprite_Update(&shock->sprite);
            return 1;
        }
        case 2: {
            self  = task->data;
            s32 x = BtlStage_ToScreenX(0, self->position.x);
            s32 y = BtlStage_ToScreenY(0, self->position.y, self->position.z);
            BtlSprite_SetAffineTransform(&self->sprite, 0, self->scale, self->scale, 1);
            BtlSprite_SetPosition(&self->sprite, x, y);
            BtlSprite_SetSortKey(&self->sprite, 0x384000);
            BtlSprite_Render(&self->sprite);
            return 1;
        }
        case 3:
            self = task->data;
            BtlSprite_Release(&self->sprite);
            return 1;
    }
}

static char             SubTsk_BtlPsy_VoiceShock_TaskName[28];
static const TaskHandle SubTsk_BtlPsy_VoiceShock = {SubTsk_BtlPsy_VoiceShock_TaskName, SubTsk_BtlPsy_VoiceShock_RunTask,
                                                    sizeof(BtlPsyVoiceShock)};
static char             SubTsk_BtlPsy_VoiceShock_TaskName[28] = "SubTsk_BtlPsy_VoiceShock";
