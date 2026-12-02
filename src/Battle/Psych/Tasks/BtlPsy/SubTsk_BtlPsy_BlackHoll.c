#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "SpriteMgr.h"
#include <nitro/fx/fx_vector.h>
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyBlackHollArgs {
    /* 0x00 */ BattlePsych* effect;
    /* 0x04 */ s16          screenX;
    /* 0x06 */ s16          screenY;
    /* 0x08 */ s32          mode;
    /* 0x0C */ s32          radius;
    /* 0x10 */ s32          minSpeed;
    /* 0x14 */ s32          maxSpeed;
    /* 0x18 */ s32          lifetime;
} BtlPsyBlackHollArgs; // Size: 0x1C

typedef struct BtlPsyBlackHoll {
    /* 0x000 */ BattlePsych*      effect;
    /* 0x004 */ s32               mode;
    /* 0x008 */ s32               lifetime;
    /* 0x00C */ BattleSprite      sprites[2];
    /* 0x0CC */ BattlePsychSprite particles[6];
    /* 0x36C */ Vec               position;
    /* 0x378 */ s32               minSpeed;
    /* 0x37C */ s32               slope;
    /* 0x380 */ s32               intercept;
} BtlPsyBlackHoll; // Size: 0x384

static const TaskHandle SubTsk_BtlPsy_BlackHoll;

void SubTsk_BtlPsy_BlackHoll_CreateTask(BattlePsych* effect, s16 screenX, s16 screenY, s32 mode, s32 radius, s32 minSpeed,
                                        s32 maxSpeed, s32 lifetime) {
    BtlPsyBlackHollArgs args;
    args.effect   = effect;
    args.screenX  = screenX;
    args.screenY  = screenY;
    args.mode     = mode;
    args.radius   = radius;
    args.minSpeed = minSpeed;
    args.maxSpeed = maxSpeed;
    args.lifetime = lifetime;
    BtlPsyUtil_CreateTask(&SubTsk_BtlPsy_BlackHoll, &args);
}

// Nonmatching: vector temporaries, render-coordinate narrowing and register allocation differ.
static s32 SubTsk_BtlPsy_BlackHoll_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlPsyBlackHollArgs* arg = args;
    BtlPsyBlackHoll*     self;

    switch (stage) {
        default:
        case 0:
            self = task->data;
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect     = arg->effect;
            self->mode       = arg->mode;
            self->lifetime   = arg->lifetime;
            self->minSpeed   = arg->minSpeed;
            self->position.x = BtlStage_ToWorldX(0, arg->screenX);
            self->position.z = -0x40000;
            self->position.y = BtlStage_ToWorldY(0, arg->screenY, self->position.z);
            self->effect->unk_0A++;
            BtlPsyMgr_UseOnce(self->effect);
            BtlPsyMgr_StartUseFlash(self->effect);
            BtlPsyAnim_Load(&self->sprites[0], 2, 1, 164, 0);
            BtlPsyAnim_Load(&self->sprites[1], 2, 1, 165, 1);
            self->slope     = FX_Divide(arg->maxSpeed - arg->minSpeed, -arg->radius);
            self->intercept = arg->maxSpeed - FX_Mul(self->slope, arg->radius);
            BtlPsyMgr_StaggerTimers(self->particles, 6, 7);
            return 1;
        case 1: {
            BtlPsyBlackHoll* self = task->data;
            if (--self->lifetime == 0) {
                return 0;
            }
            BattleEnemyActor* unit = BtlList_GetHead(&gBattle->enemiesMain);
            while (unit) {
                if (BtlPsyUtil_CanRelease(unit, 2)) {
                    Vec origin = {self->position.x, self->position.y, self->position.z};
                    Vec target = {unit->actor.position.x, unit->actor.position.y,
                                  unit->actor.position.z - FX32_CONVERT(unit->actor.centerHeight)};
                    Vec direction;
                    unit->actor.zGravity  = 0;
                    unit->actor.zVelocity = 0;
                    s32 distance          = Vec_Distance(&origin, &target);
                    if (self->mode == 1 && distance <= 0x1000) {
                        BtlEnmAi_DefeatMain(unit);
                    } else {
                        Vec_Sub(&origin, &target, &direction);
                        Vec_Normalize(&direction, &direction);
                        s32 speed = self->intercept + FX_Mul(self->slope, distance);
                        if (speed < self->minSpeed) {
                            speed = self->minSpeed;
                        }
                        if (speed > distance) {
                            speed = distance;
                        }
                        unit->actor.position.x += FX_Mul(speed, direction.x);
                        unit->actor.position.y += FX_Mul(speed, direction.y);
                        unit->actor.position.z += FX_Mul(speed, direction.z);
                    }
                } else {
                    BtlPsyUtil_Hold(unit, 2);
                }
                unit = BtlList_GetNext(&unit->node);
            }
            if (SpriteMgr_IsAnimationFinished(&self->sprites[1].sprite)) {
                BtlSprite_Restart(&self->sprites[1]);
                BtlSe_PlayAtMainX(147, self->position.x);
            }
            BtlSprite_Update(&self->sprites[0]);
            BtlSprite_Update(&self->sprites[1]);
            BtlPsyUtil_UpdateSprites(self->particles, 6, 1, 0x40000, 0x1800, 1024);
            return 1;
        }
        case 2: {
            BtlPsyBlackHoll* self = task->data;
            s32              x    = BtlStage_ToScreenX(0, self->position.x);
            s32              y    = BtlStage_ToScreenY(0, self->position.y, self->position.z);
            BtlSprite_SetPosition(&self->sprites[0], (s16)x, (s16)y);
            BtlSprite_SetPosition(&self->sprites[1], (s16)x, (s16)y);
            BtlSprite_SetSortKey(&self->sprites[0], self->position.y + 0x1F4000);
            BtlSprite_SetSortKey(&self->sprites[1], self->position.y - 0x1000 + 0x1F4000);
            BtlSprite_Render(&self->sprites[0]);
            BtlSprite_Render(&self->sprites[1]);
            BtlPsyUtil_RenderSprites(self->particles, 6, x, y);
            return 1;
        }
        case 3: {
            self = task->data;
            BtlSprite_Release(&self->sprites[0]);
            BtlSprite_Release(&self->sprites[1]);
            BtlPsyUtil_ReleaseSprites(self->particles, 6);
            self->effect->unk_0A--;
            BattleEnemyActor* unit = BtlList_GetHead(&gBattle->enemiesMain);
            while (unit) {
                BtlPsyUtil_Release(unit, 2);
                unit = BtlList_GetNext(&unit->node);
            }
            return 1;
        }
    }
}

static const TaskHandle SubTsk_BtlPsy_BlackHoll = {"SubTsk_BtlPsy_BlackHoll", SubTsk_BtlPsy_BlackHoll_RunTask,
                                                   sizeof(BtlPsyBlackHoll)};
