#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss01.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Engine/Core/OamMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/Math/Random.h"
#include "FixedPoint.h"
#include <nitro/fx.h>
#include <nitro/mi/cpumem.h>

typedef struct Boss01_RG {
    /* 0x000 */ BattleEnemyActor base;
    /* 0x1C0 */ s16              unk_1C0;
    /* 0x1C2 */ char             unk_1C2[0x1C8 - 0x1C2];
    /* 0x1C8 */ s16              unk_1C8;
    /* 0x1CA */ char             unk_1CA[0x1CC - 0x1CA];
    /* 0x1CC */ void (*unk_1CC)(struct Boss01_RG*);
    /* 0x1D0 */ s32 unk_1D0;
    /* 0x1D4 */ s32 unk_1D4;
    /* 0x1D8 */ s32 unk_1D8;
    /* 0x1DC */ s32 unk_1DC;
} Boss01_RG; // Size: 0x1E0

static s32 Boss01_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static s32 data_ov016_021292c0[8];

const TaskHandle Tsk_Boss01_RG = {"Tsk_Boss01_RG", Boss01_RG_RunTask, sizeof(Boss01_RG)};

static void Boss01_MoveState_FlyAcross(Boss01_RG* rg);

// Nonmatching: One branch points to wrong address
static s32 Boss01_RG_IsInBounds(Boss01_RG* rg) {
    BOOL var_r3 = TRUE;
    BOOL var_ip = (rg->base.actor.isFlipped == 0) && (rg->base.actor.position.x < -0x80000);

    if (var_ip == FALSE) {
        var_ip = FALSE;
        if ((rg->base.actor.isFlipped != 0) && (rg->base.actor.position.x > (gBattle->stages[1].width + 0x80000))) {
            var_ip = TRUE;
        }
    }

    if (var_ip == FALSE) {
        var_r3 = FALSE;
    }

    return var_r3;
}

static void func_ov016_02125bb8(Boss01_RG* rg) {
    rg->unk_1D4 = (rg->base.actor.isFlipped != 0) ? 0x4000 : -0x4000;
}

static void Boss01_RG_SetState(Boss01_RG* rg, void (*callback)(Boss01_RG*)) {
    ((void (*)())BtlEnmAi_ResetState)();
    rg->unk_1CC = callback;
    rg->unk_1C8 = 0;
    rg->unk_1C0 = 0;
}

static void Boss01_MoveState_WaitToFly(Boss01_RG* rg) {
    if (*data_ov016_021292c0 == 5) {
        Boss01_RG_SetState(rg, Boss01_MoveState_FlyAcross);
    }
}

static void func_ov016_02125c20(Boss01_RG* rg, s32 arg1) {
    if ((rg->unk_1D8 != 0 && arg1 != 0) || (rg->unk_1D8 == 0 && arg1 == 0)) {
        return;
    }
    rg->unk_1D8 = arg1;

    Boss01_RG* var_r4 = BtlList_GetHead(&gBattle->enemiesSub);
    while (var_r4 != NULL) {
        switch (var_r4->base.group) {
            case 7:
                if (arg1 != 0) {
                    var_r4->base.actor.flags |= ACTOR_FLAG_INTANGIBLE | ACTOR_FLAG_NO_TARGET_MARKER;
                } else {
                    var_r4->base.actor.flags &= ~ACTOR_FLAG_INTANGIBLE;
                    var_r4->base.actor.flags &= ~ACTOR_FLAG_NO_TARGET_MARKER;
                }
                break;

            case 34:
                if (arg1 == 0) {
                    var_r4->base.actor.flags |= ACTOR_FLAG_INTANGIBLE | ACTOR_FLAG_NO_TARGET_MARKER;
                } else {
                    var_r4->base.actor.flags &= ~ACTOR_FLAG_INTANGIBLE;
                    var_r4->base.actor.flags &= ~ACTOR_FLAG_NO_TARGET_MARKER;
                }
                break;

            default:
                if (arg1 != 0) {
                    gBattle->lockOnTarget = EasyTask_GetTaskData(&gBattle->subPool, rg->unk_1DC);
                    var_r4->base.actor.flags &= ~ACTOR_FLAG_INTANGIBLE;
                    var_r4->base.actor.flags &= ~ACTOR_FLAG_NO_TARGET_MARKER;
                } else {
                    var_r4->base.actor.flags |= ACTOR_FLAG_INTANGIBLE | ACTOR_FLAG_NO_TARGET_MARKER;
                }
                break;
        }
        var_r4 = BtlList_GetNext((BattleListNode*)&var_r4->base.node.prev);
    }
}

// Nonmatching
static void Boss01_MoveState_FlyAcross(Boss01_RG* rg) {
    BattleActor* temp_r4;
    Boss01*      temp_r5;
    Boss01*      temp_r6;

    temp_r4 = gBattle->partner;
    temp_r6 = (Boss01*)rg->base.partner;
    temp_r5 = temp_r6->unk_188;

    if (rg->unk_1C0 == 0) {
        if (temp_r6->unk_28 < 0) {
            rg->base.actor.position.x = -0x80000;
            rg->unk_1D4               = 0x4000;
        } else {
            rg->base.actor.position.x = (gBattle->stages[1].width + 0x80000);
            rg->unk_1D4               = -0x4000;
        }

        rg->base.actor.position.y = temp_r4->position.y;
        rg->base.actor.position.z = -0x40000;
        BtlEnmAi_FaceSubCentre(&rg->base);
        BtlEnmAi_AddToSubList(&rg->base);
        if (temp_r5 != NULL) {
            rg->unk_1DC  = BtlObs_RG_CreateTask(temp_r5->unk_002, &gBattle->partner->baseArgs);
            s32 var_r0_2 = FX32_CONVERT(temp_r5->unk_76);
            if (var_r0_2 > 0x80000) {
                f32 var_r0_3              = I2F_RND(temp_r5->unk_76);
                rg->base.actor.position.z = ((-(s32)var_r0_3) - 0x40000);
            }

            s32 temp_r2 = temp_r5->unk_76 * (temp_r5->unk_74 << 0xD);
            s32 temp_r1 = (s32)(temp_r2 + ((u32)(temp_r2 >> 5) >> 0x1A)) >> 6;
            s32 var_r1  = (s32)(temp_r1 + ((u32)(temp_r1 >> 4) >> 0x1B)) >> 5;
            if (var_r1 > 0x2000) {
                var_r1 = 0x2000;
            }
            if (rg->base.actor.isFlipped == 0) {
                rg->unk_1D4 += var_r1;
            } else {
                rg->unk_1D4 -= var_r1;
            }
        }
    }
    rg->base.actor.position.x += rg->unk_1D4;
    s32 var_r0_4 = temp_r4->position.x - rg->base.actor.position.x;
    if (var_r0_4 < 0) {
        var_r0_4 = -var_r0_4;
    }
    if (var_r0_4 < 0x80000) {
        func_ov016_02125c20(rg, 1);
    } else {
        func_ov016_02125c20(rg, 0);
    }
    if (EasyTask_ValidateTaskId(&gBattle->subPool, &rg->unk_1DC) != 0) {
        Boss01* temp_r0_2 = EasyTask_GetTaskData(&gBattle->subPool, rg->unk_1DC);
        if (!(temp_r0_2->unk_54 & 2)) {
            temp_r0_2->unk_28 = rg->base.actor.position.x;
            temp_r0_2->unk_2C = rg->base.actor.position.y;

            s32 var_r0_5      = FX32_CONVERT(temp_r0_2->unk_72);
            temp_r0_2->unk_30 = rg->base.actor.position.z + var_r0_5;
        } else {
            func_ov016_02125bb8(rg);
        }
    } else {
        func_ov016_02125bb8(rg);
    }

    s32 var_r0_6 = rg->base.actor.position.x;
    s32 var_r1_2 = rg->unk_1D4;
    var_r0_6     = temp_r4->position.x - var_r0_6;
    if (var_r0_6 < 0) {
        var_r0_6 = -var_r0_6;
    }
    if (var_r1_2 < 0) {
        var_r1_2 = -var_r1_2;
    }
    if (var_r0_6 < var_r1_2) {
        ((s32(*)())BtlEnmAi_AttackCharacter)(232, rg);
    }
    Boss01_Eff_CreateTask((Boss01*)rg);
    if (Boss01_RG_IsInBounds(rg) != 0) {
        BtlEnmAi_RemoveFromSubList(&rg->base);
        if (EasyTask_ValidateTaskId(&gBattle->subPool, &rg->unk_1DC) != 0) {
            Boss01* temp_r0_5 = EasyTask_GetTaskData(&gBattle->subPool, rg->unk_1DC);
            if (temp_r0_5->unk_54 & 2) {
                temp_r6->unk_188 = NULL;
            } else {
                temp_r0_5->unk_18C |= 0x1000;
                BtlEnmAi_DefeatSub((BattleEnemyActor*)temp_r0_5);
            }
        } else {
            temp_r6->unk_188 = NULL;
        }

        if (rg->base.actor.position.x < 0) {
            temp_r6->unk_28 = -0x80000;
        } else {
            temp_r6->unk_28 = (gBattle->stages[0].width + 0x80000);
        }

        *data_ov016_021292c0 = 2;
        Boss01_RG_SetState(rg, Boss01_MoveState_WaitToFly);
        return;
    }
    rg->unk_1C0++;
}

static void func_ov016_021260b4(Boss01_RG* bossRG) {
    if (((s32(*)())BtlEnmAi_UpdateSubDeath)() == 0) {
        bossRG->unk_1D0 = 0;
    }
}

static s32 Boss01_RG_Init(TaskPool* pool, Task* task, void* args) {
    BattleSpriteAnimation anim;
    Boss01_RG*            bossRG = task->data;

    MI_CpuSet(bossRG, 0, sizeof(Boss01_RG));
    BtlEnmMgr_InitActor(&bossRG->base, args);
    func_ov016_021256c0(&anim, 1, 0);
    BtlSprite_Load(&bossRG->base.sprite, &anim);
    BtlEnmAi_FaceSubCentre(&bossRG->base);
    bossRG->base.actor.flags |= ACTOR_FLAG_UNCLAMPED_X;
    bossRG->base.actor.zGravity   = 0;
    bossRG->base.actor.position.x = -0x80000;
    bossRG->base.actor.position.y = 0;
    bossRG->base.actor.position.z = -0x40000;
    bossRG->unk_1DC               = -1;
    bossRG->unk_1D0               = 1;
    Boss01_RG_SetState(bossRG, Boss01_MoveState_WaitToFly);
    return 1;
}

static s32 Boss01_RG_Update(TaskPool* pool, Task* task, void* args) {
    Boss01_RG* bossRG = task->data;

    if (BtlEnmMgr_IsPausedForSpecial(bossRG) != 0) {
        return 1;
    }

    s32 temp_r0 = BtlActor_PopPendingCommand(&bossRG->base.actor);
    if ((temp_r0 != 1) && (temp_r0 == 3)) {
        Boss01_RG_SetState(bossRG, func_ov016_021260b4);
    }
    if (bossRG->unk_1CC != NULL) {
        bossRG->unk_1CC(bossRG);
    }
    BtlActor_UpdateEffects(1, &bossRG->base.actor);
    BtlSprite_Update(&bossRG->base.sprite);
    return bossRG->unk_1D0;
}

static s32 Boss01_RG_Render(TaskPool* pool, Task* task, void* args) {
    s16        spA, sp8;
    Boss01_RG* bossRG = task->data;

    if (!(bossRG->base.flags18C & 1)) {
        BtlStage_WorldToScreen(1, &spA, &sp8, bossRG->base.actor.position.x, bossRG->base.actor.position.y,
                               bossRG->base.actor.position.z);
        BtlSprite_SetPosition(&bossRG->base.sprite, spA, sp8);
        BtlSprite_SetSortKey(&bossRG->base.sprite, 0x7FF3FFFF);
        BtlSprite_Render(&bossRG->base.sprite);
        bossRG->base.actor.screenX = spA;
        bossRG->base.actor.screenY = sp8 + 80;
    }
    return 1;
}

static s32 Boss01_RG_Destroy(TaskPool* pool, Task* task, void* args) {
    Boss01_RG* bossRG = task->data;

    BtlSprite_Release(&bossRG->base.sprite);
    BtlEnmAi_RemoveFromSubList(&bossRG->base);
    return 1;
}

static s32 Boss01_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages data_ov016_02128fc8 = {
        .initialize = Boss01_RG_Init,
        .update     = Boss01_RG_Update,
        .render     = Boss01_RG_Render,
        .cleanup    = Boss01_RG_Destroy,
    };
    return data_ov016_02128fc8.iter[stage](pool, task, args);
}
