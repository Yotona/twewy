#include "Battle/Enemy/Boss/Boss00.h"

const TaskHandle data_ov018_020ff1f8 = {data_ov018_020ff57c, func_ov018_020fd22c, 0x3B0};

const TaskStages data_ov018_020ff204 = {
    func_ov018_020fd024,
    func_ov018_020fd124,
    func_ov018_020fd1a0,
    func_ov018_020fd1ec,
};

const s16 data_ov018_020ff214[10][3] = {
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

char data_ov018_020ff57c[16] = "Task_Boss00f_RG";

void func_ov018_020fcc5c(Boss00fRG* boss) {
    BtlSprite_LoadDirect(1, (void*)&boss->sprite_1C0[0], &data_ov018_020fec90[boss->spriteIndex], 1, 3U, 2U, 0x13U, 0U);
    BtlSprite_LoadDirect(1, (void*)&boss->sprite_1C0[1], &data_ov018_020fec90[boss->spriteIndex], 7, 9U, 8U, 0x13U, 0U);
    BtlSprite_LoadDirect(1, (void*)&boss->sprite_1C0[2], &data_ov018_020fec90[boss->spriteIndex], 0xA, 0xCU, 0xBU, 0x13U, 0U);
    BtlSprite_LoadDirect(1, (void*)&boss->sprite_1C0[3], &data_ov018_020fec90[boss->spriteIndex], 0xD, 0xFU, 0xEU, 0x13U, 0U);
    BtlSprite_LoadDirect(1, (void*)&boss->sprite_1C0[4], &data_ov018_020fec90[boss->spriteIndex], 0x10, 0x12U, 0x11U, 0x13U,
                         0U);
}

void func_ov018_020fcda0(Boss00fRG* boss) {
    u32 i;

    for (i = 0; i < 5; i++) {
        BtlSprite_Release(&boss->sprite_1C0[i]);
    }
}

void func_ov018_020fcdc8(Boss00fRG* boss, void (*arg1)(Boss00fRG*)) {
    BtlEnmAi_ResetState((void*)boss);
    boss->unk_3A8 = arg1;
    boss->unk_3A4 = 0;
    boss->unk_3A0 = 0;
}

void func_ov018_020fcdf0(Boss00fRG* boss) {
    if (boss->unk_3A4 != 0) {
        return;
    }
    if (boss->unk_3A0 == 0) {
        boss->flags18C = (u16)(boss->flags18C | 1);
        boss->actor.flags |= 0x80000030;
        BtlEnmAi_RemoveFromSubList((void*)boss);
    }
    if (gBattle->state == 2) {
        func_ov018_020fcdc8((void*)boss, func_ov018_020fce78);
        return;
    }
    boss->unk_3A0 = (s16)(boss->unk_3A0 + 1);
}

void func_ov018_020fce78(Boss00fRG* boss) {
    u16 temp_r2;

    temp_r2 = boss->flags18C;
    if (data_ov018_020ff646 & 0x100) {
        boss->flags18C = (u16)(temp_r2 & ~1);
        boss->actor.flags &= ~0x10;
        BtlEnmAi_AddToSubList((void*)boss);
        return;
    }
    boss->flags18C = (u16)(temp_r2 | 1);
    boss->actor.flags |= 0x10;
    BtlEnmAi_RemoveFromSubList((void*)boss);
}

void func_ov018_020fced0(Boss00fRG* boss) {
    boss->unk_3AC = BtlEnmAi_UpdateSubDeath((void*)boss);
}

void func_ov018_020fcee4(Boss00fRG* boss) {
    BattleEnemySpawn spawn;
    u32              i;

    for (i = 0; i < 10; i++) {
        spawn.group  = 0x20;
        spawn.sprite = boss->spriteIndex;
        spawn.flags &= ~1;
        spawn.x = FX32_CONVERT(data_ov018_020ff214[i][0]) + gBattle->stages[1].width / 2;
        spawn.y = FX32_CONVERT(data_ov018_020ff214[i][1]) + gBattle->stages[1].height / 2;
        spawn.z = FX32_CONVERT(data_ov018_020ff214[i][2]);
        BtlEnmMgr_SpawnPair(NULL, &data_ov018_020fed68, NULL, &spawn);
    }
}

s32 func_ov018_020fd024(TaskPool* pool, Task* task, void* args) {
    Boss00fRG* boss;

    boss = task->data;
    MI_CpuSet((void*)boss, 0U, 0x3B0U);
    BtlEnmMgr_InitActor((void*)boss, (void*)args);
    boss->actor.position.x    = 0x28000;
    boss->actor.position.y    = 0;
    boss->actor.position.z    = -0x200000;
    boss->homeX               = (s32)(boss->actor.position.x);
    boss->homeY               = (s32)(boss->actor.position.y);
    boss->homeZ               = (s32)(boss->actor.position.z);
    boss->actor.centerOffsetX = 0;
    boss->actor.centerHeight  = 8;
    boss->unk_3AC             = 1;
    BtlEnmMgr_LoadSprite(1, (void*)&boss->sprite, &data_ov018_020fedf8, (const u8*)data_ov018_020fede0.table,
                         (u16)(s32)data_ov018_020fede0.entry, (u16)(s32)data_ov018_020fede0.paletteEntry,
                         (u16)(s32)data_ov018_020fede0.charTiles, 2, 0U, 0);
    BtlHit_LoadSparkForActor(1, (void*)&boss->subSprite, (void*)boss);
    BtlEnmAi_AddToSubList((void*)boss);
    func_ov003_020c3e64((void*)boss);
    func_ov018_020fcc5c((void*)((BattleActor*)boss));
    func_ov018_020fcee4((void*)((BattleActor*)boss));
    func_ov018_020fcdc8((void*)((BattleActor*)boss), func_ov018_020fcdf0);
    return 1;
}

s32 func_ov018_020fd124(TaskPool* pool, Task* task, void* args) {
    s32 (*temp_r1)(void*);
    s32        temp_r0;
    Boss00fRG* boss;

    boss = task->data;
    if (BtlEnmMgr_IsPausedForSpecial((void*)boss) != 0) {
        return 1;
    }
    temp_r0 = CombatActor_PopPendingCommand((void*)&boss->actor);
    if ((temp_r0 != 1) && (temp_r0 == 3)) {
        func_ov018_020fcdc8((void*)&boss->actor, func_ov018_020fced0);
    }
    temp_r1 = ((s32(*)(void*))boss->unk_3A8);
    if (temp_r1 != NULL) {
        temp_r1(boss);
    }
    CombatActor_UpdateEffects(1, (void*)&boss->actor);
    BtlSprite_Update((void*)&boss->sprite);
    BtlSprite_Update((void*)&boss->subSprite);
    return (boss->unk_3AC);
}

s32 func_ov018_020fd1a0(TaskPool* pool, Task* task, void* args) {
    Boss00fRG* boss;

    boss = task->data;
    if (BtlEnmMgr_IsPausedForSpecial((void*)boss) != 0) {
        return 1;
    }
    if (!(boss->flags18C & 1)) {
        CombatActor_Render((void*)&boss->actor, (void*)&boss->sprite);
        BtlHit_DrawSparkOnActor((void*)&boss->subSprite, (void*)boss);
    }
    return 1;
}

s32 func_ov018_020fd1ec(TaskPool* pool, Task* task, void* args) {
    Boss00fRG* boss;

    boss = task->data;
    if (!(boss->flags18C & 0x40)) {
        func_ov018_020fcda0((void*)boss);
    }
    BtlEnmAi_RemoveFromSubList((void*)boss);
    BtlSprite_Release((void*)&boss->sprite);
    BtlSprite_Release((void*)&boss->subSprite);
    return 1;
}

s32 func_ov018_020fd22c(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov018_020ff204;
    return stages.iter[arg3](pool, task, arg2);
}
