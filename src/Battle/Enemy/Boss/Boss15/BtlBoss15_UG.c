#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlCollision.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss15.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnmAura.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Battle/Tasks/BtlCutIn.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "Engine/Sound/SndMgr.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "FixedPoint.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

struct BtlBoss15_UG;

typedef void (*BtlBoss15UGCallback)(struct BtlBoss15_UG*);

typedef struct BtlBoss15_UG {
    /* 0x000 */ BattleNoiseActor    base;
    /* 0x1F8 */ BattleSpriteDesc    secondShotLoadParams;
    /* 0x208 */ s32                 shotTaskIds[6];
    /* 0x220 */ s16                 unk_220;
    /* 0x222 */ s16                 unk_222;
    /* 0x224 */ s16                 unk_224;
    /* 0x226 */ u8                  unk_226[2];
    /* 0x228 */ BtlBoss15UGCallback unk_228;
    /* 0x22C */ s32                 unk_22C;
    /* 0x230 */ u8                  unk_230[12];
    /* 0x23C */ s32                 unk_23C;
    /* 0x240 */ s32                 unk_240;
    /* 0x244 */ u8                  unk_244[4];
    /* 0x248 */ s32                 unk_248;
} BtlBoss15_UG; // Size: 0x24C

static void func_ov024_020f29a0(BtlBoss15_UG* boss);
static void func_ov024_020f2b08(BtlBoss15_UG* boss);
static void func_ov024_020f2b70(BtlBoss15_UG* boss);
static void func_ov024_020f2eec(BtlBoss15_UG* boss);
static void func_ov024_020f2f74(BtlBoss15_UG* boss);
static void func_ov024_020f2fd4(BtlBoss15_UG* boss);
static void func_ov024_020f3034(BtlBoss15_UG* boss);
static void func_ov024_020f309c(BtlBoss15_UG* boss);
static s32  BtlBoss15_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlBoss15_UG = {"Tsk_BtlBoss15_UG", BtlBoss15_UG_RunTask, sizeof(BtlBoss15_UG)};

static void func_ov024_020f288c(BtlBoss15_UG* boss) {
    if (boss->unk_248 == 0) {
        // Three quarters of the second gauge's maximum has to be banked before the cut-in starts.
        if ((gBattle->bossDamageByPartner + gBattle->bossDamageByPlayer) >= (gBattle->bossMaxHp * 3) / 4) {
            boss->unk_248 = 1;
            if (boss->base.base.spriteIndex < 2) {
                BtlEnmAi_PlaySe(&boss->base.base, SEIDX_KARIYA_BTL_PNC01);
            }
        }
    }
}

static void func_ov024_020f28f4(BtlBoss15_UG* boss, void (*callback)(BtlBoss15_UG*)) {
    BtlEnmMgr_ResetNoise(&boss->base);
    boss->unk_228 = callback;
    boss->unk_224 = 0;
    boss->unk_220 = 0;
}

static void func_ov024_020f291c(BtlBoss15_UG* boss) {
    if (BtlEnmAi_UpdateEntrance(&boss->base.base) == 0) {
        func_ov024_020f28f4(boss, func_ov024_020f29a0);
        if (boss->base.base.spriteIndex < 2) {
            if (func_ov024_020f1080(&boss->base.base)) {
                if (RNG_Next(2)) {
                    BtlEnmAi_PlaySe(&boss->base.base, SEIDX_KARIYA_BTL_OTHER03);
                } else {
                    BtlEnmAi_PlaySe(&boss->base.base, SEIDX_YASHIRO_BTL_OTHER03);
                }
            } else {
                BtlEnmAi_PlaySe(&boss->base.base, SEIDX_KARIYA_BTL_OTHER03);
            }
        }
    }
}

static void func_ov024_020f29a0(BtlBoss15_UG* boss) {
    u16 step;

    if (boss->unk_220 == 0) {
        BtlSprite_SetAnimFromTable(&boss->base.base.sprite, 0, 0);
        boss->unk_222 = BtlEnmAura_GetAttack(&boss->base);
    }
    if (boss->unk_220 > boss->unk_222) {
        if (func_ov003_020c2bbc(&boss->base)) {
            BtlBoss15UGCallback states[3] = {func_ov024_020f2b08, func_ov024_020f2b70, func_ov024_020f2eec};
            step                          = RNG_Next(3);
            if (func_ov024_020f1080(&boss->base.base)) {
                step = RNG_Next(2);
            }
            if (RNG_Next(((boss->base.base.actor.currentHp * 50) / boss->base.base.actor.maxHp) + 50) < 30) {
                step = 1;
            }
            func_ov024_020f28f4(boss, states[step]);
        } else if (BtlEnmAi_ClaimMainAttackSlot(boss)) {
            BtlBoss15UGCallback steps[4] = {func_ov024_020f2f74, func_ov024_020f2fd4, func_ov024_020f3034,
                                            func_ov024_020f309c};
            step                         = RNG_Next(4);
            if (boss->base.base.spriteIndex == 1) {
                step = RNG_Next(3);
            }
            func_ov024_020f28f4(boss, steps[step]);
        }
    } else {
        boss->unk_220++;
    }
    if (!(boss->base.base.partner->flags18C & 0x80)) {
        return;
    }
    func_ov024_020f28f4(boss, func_ov024_020f2eec);
}

static void func_ov024_020f2b08(BtlBoss15_UG* boss) {
    if (boss->unk_220 == 0) {
        BtlEnmAi_PlaySe(&boss->base.base, SEIDX_SE_B001_MOVE);
    }
    if (BtlEnmMgr_UpdateDash(&boss->base, 1, 0x5000, 0x800) == 0) {
        func_ov024_020f28f4(boss, func_ov024_020f29a0);
    } else {
        boss->unk_220++;
    }
}

static void func_ov024_020f2b70(BtlBoss15_UG* boss) {
    const s32    evadeTime = 22;
    BattleActor* mainActor = gBattle->player;
    BattleStage* camera    = &gBattle->stages[0];

    switch (boss->unk_224) {
        case 0:
            if (boss->unk_220 == 0) {
                BtlEnmAi_FacePlayer(&boss->base.base);
                if (boss->base.base.actor.position.x < I2F(80)) {
                    boss->unk_23C = boss->base.base.actor.position.x + I2F(RNG_Next(65) + 160);
                } else if (boss->base.base.actor.position.x > (camera->width - I2F(80))) {
                    boss->unk_23C = boss->base.base.actor.position.x - I2F(RNG_Next(65) + 160);
                } else if (boss->base.base.actor.position.x < mainActor->position.x) {
                    boss->unk_23C = boss->base.base.actor.position.x - I2F(RNG_Next(65) + 160);
                } else {
                    boss->unk_23C = boss->base.base.actor.position.x + I2F(RNG_Next(65) + 160);
                }
                s32 dy        = I2F(RNG_Next(129) - 64);
                boss->unk_240 = boss->base.base.actor.position.y + dy;
                BtlStage_ClampToFloor(&boss->unk_23C, &boss->unk_240, I2F(boss->base.base.actor.radius),
                                      I2F(boss->base.base.actor.radius / 2));
                boss->base.base.homeX = boss->base.base.actor.position.x;
                boss->base.base.homeY = boss->base.base.actor.position.y;
                boss->base.base.homeZ = boss->base.base.actor.position.z;
                if (((boss->base.base.actor.isFlipped == 0) && (boss->unk_23C < boss->base.base.homeX)) ||
                    (boss->base.base.actor.isFlipped && (boss->unk_23C > boss->base.base.homeX)))
                {
                    BtlSprite_SetAnimFromTable(&boss->base.base.sprite, 1, 1);
                } else {
                    BtlSprite_SetAnimFromTable(&boss->base.base.sprite, 4, 1);
                }
                BtlEnmAi_PlaySe(&boss->base.base, SEIDX_SE_B001_MOVE);
            }
            if (SpriteMgr_IsAnimationFinished(&boss->base.base.sprite.sprite)) {
                boss->unk_220 = 0;
                boss->unk_224++;
            } else {
                boss->unk_220++;
            }
            break;
        case 1:
            if (boss->unk_220 == 0) {
                BtlCollision_SetDisabled(&boss->base.base.collider, 1);
                if (((boss->base.base.actor.isFlipped == 0) && (boss->unk_23C < boss->base.base.homeX)) ||
                    (boss->base.base.actor.isFlipped && (boss->unk_23C > boss->base.base.homeX)))
                {
                    BtlSprite_SetAnimFromTable(&boss->base.base.sprite, 2, 0);
                } else {
                    BtlSprite_SetAnimFromTable(&boss->base.base.sprite, 5, 0);
                }
                boss->unk_222 = evadeTime;
            }
            BtlEnmAi_EaseTowards(&boss->base, boss->unk_23C, boss->unk_240);
            if (boss->unk_220 <= boss->unk_222) {
                boss->unk_220++;
            } else {
                BtlCollision_SetDisabled(&boss->base.base.collider, 0);
                boss->unk_220 = 0;
                boss->unk_224++;
            }
            break;
        case 2:
            if (boss->unk_220 == 0) {
                if (((boss->base.base.actor.isFlipped == 0) && (boss->unk_23C < boss->base.base.homeX)) ||
                    (boss->base.base.actor.isFlipped && (boss->unk_23C > boss->base.base.homeX)))
                {
                    BtlSprite_SetAnimFromTable(&boss->base.base.sprite, 3, 1);
                } else {
                    BtlSprite_SetAnimFromTable(&boss->base.base.sprite, 6, 1);
                }
            }
            if (SpriteMgr_IsAnimationFinished(&boss->base.base.sprite.sprite)) {
                BtlEnmAi_FacePlayer(&boss->base.base);
                if (EasyTask_ValidateTaskId(&gBattle->mainPool, &boss->base.unk_1E8)) {
                    func_ov024_020f28f4(boss, func_ov024_020f2b70);
                } else {
                    func_ov024_020f28f4(boss, func_ov024_020f29a0);
                }
            } else {
                boss->unk_220++;
            }
            break;
    }
}

static void func_ov024_020f2eec(BtlBoss15_UG* boss) {
    s32 swapState = BtlEnmMgr_UpdateSwap(&boss->base, 7);

    if ((boss->base.state == 1) && (boss->base.timer == 0)) {
        BtlEnmAi_PlaySe(&boss->base.base, SEIDX_SE_B001_KUUKANN_TENNI_DISAPPEAR);
    }
    if ((boss->base.state == 2) && (boss->base.timer == 0)) {
        BtlEnmAi_PlaySe(&boss->base.base, SEIDX_SE_B001_KUUKANN_TENNI_APPEAR);
    }
    if (swapState == 0) {
        func_ov024_020f28f4(boss, func_ov024_020f29a0);
    } else {
        boss->unk_220++;
    }
}

static void func_ov024_020f2f74(BtlBoss15_UG* boss) {
    if (func_ov024_020f1168(&boss->base, 283, 0x4800, 6, 20) == 0) {
        func_ov024_020f28f4(boss, func_ov024_020f29a0);
    } else {
        boss->unk_220++;
    }
}

static void func_ov024_020f2fd4(BtlBoss15_UG* boss) {
    if (func_ov024_020f15ec(&boss->base, 284, 0x666, 300, 60) == 0) {
        func_ov024_020f28f4(boss, func_ov024_020f2b70);
    } else {
        boss->unk_220++;
    }
}

static void func_ov024_020f3034(BtlBoss15_UG* boss) {
    if (func_ov024_020f17f8(&boss->base, boss->shotTaskIds, 285, 0x4000, 546, 546) == 0) {
        func_ov024_020f28f4(boss, func_ov024_020f29a0);
    } else {
        boss->unk_220++;
    }
}

static void func_ov024_020f309c(BtlBoss15_UG* boss) {
    if (func_ov024_020f1bac(&boss->base, &boss->secondShotLoadParams, 286, 287, 0x3000) == 0) {
        func_ov024_020f28f4(boss, func_ov024_020f29a0);
    } else {
        boss->unk_220++;
    }
}

static void func_ov024_020f30fc(BtlBoss15_UG* boss) {
    if (boss->unk_220 == 0) {
        boss->base.base.actor.flags |= 2;
    }
    if (boss->unk_220 <= 0) {
        boss->unk_220++;
    } else {
        boss->base.base.actor.flags &= ~2;
        func_ov024_020f28f4(boss, func_ov024_020f2b08);
    }
}

static void func_ov024_020f314c(BtlBoss15_UG* boss) {
    if (BtlEnmAi_UpdateLaunchLong(&boss->base.base, 9) == 0) {
        func_ov024_020f28f4(boss, func_ov024_020f2b08);
    }
}

static void func_ov024_020f3178(BtlBoss15_UG* boss) {
    if (BtlEnmAi_UpdateMainDefeat(&boss->base.base) == 0) {
        boss->unk_22C = 0;
    }
}

static void func_ov024_020f3194(BtlBoss15_UG* boss) {
    BattleEnemyActor* partner   = boss->base.base.partner;
    s32               isWaiting = BtlEnmAi_UpdateSpecialWait(&boss->base.base, 0, 0);

    if (BtlEnmMgr_IsPausedForSpecial(boss) && (BtlActSp00_Character == 3)) {
        boss->base.base.flags18C |= 1;
        partner->flags18C |= 1;
    } else {
        boss->base.base.flags18C &= ~1;
        partner->flags18C &= ~1;
    }
    if (isWaiting == 0) {
        func_ov024_020f28f4(boss, func_ov024_020f29a0);
    }
}

static s32 BtlBoss15_UG_Init(TaskPool* pool, Task* task, void* args) {
    u32           i;
    BtlBoss15_UG* boss = task->data;

    MI_CpuSet(boss, 0, sizeof(*boss));
    BtlEnmMgr_InitActor(&boss->base.base, args);
    BtlEnmAi_LoadMainSprite(&boss->base.base);
    BtlEnmAi_FacePlayer(&boss->base.base);
    BtlEnmMgr_LinkWithGroup(&boss->base, 56);
    BtlEnmMgr_LinkWithGroup(&boss->base, 58);
    func_ov003_020c2b5c(&boss->base);
    if (boss->base.base.partner != NULL) {
        btlEnmAura_Spawn(&boss->base);
    }
    for (i = 0; i < 6; i++) {
        boss->shotTaskIds[i] = -1;
    }
    boss->unk_22C = 1;
    func_ov024_020f28f4(boss, func_ov024_020f291c);
    return 1;
}

static s32 BtlBoss15_UG_Update(TaskPool* pool, Task* task, void* args) {
    u32           i;
    BtlBoss15_UG* boss = task->data;

    switch (BtlActor_PopPendingCommand(&boss->base.base.actor)) {
        default:
            break;
        case 1:
            BtlCollision_SetDisabled(&boss->base.base.collider, 0);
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
            func_ov024_020f28f4(boss, func_ov024_020f30fc);
            break;
        case 2:
            BtlCollision_SetDisabled(&boss->base.base.collider, 0);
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
            func_ov024_020f28f4(boss, func_ov024_020f314c);
            break;
        case 3:
            BtlCollision_SetDisabled(&boss->base.base.collider, 1);
            func_ov024_020f28f4(boss, func_ov024_020f3178);
            break;
        case 6:
            BtlCollision_SetDisabled(&boss->base.base.collider, 0);
            func_ov024_020f28f4(boss, func_ov024_020f3194);
            break;
    }
    if (boss->unk_228 != NULL) {
        boss->unk_228(boss);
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
    func_ov024_020f288c(boss);
    BtlEnmAi_UpdateMain(&boss->base.base);
    return boss->unk_22C;
}

static s32 BtlBoss15_UG_Render(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_Render(task->data);
    return 1;
}

static s32 BtlBoss15_UG_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_ReleaseMain(task->data);
    return 1;
}

static s32 BtlBoss15_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlBoss15_UG_Init,
        .update     = BtlBoss15_UG_Update,
        .render     = BtlBoss15_UG_Render,
        .cleanup    = BtlBoss15_UG_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}
