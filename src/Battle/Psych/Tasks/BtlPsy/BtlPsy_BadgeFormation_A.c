#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Psych/BtlBadgeActor.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "SpriteMgr.h"
#include <nitro/math.h>
#include <nitro/mi/cpumem.h>

typedef struct BtlPsy_BadgeFormation_A_Args {
    /* 0x00 */ BattlePsych*      effect;
    /* 0x04 */ BattleBadgeActor* actors[4];
} BtlPsy_BadgeFormation_A_Args; // Size: 0x14

typedef struct BtlPsy_BadgeFormation_A {
    /* 0x00 */ s32               state;
    /* 0x04 */ BattlePsych*      effect;
    /* 0x08 */ BattleBadgeActor* actors[4];
    /* 0x18 */ s32               index;
    /* 0x1C */ s32               firstIndex;
    /* 0x20 */ BattleSprite      sprite;
    /* 0x80 */ Vec2p             position;
    /* 0x88 */ s32               angle;
} BtlPsy_BadgeFormation_A; // Size: 0x8C

static const TaskHandle Tsk_BtlPsy_BadgeFormation_A;

s32 BtlPsy_BadgeFormation_A_Start(BattlePsychStart* context, BattlePsych* effect) {
    BtlPsy_BadgeFormation_A_Args initial;

    initial.effect = effect;
#ifdef REGION_USA
    if (BtlBadgeActor_IsReleasedOn(BtlPsyMgr_FindBadge(effect)) == FALSE) {
#else
    if (BtlBadgeActor_IsTouched(BtlPsyMgr_FindBadge(effect)) == FALSE) {
#endif
        return 0;
    }
    if (BtlPsyMgr_IsGroupComplete(initial.actors, 4, effect, 1) == FALSE) {
        return 0;
    }
    BtlPsy_BadgeFormation_A_Args* arg = BtlPsyMgr_Alloc(sizeof(*arg), Tsk_BtlPsy_BadgeFormation_A.taskName);
    *arg                              = initial;
    context->handle                   = &Tsk_BtlPsy_BadgeFormation_A;
    context->arg                      = arg;
    context->post                     = NULL;
    return 1;
}

static s32 BtlPsy_BadgeFormation_A_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlPsy_BadgeFormation_A_Args* arg = args;
    BtlPsy_BadgeFormation_A*      formation;

    switch (stage) {
        default:
        case 0: {
            BattleBadgeActor* owner;
            s32               i;
            formation = task->data;
            MI_CpuSet(formation, 0, sizeof(*formation));
            formation->effect = arg->effect;
            MI_CpuCopyU8(arg->actors, formation->actors, sizeof(formation->actors));
            formation->effect->unk_0A++;
            owner = BtlPsyMgr_FindBadge(formation->effect);
            BtlSe_PlayPanned(SEIDX_SE_PSY_BADGE_PUSH, (s16)(owner->x >> 12));
            formation->state = 0;
            owner            = BtlPsyMgr_FindBadge(formation->effect);
            for (i = 0; i < 4; i++) {
                if (owner == formation->actors[i]) {
                    break;
                }
            }
            formation->index      = i;
            formation->firstIndex = i;
            formation->angle      = 0;
            BtlPsyAnim_Load(&formation->sprite, 2, 1, 257, 1);
            for (u32 j = 0; j < 4; j++) {
                BtlBadgeActor_UseOnce(formation->actors[j]);
            }
            return 1;
        }
        case 1:
            formation = task->data;
            for (u32 i = 0; i < 4; i++) {
                BtlBadgeActor_StartUseFlash(formation->actors[i]);
            }
            switch (formation->state) {
                case 0:
                    if (SpriteMgr_IsAnimationFinished(&formation->sprite.sprite)) {
                        formation->index = (formation->index + 1) % 4;
                        if (formation->index == formation->firstIndex) {
                            return 0;
                        }
                        formation->state = 1;
                        BtlPsyAnim_SetAnim(&formation->sprite, 255, 1);
                        BtlSe_PlayPanned(SEIDX_SE_PSY_BADGEBEAM01, (s16)(formation->position.x >> 12));
                    }
                    break;
                case 1:
                    if (SpriteMgr_IsAnimationFinished(&formation->sprite.sprite)) {
                        BtlPsyAnim_SetAnim(&formation->sprite, 256, 0);
                    }
#ifdef REGION_USA
                    if (BtlPsyUtil_GetDistance(formation->position.x, formation->position.y,
                                               formation->actors[formation->index]->x,
                                               formation->actors[formation->index]->y) <= 0xA000)
#else
                    if (BtlPsyUtil_GetDistance(formation->position.x, formation->position.y,
                                               formation->actors[formation->index]->x,
                                               formation->actors[formation->index]->y) <= 0x14000)
#endif
                    {
                        formation->state = 0;
                        BtlPsyAnim_SetAnim(&formation->sprite, 257, 1);
                    }
                    break;
            }
            switch (formation->state) {
                case 0:
                    formation->position.x = formation->actors[formation->index]->x;
                    formation->position.y = formation->actors[formation->index]->y;
                    formation->angle      = 0;
                    break;
                case 1: {
                    s32 angle =
                        BtlPsyUtil_GetAngle(formation->position.x, formation->position.y,
                                            formation->actors[formation->index]->x, formation->actors[formation->index]->y);
#ifdef REGION_USA
                    formation->position.x += FX_Mul(COS2(FX_SinCosTable_, angle), 0xA000);
                    formation->position.y += FX_Mul(SIN2(FX_SinCosTable_, angle), 0xA000);
#else
                    formation->position.x += FX_Mul(COS2(FX_SinCosTable_, angle), 0x14000);
                    formation->position.y += FX_Mul(SIN2(FX_SinCosTable_, angle), 0x14000);
#endif
                    formation->angle = angle;
                    break;
                }
            }
            BtlPsyUtil_AttackAtScreen(&formation->effect->streak, 397, (s16)(formation->position.x >> 12),
                                      (s16)(formation->position.y >> 12), 0, 0);
            BtlSprite_Update(&formation->sprite);
            return 1;
        case 2:
            formation = task->data;
            BtlSprite_SetPosition(&formation->sprite, (s16)(formation->position.x >> 12), (s16)(formation->position.y >> 12));
            BtlSprite_SetSortKey(&formation->sprite, 0x384000);
            BtlSprite_SetAffineTransform(&formation->sprite, formation->angle, 0x1000, 0x1000, 0);
            BtlSprite_Render(&formation->sprite);
            return 1;
        case 3:
            formation = task->data;
            BtlSprite_Release(&formation->sprite);
            formation->effect->unk_0A--;
            return 1;
    }
}

static const TaskHandle Tsk_BtlPsy_BadgeFormation_A = {"Tsk_BtlPsy_BadgeFormation_A", BtlPsy_BadgeFormation_A_RunTask,
                                                       sizeof(BtlPsy_BadgeFormation_A)};
