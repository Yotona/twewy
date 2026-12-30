#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss00.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include <nitro/mi/cpumem.h>

typedef struct TaskBoss00_Glide {
    /* 0x00 */ BattleSprite      sprite;
    /* 0x60 */ BattleEnemyActor* owner;
    /* 0x64 */ BattleAttackArgs  attackArgs;
    /* 0x6C */ u8                unk_6C[4];
    /* 0x70 */ s32               unk_70;
    /* 0x74 */ s32               unk_74;
    /* 0x78 */ s32               unk_78;
    /* 0x7C */ s32               unk_7C;
    /* 0x80 */ u8                unk_80[12];
    /* 0x8C */ s32               unk_8C;
    /* 0x90 */ s32               unk_90;
} TaskBoss00_Glide; // Size: 0x94

static s32 TaskBoss00_Glide_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const BattleSpriteAnim data_ov018_020ff1a4[1] = {
    {1, 3, 2, 0},
};

static const TaskHandle Tsk_TaskBoss00_Glide = {"TaskBoss00_Glide", TaskBoss00_Glide_RunTask, sizeof(TaskBoss00_Glide)};

static s32 TaskBoss00_Glide_Init(TaskPool* pool, Task* task, void* args) {
    TaskBoss00_Glide* boss = task->data;

    MI_CpuSet(boss, 0, sizeof(*boss));
    boss->owner      = *(BattleEnemyActor**)args;
    boss->attackArgs = (*(BattleEnemyActor**)args)->actor.baseArgs;
    BtlEnmMgr_LoadSprite(0, &boss->sprite, &Boss00Lrg_Idens[2], data_ov018_020ff1a4, 0, 4, 0, 2, 2, 4);
    BtlSprite_SetFlip(&boss->sprite, boss->owner->sprite.flags & 1);
    return 1;
}

static s32 TaskBoss00_Glide_Update(TaskPool* pool, Task* task, void* args) {
    TaskBoss00_Glide* boss = task->data;

    if (BtlEnmMgr_IsSpecialActive()) {
        return 1;
    }
    if (boss->unk_8C == 0) {
        boss->unk_90 = 40;
    }
    boss->unk_74 = boss->owner->actor.position.x;
    boss->unk_78 = boss->owner->actor.position.y;
    boss->unk_7C = boss->owner->actor.position.z;
    if (boss->unk_70 == 0) {
        boss->unk_70 = BtlEnmAi_AttackAtWithArgs(224, &boss->attackArgs, boss->unk_74, boss->unk_78, boss->unk_7C - 0x10000);
        if (boss->unk_70 == 1) {
            BtlSe_PlayAtMainX(SEIDX_SE_LBAT_HIT, boss->unk_74);
        }
    }
    BtlSprite_Update(&boss->sprite);
    if ((boss->unk_8C > boss->unk_90) || ((data_ov018_020ff646 & 0x13) == 3)) {
        return 0;
    }
    boss->unk_8C++;
    return 1;
}

static s32 TaskBoss00_Glide_Render(TaskPool* pool, Task* task, void* args) {
    TaskBoss00_Glide* boss = task->data;

    if (BtlEnmMgr_IsSpecialActive()) {
        return 1;
    }
    s32 screenX = BtlStage_ToScreenX(0, boss->unk_74);
    s32 screenY = BtlStage_ToScreenY(0, boss->unk_78, boss->unk_7C);
    s32 sortKey = 0x7FFFFFFF - boss->unk_78;
    BtlSprite_SetPosition(&boss->sprite, screenX, screenY);
    BtlSprite_SetSortKey(&boss->sprite, sortKey);
    BtlSprite_Render(&boss->sprite);
    return 1;
}

static s32 TaskBoss00_Glide_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release(task->data);
    return 1;
}

static s32 TaskBoss00_Glide_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = TaskBoss00_Glide_Init,
        .update     = TaskBoss00_Glide_Update,
        .render     = TaskBoss00_Glide_Render,
        .cleanup    = TaskBoss00_Glide_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}

void TaskBoss00_Glide_CreateTask(Boss00Lrg* boss) {
    BattleEnemyActor* params = &boss->base;

    EasyTask_CreateTask(BtlEnmMgr_GetActorPool(&boss->base), &Tsk_TaskBoss00_Glide, NULL, 0, NULL, &params);
}
