#include "Battle/BattleRegion.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss00.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "Engine/Resources/TexVram.h"
#include "FixedPoint.h"
#include <nitro/fx.h>
#include <nitro/mi/cpumem.h>

struct TaskBoss00_Supple;

typedef void (*Boss00SuppleCallback)(struct TaskBoss00_Supple*);

typedef struct TaskBoss00_Supple {
    /* 0x00 */ BattleSprite         sprite;
    /* 0x60 */ Boss00AttackSpawn    spawn;
    /* 0x70 */ Boss00SuppleCallback unk_70;
    /* 0x74 */ s32                  unk_74;
    /* 0x78 */ s32                  unk_78;
    /* 0x7C */ Vec                  vec_7C;
    /* 0x88 */ s32                  unk_88;
    /* 0x8C */ s32                  unk_8C;
    /* 0x90 */ s32                  unk_90;
    /* 0x94 */ u8                   unk_94[4];
    /* 0x98 */ s32                  unk_98;
    /* 0x9C */ s32                  unk_9C;
    /* 0xA0 */ s32                  unk_A0;
    /* 0xA4 */ s32                  unk_A4;
} TaskBoss00_Supple; // Size: 0xA8

static s32 TaskBoss00_Supple_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_TaskBoss00_Supple = {"TaskBoss00_Supple", TaskBoss00_Supple_RunTask, sizeof(TaskBoss00_Supple)};

static void func_ov018_020f4f64(TaskBoss00_Supple* boss) {
    if (boss->sprite.flags & 1) {
        boss->vec_7C.z = I2F(16);
    } else {
        boss->vec_7C.z = -I2F(96);
    }
    boss->unk_88 = 0;
    boss->unk_8C = -0x70000;
}

static void func_ov018_020f4f90(TaskBoss00_Supple* boss, void (*callback)(TaskBoss00_Supple*)) {
    boss->unk_70 = callback;
    boss->unk_A4 = 0;
    boss->unk_9C = 0;
}

static void func_ov018_020f4fa4(TaskBoss00_Supple* boss) {
    BattleStage* camera = &gBattle->stages[0];

    if (boss->unk_9C == 0) {
        func_ov018_020f4f64(boss);
        boss->spawn.position.x = boss->unk_78 - camera->viewX;
    }
    func_020265d4(&boss->spawn.position.x, boss->vec_7C.z, (u16)(boss->unk_A0 - boss->unk_9C));
    func_020265d4(&boss->vec_7C.x, boss->unk_88, (u16)(boss->unk_A0 - boss->unk_9C));
    func_02026590(&boss->vec_7C.y, boss->unk_8C, (u16)(boss->unk_A0 - boss->unk_9C));
    boss->unk_78 = boss->spawn.position.x + camera->viewX;
    if (boss->unk_9C > boss->unk_A0) {
        boss->unk_74 = 0;
    } else {
        boss->unk_9C++;
    }
}

static void func_ov018_020f5070(TaskBoss00_Supple* boss) {
    f32          offsetZ;
    f32          rounded;
    s32          offsetZ2;
    s32          offsetY;
    BattleStage* camera = &gBattle->stages[0];

    switch (boss->unk_A4) {
        case 0:
            if (boss->unk_9C == 0) {
                s32 roll = RNG_Next(7) - 3;
                if ((4.0f + (0.8f * roll)) > 0.0f) {
                    offsetZ = 0.5f + (4096.0f * (4.0f + (0.8f * roll)));
                } else {
                    offsetZ = (4096.0f * (4.0f + (0.8f * roll))) - 0.5f;
                }
                boss->vec_7C.z = offsetZ;
                if ((-3.0f + (0.6f * roll)) > 0.0f) {
                    rounded = 0.5f + (4096.0f * (-3.0f + (0.6f * roll)));
                } else {
                    rounded = (4096.0f * (-3.0f + (0.6f * roll))) - 0.5f;
                }
                boss->unk_8C = rounded;
                boss->unk_90 = 0x666;
                boss->unk_98 = 1229;
                if ((boss->unk_A0 % 2)) {
                    boss->vec_7C.z *= -1;
                    boss->unk_90 *= -1;
                }
                boss->unk_A0 = 60;
            }
            boss->vec_7C.z += boss->unk_90;
            boss->unk_8C += boss->unk_98;
            offsetZ2 = boss->vec_7C.z;
            if (offsetZ2 < 0) {
                offsetZ2 = -offsetZ2;
            }
            if (offsetZ2 > 0x8000) {
                boss->unk_90 *= -1;
            }
            offsetY = boss->unk_8C;
            if (offsetY < 0) {
                offsetY = -offsetY;
            }
            if (offsetY > 0x6000) {
                boss->unk_98 *= -1;
            }
            boss->unk_78 += boss->vec_7C.z;
            boss->vec_7C.y += boss->unk_8C;
            if (boss->unk_9C <= boss->unk_A0) {
                boss->unk_9C++;
            } else {
                boss->unk_9C = 0;
                boss->unk_A4++;
            }
            break;
        case 1:
            if (boss->unk_9C == 0) {
                boss->unk_A0 = 30;
                func_ov018_020f4f64(boss);
                boss->spawn.position.x = boss->unk_78 - camera->viewX;
            }
            func_02026590(&boss->spawn.position.x, boss->vec_7C.z, (u16)(boss->unk_A0 - boss->unk_9C));
            func_02026590(&boss->vec_7C.x, boss->unk_88, (u16)(boss->unk_A0 - boss->unk_9C));
            func_02026590(&boss->vec_7C.y, boss->unk_8C, (u16)(boss->unk_A0 - boss->unk_9C));
            boss->unk_78 = boss->spawn.position.x + camera->viewX;
            if (boss->unk_9C > boss->unk_A0) {
                boss->unk_74 = 0;
            } else {
                boss->unk_9C++;
            }
            break;
    }
}

static s32 TaskBoss00_Supple_Init(TaskPool* pool, Task* task, void* args) {
    const Boss00AttackSpawn* taskArgs = args;
    TaskBoss00_Supple*       boss     = task->data;

    MI_CpuSet(boss, 0, sizeof(*boss));
    boss->spawn    = *taskArgs;
    boss->unk_78   = boss->spawn.position.x;
    boss->vec_7C.x = boss->spawn.position.y;
    boss->vec_7C.y = boss->spawn.position.z;
    boss->unk_A0   = boss->spawn.unk_0E;
    boss->unk_74   = 1;
    if (boss->unk_A0 > 120) {
        boss->unk_78 =
            (((boss->unk_A0 % 2) == 0) ? -I2F(56) : I2F(56)) + (boss->spawn.position.x + (s32)I2F_RND(RNG_Next(48) - 24));
        boss->vec_7C.x = boss->spawn.position.y;
        boss->vec_7C.y = (boss->spawn.position.z + (s32)I2F_RND(RNG_Next(32) - 16)) - I2F(96);
        func_ov018_020f4f90(boss, func_ov018_020f5070);
    } else {
        boss->unk_78   = boss->spawn.position.x;
        boss->vec_7C.x = boss->spawn.position.y;
        boss->vec_7C.y = boss->spawn.position.z;
        func_ov018_020f4f90(boss, func_ov018_020f4fa4);
    }
    BtlSprite_LoadDirect(0, &boss->sprite, &data_ov018_020fec90[func_ov003_020cb42c(0, 33, 0)->spriteIndex], 7, 9, 8, 19, 1);
    BtlSprite_SetFlip(&boss->sprite, boss->spawn.direction);
    return 1;
}

static s32 TaskBoss00_Supple_Update(TaskPool* pool, Task* task, void* args) {
    TaskBoss00_Supple* boss = task->data;

    if (gBattle->flags & BATTLE_FLAG_SPECIAL) {
        return 1;
    }
    if (boss->unk_70 != NULL) {
        boss->unk_70(boss);
    }
    BtlSprite_Update(&boss->sprite);
    return boss->unk_74;
}

static s32 TaskBoss00_Supple_Render(TaskPool* pool, Task* task, void* args) {
    TaskBoss00_Supple* boss = task->data;

    if (gBattle->flags & BATTLE_FLAG_SPECIAL) {
        return 1;
    }
    s32 screenX = BtlStage_ToScreenX(0, boss->unk_78);
    s32 screenY = BtlStage_ToScreenY(0, boss->vec_7C.x, boss->vec_7C.y);
    s32 sortKey = 0x7FFFFFFF - boss->vec_7C.x;
    BtlSprite_SetPosition(&boss->sprite, screenX, screenY);
    BtlSprite_SetSortKey(&boss->sprite, sortKey);
    BtlSprite_Render(&boss->sprite);
    return 1;
}

static s32 TaskBoss00_Supple_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release(task->data);
    return 1;
}

static s32 TaskBoss00_Supple_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = TaskBoss00_Supple_Init,
        .update     = TaskBoss00_Supple_Update,
        .render     = TaskBoss00_Supple_Render,
        .cleanup    = TaskBoss00_Supple_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}
