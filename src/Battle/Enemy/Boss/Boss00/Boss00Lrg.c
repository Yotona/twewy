#include "Battle/BattleRegion.h"
#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlCollision.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss00.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BossExp1.h"
#include "Battle/Tasks/BtlEff.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/Math/Random.h"
#include "Engine/Resources/TexVram.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "FixedPoint.h"
#include "SpriteMgr.h"
#include <nitro/fx.h>
#include <nitro/math.h>
#include <nitro/mi/cpumem.h>

const BinIdentifier Boss00Lrg_Idens[3] = {
    {3,     "Apl_Mor/Grp_Boss00b.bin"},
    {3,   "Apl_Mor/Grp_Boss00f_0.bin"},
    {3, "Apl_Mor/Grp_Boss00b_EFF.bin"},
};

static void func_ov018_020f6134(Boss00Lrg* boss);

static const BattleSpriteAnim data_ov018_020feee4[68] = {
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

static void func_ov018_020f6194(Boss00Lrg* boss);
static void func_ov018_020f637c(Boss00Lrg* boss);
static void func_ov018_020f6498(Boss00Lrg* boss);
static void func_ov018_020f6ac0(Boss00Lrg* boss);
static void func_ov018_020f6dac(Boss00Lrg* boss);
static void func_ov018_020f705c(Boss00Lrg* boss);
static void func_ov018_020f755c(Boss00Lrg* boss);
static void func_ov018_020f7b70(Boss00Lrg* boss);
static void func_ov018_020f7f70(Boss00Lrg* boss);
static void func_ov018_020f8280(Boss00Lrg* boss);
static void func_ov018_020f8b48(Boss00Lrg* boss);
static void func_ov018_020f8b70(Boss00Lrg* boss);
static void func_ov018_020f90d0(Boss00Lrg* boss);
static void func_ov018_020f9354(Boss00Lrg* boss);
static void func_ov018_020fa234(Boss00Lrg* boss);
static void func_ov018_020fa50c(Boss00Lrg* boss);
static s32  Boss00Lrg_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const BattleSpriteDesc data_ov018_020fedc0 = {&Boss00Lrg_Idens[0], data_ov018_020feee4, 0, 5, 546};

u16 data_ov018_020ff648;
s32 data_ov018_020ff64c;
s32 data_ov018_020ff650;
s32 data_ov018_020ff654;

const BattleSpriteDesc data_ov018_020fede0 = {&Boss00Lrg_Idens[1], data_ov018_020feee4, 64, 4, 64};

static const u8 data_ov018_020fee08[2][6][7] = {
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

static const BattleSpriteDesc data_ov018_020fedd0 = {&Boss00Lrg_Idens[0], data_ov018_020feee4, 0, 4, 546};

static u32 data_ov018_020ff4ac[1] = {
    1,
};

const TaskHandle Tsk_Boss00Lrg = {"Tsk_Boss00Lrg", Boss00Lrg_RunTask, sizeof(Boss00Lrg)};

static void func_ov018_020f56ec(Boss00Lrg* boss) {
    BtlSprite_LoadDirect(0, &boss->sprite_1C0, &data_ov018_020fec90[boss->base.spriteIndex], 7, 9, 8, 19, 1);
}

static void func_ov018_020f573c(Boss00Lrg* boss) {
    BtlSprite_Release(&boss->sprite_1C0);
}

static const u32 data_ov018_020fee5c[34];

// Nonmatching
static s32 func_ov018_020f574c(Boss00Lrg* boss, u32 animTableIndex, s32 playOnce) {
    s32                     radius;
    s32                     height;
    const BattleSpriteDesc* desc;
    s32                     isFlipped;
    s32                     idenIndex;
    s32                     result;
    u16                     loadType;
    u16                     paletteEntry;
    BattleEnemyParams*      params    = BtlEnmMgr_GetParams(&boss->base);
    s32                     flags18C  = boss->base.flags18C & 0x100;
    s16                     packIndex = ((s16*)(data_ov018_020fee5c))[animTableIndex];

    if (animTableIndex < 64) {
        desc      = BtlEnmMgr_GetSpriteDesc(&boss->base);
        radius    = params->collisionRadius;
        idenIndex = 0;
        if (flags18C) {
            paletteEntry = 6;
        } else {
            paletteEntry = desc->paletteEntry;
        }
        height   = params->collisionHeight;
        loadType = 2;
    } else {
        desc         = &data_ov018_020fede0;
        radius       = 16;
        height       = 16;
        idenIndex    = 1;
        paletteEntry = 4;
        loadType     = 0;
    }
    if (boss->unk_26C == packIndex) {
        result = BtlSprite_SetAnimFromTable(&boss->base.sprite, animTableIndex, playOnce);
        if (boss->unk_270 != flags18C) {
            BtlSprite_SetPaletteSource(&boss->base.sprite, paletteEntry);
        }
    } else {
        BtlCollision_Remove(&boss->base.collider);
        BtlCollision_Add(&boss->base.collider, 1, radius, height);
        if (boss->base.sprite.flags & 1) {
            isFlipped = 1;
        } else {
            isFlipped = 0;
        }
        boss->base.actor.isFlipped = isFlipped;
        BtlSprite_Release(&boss->base.sprite);
        BtlEnmMgr_LoadSprite(0, &boss->base.sprite, &Boss00Lrg_Idens[idenIndex], data_ov018_020feee4, animTableIndex,
                             paletteEntry, desc->charTiles, 2, loadType, packIndex);
        result = BtlSprite_SetAnimFromTable(&boss->base.sprite, animTableIndex, playOnce);
        if (boss->base.actor.isFlipped == 1) {
            BtlSprite_SetFlip(&boss->base.sprite, 1);
        } else {
            BtlSprite_SetFlip(&boss->base.sprite, 0);
        }
    }
    boss->unk_26C = packIndex;
    boss->unk_270 = flags18C;
    return result;
}

static void func_ov018_020f58e4(Boss00Lrg* boss, s16 animIndex, s32 lastAnim, s32 playOnce) {
    boss->unk_230 = animIndex;
    func_ov018_020f574c(boss, animIndex, 1);
}

static void func_ov018_020f58fc(Boss00Lrg* boss, s16 firstAnim, s32 lastAnim, s32 playOnce) {
    if (SpriteMgr_IsAnimationFinished(&boss->base.sprite.sprite)) {
        if (boss->unk_230 < lastAnim) {
            boss->unk_230++;
            func_ov018_020f574c(boss, (u16)(boss->unk_230), 1);
        } else if (playOnce == 0) {
            boss->unk_230 = firstAnim;
            func_ov018_020f574c(boss, (u16)(boss->unk_230), 1);
        }
    }
}

static s32 func_ov018_020f596c(Boss00Lrg* boss, s32 animIndex) {
    if ((boss->unk_230 == animIndex) && SpriteMgr_IsAnimationFinished(&boss->base.sprite.sprite)) {
        return 1;
    }
    return 0;
}

static void func_ov018_020f599c(Boss00Lrg* boss) {
    if ((boss->unk_228 % 82) < 14) {
        func_ov018_020f574c(boss, 0, 1);
    } else if ((boss->unk_228 % 82) < 24) {
        func_ov018_020f574c(boss, 1, 1);
    } else if ((boss->unk_228 % 82) < 42) {
        func_ov018_020f574c(boss, 2, 1);
    } else if ((boss->unk_228 % 82) < 51) {
        func_ov018_020f574c(boss, 3, 1);
    } else if ((boss->unk_228 % 82) < 63) {
        func_ov018_020f574c(boss, 4, 1);
    } else {
        func_ov018_020f574c(boss, 5, 1);
    }
    if ((boss->unk_228 % 82) == 14) {
        BtlSe_PlayAtMainX(SEIDX_SE_LBAT_FLAP, boss->base.actor.position.x);
    }
    if ((boss->unk_228 % 82) == 51) {
        BtlSe_PlayAtMainX(SEIDX_SE_LBAT_FLAP, boss->base.actor.position.x);
    }
    boss->unk_228++;
    boss->unk_250 += 0x199;
    if (boss->unk_250 > 0x2000) {
        boss->unk_250 = 0x2000;
    }
    if (((boss->unk_228 % 82) == 14) || ((boss->unk_228 % 82) == 51)) {
        boss->unk_250 = 0 - boss->unk_250;
    }
    if (boss->base.actor.position.z > -I2F(16)) {
        boss->unk_250 = -0x2000;
        boss->unk_228 = 14;
    }
    boss->base.actor.position.z += boss->unk_250;
}

static void func_ov018_020f5b54(Boss00Lrg* boss, s32 x, s32 y, s32 z, s32 targetX, s32 targetY, s32 targetZ, u16 unk20,
                                s16 unk22) {
    Boss00SmlSplArgs args;

    args.spawn.group              = 32;
    args.spawn.sprite             = boss->base.spriteIndex;
    args.spawn.spawnFlags.bits.b0 = 0;
    args.spawn.x                  = x;
    args.spawn.y                  = y;
    args.spawn.z                  = z;
    args.unk_14                   = targetX;
    args.unk_18                   = targetY;
    args.unk_1C                   = targetZ;
    args.unk_20                   = unk20;
    args.unk_22                   = unk22;
    EasyTask_CreateTask(&gBattle->subPool, &Tsk_Boss00Sml_RG_Spl, NULL, 0, NULL, &args);
}

static void func_ov018_020f5be8(Boss00Lrg* boss, u16 unk20, s16 unk22, s32 toLeft) {
    f32 targetZ = I2F_RND(RNG_Next(2) ? -32 : -96);
    s32 offsetY = RNG_Next(17) - 8;

    func_ov018_020f5b54(boss, boss->base.actor.position.x - gBattle->stages[0].viewX, boss->base.actor.position.y,
                        boss->base.actor.position.z,
                        (s32)I2F_RND((toLeft ? -1 : 1) * (RNG_Next(64) + 25)) + (gBattle->stages[1].width / 2),
                        I2F(offsetY) + (gBattle->stages[1].height / 2), targetZ, unk20, unk22);
}

static void func_ov018_020f5d6c(Boss00Lrg* boss, u16 unk20, s16 unk22, s32 toLeft) {
    func_ov018_020f5be8(boss, unk20, unk22, toLeft);
    BtlSe_PlayAtMainX(SEIDX_SE_SBAT_APPEARALONE, boss->base.actor.position.x);
}

static void func_ov018_020f5d8c(Boss00Lrg* boss, u16 unk20, s16 unk22, s32 toLeft) {
    f32 targetZ = I2F_RND(RNG_Next(2) ? -32 : -96);
    s32 offsetY = RNG_Next(17) - 8;

    func_ov018_020f5b54(boss, boss->base.actor.position.x - gBattle->stages[0].viewX, boss->base.actor.position.y,
                        boss->base.actor.position.z,
                        (s32)I2F_RND((toLeft ? -1 : 1) * (RNG_Next(18) + 91)) + (gBattle->stages[1].width / 2),
                        gBattle->stages[1].height / 2, (s32)targetZ + I2F(offsetY), unk20, unk22);
}

static void func_ov018_020f5f08(Boss00Lrg* boss, u16 unk20, s16 unk22, s32 toLeft) {
    func_ov018_020f5d8c(boss, unk20, unk22, toLeft);
    BtlSe_PlayAtMainX(SEIDX_SE_SBAT_APPEARALONE, boss->base.actor.position.x);
}

static void func_ov018_020f5f28(Boss00Lrg* boss) {
    boss->unk_22A = 0;
    data_ov018_020ff646 &= ~0xE0;
}

static void func_ov018_020f5f4c(Boss00Lrg* boss, void (*callback)(Boss00Lrg*)) {
    if (((boss->base.actor.flags & 4) == 0) || (callback == func_ov018_020f8b48)) {
        BtlEnmAi_ResetState(&boss->base);
        boss->unk_23C = callback;
        boss->unk_236 = 0;
        boss->unk_226 = 0;
        boss->unk_22C = 0;
        boss->unk_232 = 0;
    }
}

static void func_ov018_020f5f98(Boss00Lrg* boss, void (*callback)(Boss00Lrg*)) {
    boss->unk_23C = callback;
    boss->unk_236 = 0;
}

static void func_ov018_020f5fac(Boss00Lrg* boss) {
    switch (boss->unk_236) {
        case 0:
            if (boss->unk_226 == 0) {
                boss->unk_234 = 300;
                boss->base.actor.flags |= 0x20;
                BtlCollision_SetDisabled(&boss->base.collider, 1);
                boss->base.flags18C |= 0x1000;
                BtlEnmMgr_SpawnBossBar(&boss->base.actor);
            }
            if (boss->unk_226 == 100) {
                BtlSe_Play(SEIDX_SE_SBAT_FIRSTAPPEAR);
            }
            if (boss->unk_226 <= boss->unk_234) {
                boss->unk_226++;
            } else {
                boss->unk_226 = 0;
                boss->unk_236++;
            }
            break;
        case 1:
            if (gBattle->state == 2) {
                boss->base.flags18C &= ~0x1000;
                func_ov018_020f5f4c(boss, func_ov018_020f6ac0);
            }
            break;
    }
}

static void func_ov018_020f60a0(Boss00Lrg* boss) {
    switch (boss->unk_238) {
        default:
            break;
        case 0:
            func_ov018_020f5f4c(boss, func_ov018_020f6134);
            break;
        case 1:
        case 2:
        case 3:
            func_ov018_020f5f4c(boss, func_ov018_020f6194);
            break;
        case 4:
            func_ov018_020f5f4c(boss, func_ov018_020f637c);
            break;
        case 5:
            func_ov018_020f5f4c(boss, func_ov018_020f6498);
            break;
    }
    if (boss->unk_238 != 4) {
        boss->base.flags18C &= ~0x200;
    }
}

static void func_ov018_020f6134(Boss00Lrg* boss) {
    if (BtlEnmAi_RollAttack(&boss->base)) {
        if (RNG_Next(100) < 15) {
            func_ov018_020f5f4c(boss, func_ov018_020f6dac);
        } else {
            func_ov018_020f5f4c(boss, func_ov018_020f8b70);
        }
    } else {
        func_ov018_020f5f4c(boss, func_ov018_020f6ac0);
    }
}

// Nonmatching
static void func_ov018_020f6194(Boss00Lrg* boss) {
    BattleActor* mainActor = gBattle->player;
    s32          distanceX;
    u32          scale;
    s32          distanceX2;
    u16          roll;

    distanceX2      = boss->base.actor.position.x - mainActor->position.x;
    s32 stageWidth  = gBattle->stages[0].width;
    u16 spriteIndex = boss->base.spriteIndex;
    if (distanceX2 < 0) {
        distanceX2 = -distanceX2;
    }
    distanceX   = ABS((s16)F2I(boss->base.actor.position.x - (stageWidth / 2)));
    u8* weights = data_ov018_020fee08[spriteIndex][boss->unk_238];
    if (spriteIndex) {
        scale = 120;
    } else {
        scale = 100;
    }
    roll = RNG_Next(scale);
    if (RNG_Next(weights[0]) < boss->base.attackChance) {
        func_ov018_020f5f4c(boss, func_ov018_020f6ac0);
        if (distanceX2 < 0x80000) {
            if (roll < weights[2]) {
                func_ov018_020f5f4c(boss, func_ov018_020f6dac);
            } else {
                if (roll < (weights[2] + weights[3])) {
                    func_ov018_020f5f4c(boss, func_ov018_020f8b70);
                } else {
                    if (roll < (weights[4] + (weights[2] + weights[3]))) {
                        func_ov018_020f5f4c(boss, func_ov018_020f90d0);
                    } else if ((roll < (weights[5] + (weights[4] + (weights[2] + weights[3])))) && (distanceX2 > 0x30000)) {
                        func_ov018_020f5f4c(boss, func_ov018_020f9354);
                    }
                }
            }
        }
        if (distanceX > 64) {
            if ((distanceX < 224) && (roll < weights[1])) {
                func_ov018_020f5f4c(boss, func_ov018_020f705c);
            }
        }
        s32 stageWidth2 = gBattle->stages[0].width + ((u32)gBattle->stages[0].width >> 0x1F);
        if ((ABS(mainActor->position.x - (stageWidth2 >> 1)) < ((stageWidth2 >> 1) - I2F(64))) && (roll < weights[6])) {
            func_ov018_020f5f4c(boss, func_ov018_020fa50c);
        }
        if (boss->unk_244) {
            func_ov018_020f5f4c(boss, func_ov018_020fa50c);
            boss->unk_244 = 0;
        }
    } else {
        func_ov018_020f5f4c(boss, func_ov018_020f6ac0);
    }
}

static void func_ov018_020f637c(Boss00Lrg* boss) {
    if (boss->unk_226 == 0) {
        boss->unk_234 = 12;
    }
    if (data_ov018_020ff642 >= boss->unk_234) {
        if (boss->unk_226 <= 0) {
            boss->unk_226++;
        } else {
            func_ov018_020f5f4c(boss, func_ov018_020f8280);
        }
    } else {
        if (boss->unk_22A == 0) {
            func_ov018_020f5f4c(boss, func_ov018_020f7b70);
        } else {
            func_ov018_020f5f4c(boss, func_ov018_020f7f70);
        }
        for (u16 i = 0; i < boss->unk_22A; i++) {
            func_ov018_020f5d6c(boss, 128, (s16)((RNG_Next(4) * 10) + 80), RNG_Next(2));
        }
        if (boss->unk_22A < 12) {
            boss->unk_22A++;
        }
    }
}

static void func_ov018_020f6498(Boss00Lrg* boss) {
    f32          roll;
    Boss00Lrg*   boss2     = (Boss00Lrg*)(boss->base.partner);
    BattleActor* mainActor = gBattle->player;

    switch (boss->unk_236) {
        case 0:
            if (boss->unk_226 == 0) {
                func_ov018_020f574c(boss, 64, 0);
                BtlSprite_SetAnimFromTable(&boss2->base.sprite, 64, 0);
                boss->unk_234 = RNG_Next(60) + 90;
                boss->unk_25C = -0x20000;
            }
            func_02026590(&boss->base.actor.position.z, boss->unk_25C, (u16)(s16)(boss->unk_234 - boss->unk_226));
            if (boss->unk_226 > boss->unk_234) {
                boss->unk_226 = 0;
                if (data_ov018_020ff646 & 0x100) {
                    boss->unk_236 = 3;
                } else {
                    boss->unk_236 = 1;
                }
            } else {
                boss->unk_226++;
            }
            break;
        case 1:
            if (boss->unk_226 == 0) {
                boss->base.actor.flags |= 0x10;
                boss->base.flags18C |= 1;
                func_ov018_020fd858(boss, 1);
                boss->unk_234 = 60;
                BtlSe_PlayAtMainX(SEIDX_SE_LBAT_SFLYING01, boss->base.actor.position.x);
            }
            if (boss->unk_226 <= boss->unk_234) {
                boss->unk_226++;
            } else {
                boss->unk_226 = 0;
                boss->unk_236 = 4;
            }
            break;
        case 2:
            if (boss->unk_226 == 0) {
                if (boss2->base.sprite.flags & 1) {
                    s32 delta                   = I2F(RNG_Next(33) + 64);
                    boss->base.actor.position.x = mainActor->position.x + delta;
                    BtlEnmAi_SetFacing(&boss->base, 1);
                    if (boss->base.actor.position.x > (gBattle->stages[0].width - I2F(64))) {
                        boss->base.actor.position.x = gBattle->stages[0].width - I2F(64);
                    }
                } else {
                    s32 delta                   = I2F(RNG_Next(33) + 64);
                    boss->base.actor.position.x = mainActor->position.x - delta;
                    BtlEnmAi_SetFacing(&boss->base, 0);
                    if (boss->base.actor.position.x < I2F(64)) {
                        boss->base.actor.position.x = I2F(64);
                    }
                }
                boss->base.actor.position.y = I2F_RND(RNG_Next(F2I(gBattle->stages[0].height / 2)));
                boss->base.actor.position.z = boss2->base.actor.position.z;
                func_ov018_020fd858(boss, 0);
                boss->unk_234 = 4;
                BtlSe_PlayAtMainX(SEIDX_SE_LBAT_SFLYING02, boss->base.actor.position.x);
            }
            if (boss->unk_226 <= boss->unk_234) {
                boss->unk_226++;
            } else {
                boss->base.flags18C &= ~1;
                boss->base.actor.flags &= ~0x10;
                func_ov018_020f574c(boss, 67, 1);
                boss->unk_226 = 0;
                boss->unk_236 = 6;
            }
            break;
        case 3:
            if (boss->unk_226 == 0) {
                data_ov018_020ff646 &= ~0x100;
                boss2->base.actor.flags |= 0x10;
                func_ov018_020fd858(boss2, 1);
                boss->unk_234 = 60;
                BtlSe_PlayAtSubX(SEIDX_SE_LBAT_SFLYING01, boss->base.actor.position.x);
            }
            if (boss->unk_226 <= boss->unk_234) {
                boss->unk_226++;
            } else {
                boss->unk_226 = 0;
                boss->unk_236 = 2;
            }
            break;
        case 4:
            if (boss->unk_226 == 0) {
                if (!(boss->base.sprite.flags & 1)) {
                    boss2->base.actor.position.x = (gBattle->stages[1].width / 2) - (s32)I2F_RND(80 - RNG_Next(16));
                    BtlEnmAi_SetFacing(&boss2->base, 1);
                } else {
                    if ((80 - RNG_Next(16)) > 0) {
                        roll = 0.5f + I2F(80 - RNG_Next(16));
                    } else {
                        roll = I2F(80 - RNG_Next(16)) - 0.5f;
                    }
                    boss2->base.actor.position.x = (s32)roll + (gBattle->stages[1].width / 2);
                    BtlEnmAi_SetFacing(&boss2->base, 0);
                }
                boss2->base.actor.position.y = I2F_RND(RNG_Next(F2I(gBattle->stages[1].height / 2)));
                boss2->base.actor.position.z = boss->base.actor.position.z;
                func_ov018_020fd858(boss2, 0);
                boss->unk_234 = 4;
                BtlSe_PlayAtSubX(SEIDX_SE_LBAT_SFLYING02, boss->base.actor.position.x);
            }
            if (boss->unk_226 <= boss->unk_234) {
                boss->unk_226++;
            } else {
                boss2->base.actor.flags &= ~0x10;
                BtlSprite_SetAnimFromTable(&boss2->base.sprite, 67, 1);
                boss->unk_226 = 0;
                boss->unk_236 = 6;
                data_ov018_020ff646 |= 0x100;
            }
            break;
        case 6:
            if (data_ov018_020ff646 & 0x100) {
                if (SpriteMgr_IsAnimationFinished(&boss2->base.sprite.sprite)) {
                    boss->unk_236 = 0;
                }
            } else {
                if (SpriteMgr_IsAnimationFinished(&boss->base.sprite.sprite)) {
                    boss->unk_236 = 0;
                }
                break;
            }
            break;
    }
}

u32 data_ov018_020ff4b0[2] = {
    (u32)&data_ov018_020fedc0,
    (u32)&data_ov018_020fedd0,
};

static void func_ov018_020f6ac0(Boss00Lrg* boss) {
    s32 posX;
    s32 distanceX = (s16)F2I(boss->base.actor.position.x - (gBattle->stages[0].width / 2));

    if (distanceX < 0) {
        distanceX = -distanceX;
    }
    func_ov018_020f599c(boss);
    if (boss->unk_22C == 0) {
        boss->unk_234 = BtlEnmAi_RollIdleTime(&boss->base);
    }
    if (distanceX < 128) {
        boss->base.actor.flags &= ~0x10000000;
    } else if (RNG_Next(10) == 0) {
        boss->base.actor.flags |= 0x10000000;
    }
    if (boss->base.actor.flags & 0x10000000) {
        if (distanceX > (RNG_Next(64) + 320)) {
            BtlEnmAi_FaceMainCentre(&boss->base);
        }
    } else if (distanceX > (RNG_Next(64) + 96)) {
        BtlEnmAi_FaceMainCentre(&boss->base);
    }
    if (boss->base.sprite.flags & 1) {
        boss->base.actor.position.x += boss->unk_236 ? 0x1400 : 0x2800;
    } else {
        boss->base.actor.position.x -= boss->unk_236 ? 0x1400 : 0x2800;
    }
    switch (boss->unk_236) {
        default:
            break;
        case 0:
            if ((boss->base.actor.flags & 0x10000000) && (RNG_Next(300) == 0)) {
                boss->unk_236++;
            }
            break;
        case 1:
            func_02026590(&boss->base.actor.position.z, -I2F(96), (u16)(s16)(90 - boss->unk_226));
            if (boss->unk_226 <= 90) {
                boss->unk_226++;
            } else {
                boss->unk_226 = 0;
                boss->unk_236++;
            }
            break;
        case 2:
            if (RNG_Next(90) == 0) {
                boss->unk_236++;
            }
            break;
        case 3:
            func_02026590(&boss->base.actor.position.z, -I2F(16), (u16)(s16)(120 - boss->unk_226));
            if (boss->unk_226 > 120) {
                boss->unk_226 = 0;
                boss->unk_236 = 0;
            } else {
                boss->unk_226++;
            }
            break;
    }
    if ((boss->unk_22C > boss->unk_234) && (boss->unk_236 == 0) && (posX = boss->base.actor.position.x, posX > 0) &&
        (posX < gBattle->stages[0].width))
    {
        func_ov018_020f5f4c(boss, func_ov018_020f60a0);
    } else {
        boss->unk_22C++;
    }
    if ((boss->unk_22E == 1) && (data_ov018_020ff642 < 5)) {
        func_ov018_020f5d6c(boss, 128, 120, RNG_Next(2));
    }
    boss->unk_22E = 0;
}

static void func_ov018_020f6dac(Boss00Lrg* boss) {
    BattleActor* mainActor = gBattle->player;

    switch (boss->unk_236) {
        case 0:
            func_ov018_020f599c(boss);
            if (((boss->unk_228 % 82) < 9) || (((boss->unk_228 % 82) >= 42) && ((boss->unk_228 % 82) < 51))) {
                boss->unk_226 = 0;
                boss->unk_236++;
            } else {
                boss->unk_226++;
            }
            break;
        case 1:
            if (boss->unk_226 == 0) {
                boss->unk_250 = 0;
                func_ov018_020f574c(boss, 3, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&boss->base.sprite.sprite)) {
                boss->unk_226 = 0;
                boss->unk_236++;
            } else {
                boss->unk_226++;
            }
            break;
        case 2:
            if (boss->unk_226 == 0) {
                func_ov018_020f574c(boss, 34, 1);
                if (boss->base.sprite.flags & 1) {
                    boss->unk_254 = boss->base.actor.position.x - I2F(128);
                    if (boss->unk_254 > gBattle->stages[0].width) {
                        if (boss->base.actor.position.x <= gBattle->stages[0].width) {
                            boss->unk_254 = boss->unk_254 > gBattle->stages[0].width;
                        } else {
                            boss->unk_254 = boss->base.actor.position.x;
                        }
                    }
                } else {
                    boss->unk_254 = boss->base.actor.position.x + I2F(128);
                    if (boss->unk_254 < 0) {
                        if (boss->base.actor.position.x >= 0) {
                            boss->unk_254 = 0;
                        } else {
                            boss->unk_254 = boss->base.actor.position.x;
                        }
                    }
                }
                boss->unk_258 = mainActor->position.y;
                boss->unk_25C = -0x10000;
            }
            func_02026590(&boss->base.actor.position.x, boss->unk_254, (u16)(s16)(10 - boss->unk_226));
            func_02026590(&boss->base.actor.position.y, boss->unk_258, (u16)(s16)(10 - boss->unk_226));
            func_02026590(&boss->base.actor.position.z, boss->unk_25C, (u16)(s16)(10 - boss->unk_226));
            if (boss->unk_226 <= 10) {
                boss->unk_226++;
            } else {
                boss->unk_226 = 0;
                boss->unk_236++;
            }
            break;
        case 3:
            if (boss->unk_226 == 0) {
                func_ov018_020f574c(boss, 35, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&boss->base.sprite.sprite)) {
                func_ov018_020f5f4c(boss, func_ov018_020f60a0);
            } else {
                boss->unk_226++;
            }
            break;
    }
}

// Nonmatching
static void func_ov018_020f705c(Boss00Lrg* boss) {
    s32 distanceX = (s16)F2I(boss->base.actor.position.x - (gBattle->stages[0].width / 2));

    switch (boss->unk_236) {
        case 0:
            if (boss->unk_226 == 0) {
                s32 phase     = boss->unk_228 - (82 * (boss->unk_228 / 82));
                boss->unk_234 = (phase < 42) ? 42 - phase : 82 - phase;
                boss->unk_254 = I2F_RND((distanceX < 0) ? F2I(gBattle->stages[0].width / 4) - 48
                                                        : F2I((gBattle->stages[0].width / 4) * 3) + 48);
                boss->unk_258 = gBattle->stages[0].height / 2;
                boss->unk_25C = -0x18000;
            }
            func_ov018_020f599c(boss);
            func_02026590(&boss->base.actor.position.x, boss->unk_254, (u16)(s16)(boss->unk_234 - boss->unk_226));
            func_02026590(&boss->base.actor.position.y, boss->unk_258, (u16)(s16)(boss->unk_234 - boss->unk_226));
            func_02026590(&boss->base.actor.position.z, boss->unk_25C, (u16)(s16)(boss->unk_234 - boss->unk_226));
            if (boss->unk_226 <= boss->unk_234) {
                boss->unk_226++;
            } else {
                boss->unk_226 = 0;
                boss->unk_234 = 0;
                boss->unk_236 += 2;
            }
            break;
        case 2:
            if (boss->unk_226 == 0) {
                func_ov018_020f58e4(boss, 11, 14, 1);
            }
            if (func_ov018_020f596c(boss, 11)) {
                boss->base.actor.position.x += (s32)I2F_RND((boss->base.sprite.flags & 1) ? 32 : -32);
            }
            if (func_ov018_020f596c(boss, 12)) {
                boss->base.actor.position.x += (s32)I2F_RND((boss->base.sprite.flags & 1) ? 16 : -16);
            }
            if (func_ov018_020f596c(boss, 13)) {
                data_ov018_020ff646 |= 0x80;
                BtlEnmAi_FaceMainCentre(&boss->base);
                boss->unk_226 = 0;
                boss->unk_236++;
            } else {
                boss->unk_226++;
            }
            func_ov018_020f58fc(boss, 11, 14, 1);
            break;
        case 3:
            if (boss->unk_226 == 0) {
                func_ov003_020c3b1c((u16*)&boss->bounce);
                BtlSe_Play(SEIDX_SE_LBAT_HANG);
            }
            if (func_ov018_020fdecc(&boss->bounce, &boss->base.actor.position.z, &boss->base.homeZ) == 0) {
                boss->unk_226 = 0;
                boss->unk_236++;
                func_ov018_020f574c(boss, 6, 0);
            } else {
                boss->unk_226++;
            }
            break;
        case 4:
            if (RNG_Next(5) == 0) {
                func_ov018_020f5f4c(boss, func_ov018_020fa234);
            } else {
                if (RNG_Next(90) == 0) {
                    boss->unk_226 = 0;
                    boss->unk_236++;
                } else {
                    boss->unk_226++;
                }
            }
            break;
        case 5:
            if (boss->unk_226 == 0) {
                BtlEnmAi_SetFacing(&boss->base, RNG_Next(2));
                func_ov018_020f574c(boss, 6, 1);
            }
            if (boss->unk_226 <= 10) {
                boss->unk_226++;
            } else {
                func_ov018_020f5f4c(boss, func_ov018_020f755c);
                break;
            }
            break;
    }
}

static void func_ov018_020f755c(Boss00Lrg* boss) {
    switch (boss->unk_236) {
        case 0:
            switch (boss->unk_232) {
                case 0:
                    if (boss->unk_226 == 0) {
                        func_ov018_020f574c(boss, 7, 1);
                        boss->unk_254 = boss->base.actor.position.x + (s32)I2F_RND((boss->base.sprite.flags & 1) ? 2 : -2);
                        boss->unk_25C = 0x666;
                        boss->unk_234 = 16;
                        data_ov018_020ff646 &= ~0x80;
                    }
                    func_02026590(&boss->base.actor.position.x, boss->unk_254, (u16)(s16)(boss->unk_234 - boss->unk_226));
                    boss->base.actor.position.z += boss->unk_25C * boss->unk_226;
                    if (SpriteMgr_IsAnimationFinished(&boss->base.sprite.sprite)) {
                        boss->unk_232++;
                        boss->unk_226 = 0;
                        return;
                    }
                    boss->unk_226++;
                    return;
                case 1:
                    if (boss->unk_226 == 0) {
                        func_ov018_020f574c(boss, 8, 1);
                        boss->base.actor.position.z -= I2F(32);
                        boss->unk_254 = boss->base.actor.position.x + (s32)I2F_RND((boss->base.sprite.flags & 1) ? 32 : -32);
                        boss->unk_25C = boss->base.actor.position.z + I2F(8);
                        boss->unk_234 = 6;
                    }
                    func_02026590(&boss->base.actor.position.x, boss->unk_254, (u16)(s16)(boss->unk_234 - boss->unk_226));
                    func_02026590(&boss->base.actor.position.z, boss->unk_25C, (u16)(s16)(boss->unk_234 - boss->unk_226));
                    if (SpriteMgr_IsAnimationFinished(&boss->base.sprite.sprite)) {
                        boss->unk_232++;
                        boss->unk_226 = 0;
                        return;
                    }
                    boss->unk_226++;
                    return;
                case 2:
                    if (boss->unk_226 == 0) {
                        func_ov018_020f574c(boss, 9, 1);
                        boss->unk_254 = (boss->base.actor.position.x + (s32)I2F_RND((boss->base.sprite.flags & 1) ? 46 : -46));
                        boss->unk_25C = (boss->base.actor.position.z + I2F(6));
                        boss->unk_234 = 11;
                    }
                    func_02026590(&boss->base.actor.position.x, boss->unk_254, (u16)(s16)(boss->unk_234 - boss->unk_226));
                    func_02026590(&boss->base.actor.position.z, boss->unk_25C, (u16)(s16)(boss->unk_234 - boss->unk_226));
                    if (SpriteMgr_IsAnimationFinished(&boss->base.sprite.sprite)) {
                        boss->unk_232++;
                        boss->unk_226 = 0;
                        return;
                    }
                    boss->unk_226++;
                    return;
                case 3:
                    if (boss->unk_226 == 0) {
                        func_ov018_020f574c(boss, 10, 1);
                        boss->unk_254 = (boss->base.actor.position.x + (s32)I2F_RND((boss->base.sprite.flags & 1) ? 4 : -4));
                        boss->unk_25C = (boss->base.actor.position.z - I2F(12));
                        boss->unk_234 = 5;
                    }
                    func_02026590(&boss->base.actor.position.x, boss->unk_254, (u16)(s16)(boss->unk_234 - boss->unk_226));
                    func_02026590(&boss->base.actor.position.z, boss->unk_25C, (u16)(s16)(boss->unk_234 - boss->unk_226));
                    if (SpriteMgr_IsAnimationFinished(&boss->base.sprite.sprite)) {
                        boss->unk_232 = 0;
                        boss->unk_226 = 0;
                        boss->unk_236++;
                        return;
                    }
                    boss->unk_226++;
                    return;
            }
            break;
        case 1:
            if (boss->unk_226 == 0) {
                boss->unk_228 = 14;
                boss->unk_250 = -0x2000;
                boss->unk_234 = 10;
                boss->unk_254 = (boss->base.actor.position.x + (s32)I2F_RND((boss->base.sprite.flags & 1) ? 8 : -8));
                boss->unk_25C = (boss->base.actor.position.z - I2F(44));
            }
            func_ov018_020f599c(boss);
            func_02026590(&boss->base.actor.position.x, boss->unk_254, (u16)(30 - boss->unk_226));
            func_02026590(&boss->base.actor.position.z, boss->unk_25C, (u16)(30 - boss->unk_226));
            if (boss->unk_226 <= 30) {
                boss->unk_226++;
            } else {
                func_ov018_020f5f4c(boss, func_ov018_020f6ac0);
            }
            break;
    }
}

static void func_ov018_020f7b70(Boss00Lrg* boss) {
    switch (boss->unk_236) {
        case 0:
            boss->base.actor.flags &= ~0x10000000;
            data_ov018_020ff646 |= 0x40;
            boss->unk_236++;
            break;
        case 1:
            if (boss->unk_226 == 0) {
                s32 height = F2I(boss->base.actor.position.z / 4);
                if (height < 0) {
                    height = -height;
                }
                boss->unk_234 = height;
                if (boss->base.sprite.flags & 1) {
                    boss->unk_254 = boss->base.actor.position.x + (s32)I2F_RND(boss->unk_234 * 4 + 20);
                } else {
                    boss->unk_254 = boss->base.actor.position.x - (s32)I2F_RND(boss->unk_234 * 4 + 20);
                }
                func_ov018_020f5d6c(boss, 128, 120, 0);
            }
            func_ov018_020f599c(boss);
            func_02026590(&boss->base.actor.position.x, boss->unk_254, (u16)(s16)((boss->unk_234 + 5) - boss->unk_226));
            if (boss->base.actor.position.y > (gBattle->stages[0].height - I2F(16))) {
                func_02026590(&boss->base.actor.position.y, gBattle->stages[0].height - I2F(16),
                              (u16)(s16)(boss->unk_234 - boss->unk_226));
            }
            func_02026590(&boss->base.actor.position.z, -I2F(20), (u16)(s16)(boss->unk_234 - boss->unk_226));
            func_02026590(&boss->unk_260, 0, (u16)(s16)(boss->unk_234 - boss->unk_226));
            if (boss->unk_226 <= boss->unk_234) {
                boss->unk_226++;
            } else {
                boss->unk_226 = 0;
                boss->unk_236++;
            }
            break;
        case 2:
            if (boss->unk_226 == 0) {
                func_ov018_020f574c(boss, 15, 1);
            }
            func_02026590(&boss->base.actor.position.x, boss->unk_254, (u16)(s16)(5 - boss->unk_226));
            func_02026590(&boss->base.actor.position.z, 0, (u16)(s16)(5 - boss->unk_226));
            if (SpriteMgr_IsAnimationFinished(&boss->base.sprite.sprite)) {
                boss->unk_226 = 0;
                boss->unk_236++;
            } else {
                boss->unk_226++;
            }
            break;
        case 3:
            if (boss->unk_226 == 0) {
                func_ov018_020f58e4(boss, 16, 21, 1);
                func_ov018_020f5d6c(boss, 128, 120, 1);
            }
            if (func_ov018_020f596c(boss, 16)) {
                func_ov018_020f5d6c(boss, 128, 120, 0);
            }
            if (func_ov018_020f596c(boss, 18)) {
                func_ov018_020f5d6c(boss, 128, 120, 1);
            }
            if (func_ov018_020f596c(boss, 21)) {
                boss->unk_226 = 0;
                boss->unk_236++;
            } else {
                boss->unk_226++;
            }
            func_ov018_020f58fc(boss, 16, 21, 1);
            break;
        case 4:
            func_ov018_020f574c(boss, 22, 0);
            boss->base.flags18C |= 0x200;
            data_ov018_020ff646 &= ~0x40;
            func_ov018_020f5f4c(boss, func_ov018_020f7f70);
            break;
    }
}

static void func_ov018_020f7f70(Boss00Lrg* boss) {
    if (boss->unk_226 == 0) {
        boss->unk_234 = 120;
    }
    if ((((boss->unk_22A % 2) == 1) && ((boss->unk_226 == 50) || (boss->unk_226 == 150))) ||
        (((boss->unk_22A % 2) == 0) && (boss->unk_226 == 100)))
    {
        func_ov018_020f574c(boss, 23, 1);
    }
    if (SpriteMgr_IsAnimationFinished(&boss->base.sprite.sprite)) {
        func_ov018_020f574c(boss, 22, 0);
    }
    if (boss->unk_226 <= boss->unk_234) {
        boss->unk_226++;
    } else {
        func_ov018_020f5f4c(boss, func_ov018_020f60a0);
    }
}

static void func_ov018_020f802c(Boss00Lrg* boss) {
    func_ov018_020f599c(boss);
    switch (boss->unk_236) {
        case 0:
            if (boss->unk_226 == 0) {
                boss->unk_22A = 0;
                boss->unk_234 = data_ov018_020ff648 + 2;
                boss->unk_236++;
            }
            break;
        case 1:
            if ((boss->unk_22A < boss->unk_234) || (data_ov018_020ff648 == 2)) {
                if (boss->unk_226 == 3) {
                    func_ov018_020f5d6c(boss, 128, 60, 0);
                }
                if (boss->unk_226 == 7) {
                    func_ov018_020f5d6c(boss, 128, 60, 1);
                }
            }
            if (boss->unk_226 > 10) {
                boss->unk_226 = 0;
                if (boss->unk_22A < boss->unk_234) {
                    boss->unk_22A++;
                } else {
                    func_ov018_020f5f4c(boss, func_ov018_020f60a0);
                    boss->unk_22A = 0;
                }
            } else {
                boss->unk_226++;
            }
            break;
    }
}

static s32 func_ov018_020f8150(Boss00Lrg* boss) {
    s32 angle;

    if (boss->base.sprite.flags & 1) {
        angle = 300;
    } else {
        angle = 301;
    }
    s16 angle16 = angle;
    if (boss->unk_22A >= boss->unk_234) {
        return 0;
    }
    if ((boss->unk_22A < boss->unk_234) || (data_ov018_020ff648 == 2)) {
        if (boss->unk_226 == 5) {
            func_ov018_020f5be8(boss, 2176, angle16, 0);
            BtlSe_Play(SEIDX_SE_SBAT_APPEAR);
        }
        if (boss->unk_226 == 15) {
            func_ov018_020f5d6c(boss, 2176, angle16, 1);
        }
    }
    if (boss->unk_226 == 10) {
        func_ov018_020f5f08(boss, 2176, angle16, 0);
    }
    if (boss->unk_226 == 20) {
        func_ov018_020f5f08(boss, 2176, angle16, 1);
    }
    if (boss->unk_226 > 20) {
        boss->unk_226 = 0;
        if (boss->unk_22A < boss->unk_234) {
            boss->unk_22A++;
        }
    } else {
        boss->unk_226++;
    }
    return 1;
}

static void func_ov018_020f8280(Boss00Lrg* boss) {
    s32 isBusy;

    switch (boss->unk_236) {
        case 0:
            if (boss->unk_226 == 0) {
                data_ov018_020ff646 |= 0x10;
                boss->base.actor.flags = (boss->base.actor.flags & ~0x10000000) | 0x10;
                boss->unk_22A          = 0;
                BtlSe_Play(SEIDX_SE_LBAT_SP);
            }
            if (boss->unk_226 <= 0) {
                boss->unk_226++;
            } else {
                boss->unk_226 = 0;
                boss->unk_236++;
            }
            break;
        case 1:
            if (boss->unk_238 == 4) {
                if (boss->unk_226 == 0) {
                    func_ov018_020f58e4(boss, 19, 20, 1);
                    boss->unk_234 = 10;
                    boss->unk_254 = boss->base.actor.position.x + ((boss->base.sprite.flags & 1) ? I2F(24) : -I2F(24));
                    boss->unk_258 = (gBattle->stages[0].height / 3) * 2;
                    boss->unk_25C = -0x10000;
                }
                func_02026590(&boss->base.actor.position.x, boss->unk_254, (u16)(boss->unk_234 - boss->unk_226));
                func_020265d4(&boss->base.actor.position.y, boss->unk_258, (u16)(boss->unk_234 - boss->unk_226));
                func_020265d4(&boss->base.actor.position.z, boss->unk_25C, (u16)(boss->unk_234 - boss->unk_226));
                if (func_ov018_020f596c(boss, 20)) {
                    func_ov018_020f58e4(boss, 27, 31, 1);
                    boss->unk_234 = data_ov018_020ff648 + 2;
                    boss->unk_226 = 0;
                    boss->unk_236++;
                } else {
                    boss->unk_226++;
                }
                func_ov018_020f58fc(boss, 19, 20, 1);
            } else {
                if (boss->unk_226 == 0) {
                    boss->unk_234 = 13;
                    boss->unk_254 = boss->base.actor.position.x +
                                    ((boss->base.sprite.flags & 1) ? boss->unk_234 * 0x2800 : 0 - (boss->unk_234 * 0x2800));
                    boss->unk_258 = gBattle->stages[0].height / 2;
                    boss->unk_25C = -0x20000;
                    func_ov018_020f574c(boss, 26, 1);
                }
                func_020265d4(&boss->base.actor.position.x, boss->unk_254, (u16)(boss->unk_234 - boss->unk_226));
                func_020265d4(&boss->base.actor.position.y, boss->unk_258, (u16)(boss->unk_234 - boss->unk_226));
                func_020265d4(&boss->base.actor.position.z, boss->unk_25C, (u16)(boss->unk_234 - boss->unk_226));
                if (SpriteMgr_IsAnimationFinished(&boss->base.sprite.sprite)) {
                    func_ov018_020f58e4(boss, 27, 31, 1);
                    boss->unk_234 = data_ov018_020ff648 + 2;
                    boss->unk_226 = 0;
                    boss->unk_236++;
                } else {
                    boss->unk_226++;
                }
            }
            break;
        case 2:
            if (func_ov018_020f596c(boss, 27)) {
                BtlSe_PlayAtMainX(SEIDX_SE_LBAT_FLAP_LARGE, boss->base.actor.position.x);
            }
            if (boss->unk_230 > 27) {
                isBusy = func_ov018_020f8150(boss);
            }
            if ((boss->unk_230 >= 30) && (isBusy == 0)) {
                boss->unk_236++;
            }
            func_ov018_020f58fc(boss, 27, 31, 1);
            break;
        case 3:
            if (boss->unk_226 == 90) {
                data_ov018_020ff646 &= ~0x10;
            }
            if (boss->unk_226 > 90) {
                boss->base.flags18C |= 0x100;
                func_ov018_020f574c(boss, 30, 1);
                boss->base.actor.flags &= ~0x10;
            }
            if (!(data_ov018_020ff646 & 0x13)) {
                boss->unk_238 = 0;
                func_ov018_020f5f4c(boss, func_ov018_020f60a0);
            } else {
                boss->unk_226++;
            }
            break;
    }
}

static void func_ov018_020f86e0(Boss00Lrg* boss) {
    if (boss->unk_226 == 0) {
        BtlEff_Dead_Spawn(boss->base.sprite.sprite.bits_0_1, boss->base.actor.position.x, boss->base.actor.position.y,
                          boss->base.actor.position.z, 0);
        boss->base.actor.radius        = 16;
        boss->base.actor.height        = 16;
        boss->base.actor.centerOffsetX = 0;
        boss->base.actor.centerHeight  = 0;
        func_ov018_020f574c(boss, 64, 0);
        BtlSprite_Release(&boss->base.subSprite);
        BtlHit_LoadSparkForActor(0, &boss->base.subSprite, &boss->base.actor);
        boss->unk_238 = 5;
    }
    func_02026590(&boss->base.actor.position.z, -I2F(16), (u16)(s16)(10 - boss->unk_226));
    if (boss->unk_226 <= 60) {
        boss->unk_226++;
    } else {
        func_ov018_020f5f4c(boss, func_ov018_020f6498);
    }
}

static const u32 data_ov018_020fee5c[34] = {
    0x20001,  0x10003,  0x30002,  0x50004,  0x60005,  0x80007,  0xA0009,  0xC000B,  0xD000C,  0xF000E,  0x130010, 0x130013,
    0x140014, 0x160015, 0x180017, 0x1A0019, 0x1B0019, 0x1D001C, 0x1F001E, 0x210020, 0x230022, 0x230024, 0x230024, 0x260025,
    0x280027, 0x2A0029, 0x2C002B, 0x2E002D, 0x30002F, 0x320031, 0x340033, 0x360035, 0,        0,
};

static void func_ov018_020f87c8(Boss00Lrg* boss) {
    switch (boss->unk_236) {
        case 0:
            boss->unk_228 = boss->unk_226;
            boss->unk_226 = 0;
            boss->unk_236++;
            break;
        case 1:
            if (boss->unk_226 == 0) {
                boss->unk_254 = boss->base.actor.position.x;
                boss->unk_258 = boss->base.actor.position.y;
                boss->unk_25C = boss->base.actor.position.z;
                func_ov018_020f574c(boss, 24, 1);
                boss->base.actor.position.y -= I2F(3);
                BtlSe_PlayAtMainX(SEIDX_SE_LBAT_VOC_DAMAGE, boss->base.actor.position.x);
            }
            if (SpriteMgr_IsAnimationFinished(&boss->base.sprite.sprite)) {
                boss->base.actor.position.y += I2F(2);
                boss->unk_226 = 0;
                boss->unk_236++;
            } else {
                boss->unk_226++;
            }
            break;
        case 2:
            if (boss->unk_226 == 0) {
                func_ov018_020f574c(boss, 25, 1);
                boss->base.actor.position.y += I2F(2);
            }
            if (SpriteMgr_IsAnimationFinished(&boss->base.sprite.sprite)) {
                boss->base.actor.position.x = boss->unk_254;
                boss->base.actor.position.y = boss->unk_258;
                boss->base.actor.position.z = boss->unk_25C;
                boss->base.flags18C |= 0x200;
                func_ov018_020f5f98(boss, func_ov018_020f7f70);
                boss->unk_226 = boss->unk_228 + 20;
                boss->unk_228 = 0;
                boss->unk_234 = 120;
                func_ov018_020f574c(boss, 22, 0);
                if (boss->unk_226 > boss->unk_234) {
                    func_ov018_020f5f4c(boss, func_ov018_020f637c);
                }
            } else {
                boss->unk_226++;
            }
            break;
    }
}

// Nonmatching
static void func_ov018_020f8980(Boss00Lrg* boss) {
    BossExp1Anims anims; // [2] and [3] are copies of [0] and [1]
    if (boss->unk_226 == 0) {
        data_ov018_020ff4ac[0] = 1;
        BtlSprite_InitAnim(&anims.slots[0].anim, 0, &Boss00Lrg_Idens[1]);
        BtlSprite_InitAnim(&anims.slots[1].anim, 0, &Boss00Lrg_Idens[0]);
        anims.slots[0].anim.unk_26     = 2;
        anims.slots[0].anim.bits_10_11 = 1;
        anims.slots[0].anim.unk_1E     = 0x800;
        anims.slots[0].anim.unk_1C     = 1;
        anims.slots[0].anim.animIndex  = 3;
        anims.slots[1].anim.bits_10_11 = 1;
        anims.slots[0].anim.unk_20     = 4;
        anims.slots[1].anim.unk_28     = 3;
        anims.slots[1].anim.unk_20     = 4;
        anims.slots[0].animTable       = data_ov018_020feee4;
        anims.slots[1].animTable       = data_ov018_020feee4;
        anims.slots[1].anim.unk_1E     = 0x3000;
        anims.slots[1].anim.packIndex  = 19;
        anims.slots[1].anim.unk_26     = 2;
        anims.slots[1].anim.animIndex  = 2;
        anims.slots[1].anim.pos.y      = 128;
        anims.slots[1].anim.unk_1C     = 1;
        anims.slots[0].anim.unk_28     = 3;
        anims.slots[0].anim.unk_22     = 2;
        anims.slots[0].anim.pos.y      = 96;
        anims.slots[1].anim.unk_22     = 2;
        anims.slots[0].anim.pos.x      = 128;
        anims.slots[1].anim.pos.x      = 128;
        anims.slots[1].anim.unk_18     = 2;
        anims.slots[2]                 = anims.slots[0];
        anims.slots[3]                 = anims.slots[1];
        BossExp1_SetAnims(&anims);
    }
    s32 finished = BossExp1_Play(&boss->base);
    if (BossExp1_IsRunning() && data_ov018_020ff4ac[0]) {
        BtlSprite_Release(&boss->base.sprite);
        BtlSprite_Release(&boss->base.subSprite);
        data_ov018_020ff4ac[0] = 0;
    }
    if ((finished == 0) && (EasyFade_IsFading() == 0)) {
        boss->unk_240       = 0;
        data_ov018_020ff648 = 0;
    } else {
        boss->unk_226++;
    }
}

static void func_ov018_020f8b48(Boss00Lrg* boss) {
    if (boss->base.spriteIndex == 0) {
        boss->unk_240 = BtlEnmAi_UpdateMainDeath(&boss->base);
    } else {
        func_ov018_020f8980(boss);
    }
}

static void func_ov018_020f8b70(Boss00Lrg* boss) {
    Boss00AttackSpawn spawn2;
    Boss00AttackSpawn spawn;
    s32               distanceX;
    BattleActor*      mainActor = gBattle->player;

    boss->unk_250 = 0;
    switch (boss->unk_236) {
        case 0:
            distanceX = F2I(mainActor->position.x - boss->base.actor.position.x);
            if (distanceX < 0) {
                distanceX = -distanceX;
            }
            if (distanceX < 96) {
                boss->unk_236++;
            } else {
                boss->unk_236 += 2;
            }
            break;
        case 1:
            if (boss->unk_226 == 0) {
                BtlSe_PlayAtMainX(SEIDX_SE_LBAT_VOC_ATTACK, boss->base.actor.position.x);
                BtlEnmAi_FacePlayer(&boss->base);
                if (boss->base.sprite.flags & 1) {
                    boss->unk_254 = mainActor->position.x - (s32)I2F_RND(RNG_Next(32) + 96);
                } else {
                    boss->unk_254 = mainActor->position.x + (s32)I2F_RND(RNG_Next(32) + 96);
                }
                boss->unk_258 = mainActor->position.y;
                boss->unk_25C = -0x33000;
                func_ov018_020f574c(boss, 3, 1);
            }
            if (boss->unk_226 == 9) {
                func_ov018_020f58e4(boss, 34, 35, 1);
            }
            if (boss->unk_226 > 9) {
                func_ov018_020f58fc(boss, 34, 35, 1);
            }
            func_02026590(&boss->base.actor.position.x, boss->unk_254, (u16)(s16)(30 - boss->unk_226));
            func_02026590(&boss->base.actor.position.y, boss->unk_258, (u16)(s16)(30 - boss->unk_226));
            func_02026590(&boss->base.actor.position.z, boss->unk_25C, (u16)(s16)(30 - boss->unk_226));
            if (boss->unk_226 <= 30) {
                boss->unk_226++;
            } else {
                func_ov018_020f58e4(boss, 36, 40, 1);
                boss->unk_226 = 0;
                boss->unk_236 += 2;
            }
            break;
        case 2:
            func_ov018_020f599c(boss);
            if (boss->unk_226 == 0) {
                BtlSe_PlayAtMainX(SEIDX_SE_LBAT_VOC_ATTACK, boss->base.actor.position.x);
                BtlEnmAi_FacePlayer(&boss->base);
                boss->unk_258 = mainActor->position.y;
                boss->unk_25C = -0x33000;
            }
            func_02026590(&boss->base.actor.position.y, boss->unk_258, (u16)(s16)(30 - boss->unk_226));
            func_02026590(&boss->base.actor.position.z, boss->unk_25C, (u16)(s16)(30 - boss->unk_226));
            if (boss->unk_226 <= 30) {
                boss->unk_226++;
            } else {
                func_ov018_020f58e4(boss, 36, 40, 1);
                boss->unk_226 = 0;
                boss->unk_236++;
            }
            break;
        case 3:
            if (boss->unk_226 == 0) {
                spawn2.position.x = boss->base.actor.position.x;
                spawn2.position.y = boss->base.actor.position.y;
                spawn2.position.z = boss->base.actor.position.z;
                spawn2.direction  = boss->base.sprite.flags & 1;
                TaskBoss00_DarkEye_CreateTask(boss, &spawn2);
                boss->unk_260 = 0x1000;
            }
            if (func_ov018_020f596c(boss, 36)) {
                spawn.position.x = boss->base.actor.position.x;
                spawn.position.y = boss->base.actor.position.y;
                spawn.position.z = boss->base.actor.position.z;
                spawn.direction  = boss->base.sprite.flags & 1;
                TaskBoss00_Darkness_CreateTask(boss, &spawn);
            }
            if (func_ov018_020f596c(boss, 40)) {
                boss->unk_258 = boss->base.actor.position.y;
                boss->unk_25C = boss->base.actor.position.z - I2F(24);
                boss->unk_226 = 0;
                boss->unk_234 = 12;
                boss->unk_236++;
            } else {
                boss->unk_226++;
            }
            func_ov018_020f58fc(boss, 36, 40, 1);
            break;
        case 4:
            func_ov018_020f599c(boss);
            func_02026590(&boss->base.actor.position.y, boss->unk_258, (u16)(s16)(boss->unk_234 - boss->unk_226));
            func_02026590(&boss->base.actor.position.z, boss->unk_25C, (u16)(s16)(boss->unk_234 - boss->unk_226));
            func_02026590(&boss->unk_260, 0, (u16)(s16)(30 - boss->unk_226));
            if (boss->unk_226 <= boss->unk_234) {
                boss->unk_226++;
            } else {
                boss->unk_226 = 0;
                boss->unk_236 = 0;
                BtlCollision_SetDisabled(&boss->base.collider, 1);
                func_ov018_020f5f4c(boss, func_ov018_020f60a0);
            }
            break;
    }
}

static void func_ov018_020f90d0(Boss00Lrg* boss) {
    BattleActor* mainActor = gBattle->player;

    switch (boss->unk_236) {
        case 0:
            func_ov018_020f599c(boss);
            if (boss->unk_226 == 0) {
                boss->base.actor.flags |= 0x10000000;
                BtlEnmAi_FacePlayer(&boss->base);
                if (boss->base.sprite.flags & 1) {
                    boss->unk_254 = mainActor->position.x - I2F(96);
                } else {
                    boss->unk_254 = mainActor->position.x + I2F(96);
                }
                boss->unk_258 = mainActor->position.y;
                boss->unk_25C = mainActor->position.z - I2F(256);
                BtlSe_PlayAtMainX(SEIDX_SE_LBAT_VOC_ATTACK, boss->base.actor.position.x);
            }
            func_02026590(&boss->base.actor.position.x, boss->unk_254, (u16)(s16)(60 - boss->unk_226));
            func_02026590(&boss->base.actor.position.y, boss->unk_258, (u16)(s16)(60 - boss->unk_226));
            func_02026590(&boss->base.actor.position.z, boss->unk_25C, (u16)(s16)(60 - boss->unk_226));
            if (boss->unk_226 <= 120) {
                boss->unk_226++;
            } else {
                boss->unk_226 = 0;
                boss->unk_236++;
            }
            break;
        case 1:
            if (boss->unk_226 == 0) {
                TaskBoss00_Glide_CreateTask(boss);
            }
            if (boss->unk_226 <= 2) {
                boss->unk_226++;
            } else {
                boss->unk_226 = 0;
                boss->unk_236++;
            }
            break;
        case 2:
            if (boss->unk_226 == 0) {
                if (boss->base.sprite.flags & 1) {
                    boss->unk_254 = boss->base.actor.position.x + I2F(512);
                } else {
                    boss->unk_254 = boss->base.actor.position.x - I2F(512);
                }
                boss->unk_25C = 0;
                func_ov018_020f574c(boss, 53, 1);
                BtlSe_PlayAtMainX(SEIDX_SE_LBAT_FLYINGATTACK, boss->base.actor.position.x);
            }
            func_02026590(&boss->base.actor.position.x, boss->unk_254, (u16)(s16)(60 - boss->unk_226));
            func_02026590(&boss->base.actor.position.z, boss->unk_25C, (u16)(s16)(25 - boss->unk_226));
            if (boss->unk_226 > 50) {
                func_02026590(&boss->base.actor.position.z, -I2F(16), (u16)(s16)(60 - boss->unk_226));
            }
            if (boss->unk_226 <= 60) {
                boss->unk_226++;
            } else {
                func_ov018_020f5f4c(boss, func_ov018_020f60a0);
            }
            break;
    }
}

// Nonmatching
static void func_ov018_020f9354(Boss00Lrg* boss) {
    s32          z         = boss->base.actor.position.z;
    s32          y         = boss->base.actor.position.y;
    BattleActor* mainActor = gBattle->player;
    s32          flipped   = boss->base.sprite.flags & 1;
    s32          x         = boss->base.actor.position.x;
    BattleStage* camera    = &gBattle->stages[0];

    switch (boss->unk_236) {
        case 0:
            func_ov018_020f599c(boss);
            if (boss->unk_226 == 0) {
                if ((boss->base.actor.position.x < 0) || (boss->base.actor.position.x > camera->width)) {
                    func_ov018_020f5f4c(boss, func_ov018_020f6ac0);
                    return;
                }
                if (((boss->base.actor.position.x < mainActor->position.x) && !(boss->base.sprite.flags & 1)) ||
                    ((boss->base.actor.position.x >= mainActor->position.x) && (boss->base.sprite.flags & 1)))
                {
                    BtlEnmAi_TurnAround(&boss->base);
                }
                BtlSe_PlayAtMainX(SEIDX_SE_LBAT_VOC_ATTACK, boss->base.actor.position.x);
                if (boss->base.sprite.flags & 1) {
                    boss->unk_254 = boss->base.actor.position.x + I2F(50);
                } else {
                    boss->unk_254 = boss->base.actor.position.x - I2F(50);
                }
                boss->unk_25C = -0x40000;
                boss->unk_234 = 20;
            }
            func_02026590(&boss->base.actor.position.x, boss->unk_254, (u16)(s16)(boss->unk_234 - boss->unk_226));
            func_02026590(&boss->base.actor.position.z, boss->unk_25C, (u16)(s16)(boss->unk_234 - boss->unk_226));
            if (boss->unk_226 <= boss->unk_234) {
                boss->unk_226++;
                return;
            }
            boss->unk_226 = 0;
            boss->unk_236++;
            break;
        case 1:
            switch (boss->unk_232) {
                default:
                    return;
                case 0:
                    if (boss->unk_226 == 0) {
                        func_ov018_020f574c(boss, 46, 1);
                        s32 posX = boss->base.actor.position.x;
                        if (boss->base.sprite.flags & 1) {
                            boss->unk_254 = (posX + 0x10000);
                        } else {
                            boss->unk_254 = (posX - 0x10000);
                        }
                    }
                    func_02026590(&boss->base.actor.position.x, boss->unk_254, (u16)(s16)(4 - boss->unk_226));
                    if (SpriteMgr_IsAnimationFinished(&boss->base.sprite.sprite)) {
                        boss->unk_226 = 0;
                        boss->unk_232++;
                    } else {
                        boss->unk_226++;
                    }
                    break;
                case 1:
                    if (boss->unk_226 == 0) {
                        func_ov018_020f574c(boss, 47, 1);
                        s32 posX2     = boss->base.actor.position.x;
                        boss->unk_254 = (boss->base.sprite.flags & 1) ? posX2 + 0x8000 : posX2 - 0x8000;
                        boss->unk_25C = (boss->base.actor.position.z + I2F(8));
                    }
                    func_02026590(&boss->base.actor.position.x, boss->unk_254, (u16)(s16)(4 - boss->unk_226));
                    func_02026590(&boss->base.actor.position.z, boss->unk_25C, (u16)(s16)(4 - boss->unk_226));
                    if (SpriteMgr_IsAnimationFinished(&boss->base.sprite.sprite)) {
                        boss->unk_226 = 0;
                        boss->unk_232++;
                    } else {
                        boss->unk_226++;
                    }
                    break;
                case 2:
                    if (boss->unk_226 == 0) {
                        func_ov018_020f574c(boss, 48, 1);
                        BtlSe_PlayAtMainX(SEIDX_SE_LBAT_UPPER, boss->base.actor.position.x);
                        s32 posX3     = boss->base.actor.position.x;
                        boss->unk_254 = (boss->base.sprite.flags & 1) ? posX3 - 0x10000 : posX3 + 0x10000;
                        boss->unk_258 = (boss->base.actor.position.y + I2F(8));
                        boss->unk_25C = (boss->base.actor.position.z + I2F(16));
                        boss->unk_268 = 0;
                    }
                    if (boss->unk_268 == 0) {
                        BattleAttackInfo attack5 = *BtlHit_GetAttackInfo(221);
                        attack5.halfDepth        = 96;
                        attack5.halfWidth        = 64;
                        attack5.halfHeight       = 32;
                        s32 hit       = BtlEnmAi_AttackAtWithInfo(&attack5, &boss->base, x + FX32_CONVERT(flipped ? 96 : -96),
                                                                  y - 0x8000, z - 0x30000);
                        boss->unk_268 = hit;
                        if (hit == 1) {
                            BtlSe_PlayAtMainX(SEIDX_SE_LBAT_HIT, boss->base.actor.position.x);
                        }
                    }
                    func_02026590(&boss->base.actor.position.x, boss->unk_254, (u16)(s16)(4 - boss->unk_226));
                    func_02026590(&boss->base.actor.position.y, boss->unk_258, (u16)(s16)(4 - boss->unk_226));
                    func_02026590(&boss->base.actor.position.z, boss->unk_25C, (u16)(s16)(4 - boss->unk_226));
                    if (SpriteMgr_IsAnimationFinished(&boss->base.sprite.sprite)) {
                        boss->unk_226 = 0;
                        boss->unk_232++;
                    } else {
                        boss->unk_226++;
                    }
                    break;
                case 3:
                    if (boss->unk_226 == 0) {
                        func_ov018_020f574c(boss, 49, 1);
                        s32 posX4     = boss->base.actor.position.x;
                        boss->unk_254 = (boss->base.sprite.flags & 1) ? posX4 - 0x40000 : posX4 + 0x40000;
                        boss->unk_258 = (boss->base.actor.position.y + I2F(8));
                        boss->unk_25C = (boss->base.actor.position.z + I2F(16));
                    }
                    if (boss->unk_268 == 0) {
                        BattleAttackInfo attack4 = *BtlHit_GetAttackInfo(221);
                        attack4.halfDepth        = 128;
                        attack4.halfWidth        = 64;
                        attack4.halfHeight       = 48;
                        s32 hit2      = BtlEnmAi_AttackAtWithInfo(&attack4, &boss->base, x + FX32_CONVERT(flipped ? 96 : -96),
                                                                  y - 0x10000, z);
                        boss->unk_268 = hit2;
                        if (hit2 == 1) {
                            BtlSe_PlayAtMainX(SEIDX_SE_LBAT_HIT, boss->base.actor.position.x);
                        }
                    }
                    func_02026590(&boss->base.actor.position.x, boss->unk_254, (u16)(s16)(4 - boss->unk_226));
                    func_02026590(&boss->base.actor.position.y, boss->unk_258, (u16)(s16)(4 - boss->unk_226));
                    func_02026590(&boss->base.actor.position.z, boss->unk_25C, (u16)(s16)(4 - boss->unk_226));
                    if (SpriteMgr_IsAnimationFinished(&boss->base.sprite.sprite)) {
                        boss->unk_226 = 0;
                        boss->unk_232++;
                        func_ov018_020f574c(boss, 50, 1);
                    } else {
                        boss->unk_226++;
                    }
                    break;
                case 4:
                    if (boss->unk_226 == 0) {
                        boss->unk_254 = (flipped) ? x - 0x10000 : x + 0x10000;
                        boss->unk_258 = (boss->base.actor.position.y - I2F(16));
                        boss->unk_25C = (boss->base.actor.position.z - I2F(24));
                    }
                    if (boss->unk_268 == 0) {
                        BattleAttackInfo attack3 = *BtlHit_GetAttackInfo(221);
                        attack3.halfHeight       = 32;
                        attack3.halfWidth        = 128;
                        attack3.halfDepth        = 64;
                        s32 hit3 = BtlEnmAi_AttackAtWithInfo(&attack3, &boss->base, x + FX32_CONVERT(flipped ? 32 : -32), y,
                                                             z + 0x30000);
                        boss->unk_268 = hit3;
                        if (hit3 == 1) {
                            BtlSe_PlayAtMainX(SEIDX_SE_LBAT_HIT, boss->base.actor.position.x);
                        }
                    }
                    func_02026590(&boss->base.actor.position.x, boss->unk_254, (u16)(s16)(4 - boss->unk_226));
                    func_02026590(&boss->base.actor.position.y, boss->unk_258, (u16)(s16)(4 - boss->unk_226));
                    func_02026590(&boss->base.actor.position.z, boss->unk_25C, (u16)(s16)(4 - boss->unk_226));
                    if (boss->unk_226 <= 4) {
                        boss->unk_226++;
                    } else {
                        boss->unk_226 = 0;
                        boss->unk_232++;
                    }
                    break;
                case 5:
                    if (boss->unk_226 == 0) {
                        boss->unk_254 = (flipped) ? x - 0x8000 : x + 0x8000;
                        boss->unk_25C = (boss->base.actor.position.z - I2F(24));
                    }
                    if (boss->unk_268 == 0) {
                        BattleAttackInfo attack2 = *BtlHit_GetAttackInfo(221);
                        attack2.halfWidth        = 32;
                        attack2.halfHeight       = 16;
                        attack2.halfDepth        = 64;
                        s32 hit4 = BtlEnmAi_AttackAtWithInfo(&attack2, &boss->base, x + FX32_CONVERT(flipped ? -32 : 32), y,
                                                             z - 0x20000);
                        boss->unk_268 = hit4;
                        if (hit4 == 1) {
                            BtlSe_PlayAtMainX(SEIDX_SE_LBAT_HIT, boss->base.actor.position.x);
                        }
                    }
                    func_02026590(&boss->base.actor.position.x, boss->unk_254, (u16)(s16)(5 - boss->unk_226));
                    func_02026590(&boss->base.actor.position.z, boss->unk_25C, (u16)(s16)(5 - boss->unk_226));
                    if (boss->unk_226 <= 4) {
                        boss->unk_226++;
                    } else {
                        boss->unk_226 = 0;
                        boss->unk_232++;
                    }
                    break;
                case 6:
                    if (boss->unk_226 == 0) {
                        boss->unk_25C = z - 0x8000;
                    }
                    if (boss->unk_268 == 0) {
                        BattleAttackInfo attack1 = *BtlHit_GetAttackInfo(221);
                        attack1.halfWidth        = 32;
                        attack1.halfHeight       = 16;
                        attack1.halfDepth        = 64;
                        s32 hit5 = BtlEnmAi_AttackAtWithInfo(&attack1, &boss->base, x + FX32_CONVERT(flipped ? -32 : 32), y,
                                                             z - 0x20000);
                        boss->unk_268 = hit5;
                        if (hit5 == 1) {
                            BtlSe_PlayAtMainX(SEIDX_SE_LBAT_HIT, boss->base.actor.position.x);
                        }
                    }
                    func_02026590(&boss->base.actor.position.z, boss->unk_25C, (u16)(s16)(5 - boss->unk_226));
                    if (boss->unk_226 <= 4) {
                        boss->unk_226++;
                    } else {
                        boss->unk_226 = 0;
                        boss->unk_232++;
                    }
                    break;
                case 7:
                    if (boss->unk_226 == 0) {
                        boss->unk_25C = z - 0x8000;
                    }
                    if (boss->unk_268 == 0) {
                        BattleAttackInfo attack0 = *BtlHit_GetAttackInfo(221);
                        attack0.halfWidth        = 32;
                        attack0.halfHeight       = 16;
                        attack0.halfDepth        = 64;
                        s32 hit6 = BtlEnmAi_AttackAtWithInfo(&attack0, &boss->base, x + FX32_CONVERT(flipped ? -32 : 32), y,
                                                             z - 0x20000);
                        boss->unk_268 = hit6;
                        if (hit6 == 1) {
                            BtlSe_PlayAtMainX(SEIDX_SE_LBAT_HIT, boss->base.actor.position.x);
                        }
                    }
                    func_02026590(&boss->base.actor.position.z, boss->unk_25C, (u16)(s16)(5 - boss->unk_226));
                    if (boss->unk_226 <= 10) {
                        boss->unk_226++;
                    } else {
                        boss->unk_226 = 0;
                        boss->unk_232++;
                    }
                    break;
                case 8:
                    if (boss->unk_226 == 0) {
                        func_ov018_020f574c(boss, 51, 1);
                        boss->unk_25C = boss->base.actor.position.z + I2F(8);
                    }
                    func_02026590(&boss->base.actor.position.z, boss->unk_25C, (u16)(s16)(5 - boss->unk_226));
                    if (SpriteMgr_IsAnimationFinished(&boss->base.sprite.sprite)) {
                        boss->unk_226 = 0;
                        boss->unk_232++;
                    } else {
                        boss->unk_226++;
                    }
                    break;
                case 9:
                    if (boss->unk_226 == 0) {
                        func_ov018_020f574c(boss, 52, 1);
                        s32 posX5     = boss->base.actor.position.x;
                        boss->unk_254 = (boss->base.sprite.flags & 1) ? posX5 - 0x10000 : posX5 + 0x10000;
                        boss->unk_25C = boss->base.actor.position.z + I2F(16);
                    }
                    func_02026590(&boss->base.actor.position.x, boss->unk_254, (u16)(s16)(5 - boss->unk_226));
                    func_02026590(&boss->base.actor.position.z, boss->unk_25C, (u16)(s16)(5 - boss->unk_226));
                    if (SpriteMgr_IsAnimationFinished(&boss->base.sprite.sprite)) {
                        boss->unk_226 = 0;
                        boss->unk_232 = 0;
                        boss->unk_236++;
                    } else {
                        boss->unk_226++;
                    }
                    break;
            }
            break;
        case 2:
            func_ov018_020f599c(boss);
            if (boss->unk_226 == 0) {
                boss->unk_268 = 0;
                BtlEnmAi_TurnAround(&boss->base);
                s32 posX6     = boss->base.actor.position.x;
                boss->unk_254 = (boss->base.sprite.flags & 1) ? posX6 + 0x32000 : posX6 - 0x32000;
                boss->unk_25C = -0x20000;
                boss->unk_234 = 30;
            }
            func_02026590(&boss->base.actor.position.x, boss->unk_254, (u16)(s16)(boss->unk_234 - boss->unk_226));
            func_02026590(&boss->base.actor.position.z, boss->unk_25C, (u16)(s16)(boss->unk_234 - boss->unk_226));
            if (boss->unk_226 <= boss->unk_234) {
                boss->unk_226++;
            } else {
                func_ov018_020f5f4c(boss, func_ov018_020f60a0);
            }
            break;
    }
}

// Nonmatching
static void func_ov018_020fa234(Boss00Lrg* boss) {
    const s32         sonicRepeatCount = 3;
    const s32         sonicWaitTime    = 70;
    const s32         sonicAttackTime  = 51;
    const s32         sonicInterval    = 26;
    const s32         sonicFarColumn   = 3;
    Boss00AttackSpawn spawn;
    s32               column2;
    s32               column3;
    s32               column;
    u32               distance;
    BattleActor*      mainActor = gBattle->player;

    switch (boss->unk_236) {
        case 0:
            if (boss->unk_226 == 0) {
                func_ov018_020f58e4(boss, 41, 45, 0);
                BtlSe_PlayAtMainX(SEIDX_SE_LBAT_VOC_ATTACK, boss->base.actor.position.x);
            }
            if (boss->unk_226 <= 10) {
                boss->unk_226++;
            } else {
                boss->unk_226 = 0;
                boss->unk_22A = 0;
                boss->unk_236++;
            }
            break;
        case 1:
            func_ov018_020f58fc(boss, 41, 45, 0);
            if (boss->unk_226 % sonicInterval == 0) {
                if (boss->base.actor.position.x < (gBattle->stages[0].width / 2)) {
                    column = 1;
                } else {
                    column = sonicFarColumn;
                }
                if (((F2I(mainActor->position.x) / F2I(gBattle->stages[0].width / 5)) - column) < 0) {
                    if (boss->base.actor.position.x < (gBattle->stages[0].width / 2)) {
                        column2 = 1;
                    } else {
                        column2 = sonicFarColumn;
                    }
                    distance = 0 - ((F2I(mainActor->position.x) / F2I(gBattle->stages[0].width / 5)) - column2);
                } else {
                    if (boss->base.actor.position.x < (gBattle->stages[0].width / 2)) {
                        column3 = 1;
                    } else {
                        column3 = sonicFarColumn;
                    }
                    distance = (F2I(mainActor->position.x) / F2I(gBattle->stages[0].width / 5)) - column3;
                }
                spawn.position.x = boss->base.actor.position.x;
                spawn.position.y = boss->base.actor.position.y;
                spawn.position.z = boss->base.actor.position.z;
                spawn.direction  = boss->base.sprite.flags & 1;
                if (((boss->unk_230 - 41) % 2)) {
                    spawn.unk_0E = (distance) ? 1 : 0;
                } else {
                    spawn.unk_0E = (((s32)distance / 2)) ? 2 : 1;
                }
                TaskBoss00_Sonic_CreateTask(boss, &spawn);
            }
            if (boss->unk_226 <= sonicAttackTime) {
                boss->unk_226++;
            } else {
                boss->unk_226 = 0;
                boss->unk_22A++;
                boss->unk_236++;
            }
            break;
        case 2:
            func_ov018_020f58fc(boss, 41, 45, 0);
            if (boss->unk_226 > sonicWaitTime) {
                if ((((boss->base.sprite.flags & 1) && (mainActor->position.x < boss->base.actor.position.x)) ||
                     (((boss->base.sprite.flags & 1) == 0) && (mainActor->position.x > boss->base.actor.position.x)) ||
                     (RNG_Next(4) == 0)) &&
                    (boss->unk_22A >= sonicRepeatCount))
                {
                    boss->unk_22A = 0;
                    func_ov018_020f5f4c(boss, func_ov018_020f755c);
                    return;
                }
                boss->unk_226 = 0;
                boss->unk_236--;
            } else {
                boss->unk_226++;
            }
            break;
    }
}

// Nonmatching
static void func_ov018_020fa50c(Boss00Lrg* boss) {
    Boss00AttackSpawn spawn2;
    Boss00AttackSpawn spawn;
    s32               stageWidth;
    s32               targetX;
    BattleActor*      mainActor = gBattle->player;

    switch (boss->unk_236) {
        case 0:
            if (boss->unk_226 == 0) {
                BtlSe_PlayAtMainX(SEIDX_SE_LBAT_VOC_ATTACK, boss->base.actor.position.x);
                if (mainActor->position.x < (gBattle->stages[0].width / 2)) {
                    BtlEnmAi_SetFacing(&boss->base, 1);
                } else {
                    BtlEnmAi_SetFacing(&boss->base, 0);
                }
                if (boss->base.sprite.flags & 1) {
                    stageWidth = 0x40000;
                } else {
                    stageWidth = gBattle->stages[0].width - I2F(64);
                }
                boss->unk_254 = stageWidth;
                data_ov018_020ff646 |= 0x20;
                boss->unk_258 = gBattle->stages[0].height / 2;
                boss->unk_25C = -0x20000;
                func_ov018_020f58e4(boss, 34, 35, 1);
            }
            func_02026590(&boss->base.actor.position.x, boss->unk_254, (u16)(30 - boss->unk_226));
            func_02026590(&boss->base.actor.position.y, boss->unk_258, (u16)(30 - boss->unk_226));
            func_02026590(&boss->base.actor.position.z, boss->unk_25C, (u16)(30 - boss->unk_226));
            func_ov018_020f58fc(boss, 34, 35, 1);
            if (boss->unk_226 <= 30) {
                boss->unk_226++;
            } else {
                boss->unk_226 = 0;
                boss->unk_236++;
            }
            break;
        case 1:
            if (boss->unk_226 == 0) {
                func_ov018_020f58e4(boss, 54, 63, 1);
                if (boss->base.sprite.flags & 1) {
                    targetX = boss->base.actor.position.x - I2F(8);
                } else {
                    targetX = boss->base.actor.position.x + I2F(8);
                }
                boss->unk_254 = targetX;
                boss->unk_25C = boss->base.actor.position.z - I2F(16);
                boss->unk_226++;
            }
            if (boss->unk_230 > 57) {
                func_02026590(&boss->base.actor.position.x, boss->unk_254, (u16)(16 - boss->unk_226));
                func_02026590(&boss->base.actor.position.z, boss->unk_25C, (u16)(16 - boss->unk_226));
                boss->unk_226++;
            }
            if (func_ov018_020f596c(boss, 57)) {
                data_ov018_020ff646 &= ~0x20;
                if (boss->base.sprite.flags & 1) {
                    spawn2.position.x = boss->base.actor.position.x + I2F(32);
                } else {
                    spawn2.position.x = boss->base.actor.position.x - I2F(32);
                }
                spawn2.position.y = boss->base.actor.position.y + I2F(8);
                spawn2.position.z = -I2F(48);
                spawn2.direction  = 150;
                spawn2.unk_0E     = 0;
                TaskBoss00_Cross_CreateTask(boss, &spawn2);
            }
            if (func_ov018_020f596c(boss, 60)) {
                if (boss->base.sprite.flags & 1) {
                    spawn.position.x = boss->base.actor.position.x + I2F(64);
                } else {
                    spawn.position.x = boss->base.actor.position.x - I2F(64);
                }
                spawn.position.y = boss->base.actor.position.y - I2F(20);
                spawn.position.z = -I2F(48);
                spawn.direction  = 120;
                spawn.unk_0E     = 0;
                TaskBoss00_Cross_CreateTask(boss, &spawn);
            }
            if (func_ov018_020f596c(boss, 63)) {
                boss->unk_226 = 0;
                boss->unk_236++;
                boss->unk_258 = boss->base.actor.position.y + I2F(32);
                boss->unk_25C = boss->base.actor.position.z - I2F(40);
            }
            func_ov018_020f58fc(boss, 54, 63, 1);
            break;
        case 2:
            func_ov018_020f599c(boss);
            func_02026590(&boss->base.actor.position.y, boss->unk_258, (u16)(280 - boss->unk_226));
            func_02026590(&boss->base.actor.position.z, boss->unk_25C, (u16)(280 - boss->unk_226));
            if (boss->unk_226 <= 320) {
                boss->unk_226++;
            } else {
                func_ov018_020f5f4c(boss, func_ov018_020f60a0);
            }
            break;
    }
}

static s32 Boss00Lrg_Init(TaskPool* pool, Task* task, void* args) {
    Boss00Lrg* boss = task->data;

    MI_CpuSet(boss, 0, sizeof(*boss));
    data_ov018_020ff648 = 0;
    BtlEnmMgr_InitActor(&boss->base, args);
    BattleSpriteDesc*  desc     = BtlEnmMgr_GetSpriteDesc(&boss->base);
    BattleEnemyParams* params   = BtlEnmMgr_GetParams(&boss->base);
    boss->base.actor.position.x = -I2F(256);
    boss->base.actor.position.y = -I2F(32);
    boss->base.actor.position.z = 0;
    boss->base.homeX            = boss->base.actor.position.x;
    boss->base.homeY            = boss->base.actor.position.y;
    boss->base.homeZ            = boss->base.actor.position.z;
    boss->unk_240               = 1;
    boss->unk_238               = 0;
    boss->unk_250               = 0;
    boss->unk_228               = 0;
    boss->unk_264               = 0;
    BtlEnmMgr_LoadSprite(0, &boss->base.sprite, &Boss00Lrg_Idens[0], desc->table, desc->entry, desc->paletteEntry,
                         desc->charTiles, 2, 2, ((s16*)(data_ov018_020fee5c))[desc->entry]);
    BtlEnmAi_FacePlayer(&boss->base);
    boss->base.actor.flags |= 0x10000000;
    BtlCollision_Add(&boss->base.collider, 1, params->collisionRadius, params->collisionHeight);
    BtlHit_LoadSparkForActor(0, &boss->base.subSprite, &boss->base.actor);
    BtlEnmAi_AddToMainList(&boss->base);
    func_ov018_020f56ec(boss);
    func_ov018_020f5f4c(boss, func_ov018_020f5fac);
    return 1;
}

static s32 Boss00Lrg_Update(TaskPool* pool, Task* task, void* args) {
    s32                maxHp;
    u16                flags18C;
    Boss00Lrg*         boss      = task->data;
    BattleActor*       mainActor = gBattle->player;
    BattleEnemyParams* params    = BtlEnmMgr_GetParams(&boss->base);

    if (BtlEnmMgr_IsPausedForSpecial(boss)) {
        return 1;
    }
    if (boss->unk_238 < 5) {
        if (data_ov018_020ff646 & 3) {
            if (boss->base.flags18C & 0x100) {
                boss->base.flags18C &= ~0x100;
            }
        } else {
            boss->base.flags18C |= 0x100;
        }
    }
    if (!(boss->base.flags18C & 0x1000)) {
        if (((data_ov018_020ff646 & 0x13) == 3) && (boss->unk_238 < 4)) {
            if (data_ov018_020ff642 < 12) {
                func_ov018_020f5f28(boss);
                func_ov018_020f5f4c(boss, func_ov018_020f60a0);
            } else {
                func_ov018_020f5f28(boss);
                func_ov018_020f5f4c(boss, func_ov018_020f8280);
            }
        } else if (((data_ov018_020ff646 & ~0xC) > 0) && (boss->unk_238 == 0)) {
            func_ov018_020f5f28(boss);
            func_ov018_020f5f4c(boss, func_ov018_020f802c);
        }
    }
    switch (data_ov018_020ff648) {
        case 0:
            if (boss->unk_264 > 20) {
                data_ov018_020ff648++;
            }
            break;
        case 1:
            if (boss->unk_264 > 60) {
                data_ov018_020ff648++;
                boss->unk_244 = 1;
            }
            break;
        case 2:
            if (boss->unk_264 > 100) {
                data_ov018_020ff648++;
                func_ov018_020f5f28(boss);
                func_ov018_020f5f4c(boss, func_ov018_020f86e0);
            }
            break;
    }
    switch (data_ov018_020ff646 & 3) {
        default:
            break;
        case 0:
            boss->base.actor.damageTakenPercent = 0;
            boss->unk_238                       = 0;
            break;
        case 1:
        case 2:
            boss->base.actor.damageTakenPercent = (params->damageTakenPercent) / 2;
            switch (data_ov018_020ff648) {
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
            boss->base.actor.damageTakenPercent = params->damageTakenPercent;
            if (data_ov018_020ff648 == 3) {
                boss->unk_238 = 5;
            } else {
                boss->unk_238 = 4;
            }
            break;
    }
    switch (BtlActor_PopPendingCommand(&boss->base.actor)) {
        case 1:
        case 2:
            if (boss->base.spriteIndex == 0) {
                maxHp = ((boss->base.actor.maxHp - boss->base.actor.currentHp) * 100) / boss->base.actor.maxHp;
            } else {
                maxHp = ((boss->base.actor.maxHp - boss->base.actor.currentHp) * 120) / boss->base.actor.maxHp;
            }
            boss->unk_264 = maxHp;
            if (boss->base.actor.flags & 0x4000) {
                boss->base.actor.flags = boss->base.actor.flags & ~0x4000;
            }
            if ((boss->unk_238 == data_ov018_020ff648 + 1) && (boss->unk_22E == 0)) {
                boss->unk_22E = RNG_Next(5);
            }
            if ((boss->unk_238 == 4) && (flags18C = boss->base.flags18C, (flags18C & 0x200))) {
                boss->base.flags18C = flags18C & ~0x200;
                func_ov018_020f5f98(boss, func_ov018_020f87c8);
            } else {
                BtlSe_PlayAtMainX(SEIDX_SE_LBAT_VOC_DAMAGE, boss->base.actor.position.x);
            }
            break;
        case 3:
            BtlCollision_SetDisabled(&boss->base.collider, 1);
            func_ov018_020f573c(boss);
            BtlEnmAi_DefeatAll();
            func_ov018_020f5f28(boss);
            func_ov018_020f5f4c(boss, func_ov018_020f8b48);
            break;
    }
    if (boss->unk_23C != NULL) {
        boss->unk_23C(boss);
    }
    BtlActor_UpdateEffects(0, &boss->base.actor);
    data_ov018_020ff650 = boss->base.actor.position.x - mainActor->position.x;
    data_ov018_020ff64c = boss->base.actor.position.y - mainActor->position.y;
    data_ov018_020ff654 = boss->base.actor.position.z - mainActor->position.z;
    if (boss->base.collider.hitLayers) {
        BtlCollision_ApplyPush(&boss->base.collider, &boss->base.actor.position.x, &boss->base.actor.position.y,
                               &boss->base.actor.position.z);
    }
    if (!(boss->base.actor.flags & 0x10000000)) {
        BtlEnmMgr_ClampToStageX(&boss->base.actor.position.x, I2F(64));
    }
    if (boss->unk_238) {
        BtlCollision_SetPosition(&boss->base.collider, boss->base.actor.position.x, boss->base.actor.position.y,
                                 boss->base.actor.position.z);
    }
    BtlSprite_Update(&boss->base.sprite);
    BtlSprite_Update(&boss->base.subSprite);
    return boss->unk_240;
}

static s32 Boss00Lrg_Render(TaskPool* pool, Task* task, void* args) {
    Boss00Lrg* boss = task->data;

    if (boss->base.actor.flags & 1) {
        boss->base.actor.flags = boss->base.actor.flags & ~1;
    }
    boss->base.sprite.sprite.unk_0A.raw &= ~1;
    if (!(boss->base.flags18C & 1)) {
        s32 screenX = BtlStage_ToScreenX(0, boss->base.actor.position.x);
        s32 screenY = BtlStage_ToScreenY(0, boss->base.actor.position.y, boss->base.actor.position.z);
        BtlSprite_SetPosition(&boss->base.sprite, screenX, screenY);
        BtlSprite_SetSortKey(&boss->base.sprite, 0x7FFFFFFF - (boss->base.actor.position.y + boss->unk_260));
        BtlSprite_Render(&boss->base.sprite);
        boss->base.actor.screenX = screenX;
        boss->base.actor.screenY = screenY;
        if (!(boss->base.actor.flags & 0x80000000)) {
            BtlSprite_SetPosition(&boss->base.sprite, BtlStage_ToScreenX(0, boss->base.actor.position.x),
                                  BtlStage_ToScreenY(0, boss->base.actor.position.y, 0));
            BtlHit_DrawSparkOnActor(&boss->base.subSprite, &boss->base.actor);
        }
    }
    return 1;
}

static s32 Boss00Lrg_Destroy(TaskPool* pool, Task* task, void* args) {
    Boss00Lrg* boss = task->data;

    func_ov018_020f5f28(boss);
    data_ov018_020ff644 = 0;
    data_ov018_020ff640 = 0;
    data_ov018_020ff642 = 0;
    void* head          = BtlList_GetHead(&gBattle->enemiesMain);
    while (head != NULL) {
        BtlEnmAi_RemoveFromMainList(head);
        head = BtlList_GetNext(head + 376);
    }
    void* head2 = BtlList_GetHead(&gBattle->enemiesSub);
    while (head2 != NULL) {
        BtlEnmAi_RemoveFromSubList(head2);
        head2 = BtlList_GetNext(head2 + 376);
    }
    BtlSprite_Release(&boss->base.sprite);
    BtlSprite_Release(&boss->base.subSprite);
    BtlCollision_Remove(&boss->base.collider);
    func_ov018_020f573c(boss);
    return 1;
}

static s32 Boss00Lrg_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = Boss00Lrg_Init,
        .update     = Boss00Lrg_Update,
        .render     = Boss00Lrg_Render,
        .cleanup    = Boss00Lrg_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}
