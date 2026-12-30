#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/Boss/Boss00.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"
#include "FixedPoint.h"
#include <nitro/fx.h>
#include <nitro/mi/cpumem.h>

struct Boss00f_RG;

typedef void (*Boss00fRGCallback)(struct Boss00f_RG*);

typedef struct Boss00f_RG {
    /* 0x000 */ BattleEnemyActor  base;
    /* 0x1C0 */ BattleSprite      sprite_1C0[5];
    /* 0x3A0 */ s16               unk_3A0;
    /* 0x3A2 */ u8                unk_3A2[2];
    /* 0x3A4 */ s16               unk_3A4;
    /* 0x3A6 */ u8                unk_3A6[2];
    /* 0x3A8 */ Boss00fRGCallback unk_3A8;
    /* 0x3AC */ s32               unk_3AC;
} Boss00f_RG; // Size: 0x3B0

static void func_ov018_020fce78(Boss00f_RG* boss);
static s32  Boss00f_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_Boss00f_RG = {"Task_Boss00f_RG", Boss00f_RG_RunTask, sizeof(Boss00f_RG)};

static const s16 data_ov018_020ff214[10][3] = {
    {  70, 0, -96},
    { -70, 0, -96},
    {  85, 0, -36},
    { -85, 0, -36},
    { -96, 0, -32},
    { 100, 0, -32},
    {-106, 0, -40},
    { 114, 0, -40},
    {-124, 0, -96},
    { 100, 0, -96},
};

static void func_ov018_020fcc5c(Boss00f_RG* boss) {
    BtlSprite_LoadDirect(1, &boss->sprite_1C0[0], &data_ov018_020fec90[boss->base.spriteIndex], 1, 3, 2, 19, 0);
    BtlSprite_LoadDirect(1, &boss->sprite_1C0[1], &data_ov018_020fec90[boss->base.spriteIndex], 7, 9, 8, 19, 0);
    BtlSprite_LoadDirect(1, &boss->sprite_1C0[2], &data_ov018_020fec90[boss->base.spriteIndex], 10, 12, 11, 19, 0);
    BtlSprite_LoadDirect(1, &boss->sprite_1C0[3], &data_ov018_020fec90[boss->base.spriteIndex], 13, 15, 14, 19, 0);
    BtlSprite_LoadDirect(1, &boss->sprite_1C0[4], &data_ov018_020fec90[boss->base.spriteIndex], 16, 18, 17, 19, 0);
}

static void func_ov018_020fcda0(Boss00f_RG* boss) {
    u32 i;

    for (i = 0; i < 5; i++) {
        BtlSprite_Release(&boss->sprite_1C0[i]);
    }
}

static void func_ov018_020fcdc8(Boss00f_RG* boss, void (*callback)(Boss00f_RG*)) {
    BtlEnmAi_ResetState(&boss->base);
    boss->unk_3A8 = callback;
    boss->unk_3A4 = 0;
    boss->unk_3A0 = 0;
}

static void func_ov018_020fcdf0(Boss00f_RG* boss) {
    if (boss->unk_3A4 == 0) {
        if (boss->unk_3A0 == 0) {
            boss->base.flags18C |= 1;
            boss->base.actor.flags |= 0x80000030;
            BtlEnmAi_RemoveFromSubList(&boss->base);
        }
        if (gBattle->state == 2) {
            func_ov018_020fcdc8(boss, func_ov018_020fce78);
        } else {
            boss->unk_3A0++;
        }
    }
}

static void func_ov018_020fce78(Boss00f_RG* boss) {
    if (data_ov018_020ff646 & 0x100) {
        boss->base.flags18C &= ~1;
        boss->base.actor.flags &= ~0x10;
        BtlEnmAi_AddToSubList(&boss->base);
    } else {
        boss->base.flags18C |= 1;
        boss->base.actor.flags |= 0x10;
        BtlEnmAi_RemoveFromSubList(&boss->base);
    }
}

static void func_ov018_020fced0(Boss00f_RG* boss) {
    boss->unk_3AC = BtlEnmAi_UpdateSubDeath(&boss->base);
}

static void func_ov018_020fcee4(Boss00f_RG* boss) {
    BattleEnemySpawn spawn;
    u32              i;

    for (i = 0; i < 10; i++) {
        spawn.group  = 32;
        spawn.sprite = boss->base.spriteIndex;
        spawn.flags &= ~1;
        spawn.x = FX32_CONVERT(data_ov018_020ff214[i][0]) + gBattle->stages[1].width / 2;
        spawn.y = FX32_CONVERT(data_ov018_020ff214[i][1]) + gBattle->stages[1].height / 2;
        spawn.z = FX32_CONVERT(data_ov018_020ff214[i][2]);
        BtlEnmMgr_SpawnPair(NULL, &Tsk_Boss00Sml_RG, NULL, &spawn);
    }
}

static s32 Boss00f_RG_Init(TaskPool* pool, Task* task, void* args) {
    Boss00f_RG* boss = task->data;

    MI_CpuSet(boss, 0, sizeof(*boss));
    BtlEnmMgr_InitActor(&boss->base, args);
    boss->base.actor.position.x    = I2F(40);
    boss->base.actor.position.y    = 0;
    boss->base.actor.position.z    = -I2F(512);
    boss->base.homeX               = boss->base.actor.position.x;
    boss->base.homeY               = boss->base.actor.position.y;
    boss->base.homeZ               = boss->base.actor.position.z;
    boss->base.actor.centerOffsetX = 0;
    boss->base.actor.centerHeight  = 8;
    boss->unk_3AC                  = 1;
    BtlEnmMgr_LoadSprite(1, &boss->base.sprite, &Boss00Lrg_Idens[1], data_ov018_020fede0.table, data_ov018_020fede0.entry,
                         data_ov018_020fede0.paletteEntry, data_ov018_020fede0.charTiles, 2, 0, 0);
    BtlHit_LoadSparkForActor(1, &boss->base.subSprite, &boss->base.actor);
    BtlEnmAi_AddToSubList(&boss->base);
    func_ov003_020c3e64(&boss->base);
    func_ov018_020fcc5c(boss);
    func_ov018_020fcee4(boss);
    func_ov018_020fcdc8(boss, func_ov018_020fcdf0);
    return 1;
}

static s32 Boss00f_RG_Update(TaskPool* pool, Task* task, void* args) {
    Boss00f_RG* boss = task->data;

    if (BtlEnmMgr_IsPausedForSpecial(boss)) {
        return 1;
    }
    s32 command = BtlActor_PopPendingCommand(&boss->base.actor);
    if ((command != 1) && (command == 3)) {
        func_ov018_020fcdc8(boss, func_ov018_020fced0);
    }
    if (boss->unk_3A8 != NULL) {
        boss->unk_3A8(boss);
    }
    BtlActor_UpdateEffects(1, &boss->base.actor);
    BtlSprite_Update(&boss->base.sprite);
    BtlSprite_Update(&boss->base.subSprite);
    return boss->unk_3AC;
}

static s32 Boss00f_RG_Render(TaskPool* pool, Task* task, void* args) {
    Boss00f_RG* boss = task->data;

    if (BtlEnmMgr_IsPausedForSpecial(boss)) {
        return 1;
    }
    if (!(boss->base.flags18C & 1)) {
        BtlActor_Render(&boss->base.actor, &boss->base.sprite);
        BtlHit_DrawSparkOnActor(&boss->base.subSprite, &boss->base.actor);
    }
    return 1;
}

static s32 Boss00f_RG_Destroy(TaskPool* pool, Task* task, void* args) {
    Boss00f_RG* boss = task->data;

    if (!(boss->base.flags18C & 0x40)) {
        func_ov018_020fcda0(boss);
    }
    BtlEnmAi_RemoveFromSubList(&boss->base);
    BtlSprite_Release(&boss->base.sprite);
    BtlSprite_Release(&boss->base.subSprite);
    return 1;
}

static s32 Boss00f_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = Boss00f_RG_Init,
        .update     = Boss00f_RG_Update,
        .render     = Boss00f_RG_Render,
        .cleanup    = Boss00f_RG_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}
