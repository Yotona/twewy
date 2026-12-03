#include "Battle/Core/BtlDebug.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Psych/BtlBadgeActor.h"
#include "Battle/Psych/BtlBadgeMgr.h"
#include "Battle/Psych/Tasks/BtlBadge.h"
#include "Engine/EasyTask.h"
#include "FixedPoint.h"
#include "SpriteMgr.h"

#include <nitro/mi/cpumem.h>

typedef struct BtlBadge_ExecEffect {
    /* 0x000 */ BattleBadgeActor* actor;
    union {
        struct {
            /* 0x004 */ BattleSprite useFlash;   // shown while `actor->useFlashTimer` runs
            /* 0x064 */ BattleSprite hitFlash;   // shown while `actor->hitFlashTimer` runs
            /* 0x0C4 */ BattleSprite startFlash; // plays once whenever the psych starts
        };

        /* 0x004 */ BattleSprite sprites[3];
    };
} BtlBadge_ExecEffect; // Size: 0x124

typedef struct BtlBadge_ExecEffect_Args {
    /* 0x0 */ BattleBadgeActor* actor;
} BtlBadge_ExecEffect_Args; // Size: 0x4

static s32 BtlBadge_ExecEffect_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlBadge_ExecEffect = {"Tsk_BtlBadge_ExecEffect", BtlBadge_ExecEffect_RunTask,
                                                   sizeof(BtlBadge_ExecEffect)};

void BtlBadge_ExecEffect_Spawn(BattleBadgeActor* actor) {
    BtlBadge_ExecEffect_Args args;

    args.actor = actor;
    EasyTask_CreateTask(&gBattle->commonPool, &Tsk_BtlBadge_ExecEffect, NULL, 0, NULL, &args);
}

// Nonmatching: regswap
static s32 BtlBadge_ExecEffect_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    switch (stage) {
        default:
        case 0: {
            BtlBadge_ExecEffect*  self = task->data;
            BattleSpriteAnimation anim;

            MI_CpuSet(self, 0, sizeof(*self));
            self->actor = *(BattleBadgeActor**)args;
            BtlSprite_InitAnim(&anim.anim, 2, &Iden_BtlBadgeEffect);
            anim.anim.unk_18     = 3;
            anim.anim.bits_10_11 = 0;
            anim.anim.unk_1C     = 5;
            anim.anim.unk_26     = 6;
            anim.anim.packIndex  = 1;
            anim.anim.unk_28     = 7;
            anim.anim.unk_20     = 4;
            anim.anim.animIndex  = 1;
            anim.animTable       = NULL;
            BtlSprite_Load(&self->useFlash, &anim);
            BtlSprite_SetAnim(&self->useFlash, 0, 0);
            BtlSprite_SetPriority(&self->useFlash, 0);
            BtlSprite_SetSortKey(&self->useFlash, I2F(999));
            BtlSprite_Load(&self->hitFlash, &anim);
            BtlSprite_SetAnim(&self->hitFlash, 1, 0);
            BtlSprite_SetPriority(&self->hitFlash, 0);
            BtlSprite_SetSortKey(&self->hitFlash, I2F(999));
            BtlSprite_Load(&self->startFlash, &anim);
            BtlSprite_SetAnim(&self->startFlash, 2, 1);
            BtlSprite_SetPriority(&self->startFlash, 0);
            BtlSprite_SetSortKey(&self->startFlash, I2F(1011));
            return 1;
        }
        case 1: {
            BtlBadge_ExecEffect* self = task->data;

            if (gBattle->specialFreeze || (gBattle->flags & (BATTLE_FLAG_SPECIAL | BATTLE_FLAG_FEAT)) ||
                (gBattle->flags & BATTLE_FLAG_ACTORS_FROZEN))
            {
                return 1;
            }
            if (self->actor->useFlashTimer > 0) {
                self->actor->useFlashTimer--;
            }
            if (self->actor->hitFlashTimer > 0) {
                self->actor->hitFlashTimer--;
            }
            if (self->actor->startFlash) {
                self->actor->startFlash = FALSE;
                BtlSprite_Restart(&self->startFlash);
            }
            for (s32 i = 0; i < 3; i++) {
                BtlSprite_Update(&self->sprites[i]);
            }
            return 1;
        }
        case 2: {
            BtlBadge_ExecEffect* self = task->data;
            s32                  posY;
            s32                  posX;

            if (BtlDebug_GetSetting(BTL_DEBUG_SETTING_MODE) == BTL_DEBUG_MODE_PLAYER_ONLY) {
                return 1;
            }
            if ((gBattle->flags & (BATTLE_FLAG_SPECIAL | BATTLE_FLAG_FEAT)) || gBattle->specialFreeze ||
                (gBattle->flags & (BATTLE_FLAG_SPECIAL | BATTLE_FLAG_FEAT)))
            {
                return 1;
            }
            posX = F2Ix(self->actor->x);
            posY = F2Ix(self->actor->y);
            for (s32 i = 0; i < 3; i++) {
                BtlSprite_SetPosition(&self->sprites[i], posX, posY);
            }
            if (BtlBadgeActor_IsLrModeActive(self->actor)) {
                if (self->actor->useFlashTimer > 0) {
                    BtlSprite_Render(&self->useFlash);
                } else if (self->actor->hitFlashTimer > 0) {
                    BtlSprite_Render(&self->hitFlash);
                }
                if (SpriteMgr_IsAnimationFinished(&self->startFlash.sprite) == 0) {
                    BtlSprite_Render(&self->startFlash);
                }
            } else {
                if (self->actor->useFlashTimer > 0) {
                    BtlSprite_RenderTranslucent(&self->useFlash, 8);
                } else if (self->actor->hitFlashTimer > 0) {
                    BtlSprite_RenderTranslucent(&self->hitFlash, 8);
                }
                if (SpriteMgr_IsAnimationFinished(&self->startFlash.sprite) == 0) {
                    BtlSprite_RenderTranslucent(&self->startFlash, 8);
                }
            }
            return 1;
        }
        case 3: {
            BtlBadge_ExecEffect* self = task->data;

            for (s32 i = 0; i < 3; i++) {
                BtlSprite_Release(&self->sprites[i]);
            }
            return 1;
        }
    }
}
