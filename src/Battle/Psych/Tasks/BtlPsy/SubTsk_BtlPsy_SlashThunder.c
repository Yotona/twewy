#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Psych/BtlBadgeActor.h"
#include "Battle/Psych/BtlMic.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "SpriteMgr.h"
#include <nitro/math.h>
#include <nitro/mi/cpumem.h>

typedef struct BtlPsySlashThunderKind {
    /* 0x00 */ s32 animations[3];
    /* 0x0C */ s32 attackId;
    /* 0x10 */ s32 offset;
} BtlPsySlashThunderKind; // Size: 0x14

typedef struct BtlPsySlashThunderArgs {
    /* 0x00 */ BattlePsych* effect;
    /* 0x04 */ s32          kind;
    /* 0x08 */ s32          x;
    /* 0x0C */ s32          y;
    /* 0x10 */ s32          previousX;
    /* 0x14 */ s32          previousY;
    /* 0x18 */ s32          lifetime;
} BtlPsySlashThunderArgs; // Size: 0x1C

typedef struct BtlPsySlashThunder {
    /* 0x00 */ BattlePsych*   effect;
    /* 0x04 */ s32            phase;
    /* 0x08 */ s32            kind;
    /* 0x0C */ s32            lifetime;
    /* 0x10 */ Vec2p          renderPosition;
    /* 0x18 */ Vec2p          position;
    /* 0x20 */ s32            angle;
    /* 0x24 */ BattleSprite   sprite;
    /* 0x84 */ OamAffineParam affine;
} BtlPsySlashThunder; // Size: 0x94

static const TaskHandle             SubTsk_BtlPsy_SlashThunder;
static const BtlPsySlashThunderKind SubTsk_BtlPsy_SlashThunder_Kinds[4];

// Nonmatching: coordinate and side-selection register scheduling differs.
static s32 SubTsk_BtlPsy_SlashThunder_AimFromPlayer(BattlePsychShockWaveArgs* args, s32 x, s32 y) {
    s32          left    = 0;
    s32          targetX = BtlStage_ToWorldX(0, x);
    s32          targetY = BtlStage_ToWorldY(0, y, -0x27000);
    BattleActor* player  = gBattle->player;
    s32          originX;
    s32          originY = player->position.y;

    if (targetX < player->position.x) {
        originX = player->position.x - 0x18000;
        left    = 1;
    } else {
        originX = player->position.x + 0x18000;
    }
    s32 angle = BtlPsyUtil_GetAngle(originX, originY, targetX, targetY);
    if (left == 0) {
        if ((player->position.x >> 12) < (targetX >> 12) && (targetX >> 12) <= (originX >> 12)) {
            angle = 0;
        }
    } else {
        if ((player->position.x >> 12) > (targetX >> 12) && (targetX >> 12) >= (originX >> 12)) {
            angle = 0x8000;
        }
    }
    args->position.x = originX;
    args->position.y = originY;
    args->position.z = -0x27000;
    args->angle      = angle;
    args->unk_18     = 0;
    args->flag       = 0;
    args->trail      = 1;
    return left;
}

// Nonmatching: field access and call scheduling differ.
s32 SubTsk_BtlPsy_SlashThunder_FireStraightShot(BattlePsychStraightShot* self) {
    BattleBadgeActor*                  actor  = BtlPsyMgr_FindBadge(self->effect);
    BattlePsych*                       effect = self->effect;
    const BattlePsychStraightShotKind* kind   = &BtlPsy_StraightShot_T_Kinds[effect->index];
    BattlePsychShockWaveArgs           args;

    args.effect = effect;
    s32 left    = SubTsk_BtlPsy_SlashThunder_AimFromPlayer(&args, self->x, self->y);
    args.angle  = BtlPsy_ShockWave_Body_ClampAngle(args.angle, BtlPsy_StraightShot_T_Kinds[self->effect->index].angleLimit);
    args.mode   = kind->mode;
    args.kind   = actor->params.brand == 14 ? kind->alternateKind : kind->kind;
    for (s32 i = 0; i < kind->count; i++) {
        BtlPsy_ShockWave_Body_CreateTask(&args);
        args.trail = 0;
    }
    BtlPsy_ShockWave_Body_PlayEffect(args.position.x, args.position.y, args.position.z, args.kind, left, &self->effectTaskId);
    self->count++;
    BtlBadgeActor_StartUseFlash(actor);
    return BtlBadgeActor_UseOnce(actor);
}

s32 SubTsk_BtlPsy_SlashThunder_CreateTask(BattlePsych* effect, s32 kind, s32 x, s32 y, s32 previousX, s32 previousY,
                                          s32 lifetime) {
    BtlPsySlashThunderArgs args;

    args.effect    = effect;
    args.kind      = kind;
    args.x         = x;
    args.y         = y;
    args.previousX = previousX;
    args.previousY = previousY;
    args.lifetime  = lifetime;
    return BtlPsyUtil_CreateTask(&SubTsk_BtlPsy_SlashThunder, &args);
}

// Nonmatching: fixed-point scheduling differs.
s32 SubTsk_BtlPsy_SlashThunder_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlPsySlashThunderArgs* arg = args;
    BtlPsySlashThunder*     self;

    switch (stage) {
        default:
        case 0: {
            self = task->data;
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect     = arg->effect;
            self->phase      = 0;
            self->kind       = arg->kind;
            self->lifetime   = arg->lifetime;
            self->position.x = BtlStage_ToWorldX(0, (s16)arg->x);
            self->position.y = BtlStage_ToWorldY(0, (s16)arg->y, 0);
            self->angle      = BtlPsyUtil_GetAnglePx(arg->x, arg->y, arg->previousX, arg->previousY);
            BtlPsyAnim_Load(&self->sprite, 2, 1, SubTsk_BtlPsy_SlashThunder_Kinds[self->kind].animations[self->phase], 1);
            s32 offset             = SubTsk_BtlPsy_SlashThunder_Kinds[self->kind].offset;
            s32 dy                 = FX_Mul(offset, SIN2(FX_SinCosTable_, self->angle));
            s32 dx                 = FX_Mul(offset, COS2(FX_SinCosTable_, self->angle));
            s16 y                  = arg->y + (dy >> 12);
            self->renderPosition.x = BtlStage_ToWorldX(0, (s16)(arg->x + (dx >> 12)));
            self->renderPosition.y = BtlStage_ToWorldY(0, y, 0);
            BtlSe_PlayAtMainX(89, self->renderPosition.x);
            return 1;
        }
        case 1:
            self = task->data;
            switch (self->phase) {
                case 0:
                    if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                        self->phase++;
                        BtlPsyAnim_SetAnim(&self->sprite, SubTsk_BtlPsy_SlashThunder_Kinds[self->kind].animations[self->phase],
                                           1);
                        BtlSe_PlayAtMainX(89, self->renderPosition.x);
                    }
                    break;
                case 1: {
                    if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                        BtlSprite_Restart(&self->sprite);
                        BtlSe_PlayAtMainX(89, self->renderPosition.x);
                    }
                    if (--self->lifetime == 0) {
                        self->phase++;
                        BtlPsyAnim_SetAnim(&self->sprite, SubTsk_BtlPsy_SlashThunder_Kinds[self->kind].animations[self->phase],
                                           1);
                    }
                    s32 x        = BtlStage_ToScreenX(0, self->position.x);
                    s32 y        = BtlStage_ToScreenY(0, self->position.y, 0);
                    s32 dx       = FX_Mul(COS2(FX_SinCosTable_, self->angle), 0x12C000);
                    s32 dy       = FX_Mul(SIN2(FX_SinCosTable_, self->angle), 0x12C000);
                    s32 endX     = (dx + x * 0x1000) >> 12;
                    s32 endY     = (dy + y * 0x1000) >> 12;
                    s32 attackId = SubTsk_BtlPsy_SlashThunder_Kinds[self->kind].attackId;
                    if (attackId == 345 && BtlMic_HasFullPinSet()) {
                        attackId = 346;
                    }
                    BtlPsyUtil_AttackAlongSegment(&self->effect->streak, (u16)attackId, x, y, endX, endY, self->position.x);
                    break;
                }
                case 2:
                    if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                        return 0;
                    }
                    break;
            }
            BtlSprite_Update(&self->sprite);
            return 1;
        case 2: {
            self  = task->data;
            s32 y = BtlStage_ToScreenY(0, self->renderPosition.y, 0);
            s32 x = BtlStage_ToScreenX(0, self->renderPosition.x);
            BtlSprite_SetPosition(&self->sprite, x, y);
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

static const TaskHandle SubTsk_BtlPsy_SlashThunder = {"SubTsk_BtlPsy_SlashThunder", SubTsk_BtlPsy_SlashThunder_RunTask,
                                                      sizeof(BtlPsySlashThunder)};
static const BtlPsySlashThunderKind SubTsk_BtlPsy_SlashThunder_Kinds[4] = {
    {{21, 22, 23}, 344, 0x9E000},
    {{24, 25, 26}, 345, 0x9E000},
    {{27, 28, 29}, 344, 0x9E000},
    {{30, 31, 32}, 347, 0x70000}
};
