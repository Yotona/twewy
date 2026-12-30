#include "Battle/BattleRegion.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss00.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include "Engine/Resources/TexVram.h"
#include "FixedPoint.h"
#include <nitro/mi/cpumem.h>

struct TaskBoss00OBJ_UG;

typedef void (*Boss00OBJUGCallback)(struct TaskBoss00OBJ_UG*);

typedef struct TaskBoss00OBJ_UG {
    /* 0x00 */ BattleSprite        sprite;
    /* 0x60 */ s32                 unk_60;
    /* 0x64 */ s32                 unk_64;
    /* 0x68 */ s32                 unk_68;
    /* 0x6C */ s32                 bounceVelocity;
    /* 0x70 */ Boss00Bounce        bounce;
    /* 0x76 */ u8                  unk_76[2];
    /* 0x78 */ Boss00OBJUGCallback unk_78;
    /* 0x7C */ s16                 unk_7C;
    /* 0x7E */ s16                 unk_7E;
    /* 0x80 */ s16                 unk_80;
    /* 0x82 */ u8                  unk_82[2];
    /* 0x84 */ Boss00AttackSpawn   spawn;
} TaskBoss00OBJ_UG; // Size: 0x94

static void func_ov018_020fe18c(TaskBoss00OBJ_UG* ug);
static s32  TaskBoss00OBJ_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const BinIdentifier data_ov018_020ff2f0 = {3, "Apl_Mor/Grp_BtlFldBoss00OBJ_UG.bin"};

static const u16 data_ov018_020ff304[7] = {
    44, 40, 40, 44, 51, 51, 51,
};

static const BattleSpriteAnim data_ov018_020ff330[7] = {
    { 1,  3,  2, 0},
    { 4,  6,  5, 0},
    { 7,  9,  8, 0},
    {10, 12, 11, 0},
    {13, 15, 14, 0},
    {16, 18, 17, 0},
    {19, 21, 20, 0},
};

static const TaskHandle Tsk_TaskBoss00OBJ_UG = {"TaskBoss00OBJ_UG", TaskBoss00OBJ_UG_RunTask, sizeof(TaskBoss00OBJ_UG)};

static const u16 data_ov018_020ff312[7] = {
    31, 32, 32, 33, 34, 35, 36,
};

static void func_ov018_020fdeb8(TaskBoss00OBJ_UG* ug, void (*callback)(TaskBoss00OBJ_UG*)) {
    ug->unk_78 = callback;
    ug->unk_80 = 0;
    ug->unk_7C = 0;
}

s32 func_ov018_020fdecc(Boss00Bounce* bounce, s32* position, s32* velocity) {
    switch (bounce->phase) {
        case 0:
            if (bounce->timer == 0) {
                *velocity        = 0x1000;
                bounce->duration = 16;
            }
            *position += *velocity;
            func_02026590(velocity, -0x800, (u16)(s16)(bounce->duration - bounce->timer));
            if (bounce->timer <= bounce->duration) {
                bounce->timer++;
            } else {
                bounce->timer    = 0;
                bounce->duration = 14;
                bounce->phase++;
            }
            break;
        case 1:
            if (bounce->timer == 0) {
                *velocity = 2867;
            }
            *position += *velocity;
            func_02026590(velocity, -0x666, (u16)(s16)(bounce->duration - bounce->timer));
            if (bounce->timer <= bounce->duration) {
                bounce->timer++;
            } else {
                bounce->timer    = 0;
                bounce->duration = 12;
                bounce->phase++;
            }
            break;
        case 2:
            if (bounce->timer == 0) {
                *velocity = 0x666;
            }
            *position += *velocity;
            func_02026590(velocity, -1229, (u16)(s16)(bounce->duration - bounce->timer));
            if (bounce->timer > bounce->duration) {
                bounce->timer    = 0;
                bounce->duration = 0;
                bounce->phase    = 0;
                return 0;
            }
            bounce->timer++;
            break;
    }
    return 1;
}

static void func_ov018_020fe090(TaskBoss00OBJ_UG* ug) {
    switch (ug->unk_80) {
        case 0:
            if (ug->unk_7C == 0) {
                func_ov003_020c3b1c((u16*)&ug->bounce);
            }
            if (func_ov018_020fdecc(&ug->bounce, &ug->unk_68, &ug->bounceVelocity) == 0) {
                ug->unk_7C = 0;
                ug->unk_80++;
            } else {
                ug->unk_7C++;
            }
            break;
        case 1:
            if (!(data_ov018_020ff646 & 0x80)) {
                ug->unk_80++;
            }
            break;
        case 2:
            if (ug->unk_7C == 0) {
                ug->unk_7E = 4;
            }
            func_02026590(&ug->unk_68, ug->spawn.position.z, (u16)(s16)(ug->unk_7E - ug->unk_7C));
            if (ug->unk_7C <= ug->unk_7E) {
                ug->unk_7C++;
            } else {
                func_ov018_020fdeb8(ug, func_ov018_020fe18c);
            }
            break;
    }
}

static void func_ov018_020fe18c(TaskBoss00OBJ_UG* ug) {
    if (!(data_ov018_020ff646 & 0x80)) {
        return;
    }
    if ((s16)ug->spawn.variant >= 4) {
        func_ov018_020fdeb8(ug, func_ov018_020fe090);
    }
}

static s32 TaskBoss00OBJ_UG_Init(TaskPool* pool, Task* task, void* args) {
    const Boss00AttackSpawn* taskArgs = args;

    // Retail defines these but does not use them.
    const s32 unused_8D = 141;
    const s32 unused_11 = 17;

    TaskBoss00OBJ_UG* ug = task->data;
    MI_CpuSet(ug, 0, sizeof(*ug));
    ug->spawn  = *taskArgs;
    ug->unk_60 = ug->spawn.position.x;
    ug->unk_64 = ug->spawn.position.y;
    ug->unk_68 = ug->spawn.position.z;
    if (ug->spawn.variant < 4) {
        BtlSprite_LoadFromTable(0, &ug->sprite, &data_ov018_020ff2f0, data_ov018_020ff330, ug->spawn.variant,
                                data_ov018_020ff312[data_ov018_020ff646 & 3], data_ov018_020ff304[ug->spawn.variant]);
    } else {
        BtlSprite_LoadFromTable(0, &ug->sprite, &data_ov018_020ff2f0, data_ov018_020ff330, ug->spawn.variant,
                                data_ov018_020ff312[ug->spawn.variant], data_ov018_020ff304[ug->spawn.variant]);
    }
    func_ov018_020fdeb8(ug, func_ov018_020fe18c);
    return 1;
}

static s32 func_ov018_020fe2bc(TaskPool* pool, Task* task) {
    TaskBoss00OBJ_UG* ug = task->data;

    if (ug->spawn.variant >= 4) {
        ug->unk_68 = ug->spawn.position.z;
    } else {
        BtlSprite_SetPaletteSource(&ug->sprite, data_ov018_020ff312[data_ov018_020ff646 & 3]);
    }
    func_ov018_020fdeb8(ug, func_ov018_020fe18c);
    return 1;
}

// Nonmatching
static s32 TaskBoss00OBJ_UG_Update(TaskPool* pool, Task* task, void* args) {
    TaskBoss00OBJ_UG* ug = task->data;

    if (data_ov018_020ff646 & 4) {
        return func_ov018_020fe2bc(pool, task);
    }
    if (ug->unk_78 != NULL) {
        ug->unk_78(ug);
    }
    BtlSprite_Update(&ug->sprite);
    return 1;
}

static s32 TaskBoss00OBJ_UG_Render(TaskPool* pool, Task* task, void* args) {
    TaskBoss00OBJ_UG* ug = task->data;

    if (gBattle->flags & BATTLE_FLAG_FIELDS_STOPPED) {
        return 1;
    }
    BtlSprite_SetPosition(&ug->sprite, BtlStage_ToScreenX(0, ug->unk_60), BtlStage_ToScreenY(0, ug->unk_64, ug->unk_68));
    BtlSprite_Render(&ug->sprite);
    return 1;
}

static s32 TaskBoss00OBJ_UG_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release(task->data);
    return 1;
}

static s32 TaskBoss00OBJ_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = TaskBoss00OBJ_UG_Init,
        .update     = TaskBoss00OBJ_UG_Update,
        .render     = TaskBoss00OBJ_UG_Render,
        .cleanup    = TaskBoss00OBJ_UG_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}

// Nonmatching
void TaskBoss00OBJ_UG_CreateTask(void) {
    Boss00AttackSpawn spawn;

    spawn.position.x = gBattle->stages[0].width / 2;
    spawn.position.y = (gBattle->stages[0].height + (gBattle->stages[0].height >> 0x1F)) >> 1;
    spawn.position.z = -I2F(124);
    spawn.variant    = 4;
    EasyTask_CreateTask(&gBattle->commonPool, &Tsk_TaskBoss00OBJ_UG, NULL, 0, NULL, &spawn);
    spawn.position.x = I2F(16);
    spawn.position.z = -I2F(18);
    spawn.position.y = gBattle->stages[0].height;
    spawn.variant    = 0;
    EasyTask_CreateTask(&gBattle->commonPool, &Tsk_TaskBoss00OBJ_UG, NULL, 0, NULL, &spawn);
    spawn.position.x = I2F(116);
    spawn.position.y = gBattle->stages[0].height;
    spawn.variant    = 1;
    spawn.position.z = -I2F(18);
    EasyTask_CreateTask(&gBattle->commonPool, &Tsk_TaskBoss00OBJ_UG, NULL, 0, NULL, &spawn);
    spawn.position.x = I2F(271);
    spawn.position.z = -I2F(18);
    spawn.position.y = gBattle->stages[0].height;
    spawn.variant    = 2;
    EasyTask_CreateTask(&gBattle->commonPool, &Tsk_TaskBoss00OBJ_UG, NULL, 0, NULL, &spawn);
    spawn.position.x = I2F(363);
    spawn.variant    = 3;
    spawn.position.y = gBattle->stages[0].height;
    spawn.position.z = -I2F(18);
    EasyTask_CreateTask(&gBattle->commonPool, &Tsk_TaskBoss00OBJ_UG, NULL, 0, NULL, &spawn);
}
