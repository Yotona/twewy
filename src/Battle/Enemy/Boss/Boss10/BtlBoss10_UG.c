#include "Battle/BattleRegion.h"
#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlCollision.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss10.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Engine/Core/OamMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "Engine/Resources/TexVram.h"
#include "Engine/Sound/SndMgr.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "FixedPoint.h"
#include "SpriteMgr.h"
#include <nitro/fx.h>
#include <nitro/mi/cpumem.h>

struct BtlBoss10_UG;

typedef void (*BtlBoss10UGCallback)(struct BtlBoss10_UG*);

static const s32 data_ov022_020f5a14[5] = {
    971, 972, 976, 977, 978,
};

static const VtxXY data_ov022_020f5a28[8] = {
    { 0,   0},
    { 8,   0},
    { 0,   0},
    { 0,   0},
    {31,   0},
    {-1, -10},
    {22,  10},
    { 0,   0},
};

typedef struct BtlBoss10_UG {
    /* 0x000 */ BattleNoiseActor      base;
    /* 0x1F8 */ s16                   unk_1F8;
    /* 0x1FA */ s16                   unk_1FA;
    /* 0x1FC */ s16                   unk_1FC;
    /* 0x1FE */ u8                    unk_1FE[2];
    /* 0x200 */ BtlBoss10UGCallback   unk_200;
    /* 0x204 */ s32                   unk_204;
    /* 0x208 */ s32                   unk_208;
    /* 0x20C */ s32                   unk_20C;
    /* 0x210 */ s32                   unk_210;
    /* 0x214 */ Vec                   vecs[2];
    /* 0x22C */ BattleEnemyAfterimage afterimage;
    /* 0x234 */ Vec                   afterimageTracks[6];
    /* 0x27C */ s32                   unk_27C;
    /* 0x280 */ s32                   unk_280;
    /* 0x284 */ s32                   unk_284;
} BtlBoss10_UG; // Size: 0x288

static void func_ov022_020f3654(BtlBoss10_UG* ug);
static void func_ov022_020f38d0(BtlBoss10_UG* ug);
static void func_ov022_020f3a8c(BtlBoss10_UG* ug);
static void func_ov022_020f3c88(BtlBoss10_UG* ug);
static void func_ov022_020f3d14(BtlBoss10_UG* ug);
static void func_ov022_020f3fa8(BtlBoss10_UG* ug);
static void func_ov022_020f42dc(BtlBoss10_UG* ug);
static void func_ov022_020f4790(BtlBoss10_UG* ug);
static void func_ov022_020f4c60(BtlBoss10_UG* ug);
static void func_ov022_020f4f14(BtlBoss10_UG* ug);
static s32  BtlBoss10_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static void func_ov022_020f3544(s32 scalar, Vec* src, Vec* dest) {
    Vec origin;

    origin.x = 0;
    origin.y = 0;
    origin.z = 0;
    Vec_MultAdd(scalar, src, &origin, dest);
}

static void func_ov022_020f3570(BtlBoss10_UG* ug) {
    if (ug->unk_284 == 0) {
        if ((gBattle->bossDamageByPartner + gBattle->bossDamageByPlayer) >= (gBattle->bossMaxHp * 3) / 4) {
            ug->unk_284 = 1;
            BtlEnmAi_PlaySe(&ug->base.base, SEIDX_BIITO_BTL_PNC01);
            gBattle->flags |= BATTLE_FLAG_SCRIPTED_GOAL_MET;
        }
    }
}

const TaskHandle Tsk_BtlBoss10_UG = {"Tsk_BtlBoss10_UG", BtlBoss10_UG_RunTask, sizeof(BtlBoss10_UG)};

static const s32 data_ov022_020f59e4[3] = {973, 974, 975};

static void func_ov022_020f35e0(BtlBoss10_UG* ug, void (*callback)(BtlBoss10_UG*)) {
    BtlEnmMgr_ResetNoise(&ug->base);
    ug->unk_200                           = callback;
    ug->unk_1FC                           = 0;
    ug->unk_1F8                           = 0;
    ug->base.base.actor.zGravity          = 0x400;
    ug->base.base.actor.linearDampingStep = 0x19A;
    BtlEnmMgr_ClearAfterimage(&ug->afterimage);
    ug->unk_27C = 0;
}

static void func_ov022_020f362c(BtlBoss10_UG* ug) {
    if (BtlEnmAi_UpdateEntrance(&ug->base.base) == 0) {
        func_ov022_020f35e0(ug, func_ov022_020f3654);
    }
}

static void func_ov022_020f3654(BtlBoss10_UG* ug) {
    BattleEnemyActor* partner   = ug->base.base.partner;
    BattleActor*      mainActor = gBattle->player;

    if (ug->unk_1F8 == 0) {
        BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 0, 0);
        ug->unk_1FA = BtlEnmAi_RollIdleTime(&ug->base.base);
    }
    if (ug->unk_1F8 > ug->unk_1FA) {
        if (BtlEnmAi_RollAttack(&ug->base.base)) {
            s32                 distance  = func_ov003_020cba2c(ug->base.base.actor.position.x, ug->base.base.actor.position.y,
                                                                mainActor->position.x, mainActor->position.y);
            BtlBoss10UGCallback states[5] = {func_ov022_020f3d14, func_ov022_020f3fa8, func_ov022_020f42dc,
                                             func_ov022_020f4790, func_ov022_020f4c60};
            func_ov022_020f35e0(ug, states[RNG_Next(5)]);
            if (distance < 0x96000) {
                if (RNG_Next(2)) {
                    func_ov022_020f35e0(ug, func_ov022_020f3d14);
                } else {
                    func_ov022_020f35e0(ug, func_ov022_020f3fa8);
                }
            } else {
                func_ov022_020f35e0(ug, func_ov022_020f4790);
            }
            if (RNG_Next(4) == 0) {
                func_ov022_020f35e0(ug, func_ov022_020f42dc);
            }
            if ((ug->base.base.spriteIndex >= 4) && (RNG_Next(3) == 0)) {
                func_ov022_020f35e0(ug, func_ov022_020f42dc);
            }
        } else if (BtlEnmAi_ClaimMainAttackSlot(ug)) {
            BtlBoss10UGCallback table0[3] = {func_ov022_020f38d0, func_ov022_020f3a8c, func_ov022_020f3c88};
            func_ov022_020f35e0(ug, table0[RNG_Next(3)]);
            if (RNG_Next(5)) {
                if (RNG_Next(3)) {
                    func_ov022_020f35e0(ug, func_ov022_020f38d0);
                } else {
                    func_ov022_020f35e0(ug, func_ov022_020f3a8c);
                }
            } else {
                func_ov022_020f35e0(ug, func_ov022_020f3c88);
            }
        }
        if (partner->actor.flags & 8) {
            func_ov022_020f35e0(ug, func_ov022_020f42dc);
        } else if (RNG_Next(10) == 0) {
            BtlEnmAi_ReleaseMainAttackSlot(&ug->base.base);
            BtlEnmAi_ClearHitSource(&ug->base);
            func_ov022_020f35e0(ug, func_ov022_020f4f14);
        }
    } else {
        ug->unk_1F8++;
    }
    if (!(partner->flags18C & 0x80)) {
        return;
    }
    func_ov022_020f35e0(ug, func_ov022_020f3c88);
}

static void func_ov022_020f38d0(BtlBoss10_UG* ug) {
    BattleStage* camera = &gBattle->stages[0];

    if (ug->unk_1F8 == 0) {
        ug->unk_208 = I2F(RNG_Next(F2I(camera->width) + 1));
        ug->unk_20C = I2F(RNG_Next(F2I(camera->height) + 1));
        ug->unk_210 = 0;
        ug->unk_1FA = func_ov003_020cb910(&ug->vecs[0].x, &ug->vecs[0].y, &ug->vecs[0].z, ug->base.base.actor.position.x,
                                          ug->base.base.actor.position.y, ug->base.base.actor.position.z, ug->unk_208,
                                          ug->unk_20C, ug->unk_210, I2F(5));
        BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 1, 0);
        if (ug->vecs[0].x > 0x2800) {
            BtlEnmAi_SetFacing(&ug->base.base, 1);
        }
        if (ug->vecs[0].x < -0x2800) {
            BtlEnmAi_SetFacing(&ug->base.base, 0);
        }
        BtlEnmAi_PlaySe(&ug->base.base, SEIDX_SE_B003_MOVE);
    }
    ug->base.base.actor.position.x += ug->vecs[0].x;
    ug->base.base.actor.position.y += ug->vecs[0].y;
    ug->unk_1F8++;
    if (ug->unk_1F8 >= ug->unk_1FA) {
        if (RNG_Next(3)) {
            func_ov022_020f35e0(ug, func_ov022_020f38d0);
        } else {
            if (RNG_Next(3)) {
                func_ov022_020f35e0(ug, func_ov022_020f3a8c);
            } else {
                BtlEnmAi_FacePlayer(&ug->base.base);
                func_ov022_020f35e0(ug, func_ov022_020f3654);
            }
        }
    }
}

static void func_ov022_020f3a8c(BtlBoss10_UG* ug) {
    BattleStage* camera = &gBattle->stages[0];

    if (ug->unk_1F8 == 0) {
        BtlEnmAi_FacePlayer(&ug->base.base);
        BtlCollision_SetDisabled(&ug->base.base.collider, 1);
        BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 2, 0);
        u32 angle   = RNG_Next(0x10000);
        ug->unk_208 = ug->base.base.actor.position.x + (FX_CosIdx(angle) << 7);
        ug->unk_20C = ug->base.base.actor.position.y + (FX_SinIdx(angle) << 7);
        if (ug->base.base.actor.position.x < 0) {
            ug->unk_208 = ug->base.base.actor.position.x + I2F(128);
            ug->unk_20C = ug->base.base.actor.position.y;
        }
        if (ug->base.base.actor.position.x > camera->width) {
            ug->unk_208 = ug->base.base.actor.position.x - I2F(128);
            ug->unk_20C = ug->base.base.actor.position.y;
        }
        if (((ug->base.base.actor.isFlipped == 0) && (ug->base.base.actor.position.x >= ug->unk_208)) ||
            (ug->base.base.actor.isFlipped && (ug->base.base.actor.position.x <= ug->unk_208)))
        {
            BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 1, 0);
        } else {
            BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 3, 0);
        }
        ug->unk_1FA = 22;
        BtlEnmMgr_InitAfterimage(&ug->afterimage, ug->afterimageTracks, 4);
        BtlEnmAi_PlaySe(&ug->base.base, SEIDX_SE_B003_MOVE);
    }
    BtlEnmAi_EaseTowards(&ug->base, ug->unk_208, ug->unk_20C);
    if (ug->unk_1F8 > ug->unk_1FA) {
        u16 roll = RNG_Next(100);
        ug->base.base.actor.flags &= ~0x10000000;
        BtlCollision_SetDisabled(&ug->base.base.collider, 0);
        if (roll < 30) {
            func_ov022_020f35e0(ug, func_ov022_020f38d0);
        } else {
            if (roll < 60) {
                func_ov022_020f35e0(ug, func_ov022_020f3a8c);
            } else {
                BtlEnmAi_FacePlayer(&ug->base.base);
                func_ov022_020f35e0(ug, func_ov022_020f3654);
            }
        }
    } else {
        ug->unk_1F8++;
    }
}

static void func_ov022_020f3c88(BtlBoss10_UG* ug) {
    s32 swapState = BtlEnmMgr_UpdateSwap(&ug->base, 4);

    if ((ug->base.state == 1) && (ug->base.timer == 0)) {
        BtlEnmAi_PlaySe(&ug->base.base, SEIDX_SE_B003_KUUKANN_TENNI_DISAPPEAR);
    }
    if ((ug->base.state == 2) && (ug->base.timer == 0)) {
        BtlEnmAi_PlaySe(&ug->base.base, SEIDX_SE_B003_KUUKANN_TENNI_APPEAR);
    }
    if (swapState == 0) {
        func_ov022_020f35e0(ug, func_ov022_020f3654);
    } else {
        ug->unk_1F8++;
    }
}

static void func_ov022_020f3d14(BtlBoss10_UG* ug) {
    BattleActor* mainActor = gBattle->player;

    switch (ug->unk_1FC) {
        case 0:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 1, 1);
                BtlEnmAi_FacePlayer(&ug->base.base);
                s32 dy        = mainActor->position.y - ug->base.base.actor.position.y;
                ug->vecs[0].x = mainActor->position.x - ug->base.base.actor.position.x;
                ug->vecs[0].y = dy;
                ug->vecs[0].z = 0;
                if (Vec_Magnitude(&ug->vecs[0]) > I2F(60)) {
                    Vec_Normalize(&ug->vecs[0], &ug->vecs[0]);
                    func_ov022_020f3544(I2F(60), &ug->vecs[0], &ug->vecs[0]);
                }
                func_ov003_020c39b0(&ug->vecs[0], &ug->vecs[0]);
                func_ov022_020f3544(0x400, &ug->vecs[0], &ug->vecs[0]);
                ug->unk_1FA = 4;
            }
            ug->base.base.actor.position.x += ug->vecs[0].x;
            ug->base.base.actor.position.y += ug->vecs[0].y;
            ug->base.base.actor.position.z += ug->vecs[0].z;
            if (ug->unk_1F8 < ug->unk_1FA) {
                ug->unk_1F8++;
            } else {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            }
            break;
        case 1:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 10, 1);
                BtlEnmAi_FacePlayer(&ug->base.base);
                BtlBoss10_EffDash_CreateTask(&ug->base.base);
                BtlEnmAi_AttackAt(265, &ug->base.base, ug->base.base.actor.position.x, ug->base.base.actor.position.y,
                                  ug->base.base.actor.position.z);
                BtlEnmAi_PlaySe(&ug->base.base, SEIDX_SE_B003_KINKYORI_KOUGEKI);
                BtlEnmAi_PlaySe(&ug->base.base, data_ov022_020f5a14[RNG_Next(5)]);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.base.sprite.sprite)) {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            } else {
                ug->unk_1F8++;
            }
            break;
        case 2:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 11, 1);
                BtlEnmAi_ReleaseAttackSlot(&ug->base);
                BtlEnmAi_AttackAt(265, &ug->base.base, ug->base.base.actor.position.x, ug->base.base.actor.position.y,
                                  ug->base.base.actor.position.z);
                BtlEnmAi_PlaySe(&ug->base.base, data_ov022_020f59e4[RNG_Next(3)]);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.base.sprite.sprite)) {
                func_ov022_020f35e0(ug, func_ov022_020f3654);
            } else {
                ug->unk_1F8++;
            }
            break;
    }
}

static void func_ov022_020f3fa8(BtlBoss10_UG* ug) {
    switch (ug->unk_1FC) {
        case 0:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 12, 1);
                BtlCollision_SetDisabled(&ug->base.base.collider, 1);
                BtlEnmAi_FacePlayer(&ug->base.base);
                BtlEnmMgr_InitAfterimage(&ug->afterimage, ug->afterimageTracks, 4);
                BtlBoss10_EffJump_CreateTask(&ug->base.base);
                ug->unk_1FA   = 23;
                ug->vecs[0].x = (ug->base.base.actor.isFlipped == 0) ? -I2F(15) : I2F(15);
                ug->vecs[0].y = 0;
                ug->vecs[0].z = 0;
            }
            if (ug->unk_1F8 < ug->unk_1FA) {
                ug->unk_1F8++;
            } else {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            }
            break;
        case 1:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 13, 1);
                ug->base.base.actor.xVelocity         = ug->vecs[0].x;
                ug->base.base.actor.yVelocity         = ug->vecs[0].y;
                ug->base.base.actor.linearDampingStep = 2560;
                ug->base.base.actor.zVelocity         = -0xC000;
                ug->base.base.actor.zGravity          = 0x1332;
                BtlEnmAi_PlaySe(&ug->base.base, SEIDX_SE_B003_JUMP_ATTACK);
                BtlEnmAi_PlaySe(&ug->base.base, SEIDX_SE_B003_SKATE);
                BtlEnmAi_PlaySe(&ug->base.base, SEIDX_BIITO_BTL_FB05);
            }
            ug->unk_280 = BtlEnmAi_AttackAt(266, &ug->base.base, ug->base.base.actor.position.x,
                                            ug->base.base.actor.position.y, ug->base.base.actor.position.z);
            if (ug->base.base.actor.zVelocity > ((0 - ug->base.base.actor.zGravity) * 2)) {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            } else {
                ug->unk_1F8++;
            }
            break;
        case 2:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 14, 1);
            }
            ug->unk_280 = BtlEnmAi_AttackAt(266, &ug->base.base, ug->base.base.actor.position.x,
                                            ug->base.base.actor.position.y, ug->base.base.actor.position.z);
            if (ug->base.base.actor.zVelocity > (ug->base.base.actor.zGravity * 2)) {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            } else {
                ug->unk_1F8++;
            }
            break;
        case 3:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 15, 1);
            }
            ug->unk_280 = BtlEnmAi_AttackAt(266, &ug->base.base, ug->base.base.actor.position.x,
                                            ug->base.base.actor.position.y, ug->base.base.actor.position.z);
            if (ug->base.base.actor.position.z >= 0) {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            } else {
                ug->unk_1F8++;
            }
            break;
        case 4:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 16, 1);
                BtlCollision_SetDisabled(&ug->base.base.collider, 0);
                BtlEnmAi_PlaySe(&ug->base.base, SEIDX_SE_B003_SKATE);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.base.sprite.sprite)) {
                func_ov022_020f35e0(ug, func_ov022_020f3654);
            } else {
                ug->unk_1F8++;
            }
            break;
    }
}

static void func_ov022_020f42dc(BtlBoss10_UG* ug) {
    s32          dy;
    BattleActor* mainActor = gBattle->player;

    switch (ug->unk_1FC) {
        case 0:
            if (ug->unk_1F8 == 0) {
                BtlEnmAi_FacePlayer(&ug->base.base);
                BtlCollision_SetDisabled(&ug->base.base.collider, 1);
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 2, 0);
                dy            = mainActor->position.y - ug->base.base.actor.position.y;
                ug->vecs[0].x = mainActor->position.x - ug->base.base.actor.position.x;
                ug->vecs[0].y = dy;
                ug->vecs[0].z = 0;
                Vec_Normalize(&ug->vecs[0], &ug->vecs[0]);
                func_ov022_020f3544(I2F(192), &ug->vecs[0], &ug->vecs[0]);
                func_ov003_020c39b0(&ug->vecs[0], &ug->vecs[0]);
                ug->unk_208 = ug->base.base.actor.position.x + ug->vecs[0].x;
                ug->unk_20C = ug->base.base.actor.position.y + ug->vecs[0].y;
                ug->unk_1FA = 22;
            }
            BtlEnmAi_EaseTowards(&ug->base, ug->unk_208, ug->unk_20C);
            if (ug->unk_1F8 <= ug->unk_1FA) {
                ug->unk_1F8++;
            } else {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            }
            break;
        case 1:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 17, 1);
                dy            = mainActor->position.y - ug->base.base.actor.position.y;
                ug->vecs[0].x = mainActor->position.x - ug->base.base.actor.position.x;
                ug->vecs[0].y = dy;
                ug->vecs[0].z = 0;
                if (Vec_Magnitude(&ug->vecs[0]) > I2F(64)) {
                    Vec_Normalize(&ug->vecs[0], &ug->vecs[0]);
                    func_ov022_020f3544(I2F(64), &ug->vecs[0], &ug->vecs[0]);
                }
                func_ov022_020f3544(136, &ug->vecs[0], &ug->vecs[0]);
                BtlEnmAi_PlaySe(&ug->base.base, SEIDX_BIITO_BTL_FB02);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.base.sprite.sprite)) {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            } else {
                ug->unk_1F8++;
            }
            break;
        case 2:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 18, 1);
                ug->base.base.actor.zVelocity = -0x8000;
                ug->base.base.actor.zGravity  = 2184;
                BtlEnmAi_PlaySe(&ug->base.base, SEIDX_SE_B003_JUMP_ATTACK);
                BtlEnmAi_PlaySe(&ug->base.base, SEIDX_SE_B003_SKATE);
            }
            ug->base.base.actor.position.x += ug->vecs[0].x;
            ug->base.base.actor.position.y += ug->vecs[0].y;
            if (ug->unk_1F8 < 8) {
                ug->unk_1F8++;
            } else {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            }
            break;
        case 3:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 19, 1);
            }
            if (ug->unk_1F8 < 10) {
                ug->base.base.actor.position.x += ug->vecs[0].x;
                ug->base.base.actor.position.y += ug->vecs[0].y;
            } else {
                ug->base.base.actor.zVelocity = 0;
                ug->base.base.actor.zGravity  = 0;
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.base.sprite.sprite)) {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            } else {
                ug->unk_1F8++;
            }
            break;
        case 4:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 20, 1);
                ug->vecs[0].z = I2F(10);
            }
            ug->base.base.actor.position.x += ug->vecs[0].x;
            ug->base.base.actor.position.y += ug->vecs[0].y;
            ug->base.base.actor.position.z += ug->vecs[0].z;
            if (ug->base.base.actor.position.z >= 0) {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            } else {
                ug->unk_1F8++;
            }
            break;
        case 5:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 21, 1);
                BtlBoss10_EffBack_CreateTask(&ug->base.base);
                ug->base.base.actor.zVelocity = -0x3C00;
                ug->base.base.actor.zGravity  = 0x400;
                ug->unk_280                   = BtlEnmAi_AttackAt(267, &ug->base.base, ug->base.base.actor.position.x,
                                                                  ug->base.base.actor.position.y, ug->base.base.actor.position.z);
                BtlEnmAi_PlaySe(&ug->base.base, SEIDX_SE_B003_SKATE);
            }
            ug->base.base.actor.position.x -= ug->vecs[0].x / 2;
            ug->base.base.actor.position.y -= ug->vecs[0].y / 2;
            if (SpriteMgr_IsAnimationFinished(&ug->base.base.sprite.sprite)) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 21, 0);
            }
            if ((ug->unk_1F8 > 0) && (ug->base.base.actor.position.z >= 0)) {
                BtlCollision_SetDisabled(&ug->base.base.collider, 0);
                func_ov022_020f35e0(ug, func_ov022_020f3654);
            } else {
                ug->unk_1F8++;
            }
            break;
    }
}

static void func_ov022_020f4790(BtlBoss10_UG* ug) {
    BattleActor* mainActor = gBattle->player;
    BattleStage* camera    = &gBattle->stages[0];

    switch (ug->unk_1FC) {
        case 0:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 23, 1);
                BtlEnmAi_FacePlayer(&ug->base.base);
                BtlEnmMgr_InitAfterimage(&ug->afterimage, ug->afterimageTracks, 6);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.base.sprite.sprite)) {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            } else {
                ug->unk_1F8++;
            }
            break;
        case 1:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 24, 0);
                if (ug->base.base.actor.isFlipped) {
                    ug->vecs[0].x = -I2F(2);
                } else {
                    ug->vecs[0].x = I2F(2);
                }
                ug->vecs[0].z = -I2F(4);
                ug->base.base.actor.flags |= 0x10000000;
                BtlCollision_SetDisabled(&ug->base.base.collider, 1);
                ug->base.base.actor.zGravity = 0;
            }
            ug->vecs[0].z -= 0x1000;
            if (ug->vecs[0].z < -I2F(20)) {
                ug->vecs[0].z = -I2F(20);
            }
            ug->base.base.actor.position.x += ug->vecs[0].x;
            ug->base.base.actor.position.z += ug->vecs[0].z;
            if (ug->base.base.actor.position.z < -0x3C000) {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            }
            break;
        case 2:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 25, 0);
                ug->unk_1FA = 15;
            }
            if (ug->unk_1F8 < ug->unk_1FA) {
                ug->unk_1F8++;
            } else {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            }
            break;
        case 3:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 26, 1);
                ug->unk_208 = mainActor->position.x;
                ug->unk_20C = mainActor->position.y + 0x1000;
                ug->unk_210 = 0;
                BtlEnmAi_PlaySe(&ug->base.base, SEIDX_SE_B003_TSUIBI_KOUGEKI);
                BtlEnmAi_PlaySe(&ug->base.base, SEIDX_BIITO_BTL_FB07);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.base.sprite.sprite)) {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            } else {
                ug->unk_1F8++;
            }
            break;
        case 4:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 27, 0);
                ug->unk_1F8   = 20;
                ug->vecs[0].x = I2F(10);
                ug->vecs[0].y = 0;
                ug->vecs[0].z = 0;
                ug->vecs[1].x = I2F(10) / ug->unk_1F8;
                ug->vecs[1].y = 0;
                ug->vecs[1].z = 0;
                if (ug->base.base.actor.isFlipped == 0) {
                    ug->vecs[0].x *= -1;
                    ug->vecs[1].x *= -1;
                }
                ug->unk_280 = 0;
                BtlBoss10_EffRush_CreateTask(&ug->base.base);
            }
            Vec_Add(&ug->vecs[0], &ug->vecs[1], &ug->vecs[0]);
            ug->base.base.actor.position.x += ug->vecs[0].x;
            func_020265d4(&ug->base.base.actor.position.y, ug->unk_20C, ug->unk_1F8);
            func_020265d4(&ug->base.base.actor.position.z, ug->unk_210, ug->unk_1F8);
            ug->unk_1F8--;
            if (ug->unk_280 == 0) {
                ug->unk_280 = BtlEnmAi_AttackAt(268, &ug->base.base, ug->base.base.actor.position.x,
                                                ug->base.base.actor.position.y, ug->base.base.actor.position.z);
            }
            if (ug->unk_1F8 <= 0) {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            }
            break;
        case 5:
            ug->base.base.actor.position.x += ug->vecs[0].x;
            if (ug->unk_280 == 0) {
                ug->unk_280 = BtlEnmAi_AttackAt(268, &ug->base.base, ug->base.base.actor.position.x,
                                                ug->base.base.actor.position.y, ug->base.base.actor.position.z);
            }
            if ((ug->base.base.actor.position.x < (0 - (s32)I2F_RND(ug->base.base.actor.radius)) * 2) ||
                (ug->base.base.actor.position.x > camera->width + ((s32)I2F_RND(ug->base.base.actor.radius) * 2)))
            {
                func_ov022_020f35e0(ug, func_ov022_020f3a8c);
            } else {
                ug->unk_1F8++;
            }
            break;
    }
}

static void func_ov022_020f4c60(BtlBoss10_UG* ug) {
    BattleEnemyShotSource shot;
    BattleActor*          player = gBattle->player;

    if (ug->unk_1FC == 0) {
        if (ug->unk_1F8 == 0) {
            BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 28, 1);
            BtlEnmAi_FacePlayer(&ug->base.base);
        }
        if (ug->base.base.sprite.sprite.frameTimer == 1) {
            if (ug->base.base.actor.isFlipped == 0) {
                ug->base.base.actor.position.x -=
                    (s32)I2F_RND(data_ov022_020f5a28[ug->base.base.sprite.sprite.currentFrame - 4].x);
            } else {
                ug->base.base.actor.position.x +=
                    (s32)I2F_RND(data_ov022_020f5a28[ug->base.base.sprite.sprite.currentFrame - 4].x);
            }
            ug->base.base.actor.position.y +=
                (s32)I2F_RND(data_ov022_020f5a28[ug->base.base.sprite.sprite.currentFrame - 4].y);
        }
        if ((ug->base.base.sprite.sprite.currentFrame == 8) && (ug->base.base.sprite.sprite.frameTimer == 1)) {
            u16 angle = FX_Atan2Idx(player->position.y - ug->base.base.actor.position.y,
                                    player->position.x - ug->base.base.actor.position.x);
            func_ov003_020cc834(&shot, &ug->base, &data_ov022_020f54bc, 269);
            shot.core.flags |= 4;
            if (ug->base.base.actor.isFlipped == 0) {
                shot.core.position.x -= I2F(32);
            } else {
                shot.core.position.x += I2F(32);
            }
            shot.core.position.z -= I2F(24);
            func_ov003_020d1dc0(&shot, 0x2000, angle, 0x800, 5);
            BtlEnmAi_PlaySe(&ug->base.base, SEIDX_SE_B003_TOBI_DOUGU);
            BtlEnmAi_PlaySe(&ug->base.base, SEIDX_BIITO_BTL_FB03);
        }
        if (SpriteMgr_IsAnimationFinished(&ug->base.base.sprite.sprite)) {
            func_ov022_020f35e0(ug, func_ov022_020f3654);
        } else {
            ug->unk_1F8++;
        }
    }
}

static void func_ov022_020f4ecc(BtlBoss10_UG* ug) {
    if (BtlEnmAi_UpdateLaunchLong(&ug->base.base, 6) == 0) {
        func_ov022_020f35e0(ug, func_ov022_020f3654);
    }
}

static void func_ov022_020f4ef8(BtlBoss10_UG* ug) {
    if (BtlEnmAi_UpdateMainDefeat(&ug->base.base) == 0) {
        ug->unk_204 = 0;
    }
}

static void func_ov022_020f4f14(BtlBoss10_UG* ug) {
    if (ug->unk_1F8 == 0) {
        ug->base.base.seqLength = RNG_Next(120) + 44;
        BtlEnmAi_PlaySe(&ug->base.base, SEIDX_SE_B003_SKATE);
    }
    if (BtlEnmAi_UpdateGuard(&ug->base, 29) == 0) {
        func_ov022_020f35e0(ug, func_ov022_020f3654);
    } else {
        ug->unk_1F8++;
    }
}

static void func_ov022_020f4f88(BtlBoss10_UG* ug) {
    if (BtlEnmAi_UpdateSpecialWait(&ug->base.base, 0, 0) == 0) {
        func_ov022_020f35e0(ug, func_ov022_020f3654);
    }
}

static s32 BtlBoss10_UG_Init(TaskPool* pool, Task* task, void* args) {
    BtlBoss10_UG* ug = task->data;

    MI_CpuSet(ug, 0, sizeof(*ug));
    BtlEnmMgr_InitActor(&ug->base.base, args);
    BtlEnmAi_LoadMainSprite(&ug->base.base);
    BtlEnmAi_FacePlayer(&ug->base.base);
    func_ov003_020c2b5c(&ug->base);
    ug->unk_204 = 1;
    BtlEnmMgr_InitAfterimage(&ug->afterimage, ug->afterimageTracks, 6);
    func_ov022_020f35e0(ug, func_ov022_020f362c);
    return 1;
}

static s32 BtlBoss10_UG_Update(TaskPool* pool, Task* task, void* args) {
    // Retail defines these but does not use them.
    const u8 unused_16   = 22;
    const u8 unused_16_2 = 22;

    BtlBoss10_UG* ug = task->data;
    switch (BtlActor_PopPendingCommand(&ug->base.base.actor)) {
        default:
            break;
        case 1:
            if ((SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG01) == 0) && (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG02) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG03) == 0) && (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG_L01) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG_L02) == 0) && (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_FB01) == 0))
            {
                s32 ids[3] = {994, 995, 996};
                BtlEnmAi_PlaySe(&ug->base.base, ids[RNG_Next(3)]);
            }
            break;
        case 2:
            if ((SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG01) == 0) && (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG02) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG03) == 0) && (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG_L01) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG_L02) == 0) && (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_FB01) == 0))
            {
                s32 table0[2] = {997, 998};
                BtlEnmAi_PlaySe(&ug->base.base, table0[RNG_Next(2)]);
            }
            BtlCollision_SetDisabled(&ug->base.base.collider, 0);
            func_ov022_020f35e0(ug, func_ov022_020f4ecc);
            break;
        case 9:
            if ((SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG01) == 0) && (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG02) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG03) == 0) && (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG_L01) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG_L02) == 0) && (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_FB01) == 0))
            {
                BtlEnmAi_PlaySe(&ug->base.base, SEIDX_BIITO_BTL_FB01);
            }
            BtlEnmAi_PlaySe(&ug->base.base, SEIDX_SE_PARTNER_GUARD);
            break;
        case 3:
            BtlCollision_SetDisabled(&ug->base.base.collider, 1);
            func_ov022_020f35e0(ug, func_ov022_020f4ef8);
            break;
        case 6:
            BtlCollision_SetDisabled(&ug->base.base.collider, 0);
            func_ov022_020f35e0(ug, func_ov022_020f4f88);
            break;
    }
    if (ug->unk_200 != NULL) {
        ug->unk_200(ug);
    }
    func_ov022_020f3570(ug);
    BtlEnmAi_UpdateMain(&ug->base.base);
    func_ov022_020f1080();
    return ug->unk_204;
}

static s32 BtlBoss10_UG_Render(TaskPool* pool, Task* task, void* args) {
    BtlBoss10_UG* ug = task->data;

    BtlEnmAi_Render(&ug->base.base);
    if ((ug->unk_200 == func_ov022_020f3a8c) || ((ug->unk_200 == func_ov022_020f3fa8) && (ug->unk_1FC >= 1)) ||
        ((ug->unk_200 == func_ov022_020f4790) && (ug->unk_1FC >= 3)))
    {
        BtlEnmMgr_RenderAfterimage(&ug->afterimage, &ug->base);
    }
    return 1;
}

static s32 BtlBoss10_UG_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_ReleaseMain(task->data);
    return 1;
}

static s32 BtlBoss10_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlBoss10_UG_Init,
        .update     = BtlBoss10_UG_Update,
        .render     = BtlBoss10_UG_Render,
        .cleanup    = BtlBoss10_UG_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}
