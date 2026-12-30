#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/Boss/Boss15.h"
#include "Battle/Enemy/BtlBoss.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include "Engine/Math/Random.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "FixedPoint.h"
#include "SpriteMgr.h"
#include <nitro/fx.h>

static const s16 data_ov024_020f6570[2] = {
    2,
    21,
};

static const s16 data_ov024_020f6574[3] = {
    10,
    10,
    1,
};

static const s16 data_ov024_020f657a[4] = {11, 8, 4, 0};

static const BattleSpriteAnim data_ov024_020f65f4[31];

static const BattleSpriteDesc data_ov024_020f65bc = {(const BinIdentifier*)&Iden_BtlBoss15b, data_ov024_020f65f4, 0, 34, 100};

static const BattleSpriteDesc data_ov024_020f65ac;
static const BattleSpriteDesc data_ov024_020f659c;

const BattleSpriteDesc* data_ov024_020f6ba0[3] = {
    &data_ov024_020f659c,
    &data_ov024_020f65ac,
    &data_ov024_020f65bc,
};

static const BattleSpriteDesc data_ov024_020f659c = {&Iden_BtlBoss15, data_ov024_020f65f4, 0, 34, 100};

static const BattleSpriteDesc data_ov024_020f65ac = {&Iden_BtlBoss15, data_ov024_020f65f4, 0, 35, 100};

static const BattleSpriteAnim data_ov024_020f65f4[31] = {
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

s32 func_ov024_020f1080(BattleEnemyActor* enemy) {
    BattleEnemyActor* partner = enemy->partner;
    s32               id      = enemy->group;

    return (id == 55 && partner->group == 58) || (id == 56 && partner->group == 57) || (id == 57 && partner->group == 56) ||
           (id == 58 && partner->group == 55);
}

s32 func_ov024_020f10d8(BattleNoiseActor* actor) {
    if (actor->base.spriteIndex == 2) {
        return 1;
    }
    return 0;
}

static void func_ov024_020f10ec(s32 scalar, Vec* src, Vec* dest) {
    Vec origin;

    origin.x = 0;
    origin.y = 0;
    origin.z = 0;
    Vec_MultAdd(scalar, src, &origin, dest);
}

static const BattleSpriteAnim data_ov024_020f65cc[5];

// Nonmatching
static void func_ov024_020f1118(BattleNoiseActor* actor, BattleSpriteDesc* setup, s16 entry) {
    BattleSpriteDesc* desc = setup;

    desc->iden         = BtlEnmMgr_GetSpriteDesc(&actor->base)->iden;
    desc->table        = data_ov024_020f65cc;
    desc->entry        = entry;
    desc->paletteEntry = (u32)(entry - 2) <= 1 ? 37 : 36;
    desc->charTiles    = entry == 2 ? 16 : 0;
}

s32 func_ov024_020f1168(BattleNoiseActor* actor, u16 attackId, s32 speed, u16 count, u16 interval) {
    // Retail defines these but does not use them.
    const u16 unusedAngles0[2][3] = {
        {0x4000, 0x2AAA, 0x1555},
        {0xC000, 0xD556, 0xEAAB},
    };
    const u16 unusedAngles1[2][3] = {
        {0x4000, 0x5556, 0x6AAB},
        {0xC000, 0xAAAA, 0x9555},
    };

    BattleEnemyShotSource shot;

    BattleActor* target = BtlEnmMgr_GetActorTarget(actor);
    switch (actor->state) {
        default:
            break;
        case 0:
            if (actor->timer == 0) {
                BtlSprite_SetAnimFromTable(&actor->base.sprite, 16, 1);
                BtlEnmAi_FaceTarget(&actor->base);
            }
            if (SpriteMgr_IsAnimationFinished(&actor->base.sprite.sprite)) {
                actor->timer = 0;
                actor->state++;
            } else {
                actor->timer++;
            }

            break;
        case 1:
            if (actor->timer == 0) {
                BtlSprite_SetAnimFromTable(&actor->base.sprite, 17, 1);
            }
            if (actor->base.sprite.sprite.frameTimer == 1) {
                if (actor->base.actor.isFlipped == 0) {
                    actor->base.actor.position.x -=
                        FX32_CONVERT(data_ov024_020f657a[actor->base.sprite.sprite.currentFrame - 8]);
                } else {
                    actor->base.actor.position.x +=
                        FX32_CONVERT(data_ov024_020f657a[actor->base.sprite.sprite.currentFrame - 8]);
                }
            }
            if (actor->timer == 10) {
                if (((actor->base.actor.isFlipped == 0) && ((actor->base.actor.position.x - I2F(40)) > target->position.x)) ||
                    (actor->base.actor.isFlipped && ((actor->base.actor.position.x + I2F(40)) < target->position.x)))
                {
                    func_ov024_020f1118(actor, &actor->shotLoadParams, 1);
                    func_ov003_020cc834(&shot, actor, &actor->shotLoadParams, attackId);
                    shot.core.flags |= 0x8000;
                    if (actor->base.actor.isFlipped == 0) {
                        shot.core.position.x -= I2F(40);
                    } else {
                        shot.core.position.x += I2F(40);
                    }
                    shot.core.position.z -= I2F(32);
                    if (actor->base.spriteIndex == 1) {
                        shot.sound = 678;
                    } else {
                        shot.sound = 675;
                    }
                    actor->unk_1E8 = func_ov003_020cf81c(&shot, speed, count, interval, 1, 1, 0x8000, 1);
                } else {
                    actor->timer = 0;
                    actor->state += 2;
                    return 1;
                }
            }
            if (SpriteMgr_IsAnimationFinished(&actor->base.sprite.sprite)) {
                actor->timer = 0;
                actor->state++;
            } else {
                actor->timer++;
            }

            break;
        case 2:
            if (actor->timer == 0) {
                BtlSprite_SetAnimFromTable(&actor->base.sprite, 18, 1);
                actor->timerLimit = (count * interval) - 10;
                if (actor->base.spriteIndex < 2) {
                    BtlEnmAi_PlaySe(&actor->base, SEIDX_KARIYA_BTL_FB01);
                } else {
                    BtlEnmAi_PlaySe(&actor->base, SEIDX_KARIYA_B_BTL_ATCS01);
                }
            }
            if ((actor->timer > actor->timerLimit) ||
                (EasyTask_ValidateTaskId(BtlEnmMgr_GetActorPool(&actor->base), &actor->unk_1E8) == 0))
            {
                actor->timer = 0;
                actor->state++;
            } else {
                actor->timer++;
            }

            break;
        case 3:
            if (actor->timer == 0) {
                BtlSprite_SetAnimFromTable(&actor->base.sprite, 19, 1);
                BtlEnmAi_ReleaseAttackSlot(actor);
            }
            if (actor->base.sprite.sprite.frameTimer == 1) {
                if (actor->base.actor.isFlipped == 0) {
                    actor->base.actor.position.x +=
                        FX32_CONVERT(data_ov024_020f6570[actor->base.sprite.sprite.currentFrame - 16]);
                } else {
                    actor->base.actor.position.x -=
                        FX32_CONVERT(data_ov024_020f6570[actor->base.sprite.sprite.currentFrame - 16]);
                }
            }
            if (SpriteMgr_IsAnimationFinished(&actor->base.sprite.sprite)) {
                return 0;
            }
            actor->timer++;

            break;
    }
    return 1;
}

s32 func_ov024_020f15ec(BattleNoiseActor* actor, u16 attackId, u16 angleStep, s16 lifetime, s16 timerLimit) {
    BattleEnemyShotSource shot;

    switch (actor->state) {
        case 0:
            if (actor->timer == 0) {
                BtlSprite_SetAnimFromTable(&actor->base.sprite, 28, 1);
                BtlEnmAi_FaceTarget(&actor->base);
                if (actor->base.spriteIndex < 2) {
                    BtlEnmAi_PlaySe(&actor->base, SEIDX_KARIYA_BTL_FB05);
                } else {
                    BtlEnmAi_PlaySe(&actor->base, SEIDX_KARIYA_B_BTL_ATCS02);
                }
            }
            if (SpriteMgr_IsAnimationFinished(&actor->base.sprite.sprite)) {
                actor->timer = 0;
                actor->state++;
            } else {
                actor->timer++;
            }
            break;
        default:
            break;
        case 1:
            if (actor->timer == 0) {
                BtlSprite_SetAnimFromTable(&actor->base.sprite, 29, 0);
                actor->timerLimit = timerLimit;
                func_ov024_020f1118(actor, &actor->shotLoadParams, 4);
                func_ov003_020cc834(&shot, actor, &actor->shotLoadParams, attackId);
                shot.core.position.z -= FX32_CONVERT(actor->base.actor.height / 2);
                shot.sound     = 677;
                actor->unk_1E8 = func_ov003_020cfedc(&shot, angleStep, lifetime, 40, 40, 8);
                BtlEnmAi_PlaySe(&actor->base, SEIDX_SE_B001_OPTION01);
            }
            if (actor->timer <= actor->timerLimit) {
                actor->timer++;
            } else {
                actor->timer = 0;
                actor->state++;
            }

            break;
        case 2:
            if (actor->timer == 0) {
                BtlSprite_SetAnimFromTable(&actor->base.sprite, 30, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&actor->base.sprite.sprite)) {
                return 0;
            }
            actor->timer++;

            break;
    }
    return 1;
}

static const BattleSpriteAnim data_ov024_020f65cc[5] = {
    {13, 15, 14, 0},
    {19, 21, 20, 0},
    {25, 27, 26, 0},
    {25, 27, 26, 1},
    {31, 33, 32, 0},
};

s32 func_ov024_020f17f8(BattleNoiseActor* actor, s32* taskIds, u16 attackId, s32 speed, s32 spread, s32 accel) {
    BattleEnemyShotSource shot;
    BattleActor*          target = BtlEnmMgr_GetActorTarget(actor);

    switch (actor->state) {
        default:
            break;
        case 0:
            if (actor->timer == 0) {
                BtlSprite_SetAnimFromTable(&actor->base.sprite, 12, 1);
                BtlEnmAi_FaceTarget(&actor->base);
                if (actor->base.actor.isFlipped == 0) {
                    actor->base.actor.position.x -= I2F(6);
                } else {
                    actor->base.actor.position.x += I2F(6);
                }
            }
            if (SpriteMgr_IsAnimationFinished(&actor->base.sprite.sprite)) {
                actor->timer = 0;
                actor->state++;
            } else {
                actor->timer++;
            }

            break;
        case 1:
            if (actor->timer == 0) {
                BtlSprite_SetAnimFromTable(&actor->base.sprite, 13, 0);
                actor->timerLimit = 60;
            }
            if (actor->timer < actor->timerLimit) {
                actor->timer++;
            } else {
                actor->timer = 0;
                actor->state++;
            }

            break;
        case 2:
            if (actor->timer == 0) {
                BtlSprite_SetAnimFromTable(&actor->base.sprite, 14, 1);
                func_ov024_020f1118(actor, &actor->shotLoadParams, 0);
                func_ov003_020cc834(&shot, actor, &actor->shotLoadParams, attackId);
                shot.core.flags &= ~1;
                shot.core.timer = 120;
                shot.core.flags |= 0x44;
                if (actor->base.actor.isFlipped == 0) {
                    shot.core.position.x -= I2F(6);
                } else {
                    shot.core.position.x += I2F(6);
                }
                shot.core.position.z -= I2F(24);
                shot.sound = 674;
                func_ov003_020ce448(&shot, taskIds, I2F(60), 0x400, speed, spread, accel, target->position.x,
                                    target->position.y, target->position.z);
                if (actor->base.spriteIndex < 2) {
                    if (RNG_Next(2)) {
                        BtlEnmAi_PlaySe(&actor->base, SEIDX_KARIYA_BTL_FB02);
                    } else {
                        BtlEnmAi_PlaySe(&actor->base, SEIDX_KARIYA_BTL_ATCM04);
                    }
                } else {
                    BtlEnmAi_PlaySe(&actor->base, SEIDX_KARIYA_B_BTL_ATCS03);
                }
            }
            if (actor->base.sprite.sprite.frameTimer == 1) {
                if (actor->base.actor.isFlipped == 0) {
                    actor->base.actor.position.x -=
                        FX32_CONVERT(data_ov024_020f6574[actor->base.sprite.sprite.currentFrame - 8]);
                } else {
                    actor->base.actor.position.x +=
                        FX32_CONVERT(data_ov024_020f6574[actor->base.sprite.sprite.currentFrame - 8]);
                }
            }
            if (SpriteMgr_IsAnimationFinished(&actor->base.sprite.sprite)) {
                actor->timer = 0;
                actor->state++;
            } else {
                actor->timer++;
            }

            break;
        case 3:
            if (actor->timer == 0) {
                BtlSprite_SetAnimFromTable(&actor->base.sprite, 15, 1);
                if (actor->base.actor.isFlipped == 0) {
                    actor->base.actor.position.x += I2F(11);
                } else {
                    actor->base.actor.position.x -= I2F(11);
                }
            }
            if (SpriteMgr_IsAnimationFinished(&actor->base.sprite.sprite)) {
                if (actor->base.actor.isFlipped == 0) {
                    actor->base.actor.position.x += I2F(16);
                } else {
                    actor->base.actor.position.x -= I2F(16);
                }
                return 0;
            }
            actor->timer++;

            break;
    }
    return 1;
}

// Nonmatching
s32 func_ov024_020f1bac(BattleNoiseActor* actor, BattleSpriteDesc* desc, u16 attackId, u16 attackId2, s32 speed) {
    Vec                   direction;
    BattleEnemyShotSource shot1;
    BattleEnemyShotSource shot0;
    BattleActor*          actorTarget = BtlEnmMgr_GetActorTarget(actor);

    switch (actor->state) {
        default:
            break;
        case 0:
            if (actor->timer == 0) {
                BtlSprite_SetAnimFromTable(&actor->base.sprite, 20, 1);
                BtlEnmAi_FaceTarget(&actor->base);
                if (actor->base.spriteIndex < 2) {
                    BtlEnmAi_PlaySe(&actor->base, SEIDX_KARIYA_BTL_FB04);
                } else {
                    BtlEnmAi_PlaySe(&actor->base, SEIDX_KARIYA_B_BTL_ATCS04);
                }
            }
            if (SpriteMgr_IsAnimationFinished(&actor->base.sprite.sprite)) {
                actor->timer = 0;
                actor->state++;
            } else {
                actor->timer++;
            }

            break;
        case 1:
            if (actor->timer == 0) {
                BtlSprite_SetAnimFromTable(&actor->base.sprite, 21, 0);
                actor->base.actor.zGravity = 0;
            }
            actor->base.actor.position.z -= I2F(10);
            if (actor->base.actor.position.z <= -I2F(80)) {
                actor->timer = 0;
                actor->state++;
            } else {
                actor->timer++;
            }

            break;
        case 2:
            if (actor->timer == 0) {
                BtlSprite_SetAnimFromTable(&actor->base.sprite, 22, 1);
                BtlEnmAi_PlaySe(&actor->base, SEIDX_SE_B001_CHARGE01);
            }
            if (SpriteMgr_IsAnimationFinished(&actor->base.sprite.sprite)) {
                actor->timer = 0;
                actor->state++;
            } else {
                actor->timer++;
            }

            break;
        case 3:
            if (actor->timer == 0) {
                BtlSprite_SetAnimFromTable(&actor->base.sprite, 23, 0);
                actor->timerLimit = 60;
            }
            if (actor->timer <= actor->timerLimit) {
                actor->timer++;
            } else {
                actor->timer = 0;
                actor->state++;
            }

            break;
        case 4:
            if (actor->timer == 0) {
                BtlSprite_SetAnimFromTable(&actor->base.sprite, 24, 1);
                BtlEnmAi_FaceTarget(&actor->base);
            }
            if (actor->timer == 8) {
                func_ov024_020f1118(actor, &actor->shotLoadParams, 2);
                func_ov024_020f1118(actor, desc, 3);
                func_ov003_020cc834(&shot1, actor, &actor->shotLoadParams, attackId);
                func_ov003_020cc834(&shot0, actor, desc, attackId2);
                if (actor->base.actor.isFlipped == 0) {
                    shot1.core.position.x -= I2F(36);
                } else {
                    shot1.core.position.x += I2F(36);
                }
                shot1.core.position.z -= I2F(16);
                shot1.animation = actor->shotLoadParams.entry;
                shot1.sound     = 672;
                shot0.animation = desc->entry;
                shot0.sound     = 673;
                direction.x     = actorTarget->position.x - shot1.core.position.x;
                direction.y     = actorTarget->position.y - shot1.core.position.y;
                direction.z     = -shot1.core.position.z;
                Vec_Normalize(&direction, &direction);
                func_ov024_020f10ec(speed, &direction, &direction);
                actor->unk_1E8 = func_ov003_020cda50(&shot1, &shot0, direction.x, direction.y, direction.z);
            }
            if (SpriteMgr_IsAnimationFinished(&actor->base.sprite.sprite)) {
                actor->timer = 0;
                actor->state++;
            } else {
                actor->timer++;
            }

            break;
        case 5:
            if (actor->timer == 0) {
                BtlSprite_SetAnimFromTable(&actor->base.sprite, 25, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&actor->base.sprite.sprite)) {
                actor->timer = 0;
                actor->state++;
            } else {
                actor->timer++;
            }

            break;
        case 6:
            if (actor->timer == 0) {
                BtlSprite_SetAnimFromTable(&actor->base.sprite, 26, 0);
            }
            actor->base.actor.position.z += I2F(10);
            if (actor->base.actor.position.z >= 0) {
                actor->timer = 0;
                actor->state++;
            } else {
                actor->timer++;
            }

            break;
        case 7:
            if (actor->timer == 0) {
                BtlSprite_SetAnimFromTable(&actor->base.sprite, 27, 1);
                if (BtlEnmMgr_IsSubScreen(&actor->base.sprite)) {
                    actor->base.actor.zGravity = 0;
                } else {
                    actor->base.actor.zGravity = 0x400;
                }
            }
            if (SpriteMgr_IsAnimationFinished(&actor->base.sprite.sprite)) {
                return 0;
            }
            actor->timer++;

            break;
    }
    return 1;
}
