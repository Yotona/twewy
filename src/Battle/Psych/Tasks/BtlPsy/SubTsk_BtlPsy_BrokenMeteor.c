#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyBrokenMeteorArgs {
    /* 0x00 */ BattlePsych* effect;
    /* 0x04 */ Vec          position;
    /* 0x10 */ Vec          velocity;
    /* 0x1C */ s32          animation;
    /* 0x20 */ s32          trail;
} BtlPsyBrokenMeteorArgs; // Size: 0x24

typedef struct BtlPsyBrokenMeteor {
    /* 0x00 */ BattlePsych* effect;
    /* 0x04 */ BattleSprite sprite;
    /* 0x64 */ s32          loopAnimation;
    /* 0x68 */ Vec          position;
    /* 0x74 */ s32          baseZ;
    /* 0x78 */ Vec          velocity;
    /* 0x84 */ BattleSprite icon;
    /* 0xE4 */ s32          trail;
} BtlPsyBrokenMeteor; // Size: 0xE8

static const TaskHandle SubTsk_BtlPsy_BrokenMeteor;

s32 SubTsk_BtlPsy_BrokenMeteor_CreateTask(BattlePsych* effect, s32 x, s32 y, s32 z, s32 vx, s32 vy, s32 vz, s32 animation,
                                          s32 trail) {
    BtlPsyBrokenMeteorArgs args;

    args.effect     = effect;
    args.position.x = x;
    args.position.y = y;
    args.position.z = z;
    args.velocity.x = vx;
    args.velocity.y = vy;
    args.velocity.z = vz;
    args.animation  = animation;
    args.trail      = trail;
    return BtlPsyUtil_CreateTask(&SubTsk_BtlPsy_BrokenMeteor, &args);
}

static s32 SubTsk_BtlPsy_BrokenMeteor_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlPsyBrokenMeteorArgs* arg = args;
    BtlPsyBrokenMeteor*     self;

    switch (stage) {
        default:
        case 0:
            self = task->data;
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect     = arg->effect;
            self->position.x = arg->position.x;
            self->position.y = arg->position.y;
            self->position.z = self->baseZ = arg->position.z;
            self->velocity.x               = arg->velocity.x;
            self->velocity.y               = arg->velocity.y;
            self->velocity.z               = arg->velocity.z;
            self->trail                    = arg->trail;
            BtlPsyAnim_Load(&self->sprite, 2, 1, arg->animation, 1);
            self->loopAnimation = arg->animation - 1;
            BtlHit_LoadSpark(0, &self->icon, 2);
            return 1;
        case 1:
            self = task->data;
            self->position.x += self->velocity.x;
            self->position.y += self->velocity.y;
            self->position.z += self->velocity.z;
            if (self->position.z >= self->baseZ) {
                return 0;
            }
            if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                BtlPsyAnim_SetAnim(&self->sprite, self->loopAnimation, 0);
            }
            if (self->trail) {
                BtlPsyUtil_AttackAt(&self->effect->streak, 335, self->position.x, self->position.y, self->position.z, 0, 0);
            }
            self->velocity.z += 819;
            BtlSprite_Update(&self->sprite);
            BtlSprite_Update(&self->icon);
            return 1;
        case 2: {
            self  = task->data;
            s32 y = BtlStage_ToScreenY(0, self->position.y, self->position.z);
            s32 x = BtlStage_ToScreenX(0, self->position.x);
            BtlSprite_SetPosition(&self->sprite, x, y);
            BtlSprite_SetSortKey(&self->sprite, self->position.y + 0x1F4000);
            BtlSprite_Render(&self->sprite);
            BtlHit_DrawSpark(&self->icon, self->position.x, self->position.y);
            return 1;
        }
        case 3:
            self = task->data;
            BtlSprite_Release(&self->sprite);
            BtlSprite_Release(&self->icon);
            return 1;
    }
}

static char             SubTsk_BtlPsy_BrokenMeteor_TaskName[28] = "SubTsk_BtlPsy_BrokenMeteor";
static const TaskHandle SubTsk_BtlPsy_BrokenMeteor = {SubTsk_BtlPsy_BrokenMeteor_TaskName, SubTsk_BtlPsy_BrokenMeteor_RunTask,
                                                      sizeof(BtlPsyBrokenMeteor)};
