#include "Battle/Enemy/Boss/Boss1516.h"

const s16 data_ov024_020f6570[2] = {
    2,
    21,
};

const s16 data_ov024_020f6574[3] = {
    0x000A,
    0x000A,
    0x0001,
};

// The first three words are signed frame displacements; retain the trailing initializer words and padding.
const s16 data_ov024_020f657a[17] = {
    0x000B,  0x0008, 0x0004, 0x0000, 0x4000,  0x2AAA,  0x1555,  -0x4000, -0x2AAA,
    -0x1555, 0x4000, 0x5556, 0x6AAB, -0x4000, -0x5556, -0x6AAB, 0x0000,
};

const BattleSpriteDesc data_ov024_020f659c = {&Iden_BtlBoss15, data_ov024_020f65f4, 0, 0x22, 100};

const BattleSpriteDesc data_ov024_020f65ac = {&Iden_BtlBoss15, data_ov024_020f65f4, 0, 0x23, 100};

const BattleSpriteDesc data_ov024_020f65bc = {(const BinIdentifier*)&Iden_BtlBoss15b, data_ov024_020f65f4, 0, 0x22, 100};

const BattleSpriteAnim data_ov024_020f65cc[5] = {
    {13, 15, 14, 0},
    {19, 21, 20, 0},
    {25, 27, 26, 0},
    {25, 27, 26, 1},
    {31, 33, 32, 0},
};

const BattleSpriteAnim data_ov024_020f65f4[31] = {
    { 1,  3,  2, 0},
    { 4,  6,  5, 0},
    { 4,  6,  5, 1},
    { 4,  6,  5, 2},
    { 4,  6,  5, 3},
    { 4,  6,  5, 4},
    { 4,  6,  5, 5},
    { 4,  6,  5, 6},
    { 4,  6,  5, 7},
    { 7,  9,  8, 0},
    { 7,  9,  8, 1},
    { 7,  9,  8, 2},
    {10, 12, 11, 0},
    {10, 12, 11, 1},
    {10, 12, 11, 2},
    {10, 12, 11, 3},
    {16, 18, 17, 0},
    {16, 18, 17, 1},
    {16, 18, 17, 2},
    {16, 18, 17, 3},
    {22, 24, 23, 0},
    {22, 24, 23, 1},
    {22, 24, 23, 2},
    {22, 24, 23, 3},
    {22, 24, 23, 4},
    {22, 24, 23, 5},
    {22, 24, 23, 6},
    {22, 24, 23, 7},
    {28, 30, 29, 0},
    {28, 30, 29, 1},
    {28, 30, 29, 2},
};

const Boss15StatePair data_ov024_020f66ec = {
    .steps = {func_ov024_020f2188, func_ov024_020f229c},
};

const Boss15StateTriple data_ov024_020f66f4 = {
    .steps = {func_ov024_020f2390, func_ov024_020f23ec, func_ov024_020f2450},
};

const TaskStages data_ov024_020f6700 = {
    func_ov024_020f24fc,
    func_ov024_020f25ac,
    func_ov024_020f281c,
    func_ov024_020f2830,
};

const TaskHandle data_ov024_020f6710 = {data_ov024_020f6bac, func_ov024_020f2844, 0x230};

const u32 data_ov024_020f671c = 0x00000016;

const BattleSpriteDesc* data_ov024_020f6ba0[3] = {
    &data_ov024_020f659c,
    &data_ov024_020f65ac,
    &data_ov024_020f65bc,
};

char data_ov024_020f6bac[20] = "Tsk_BtlBoss15_RG";

s32 func_ov024_020f1080(BattleEnemyActor* enemy) {
    s32               id      = enemy->group;
    BattleEnemyActor* partner = enemy->partner;
    return (id == 0x37 && partner->group == 0x3A) || (id == 0x38 && partner->group == 0x39) ||
           (id == 0x39 && partner->group == 0x38) || (id == 0x3A && partner->group == 0x37);
}

s32 func_ov024_020f10d8(void* arg0) {
    BattleEnemyActor* enemy = arg0;
    if (enemy->spriteIndex == 2) {
        return 1;
    }
    return 0;
}

void func_ov024_020f10ec(s32 scalar, Vec* src, Vec* dest) {
    Vec origin;

    origin.x = 0;
    origin.y = 0;
    origin.z = 0;
    Vec_MultAdd(scalar, src, &origin, dest);
}

void func_ov024_020f1118(BtlBoss15* boss, BattleSpriteDesc* setup, s16 arg2) {
    setup->iden         = BtlEnmMgr_GetSpriteDesc((void*)boss)->iden;
    setup->table        = data_ov024_020f65cc;
    setup->entry        = arg2;
    setup->paletteEntry = (u32)(arg2 - 2) <= 1 ? 0x25 : 0x24;
    setup->charTiles    = arg2 == 2 ? 0x10 : 0;
}

s32 func_ov024_020f1168(BtlBoss15* boss, s32 arg1, s32 arg2, s32 arg3, u16 arg4) {
    BattleEnemyShotSource shot;

    s16          temp_r0;
    s16          temp_r0_3;
    s16          temp_r0_5;
    s16          temp_r0_7;
    s32          temp_r2;
    u16          temp_r1_2;
    u16          temp_r1_3;
    u32          temp_r1;
    BattleActor* target;

    temp_r1 = boss->unk_1F4;
    target  = BtlEnmMgr_GetActorTarget((void*)boss);
    switch (temp_r1) {
        default:
            return 1;
        case 0:
            if (boss->unk_1EC == 0) {
                BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0x10U, 1);
                BtlEnmAi_FaceTarget((void*)boss);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite) != 0) {
                boss->unk_1EC = 0;
                boss->unk_1F4 = (u32)(boss->unk_1F4 + 1);
            } else {
                boss->unk_1EC = (s32)(boss->unk_1EC + 1);
            }

            return 1;
        case 1:
            if (boss->unk_1EC == 0) {
                BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0x11U, 1);
            }
            if (boss->sprite.sprite.frameTimer == 1) {
                temp_r1_2 = boss->sprite.sprite.currentFrame;
                if (boss->actor.isFlipped == 0) {
                    temp_r0 = data_ov024_020f657a[temp_r1_2 - 8];
                    boss->actor.position.x -= FX32_CONVERT(temp_r0);
                } else {
                    temp_r0_3 = data_ov024_020f657a[temp_r1_2 - 8];
                    boss->actor.position.x += FX32_CONVERT(temp_r0_3);
                }
            }
            if (boss->unk_1EC == 0xA) {
                temp_r2 = boss->actor.isFlipped;
                if (((temp_r2 == 0) && ((s32)(boss->actor.position.x - 0x28000) > (s32)(target->position.x))) ||
                    ((temp_r2 != 0) && ((s32)(boss->actor.position.x + 0x28000) < (s32)(target->position.x))))
                {
                    func_ov024_020f1118((void*)boss, &boss->shotLoadParams, 1);
                    func_ov003_020cc834(&shot, (void*)boss, &boss->shotLoadParams, arg1);
                    shot.core.flags |= 0x8000;
                    if (boss->actor.isFlipped != 0) {
                        shot.core.position.x += 0x28000;
                    } else {
                        shot.core.position.x -= 0x28000;
                    }
                    shot.core.position.z -= 0x20000;
                    if (boss->spriteIndex == 1) {
                        shot.sound = 0x2A6;
                    } else {
                        shot.sound = 0x2A3;
                    }
                    boss->unk_1E8 = func_ov003_020cf81c(&shot, arg2, arg3, arg4, 1, 1, 0x8000, 1);
                    goto block_37;
                }
                boss->unk_1EC = 0;
                boss->unk_1F4 = (u32)(boss->unk_1F4 + 2);
                return 1;
            }
        block_37:
            if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite) != 0) {
                boss->unk_1EC = 0;
                boss->unk_1F4 = (u32)(boss->unk_1F4 + 1);
            } else {
                boss->unk_1EC = (s32)(boss->unk_1EC + 1);
            }

            return 1;
        case 2:
            if (boss->unk_1EC == 0) {
                BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0x12U, 1);
                boss->unk_1F0 = (s32)((arg3 * arg4) - 0xA);
                if ((u32)(boss->spriteIndex) < 2U) {
                    BtlEnmAi_PlaySe((void*)boss, 0x518);
                } else {
                    BtlEnmAi_PlaySe((void*)boss, 0x528);
                }
            }
            if (((s32)(boss->unk_1EC) > (s32)(boss->unk_1F0)) ||
                (EasyTask_ValidateTaskId((void*)(BtlEnmMgr_GetActorPool((void*)boss)), (void*)&boss->unk_1E8) == 0))
            {
                boss->unk_1EC = 0;
                boss->unk_1F4 = (u32)(boss->unk_1F4 + 1);
            } else {
                boss->unk_1EC = (s32)(boss->unk_1EC + 1);
            }

            return 1;
        case 3:
            if (boss->unk_1EC == 0) {
                BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0x13U, 1);
                BtlEnmAi_ReleaseAttackSlot((void*)boss);
            }
            if (boss->sprite.sprite.frameTimer == 1) {
                temp_r1_3 = boss->sprite.sprite.currentFrame;
                if (boss->actor.isFlipped == 0) {
                    temp_r0_5 = data_ov024_020f6570[temp_r1_3 - 0x10];
                    boss->actor.position.x += FX32_CONVERT(temp_r0_5);
                } else {
                    temp_r0_7 = data_ov024_020f6570[temp_r1_3 - 0x10];
                    boss->actor.position.x -= FX32_CONVERT(temp_r0_7);
                }
            }
            if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite) != 0) {
                return 0;
            }
            boss->unk_1EC = (s32)(boss->unk_1EC + 1);

            return 1;
    }
}

s32 func_ov024_020f15ec(BtlBoss15* boss, s32 arg1, s32 arg2, s32 arg3, s16 arg4) {
    BattleEnemyShotSource shot;

    s32 temp_r0_3;
    s32 temp_r1;

    switch (boss->unk_1F4) {
        case 0:
            if (boss->unk_1EC == 0) {
                BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0x1CU, 1);
                BtlEnmAi_FaceTarget((void*)boss);
                if ((u32)(boss->spriteIndex) < 2U) {
                    BtlEnmAi_PlaySe((void*)boss, 0x519);
                } else {
                    BtlEnmAi_PlaySe((void*)boss, 0x529);
                }
            }
            if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite) != 0) {
                boss->unk_1EC = 0;
                boss->unk_1F4 += 1;
            } else {
                boss->unk_1EC = (s32)(boss->unk_1EC + 1);
            }
        default:
            return 1;
        case 1:
            if (boss->unk_1EC == 0) {
                BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0x1DU, 0);
                boss->unk_1F0 = (s32)arg4;
                func_ov024_020f1118((void*)boss, &boss->shotLoadParams, 4);
                func_ov003_020cc834(&shot, (void*)boss, &boss->shotLoadParams, arg1);
                temp_r0_3 = (boss->actor.height / 2);
                shot.core.position.z -= FX32_CONVERT(temp_r0_3);
                shot.sound    = 0x2A5;
                boss->unk_1E8 = func_ov003_020cfedc(&shot, arg2, arg3, 0x28, 0x28, 8);
                BtlEnmAi_PlaySe((void*)boss, 0x2A4);
            }
            temp_r1 = boss->unk_1EC;
            if (temp_r1 <= (s32)(boss->unk_1F0)) {
                boss->unk_1EC = (s32)(temp_r1 + 1);
            } else {
                boss->unk_1EC = 0;
                boss->unk_1F4 += 1;
            }

            return 1;
        case 2:
            if (boss->unk_1EC == 0) {
                BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0x1EU, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite) != 0) {
                return 0;
            }
            boss->unk_1EC = (s32)(boss->unk_1EC + 1);

            return 1;
    }
}

s32 func_ov024_020f17f8(BtlBoss15* boss, s32* taskIds, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    BattleEnemyShotSource shot;

    s16          temp_r0_3;
    s16          temp_r0_5;
    s32          temp_r0;
    s32          temp_r0_7;
    s32          temp_r0_8;
    s32          temp_r1_2;
    s32          var_r0_3;
    u16          temp_r0_2;
    u16          temp_r1_3;
    u32          temp_r1;
    BattleActor* target;

    temp_r1 = boss->unk_1F4;
    target  = BtlEnmMgr_GetActorTarget((void*)boss);
    switch (temp_r1) {
        default:
            return 1;
        case 0:
            if (boss->unk_1EC == 0) {
                BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0xCU, 1);
                BtlEnmAi_FaceTarget((void*)boss);
                temp_r0 = boss->actor.position.x;
                if (boss->actor.isFlipped == 0) {
                    boss->actor.position.x = temp_r0 - 0x6000;
                } else {
                    boss->actor.position.x = temp_r0 + 0x6000;
                }
            }
            if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite) != 0) {
                boss->unk_1EC = 0;
                boss->unk_1F4 = (u32)(boss->unk_1F4 + 1);
            } else {
                boss->unk_1EC = (s32)(boss->unk_1EC + 1);
            }

            return 1;
        case 1:
            if (boss->unk_1EC == 0) {
                BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0xDU, 0);
                boss->unk_1F0 = 0x3C;
            }
            temp_r1_2 = boss->unk_1EC;
            if (temp_r1_2 < (s32)(boss->unk_1F0)) {
                boss->unk_1EC = (s32)(temp_r1_2 + 1);
            } else {
                boss->unk_1EC = 0;
                boss->unk_1F4 = (u32)(boss->unk_1F4 + 1);
            }

            return 1;
        case 2:
            if (boss->unk_1EC == 0) {
                BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0xEU, 1);
                func_ov024_020f1118((void*)boss, &boss->shotLoadParams, 0);
                func_ov003_020cc834(&shot, (void*)boss, &boss->shotLoadParams, arg2);
                shot.core.timer = 0x78;
                temp_r0_2       = shot.core.flags & ~1;
                shot.core.flags = temp_r0_2;
                shot.core.flags = temp_r0_2 | 0x44;
                if (boss->actor.isFlipped != 0) {
                    shot.core.position.x += 0x6000;
                } else {
                    shot.core.position.x -= 0x6000;
                }
                shot.core.position.z -= 0x18000;
                shot.sound = 0x2A2;
                func_ov003_020ce448(&shot, taskIds, 0x3C000, 0x400, arg3, arg4, arg5, target->position.x, target->position.y,
                                    target->position.z);
                if ((u32)(boss->spriteIndex) < 2U) {
                    if (RNG_Next(2U) != 0) {
                        BtlEnmAi_PlaySe((void*)boss, 0x51A);
                    } else {
                        BtlEnmAi_PlaySe((void*)boss, 0x51B);
                    }
                } else {
                    BtlEnmAi_PlaySe((void*)boss, 0x52A);
                }
            }
            if (boss->sprite.sprite.frameTimer == 1) {
                temp_r1_3 = boss->sprite.sprite.currentFrame;
                if (boss->actor.isFlipped == 0) {
                    temp_r0_3 = data_ov024_020f6574[temp_r1_3 - 8];
                    boss->actor.position.x -= FX32_CONVERT(temp_r0_3);
                } else {
                    temp_r0_5 = data_ov024_020f6574[temp_r1_3 - 8];
                    boss->actor.position.x += FX32_CONVERT(temp_r0_5);
                }
            }
            if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite) != 0) {
                boss->unk_1EC = 0;
                boss->unk_1F4 = (u32)(boss->unk_1F4 + 1);
            } else {
                boss->unk_1EC = (s32)(boss->unk_1EC + 1);
            }

            return 1;
        case 3:
            if (boss->unk_1EC == 0) {
                BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0xFU, 1);
                temp_r0_7 = boss->actor.position.x;
                if (boss->actor.isFlipped == 0) {
                    boss->actor.position.x = temp_r0_7 + 0xB000;
                } else {
                    boss->actor.position.x = temp_r0_7 - 0xB000;
                }
            }
            if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite) != 0) {
                temp_r0_8 = boss->actor.position.x;
                if (boss->actor.isFlipped == 0) {
                    var_r0_3 = temp_r0_8 + 0x10000;
                } else {
                    var_r0_3 = temp_r0_8 - 0x10000;
                }
                boss->actor.position.x = var_r0_3;
                return 0;
            }
            boss->unk_1EC = (s32)(boss->unk_1EC + 1);

            return 1;
    }
}

s32 func_ov024_020f1bac(BtlBoss15* boss, BattleSpriteDesc* arg1, s32 arg2, s32 arg3, s32 arg4) {
    Vec                   direction;
    BattleEnemyShotSource shot0;
    BattleEnemyShotSource shot1;

    s32          temp_r0;
    s32          temp_r1_2;
    s32          temp_r1_3;
    s32          temp_r1_4;
    u32          temp_r1;
    BattleActor* temp_r4;

    temp_r1 = boss->unk_1F4;
    temp_r4 = BtlEnmMgr_GetActorTarget((void*)boss);
    switch (temp_r1) {
        default:
            return 1;
        case 0:
            if (boss->unk_1EC == 0) {
                BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0x14U, 1);
                BtlEnmAi_FaceTarget((void*)boss);
                if ((u32)(boss->spriteIndex) < 2U) {
                    BtlEnmAi_PlaySe((void*)boss, 0x51C);
                } else {
                    BtlEnmAi_PlaySe((void*)boss, 0x52B);
                }
            }
            if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite) != 0) {
                boss->unk_1EC = 0;
                boss->unk_1F4 = (u32)(boss->unk_1F4 + 1);
            } else {
                boss->unk_1EC = (s32)(boss->unk_1EC + 1);
            }

            return 1;
        case 1:
            if (boss->unk_1EC == 0) {
                BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0x15U, 0);
                boss->actor.zGravity = 0;
            }
            temp_r1_2              = boss->actor.position.z - 0xA000;
            boss->actor.position.z = temp_r1_2;
            if (temp_r1_2 <= -0x50000) {
                boss->unk_1EC = 0;
                boss->unk_1F4 = (u32)(boss->unk_1F4 + 1);
            } else {
                boss->unk_1EC = (s32)(boss->unk_1EC + 1);
            }

            return 1;
        case 2:
            if (boss->unk_1EC == 0) {
                BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0x16U, 1);
                BtlEnmAi_PlaySe((void*)boss, 0x29F);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite) != 0) {
                boss->unk_1EC = 0;
                boss->unk_1F4 = (u32)(boss->unk_1F4 + 1);
            } else {
                boss->unk_1EC = (s32)(boss->unk_1EC + 1);
            }

            return 1;
        case 3:
            if (boss->unk_1EC == 0) {
                BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0x17U, 0);
                boss->unk_1F0 = 0x3C;
            }
            temp_r1_3 = boss->unk_1EC;
            if (temp_r1_3 <= (s32)(boss->unk_1F0)) {
                boss->unk_1EC = (s32)(temp_r1_3 + 1);
            } else {
                boss->unk_1EC = 0;
                boss->unk_1F4 = (u32)(boss->unk_1F4 + 1);
            }

            return 1;
        case 4:
            if (boss->unk_1EC == 0) {
                BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0x18U, 1);
                BtlEnmAi_FaceTarget((void*)boss);
            }
            if (boss->unk_1EC == 8) {
                func_ov024_020f1118((void*)boss, &boss->shotLoadParams, 2);
                func_ov024_020f1118((void*)boss, arg1, 3);
                func_ov003_020cc834(&shot1, (void*)boss, &boss->shotLoadParams, arg2);
                func_ov003_020cc834(&shot0, (void*)boss, arg1, arg3);
                if (boss->actor.isFlipped != 0) {
                    shot1.core.position.x += 0x24000;
                } else {
                    shot1.core.position.x -= 0x24000;
                }
                temp_r1_4             = shot1.core.position.z - 0x10000;
                shot1.core.position.z = temp_r1_4;
                shot1.animation       = boss->shotLoadParams.entry;
                shot1.sound           = 0x2A0;
                shot0.animation       = arg1->entry;
                shot0.sound           = 0x2A1;
                direction.x           = temp_r4->position.x - shot1.core.position.x;
                direction.y           = temp_r4->position.y - shot1.core.position.y;
                direction.z           = 0 - temp_r1_4;
                Vec_Normalize(&direction, &direction);
                func_ov024_020f10ec(arg4, &direction, &direction);
                boss->unk_1E8 = func_ov003_020cda50(&shot1, &shot0, direction.x, direction.y, direction.z);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite) != 0) {
                boss->unk_1EC = 0;
                boss->unk_1F4 = (u32)(boss->unk_1F4 + 1);
            } else {
                boss->unk_1EC = (s32)(boss->unk_1EC + 1);
            }

            return 1;
        case 5:
            if (boss->unk_1EC == 0) {
                BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0x19U, 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite) != 0) {
                boss->unk_1EC = 0;
                boss->unk_1F4 = (u32)(boss->unk_1F4 + 1);
            } else {
                boss->unk_1EC = (s32)(boss->unk_1EC + 1);
            }

            return 1;
        case 6:
            if (boss->unk_1EC == 0) {
                BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0x1AU, 0);
            }
            temp_r0                = boss->actor.position.z + 0xA000;
            boss->actor.position.z = temp_r0;
            if (temp_r0 >= 0) {
                boss->unk_1EC = 0;
                boss->unk_1F4 = (u32)(boss->unk_1F4 + 1);
            } else {
                boss->unk_1EC = (s32)(boss->unk_1EC + 1);
            }

            return 1;
        case 7:
            if (boss->unk_1EC == 0) {
                BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0x1BU, 1);
                if (BtlEnmMgr_IsSubScreen((void*)&boss->sprite) != 0) {
                    boss->actor.zGravity = 0;
                } else {
                    boss->actor.zGravity = 0x400;
                }
            }
            if (SpriteMgr_IsAnimationFinished((void*)&boss->sprite) != 0) {
                return 0;
            }
            boss->unk_1EC = (s32)(boss->unk_1EC + 1);

            return 1;
    }
}

void func_ov024_020f2020(BtlBoss15* boss, void (*arg1)(BtlBoss15*)) {
    BtlEnmMgr_ResetNoise((void*)boss);
    boss->unk_228 = arg1;
    boss->unk_224 = 0;
    boss->unk_220 = 0;
}

void func_ov024_020f2048(BtlBoss15* boss) {
    if (BtlEnmAi_UpdateEntrance((void*)boss) != 0) {
        return;
    }
    func_ov024_020f2020((void*)boss, func_ov024_020f2070);
}

void func_ov024_020f2070(BtlBoss15* boss) {
    s16 temp_r2;
    u16 var_r5;

    if (boss->unk_220 == 0) {
        BtlSprite_SetAnimFromTable((void*)&boss->sprite, 0U, 0);
        BtlEnmAi_FaceTarget((void*)boss);
        boss->unk_222 = BtlEnmAura_GetAttack((void*)boss);
    }
    temp_r2 = boss->unk_220;
    if ((s32)temp_r2 > (s32)(boss->unk_222)) {
        if (BtlEnmAi_RollAttack((void*)boss) != 0) {
            if (BtlEnmAi_ClaimSubAttackSlot((s32)boss) != 0) {
                func_ov024_020f2020((void*)boss, func_ov024_020f2324);
            }
        } else {
            Boss15StatePair table0 = data_ov024_020f66ec;
            var_r5                 = RNG_Next(2U);
            if (func_ov024_020f1080((void*)boss) != 0) {
                var_r5 = RNG_Next(1U);
            }
            func_ov024_020f2020((void*)boss, table0.steps[var_r5]);
        }
    } else {
        boss->unk_220 = (s16)(temp_r2 + 1);
    }
    if (!(boss->partner->flags18C & 0x80)) {
        return;
    }
    func_ov024_020f2020((void*)boss, func_ov024_020f229c);
}

void func_ov024_020f2188(BtlBoss15* boss) {
    Vec2 target;

    s32 temp_r0;
    s32 temp_r2;
    s32 var_r0;
    s32 var_r2;

    if (boss->unk_220 == 0) {
        BtlEnmAi_FindSubSpotFromHome((void*)boss, (s32*)&target);
        temp_r2 = gBattle->stages[1].width;
        temp_r0 = temp_r2 + ((u32)(temp_r2 >> 1) >> 0x1E);
        if (target.x < (s32)((temp_r2 / 2))) {
            var_r0 = (temp_r0 >> 2) - 0x14000;
        } else {
            var_r0 = ((temp_r0 >> 2) * 3) + 0x14000;
        }
        boss->unk_1DC = var_r0;
        boss->unk_1E0 = target.y;
        if (RNG_Next(2U) != 0) {
            var_r2 = 0;
        } else {
            var_r2 = -0x40000;
        }
        boss->unk_1E4 = var_r2;
        BtlEnmAi_PlaySe((void*)boss, 0x2A9);
    }
    if (BtlEnmMgr_UpdateLeap((void*)boss, 1, boss->unk_1DC, boss->unk_1E0, boss->unk_1E4, 0x5000) == 0) {
        boss->homeX = (s32)boss->actor.position.x;
        boss->homeY = (s32)boss->actor.position.y;
        boss->homeZ = (s32)boss->actor.position.z;
        func_ov024_020f2020((void*)boss, func_ov024_020f2070);
        return;
    }
    boss->unk_220 = (s16)(boss->unk_220 + 1);
}

void func_ov024_020f229c(BtlBoss15* boss) {
    s32 temp_r4;

    temp_r4 = BtlEnmMgr_UpdateSwap((void*)boss, 7U);
    if ((boss->unk_1F4 == 1) && (boss->unk_1EC == 0)) {
        BtlEnmAi_PlaySe((void*)boss, 0x2A7);
    }
    if ((boss->unk_1F4 == 2) && (boss->unk_1EC == 0)) {
        BtlEnmAi_PlaySe((void*)boss, 0x2A8);
    }
    if (temp_r4 == 0) {
        func_ov024_020f2020((void*)boss, func_ov024_020f2070);
        return;
    }
    boss->unk_220 = (s16)(boss->unk_220 + 1);
}

void func_ov024_020f2324(BtlBoss15* boss) {
    Boss15StateTriple steps;
    u16               step;

    if (BtlEnmAi_UpdateFlash((void*)boss) != 0) {
        return;
    }
    steps = data_ov024_020f66f4;
    step  = RNG_Next(3U);
    if (boss->spriteIndex == 1) {
        step = RNG_Next(2U);
    }
    func_ov024_020f2020((void*)boss, steps.steps[step]);
}

void func_ov024_020f2390(BtlBoss15* boss) {
    if (func_ov024_020f1168((void*)boss, 0x120, 0x4000, 3, 0x13U) == 0) {
        func_ov024_020f2020((void*)boss, func_ov024_020f2070);
        return;
    }
    boss->unk_220 = (s16)(boss->unk_220 + 1);
}

void func_ov024_020f23ec(BtlBoss15* boss) {
    if (func_ov024_020f17f8((void*)boss, boss->shotTaskIds, 0x122, 0x4000, 0x222, 0x222) == 0) {
        func_ov024_020f2020((void*)boss, func_ov024_020f2070);
        return;
    }
    boss->unk_220 = (s16)(boss->unk_220 + 1);
}

void func_ov024_020f2450(BtlBoss15* boss) {
    if (func_ov024_020f1bac((void*)boss, &boss->secondShotLoadParams, 0x123, 0x124, 0x3000) == 0) {
        func_ov024_020f2020((void*)boss, func_ov024_020f2070);
        return;
    }
    boss->unk_220 = (s16)(boss->unk_220 + 1);
}

void func_ov024_020f24b0(BtlBoss15* boss) {
    if (BtlEnmAi_UpdateSubDefeat((void*)boss) == 0) {
        boss->unk_22C = 0;
    }
}

void func_ov024_020f24cc(BtlBoss15* boss) {
    if (BtlEnmAi_UpdateSpecialWait((void*)boss, 0, 0) != 0) {
        return;
    }
    func_ov024_020f2020((void*)boss, func_ov024_020f2070);
}

s32 func_ov024_020f24fc(TaskPool* pool, Task* task, void* args) {
    BtlBoss15* boss;
    u32        i;

    boss = task->data;
    MI_CpuSet((void*)boss, 0U, 0x230U);
    BtlEnmMgr_InitActor((void*)boss, (void*)args);
    BtlEnmAi_LoadSubSprite((void*)boss);
    BtlEnmAi_FacePartner((void*)boss);
    BtlEnmMgr_LinkWithGroup((void*)boss, 0x37);
    BtlEnmMgr_LinkWithGroup((void*)boss, 0x39);
    func_ov003_020c2b5c((void*)boss);
    boss->actor.zGravity = 0;
    if (boss->partner != NULL) {
        btlEnmAura_Spawn((void*)boss);
    }
    for (i = 0; i < 6; i++) {
        boss->shotTaskIds[i] = -1;
    }
    boss->unk_22C = 1;
    func_ov024_020f2020(boss, func_ov024_020f2048);
    return 1;
}

s32 func_ov024_020f25ac(TaskPool* pool, Task* task, void* args) {
    BtlBoss15Callback temp_r1;
    BtlBoss15*        boss;

    boss = task->data;
    switch ((u32)CombatActor_PopPendingCommand((void*)&boss->actor)) {
        default:
            break;
        case 1:
            if ((SndMgr_IsSEPlaying(SEIDX_KARIYA_BTL_DMG01) == 0) && (SndMgr_IsSEPlaying(SEIDX_KARIYA_BTL_DMG02) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_KARIYA_BTL_DMG_L01) == 0) && (SndMgr_IsSEPlaying(SEIDX_KARIYA_B_BTL_DMG01) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_KARIYA_B_BTL_DMG02) == 0) && (SndMgr_IsSEPlaying(SEIDX_KARIYA_B_BTL_DMG03) == 0))
            {
                if ((u32)(boss->spriteIndex) < 2U) {
                    if (RNG_Next(2U) != 0) {
                        BtlEnmAi_PlaySe((void*)boss, 0x51F);
                    } else {
                        BtlEnmAi_PlaySe((void*)boss, 0x520);
                    }
                } else if (RNG_Next(2U) != 0) {
                    BtlEnmAi_PlaySe((void*)boss, 0x52D);
                } else {
                    BtlEnmAi_PlaySe((void*)boss, 0x52E);
                }
            }
            break;
        case 2:
            if ((SndMgr_IsSEPlaying(SEIDX_KARIYA_BTL_DMG01) == 0) && (SndMgr_IsSEPlaying(SEIDX_KARIYA_BTL_DMG02) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_KARIYA_BTL_DMG_L01) == 0) && (SndMgr_IsSEPlaying(SEIDX_KARIYA_B_BTL_DMG01) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_KARIYA_B_BTL_DMG02) == 0) && (SndMgr_IsSEPlaying(SEIDX_KARIYA_B_BTL_DMG03) == 0))
            {
                if ((u32)(boss->spriteIndex) < 2U) {
                    BtlEnmAi_PlaySe((void*)boss, 0x521);
                } else {
                    BtlEnmAi_PlaySe((void*)boss, 0x52F);
                }
            }
            break;
        case 3:
            if ((SndMgr_IsSEPlaying(SEIDX_KARIYA_BTL_DMG01) == 0) && (SndMgr_IsSEPlaying(SEIDX_KARIYA_BTL_DMG02) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_KARIYA_BTL_DMG_L01) == 0) && (SndMgr_IsSEPlaying(SEIDX_KARIYA_B_BTL_DMG01) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_KARIYA_B_BTL_DMG02) == 0) && (SndMgr_IsSEPlaying(SEIDX_KARIYA_B_BTL_DMG03) == 0))
            {
                if ((u32)(boss->spriteIndex) < 2U) {
                    BtlEnmAi_PlaySe((void*)boss, 0x521);
                } else {
                    BtlEnmAi_PlaySe((void*)boss, 0x52F);
                }
            }
            func_ov024_020f2020((void*)&boss->actor, func_ov024_020f24b0);
            break;
        case 6:
            func_ov024_020f2020((void*)&boss->actor, func_ov024_020f24cc);
            break;
    }
    temp_r1 = boss->unk_228;
    if (temp_r1 != NULL) {
        temp_r1(boss);
    }
    BtlEnmAi_UpdateSub((void*)boss);
    return (boss->unk_22C);
}

s32 func_ov024_020f281c(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_RenderNoise((void*)task->data);
    return 1;
}

s32 func_ov024_020f2830(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_ReleaseNoise((void*)task->data);
    return 1;
}

s32 func_ov024_020f2844(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov024_020f6700;
    return stages.iter[arg3](pool, task, arg2);
}
