#include "Battle/Core/BtlDebug.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Psych/BtlBadgeActor.h"
#include "Battle/Psych/BtlBadgeMgr.h"
#include "Battle/Psych/Tasks/BtlBadge.h"
#include "Engine/EasyTask.h"
#include "FixedPoint.h"

#include <nitro/fx.h>
#include <nitro/mi/cpumem.h>

typedef struct BtlBadge_TimeBoot {
    /* 0x000 */ BattleBadgeActor* actor;
    /* 0x004 */ s32               unk_004;
    /* 0x008 */ s16               total; // the full boot time, in frames
    /* 0x00A */ s16               unk_00A;
    /* 0x00C */ BattleSprite      frame;
    /* 0x06C */ BattleSprite      dial; // switches to its second animation at half time
    /* 0x0CC */ BattleSprite      hand; // turned by the share of the boot time left
    /* 0x12C */ BOOL              halfway;
} BtlBadge_TimeBoot;                    // Size: 0x130

typedef struct BtlBadge_TimeBoot_Args {
    /* 0x0 */ BattleBadgeActor* actor;
    /* 0x4 */ s16               duration;
    /* 0x6 */ s16               total;
} BtlBadge_TimeBoot_Args; // Size: 0x8

static s32 BtlBadge_TimeBoot_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlBadge_TimeBoot = {"Tsk_BtlBadge_TimeBoot", BtlBadge_TimeBoot_RunTask,
                                                 sizeof(BtlBadge_TimeBoot)};

void BtlBadge_TimeBoot_Spawn(BattleBadgeActor* actor, s32 duration, s32 total) {
    BtlBadge_TimeBoot_Args args;

    args.actor    = actor;
    args.duration = duration;
    args.total    = total;
    EasyTask_CreateTask(&gBattle->commonPool, &Tsk_BtlBadge_TimeBoot, NULL, 0, NULL, &args);
}

// Nonmatching: flag test codegen
static s32 BtlBadge_TimeBoot_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    switch (stage) {
        default:
        case 0: {
            BtlBadge_TimeBoot*      self   = task->data;
            BtlBadge_TimeBoot_Args* params = args;
            BattleSpriteAnimation   anim;

            MI_CpuSet(self, 0, sizeof(*self));
            self->actor            = params->actor;
            self->actor->bootTimer = params->duration;
            self->total            = params->total;
            self->halfway          = FALSE;
            self->unk_004          = 0;
            BtlSprite_InitAnim(&anim.anim, 2, &Iden_BtlBadgeEffect);
            anim.anim.bits_10_11 = 0;
            anim.anim.unk_1C     = 3;
            anim.anim.unk_28     = 1;
            anim.anim.unk_20     = 4;
            anim.animTable       = NULL;
            anim.anim.unk_18     = 2;
            anim.anim.unk_26     = 1;
            anim.anim.packIndex  = 1;
            anim.anim.animIndex  = 1;
            BtlSprite_Load(&self->frame, &anim);
            BtlSprite_SetAnim(&self->frame, 0, 0);
            BtlSprite_SetPriority(&self->frame, 0);
            BtlSprite_SetSortKey(&self->frame, I2F(1013));
            BtlSprite_Load(&self->dial, &anim);
            BtlSprite_SetAnim(&self->dial, 2, 0);
            BtlSprite_SetPriority(&self->dial, 0);
            BtlSprite_SetSortKey(&self->dial, I2F(1012));
            BtlSprite_Load(&self->hand, &anim);
            BtlSprite_SetAnim(&self->hand, 1, 0);
            BtlSprite_SetPriority(&self->hand, 0);
            BtlSprite_SetSortKey(&self->hand, I2F(1011));
            return 1;
        }
        case 1: {
            BtlBadge_TimeBoot* self = task->data;

            if (gBattle->specialFreeze || (gBattle->flags & (BATTLE_FLAG_SPECIAL | BATTLE_FLAG_FEAT)) ||
                (gBattle->flags & BATTLE_FLAG_ACTORS_FROZEN))
            {
                return 1;
            }
            switch (self->actor->state) {
                case 0:
                    break;
                case 1:
                    break;
                case 2:
                    break;
                case 3:
                    break;
                case 4:
                case 5:
                    return 0;
            }
            if (self->unk_004 == 0) {
                if (gBattle->state == BATTLE_STATE_FIGHT) {
                    self->actor->bootTimer = self->actor->bootTimer - 1;
                }
                if (self->halfway == FALSE && self->actor->bootTimer < self->total / 2) {
                    self->halfway = TRUE;
                    BtlSprite_SetAnim(&self->dial, 3, 0);
                }
                if (self->actor->bootTimer < 0) {
                    BtlSe_Play(SEIDX_SE_PSY_FULL);
                    BtlBadgeActor_Request(self->actor, 3);
                    return 0;
                }
            }
            BtlSprite_Update(&self->frame);
            BtlSprite_Update(&self->dial);
            BtlSprite_Update(&self->hand);
            return 1;
        }
        case 2: {
            BtlBadge_TimeBoot* self = task->data;
            s32                ratio;
            s32                posX;
            s32                posY;

            if (BtlDebug_GetSetting(BTL_DEBUG_SETTING_MODE) == BTL_DEBUG_MODE_PLAYER_ONLY) {
                return 1;
            }
            if ((gBattle->flags & (BATTLE_FLAG_SPECIAL | BATTLE_FLAG_FEAT)) || gBattle->specialFreeze) {
                return 1;
            }
            ratio = FX_Divide(I2F(self->actor->bootTimer), I2F(self->total));
            BtlSprite_SetAffineTransform(&self->hand, (u16)FX_Mul(ratio, 0x10000), FX32_ONE, FX32_ONE, 0);
            posX = F2Ix(self->actor->x);
            posY = F2Ix(self->actor->y);
            BtlSprite_SetPosition(&self->frame, posX, posY);
            BtlSprite_SetPosition(&self->dial, posX, posY);
            BtlSprite_SetPosition(&self->hand, posX, posY);
            BtlSprite_Render(&self->frame);
            BtlSprite_Render(&self->dial);
            BtlSprite_Render(&self->hand);
            return 1;
        }
        case 3: {
            BtlBadge_TimeBoot* self = task->data;

            BtlSprite_Release(&self->frame);
            BtlSprite_Release(&self->dial);
            BtlSprite_Release(&self->hand);
            return 1;
        }
    }
}
