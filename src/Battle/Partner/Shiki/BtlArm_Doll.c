#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Partner/Shiki.h"
#include "Battle/Psych/BtlAbility.h"
#include "Battle/Tasks/BtlEff.h"
#include "Engine/EasyTask.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/Sound/SndMgr.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "Field/FieldRegion.h"
#include "SpriteMgr.h"

typedef struct BtlArm_Doll {
    /* 0x000 */ BattleActor       actor;
    /* 0x07C */ BattleSprite      unk_07C;
    /* 0x0DC */ BattleSprite      unk_0DC;
    /* 0x13C */ s16               unk_13C;
    /* 0x13E */ char              unk_13E[0x140 - 0x13E];
    /* 0x140 */ s32               unk_140;
    /* 0x144 */ s32               unk_144;
    /* 0x148 */ BattleEnemyActor* unk_148;
    /* 0x14C */ u16*              unk_14C;
    /* 0x150 */ s16               unk_150;
    /* 0x152 */ char              unk_152[0x154 - 0x152];
    /* 0x154 */ s32               unk_154;
    /* 0x158 */ s32               unk_158;
    /* 0x15C */ s32               unk_15C;
    /* 0x160 */ s32               unk_160;
    /* 0x164 */ s32               unk_164;
    /* 0x168 */ s32               unk_168;
    /* 0x16C */ char              unk_16C[0x174 - 0x16C];
    /* 0x174 */ s32               unk_174;
    /* 0x178 */ void (*unk_178)(struct BtlArm_Doll*);
    /* 0x17C */ s16 unk_17C;
    /* 0x17E */ s16 unk_17E;
} BtlArm_Doll; // Size: 0x180

void func_ov004_020e9754(BtlArm_Doll* doll);
void func_ov004_020e97f8(BtlArm_Doll* doll);
void func_ov004_020e9a34(BtlArm_Doll* doll);
void func_ov004_020e9b54(BtlArm_Doll* doll);
void func_ov004_020e9ce0(BtlArm_Doll* doll);
void func_ov004_020e9eac(BtlArm_Doll* doll);
void func_ov004_020ea1ac(BtlArm_Doll* doll);
void func_ov004_020ea304(BtlArm_Doll* doll);
s32  func_ov004_020ea5cc(TaskPool* pool, Task* task, void* args, s32 stage);

static const BattleSpriteAnim data_ov004_020f01d0[17] = {
    {0x27, 0x29, 0x28, 0},
    {0x2A, 0x2C, 0x2B, 0},
    {0x2A, 0x2C, 0x2B, 4},
    {0x2A, 0x2C, 0x2B, 1},
    {0x2A, 0x2C, 0x2B, 2},
    {0x2A, 0x2C, 0x2B, 3},
    {0x30, 0x32, 0x31, 0},
    {0x30, 0x32, 0x31, 1},
    {0x30, 0x32, 0x31, 2},
    {0x36, 0x38, 0x37, 0},
    {0x36, 0x38, 0x37, 0},
    {0x3C, 0x3E, 0x3D, 0},
    {0x3C, 0x3E, 0x3D, 1},
    {0x3C, 0x3E, 0x3D, 2},
    {0x3C, 0x3E, 0x3D, 3},
    {0x3C, 0x3E, 0x3D, 4},
    {0x3C, 0x3E, 0x3D, 5},
};

const TaskHandle Tsk_BtlArm_Doll = {"Tsk_BtlArm_Doll", func_ov004_020ea5cc, 0x180};

void func_ov004_020e927c(BtlArm_Doll* doll, void (*callback)(BtlArm_Doll*)) {
    doll->actor.zGravity = 0x400;
    doll->unk_178        = callback;
    doll->unk_17C        = 0;
    doll->unk_17E        = 0;
}

void func_ov004_020e929c(BtlArm_Doll* doll) {
    BattleActor* temp_r2 = gBattle->partner;
    if (doll->unk_15C != 0) {
        doll->actor.isFlipped = FALSE;
        doll->unk_140         = temp_r2->position.x + 0x10000;
        doll->unk_144         = temp_r2->position.y + 0x8000;
    } else {
        doll->actor.isFlipped = TRUE;
        doll->unk_140         = temp_r2->position.x - 0x10000;
        doll->unk_144         = temp_r2->position.y + 0x8000;
    }
}

s32 func_ov004_020e9304(BtlArm_Doll* doll, s32 arg1, s32 arg2) {
    s32 var_r2;
    u16 temp_lr = *doll->unk_14C;

    if (temp_lr != 0) {
        s32 var_r4     = 0;
        *doll->unk_14C = 0;
        if (gBattle->partner->isFlipped == FALSE) {
            var_r4 = 1;
        }
        doll->unk_15C = var_r4;
        doll->unk_158 = arg1;
        if (arg2 != 0) {
            doll->unk_150 = 0;
        }
    }
    switch (temp_lr) {
        case 7:
            func_ov004_020e927c(doll, func_ov004_020e97f8);
            return 1;
        case 3:
            doll->unk_15C = !doll->unk_15C;
            func_ov004_020e927c(doll, func_ov004_020ea304);
            return 1;
        case 1:
            doll->unk_154 = 0;
            func_ov004_020e927c(doll, func_ov004_020e9a34);
            return 1;
        case 2:
            doll->unk_154 = 1;
            if (doll->unk_158 == 0) {
                func_ov004_020e927c(doll, func_ov004_020e9a34);
            } else {
                func_ov004_020e927c(doll, func_ov004_020e9eac);
            }
            return 1;
        case 8:
            func_ov004_020e927c(doll, func_ov004_020ea1ac);
            return 1;
    }
    return 0;
}

void func_ov004_020e9430(BtlArm_Doll* doll) {
    BattleEnemyActor* var_r0;

    if (doll->unk_158 != 0) {
        var_r0 = BtlMgr_FindNearestTarget(doll->actor.position.x, doll->unk_15C, 1);
    } else {
        var_r0 = BtlMgr_FindNearestTarget(doll->actor.position.x, doll->unk_15C, 0);
        if (var_r0 == NULL) {
            var_r0 = BtlMgr_FindNearestTarget(doll->actor.position.x, doll->unk_15C, 1);
        }
    }
    if (var_r0 != NULL) {
        doll->unk_160 = var_r0->actor.position.x;
        doll->unk_164 = var_r0->actor.position.y;
        doll->unk_168 = (var_r0->actor.position.z - (var_r0->actor.centerHeight << 0xC));

        if (doll->unk_15C != 0) {
            doll->unk_160 += 0x10000;
        } else {
            doll->unk_160 -= 0x10000;
        }
    } else {
        doll->unk_160 = gBattle->partner->position.x;
        doll->unk_164 = doll->actor.position.y;
        doll->unk_168 = doll->actor.position.z;

        if (doll->unk_15C != 0) {
            doll->unk_160 -= 0x50000;
        } else {
            doll->unk_160 += 0x50000;
        }
    }

    // if (doll->unk_15C == 0) {
    //     doll->unk_160 = var_r1;
    // }
    doll->unk_148         = var_r0;
    gBattle->lockOnTarget = var_r0;
}

void func_ov004_020e951c(BtlArm_Doll* doll) {
    BtlArm_Doll* var_r4;

    s32 var_r5 = 0;
    s32 var_r6 = 0;
    s16 var_r7 = 0;

    var_r4 = BtlList_GetHead(&gBattle->enemiesSub);
    while (var_r4 != NULL) {
        if (BtlMgr_IsTargetOnSide((void*)var_r4, doll->unk_15C) != 0) {
            var_r5 += var_r4->actor.position.y;
            var_r6 += var_r4->actor.position.z - (var_r4->actor.centerHeight << 0xC);
            var_r7 += 1;
        }
        var_r4 = BtlList_GetNext((void*)&var_r4->unk_178);
    }

    doll->unk_160 = gBattle->partner->position.x;
    if (var_r7 > 0) {
        doll->unk_164 = var_r5 / var_r7;
        doll->unk_168 = var_r6 / var_r7;
    } else {
        doll->unk_164 = doll->actor.position.y;
        doll->unk_168 = doll->actor.position.z;
    }
}

s32 func_ov004_020e95ec(BtlArm_Doll* doll, u16 arg1, s32 arg2, s32 arg3) {
    s32 var_r5;
    if (doll->actor.isFlipped == 0) {
        var_r5 = doll->actor.position.x - (arg2 << 0xC);
    } else {
        var_r5 = doll->actor.position.x + (arg2 << 0xC);
    }
    s32 temp_r4 = doll->actor.position.z + (arg3 << 0xC);
    Vec vec     = *(const Vec*)BtlHit_GetAttackInfo(arg1);

    if (BtlAbility_IsActive(0x21) != 0) {
        vec.z = (vec.z & ~0xF80000) | ((u32)(BtlAbility_GetValue(0x21) << 0x1B) >> 8);
    }

    if (BtlHit_AttackAt((void*)&vec, &gBattle->partner->baseArgs, var_r5, doll->actor.position.y, temp_r4) ==
        BTL_HIT_RESULT_LANDED)
    {
        return 1;
    }
    return 0;
}

void func_ov004_020e9694(BtlArm_Doll* doll, s32 arg1, s32 arg2) {
    s32 var_r1;

    if (doll->actor.isFlipped == 0) {
        var_r1 = doll->actor.position.x - (arg1 << 0xC);
    } else {
        var_r1 = doll->actor.position.x + (arg1 << 0xC);
    }
    BtlEff_Splash_Spawn(1, var_r1, doll->actor.position.y, doll->actor.position.z + (arg2 << 0xC), 0x10, 0);
}

void func_ov004_020e96e0(BtlArm_Doll* doll) {
    doll->unk_15C = (gBattle->partner->isFlipped == FALSE);

    func_ov004_020e929c(doll);
    doll->actor.position.x = doll->unk_140;
    doll->actor.position.y = doll->unk_144;
    if (gBattle->state == BATTLE_STATE_FIGHT) {
        func_ov004_020e927c(doll, func_ov004_020e9754);
    }
}

void func_ov004_020e9754(BtlArm_Doll* doll) {
    if (doll->unk_17C == 0) {
#ifdef REGION_USA
        BattleActor* temp_ip = gBattle->partner;
        temp_ip->flags &= ~ACTOR_FLAG_UNK_18;
#endif

        doll->actor.flags &= ~ACTOR_FLAG_STAGGERED;
        *doll->unk_14C = 0;
        BtlSprite_SetAnimFromTable(&doll->unk_07C, 0, 0);
        doll->unk_17C++;
    }
    func_ov004_020e9304(doll, 0, 1);

    BattleActor* temp_r3 = gBattle->partner;
    BtlStage_SetCameraTarget(1, temp_r3->position.x, temp_r3->position.y, temp_r3->position.z);
}

void func_ov004_020e97f8(BtlArm_Doll* doll) {
    switch (doll->unk_17C) {
        case 0:
            if (doll->unk_17E == 0) {
                BtlSprite_SetAnimFromTable(&doll->unk_07C, 11, 1);
                doll->unk_17E++;
            }
            if (SpriteMgr_IsAnimationFinished(&doll->unk_07C.sprite) != 0) {
                doll->unk_17C++;
                doll->unk_17E = 0;
            }
            break;
        case 1:
            if (doll->unk_17E == 0) {
                BtlSprite_SetAnimFromTable(&doll->unk_07C, 12, 0);
                BtlActor_SetJumpDuration(&doll->actor, 58);
                doll->unk_17E = 29;
            }
            doll->unk_17E--;
            if (doll->unk_17E <= 0) {
                doll->unk_17C++;
                doll->unk_17E = 0;
            }
            break;
        case 2:
            if (doll->unk_17E == 0) {
                BtlSprite_SetAnimFromTable(&doll->unk_07C, 14, 1);
                doll->unk_17E = 4;
            }
            doll->actor.zVelocity = 0;
            doll->unk_17E--;
            if (doll->unk_17E <= 0) {
                doll->unk_17C++;
                doll->unk_17E = 0;
            }
            break;
        case 3:
            if (doll->unk_17E == 0) {
                BtlSprite_SetAnimFromTable(&doll->unk_07C, 15, 0);
                doll->unk_17E++;
            }
            if (doll->actor.position.z >= 0) {
                doll->unk_17C++;

                doll->unk_17E = 0;
            }
            break;
        case 4:
            if (doll->unk_17E == 0) {
                BtlSprite_SetAnimFromTable(&doll->unk_07C, 16, 1);
                doll->unk_17E++;
            }
            if (SpriteMgr_IsAnimationFinished(&doll->unk_07C.sprite) != 0) {
                func_ov004_020e927c(doll, func_ov004_020e9754);
            }
            break;
    }
    if (doll->unk_17C == 2) {
        func_ov004_020e9304(doll, 1, 1);
    }

    BattleActor* temp_r3 = gBattle->partner;
    BtlStage_SetCameraTarget(1, temp_r3->position.x, temp_r3->position.y, temp_r3->position.z);
}

void func_ov004_020e9a34(BtlArm_Doll* doll) {
    doll->actor.zVelocity = 0;
    if (doll->unk_17E == 0) {
        BtlSprite_SetAnimFromTable(&doll->unk_07C, 1, 0);
        func_ov004_020e929c(doll);
        func_ov004_020e9430(doll);
        doll->unk_17E = 4;
    }
    if (doll->unk_17E > 0) {
        func_02026590(&doll->actor.position.x, doll->unk_160, (u16)doll->unk_17E);
        func_02026590(&doll->actor.position.y, doll->unk_164, (u16)doll->unk_17E);
        func_02026590(&doll->actor.position.z, doll->unk_168, (u16)doll->unk_17E);
        doll->unk_17E--;
    }
    if (doll->unk_17E <= 0) {
        if (doll->unk_148 == NULL) {
            gBattle->cmdCancelRequest = 1;
            func_ov004_020e927c(doll, func_ov004_020ea1ac);
        } else if (doll->unk_154 != 0) {
            func_ov004_020e927c(doll, func_ov004_020e9ce0);
        } else {
            func_ov004_020e927c(doll, func_ov004_020e9b54);
        }
    }
}

void func_ov004_020e9b54(BtlArm_Doll* doll) {
    s32   var_r4;
    u32   var_r0;
    void* temp_r3_2;

    doll->actor.zVelocity = 0;
    if (doll->unk_17C == 0) {
        u32 temp_r4 = doll->unk_150 % 3;
        BtlSprite_SetAnimFromTable(&doll->unk_07C, temp_r4 + 3, 1);
        BtlSprite_Restart(&doll->unk_07C);
        BtlEff_Doll_CreateTask(temp_r4, doll);
        doll->unk_150++;
        doll->unk_17C++;
    }

    if ((doll->unk_148 != NULL) && (doll->unk_17E == 8)) {
        var_r4 = 0;
        if (BtlMgr_IsTargetOnSide(doll->unk_148, doll->unk_15C) != 0) {
            if (doll->unk_158 != 0) {
                var_r0 = 16;
            } else {
                var_r0 = 14;
            }
            var_r4 = BtlHit_AttackActor(BtlHit_GetAttackInfo(var_r0), &gBattle->partner->baseArgs, &doll->unk_148->actor,
                                        doll->actor.position.x);
            if (var_r4 == BTL_HIT_RESULT_LANDED) {
                BtlSe_PlayAtSubX(SEIDX_SE_GIRL_BEAR_ATTACK, doll->unk_148->actor.position.x);
                BtlStage_SetCameraTarget(1, doll->unk_148->actor.position.x, doll->unk_148->actor.position.y,
                                         doll->unk_148->actor.position.z);
            }
        }
        if (var_r4 != 1) {
            gBattle->cmdCancelRequest = 1;
        }
    }
    if ((doll->unk_17E < 8) || (func_ov004_020e9304(doll, doll->unk_158, 0) == 0)) {
        doll->unk_17E++;
    }
}

void func_ov004_020e9ce0(BtlArm_Doll* doll) {
    if (doll->unk_17C == 0) {
        doll->actor.zVelocity = 0;
    }
    switch (doll->unk_17C) {
        case 0:
            if (doll->unk_17E == 0) {
                BtlSe_PlayAtSubX(SEIDX_SE_GIRL_BEAR_ATTACKSP, doll->actor.position.x);
                BtlSprite_SetAnimFromTable(&doll->unk_07C, 6, 1);
                doll->unk_150 = 0;
                doll->unk_17E++;
            }
            if (SpriteMgr_IsAnimationFinished(&doll->unk_07C.sprite) != 0) {
                doll->unk_17C++;
                doll->unk_17E = 0;
            }
            break;

        case 1:
            if (doll->unk_17E == 0) {
                BtlSprite_SetAnimFromTable(&doll->unk_07C, 7, 1);
                BtlEff_Doll_CreateTask(3, doll);
                doll->actor.zGravity = 0x400;
                BtlActor_SetJumpDuration(&doll->actor, 46);
                doll->unk_17E++;
            }
            if (func_ov004_020e95ec(doll, 15, 8, 0) != 0) {
                if (doll->unk_150 == 0) {
                    func_ov004_020e9694(doll, 8, 0);
                }
                doll->unk_150++;
            }
            if (doll->actor.zVelocity >= 0) {
                doll->unk_17C++;
                doll->unk_17E = 0;
            }
            break;

        case 2:
            if (doll->unk_17E == 0) {
                BtlSprite_SetAnimFromTable(&doll->unk_07C, 8, 1);
                doll->unk_17E++;
            }
            if (doll->actor.position.z >= 0) {
                func_ov004_020e927c(doll, func_ov004_020ea1ac);
            }
            break;
    }
    BtlStage_SetCameraTarget(1, doll->actor.position.x, doll->actor.position.y, doll->actor.position.z);
}

void func_ov004_020e9eac(BtlArm_Doll* doll) {
    switch (doll->unk_17C) {
        case 0: {
            if (doll->unk_17E == 0) {
                BtlSprite_SetAnimFromTable(&doll->unk_07C, 2, 0);
                func_ov004_020e951c(doll);
                doll->unk_150 = 0;
                doll->unk_17E = 0x10;
            }
            if (doll->unk_17E > 0) {
                func_020265d4(&doll->actor.position.x, doll->unk_160, (u16)doll->unk_17E);
                func_020265d4(&doll->actor.position.y, doll->unk_164, (u16)doll->unk_17E);
                func_02026590(&doll->actor.position.z, doll->unk_168, (u16)doll->unk_17E);
                doll->unk_17E--;
            }
            if (doll->unk_17E <= 0) {
                doll->unk_17C++;
                doll->unk_17E = 0;
            }
            doll->actor.zVelocity = 0;
        } break;

        case 1: {
            if (doll->unk_17E == 0) {
                BtlSe_PlayAtSubX(SEIDX_SE_GIRL_AIRATTACK, doll->actor.position.x);
                BtlSprite_SetAnimFromTable(&doll->unk_07C, 9, 1);
                BtlEff_Doll_CreateTask(4, doll);
                if (doll->actor.isFlipped == 0) {
                    doll->unk_160 = -0x20000;
                } else {
                    doll->unk_160 = gBattle->stages[1].width + 0x20000;
                }
                doll->unk_17E = 0x10;
            }
            if (doll->unk_17E > 0) {
                func_02026590(&doll->actor.position.x, doll->unk_160, (u16)doll->unk_17E);
                doll->unk_17E--;
            }
            if (func_ov004_020e95ec(doll, 0x11U, 0, -0x18) != 0) {
                BtlSe_PlayAtSubX(SEIDX_SE_GIRL_AIRATTACK_HIT, doll->actor.position.x);
                if (doll->unk_150 == 0) {
                    func_ov004_020e9694(doll, 0x18, -8);
                }
                doll->unk_150++;
            }
            if (doll->unk_17E <= 0) {
                doll->unk_17C++;
                doll->unk_17E = 0;
            }
            doll->actor.zVelocity = 0;
            BtlStage_SetCameraTarget(1, doll->actor.position.x, doll->actor.position.y, doll->actor.position.z);
        } break;

        case 2: {
            if (doll->unk_17E == 0) {
                BtlSprite_SetAnimFromTable(&doll->unk_07C, 2, 0);
                if (doll->actor.isFlipped == 0) {
                    doll->unk_160 += 0x28000;
                } else {
                    doll->unk_160 -= 0x28000;
                }
                BtlActor_SetJumpDuration(&doll->actor, 16);
                doll->unk_17E = 16;
            }

            if (doll->unk_17E > 0) {
                func_020265d4(&doll->actor.position.x, doll->unk_160, (u16)doll->unk_17E);
                doll->unk_17E--;
            }
            if (doll->unk_17E <= 0) {
                func_ov004_020e927c(doll, func_ov004_020ea1ac);
            }
            BattleActor* temp_r3 = gBattle->partner;
            BtlStage_SetCameraTarget(1, temp_r3->position.x, temp_r3->position.y, temp_r3->position.z);
        } break;
    }
}

void func_ov004_020ea1ac(BtlArm_Doll* doll) {
    if ((doll->unk_17C == 0) && (doll->unk_17E == 0) && (doll->actor.position.x == doll->unk_140) &&
        (doll->actor.position.y == doll->unk_144))
    {
        func_ov004_020e927c(doll, func_ov004_020e9754);
        return;
    }
    switch (doll->unk_17C) {
        case 0: {
            if (doll->unk_17E == 0) {
                doll->actor.flags |= ACTOR_FLAG_STAGGERED;
                BtlSprite_SetAnimFromTable(&doll->unk_07C, 2, 1);
                doll->actor.zGravity = 0x2800;
                BtlActor_SetJumpDuration(&doll->actor, 0xC);
                doll->unk_174          = doll->actor.position.z;
                doll->actor.position.z = 0;
                doll->unk_17E          = 0xC;
            }
            if (doll->unk_17E > 0) {
                func_02026590(&doll->actor.position.x, doll->unk_140, (u16)doll->unk_17E);
                func_02026590(&doll->actor.position.y, doll->unk_144, (u16)doll->unk_17E);
                func_02026590(&doll->unk_174, 0, (u16)doll->unk_17E);
                doll->unk_17E--;
            }
            if (doll->unk_17E <= 0) {
                doll->unk_17C++;
                doll->unk_17E = 0;
            }
        } break;

        case 1: {
            if (doll->actor.position.z >= 0) {
                func_ov004_020e927c(doll, func_ov004_020e9754);
            }
        } break;
    }
}

void func_ov004_020ea304(BtlArm_Doll* doll) {
    doll->actor.zVelocity = 0;
    if (doll->unk_17E == 0) {
        BtlSprite_SetAnimFromTable(&doll->unk_07C, 9, 0);
        func_ov004_020e929c(doll);
        func_ov004_020e9430(doll);
        doll->unk_17E = 8;
    }
    if (doll->unk_17E > 0) {
        func_020265d4(&doll->actor.position.x, doll->unk_160, (u16)doll->unk_17E);
        func_020265d4(&doll->actor.position.y, doll->unk_164, (u16)doll->unk_17E);
        func_02026590(&doll->actor.position.z, doll->unk_168, (u16)doll->unk_17E);
        doll->unk_17E--;
    }
    if (doll->unk_17E > 0) {
        return;
    }
    if (doll->unk_148 != NULL) {
        BtlHit_AttackActor(BtlHit_GetAttackInfo(14), &gBattle->partner->baseArgs, &doll->unk_148->actor,
                           doll->actor.position.x);
    }
    func_ov004_020e927c(doll, func_ov004_020ea1ac);
}

s32 BtlArm_Doll_Init(TaskPool* pool, Task* task, void* args) {
    BtlArm_Doll* doll    = task->data;
    BattleActor* temp_r5 = gBattle->partner;

    MI_CpuSet(doll, 0, sizeof(BtlArm_Doll));
    BtlActor_Init(&doll->actor, ACTOR_KIND_PLAYER);
    doll->unk_14C          = args;
    doll->actor.isFlipped  = 0;
    doll->actor.position.x = (temp_r5->position.x + 0x10000);
    doll->actor.position.y = (temp_r5->position.y + 0x8000);
    doll->actor.position.z = 0;
    doll->actor.zGravity   = 0x400;
    BtlSprite_LoadFromTable(1, &doll->unk_07C, &Iden_BtlPly01, data_ov004_020f01d0, 0U, 63, 20);
    BtlHit_LoadSparkForActor(1, &doll->unk_0DC, (void*)doll);
    doll->unk_140 = doll->actor.position.x;
    doll->unk_144 = doll->actor.position.y;
    doll->unk_174 = 0;
    doll->unk_13C = 0;
    doll->unk_148 = NULL;
    doll->unk_15C = 1;
    doll->unk_150 = 0;
    doll->unk_154 = 0;
    doll->unk_158 = 0;
    func_ov004_020e927c(doll, func_ov004_020e96e0);
    return 1;
}

s32 BtlArm_Doll_Update(TaskPool* pool, Task* task, void* args) {
    BtlArm_Doll* doll = task->data;

    if (doll->unk_178 != NULL) {
        doll->unk_178(doll);
    }
    BtlActor_UpdatePhysics(&doll->actor);
    BtlSprite_Update(&doll->unk_07C);
    BtlSprite_Update(&doll->unk_0DC);
    return 1;
}

s32 BtlArm_Doll_Render(TaskPool* pool, Task* task, void* args) {
    BtlArm_Doll* doll = task->data;

    if (gBattle->flags & BATTLE_FLAG_FEAT) {
        return 1;
    }
    doll->actor.position.z += doll->unk_174;
    BtlActor_Render(&doll->actor, &doll->unk_07C);
    BtlHit_DrawSparkOnActor(&doll->unk_0DC, (void*)doll);
    doll->actor.position.z -= doll->unk_174;
    return 1;
}

s32 BtlArm_Doll_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlArm_Doll* doll = task->data;

    BtlSprite_Release(&doll->unk_07C);
    BtlSprite_Release(&doll->unk_0DC);
    return 1;
}

s32 func_ov004_020ea5cc(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages stages = {
        .initialize = BtlArm_Doll_Init,
        .update     = BtlArm_Doll_Update,
        .render     = BtlArm_Doll_Render,
        .cleanup    = BtlArm_Doll_Destroy,
    };
    if (BtlMgr_IsStageFrozen(stage) != 0) {
        return 1;
    }
    return stages.iter[stage](pool, task, args);
}
