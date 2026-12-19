#include "Battle/Enemy/Boss/Boss00.h"

const TaskHandle data_ov018_020fed68 = {data_ov018_020ff434, func_ov018_020f4ed4, 0x208};

const TaskHandle data_ov018_020fed74 = {data_ov018_020ff448, func_ov018_020f4f1c, 0x208};

const TaskHandle data_ov018_020fed80 = {data_ov018_020ff498, func_ov018_020f56a4, 0xA8};

const TaskStages data_ov018_020fed8c = {
    func_ov018_020f53d8,
    func_ov018_020f55c4,
    func_ov018_020f5610,
    func_ov018_020f5690,
};

// Unreferenced retail words after the four task-stage callbacks.
const u32 data_ov018_020fed9c[5] = {0x46, 3, 0x33, 0x1A, 3};

char data_ov018_020ff498[20] = "TaskBoss00_Supple";

void func_ov018_020f4f64(Boss00Supple* boss) {
    s32 var_r1;

    if (boss->sprite.flags & 1) {
        var_r1 = 0x10000;
    } else {
        var_r1 = -0x60000;
    }
    boss->vec_7C.z = var_r1;
    boss->unk_88   = 0;
    boss->unk_8C   = -0x70000;
}

void func_ov018_020f4f90(Boss00Supple* boss, void (*arg1)(Boss00Supple*)) {
    boss->unk_70 = arg1;
    boss->unk_A4 = 0;
    boss->unk_9C = 0;
}

void func_ov018_020f4fa4(Boss00Supple* boss) {
    s32          temp_r1;
    BattleStage* camera;

    camera = &gBattle->stages[0];
    if (boss->unk_9C == 0) {
        func_ov018_020f4f64((void*)boss);
        boss->spawn.position.x = (s32)(boss->unk_78 - camera->viewX);
    }
    func_020265d4(&boss->spawn.position.x, boss->vec_7C.z, (u16)(boss->unk_A0 - boss->unk_9C));
    func_020265d4(&boss->vec_7C.x, boss->unk_88, (u16)(boss->unk_A0 - boss->unk_9C));
    func_02026590((void*)&boss->vec_7C.y, boss->unk_8C, (u16)(boss->unk_A0 - boss->unk_9C));
    boss->unk_78 = (s32)(boss->spawn.position.x + camera->viewX);
    temp_r1      = boss->unk_9C;
    if (temp_r1 > (s32)(boss->unk_A0)) {
        boss->unk_74 = 0;
        return;
    }
    boss->unk_9C = (s32)(temp_r1 + 1);
}

void func_ov018_020f5070(Boss00Supple* boss) {
    f32          var_r0;
    f32          var_r0_2;
    s32          temp_r0;
    s32          temp_r1_2;
    s32          temp_r1_3;
    s32          temp_r2;
    s32          temp_r4_2;
    s32          var_r0_3;
    s32          var_r0_4;
    u32          temp_r1;
    BattleStage* camera;

    temp_r2 = boss->unk_A4;
    camera  = &gBattle->stages[0];
    switch (temp_r2) {
        case 0:
            if (boss->unk_9C == 0) {
                temp_r4_2 = RNG_Next(7U) - 3;
                if ((4.0f + (0.8f * (f32)temp_r4_2)) > 0.0f) {
                    var_r0 = 0.5f + (4096.0f * (4.0f + (0.8f * (f32)temp_r4_2)));
                } else {
                    var_r0 = (4096.0f * (4.0f + (0.8f * (f32)temp_r4_2))) - 0.5f;
                }
                boss->vec_7C.z = (s32)var_r0;
                if ((-3.0f + (0.6f * (f32)temp_r4_2)) > 0.0f) {
                    var_r0_2 = 0.5f + (4096.0f * (-3.0f + (0.6f * (f32)temp_r4_2)));
                } else {
                    var_r0_2 = (4096.0f * (-3.0f + (0.6f * (f32)temp_r4_2))) - 0.5f;
                }
                boss->unk_8C = (s32)var_r0_2;
                boss->unk_90 = 0x666;
                boss->unk_98 = 0x4CD;
                temp_r0      = boss->unk_A0;
                temp_r1      = (u32)temp_r0 >> 0x1F;
                if ((((s32)temp_r0 % 2)) != 0) {
                    boss->vec_7C.z = (s32)(boss->vec_7C.z * -1);
                    boss->unk_90   = (s32)(boss->unk_90 * -1);
                }
                boss->unk_A0 = 0x3C;
            }
            boss->vec_7C.z = (s32)(boss->vec_7C.z + boss->unk_90);
            boss->unk_8C   = (s32)(boss->unk_8C + boss->unk_98);
            var_r0_3       = boss->vec_7C.z;
            if (var_r0_3 < 0) {
                var_r0_3 = 0 - var_r0_3;
            }
            if (var_r0_3 > 0x8000) {
                boss->unk_90 = (s32)(boss->unk_90 * -1);
            }
            var_r0_4 = boss->unk_8C;
            if (var_r0_4 < 0) {
                var_r0_4 = 0 - var_r0_4;
            }
            if (var_r0_4 > 0x6000) {
                boss->unk_98 = (s32)(boss->unk_98 * -1);
            }
            boss->unk_78   = (s32)(boss->unk_78 + boss->vec_7C.z);
            boss->vec_7C.y = (s32)(boss->vec_7C.y + boss->unk_8C);
            temp_r1_2      = boss->unk_9C;
            if (temp_r1_2 <= (s32)(boss->unk_A0)) {
                boss->unk_9C = (s32)(temp_r1_2 + 1);
                return;
            }
            boss->unk_9C = 0;
            boss->unk_A4 = (s32)(boss->unk_A4 + 1);
            return;
        case 1:
            if (boss->unk_9C == 0) {
                boss->unk_A0 = 0x1E;
                func_ov018_020f4f64((void*)boss);
                boss->spawn.position.x = (s32)(boss->unk_78 - camera->viewX);
            }
            func_02026590(&boss->spawn.position.x, boss->vec_7C.z, (u16)(boss->unk_A0 - boss->unk_9C));
            func_02026590(&boss->vec_7C.x, boss->unk_88, (u16)(boss->unk_A0 - boss->unk_9C));
            func_02026590((void*)&boss->vec_7C.y, boss->unk_8C, (u16)(boss->unk_A0 - boss->unk_9C));
            boss->unk_78 = (s32)(boss->spawn.position.x + camera->viewX);
            temp_r1_3    = boss->unk_9C;
            if (temp_r1_3 > (s32)(boss->unk_A0)) {
                boss->unk_74 = 0;
                return;
            }
            boss->unk_9C = (s32)(temp_r1_3 + 1);
            return;
    }
}

s32 func_ov018_020f53d8(TaskPool* pool, Task* task, void* args) {
    f32 var_r0;
    f32 var_r0_2;
    s32 temp_r1;
    s32 var_r5;
    u32 temp_r2;

    Boss00Supple*     boss;
    BattleEnemyActor* owner;

    boss = task->data;
    MI_CpuSet((void*)boss, 0U, 0xA8U);
    boss->spawn    = *(const Boss00AttackSpawn*)args;
    boss->unk_78   = (s32)(boss->spawn.position.x);
    boss->vec_7C.x = (s32)(boss->spawn.position.y);
    boss->vec_7C.y = (s32)(boss->spawn.position.z);
    boss->unk_A0   = (s32)boss->spawn.unk_0E;
    boss->unk_74   = 1;
    if ((s32)(boss->unk_A0) > 0x78) {
        if ((s32)(RNG_Next(0x30U) - 0x18) > 0) {
            var_r0 = 0.5f + (f32)((RNG_Next(0x30U) - 0x18) << 0xC);
        } else {
            var_r0 = (f32)((RNG_Next(0x30U) - 0x18) << 0xC) - 0.5f;
        }
        temp_r1 = boss->unk_A0;
        var_r5  = 0x38000;
        temp_r2 = (u32)temp_r1 >> 0x1F;
        if ((((s32)temp_r1 % 2)) == 0) {
            var_r5 = -0x38000;
        }
        boss->unk_78   = (s32)(var_r5 + (boss->spawn.position.x + (s32)var_r0));
        boss->vec_7C.x = (s32)(boss->spawn.position.y);
        if ((s32)(RNG_Next(0x20U) - 0x10) > 0) {
            var_r0_2 = 0.5f + (f32)((RNG_Next(0x20U) - 0x10) << 0xC);
        } else {
            var_r0_2 = (f32)((RNG_Next(0x20U) - 0x10) << 0xC) - 0.5f;
        }
        boss->vec_7C.y = (s32)((boss->spawn.position.z + (s32)var_r0_2) - 0x60000);
        func_ov018_020f4f90((void*)&boss->sprite, func_ov018_020f5070);
    } else {
        boss->unk_78   = (s32)(boss->spawn.position.x);
        boss->vec_7C.x = (s32)(boss->spawn.position.y);
        boss->vec_7C.y = (s32)(boss->spawn.position.z);
        func_ov018_020f4f90((void*)&boss->sprite, func_ov018_020f4fa4);
    }
    owner = func_ov003_020cb42c(0, 0x21, 0);
    BtlSprite_LoadDirect(0, (void*)&boss->sprite, &data_ov018_020fec90[owner->spriteIndex], 7, 9U, 8U, 0x13U, 1U);
    BtlSprite_SetFlip((void*)&boss->sprite, (s32)boss->spawn.direction);
    return 1;
}

s32 func_ov018_020f55c4(TaskPool* pool, Task* task, void* args) {
    s32 (*temp_r1)(void*);
    Boss00Supple* boss;

    boss = task->data;
    if (gBattle->flags & 2) {
        return 1;
    }
    temp_r1 = ((s32(*)(void*))boss->unk_70);
    if (temp_r1 != NULL) {
        temp_r1(boss);
    }
    BtlSprite_Update((void*)&boss->sprite);
    return (boss->unk_74);
}

s32 func_ov018_020f5610(TaskPool* pool, Task* task, void* args) {
    s32           temp_r5;
    s32           temp_r5_2;
    Boss00Supple* boss;

    boss = task->data;
    if (gBattle->flags & 2) {
        return 1;
    }
    temp_r5   = BtlStage_ToScreenX(0, boss->unk_78);
    temp_r5_2 = 0x7FFFFFFF - boss->vec_7C.x;
    BtlSprite_SetPosition((void*)&boss->sprite, temp_r5, BtlStage_ToScreenY(0, boss->vec_7C.x, boss->vec_7C.y));
    BtlSprite_SetSortKey((void*)&boss->sprite, temp_r5_2);
    BtlSprite_Render((void*)&boss->sprite);
    return 1;
}

s32 func_ov018_020f5690(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release((void*)((BattleSprite*)task->data));
    return 1;
}

s32 func_ov018_020f56a4(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov018_020fed8c;
    return stages.iter[arg3](pool, task, arg2);
}
