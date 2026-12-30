#include "Battle/BattleRegion.h"
#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss00.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnm004_Blink.h"
#include "Battle/Tasks/BtlCutIn.h"
#include "Battle/Tasks/BtlPop.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include "Engine/Math/Random.h"
#include "Engine/Resources/TexVram.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "FixedPoint.h"
#include "SpriteMgr.h"
#include <nitro/fx.h>
#include <nitro/mi/cpumem.h>

struct Boss00Sml;

typedef void (*Boss00SmlCallback)(struct Boss00Sml*);

typedef struct Boss00Sml {
    /* 0x000 */ BattleEnemyActor  base;
    /* 0x1C0 */ s16               unk_1C0;
    /* 0x1C2 */ s16               unk_1C2;
    /* 0x1C4 */ s16               unk_1C4;
    /* 0x1C6 */ s16               unk_1C6;
    /* 0x1C8 */ Boss00SmlCallback unk_1C8;
    /* 0x1CC */ s32               unk_1CC;
    /* 0x1D0 */ s32               unk_1D0;
    /* 0x1D4 */ s32               unk_1D4;
    /* 0x1D8 */ s32               unk_1D8;
    /* 0x1DC */ s32               unk_1DC;
    /* 0x1E0 */ s32               unk_1E0;
    /* 0x1E4 */ s32               unk_1E4;
    /* 0x1E8 */ s32               unk_1E8;
    /* 0x1EC */ Vec               unk_1EC;
    /* 0x1F8 */ u8                unk_1F8[12];
    /* 0x204 */ s32               unk_204;
} Boss00Sml; // Size: 0x208

static void                   func_ov018_020f3284(Boss00Sml* boss);
static void                   func_ov018_020f339c(Boss00Sml* boss);
static void                   func_ov018_020f34ec(Boss00Sml* boss);
static void                   func_ov018_020f37c4(Boss00Sml* boss);
static void                   func_ov018_020f3be8(Boss00Sml* boss);
static const BattleSpriteAnim data_ov018_020fecd0[19];
static s32                    Boss00Sml_RG_Spl_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const BattleSpriteAnim data_ov018_020fecd0[19] = {
    { 1,  3,  2, 0},
    { 1,  3,  2, 1},
    { 1,  3,  2, 2},
    { 7,  9,  8, 1},
    { 7,  9,  8, 0},
    {10, 12, 11, 0},
    {10, 12, 11, 1},
    {10, 12, 11, 2},
    {10, 12, 11, 3},
    {10, 12, 11, 4},
    { 1,  3,  2, 3},
    { 1,  3,  2, 4},
    { 1,  3,  2, 5},
    {13, 15, 14, 0},
    {13, 15, 14, 1},
    {13, 15, 14, 2},
    {16, 18, 17, 0},
    {16, 18, 17, 1},
    {16, 18, 17, 2},
};

static const u32 data_ov018_020fec74[3] = {
    0,
    1,
    2,
};

const BinIdentifier data_ov018_020fec90[2] = {
    {3,  "Apl_Mor/Grp_Boss00s_0.bin"},
    {3, "Apl_Mor/Grp_Boss00sa_0.bin"},
};

static Boss00SmlCallback const data_ov018_020fec60[2] = {
    func_ov018_020f37c4,
    func_ov018_020f3be8,
};

static void func_ov018_020f2ce0(Boss00Sml* boss) {
    s32 centerX = gBattle->stages[1].width / 2;

    if (boss->base.homeX < (centerX - I2F(90))) {
        data_ov018_020ff644++;
        boss->base.flags18C |= 0x100;
    } else {
        if (boss->base.homeX > (centerX + I2F(90))) {
            data_ov018_020ff640++;
            boss->base.flags18C |= 0x200;
        } else {
            data_ov018_020ff642++;
            boss->base.flags18C |= 0x400;
        }
    }
}

static void func_ov018_020f2d90(Boss00Sml* boss, u16 index, s32 playOnce) {
    s32 flags = boss->base.sprite.flags & 1;

    BtlSprite_SetPaletteMode(&boss->base.sprite, 0);
    BtlSprite_Release(&boss->base.sprite);
    BtlSprite_LoadDirect(1, &boss->base.sprite, &data_ov018_020fec90[boss->base.spriteIndex],
                         data_ov018_020fecd0[index].charDataIndex, data_ov018_020fecd0[index].animDataIndex,
                         data_ov018_020fecd0[index].cellDataIndex, 19, data_ov018_020fecd0[index].animIndex);
    BtlSprite_SetFlip(&boss->base.sprite, flags);
    BtlSprite_SetAnim(&boss->base.sprite, data_ov018_020fecd0[index].animIndex, playOnce);
}

static void func_ov018_020f2e48(Boss00Sml* boss, void (*callback)(Boss00Sml*)) {
    BtlEnmAi_ResetState(&boss->base);
    boss->unk_1C8 = callback;
    boss->unk_1C4 = 0;
    boss->unk_1C0 = 0;
}

static const u32 data_ov018_020fec68[3] = {
    10,
    11,
    12,
};

static void func_ov018_020f2e70(Boss00Sml* boss) {
    switch (boss->unk_1C4) {
        case 0:
            if (boss->unk_1C0 == 0) {
                func_ov018_020f2d90(boss, 4, 0);
                boss->unk_1C2 = 120;
                boss->base.flags18C |= 1;
                boss->base.actor.flags |= 0x80000000;
            }
            if (boss->unk_1C0 < boss->unk_1C2) {
                boss->unk_1C0++;
            } else {
                boss->unk_1C0 = 0;
                boss->unk_1C4++;
                boss->base.flags18C &= ~1;
            }
            break;
        case 1:
            if (boss->unk_1C0 == 0) {
                boss->unk_1C2 = RNG_Next(31) + 30;
            }
            func_020265d4(&boss->base.actor.position.x, boss->base.homeX, (u16)(boss->unk_1C2 - boss->unk_1C0));
            func_020265d4(&boss->base.actor.position.y, boss->base.homeY, (u16)(boss->unk_1C2 - boss->unk_1C0));
            func_020265d4(&boss->base.actor.position.z, boss->base.homeZ, (u16)(boss->unk_1C2 - boss->unk_1C0));
            if (boss->unk_1C0 > boss->unk_1C2) {
                func_ov018_020f2ce0(boss);
                if (boss->base.flags18C & 0x300) {
                    boss->unk_1C6 = RNG_Next(3);
                    func_ov018_020f2d90(boss, data_ov018_020fec74[boss->unk_1C6], 0);
                } else {
                    func_ov018_020f2d90(boss, 3, 0);
                }
                boss->unk_1C0 = 0;
                boss->unk_1C4++;
            } else {
                boss->unk_1C0++;
            }
            break;
        case 2:
            if (gBattle->state == 2) {
                if (boss->base.flags18C & 0x300) {
                    func_ov018_020f2e48(boss, func_ov018_020f339c);
                } else {
                    func_ov018_020f2e48(boss, func_ov018_020f3284);
                }
            }
            break;
    }
    if (boss->base.flags18C & 0x300) {
        boss->unk_1D0 = 0;
    }
}

static void func_ov018_020f309c(Boss00Sml* boss) {
    switch (boss->unk_1C4) {
        case 0:
            if (boss->base.flags18C & 0x800) {
                boss->unk_1C4++;
            } else {
                boss->unk_1C4 += 2;
            }
            boss->base.actor.flags |= 0x80000000;
            break;
        case 1:
            if (boss->unk_1C0 <= 60) {
                boss->unk_1C0++;
            } else {
                boss->unk_1C0 = 0;
                boss->unk_1C2 = 60;
                boss->unk_1C4++;
            }
            break;
        case 2:
            if (boss->unk_1C0 == 0) {
                boss->base.actor.flags |= 0x10;
                func_ov018_020f2d90(boss, 4, 0);
            }
            func_020265d4(&boss->base.actor.position.x, boss->base.homeX, (u16)(boss->unk_1C2 - boss->unk_1C0));
            func_02026590(&boss->base.actor.position.y, boss->base.homeY, (u16)(boss->unk_1C2 - boss->unk_1C0));
            func_02026590(&boss->base.actor.position.z, boss->base.homeZ, (u16)(boss->unk_1C2 - boss->unk_1C0));
            if (boss->unk_1C0 >= boss->unk_1C2) {
                if (gBattle->state == 2) {
                    if (boss->base.flags18C & 0x300) {
                        boss->unk_1C6 = RNG_Next(3);
                        func_ov018_020f2d90(boss, data_ov018_020fec74[boss->unk_1C6], 0);
                        boss->base.flags18C &= ~0x80;
                        func_ov018_020f2e48(boss, func_ov018_020f339c);
                    } else {
                        func_ov018_020f2e48(boss, func_ov018_020f3284);
                    }
                    boss->base.actor.flags &= ~0x10;
                }
            } else {
                boss->unk_1C0++;
            }
            if (boss->base.flags18C & 0x300) {
                boss->unk_1D0 = 0;
            }
            break;
    }
}

static void func_ov018_020f3284(Boss00Sml* boss) {
    Boss00SmlCallback choices[2];

    if (boss->unk_1C0 == 0) {
        func_ov018_020f2d90(boss, 3, 0);
        boss->unk_1C2 = BtlEnmAi_RollIdleTime(&boss->base);
    }
    if (boss->base.actor.position.z > -I2F(20)) {
        boss->unk_1D0 = -0x1000;
    }
    if (boss->unk_1C0 > boss->unk_1C2) {
        if (BtlEnmAi_RollAttack(&boss->base)) {
            if (BtlEnmAi_ClaimSubAttackSlot(boss)) {
                {
                    // Keep the table address as a named relocation instead of folding it into the merged rodata section.
                    const volatile Boss00SmlCallback* table = (const volatile Boss00SmlCallback*)data_ov018_020fec60;
                    choices[0]                              = table[0];
                    choices[1]                              = table[1];
                }
                func_ov018_020f2e48(boss, choices[RNG_Next(2)]);
                if (boss->base.spriteIndex == 0) {
                    func_ov018_020f2e48(boss, func_ov018_020f3be8);
                }
            }
        } else {
            boss->unk_1C2 = 60;
            func_ov018_020f2e48(boss, func_ov018_020f34ec);
        }
    } else {
        boss->unk_1C0++;
    }
}

static void func_ov018_020f339c(Boss00Sml* boss) {
    Boss00AttackSpawn spawn;
    s16               direction;

    boss->unk_1D0 = 0;
    if (RNG_Next(300) == 0) {
        spawn.position.x = boss->base.actor.position.x + (s32)I2F_RND(RNG_Next(16) - 8);
        spawn.position.y = boss->base.actor.position.y;
        spawn.position.z = boss->base.actor.position.z + (s32)I2F_RND(RNG_Next(16) - 8);
        if (boss->base.actor.position.x < (gBattle->stages[1].width / 2)) {
            direction = 1;
        } else {
            direction = 0;
        }
        spawn.unk_0E    = 3;
        spawn.direction = direction;
        EasyTask_CreateTask(&gBattle->subPool, &Tsk_TaskBoss00_Spark, NULL, 0, NULL, &spawn);
    }
}

static void func_ov018_020f34ec(Boss00Sml* boss) {
    f32 rounded;
    s32 centerY;
    s32 height;
    s32 height2;
    s32 height3;
    s32 targetX;

    if (boss->unk_1C4 == 0) {
        if (boss->unk_1C0 == 0) {
            func_ov018_020f2d90(boss, 3, 0);
            BtlEnmAi_FacePartner(&boss->base);
            if (boss->base.actor.isFlipped == 0) {
                targetX = F2I(gBattle->stages[1].width / 4);
            } else {
                targetX = F2I((gBattle->stages[1].width / 4) * 3);
            }
            centerY       = gBattle->stages[1].height / 2;
            boss->unk_1D4 = I2F_RND((targetX + RNG_Next(50)) - 25);
            boss->unk_1D8 = I2F_RND((RNG_Next(20) + F2I(centerY)) - 10);
            if (RNG_Next(2)) {
                height = 96;
            } else {
                height = 32;
            }
            if (height) {
                if (RNG_Next(2)) {
                    height2 = 96;
                } else {
                    height2 = 32;
                }
                rounded = 0.5f + I2F(height2);
            } else {
                if (RNG_Next(2)) {
                    height3 = 96;
                } else {
                    height3 = 32;
                }
                rounded = I2F(height3) - 0.5f;
            }
            boss->unk_1DC = 0 - (s32)rounded;
            boss->unk_1C0 = boss->unk_1C2;
            BtlSe_PlayAtSubX(SEIDX_SE_SBAT_VOC_SLOWATTACK, boss->base.actor.position.x);
        }
        func_02026590(&boss->base.actor.position.x, boss->unk_1D4, (u16)(boss->unk_1C0));
        func_02026590(&boss->base.actor.position.y, boss->unk_1D8, (u16)(boss->unk_1C0));
        func_02026590(&boss->base.actor.position.z, boss->unk_1DC, (u16)(boss->unk_1C0));
        boss->unk_1C0--;
        if (((boss->base.actor.isFlipped == 1) && (boss->base.actor.position.x > (gBattle->stages[1].width / 2))) ||
            ((boss->base.actor.isFlipped == 0) && (boss->base.actor.position.x < (gBattle->stages[1].width / 2))))
        {
            boss->base.homeX = boss->unk_1D4;
            boss->base.homeY = boss->unk_1D8;
            boss->base.homeZ = boss->unk_1DC;
        }
        if (boss->unk_1C0 <= 0) {
            BtlEnmAi_FacePartner(&boss->base);
            func_ov018_020f2e48(boss, func_ov018_020f3284);
        }
    }
}

static void func_ov018_020f37c4(Boss00Sml* boss) {
    BattleActor* partner = gBattle->partner;

    switch (boss->unk_1C4) {
        case 0:
            if (BtlEnmAi_UpdateFlash(&boss->base) == 0) {
                boss->unk_1C0 = 0;
                boss->unk_1C4++;
            }
            break;
        case 1:
            if (boss->unk_1C0 == 0) {
                func_ov018_020f2d90(boss, 14, 1);
                BtlEnmAi_FacePartner(&boss->base);
            }
            if (boss->unk_1C0 < 80) {
                boss->unk_1C0++;
            } else {
                boss->unk_1C0 = 0;
                boss->unk_1C4++;
            }
            break;
        case 2:
            if (boss->unk_1C0 == 0) {
                func_ov018_020f2d90(boss, 13, 0);
                boss->base.actor.flags |= 0x10;
                boss->base.flags18C |= 1;
                boss->unk_1C2   = 5;
                s32 distanceX   = (partner->position.x - boss->base.actor.position.x) * 2;
                s32 distanceZ   = -I2F(32) - boss->base.actor.position.z;
                s32 distanceY   = (partner->position.y - boss->base.actor.position.y) * 2;
                boss->unk_1EC.x = distanceX;
                boss->unk_1EC.y = distanceY;
                boss->unk_1EC.z = distanceZ;
                func_ov003_020cb0b4((BattleNoiseActor*)boss, &boss->unk_1EC, 1);
                BtlSe_PlayAtSubX(SEIDX_SE_SBAT_VOC_FASTATTACK, boss->base.actor.position.x);
            }
            if (boss->unk_1C0 < boss->unk_1C2) {
                boss->unk_1C0++;
            } else {
                boss->unk_1C0 = 0;
                boss->unk_1C4++;
            }
            break;
        case 3:
            if (boss->unk_1C0 == 0) {
                boss->base.flags18C |= 1;
            }
            if (boss->unk_1C0 >= 10) {
                boss->unk_1C0 = 0;
                if (partner->position.z) {
                    boss->unk_1C4 = 5;
                } else {
                    boss->unk_1C4++;
                }
            } else {
                boss->unk_1C0++;
            }
            break;
        case 4:
            if (boss->unk_1C0 == 0) {
                func_ov018_020f2d90(boss, 15, 0);
                boss->base.flags18C &= ~1;
                boss->unk_1C2 = 40;
            }
            if (boss->base.actor.isFlipped == 0) {
                boss->base.actor.position.x = partner->position.x + 0x1000;
            } else {
                boss->base.actor.position.x = partner->position.x - 0x1000;
            }
            boss->base.actor.position.y = partner->position.y + 0x1000;
            boss->base.actor.position.z = partner->position.z - I2F(32);
            if (boss->unk_1C0 == boss->unk_1C2 / 2) {
                s16 currentHp = partner->currentHp;
                if (BtlEnmAi_AttackCharacter(227, &boss->base, boss->base.actor.position.x)) {
                    s32 currentHp2 = currentHp - partner->currentHp;
                    boss->base.actor.currentHp += currentHp2;
                    BtlPop_Num_Spawn(boss->base.sprite.sprite.bits_0_1, currentHp2, &boss->base.actor, 1);
                    BtlSe_PlayAtSubX(SEIDX_SE_SBAT_HIT, boss->base.actor.position.x);
                }
            }
            if (boss->unk_1C0 < boss->unk_1C2) {
                boss->unk_1C0++;
            } else {
                boss->base.actor.flags &= ~0x10;
                boss->unk_1C2 = 30;
                func_ov018_020f2e48(boss, func_ov018_020f34ec);
            }
            break;
        case 5:
            if (boss->unk_1C0 == 0) {
                boss->base.flags18C |= 1;
            }
            if (boss->unk_1C0 < 10) {
                boss->unk_1C0++;
            } else {
                boss->unk_1C0 = 0;
                boss->unk_1C4++;
            }
            break;
        case 6:
            if (boss->unk_1C0 == 0) {
                func_ov018_020f2d90(boss, 13, 0);
                boss->base.flags18C |= 1;
                boss->base.actor.position.x = boss->base.homeX + boss->unk_1EC.x;
                boss->base.actor.position.y = boss->base.homeY + boss->unk_1EC.y;
                boss->base.actor.position.z = boss->base.homeZ + boss->unk_1EC.z;
                boss->base.homeX            = boss->base.actor.position.x;
                boss->base.homeY            = boss->base.actor.position.y;
                boss->base.homeZ            = boss->base.actor.position.z;
                boss->unk_1C2               = 5;
                func_ov003_020cb0b4((BattleNoiseActor*)boss, &boss->unk_1EC, 0);
                BtlSe_PlayAtSubX(SEIDX_SE_SBAT_VOC_FASTATTACK, boss->base.actor.position.x);
            }
            if (boss->unk_1C0 < boss->unk_1C2) {
                boss->unk_1C0++;
            } else {
                boss->base.actor.flags &= ~0x10;
                boss->base.flags18C &= ~1;
                BtlEnmAi_ReleaseSubAttackSlot(&boss->base);
                func_ov018_020f2e48(boss, func_ov018_020f3284);
            }
            break;
    }
}

static void func_ov018_020f3be8(Boss00Sml* boss) {
    BattleActor* partner = gBattle->partner;

    switch (boss->unk_1C4) {
        case 0:
            if (BtlEnmAi_UpdateFlash(&boss->base) == 0) {
                boss->unk_1C0 = 0;
                boss->unk_1C4++;
            }
            break;
        case 1:
            if (boss->unk_1C0 == 0) {
                func_ov018_020f2d90(boss, 16, 1);
                BtlEnmAi_FacePartner(&boss->base);
                boss->unk_1C2 = 48;
                BtlSe_PlayAtSubX(SEIDX_SE_SBAT_ROLLINGATTACK01, boss->base.actor.position.x);
            }
            func_020265d4(&boss->base.actor.position.z, boss->base.homeZ - I2F(16), (u16)(boss->unk_1C2 - boss->unk_1C0));
            if (SpriteMgr_IsAnimationFinished(&boss->base.sprite.sprite)) {
                boss->unk_1C0 = 0;
                boss->unk_1C4++;
            } else {
                boss->unk_1C0++;
            }
            break;
        case 2:
            if (boss->unk_1C0 == 0) {
                func_ov018_020f2d90(boss, 17, 0);
                boss->unk_1E0 = partner->position.x;
                boss->unk_1E4 = partner->position.y;
                boss->unk_1E8 = partner->position.z - I2F(24);
            }
            if (boss->unk_1C0 <= 24) {
                boss->unk_1C0++;
            } else {
                boss->unk_1C0 = 0;
                boss->unk_1C4++;
            }
            break;
        case 3:
            if (boss->unk_1C0 == 0) {
                func_ov018_020f2d90(boss, 17, 0);
                boss->unk_1D4 = boss->base.actor.position.x;
                boss->unk_1D8 = boss->base.actor.position.y;
                boss->unk_1DC = boss->base.actor.position.z;
                boss->unk_1C2 = 15;
                boss->unk_204 = 0;
                BtlSe_PlayAtSubX(SEIDX_SE_SBAT_ROLLINGATTACK02, boss->base.actor.position.x);
            }
            func_02026590(&boss->unk_1D4, boss->unk_1E0, (u16)(boss->unk_1C2 - boss->unk_1C0));
            func_02026590(&boss->unk_1D8, boss->unk_1E4, (u16)(boss->unk_1C2 - boss->unk_1C0));
            func_02026590(&boss->unk_1DC, boss->unk_1E8, (u16)(boss->unk_1C2 - boss->unk_1C0));
            boss->base.actor.position.x = boss->unk_1D4;
            boss->base.actor.position.y = boss->unk_1D8;
            boss->base.actor.position.z = boss->unk_1DC - (FX_SinIdx((0x8000 / boss->unk_1C2) * boss->unk_1C0) * 8);
            if (boss->unk_204 == 0) {
                boss->unk_204 = BtlEnmAi_AttackAt(226, &boss->base, boss->base.actor.position.x, boss->base.actor.position.y,
                                                  boss->base.actor.position.z);
                if (boss->unk_204 == 1) {
                    BtlSe_PlayAtSubX(SEIDX_SE_SBAT_HIT, boss->base.actor.position.x);
                }
            }
            if (boss->unk_1C0 < boss->unk_1C2) {
                boss->unk_1C0++;
            } else {
                boss->unk_1C0 = 0;
                boss->unk_1C4++;
            }
            break;
        case 4:
            if (boss->unk_1C0 == 0) {
                func_ov018_020f2d90(boss, 17, 0);
                boss->unk_1D4 = boss->base.actor.position.x;
                boss->unk_1D8 = boss->base.actor.position.y;
                boss->unk_1DC = boss->base.actor.position.z;
                boss->unk_1E0 = boss->base.homeX;
                boss->unk_1E4 = boss->base.homeY;
                boss->unk_1E8 = boss->base.homeZ + I2F(16);
                boss->unk_1C2 = 15;
            }
            func_02026590(&boss->unk_1D4, boss->unk_1E0, (u16)(boss->unk_1C2 - boss->unk_1C0));
            func_02026590(&boss->unk_1D8, boss->unk_1E4, (u16)(boss->unk_1C2 - boss->unk_1C0));
            func_02026590(&boss->unk_1DC, boss->unk_1E8, (u16)(boss->unk_1C2 - boss->unk_1C0));
            boss->base.actor.position.x = boss->unk_1D4;
            boss->base.actor.position.y = boss->unk_1D8;
            boss->base.actor.position.z = boss->unk_1DC + (FX_SinIdx((0x8000 / boss->unk_1C2) * boss->unk_1C0) * 8);
            if (boss->unk_204 == 0) {
                boss->unk_204 = BtlEnmAi_AttackAt(226, &boss->base, boss->base.actor.position.x, boss->base.actor.position.y,
                                                  boss->base.actor.position.z);
                if (boss->unk_204 == 1) {
                    BtlSe_PlayAtSubX(SEIDX_SE_SBAT_HIT, boss->base.actor.position.x);
                }
            }
            if (boss->unk_1C0 < boss->unk_1C2) {
                boss->unk_1C0++;
            } else {
                boss->unk_1C0 = 0;
                boss->unk_1C4++;
            }
            break;
        case 5:
            if (boss->unk_1C0 == 0) {
                func_ov018_020f2d90(boss, 18, 1);
                boss->unk_1C2 = 30;
            }
            func_020265d4(&boss->base.actor.position.z, boss->base.homeZ, (u16)(boss->unk_1C2 - boss->unk_1C0));
            if (SpriteMgr_IsAnimationFinished(&boss->base.sprite.sprite)) {
                BtlEnmAi_ReleaseSubAttackSlot(&boss->base);
                func_ov018_020f2e48(boss, func_ov018_020f3284);
            } else {
                boss->unk_1C0++;
            }
            break;
    }
}

static void func_ov018_020f40f0(Boss00Sml* boss) {
    s32 homeX;

    if (boss->unk_1C0 == 0) {
        boss->base.actor.flags |= 0x10;
        func_ov018_020f2d90(boss, 4, 0);
        boss->unk_1C2 = 30;
        if (RNG_Next(2)) {
            homeX = -0x40000;
        } else {
            homeX = 0x140000;
        }
        boss->base.homeX = homeX;
        boss->base.homeZ = I2F_RND(RNG_Next(300) - 0x100);
    }
    func_02026590(&boss->base.actor.position.x, boss->base.homeX, (u16)(boss->unk_1C2 - boss->unk_1C0));
    func_02026590(&boss->base.actor.position.z, boss->base.homeZ, (u16)(boss->unk_1C2 - boss->unk_1C0));
    if (boss->unk_1C0 < boss->unk_1C2) {
        boss->unk_1C0++;
    } else {
        boss->base.flags18C |= 0x1000;
        boss->unk_1CC = BtlEnmAi_DefeatSub(&boss->base);
    }
}

static void func_ov018_020f4220(Boss00Sml* boss) {
    Boss00AttackSpawn spawn;
    s16               direction;

    boss->unk_1D0 = 0;
    boss->base.flags18C &= ~1;
    boss->base.actor.flags &= ~0x80000000;
    if (boss->unk_1C0 == 0) {
        if (boss->base.flags18C & 0x300) {
            func_ov018_020f2d90(boss, data_ov018_020fec68[boss->unk_1C6], 1);
            if (RNG_Next(10) == 0) {
                spawn.position.x = boss->base.actor.position.x + (s32)I2F_RND(RNG_Next(16) - 8);
                spawn.position.y = boss->base.actor.position.y;
                spawn.position.z = boss->base.actor.position.z + (s32)I2F_RND(RNG_Next(16) - 8);
                if (boss->base.actor.position.x < (gBattle->stages[1].width / 2)) {
                    direction = 1;
                } else {
                    direction = 0;
                }
                spawn.direction = direction;
                spawn.unk_0E    = RNG_Next(2) + 1;
                EasyTask_CreateTask(&gBattle->subPool, &Tsk_TaskBoss00_Spark, NULL, 0, NULL, &spawn);
            }
            BtlSe_PlayAtSubX(SEIDX_SE_SBAT_VOC_DAMAGE, boss->base.actor.position.x);
        } else {
            func_ov018_020f2d90(boss, 5, 1);
        }
    }
    if (!(boss->base.flags18C & 0x300)) {
        func_02026590(&boss->base.actor.position.x, boss->base.homeX, (u16)(10 - boss->unk_1C0));
        func_02026590(&boss->base.actor.position.y, boss->base.homeY, (u16)(10 - boss->unk_1C0));
        func_02026590(&boss->base.actor.position.z, -I2F(40), (u16)(10 - boss->unk_1C0));
        BtlEnmAi_FacePartner(&boss->base);
    }
    if (SpriteMgr_IsAnimationFinished(&boss->base.sprite.sprite)) {
        if (boss->base.flags18C & 0x300) {
            func_ov018_020f2d90(boss, data_ov018_020fec74[boss->unk_1C6], 0);
            func_ov018_020f2e48(boss, func_ov018_020f339c);
        } else {
            if (boss->unk_1C4 < 2) {
                boss->unk_1C4++;
                func_ov018_020f2d90(boss, boss->unk_1C4 + 5, 1);
            } else {
                func_ov018_020f2e48(boss, func_ov018_020f3284);
            }
        }
    } else {
        boss->unk_1C0++;
    }
}

static void func_ov018_020f4520(Boss00Sml* boss) {
    if (boss->unk_1C0 == 0) {
        if (boss->base.flags18C & 0x100) {
            data_ov018_020ff644--;
        } else if (boss->base.flags18C & 0x200) {
            data_ov018_020ff640--;
        } else if (boss->base.flags18C & 0x400) {
            data_ov018_020ff642--;
        }
        boss->unk_1C0++;
    }
    if (BtlEnmAi_UpdateSubDefeat(&boss->base) == 0) {
        boss->unk_1CC = 0;
    }
}

static void func_ov018_020f45c0(Boss00Sml* boss) {
    if (boss->unk_1C0 == 0) {
        switch (BtlCutIn_GetSpecialKind()) {
            case 1:
                func_ov018_020f2d90(boss, 3, 0);
                break;
            case 2:
                func_ov018_020f2d90(boss, 8, 0);
                break;
            default:
                func_ov018_020f2d90(boss, 3, 0);
                break;
        }
    }
    if (BtlEnmAi_UpdateSpecialWait(&boss->base, 1, 3) == 0) {
        func_ov018_020f2e48(boss, func_ov018_020f3284);
    } else {
        boss->unk_1C0++;
    }
}

static s32 Boss00Sml_RG_Init(TaskPool* pool, Task* task, void* args) {
    s32        isFlipped;
    Boss00Sml* boss = task->data;

    MI_CpuSet(boss, 0, sizeof(*boss));
    BtlEnmMgr_InitActor(&boss->base, args);
    if (boss->base.actor.position.x < (gBattle->partner)->position.x) {
        isFlipped = 1;
    } else {
        isFlipped = 0;
    }
    boss->base.actor.isFlipped  = isFlipped;
    boss->unk_1CC               = 1;
    boss->unk_1D0               = 0;
    boss->base.actor.position.x = (s32)I2F_RND(RNG_Next(F2I(gBattle->stages[1].width * 2))) - (gBattle->stages[1].width / 2);
    boss->base.actor.position.y = (s32)I2F_RND(RNG_Next(F2I(gBattle->stages[1].height * 2))) - (gBattle->stages[1].height / 2);
    boss->base.actor.position.z = I2F_RND(RNG_Next(128) - 0x100);
    BtlSprite_LoadDirect(1, &boss->base.sprite, &data_ov018_020fec90[boss->base.spriteIndex], 7, 9, 8, 19, 1);
    if (boss->base.actor.isFlipped == 1) {
        BtlSprite_SetFlip(&boss->base.sprite, 1);
    }
    BtlHit_LoadSparkForActor(1, &boss->base.subSprite, &boss->base.actor);
    BtlEnmAi_AddToSubList(&boss->base);
    func_ov018_020f2e48(boss, func_ov018_020f2e70);
    return 1;
}

static s32 Boss00Sml_RG_Spl_Init(TaskPool* pool, Task* task, void* args) {
    const Boss00SmlSplArgs* params = args;
    Boss00AttackSpawn       spawn;
    s16                     direction;
    Boss00Sml*              boss = task->data;

    MI_CpuSet(boss, 0, sizeof(*boss));
    BtlEnmMgr_InitActor(&boss->base, args);
    boss->base.actor.position.x = params->spawn.x + (gBattle->stages[1].width / 2);
    boss->base.actor.position.y = params->spawn.y + I2F(192);
    boss->base.actor.position.z = params->spawn.z;
    boss->base.homeX            = params->unk_14;
    boss->base.homeY            = params->unk_18;
    boss->base.homeZ            = params->unk_1C;
    if (boss->base.homeX < (gBattle->stages[1].width / 2)) {
        boss->base.actor.isFlipped = 0;
    } else {
        boss->base.actor.isFlipped = 1;
    }
    boss->base.flags18C = params->unk_20;
    boss->unk_1CC       = 1;
    boss->unk_1D0       = 0;
    boss->unk_1C2       = params->unk_22 - (params->unk_22 % 2);
    spawn.position.x    = gBattle->stages[0].viewX + (params->spawn.x + (s32)I2F_RND(RNG_Next(32) - 16));
    spawn.position.y    = params->spawn.y + (s32)I2F_RND(RNG_Next(16) - 8);
    spawn.position.z    = params->spawn.z + (s32)I2F_RND(RNG_Next(32) - 16);
    if (boss->base.actor.isFlipped == 1) {
        direction = 1;
    } else {
        direction = 0;
    }
    spawn.direction = direction;
    spawn.unk_0E    = (params->unk_22 / 2) + (params->unk_22 % 2);
    EasyTask_CreateTask(&gBattle->mainPool, &Tsk_TaskBoss00_Supple, NULL, 0, NULL, &spawn);
    boss->base.actor.flags |= 0x10;
    BtlSprite_LoadDirect(1, &boss->base.sprite, &data_ov018_020fec90[boss->base.spriteIndex], 7, 9, 8, 19, 0);
    if (boss->base.actor.isFlipped == 1) {
        BtlSprite_SetFlip(&boss->base.sprite, 1);
    }
    BtlHit_LoadSparkForActor(1, &boss->base.subSprite, &boss->base.actor);
    BtlEnmAi_AddToSubList(&boss->base);
    func_ov018_020f2ce0(boss);
    func_ov018_020f2e48(boss, func_ov018_020f309c);
    return 1;
}

static s32 Boss00Sml_RG_Update(TaskPool* pool, Task* task, void* args) {
    Boss00Sml* boss = task->data;

    if (gBattle->flags & BATTLE_FLAG_SPECIAL) {
        if ((boss->unk_1C8 == func_ov018_020f309c) || (boss->unk_1C8 == func_ov018_020f40f0)) {
#ifdef REGION_USA
            BtlActor_PopPendingCommand(&boss->base.actor);
#endif
            return 1;
        }
    }
    switch (BtlActor_PopPendingCommand(&boss->base.actor)) {
        case 1:
            if (!(boss->base.actor.flags & 0x10)) {
                func_ov018_020f2e48(boss, func_ov018_020f4220);
            }
            break;
        case 3:
            func_ov018_020f2e48(boss, func_ov018_020f4520);
            break;
        case 6:
            if (!(boss->base.flags18C & 0x300)) {
                func_ov018_020f2e48(boss, func_ov018_020f45c0);
            }
            break;
    }
    if ((boss->base.flags18C & 0x800) && !(data_ov018_020ff646 & 0x10)) {
        boss->base.flags18C = boss->base.flags18C & ~0x800;
    }
    if (data_ov018_020ff646 & 0x10) {
        if (!(boss->base.flags18C & 0x800)) {
            boss->base.flags18C = boss->base.flags18C | 0x800;
            func_ov018_020f2e48(boss, func_ov018_020f40f0);
        }
    }
    if ((data_ov018_020ff648 == 3) && !(boss->base.actor.flags & 4) && (boss->unk_1C8 != func_ov018_020f40f0)) {
        func_ov018_020f2e48(boss, func_ov018_020f40f0);
    }
    boss->unk_1D0 += 0x100;
    if (boss->unk_1D0 > 0x1000) {
        boss->unk_1D0 = -0x1000;
    }
    if (boss->unk_1C8 != NULL) {
        boss->unk_1C8(boss);
    }
    BtlActor_UpdateEffects(1, &boss->base.actor);
    BtlSprite_Update(&boss->base.sprite);
    BtlSprite_Update(&boss->base.subSprite);
    return boss->unk_1CC;
}

static s32 Boss00Sml_RG_Render(TaskPool* pool, Task* task, void* args) {
    struct {
        s16 y;
        s16 x;
    } screen;
    Boss00Sml* boss;

    boss = task->data;
    if (gBattle->flags & BATTLE_FLAG_SPECIAL) {
        if ((boss->unk_1C8 == func_ov018_020f309c) || (boss->unk_1C8 == func_ov018_020f40f0)) {
            return 1;
        }
    }
    if (!(boss->base.flags18C & 1)) {
        BtlStage_WorldToScreen(1, &screen.x, &screen.y, boss->base.actor.position.x, boss->base.actor.position.y,
                               boss->base.actor.position.z);
        BtlSprite_SetPosition(&boss->base.sprite, screen.x, screen.y);
        if (boss->base.flags18C & 0x300) {
            BtlSprite_SetSortKey(&boss->base.sprite, 0x7FFFEFFF);
        } else {
            BtlSprite_SetSortKey(&boss->base.sprite, 0x7FFFFFFF - boss->base.actor.position.y);
        }
        BtlSprite_Render(&boss->base.sprite);
        boss->base.actor.screenX = screen.x;
        boss->base.actor.screenY = screen.y;
        BtlHit_DrawSparkOnActor(&boss->base.subSprite, &boss->base.actor);
    }
    return 1;
}

static const BattleSpriteDesc data_ov018_020fecb0 = {&data_ov018_020fec90[0], data_ov018_020fecd0, 4, 19, 64};

static const BattleSpriteDesc data_ov018_020fecc0 = {&data_ov018_020fec90[1], data_ov018_020fecd0, 4, 19, 64};

const BattleSpriteDesc* data_ov018_020ff42c[2] = {
    &data_ov018_020fecb0,
    &data_ov018_020fecc0,
};

static s32 Boss00Sml_RG_Destroy(TaskPool* pool, Task* task, void* args) {
    Boss00Sml* boss = task->data;

    BtlEnmAi_RemoveFromSubList(&boss->base);
    BtlSprite_SetPaletteMode(&boss->base.sprite, 0);
    BtlSprite_Release(&boss->base.sprite);
    BtlSprite_Release(&boss->base.subSprite);
    return 1;
}

static s32 Boss00Sml_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = Boss00Sml_RG_Init,
        .update     = Boss00Sml_RG_Update,
        .render     = Boss00Sml_RG_Render,
        .cleanup    = Boss00Sml_RG_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}

const TaskHandle Tsk_Boss00Sml_RG = {"Task_Boss00Sml_RG", Boss00Sml_RG_RunTask, sizeof(Boss00Sml)};

const TaskHandle Tsk_Boss00Sml_RG_Spl = {"Task_Boss00Sml_RG_Spl", Boss00Sml_RG_Spl_RunTask, sizeof(Boss00Sml)};

static s32 Boss00Sml_RG_Spl_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = Boss00Sml_RG_Spl_Init,
        .update     = Boss00Sml_RG_Update,
        .render     = Boss00Sml_RG_Render,
        .cleanup    = Boss00Sml_RG_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}
