#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss00.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "FixedPoint.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct Boss00DarkEye {
    /* 0x00 */ BattleSprite      sprite;
    /* 0x60 */ BattleEnemyActor* owner;
    /* 0x64 */ BattleAttackArgs  attackArgs;
    /* 0x6C */ Boss00AttackSpawn spawn;
    /* 0x7C */ u16               unk_7C;
    /* 0x7E */ u8                unk_7E[6];
    /* 0x84 */ s32               unk_84;
    /* 0x88 */ s32               unk_88;
    /* 0x8C */ s32               unk_8C;
    /* 0x90 */ s32               unk_90;
    /* 0x94 */ s32               unk_94;
} Boss00DarkEye; // Size: 0x98

typedef struct Boss00Darkness {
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
} Boss00Darkness; // Size: 0x98

static s32                    TaskBoss00_Darkness_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);
static s32                    TaskBoss00_DarkEye_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);
static const BattleSpriteAnim data_ov018_020ff148[2];

static s32 TaskBoss00_Darkness_Init(TaskPool* pool, Task* task, void* args) {
    Boss00AttackArgs* taskArgs = args;
    u16               a, b;
    Boss00Darkness*   boss = task->data;

    MI_CpuSet(boss, 0, sizeof(*boss));
    boss->owner      = (BattleEnemyActor*)taskArgs->owner;
    boss->attackArgs = (taskArgs->owner)->baseArgs;
    boss->spawn      = *taskArgs->spawn;
    boss->unk_84     = boss->spawn.position.x;
    boss->unk_88     = boss->spawn.position.y;
    boss->unk_8C     = boss->spawn.position.z;
    boss->unk_90     = 0x2000;
    BtlEnmMgr_LoadSprite(0, &boss->sprite, &Boss00Lrg_Idens[2], data_ov018_020ff148, 0, 4, 0, 1, 2, 1);
    BtlSprite_SetFlip(&boss->sprite, boss->spawn.direction);
    return 1;
}

static s32 TaskBoss00_DarkEye_Init(TaskPool* pool, Task* task, void* args) {
    Boss00AttackArgs* taskArgs = args;
    u16               a, b;
    Boss00DarkEye*    boss = task->data;

    MI_CpuSet(boss, 0, sizeof(*boss));
    boss->owner      = (BattleEnemyActor*)taskArgs->owner;
    boss->attackArgs = (taskArgs->owner)->baseArgs;
    boss->spawn      = *taskArgs->spawn;
    boss->unk_84     = boss->spawn.position.x;
    boss->unk_88     = boss->spawn.position.y;
    boss->unk_8C     = boss->spawn.position.z;
    boss->unk_90     = 0x3000;
    BtlEnmMgr_LoadSprite(0, &boss->sprite, &Boss00Lrg_Idens[2], data_ov018_020ff148, 1, (boss->owner->spriteIndex + 4), 0, 1,
                         2, 2);
    BtlSprite_SetFlip(&boss->sprite, boss->spawn.direction);
    return 1;
}

static s32 TaskBoss00_Darkness_Update(TaskPool* pool, Task* task, void* args) {
    Boss00Darkness* boss = task->data;

    if (BtlEnmMgr_IsSpecialActive()) {
        return 1;
    }
    if (boss->unk_94 == 0) {
        BtlSe_PlayAtMainX(SEIDX_SE_LBAT_FLAP_LARGE_HIT, boss->unk_84);
        BtlSprite_SetAnimFromTable(&boss->sprite, 0, 1);
    }
    if (boss->unk_80 == 0) {
        if (boss->unk_94 >= 4) {
            if (boss->unk_94 < 12) {
                s32 hit      = BtlEnmAi_AttackAtWithArgs(222, &boss->attackArgs,
                                                         boss->unk_84 + (s32)I2F_RND((boss->sprite.flags & 1) ? 104 : -104),
                                                         boss->unk_88, boss->unk_8C + 0x14000);
                boss->unk_80 = hit;
                if (hit == 1) {
                    BtlSe_PlayAtMainX(SEIDX_SE_LBAT_HIT, boss->unk_84);
                }
            } else if (boss->unk_94 < 20) {
                s32 hit2     = BtlEnmAi_AttackAtWithArgs(222, &boss->attackArgs,
                                                         boss->unk_84 + (s32)I2F_RND((boss->sprite.flags & 1) ? 136 : -136),
                                                         boss->unk_88, boss->unk_8C + 0x14000);
                boss->unk_80 = hit2;
                if (hit2 == 1) {
                    BtlSe_PlayAtMainX(SEIDX_SE_LBAT_HIT, boss->unk_84);
                }
            } else if (boss->unk_94 < 28) {
                s32 hit3     = BtlEnmAi_AttackAtWithArgs(222, &boss->attackArgs,
                                                         boss->unk_84 + (s32)I2F_RND((boss->sprite.flags & 1) ? 168 : -168),
                                                         boss->unk_88, boss->unk_8C + 0x14000);
                boss->unk_80 = hit3;
                if (hit3 == 1) {
                    BtlSe_PlayAtMainX(SEIDX_SE_LBAT_HIT, boss->unk_84);
                }
            }
        }
    }
    if ((boss->unk_94 == 4) || (boss->unk_94 == 12) || (boss->unk_94 == 20) || (boss->unk_94 == 28)) {
        BtlSe_PlayAtMainX(SEIDX_SE_LBAT_STRECHFX, boss->unk_84);
    }
    BtlSprite_Update(&boss->sprite);
    if (boss->unk_94 >= 40) {
        return 0;
    }
    boss->unk_94++;
    return 1;
}

static s32 TaskBoss00_DarkEye_Update(TaskPool* pool, Task* task, void* args) {
    Boss00DarkEye* boss = task->data;

    if (BtlEnmMgr_IsSpecialActive()) {
        return 1;
    }
    if (boss->unk_94 == 0) {
        BtlSprite_SetAnimFromTable(&boss->sprite, 1, 1);
    }
    if (data_ov018_020ff646 & 0x13) {
        boss->unk_7C |= 1;
    } else {
        boss->unk_7C &= ~1;
    }
    BtlSprite_Update(&boss->sprite);
    if (SpriteMgr_IsAnimationFinished(&boss->sprite.sprite)) {
        return 0;
    }
    boss->unk_94++;
    return 1;
}

static const BattleSpriteAnim data_ov018_020ff148[2] = {
    {1, 3, 2, 0},
    {1, 3, 2, 0},
};

static s32 TaskBoss00_Darkness_Render(TaskPool* pool, Task* task, void* args) {
    s32            isBackmost;
    s32            sortKey;
    Boss00DarkEye* boss = task->data;

    if (BtlEnmMgr_IsSpecialActive()) {
        return 1;
    }
    if (!(boss->unk_7C & 1)) {
        s32 screenX = BtlStage_ToScreenX(0, boss->unk_84);
        s32 screenY = BtlStage_ToScreenY(0, boss->unk_88, boss->unk_8C);
        if (boss->unk_90 == 0x80000001) {
            isBackmost = 1;
        } else {
            isBackmost = 0;
        }
        if ((0x7FFFFFFF - isBackmost)) {
            sortKey = 0;
        } else {
            sortKey = boss->unk_88 + boss->unk_90;
        }
        BtlSprite_SetPosition(&boss->sprite, screenX, screenY);
        BtlSprite_SetSortKey(&boss->sprite, sortKey);
        BtlSprite_Render(&boss->sprite);
    }
    return 1;
}

static s32 TaskBoss00_Darkness_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release(task->data);
    return 1;
}

static s32 TaskBoss00_Darkness_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = TaskBoss00_Darkness_Init,
        .update     = TaskBoss00_Darkness_Update,
        .render     = TaskBoss00_Darkness_Render,
        .cleanup    = TaskBoss00_Darkness_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}

static s32 TaskBoss00_DarkEye_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = TaskBoss00_DarkEye_Init,
        .update     = TaskBoss00_DarkEye_Update,
        .render     = TaskBoss00_Darkness_Render,
        .cleanup    = TaskBoss00_Darkness_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}

static const TaskHandle Tsk_TaskBoss00_Darkness;

void TaskBoss00_Darkness_CreateTask(Boss00Lrg* boss, Boss00AttackSpawn* spawn) {
    Boss00AttackArgs args;

    args.owner = &boss->base.actor;
    args.spawn = spawn;
    EasyTask_CreateTask(BtlEnmMgr_GetActorPool(&boss->base), &Tsk_TaskBoss00_Darkness, NULL, 0, NULL, &args);
}

static const TaskHandle Tsk_TaskBoss00_DarkEye;

void TaskBoss00_DarkEye_CreateTask(Boss00Lrg* boss, Boss00AttackSpawn* spawn) {
    Boss00AttackArgs args;

    args.owner = &boss->base.actor;
    args.spawn = spawn;
    EasyTask_CreateTask(BtlEnmMgr_GetActorPool(&boss->base), &Tsk_TaskBoss00_DarkEye, NULL, 0, NULL, &args);
}

static const TaskHandle Tsk_TaskBoss00_Darkness = {"TaskBoss00_Darkness", TaskBoss00_Darkness_RunTask, sizeof(Boss00Darkness)};

static const TaskHandle Tsk_TaskBoss00_DarkEye = {"TaskBoss00_DarkEye", TaskBoss00_DarkEye_RunTask, sizeof(Boss00DarkEye)};
