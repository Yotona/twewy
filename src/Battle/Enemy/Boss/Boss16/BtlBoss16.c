#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/Boss/Boss16.h"
#include "Battle/Enemy/BtlBoss.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "FixedPoint.h"
#include "SpriteMgr.h"

static const BattleSpriteAnim data_ov024_020f67a0[24];

static const BattleSpriteDesc data_ov024_020f6758 = {&Iden_BtlBoss16b, data_ov024_020f67a0, 0, 28, 100};

static const BattleSpriteDesc data_ov024_020f6778 = {&Iden_BtlBoss16, data_ov024_020f67a0, 0, 29, 100};

static const BattleSpriteDesc data_ov024_020f6768 = {&Iden_BtlBoss16, data_ov024_020f67a0, 0, 28, 100};

static const BattleSpriteAnim data_ov024_020f6788[3] = {
    {13, 15, 14, 0},
    {19, 21, 20, 0},
    {22, 24, 23, 0},
};

static const BattleSpriteAnim data_ov024_020f67a0[24] = {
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
    {16, 18, 17, 0},
    {16, 18, 17, 1},
    {16, 18, 17, 2},
    {16, 18, 17, 3},
    {16, 18, 17, 4},
    {10, 12, 11, 3},
    {10, 12, 11, 4},
    {10, 12, 11, 5},
    {25, 27, 26, 0},
};

const BattleSpriteDesc* data_ov024_020f6bd4[3] = {
    &data_ov024_020f6768,
    &data_ov024_020f6778,
    &data_ov024_020f6758,
};

static void func_ov024_020f35f8(BattleNoiseActor* actor, BattleSpriteDesc* setup, s16 entry) {
    setup->iden         = BtlEnmMgr_GetSpriteDesc(&actor->base)->iden;
    setup->table        = data_ov024_020f6788;
    setup->entry        = entry;
    setup->paletteEntry = 30;
    setup->charTiles    = 0;
}

s32 func_ov024_020f3634(BattleNoiseActor* actor, u16 attackId, s32 speed, u16 count, u16 interval) {
    BattleEnemyShotSource shot;
    BattleActor*          target = BtlEnmMgr_GetActorTarget(actor);

    switch (actor->state) {
        case 0:
            if (actor->timer == 0) {
                BtlSprite_SetAnimFromTable(&actor->base.sprite, 12, 1);
                BtlEnmAi_FaceTarget(&actor->base);
            }
            if (SpriteMgr_IsAnimationFinished(&actor->base.sprite.sprite)) {
                if (((actor->base.actor.isFlipped == 0) && ((actor->base.actor.position.x - I2F(24)) > target->position.x)) ||
                    (actor->base.actor.isFlipped && ((actor->base.actor.position.x + I2F(24)) < target->position.x)))
                {
                    func_ov024_020f35f8(actor, &actor->shotLoadParams, 0);
                    func_ov003_020cc834(&shot, actor, &actor->shotLoadParams, attackId);
                    shot.core.flags |= 0x8000;
                    shot.core.flags |= 0x4000;
                    if (actor->base.actor.isFlipped == 0) {
                        shot.core.position.x -= I2F(24);
                    } else {
                        shot.core.position.x += I2F(24);
                    }
                    shot.core.position.z -= I2F(40);
                    if (actor->base.spriteIndex == 1) {
                        shot.sound = 690;
                    } else {
                        shot.sound = 686;
                    }
                    actor->unk_1E8 = func_ov003_020cf81c(&shot, speed, count, interval, 0, 1, 0x8000, 1);
                    actor->timer   = 0;
                    actor->state++;
                } else {
                    actor->timer = 0;
                    actor->state += 2;
                }
            } else {
                actor->timer++;
            }
            break;
        default:
            break;
        case 1:
            if (actor->timer == 0) {
                BtlSprite_SetAnimFromTable(&actor->base.sprite, 13, 0);
                actor->timerLimit = (count - 1) * interval;
                if (actor->base.spriteIndex < 2) {
                    BtlEnmAi_PlaySe(&actor->base, SEIDX_YASHIRO_BTL_FB01);
                } else {
                    BtlEnmAi_PlaySe(&actor->base, SEIDX_YASHIRO_B_BTL_ATCS02);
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
        case 2:
            if (actor->timer == 0) {
                BtlSprite_SetAnimFromTable(&actor->base.sprite, 14, 1);
                BtlEnmAi_ReleaseAttackSlot(actor);
            }
            if (SpriteMgr_IsAnimationFinished(&actor->base.sprite.sprite)) {
                return 0;
            }
            actor->timer++;

            break;
    }
    return 1;
}

s32 func_ov024_020f38e4(BattleNoiseActor* actor, s32* shotIds, u16 attackId) {
    BattleEnemyShotSource shot;

    BtlEnmMgr_GetActorTarget(actor);
    switch (actor->state) {
        case 0:
            if (actor->timer == 0) {
                BtlSprite_SetAnimFromTable(&actor->base.sprite, 20, 1);
                BtlEnmAi_FaceTarget(&actor->base);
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
                BtlSprite_SetAnimFromTable(&actor->base.sprite, 21, 1);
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
                BtlSprite_SetAnimFromTable(&actor->base.sprite, 22, 1);
                func_ov024_020f35f8(actor, &actor->shotLoadParams, 2);
                func_ov003_020cc834(&shot, actor, &actor->shotLoadParams, attackId);
                shot.core.flags &= ~1;
                shot.core.timer = 146;
                shot.core.flags |= 0x8040;
                if (actor->base.actor.isFlipped == 0) {
                    shot.core.position.x -= I2F(24);
                } else {
                    shot.core.position.x += I2F(24);
                }
                shot.core.position.z -= I2F(40);
                for (s32 i = 0, angle = 0; i < 5; i++) {
                    shotIds[i] = func_ov003_020cd134(&shot, angle, 0x5000, 436, 0x800);
                    angle += 0x3333;
                }
                if (actor->base.spriteIndex == 1) {
                    BtlEnmAi_PlaySe(&actor->base, SEIDX_SE_B002_KAGE_BLOSSOM);
                } else {
                    BtlEnmAi_PlaySe(&actor->base, SEIDX_SE_B002_BLOSSOM);
                }
                if (actor->base.spriteIndex < 2) {
                    BtlEnmAi_PlaySe(&actor->base, SEIDX_YASHIRO_BTL_ATCM03);
                } else {
                    BtlEnmAi_PlaySe(&actor->base, SEIDX_YASHIRO_B_BTL_ATCS03);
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

s32 func_ov024_020f3b3c(BattleNoiseActor* actor, u16 attackId, s32 initialSpeed, s32 targetSpeed, u16 turnFrames,
                        s16 lifetime) {
    BattleEnemyShotSource shot;

    u16 angle;

    BtlEnmMgr_GetActorTarget(actor);
    switch (actor->state) {
        default:
            break;
        case 0:
            if (actor->timer == 0) {
                BtlSprite_SetAnimFromTable(&actor->base.sprite, 15, 1);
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
                BtlSprite_SetAnimFromTable(&actor->base.sprite, 16, 0);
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
                BtlSprite_SetAnimFromTable(&actor->base.sprite, 17, 1);
                BtlEnmAi_FaceTarget(&actor->base);
                if (actor->base.spriteIndex < 2) {
                    if (RNG_Next(2)) {
                        BtlEnmAi_PlaySe(&actor->base, SEIDX_YASHIRO_BTL_FB05);
                    } else {
                        BtlEnmAi_PlaySe(&actor->base, SEIDX_YASHIRO_BTL_ATCM04);
                    }
                } else {
                    BtlEnmAi_PlaySe(&actor->base, SEIDX_YASHIRO_B_BTL_ATCS04);
                }
            }
            if (actor->timer == 6) {
                func_ov024_020f35f8(actor, &actor->shotLoadParams, 1);
                func_ov003_020cc834(&shot, actor, &actor->shotLoadParams, attackId);
                shot.core.flags |= 0x4000;
                if (actor->base.actor.isFlipped == 0) {
                    angle = 0x8000;
                    shot.core.position.x -= I2F(40);
                } else {
                    angle = 0;
                    shot.core.position.x += I2F(40);
                }
                shot.core.position.z -= I2F(24);
                if (actor->base.spriteIndex == 1) {
                    shot.sound = 691;
                } else {
                    shot.sound = 687;
                }
                actor->unk_1E8 = func_ov003_020cf34c(&shot, angle, initialSpeed, targetSpeed, turnFrames, lifetime);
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
                BtlSprite_SetAnimFromTable(&actor->base.sprite, 18, 0);
            }
            actor->base.actor.position.z += I2F(10);
            if (actor->base.actor.position.z >= 0) {
                actor->timer = 0;
                actor->state++;
            } else {
                actor->timer++;
            }

            break;
        case 4:
            if (actor->timer == 0) {
                BtlSprite_SetAnimFromTable(&actor->base.sprite, 19, 1);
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

s16 func_ov024_020f3e68(BattleNoiseActor* actor) {
    return ((actor->base.actor.currentHp * 1800) / actor->base.actor.maxHp) + 3600;
}
