#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss01.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BossExp1.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"

/// MARK: Boss01s_LandUG

typedef struct {
    /* 0x00 */ BattleSprite sprite;
    /* 0x60 */ s32          unk_60;
    /* 0x64 */ s32          unk_64;
    /* 0x68 */ s32          unk_68;
    /* 0x6C */ char         unk_6C[0x78 - 0x6C];
} Boss01s_LandUG; // Size: 0x78

s32 Boss01s_LandUG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle       Tsk_Boss01s_LandUG = {"Tsk_Boss01s_LandUG", Boss01s_LandUG_RunTask, 0x78};
static const BattleSpriteAnim LandUG_Anim        = {1, 3, 2, 2};

extern const BinIdentifier data_ov016_02128f98;

s32 Boss01s_LandUG_Init(TaskPool* pool, Task* task, void* args) {
    Boss01s_LandUG* landUG = task->data;

    MI_CpuSet(landUG, 0, sizeof(Boss01s_LandUG));
    BtlSprite_LoadFromTable(0, &landUG->sprite, &data_ov016_02128f98, &LandUG_Anim, 0, 4, 0xC);
    landUG->unk_60 = gBattle->stages[0].width / 2;
    landUG->unk_64 = -0x1E000;
    landUG->unk_68 = 0;
    return 1;
}

s32 Boss01s_LandUG_Update(TaskPool* pool, Task* task, void* args) {
    Boss01s_LandUG* landUG = task->data;

    if (BossExp1_IsRunning() != 0) {
        return 0;
    }
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 1;
    }
    BtlSprite_Update(&landUG->sprite);
    return 1;
}

s32 Boss01s_LandUG_Render(TaskPool* pool, Task* task, void* args) {
    s16             spA, sp8;
    Boss01s_LandUG* landUG = task->data;

    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 1;
    }
    BtlStage_WorldToScreen(BtlEnmMgr_GetSpriteStageIndex((BattleSprite*)landUG), &spA, &sp8, landUG->unk_60, landUG->unk_64,
                           landUG->unk_68);
    BtlSprite_SetPosition(&landUG->sprite, spA, sp8);
    BtlSprite_SetSortKey(&landUG->sprite, 0x7FFFFFFF);
    BtlSprite_Render(&landUG->sprite);
    return 1;
}

s32 Boss01s_LandUG_Destroy(TaskPool* pool, Task* task, void* args) {
    Boss01s_LandUG* landUG = task->data;
    BtlSprite_Release(&landUG->sprite);
    return 1;
}

s32 Boss01s_LandUG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages data_ov016_0212908c = {
        .initialize = Boss01s_LandUG_Init,
        .update     = Boss01s_LandUG_Update,
        .render     = Boss01s_LandUG_Render,
        .cleanup    = Boss01s_LandUG_Destroy,
    };
    return data_ov016_0212908c.iter[stage](pool, task, args);
}

void Boss01s_LandUG_CreateTask(void) {
    EasyTask_CreateTask(&gBattle->mainPool, &Tsk_Boss01s_LandUG, NULL, 0, NULL, NULL);
}
