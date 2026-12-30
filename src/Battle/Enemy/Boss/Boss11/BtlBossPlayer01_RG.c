#include "Battle/BattleRegion.h"
#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlPlayerUtil.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss11.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include "Engine/Math/Random.h"
#include "Engine/Resources/TexVram.h"
#include "Engine/Sound/SndMgr.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "FixedPoint.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

static const BattleSpriteAnim data_ov023_020f7794[25];
static void                   func_ov023_020f4b10(BtlBossPlayer01_RG* rg);
static void                   func_ov023_020f4c3c(BtlBossPlayer01_RG* rg);
static void                   func_ov023_020f4cb8(BtlBossPlayer01_RG* rg);
static void                   func_ov023_020f4d68(BtlBossPlayer01_RG* rg);
static void                   func_ov023_020f4f28(BtlBossPlayer01_RG* rg);
static void                   func_ov023_020f500c(BtlBossPlayer01_RG* rg);
static void                   func_ov023_020f519c(BtlBossPlayer01_RG* rg);
static void                   func_ov023_020f5230(BtlBossPlayer01_RG* rg);
static s32                    BtlBossPlayer01_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const BinIdentifier data_ov023_020f776c = {3, "Apl_Mor/Grp_BtlBossPly01.bin"};

static const BattleSpriteDesc data_ov023_020f7784 = {&data_ov023_020f776c, data_ov023_020f7794, 0, 19, 64};

const TaskHandle Tsk_BtlBossPlayer01_RG = {"Tsk_BtlBossPlayer01_RG", BtlBossPlayer01_RG_RunTask, sizeof(BtlBossPlayer01_RG)};

static const BattleSpriteAnim data_ov023_020f7794[25] = {
    { 1,  3,  2,  0},
    { 1,  3,  2,  1},
    { 4,  6,  5,  0},
    { 4,  6,  5,  1},
    { 4,  6,  5,  2},
    { 4,  6,  5,  3},
    { 4,  6,  5,  4},
    { 4,  6,  5,  5},
    { 4,  6,  5,  6},
    { 4,  6,  5,  7},
    { 4,  6,  5,  8},
    { 4,  6,  5,  9},
    { 4,  6,  5, 10},
    { 4,  6,  5, 11},
    { 4,  6,  5, 12},
    { 4,  6,  5,  1},
    { 7,  9,  8,  0},
    {10, 12, 11,  0},
    {10, 12, 11,  1},
    {10, 12, 11,  2},
    {13, 15, 14,  0},
    {13, 15, 14,  1},
    {13, 15, 14,  2},
    {16, 18, 17,  0},
    {16, 18, 17,  1},
};

const BattleSpriteDesc* data_ov023_020f7a24[1] = {
    &data_ov023_020f7784,
};

static void func_ov023_020f4998(BtlBossPlayer01_RG* rg) {
    if (SndMgr_IsSEPlaying(SEIDX_SHIKI_AYATSU_BTL_DMG01) == 0) {
        if (SndMgr_IsSEPlaying(SEIDX_SHIKI_AYATSU_BTL_DMG02) == 0) {
            if (SndMgr_IsSEPlaying(SEIDX_SHIKI_AYATSU_BTL_DMG03) == 0) {
                u16 roll = RNG_Next(0xFFFF) % 3;
                switch (roll) {
                    case 0:
                        BtlSe_PlayAtSubX(SEIDX_SHIKI_AYATSU_BTL_DMG01, rg->base.actor.position.x);
                        break;
                    case 1:
                        BtlSe_PlayAtSubX(SEIDX_SHIKI_AYATSU_BTL_DMG02, rg->base.actor.position.x);
                        break;
                    case 2:
                        BtlSe_PlayAtSubX(SEIDX_SHIKI_AYATSU_BTL_DMG03, rg->base.actor.position.x);
                        break;
                }
            }
        }
    }
}

static void func_ov023_020f4a54(BtlBossPlayer01_RG* rg, s32 x, s32 y, s32 z) {
    BattleActor* partner = gBattle->partner;

    gBattle->partner = &rg->base.actor;
    BtlPlayerUtil_WarpCharacter(1, x, y, z);
    gBattle->partner = partner;
    rg->base.homeX   = x;
    rg->base.homeY   = y;
    rg->base.homeZ   = z;
}

static void func_ov023_020f4aa8(BtlBossPlayer01_RG* rg) {
    if (BtlEnmAi_UpdateEntrance(&rg->base) == 0) {
        BtlBossPly01_Eff_CreateTask(rg);
        BtlEnmAi_ResetState(&rg->base);
        rg->base.actor.zVelocity = 0;
        rg->base.actor.zGravity  = 0;
        rg->unk_1D4              = func_ov023_020f4b10;
        rg->unk_1D0              = 0;
        rg->unk_1CC              = 0;
    }
}

static void func_ov023_020f4af4(BtlBossPlayer01_RG* rg) {
    if (BtlEnmAi_UpdateSubDefeat(&rg->base) == 0) {
        rg->unk_1D8 = 0;
    }
}

static void func_ov023_020f4b10(BtlBossPlayer01_RG* rg) {
    if (rg->base.actor.position.z < 0) {
        BtlSprite_SetAnimFromTable(&rg->base.sprite, 1, 0);
    } else {
        BtlSprite_SetAnimFromTable(&rg->base.sprite, 0, 0);
    }
    if (rg->unk_1CC == 0) {
        rg->unk_1CE = BtlEnmAi_RollIdleTime(&rg->base);
    }
    if (rg->unk_1CC > rg->unk_1CE) {
        if (BtlEnmAi_RollAttack(&rg->base)) {
            rg->unk_1C2 = 0;
            BtlEnmAi_ResetState(&rg->base);
            rg->base.actor.zVelocity = 0;
            rg->base.actor.zGravity  = 0;
            rg->unk_1D4              = func_ov023_020f4c3c;
            rg->unk_1D0              = 0;
            rg->unk_1CC              = 0;
        } else {
            if (rg->base.actor.position.z >= 0) {
                BtlEnmAi_ResetState(&rg->base);
                rg->base.actor.zVelocity = 0;
                rg->base.actor.zGravity  = 0;
                rg->unk_1D4              = func_ov023_020f519c;
                rg->unk_1D0              = 0;
                rg->unk_1CC              = 0;
            } else {
                BtlEnmAi_ResetState(&rg->base);
                rg->base.actor.zVelocity = 0;
                rg->base.actor.zGravity  = 0;
                rg->unk_1D4              = func_ov023_020f5230;
                rg->unk_1D0              = 0;
                rg->unk_1CC              = 0;
            }
        }
    } else {
        rg->unk_1CC++;
    }
}

static void func_ov023_020f4c3c(BtlBossPlayer01_RG* rg) {
    if (BtlEnmAi_UpdateFlash(&rg->base) == 0) {
        if (rg->base.actor.position.z >= 0) {
            BtlEnmAi_ResetState(&rg->base);
            rg->base.actor.zVelocity = 0;
            rg->base.actor.zGravity  = 0;
            rg->unk_1D4              = func_ov023_020f4cb8;
            rg->unk_1D0              = 0;
            rg->unk_1CC              = 0;
        } else {
            BtlEnmAi_ResetState(&rg->base);
            rg->base.actor.zVelocity = 0;
            rg->base.actor.zGravity  = 0;
            rg->unk_1D4              = func_ov023_020f4f28;
            rg->unk_1D0              = 0;
            rg->unk_1CC              = 0;
        }
    }
}

static void func_ov023_020f4cb8(BtlBossPlayer01_RG* rg) {
    if (rg->unk_1D0 == 0) {
        if (rg->unk_1CC == 0) {
            rg->unk_1C4 = 1;
            BtlSprite_SetAnimFromTable(&rg->base.sprite, 16, 1);
            BtlSprite_Restart(&rg->base.sprite);
            rg->unk_1C2++;
            rg->unk_1CC = 20;
        }
        rg->unk_1CC--;
        if (rg->unk_1CC <= 0) {
            if (rg->unk_1C2 >= 3) {
                BtlEnmAi_ResetState(&rg->base);
                rg->base.actor.zVelocity = 0;
                rg->base.actor.zGravity  = 0;
                rg->unk_1D4              = func_ov023_020f4d68;
                rg->unk_1D0              = 0;
                rg->unk_1CC              = 0;
            }
        }
    }
}

static void func_ov023_020f4d68(BtlBossPlayer01_RG* rg) {
    switch (rg->unk_1D0) {
        default:
            break;
        case 0:
            if (rg->unk_1CC == 0) {
                rg->unk_1C4 = 2;
                rg->base.actor.flags |= 0x10;
                BtlSprite_SetAnimFromTable(&rg->base.sprite, 17, 1);
                rg->unk_1CC++;
            }
            if (rg->unk_1C4 == 0) {
                rg->unk_1D0++;
                rg->unk_1CC = 0;
            }
            break;
        case 1:
            if (rg->unk_1CC == 0) {
                rg->unk_1CC = 20;
            }
            rg->unk_1CC--;
            if (rg->unk_1CC <= 0) {
                rg->unk_1D0++;
                rg->unk_1CC = 0;
            }
            break;
        case 2:
            if (rg->unk_1CC == 0) {
                BtlSprite_SetAnimFromTable(&rg->base.sprite, 18, 0);
                rg->base.actor.zGravity = 0x400;
                BtlActor_SetJumpDuration(&rg->base.actor, 46);
                rg->unk_1CC = 46;
            }
            rg->unk_1CC--;
            if (rg->unk_1CC <= 0) {
                rg->unk_1D0++;
                rg->unk_1CC = 0;
            }
            break;
        case 3:
            if (rg->unk_1CC == 0) {
                BtlSprite_SetAnimFromTable(&rg->base.sprite, 19, 1);
                rg->unk_1CC++;
            }
            if (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite)) {
                rg->base.actor.flags &= ~0x10;
                BtlEnmAi_ResetState(&rg->base);
                rg->base.actor.zVelocity = 0;
                rg->base.actor.zGravity  = 0;
                rg->unk_1D4              = func_ov023_020f4b10;
                rg->unk_1D0              = 0;
                rg->unk_1CC              = 0;
            }
            break;
    }
}

static void func_ov023_020f4f28(BtlBossPlayer01_RG* rg) {
    rg->base.actor.zVelocity = 0;
    if (rg->unk_1D0 == 0) {
        if (rg->unk_1CC == 0) {
            BtlSprite_SetAnimFromTable(&rg->base.sprite, (rg->unk_1C2 % 3) + 20, 1);
            BtlSprite_Restart(&rg->base.sprite);
            rg->unk_1C4 = 1;
            rg->unk_1C2++;
            rg->unk_1CC = 20;
        }
        rg->unk_1CC--;
        if (rg->unk_1CC <= 0) {
            if (rg->unk_1C2 >= 3) {
                BtlEnmAi_ResetState(&rg->base);
                rg->base.actor.zVelocity = 0;
                rg->base.actor.zGravity  = 0;
                rg->unk_1D4              = func_ov023_020f500c;
                rg->unk_1D0              = 0;
                rg->unk_1CC              = 0;
            }
        }
    }
}

static void func_ov023_020f500c(BtlBossPlayer01_RG* rg) {
    rg->base.actor.zVelocity = 0;
    switch (rg->unk_1D0) {
        case 0:
            if (rg->unk_1CC == 0) {
                rg->unk_1C4 = 2;
                rg->base.actor.flags |= 0x10;
                rg->unk_1CC++;
            }
            if (rg->unk_1C4 == 0) {
                rg->unk_1D0++;
                rg->unk_1CC = 0;
            }
            break;
        case 1:
            if (rg->unk_1CC == 0) {
                BtlSprite_SetAnimFromTable(&rg->base.sprite, 23, 1);
                rg->unk_1CC = 20;
            }
            if (rg->unk_1CC > 0) {
                func_020265d4(&rg->base.actor.position.z, -I2F(80), rg->unk_1CC);
                rg->unk_1CC--;
            }
            if (rg->unk_1CC <= 0) {
                rg->unk_1D0++;
                rg->unk_1CC = 0;
            }
            break;
        case 2:
            if (rg->unk_1CC == 0) {
                BtlSprite_SetAnimFromTable(&rg->base.sprite, 24, 1);
                rg->unk_1CC = 8;
            }
            rg->unk_1CC--;
            if (rg->unk_1CC <= 0) {
                rg->base.actor.flags &= ~0x10;
                BtlEnmAi_ResetState(&rg->base);
                rg->base.actor.zVelocity = 0;
                rg->base.actor.zGravity  = 0;
                rg->unk_1D4              = func_ov023_020f4b10;
                rg->unk_1D0              = 0;
                rg->unk_1CC              = 0;
            }
            break;
    }
}

static void func_ov023_020f519c(BtlBossPlayer01_RG* rg) {
    if (rg->unk_1D0 == 0) {
        if (rg->unk_1CC) {
            return;
        }
    } else {
        return;
    }
    rg->unk_1C4 = 4;
    BtlSprite_SetAnimFromTable(&rg->base.sprite, 1, 0);
    func_ov023_020f4a54(rg, rg->base.actor.position.x, rg->base.actor.position.y, -I2F(64));
    BtlEnmAi_PlaySe(&rg->base, SEIDX_SE_GIRL_AYATSU_TELEPORT_UP);
    BtlEnmAi_ResetState(&rg->base);
    rg->base.actor.zVelocity = 0;
    rg->base.actor.zGravity  = 0;
    rg->unk_1D4              = func_ov023_020f4b10;
    rg->unk_1D0              = 0;
    rg->unk_1CC              = 0;
}

static void func_ov023_020f5230(BtlBossPlayer01_RG* rg) {
    if (rg->unk_1D0 == 0) {
        if (rg->unk_1CC) {
            return;
        }
    } else {
        return;
    }
    rg->unk_1C4 = 5;
    BtlSprite_SetAnimFromTable(&rg->base.sprite, 0, 0);
    func_ov023_020f4a54(rg, rg->base.actor.position.x, rg->base.actor.position.y, 0);
    BtlEnmAi_PlaySe(&rg->base, SEIDX_SE_GIRL_AYATSU_TELEPORT_DOWN);
    BtlEnmAi_ResetState(&rg->base);
    rg->base.actor.zVelocity = 0;
    rg->base.actor.zGravity  = 0;
    rg->unk_1D4              = func_ov023_020f4b10;
    rg->unk_1D0              = 0;
    rg->unk_1CC              = 0;
}

static void func_ov023_020f52bc(BtlBossPlayer01_RG* rg) {
    if (BtlEnmAi_UpdateSpecialWait(&rg->base, 1, 1) == 0) {
        BtlEnmAi_ResetState(&rg->base);
        rg->base.actor.zVelocity = 0;
        rg->base.actor.zGravity  = 0;
        rg->unk_1D4              = func_ov023_020f4b10;
        rg->unk_1D0              = 0;
        rg->unk_1CC              = 0;
    }
}

// Nonmatching
static s32 BtlBossPlayer01_RG_Init(TaskPool* pool, Task* task, void* args) {
    BtlBossPlayer01_RG* rg;
    BattleStage*        camera = &gBattle->stages[1];

    rg = task->data;
    MI_CpuSet(rg, 0, sizeof(*rg));
    BtlEnmMgr_PlacePartner((camera->width / 2) + I2F(64), camera->height / 2);
    BtlEnmMgr_InitActor(&rg->base, args);
    BtlEnmAi_LoadSubSprite(&rg->base);
    BtlEnmAi_FacePartner(&rg->base);
    BtlEnmMgr_LinkWithGroup((BattleNoiseActor*)rg, 54);
    rg->base.homeX            = (camera->width / 2) - I2F(64);
    rg->base.actor.position.x = rg->base.homeX;
    rg->base.homeY            = camera->height / 2;
    rg->base.actor.position.y = rg->base.homeY;
    rg->base.actor.zGravity   = 0;
    rg->unk_1C0               = 0;
    rg->unk_1C2               = 0;
    rg->unk_1C8               = 0;
    rg->unk_1C4               = 0;
    rg->unk_1D8               = 1;
    BtlEnmAi_ResetState(&rg->base);
    rg->base.actor.zVelocity = 0;
    rg->unk_1D4              = func_ov023_020f4aa8;
    rg->base.actor.zGravity  = 0;
    rg->unk_1D0              = 0;
    rg->unk_1CC              = 0;
    BtlBossDoll_RG_CreateTask(rg, &rg->unk_1C4);
    return 1;
}

static s32 BtlBossPlayer01_RG_Update(TaskPool* pool, Task* task, void* args) {
    BtlBossPlayer01_RG* rg = task->data;

    if (data_ov023_020f7c60) {
        return 1;
    }
    switch (BtlActor_PopPendingCommand(&rg->base.actor)) {
        default:
            break;
        case 1:
            func_ov023_020f4998(rg);
            break;
        case 2:
            func_ov023_020f4998(rg);
            break;
        case 3:
            BtlEnmAi_ResetState(&rg->base);
            rg->base.actor.zVelocity = 0;
            rg->base.actor.zGravity  = 0;
            rg->unk_1D4              = func_ov023_020f4af4;
            rg->unk_1D0              = 0;
            rg->unk_1CC              = 0;
            break;
        case 6:
            BtlEnmAi_ResetState(&rg->base);
            rg->base.actor.zVelocity = 0;
            rg->base.actor.zGravity  = 0;
            rg->unk_1D4              = func_ov023_020f52bc;
            rg->unk_1D0              = 0;
            rg->unk_1CC              = 0;
            break;
    }
    if (rg->unk_1C8 > 0) {
        rg->unk_1C8--;
    }
    if (rg->unk_1D4 != NULL) {
        rg->unk_1D4(rg);
    }
    BtlEnmAi_UpdateSub(&rg->base);
    return rg->unk_1D8;
}

static s32 BtlBossPlayer01_RG_Render(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_RenderNoise(task->data);
    return 1;
}

static s32 BtlBossPlayer01_RG_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_ReleaseNoise(task->data);
    return 1;
}

static s32 BtlBossPlayer01_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlBossPlayer01_RG_Init,
        .update     = BtlBossPlayer01_RG_Update,
        .render     = BtlBossPlayer01_RG_Render,
        .cleanup    = BtlBossPlayer01_RG_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}
