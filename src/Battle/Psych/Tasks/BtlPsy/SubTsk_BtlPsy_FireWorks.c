#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyFireWorks {
    /* 0x00 */ s32                     phase;
    /* 0x04 */ BattlePsychPositionArgs args;
    /* 0x14 */ BattleSprite            sprite;
    /* 0x74 */ s32                     timer;
    /* 0x78 */ s32                     particleTimer;
} BtlPsyFireWorks; // Size: 0x7C

static const TaskHandle SubTsk_BtlPsy_FireWorks;

void SubTsk_BtlPsy_FireWorks_CreateTask(BattlePsych* effect, s32 x, s32 y, s32 z) {
    BattlePsychPositionArgs args;

    args.effect     = effect;
    args.position.x = x;
    args.position.y = y;
    args.position.z = z;
    BtlPsyUtil_CreateTask(&SubTsk_BtlPsy_FireWorks, &args);
}

static s32 SubTsk_BtlPsy_FireWorks_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsychPositionArgs* arg = args;
    BtlPsyFireWorks*         self;

    switch (stage) {
        default:
        case 0:
            self = task->data;
            MI_CpuSet(self, 0, sizeof(*self));
            self->args.effect     = arg->effect;
            self->args.position.x = arg->position.x;
            self->args.position.y = arg->position.y;
            self->args.position.z = arg->position.z;
            self->particleTimer   = 0;
            self->phase           = 0;
            self->timer           = self->args.effect->params[0];
            BtlPsyAnim_Load(&self->sprite, 2, 1, 153, 1);
            return 1;
        case 1: {
            BtlPsyFireWorks*    self = task->data;
            BattlePsychAnimArgs burst, particle;
            switch (self->phase) {
                case 0:
                    if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                        BtlSprite_Restart(&self->sprite);
                        BtlSe_PlayAtMainX(84, self->args.position.x);
                    }
                    if (--self->timer == 0) {
                        self->phase = 1;
                        self->timer = self->args.effect->params[1];
                        BtlPsyAnim_SetAnim(&self->sprite, 154, 1);
                    }
                    if (self->particleTimer == 0) {
                        self->particleTimer = 5;
                        CmnTsk_BtlPsy_Anm_Init(&particle, self->args.position.x, self->args.position.y, self->args.position.z,
                                               2, 156);
                        CmnTsk_BtlPsy_Anm_SetSortKey(&particle, 0);
                        CmnTsk_BtlPsy_Anm_SetOpacity(&particle, 30);
                        CmnTsk_BtlPsy_Anm_SetAffine(&particle, RNG_Next(16) << 12, 0x1000, 0x1000);
                        CmnTsk_BtlPsy_Anm_CreateTask(&particle);
                    }
                    self->particleTimer--;
                    break;
                case 1:
                    if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                        BtlSprite_Restart(&self->sprite);
                        BtlSe_PlayAtMainX(84, self->args.position.x);
                    }
                    if (--self->timer == 0) {
                        s32 i, angle;
                        BtlSe_PlayAtMainX(85, self->args.position.x);
                        self->phase = 2;
                        BtlPsyAnim_SetAnim(&self->sprite, 155, 1);
                        CmnTsk_BtlPsy_Anm_Init(&burst, self->args.position.x, self->args.position.y, self->args.position.z, 2,
                                               162);
                        CmnTsk_BtlPsy_Anm_SetSortKey(&burst, 0);
                        CmnTsk_BtlPsy_Anm_CreateTask(&burst);
                        for (i = 0, angle = 0; i < 32; i++, angle += 2048) {
                            s32 speed = (RNG_Next(5) + 5) << 12;
                            SubTsk_BtlPsy_Bomb_CreateTask(&self->args.effect->streak, 0, self->args.position.x,
                                                          self->args.position.y, self->args.position.z, angle, speed);
                        }
                    }
                    break;
                case 2:
                    if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                        return 0;
                    }
                    break;
            }
            BtlSprite_Update(&self->sprite);
            return 1;
        }
        case 2: {
            BtlPsyFireWorks* self = task->data;
            s32              x    = BtlStage_ToScreenX(0, self->args.position.x);
            s32              y    = BtlStage_ToScreenY(0, self->args.position.y, self->args.position.z);
            BtlSprite_SetPosition(&self->sprite, x, y);
            BtlSprite_SetSortKey(&self->sprite, 0x386000);
            BtlSprite_Render(&self->sprite);
            return 1;
        }
        case 3:
            self = task->data;
            BtlSprite_Release(&self->sprite);
            return 1;
    }
}

static const TaskHandle SubTsk_BtlPsy_FireWorks = {"SubTsk_BtlPsy_FireWorks", SubTsk_BtlPsy_FireWorks_RunTask,
                                                   sizeof(BtlPsyFireWorks)};
