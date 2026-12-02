#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "SndMgr.h"
#include "SndMgrSeIdx.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyOpticalHold {
    /* 0x000 */ s32               state;
    /* 0x004 */ BattlePsych*      effect;
    /* 0x008 */ BattleEnemyActor* unit;
    /* 0x00C */ s32               spawnTimer;
    /* 0x010 */ s32               holdTimer;
    /* 0x014 */ s32               heldFrames;
    /* 0x018 */ BattleSprite      sprites[3];
    /* 0x138 */ s32               angle;
    /* 0x13C */ BattlePsychSprite particles[6];
} BtlPsyOpticalHold; // Size: 0x3DC

/// Owned by the IcePillar_S unit; only the task name string lives here.
static const TaskHandle  Tsk_BtlPsy_OpticalHold;
static BattleEnemyActor* BtlPsy_OpticalHold_GetDraggedUnit(void);

/// Task payload of the OpticalHold effect: three ramp sprites over the held actor plus six
/// shared animation particles.

/// OpticalHold task entry: starts the effect once the touch helper has a held actor.
s32 BtlPsy_OpticalHold_Start(BattlePsychStart* context, BattlePsych* effect) {
    BattleEnemyActor* unit = BtlPsy_OpticalHold_GetDraggedUnit();

    if (unit == NULL) {
        return 0;
    }
    BattlePsychUnitArgs* arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_OpticalHold.taskName);
    arg->effect              = effect;
    arg->unit                = unit;
    context->handle          = &Tsk_BtlPsy_OpticalHold;
    context->arg             = arg;
    context->post            = NULL;
    return 1;
}

static s32 BtlPsy_OpticalHold_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsychUnitArgs* arg = args;
    BtlPsyOpticalHold*   self;

    switch (stage) {
        default:
        case 0:
            self = task->data;
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect = arg->effect;
            self->unit   = arg->unit;
            BtlPsyUtil_SetCasting(1);
            self->state      = 0;
            self->heldFrames = 0;
            self->holdTimer  = 5;
            self->spawnTimer = 0;
            BtlPsyAnim_Load(&self->sprites[2], 2, 1, 205, 0);
            BtlPsyAnim_Load(&self->sprites[1], 2, 1, 204, 0);
            BtlPsyAnim_Load(&self->sprites[0], 2, 1, 204, 0);
            BtlSe_PlayAtMainX(79, self->unit->actor.position.x);
            self->angle = 0;
            BtlPsyMgr_StaggerTimers(self->particles, 6, 7);
            return 1;
        case 1: {
            // Declared in reverse so each state keeps its own 0x54-byte particle argument block.
            BattlePsychAnimArgs effectArgs1;
            BattlePsychAnimArgs effectArgs0;
            self = task->data;
            if (BtlPsyUtil_ShouldStop(self->effect) || (self->state == 2 && BtlPsyMgr_UseOnce(self->effect) == FALSE) ||
                self->holdTimer == 0)
            {
                switch (self->state) {
                    case 0:
                        BtlPsyUtil_SetCasting(0);
                        return 0;
                    case 1:
                    case 2:
                        self->state = 3;
                        BtlPsyUtil_SetCasting(0);
                        break;
                    case 3:
                        break;
                }
            }
            if (self->unit != BtlPsy_OpticalHold_GetDraggedUnit()) {
                self->holdTimer--;
            } else {
                self->holdTimer = 5;
                self->heldFrames++;
            }
            switch (self->state) {
                default:
                    break;
                case 0:
                    if (self->heldFrames >= 30) {
                        self->state = 1;
                    }
                    if (self->spawnTimer == 0) {
                        s32 y;
                        s32 x;
                        self->spawnTimer = 10;
                        y = BtlStage_ToWorldY(0, (s16)(self->unit->actor.screenY - self->unit->actor.centerHeight),
                                              self->unit->actor.position.z);
                        x = BtlStage_ToWorldX(0, self->unit->actor.screenX);
                        CmnTsk_BtlPsy_Anm_Init(&effectArgs0, x, y, self->unit->actor.position.z, 2, 206);
                        CmnTsk_BtlPsy_Anm_SetSortKey(&effectArgs0, 0);
                        CmnTsk_BtlPsy_Anm_SetOpacity(&effectArgs0, 30);
                        CmnTsk_BtlPsy_Anm_SetAffine(&effectArgs0, RNG_Next(16) << 0xC, 0x1000, 0x1000);
                        CmnTsk_BtlPsy_Anm_CreateTask(&effectArgs0);
                    }
                    self->spawnTimer--;
                    break;
                case 1:
                    self->angle += 82;
                    if (self->angle > 2048) {
                        self->angle = 2048;
                        self->state = 2;
                        BtlSe_PlayAtMainX(80, self->unit->actor.position.x);
                    }
                    if (self->spawnTimer == 0) {
                        s32 y;
                        s32 x;
                        self->spawnTimer = 5;
                        y = BtlStage_ToWorldY(0, (s16)(self->unit->actor.screenY - self->unit->actor.centerHeight),
                                              self->unit->actor.position.z);
                        x = BtlStage_ToWorldX(0, self->unit->actor.screenX);
                        CmnTsk_BtlPsy_Anm_Init(&effectArgs1, x, y, self->unit->actor.position.z, 2, 206);
                        CmnTsk_BtlPsy_Anm_SetSortKey(&effectArgs1, 0);
                        CmnTsk_BtlPsy_Anm_SetOpacity(&effectArgs1, 30);
                        CmnTsk_BtlPsy_Anm_SetAffine(&effectArgs1, RNG_Next(16) << 0xC, 0x1000, 0x1000);
                        CmnTsk_BtlPsy_Anm_CreateTask(&effectArgs1);
                    }
                    self->spawnTimer--;
                    break;
                case 2:
                    if (BtlPsyUtil_AttackUnit(&self->effect->streak, 362, self->unit, self->unit->actor.position.x, 0,
                                              self->effect->unk_08 >= 8 ? (u16)17 : (u16)0) == 1)
                    {
                        BtlSe_PlayAtMainX(81, self->unit->actor.position.x);
                    }
                    BtlPsyMgr_StartUseFlash(self->effect);
                    break;
                case 3:
                    return 0;
            }
            BtlPsyUtil_FaceX(self->unit->actor.position.x);
            for (s32 i = 0; i < 3; i++) {
                BtlSprite_Update(&self->sprites[i]);
            }
            switch (self->state) {
                case 0:
                case 1:
                    BtlPsyUtil_UpdateSprites(self->particles, 6, 0, 0x40000, 0x1800, 1024);
                    break;
            }
            return 1;
        }
        case 2: {
            BtlPsyOpticalHold* self = task->data;
            s32                y;
            s32                screenX;
            s32                i = 0; // seeded in its declaration so both loop inductions start in order
            BattleSprite*      sprite;
            s32                sortKey = 0;
            y                          = (s16)(self->unit->actor.screenY - self->unit->actor.centerHeight);
            screenX                    = self->unit->actor.screenX;
            sprite                     = self->sprites;
            for (; i < 3; i++, sprite++, sortKey += 0x1000) {
                BtlSprite_SetPosition(sprite, screenX, y);
                BtlSprite_SetSortKey(sprite, 0x384000 + sortKey);
                switch (i) {
                    case 0: {
                        s32 angle = self->angle;
                        s32 scale = 0x1800 - angle;
                        s32 alpha;
                        BtlSprite_SetAffineTransform(sprite, 0, scale, scale, 0);
                        // Angle ramp (20.12) to a 0..16 translucency level.
                        alpha = (s32)((((s64)(angle * 2) << 16) + 2048) >> 12) >> 12;
                        if (alpha > 0) {
                            BtlSprite_RenderTranslucent(sprite, alpha);
                        }
                        break;
                    }
                    case 1: {
                        s32 angle = self->angle;
                        s32 scale = angle + 2048;
                        s32 alpha;
                        BtlSprite_SetAffineTransform(sprite, 0, scale, scale, 0);
                        alpha = (s32)((((s64)(angle * 2) << 15) + 2048) >> 12) >> 12;
                        if (alpha > 0) {
                            BtlSprite_RenderTranslucent(sprite, alpha);
                        }
                        break;
                    }
                    case 2:
                        if (self->state == 2) {
                            BtlSprite_Render(sprite);
                        }
                        break;
                }
            }
            switch (self->state) {
                case 0:
                case 1:
                    BtlPsyUtil_RenderSprites(self->particles, 6, screenX, y);
                    break;
            }
            return 1;
        }
        case 3: {
            s32 i;
            self = task->data;
            BtlPsyUtil_ReleaseSprites(self->particles, 6);
            for (i = 0; i < 3; i++) {
                BtlSprite_Release(&self->sprites[i]);
            }
            if (SndMgr_IsSEPlaying(SEIDX_SE_PSY_OPTICALHOLD01_01)) {
                SndMgr_StopPlayingSE(SEIDX_SE_PSY_OPTICALHOLD01_01);
            }
            return 1;
        }
    }
}

/// Returns the held actor while the optical-hold touch is active, or NULL when it is not.
static BattleEnemyActor* BtlPsy_OpticalHold_GetDraggedUnit(void) {
    BattleTouch*      touch;
    BattleEnemyActor* unit;

    if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_DRAG) == FALSE) {
        return NULL;
    }
    if (BtlTouch_IsTargetKind(BTL_TOUCH_TARGET_PLAYER)) {
        return NULL;
    }
    touch = BtlPsyUtil_GetTouch();
    unit  = (BattleEnemyActor*)touch->held;
    if (unit == NULL) {
        return NULL;
    }
    if (unit->actor.kind != ACTOR_KIND_ENEMY) {
        unit = NULL;
    }
    return unit;
}

static char             BtlPsy_OpticalHold_TaskName[24] = "Tsk_BtlPsy_OpticalHold";
static const TaskHandle Tsk_BtlPsy_OpticalHold          = {BtlPsy_OpticalHold_TaskName, BtlPsy_OpticalHold_RunTask,
                                                           sizeof(BtlPsyOpticalHold)};
