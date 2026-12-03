#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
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
#include "Engine/Sound/SndMgrSeIdx.h"
#include "SpriteMgr.h"
#include <nitro/math.h>
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyPsychoTerritoryArgs {
    /* 0x00 */ BattlePsych* effect;
    /* 0x04 */ s32          x;
    /* 0x08 */ s32          y;
    /* 0x0C */ s32          angle;
} BtlPsyPsychoTerritoryArgs; // Size: 0x10

typedef struct BtlPsyPsychoTerritory {
    /* 0x00 */ s32            phase;
    /* 0x04 */ BattlePsych*   effect;
    /* 0x08 */ Vec            position;
    /* 0x14 */ s32            angle;
    /* 0x18 */ BattleSprite   sprite;
    /* 0x78 */ OamAffineParam affine;
    /* 0x88 */ s32            timer;
} BtlPsyPsychoTerritory; // Size: 0x8C

static const TaskHandle SubTsk_BtlPsy_PsychoTerritory_S;

s32 SubTsk_BtlPsy_PsychoTerritory_S_StartTapAttack(BattlePsychStart* context, BattlePsych* effect) {
    BattleEnemyActor* unit = (BattleEnemyActor*)BtlTouch_GetTapped(ACTOR_KIND_ENEMY);

    if (unit == NULL) {
        return 0;
    }
    BtlPsyUtil_AttackUnit(&effect->streak, 336, unit, 0, 0, 13);
    return 1;
}

s32 SubTsk_BtlPsy_PsychoTerritory_S_StartPassive(BattlePsychStart* context, BattlePsych* effect) {
    return 0;
}

s32 SubTsk_BtlPsy_PsychoTerritory_S_CreateTask(BattlePsych* effect, s32 x, s32 y, s32 angle) {
    BtlPsyPsychoTerritoryArgs args;

    args.effect = effect;
    args.x      = x;
    args.y      = y;
    args.angle  = angle;
    return BtlPsyUtil_CreateTask(&SubTsk_BtlPsy_PsychoTerritory_S, &args);
}

// Nonmatching: fixed-point endpoint register allocation and scheduling differ.
static s32 SubTsk_BtlPsy_PsychoTerritory_S_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlPsyPsychoTerritoryArgs* arg = args;
    BtlPsyPsychoTerritory*     self;

    switch (stage) {
        default:
        case 0:
            self = task->data;
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect     = arg->effect;
            self->position.x = arg->x;
            self->position.y = arg->y;
            self->position.z = 0;
            self->angle      = arg->angle;
            self->phase      = 0;
            BtlPsyAnim_Load(&self->sprite, 2, 1, 233, 1);
            BtlSe_Play(SEIDX_SE_PSY_PSYCOTERRITORY01_01);
            return 1;
        case 1:
            self = task->data;
            switch (self->phase) {
                case 0:
                    if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                        self->phase = 1;
                        BtlPsyAnim_SetAnim(&self->sprite, 234, 1);
                        BtlSe_Play(SEIDX_SE_PSY_PSYCOTERRITORY01_02);
                    }
                    break;
                case 1:
                    if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                        self->phase = 2;
                        self->timer = 0;
                    }
                    break;
                case 2:
                    s32 duration = self->effect->params[0];
                    if (++self->timer >= duration) {
                        self->phase = 3;
                        BtlPsyAnim_SetAnim(&self->sprite, 235, 1);
                    }
                    break;
                case 3:
                    if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                        return 0;
                    }
                    break;
            }
            switch (self->phase) {
                case 1:
                case 2: {
                    s32 x      = BtlStage_ToScreenX(0, self->position.x);
                    s32 y      = BtlStage_ToScreenY(0, self->position.y, self->position.z);
                    s32 dy     = FX_Mul(SIN2(FX_SinCosTable_, self->angle), 0x12C000);
                    s32 dx     = FX_Mul(COS2(FX_SinCosTable_, self->angle), 0x12C000);
                    s32 endY   = (dy + y * 0x1000) >> 12;
                    s32 startY = (y * 0x1000 - dy) >> 12;
                    s32 endX   = (dx + x * 0x1000) >> 12;
                    s32 startX = (x * 0x1000 - dx) >> 12;
                    if (BtlPsyUtil_AttackAlongSegment(&self->effect->streak, 364, startX, startY, endX, endY,
                                                      self->position.x) == 1)
                    {
                        BtlSe_Play(SEIDX_SE_PSY_PSYCOTERRITORY01_HIT);
                    }
                    break;
                }
            }
            BtlSprite_Update(&self->sprite);
            return 1;
        case 2: {
            self  = task->data;
            s32 y = BtlStage_ToScreenY(0, self->position.y, self->position.z);
            s32 x = BtlStage_ToScreenX(0, self->position.x);
            BtlSprite_SetPosition(&self->sprite, x, y);
            BtlSprite_SetSortKey(&self->sprite, 0x384000);
            self->affine.rotation             = self->angle;
            self->affine.scaleX               = (self->sprite.flags & BTL_SPRITE_FLAG_FLIPPED) ? -0x1000 : 0x1000;
            self->affine.scaleY               = 0x1000;
            self->affine.unk_0C               = 0;
            self->affine.unk_0E               = 0;
            self->sprite.affine               = &self->affine;
            self->sprite.sprite.unk_0A.unk_00 = 1;
            BtlSprite_Render(&self->sprite);
            return 1;
        }
        case 3:
            self = task->data;
            BtlSprite_Release(&self->sprite);
            return 1;
    }
}

static const TaskHandle SubTsk_BtlPsy_PsychoTerritory_S = {
    "SubTsk_BtlPsy_PsychoTerritory_S", SubTsk_BtlPsy_PsychoTerritory_S_RunTask, sizeof(BtlPsyPsychoTerritory)};
