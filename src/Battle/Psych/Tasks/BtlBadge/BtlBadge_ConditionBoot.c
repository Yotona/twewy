#include "Battle/Core/BtlDebug.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Psych/BtlBadgeActor.h"
#include "Battle/Psych/BtlBadgeMgr.h"
#include "Battle/Psych/Tasks/BtlBadge.h"
#include "Engine/EasyTask.h"
#include "FixedPoint.h"

#include <nitro/mi/cpumem.h>

typedef struct BtlBadge_ConditionBoot {
    /* 0x000 */ BattleBadgeActor* actor;
    /* 0x004 */ BOOL              booted;
    /* 0x008 */ s32               bootType; // the pin's boot or reboot type
    /* 0x00C */ BattleSprite      badge;
} BtlBadge_ConditionBoot;                   // Size: 0x6C

typedef struct BtlBadge_ConditionBoot_Args {
    /* 0x0 */ BattleBadgeActor* actor;
    /* 0x4 */ s32               bootType;
} BtlBadge_ConditionBoot_Args; // Size: 0x8

static s32 BtlBadge_ConditionBoot_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlBadge_ConditionBoot = {"Tsk_BtlBadge_ConditionBoot", BtlBadge_ConditionBoot_RunTask,
                                                      sizeof(BtlBadge_ConditionBoot)};

void BtlBadge_ConditionBoot_Spawn(BattleBadgeActor* actor, s32 bootType) {
    BtlBadge_ConditionBoot_Args args;

    args.bootType = bootType;
    args.actor    = actor;
    EasyTask_CreateTask(&gBattle->commonPool, &Tsk_BtlBadge_ConditionBoot, NULL, 0, NULL, &args);
}

// Nonmatching: switch layout
static s32 BtlBadge_ConditionBoot_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    switch (stage) {
        default:
        case 0: {
            BtlBadge_ConditionBoot*      self   = task->data;
            BtlBadge_ConditionBoot_Args* params = args;
            BattleSpriteAnimation        anim;

            MI_CpuSet(self, 0, sizeof(*self));
            self->actor    = params->actor;
            self->bootType = params->bootType;
            self->booted   = FALSE;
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
            BtlSprite_Load(&self->badge, &anim);
            BtlSprite_SetAnim(&self->badge, 23, 0);
            BtlSprite_SetPriority(&self->badge, 0);
            BtlSprite_SetSortKey(&self->badge, I2F(1011));
            return 1;
        }
        case 1: {
            BtlBadge_ConditionBoot* self = task->data;
            BattleBadgeActor*       slots[6];

            if (gBattle->specialFreeze || (gBattle->flags & (BATTLE_FLAG_SPECIAL | BATTLE_FLAG_FEAT)) ||
                (gBattle->flags & BATTLE_FLAG_ACTORS_FROZEN))
            {
                return 1;
            }
            switch (self->actor->state) {
                default:
                case 0:
                case 1:
                case 2:
                case 3:
                    break;
                case 4:
                case 5:
                    return 0;
            }
            if (self->booted == FALSE) {
                if (gBattle->state == BATTLE_STATE_FIGHT) {
                    BOOL ready = self->bootType == 2 && BtlPsyMgr_IsGroupComplete(slots, 6, &self->actor->effect, 0);

                    if (ready) {
                        BtlSe_Play(SEIDX_SE_PSY_FULL);
                        BtlBadgeActor_Request(self->actor, 3);
                        return 0;
                    }
                }
            }
            BtlSprite_Update(&self->badge);
            return 1;
        }
        case 2: {
            BtlBadge_ConditionBoot* self = task->data;
            BattleBadgeActor*       actor;
            s32                     posX;
            s32                     posY;

            if (BtlDebug_GetSetting(BTL_DEBUG_SETTING_MODE) == BTL_DEBUG_MODE_PLAYER_ONLY) {
                return 1;
            }
            if ((gBattle->flags & (BATTLE_FLAG_SPECIAL | BATTLE_FLAG_FEAT)) || gBattle->specialFreeze) {
                return 1;
            }
            actor = self->actor;
            posX  = F2Ix(actor->x);
            posY  = F2Ix(actor->y);
            BtlSprite_SetPosition(&actor->sprite, posX, posY);
            BtlSprite_SetPosition(&self->badge, posX, posY);
            BtlSprite_Render(&actor->sprite);
            BtlSprite_Render(&self->badge);
            return 1;
        }
        case 3: {
            BtlBadge_ConditionBoot* self = task->data;

            BtlSprite_Release(&self->badge);
            return 1;
        }
    }
}
