#include "Battle/BattleRegion.h"
#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss00.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "Engine/Resources/TexVram.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "FixedPoint.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct TaskBoss00_Sonic {
    /* 0x00 */ BattleSprite      sprite;
    /* 0x60 */ BattleEnemyActor* owner;
    /* 0x64 */ BattleAttackArgs  attackArgs;
    /* 0x6C */ Boss00AttackSpawn spawn;
    /* 0x7C */ u8                unk_7C[4];
    /* 0x80 */ s32               unk_80;
    /* 0x84 */ s32               unk_84;
    /* 0x88 */ s32               unk_88;
    /* 0x8C */ s32               unk_8C;
    /* 0x90 */ s32               unk_90;
    /* 0x94 */ s32               unk_94;
    /* 0x98 */ s32               unk_98;
    /* 0x9C */ s32               unk_9C;
    /* 0xA0 */ s32               unk_A0;
} TaskBoss00_Sonic; // Size: 0xA4

static s32 TaskBoss00_Sonic_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_TaskBoss00_Sonic = {"TaskBoss00_Sonic", TaskBoss00_Sonic_RunTask, sizeof(TaskBoss00_Sonic)};

static const BattleSpriteAnim data_ov018_020ff174[6] = {
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 2},
    {1, 3, 2, 3},
    {1, 3, 2, 4},
    {1, 3, 2, 5},
};

static s32 TaskBoss00_Sonic_Init(TaskPool* pool, Task* task, void* args) {
    Boss00AttackArgs* taskArgs = args;
    TaskBoss00_Sonic* boss     = task->data;

    MI_CpuSet(boss, 0, sizeof(*boss));
    boss->owner      = (BattleEnemyActor*)taskArgs->owner;
    boss->attackArgs = (taskArgs->owner)->baseArgs;
    boss->spawn      = *taskArgs->spawn;
    boss->unk_84     = boss->spawn.position.x;
    boss->unk_88     = boss->spawn.position.y;
    boss->unk_8C     = boss->spawn.position.z;
    BtlEnmMgr_LoadSprite(0, &boss->sprite, &Boss00Lrg_Idens[2], data_ov018_020ff174, 0, 4, 80, 1, 2, 3);
    BtlSprite_SetFlip(&boss->sprite, boss->spawn.direction);
    return 1;
}

static s32 TaskBoss00_Sonic_Update(TaskPool* pool, Task* task, void* args) {
    TaskBoss00_Sonic* boss      = task->data;
    BattleActor*      mainActor = gBattle->player;

    if (BtlEnmMgr_IsSpecialActive()) {
        return 0;
    }
    if (boss->unk_9C == 0) {
        BtlSe_PlayAtMainX(SEIDX_SE_LBAT_BEAM, boss->unk_84);
        switch (boss->spawn.unk_0E) {
            case 0:
                if (boss->spawn.direction) {
                    boss->unk_84 += 0xC000;
                    boss->unk_90 = (gBattle->stages[0].width / 5) + (s32)I2F_RND(RNG_Next(F2I(gBattle->stages[0].width / 5)));
                } else {
                    boss->unk_84 -= 0xC000;
                    f32 roll = I2F_RND(RNG_Next(F2I(gBattle->stages[0].width / 5)));
                    {
                        s32 off      = (gBattle->stages[0].width / 5) * 3;
                        boss->unk_90 = off + (s32)roll;
                    }
                }
                boss->unk_8C -= 0x20000;
                break;
            case 1:
                if (boss->spawn.direction) {
                    boss->unk_84 += 0x10000;
                    boss->unk_90 =
                        (s32)I2F_RND(RNG_Next(F2I(gBattle->stages[0].width / 5))) + ((gBattle->stages[0].width / 5) * 2);
                } else {
                    boss->unk_84 -= 0x10000;
                    boss->unk_90 =
                        (s32)I2F_RND(RNG_Next(F2I(gBattle->stages[0].width / 5))) + ((gBattle->stages[0].width / 5) * 2);
                }
                boss->unk_8C -= 0x24000;
                break;
            case 2:
                if (boss->spawn.direction) {
                    boss->unk_84 += 0x14000;
                    boss->unk_90 =
                        (s32)I2F_RND(RNG_Next(F2I(gBattle->stages[0].width / 5))) + ((gBattle->stages[0].width / 5) * 4);
                } else {
                    boss->unk_84 -= 0x14000;
                    boss->unk_90 = I2F_RND(RNG_Next(F2I(gBattle->stages[0].width / 5)));
                }
                boss->unk_8C -= 0x28000;
                break;
        }
        boss->unk_94  = mainActor->position.y;
        boss->unk_98  = -0x28000;
        s32 distanceY = boss->unk_94 - boss->unk_88;
        if (distanceY < 0) {
            distanceY = -distanceY;
        }
        s32 distanceX = boss->unk_90 - boss->unk_84;
        if (distanceX < 0) {
            distanceX = -distanceX;
        }
        s32 distanceZ = boss->unk_98 - boss->unk_8C;
        if (distanceZ < 0) {
            distanceZ = -distanceZ;
        }
        boss->unk_A0 = (s16)(F2I(distanceZ + (distanceX + distanceY)) / 24 * 24);
        if (boss->spawn.unk_0E) {
            if (boss->unk_94 < (gBattle->stages[0].height / 2)) {
                BtlSprite_SetAnimFromTable(&boss->sprite, 4, 1);
            } else {
                BtlSprite_SetAnimFromTable(&boss->sprite, 2, 1);
            }
        } else {
            BtlSprite_SetAnimFromTable(&boss->sprite, 0, 1);
        }
    }
    if (SpriteMgr_IsAnimationFinished(&boss->sprite.sprite)) {
        if (boss->spawn.unk_0E) {
            if (boss->unk_94 < (gBattle->stages[0].height / 2)) {
                BtlSprite_SetAnimFromTable(&boss->sprite, 5, 0);
            } else {
                BtlSprite_SetAnimFromTable(&boss->sprite, 3, 0);
            }
        } else {
            BtlSprite_SetAnimFromTable(&boss->sprite, 1, 0);
        }
    }
    func_02026590(&boss->unk_84, boss->unk_90, (u16)(boss->unk_A0 - boss->unk_9C));
    func_02026590(&boss->unk_88, boss->unk_94, (u16)(boss->unk_A0 - boss->unk_9C));
    func_02026590(&boss->unk_8C, boss->unk_98, (u16)(boss->unk_A0 - boss->unk_9C));
    if (boss->unk_80 == 0) {
        boss->unk_80 = BtlEnmAi_AttackAtWithArgs(
            223, &boss->attackArgs,
            boss->unk_84 + ((boss->spawn.direction == 0) ? ((0 - boss->spawn.unk_0E) << 3) : (boss->spawn.unk_0E << 3)),
            boss->unk_88, boss->unk_8C + 0x28000);
        if (boss->unk_80 == 1) {
            BtlSe_PlayAtMainX(SEIDX_SE_LBAT_HIT, boss->unk_84);
        }
    }
    BtlSprite_Update(&boss->sprite);
    if (boss->unk_9C > boss->unk_A0) {
        return 0;
    }
    boss->unk_9C++;
    return 1;
}

static s32 TaskBoss00_Sonic_Render(TaskPool* pool, Task* task, void* args) {
    TaskBoss00_Sonic* boss    = task->data;
    s32               screenX = BtlStage_ToScreenX(0, boss->unk_84);
    s32               screenY = BtlStage_ToScreenY(0, boss->unk_88, boss->unk_8C);
    s32               sortKey = 0x7FFFFFFF - boss->unk_88;

    BtlSprite_SetPosition(&boss->sprite, screenX, screenY);
    BtlSprite_SetSortKey(&boss->sprite, sortKey);
    BtlSprite_Render(&boss->sprite);
    return 1;
}

static s32 TaskBoss00_Sonic_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release(task->data);
    return 1;
}

static s32 TaskBoss00_Sonic_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = TaskBoss00_Sonic_Init,
        .update     = TaskBoss00_Sonic_Update,
        .render     = TaskBoss00_Sonic_Render,
        .cleanup    = TaskBoss00_Sonic_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}

void TaskBoss00_Sonic_CreateTask(Boss00Lrg* boss, Boss00AttackSpawn* spawn) {
    Boss00AttackArgs args;

    args.owner = &boss->base.actor;
    args.spawn = spawn;
    EasyTask_CreateTask(BtlEnmMgr_GetActorPool(&boss->base), &Tsk_TaskBoss00_Sonic, NULL, 0, NULL, &args);
}
