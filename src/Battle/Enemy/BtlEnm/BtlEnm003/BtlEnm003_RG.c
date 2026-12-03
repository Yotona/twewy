#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/BtlEnm/BtlEnm003.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlEnm003_RG {
    /* 0x000 */ BattleEnemyActor base;
    /* 0x1C0 */ s16              frameCount;    // Number of frames this actor has been in its current state
    /* 0x1C2 */ char             unk_1C2[0x1C4 - 0x1C2];
    /* 0x1C4 */ u16              lifetime;      // Total number of frames this actor has been alive for
    /* 0x1C6 */ s16              stateDuration; // Frames until next state transition
    /* 0x1C8 */ s16              statePhase;    // Sub-state used within the current state
    /* 0x1CA */ char             unk_1CA[0x1CC - 0x1CA];
    /* 0x1CC */ void (*unk_1CC)(struct BtlEnm003_RG*);
    /* 0x1D0 */ BOOL isAlive;
    /* 0x1D4 */ s16  unk_1D4;
} BtlEnm003_RG; // Size: 0x1D8

static void func_ov009_02120d18(BtlEnm003_RG* rg);
static void func_ov009_02120d64(BtlEnm003_RG* rg);
static void func_ov009_02120c70(BtlEnm003_RG* rg);
static void func_ov009_02120dd0(BtlEnm003_RG* rg);
static void func_ov009_02120f64(BtlEnm003_RG* rg);
static void func_ov009_021210f8(BtlEnm003_RG* rg);
static void func_ov009_021212a8(BtlEnm003_RG* rg);
static s32  BtlEnm003_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static void (*data_ov009_021255d8[3])(BtlEnm003_RG*) = {
    func_ov009_02120dd0,
    func_ov009_02120f64,
    func_ov009_021210f8,
};

const TaskHandle Tsk_BtlEnm003_RG = {"Tsk_BtlEnm003_RG", BtlEnm003_RG_RunTask, 0x1D8};

static const s32 data_ov009_021247b4[2] = {1966125, 25};
static const s32 data_ov009_021247cc[5] = {2621500, 3932160, 40, 1966125, 25};

static s16 func_ov009_02120b94(BtlEnm003_RG* rg) {
    s32 var_r0 = ((s16(*)())BtlEnmAi_RollIdleTime)();

    if (rg->lifetime > 600) {
        var_r0 *= 3;
        var_r0 /= 4;
    } else if (rg->lifetime > 1800) {
        var_r0 /= 2;
    }
    return var_r0;
}

static void BtlEnm003_RG_SetState(BtlEnm003_RG* rg, void (*callback)(BtlEnm003_RG*)) {
    ((void (*)())BtlEnmAi_ResetState)();
    rg->unk_1CC    = callback;
    rg->statePhase = 0;
    rg->frameCount = 0;
    rg->base.flags18C &= ~0x80;
}

static void func_ov009_02120c18(BtlEnm003_RG* rg) {
    if (rg->base.partner != NULL && rg->base.partner->flags18C & 0x80) {
        BtlEnm003_RG_SetState(rg, func_ov009_021210f8);
    }
}

static void func_ov009_02120c48(BtlEnm003_RG* rg) {
    if (((s32(*)())BtlEnmAi_UpdateEntrance)() == 0) {
        BtlEnm003_RG_SetState(rg, func_ov009_02120c70);
    }
}

static void func_ov009_02120c70(BtlEnm003_RG* rg) {
    if (rg->frameCount == 0) {
        BtlSprite_SetAnimFromTable(&rg->base.sprite, 0, 0);
        rg->stateDuration = func_ov009_02120b94(rg);
    }
    if (rg->frameCount > rg->stateDuration) {
        if (BtlEnmAi_RollAttack(&rg->base) != 0) {
            if (BtlEnmAi_ClaimSubAttackSlot(rg) != 0) {
                BtlEnm003_RG_SetState(rg, func_ov009_02120d64);
            }
        } else {
            BtlEnm003_RG_SetState(rg, func_ov009_02120d18);
        }
    } else {
        rg->frameCount++;
    }
    func_ov009_02120c18(rg);
}

static void func_ov009_02120d18(BtlEnm003_RG* rg) {
    if (((s32(*)())BtlEnmAi_UpdateWarp)() == 0) {
        if (rg->base.flags18C & 0x20) {
            BtlEnm003_RG_SetState(rg, func_ov009_021212a8);
        } else {
            BtlEnm003_RG_SetState(rg, func_ov009_02120c70);
        }
    }
}

static void func_ov009_02120d64(BtlEnm003_RG* rg) {
    u16 temp_r2 = RNG_Next(100);
    s32 var_r0  = (rg->base.spriteIndex * 6) + (s32)&data_ov009_021247cc;

    if (rg->base.spriteIndex == 1) {
        if (rg->base.actor.currentHp < (rg->base.actor.maxHp / 2)) {
            var_r0 = (s32)&data_ov009_021247b4;
        }
    }
    BtlEnm003_RG_SetState(rg, data_ov009_021255d8[BtlEnmMgr_PickWeighted(var_r0, 3, temp_r2)]);
}

static void func_ov009_02120dd0(BtlEnm003_RG* rg) {
    switch (rg->statePhase) {
        case 0: {
            if (BtlEnmAi_UpdateFlash(&rg->base) == 0) {
                rg->frameCount = 0;
                rg->statePhase++;
            }
        } break;

        case 1: {
            if (rg->frameCount == 0) {
                BtlSe_PlayAtSubX(SEIDX_SE_BEAR_VOC_ATTACK, rg->base.actor.position.x);
            }
            BtlSprite_SetAnimFromTable(&rg->base.sprite, 7, 1);
            if (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite) != 0) {
                rg->frameCount = 0;
                rg->statePhase++;
            } else {
                rg->frameCount++;
            }
        } break;

        case 2: {
            if (rg->frameCount == 0) {
                BtlSprite_SetAnimFromTable(&rg->base.sprite, 8U, 1);
                func_ov009_02120b5c(rg, 0);
                if (BtlEnmAi_AttackAt(68, &rg->base, rg->base.actor.position.x, rg->base.actor.position.y,
                                      rg->base.actor.position.z) == 1)
                {
                    BtlSe_PlayAtSubX(SEIDX_SE_BEAR_ATTACKHIT, rg->base.actor.position.x);
                }
                BtlSe_PlayAtSubX(SEIDX_SE_BEAR_ATTACK, rg->base.actor.position.x);
            }
            if (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite) != 0) {
                rg->base.actor.position.x = rg->base.homeX;
                rg->base.actor.position.y = rg->base.homeY;
                BtlEnmAi_ReleaseSubAttackSlot(&rg->base);
                BtlEnm003_RG_SetState(rg, func_ov009_02120c70);
            } else {
                rg->frameCount++;
            }
        } break;
    }
}

static void func_ov009_02120f64(BtlEnm003_RG* rg) {
    switch (rg->statePhase) {
        case 0: {
            if (BtlEnmAi_UpdateFlash(&rg->base) == 0) {
                rg->frameCount = 0;
                rg->statePhase++;
            }
        } break;

        case 1: {
            if (rg->frameCount == 0) {
                BtlSe_PlayAtSubX(SEIDX_SE_BEAR_VOC_ATTACK, rg->base.actor.position.x);
            }
            BtlSprite_SetAnimFromTable(&rg->base.sprite, 9, 1);
            if (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite) != 0) {
                rg->frameCount = 0;
                rg->statePhase++;
            } else {
                rg->frameCount++;
            }
        } break;

        case 2: {
            if (rg->frameCount == 0) {
                BtlSprite_SetAnimFromTable(&rg->base.sprite, 10, 1);
                func_ov009_02120b5c(rg, 1);
                if (BtlEnmAi_AttackAt(69, &rg->base, rg->base.actor.position.x, rg->base.actor.position.y,
                                      rg->base.actor.position.z) == 1)
                {
                    BtlSe_PlayAtSubX(SEIDX_SE_BEAR_ATTACKHIT, rg->base.actor.position.x);
                }
                BtlSe_PlayAtSubX(SEIDX_SE_BEAR_ATTACK, rg->base.actor.position.x);
            }
            if (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite) != 0) {
                rg->base.actor.position.x = rg->base.homeX;
                rg->base.actor.position.y = rg->base.homeY;
                BtlEnmAi_ReleaseSubAttackSlot(&rg->base);
                BtlEnm003_RG_SetState(rg, func_ov009_02120c70);
            } else {
                rg->frameCount++;
            }
        } break;
    }
}

static void func_ov009_021210f8(BtlEnm003_RG* rg) {
    BtlEnm003_RG* temp_r2 = (BtlEnm003_RG*)rg->base.partner;

    switch (rg->statePhase) {
        case 0: {
            if (rg->frameCount == 0) {
                rg->base.flags18C |= 0x80;
            }
            if (temp_r2 == NULL || temp_r2->base.flags18C & 0x80) {
                rg->frameCount = 0;
                rg->statePhase++;
            } else {
                rg->frameCount++;
            }
        } break;

        case 1: {
            if (rg->frameCount == 0) {
                BtlSprite_SetAnimFromTable(&rg->base.sprite, 12, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite) != 0) {
                rg->frameCount = 0;
                rg->statePhase++;
            } else {
                rg->frameCount++;
            }
        } break;

        case 2: {
            if (rg->frameCount == 0) {
                BtlSprite_SetAnimFromTable(&rg->base.sprite, 13, 1);
                rg->base.flags18C &= ~0x80;
                if (rg->unk_1D4 <= 0) {
                    rg->base.actor.baseArgs.powerPercent *= 2;
                }
                rg->unk_1D4 = ((RNG_Next(6) + 15) * 60);
                BtlSe_PlayAtSubX(SEIDX_SE_BEAR_VOC_SHOUT, rg->base.actor.position.x);
            }
            if (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite) != 0) {
                BtlEnm003_RG_SetState(rg, func_ov009_02120c70);
            } else {
                rg->frameCount++;
            }
        } break;
    }
}

static void func_ov009_0212127c(BtlEnm003_RG* rg) {
    if (BtlEnmAi_UpdateSubStagger(&rg->base, 2) == 0) {
        BtlEnm003_RG_SetState(rg, func_ov009_02120c70);
    }
}

static void func_ov009_021212a8(BtlEnm003_RG* rg) {
    if (((s32(*)())BtlEnmAi_UpdateSubDefeat)() == 0) {
        rg->isAlive = FALSE;
    }
}

static void func_ov009_021212c4(BtlEnm003_RG* rg) {
    if (BtlEnmAi_UpdateSpecialWait(&rg->base, 0, 5) == 0) {
        BtlEnm003_RG_SetState(rg, func_ov009_02120c70);
    }
}

static s32 BtlEnm003_RG_Init(TaskPool* pool, Task* task, void* args) {
    BtlEnm003_RG* rg = task->data;

    MI_CpuSet(rg, 0, sizeof(BtlEnm003_RG));
    BtlEnmMgr_InitActor(&rg->base, args);
    BtlEnmAi_LoadSubSprite(&rg->base);
    BtlEnmAi_FacePartner(&rg->base);
    rg->base.actor.flags |= ACTOR_FLAG_NO_FLINCH;
    rg->isAlive = TRUE;
    BtlEnm003_RG_SetState(rg, func_ov009_02120c48);
    return 1;
}

static s32 BtlEnm003_RG_Update(TaskPool* pool, Task* task, void* args) {
    BtlEnm003_RG* rg = task->data;

    switch (BtlActor_PopPendingCommand(&rg->base.actor)) {
        case ACTOR_CMD_HIT:
        case ACTOR_CMD_KNOCKDOWN:
            BtlEnm003_RG_SetState(rg, func_ov009_0212127c);
            break;

        case ACTOR_CMD_DEFEAT:
            if (rg->base.flags18C & 0x10) {
                rg->base.flags18C |= 0x20;
            } else {
                BtlEnm003_RG_SetState(rg, func_ov009_021212a8);
            }
            break;

        case ACTOR_CMD_FEAT:
            BtlEnm003_RG_SetState(rg, func_ov009_021212c4);
            break;
    }
    if (rg->unk_1CC != NULL) {
        rg->unk_1CC(rg);
    }
    BtlEnmAi_UpdateSub(&rg->base);
    if (rg->unk_1D4 > 0) {
        rg->unk_1D4--;
        if (rg->unk_1D4 == 0) {
            rg->base.actor.baseArgs.powerPercent /= 2;
        }
    }
    rg->lifetime++;
    return rg->isAlive;
}

static s32 BtlEnm003_RG_Render(TaskPool* pool, Task* task, void* args) {
    BtlEnm003_RG* rg = task->data;

    BtlEnmAi_RenderNoise(rg);
    return 1;
}

static s32 BtlEnm003_RG_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlEnm003_RG* rg = task->data;

    BtlEnmAi_ReleaseNoise(rg);
    return 1;
}

static s32 BtlEnm003_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages stages = {
        .initialize = BtlEnm003_RG_Init,
        .update     = BtlEnm003_RG_Update,
        .render     = BtlEnm003_RG_Render,
        .cleanup    = BtlEnm003_RG_Destroy,
    };
    return stages.iter[stage](pool, task, args);
}
