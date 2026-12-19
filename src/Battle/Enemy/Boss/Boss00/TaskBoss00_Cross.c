#include "Battle/Enemy/Boss/Boss00.h"

const TaskHandle data_ov018_020ff1cc = {data_ov018_020ff568, func_ov018_020fcbdc, 0x114};

const TaskStages data_ov018_020ff1d8 = {
    func_ov018_020fc3ac,
    func_ov018_020fc898,
    func_ov018_020fcb28,
    func_ov018_020fcbbc,
};

const BattleSpriteAnim data_ov018_020ff1e8[2] = {
    {1, 3, 2, 0},
    {1, 3, 2, 0},
};

char data_ov018_020ff568[20] = "TaskBoss00_Cross";

s32 func_ov018_020fc3ac(TaskPool* pool, Task* task, void* args) {
    f32          var_r0;
    f32          var_r0_2;
    s16          temp_r0_4;
    s32          temp_r0_5;
    s32          temp_r0_6;
    s32          var_r1;
    s32          var_r1_2;
    BattleActor* temp_r2;
    Boss00Cross* boss;

    boss = task->data;
    MI_CpuSet((void*)boss, 0U, 0x114U);
    boss->unk_C0 = (BattleEnemyActor*)((Boss00AttackArgs*)args)->owner;
    temp_r2      = ((Boss00AttackArgs*)args)->owner;
    boss->unk_C4 = *(u16*)&temp_r2->baseArgs.power;
    boss->unk_C6 = *(u16*)&temp_r2->baseArgs.comboFrames;
    boss->unk_C8 = *(u16*)&temp_r2->baseArgs.powerPercent;
    boss->unk_CA = *(u16*)&temp_r2->baseArgs.effectPercent;
    boss->spawn  = *((Boss00AttackArgs*)args)->spawn;
    boss->unk_E8 = (s32)(boss->spawn.position.x);
    boss->unk_EC = (s32)(boss->spawn.position.y);
    boss->unk_F0 = (s32)(boss->spawn.position.z);
    boss->unk_DC = (u8)(boss->unk_C0->spriteIndex * 5);
    boss->unk_E0 = 1;
    BtlEnmMgr_LoadSprite(0, (void*)boss, &data_ov018_020fee00, (const u8*)data_ov018_020ff1e8, 0U,
                         (u16)(s32)(u16)(boss->unk_DC + 4), 0U, 1, 2U, 5);
    if ((s32)(boss->unk_E8) < (s32)((gBattle->stages[1].width / 2))) {
        var_r1 = (void*)(1);
    } else {
        var_r1 = (void*)(0);
    }
    BtlSprite_SetFlip((void*)&boss->sprites[0], var_r1);
    BtlEnmMgr_LoadSprite(0, (void*)&boss->sprites[1], &data_ov018_020fee00, (const u8*)data_ov018_020ff1e8, 1U, 4U, 0U, 1, 2U,
                         6);
    if ((s32)(boss->unk_E8) < (s32)((gBattle->stages[1].width / 2))) {
        var_r1_2 = (void*)(1);
    } else {
        var_r1_2 = (void*)(0);
    }
    BtlSprite_SetFlip((void*)&boss->sprites[1], var_r1_2);
    temp_r0_4 = boss->spawn.direction;
    if (boss->sprites[0].flags & 1) {
        temp_r0_5 = temp_r0_4 << 0xC;
        if ((s32)temp_r0_4 > 0) {
            var_r0 = 0.5f + (f32)temp_r0_5;
        } else {
            var_r0 = (f32)temp_r0_5 - 0.5f;
        }
        boss->unk_F4 = (s32)var_r0 / 20;
    } else {
        temp_r0_6 = temp_r0_4 << 0xC;
        if ((s32)temp_r0_4 > 0) {
            var_r0_2 = 0.5f + (f32)temp_r0_6;
        } else {
            var_r0_2 = (f32)temp_r0_6 - 0.5f;
        }
        boss->unk_F4 = (0 - (s32)var_r0_2) / 20;
    }
    boss->unk_F8  = (s32)(boss->unk_EC + 0x10000);
    boss->unk_FC  = 0;
    boss->unk_100 = (s32)(((s32)(0 - boss->unk_F4) / (s16)(boss->spawn.direction)) * 0x168);
    return 1;
}

void func_ov018_020fc5fc(Boss00Cross* boss) {
    Data*             temp_r1;
    Data*             temp_r1_3;
    Data*             temp_r1_5;
    Data*             temp_r1_7;
    Data*             temp_r1_9;
    UnkSmallInternal* internal;
    UnkSmallInternal* var_r1_2;
    UnkSmallInternal* var_r1_3;
    UnkSmallInternal* var_r1_4;
    UnkSmallInternal* var_r1_5;
    s32               temp_ip;
    u16               temp_r2;
    u16               temp_r2_2;
    u16               temp_r2_3;
    u16               temp_r2_4;
    u16               temp_r2_5;
    u32               temp_r3;

    temp_r3 = boss->unk_108;
    temp_ip = temp_r3 - (0x32 * (((s32)(boss->unk_108) / 50)));
    switch (temp_ip) {
        case 0:
            PaletteMgr_ReleaseResource((void*)(*g_PaletteManagers), (void*)boss->sprites[0].sprite.paletteData);
            temp_r1                       = boss->sprites[0].sprite.resourceData;
            temp_r2                       = boss->unk_DC + 4;
            internal                      = Data_GetPackEntryData(temp_r1, temp_r2);
            boss->sprites[0].sprite.unk3C = internal;
            boss->sprites[0].sprite.paletteData =
                PaletteMgr_AcquireContiguous((void*)(*g_PaletteManagers), (void*)internal, 5U, 1U);
            break;
        case 10:
            PaletteMgr_ReleaseResource((void*)(*g_PaletteManagers), (void*)boss->sprites[0].sprite.paletteData);
            temp_r1_3                     = boss->sprites[0].sprite.resourceData;
            temp_r2_2                     = boss->unk_DC + 5;
            var_r1_2                      = Data_GetPackEntryData(temp_r1_3, temp_r2_2);
            boss->sprites[0].sprite.unk3C = var_r1_2;
            boss->sprites[0].sprite.paletteData =
                PaletteMgr_AcquireContiguous((void*)(*g_PaletteManagers), (void*)var_r1_2, 5U, 1U);
            break;
        case 20:
            PaletteMgr_ReleaseResource((void*)(*g_PaletteManagers), (void*)boss->sprites[0].sprite.paletteData);
            temp_r1_5                     = boss->sprites[0].sprite.resourceData;
            temp_r2_3                     = boss->unk_DC + 6;
            var_r1_3                      = Data_GetPackEntryData(temp_r1_5, temp_r2_3);
            boss->sprites[0].sprite.unk3C = var_r1_3;
            boss->sprites[0].sprite.paletteData =
                PaletteMgr_AcquireContiguous((void*)(*g_PaletteManagers), (void*)var_r1_3, 5U, 1U);
            break;
        case 30:
            PaletteMgr_ReleaseResource((void*)(*g_PaletteManagers), (void*)boss->sprites[0].sprite.paletteData);
            temp_r1_7                     = boss->sprites[0].sprite.resourceData;
            temp_r2_4                     = boss->unk_DC + 7;
            var_r1_4                      = Data_GetPackEntryData(temp_r1_7, temp_r2_4);
            boss->sprites[0].sprite.unk3C = var_r1_4;
            boss->sprites[0].sprite.paletteData =
                PaletteMgr_AcquireContiguous((void*)(*g_PaletteManagers), (void*)var_r1_4, 5U, 1U);
            break;
        case 40:
            PaletteMgr_ReleaseResource((void*)(*g_PaletteManagers), (void*)boss->sprites[0].sprite.paletteData);
            temp_r1_9                     = boss->sprites[0].sprite.resourceData;
            temp_r2_5                     = boss->unk_DC + 8;
            var_r1_5                      = Data_GetPackEntryData(temp_r1_9, temp_r2_5);
            boss->sprites[0].sprite.unk3C = var_r1_5;
            boss->sprites[0].sprite.paletteData =
                PaletteMgr_AcquireContiguous((void*)(*g_PaletteManagers), (void*)var_r1_5, 5U, 1U);
            break;
    }
    boss->unk_108 = (u32)(boss->unk_108 + 1);
}

s32 func_ov018_020fc898(TaskPool* pool, Task* task, void* args) {
    s32          temp_r0_2;
    s32          temp_r0_6;
    s32          temp_r1;
    s32          temp_r1_3;
    s32          temp_r3;
    s32          temp_r6;
    s32          var_r0;
    s32          var_r0_2;
    s32          var_r1;
    s32          var_r1_2;
    s32          var_r1_3;
    s32          var_r2;
    s32          var_r5;
    u32          temp_r0_3;
    Boss00Cross* boss;

    boss = task->data;
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 0;
    }
    switch (boss->unk_110) {
        case 0:
            if (boss->unk_104 == 0) {
                boss->unk_10C = (u32)(boss->spawn.unk_0E);
                BtlSe_PlayAtMainX(0x1BE, boss->unk_E8);
            }
            func_ov018_020fc5fc((void*)&boss->sprites[0]);
            temp_r1 = boss->unk_104;
            if (temp_r1 <= (s32)(boss->unk_10C)) {
                boss->unk_104 = (s32)(temp_r1 + 1);
            } else {
                boss->unk_104 = 0;
                boss->unk_110 = (s32)(boss->unk_110 + 1);
            }
            break;
        case 1:
            if (boss->unk_104 == 0) {
                boss->unk_10C = (u32)((0x9C4 / (s16)(boss->spawn.direction)) * 0x14);
                BtlSe_PlayAtMainX(0x1BF, boss->unk_E8);
            }
            temp_r0_2 = boss->unk_104;
            if (temp_r0_2 < 0x1E) {
                var_r2 = 0;
            } else {
                var_r2 = temp_r0_2 - 0x1E;
            }
            temp_r0_3 = boss->unk_10C;
            func_02026590((void*)&boss->unk_EC, boss->unk_F8, (u16)(((s32)(temp_r0_3 + (temp_r0_3 >> 0x1F)) >> 1) - var_r2));
            boss->unk_E8 = (s32)(boss->unk_E8 + boss->unk_F4);
            func_02026590((void*)&boss->unk_F4, boss->unk_100, (u16)(boss->unk_10C - boss->unk_104));
            if (BtlEnmAi_AttackAtWithArgs(0xE1U, (void*)&boss->unk_C4, boss->unk_E8, boss->unk_EC, boss->unk_F0) == 1) {
                BtlSe_PlayAtMainX(0x1B7, boss->unk_E8);
            }
            func_ov018_020fc5fc((void*)&boss->sprites[0]);
            var_r1 = (void*)boss->unk_F4;
            if (var_r1 != 0) {
                if (var_r1 < 0) {
                    var_r1 = (void*)(0 - var_r1);
                }
                var_r1_2 = (void*)((((boss->spawn.direction * FX_Divide(0x6000, var_r1)) / 20) / 10));
                if (var_r1_2 > 0x6000) {
                    var_r1_2 = (void*)(0x6000);
                }
            } else {
                var_r1_2 = (void*)(0x6000);
            }
            temp_r6 = var_r1_2 >> 0xC;
            var_r5  = 0;
            if (temp_r6 > 0) {
                do {
                    BtlSprite_Update((void*)&boss->sprites[0]);
                    var_r5 += 1;
                } while (var_r5 < temp_r6);
            }
            var_r0 = boss->unk_F4;
            if (var_r0 < 0) {
                var_r0 = 0 - var_r0;
            }
            if (var_r0 < 0x2000) {
                var_r0_2 = 0;
            } else {
                var_r0_2 = 1;
            }
            boss->unk_E4 = var_r0_2;
            if ((s32)(boss->unk_F4) > 0) {
                var_r1_3 = (void*)(1);
            } else {
                var_r1_3 = (void*)(0);
            }
            BtlSprite_SetFlip((void*)&boss->sprites[1], var_r1_3);
            BtlSprite_Update((void*)&boss->sprites[1]);
            temp_r3   = boss->spawn.position.x;
            temp_r1_3 = gBattle->stages[0].width;
            temp_r0_6 = temp_r1_3 + ((u32)temp_r1_3 >> 0x1F);
            if ((temp_r3 > (s32)(temp_r0_6 >> 1)) && ((s32)(boss->unk_E8) > (s32)(temp_r1_3 + 0x64))) {
                goto block_41;
            }
            if ((temp_r3 < (s32)(temp_r0_6 >> 1)) && ((s32)(boss->unk_E8) < -0x64)) {
            block_41:
                boss->unk_E0 = 0;
            } else {
                boss->unk_104 = (s32)(boss->unk_104 + 1);
            }
            break;
    }
    BtlSprite_Update((void*)&boss->sprites[0]);
    BtlSprite_Update((void*)&boss->sprites[0]);
    return (boss->unk_E0);
}

s32 func_ov018_020fcb28(TaskPool* pool, Task* task, void* args) {
    s32          temp_r0;
    s32          temp_r5;
    s32          temp_r7;
    Boss00Cross* boss;

    boss    = task->data;
    temp_r5 = BtlStage_ToScreenX(0, boss->unk_E8);
    temp_r0 = BtlStage_ToScreenY(0, boss->unk_EC, boss->unk_F0);
    temp_r7 = 0x7FFFFFFF - boss->unk_EC;
    BtlSprite_SetPosition((void*)&boss->sprites[0], temp_r5, temp_r0);
    BtlSprite_SetSortKey((void*)&boss->sprites[0], temp_r7);
    BtlSprite_Render((void*)&boss->sprites[0]);
    if (boss->unk_E4 != 0) {
        BtlSprite_SetPosition((void*)&boss->sprites[1], temp_r5, temp_r0);
        BtlSprite_SetSortKey((void*)&boss->sprites[1], temp_r7);
        BtlSprite_Render((void*)&boss->sprites[1]);
    }
    return 1;
}

s32 func_ov018_020fcbbc(TaskPool* pool, Task* task, void* args) {
    Boss00Cross* boss;

    boss = task->data;
    BtlSprite_Release((void*)&boss->sprites[0]);
    BtlSprite_Release((void*)&boss->sprites[1]);
    return 1;
}

s32 func_ov018_020fcbdc(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov018_020ff1d8;
    return stages.iter[arg3](pool, task, arg2);
}

void func_ov018_020fcc24(Boss00Lrg* boss, Boss00AttackSpawn* spawn) {
    Boss00AttackArgs args;

    args.owner = &boss->actor;
    args.spawn = spawn;
    EasyTask_CreateTask(BtlEnmMgr_GetActorPool((void*)boss), &data_ov018_020ff1cc, NULL, 0, NULL, &args);
}
