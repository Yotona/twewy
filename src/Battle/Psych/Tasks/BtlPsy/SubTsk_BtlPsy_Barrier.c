#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Psych/BtlMic.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Battle/Tasks/BtlPop.h"
#include "Engine/EasyTask.h"
#include "SndMgr.h"
#include "SndMgrSeIdx.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyBarrier {
    /* 0x000 */ BattlePsychBarrierSpawn spawn;
    /* 0x00C */ s32                     animationKind;
    /* 0x010 */ BattleSprite            sprites[4];
    /* 0x190 */ OamAffineParam          affine;
    /* 0x1A0 */ s32                     unk_1A0;
    /* 0x1A4 */ s32                     cooldown;
    /* 0x1A8 */ s32                     phase;
} BtlPsyBarrier; // Size: 0x1AC

static const s32 SubTsk_BtlPsy_Barrier_Anims[4];

static const TaskHandle SubTsk_BtlPsy_Barrier;
static void             SubTsk_BtlPsy_Barrier_UpdateAnim(BtlPsyBarrier* barrier);
static void             SubTsk_BtlPsy_Barrier_PlayBlock(BtlPsyBarrier* barrier);
static void             SubTsk_BtlPsy_Barrier_Heal(BattlePsych* effect, s32 percent);

void SubTsk_BtlPsy_Barrier_CreateTask(BattlePsych* effect, s32 mode, s32 kind) {
    BattlePsychBarrierSpawn args;

    args.effect = effect;
    args.mode   = mode;
    args.kind   = kind;
    BtlPsyUtil_CreateTask(&SubTsk_BtlPsy_Barrier, &args);
}

// Nonmatching: register allocation and affine-render loop scheduling differ.
static s32 SubTsk_BtlPsy_Barrier_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsychBarrierSpawn* arg = args;
    BtlPsyBarrier*           barrier;

    switch (stage) {
        default:
        case 0: {
            BattleActor* player;
            barrier = task->data;
            player  = BtlPsyUtil_GetPlayer();
            MI_CpuSet(barrier, 0, sizeof(*barrier));
            barrier->spawn.effect  = arg->effect;
            barrier->spawn.mode    = arg->mode;
            barrier->spawn.kind    = arg->kind;
            barrier->animationKind = arg->kind;
            barrier->phase         = 0;
            if (barrier->animationKind == 2 && barrier->spawn.effect->index == 1) {
                barrier->animationKind = 3;
            }
            barrier->spawn.effect->unk_0A++;
            BtlPsyAnim_Load(&barrier->sprites[2], 2, 1, SubTsk_BtlPsy_Barrier_Anims[barrier->animationKind], 0);
            BtlPsyAnim_Load(&barrier->sprites[0], 2, 1, SubTsk_BtlPsy_Barrier_Anims[barrier->animationKind], 0);
            BtlPsyAnim_Load(&barrier->sprites[3], 2, 1, SubTsk_BtlPsy_Barrier_Anims[barrier->animationKind], 0);
            BtlPsyAnim_Load(&barrier->sprites[1], 2, 1, SubTsk_BtlPsy_Barrier_Anims[barrier->animationKind] + 1, 0);
            BtlSprite_SetAnim(&barrier->sprites[1], 1, 1);
            switch (barrier->spawn.mode) {
                case 0:
                    BtlPsyUtil_SetCasting(1);
                    break;
                case 1:
                    BtlPsyUtil_SetCasting(0);
                    break;
            }
            BtlPsyUtil_KeepFacing();
            switch (barrier->spawn.kind) {
                case 0:
                    BtlSe_PlayAtMainX(178, player->position.x);
                    break;
                case 2:
                    BtlSe_PlayAtMainX(148, player->position.x);
                    break;
                case 1:
                    BtlSe_PlayAtMainX(176, player->position.x);
                    barrier->cooldown = 0;
                    break;
            }
            return 1;
        }
        case 1: {
            BtlPsyBarrier* barrier = task->data;
            BattleActor*   player  = BtlPsyUtil_GetPlayer();
            BattleTouch*   touch   = BtlPsyUtil_GetTouch();
            s32            active  = 1;
            BtlPsyMgr_StartUseFlash(barrier->spawn.effect);
            BtlPsyUtil_ShieldPlayer();
            SubTsk_BtlPsy_Barrier_UpdateAnim(barrier);
            switch (barrier->spawn.kind) {
                case 0:
                    if (BtlPsyUtil_AttackAt(&barrier->spawn.effect->streak, 354, player->position.x, player->position.y,
                                            player->position.z, 0, 0) == 1)
                    {
                        SubTsk_BtlPsy_Barrier_PlayBlock(barrier);
                    }
                    break;
                case 1:
                    if (barrier->cooldown > 0) {
                        barrier->cooldown--;
                    } else {
                        barrier->cooldown = barrier->spawn.effect->params[1];
                        SubTsk_BtlPsy_Barrier_Heal(barrier->spawn.effect, barrier->spawn.effect->params[0]);
                    }
                    break;
                case 2: {
                    s32 attackId = barrier->animationKind == 2 ? 355 : 356;
                    if (attackId == 356 && BtlMic_HasFullPinSet()) {
                        attackId = 357;
                    }
                    if (BtlPsyUtil_AttackAt(&barrier->spawn.effect->streak, (u16)attackId, player->position.x,
                                            player->position.y, player->position.z, 0, 0) == 1)
                    {
                        SubTsk_BtlPsy_Barrier_PlayBlock(barrier);
                        SubTsk_BtlPsy_Barrier_Heal(barrier->spawn.effect, barrier->spawn.effect->params[0]);
                    }
                    break;
                }
            }
            switch (barrier->spawn.mode) {
                case 0:
                    if (BtlPsyMgr_UseOnce(barrier->spawn.effect) == FALSE || BtlPsyUtil_ShouldStop(barrier->spawn.effect) ||
                        BtlTouch_IsGesture(BTL_TOUCH_GESTURE_DRAG) == FALSE || touch->held != BtlPsyUtil_GetPlayer())
                    {
                        active = 0;
                    }
                    break;
                case 1:
                    if (BtlPsyMgr_UseOnce(barrier->spawn.effect) == FALSE || BtlPsyUtil_ShouldStop(barrier->spawn.effect) ||
                        BtlTouch_IsGesture(BTL_TOUCH_GESTURE_DRAG) == FALSE || touch->held != BtlPsyUtil_GetPlayer())
                    {
                        active = 0;
                    }
                    break;
            }
            for (s32 i = 0; i < 4; i++) {
                BtlSprite_Update(&barrier->sprites[i]);
            }
            return active;
        }
        case 2: {
            BtlPsyBarrier* barrier   = task->data;
            BattleActor*   player    = BtlPsyUtil_GetPlayer();
            s32            flip      = player->isFlipped == 0;
            barrier->affine.rotation = 0;
            barrier->affine.scaleX   = flip ? -0x1000 : 0x1000;
            barrier->affine.scaleY   = 0x1000;
            barrier->affine.unk_0C   = 0;
            barrier->affine.unk_0E   = 0;
            for (s32 i = 0; i < 4; i++) {
                BtlSprite_SetPosition(&barrier->sprites[i], player->screenX, player->screenY);
                BtlSprite_SetSortKey(&barrier->sprites[i], 0x384000 + (i << 12));
                BtlSprite_SetFlip(&barrier->sprites[i], flip);
                barrier->sprites[i].sprite.unk_0A.unk_00 = 1;
                barrier->sprites[i].affine               = &barrier->affine;
                if (i == 0 || i == 2) {
                    BtlSprite_RenderTranslucent(&barrier->sprites[i], 16);
                } else {
                    BtlSprite_Render(&barrier->sprites[i]);
                }
            }
            return 1;
        }
        case 3:
            barrier = task->data;
            for (s32 i = 0; i < 4; i++) {
                BtlSprite_Release(&barrier->sprites[i]);
            }
            switch (barrier->spawn.mode) {
                case 0:
                    BtlPsyUtil_SetCasting(0);
                    break;
                case 1:
                    break;
            }
            barrier->spawn.effect->unk_0A--;
            return 1;
    }
}

static void SubTsk_BtlPsy_Barrier_UpdateAnim(BtlPsyBarrier* barrier) {
    BattleActor* player = BtlPsyUtil_GetPlayer();

    if (barrier->phase == 0) {
        if (SpriteMgr_IsAnimationFinished(&barrier->sprites[1].sprite) == 0) {
            return;
        }
        barrier->phase = 1;
        BtlSprite_SetAnim(&barrier->sprites[1], 2, 0);
        BtlSprite_SetAnim(&barrier->sprites[2], 1, 0);
        BtlSprite_SetAnim(&barrier->sprites[0], 3, 0);
        BtlSprite_SetAnim(&barrier->sprites[3], 5, 1);
        return;
    }
    if (SpriteMgr_IsAnimationFinished(&barrier->sprites[2].sprite)) {
        BtlSprite_SetAnim(&barrier->sprites[2], 1, 0);
    }
    if (SpriteMgr_IsAnimationFinished(&barrier->sprites[0].sprite)) {
        BtlSprite_SetAnim(&barrier->sprites[0], 3, 0);
    }
    if (SpriteMgr_IsAnimationFinished(&barrier->sprites[3].sprite) == 0) {
        return;
    }
    BtlSprite_SetAnim(&barrier->sprites[3], 5, 1);
    BtlSprite_Restart(&barrier->sprites[3]);
    switch (barrier->spawn.kind) {
        case 0:
            BtlSe_PlayAtMainX(179, player->position.x);
            break;
        case 1:
            BtlSe_PlayAtMainX(177, player->position.x);
            break;
        case 2:
            BtlSe_PlayAtMainX(149, player->position.x);
            break;
    }
}

static void SubTsk_BtlPsy_Barrier_PlayBlock(BtlPsyBarrier* barrier) {
    BtlPsyUtil_GetPlayer();
    if (barrier->phase == 0) {
        return;
    }
    BtlSprite_SetAnim(&barrier->sprites[2], 2, 1);
    BtlSprite_Restart(&barrier->sprites[2]);
    BtlSprite_SetAnim(&barrier->sprites[0], 4, 1);
    BtlSprite_Restart(&barrier->sprites[0]);
    BtlSprite_SetAnim(&barrier->sprites[3], 6, 1);
    BtlSprite_Restart(&barrier->sprites[3]);
}

static void SubTsk_BtlPsy_Barrier_Heal(BattlePsych* effect, s32 percent) {
    BattleActor* player = BtlPsyUtil_GetPlayer();
    s32          amount = gBattle->teamMaxHp * percent / 100;

    SndMgr_PlaySEWithPan(SEIDX_SE_BOY_RECOVER_DRINK, BtlStage_ToScreenX(0, player->position.x));
    BtlPsy_Heal_PlayEffect(effect, player);
    BtlPop_Num_Spawn(2, amount, player, 1);
    BtlMgr_AddTeamHp(0, (s16)amount);
}

static char             SubTsk_BtlPsy_Barrier_TaskName[24] = "SubTsk_BtlPsy_Barrier";
static const TaskHandle SubTsk_BtlPsy_Barrier              = {SubTsk_BtlPsy_Barrier_TaskName, SubTsk_BtlPsy_Barrier_RunTask,
                                                              sizeof(BtlPsyBarrier)};
static const s32        SubTsk_BtlPsy_Barrier_Anims[4]     = {131, 133, 135, 137};
