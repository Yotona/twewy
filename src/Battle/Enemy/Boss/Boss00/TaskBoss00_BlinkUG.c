#include "Battle/Enemy/Boss/Boss00.h"

const TaskHandle data_ov018_020ff250 = {data_ov018_020ff58c, func_ov018_020fd7c8, 0xF0};

const TaskHandle data_ov018_020ff25c = {data_ov018_020ff5a0, func_ov018_020fd810, 0xF0};

const TaskStages data_ov018_020ff268 = {
    func_ov018_020fd57c,
    func_ov018_020fd5cc,
    func_ov018_020fd6c8,
    func_ov018_020fd7a8,
};

const TaskStages data_ov018_020ff278 = {
    func_ov018_020fd5a4,
    func_ov018_020fd5cc,
    func_ov018_020fd738,
    func_ov018_020fd7a8,
};

const BattleSpriteAnim data_ov018_020ff288[2] = {
    {1, 3, 2, 1},
    {1, 3, 2, 2},
};

char data_ov018_020ff58c[20] = "TaskBoss00_BlinkUG";

char data_ov018_020ff5a0[20] = "TaskBoss00_BlinkRG";

s32 func_ov018_020fd274(TaskPool* pool, Task* task, Boss00BlinkParams* boss, s32 arg3) {
    Boss00Blink* temp_r4;
    f32          var_r0;
    f32          var_r0_3;
    f32          var_r0_4;
    s32          temp_r5;
    s32          temp_r5_2;
    s32          var_r0_2;
    s32          var_r1;

    temp_r4 = task->data;
    MI_CpuSet(temp_r4, 0U, sizeof(*temp_r4));
    temp_r4->initial    = *boss;
    temp_r4->position.x = temp_r4->initial.position.x;
    temp_r4->position.y = temp_r4->initial.position.y;
    temp_r4->position.z = temp_r4->initial.position.z;
    BtlEnmMgr_LoadSprite(arg3, &temp_r4->sprites[0], &data_ov018_020fedf8, (const u8*)data_ov018_020ff288, 0U, 4U, 0x40U, 2,
                         0U, 0);
    BtlSprite_SetFlip(&temp_r4->sprites[0], (s32)(temp_r4->initial.flipped));
    temp_r4->period     = (s16)(temp_r4->initial.duration % 100);
    temp_r4->position.x = (s32)(temp_r4->initial.position.x);
    temp_r4->position.y = (s32)(temp_r4->initial.position.y - 0x1000);
    temp_r4->position.z = (s32)(temp_r4->initial.position.z);
    temp_r5             = temp_r4->period;
    if (temp_r4->sprites[0].flags & 1) {
        if ((16.0f / (f32)temp_r5) > 0.0f) {
            var_r0 = 0.5f + (4096.0f * (16.0f / (f32)temp_r5));
        } else {
            var_r0 = (4096.0f * (16.0f / (f32)temp_r5)) - 0.5f;
        }
        var_r0_2 = (s32)var_r0;
    } else {
        if ((16.0f / (f32)temp_r5) > 0.0f) {
            var_r0_3 = 0.5f + (4096.0f * (16.0f / (f32)temp_r5));
        } else {
            var_r0_3 = (4096.0f * (16.0f / (f32)temp_r5)) - 0.5f;
        }
        var_r0_2 = 0 - (s32)var_r0_3;
    }
    temp_r4->xStep  = var_r0_2;
    temp_r4->unk_E0 = 0;
    temp_r5_2       = temp_r4->period;
    if ((16.0f / (f32)temp_r5_2) > 0.0f) {
        var_r0_4 = 0.5f + (4096.0f * (16.0f / (f32)temp_r5_2));
    } else {
        var_r0_4 = (4096.0f * (16.0f / (f32)temp_r5_2)) - 0.5f;
    }
    temp_r4->zStep = (s32)var_r0_4;
    if ((s32)(temp_r4->period) > 5) {
        temp_r4->sprites[0].flags |= 4;
    }
    if ((s32)(temp_r4->initial.duration) > 0x64) {
        var_r1         = 0;
        temp_r4->frame = 0;
        if ((s32)(temp_r4->period) >= 0) {
            do {
                temp_r4->position.x = (s32)(temp_r4->position.x - (temp_r4->xStep * var_r1));
                temp_r4->position.z = (s32)(temp_r4->position.z - (temp_r4->zStep * temp_r4->frame));
                var_r1              = temp_r4->frame + 1;
                temp_r4->frame      = var_r1;
            } while (var_r1 <= (s32)(temp_r4->period));
        }
        temp_r4->frame = 0;
    }
    return 1;
}

s32 func_ov018_020fd57c(TaskPool* pool, Task* task, void* args) {
    Boss00Blink* boss;

    boss = task->data;
    func_ov018_020fd274(pool, task, args, 0);
    BtlHit_LoadSpark(0, (void*)&boss->sprites[1], 2);
    return 1;
}

s32 func_ov018_020fd5a4(TaskPool* pool, Task* task, void* args) {
    Boss00Blink* boss;

    boss = task->data;
    func_ov018_020fd274(pool, task, args, 1);
    BtlHit_LoadSpark(1, (void*)&boss->sprites[1], 2);
    return 1;
}

s32 func_ov018_020fd5cc(TaskPool* pool, Task* task, void* args) {
    s32          temp_r1;
    Boss00Blink* boss;

    boss = task->data;
    if (boss->frame == 0) {
        BtlSprite_SetAnimFromTable((void*)&boss->sprites[0], 0U, 0);
    }
    if ((s32)(boss->initial.duration) > 0x64) {
        boss->position.x = (s32)((boss->xStep * (u16)(boss->period - boss->frame)) + boss->position.x);
        boss->position.z = (s32)((boss->zStep * (u16)(boss->period - boss->frame)) + boss->position.z);
    } else {
        boss->position.x = (s32)((boss->xStep * boss->frame) + boss->position.x);
        boss->position.z = (s32)((boss->zStep * boss->frame) + boss->position.z);
    }
    if ((boss->frame == (boss->period - 1)) && ((s32)(boss->initial.duration) > 0x64)) {
        BtlSprite_SetAnimFromTable((void*)&boss->sprites[0], 1U, 0);
    }
    BtlSprite_Update((void*)&boss->sprites[0]);
    BtlSprite_Update((void*)&boss->sprites[1]);
    temp_r1 = boss->frame;
    if (temp_r1 >= (s32)(boss->period)) {
        return 0;
    }
    boss->frame = (s32)(temp_r1 + 1);
    return 1;
}

s32 func_ov018_020fd6c8(TaskPool* pool, Task* task, void* args) {
    s32          temp_r4;
    s32          temp_r4_2;
    s32          temp_r4_3;
    Boss00Blink* boss;

    boss      = task->data;
    temp_r4   = BtlStage_ToScreenX(0, boss->position.x);
    temp_r4_3 = BtlStage_ToScreenY(0, boss->position.y, boss->position.z);
    temp_r4_2 = 0x7FFFFFFF - boss->position.y;
    BtlSprite_SetPosition((void*)&boss->sprites[0], temp_r4, temp_r4_3);
    BtlSprite_SetSortKey((void*)&boss->sprites[0], temp_r4_2);
    BtlSprite_Render((void*)&boss->sprites[0]);
    BtlHit_DrawSpark((void*)&boss->sprites[1], boss->position.x, boss->position.y);
    return 1;
}

s32 func_ov018_020fd738(TaskPool* pool, Task* task, void* args) {
    s32          temp_r4;
    s32          temp_r4_2;
    s32          temp_r4_3;
    Boss00Blink* boss;

    boss      = task->data;
    temp_r4   = BtlStage_ToScreenX(1, boss->position.x);
    temp_r4_3 = BtlStage_ToScreenY(1, boss->position.y, boss->position.z);
    temp_r4_2 = 0x7FFFFFFF - boss->position.y;
    BtlSprite_SetPosition((void*)&boss->sprites[0], temp_r4, temp_r4_3);
    BtlSprite_SetSortKey((void*)&boss->sprites[0], temp_r4_2);
    BtlSprite_Render((void*)&boss->sprites[0]);
    BtlHit_DrawSpark((void*)&boss->sprites[1], boss->position.x, boss->position.y);
    return 1;
}

s32 func_ov018_020fd7a8(TaskPool* pool, Task* task, void* args) {
    Boss00Blink* boss;

    boss = task->data;
    BtlSprite_Release((void*)&boss->sprites[0]);
    BtlSprite_Release((void*)&boss->sprites[1]);
    return 1;
}

s32 func_ov018_020fd7c8(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov018_020ff268;
    return stages.iter[arg3](pool, task, arg2);
}

s32 func_ov018_020fd810(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov018_020ff278;
    return stages.iter[arg3](pool, task, arg2);
}

void func_ov018_020fd858(Boss00Lrg* boss, s32 arg1) {
    Boss00BlinkParams params;
    TaskPool*         pool;
    const TaskHandle* handle;
    s16               durationBase;

    durationBase = arg1 != 0 ? 0 : 100;
    if (BtlEnmMgr_IsSubScreen(&boss->sprite) == 0) {
        handle = &data_ov018_020ff250;
        pool   = &gBattle->mainPool;
    } else {
        handle = &data_ov018_020ff25c;
        pool   = &gBattle->subPool;
    }
    params.position = boss->actor.position;
    params.flipped  = boss->sprite.flags & 1;
    params.duration = durationBase + 5;
    EasyTask_CreateTask(pool, handle, NULL, 0, NULL, &params);
    params.duration = durationBase + 6;
    EasyTask_CreateTask(pool, handle, NULL, 0, NULL, &params);
    params.duration = durationBase + 7;
    EasyTask_CreateTask(pool, handle, NULL, 0, NULL, &params);
    params.duration = durationBase + 8;
    EasyTask_CreateTask(pool, handle, NULL, 0, NULL, &params);
    params.duration = durationBase + 9;
    EasyTask_CreateTask(pool, handle, NULL, 0, NULL, &params);
}
