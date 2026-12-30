#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/Boss/Boss15.h"
#include "Battle/Enemy/Boss/Boss16.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnmAura.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Battle/Tasks/BtlPop.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "Engine/Sound/SndMgr.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "FixedPoint.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

struct BtlBoss16_RG;

typedef void (*BtlBoss16RGCallback)(struct BtlBoss16_RG*);

typedef struct BtlBoss16_RG {
    /* 0x000 */ BattleNoiseActor    base;
    /* 0x1F8 */ s32                 shotTaskIds[6];
    /* 0x210 */ s32                 targetX;
    /* 0x214 */ s32                 targetY;
    /* 0x218 */ s32                 unk_218;
    /* 0x21C */ s16                 unk_21C;
    /* 0x21E */ s16                 unk_21E;
    /* 0x220 */ s16                 unk_220;
    /* 0x222 */ u8                  unk_222[2];
    /* 0x224 */ BtlBoss16RGCallback unk_224;
    /* 0x228 */ s32                 unk_228;
} BtlBoss16_RG; // Size: 0x22C

static void func_ov024_020f40f0(BtlBoss16_RG* boss);
static void func_ov024_020f4264(BtlBoss16_RG* boss);
static void func_ov024_020f4378(BtlBoss16_RG* boss);
static void func_ov024_020f445c(BtlBoss16_RG* boss);
static void func_ov024_020f44c4(BtlBoss16_RG* boss);
static void func_ov024_020f4524(BtlBoss16_RG* boss);
static void func_ov024_020f46cc(BtlBoss16_RG* boss);
static void func_ov024_020f4730(BtlBoss16_RG* boss);
static s32  BtlBoss16_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlBoss16_RG = {"Tsk_BtlBoss16_RG", BtlBoss16_RG_RunTask, sizeof(BtlBoss16_RG)};

s32 gBoss16RecoveryTimer;

static void func_ov024_020f40a0(BtlBoss16_RG* boss, void (*callback)(BtlBoss16_RG*)) {
    BtlEnmMgr_ResetNoise(&boss->base);
    boss->unk_224 = callback;
    boss->unk_220 = 0;
    boss->unk_21C = 0;
}

static void func_ov024_020f40c8(BtlBoss16_RG* boss) {
    if (BtlEnmAi_UpdateEntrance(&boss->base.base) == 0) {
        func_ov024_020f40a0(boss, func_ov024_020f40f0);
    }
}

static void func_ov024_020f40f0(BtlBoss16_RG* boss) {
    if (boss->unk_21C == 0) {
        BtlSprite_SetAnimFromTable(&boss->base.base.sprite, 0, 0);
        BtlEnmAi_FaceTarget(&boss->base.base);
        boss->unk_21E = BtlEnmAura_GetAttack(&boss->base);
        boss->unk_21E =
            (((boss->unk_21E / 2) * boss->base.base.actor.currentHp) / boss->base.base.actor.maxHp) + (boss->unk_21E / 2);
    }
    if (boss->unk_21C > boss->unk_21E) {
        if ((boss->base.base.spriteIndex != 1) && (gBoss16RecoveryTimer <= 0)) {
            func_ov024_020f40a0(boss, func_ov024_020f4730);
        } else if (BtlEnmAi_RollAttack(&boss->base.base)) {
            if (BtlEnmAi_ClaimSubAttackSlot(boss)) {
                func_ov024_020f40a0(boss, func_ov024_020f445c);
            }
        } else {
            BtlBoss16RGCallback states[2] = {func_ov024_020f4264, func_ov024_020f4378};
            u16                 roll      = RNG_Next(2);
            if (func_ov024_020f1080(&boss->base.base)) {
                roll = RNG_Next(1);
            }
            func_ov024_020f40a0(boss, states[roll]);
        }
    } else {
        boss->unk_21C++;
    }
    if (!(boss->base.base.partner->flags18C & 0x80)) {
        return;
    }
    func_ov024_020f40a0(boss, func_ov024_020f4378);
}

static void func_ov024_020f4264(BtlBoss16_RG* boss) {
    BtlVec2 target;
    s32     stageWidth;
    s32     targetZ;

    if (boss->unk_21C == 0) {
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
        BtlEnmAi_PlaySe(&boss->base.base, SEIDX_SE_B002_MOVE);
    }
    if (BtlEnmMgr_UpdateLeap(&boss->base, 1, boss->base.targetX, boss->base.targetY, boss->base.targetZ, I2F(3)) == 0) {
        boss->base.base.homeX = boss->base.base.actor.position.x;
        boss->base.base.homeY = boss->base.base.actor.position.y;
        boss->base.base.homeZ = boss->base.base.actor.position.z;
        func_ov024_020f40a0(boss, func_ov024_020f40f0);
    } else {
        boss->unk_21C++;
    }
}

static void func_ov024_020f4378(BtlBoss16_RG* boss) {
    BtlVec2 target;

    if (boss->unk_21C == 0) {
        BtlSprite_SetAnimFromTable(&boss->base.base.sprite, 0, 0);
    }
    s32 swapState = BtlEnmMgr_UpdateSwap(&boss->base, 7);
    if ((boss->base.state == 1) && (boss->base.timer == 0)) {
        BtlEnmAi_PlaySe(&boss->base.base, SEIDX_SE_B002_KUUKANN_TENNI_DISAPPEAR);
    }
    if ((boss->base.state == 2) && (boss->base.timer == 0)) {
        BtlEnmAi_FindSubSpotFromHome(&boss->base.base, (s32*)&target);
        boss->base.base.actor.position.x = boss->base.base.homeX = target.x;
        boss->base.base.actor.position.y = boss->base.base.homeY = target.y;
        BtlEnmAi_FacePartner(&boss->base.base);
        BtlEnmAi_PlaySe(&boss->base.base, SEIDX_SE_B002_KUUKANN_TENNI_APPEAR);
    }
    if (swapState == 0) {
        func_ov024_020f40a0(boss, func_ov024_020f40f0);
    } else {
        boss->unk_21C++;
    }
}

static void func_ov024_020f445c(BtlBoss16_RG* boss) {
    if (BtlEnmAi_UpdateFlash(&boss->base.base) == 0) {
        BtlBoss16RGCallback states[3] = {func_ov024_020f44c4, func_ov024_020f4524, func_ov024_020f46cc};
        func_ov024_020f40a0(boss, states[RNG_Next(3)]);
    } else {
        boss->unk_21C++;
    }
}

static void func_ov024_020f44c4(BtlBoss16_RG* boss) {
    if (func_ov024_020f3634(&boss->base, 297, 0x4000, 3, 12) == 0) {
        func_ov024_020f40a0(boss, func_ov024_020f40f0);
    } else {
        boss->unk_21C++;
    }
}

static void func_ov024_020f4524(BtlBoss16_RG* boss) {
    BattleActor* partner = gBattle->partner;

    switch (boss->unk_220) {
        case 0:
            if (boss->unk_21C == 0) {
                boss->targetX = partner->position.x;
                boss->targetY = partner->position.y;
                boss->unk_218 = partner->position.z;
                if (boss->base.base.actor.position.x < partner->position.x) {
                    boss->targetX -= 0x3C000;
                } else {
                    boss->targetX += 0x3C000;
                }
            }
            if (BtlEnmMgr_UpdateLeap(&boss->base, 1, boss->targetX, boss->targetY, boss->unk_218, I2F(5)) == 0) {
                BtlEnmMgr_ResetNoise(&boss->base);
                boss->unk_21C = 0;
                boss->unk_220++;
            } else {
                boss->unk_21C++;
            }
            break;
        case 1:
            if (func_ov024_020f38e4(&boss->base, boss->shotTaskIds, 298) == 0) {
                BtlEnmMgr_ResetNoise(&boss->base);
                boss->unk_21C = 0;
                boss->unk_220++;
            } else {
                boss->unk_21C++;
            }
            break;
        case 2:
            if (BtlEnmMgr_UpdateLeap(&boss->base, 1, boss->base.base.homeX, boss->base.base.homeY, boss->base.base.homeZ,
                                     I2F(5)) == 0)
            {
                func_ov024_020f40a0(boss, func_ov024_020f40f0);
            } else {
                boss->unk_21C++;
            }
            break;
    }
}

static void func_ov024_020f46cc(BtlBoss16_RG* boss) {
    if (func_ov024_020f3b3c(&boss->base, 299, 0x5000, 0x7000, 45, 300) == 0) {
        func_ov024_020f40a0(boss, func_ov024_020f40f0);
    } else {
        boss->unk_21C++;
    }
}

static void func_ov024_020f4730(BtlBoss16_RG* boss) {
    if (boss->unk_21C == 0) {
        BtlSprite_SetAnimFromTable(&boss->base.base.sprite, 23, 1);
        BtlBoss16_EffRecover_CreateTask(&boss->base);
        gBoss16RecoveryTimer = func_ov024_020f3e68(&boss->base);
        if (boss->base.base.spriteIndex < 2) {
            BtlEnmAi_PlaySe(&boss->base.base, SEIDX_YASHIRO_BTL_FB04);
        }
    }
    if (boss->unk_21C == 20) {
        s32 delta2 = BtlHit_GetAttackInfo(300)->power;
        if (delta2 < 0) {
            delta2 = -delta2;
        }
        s16 delta = delta2;
        if (gBtlEnmAura.activeMain) {
            delta = (delta * 3) / 2;
        }
        BtlMgr_AddUnitHp(1, &boss->base.base.actor, delta);
        BtlPop_Num_Spawn(1, delta, &boss->base.base.actor, 1);
        if (func_ov024_020f1080(&boss->base.base)) {
            BtlEnmAura_RequestPass(&boss->base);
        }
    }
    if (SpriteMgr_IsAnimationFinished(&boss->base.base.sprite.sprite)) {
        func_ov024_020f40a0(boss, func_ov024_020f40f0);
    } else {
        boss->unk_21C++;
    }
}

static void func_ov024_020f4854(BtlBoss16_RG* boss) {
    if (BtlEnmAi_UpdateSubDefeat(&boss->base.base) == 0) {
        boss->unk_228 = 0;
    }
}

static void func_ov024_020f4870(BtlBoss16_RG* boss) {
    if (BtlEnmAi_UpdateSpecialWait(&boss->base.base, 0, 0) == 0) {
        func_ov024_020f40a0(boss, func_ov024_020f40f0);
    }
}

static s32 BtlBoss16_RG_Init(TaskPool* pool, Task* task, void* args) {
    u32           i;
    BtlBoss16_RG* boss = task->data;

    MI_CpuSet(boss, 0, sizeof(*boss));
    BtlEnmMgr_InitActor(&boss->base.base, args);
    BtlEnmAi_LoadSubSprite(&boss->base.base);
    BtlEnmAi_FacePartner(&boss->base.base);
    BtlEnmMgr_LinkWithGroup(&boss->base, 55);
    BtlEnmMgr_LinkWithGroup(&boss->base, 57);
    boss->base.base.actor.zGravity = 0;
    if (boss->base.base.partner != NULL) {
        btlEnmAura_Spawn(&boss->base);
    }
    for (i = 0; i < 6; i++) {
        boss->shotTaskIds[i] = -1;
    }
    gBoss16RecoveryTimer = func_ov024_020f3e68(&boss->base);
    boss->unk_228        = 1;
    func_ov024_020f40a0(boss, func_ov024_020f40c8);
    return 1;
}

static s32 BtlBoss16_RG_Update(TaskPool* pool, Task* task, void* args) {
    u32           i;
    BtlBoss16_RG* boss = task->data;

    switch (BtlActor_PopPendingCommand(&boss->base.base.actor)) {
        default:
            break;
        case 1:
            if ((SndMgr_IsSEPlaying(SEIDX_YASHIRO_BTL_DMG01) == 0) && (SndMgr_IsSEPlaying(SEIDX_YASHIRO_BTL_DMG02) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_YASHIRO_BTL_DMG_L02) == 0) && (SndMgr_IsSEPlaying(SEIDX_YASHIRO_B_BTL_DMG01) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_YASHIRO_B_BTL_DMG02) == 0) && (SndMgr_IsSEPlaying(SEIDX_YASHIRO_B_BTL_DMG_L02) == 0))
            {
                if (boss->base.base.spriteIndex < 2) {
                    if (RNG_Next(2)) {
                        BtlEnmAi_PlaySe(&boss->base.base, SEIDX_YASHIRO_BTL_DMG01);
                    } else {
                        BtlEnmAi_PlaySe(&boss->base.base, SEIDX_YASHIRO_BTL_DMG02);
                    }
                } else if (RNG_Next(2)) {
                    BtlEnmAi_PlaySe(&boss->base.base, SEIDX_YASHIRO_B_BTL_DMG01);
                } else {
                    BtlEnmAi_PlaySe(&boss->base.base, SEIDX_YASHIRO_B_BTL_DMG02);
                }
            }
            if ((func_ov024_020f1080(&boss->base.base) == 0) && (boss->unk_224 == func_ov024_020f40f0)) {
                if (RNG_Next(3) == 0) {
                    func_ov024_020f40a0(boss, func_ov024_020f4378);
                }
            }
            break;
        case 2:
            if ((SndMgr_IsSEPlaying(SEIDX_YASHIRO_BTL_DMG01) == 0) && (SndMgr_IsSEPlaying(SEIDX_YASHIRO_BTL_DMG02) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_YASHIRO_BTL_DMG_L02) == 0) && (SndMgr_IsSEPlaying(SEIDX_YASHIRO_B_BTL_DMG01) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_YASHIRO_B_BTL_DMG02) == 0) && (SndMgr_IsSEPlaying(SEIDX_YASHIRO_B_BTL_DMG_L02) == 0))
            {
                if (boss->base.base.spriteIndex < 2) {
                    BtlEnmAi_PlaySe(&boss->base.base, SEIDX_YASHIRO_BTL_DMG_L02);
                } else {
                    BtlEnmAi_PlaySe(&boss->base.base, SEIDX_YASHIRO_B_BTL_DMG_L02);
                }
            }
            if ((func_ov024_020f1080(&boss->base.base) == 0) && (boss->unk_224 == func_ov024_020f40f0)) {
                if (RNG_Next(3) == 0) {
                    func_ov024_020f40a0(boss, func_ov024_020f4378);
                }
            }
            break;
        case 3:
            if ((SndMgr_IsSEPlaying(SEIDX_YASHIRO_BTL_DMG01) == 0) && (SndMgr_IsSEPlaying(SEIDX_YASHIRO_BTL_DMG02) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_YASHIRO_BTL_DMG_L02) == 0) && (SndMgr_IsSEPlaying(SEIDX_YASHIRO_B_BTL_DMG01) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_YASHIRO_B_BTL_DMG02) == 0) && (SndMgr_IsSEPlaying(SEIDX_YASHIRO_B_BTL_DMG_L02) == 0))
            {
                if (boss->base.base.spriteIndex < 2) {
                    BtlEnmAi_PlaySe(&boss->base.base, SEIDX_YASHIRO_BTL_DMG_L02);
                } else {
                    BtlEnmAi_PlaySe(&boss->base.base, SEIDX_YASHIRO_B_BTL_DMG_L02);
                }
            }
            func_ov024_020f40a0(boss, func_ov024_020f4854);
            break;
        case 6:
            func_ov024_020f40a0(boss, func_ov024_020f4870);
            break;
    }
    if (boss->unk_224 != NULL) {
        boss->unk_224(boss);
    }
    if (func_ov024_020f1080(&boss->base.base)) {
#ifdef REGION_USA
        if (func_ov003_020ccca4(boss->base.base.sprite.sprite.bits_0_1, boss->base.unk_1E8) == 1) {
#else
        if (func_ov003_020ccca4(boss->base.base.sprite.sprite.bits_0_1, boss->base.unk_1E8)) {
#endif
            BtlEnmAura_RequestPass(&boss->base);
        }
        for (i = 0; i < 6; i++) {
#ifdef REGION_USA
            if (func_ov003_020ccca4(boss->base.base.sprite.sprite.bits_0_1, boss->shotTaskIds[i]) == 1) {
#else
            if (func_ov003_020ccca4(boss->base.base.sprite.sprite.bits_0_1, boss->shotTaskIds[i])) {
#endif
                BtlEnmAura_RequestPass(&boss->base);
            }
        }
    }
    if (gBoss16RecoveryTimer > 0) {
        gBoss16RecoveryTimer--;
    }
    BtlEnmAi_UpdateSub(&boss->base.base);
    return boss->unk_228;
}

static s32 BtlBoss16_RG_Render(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_RenderNoise(task->data);
    return 1;
}

static s32 BtlBoss16_RG_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_ReleaseNoise(task->data);
    return 1;
}

static s32 BtlBoss16_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlBoss16_RG_Init,
        .update     = BtlBoss16_RG_Update,
        .render     = BtlBoss16_RG_Render,
        .cleanup    = BtlBoss16_RG_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}
