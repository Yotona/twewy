#include "Battle/Psych/Tasks/BtlBadge.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Psych/BtlBadgeActor.h"
#include "Battle/Psych/BtlBadgeMgr.h"
#include "Engine/EasyTask.h"
#include "FixedPoint.h"

#include <nitro/mi/cpumem.h>

typedef struct BtlBadge {
    /* 0x000 */ BattleBadgeActor actor;
    /* 0x114 */ BattleSprite     flash; // shown while the badge fades out
} BtlBadge;                             // Size: 0x174

static s32 BtlBadge_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlBadge = {"Tsk_BtlBadge", BtlBadge_RunTask, sizeof(BtlBadge)};

void BtlBadge_Spawn(BattleBadgeSpawn* spawn) {
    BattleBadgeSpawn* args = spawn;

    EasyTask_CreateTask(&gBattle->commonPool, &Tsk_BtlBadge, NULL, 0, NULL, &args);
}

// Nonmatching: regswap, instruction reordering
static s32 BtlBadge_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    switch (stage) {
        default:
        case 0: {
            BtlBadge*             self = task->data;
            BattleSpriteAnimation anim;

            MI_CpuSet(self, 0, sizeof(*self));
            BtlBadgeActor_Init(&self->actor, *(BattleBadgeSpawn**)args);
            BtlSprite_InitAnim(&anim.anim, 2, &Iden_BtlBadgeEffect);
            anim.anim.bits_10_11 = 0;
            anim.anim.unk_1C     = 3;
            anim.anim.animIndex  = 1;
            anim.anim.unk_28     = 3;
            anim.anim.unk_20     = 4;
            anim.animTable       = NULL;
            anim.anim.unk_18     = 2;
            anim.anim.unk_26     = 2;
            anim.anim.packIndex  = 1;
            BtlSprite_Load(&self->flash, &anim);
            BtlSprite_SetAnim(&self->flash, 21, 0);
            BtlSprite_SetPriority(&self->flash, 0);
            BtlSprite_SetSortKey(&self->flash, I2F(1010));
            return 1;
        }
        case 1: {
            BtlBadge* self = task->data;

            if (gBattle->specialFreeze || (gBattle->flags & (BATTLE_FLAG_SPECIAL | BATTLE_FLAG_FEAT)) ||
                (gBattle->flags & BATTLE_FLAG_ACTORS_FROZEN))
            {
                return 1;
            }
            BtlBadgeActor_RunRequest(&self->actor);
            BtlBadgeActor_UpdateEffect(&self->actor);
            BtlSprite_Update(&self->flash);
            BtlSprite_Update(&self->actor.sprite);
            return 1;
        }
        case 2: {
            BtlBadge* self = task->data;
            s32       posX;
            s32       posY;

            if (BtlBadgeActor_IsVisible(&self->actor) == 0) {
                return 1;
            }
            posX = F2Ix(self->actor.x);
            posY = F2Ix(self->actor.y);
            BtlSprite_SetPosition(&self->flash, posX, posY);
            BtlSprite_SetPosition(&self->actor.sprite, posX, posY);
            if (BtlBadgeActor_IsLrModeActive(&self->actor)) {
                if (self->actor.state == 5) {
                    BtlSprite_Render(&self->flash);
                }
                BtlSprite_Render(&self->actor.sprite);
            } else {
                if (self->actor.state == 5) {
                    BtlSprite_RenderTranslucent(&self->flash, 8);
                }
                BtlSprite_RenderTranslucent(&self->actor.sprite, 8);
            }
            return 1;
        }
        case 3: {
            BtlBadge* self = task->data;

            BtlSprite_Release(&self->flash);
            BtlSprite_Release(&self->actor.sprite);
            BtlBadgeActor_ReleaseEffect(&self->actor);
            return 1;
        }
    }
}
