#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss01.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BossExp1.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"

typedef struct {
    /* 0x00 */ BattleSprite sprite;
    /* 0x60 */ s32          unk_60;
    /* 0x64 */ s32          unk_64;
    /* 0x68 */ s32          unk_68;
    /* 0x6C */ u8           pad_6C[0x4];
} Boss01s_LandRG; // Size: 0x70

s32 Boss01s_LandRG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const BattleSpriteAnim data_ov016_02129054 = {1, 3, 2, 1};

extern const BinIdentifier data_ov016_02128f98;
static const TaskHandle    Tsk_Boss01s_LandRG = {"Tsk_Boss01s_LandRG", Boss01s_LandRG_RunTask, 0x70};

s32 Boss01s_LandRG_Init(TaskPool* pool, Task* task, void* args) {
    Boss01s_LandRG* rg = task->data;

    MI_CpuSet(rg, 0, sizeof(Boss01s_LandRG));
    BtlSprite_LoadFromTable(1, &rg->sprite, &data_ov016_02128f98, &data_ov016_02129054, 0, 4, 0x3E);
    rg->unk_60 = gBattle->stages[1].width / 2;
    rg->unk_64 = 0;
    rg->unk_68 = -0x4B000;
    return 1;
}

s32 Boss01s_LandRG_Update(TaskPool* pool, Task* task, void* args) {
    Boss01s_LandRG* rg = task->data;

    if (BossExp1_IsRunning() != 0) {
        return 0;
    }
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 1;
    }
    BtlSprite_Update(&rg->sprite);
    return 1;
}

s32 Boss01s_LandRG_Render(TaskPool* pool, Task* task, void* args) {
    Boss01s_LandRG* rg = task->data;
    s16             spA, sp8;

    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 1;
    }
    BtlStage_WorldToScreen(BtlEnmMgr_GetSpriteStageIndex((BattleSprite*)rg), &spA, &sp8, rg->unk_60, rg->unk_64, rg->unk_68);
    BtlSprite_SetPosition(&rg->sprite, spA, sp8);
    BtlSprite_SetSortKey(&rg->sprite, 0x7FFFFFFF);
    BtlSprite_Render(&rg->sprite);
    return 1;
}

s32 Boss01s_LandRG_Destroy(TaskPool* pool, Task* task, void* args) {
    Boss01s_LandRG* rg = task->data;

    BtlSprite_Release(&rg->sprite);
    return 1;
}

s32 Boss01s_LandRG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages data_ov016_02129068 = {
        .initialize = Boss01s_LandRG_Init,
        .update     = Boss01s_LandRG_Update,
        .render     = Boss01s_LandRG_Render,
        .cleanup    = Boss01s_LandRG_Destroy,
    };
    return data_ov016_02129068.iter[stage](pool, task, args);
}

void Boss01s_LandRG_CreateTask(void) {
    EasyTask_CreateTask(&gBattle->mainPool, &Tsk_Boss01s_LandRG, 0, 0, 0, NULL);
}
