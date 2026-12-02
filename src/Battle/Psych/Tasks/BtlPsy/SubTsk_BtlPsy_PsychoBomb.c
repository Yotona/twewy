#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyPsychoBomb {
    /* 0x00 */ BattlePsychPositionArgs args;
    /* 0x10 */ BattleSprite            sprites[2];
    /* 0xD0 */ s32                     timer;
    /* 0xD4 */ s32                     phase;
} BtlPsyPsychoBomb; // Size: 0xD8

static const TaskHandle SubTsk_BtlPsy_PsychoBomb;

void SubTsk_BtlPsy_PsychoBomb_CreateTask(BattlePsych* effect, s32 x, s32 y, s32 z) {
    BattlePsychPositionArgs args;

    args.effect     = effect;
    args.position.x = x;
    args.position.y = y;
    args.position.z = z;
    BtlPsyUtil_CreateTask(&SubTsk_BtlPsy_PsychoBomb, &args);
}

// Nonmatching: sprite-loop register allocation, sort-key construction and sound-load scheduling differ.
static s32 SubTsk_BtlPsy_PsychoBomb_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsychPositionArgs* arg = args;
    BtlPsyPsychoBomb*        self;

    switch (stage) {
        default:
        case 0:
            self = task->data;
            MI_CpuSet(self, 0, sizeof(*self));
            self->args.effect     = arg->effect;
            self->args.position.x = arg->position.x;
            self->args.position.y = arg->position.y;
            self->args.position.z = arg->position.z;
            self->timer           = self->args.effect->params[0];
            BtlPsyMgr_UseOnce(self->args.effect);
            BtlPsyMgr_StartUseFlash(self->args.effect);
            BtlPsyAnim_Load(&self->sprites[1], 2, 1, 144, 0);
            BtlPsyAnim_Load(&self->sprites[0], 2, 1, 147, 0);
            BtlSe_PlayAtMainX(150, self->args.position.x);
            return 1;
        case 1: {
            BtlPsyPsychoBomb* self   = task->data;
            s32               active = 1;
            if (self->phase < 3) {
                if (--self->timer == 0) {
                    self->phase++;
                    if (self->phase == 3) {
                        BtlSprite_Release(&self->sprites[0]);
                        BtlSprite_Release(&self->sprites[1]);
                        BtlPsyAnim_Load(&self->sprites[1], 2, 1, self->phase + 147, 1);
                        self->timer = 18;
                        BtlSe_PlayAtMainX(173, self->args.position.x);
                    } else {
                        self->timer = self->args.effect->params[0];
                        BtlSprite_Release(&self->sprites[1]);
                        BtlPsyAnim_Load(&self->sprites[1], 2, 1, self->phase + 144, 0);
                        s32 sound = self->phase + 150;
                        if (sound < 1388) {
                            BtlSe_PlayAtMainX(sound, self->args.position.x);
                        }
                    }
                }
            } else {
                s32 remaining = 0;
                if (self->timer > 0 && --self->timer == 0) {
                    BattlePsychAnimArgs effect;
                    CmnTsk_BtlPsy_Anm_Init(&effect, self->args.position.x, self->args.position.y, self->args.position.z, 2,
                                           152);
                    CmnTsk_BtlPsy_Anm_SetSortKey(&effect, 10);
                    CmnTsk_BtlPsy_Anm_CreateTask(&effect);
                }
                for (s32 i = 0; i < 2; i++) {
                    if (Sprite_HasAnimation(&self->sprites[i].sprite)) {
                        if (SpriteMgr_IsAnimationFinished(&self->sprites[i].sprite) == 0) {
                            remaining++;
                        } else {
                            BtlSprite_Release(&self->sprites[i]);
                        }
                    }
                }
                if (remaining == 0) {
                    active = 0;
                }
                s32 y = BtlStage_ToScreenY(0, self->args.position.y, self->args.position.z);
                s32 x = BtlStage_ToScreenX(0, self->args.position.x);
                if (BtlPsyUtil_AttackAtScreen(&self->args.effect->streak, 398, x, y, 0, 0) == 1) {
                    BtlSe_PlayAtMainX(86, self->args.position.x);
                }
            }
            for (s32 i = 0; i < 2; i++) {
                if (Sprite_HasAnimation(&self->sprites[i].sprite)) {
                    BtlSprite_Update(&self->sprites[i]);
                }
            }
            return active;
        }
        case 2: {
            BtlPsyPsychoBomb* self = task->data;
            s32               x    = BtlStage_ToScreenX(0, self->args.position.x);
            s32               y    = BtlStage_ToScreenY(0, self->args.position.y, self->args.position.z);
            for (s32 i = 0; i < 2; i++) {
                if (Sprite_HasAnimation(&self->sprites[i].sprite)) {
                    BtlSprite_SetPosition(&self->sprites[i], x, y);
                    BtlSprite_SetSortKey(&self->sprites[i], 0x384000 + i * 0x1000);
                    BtlSprite_Render(&self->sprites[i]);
                }
            }
            return 1;
        }
        case 3:
            self = task->data;
            for (s32 i = 0; i < 2; i++) {
                if (Sprite_HasAnimation(&self->sprites[i].sprite)) {
                    BtlSprite_Release(&self->sprites[i]);
                }
            }
            return 1;
    }
}

static char             SubTsk_BtlPsy_PsychoBomb_TaskName[28] = "SubTsk_BtlPsy_PsychoBomb";
static const TaskHandle SubTsk_BtlPsy_PsychoBomb = {SubTsk_BtlPsy_PsychoBomb_TaskName, SubTsk_BtlPsy_PsychoBomb_RunTask,
                                                    sizeof(BtlPsyPsychoBomb)};
