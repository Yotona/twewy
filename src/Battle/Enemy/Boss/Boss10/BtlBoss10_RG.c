#include "Battle/BattleRegion.h"
#include "Battle/Core/BtlActor.h"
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

struct BtlBoss10_RG;

typedef void (*BtlBoss10RGCallback)(struct BtlBoss10_RG*);

typedef struct BtlBoss10_RG {
    /* 0x000 */ BattleNoiseActor      base;
    /* 0x1F8 */ s16                   unk_1F8;
    /* 0x1FA */ s16                   unk_1FA;
    /* 0x1FC */ s16                   unk_1FC;
    /* 0x1FE */ u8                    unk_1FE[2];
    /* 0x200 */ BtlBoss10RGCallback   unk_200;
    /* 0x204 */ s32                   unk_204;
    /* 0x208 */ s32                   unk_208;
    /* 0x20C */ s32                   unk_20C;
    /* 0x210 */ s32                   unk_210;
    /* 0x214 */ Vec                   unk_214;
    /* 0x220 */ Vec                   vec;
    /* 0x22C */ BattleEnemyAfterimage afterimage;
    /* 0x234 */ Vec                   afterimageTracks[6];
    /* 0x27C */ s32                   unk_27C;
    /* 0x280 */ s32                   unk_280;
} BtlBoss10_RG; // Size: 0x284

static void func_ov022_020f1a14(BtlBoss10_RG* rg);
static void func_ov022_020f1b4c(BtlBoss10_RG* rg);
static void func_ov022_020f1d90(BtlBoss10_RG* rg);
static void func_ov022_020f1e1c(BtlBoss10_RG* rg);
static void func_ov022_020f1f50(BtlBoss10_RG* rg);
static void func_ov022_020f21c4(BtlBoss10_RG* rg);
static void func_ov022_020f24fc(BtlBoss10_RG* rg);
static void func_ov022_020f2910(BtlBoss10_RG* rg);
static void func_ov022_020f2dd8(BtlBoss10_RG* rg);
static void func_ov022_020f30f8(BtlBoss10_RG* rg);
static s32  BtlBoss10_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const s32 data_ov022_020f5944[3] = {973, 974, 975};

const TaskHandle Tsk_BtlBoss10_RG = {"Tsk_BtlBoss10_RG", BtlBoss10_RG_RunTask, sizeof(BtlBoss10_RG)};

static const s32 data_ov022_020f596c[5] = {
    971, 972, 976, 977, 978,
};

static const VtxXY data_ov022_020f5994[8] = {
    { 0,   0},
    { 8,   0},
    { 0,   0},
    { 0,   0},
    {31,   0},
    {-1, -10},
    {22,  10},
    { 0,   0},
};

static void func_ov022_020f1978(s32 scalar, Vec* src, Vec* dest) {
    Vec origin;

    origin.x = 0;
    origin.y = 0;
    origin.z = 0;
    Vec_MultAdd(scalar, src, &origin, dest);
}

static void func_ov022_020f19a4(BtlBoss10_RG* rg, void (*callback)(BtlBoss10_RG*)) {
    BtlEnmMgr_ResetNoise(&rg->base);
    rg->unk_200                           = callback;
    rg->unk_1FC                           = 0;
    rg->unk_1F8                           = 0;
    rg->base.base.actor.zGravity          = 0;
    rg->base.base.actor.linearDampingStep = 0x19A;
    BtlEnmMgr_ClearAfterimage(&rg->afterimage);
    rg->unk_27C = 0;
}

static void func_ov022_020f19ec(BtlBoss10_RG* rg) {
    if (BtlEnmAi_UpdateEntrance(&rg->base.base) == 0) {
        func_ov022_020f19a4(rg, func_ov022_020f1a14);
    }
}

static void func_ov022_020f1a14(BtlBoss10_RG* rg) {
    BattleEnemyActor* partner = rg->base.base.partner;

    if (rg->unk_1F8 == 0) {
        BtlSprite_SetAnimFromTable(&rg->base.base.sprite, 0, 0);
        BtlEnmAi_FacePartner(&rg->base.base);
        rg->unk_1FA = BtlEnmAi_RollIdleTime(&rg->base.base);
    }
    if (rg->unk_1F8 > rg->unk_1FA) {
        if (BtlEnmAi_RollAttack(&rg->base.base)) {
            if (BtlEnmAi_ClaimSubAttackSlot(rg)) {
                func_ov022_020f19a4(rg, func_ov022_020f1e1c);
            }
        } else if (RNG_Next(5)) {
            func_ov022_020f19a4(rg, func_ov022_020f1b4c);
        } else {
            func_ov022_020f19a4(rg, func_ov022_020f1d90);
        }
        if (partner->actor.flags & 8) {
            func_ov022_020f19a4(rg, func_ov022_020f1e1c);
        } else if (RNG_Next(10) == 0) {
            BtlEnmAi_ReleaseSubAttackSlot(&rg->base.base);
            BtlEnmAi_ClearHitSource(&rg->base);
            func_ov022_020f19a4(rg, func_ov022_020f30f8);
        }
    } else {
        rg->unk_1F8++;
    }
    if (!(partner->flags18C & 0x80)) {
        return;
    }
    func_ov022_020f19a4(rg, func_ov022_020f1d90);
}

static void func_ov022_020f1b4c(BtlBoss10_RG* rg) {
    if (rg->unk_1F8 == 0) {
        BtlEnmAi_FacePartner(&rg->base.base);
        BtlEnmAi_FindSubSpot(&rg->base, &rg->unk_208, &rg->unk_20C);
        if (rg->unk_208 < (gBattle->stages[1].width / 2)) {
            rg->unk_208 = (gBattle->stages[1].width / 4) - I2F(20);
        } else {
            rg->unk_208 = ((gBattle->stages[1].width / 4) * 3) + I2F(20);
        }
        rg->unk_210 = RNG_Next(2) ? 0 : -I2F(64);
        if (((rg->base.base.actor.isFlipped == 0) && (rg->base.base.actor.position.x >= rg->unk_208)) ||
            (rg->base.base.actor.isFlipped && (rg->base.base.actor.position.x <= rg->unk_208)))
        {
            BtlSprite_SetAnimFromTable(&rg->base.base.sprite, 1, 0);
        } else {
            BtlSprite_SetAnimFromTable(&rg->base.base.sprite, 3, 0);
        }
        rg->unk_1FA = func_ov003_020cb910(&rg->unk_214.x, &rg->unk_214.y, &rg->unk_214.z, rg->base.base.actor.position.x,
                                          rg->base.base.actor.position.y, rg->base.base.actor.position.z, rg->unk_208,
                                          rg->unk_20C, rg->unk_210, I2F(10));
        BtlEnmMgr_ClearAfterimage(&rg->afterimage);
        BtlEnmAi_PlaySe(&rg->base.base, SEIDX_SE_B003_MOVE);
    }
    rg->base.base.actor.position.x += rg->unk_214.x;
    rg->base.base.actor.position.y += rg->unk_214.y;
    rg->base.base.actor.position.z += rg->unk_214.z;
    if (((rg->base.base.actor.isFlipped == 1) && (rg->base.base.actor.position.x > (gBattle->stages[1].width / 2))) ||
        ((rg->base.base.actor.isFlipped == 0) && (rg->base.base.actor.position.x < (gBattle->stages[1].width / 2))))
    {
        rg->base.base.homeX = rg->unk_208;
        rg->base.base.homeY = rg->unk_20C;
        rg->base.base.homeZ = rg->unk_210;
    }
    if (rg->unk_1F8 < rg->unk_1FA) {
        rg->unk_1F8++;
    } else {
        BtlEnmAi_FacePartner(&rg->base.base);
        rg->base.base.homeX            = rg->base.base.actor.position.x;
        rg->base.base.homeY            = rg->base.base.actor.position.y;
        rg->base.base.actor.position.z = rg->unk_210;
        rg->base.base.homeZ            = rg->base.base.actor.position.z;
        func_ov022_020f19a4(rg, func_ov022_020f1a14);
    }
}

static void func_ov022_020f1d90(BtlBoss10_RG* rg) {
    s32 swapState = BtlEnmMgr_UpdateSwap(&rg->base, 4);

    if ((rg->base.state == 1) && (rg->base.timer == 0)) {
        BtlEnmAi_PlaySe(&rg->base.base, SEIDX_SE_B003_KUUKANN_TENNI_DISAPPEAR);
    }
    if ((rg->base.state == 2) && (rg->base.timer == 0)) {
        BtlEnmAi_PlaySe(&rg->base.base, SEIDX_SE_B003_KUUKANN_TENNI_APPEAR);
    }
    if (swapState == 0) {
        func_ov022_020f19a4(rg, func_ov022_020f1a14);
    } else {
        rg->unk_1F8++;
    }
}

static void func_ov022_020f1e1c(BtlBoss10_RG* rg) {
    BattleEnemyActor* partner   = rg->base.base.partner;
    BattleActor*      mainActor = gBattle->partner;

    if (BtlEnmAi_UpdateFlash(&rg->base.base) == 0) {
        BtlBoss10RGCallback states[5] = {func_ov022_020f1f50, func_ov022_020f21c4, func_ov022_020f24fc, func_ov022_020f2910,
                                         func_ov022_020f2dd8};
        func_ov022_020f19a4(rg, states[RNG_Next(5)]);
        if (rg->base.base.actor.position.z >= 0) {
            func_ov022_020f19a4(rg, func_ov022_020f1f50);
        } else {
            func_ov022_020f19a4(rg, func_ov022_020f2910);
        }
        if (RNG_Next(5) == 0) {
            func_ov022_020f19a4(rg, func_ov022_020f24fc);
        }
        if ((rg->base.base.actor.position.z >= 0) && (mainActor->position.z < 0)) {
            func_ov022_020f19a4(rg, func_ov022_020f21c4);
        }
        if ((rg->base.base.spriteIndex >= 4) && RNG_Next(2)) {
            func_ov022_020f19a4(rg, func_ov022_020f2dd8);
        }
        if (!(partner->actor.flags & 8)) {
            return;
        }
        func_ov022_020f19a4(rg, func_ov022_020f24fc);
    }
}

static void func_ov022_020f1f50(BtlBoss10_RG* rg) {
    BattleActor* partner = gBattle->partner;

    switch (rg->unk_1FC) {
        case 0:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&rg->base.base.sprite, 1, 1);
                BtlEnmAi_FacePartner(&rg->base.base);
                s32 dy        = partner->position.y - rg->base.base.actor.position.y;
                rg->unk_214.x = partner->position.x - rg->base.base.actor.position.x;
                rg->unk_214.y = dy;
                rg->unk_214.z = 0;
                if (rg->base.base.actor.isFlipped == 0) {
                    rg->unk_214.x += 0x30000;
                } else {
                    rg->unk_214.x -= 0x30000;
                }
                func_ov022_020f1978(0x400, &rg->unk_214, &rg->unk_214);
                rg->unk_1FA = 4;
            }
            rg->base.base.actor.position.x += rg->unk_214.x;
            rg->base.base.actor.position.y += rg->unk_214.y;
            rg->base.base.actor.position.z += rg->unk_214.z;
            if (rg->unk_1F8 < rg->unk_1FA) {
                rg->unk_1F8++;
            } else {
                rg->unk_1F8 = 0;
                rg->unk_1FC++;
            }
            break;
        case 1:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&rg->base.base.sprite, 10, 1);
                BtlEnmAi_FacePartner(&rg->base.base);
                BtlBoss10_EffDash_CreateTask(&rg->base.base);
                BtlEnmAi_AttackAt(270, &rg->base.base, rg->base.base.actor.position.x, rg->base.base.actor.position.y,
                                  rg->base.base.actor.position.z);
                BtlEnmAi_PlaySe(&rg->base.base, SEIDX_SE_B003_KINKYORI_KOUGEKI);
                BtlEnmAi_PlaySe(&rg->base.base, data_ov022_020f596c[RNG_Next(5)]);
            }
            if (SpriteMgr_IsAnimationFinished(&rg->base.base.sprite.sprite)) {
                rg->unk_1F8 = 0;
                rg->unk_1FC++;
            } else {
                rg->unk_1F8++;
            }
            break;
        case 2:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&rg->base.base.sprite, 11, 1);
                BtlEnmAi_ReleaseAttackSlot(&rg->base);
                BtlEnmAi_AttackAt(270, &rg->base.base, rg->base.base.actor.position.x, rg->base.base.actor.position.y,
                                  rg->base.base.actor.position.z);
                BtlEnmAi_PlaySe(&rg->base.base, data_ov022_020f5944[RNG_Next(3)]);
            }
            if (SpriteMgr_IsAnimationFinished(&rg->base.base.sprite.sprite)) {
                func_ov022_020f19a4(rg, func_ov022_020f1b4c);
            } else {
                rg->unk_1F8++;
            }
            break;
    }
}

static void func_ov022_020f21c4(BtlBoss10_RG* rg) {
    BattleActor* partner = gBattle->partner;

    switch (rg->unk_1FC) {
        case 0:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&rg->base.base.sprite, 12, 1);
                BtlEnmAi_FacePartner(&rg->base.base);
                BtlEnmMgr_InitAfterimage(&rg->afterimage, rg->afterimageTracks, 4);
                BtlBoss10_EffJump_CreateTask(&rg->base.base);
                rg->unk_1FA   = 23;
                s32 dx        = partner->position.x - rg->base.base.actor.position.x;
                s32 dy        = partner->position.y - rg->base.base.actor.position.y;
                rg->unk_214.x = dx;
                rg->unk_214.y = dy;
                rg->unk_214.z = 0;
                Vec_Normalize(&rg->unk_214, &rg->unk_214);
                func_ov022_020f1978(0xF000, &rg->unk_214, &rg->unk_214);
                void* src = &rg->unk_214;
                func_ov003_020c39b0(src, src);
            }
            if (rg->unk_1F8 < rg->unk_1FA) {
                rg->unk_1F8++;
            } else {
                rg->unk_1F8 = 0;
                rg->unk_1FC++;
            }
            break;
        case 1:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&rg->base.base.sprite, 13, 1);
                rg->base.base.actor.xVelocity         = rg->unk_214.x;
                rg->base.base.actor.yVelocity         = rg->unk_214.y;
                rg->base.base.actor.linearDampingStep = 2560;
                rg->base.base.actor.zVelocity         = -0x12000;
                rg->base.base.actor.zGravity          = 0x2666;
                BtlEnmAi_PlaySe(&rg->base.base, SEIDX_SE_B003_JUMP_ATTACK);
                BtlEnmAi_PlaySe(&rg->base.base, SEIDX_SE_B003_SKATE);
                BtlEnmAi_PlaySe(&rg->base.base, SEIDX_BIITO_BTL_FB05);
            }
            if (rg->base.base.actor.zVelocity > ((0 - rg->base.base.actor.zGravity) * 2)) {
                rg->unk_1F8 = 0;
                rg->unk_1FC++;
            } else {
                rg->unk_1F8++;
            }
            break;
        case 2:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&rg->base.base.sprite, 14, 1);
            }
            rg->unk_280 =
                BtlEnmAi_AttackAt(271, &rg->base.base, rg->base.base.actor.position.x, rg->base.base.actor.position.y,
                                  rg->base.base.actor.position.z - (s32)I2F_RND(rg->base.base.actor.height / 2));
            if (rg->base.base.actor.zVelocity > (rg->base.base.actor.zGravity * 2)) {
                rg->unk_1F8 = 0;
                rg->unk_1FC++;
            } else {
                rg->unk_1F8++;
            }
            break;
        case 3:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&rg->base.base.sprite, 15, 1);
            }
            if (rg->base.base.actor.position.z >= 0) {
                rg->unk_1F8 = 0;
                rg->unk_1FC++;
            } else {
                rg->unk_1F8++;
            }
            break;
        case 4:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&rg->base.base.sprite, 16, 1);
                BtlEnmAi_PlaySe(&rg->base.base, SEIDX_SE_B003_SKATE);
            }
            if (SpriteMgr_IsAnimationFinished(&rg->base.base.sprite.sprite)) {
                func_ov022_020f19a4(rg, func_ov022_020f1a14);
            } else {
                rg->unk_1F8++;
            }
            break;
    }
}

static void func_ov022_020f24fc(BtlBoss10_RG* rg) {
    BattleActor* partner = gBattle->partner;

    switch (rg->unk_1FC) {
        case 0:
            if (rg->unk_1F8 == 0) {
                BtlEnmAi_FacePartner(&rg->base.base);
                BtlSprite_SetAnimFromTable(&rg->base.base.sprite, 2, 0);
                rg->unk_208 = partner->position.x;
                rg->unk_20C = partner->position.y;
                if (rg->base.base.actor.isFlipped == 0) {
                    rg->unk_208 -= 0x40000;
                } else {
                    rg->unk_208 += 0x40000;
                }
                rg->unk_1FA = 22;
            }
            BtlEnmAi_EaseTowards(&rg->base, rg->unk_208, rg->unk_20C);
            if (rg->unk_1F8 <= rg->unk_1FA) {
                rg->unk_1F8++;
            } else {
                rg->unk_1F8 = 0;
                rg->unk_1FC++;
            }
            break;
        case 1:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&rg->base.base.sprite, 17, 1);
                s32 dy        = partner->position.y - rg->base.base.actor.position.y;
                rg->unk_214.x = partner->position.x - rg->base.base.actor.position.x;
                rg->unk_214.y = dy;
                rg->unk_214.z = 0;
                func_ov022_020f1978(136, &rg->unk_214, &rg->unk_214);
            }
            if (SpriteMgr_IsAnimationFinished(&rg->base.base.sprite.sprite)) {
                rg->unk_1F8 = 0;
                rg->unk_1FC++;
            } else {
                rg->unk_1F8++;
            }
            break;
        case 2:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&rg->base.base.sprite, 18, 1);
                rg->base.base.actor.zVelocity = -0x8000;
                rg->base.base.actor.zGravity  = 2184;
                BtlEnmAi_PlaySe(&rg->base.base, SEIDX_SE_B003_SKATE);
                BtlEnmAi_PlaySe(&rg->base.base, SEIDX_BIITO_BTL_FB02);
            }
            rg->base.base.actor.position.x += rg->unk_214.x;
            rg->base.base.actor.position.y += rg->unk_214.y;
            if (rg->unk_1F8 < 8) {
                rg->unk_1F8++;
            } else {
                rg->unk_1F8 = 0;
                rg->unk_1FC++;
            }
            break;
        case 3:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&rg->base.base.sprite, 19, 1);
            }
            if (rg->unk_1F8 < 10) {
                rg->base.base.actor.position.x += rg->unk_214.x;
                rg->base.base.actor.position.y += rg->unk_214.y;
            } else {
                rg->base.base.actor.zVelocity = 0;
                rg->base.base.actor.zGravity  = 0;
            }
            if (SpriteMgr_IsAnimationFinished(&rg->base.base.sprite.sprite)) {
                rg->unk_1F8 = 0;
                rg->unk_1FC++;
            } else {
                rg->unk_1F8++;
            }
            break;
        case 4:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&rg->base.base.sprite, 20, 1);
                rg->unk_214.z = 0xA000;
            }
            rg->base.base.actor.position.x += rg->unk_214.x;
            rg->base.base.actor.position.y += rg->unk_214.y;
            rg->base.base.actor.position.z += rg->unk_214.z;
            if (rg->base.base.actor.position.z >= 0) {
                rg->unk_1F8 = 0;
                rg->unk_1FC++;
            } else {
                rg->unk_1F8++;
            }
            break;
        case 5:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&rg->base.base.sprite, 21, 1);
                BtlBoss10_EffBack_CreateTask(&rg->base.base);
                rg->base.base.actor.zVelocity = -0x3C00;
                rg->base.base.actor.zGravity  = 0x400;
                rg->unk_280                   = BtlEnmAi_AttackAt(272, &rg->base.base, rg->base.base.actor.position.x,
                                                                  rg->base.base.actor.position.y, rg->base.base.actor.position.z);
                BtlEnmAi_PlaySe(&rg->base.base, SEIDX_SE_B003_SKATE);
            }
            rg->base.base.actor.position.x -= rg->unk_214.x / 2;
            rg->base.base.actor.position.y -= rg->unk_214.y / 2;
            if (SpriteMgr_IsAnimationFinished(&rg->base.base.sprite.sprite)) {
                BtlSprite_SetAnimFromTable(&rg->base.base.sprite, 21, 0);
            }
            if ((rg->unk_1F8 > 0) && (rg->base.base.actor.position.z >= 0)) {
                func_ov022_020f19a4(rg, func_ov022_020f1b4c);
            } else {
                rg->unk_1F8++;
            }
            break;
    }
}

static void func_ov022_020f2910(BtlBoss10_RG* rg) {
    BattleActor* partner = gBattle->partner;
    BattleStage* camera  = &gBattle->stages[1];

    switch (rg->unk_1FC) {
        case 0:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&rg->base.base.sprite, 23, 1);
                BtlEnmAi_FacePartner(&rg->base.base);
                BtlEnmMgr_InitAfterimage(&rg->afterimage, rg->afterimageTracks, 6);
            }
            if (SpriteMgr_IsAnimationFinished(&rg->base.base.sprite.sprite)) {
                rg->unk_1F8 = 0;
                rg->unk_1FC++;
            } else {
                rg->unk_1F8++;
            }
            break;
        case 1:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&rg->base.base.sprite, 24, 0);
                if (rg->base.base.actor.isFlipped) {
                    rg->unk_214.x = -0x2000;
                } else {
                    rg->unk_214.x = 0x2000;
                }
                rg->unk_214.z = -0x4000;
                rg->base.base.actor.flags |= 0x10000000;
                rg->base.base.actor.zGravity = 0;
            }
            rg->unk_214.z -= 0x1000;
            if (rg->unk_214.z < -0x14000) {
                rg->unk_214.z = -0x14000;
            }
            rg->base.base.actor.position.x += rg->unk_214.x;
            rg->base.base.actor.position.z += rg->unk_214.z;
            if (rg->base.base.actor.position.z < -0x3C000) {
                rg->unk_1F8 = 0;
                rg->unk_1FC++;
            }
            break;
        case 2:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&rg->base.base.sprite, 25, 0);
                rg->unk_1FA = 15;
            }
            if (rg->unk_1F8 < rg->unk_1FA) {
                rg->unk_1F8++;
            } else {
                rg->unk_1F8 = 0;
                rg->unk_1FC++;
            }
            break;
        case 3:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&rg->base.base.sprite, 26, 1);
                rg->unk_208 = partner->position.x;
                rg->unk_20C = partner->position.y + 0x1000;
                rg->unk_210 = 0;
                BtlEnmAi_PlaySe(&rg->base.base, SEIDX_SE_B003_TSUIBI_KOUGEKI);
                BtlEnmAi_PlaySe(&rg->base.base, SEIDX_BIITO_BTL_FB07);
            }
            if (SpriteMgr_IsAnimationFinished(&rg->base.base.sprite.sprite)) {
                rg->unk_1F8 = 0;
                rg->unk_1FC++;
            } else {
                rg->unk_1F8++;
            }
            break;
        case 4:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&rg->base.base.sprite, 27, 0);
                rg->unk_1F8   = 20;
                rg->unk_214.x = 0xA000;
                rg->unk_214.y = 0;
                rg->unk_214.z = 0;
                rg->vec.x     = I2F(10) / rg->unk_1F8;
                rg->vec.y     = 0;
                rg->vec.z     = 0;
                if (rg->base.base.actor.isFlipped == 0) {
                    rg->unk_214.x *= -1;
                    rg->vec.x *= -1;
                }
                rg->unk_280 = 0;
                BtlBoss10_EffRush_CreateTask(&rg->base.base);
            }
            Vec_Add(&rg->unk_214, &rg->vec, &rg->unk_214);
            rg->base.base.actor.position.x += rg->unk_214.x;
            func_020265d4(&rg->base.base.actor.position.y, rg->unk_20C, rg->unk_1F8);
            func_020265d4(&rg->base.base.actor.position.z, rg->unk_210, rg->unk_1F8);
            rg->unk_1F8--;
            if (rg->unk_280 == 0) {
                rg->unk_280 = BtlEnmAi_AttackAt(273, &rg->base.base, rg->base.base.actor.position.x,
                                                rg->base.base.actor.position.y, rg->base.base.actor.position.z);
            }
            if (rg->unk_1F8 <= 0) {
                rg->unk_1F8 = 0;
                rg->unk_1FC++;
            }
            break;
        case 5:
            rg->base.base.actor.position.x += rg->unk_214.x;
            if (rg->unk_280 == 0) {
                rg->unk_280 = BtlEnmAi_AttackAt(273, &rg->base.base, rg->base.base.actor.position.x,
                                                rg->base.base.actor.position.y, rg->base.base.actor.position.z);
            }
            if ((rg->base.base.actor.position.x < (0 - (s32)I2F_RND(rg->base.base.actor.radius)) * 2) ||
                (rg->base.base.actor.position.x > camera->width + ((s32)I2F_RND(rg->base.base.actor.radius) * 2)))
            {
                func_ov022_020f19a4(rg, func_ov022_020f1b4c);
            } else {
                rg->unk_1F8++;
            }
            break;
    }
}

static void func_ov022_020f2dd8(BtlBoss10_RG* rg) {
    BattleEnemyShotSource shot;
    u16                   angle;

    switch (rg->unk_1FC) {
        case 0:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&rg->base.base.sprite, 28, 1);
                BtlEnmAi_FacePartner(&rg->base.base);
                rg->base.base.homeX = rg->base.base.actor.position.x;
                rg->base.base.homeY = rg->base.base.actor.position.y;
                rg->base.base.homeZ = rg->base.base.actor.position.z;
            }
            if (rg->base.base.sprite.sprite.frameTimer == 1) {
                if (rg->base.base.actor.isFlipped == 0) {
                    rg->base.base.actor.position.x -=
                        (s32)I2F_RND(data_ov022_020f5994[rg->base.base.sprite.sprite.currentFrame - 4].x);
                } else {
                    rg->base.base.actor.position.x +=
                        (s32)I2F_RND(data_ov022_020f5994[rg->base.base.sprite.sprite.currentFrame - 4].x);
                }
                rg->base.base.actor.position.y +=
                    (s32)I2F_RND(data_ov022_020f5994[rg->base.base.sprite.sprite.currentFrame - 4].y);
            }
            if ((rg->base.base.sprite.sprite.currentFrame == 8) && (rg->base.base.sprite.sprite.frameTimer == 1)) {
                if (rg->base.base.actor.isFlipped == 0) {
                    angle = 0x8000;
                } else {
                    angle = 0;
                }
                func_ov003_020cc834(&shot, &rg->base, &data_ov022_020f54bc, 274);
                shot.core.flags &= ~1;
                shot.core.flags |= 0x24;
                if (rg->base.base.actor.isFlipped == 0) {
                    shot.core.position.x -= I2F(32);
                } else {
                    shot.core.position.x += I2F(32);
                }
                shot.core.position.z -= I2F(24);
                func_ov003_020d1dc0(&shot, 0x2000, angle, 0x800, 5);
                BtlEnmAi_PlaySe(&rg->base.base, SEIDX_SE_B003_TOBI_DOUGU);
                BtlEnmAi_PlaySe(&rg->base.base, SEIDX_BIITO_BTL_FB03);
            }
            if (SpriteMgr_IsAnimationFinished(&rg->base.base.sprite.sprite)) {
                rg->unk_1F8 = 0;
                rg->unk_1FC++;
            } else {
                rg->unk_1F8++;
            }
            break;
        case 1:
            if (rg->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&rg->base.base.sprite, 3, 0);
                rg->unk_1F8 = 22;
                BtlEnmMgr_ClearAfterimage(&rg->afterimage);
                rg->unk_27C = 1;
            }
            BtlEnmAi_EaseTowards(&rg->base, rg->base.base.homeX, rg->base.base.homeY);
            rg->unk_1F8--;
            if (rg->unk_1F8 <= 0) {
                rg->unk_27C = 0;
                func_ov022_020f19a4(rg, func_ov022_020f1a14);
            }
            break;
    }
}

static void func_ov022_020f30dc(BtlBoss10_RG* rg) {
    if (BtlEnmAi_UpdateSubDefeat(&rg->base.base) == 0) {
        rg->unk_204 = 0;
    }
}

static void func_ov022_020f30f8(BtlBoss10_RG* rg) {
    if (rg->unk_1F8 == 0) {
        rg->base.base.seqLength = RNG_Next(120) + 44;
        BtlEnmAi_PlaySe(&rg->base.base, SEIDX_SE_B003_SKATE);
    }
    if (BtlEnmAi_UpdateGuard(&rg->base, 29) == 0) {
        func_ov022_020f19a4(rg, func_ov022_020f1a14);
    } else {
        rg->unk_1F8++;
    }
}

static void func_ov022_020f316c(BtlBoss10_RG* rg) {
    if (BtlEnmAi_UpdateSpecialWait(&rg->base.base, 0, 0) == 0) {
        func_ov022_020f19a4(rg, func_ov022_020f1a14);
    }
}

static s32 BtlBoss10_RG_Init(TaskPool* pool, Task* task, void* args) {
    BattleEnemySpawn* spawn = args;
    BtlBoss10_RG*     rg    = task->data;

    MI_CpuSet(rg, 0, sizeof(*rg));
    spawn->sprite++;
    BtlEnmMgr_InitActor(&rg->base.base, args);
    BtlEnmAi_LoadSubSprite(&rg->base.base);
    BtlEnmAi_FacePartner(&rg->base.base);
    func_ov003_020c2b5c(&rg->base);
    rg->unk_204 = 1;
    BtlEnmMgr_InitAfterimage(&rg->afterimage, rg->afterimageTracks, 6);
    func_ov022_020f19a4(rg, func_ov022_020f19ec);
    return 1;
}

static s32 BtlBoss10_RG_Update(TaskPool* pool, Task* task, void* args) {
    BtlBoss10_RG* rg = task->data;

    switch (BtlActor_PopPendingCommand(&rg->base.base.actor)) {
        default:
            break;
        case 1:
            if ((SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG01) == 0) && (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG02) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG03) == 0) && (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG_L01) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG_L02) == 0) && (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_FB01) == 0))
            {
                s32 ids[3] = {994, 995, 996};
                BtlEnmAi_PlaySe(&rg->base.base, ids[RNG_Next(3)]);
            }
            break;
        case 2:
            if ((SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG01) == 0) && (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG02) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG03) == 0) && (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG_L01) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG_L02) == 0) && (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_FB01) == 0))
            {
                s32 table0[2] = {997, 998};
                BtlEnmAi_PlaySe(&rg->base.base, table0[RNG_Next(2)]);
            }
            break;
        case 9:
            if ((SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG01) == 0) && (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG02) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG03) == 0) && (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG_L01) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_DMG_L02) == 0) && (SndMgr_IsSEPlaying(SEIDX_BIITO_BTL_FB01) == 0))
            {
                BtlEnmAi_PlaySe(&rg->base.base, SEIDX_BIITO_BTL_FB01);
            }
            BtlEnmAi_PlaySe(&rg->base.base, SEIDX_SE_PARTNER_GUARD);
            break;
        case 3:
            if (rg->base.base.flags18C & 0x10) {
                rg->base.base.flags18C = rg->base.base.flags18C | 0x20;
            } else {
                func_ov022_020f19a4(rg, func_ov022_020f30dc);
            }
            break;
        case 6:
            func_ov022_020f19a4(rg, func_ov022_020f316c);
            break;
    }
    if (rg->unk_200 != NULL) {
        rg->unk_200(rg);
    }
    BtlEnmAi_UpdateSub(&rg->base.base);
    return rg->unk_204;
}

static s32 BtlBoss10_RG_Render(TaskPool* pool, Task* task, void* args) {
    BtlBoss10_RG* rg = task->data;

    BtlEnmAi_RenderNoise(rg);
    if (((rg->unk_200 == func_ov022_020f21c4) && (rg->unk_1FC >= 1)) ||
        ((rg->unk_200 == func_ov022_020f2910) && (rg->unk_1FC >= 3)))
    {
        BtlEnmMgr_RenderAfterimage(&rg->afterimage, &rg->base);
    }
    return 1;
}

static s32 BtlBoss10_RG_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_ReleaseNoise(task->data);
    return 1;
}

static s32 BtlBoss10_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlBoss10_RG_Init,
        .update     = BtlBoss10_RG_Update,
        .render     = BtlBoss10_RG_Render,
        .cleanup    = BtlBoss10_RG_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}
