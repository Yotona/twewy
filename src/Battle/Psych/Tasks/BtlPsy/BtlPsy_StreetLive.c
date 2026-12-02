#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlPlayerUtil.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Psych/BtlCameraShake.h"
#include "Battle/Psych/BtlMic.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyStreetLiveSpeaker {
    s16 x;
    s16 y;
    s32 kind;
} BtlPsyStreetLiveSpeaker; // Size: 0x8

typedef struct BtlPsyStreetLive {
    /* 0x00 */ s32               phase;
    /* 0x04 */ BattlePsych*      effect;
    /* 0x08 */ s32               speakerPhase;
    /* 0x0C */ s32               quietFrames;
    /* 0x10 */ s32               timer;
    /* 0x14 */ BattleSprite      sprite;
    /* 0x74 */ BattleCameraShake camera;
} BtlPsyStreetLive; // Size: 0x8C

static const TaskHandle              Tsk_BtlPsy_StreetLive;
static const BtlPsyStreetLiveSpeaker BtlPsy_StreetLive_Speakers[5];
static void                          BtlPsy_StreetLive_SpawnVoiceShock(BtlPsyStreetLive* self);

s32 BtlPsy_StreetLive_Start(BattlePsychStart* context, BattlePsych* effect) {
    if (BtlPsyMgr_CountLive(54)) {
        return 0;
    }
    if (BtlMic_IsSoundDetected() == FALSE) {
        return 0;
    }
    BattlePsychArgs* arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_StreetLive.taskName);
    arg->effect          = effect;
    context->handle      = &Tsk_BtlPsy_StreetLive;
    context->arg         = arg;
    context->post        = NULL;
    return 1;
}

static s32 BtlPsy_StreetLive_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsychArgs*  arg = args;
    BtlPsyStreetLive* self;

    switch (stage) {
        default:
        case 0: {
            self                = task->data;
            BattleActor* player = BtlPsyUtil_GetPlayer();
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect = arg->effect;
            self->effect->unk_0A++;
            BtlPsyUtil_SetCasting(1);
            BtlPsyUtil_KeepFacing();
            BtlPsyAnim_Load(&self->sprite, 2, 1, self->effect->index + 220, 0);
            self->speakerPhase = 0;
            for (u32 i = 0; i < 5; i++) {
                const BtlPsyStreetLiveSpeaker* speaker = &BtlPsy_StreetLive_Speakers[i];
                SubTsk_BtlPsy_Speaker_CreateTask(self->effect, player->position.x + speaker->x * 0x1000,
                                                 player->position.y + speaker->y * 0x1000, speaker->kind, &self->speakerPhase);
            }
            BtlCameraShake_Bind(&self->camera, 0, 0);
            BtlCameraShake_Start(&self->camera, 4, 0x1800);
            self->phase = 0;
            self->timer = 0;
            BtlSe_PlayAtMainX(90, player->position.x - 0x1E000);
            BtlPlayerUtil_PlayAttackVoice(0);
            return 1;
        }
        case 1:
            self = task->data;
            BtlPsyMgr_StartUseFlash(self->effect);
            switch (self->phase) {
                case 0:
                    if (++self->timer == 10) {
                        self->phase        = 1;
                        self->quietFrames  = 0;
                        self->timer        = 0;
                        self->speakerPhase = 1;
                        switch (self->effect->index) {
                            case 0:
                                BtlPsyAnim_SetAnim(&self->sprite, 224, 0);
                                break;
                            case 1:
                                BtlPsyAnim_SetAnim(&self->sprite, 225, 1);
                                break;
                            case 2:
                                BtlPsyAnim_SetAnim(&self->sprite, 226, 0);
                                break;
                            case 3:
                                BtlPsyAnim_SetAnim(&self->sprite, 227, 0);
                                break;
                        }
                        BtlPsy_StreetLive_SpawnVoiceShock(self);
                    }
                    break;
                case 1:
                    if (BtlMic_IsSoundDetected()) {
                        self->quietFrames = 0;
                    } else {
                        if (++self->quietFrames >= 60) {
                            self->phase        = 2;
                            self->speakerPhase = 2;
                        }
                    }
                    BtlCameraShake_Update(&self->camera, 0, 0x1800, 0x1800);
                    s32 interval = self->effect->params[0];
                    if (++self->timer == interval) {
                        self->timer = 0;
                        BtlPsy_StreetLive_SpawnVoiceShock(self);
                    }
                    break;
                case 2:
                    return 0;
            }
            if (BtlPsyMgr_UseOnce(self->effect) == FALSE || BtlPsyUtil_ShouldStop(self->effect)) {
                self->phase        = 2;
                self->speakerPhase = 2;
            }
            if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                BtlPsyAnim_SetAnim(&self->sprite, 228, 0);
            }
            BtlSprite_Update(&self->sprite);
            return 1;
        case 2:
            self = task->data;
            BtlSprite_SetPosition(&self->sprite, 128, 96);
            BtlSprite_SetSortKey(&self->sprite, 0x385000);
            BtlSprite_Render(&self->sprite);
            return 1;
        case 3:
            self = task->data;
            BtlCameraShake_Reset(&self->camera);
            BtlSprite_Release(&self->sprite);
            BtlPsyUtil_SetCasting(0);
            self->effect->unk_0A--;
            return 1;
    }
}

static void BtlPsy_StreetLive_SpawnVoiceShock(BtlPsyStreetLive* self) {
    BattleActor* player = BtlPsyUtil_GetPlayer();

    SubTsk_BtlPsy_VoiceShock_CreateTask(self->effect, player->position.x - 0x1E000, player->position.y - 0x52000);
    BtlSe_PlayAtMainX(90, player->position.x - 0x1E000);
}

static char                          BtlPsy_StreetLive_TaskName[24] = "Tsk_BtlPsy_StreetLive";
static const TaskHandle              Tsk_BtlPsy_StreetLive          = {BtlPsy_StreetLive_TaskName, BtlPsy_StreetLive_RunTask,
                                                                       sizeof(BtlPsyStreetLive)};
static const BtlPsyStreetLiveSpeaker BtlPsy_StreetLive_Speakers[5]  = {
    {-30, -58, 0},
    { 10, -55, 1},
    { 44, -42, 1},
    {-57, -36, 1},
    {-71, -12, 1}
};
