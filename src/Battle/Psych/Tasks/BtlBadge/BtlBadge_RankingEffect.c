#include "Battle/Core/BtlDebug.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Psych/BtlBadgeActor.h"
#include "Battle/Psych/BtlBadgeMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlBadge.h"
#include "Engine/EasyTask.h"
#include "FixedPoint.h"

#include <nitro/mi/cpumem.h>

typedef struct BtlBadge_RankingEffect_Args {
    /* 0x0 */ BattleBadgeActor* actor;
    /* 0x4 */ s16               anim; // 0..2 = ranked first..third, 3 = ranked last
} BtlBadge_RankingEffect_Args;        // Size: 0x8

typedef struct BtlBadge_RankingEffect {
    /* 0x00 */ BattleBadgeActor* actor;
    /* 0x04 */ BattleSprite      sprite;
} BtlBadge_RankingEffect; // Size: 0x64

static s32 BtlBadge_RankingEffect_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlBadge_RankingEffect = {"Tsk_BtlBadge_RankingEffect", BtlBadge_RankingEffect_RunTask,
                                                      sizeof(BtlBadge_RankingEffect)};

void BtlBadge_RankingEffect_Spawn(BattleBadgeActor* actor) {
    BtlBadge_RankingEffect_Args args;

    args.actor = actor;
    switch (BtlPsyUtil_GetBrandMode()) {
        case 0:
            return;
        case 2:
            return;
        case 1:
            if ((s32)actor->params.brand >= 13) {
                return;
            }
            switch (BtlPsyUtil_GetBrandRank(actor->params.brand)) {
                case 0:
                    args.anim = 0;
                    break;
                case 1:
                    args.anim = 1;
                    break;
                case 2:
                    args.anim = 2;
                    break;
                case 12:
                    args.anim = 3;
                    break;
                default:
                    return;
            }
            break;
    }
    EasyTask_CreateTask(&gBattle->commonPool, &Tsk_BtlBadge_RankingEffect, NULL, 0, NULL, &args);
}

// Nonmatching: flag test codegen
static s32 BtlBadge_RankingEffect_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    switch (stage) {
        default:
        case 0: {
            BtlBadge_RankingEffect*      self   = task->data;
            BtlBadge_RankingEffect_Args* params = args;
            BattleSpriteAnimation        anim;

            MI_CpuSet(self, 0, sizeof(*self));
            self->actor = params->actor;
            BtlSprite_InitAnim(&anim.anim, 2, &Iden_BtlBadgeEffect);
            anim.anim.bits_10_11 = 0;
            anim.anim.unk_1C     = 3;
            anim.anim.animIndex  = 2;
            anim.anim.unk_28     = 3;
            anim.anim.unk_20     = 4;
            anim.animTable       = NULL;
            anim.anim.unk_18     = 2;
            anim.anim.unk_26     = 2;
            anim.anim.packIndex  = 1;
            BtlSprite_Load(&self->sprite, &anim);
            BtlSprite_SetAnim(&self->sprite, params->anim, 0);
            BtlSprite_SetPriority(&self->sprite, 0);
            BtlSprite_SetSortKey(&self->sprite, I2F(1014));
            return 1;
        }
        case 1: {
            BtlBadge_RankingEffect* self = task->data;

            if (gBattle->state == BATTLE_STATE_FIGHT) {
                return 0;
            }
            BtlSprite_Update(&self->sprite);
            return 1;
        }
        case 2: {
            BtlBadge_RankingEffect* self = task->data;
            s32                     x;
            s32                     y;

            if (BtlDebug_GetSetting(BTL_DEBUG_SETTING_MODE) == BTL_DEBUG_MODE_PLAYER_ONLY) {
                return 1;
            }
            if ((gBattle->flags & (BATTLE_FLAG_SPECIAL | BATTLE_FLAG_FEAT)) || gBattle->specialFreeze) {
                return 1;
            }
            x = F2Ix(self->actor->x);
            y = F2Ix(self->actor->y);
            BtlSprite_SetPosition(&self->sprite, x, y);
            if (BtlBadgeActor_IsLrModeActive(self->actor)) {
                BtlSprite_Render(&self->sprite);
            } else {
                BtlSprite_RenderTranslucent(&self->sprite, 8);
            }
            return 1;
        }
        case 3: {
            BtlBadge_RankingEffect* self = task->data;

            BtlSprite_Release(&self->sprite);
            return 1;
        }
    }
}
