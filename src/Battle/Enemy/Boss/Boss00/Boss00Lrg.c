#include "Battle/Enemy/Boss/Boss00.h"

const TaskStages data_ov018_020fedb0 = {
    func_ov018_020fa924,
    func_ov018_020faa78,
    func_ov018_020faf00,
    func_ov018_020fafe4,
};

const BattleSpriteDesc data_ov018_020fedc0 = {&data_ov018_020fedf0, data_ov018_020feee4, 0, 5, 0x222};

const BattleSpriteDesc data_ov018_020fedd0 = {&data_ov018_020fedf0, data_ov018_020feee4, 0, 4, 0x222};

const BattleSpriteDesc data_ov018_020fede0 = {&data_ov018_020fedf8, data_ov018_020feee4, 0x40, 4, 0x40};

const BinIdentifier data_ov018_020fedf0 = {3, data_ov018_020ff4c8};

const BinIdentifier data_ov018_020fedf8 = {3, data_ov018_020ff4e0};

const BinIdentifier data_ov018_020fee00 = {3, data_ov018_020ff4fc};

const u8 data_ov018_020fee08[2][6][7] = {
    {
     {120, 0, 15, 85, 0, 20, 0},
     {120, 40, 20, 80, 0, 0, 0},
     {100, 40, 20, 80, 0, 0, 0},
     {80, 40, 20, 80, 0, 0, 30},
     {0, 0, 0, 0, 0, 0, 0},
     {0, 0, 0, 0, 0, 0, 0},
     },
    {
     {120, 0, 15, 85, 0, 20, 0},
     {120, 40, 25, 60, 0, 35, 0},
     {100, 40, 20, 30, 40, 30, 0},
     {80, 40, 20, 35, 30, 35, 40},
     {0, 0, 0, 0, 0, 0, 0},
     {0, 0, 0, 0, 0, 0, 0},
     },
};

const u32 data_ov018_020fee5c[34] = {
    0x00020001, 0x00010003, 0x00030002, 0x00050004, 0x00060005, 0x00080007, 0x000A0009, 0x000C000B, 0x000D000C,
    0x000F000E, 0x00130010, 0x00130013, 0x00140014, 0x00160015, 0x00180017, 0x001A0019, 0x001B0019, 0x001D001C,
    0x001F001E, 0x00210020, 0x00230022, 0x00230024, 0x00230024, 0x00260025, 0x00280027, 0x002A0029, 0x002C002B,
    0x002E002D, 0x0030002F, 0x00320031, 0x00340033, 0x00360035, 0x00000000, 0x00000000,
};

const BattleSpriteAnim data_ov018_020feee4[68] = {
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 1},
    {1, 3, 2, 1},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 2},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 1},
    {1, 3, 2, 2},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 2},
    {1, 3, 2, 1},
    {1, 3, 2, 2},
};

u32 data_ov018_020ff4ac[1] = {
    0x00000001,
};

u32 data_ov018_020ff4b0[2] = {
    (u32)&data_ov018_020fedc0,
    (u32)&data_ov018_020fedd0,
};

char data_ov018_020ff4b8[16] = "Tsk_Boss00Lrg";

char data_ov018_020ff4c8[24] = "Apl_Mor/Grp_Boss00b.bin";

char data_ov018_020ff4e0[28] = "Apl_Mor/Grp_Boss00f_0.bin";

char data_ov018_020ff4fc[28] = "Apl_Mor/Grp_Boss00b_EFF.bin";

void func_ov018_020f56ec(Boss00Lrg* boss) {
    BtlSprite_LoadDirect(0, (void*)&boss->sprite_1C0, &data_ov018_020fec90[boss->spriteIndex], 7, 9U, 8U, 0x13U, 1U);
}

void func_ov018_020f573c(Boss00Lrg* boss) {
    BtlSprite_Release((void*)&boss->sprite_1C0);
}

s32 func_ov018_020f574c(Boss00Lrg* boss, u32 arg1, s32 arg2) {
    s32 local20;
    s32 local1C;
    s32 local18;

    BattleSprite*           temp_r0;
    const BattleSpriteDesc* var_r9;
    s16                     temp_r4;
    s32                     temp_r5;
    s32                     var_r0;
    s32                     var_r11;
    s32                     var_r6;
    s32                     var_r8;
    u16                     var_r10;
    BattleEnemyParams*      temp_r8;

    local18 = arg2;
    temp_r8 = BtlEnmMgr_GetParams((void*)boss);
    temp_r5 = boss->flags18C & 0x100;
    temp_r4 = ((s16*)(void*)((const u8*)data_ov018_020fee5c))[arg1];
    if (arg1 < 0x40U) {
        var_r9  = BtlEnmMgr_GetSpriteDesc((void*)boss);
        local20 = (s32)(temp_r8->collisionRadius);
        var_r11 = 0;
        if (temp_r5 != 0) {
            var_r10 = 6;
        } else {
            var_r10 = var_r9->paletteEntry;
        }
        local1C = (s32)(temp_r8->collisionHeight);
        var_r8  = 2;
    } else {
        var_r9  = &data_ov018_020fede0;
        local20 = 0x10;
        local1C = 0x10;
        var_r11 = 1;
        var_r10 = 4;
        var_r8  = 0;
    }
    if (boss->unk_26C == temp_r4) {
        var_r6 = BtlSprite_SetAnimFromTable((void*)&boss->sprite.sprite, (u16)arg1, local18);
        if (boss->unk_270 != temp_r5) {
            BtlSprite_SetPaletteSource((void*)&boss->sprite.sprite, (s32)var_r10);
        }
    } else {
        BtlCollision_Remove((void*)&boss->collider);
        BtlCollision_Add((void*)&boss->collider, 1, local20, local1C);
        if (boss->sprite.flags & 1) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        boss->actor.isFlipped = var_r0;
        BtlSprite_Release((void*)&boss->sprite.sprite);
        BtlEnmMgr_LoadSprite(0, (void*)&boss->sprite.sprite,
                             &((BinIdentifier*)(void*)((const u8*)(&data_ov018_020fedf0)))[var_r11],
                             (const u8*)data_ov018_020feee4, (u16)arg1, (u16)(s32)var_r10, (u16)(s32)var_r9->charTiles, 2,
                             (u16)var_r8, (s16)(s32)temp_r4);
        var_r6  = BtlSprite_SetAnimFromTable((void*)&boss->sprite.sprite, (u16)arg1, local18);
        temp_r0 = &boss->sprite;
        if (boss->actor.isFlipped == 1) {
            BtlSprite_SetFlip((void*)temp_r0, 1);
        } else {
            BtlSprite_SetFlip((void*)temp_r0, 0);
        }
    }
    boss->unk_26C = (u16)temp_r4;
    boss->unk_270 = temp_r5;
    return var_r6;
}

void func_ov018_020f58e4(Boss00Lrg* boss, s16 arg1) {
    boss->unk_230 = arg1;
    func_ov018_020f574c((void*)boss, (u32)arg1, 1);
}

void func_ov018_020f58fc(Boss00Lrg* boss, s16 arg1, s32 arg2, s32 arg3) {
    s16 temp_r1;

    if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite.sprite) == 0) {
        return;
    }
    temp_r1 = boss->unk_230;
    if ((s32)temp_r1 < arg2) {
        boss->unk_230 = (s16)(temp_r1 + 1);
        func_ov018_020f574c((void*)boss, (u32)(u16)(boss->unk_230), 1);
        return;
    }
    if (arg3 != 0) {
        return;
    }
    boss->unk_230 = arg1;
    func_ov018_020f574c((void*)boss, (u32)(u16)(boss->unk_230), 1);
}

s32 func_ov018_020f596c(Boss00Lrg* boss, s32 arg1) {
    if ((boss->unk_230 == arg1) && (SpriteMgr_IsAnimationFinished((void*)&boss->sprite.sprite) != 0)) {
        return 1;
    }
    return 0;
}

void func_ov018_020f599c(Boss00Lrg* boss) {
    s32 temp_lr_2;
    s32 temp_r0;
    s32 temp_r5;

    temp_r5 = boss->unk_228 - (0x52 * ((boss->unk_228 / 82)));
    if (temp_r5 < 0xE) {
        func_ov018_020f574c((void*)boss, 0U, 1);
    } else if (temp_r5 < 0x18) {
        func_ov018_020f574c((void*)boss, 1U, 1);
    } else if (temp_r5 < 0x2A) {
        func_ov018_020f574c((void*)boss, 2U, 1);
    } else if (temp_r5 < 0x33) {
        func_ov018_020f574c((void*)boss, 3U, 1);
    } else if (temp_r5 < 0x3F) {
        func_ov018_020f574c((void*)boss, 4U, 1);
    } else {
        func_ov018_020f574c((void*)boss, 5U, 1);
    }
    if ((boss->unk_228 - (0x52 * ((boss->unk_228 / 82)))) == 0xE) {
        BtlSe_PlayAtMainX(0x1B2, boss->actor.position.x);
    }
    if ((boss->unk_228 - (0x52 * ((boss->unk_228 / 82)))) == 0x33) {
        BtlSe_PlayAtMainX(0x1B2, boss->actor.position.x);
    }
    boss->unk_228 = (s16)(boss->unk_228 + 1);
    temp_r0       = boss->unk_250 + 0x199;
    boss->unk_250 = temp_r0;
    if (temp_r0 > 0x2000) {
        boss->unk_250 = 0x2000;
    }
    temp_lr_2 = boss->unk_228 - (0x52 * ((boss->unk_228 / 82)));
    if ((temp_lr_2 != 0xE) && (temp_lr_2 != 0x33)) {

    } else {
        boss->unk_250 = (s32)(0 - boss->unk_250);
    }
    if ((s32)boss->actor.position.z > -0x10000) {
        boss->unk_250 = -0x2000;
        boss->unk_228 = 0xE;
    }
    boss->actor.position.z += boss->unk_250;
}

void func_ov018_020f5b54(Boss00Lrg* boss, s32 x, s32 y, s32 z, s32 arg4, s32 arg5, s32 arg6, u16 arg7, s16 arg8) {
    Boss00SmlSplArgs args;

    args.spawn.group              = 0x20;
    args.spawn.x                  = x;
    args.spawn.y                  = y;
    args.unk_22                   = arg8;
    args.spawn.sprite             = boss->spriteIndex;
    args.spawn.spawnFlags.bits.b0 = 0;
    args.spawn.z                  = z;
    args.unk_14                   = arg4;
    args.unk_18                   = arg5;
    args.unk_1C                   = arg6;
    args.unk_20                   = arg7;
    EasyTask_CreateTask(&gBattle->mainPool, &data_ov018_020fed74, NULL, 0, NULL, &args);
}

void func_ov018_020f5be8(Boss00Lrg* boss, s32 arg1, s32 arg2, s32 arg3) {
    f32 var_r0_3;
    f32 var_r0_5;
    s32 temp_r8;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_4;
    s32 var_r7;
    s32 var_r7_2;
    s32 var_r7_3;

    if (RNG_Next(2U) != 0) {
        var_r0 = -0x20;
    } else {
        var_r0 = -0x60;
    }
    if (var_r0 > 0) {
        if (RNG_Next(2U) != 0) {
            var_r0_2 = -0x20;
        } else {
            var_r0_2 = -0x60;
        }
        var_r0_3 = 0.5f + (f32)(var_r0_2 << 0xC);
    } else {
        if (RNG_Next(2U) != 0) {
            var_r0_4 = -0x20;
        } else {
            var_r0_4 = -0x60;
        }
        var_r0_3 = (f32)(var_r0_4 << 0xC) - 0.5f;
    }
    temp_r8 = RNG_Next(0x11U) - 8;
    if (arg3 != 0) {
        var_r7 = -1;
    } else {
        var_r7 = 1;
    }
    if ((s32)(var_r7 * (RNG_Next(0x40U) + 0x19)) > 0) {
        if (arg3 != 0) {
            var_r7_2 = -1;
        } else {
            var_r7_2 = 1;
        }
        var_r0_5 = 0.5f + (f32)((var_r7_2 * (RNG_Next(0x40U) + 0x19)) << 0xC);
    } else {
        if (arg3 != 0) {
            var_r7_3 = -1;
        } else {
            var_r7_3 = 1;
        }
        var_r0_5 = (f32)((var_r7_3 * (RNG_Next(0x40U) + 0x19)) << 0xC) - 0.5f;
    }
    func_ov018_020f5b54((void*)boss, boss->actor.position.x - gBattle->stages[0].viewX, boss->actor.position.y,
                        boss->actor.position.z, (s32)var_r0_5 + ((gBattle->stages[1].width / 2)),
                        ((gBattle->stages[1].height / 2)) + (temp_r8 << 0xC), (s32)var_r0_3, (u16)arg1, (s16)arg2);
}

void func_ov018_020f5d6c(Boss00Lrg* boss, s32 arg1, s32 arg2, s32 arg3) {
    func_ov018_020f5be8((void*)boss, arg1, arg2, arg3);
    BtlSe_PlayAtMainX(0x1AF, boss->actor.position.x);
}

void func_ov018_020f5d8c(Boss00Lrg* boss, s32 arg1, s32 arg2, s32 arg3) {
    f32 var_r0_3;
    f32 var_r0_5;
    s32 temp_r8;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_4;
    s32 var_r7;
    s32 var_r7_2;
    s32 var_r7_3;

    if (RNG_Next(2U) != 0) {
        var_r0 = -0x20;
    } else {
        var_r0 = -0x60;
    }
    if (var_r0 > 0) {
        if (RNG_Next(2U) != 0) {
            var_r0_2 = -0x20;
        } else {
            var_r0_2 = -0x60;
        }
        var_r0_3 = 0.5f + (f32)(var_r0_2 << 0xC);
    } else {
        if (RNG_Next(2U) != 0) {
            var_r0_4 = -0x20;
        } else {
            var_r0_4 = -0x60;
        }
        var_r0_3 = (f32)(var_r0_4 << 0xC) - 0.5f;
    }
    temp_r8 = RNG_Next(0x11U) - 8;
    if (arg3 != 0) {
        var_r7 = -1;
    } else {
        var_r7 = 1;
    }
    if ((s32)(var_r7 * (RNG_Next(0x12U) + 0x5B)) > 0) {
        if (arg3 != 0) {
            var_r7_2 = -1;
        } else {
            var_r7_2 = 1;
        }
        var_r0_5 = 0.5f + (f32)((var_r7_2 * (RNG_Next(0x12U) + 0x5B)) << 0xC);
    } else {
        if (arg3 != 0) {
            var_r7_3 = -1;
        } else {
            var_r7_3 = 1;
        }
        var_r0_5 = (f32)((var_r7_3 * (RNG_Next(0x12U) + 0x5B)) << 0xC) - 0.5f;
    }
    func_ov018_020f5b54((void*)boss, boss->actor.position.x - gBattle->stages[0].viewX, boss->actor.position.y,
                        boss->actor.position.z, (s32)var_r0_5 + ((gBattle->stages[1].width / 2)),
                        (gBattle->stages[1].height / 2), (s32)var_r0_3 + (temp_r8 << 0xC), (u16)arg1, (s16)arg2);
}

void func_ov018_020f5f08(Boss00Lrg* boss, s32 arg1, s32 arg2, s32 arg3) {
    func_ov018_020f5d8c((void*)boss, arg1, arg2, arg3);
    BtlSe_PlayAtMainX(0x1AF, boss->actor.position.x);
}

void func_ov018_020f5f28(Boss00Lrg* boss) {
    boss->unk_22A = 0;
    data_ov018_020ff646 &= ~0xE0;
}

void func_ov018_020f5f4c(Boss00Lrg* boss, void (*arg1)(Boss00Lrg*)) {
    if ((boss->actor.flags & 4) && (arg1 != func_ov018_020f8b48)) {
        return;
    }
    BtlEnmAi_ResetState((void*)boss);
    boss->unk_23C = arg1;
    boss->unk_236 = 0;
    boss->unk_226 = 0;
    boss->unk_22C = 0;
    boss->unk_232 = 0;
}

void func_ov018_020f5f98(Boss00Lrg* boss, void (*arg1)(Boss00Lrg*)) {
    boss->unk_23C = arg1;
    boss->unk_236 = 0;
}

void func_ov018_020f5fac(Boss00Lrg* boss) {
    s16 temp_r2_2;

    switch (boss->unk_236) {
        case 0:
            if (boss->unk_226 == 0) {
                boss->unk_234 = 0x12C;
                boss->actor.flags |= 0x20;
                BtlCollision_SetDisabled((void*)&boss->collider, 1);
                boss->flags18C = (u16)(boss->flags18C | 0x1000);
                BtlEnmMgr_SpawnBossBar((void*)boss);
            }
            if (boss->unk_226 == 0x64) {
                BtlSe_Play(0x1AD);
            }
            temp_r2_2 = boss->unk_226;
            if ((s32)temp_r2_2 <= (s32)(boss->unk_234)) {
                boss->unk_226 = (s16)(temp_r2_2 + 1);
                return;
            }
            boss->unk_226 = 0;
            boss->unk_236 = (s16)(boss->unk_236 + 1);
            return;
        case 1:
            if (gBattle->state != 2) {
                return;
            }
            boss->flags18C = (u16)(boss->flags18C & ~0x1000);
            func_ov018_020f5f4c((void*)boss, func_ov018_020f6ac0);
            return;
    }
}

void func_ov018_020f60a0(Boss00Lrg* boss) {

    switch (boss->unk_238) {
        default:
            break;
        case 0:
            func_ov018_020f5f4c((void*)boss, func_ov018_020f6134);
            break;
        case 1:
        case 2:
        case 3:
            func_ov018_020f5f4c((void*)boss, func_ov018_020f6194);
            break;
        case 4:
            func_ov018_020f5f4c((void*)boss, func_ov018_020f637c);
            break;
        case 5:
            func_ov018_020f5f4c((void*)boss, func_ov018_020f6498);
            break;
    }
    if (boss->unk_238 == 4) {
        return;
    }
    boss->flags18C = (u16)(boss->flags18C & ~0x200);
}

void func_ov018_020f6134(Boss00Lrg* boss) {
    if (BtlEnmAi_RollAttack((void*)boss) != 0) {
        if ((u32)RNG_Next(0x64U) < 0xFU) {
            func_ov018_020f5f4c((void*)boss, func_ov018_020f6dac);
            return;
        }
        func_ov018_020f5f4c((void*)boss, func_ov018_020f8b70);
        return;
    }
    func_ov018_020f5f4c((void*)boss, func_ov018_020f6ac0);
}

void func_ov018_020f6194(Boss00Lrg* boss) {
    s16          var_r8;
    s32          temp_r0;
    s32          temp_r0_2;
    s32          temp_r0_3;
    s32          temp_r1;
    s32          temp_r1_3;
    s32          temp_r1_4;
    s32          var_r1;
    s32          var_r7;
    u16          temp_r2;
    u16          temp_r6;
    u32          var_r0;
    u8           temp_r1_2;
    BattleActor* mainActor;
    const u8*    weights;

    temp_r1   = boss->actor.position.x;
    mainActor = gBattle->player;
    var_r7    = temp_r1 - mainActor->position.x;
    temp_r0   = gBattle->stages[0].width;
    temp_r2   = boss->spriteIndex;
    if (var_r7 < 0) {
        var_r7 = 0 - var_r7;
    }
    var_r8 = (s16)((s32)(temp_r1 - ((temp_r0 / 2))) >> 0xC);
    if ((s32)var_r8 < 0) {
        var_r8 = 0 - var_r8;
    }
    weights = data_ov018_020fee08[temp_r2][boss->unk_238];
    if (temp_r2 != 0) {
        var_r0 = 0x78;
    } else {
        var_r0 = 0x64;
    }
    temp_r6 = RNG_Next(var_r0);
    if ((s32)RNG_Next((u32)weights[0]) < (s32)(boss->attackChance)) {
        func_ov018_020f5f4c((void*)boss, func_ov018_020f6ac0);
        if ((u32)var_r7 < 0x80000U) {
            temp_r1_2 = weights[2];
            if ((s32)temp_r6 < (s32)temp_r1_2) {
                func_ov018_020f5f4c((void*)boss, func_ov018_020f6dac);
            } else {
                temp_r1_3 = temp_r1_2 + weights[3];
                if ((s32)temp_r6 < temp_r1_3) {
                    func_ov018_020f5f4c((void*)boss, func_ov018_020f8b70);
                } else {
                    temp_r1_4 = weights[4] + temp_r1_3;
                    if ((s32)temp_r6 < temp_r1_4) {
                        func_ov018_020f5f4c((void*)boss, func_ov018_020f90d0);
                    } else if (((s32)temp_r6 < (s32)(weights[5] + temp_r1_4)) && ((u32)var_r7 > 0x30000U)) {
                        func_ov018_020f5f4c((void*)boss, func_ov018_020f9354);
                    }
                }
            }
        }
        if ((s32)var_r8 > 0x40) {
            if (((s32)var_r8 < 0xE0) && ((s32)temp_r6 < (s32)weights[1])) {
                func_ov018_020f5f4c((void*)boss, func_ov018_020f705c);
            }
        }
        temp_r0_2 = gBattle->stages[0].width;
        temp_r0_3 = temp_r0_2 + ((u32)temp_r0_2 >> 0x1F);
        var_r1    = mainActor->position.x - (temp_r0_3 >> 1);
        if (var_r1 < 0) {
            var_r1 = 0 - var_r1;
        }
        if ((var_r1 < (s32)((temp_r0_3 >> 1) - 0x40000)) && ((s32)temp_r6 < (s32)weights[6])) {
            func_ov018_020f5f4c((void*)boss, func_ov018_020fa50c);
        }
        if (boss->unk_244 == 0) {
            return;
        }
        func_ov018_020f5f4c((void*)boss, func_ov018_020fa50c);
        boss->unk_244 = 0;
        return;
    }
    func_ov018_020f5f4c((void*)boss, func_ov018_020f6ac0);
}

void func_ov018_020f637c(Boss00Lrg* boss) {
    s16 temp_r1;
    u16 temp_r0_2;
    u16 var_r9;
    u32 temp_r0;

    if (boss->unk_226 == 0) {
        boss->unk_234 = 0xC;
    }
    if ((s32)data_ov018_020ff642 >= (s32)(boss->unk_234)) {
        temp_r1 = boss->unk_226;
        if ((s32)temp_r1 <= 0) {
            boss->unk_226 = (s16)(temp_r1 + 1);
            return;
        }
        func_ov018_020f5f4c((void*)boss, func_ov018_020f8280);
        return;
    }
    if (boss->unk_22A == 0) {
        func_ov018_020f5f4c((void*)boss, func_ov018_020f7b70);
    } else {
        func_ov018_020f5f4c((void*)boss, func_ov018_020f7f70);
    }
    var_r9 = 0;
    if ((s32)(boss->unk_22A) > 0) {
        do {
            func_ov018_020f5d6c((void*)boss, 0x80, (s32)(s16)((RNG_Next(4U) * 0xA) + 0x50), (s32)RNG_Next(2U));
            temp_r0_2 = var_r9 + 1;
            temp_r0   = temp_r0_2 << 0x10;
            var_r9    = temp_r0_2;
        } while ((s32)(boss->unk_22A) > (s32)(temp_r0 >> 0x10));
    }
    if ((s32)(boss->unk_22A) >= 0xC) {
        return;
    }
    boss->unk_22A = (s16)(boss->unk_22A + 1);
}

void func_ov018_020f6498(Boss00Lrg* boss) {
    Boss00Lrg*   temp_r4;
    f32          var_r0;
    f32          var_r0_2;
    f32          var_r0_3;
    f32          var_r0_4;
    s16          temp_r2;
    s16          temp_r2_2;
    s16          temp_r2_3;
    s16          temp_r2_4;
    s16          temp_r2_7;
    s16          temp_r3;
    s32          temp_r0;
    s32          temp_r0_2;
    s32          temp_r0_3;
    s32          temp_r0_4;
    s32          temp_r0_5;
    s32          temp_r0_6;
    s32          temp_r0_7;
    BattleActor* mainActor;

    temp_r3   = boss->unk_236;
    temp_r4   = (Boss00Lrg*)(*(BattleActor**)&boss->partner);
    mainActor = gBattle->player;
    switch (temp_r3) {
        default:
            return;
        case 0:
            if (boss->unk_226 == 0) {
                func_ov018_020f574c((void*)boss, 0x40U, 0);
                BtlSprite_SetAnimFromTable((void*)&temp_r4->sprite.sprite, 0x40U, 0);
                boss->unk_234 = (s16)(RNG_Next(0x3CU) + 0x5A);
                boss->unk_25C = -0x20000;
            }
            func_02026590((void*)&boss->actor.position.z, boss->unk_25C, (u16)(s16)(boss->unk_234 - boss->unk_226));
            temp_r2 = boss->unk_226;
            if ((s32)temp_r2 > (s32)(boss->unk_234)) {
                boss->unk_226 = 0;
                if (data_ov018_020ff646 & 0x100) {
                    boss->unk_236 = 3;
                } else {
                    boss->unk_236 = 1;
                }
                return;
            }
            boss->unk_226 = (s16)(temp_r2 + 1);
            return;
        case 1:
            if (boss->unk_226 == 0) {
                boss->actor.flags |= 0x10;
                boss->flags18C = (u16)(boss->flags18C | 1);
                func_ov018_020fd858((void*)boss, 1);
                boss->unk_234 = 0x3C;
                BtlSe_PlayAtMainX(0x1C1, boss->actor.position.x);
            }
            temp_r2_2 = boss->unk_226;
            if ((s32)temp_r2_2 <= (s32)(boss->unk_234)) {
                boss->unk_226 = (s16)(temp_r2_2 + 1);
                return;
            }
            boss->unk_226 = 0;
            boss->unk_236 = 4;
            return;
        case 2:
            if (boss->unk_226 == 0) {
                if (temp_r4->sprite.flags & 1) {
                    boss->actor.position.x = mainActor->position.x + ((RNG_Next(0x21U) + 0x40) << 0xC);
                    BtlEnmAi_SetFacing((void*)boss, 1);
                    temp_r0 = gBattle->stages[0].width - 0x40000;
                    if ((s32)boss->actor.position.x > temp_r0) {
                        boss->actor.position.x = temp_r0;
                    }
                } else {
                    boss->actor.position.x = mainActor->position.x - ((RNG_Next(0x21U) + 0x40) << 0xC);
                    BtlEnmAi_SetFacing((void*)boss, 0);
                    if ((s32)boss->actor.position.x < 0x40000) {
                        boss->actor.position.x = 0x40000;
                    }
                }
                temp_r0_2 = gBattle->stages[0].height;
                if (RNG_Next((u32)((s32)(temp_r0_2 + ((u32)temp_r0_2 >> 0x1F)) >> 0xD)) != 0) {
                    temp_r0_3 = gBattle->stages[0].height;
                    var_r0    = 0.5f + (f32)(RNG_Next((u32)((s32)(temp_r0_3 + ((u32)temp_r0_3 >> 0x1F)) >> 0xD)) << 0xC);
                } else {
                    temp_r0_4 = gBattle->stages[0].height;
                    var_r0    = (f32)(RNG_Next((u32)((s32)(temp_r0_4 + ((u32)temp_r0_4 >> 0x1F)) >> 0xD)) << 0xC) - 0.5f;
                }
                boss->actor.position.y = (s32)var_r0;
                boss->actor.position.z = temp_r4->actor.position.z;
                func_ov018_020fd858((void*)boss, 0);
                boss->unk_234 = 4;
                BtlSe_PlayAtMainX(0x1C2, boss->actor.position.x);
            }
            temp_r2_3 = boss->unk_226;
            if ((s32)temp_r2_3 <= (s32)(boss->unk_234)) {
                boss->unk_226 = (s16)(temp_r2_3 + 1);
                return;
            }
            boss->flags18C = (u16)(boss->flags18C & ~1);
            boss->actor.flags &= ~0x10;
            func_ov018_020f574c((void*)boss, 0x43U, 1);
            boss->unk_226 = 0;
            boss->unk_236 = 6;
            return;
        case 3:
            if (boss->unk_226 == 0) {
                data_ov018_020ff646 &= ~0x100;
                temp_r4->actor.flags |= 0x10;
                func_ov018_020fd858((void*)temp_r4, 1);
                boss->unk_234 = 0x3C;
                BtlSe_PlayAtSubX(0x1C1, boss->actor.position.x);
            }
            temp_r2_4 = boss->unk_226;
            if ((s32)temp_r2_4 <= (s32)(boss->unk_234)) {
                boss->unk_226 = (s16)(temp_r2_4 + 1);
                return;
            }
            boss->unk_226 = 0;
            boss->unk_236 = 2;
            return;
        case 4:
            if (boss->unk_226 == 0) {
                if (!(boss->sprite.flags & 1)) {
                    if ((s32)(0x50 - RNG_Next(0x10U)) > 0) {
                        var_r0_2 = 0.5f + (f32)((0x50 - RNG_Next(0x10U)) << 0xC);
                    } else {
                        var_r0_2 = (f32)((0x50 - RNG_Next(0x10U)) << 0xC) - 0.5f;
                    }
                    temp_r4->actor.position.x = ((gBattle->stages[1].width / 2)) - (s32)var_r0_2;
                    BtlEnmAi_SetFacing((void*)temp_r4, 1);
                } else {
                    if ((s32)(0x50 - RNG_Next(0x10U)) > 0) {
                        var_r0_3 = 0.5f + (f32)((0x50 - RNG_Next(0x10U)) << 0xC);
                    } else {
                        var_r0_3 = (f32)((0x50 - RNG_Next(0x10U)) << 0xC) - 0.5f;
                    }
                    temp_r4->actor.position.x = (s32)var_r0_3 + ((gBattle->stages[1].width / 2));
                    BtlEnmAi_SetFacing((void*)temp_r4, 0);
                }
                temp_r0_5 = gBattle->stages[1].height;
                if (RNG_Next((u32)((s32)(temp_r0_5 + ((u32)temp_r0_5 >> 0x1F)) >> 0xD)) != 0) {
                    temp_r0_6 = gBattle->stages[1].height;
                    var_r0_4  = 0.5f + (f32)(RNG_Next((u32)((s32)(temp_r0_6 + ((u32)temp_r0_6 >> 0x1F)) >> 0xD)) << 0xC);
                } else {
                    temp_r0_7 = gBattle->stages[1].height;
                    var_r0_4  = (f32)(RNG_Next((u32)((s32)(temp_r0_7 + ((u32)temp_r0_7 >> 0x1F)) >> 0xD)) << 0xC) - 0.5f;
                }
                temp_r4->actor.position.y = (s32)var_r0_4;
                temp_r4->actor.position.z = boss->actor.position.z;
                func_ov018_020fd858((void*)temp_r4, 0);
                boss->unk_234 = 4;
                BtlSe_PlayAtSubX(0x1C2, boss->actor.position.x);
            }
            temp_r2_7 = boss->unk_226;
            if ((s32)temp_r2_7 <= (s32)(boss->unk_234)) {
                boss->unk_226 = (s16)(temp_r2_7 + 1);
                return;
            }
            temp_r4->actor.flags &= ~0x10;
            BtlSprite_SetAnimFromTable((void*)&temp_r4->sprite.sprite, 0x43U, 1);
            boss->unk_226 = 0;
            boss->unk_236 = 6;
            data_ov018_020ff646 |= 0x100;
            return;
        case 6:
            if (data_ov018_020ff646 & 0x100) {
                if (SpriteMgr_IsAnimationFinished((void*)&temp_r4->sprite.sprite) == 0) {
                    return;
                }
                boss->unk_236 = 0;
                return;
            }
            if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite.sprite) != 0) {
                boss->unk_236 = 0;
            }
            return;
            return;
    }
}

void func_ov018_020f6ac0(Boss00Lrg* boss) {
    s16 temp_r0_2;
    s16 temp_r1_2;
    s16 temp_r1_3;
    s16 var_r4;
    s32 temp_r1_4;
    s32 var_r0;
    s32 var_r1;
    s32 var_r1_2;

    var_r4 = (s16)((s32)(boss->actor.position.x - ((gBattle->stages[0].width / 2))) >> 0xC);
    if ((s32)var_r4 < 0) {
        var_r4 = 0 - var_r4;
    }
    func_ov018_020f599c((void*)boss);
    if (boss->unk_22C == 0) {
        boss->unk_234 = BtlEnmAi_RollIdleTime((void*)boss);
    }
    if ((s32)var_r4 < 0x80) {
        boss->actor.flags &= ~0x10000000;
    } else if (RNG_Next(0xAU) == 0) {
        boss->actor.flags |= 0x10000000;
    }
    if (boss->actor.flags & 0x10000000) {
        if ((s32)var_r4 > (s32)(RNG_Next(0x40U) + 0x140)) {
            BtlEnmAi_FaceMainCentre((void*)boss);
        }
    } else if ((s32)var_r4 > (s32)(RNG_Next(0x40U) + 0x60)) {
        BtlEnmAi_FaceMainCentre((void*)boss);
    }
    temp_r0_2 = boss->unk_236;
    if (boss->sprite.flags & 1) {
        if (temp_r0_2 != 0) {
            var_r1 = 0x1400;
        } else {
            var_r1 = 0x2800;
        }
        var_r0 = boss->actor.position.x + var_r1;
    } else {
        if (temp_r0_2 != 0) {
            var_r1_2 = 0x1400;
        } else {
            var_r1_2 = 0x2800;
        }
        var_r0 = boss->actor.position.x - var_r1_2;
    }
    boss->actor.position.x = var_r0;
    switch (boss->unk_236) {
        default:
            break;
        case 0:
            if ((boss->actor.flags & 0x10000000) && (RNG_Next(0x12CU) == 0)) {
                boss->unk_236 = (s16)(boss->unk_236 + 1);
            }
            break;
        case 1:
            func_02026590((void*)&boss->actor.position.z, -0x60000, (u16)(s16)(0x5A - boss->unk_226));
            temp_r1_2 = boss->unk_226;
            if ((s32)temp_r1_2 <= 0x5A) {
                boss->unk_226 = (s16)(temp_r1_2 + 1);
            } else {
                boss->unk_226 = 0;
                boss->unk_236 = (s16)(boss->unk_236 + 1);
            }
            break;
        case 2:
            if (RNG_Next(0x5AU) == 0) {
                boss->unk_236 = (s16)(boss->unk_236 + 1);
            }
            break;
        case 3:
            func_02026590((void*)&boss->actor.position.z, -0x10000, (u16)(s16)(0x78 - boss->unk_226));
            temp_r1_3 = boss->unk_226;
            if ((s32)temp_r1_3 <= 0x78) {
                boss->unk_226 = (s16)(temp_r1_3 + 1);
            } else {
                boss->unk_226 = 0;
                boss->unk_236 = 0;
            }
            break;
    }
    if (((s32)(boss->unk_22C) > (s32)(boss->unk_234)) && (boss->unk_236 == 0) &&
        (temp_r1_4 = boss->actor.position.x, (temp_r1_4 > 0)) && (temp_r1_4 < (s32)gBattle->stages[0].width))
    {
        func_ov018_020f5f4c((void*)boss, func_ov018_020f60a0);
    } else {
        boss->unk_22C = (s16)(boss->unk_22C + 1);
    }
    if ((boss->unk_22E == 1) && ((u32)data_ov018_020ff642 < 5U)) {
        func_ov018_020f5d6c((void*)boss, 0x80, 0x78, (s32)RNG_Next(2U));
    }
    boss->unk_22E = 0;
}

void func_ov018_020f6dac(Boss00Lrg* boss) {
    s16          temp_r1_2;
    s16          temp_r3;
    s32          temp_ip;
    s32          temp_r0;
    s32          temp_r0_2;
    s32          temp_r0_3;
    s32          temp_r1;
    s32          temp_r2;
    s32          var_r0;
    BattleActor* mainActor;

    temp_r3   = boss->unk_236;
    mainActor = gBattle->player;
    switch (temp_r3) {
        default:
            return;
        case 0:
            func_ov018_020f599c((void*)boss);
            temp_ip = boss->unk_228 - (0x52 * ((boss->unk_228 / 82)));
            if ((temp_ip < 9) || ((temp_ip >= 0x2A) && (temp_ip < 0x33))) {
                boss->unk_226 = 0;
                boss->unk_236 = (s16)(boss->unk_236 + 1);
                return;
            }
            boss->unk_226 = (s16)(boss->unk_226 + 1);
            return;
        case 1:
            if (boss->unk_226 == 0) {
                boss->unk_250 = 0;
                func_ov018_020f574c((void*)boss, 3U, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite.sprite) != 0) {
                boss->unk_226 = 0;
                boss->unk_236 = (s16)(boss->unk_236 + 1);
                return;
            }
            boss->unk_226 = (s16)(boss->unk_226 + 1);
            return;
        case 2:
            if (boss->unk_226 == 0) {
                func_ov018_020f574c((void*)boss, 0x22U, 1);
                if (boss->sprite.flags & 1) {
                    temp_r2       = boss->actor.position.x - 0x80000;
                    boss->unk_254 = temp_r2;
                    temp_r1       = gBattle->stages[0].width;
                    if (temp_r2 > temp_r1) {
                        temp_r0 = boss->actor.position.x;
                        if (temp_r0 <= temp_r1) {
                            if (temp_r2 > temp_r1) {
                                var_r0 = 1;
                            } else {
                                var_r0 = 0;
                            }
                            boss->unk_254 = var_r0;
                        } else {
                            boss->unk_254 = temp_r0;
                        }
                    }
                } else {
                    temp_r0_2     = boss->actor.position.x + 0x80000;
                    boss->unk_254 = temp_r0_2;
                    if (temp_r0_2 < 0) {
                        temp_r0_3 = boss->actor.position.x;
                        if (temp_r0_3 >= 0) {
                            boss->unk_254 = 0;
                        } else {
                            boss->unk_254 = temp_r0_3;
                        }
                    }
                }
                boss->unk_258 = (s32)(mainActor->position.y);
                boss->unk_25C = -0x10000;
            }
            func_02026590((void*)&boss->actor.position.x, boss->unk_254, (u16)(s16)(0xA - boss->unk_226));
            func_02026590((void*)&boss->actor.position.y, boss->unk_258, (u16)(s16)(0xA - boss->unk_226));
            func_02026590((void*)&boss->actor.position.z, boss->unk_25C, (u16)(s16)(0xA - boss->unk_226));
            temp_r1_2 = boss->unk_226;
            if ((s32)temp_r1_2 <= 0xA) {
                boss->unk_226 = (s16)(temp_r1_2 + 1);
                return;
            }
            boss->unk_226 = 0;
            boss->unk_236 = (s16)(boss->unk_236 + 1);
            return;
        case 3:
            if (boss->unk_226 == 0) {
                func_ov018_020f574c((void*)boss, 0x23U, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite.sprite) != 0) {
                func_ov018_020f5f4c((void*)boss, func_ov018_020f60a0);
                return;
            }
            boss->unk_226 = (s16)(boss->unk_226 + 1);
            return;
    }
}

void func_ov018_020f705c(Boss00Lrg* boss) {
    f32 var_r0_10;
    f32 var_r0_4;
    f32 var_r0_7;
    s16 temp_r1_3;
    s16 temp_r2_3;
    s16 temp_r3;
    s16 var_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r1;
    s32 temp_r1_2;
    s32 temp_r2;
    s32 temp_r2_2;
    s32 temp_r6;
    s32 var_r0_11;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_5;
    s32 var_r0_6;
    s32 var_r0_8;
    s32 var_r0_9;
    s32 var_r1;
    s32 var_r1_2;
    s32 var_r1_3;

    temp_r2   = gBattle->stages[0].width;
    temp_r3   = boss->unk_236;
    temp_r2_2 = (s32)((boss->actor.position.x - ((temp_r2 / 2))) * 0x10) >> 0x10;
    switch (temp_r3) {
        default:
            return;
        case 0:
            if (boss->unk_226 == 0) {
                temp_r6 = boss->unk_228 - (0x52 * ((boss->unk_228 / 82)));
                if (temp_r6 < 0x2A) {
                    var_r0 = 0x2A - temp_r6;
                } else {
                    var_r0 = 0x52 - temp_r6;
                }
                boss->unk_234 = var_r0;
                if (temp_r2_2 < 0) {
                    temp_r1  = gBattle->stages[0].width;
                    var_r1   = (s32)(temp_r1 + ((u32)(temp_r1 >> 1) >> 0x1E)) >> 2;
                    var_r0_2 = (var_r1 >> 0xC) - 0x30;
                } else {
                    temp_r1_2 = gBattle->stages[0].width;
                    var_r1    = (s32)(temp_r1_2 + ((u32)(temp_r1_2 >> 1) >> 0x1E)) >> 2;
                    var_r0_2  = ((s32)(var_r1 * 3) >> 0xC) + 0x30;
                }
                if (var_r0_2 > 0) {
                    if (temp_r2_2 < 0) {
                        var_r0_3 = (var_r1 >> 0xC) - 0x30;
                    } else {
                        var_r0_3 = ((s32)(var_r1 * 3) >> 0xC) + 0x30;
                    }
                    var_r0_4 = 0.5f + (f32)(var_r0_3 << 0xC);
                } else {
                    if (temp_r2_2 < 0) {
                        var_r0_5 = (var_r1 >> 0xC) - 0x30;
                    } else {
                        var_r0_5 = ((s32)(var_r1 * 3) >> 0xC) + 0x30;
                    }
                    var_r0_4 = (f32)(var_r0_5 << 0xC) - 0.5f;
                }
                boss->unk_254 = (s32)var_r0_4;
                boss->unk_258 = (s32)((gBattle->stages[0].height / 2));
                boss->unk_25C = -0x18000;
            }
            func_ov018_020f599c((void*)boss);
            func_02026590((void*)&boss->actor.position.x, boss->unk_254, (u16)(s16)(boss->unk_234 - boss->unk_226));
            func_02026590((void*)&boss->actor.position.y, boss->unk_258, (u16)(s16)(boss->unk_234 - boss->unk_226));
            func_02026590((void*)&boss->actor.position.z, boss->unk_25C, (u16)(s16)(boss->unk_234 - boss->unk_226));
            temp_r2_3 = boss->unk_226;
            if ((s32)temp_r2_3 <= (s32)(boss->unk_234)) {
                boss->unk_226 = (s16)(temp_r2_3 + 1);
                return;
            }
            boss->unk_226 = 0;
            boss->unk_234 = 0;
            boss->unk_236 = (s16)(boss->unk_236 + 2);
            return;
        case 2:
            if (boss->unk_226 == 0) {
                func_ov018_020f58e4((void*)boss, 0xB);
            }
            if (func_ov018_020f596c((void*)boss, 0xB) != 0) {
                temp_r0_2 = boss->sprite.flags & 1;
                if (temp_r0_2 != 0) {
                    var_r1_2 = 0x20;
                } else {
                    var_r1_2 = -0x20;
                }
                if (var_r1_2 > 0) {
                    if (temp_r0_2 != 0) {
                        var_r0_6 = 0x20;
                    } else {
                        var_r0_6 = -0x20;
                    }
                    var_r0_7 = 0.5f + (f32)(var_r0_6 << 0xC);
                } else {
                    if (temp_r0_2 != 0) {
                        var_r0_8 = 0x20;
                    } else {
                        var_r0_8 = -0x20;
                    }
                    var_r0_7 = (f32)(var_r0_8 << 0xC) - 0.5f;
                }
                boss->actor.position.x += (s32)var_r0_7;
            }
            if (func_ov018_020f596c((void*)boss, 0xC) != 0) {
                temp_r0_3 = boss->sprite.flags & 1;
                if (temp_r0_3 != 0) {
                    var_r1_3 = 0x10;
                } else {
                    var_r1_3 = -0x10;
                }
                if (var_r1_3 > 0) {
                    if (temp_r0_3 != 0) {
                        var_r0_9 = 0x10;
                    } else {
                        var_r0_9 = -0x10;
                    }
                    var_r0_10 = 0.5f + (f32)(var_r0_9 << 0xC);
                } else {
                    if (temp_r0_3 != 0) {
                        var_r0_11 = 0x10;
                    } else {
                        var_r0_11 = -0x10;
                    }
                    var_r0_10 = (f32)(var_r0_11 << 0xC) - 0.5f;
                }
                boss->actor.position.x += (s32)var_r0_10;
            }
            if (func_ov018_020f596c((void*)boss, 0xD) != 0) {
                data_ov018_020ff646 |= 0x80;
                BtlEnmAi_FaceMainCentre((void*)boss);
                boss->unk_226 = 0;
                boss->unk_236 = (s16)(boss->unk_236 + 1);
            } else {
                boss->unk_226 = (s16)(boss->unk_226 + 1);
            }
            func_ov018_020f58fc((void*)boss, 0xB, 0xE, 1);
            return;
        case 3:
            if (boss->unk_226 == 0) {
                func_ov003_020c3b1c((u16*)&boss->bounce);
                BtlSe_Play(0x1C3);
            }
            if (func_ov018_020fdecc(&boss->bounce, &boss->actor.position.z, (s32*)&boss->homeZ) == 0) {
                boss->unk_226 = 0;
                boss->unk_236 = (s16)(boss->unk_236 + 1);
                func_ov018_020f574c((void*)boss, 6U, 0);
                return;
            }
            boss->unk_226 = (s16)(boss->unk_226 + 1);
            return;
        case 4:
            if (RNG_Next(5U) == 0) {
                func_ov018_020f5f4c((void*)boss, func_ov018_020fa234);
                return;
            }
            if (RNG_Next(0x5AU) == 0) {
                boss->unk_226 = 0;
                boss->unk_236 = (s16)(boss->unk_236 + 1);
                return;
            }
            boss->unk_226 = (s16)(boss->unk_226 + 1);
            return;
        case 5:
            if (boss->unk_226 == 0) {
                BtlEnmAi_SetFacing((void*)boss, (s32)RNG_Next(2U));
                func_ov018_020f574c((void*)boss, 6U, 1);
            }
            temp_r1_3 = boss->unk_226;
            if ((s32)temp_r1_3 <= 0xA) {
                boss->unk_226 = (s16)(temp_r1_3 + 1);
                return;
            }
            func_ov018_020f5f4c((void*)boss, func_ov018_020f755c);
            return;
            return;
    }
}

void func_ov018_020f755c(Boss00Lrg* boss) {
    f32 var_r0_11;
    f32 var_r0_14;
    f32 var_r0_2;
    f32 var_r0_5;
    f32 var_r0_8;
    s16 temp_r1;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 var_r0;
    s32 var_r0_10;
    s32 var_r0_12;
    s32 var_r0_13;
    s32 var_r0_15;
    s32 var_r0_3;
    s32 var_r0_4;
    s32 var_r0_6;
    s32 var_r0_7;
    s32 var_r0_9;
    s32 var_r1;
    s32 var_r1_2;
    s32 var_r1_3;
    s32 var_r1_4;
    s32 var_r1_5;

    switch (boss->unk_236) { /* switch 1; irregular */
        case 0:
            switch (boss->unk_232) {
                default:
                    return;
                case 0:
                    if (boss->unk_226 == 0) {
                        func_ov018_020f574c((void*)boss, 7U, 1);
                        temp_r0 = boss->sprite.flags & 1;
                        if (temp_r0 != 0) {
                            var_r1 = 2;
                        } else {
                            var_r1 = -2;
                        }
                        if (var_r1 > 0) {
                            if (temp_r0 != 0) {
                                var_r0 = 2;
                            } else {
                                var_r0 = -2;
                            }
                            var_r0_2 = 0.5f + (f32)(var_r0 << 0xC);
                        } else {
                            if (temp_r0 != 0) {
                                var_r0_3 = 2;
                            } else {
                                var_r0_3 = -2;
                            }
                            var_r0_2 = (f32)(var_r0_3 << 0xC) - 0.5f;
                        }
                        boss->unk_254 = (s32)(boss->actor.position.x + (s32)var_r0_2);
                        boss->unk_25C = 0x666;
                        boss->unk_234 = 0x10;
                        data_ov018_020ff646 &= ~0x80;
                    }
                    func_02026590((void*)&boss->actor.position.x, boss->unk_254, (u16)(s16)(boss->unk_234 - boss->unk_226));
                    boss->actor.position.z += boss->unk_25C * boss->unk_226;
                    if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite.sprite) != 0) {
                        boss->unk_232 = (s16)(boss->unk_232 + 1);
                        boss->unk_226 = 0;
                        return;
                    }
                    boss->unk_226 = (s16)(boss->unk_226 + 1);
                    return;
                case 1:
                    if (boss->unk_226 == 0) {
                        func_ov018_020f574c((void*)boss, 8U, 1);
                        boss->actor.position.z -= 0x20000;
                        temp_r0_2 = boss->sprite.flags & 1;
                        if (temp_r0_2 != 0) {
                            var_r1_2 = 0x20;
                        } else {
                            var_r1_2 = -0x20;
                        }
                        if (var_r1_2 > 0) {
                            if (temp_r0_2 != 0) {
                                var_r0_4 = 0x20;
                            } else {
                                var_r0_4 = -0x20;
                            }
                            var_r0_5 = 0.5f + (f32)(var_r0_4 << 0xC);
                        } else {
                            if (temp_r0_2 != 0) {
                                var_r0_6 = 0x20;
                            } else {
                                var_r0_6 = -0x20;
                            }
                            var_r0_5 = (f32)(var_r0_6 << 0xC) - 0.5f;
                        }
                        boss->unk_254 = (s32)(boss->actor.position.x + (s32)var_r0_5);
                        boss->unk_25C = (s32)(boss->actor.position.z + 0x8000);
                        boss->unk_234 = 6;
                    }
                    func_02026590((void*)&boss->actor.position.x, boss->unk_254, (u16)(s16)(boss->unk_234 - boss->unk_226));
                    func_02026590((void*)&boss->actor.position.z, boss->unk_25C, (u16)(s16)(boss->unk_234 - boss->unk_226));
                    if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite.sprite) != 0) {
                        boss->unk_232 = (s16)(boss->unk_232 + 1);
                        boss->unk_226 = 0;
                        return;
                    }
                    boss->unk_226 = (s16)(boss->unk_226 + 1);
                    return;
                case 2:
                    if (boss->unk_226 == 0) {
                        func_ov018_020f574c((void*)boss, 9U, 1);
                        temp_r0_3 = boss->sprite.flags & 1;
                        if (temp_r0_3 != 0) {
                            var_r1_3 = 0x2E;
                        } else {
                            var_r1_3 = -0x2E;
                        }
                        if (var_r1_3 > 0) {
                            if (temp_r0_3 != 0) {
                                var_r0_7 = 0x2E;
                            } else {
                                var_r0_7 = -0x2E;
                            }
                            var_r0_8 = 0.5f + (f32)(var_r0_7 << 0xC);
                        } else {
                            if (temp_r0_3 != 0) {
                                var_r0_9 = 0x2E;
                            } else {
                                var_r0_9 = -0x2E;
                            }
                            var_r0_8 = (f32)(var_r0_9 << 0xC) - 0.5f;
                        }
                        boss->unk_254 = (s32)(boss->actor.position.x + (s32)var_r0_8);
                        boss->unk_25C = (s32)(boss->actor.position.z + 0x6000);
                        boss->unk_234 = 0xB;
                    }
                    func_02026590((void*)&boss->actor.position.x, boss->unk_254, (u16)(s16)(boss->unk_234 - boss->unk_226));
                    func_02026590((void*)&boss->actor.position.z, boss->unk_25C, (u16)(s16)(boss->unk_234 - boss->unk_226));
                    if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite.sprite) != 0) {
                        boss->unk_232 = (s16)(boss->unk_232 + 1);
                        boss->unk_226 = 0;
                        return;
                    }
                    boss->unk_226 = (s16)(boss->unk_226 + 1);
                    return;
                case 3:
                    if (boss->unk_226 == 0) {
                        func_ov018_020f574c((void*)boss, 0xAU, 1);
                        temp_r0_4 = boss->sprite.flags & 1;
                        if (temp_r0_4 != 0) {
                            var_r1_4 = 4;
                        } else {
                            var_r1_4 = -4;
                        }
                        if (var_r1_4 > 0) {
                            if (temp_r0_4 != 0) {
                                var_r0_10 = 4;
                            } else {
                                var_r0_10 = -4;
                            }
                            var_r0_11 = 0.5f + (f32)(var_r0_10 << 0xC);
                        } else {
                            if (temp_r0_4 != 0) {
                                var_r0_12 = 4;
                            } else {
                                var_r0_12 = -4;
                            }
                            var_r0_11 = (f32)(var_r0_12 << 0xC) - 0.5f;
                        }
                        boss->unk_254 = (s32)(boss->actor.position.x + (s32)var_r0_11);
                        boss->unk_25C = (s32)(boss->actor.position.z - 0xC000);
                        boss->unk_234 = 5;
                    }
                    func_02026590((void*)&boss->actor.position.x, boss->unk_254, (u16)(s16)(boss->unk_234 - boss->unk_226));
                    func_02026590((void*)&boss->actor.position.z, boss->unk_25C, (u16)(s16)(boss->unk_234 - boss->unk_226));
                    if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite.sprite) != 0) {
                        boss->unk_232 = 0;
                        boss->unk_226 = 0;
                        boss->unk_236 = (s16)(boss->unk_236 + 1);
                        return;
                    }
                    boss->unk_226 = (s16)(boss->unk_226 + 1);
                    return;
            }
            break;
        case 1:
            if (boss->unk_226 == 0) {
                boss->unk_228 = 0xE;
                boss->unk_250 = -0x2000;
                boss->unk_234 = 0xA;
                temp_r0_5     = boss->sprite.flags & 1;
                if (temp_r0_5 != 0) {
                    var_r1_5 = 8;
                } else {
                    var_r1_5 = -8;
                }
                if (var_r1_5 > 0) {
                    if (temp_r0_5 != 0) {
                        var_r0_13 = 8;
                    } else {
                        var_r0_13 = -8;
                    }
                    var_r0_14 = 0.5f + (f32)(var_r0_13 << 0xC);
                } else {
                    if (temp_r0_5 != 0) {
                        var_r0_15 = 8;
                    } else {
                        var_r0_15 = -8;
                    }
                    var_r0_14 = (f32)(var_r0_15 << 0xC) - 0.5f;
                }
                boss->unk_254 = (s32)(boss->actor.position.x + (s32)var_r0_14);
                boss->unk_25C = (s32)(boss->actor.position.z - 0x2C000);
            }
            func_ov018_020f599c((void*)boss);
            func_02026590((void*)&boss->actor.position.x, boss->unk_254, (u16)(0x1E - boss->unk_226));
            func_02026590((void*)&boss->actor.position.z, boss->unk_25C, (u16)(0x1E - boss->unk_226));
            temp_r1 = boss->unk_226;
            if ((s32)temp_r1 <= 0x1E) {
                boss->unk_226 = (s16)(temp_r1 + 1);
                return;
            }
            func_ov018_020f5f4c((void*)boss, func_ov018_020f6ac0);
            return;
    }
}

void func_ov018_020f7b70(Boss00Lrg* boss) {
    f32 var_r0;
    f32 var_r0_2;
    s16 temp_r2_2;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r1;
    s32 temp_r1_2;
    s32 var_r1;

    switch (boss->unk_236) {
        default:
            return;
        case 0:
            boss->actor.flags &= ~0x10000000;
            data_ov018_020ff646 |= 0x40;
            boss->unk_236 = (s16)(boss->unk_236 + 1);
            return;
        case 1:
            if (boss->unk_226 == 0) {
                temp_r1 = boss->actor.position.z;
                var_r1  = (s32)((s32)(temp_r1 + ((u32)(temp_r1 >> 1) >> 0x1E)) >> 2) >> 0xC;
                if (var_r1 < 0) {
                    var_r1 = 0 - var_r1;
                }
                boss->unk_234 = (s16)var_r1;
                temp_r0       = boss->unk_234 * 4;
                if (boss->sprite.flags & 1) {
                    temp_r0_2 = temp_r0 + 0x14;
                    temp_r0_3 = temp_r0_2 << 0xC;
                    if (temp_r0_2 > 0) {
                        var_r0 = 0.5f + (f32)temp_r0_3;
                    } else {
                        var_r0 = (f32)temp_r0_3 - 0.5f;
                    }
                    boss->unk_254 = (s32)(boss->actor.position.x + (s32)var_r0);
                } else {
                    temp_r0_4 = temp_r0 + 0x14;
                    temp_r0_5 = temp_r0_4 << 0xC;
                    if (temp_r0_4 > 0) {
                        var_r0_2 = 0.5f + (f32)temp_r0_5;
                    } else {
                        var_r0_2 = (f32)temp_r0_5 - 0.5f;
                    }
                    boss->unk_254 = (s32)(boss->actor.position.x - (s32)var_r0_2);
                }
                func_ov018_020f5d6c((void*)boss, 0x80, 0x78, 0);
            }
            func_ov018_020f599c((void*)boss);
            func_02026590((void*)&boss->actor.position.x, boss->unk_254, (u16)(s16)((boss->unk_234 + 5) - boss->unk_226));
            temp_r1_2 = gBattle->stages[0].height - 0x10000;
            if ((s32)boss->actor.position.y > temp_r1_2) {
                func_02026590((void*)&boss->actor.position.y, temp_r1_2, (u16)(s16)(boss->unk_234 - boss->unk_226));
            }
            func_02026590((void*)&boss->actor.position.z, -0x14000, (u16)(s16)(boss->unk_234 - boss->unk_226));
            func_02026590((void*)&boss->unk_260, 0, (u16)(s16)(boss->unk_234 - boss->unk_226));
            temp_r2_2 = boss->unk_226;
            if ((s32)temp_r2_2 <= (s32)(boss->unk_234)) {
                boss->unk_226 = (s16)(temp_r2_2 + 1);
                return;
            }
            boss->unk_226 = 0;
            boss->unk_236 = (s16)(boss->unk_236 + 1);
            return;
        case 2:
            if (boss->unk_226 == 0) {
                func_ov018_020f574c((void*)boss, 0xFU, 1);
            }
            func_02026590((void*)&boss->actor.position.x, boss->unk_254, (u16)(s16)(5 - boss->unk_226));
            func_02026590((void*)&boss->actor.position.z, 0, (u16)(s16)(5 - boss->unk_226));
            if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite.sprite) != 0) {
                boss->unk_226 = 0;
                boss->unk_236 = (s16)(boss->unk_236 + 1);
                return;
            }
            boss->unk_226 = (s16)(boss->unk_226 + 1);
            return;
        case 3:
            if (boss->unk_226 == 0) {
                func_ov018_020f58e4((void*)boss, 0x10);
                func_ov018_020f5d6c((void*)boss, 0x80, 0x78, 1);
            }
            if (func_ov018_020f596c((void*)boss, 0x10) != 0) {
                func_ov018_020f5d6c((void*)boss, 0x80, 0x78, 0);
            }
            if (func_ov018_020f596c((void*)boss, 0x12) != 0) {
                func_ov018_020f5d6c((void*)boss, 0x80, 0x78, 1);
            }
            if (func_ov018_020f596c((void*)boss, 0x15) == 0) {
                boss->unk_226 = (s16)(boss->unk_226 + 1);
            } else {
                boss->unk_226 = 0;
                boss->unk_236 = (s16)(boss->unk_236 + 1);
            }
            func_ov018_020f58fc((void*)boss, 0x10, 0x15, 1);
            return;
        case 4:
            func_ov018_020f574c((void*)boss, 0x16U, 0);
            boss->flags18C = (u16)(boss->flags18C | 0x200);
            data_ov018_020ff646 &= ~0x40;
            func_ov018_020f5f4c((void*)boss, func_ov018_020f7f70);
            return;
    }
}

void func_ov018_020f7f70(Boss00Lrg* boss) {
    s16 temp_r0;
    s16 temp_r1;
    s16 temp_r2_2;
    s32 temp_r1_2;
    u32 temp_r2;

    if (boss->unk_226 == 0) {
        boss->unk_234 = 0x78;
    }
    temp_r1   = boss->unk_22A;
    temp_r2   = (u32)temp_r1 >> 0x1F;
    temp_r1_2 = ((s32)temp_r1 % 2);
    switch (temp_r1_2) {
        case 1:
            temp_r0 = boss->unk_226;
            if ((temp_r0 != 0x32) && (temp_r0 != 0x96)) {
                if ((temp_r1_2 == 0) && (boss->unk_226 == 0x64)) {
                    goto block_11;
                }
            } else {
            block_11:
                func_ov018_020f574c((void*)boss, 0x17U, 1);
            }
            break;
    }
    if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite.sprite) != 0) {
        func_ov018_020f574c((void*)boss, 0x16U, 0);
    }
    temp_r2_2 = boss->unk_226;
    if ((s32)temp_r2_2 <= (s32)(boss->unk_234)) {
        boss->unk_226 = (s16)(temp_r2_2 + 1);
        return;
    }
    func_ov018_020f5f4c((void*)boss, func_ov018_020f60a0);
}

void func_ov018_020f802c(Boss00Lrg* boss) {
    s16 temp_r1_2;
    s16 temp_r2;

    func_ov018_020f599c((void*)boss);
    switch (boss->unk_236) {
        case 0:
            if (boss->unk_226 != 0) {
                return;
            }
            boss->unk_22A = 0;
            boss->unk_234 = (s16)(data_ov018_020ff648[0] + 2);
            boss->unk_236 = (s16)(boss->unk_236 + 1);
            return;
        case 1:
            if (((s32)(boss->unk_22A) < (s32)(boss->unk_234)) || (data_ov018_020ff648[0] == 2)) {
                if (boss->unk_226 == 3) {
                    func_ov018_020f5d6c((void*)boss, 0x80, 0x3C, 0);
                }
                if (boss->unk_226 == 7) {
                    func_ov018_020f5d6c((void*)boss, 0x80, 0x3C, 1);
                }
            }
            temp_r1_2 = boss->unk_226;
            if ((s32)temp_r1_2 > 0xA) {
                boss->unk_226 = 0;
                temp_r2       = boss->unk_22A;
                if ((s32)temp_r2 < (s32)(boss->unk_234)) {
                    boss->unk_22A = (s16)(temp_r2 + 1);
                    return;
                }
                func_ov018_020f5f4c((void*)boss, func_ov018_020f60a0);
                boss->unk_22A = 0;
                return;
            }
            boss->unk_226 = (s16)(temp_r1_2 + 1);
            return;
    }
}

s32 func_ov018_020f8150(Boss00Lrg* boss) {
    s16 temp_r1;
    s16 temp_r1_2;
    s16 temp_r2;
    s16 temp_r2_2;
    s16 temp_r4;
    s16 var_r3;

    if (boss->sprite.flags & 1) {
        var_r3 = 0x12C;
    } else {
        var_r3 = 0x12D;
    }
    temp_r2 = boss->unk_234;
    temp_r1 = boss->unk_22A;
    temp_r4 = var_r3;
    if ((s32)temp_r1 >= (s32)temp_r2) {
        return 0;
    }
    if (((s32)temp_r1 < (s32)temp_r2) || (data_ov018_020ff648[0] == 2)) {
        if (boss->unk_226 == 5) {
            func_ov018_020f5be8((void*)boss, 0x880, (s32)temp_r4, 0);
            BtlSe_Play(0x1AE);
        }
        if (boss->unk_226 == 0xF) {
            func_ov018_020f5d6c((void*)boss, 0x880, (s32)temp_r4, 1);
        }
    }
    if (boss->unk_226 == 0xA) {
        func_ov018_020f5f08((void*)boss, 0x880, (s32)temp_r4, 0);
    }
    if (boss->unk_226 == 0x14) {
        func_ov018_020f5f08((void*)boss, 0x880, (s32)temp_r4, 1);
    }
    temp_r1_2 = boss->unk_226;
    if ((s32)temp_r1_2 > 0x14) {
        boss->unk_226 = 0;
        temp_r2_2     = boss->unk_22A;
        if ((s32)temp_r2_2 < (s32)(boss->unk_234)) {
            boss->unk_22A = (s16)(temp_r2_2 + 1);
        }
    } else {
        boss->unk_226 = (s16)(temp_r1_2 + 1);
    }
    return 1;
}

void func_ov018_020f8280(Boss00Lrg* boss) {
    s16 temp_r1;
    s16 temp_r1_2;
    s32 var_r1;
    s32 var_r1_2;
    s32 var_r4;

    /* The timer >= 30 path is dominated by the timer > 27 assignment. */
    switch (boss->unk_236) {
        default:
            return;
        case 0:
            if (boss->unk_226 == 0) {
                data_ov018_020ff646 |= 0x10;
                boss->actor.flags = (boss->actor.flags & ~0x10000000) | 0x10;
                boss->unk_22A     = 0;
                BtlSe_Play(0x1C0);
            }
            temp_r1 = boss->unk_226;
            if ((s32)temp_r1 <= 0) {
                boss->unk_226 = (s16)(temp_r1 + 1);
                return;
            }
            boss->unk_226 = 0;
            boss->unk_236 = (s16)(boss->unk_236 + 1);
            return;
        case 1:
            if (boss->unk_238 == 4) {
                if (boss->unk_226 == 0) {
                    func_ov018_020f58e4((void*)boss, 0x13);
                    boss->unk_234 = 0xA;
                    var_r1        = 0x18000;
                    if (!(boss->sprite.flags & 1)) {
                        var_r1 = -0x18000;
                    }
                    boss->unk_254 = (s32)(boss->actor.position.x + var_r1);
                    boss->unk_258 = (s32)(((gBattle->stages[0].height / 3) + ((u32)gBattle->stages[0].height >> 0x1F)) * 2);
                    boss->unk_25C = -0x10000;
                }
                func_02026590((void*)&boss->actor.position.x, boss->unk_254, (u16)(boss->unk_234 - boss->unk_226));
                func_020265d4((void*)((Vec*)&boss->actor.position.y), boss->unk_258, (u16)(boss->unk_234 - boss->unk_226));
                func_020265d4((void*)((Vec*)&boss->actor.position.z), boss->unk_25C, (u16)(boss->unk_234 - boss->unk_226));
                if (func_ov018_020f596c((void*)boss, 0x14) != 0) {
                    func_ov018_020f58e4((void*)boss, 0x1B);
                    boss->unk_234 = (s16)(data_ov018_020ff648[0] + 2);
                    boss->unk_226 = 0;
                    boss->unk_236 = (s16)(boss->unk_236 + 1);
                } else {
                    boss->unk_226 = (s16)(boss->unk_226 + 1);
                }
                func_ov018_020f58fc((void*)boss, 0x13, 0x14, 1);
                return;
            }
            if (boss->unk_226 == 0) {
                boss->unk_234 = 0xD;
                temp_r1_2     = boss->unk_234;
                if (boss->sprite.flags & 1) {
                    var_r1_2 = temp_r1_2 * 0x2800;
                } else {
                    var_r1_2 = 0 - (temp_r1_2 * 0x2800);
                }
                boss->unk_254 = (s32)(boss->actor.position.x + var_r1_2);
                boss->unk_258 = (s32)((gBattle->stages[0].height / 2));
                boss->unk_25C = -0x20000;
                func_ov018_020f574c((void*)boss, 0x1AU, 1);
            }
            func_020265d4((void*)&boss->actor.position, boss->unk_254, (u16)(boss->unk_234 - boss->unk_226));
            func_020265d4((void*)((Vec*)&boss->actor.position.y), boss->unk_258, (u16)(boss->unk_234 - boss->unk_226));
            func_020265d4((void*)((Vec*)&boss->actor.position.z), boss->unk_25C, (u16)(boss->unk_234 - boss->unk_226));
            if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite.sprite) != 0) {
                func_ov018_020f58e4((void*)boss, 0x1B);
                boss->unk_234 = (s16)(data_ov018_020ff648[0] + 2);
                boss->unk_226 = 0;
                boss->unk_236 = (s16)(boss->unk_236 + 1);
                return;
            }
            boss->unk_226 = (s16)(boss->unk_226 + 1);
            return;
        case 2:
            if (func_ov018_020f596c((void*)boss, 0x1B) != 0) {
                BtlSe_PlayAtMainX(0x1B4, boss->actor.position.x);
            }
            if ((s32)(boss->unk_230) > 0x1B) {
                var_r4 = func_ov018_020f8150((void*)boss);
            }
            if (((s32)(boss->unk_230) >= 0x1E) && (var_r4 == 0)) {
                boss->unk_236 = (s16)(boss->unk_236 + 1);
            }
            func_ov018_020f58fc((void*)boss, 0x1B, 0x1F, 1);
            return;
        case 3:
            if (boss->unk_226 == 0x5A) {
                data_ov018_020ff646 &= ~0x10;
            }
            if ((s32)(boss->unk_226) > 0x5A) {
                boss->flags18C = (u16)(boss->flags18C | 0x100);
                func_ov018_020f574c((void*)boss, 0x1EU, 1);
                boss->actor.flags &= ~0x10;
            }
            if (!(data_ov018_020ff646 & 0x13)) {
                boss->unk_238 = 0;
                func_ov018_020f5f4c((void*)boss, func_ov018_020f60a0);
                return;
            }
            boss->unk_226 = (s16)(boss->unk_226 + 1);
            return;
    }
}

void func_ov018_020f86e0(Boss00Lrg* boss) {
    s16 temp_r1;

    if (boss->unk_226 == 0) {
        BtlEff_Dead_Spawn((s32)(boss->sprite.sprite.bits_0_1), boss->actor.position.x, boss->actor.position.y,
                          boss->actor.position.z, 0);
        boss->actor.radius        = 0x10;
        boss->actor.height        = 0x10;
        boss->actor.centerOffsetX = 0;
        boss->actor.centerHeight  = 0;
        func_ov018_020f574c((void*)boss, 0x40U, 0);
        BtlSprite_Release((void*)&boss->subSprite);
        BtlHit_LoadSparkForActor(0, (void*)&boss->subSprite, (void*)boss);
        boss->unk_238 = 5;
    }
    func_02026590((void*)&boss->actor.position.z, -0x10000, (u16)(s16)(0xA - boss->unk_226));
    temp_r1 = boss->unk_226;
    if ((s32)temp_r1 <= 0x3C) {
        boss->unk_226 = (s16)(temp_r1 + 1);
        return;
    }
    func_ov018_020f5f4c((void*)boss, func_ov018_020f6498);
}

void func_ov018_020f87c8(Boss00Lrg* boss) {

    switch (boss->unk_236) {
        case 0:
            boss->unk_228 = (s16)(boss->unk_226);
            boss->unk_226 = 0;
            boss->unk_236 = (s16)(boss->unk_236 + 1);
            return;
        case 1:
            if (boss->unk_226 == 0) {
                boss->unk_254 = (s32)boss->actor.position.x;
                boss->unk_258 = (s32)boss->actor.position.y;
                boss->unk_25C = (s32)boss->actor.position.z;
                func_ov018_020f574c((void*)boss, 0x18U, 1);
                boss->actor.position.y -= 0x3000;
                BtlSe_PlayAtMainX(0x1B9, boss->actor.position.x);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite.sprite) != 0) {
                boss->actor.position.y += 0x2000;
                boss->unk_226 = 0;
                boss->unk_236 = (s16)(boss->unk_236 + 1);
                return;
            }
            boss->unk_226 = (s16)(boss->unk_226 + 1);
            return;
        case 2:
            if (boss->unk_226 == 0) {
                func_ov018_020f574c((void*)boss, 0x19U, 1);
                boss->actor.position.y += 0x2000;
            }
            if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite.sprite) != 0) {
                boss->actor.position.x = boss->unk_254;
                boss->actor.position.y = boss->unk_258;
                boss->actor.position.z = boss->unk_25C;
                boss->flags18C         = (u16)(boss->flags18C | 0x200);
                func_ov018_020f5f98((void*)boss, func_ov018_020f7f70);
                boss->unk_226 = (s16)(boss->unk_228 + 0x14);
                boss->unk_228 = 0;
                boss->unk_234 = 0x78;
                func_ov018_020f574c((void*)boss, 0x16U, 0);
                if ((s32)(boss->unk_226) <= (s32)(boss->unk_234)) {
                    return;
                }
                func_ov018_020f5f4c((void*)boss, func_ov018_020f637c);
                return;
            }
            boss->unk_226 = (s16)(boss->unk_226 + 1);
            return;
    }
}

void func_ov018_020f8980(Boss00Lrg* boss) {
    BattleSpriteAnimation anims[4]; // [2] and [3] are copies of [0] and [1]
    s32                   finished;

    if (boss->unk_226 == 0) {
        data_ov018_020ff4ac[0] = 1;
        BtlSprite_InitAnim(&anims[0].anim, 0, (BinIdentifier*)(void*)&data_ov018_020fedf8);
        BtlSprite_InitAnim(&anims[1].anim, 0, (BinIdentifier*)(void*)&data_ov018_020fedf0);
        anims[0].anim.unk_1C     = 1;
        anims[1].anim.unk_1C     = 1;
        anims[0].anim.unk_20     = 4;
        anims[1].anim.unk_20     = 4;
        anims[0].anim.unk_28     = 3;
        anims[0].anim.animIndex  = 3;
        anims[1].anim.unk_28     = 3;
        anims[0].anim.bits_10_11 = 1;
        anims[0].anim.unk_1E     = 0x800;
        anims[1].anim.bits_10_11 = 1;
        anims[1].anim.unk_1E     = 0x3000;
        anims[0].anim.unk_26     = 2;
        anims[1].anim.packIndex  = 0x13;
        anims[0].anim.pos.y      = 0x60;
        anims[0].animTable       = data_ov018_020feee4;
        anims[1].animTable       = data_ov018_020feee4;
        anims[1].anim.unk_26     = 2;
        anims[1].anim.animIndex  = 2;
        anims[1].anim.unk_18     = 2;
        anims[0].anim.unk_22     = 2;
        anims[1].anim.unk_22     = 2;
        anims[0].anim.pos.x      = 0x80;
        anims[1].anim.pos.x      = 0x80;
        anims[1].anim.pos.y      = 0x80;
        anims[2]                 = anims[0];
        anims[3]                 = anims[1];
        BossExp1_SetAnims((const BossExp1Anims*)anims);
    }
    finished = BossExp1_Play((void*)boss);
    if ((BossExp1_IsRunning() != 0) && (data_ov018_020ff4ac[0] != 0)) {
        BtlSprite_Release((void*)&boss->sprite.sprite);
        BtlSprite_Release((void*)&boss->subSprite);
        data_ov018_020ff4ac[0] = 0;
    }
    if ((finished == 0) && (EasyFade_IsFading() == 0)) {
        boss->unk_240          = 0;
        data_ov018_020ff648[0] = 0;
        return;
    }
    boss->unk_226 = (s16)(boss->unk_226 + 1);
}

void func_ov018_020f8b48(Boss00Lrg* boss) {
    if (boss->spriteIndex == 0) {
        boss->unk_240 = BtlEnmAi_UpdateMainDeath((void*)boss);
        return;
    }
    func_ov018_020f8980((void*)boss);
}

void func_ov018_020f8b70(Boss00Lrg* boss) {
    Boss00AttackSpawn spawn2;
    Boss00AttackSpawn spawn;

    f32          var_r0_2;
    f32          var_r0_3;
    s16          temp_r1;
    s16          temp_r1_2;
    s16          temp_r1_3;
    s16          temp_r1_4;
    s32          var_r0;
    BattleActor* mainActor;

    mainActor     = gBattle->player;
    boss->unk_250 = 0;
    switch (boss->unk_236) {
        default:
            return;
        case 0:
            var_r0 = (s32)(mainActor->position.x - boss->actor.position.x) >> 0xC;
            if (var_r0 < 0) {
                var_r0 = 0 - var_r0;
            }
            temp_r1 = boss->unk_236;
            if (var_r0 < 0x60) {
                boss->unk_236 = (s16)(temp_r1 + 1);
                return;
            }
            boss->unk_236 = (s16)(temp_r1 + 2);
            return;
        case 1:
            if (boss->unk_226 == 0) {
                BtlSe_PlayAtMainX(0x1B8, boss->actor.position.x);
                BtlEnmAi_FacePlayer((void*)boss);
                if (boss->sprite.flags & 1) {
                    if ((s32)(RNG_Next(0x20U) + 0x60) > 0) {
                        var_r0_2 = 0.5f + (f32)((RNG_Next(0x20U) + 0x60) << 0xC);
                    } else {
                        var_r0_2 = (f32)((RNG_Next(0x20U) + 0x60) << 0xC) - 0.5f;
                    }
                    boss->unk_254 = (s32)(mainActor->position.x - (s32)var_r0_2);
                } else {
                    if ((s32)(RNG_Next(0x20U) + 0x60) > 0) {
                        var_r0_3 = 0.5f + (f32)((RNG_Next(0x20U) + 0x60) << 0xC);
                    } else {
                        var_r0_3 = (f32)((RNG_Next(0x20U) + 0x60) << 0xC) - 0.5f;
                    }
                    boss->unk_254 = (s32)(mainActor->position.x + (s32)var_r0_3);
                }
                boss->unk_258 = (s32)(mainActor->position.y);
                boss->unk_25C = -0x33000;
                func_ov018_020f574c((void*)boss, 3U, 1);
            }
            if (boss->unk_226 == 9) {
                func_ov018_020f58e4((void*)boss, 0x22);
            }
            if ((s32)(boss->unk_226) > 9) {
                func_ov018_020f58fc((void*)boss, 0x22, 0x23, 1);
            }
            func_02026590((void*)&boss->actor.position.x, boss->unk_254, (u16)(s16)(0x1E - boss->unk_226));
            func_02026590((void*)&boss->actor.position.y, boss->unk_258, (u16)(s16)(0x1E - boss->unk_226));
            func_02026590((void*)&boss->actor.position.z, boss->unk_25C, (u16)(s16)(0x1E - boss->unk_226));
            temp_r1_2 = boss->unk_226;
            if ((s32)temp_r1_2 <= 0x1E) {
                boss->unk_226 = (s16)(temp_r1_2 + 1);
                return;
            }
            func_ov018_020f58e4((void*)boss, 0x24);
            boss->unk_226 = 0;
            boss->unk_236 = (s16)(boss->unk_236 + 2);
            return;
        case 2:
            func_ov018_020f599c((void*)boss);
            if (boss->unk_226 == 0) {
                BtlSe_PlayAtMainX(0x1B8, boss->actor.position.x);
                BtlEnmAi_FacePlayer((void*)boss);
                boss->unk_258 = (s32)(mainActor->position.y);
                boss->unk_25C = -0x33000;
            }
            func_02026590((void*)&boss->actor.position.y, boss->unk_258, (u16)(s16)(0x1E - boss->unk_226));
            func_02026590((void*)&boss->actor.position.z, boss->unk_25C, (u16)(s16)(0x1E - boss->unk_226));
            temp_r1_3 = boss->unk_226;
            if ((s32)temp_r1_3 <= 0x1E) {
                boss->unk_226 = (s16)(temp_r1_3 + 1);
                return;
            }
            func_ov018_020f58e4((void*)boss, 0x24);
            boss->unk_226 = 0;
            boss->unk_236 = (s16)(boss->unk_236 + 1);
            return;
        case 3:
            if (boss->unk_226 == 0) {
                spawn2.position.x = boss->actor.position.x;
                spawn2.position.y = boss->actor.position.y;
                spawn2.position.z = boss->actor.position.z;
                spawn2.direction  = boss->sprite.flags & 1;
                func_ov018_020fb73c(boss, (Boss00AttackSpawn*)&spawn2);
                boss->unk_260 = 0x1000;
            }
            if (func_ov018_020f596c((void*)boss, 0x24) != 0) {
                spawn.position.x = boss->actor.position.x;
                spawn.position.y = boss->actor.position.y;
                spawn.position.z = boss->actor.position.z;
                spawn.direction  = boss->sprite.flags & 1;
                func_ov018_020fb704(boss, (Boss00AttackSpawn*)&spawn);
            }
            if (func_ov018_020f596c((void*)boss, 0x28) != 0) {
                boss->unk_258 = (s32)boss->actor.position.y;
                boss->unk_25C = (s32)(boss->actor.position.z - 0x18000);
                boss->unk_226 = 0;
                boss->unk_234 = 0xC;
                boss->unk_236 = (s16)(boss->unk_236 + 1);
            } else {
                boss->unk_226 = (s16)(boss->unk_226 + 1);
            }
            func_ov018_020f58fc((void*)boss, 0x24, 0x28, 1);
            return;
        case 4:
            func_ov018_020f599c((void*)boss);
            func_02026590((void*)&boss->actor.position.y, boss->unk_258, (u16)(s16)(boss->unk_234 - boss->unk_226));
            func_02026590((void*)&boss->actor.position.z, boss->unk_25C, (u16)(s16)(boss->unk_234 - boss->unk_226));
            func_02026590((void*)&boss->unk_260, 0, (u16)(s16)(0x1E - boss->unk_226));
            temp_r1_4 = boss->unk_226;
            if ((s32)temp_r1_4 <= (s32)(boss->unk_234)) {
                boss->unk_226 = (s16)(temp_r1_4 + 1);
                return;
            }
            boss->unk_226 = 0;
            boss->unk_236 = 0;
            BtlCollision_SetDisabled((void*)&boss->collider, 1);
            func_ov018_020f5f4c((void*)boss, func_ov018_020f60a0);
            return;
    }
}

void func_ov018_020f90d0(Boss00Lrg* boss) {
    s16          temp_r0_3;
    s16          temp_r1;
    s16          temp_r1_2;
    s16          temp_r1_3;
    s16          temp_r3;
    s32          temp_r0;
    s32          temp_r0_2;
    s32          var_r0;
    s32          var_r0_2;
    BattleActor* mainActor;

    temp_r3   = boss->unk_236;
    mainActor = gBattle->player;
    switch (temp_r3) {
        case 0:
            func_ov018_020f599c((void*)boss);
            if (boss->unk_226 == 0) {
                boss->actor.flags |= 0x10000000;
                BtlEnmAi_FacePlayer((void*)boss);
                temp_r0 = mainActor->position.x;
                if (boss->sprite.flags & 1) {
                    var_r0 = temp_r0 - 0x60000;
                } else {
                    var_r0 = temp_r0 + 0x60000;
                }
                boss->unk_254 = var_r0;
                boss->unk_258 = (s32)(mainActor->position.y);
                boss->unk_25C = (s32)(mainActor->position.z - 0x100000);
                BtlSe_PlayAtMainX(0x1B8, boss->actor.position.x);
            }
            func_02026590((void*)&boss->actor.position.x, boss->unk_254, (u16)(s16)(0x3C - boss->unk_226));
            func_02026590((void*)&boss->actor.position.y, boss->unk_258, (u16)(s16)(0x3C - boss->unk_226));
            func_02026590((void*)&boss->actor.position.z, boss->unk_25C, (u16)(s16)(0x3C - boss->unk_226));
            temp_r1 = boss->unk_226;
            if ((s32)temp_r1 <= 0x78) {
                boss->unk_226 = (s16)(temp_r1 + 1);
                return;
            }
            boss->unk_226 = 0;
            boss->unk_236 = (s16)(boss->unk_236 + 1);
            return;
        case 1:
            if (boss->unk_226 == 0) {
                func_ov018_020fc378((void*)boss);
            }
            temp_r1_2 = boss->unk_226;
            if ((s32)temp_r1_2 <= 2) {
                boss->unk_226 = (s16)(temp_r1_2 + 1);
                return;
            }
            boss->unk_226 = 0;
            boss->unk_236 = (s16)(boss->unk_236 + 1);
            return;
        case 2:
            if (boss->unk_226 == 0) {
                temp_r0_2 = boss->actor.position.x;
                if (boss->sprite.flags & 1) {
                    var_r0_2 = temp_r0_2 + 0x200000;
                } else {
                    var_r0_2 = temp_r0_2 - 0x200000;
                }
                boss->unk_254 = var_r0_2;
                boss->unk_25C = 0;
                func_ov018_020f574c((void*)boss, 0x35U, 1);
                BtlSe_PlayAtMainX(0x1BD, boss->actor.position.x);
            }
            func_02026590((void*)&boss->actor.position.x, boss->unk_254, (u16)(s16)(0x3C - boss->unk_226));
            func_02026590((void*)&boss->actor.position.z, boss->unk_25C, (u16)(s16)(0x19 - boss->unk_226));
            temp_r0_3 = boss->unk_226;
            if ((s32)temp_r0_3 > 0x32) {
                func_02026590((void*)&boss->actor.position.z, -0x10000, (u16)(s16)(0x3C - temp_r0_3));
            }
            temp_r1_3 = boss->unk_226;
            if ((s32)temp_r1_3 <= 0x3C) {
                boss->unk_226 = (s16)(temp_r1_3 + 1);
                return;
            }
            func_ov018_020f5f4c((void*)boss, func_ov018_020f60a0);
            return;
    }
}

void func_ov018_020f9354(Boss00Lrg* boss) {
    BattleAttackInfo attack5;
    BattleAttackInfo attack4;
    BattleAttackInfo attack3;
    BattleAttackInfo attack2;
    BattleAttackInfo attack1;
    BattleAttackInfo attack0;

    s16          temp_ip;
    s16          temp_r1_3;
    s16          temp_r1_4;
    s16          temp_r1_5;
    s16          temp_r1_6;
    s16          temp_r2_2;
    s16          temp_r2_3;
    s32          temp_r0;
    s32          temp_r0_11;
    s32          temp_r0_13;
    s32          temp_r0_15;
    s32          temp_r0_17;
    s32          temp_r0_18;
    s32          temp_r0_19;
    s32          temp_r0_2;
    s32          temp_r0_3;
    s32          temp_r0_4;
    s32          temp_r0_6;
    s32          temp_r0_7;
    s32          temp_r0_9;
    s32          temp_r1;
    s32          temp_r2;
    s32          y;
    s32          flipped;
    s32          x;
    s32          z;
    s32          var_r0;
    s32          var_r0_12;
    s32          var_r0_16;
    s32          var_r0_26;
    s32          var_r0_27;
    s32          var_r0_2;
    s32          var_r0_3;
    s32          var_r0_7;
    BattleStage* camera;
    BattleActor* mainActor;

    temp_ip   = boss->unk_236;
    flipped   = boss->sprite.flags & 1;
    camera    = &gBattle->stages[0];
    mainActor = gBattle->player;
    x         = boss->actor.position.x;
    y         = boss->actor.position.y;
    z         = boss->actor.position.z;
    switch (temp_ip) { /* switch 1; irregular */
        case 0:
            func_ov018_020f599c((void*)boss);
            if (boss->unk_226 == 0) {
                temp_r1 = boss->actor.position.x;
                if ((temp_r1 < 0) || (temp_r1 > (s32)camera->width)) {
                    func_ov018_020f5f4c((void*)boss, func_ov018_020f6ac0);
                    return;
                }
                temp_r2 = mainActor->position.x;
                if (((temp_r1 < temp_r2) && !(boss->sprite.flags & 1)) || ((temp_r1 >= temp_r2) && (boss->sprite.flags & 1))) {
                    BtlEnmAi_TurnAround((void*)boss);
                }
                BtlSe_PlayAtMainX(0x1B8, boss->actor.position.x);
                temp_r0 = boss->actor.position.x;
                if (boss->sprite.flags & 1) {
                    var_r0 = temp_r0 + 0x32000;
                } else {
                    var_r0 = temp_r0 - 0x32000;
                }
                boss->unk_254 = var_r0;
                boss->unk_25C = -0x40000;
                boss->unk_234 = 0x14;
                goto block_17;
            }
        block_17:
            func_02026590((void*)&boss->actor.position.x, boss->unk_254, (u16)(s16)(boss->unk_234 - boss->unk_226));
            func_02026590((void*)&boss->actor.position.z, boss->unk_25C, (u16)(s16)(boss->unk_234 - boss->unk_226));
            temp_r2_2 = boss->unk_226;
            if ((s32)temp_r2_2 <= (s32)(boss->unk_234)) {
                boss->unk_226 = (s16)(temp_r2_2 + 1);
                return;
            }
            boss->unk_226 = 0;
            boss->unk_236 = (s16)(boss->unk_236 + 1);
            return;
        case 1:
            switch (boss->unk_232) {
                default:
                    return;
                case 0:
                    if (boss->unk_226 == 0) {
                        func_ov018_020f574c((void*)boss, 0x2EU, 1);
                        temp_r0_2 = boss->actor.position.x;
                        if (boss->sprite.flags & 1) {
                            boss->unk_254 = (s32)(temp_r0_2 + 0x10000);
                        } else {
                            boss->unk_254 = (s32)(temp_r0_2 - 0x10000);
                        }
                    }
                    func_02026590((void*)&boss->actor.position.x, boss->unk_254, (u16)(s16)(4 - boss->unk_226));
                    if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite.sprite) != 0) {
                        boss->unk_226 = 0;
                        boss->unk_232 = (s16)(boss->unk_232 + 1);
                        return;
                    }
                    boss->unk_226 = (s16)(boss->unk_226 + 1);
                    return;
                case 1:
                    if (boss->unk_226 == 0) {
                        func_ov018_020f574c((void*)boss, 0x2FU, 1);
                        temp_r0_3 = boss->actor.position.x;
                        if (boss->sprite.flags & 1) {
                            var_r0_2 = temp_r0_3 + 0x8000;
                        } else {
                            var_r0_2 = temp_r0_3 - 0x8000;
                        }
                        boss->unk_254 = var_r0_2;
                        boss->unk_25C = (s32)(boss->actor.position.z + 0x8000);
                    }
                    func_02026590((void*)&boss->actor.position.x, boss->unk_254, (u16)(s16)(4 - boss->unk_226));
                    func_02026590((void*)&boss->actor.position.z, boss->unk_25C, (u16)(s16)(4 - boss->unk_226));
                    if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite.sprite) != 0) {
                        boss->unk_226 = 0;
                        boss->unk_232 = (s16)(boss->unk_232 + 1);
                        return;
                    }
                    boss->unk_226 = (s16)(boss->unk_226 + 1);
                    return;
                case 2:
                    if (boss->unk_226 == 0) {
                        func_ov018_020f574c((void*)boss, 0x30U, 1);
                        BtlSe_PlayAtMainX(0x1BB, boss->actor.position.x);
                        temp_r0_4 = boss->actor.position.x;
                        if (boss->sprite.flags & 1) {
                            var_r0_3 = temp_r0_4 - 0x10000;
                        } else {
                            var_r0_3 = temp_r0_4 + 0x10000;
                        }
                        boss->unk_254 = var_r0_3;
                        boss->unk_258 = (s32)(boss->actor.position.y + 0x8000);
                        boss->unk_25C = (s32)(boss->actor.position.z + 0x10000);
                        boss->unk_268 = 0;
                    }
                    if (boss->unk_268 == 0) {
                        attack5            = *BtlHit_GetAttackInfo(0xDDU);
                        attack5.halfDepth  = 0x60;
                        attack5.halfWidth  = 0x40;
                        attack5.halfHeight = 0x20;
                        temp_r0_6 = BtlEnmAi_AttackAtWithInfo(&attack5, (void*)boss, x + FX32_CONVERT(flipped ? 0x60 : -0x60),
                                                              y - 0x8000, z - 0x30000);
                        boss->unk_268 = temp_r0_6;
                        if (temp_r0_6 == 1) {
                            BtlSe_PlayAtMainX(0x1B7, boss->actor.position.x);
                        }
                    }
                    func_02026590((void*)&boss->actor.position.x, boss->unk_254, (u16)(s16)(4 - boss->unk_226));
                    func_02026590((void*)&boss->actor.position.y, boss->unk_258, (u16)(s16)(4 - boss->unk_226));
                    func_02026590((void*)&boss->actor.position.z, boss->unk_25C, (u16)(s16)(4 - boss->unk_226));
                    if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite.sprite) != 0) {
                        boss->unk_226 = 0;
                        boss->unk_232 = (s16)(boss->unk_232 + 1);
                        return;
                    }
                    boss->unk_226 = (s16)(boss->unk_226 + 1);
                    return;
                case 3:
                    if (boss->unk_226 == 0) {
                        func_ov018_020f574c((void*)boss, 0x31U, 1);
                        temp_r0_7 = boss->actor.position.x;
                        if (boss->sprite.flags & 1) {
                            var_r0_7 = temp_r0_7 - 0x40000;
                        } else {
                            var_r0_7 = temp_r0_7 + 0x40000;
                        }
                        boss->unk_254 = var_r0_7;
                        boss->unk_258 = (s32)(boss->actor.position.y + 0x8000);
                        boss->unk_25C = (s32)(boss->actor.position.z + 0x10000);
                    }
                    if (boss->unk_268 == 0) {
                        attack4            = *BtlHit_GetAttackInfo(0xDDU);
                        attack4.halfDepth  = 0x80;
                        attack4.halfWidth  = 0x40;
                        attack4.halfHeight = 0x30;
                        temp_r0_9 = BtlEnmAi_AttackAtWithInfo(&attack4, (void*)boss, x + FX32_CONVERT(flipped ? 0x60 : -0x60),
                                                              y - 0x10000, z);
                        boss->unk_268 = temp_r0_9;
                        if (temp_r0_9 == 1) {
                            BtlSe_PlayAtMainX(0x1B7, boss->actor.position.x);
                        }
                    }
                    func_02026590((void*)&boss->actor.position.x, boss->unk_254, (u16)(s16)(4 - boss->unk_226));
                    func_02026590((void*)&boss->actor.position.y, boss->unk_258, (u16)(s16)(4 - boss->unk_226));
                    func_02026590((void*)&boss->actor.position.z, boss->unk_25C, (u16)(s16)(4 - boss->unk_226));
                    if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite.sprite) != 0) {
                        boss->unk_226 = 0;
                        boss->unk_232 = (s16)(boss->unk_232 + 1);
                        func_ov018_020f574c((void*)boss, 0x32U, 1);
                        return;
                    }
                    boss->unk_226 = (s16)(boss->unk_226 + 1);
                    return;
                case 4:
                    if (boss->unk_226 == 0) {
                        if (flipped != 0) {
                            var_r0_12 = x - 0x10000;
                        } else {
                            var_r0_12 = x + 0x10000;
                        }
                        boss->unk_254 = var_r0_12;
                        boss->unk_258 = (s32)(boss->actor.position.y - 0x10000);
                        boss->unk_25C = (s32)(boss->actor.position.z - 0x18000);
                    }
                    if (boss->unk_268 == 0) {
                        attack3            = *BtlHit_GetAttackInfo(0xDDU);
                        attack3.halfHeight = 0x20;
                        attack3.halfWidth  = 0x80;
                        attack3.halfDepth  = 0x40;
                        temp_r0_11 = BtlEnmAi_AttackAtWithInfo(&attack3, (void*)boss, x + FX32_CONVERT(flipped ? 0x20 : -0x20),
                                                               y, z + 0x30000);
                        boss->unk_268 = temp_r0_11;
                        if (temp_r0_11 == 1) {
                            BtlSe_PlayAtMainX(0x1B7, boss->actor.position.x);
                        }
                    }
                    func_02026590((void*)&boss->actor.position.x, boss->unk_254, (u16)(s16)(4 - boss->unk_226));
                    func_02026590((void*)&boss->actor.position.y, boss->unk_258, (u16)(s16)(4 - boss->unk_226));
                    func_02026590((void*)&boss->actor.position.z, boss->unk_25C, (u16)(s16)(4 - boss->unk_226));
                    temp_r1_3 = boss->unk_226;
                    if ((s32)temp_r1_3 <= 4) {
                        boss->unk_226 = (s16)(temp_r1_3 + 1);
                        return;
                    }
                    boss->unk_226 = 0;
                    boss->unk_232 = (s16)(boss->unk_232 + 1);
                    return;
                case 5:
                    if (boss->unk_226 == 0) {
                        if (flipped != 0) {
                            var_r0_16 = x - 0x8000;
                        } else {
                            var_r0_16 = x + 0x8000;
                        }
                        boss->unk_254 = var_r0_16;
                        boss->unk_25C = (s32)(boss->actor.position.z - 0x18000);
                    }
                    if (boss->unk_268 == 0) {
                        attack2            = *BtlHit_GetAttackInfo(0xDDU);
                        attack2.halfWidth  = 0x20;
                        attack2.halfHeight = 0x10;
                        attack2.halfDepth  = 0x40;
                        temp_r0_13 = BtlEnmAi_AttackAtWithInfo(&attack2, (void*)boss, x + FX32_CONVERT(flipped ? -0x20 : 0x20),
                                                               y, z - 0x20000);
                        boss->unk_268 = temp_r0_13;
                        if (temp_r0_13 == 1) {
                            BtlSe_PlayAtMainX(0x1B7, boss->actor.position.x);
                        }
                    }
                    func_02026590((void*)&boss->actor.position.x, boss->unk_254, (u16)(s16)(5 - boss->unk_226));
                    func_02026590((void*)&boss->actor.position.z, boss->unk_25C, (u16)(s16)(5 - boss->unk_226));
                    temp_r1_4 = boss->unk_226;
                    if ((s32)temp_r1_4 <= 4) {
                        boss->unk_226 = (s16)(temp_r1_4 + 1);
                        return;
                    }
                    boss->unk_226 = 0;
                    boss->unk_232 = (s16)(boss->unk_232 + 1);
                    return;
                case 6:
                    if (boss->unk_226 == 0) {
                        boss->unk_25C = (s32)(z - 0x8000);
                    }
                    if (boss->unk_268 == 0) {
                        attack1            = *BtlHit_GetAttackInfo(0xDDU);
                        attack1.halfWidth  = 0x20;
                        attack1.halfHeight = 0x10;
                        attack1.halfDepth  = 0x40;
                        temp_r0_15 = BtlEnmAi_AttackAtWithInfo(&attack1, (void*)boss, x + FX32_CONVERT(flipped ? -0x20 : 0x20),
                                                               y, z - 0x20000);
                        boss->unk_268 = temp_r0_15;
                        if (temp_r0_15 == 1) {
                            BtlSe_PlayAtMainX(0x1B7, boss->actor.position.x);
                        }
                    }
                    func_02026590((void*)&boss->actor.position.z, boss->unk_25C, (u16)(s16)(5 - boss->unk_226));
                    temp_r1_5 = boss->unk_226;
                    if ((s32)temp_r1_5 <= 4) {
                        boss->unk_226 = (s16)(temp_r1_5 + 1);
                        return;
                    }
                    boss->unk_226 = 0;
                    boss->unk_232 = (s16)(boss->unk_232 + 1);
                    return;
                case 7:
                    if (boss->unk_226 == 0) {
                        boss->unk_25C = (s32)(z - 0x8000);
                    }
                    if (boss->unk_268 == 0) {
                        attack0            = *BtlHit_GetAttackInfo(0xDDU);
                        attack0.halfWidth  = 0x20;
                        attack0.halfHeight = 0x10;
                        attack0.halfDepth  = 0x40;
                        temp_r0_17 = BtlEnmAi_AttackAtWithInfo(&attack0, (void*)boss, x + FX32_CONVERT(flipped ? -0x20 : 0x20),
                                                               y, z - 0x20000);
                        boss->unk_268 = temp_r0_17;
                        if (temp_r0_17 == 1) {
                            BtlSe_PlayAtMainX(0x1B7, boss->actor.position.x);
                        }
                    }
                    func_02026590((void*)&boss->actor.position.z, boss->unk_25C, (u16)(s16)(5 - boss->unk_226));
                    temp_r1_6 = boss->unk_226;
                    if ((s32)temp_r1_6 <= 0xA) {
                        boss->unk_226 = (s16)(temp_r1_6 + 1);
                        return;
                    }
                    boss->unk_226 = 0;
                    boss->unk_232 = (s16)(boss->unk_232 + 1);
                    return;
                case 8:
                    if (boss->unk_226 == 0) {
                        func_ov018_020f574c((void*)boss, 0x33U, 1);
                        boss->unk_25C = (s32)(boss->actor.position.z + 0x8000);
                    }
                    func_02026590((void*)&boss->actor.position.z, boss->unk_25C, (u16)(s16)(5 - boss->unk_226));
                    if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite.sprite) != 0) {
                        boss->unk_226 = 0;
                        boss->unk_232 = (s16)(boss->unk_232 + 1);
                        return;
                    }
                    boss->unk_226 = (s16)(boss->unk_226 + 1);
                    return;
                case 9:
                    if (boss->unk_226 == 0) {
                        func_ov018_020f574c((void*)boss, 0x34U, 1);
                        temp_r0_18 = boss->actor.position.x;
                        if (boss->sprite.flags & 1) {
                            var_r0_26 = temp_r0_18 - 0x10000;
                        } else {
                            var_r0_26 = temp_r0_18 + 0x10000;
                        }
                        boss->unk_254 = var_r0_26;
                        boss->unk_25C = (s32)(boss->actor.position.z + 0x10000);
                    }
                    func_02026590((void*)&boss->actor.position.x, boss->unk_254, (u16)(s16)(5 - boss->unk_226));
                    func_02026590((void*)&boss->actor.position.z, boss->unk_25C, (u16)(s16)(5 - boss->unk_226));
                    if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite.sprite) != 0) {
                        boss->unk_226 = 0;
                        boss->unk_232 = 0;
                        boss->unk_236 = (s16)(boss->unk_236 + 1);
                        return;
                    }
                    boss->unk_226 = (s16)(boss->unk_226 + 1);
                    return;
            }
            break;
        case 2:
            func_ov018_020f599c((void*)boss);
            if (boss->unk_226 == 0) {
                boss->unk_268 = 0;
                BtlEnmAi_TurnAround((void*)boss);
                temp_r0_19 = boss->actor.position.x;
                if (boss->sprite.flags & 1) {
                    var_r0_27 = temp_r0_19 + 0x32000;
                } else {
                    var_r0_27 = temp_r0_19 - 0x32000;
                }
                boss->unk_254 = var_r0_27;
                boss->unk_25C = -0x20000;
                boss->unk_234 = 0x1E;
            }
            func_02026590((void*)&boss->actor.position.x, boss->unk_254, (u16)(s16)(boss->unk_234 - boss->unk_226));
            func_02026590((void*)&boss->actor.position.z, boss->unk_25C, (u16)(s16)(boss->unk_234 - boss->unk_226));
            temp_r2_3 = boss->unk_226;
            if ((s32)temp_r2_3 <= (s32)(boss->unk_234)) {
                boss->unk_226 = (s16)(temp_r2_3 + 1);
                return;
            }
            func_ov018_020f5f4c((void*)boss, func_ov018_020f60a0);
            return;
    }
}

void func_ov018_020fa234(Boss00Lrg* boss) {
    Boss00AttackSpawn spawn;

    s16          temp_r1;
    s16          temp_r1_3;
    s16          temp_r1_4;
    s16          temp_r3;
    s16          var_r0;
    s16          var_r0_2;
    s32          temp_r0;
    s32          temp_r2;
    s32          temp_r4_2;
    s32          temp_r6_2;
    s32          temp_r6_3;
    s32          var_r1;
    s32          var_r1_2;
    s32          var_r7;
    u32          temp_r0_2;
    u32          temp_r1_2;
    u32          var_r2;
    BattleActor* mainActor;

    temp_r3   = boss->unk_236;
    mainActor = gBattle->player;
    switch (temp_r3) {
        case 0:
            if (boss->unk_226 == 0) {
                func_ov018_020f58e4((void*)boss, 0x29);
                BtlSe_PlayAtMainX(0x1B8, boss->actor.position.x);
            }
            temp_r1 = boss->unk_226;
            if ((s32)temp_r1 <= 0xA) {
                boss->unk_226 = (s16)(temp_r1 + 1);
                return;
            }
            boss->unk_226 = 0;
            boss->unk_22A = 0;
            boss->unk_236 = (s16)(boss->unk_236 + 1);
            return;
        case 1:
            func_ov018_020f58fc((void*)boss, 0x29, 0x2D, 0);
            if ((boss->unk_226 - (0x1A * ((boss->unk_226 / 26)))) == 0) {
                temp_r6_2 = gBattle->stages[0].width;
                temp_r4_2 = boss->actor.position.x;
                temp_r6_3 = temp_r6_2 + ((u32)temp_r6_2 >> 0x1F);
                if (temp_r4_2 < (s32)(temp_r6_3 >> 1)) {
                    var_r7 = 1;
                } else {
                    var_r7 = 3;
                }
                temp_r0 = (s32)((s32)(mainActor->position.x) >> 0xC) / (s32)((s32)((gBattle->stages[0].width / 5)) >> 0xC);
                if ((s32)(temp_r0 - var_r7) < 0) {
                    if (temp_r4_2 < (s32)(temp_r6_3 >> 1)) {
                        var_r1 = 1;
                    } else {
                        var_r1 = 3;
                    }
                    var_r2 = 0 - (temp_r0 - var_r1);
                } else {
                    if (temp_r4_2 < (s32)(temp_r6_3 >> 1)) {
                        var_r1_2 = 1;
                    } else {
                        var_r1_2 = 3;
                    }
                    var_r2 = temp_r0 - var_r1_2;
                }
                spawn.position.x = temp_r4_2;
                spawn.position.y = boss->actor.position.y;
                spawn.position.z = boss->actor.position.z;
                spawn.direction  = boss->sprite.flags & 1;
                temp_r0_2        = boss->unk_230 - 0x29;
                temp_r1_2        = temp_r0_2 >> 0x1F;
                if ((((s32)temp_r0_2 % 2)) != 0) {
                    if (var_r2 != 0) {
                        var_r0 = 1;
                    } else {
                        var_r0 = 0;
                    }
                    spawn.unk_0E = var_r0;
                } else {
                    if (((s32)(var_r2 + (var_r2 >> 0x1F)) >> 1) != 0) {
                        var_r0_2 = 2;
                    } else {
                        var_r0_2 = 1;
                    }
                    spawn.unk_0E = var_r0_2;
                }
                func_ov018_020fc0e4((void*)boss, &spawn);
            }
            temp_r1_3 = boss->unk_226;
            if ((s32)temp_r1_3 < 0x34) {
                boss->unk_226 = (s16)(temp_r1_3 + 1);
                return;
            }
            boss->unk_226 = 0;
            boss->unk_22A = (s16)(boss->unk_22A + 1);
            boss->unk_236 = (s16)(boss->unk_236 + 1);
            return;
        case 2:
            func_ov018_020f58fc((void*)boss, 0x29, 0x2D, 0);
            temp_r1_4 = boss->unk_226;
            if ((s32)temp_r1_4 > 0x46) {
                temp_r2 = boss->sprite.flags & 1;
                if ((((temp_r2 != 0) && ((s32)(mainActor->position.x) < (s32)boss->actor.position.x)) ||
                     ((temp_r2 == 0) && ((s32)(mainActor->position.x) > (s32)boss->actor.position.x)) ||
                     (RNG_Next(4U) == 0)) &&
                    ((s32)(boss->unk_22A) >= 3))
                {
                    boss->unk_22A = 0;
                    func_ov018_020f5f4c((void*)boss, func_ov018_020f755c);
                    return;
                }
                boss->unk_226 = 0;
                boss->unk_236 = (s16)(boss->unk_236 - 1);
                return;
            }
            boss->unk_226 = (s16)(temp_r1_4 + 1);
            return;
    }
}

void func_ov018_020fa50c(Boss00Lrg* boss) {
    Boss00AttackSpawn spawn2;
    Boss00AttackSpawn spawn;

    s16          temp_r1_2;
    s16          temp_r1_3;
    s16          temp_r3;
    s32          temp_r0_2;
    s32          temp_r0_3;
    s32          temp_r0_4;
    s32          var_r0;
    s32          var_r0_2;
    BattleActor* mainActor;

    temp_r3   = boss->unk_236;
    mainActor = gBattle->player;
    switch (temp_r3) {
        case 0:
            if (boss->unk_226 == 0) {
                BtlSe_PlayAtMainX(0x1B8, boss->actor.position.x);
                if ((s32)(mainActor->position.x) < (s32)((gBattle->stages[0].width / 2))) {
                    BtlEnmAi_SetFacing((void*)boss, 1);
                } else {
                    BtlEnmAi_SetFacing((void*)boss, 0);
                }
                if (boss->sprite.flags & 1) {
                    var_r0 = 0x40000;
                } else {
                    var_r0 = gBattle->stages[0].width - 0x40000;
                }
                boss->unk_254 = var_r0;
                data_ov018_020ff646 |= 0x20;
                boss->unk_258 = (s32)((gBattle->stages[0].height / 2));
                boss->unk_25C = -0x20000;
                func_ov018_020f58e4((void*)boss, 0x22);
            }
            func_02026590((void*)&boss->actor.position.x, boss->unk_254, (u16)(0x1E - boss->unk_226));
            func_02026590((void*)&boss->actor.position.y, boss->unk_258, (u16)(0x1E - boss->unk_226));
            func_02026590((void*)&boss->actor.position.z, boss->unk_25C, (u16)(0x1E - boss->unk_226));
            func_ov018_020f58fc((void*)boss, 0x22, 0x23, 1);
            temp_r1_2 = boss->unk_226;
            if ((s32)temp_r1_2 <= 0x1E) {
                boss->unk_226 = (s16)(temp_r1_2 + 1);
                return;
            }
            boss->unk_226 = 0;
            boss->unk_236 = (s16)(boss->unk_236 + 1);
            return;
        case 1:
            if (boss->unk_226 == 0) {
                func_ov018_020f58e4((void*)boss, 0x36);
                temp_r0_2 = boss->actor.position.x;
                if (boss->sprite.flags & 1) {
                    var_r0_2 = temp_r0_2 - 0x8000;
                } else {
                    var_r0_2 = temp_r0_2 + 0x8000;
                }
                boss->unk_254 = var_r0_2;
                boss->unk_25C = (s32)(boss->actor.position.z - 0x10000);
                boss->unk_226 = (s16)(boss->unk_226 + 1);
            }
            if ((s32)(boss->unk_230) > 0x39) {
                func_02026590((void*)&boss->actor.position.x, boss->unk_254, (u16)(0x10 - boss->unk_226));
                func_02026590((void*)&boss->actor.position.z, boss->unk_25C, (u16)(0x10 - boss->unk_226));
                boss->unk_226 = (s16)(boss->unk_226 + 1);
            }
            if (func_ov018_020f596c((void*)boss, 0x39) != 0) {
                data_ov018_020ff646 &= ~0x20;
                temp_r0_3 = boss->actor.position.x;
                if (boss->sprite.flags & 1) {
                    spawn2.position.x = temp_r0_3 + 0x20000;
                } else {
                    spawn2.position.x = temp_r0_3 - 0x20000;
                }
                spawn2.position.y = boss->actor.position.y + 0x8000;
                spawn2.position.z = -0x30000;
                spawn2.direction  = 0x96;
                spawn2.unk_0E     = 0;
                func_ov018_020fcc24((void*)boss, &spawn2);
            }
            if (func_ov018_020f596c((void*)boss, 0x3C) != 0) {
                temp_r0_4 = boss->actor.position.x;
                if (boss->sprite.flags & 1) {
                    spawn.position.x = temp_r0_4 + 0x40000;
                } else {
                    spawn.position.x = temp_r0_4 - 0x40000;
                }
                spawn.position.y = boss->actor.position.y - 0x14000;
                spawn.position.z = -0x30000;
                spawn.direction  = 0x78;
                spawn.unk_0E     = 0;
                func_ov018_020fcc24((void*)boss, &spawn);
            }
            if (func_ov018_020f596c((void*)boss, 0x3F) != 0) {
                boss->unk_226 = 0;
                boss->unk_236 = (s16)(boss->unk_236 + 1);
                boss->unk_258 = (s32)(boss->actor.position.y + 0x20000);
                boss->unk_25C = (s32)(boss->actor.position.z - 0x28000);
            }
            func_ov018_020f58fc((void*)boss, 0x36, 0x3F, 1);
            return;
        case 2:
            func_ov018_020f599c((void*)boss);
            func_02026590((void*)&boss->actor.position.y, boss->unk_258, (u16)(0x118 - boss->unk_226));
            func_02026590((void*)&boss->actor.position.z, boss->unk_25C, (u16)(0x118 - boss->unk_226));
            temp_r1_3 = boss->unk_226;
            if ((s32)temp_r1_3 <= 0x140) {
                boss->unk_226 = (s16)(temp_r1_3 + 1);
                return;
            }
            func_ov018_020f5f4c((void*)boss, func_ov018_020f60a0);
            return;
    }
}

s32 func_ov018_020fa924(TaskPool* pool, Task* task, void* args) {
    u16                temp_r3;
    BattleEnemyParams* temp_r4;
    BattleSpriteDesc*  temp_r5;
    Boss00Lrg*         boss;

    boss = task->data;
    MI_CpuSet((void*)boss, 0U, 0x274U);
    data_ov018_020ff648[0] = 0;
    BtlEnmMgr_InitActor((void*)boss, (void*)args);
    temp_r5                = BtlEnmMgr_GetSpriteDesc((void*)boss);
    temp_r4                = BtlEnmMgr_GetParams((void*)boss);
    boss->actor.position.x = -0x100000;
    boss->actor.position.y = -0x20000;
    boss->actor.position.z = 0;
    boss->homeX            = (s32)(boss->actor.position.x);
    boss->homeY            = (s32)(boss->actor.position.y);
    boss->homeZ            = (s32)(boss->actor.position.z);
    boss->unk_240          = 1;
    boss->unk_238          = 0;
    boss->unk_250          = 0;
    boss->unk_228          = 0;
    *(s16*)&boss->unk_264  = 0;
    temp_r3                = temp_r5->entry;
    BtlEnmMgr_LoadSprite(0, (void*)&boss->sprite.sprite, &data_ov018_020fedf0, (void*)temp_r5->table, (u16)(s32)temp_r3,
                         (u16)(s32)(temp_r5->paletteEntry), (u16)(s32)(temp_r5->charTiles), 2, 2U,
                         (s16)(s32)((s16*)(void*)((const u8*)data_ov018_020fee5c))[temp_r3]);
    BtlEnmAi_FacePlayer((void*)boss);
    boss->actor.flags |= 0x10000000;
    BtlCollision_Add((void*)&boss->collider, 1, (s32)(temp_r4->collisionRadius), (s32)(temp_r4->collisionHeight));
    BtlHit_LoadSparkForActor(0, (void*)&boss->subSprite, (void*)boss);
    BtlEnmAi_AddToMainList((void*)boss);
    func_ov018_020f56ec((void*)((BattleActor*)boss));
    func_ov018_020f5f4c((void*)((BattleActor*)boss), func_ov018_020f5fac);
    return 1;
}

s32 func_ov018_020faa78(TaskPool* pool, Task* task, void* args) {
    Boss00LrgCallback  temp_r1_3;
    s16                temp_r1_2;
    s16                temp_r2;
    s32                temp_r0_4;
    s32                var_r0;
    u16                temp_r0_5;
    u16                temp_r1;
    Boss00Lrg*         boss;
    BattleActor*       mainActor;
    BattleEnemyParams* temp_r6;

    boss      = task->data;
    mainActor = gBattle->player;
    temp_r6   = BtlEnmMgr_GetParams((void*)boss);
    if (BtlEnmMgr_IsPausedForSpecial((void*)boss) != 0) {
        return 1;
    }
    if ((s32)(boss->unk_238) < 5) {
        temp_r1 = boss->flags18C;
        if (data_ov018_020ff646 & 3) {
            if (temp_r1 & 0x100) {
                boss->flags18C = (u16)(temp_r1 & ~0x100);
            }
        } else {
            boss->flags18C = (u16)(temp_r1 | 0x100);
        }
    }
    if (!(boss->flags18C & 0x1000)) {
        if (((data_ov018_020ff646 & 0x13) == 3) && ((s32)(boss->unk_238) < 4)) {
            if ((u32)data_ov018_020ff642 < 0xCU) {
                func_ov018_020f5f28((void*)&boss->actor);
                func_ov018_020f5f4c((void*)&boss->actor, func_ov018_020f60a0);
            } else {
                func_ov018_020f5f28((void*)&boss->actor);
                func_ov018_020f5f4c((void*)&boss->actor, func_ov018_020f8280);
            }
        } else if (((s32)(data_ov018_020ff646 & ~0xC) > 0) && (boss->unk_238 == 0)) {
            func_ov018_020f5f28((void*)&boss->actor);
            func_ov018_020f5f4c((void*)&boss->actor, func_ov018_020f802c);
        }
    }
    switch (data_ov018_020ff648[0]) { /* switch 1; irregular */
        case 0:
            if ((u32)(boss->unk_264) > 0x14U) {
                data_ov018_020ff648[0] += 1;
            }
            break;
        case 1:
            if ((u32)(boss->unk_264) > 0x3CU) {
                data_ov018_020ff648[0] += 1;
                boss->unk_244 = 1;
            }
            break;
        case 2:
            if ((u32)(boss->unk_264) > 0x64U) {
                data_ov018_020ff648[0] += 1;
                func_ov018_020f5f28((void*)&boss->actor);
                func_ov018_020f5f4c((void*)&boss->actor, func_ov018_020f86e0);
            }
            break;
    }
    switch ((data_ov018_020ff646 & 3)) {
        default:
            break;
        case 0:
            boss->actor.damageTakenPercent = 0;
            boss->unk_238                  = 0;
            break;
        case 1:
        case 2:
            boss->actor.damageTakenPercent = (s16)(((temp_r6->damageTakenPercent) / 2));
            switch (data_ov018_020ff648[0]) {
                default:
                    break;
                case 0:
                    boss->unk_238 = 1;
                    break;
                case 1:
                    boss->unk_238 = 2;
                    break;
                case 2:
                    boss->unk_238 = 3;
                    break;
                case 3:
                    boss->unk_238 = 5;
                    break;
            }
            break;
        case 3:
            boss->actor.damageTakenPercent = (s16)temp_r6->damageTakenPercent;
            if (data_ov018_020ff648[0] == 3) {
                boss->unk_238 = 5;
            } else {
                boss->unk_238 = 4;
            }
            break;
    }
    switch (CombatActor_PopPendingCommand((void*)&boss->actor)) { /* switch 4; irregular */
        case 1:
        case 2:
            temp_r1_2 = boss->actor.maxHp;
            temp_r2   = boss->actor.currentHp;
            if (boss->spriteIndex == 0) {
                var_r0 = (s32)((temp_r1_2 - temp_r2) * 0x64) / temp_r1_2;
            } else {
                var_r0 = (s32)((temp_r1_2 - temp_r2) * 0x78) / temp_r1_2;
            }
            boss->unk_264 = (u16)var_r0;
            temp_r0_4     = boss->actor.flags;
            if (temp_r0_4 & 0x4000) {
                boss->actor.flags = (s32)(temp_r0_4 & ~0x4000);
            }
            if ((boss->unk_238 == (data_ov018_020ff648[0] + 1)) && (boss->unk_22E == 0)) {
                boss->unk_22E = (s16)RNG_Next(5U);
            }
            if ((boss->unk_238 == 4) && (temp_r0_5 = boss->flags18C, ((temp_r0_5 & 0x200) != 0))) {
                boss->flags18C = (u16)(temp_r0_5 & ~0x200);
                func_ov018_020f5f98((void*)&boss->actor, func_ov018_020f87c8);
            } else {
                BtlSe_PlayAtMainX(0x1B9, boss->actor.position.x);
            }
            break;
        case 3:
            BtlCollision_SetDisabled((void*)&boss->collider, 1);
            func_ov018_020f573c((void*)&boss->actor);
            BtlEnmAi_DefeatAll();
            func_ov018_020f5f28((void*)&boss->actor);
            func_ov018_020f5f4c((void*)&boss->actor, func_ov018_020f8b48);
            break;
    }
    temp_r1_3 = boss->unk_23C;
    if (temp_r1_3 != NULL) {
        temp_r1_3(boss);
    }
    CombatActor_UpdateEffects(0, (void*)&boss->actor);
    data_ov018_020ff650 = (s32)(boss->actor.position.x - mainActor->position.x);
    data_ov018_020ff64c = (s32)(boss->actor.position.y - mainActor->position.y);
    data_ov018_020ff654 = boss->actor.position.z - mainActor->position.z;
    if (boss->collider.hitLayers != 0) {
        BtlCollision_ApplyPush((void*)&boss->collider, &boss->actor.position.x, &boss->actor.position.y,
                               &boss->actor.position.z);
    }
    if (!(boss->actor.flags & 0x10000000)) {
        BtlEnmMgr_ClampToStageX((void*)&boss->actor.position, 0x40000);
    }
    if (boss->unk_238 != 0) {
        BtlCollision_SetPosition((void*)&boss->collider, boss->actor.position.x, boss->actor.position.y,
                                 boss->actor.position.z);
    }
    BtlSprite_Update((void*)&boss->sprite.sprite);
    BtlSprite_Update((void*)&boss->subSprite);
    return (boss->unk_240);
}

s32 func_ov018_020faf00(TaskPool* pool, Task* task, void* args) {
    s32        temp_r0;
    s32        temp_r0_2;
    s32        temp_r6;
    Boss00Lrg* boss;

    boss    = task->data;
    temp_r0 = boss->actor.flags;
    if (temp_r0 & 1) {
        boss->actor.flags = (s32)(temp_r0 & ~1);
    }
    boss->sprite.sprite.unk_0A.raw = (u16)(boss->sprite.sprite.unk_0A.raw & ~1);
    if (!(boss->flags18C & 1)) {
        temp_r6   = BtlStage_ToScreenX(0, boss->actor.position.x);
        temp_r0_2 = BtlStage_ToScreenY(0, boss->actor.position.y, boss->actor.position.z);
        BtlSprite_SetPosition((void*)&boss->sprite.sprite, temp_r6, temp_r0_2);
        BtlSprite_SetSortKey((void*)&boss->sprite.sprite, 0x7FFFFFFF - (boss->actor.position.y + boss->unk_260));
        BtlSprite_Render((void*)&boss->sprite.sprite);
        boss->actor.screenX = (s16)temp_r6;
        boss->actor.screenY = (s16)temp_r0_2;
        if (!(boss->actor.flags & 0x80000000)) {
            BtlSprite_SetPosition((void*)&boss->sprite.sprite, BtlStage_ToScreenX(0, boss->actor.position.x),
                                  BtlStage_ToScreenY(0, boss->actor.position.y, 0));
            BtlHit_DrawSparkOnActor((void*)&boss->subSprite, (void*)boss);
        }
    }
    return 1;
}

s32 func_ov018_020fafe4(TaskPool* pool, Task* task, void* args) {
    Boss00Lrg* boss;
    void*      var_r5;
    void*      var_r5_2;

    boss = task->data;
    func_ov018_020f5f28((void*)((BattleActor*)boss));
    data_ov018_020ff644 = 0;
    data_ov018_020ff640 = 0;
    data_ov018_020ff642 = 0;
    var_r5              = BtlList_GetHead(&gBattle->enemiesMain);
    if (var_r5 != NULL) {
        do {
            BtlEnmAi_RemoveFromMainList((void*)var_r5);
            var_r5 = BtlList_GetNext(var_r5 + 0x178);
        } while (var_r5 != NULL);
    }
    var_r5_2 = BtlList_GetHead(&gBattle->enemiesSub);
    if (var_r5_2 != NULL) {
        do {
            BtlEnmAi_RemoveFromSubList((void*)var_r5_2);
            var_r5_2 = BtlList_GetNext(var_r5_2 + 0x178);
        } while (var_r5_2 != NULL);
    }
    BtlSprite_Release((void*)&boss->sprite.sprite);
    BtlSprite_Release((void*)&boss->subSprite);
    BtlCollision_Remove((void*)&boss->collider);
    func_ov018_020f573c((void*)((BattleActor*)boss));
    return 1;
}

s32 func_ov018_020fb0b0(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov018_020fedb0;
    return stages.iter[arg3](pool, task, arg2);
}
