#include "Battle/Enemy/Boss/Boss00.h"

// The delinked animation table splits the first entry into one symbol per field;
// each split symbol keeps the original 8-byte BattleSpriteAnim stride.
typedef struct Overlay018AnimFieldSlot {
    u16 value;
    u16 padding[3];
} Overlay018AnimFieldSlot;

#define Overlay018_AnimField(table, index) (((const Overlay018AnimFieldSlot*)&(table))[(index)].value)

Boss00SmlCallback const data_ov018_020fec60[2] = {
    func_ov018_020f37c4,
    func_ov018_020f3be8,
};

const u32 data_ov018_020fec74[3] = {
    0x00000000,
    0x00000001,
    0x00000002,
};

const u32 data_ov018_020fec68[3] = {
    0x0000000A,
    0x0000000B,
    0x0000000C,
};

const BinIdentifier data_ov018_020fec90[1] = {
    {3, data_ov018_020ff460},
};

const BinIdentifier data_ov018_020fec98 = {3, data_ov018_020ff47c};

const TaskStages data_ov018_020fec80 = {
    func_ov018_020f4668,
    func_ov018_020f4bf0,
    func_ov018_020f4da4,
    func_ov018_020f4ea0,
};

void func_ov018_020f2ce0(Boss00Sml* boss) {
    s32 temp_r2;
    s32 temp_r3;

    temp_r3 = (gBattle->stages[1].width / 2);
    temp_r2 = boss->homeX;
    if (temp_r2 < (s32)(temp_r3 - 0x5A000)) {
        data_ov018_020ff644 += 1;
        boss->flags18C = (u16)(boss->flags18C | 0x100);
        return;
    }
    if (temp_r2 > (s32)(temp_r3 + 0x5A000)) {
        data_ov018_020ff640 += 1;
        boss->flags18C = (u16)(boss->flags18C | 0x200);
        return;
    }
    data_ov018_020ff642 += 1;
    boss->flags18C = (u16)(boss->flags18C | 0x400);
}

void func_ov018_020f2d90(Boss00Sml* boss, u16 arg1, s32 arg2) {
    s32 temp_r4;
    u16 temp_r5;

    temp_r4 = boss->sprite.flags & 1;
    BtlSprite_SetPaletteMode((void*)&boss->sprite, 0);
    BtlSprite_Release((void*)&boss->sprite);
    temp_r5 = Overlay018_AnimField(data_ov018_020fecd6, arg1);
    BtlSprite_LoadDirect(1, (void*)&boss->sprite, &data_ov018_020fec90[boss->spriteIndex],
                         Overlay018_AnimField(data_ov018_020fecd0, arg1), Overlay018_AnimField(data_ov018_020fecd2, arg1),
                         Overlay018_AnimField(data_ov018_020fecd4, arg1), 0x13U, temp_r5);
    BtlSprite_SetFlip((void*)&boss->sprite, temp_r4);
    BtlSprite_SetAnim((void*)&boss->sprite, temp_r5, arg2);
}

void func_ov018_020f2e48(Boss00Sml* boss, void (*arg1)(Boss00Sml*)) {
    BtlEnmAi_ResetState((void*)boss);
    boss->unk_1C8 = arg1;
    boss->unk_1C4 = 0;
    boss->unk_1C0 = 0;
}

void func_ov018_020f2e70(Boss00Sml* boss) {
    s16 temp_r2;
    s16 temp_r2_2;

    switch (boss->unk_1C4) {
        case 0:
            if (boss->unk_1C0 == 0) {
                func_ov018_020f2d90((void*)boss, 4U, 0);
                boss->unk_1C2  = 0x78;
                boss->flags18C = (u16)(boss->flags18C | 1);
                boss->actor.flags |= 0x80000000;
            }
            temp_r2 = boss->unk_1C0;
            if ((s32)temp_r2 < (s32)(boss->unk_1C2)) {
                boss->unk_1C0 = (s16)(temp_r2 + 1);
            } else {
                boss->unk_1C0  = 0;
                boss->unk_1C4  = (s16)(boss->unk_1C4 + 1);
                boss->flags18C = (u16)(boss->flags18C & ~1);
            }
            break;
        case 1:
            if (boss->unk_1C0 == 0) {
                boss->unk_1C2 = (s16)(RNG_Next(0x1FU) + 0x1E);
            }
            func_020265d4(&boss->actor.position.x, boss->homeX, (u16)(boss->unk_1C2 - boss->unk_1C0));
            func_020265d4(&boss->actor.position.y, boss->homeY, (u16)(boss->unk_1C2 - boss->unk_1C0));
            func_020265d4(&boss->actor.position.z, boss->homeZ, (u16)(boss->unk_1C2 - boss->unk_1C0));
            temp_r2_2 = boss->unk_1C0;
            if ((s32)temp_r2_2 > (s32)(boss->unk_1C2)) {
                func_ov018_020f2ce0((void*)boss);
                if (boss->flags18C & 0x300) {
                    boss->unk_1C6 = RNG_Next(3U);
                    func_ov018_020f2d90((void*)boss,
                                        (u16)((s32*)(void*)((const u8*)data_ov018_020fec74))[(s16)(boss->unk_1C6)], 0);
                } else {
                    func_ov018_020f2d90((void*)boss, 3U, 0);
                }
                boss->unk_1C0 = 0;
                boss->unk_1C4 = (s16)(boss->unk_1C4 + 1);
            } else {
                boss->unk_1C0 = (s16)(temp_r2_2 + 1);
            }
            break;
        case 2:
            if (gBattle->state == 2) {
                if (boss->flags18C & 0x300) {
                    func_ov018_020f2e48((void*)boss, func_ov018_020f339c);
                } else {
                    func_ov018_020f2e48((void*)boss, func_ov018_020f3284);
                }
            }
            break;
    }
    if (boss->flags18C & 0x300) {
        boss->unk_1D0 = 0;
    }
}

void func_ov018_020f309c(Boss00Sml* boss) {
    s16 temp_r0;
    s16 temp_r2;
    s16 temp_r2_2;
    s16 var_r0;

    temp_r2 = boss->unk_1C4;
    switch (temp_r2) {
        case 0:
            if (boss->flags18C & 0x800) {
                boss->unk_1C4 = (s16)(temp_r2 + 1);
            } else {
                boss->unk_1C4 = (s16)(temp_r2 + 2);
            }
            boss->actor.flags |= 0x80000000;
            return;
        case 1:
            temp_r0 = boss->unk_1C0;
            if ((s32)temp_r0 <= 0x3C) {
                boss->unk_1C0 = (s16)(temp_r0 + 1);
                return;
            }
            boss->unk_1C0 = 0;
            boss->unk_1C2 = 0x3C;
            boss->unk_1C4 = (s16)(boss->unk_1C4 + 1);
            return;
        case 2:
            if (boss->unk_1C0 == 0) {
                boss->actor.flags |= 0x10;
                func_ov018_020f2d90((void*)boss, 4U, 0);
            }
            func_020265d4(&boss->actor.position.x, boss->homeX, (u16)(boss->unk_1C2 - boss->unk_1C0));
            func_02026590(&boss->actor.position.y, boss->homeY, (u16)(boss->unk_1C2 - boss->unk_1C0));
            func_02026590(&boss->actor.position.z, boss->homeZ, (u16)(boss->unk_1C2 - boss->unk_1C0));
            temp_r2_2 = boss->unk_1C0;
            if ((s32)temp_r2_2 >= (s32)(boss->unk_1C2)) {
                if (gBattle->state == 2) {
                    if (boss->flags18C & 0x300) {
                        boss->unk_1C6 = RNG_Next(3U);
                        func_ov018_020f2d90((void*)boss,
                                            (u16)((s32*)(void*)((const u8*)data_ov018_020fec74))[(s16)(boss->unk_1C6)], 0);
                        boss->flags18C = (u16)(boss->flags18C & ~0x80);
                        func_ov018_020f2e48((void*)boss, func_ov018_020f339c);
                    } else {
                        func_ov018_020f2e48((void*)boss, func_ov018_020f3284);
                    }
                    boss->actor.flags &= ~0x10;
                }
            } else {
                boss->unk_1C0 = (s16)(temp_r2_2 + 1);
            }
            if (boss->flags18C & 0x300) {
                boss->unk_1D0 = 0;
            }
            return;
    }
}

void func_ov018_020f3284(Boss00Sml* boss) {
    Boss00SmlCallback choices[2];

    s16 temp_r2;

    if (boss->unk_1C0 == 0) {
        func_ov018_020f2d90((void*)boss, 3U, 0);
        boss->unk_1C2 = BtlEnmAi_RollIdleTime((void*)boss);
    }
    if ((s32)boss->actor.position.z > -0x14000) {
        boss->unk_1D0 = -0x1000;
    }
    temp_r2 = boss->unk_1C0;
    if ((s32)temp_r2 > (s32)(boss->unk_1C2)) {
        if (BtlEnmAi_RollAttack((void*)boss) != 0) {
            if (BtlEnmAi_ClaimSubAttackSlot((s32)boss) == 0) {
                return;
            }
            {
                // Keep the table address as a named relocation instead of folding it into the merged rodata section.
                const volatile Boss00SmlCallback* table = (const volatile Boss00SmlCallback*)data_ov018_020fec60;
                choices[0]                              = table[0];
                choices[1]                              = table[1];
            }
            func_ov018_020f2e48(boss, choices[RNG_Next(2U)]);
            if (boss->spriteIndex != 0) {
                return;
            }
            func_ov018_020f2e48((void*)boss, func_ov018_020f3be8);
            return;
        }
        boss->unk_1C2 = 0x3C;
        func_ov018_020f2e48((void*)boss, func_ov018_020f34ec);
        return;
    }
    boss->unk_1C0 = (s16)(temp_r2 + 1);
}

void func_ov018_020f339c(Boss00Sml* boss) {
    Boss00AttackSpawn spawn;

    f32 var_r0;
    f32 var_r0_2;
    s16 var_r4;

    boss->unk_1D0 = 0;
    if (RNG_Next(0x12CU) != 0) {
        return;
    }
    if ((s32)(RNG_Next(0x10U) - 8) > 0) {
        var_r0 = 0.5f + (f32)((RNG_Next(0x10U) - 8) << 0xC);
    } else {
        var_r0 = (f32)((RNG_Next(0x10U) - 8) << 0xC) - 0.5f;
    }
    spawn.position.x = boss->actor.position.x + (s32)var_r0;
    spawn.position.y = boss->actor.position.y;
    if ((s32)(RNG_Next(0x10U) - 8) > 0) {
        var_r0_2 = 0.5f + (f32)((RNG_Next(0x10U) - 8) << 0xC);
    } else {
        var_r0_2 = (f32)((RNG_Next(0x10U) - 8) << 0xC) - 0.5f;
    }
    spawn.position.z = boss->actor.position.z + (s32)var_r0_2;
    if ((s32)boss->actor.position.x < (s32)((gBattle->stages[1].width / 2))) {
        var_r4 = 1;
    } else {
        var_r4 = 0;
    }
    spawn.unk_0E    = 3;
    spawn.direction = var_r4;
    EasyTask_CreateTask(&gBattle->subPool, &data_ov018_020ff2c0, NULL, 0, NULL, &spawn);
}

void func_ov018_020f34ec(Boss00Sml* boss) {
    f32 var_r0;
    f32 var_r0_2;
    f32 var_r0_5;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r1;
    s32 temp_r1_2;
    s32 temp_r2;
    s32 temp_r4;
    s32 var_r0_3;
    s32 var_r0_4;
    s32 var_r0_6;
    s32 var_r5;
    u32 temp_r1_3;

    if (boss->unk_1C4 != 0) {
        return;
    }
    if (boss->unk_1C0 == 0) {
        func_ov018_020f2d90((void*)boss, 3U, 0);
        BtlEnmAi_FacePartner((void*)boss);
        if (boss->actor.isFlipped == 0) {
            temp_r1 = gBattle->stages[1].width;
            var_r5  = (s32)(temp_r1 + ((u32)(temp_r1 >> 1) >> 0x1E)) >> 0xE;
        } else {
            temp_r1_2 = gBattle->stages[1].width;
            var_r5    = (s32)(((s32)(temp_r1_2 + ((u32)(temp_r1_2 >> 1) >> 0x1E)) >> 2) * 3) >> 0xC;
        }
        temp_r1_3 = gBattle->stages[1].height;
        temp_r4   = (s32)(temp_r1_3 + (temp_r1_3 >> 0x1F)) >> 1;
        if ((s32)((var_r5 + RNG_Next(0x32U)) - 0x19) > 0) {
            var_r0 = 0.5f + (f32)(((var_r5 + RNG_Next(0x32U)) - 0x19) << 0xC);
        } else {
            var_r0 = (f32)(((var_r5 + RNG_Next(0x32U)) - 0x19) << 0xC) - 0.5f;
        }
        boss->unk_1D4 = (s32)var_r0;
        if ((s32)((RNG_Next(0x14U) + (temp_r4 >> 0xC)) - 0xA) > 0) {
            var_r0_2 = 0.5f + (f32)(((RNG_Next(0x14U) + (temp_r4 >> 0xC)) - 0xA) << 0xC);
        } else {
            var_r0_2 = (f32)(((RNG_Next(0x14U) + (temp_r4 >> 0xC)) - 0xA) << 0xC) - 0.5f;
        }
        boss->unk_1D8 = (s32)var_r0_2;
        if (RNG_Next(2U) != 0) {
            var_r0_3 = 0x60;
        } else {
            var_r0_3 = 0x20;
        }
        if (var_r0_3 != 0) {
            if (RNG_Next(2U) != 0) {
                var_r0_4 = 0x60;
            } else {
                var_r0_4 = 0x20;
            }
            var_r0_5 = 0.5f + (f32)(var_r0_4 << 0xC);
        } else {
            if (RNG_Next(2U) != 0) {
                var_r0_6 = 0x60;
            } else {
                var_r0_6 = 0x20;
            }
            var_r0_5 = (f32)(var_r0_6 << 0xC) - 0.5f;
        }
        boss->unk_1DC = (s32)(0 - (s32)var_r0_5);
        boss->unk_1C0 = (s16)(boss->unk_1C2);
        BtlSe_PlayAtSubX(0x1A6, boss->actor.position.x);
    }
    func_02026590(&boss->actor.position.x, boss->unk_1D4, (u16)(boss->unk_1C0));
    func_02026590(&boss->actor.position.y, boss->unk_1D8, (u16)(boss->unk_1C0));
    func_02026590(&boss->actor.position.z, boss->unk_1DC, (u16)(boss->unk_1C0));
    boss->unk_1C0 = (s16)(boss->unk_1C0 - 1);
    temp_r2       = boss->actor.isFlipped;
    if (((temp_r2 == 1) && (temp_r0 = gBattle->stages[1].width, ((s32)boss->actor.position.x > (s32)((temp_r0 / 2))))) ||
        ((temp_r2 == 0) && (temp_r0_2 = gBattle->stages[1].width, ((s32)boss->actor.position.x < (s32)((temp_r0_2 / 2))))))
    {
        boss->homeX = (s32)(boss->unk_1D4);
        boss->homeY = (s32)(boss->unk_1D8);
        boss->homeZ = (s32)(boss->unk_1DC);
    }
    if ((s32)(boss->unk_1C0) > 0) {
        return;
    }
    BtlEnmAi_FacePartner((void*)boss);
    func_ov018_020f2e48((void*)boss, func_ov018_020f3284);
}

void func_ov018_020f37c4(Boss00Sml* boss) {
    s16          temp_r1;
    s16          temp_r1_2;
    s16          temp_r1_5;
    s16          temp_r1_6;
    s16          temp_r2;
    s16          temp_r2_2;
    s16          temp_r3;
    s16          temp_r6;
    s32          temp_r0;
    s32          temp_r1_4;
    s32          var_r0;
    BattleActor* partner;

    temp_r3 = boss->unk_1C4;
    partner = gBattle->partner;
    switch (temp_r3) {
        case 0:
            if (BtlEnmAi_UpdateFlash((void*)boss) != 0) {
                return;
            }
            boss->unk_1C0 = 0;
            boss->unk_1C4 = (s16)(boss->unk_1C4 + 1);
            return;
        case 1:
            if (boss->unk_1C0 == 0) {
                func_ov018_020f2d90((void*)boss, 0xEU, 1);
                BtlEnmAi_FacePartner((void*)boss);
            }
            temp_r1 = boss->unk_1C0;
            if ((s32)temp_r1 < 0x50) {
                boss->unk_1C0 = (s16)(temp_r1 + 1);
                return;
            }
            boss->unk_1C0 = 0;
            boss->unk_1C4 = (s16)(boss->unk_1C4 + 1);
            return;
        case 2:
            if (boss->unk_1C0 == 0) {
                func_ov018_020f2d90((void*)boss, 0xDU, 0);
                boss->actor.flags |= 0x10;
                boss->flags18C = (u16)(boss->flags18C | 1);
                boss->unk_1C2  = 5;
                s32 temp_x     = (s32)((partner->position.x - boss->actor.position.x) * 2);
                s32 temp_z     = (s32)(-0x20000 - boss->actor.position.z);
                s32 temp_y     = (s32)((partner->position.y - boss->actor.position.y) * 2);
                boss->unk_1EC  = temp_x;
                boss->unk_1F0  = temp_y;
                boss->unk_1F4  = temp_z;
                func_ov003_020cb0b4((void*)boss, (void*)&boss->unk_1EC, 1);
                BtlSe_PlayAtSubX(0x1A7, boss->actor.position.x);
            }
            temp_r2 = boss->unk_1C0;
            if ((s32)temp_r2 < (s32)(boss->unk_1C2)) {
                boss->unk_1C0 = (s16)(temp_r2 + 1);
                return;
            }
            boss->unk_1C0 = 0;
            boss->unk_1C4 = (s16)(boss->unk_1C4 + 1);
            return;
        case 3:
            if (boss->unk_1C0 == 0) {
                boss->flags18C = (u16)(boss->flags18C | 1);
            }
            temp_r1_2 = boss->unk_1C0;
            if ((s32)temp_r1_2 >= 0xA) {
                boss->unk_1C0 = 0;
                if (partner->position.z != 0) {
                    boss->unk_1C4 = 5;
                    return;
                }
                boss->unk_1C4 = (s16)(boss->unk_1C4 + 1);
                return;
            }
            boss->unk_1C0 = (s16)(temp_r1_2 + 1);
            return;
        case 4:
            if (boss->unk_1C0 == 0) {
                func_ov018_020f2d90((void*)boss, 0xFU, 0);
                boss->flags18C = (u16)(boss->flags18C & ~1);
                boss->unk_1C2  = 0x28;
            }
            if (boss->actor.isFlipped == 0) {
                boss->actor.position.x = partner->position.x + 0x1000;
            } else {
                boss->actor.position.x = partner->position.x - 0x1000;
            }
            boss->actor.position.y = partner->position.y + 0x1000;
            boss->actor.position.z = partner->position.z - 0x20000;
            if (boss->unk_1C0 == ((boss->unk_1C2 / 2))) {
                temp_r6 = partner->currentHp;
                if (BtlEnmAi_AttackCharacter(0xE3U, (void*)boss, boss->actor.position.x) != 0) {
                    temp_r1_4 = temp_r6 - partner->currentHp;
                    boss->actor.currentHp += temp_r1_4;
                    BtlPop_Num_Spawn((s32)(boss->sprite.sprite.bits_0_1), temp_r1_4, (void*)boss, 1);
                    BtlSe_PlayAtSubX(0x1A8, boss->actor.position.x);
                }
            }
            temp_r1_5 = boss->unk_1C0;
            if ((s32)temp_r1_5 < (s32)(boss->unk_1C2)) {
                boss->unk_1C0 = (s16)(temp_r1_5 + 1);
                return;
            }
            boss->actor.flags &= ~0x10;
            boss->unk_1C2 = 0x1E;
            func_ov018_020f2e48((void*)boss, func_ov018_020f34ec);
            return;
        case 5:
            if (boss->unk_1C0 == 0) {
                boss->flags18C = (u16)(boss->flags18C | 1);
            }
            temp_r1_6 = boss->unk_1C0;
            if ((s32)temp_r1_6 < 0xA) {
                boss->unk_1C0 = (s16)(temp_r1_6 + 1);
                return;
            }
            boss->unk_1C0 = 0;
            boss->unk_1C4 = (s16)(boss->unk_1C4 + 1);
            return;
        case 6:
            if (boss->unk_1C0 == 0) {
                func_ov018_020f2d90((void*)boss, 0xDU, 0);
                boss->flags18C         = (u16)(boss->flags18C | 1);
                boss->actor.position.x = boss->homeX + boss->unk_1EC;
                boss->actor.position.y = boss->homeY + boss->unk_1F0;
                boss->actor.position.z = boss->homeZ + boss->unk_1F4;
                boss->homeX            = (s32)boss->actor.position.x;
                boss->homeY            = (s32)boss->actor.position.y;
                boss->homeZ            = (s32)boss->actor.position.z;
                boss->unk_1C2          = 5;
                func_ov003_020cb0b4((void*)boss, (void*)&boss->unk_1EC, 0);
                BtlSe_PlayAtSubX(0x1A7, boss->actor.position.x);
            }
            temp_r2_2 = boss->unk_1C0;
            if ((s32)temp_r2_2 < (s32)(boss->unk_1C2)) {
                boss->unk_1C0 = (s16)(temp_r2_2 + 1);
                return;
            }
            boss->actor.flags &= ~0x10;
            boss->flags18C = (u16)(boss->flags18C & ~1);
            BtlEnmAi_ReleaseSubAttackSlot((void*)boss);
            func_ov018_020f2e48((void*)boss, func_ov018_020f3284);
            return;
    }
}

void func_ov018_020f3be8(Boss00Sml* boss) {
    s16          temp_r1;
    s16          temp_r2;
    s16          temp_r2_2;
    s16          temp_r3;
    s32          temp_r0;
    s32          temp_r0_2;
    BattleActor* partner;

    temp_r3 = boss->unk_1C4;
    partner = gBattle->partner;
    switch (temp_r3) {
        case 0:
            if (BtlEnmAi_UpdateFlash((void*)boss) != 0) {
                return;
            }
            boss->unk_1C0 = 0;
            boss->unk_1C4 = (s16)(boss->unk_1C4 + 1);
            return;
        case 1:
            if (boss->unk_1C0 == 0) {
                func_ov018_020f2d90((void*)boss, 0x10U, 1);
                BtlEnmAi_FacePartner((void*)boss);
                boss->unk_1C2 = 0x30;
                BtlSe_PlayAtSubX(0x1AB, boss->actor.position.x);
            }
            func_020265d4(&boss->actor.position.z, boss->homeZ - 0x10000, (u16)(boss->unk_1C2 - boss->unk_1C0));
            if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite) != 0) {
                boss->unk_1C0 = 0;
                boss->unk_1C4 = (s16)(boss->unk_1C4 + 1);
                return;
            }
            boss->unk_1C0 = (s16)(boss->unk_1C0 + 1);
            return;
        case 2:
            if (boss->unk_1C0 == 0) {
                func_ov018_020f2d90((void*)boss, 0x11U, 0);
                boss->unk_1E0 = (s32)(partner->position.x);
                boss->unk_1E4 = (s32)(partner->position.y);
                boss->unk_1E8 = (s32)(partner->position.z - 0x18000);
            }
            temp_r1 = boss->unk_1C0;
            if ((s32)temp_r1 <= 0x18) {
                boss->unk_1C0 = (s16)(temp_r1 + 1);
                return;
            }
            boss->unk_1C0 = 0;
            boss->unk_1C4 = (s16)(boss->unk_1C4 + 1);
            return;
        case 3:
            if (boss->unk_1C0 == 0) {
                func_ov018_020f2d90((void*)boss, 0x11U, 0);
                boss->unk_1D4 = (s32)boss->actor.position.x;
                boss->unk_1D8 = (s32)boss->actor.position.y;
                boss->unk_1DC = (s32)boss->actor.position.z;
                boss->unk_1C2 = 0xF;
                boss->unk_204 = 0;
                BtlSe_PlayAtSubX(0x1AC, boss->actor.position.x);
            }
            func_02026590(&boss->unk_1D4, boss->unk_1E0, (u16)(boss->unk_1C2 - boss->unk_1C0));
            func_02026590(&boss->unk_1D8, boss->unk_1E4, (u16)(boss->unk_1C2 - boss->unk_1C0));
            func_02026590(&boss->unk_1DC, boss->unk_1E8, (u16)(boss->unk_1C2 - boss->unk_1C0));
            boss->actor.position.x = boss->unk_1D4;
            boss->actor.position.y = boss->unk_1D8;
            boss->actor.position.z = boss->unk_1DC - (FX_SinIdx((u16)((0x8000 / boss->unk_1C2) * boss->unk_1C0)) * 8);
            if (boss->unk_204 == 0) {
                temp_r0       = BtlEnmAi_AttackAt(0xE2U, (void*)boss, boss->actor.position.x, boss->actor.position.y,
                                                  boss->actor.position.z);
                boss->unk_204 = temp_r0;
                if (temp_r0 == 1) {
                    BtlSe_PlayAtSubX(0x1A8, boss->actor.position.x);
                }
            }
            temp_r2 = boss->unk_1C0;
            if ((s32)temp_r2 < (s32)(boss->unk_1C2)) {
                boss->unk_1C0 = (s16)(temp_r2 + 1);
                return;
            }
            boss->unk_1C0 = 0;
            boss->unk_1C4 = (s16)(boss->unk_1C4 + 1);
            return;
        case 4:
            if (boss->unk_1C0 == 0) {
                func_ov018_020f2d90((void*)boss, 0x11U, 0);
                boss->unk_1D4 = (s32)boss->actor.position.x;
                boss->unk_1D8 = (s32)boss->actor.position.y;
                boss->unk_1DC = (s32)boss->actor.position.z;
                boss->unk_1E0 = (s32)(boss->homeX);
                boss->unk_1E4 = (s32)(boss->homeY);
                boss->unk_1E8 = (s32)(boss->homeZ + 0x10000);
                boss->unk_1C2 = 0xF;
            }
            func_02026590(&boss->unk_1D4, boss->unk_1E0, (u16)(boss->unk_1C2 - boss->unk_1C0));
            func_02026590(&boss->unk_1D8, boss->unk_1E4, (u16)(boss->unk_1C2 - boss->unk_1C0));
            func_02026590(&boss->unk_1DC, boss->unk_1E8, (u16)(boss->unk_1C2 - boss->unk_1C0));
            boss->actor.position.x = boss->unk_1D4;
            boss->actor.position.y = boss->unk_1D8;
            boss->actor.position.z = boss->unk_1DC + (FX_SinIdx((u16)((0x8000 / boss->unk_1C2) * boss->unk_1C0)) * 8);
            if (boss->unk_204 == 0) {
                temp_r0_2     = BtlEnmAi_AttackAt(0xE2U, (void*)boss, boss->actor.position.x, boss->actor.position.y,
                                                  boss->actor.position.z);
                boss->unk_204 = temp_r0_2;
                if (temp_r0_2 == 1) {
                    BtlSe_PlayAtSubX(0x1A8, boss->actor.position.x);
                }
            }
            temp_r2_2 = boss->unk_1C0;
            if ((s32)temp_r2_2 < (s32)(boss->unk_1C2)) {
                boss->unk_1C0 = (s16)(temp_r2_2 + 1);
                return;
            }
            boss->unk_1C0 = 0;
            boss->unk_1C4 = (s16)(boss->unk_1C4 + 1);
            return;
        case 5:
            if (boss->unk_1C0 == 0) {
                func_ov018_020f2d90((void*)boss, 0x12U, 1);
                boss->unk_1C2 = 0x1E;
            }
            func_020265d4(&boss->actor.position.z, boss->homeZ, (u16)(boss->unk_1C2 - boss->unk_1C0));
            if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite) != 0) {
                BtlEnmAi_ReleaseSubAttackSlot((void*)boss);
                func_ov018_020f2e48((void*)boss, func_ov018_020f3284);
                return;
            }
            boss->unk_1C0 = (s16)(boss->unk_1C0 + 1);
            return;
    }
}

void func_ov018_020f40f0(Boss00Sml* boss) {
    f32 var_r0;
    s16 temp_r2;
    s32 var_r1;

    if (boss->unk_1C0 == 0) {
        boss->actor.flags |= 0x10;
        func_ov018_020f2d90((void*)boss, 4U, 0);
        boss->unk_1C2 = 0x1E;
        if (RNG_Next(2U) != 0) {
            var_r1 = -0x40000;
        } else {
            var_r1 = 0x140000;
        }
        boss->homeX = var_r1;
        if ((s32)(RNG_Next(0x12CU) - 0x100) > 0) {
            var_r0 = 0.5f + (f32)((RNG_Next(0x12CU) - 0x100) << 0xC);
        } else {
            var_r0 = (f32)((RNG_Next(0x12CU) - 0x100) << 0xC) - 0.5f;
        }
        boss->homeZ = (s32)var_r0;
    }
    func_02026590(&boss->actor.position.x, boss->homeX, (u16)(boss->unk_1C2 - boss->unk_1C0));
    func_02026590(&boss->actor.position.z, boss->homeZ, (u16)(boss->unk_1C2 - boss->unk_1C0));
    temp_r2 = boss->unk_1C0;
    if ((s32)temp_r2 < (s32)(boss->unk_1C2)) {
        boss->unk_1C0 = (s16)(temp_r2 + 1);
        return;
    }
    boss->flags18C = (u16)(boss->flags18C | 0x1000);
    boss->unk_1CC  = BtlEnmAi_DefeatSub((void*)boss);
}

void func_ov018_020f4220(Boss00Sml* boss) {
    Boss00AttackSpawn spawn;

    f32 var_r0;
    f32 var_r0_2;
    s16 temp_r1;
    s16 var_r1;

    boss->unk_1D0  = 0;
    boss->flags18C = (u16)(boss->flags18C & ~1);
    boss->actor.flags &= ~0x80000000;
    if (boss->unk_1C0 == 0) {
        if (boss->flags18C & 0x300) {
            func_ov018_020f2d90((void*)boss, (u16)((s32*)(void*)((const u8*)data_ov018_020fec68))[*(s16*)&boss->unk_1C6], 1);
            if (RNG_Next(0xAU) == 0) {
                if ((s32)(RNG_Next(0x10U) - 8) > 0) {
                    var_r0 = 0.5f + (f32)((RNG_Next(0x10U) - 8) << 0xC);
                } else {
                    var_r0 = (f32)((RNG_Next(0x10U) - 8) << 0xC) - 0.5f;
                }
                spawn.position.x = boss->actor.position.x + (s32)var_r0;
                spawn.position.y = boss->actor.position.y;
                if ((s32)(RNG_Next(0x10U) - 8) > 0) {
                    var_r0_2 = 0.5f + (f32)((RNG_Next(0x10U) - 8) << 0xC);
                } else {
                    var_r0_2 = (f32)((RNG_Next(0x10U) - 8) << 0xC) - 0.5f;
                }
                spawn.position.z = boss->actor.position.z + (s32)var_r0_2;
                if ((s32)boss->actor.position.x < (s32)((gBattle->stages[1].width / 2))) {
                    var_r1 = 1;
                } else {
                    var_r1 = 0;
                }
                spawn.direction = var_r1;
                spawn.unk_0E    = RNG_Next(2U) + 1;
                EasyTask_CreateTask(&gBattle->subPool, &data_ov018_020ff2c0, NULL, 0, NULL, &spawn);
            }
            BtlSe_PlayAtSubX(0x1A9, boss->actor.position.x);
        } else {
            func_ov018_020f2d90((void*)boss, 5U, 1);
        }
    }
    if (!(boss->flags18C & 0x300)) {
        func_02026590(&boss->actor.position.x, boss->homeX, (u16)(0xA - boss->unk_1C0));
        func_02026590(&boss->actor.position.y, boss->homeY, (u16)(0xA - boss->unk_1C0));
        func_02026590(&boss->actor.position.z, -0x28000, (u16)(0xA - boss->unk_1C0));
        BtlEnmAi_FacePartner((void*)boss);
    }
    if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite) != 0) {
        if (boss->flags18C & 0x300) {
            func_ov018_020f2d90((void*)boss, (u16)((s32*)(void*)((const u8*)data_ov018_020fec74))[*(s16*)&boss->unk_1C6], 0);
            func_ov018_020f2e48((void*)boss, func_ov018_020f339c);
            return;
        }
        temp_r1 = boss->unk_1C4;
        if ((s32)temp_r1 < 2) {
            boss->unk_1C4 = (s16)(temp_r1 + 1);
            func_ov018_020f2d90((void*)boss, (u16)(boss->unk_1C4 + 5), 1);
            return;
        }
        func_ov018_020f2e48((void*)boss, func_ov018_020f3284);
        return;
    }
    boss->unk_1C0 = (s16)(boss->unk_1C0 + 1);
}

void func_ov018_020f4520(Boss00Sml* boss) {
    u16 temp_r0;

    if (boss->unk_1C0 == 0) {
        temp_r0 = boss->flags18C;
        if (temp_r0 & 0x100) {
            data_ov018_020ff644 -= 1;
        } else if (temp_r0 & 0x200) {
            data_ov018_020ff640 -= 1;
        } else if (temp_r0 & 0x400) {
            data_ov018_020ff642 -= 1;
        }
        boss->unk_1C0 = (s16)(boss->unk_1C0 + 1);
    }
    if (BtlEnmAi_UpdateSubDefeat((void*)boss) == 0) {
        boss->unk_1CC = 0;
    }
}

void func_ov018_020f45c0(Boss00Sml* boss) {

    if (boss->unk_1C0 == 0) {
        switch ((s32)(BtlCutIn_GetSpecialKind())) {
            case 1:
                func_ov018_020f2d90((void*)boss, 3U, 0);
                break;
            case 2:
                func_ov018_020f2d90((void*)boss, 8U, 0);
                break;
            default:
                func_ov018_020f2d90((void*)boss, 3U, 0);
                break;
        }
    }
    if (BtlEnmAi_UpdateSpecialWait((void*)boss, 1, 3) == 0) {
        func_ov018_020f2e48((void*)boss, func_ov018_020f3284);
        return;
    }
    boss->unk_1C0 = (s16)(boss->unk_1C0 + 1);
}

s32 func_ov018_020f4668(TaskPool* pool, Task* task, void* args) {
    f32        var_r0_2;
    f32        var_r0_3;
    f32        var_r0_4;
    s32        var_r0;
    Boss00Sml* boss;

    boss = task->data;
    MI_CpuSet((void*)boss, 0U, 0x208U);
    BtlEnmMgr_InitActor((void*)boss, (void*)args);
    if ((s32)(boss->actor.position.x) < (s32)((BattleActor*)gBattle->partner)->position.x) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    boss->actor.isFlipped = var_r0;
    boss->unk_1CC         = 1;
    boss->unk_1D0         = 0;
    if (RNG_Next((u32)((s32)(gBattle->stages[1].width * 2) >> 0xC)) != 0) {
        var_r0_2 = 0.5f + (f32)(RNG_Next((u32)((s32)(gBattle->stages[1].width * 2) >> 0xC)) << 0xC);
    } else {
        var_r0_2 = (f32)(RNG_Next((u32)((s32)(gBattle->stages[1].width * 2) >> 0xC)) << 0xC) - 0.5f;
    }
    boss->actor.position.x = (s32)((s32)var_r0_2 - ((gBattle->stages[1].width / 2)));
    if (RNG_Next((u32)((s32)(gBattle->stages[1].height * 2) >> 0xC)) != 0) {
        var_r0_3 = 0.5f + (f32)(RNG_Next((u32)((s32)(gBattle->stages[1].height * 2) >> 0xC)) << 0xC);
    } else {
        var_r0_3 = (f32)(RNG_Next((u32)((s32)(gBattle->stages[1].height * 2) >> 0xC)) << 0xC) - 0.5f;
    }
    boss->actor.position.y = (s32)((s32)var_r0_3 - ((gBattle->stages[1].height / 2)));
    if ((s32)(RNG_Next(0x80U) - 0x100) > 0) {
        var_r0_4 = 0.5f + (f32)((RNG_Next(0x80U) - 0x100) << 0xC);
    } else {
        var_r0_4 = (f32)((RNG_Next(0x80U) - 0x100) << 0xC) - 0.5f;
    }
    boss->actor.position.z = (s32)var_r0_4;
    BtlSprite_LoadDirect(1, (void*)&boss->sprite, &data_ov018_020fec90[boss->spriteIndex], 7, 9U, 8U, 0x13U, 1U);
    if (boss->actor.isFlipped == 1) {
        BtlSprite_SetFlip((void*)&boss->sprite, 1);
    }
    BtlHit_LoadSparkForActor(1, (void*)&boss->subSprite, (void*)boss);
    BtlEnmAi_AddToSubList((void*)boss);
    func_ov018_020f2e48((void*)((BattleActor*)boss), func_ov018_020f2e70);
    return 1;
}

s32 func_ov018_020f48f4(TaskPool* pool, Task* task, void* args) {
    const Boss00SmlSplArgs* params = args;
    Boss00AttackSpawn       spawn;

    f32        var_r0_2;
    f32        var_r0_3;
    f32        var_r0_4;
    s16        temp_ip;
    s16        temp_r0_3;
    s16        var_r0_5;
    s32        var_r0;
    u32        temp_r2;
    u32        temp_r3;
    Boss00Sml* boss;

    boss = task->data;
    MI_CpuSet((void*)boss, 0U, 0x208U);
    BtlEnmMgr_InitActor((void*)boss, (void*)args);
    boss->actor.position.x = (s32)(params->spawn.x + ((gBattle->stages[1].width / 2)));
    boss->actor.position.y = (s32)(params->spawn.y + 0xC0000);
    boss->actor.position.z = (s32)params->spawn.z;
    boss->homeX            = (s32)params->unk_14;
    boss->homeY            = (s32)params->unk_18;
    boss->homeZ            = (s32)params->unk_1C;
    if ((s32)(boss->homeX) < (s32)((gBattle->stages[1].width / 2))) {
        boss->actor.isFlipped = 0;
    } else {
        boss->actor.isFlipped = 1;
    }
    boss->flags18C = (u16)params->unk_20;
    boss->unk_1CC  = 1;
    boss->unk_1D0  = 0;
    temp_ip        = params->unk_22;
    temp_r2        = (u32)temp_ip >> 0x1F;
    boss->unk_1C2  = (s16)(temp_ip - (((s32)temp_ip % 2)));
    if ((s32)(RNG_Next(0x20U) - 0x10) > 0) {
        var_r0_2 = 0.5f + (f32)((RNG_Next(0x20U) - 0x10) << 0xC);
    } else {
        var_r0_2 = (f32)((RNG_Next(0x20U) - 0x10) << 0xC) - 0.5f;
    }
    spawn.position.x = gBattle->stages[0].viewX + (params->spawn.x + (s32)var_r0_2);
    if ((s32)(RNG_Next(0x10U) - 8) > 0) {
        var_r0_3 = 0.5f + (f32)((RNG_Next(0x10U) - 8) << 0xC);
    } else {
        var_r0_3 = (f32)((RNG_Next(0x10U) - 8) << 0xC) - 0.5f;
    }
    spawn.position.y = params->spawn.y + (s32)var_r0_3;
    if ((s32)(RNG_Next(0x20U) - 0x10) > 0) {
        var_r0_4 = 0.5f + (f32)((RNG_Next(0x20U) - 0x10) << 0xC);
    } else {
        var_r0_4 = (f32)((RNG_Next(0x20U) - 0x10) << 0xC) - 0.5f;
    }
    spawn.position.z = params->spawn.z + (s32)var_r0_4;
    if (boss->actor.isFlipped == 1) {
        var_r0_5 = 1;
    } else {
        var_r0_5 = 0;
    }
    spawn.direction = var_r0_5;
    temp_r0_3       = params->unk_22;
    temp_r3         = (u32)temp_r0_3 >> 0x1F;
    spawn.unk_0E    = ((temp_r0_3 / 2)) + ((s32)temp_r0_3 % 2);
    EasyTask_CreateTask((void*)&gBattle->mainPool, &data_ov018_020fed80, NULL, 0, NULL, &spawn);
    boss->actor.flags |= 0x10;
    BtlSprite_LoadDirect(1, (void*)&boss->sprite, &data_ov018_020fec90[boss->spriteIndex], 7, 9U, 8U, 0x13U, 0U);
    if (boss->actor.isFlipped == 1) {
        BtlSprite_SetFlip((void*)&boss->sprite, 1);
    }
    BtlHit_LoadSparkForActor(1, (void*)&boss->subSprite, (void*)boss);
    BtlEnmAi_AddToSubList((void*)boss);
    func_ov018_020f2ce0((void*)((BattleActor*)boss));
    func_ov018_020f2e48((void*)((BattleActor*)boss), func_ov018_020f309c);
    return 1;
}

s32 func_ov018_020f4bf0(TaskPool* pool, Task* task, void* args) {
    Boss00SmlCallback temp_r1;
    Boss00SmlCallback temp_r1_2;
    s32               temp_r0_3;
    u16               temp_r0_2;
    u16               temp_r2;
    Boss00Sml*        boss;

    boss = task->data;
    if (gBattle->flags & 2) {
        temp_r1 = boss->unk_1C8;
        if ((temp_r1 != func_ov018_020f309c) && (temp_r1 != func_ov018_020f40f0)) {
            goto block_5;
        }
        BtlActor_PopPendingCommand((void*)&boss->actor);
        return 1;
    }
block_5:
    switch (BtlActor_PopPendingCommand((void*)&boss->actor)) {
        case 1:
            if (!(boss->actor.flags & 0x10)) {
                func_ov018_020f2e48((void*)&boss->actor, func_ov018_020f4220);
            }
            break;
        case 3:
            func_ov018_020f2e48((void*)&boss->actor, func_ov018_020f4520);
            break;
        case 6:
            if (!(boss->flags18C & 0x300)) {
                func_ov018_020f2e48((void*)&boss->actor, func_ov018_020f45c0);
            }
            break;
    }
    temp_r2 = boss->flags18C;
    if ((temp_r2 & 0x800) && !(data_ov018_020ff646 & 0x10)) {
        boss->flags18C = (u16)(temp_r2 & ~0x800);
    }
    if (data_ov018_020ff646 & 0x10) {
        temp_r0_2 = boss->flags18C;
        if (!(temp_r0_2 & 0x800)) {
            boss->flags18C = (u16)(temp_r0_2 | 0x800);
            func_ov018_020f2e48((void*)&boss->actor, func_ov018_020f40f0);
        }
    }
    if ((data_ov018_020ff648[0] == 3) && !(boss->actor.flags & 4) && (boss->unk_1C8 != func_ov018_020f40f0)) {
        func_ov018_020f2e48((void*)&boss->actor, func_ov018_020f40f0);
    }
    temp_r0_3     = boss->unk_1D0 + 0x100;
    boss->unk_1D0 = temp_r0_3;
    if (temp_r0_3 > 0x1000) {
        boss->unk_1D0 = -0x1000;
    }
    temp_r1_2 = boss->unk_1C8;
    if (temp_r1_2 != NULL) {
        temp_r1_2(boss);
    }
    BtlActor_UpdateEffects(1, (void*)&boss->actor);
    BtlSprite_Update((void*)&boss->sprite);
    BtlSprite_Update((void*)&boss->subSprite);
    return (boss->unk_1CC);
}

s32 func_ov018_020f4da4(TaskPool* pool, Task* task, void* args) {
    struct {
        s16 y;
        s16 x;
    } screen;

    Boss00SmlCallback temp_r1;
    Boss00Sml*        boss;

    boss = task->data;
    if (gBattle->flags & 2) {
        temp_r1 = boss->unk_1C8;
        if ((temp_r1 != func_ov018_020f309c) && (temp_r1 != func_ov018_020f40f0)) {
            goto block_5;
        }
        return 1;
    }
block_5:
    if (!(boss->flags18C & 1)) {
        BtlStage_WorldToScreen(1, &screen.x, &screen.y, boss->actor.position.x, boss->actor.position.y,
                               boss->actor.position.z);
        BtlSprite_SetPosition((void*)&boss->sprite, (s32)screen.x, (s32)screen.y);
        if (boss->flags18C & 0x300) {
            BtlSprite_SetSortKey((void*)&boss->sprite, 0x7FFFEFFF);
        } else {
            BtlSprite_SetSortKey((void*)&boss->sprite, 0x7FFFFFFF - boss->actor.position.y);
        }
        BtlSprite_Render((void*)&boss->sprite);
        boss->actor.screenX = screen.x;
        boss->actor.screenY = screen.y;
        BtlHit_DrawSparkOnActor((void*)&boss->subSprite, (void*)boss);
    }
    return 1;
}

const TaskStages data_ov018_020feca0 = {
    func_ov018_020f48f4,
    func_ov018_020f4bf0,
    func_ov018_020f4da4,
    func_ov018_020f4ea0,
};

const BattleSpriteDesc data_ov018_020fecb0 = {&data_ov018_020fec90[0], (const BattleSpriteAnim*)&data_ov018_020fecd0, 4, 0x13,
                                              0x40};

const BattleSpriteDesc data_ov018_020fecc0 = {&data_ov018_020fec98, (const BattleSpriteAnim*)&data_ov018_020fecd0, 4, 0x13,
                                              0x40};

const BattleSpriteDesc* data_ov018_020ff42c[2] = {
    &data_ov018_020fecb0,
    &data_ov018_020fecc0,
};

char data_ov018_020ff434[20] = "Task_Boss00Sml_RG";

s32 func_ov018_020f4ea0(TaskPool* pool, Task* task, void* args) {
    Boss00Sml* boss;

    boss = task->data;
    BtlEnmAi_RemoveFromSubList((void*)boss);
    BtlSprite_SetPaletteMode((void*)&boss->sprite, 0);
    BtlSprite_Release((void*)&boss->sprite);
    BtlSprite_Release((void*)&boss->subSprite);
    return 1;
}

s32 func_ov018_020f4ed4(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov018_020fec80;
    return stages.iter[arg3](pool, task, arg2);
}

const u8 data_ov018_020fecd0[2] = {0x01, 0x00};

const u8 data_ov018_020fecd2[2] = {0x03, 0x00};

const u8 data_ov018_020fecd4[2] = {0x02, 0x00};

const u8 data_ov018_020fecd6[146] = {
    0x00, 0x00, 0x01, 0x00, 0x03, 0x00, 0x02, 0x00, 0x01, 0x00, 0x01, 0x00, 0x03, 0x00, 0x02, 0x00, 0x02, 0x00, 0x07,
    0x00, 0x09, 0x00, 0x08, 0x00, 0x01, 0x00, 0x07, 0x00, 0x09, 0x00, 0x08, 0x00, 0x00, 0x00, 0x0A, 0x00, 0x0C, 0x00,
    0x0B, 0x00, 0x00, 0x00, 0x0A, 0x00, 0x0C, 0x00, 0x0B, 0x00, 0x01, 0x00, 0x0A, 0x00, 0x0C, 0x00, 0x0B, 0x00, 0x02,
    0x00, 0x0A, 0x00, 0x0C, 0x00, 0x0B, 0x00, 0x03, 0x00, 0x0A, 0x00, 0x0C, 0x00, 0x0B, 0x00, 0x04, 0x00, 0x01, 0x00,
    0x03, 0x00, 0x02, 0x00, 0x03, 0x00, 0x01, 0x00, 0x03, 0x00, 0x02, 0x00, 0x04, 0x00, 0x01, 0x00, 0x03, 0x00, 0x02,
    0x00, 0x05, 0x00, 0x0D, 0x00, 0x0F, 0x00, 0x0E, 0x00, 0x00, 0x00, 0x0D, 0x00, 0x0F, 0x00, 0x0E, 0x00, 0x01, 0x00,
    0x0D, 0x00, 0x0F, 0x00, 0x0E, 0x00, 0x02, 0x00, 0x10, 0x00, 0x12, 0x00, 0x11, 0x00, 0x00, 0x00, 0x10, 0x00, 0x12,
    0x00, 0x11, 0x00, 0x01, 0x00, 0x10, 0x00, 0x12, 0x00, 0x11, 0x00, 0x02, 0x00,
};

const TaskHandle data_ov018_020fed74 = {data_ov018_020ff448, func_ov018_020f4f1c, 0x208};

const TaskHandle data_ov018_020fed68 = {data_ov018_020ff434, func_ov018_020f4ed4, 0x208};

char data_ov018_020ff448[24] = "Task_Boss00Sml_RG_Spl";

char data_ov018_020ff460[28] = "Apl_Mor/Grp_Boss00s_0.bin";

char data_ov018_020ff47c[28] = "Apl_Mor/Grp_Boss00sa_0.bin";

s32 func_ov018_020f4f1c(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov018_020feca0;
    return stages.iter[arg3](pool, task, arg2);
}
