#include "Battle/Enemy/Boss/Boss00.h"

const BinIdentifier data_ov018_020ff2f0 = {3, data_ov018_020ff5f0};

const TaskHandle data_ov018_020ff2f8 = {data_ov018_020ff5dc, func_ov018_020fe3dc, 0x94};

const u16 data_ov018_020ff304[7] = {
    0x002C, 0x0028, 0x0028, 0x002C, 0x0033, 0x0033, 0x0033,
};

const u16 data_ov018_020ff312[7] = {
    0x001F, 0x0020, 0x0020, 0x0021, 0x0022, 0x0023, 0x0024,
};

const TaskStages data_ov018_020ff320 = {
    func_ov018_020fe1c0,
    func_ov018_020fe318,
    func_ov018_020fe360,
    func_ov018_020fe3c8,
};

const BattleSpriteAnim data_ov018_020ff330[7] = {
    {   1,    3,    2, 0},
    {   4,    6,    5, 0},
    {   7,    9,    8, 0},
    { 0xA,  0xC,  0xB, 0},
    { 0xD,  0xF,  0xE, 0},
    {0x10, 0x12, 0x11, 0},
    {0x13, 0x15, 0x14, 0},
};

char data_ov018_020ff5dc[20] = "TaskBoss00OBJ_UG";

void func_ov018_020fdeb8(Boss00OBJUG* ug, void (*arg1)(Boss00OBJUG*)) {
    ug->unk_78 = arg1;
    ug->unk_80 = 0;
    ug->unk_7C = 0;
}

s32 func_ov018_020fdecc(Boss00Bounce* bounce, s32* position, s32* velocity) {
    s16 temp_r1;
    s16 temp_r1_2;
    s16 temp_r1_3;

    switch ((bounce->phase)) {
        case 0:
            if (bounce->timer == 0) {
                *velocity        = 0x1000;
                bounce->duration = 0x10;
            }
            *position += *velocity;
            func_02026590(velocity, -0x800, (u16)(s16)(bounce->duration - bounce->timer));
            temp_r1 = bounce->timer;
            if ((s32)temp_r1 <= (s32)bounce->duration) {
                bounce->timer = (s16)(temp_r1 + 1);
            } else {
                bounce->timer    = 0;
                bounce->duration = 0xE;
                bounce->phase    = (s16)(bounce->phase + 1);
            }
        default:
            return 1;
        case 1:
            if (bounce->timer == 0) {
                *velocity = 0xB33;
            }
            *position += *velocity;
            func_02026590(velocity, -0x666, (u16)(s16)(bounce->duration - bounce->timer));
            temp_r1_2 = bounce->timer;
            if ((s32)temp_r1_2 <= (s32)bounce->duration) {
                bounce->timer = (s16)(temp_r1_2 + 1);
            } else {
                bounce->timer    = 0;
                bounce->duration = 0xC;
                bounce->phase    = (s16)(bounce->phase + 1);
            }

            return 1;
        case 2:
            if (bounce->timer == 0) {
                *velocity = 0x666;
            }
            *position += *velocity;
            func_02026590(velocity, -0x4CD, (u16)(s16)(bounce->duration - bounce->timer));
            temp_r1_3 = bounce->timer;
            if ((s32)temp_r1_3 > (s32)bounce->duration) {
                bounce->timer    = 0;
                bounce->duration = 0;
                bounce->phase    = 0;
                return 0;
            }
            bounce->timer = (s16)(temp_r1_3 + 1);

            return 1;
    }
}

void func_ov018_020fe090(Boss00OBJUG* ug) {
    s16 temp_r1;
    s16 temp_r1_2;

    temp_r1 = ug->unk_80;
    switch (temp_r1) {
        case 0:
            if (ug->unk_7C == 0) {
                func_ov003_020c3b1c((u16*)&ug->bounce);
            }
            if (func_ov018_020fdecc(&ug->bounce, &ug->unk_68, &ug->bounceVelocity) == 0) {
                ug->unk_7C = 0;
                ug->unk_80 = (s16)(ug->unk_80 + 1);
                return;
            }
            ug->unk_7C = (s16)(ug->unk_7C + 1);
            return;
        case 1:
            if (!(data_ov018_020ff646 & 0x80)) {
                ug->unk_80 = (s16)(temp_r1 + 1);
            }
            return;
        case 2:
            if (ug->unk_7C == 0) {
                ug->unk_7E = 4;
            }
            func_02026590((void*)&ug->unk_68, ug->spawn.position.z, (u16)(s16)(ug->unk_7E - ug->unk_7C));
            temp_r1_2 = ug->unk_7C;
            if ((s32)temp_r1_2 <= (s32)(ug->unk_7E)) {
                ug->unk_7C = (s16)(temp_r1_2 + 1);
                return;
            }
            func_ov018_020fdeb8((void*)ug, func_ov018_020fe18c);
            return;
    }
}

void func_ov018_020fe18c(Boss00OBJUG* ug) {
    if (!(data_ov018_020ff646 & 0x80)) {
        return;
    }
    if ((s32)(*(s16*)&ug->spawn.variant) < 4) {
        return;
    }
    func_ov018_020fdeb8((void*)ug, func_ov018_020fe090);
}

s32 func_ov018_020fe1c0(TaskPool* pool, Task* task, void* args) {
    u16 temp_ip_2;

    Boss00OBJUG* ug;

    ug = task->data;
    MI_CpuSet((void*)ug, 0U, 0x94U);
    ug->spawn  = *(const Boss00AttackSpawn*)args;
    ug->unk_60 = (s32)(ug->spawn.position.x);
    ug->unk_64 = (s32)(ug->spawn.position.y);
    ug->unk_68 = (s32)(ug->spawn.position.z);
    temp_ip_2  = ug->spawn.variant;
    if ((u32)temp_ip_2 < 4U) {
        BtlSprite_LoadFromTable(0, (void*)&ug->sprite, &data_ov018_020ff2f0, data_ov018_020ff330, (u16)(s32)temp_ip_2,
                                (u16)(s32)data_ov018_020ff312[(u32)(data_ov018_020ff646 << 0x1E) >> 0x1D],
                                (u16)(s32)data_ov018_020ff304[temp_ip_2]);
    } else {
        BtlSprite_LoadFromTable(0, (void*)&ug->sprite, &data_ov018_020ff2f0, data_ov018_020ff330, (u16)(s32)temp_ip_2,
                                (u16)(s32)data_ov018_020ff312[temp_ip_2], (u16)(s32)data_ov018_020ff304[temp_ip_2]);
    }
    func_ov018_020fdeb8((void*)&ug->sprite, func_ov018_020fe18c);
    return 1;
}

s32 func_ov018_020fe2bc(TaskPool* pool, Task* task) {
    Boss00OBJUG* ug;

    ug = (Boss00OBJUG*)((BattleSprite*)task->data);
    if ((u32)(ug->spawn.variant) >= 4U) {
        ug->unk_68 = (s32)(ug->spawn.position.z);
    } else {
        BtlSprite_SetPaletteSource((void*)ug, (s32)data_ov018_020ff312[(u32)(data_ov018_020ff646 << 0x1E) >> 0x1D]);
    }
    func_ov018_020fdeb8((void*)ug, func_ov018_020fe18c);
    return 1;
}

s32 func_ov018_020fe318(TaskPool* pool, Task* task, void* args) {
    s32 (*temp_r1)(void*);
    Boss00OBJUG* ug;

    ug = task->data;
    if (data_ov018_020ff646 & 4) {
        return func_ov018_020fe2bc((s32)pool, (void*)task);
    }
    temp_r1 = ((s32(*)(void*))ug->unk_78);
    if (temp_r1 != NULL) {
        temp_r1(ug);
    }
    BtlSprite_Update((void*)&ug->sprite);
    return 1;
}

s32 func_ov018_020fe360(TaskPool* pool, Task* task, void* args) {
    Boss00OBJUG* ug;

    ug = task->data;
    if (gBattle->flags & 0x1000) {
        return 1;
    }
    BtlSprite_SetPosition((void*)&ug->sprite, BtlStage_ToScreenX(0, ug->unk_60),
                          BtlStage_ToScreenY(0, ug->unk_64, ug->unk_68));
    BtlSprite_Render((void*)&ug->sprite);
    return 1;
}

s32 func_ov018_020fe3c8(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release((void*)((BattleSprite*)task->data));
    return 1;
}

s32 func_ov018_020fe3dc(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov018_020ff320;
    return stages.iter[arg3](pool, task, arg2);
}

void func_ov018_020fe424(void) {
    Boss00AttackSpawn spawn;
    s32               temp_r0;
    s32               temp_r0_2;
    TaskPool*         pool;

    pool             = &gBattle->commonPool;
    temp_r0          = gBattle->stages[0].width;
    spawn.position.x = (s32)(temp_r0 + ((u32)temp_r0 >> 0x1F)) >> 1;
    temp_r0_2        = gBattle->stages[0].height;
    spawn.position.y = (s32)(temp_r0_2 + ((u32)temp_r0_2 >> 0x1F)) >> 1;
    spawn.position.z = -0x7C000;
    spawn.variant    = 4;
    EasyTask_CreateTask((void*)pool, &data_ov018_020ff2f8, NULL, 0, NULL, &spawn);
    spawn.position.x = 0x10000;
    spawn.position.z = -0x12000;
    spawn.position.y = gBattle->stages[0].height;
    spawn.variant    = 0;
    EasyTask_CreateTask((void*)pool, &data_ov018_020ff2f8, NULL, 0, NULL, &spawn);
    spawn.position.x = 0x74000;
    spawn.position.y = gBattle->stages[0].height;
    spawn.variant    = 1;
    spawn.position.z = -0x12000;
    EasyTask_CreateTask((void*)pool, &data_ov018_020ff2f8, NULL, 0, NULL, &spawn);
    spawn.position.x = 0x10F000;
    spawn.position.z = -0x12000;
    spawn.position.y = gBattle->stages[0].height;
    spawn.variant    = 2;
    EasyTask_CreateTask((void*)pool, &data_ov018_020ff2f8, NULL, 0, NULL, &spawn);
    spawn.position.x = 0x16B000;
    spawn.variant    = 3;
    spawn.position.y = gBattle->stages[0].height;
    spawn.position.z = -0x12000;
    EasyTask_CreateTask((void*)pool, &data_ov018_020ff2f8, NULL, 0, NULL, &spawn);
}
