#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss01.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"
#include "SpriteMgr.h"
#include <nitro/fx.h>

typedef struct {
    /* 0x00 */ Vec               unk_00;
    /* 0x0C */ BattleAttackArgs* unk_0C;
    /* 0x10 */ s32               unk_10;
    /* 0x14 */ s16               unk_14;
} BtlEff_Bomb_Args;

typedef struct {
    /* 0x00 */ BattleSprite     sprite;
    /* 0x60 */ Vec              unk_60;
    /* 0x6C */ BattleAttackArgs unk_6C;
    /* 0x74 */ s32              unk_74;
    /* 0x78 */ s32              unk_78;
    /* 0x7C */ s16              unk_7C;
    /* 0x7E */ s16              unk_7E;
    /* 0x80 */ s16              unk_80;
} BtlEff_Bomb; // Size: 0x84

s32 BtlEff_Bomb_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const BattleSpriteAnim data_ov016_021290a4 = {4, 6, 5, 0};
static const TaskHandle       Task_BtlEff_Bomb    = {"Task_BtlEff_Bomb", BtlEff_Bomb_RunTask, sizeof(BtlEff_Bomb)};

s32 BtlEff_Bomb_Init(TaskPool* pool, Task* task, void* args) {
    BtlEff_Bomb_Args* bombArgs = (BtlEff_Bomb_Args*)args;
    BtlEff_Bomb*      eff      = task->data;

    MI_CpuSet(eff, 0, sizeof(BtlEff_Bomb));

    eff->unk_60 = bombArgs->unk_00;
    eff->unk_74 = bombArgs->unk_10;
    eff->unk_7C = bombArgs->unk_14;
    eff->unk_6C = *bombArgs->unk_0C;

    BtlSprite_LoadFromTable(BtlEnmMgr_GetAttackScreen(eff->unk_74), &eff->sprite, &data_ov016_0212909c, &data_ov016_021290a4,
                            0, 7, 0);
    BtlEnmMgr_StopAnim((BattleSprite*)eff);
    return 1;
}

s32 BtlEff_Bomb_Update(TaskPool* pool, Task* task, void* args) {
    BtlEff_Bomb* eff    = task->data;
    s32          var_r5 = 1;

    switch (eff->unk_80) {
        case 0:
            if (eff->unk_7E < eff->unk_7C) {
                eff->unk_7E++;
            } else {
                eff->unk_7E = 0;
                eff->unk_80++;
            }
            break;

        case 1:
            if (eff->unk_7E == 0) {
                BtlSprite_SetAnimFromTable(&eff->sprite, 0, 1);
                BtlSe_PlayAtMainX(501, eff->unk_60.x);
            }
            if (eff->unk_78 == 0) {
                eff->unk_78 =
                    BtlEnmAi_AttackAtWithArgs(eff->unk_74, &eff->unk_6C, eff->unk_60.x, eff->unk_60.y, eff->unk_60.z);
            }
            if (SpriteMgr_IsAnimationFinished(&eff->sprite.sprite) != 0) {
                var_r5 = 0;
            } else {
                eff->unk_7E++;
            }
    }

    BtlSprite_Update(&eff->sprite);
    return var_r5;
}

s32 BtlEff_Bomb_Render(TaskPool* pool, Task* task, void* args) {
    s16          spA;
    s16          sp8;
    BtlEff_Bomb* temp_r4 = task->data;

    BtlStage_WorldToScreen(BtlEnmMgr_GetSpriteStageIndex((BattleSprite*)temp_r4), &spA, &sp8, temp_r4->unk_60.x,
                           temp_r4->unk_60.y, temp_r4->unk_60.z);
    BtlSprite_SetPosition((BattleSprite*)temp_r4, spA, sp8);
    if (BtlEnmMgr_IsSubScreen((BattleSprite*)temp_r4) != 0) {
        BtlSprite_SetSortKey((BattleSprite*)temp_r4, 0x7FDFFFFF);
    } else {
        BtlSprite_SetSortKey((BattleSprite*)temp_r4, 0x7FFFDFFF - temp_r4->unk_60.y);
    }
    BtlSprite_Render((BattleSprite*)temp_r4);
    return 1;
}

s32 BtlEff_Bomb_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release(task->data);
    return 1;
}

s32 BtlEff_Bomb_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages data_ov016_021290b8 = {
        .initialize = BtlEff_Bomb_Init,
        .update     = BtlEff_Bomb_Update,
        .render     = BtlEff_Bomb_Render,
        .cleanup    = BtlEff_Bomb_Destroy,
    };
    return data_ov016_021290b8.iter[stage](pool, task, args);
}

void BtlEff_Bomb_CreateTaskDefault(s32 arg0, void* arg1, s32 arg2, s32 arg3, s32 arg4) {
    BtlEff_Bomb_CreateTask(arg0, arg1, arg2, arg3, arg4, 0);
}

void BtlEff_Bomb_CreateTask(s32 arg0, void* arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    BtlEff_Bomb_Args args;
    args.unk_00.x = arg2;
    args.unk_00.y = arg3;
    args.unk_00.z = arg4;
    args.unk_0C   = arg1;
    args.unk_10   = arg0;
    args.unk_14   = arg5;

    s32 val = BtlEnmMgr_GetAttackScreen(arg0);
    EasyTask_CreateTask(BtlEnmMgr_GetPool(val), &Task_BtlEff_Bomb, NULL, 0, NULL, &args);
}
