#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/Boss/Boss15.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnmAura.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "Engine/Sound/SndMgr.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "FixedPoint.h"
#include <nitro/mi/cpumem.h>

struct BtlBoss15_RG;

typedef void (*BtlBoss15RGCallback)(struct BtlBoss15_RG*);

typedef struct BtlBoss15_RG {
    /* 0x000 */ BattleNoiseActor    base;
    /* 0x1F8 */ BattleSpriteDesc    secondShotLoadParams;
    /* 0x208 */ s32                 shotTaskIds[6];
    /* 0x220 */ s16                 unk_220;
    /* 0x222 */ s16                 unk_222;
    /* 0x224 */ s16                 unk_224;
    /* 0x226 */ u8                  unk_226[2];
    /* 0x228 */ BtlBoss15RGCallback unk_228;
    /* 0x22C */ s32                 unk_22C;
} BtlBoss15_RG; // Size: 0x230

static void func_ov024_020f2070(BtlBoss15_RG* boss);
static void func_ov024_020f2188(BtlBoss15_RG* boss);
static void func_ov024_020f229c(BtlBoss15_RG* boss);
static void func_ov024_020f2324(BtlBoss15_RG* boss);
static void func_ov024_020f2390(BtlBoss15_RG* boss);
static void func_ov024_020f23ec(BtlBoss15_RG* boss);
static void func_ov024_020f2450(BtlBoss15_RG* boss);
static s32  BtlBoss15_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlBoss15_RG = {"Tsk_BtlBoss15_RG", BtlBoss15_RG_RunTask, sizeof(BtlBoss15_RG)};

static void func_ov024_020f2020(BtlBoss15_RG* boss, void (*callback)(BtlBoss15_RG*)) {
    BtlEnmMgr_ResetNoise(&boss->base);
    boss->unk_228 = callback;
    boss->unk_224 = 0;
    boss->unk_220 = 0;
}

static void func_ov024_020f2048(BtlBoss15_RG* boss) {
    if (BtlEnmAi_UpdateEntrance(&boss->base.base) == 0) {
        func_ov024_020f2020(boss, func_ov024_020f2070);
    }
}

static void func_ov024_020f2070(BtlBoss15_RG* boss) {
    if (boss->unk_220 == 0) {
        BtlSprite_SetAnimFromTable(&boss->base.base.sprite, 0, 0);
        BtlEnmAi_FaceTarget(&boss->base.base);
        boss->unk_222 = BtlEnmAura_GetAttack(&boss->base);
    }
    if (boss->unk_220 > boss->unk_222) {
        if (BtlEnmAi_RollAttack(&boss->base.base)) {
            if (BtlEnmAi_ClaimSubAttackSlot(boss)) {
                func_ov024_020f2020(boss, func_ov024_020f2324);
            }
        } else {
            BtlBoss15RGCallback states[2] = {func_ov024_020f2188, func_ov024_020f229c};
            u16                 roll      = RNG_Next(2);
            if (func_ov024_020f1080(&boss->base.base)) {
                roll = RNG_Next(1);
            }
            func_ov024_020f2020(boss, states[roll]);
        }
    } else {
        boss->unk_220++;
    }
    if (!(boss->base.base.partner->flags18C & 0x80)) {
        return;
    }
    func_ov024_020f2020(boss, func_ov024_020f229c);
}

static void func_ov024_020f2188(BtlBoss15_RG* boss) {
    BtlVec2 target;
    s32     stageWidth;
    s32     targetZ;

    if (boss->unk_220 == 0) {
        BtlEnmAi_FindSubSpotFromHome(&boss->base.base, (s32*)&target);
        if (target.x < (gBattle->stages[1].width / 2)) {
            stageWidth = (gBattle->stages[1].width / 4) - I2F(20);
        } else {
            stageWidth = ((gBattle->stages[1].width / 4) * 3) + I2F(20);
        }
        boss->base.targetX = stageWidth;
        boss->base.targetY = target.y;
        if (RNG_Next(2)) {
            targetZ = 0;
        } else {
            targetZ = -0x40000;
        }
        boss->base.targetZ = targetZ;
        BtlEnmAi_PlaySe(&boss->base.base, SEIDX_SE_B001_MOVE);
    }
    if (BtlEnmMgr_UpdateLeap(&boss->base, 1, boss->base.targetX, boss->base.targetY, boss->base.targetZ, I2F(5)) == 0) {
        boss->base.base.homeX = boss->base.base.actor.position.x;
        boss->base.base.homeY = boss->base.base.actor.position.y;
        boss->base.base.homeZ = boss->base.base.actor.position.z;
        func_ov024_020f2020(boss, func_ov024_020f2070);
    } else {
        boss->unk_220++;
    }
}

static void func_ov024_020f229c(BtlBoss15_RG* boss) {
    s32 swapState = BtlEnmMgr_UpdateSwap(&boss->base, 7);

    if ((boss->base.state == 1) && (boss->base.timer == 0)) {
        BtlEnmAi_PlaySe(&boss->base.base, SEIDX_SE_B001_KUUKANN_TENNI_DISAPPEAR);
    }
    if ((boss->base.state == 2) && (boss->base.timer == 0)) {
        BtlEnmAi_PlaySe(&boss->base.base, SEIDX_SE_B001_KUUKANN_TENNI_APPEAR);
    }
    if (swapState == 0) {
        func_ov024_020f2020(boss, func_ov024_020f2070);
    } else {
        boss->unk_220++;
    }
}

static void func_ov024_020f2324(BtlBoss15_RG* boss) {
    if (BtlEnmAi_UpdateFlash(&boss->base.base) == 0) {
        BtlBoss15RGCallback states[3] = {func_ov024_020f2390, func_ov024_020f23ec, func_ov024_020f2450};
        u16                 step      = RNG_Next(3);
        if (boss->base.base.spriteIndex == 1) {
            step = RNG_Next(2);
        }
        func_ov024_020f2020(boss, states[step]);
    }
}

static void func_ov024_020f2390(BtlBoss15_RG* boss) {
    if (func_ov024_020f1168(&boss->base, 288, 0x4000, 3, 19) == 0) {
        func_ov024_020f2020(boss, func_ov024_020f2070);
    } else {
        boss->unk_220++;
    }
}

static void func_ov024_020f23ec(BtlBoss15_RG* boss) {
    if (func_ov024_020f17f8(&boss->base, boss->shotTaskIds, 290, 0x4000, 546, 546) == 0) {
        func_ov024_020f2020(boss, func_ov024_020f2070);
    } else {
        boss->unk_220++;
    }
}

static void func_ov024_020f2450(BtlBoss15_RG* boss) {
    if (func_ov024_020f1bac(&boss->base, &boss->secondShotLoadParams, 291, 292, 0x3000) == 0) {
        func_ov024_020f2020(boss, func_ov024_020f2070);
    } else {
        boss->unk_220++;
    }
}

static void func_ov024_020f24b0(BtlBoss15_RG* boss) {
    if (BtlEnmAi_UpdateSubDefeat(&boss->base.base) == 0) {
        boss->unk_22C = 0;
    }
}

static void func_ov024_020f24cc(BtlBoss15_RG* boss) {
    if (BtlEnmAi_UpdateSpecialWait(&boss->base.base, 0, 0) == 0) {
        func_ov024_020f2020(boss, func_ov024_020f2070);
    }
}

static s32 BtlBoss15_RG_Init(TaskPool* pool, Task* task, void* args) {
    u32           i;
    BtlBoss15_RG* boss = task->data;

    MI_CpuSet(boss, 0, sizeof(*boss));
    BtlEnmMgr_InitActor(&boss->base.base, args);
    BtlEnmAi_LoadSubSprite(&boss->base.base);
    BtlEnmAi_FacePartner(&boss->base.base);
    BtlEnmMgr_LinkWithGroup(&boss->base, 55);
    BtlEnmMgr_LinkWithGroup(&boss->base, 57);
    func_ov003_020c2b5c(&boss->base);
    boss->base.base.actor.zGravity = 0;
    if (boss->base.base.partner != NULL) {
        btlEnmAura_Spawn(&boss->base);
    }
    for (i = 0; i < 6; i++) {
        boss->shotTaskIds[i] = -1;
    }
    boss->unk_22C = 1;
    func_ov024_020f2020(boss, func_ov024_020f2048);
    return 1;
}

static s32 BtlBoss15_RG_Update(TaskPool* pool, Task* task, void* args) {
    BtlBoss15_RG* boss = task->data;

    switch (BtlActor_PopPendingCommand(&boss->base.base.actor)) {
        default:
            break;
        case 1:
            if ((SndMgr_IsSEPlaying(SEIDX_KARIYA_BTL_DMG01) == 0) && (SndMgr_IsSEPlaying(SEIDX_KARIYA_BTL_DMG02) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_KARIYA_BTL_DMG_L01) == 0) && (SndMgr_IsSEPlaying(SEIDX_KARIYA_B_BTL_DMG01) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_KARIYA_B_BTL_DMG02) == 0) && (SndMgr_IsSEPlaying(SEIDX_KARIYA_B_BTL_DMG03) == 0))
            {
                if (boss->base.base.spriteIndex < 2) {
                    if (RNG_Next(2)) {
                        BtlEnmAi_PlaySe(&boss->base.base, SEIDX_KARIYA_BTL_DMG01);
                    } else {
                        BtlEnmAi_PlaySe(&boss->base.base, SEIDX_KARIYA_BTL_DMG02);
                    }
                } else if (RNG_Next(2)) {
                    BtlEnmAi_PlaySe(&boss->base.base, SEIDX_KARIYA_B_BTL_DMG01);
                } else {
                    BtlEnmAi_PlaySe(&boss->base.base, SEIDX_KARIYA_B_BTL_DMG02);
                }
            }
            break;
        case 2:
            if ((SndMgr_IsSEPlaying(SEIDX_KARIYA_BTL_DMG01) == 0) && (SndMgr_IsSEPlaying(SEIDX_KARIYA_BTL_DMG02) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_KARIYA_BTL_DMG_L01) == 0) && (SndMgr_IsSEPlaying(SEIDX_KARIYA_B_BTL_DMG01) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_KARIYA_B_BTL_DMG02) == 0) && (SndMgr_IsSEPlaying(SEIDX_KARIYA_B_BTL_DMG03) == 0))
            {
                if (boss->base.base.spriteIndex < 2) {
                    BtlEnmAi_PlaySe(&boss->base.base, SEIDX_KARIYA_BTL_DMG_L01);
                } else {
                    BtlEnmAi_PlaySe(&boss->base.base, SEIDX_KARIYA_B_BTL_DMG03);
                }
            }
            break;
        case 3:
            if ((SndMgr_IsSEPlaying(SEIDX_KARIYA_BTL_DMG01) == 0) && (SndMgr_IsSEPlaying(SEIDX_KARIYA_BTL_DMG02) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_KARIYA_BTL_DMG_L01) == 0) && (SndMgr_IsSEPlaying(SEIDX_KARIYA_B_BTL_DMG01) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_KARIYA_B_BTL_DMG02) == 0) && (SndMgr_IsSEPlaying(SEIDX_KARIYA_B_BTL_DMG03) == 0))
            {
                if (boss->base.base.spriteIndex < 2) {
                    BtlEnmAi_PlaySe(&boss->base.base, SEIDX_KARIYA_BTL_DMG_L01);
                } else {
                    BtlEnmAi_PlaySe(&boss->base.base, SEIDX_KARIYA_B_BTL_DMG03);
                }
            }
            func_ov024_020f2020(boss, func_ov024_020f24b0);
            break;
        case 6:
            func_ov024_020f2020(boss, func_ov024_020f24cc);
            break;
    }
    if (boss->unk_228 != NULL) {
        boss->unk_228(boss);
    }
    BtlEnmAi_UpdateSub(&boss->base.base);
    return boss->unk_22C;
}

static s32 BtlBoss15_RG_Render(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_RenderNoise(task->data);
    return 1;
}

static s32 BtlBoss15_RG_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_ReleaseNoise(task->data);
    return 1;
}

static s32 BtlBoss15_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlBoss15_RG_Init,
        .update     = BtlBoss15_RG_Update,
        .render     = BtlBoss15_RG_Render,
        .cleanup    = BtlBoss15_RG_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}
