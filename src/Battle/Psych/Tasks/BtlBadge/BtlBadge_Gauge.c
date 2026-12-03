#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Psych/BtlBadgeActor.h"
#include "Battle/Psych/BtlBadgeMgr.h"
#include "Battle/Psych/Tasks/BtlBadge.h"
#include "Engine/EasyTask.h"
#include "FixedPoint.h"
#include "SpriteMgr.h"

#include <nitro/fx.h>
#include <nitro/mi/cpumem.h>

typedef struct BtlBadge_Gauge {
    /* 0x000 */ BattleBadgeActor actor;
    /* 0x114 */ BattleSprite     frame;
    /* 0x174 */ BattleSprite     bar;    // scaled to the remaining share of the gauge
    /* 0x1D4 */ BattleSprite     flash;  // shown while the badge fades out
    /* 0x234 */ BattleSprite     refill; // plays once when the gauge refills during the fight
    /* 0x294 */ BOOL             full;   // the bar shows its "full" animation
    /* 0x298 */ s32              unk_298;
} BtlBadge_Gauge;                        // Size: 0x29C

static s32 BtlBadge_Gauge_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlBadge_Gauge = {"Tsk_BtlBadge_Gauge", BtlBadge_Gauge_RunTask, sizeof(BtlBadge_Gauge)};

void BtlBadge_Gauge_Spawn(BattleBadgeSpawn* spawn) {
    BattleBadgeSpawn* args = spawn;

    EasyTask_CreateTask(&gBattle->commonPool, &Tsk_BtlBadge_Gauge, NULL, 0, NULL, &args);
}

// Nonmatching: regswap
static s32 BtlBadge_Gauge_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    switch (stage) {
        default:
        case 0: {
            BtlBadge_Gauge*       self  = task->data;
            BattleBadgeActor*     actor = &self->actor;
            BattleSpriteAnimation anim;

            MI_CpuSet(self, 0, sizeof(*self));
            BtlBadgeActor_Init(actor, *(BattleBadgeSpawn**)args);
            BtlSprite_InitAnim(&anim.anim, 2, &Iden_BtlBadgeEffect);
            anim.anim.unk_18     = 2;
            anim.anim.packIndex  = 1;
            anim.anim.bits_10_11 = 0;
            anim.anim.unk_1C     = 0;
            anim.anim.unk_1E     = 0;
            anim.anim.unk_20     = 4;
            anim.anim.unk_26     = 1;
            anim.anim.unk_28     = 3;
            anim.anim.animIndex  = 0;
            anim.animTable       = NULL;
            BtlSprite_Load(&self->frame, &anim);
            BtlSprite_SetAnim(&self->frame, 7, 0);
            BtlSprite_SetPriority(&self->frame, 0);
            BtlSprite_SetSortKey(&self->frame, I2F(1001));
            BtlSprite_Load(&self->bar, &anim);
            BtlSprite_SetAnim(&self->bar, 9, 0);
            BtlSprite_SetPriority(&self->bar, 0);
            BtlSprite_SetSortKey(&self->bar, I2F(1002));
            BtlSprite_Load(&self->flash, &anim);
            BtlSprite_SetAnim(&self->flash, 21, 0);
            BtlSprite_SetPriority(&self->flash, 0);
            BtlSprite_SetSortKey(&self->flash, I2F(1010));
            return 1;
        }
        case 1: {
            BtlBadge_Gauge*   self  = task->data;
            BattleBadgeActor* actor = &self->actor;
            s32               request;

            if (gBattle->specialFreeze || (gBattle->flags & (BATTLE_FLAG_SPECIAL | BATTLE_FLAG_FEAT)) ||
                (gBattle->flags & BATTLE_FLAG_ACTORS_FROZEN))
            {
                return 1;
            }
            request = BtlBadgeActor_RunRequest(actor);
            if (request == 3 || request == 7) {
                if (actor->remaining == actor->total) {
                    self->full = TRUE;
                    BtlSprite_SetAnim(&self->bar, 9, 0);
                } else {
                    self->full = FALSE;
                    BtlSprite_SetAnim(&self->bar, 8, 0);
                }
                if (gBattle->state == BATTLE_STATE_FIGHT) {
                    BattleSpriteAnimation anim;

                    BtlSprite_InitAnim(&anim.anim, 2, &Iden_BtlBadgeEffect);
                    anim.anim.unk_18     = 2;
                    anim.anim.packIndex  = 1;
                    anim.anim.bits_10_11 = 0;
                    anim.anim.unk_1C     = 3;
                    anim.anim.unk_26     = 3;
                    anim.anim.unk_28     = 1;
                    anim.anim.unk_20     = 4;
                    anim.anim.animIndex  = 1;
                    anim.animTable       = NULL;
                    BtlSprite_Load(&self->refill, &anim);
                    BtlSprite_SetAnim(&self->refill, 22, 1);
                    BtlSprite_SetPriority(&self->refill, 0);
                    BtlSprite_SetSortKey(&self->refill, I2F(1010));
                }
            }
            BtlBadgeActor_UpdateEffect(actor);
            switch (self->actor.state) {
                case 0:
                case 1:
                case 2:
                    break;
                case 3:
                    if (self->full && actor->remaining < actor->total) {
                        self->full = FALSE;
                        BtlSprite_SetAnim(&self->bar, 8, 0);
                    }
                    if (actor->remaining <= 0) {
                        BtlBadgeActor_Request(actor, 2);
                        BtlSe_Play(SEIDX_SE_PSY_EMPTY);
                    }
                    break;
                case 4:
                case 5:
                    break;
            }
            if (Sprite_HasAnimation(&self->refill.sprite)) {
                if (SpriteMgr_IsAnimationFinished(&self->refill.sprite)) {
                    BtlSprite_Release(&self->refill);
                } else {
                    BtlSprite_Update(&self->refill);
                }
            }
            BtlSprite_Update(&self->flash);
            BtlSprite_Update(&self->bar);
            BtlSprite_Update(&self->frame);
            BtlSprite_Update(&self->actor.sprite);
            return 1;
        }
        case 2: {
            BtlBadge_Gauge*   self  = task->data;
            BattleBadgeActor* actor = &self->actor;
            s32               state;
            s32               posX;
            s32               posY;

            if (BtlBadgeActor_IsVisible(actor) == FALSE) {
                return 1;
            }
            if (actor->remaining != actor->total) {
                BtlSprite_SetAffineTransform(&self->bar, 0, FX_Divide(I2F(actor->remaining), I2F(actor->total)), FX32_ONE, 0);
            } else {
                BtlSprite_SetAffineTransform(&self->bar, 0, FX32_ONE, FX32_ONE, 0);
            }
            posX = F2Ix(actor->x);
            posY = F2Ix(actor->y);
            BtlSprite_SetPosition(&self->flash, posX, posY);
            BtlSprite_SetPosition(&self->bar, posX, posY);
            BtlSprite_SetPosition(&self->frame, posX, posY);
            BtlSprite_SetPosition(&self->actor.sprite, posX, posY);
            state = actor->state;
            if (BtlBadgeActor_IsLrModeActive(actor)) {
                if (state == 5) {
                    BtlSprite_Render(&self->flash);
                } else {
                    BtlSprite_Render(&self->bar);
                    BtlSprite_Render(&self->frame);
                }
                BtlSprite_Render(&self->actor.sprite);
            } else {
                if (state == 5) {
                    BtlSprite_RenderTranslucent(&self->flash, 8);
                } else {
                    BtlSprite_RenderTranslucent(&self->bar, 8);
                    BtlSprite_RenderTranslucent(&self->frame, 8);
                }
                BtlSprite_RenderTranslucent(&self->actor.sprite, 8);
            }
            if (Sprite_HasAnimation(&self->refill.sprite)) {
                BtlSprite_SetPosition(&self->refill, posX, posY);
                if (BtlBadgeActor_IsLrModeActive(actor)) {
                    BtlSprite_Render(&self->refill);
                } else {
                    BtlSprite_RenderTranslucent(&self->refill, 8);
                }
            }
            return 1;
        }
        case 3: {
            BtlBadge_Gauge*   self  = task->data;
            BattleBadgeActor* actor = &self->actor;

            BtlSprite_Release(&self->flash);
            BtlSprite_Release(&self->bar);
            BtlSprite_Release(&self->frame);
            BtlSprite_Release(&self->actor.sprite);
            BtlBadgeActor_ReleaseEffect(actor);
            return 1;
        }
    }
}
