#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss01.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlEff_Fall {
    /* 0x00 */ char             unk_00[0x20];
    /* 0x20 */ s32              unk_20;
    /* 0x24 */ char             unk_24[0x28 - 0x24];
    /* 0x28 */ s32              unk_28;
    /* 0x2C */ s32              unk_2C;
    /* 0x30 */ s32              unk_30;
    /* 0x34 */ char             unk_34[0x60 - 0x34];
    /* 0x60 */ void*            unk_60;
    /* 0x64 */ BattleActor*     unk_64;
    /* 0x68 */ s32              unk_68;
    /* 0x6C */ BattleAttackArgs unk_6C;
    /* 0x74 */ u32              unk_74;
} BtlEff_Fall; // Size: 0x78;

/* Spawn metadata for effects/obstacles (dimensions and timing). */
typedef struct {
    /* 0x00 */ u16              unk0;
    /* 0x02 */ u16              unk2;
    /* 0x04 */ BattleAttackArgs unk_4;
    /* 0x06 */ u16              unk6;
    /* 0x08 */ u16              unk8;
    /* 0x0A */ u16              unkA;
} Ov016SpawnMeta;

typedef struct {
    u32   unk_0;
    u32   unk_4;
    void* unk_8;
    u32   unk_C;
} BtlEff_Fall_Args;

static const BattleSpriteAnim data_ov016_021290e4[] = {1, 3, 2, 0, 1, 3, 2, 1, 1, 3, 2, 2};

static s32 BtlEff_Fall_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Task_BtlEff_Fall = {"Task_BtlEff_Fall", BtlEff_Fall_RunTask, 0x78};

// Nonmatching
static s32 BtlEff_Fall_Init(TaskPool* pool, Task* task, void* args) {
    BtlEff_Fall_Args* spawn_args = args;
    BtlEff_Fall*      temp_r4    = task->data;

    MI_CpuSet(temp_r4, 0, sizeof(BtlEff_Fall));
    temp_r4->unk_60 = spawn_args->unk_0;
    temp_r4->unk_64 = spawn_args->unk_4;
    temp_r4->unk_68 = spawn_args->unk_8;

    Ov016SpawnMeta* temp_r7 = (Ov016SpawnMeta*)spawn_args->unk_8;
    temp_r4->unk_6C         = temp_r7->unk_4;

    temp_r4->unk_74 = spawn_args->unk_C;
    BtlSprite_LoadFromTable(0, (BattleSprite*)temp_r4, &data_ov016_0212909c, data_ov016_021290e4, 0, 7, 0);

    s32 temp_r1 = ((Ov016SpriteParams*)temp_r4->unk_60)->unk2;
    if (temp_r1 <= 14) {
        switch (temp_r1 - 10) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
                break;
            default:
                goto escape;
        }
    }
    if (temp_r1 != 25) {
    escape:
        BtlEnmMgr_StopAnim((BattleSprite*)temp_r4);
    }

    BtlSe_PlayAtMainX(500, ((Boss01*)temp_r4->unk_64)->unk_28);
    return 1;
}

// Nonmatching
static s32 BtlEff_Fall_Update(TaskPool* pool, Task* task, void* args) {
    BtlEff_Fall* eff    = task->data;
    s32          var_r5 = 1;

    if (eff->unk_64->position.z >= 0) {
        var_r5 = 0;
        if (eff->unk_74 != 0x191) {
            if (eff->unk_74 == 0xE6) {
                BtlEff_Bomb_CreateTaskDefault(eff->unk_74, &eff->unk_6C, eff->unk_64->position.x, eff->unk_64->position.y,
                                              eff->unk_64->position.z);
            } else {
                BtlEff_Bomb_CreateTask(eff->unk_74, &eff->unk_6C, eff->unk_64->position.x, eff->unk_64->position.y,
                                       eff->unk_64->position.z, 0);

                BtlEff_Bomb_CreateTask(eff->unk_74, &eff->unk_6C, eff->unk_64->position.x + 0x20000, eff->unk_64->position.y,
                                       eff->unk_64->position.z - 0x10000, 4);

                BtlEff_Bomb_CreateTask(eff->unk_74, &eff->unk_6C, eff->unk_64->position.x - 0x28000, eff->unk_64->position.y,
                                       eff->unk_64->position.z - 0x30000, 7);

                BtlEff_Bomb_CreateTask(eff->unk_74, &eff->unk_6C, eff->unk_64->position.x + 0x18000, eff->unk_64->position.y,
                                       eff->unk_64->position.z - 0x40000, 14);

                BtlEff_Bomb_CreateTask(eff->unk_74, &eff->unk_6C, eff->unk_64->position.x - 0x10000, eff->unk_64->position.y,
                                       eff->unk_64->position.z - 0x68000, 14);
            }

            if (eff->unk_60 == NULL) {
                BtlActor_SetPendingCommand(eff->unk_64, ACTOR_CMD_DEFEAT);
            } else if (((Ov016SpriteParams*)eff->unk_60)->unk2 == 0x19) {
                BtlActor_SetPendingCommand(eff->unk_60 + 4, ACTOR_CMD_HIT);
            } else {
                BtlObsMgr_Defeat(eff->unk_60);
            }
        }
    }
    BtlSprite_Update((BattleSprite*)eff);
    return var_r5;
}

static s32 BtlEff_Fall_Render(TaskPool* pool, Task* task, void* args) {
    BtlEff_Fall* temp_r4 = task->data;
    s16          spA, sp8;

    BtlStage_WorldToScreen(BtlEnmMgr_GetSpriteStageIndex((BattleSprite*)temp_r4), &spA, &sp8, temp_r4->unk_64->position.x,
                           temp_r4->unk_64->position.y, temp_r4->unk_64->position.z);
    BtlSprite_SetPosition((BattleSprite*)temp_r4, spA, sp8);
    BtlSprite_SetSortKey((BattleSprite*)temp_r4, 0x7FFFEFFF - temp_r4->unk_64->position.y);
    BtlSprite_Render((BattleSprite*)temp_r4);
    return 1;
}

static s32 BtlEff_Fall_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlEff_Fall* temp_r4 = task->data;

    if (temp_r4->unk_20 != 0) {
        BtlSprite_Release((BattleSprite*)temp_r4);
    }
    return 1;
}

static s32 BtlEff_Fall_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages data_ov016_021290d4 = {
        .initialize = BtlEff_Fall_Init,
        .update     = BtlEff_Fall_Update,
        .render     = BtlEff_Fall_Render,
        .cleanup    = BtlEff_Fall_Destroy,
    };
    return data_ov016_021290d4.iter[stage](pool, task, args);
}

void BtlEff_Fall_CreateTask(UnkStruct_Boss01* arg0, Boss01* arg1, s32 arg2) {
    BtlEff_Fall_Args args;
    args.unk_8 = arg1;
    args.unk_C = arg2;
    args.unk_0 = arg0;
    args.unk_4 = (s32)&arg0->unk_00[4];
    EasyTask_CreateTask(&gBattle->mainPool, &Task_BtlEff_Fall, 0, 0, 0, &args);
}
