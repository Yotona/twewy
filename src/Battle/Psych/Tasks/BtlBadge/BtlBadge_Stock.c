#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Psych/BtlBadgeActor.h"
#include "Battle/Psych/BtlBadgeMgr.h"
#include "Battle/Psych/Tasks/BtlBadge.h"
#include "Engine/EasyTask.h"
#include "FixedPoint.h"
#include "SpriteMgr.h"

#include <nitro/mi/cpumem.h>

typedef struct BtlBadge_Stock {
    /* 0x000 */ BattleBadgeActor actor;
    /* 0x114 */ BattleSprite     count;  // the remaining uses
    /* 0x174 */ BattleSprite     flash;  // shown while the badge fades out
    /* 0x1D4 */ BattleSprite     refill; // plays once when the uses refill during the fight
    /* 0x234 */ s16              shownCount;
    /* 0x236 */ u8               unk_236[2];
} BtlBadge_Stock; // Size: 0x238

static s32 BtlBadge_Stock_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlBadge_Stock = {"Tsk_BtlBadge_Stock", BtlBadge_Stock_RunTask, sizeof(BtlBadge_Stock)};

void BtlBadge_Stock_Spawn(BattleBadgeSpawn* spawn) {
    BattleBadgeSpawn* args = spawn;

    EasyTask_CreateTask(&gBattle->commonPool, &Tsk_BtlBadge_Stock, NULL, 0, NULL, &args);
}

/// Shows `count` remaining uses.
static void BtlBadge_Stock_ShowCount(BtlBadge_Stock* self, s16 count) {
    BtlSprite_SetAnim(&self->count, (u16)(count + 10), 0);
    self->shownCount = count;
}

// Nonmatching: regswap
static s32 BtlBadge_Stock_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    switch (stage) {
        default:
        case 0: {
            BtlBadge_Stock*       self  = task->data;
            BattleBadgeActor*     actor = &self->actor;
            BattleSpriteAnimation anim;

            MI_CpuSet(self, 0, sizeof(*self));
            BtlBadgeActor_Init(actor, *(BattleBadgeSpawn**)args);
            BtlSprite_InitAnim(&anim.anim, 2, &Iden_BtlBadgeEffect);
            anim.anim.bits_10_11 = 0;
            anim.anim.unk_18     = 2;
            anim.animTable       = NULL;
            anim.anim.unk_20     = 4;
            anim.anim.unk_26     = 2;
            anim.anim.unk_28     = 3;
            anim.anim.unk_1C     = 3;
            anim.anim.animIndex  = 11;
            anim.anim.packIndex  = 1;
            BtlSprite_Load(&self->count, &anim);
            BtlSprite_SetPriority(&self->count, 0);
            BtlSprite_SetSortKey(&self->count, I2F(1001));
            BtlSprite_Load(&self->flash, &anim);
            BtlSprite_SetAnim(&self->flash, 21, 0);
            BtlSprite_SetPriority(&self->flash, 0);
            BtlSprite_SetSortKey(&self->flash, I2F(1010));
            BtlBadge_Stock_ShowCount(self, actor->remaining);
            return 1;
        }
        case 1: {
            BtlBadge_Stock*   self  = task->data;
            BattleBadgeActor* actor = &self->actor;
            s32               request;

            if (gBattle->specialFreeze || (gBattle->flags & (BATTLE_FLAG_SPECIAL | BATTLE_FLAG_FEAT)) ||
                (gBattle->flags & BATTLE_FLAG_ACTORS_FROZEN))
            {
                return 1;
            }
            request = BtlBadgeActor_RunRequest(actor);
            if (request == 3 || request == 7) {
                BtlBadge_Stock_ShowCount(self, actor->remaining);
                if (gBattle->state == BATTLE_STATE_FIGHT) {
                    BattleSpriteAnimation anim;

                    BtlSprite_InitAnim(&anim.anim, 2, &Iden_BtlBadgeEffect);
                    anim.anim.bits_10_11 = 0;
                    anim.anim.unk_1C     = 3;
                    anim.anim.animIndex  = 1;
                    anim.anim.unk_28     = 1;
                    anim.anim.unk_20     = 4;
                    anim.animTable       = NULL;
                    anim.anim.unk_18     = 2;
                    anim.anim.unk_26     = 3;
                    anim.anim.packIndex  = 1;
                    BtlSprite_Load(&self->refill, &anim);
                    BtlSprite_SetAnim(&self->refill, 22, 1);
                    BtlSprite_SetPriority(&self->refill, 0);
                    BtlSprite_SetSortKey(&self->refill, I2F(1010));
                }
            }
            BtlBadgeActor_UpdateEffect(actor);
            switch (self->actor.state) {
                case 0:
                    break;
                case 1:
                    break;
                case 2:
                    break;
                case 3:
                    if (self->shownCount != actor->remaining) {
                        BtlBadge_Stock_ShowCount(self, actor->remaining);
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
            BtlSprite_Update(&self->count);
            BtlSprite_Update(&self->actor.sprite);
            return 1;
        }
        case 2: {
            BtlBadge_Stock*   self  = task->data;
            BattleBadgeActor* actor = &self->actor;
            s32               posY;
            s32               posX;

            if (BtlBadgeActor_IsVisible(actor) == FALSE) {
                return 1;
            }
            posX = F2Ix(actor->x);
            posY = F2Ix(actor->y);
            BtlSprite_SetPosition(&self->flash, posX, posY);
            BtlSprite_SetPosition(&self->count, posX, posY);
            BtlSprite_SetPosition(&self->actor.sprite, posX, posY);
            if (BtlBadgeActor_IsLrModeActive(actor)) {
                if (actor->state == 5) {
                    BtlSprite_Render(&self->flash);
                } else {
                    BtlSprite_Render(&self->count);
                }
                BtlSprite_Render(&self->actor.sprite);
            } else {
                if (actor->state == 5) {
                    BtlSprite_RenderTranslucent(&self->flash, 8);
                } else {
                    BtlSprite_RenderTranslucent(&self->count, 8);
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
            BtlBadge_Stock*   self  = task->data;
            BattleBadgeActor* actor = &self->actor;

            BtlSprite_Release(&self->flash);
            BtlSprite_Release(&self->count);
            BtlSprite_Release(&self->actor.sprite);
            BtlBadgeActor_ReleaseEffect(actor);
            return 1;
        }
    }
}
