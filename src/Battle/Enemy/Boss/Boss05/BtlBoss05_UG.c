#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlCollision.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss05.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmAnim.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include "Engine/File/DatMgr.h"
#include "Engine/Math/Random.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "FixedPoint.h"
#include "SpriteMgr.h"
#include <nitro/fx.h>
#include <nitro/math.h>
#include <nitro/mi/cpumem.h>

struct BtlBoss05_UG;

typedef void (*BtlBoss05UGCallback)(struct BtlBoss05_UG*);

typedef struct BtlBoss05_UG {
    /* 0x000 */ BattleEnemyActor base;
    /* 0x1C0 */ BattleShake      scriptedMotion;
    /* 0x1D0 */ struct {
        s32            engine, x, y, z, scaleX, scaleY;
        u16            flags, unk_1A;
        s32            unk_1C, offsetX, offsetY;
        BattleListNode node;
    } subMotion;
    /* 0x204 */ BattleSprite        sprite_204;
    /* 0x264 */ s16                 unk_264;
    /* 0x266 */ s16                 unk_266;
    /* 0x268 */ s32                 unk_268;
    /* 0x26C */ s32                 unk_26C;
    /* 0x270 */ s32                 unk_270;
    /* 0x274 */ s32                 unk_274;
    /* 0x278 */ s32                 unk_278;
    /* 0x27C */ s32                 unk_27C;
    /* 0x280 */ s32                 unk_280;
    /* 0x284 */ BtlBoss05UGCallback unk_284;
    /* 0x288 */ BtlBoss05UGCallback unk_288;
    /* 0x28C */ Data*               unk_28C;
    /* 0x290 */ void*               unk_290;
    /* 0x294 */ s32                 unk_294;
    /* 0x298 */ s32                 unk_298;
    /* 0x29C */ s32                 unk_29C;
} BtlBoss05_UG; // Size: 0x2A0

static void func_ov020_020f2618(BtlBoss05_UG* ug);
static void func_ov020_020f27b4(BtlBoss05_UG* ug);
static void func_ov020_020f3584(BtlBoss05_UG* ug);
static void func_ov020_020f3634(BtlBoss05_UG* ug);
static void func_ov020_020f3d5c(BtlBoss05_UG* ug);
static void func_ov020_020f3ea0(BtlBoss05_UG* ug);

static BtlVec2 data_ov020_020f7254[5] = {
    {       0,  0x80000},
    { 0x2D000,  0xBA000},
    {0x153000,  0xBA000},
    { 0x2D000, 0x178000},
    {0x153000, 0x178000},
};

static void func_ov020_020f3f24(BtlBoss05_UG* ug);
static void func_ov020_020f3fb4(BtlBoss05_UG* ug);
static s32  BtlBoss05_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static u16 gBoss05AdvancingCount = 0; // parts away from their home position, at most 2

const TaskHandle Tsk_BtlBoss05_UG = {"Tsk_BtlBoss05_UG", BtlBoss05_UG_RunTask, sizeof(BtlBoss05_UG)};

static const s32 data_ov020_020f6fac[5] = {
    -0x64000, 0x64000, 0x64000, 0x64000, 0x64000,
};

static BtlVec2 data_ov020_020f71a4[4] = {
    {-0x58000, 0},
    {       0, 0},
    {       0, 0},
    { 0x58000, 0},
};

static BattleShakeStep data_ov020_020f71e8[3] = {
    { 8, 0, 16384, -24576},
    { 8, 0,  2048, -35840},
    {-1, 0,     0,      0},
};

static BattleShakeStep data_ov020_020f7230[3] = {
    { 8, 0,  41472, 20480},
    {11, 0, -14520, -5958},
    {-1, 0,      0,     0},
};

static BattleShakeStep data_ov020_020f720c[3] = {
    { 8, 0, -16384, -24576},
    { 8, 0,  -2048, -35840},
    {-1, 0,      0,      0},
};

static BtlVec2 data_ov020_020f727c[5] = {
    {       0,  0x80000},
    {-0x73000,  0x1A000},
    {0x1F3000,  0x1A000},
    {-0x73000, 0x218000},
    {0x1F3000, 0x218000},
};

static BattleShakeStep data_ov020_020f72cc[4] = {
    { 8, 0,  -2048, 35840},
    { 8, 0, -13824, 25600},
    { 8, 0,   2048,  1024},
    {-1, 0,      0,     0},
};

static BtlVec2 data_ov020_020f72a4[5] = {
    {      0,       0},
    {-184320, -237568},
    { 184320, -237568},
    {-184320,   32768},
    { 184320,   32768},
};

static BattleShakeStep data_ov020_020f72fc[4] = {
    { 8, 0,  2048, 35840},
    { 8, 0, 13824, 25600},
    { 8, 0, -2048,  1024},
    {-1, 0,     0,     0},
};

static BattleShakeStep data_ov020_020f732c[4] = {
    {10, 0, -4506, -6144},
    {10, 0, -6963, -5325},
    {12, 0, -4792,  1368},
    {-1, 0,     0,     0},
};

static BattleShakeStep data_ov020_020f735c[4] = {
    {10, 0, 4506, -6144},
    {10, 0, 6963, -5325},
    {12, 0, 4792,  1368},
    {-1, 0,    0,     0},
};

static BattleShakeStep data_ov020_020f738c[6] = {
    { 8, 0, 8192, 32768},
    { 8, 0,    0, 22528},
    { 8, 0, 5120, 10240},
    {12, 0,    0,     0},
    { 2, 0,    0,     0},
    {-1, 0,    0,     0},
};

static BattleShakeStep data_ov020_020f71c4[3] = {
    { 8, 0, -41472, 20480},
    {11, 0,  14520, -5958},
    {-1, 0,      0,     0},
};

static BattleShakeStep data_ov020_020f73d4[6] = {
    { 8, 0, -8192, 32768},
    { 8, 0,     0, 22528},
    { 8, 0, -5120, 10240},
    {12, 0,     0,     0},
    { 2, 0,     0,     0},
    {-1, 0,     0,     0},
};

static BattleShakeStep data_ov020_020f741c[6] = {
    { 2, 0,     0,      0},
    { 6, 0,     0,      0},
    { 8, 0, -5120, -10240},
    { 8, 0,     0, -22528},
    { 8, 0, -8192, -32768},
    {-1, 0,     0,      0},
};

static BattleShakeStep data_ov020_020f7464[6] = {
    { 2, 0,    0,      0},
    { 6, 0,    0,      0},
    { 8, 0, 5120, -10240},
    { 8, 0,    0, -22528},
    { 8, 0, 8192, -32768},
    {-1, 0,    0,      0},
};

static BattleShakeStep data_ov020_020f74ac[11] = {
    { 1, 0,   16384,   77824},
    {10, 0,       0,       0},
    { 1, 0,  -98304,   61440},
    {12, 0,       0,       0},
    { 1, 0,   73728,  237568},
    {18, 0,       0,       0},
    { 1, 0,  159744,  -90112},
    { 8, 0,       0,       0},
    { 1, 0, -135168, -163840},
    { 9, 0,       0,       0},
    {-1, 0,       0,       0},
};

static BattleShakeStep data_ov020_020f7530[11] = {
    { 1, 0,  -16384,   77824},
    {10, 0,       0,       0},
    { 1, 0,   98304,   61440},
    {12, 0,       0,       0},
    { 1, 0,  -73728,  237568},
    {18, 0,       0,       0},
    { 1, 0, -159744,  -90112},
    { 8, 0,       0,       0},
    { 1, 0,  135168, -163840},
    { 9, 0,       0,       0},
    {-1, 0,       0,       0},
};

static u16 gBoss05SfxTimer0 = 0;

static u16 gBoss05SfxTimer1 = 0;

BOOL gBoss05PendingScreen = 0;

static u16 gBoss05SfxTimer2 = 0;

static u16 gBoss05PositionIndex = 0; // into data_ov020_020f71a4

static void func_ov020_020f1fb4(BtlBoss05_UG* ug, void (*callback)(BtlBoss05_UG*)) {
    BtlEnmAi_ResetState(&ug->base);
    ug->unk_284 = callback;
    ug->unk_280 = 0;
    ug->unk_278 = 0;
}

static void func_ov020_020f1fd8(BtlBoss05_UG* ug, s32 index) {
    BtlBoss05UGCallback states[3] = {func_ov020_020f3584, func_ov020_020f3634, func_ov020_020f3d5c};

    func_ov020_020f1fb4(ug, states[index]);
}

static void func_ov020_020f2010(BtlBoss05_UG* ug, u16 animIndex, s32 playOnce) {
    BattleSpriteDesc* desc = BtlEnmMgr_GetSpriteDesc(&ug->base);

    BtlSprite_Release(&ug->base.sprite);
    BtlEnmMgr_LoadSprite(0, &ug->base.sprite, desc->iden, desc->table, animIndex, 0, (desc->charTiles), 0, 2,
                         data_ov020_020f6f2c[animIndex]);
    Sprite_ChangePalette(&ug->base.sprite.sprite, 0, ug->unk_290, 5, 1);
    ug->base.sprite.basePaletteSource = ug->base.sprite.sprite.unk3C;
    ug->base.sprite.basePalette       = ug->base.sprite.sprite.paletteData;
    if (playOnce & 1) {
        ug->base.sprite.sprite.animationMode = 2;
    } else {
        ug->base.sprite.sprite.animationMode = 1;
    }
}

static void func_ov020_020f20c4(BtlBoss05_UG* ug) {
    if (ug->base.spriteIndex == 0) {
        if (data_ov020_020f7644 == 0) {
            ug->base.actor.flags |= 0x10;
        } else {
            ug->base.actor.flags &= ~0x10;
        }
    }
}

static s32 func_ov020_020f20f8(s32* targetX, s32* targetY, s32* posX, s32* posY) {
    s32 distanceX = *targetX - *posX;
    s32 distanceY = *targetY - *posY;
    u16 angle     = FX_Atan2Idx(distanceY, distanceX);

    distanceX = ABS(distanceX);
    if (distanceX < 0x1000) {
        distanceY = ABS(distanceY);
        if (distanceY < 0x1000) {
            return 1;
        }
    }
    *posX += FX_Mul(FX_CosIdx(angle), FX32_ONE);
    *posY += FX_Mul(FX_SinIdx(angle), FX32_ONE);
    return 0;
}

// Nonmatching
static s32 func_ov020_020f21cc(s32 baseAngle, BtlBoss05ShotArgs* shotArgs) {
    s32 nextAngle;
    s32 i;
    u16 angle = (s32)(baseAngle - 170) - 0x2A00;

    for (i = 0; i < 8; i++) {
        shotArgs->angle = angle;
        EasyTask_CreateTask(&gBattle->mainPool, &Tsk_BtlBoss05_ShotUG, NULL, 0, NULL, shotArgs);
        nextAngle = (angle + 0xC30) << 0x10;
        angle     = angle + 3120;
    }
    return nextAngle;
}

// Nonmatching
static s32 func_ov020_020f2244(s32 baseAngle, BtlBoss05ShotArgs* shotArgs) {
    s32 nextAngle;
    s32 i;
    u16 angle = (s32)(baseAngle - 170) - 0x2A00;

    for (i = 0; i < 8; i++) {
        shotArgs->unk_0C = RNG_Next(4) + 3;
        shotArgs->angle  = angle;
        EasyTask_CreateTask(&gBattle->mainPool, &Tsk_BtlBoss05_ShotUG, NULL, 0, NULL, shotArgs);
        nextAngle = (angle + 0xC30) << 0x10;
        angle     = angle + 3120;
    }
    return nextAngle;
}

static s32 func_ov020_020f22cc(BtlBoss05_UG* ug) {
    s32 nextState = 2;
    s32 distanceX = gBattle->player->position.x - ug->base.actor.position.x;

    distanceX     = ABS(distanceX);
    s32 distanceY = gBattle->player->position.y - ug->base.actor.position.y;
    if (distanceX <= 0x2C000) {
        if (ABS(distanceY) <= 0x80000) {
            nextState = 1;
        } else if (RNG_Next(100) < 50) {
            nextState = 0;
        }
    }
    return nextState;
}

static s32 func_ov020_020f2338(BtlBoss05_UG* ug) {
    s32 nextState = 2;
    s32 distanceX =
        (gBattle->player->position.x - ug->base.actor.position.x) - (gBattle->player->position.y - ug->base.actor.position.y);

    distanceX = ABS(distanceX);
    if ((distanceX <= 0x2C000) && (RNG_Next(100) < 50)) {
        nextState = 0;
    }
    return nextState;
}

// Nonmatching
static void func_ov020_020f2394(BtlBoss05_UG* ug) {
    BattleActor* mainActor = gBattle->player;
    BattleStage* camera    = &gBattle->stages[0];

    if (data_ov020_020f7644 == 1) {
        if (RNG_Next(100) < 50) {
            while (TRUE) {
                gBoss05PositionIndex = RNG_Next(4);
                if (gBoss05PositionIndex == 3) {
                    if (mainActor->position.x >= (camera->width / 2) - I2F(96)) {
                        continue;
                    }
                } else if (gBoss05PositionIndex == 0) {
                    if (mainActor->position.x <= (camera->width / 2) + I2F(96)) {
                        continue;
                    }
                }
                break;
            }
        } else {
            if (mainActor->position.x > ((camera->width / 2) + I2F(96))) {
                gBoss05PositionIndex = 0;
            } else if (mainActor->position.x < ((camera->width / 2) - I2F(96))) {
                gBoss05PositionIndex = 3;
            } else if (mainActor->position.x >= camera->width / 2) {
                gBoss05PositionIndex = 2;
            } else {
                gBoss05PositionIndex = 1;
            }
        }
        ug->base.actor.position.x = data_ov020_020f71a4[gBoss05PositionIndex].x + (camera->width / 2);
        ug->base.actor.position.y = data_ov020_020f71a4[gBoss05PositionIndex].y;
        ug->base.actor.position.y += ((mainActor->position.y - camera->top) * 80) / F2I(camera->height);
        switch (gBoss05PositionIndex) {
            default:
                break;
            case 0:
                func_ov020_020f2010(ug, 4, 1);
                BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov020_020f72fc);
                BtlSprite_SetFlip(&ug->base.sprite, 1);
                break;
            case 1:
                func_ov020_020f2010(ug, 2, 1);
                BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov020_020f738c);
                BtlSprite_SetFlip(&ug->base.sprite, 0);
                break;
            case 2:
                func_ov020_020f2010(ug, 2, 1);
                BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov020_020f73d4);
                BtlSprite_SetFlip(&ug->base.sprite, 1);
                break;
            case 3:
                func_ov020_020f2010(ug, 4, 1);
                BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov020_020f72cc);
                BtlSprite_SetFlip(&ug->base.sprite, 0);
                break;
        }
        BtlCollision_SetDisabled(&ug->base.collider, 0);
        func_ov020_020f1fb4(ug, func_ov020_020f2618);
    } else {
        ug->base.actor.position.y = -I2F(128);
    }
}

static void func_ov020_020f2618(BtlBoss05_UG* ug) {
    ug->unk_278++;
    if (SpriteMgr_IsAnimationFinished(&ug->base.sprite.sprite)) {
        BtlEnmAnim_ShakeStop(&ug->scriptedMotion);
        func_ov020_020f1fb4(ug, func_ov020_020f27b4);
        ug->unk_268 = ug->base.actor.position.x;
        ug->unk_26C = ug->base.actor.position.y;
    }
}

static void func_ov020_020f2668(BtlBoss05_UG* ug) {
    if (ug->unk_278 == 0) {
        switch (gBoss05PositionIndex) {
            default:
                break;
            case 0:
                func_ov020_020f2010(ug, 5, 1);
                BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov020_020f720c);
                BtlSprite_SetFlip(&ug->base.sprite, 1);
                break;
            case 1:
                func_ov020_020f2010(ug, 3, 1);
                BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov020_020f741c);
                BtlSprite_SetFlip(&ug->base.sprite, 0);
                break;
            case 2:
                func_ov020_020f2010(ug, 3, 1);
                BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov020_020f7464);
                BtlSprite_SetFlip(&ug->base.sprite, 1);
                break;
            case 3:
                func_ov020_020f2010(ug, 5, 1);
                BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov020_020f71e8);
                BtlSprite_SetFlip(&ug->base.sprite, 0);
                break;
        }
        BtlEnmMgr_PlaySe(1, SEIDX_SE_B010_ATAMA_MODORI, ug->base.actor.position.x);
    }
    ug->unk_278++;
    if (SpriteMgr_IsAnimationFinished(&ug->base.sprite.sprite)) {
        BtlEnmAnim_ShakeStop(&ug->scriptedMotion);
        func_ov020_020f1fb4(ug, func_ov020_020f2394);
        data_ov020_020f7644 = 0;
        BtlCollision_SetDisabled(&ug->base.collider, 1);
    }
}

static void func_ov020_020f27b4(BtlBoss05_UG* ug) {
    s32          nextState;
    BattleActor* mainActor = gBattle->player;
    BattleStage* camera    = &gBattle->stages[0];

    if (ug->unk_278 == 0) {
        switch (gBoss05PositionIndex) {
            default:
                break;
            case 0:
                func_ov020_020f2010(ug, 1, 0);
                BtlSprite_SetFlip(&ug->base.sprite, 1);
                break;
            case 1:
                func_ov020_020f2010(ug, 0, 0);
                BtlSprite_SetFlip(&ug->base.sprite, 0);
                break;
            case 2:
                func_ov020_020f2010(ug, 0, 0);
                BtlSprite_SetFlip(&ug->base.sprite, 1);
                break;
            case 3:
                func_ov020_020f2010(ug, 1, 0);
                BtlSprite_SetFlip(&ug->base.sprite, 0);
                break;
        }
        ug->unk_27C = BtlEnmAi_RollIdleTime(&ug->base);
    }
    if ((gBattle->player)->position.y < (ug->base.actor.position.y + I2F(32))) {
        if (ug->unk_26C > 0x40000) {
            ug->unk_26C -= 0x1000;
        }
    } else if ((gBattle->player)->position.y > (ug->base.actor.position.y + I2F(96))) {
        if (ug->unk_26C < 0xA4000) {
            ug->unk_26C += 0x1000;
        }
    }
    func_ov020_020f20f8(&ug->unk_268, &ug->unk_26C, &ug->base.actor.position.x, &ug->base.actor.position.y);
    ug->unk_278++;
    if (ug->unk_278 > ug->unk_27C) {
        if (BtlEnmAi_RollAttack(&ug->base)) {
            if ((u16)(gBoss05PositionIndex + 0xFFFF) <= 1) {
                nextState = func_ov020_020f22cc(ug);
            } else {
                nextState = func_ov020_020f2338(ug);
            }
            func_ov020_020f1fd8(ug, nextState);
        } else if ((RNG_Next(100) < 50) && gBoss05BindMode) {
            func_ov020_020f1fb4(ug, func_ov020_020f2668);
        } else {
            ug->unk_278 = 1;
            ug->unk_27C = BtlEnmAi_RollIdleTime(&ug->base);
        }
    }
    if (mainActor->position.x > ((camera->width / 2) + I2F(32))) {
        if (gBoss05PositionIndex == 3) {
            func_ov020_020f1fb4(ug, func_ov020_020f2668);
        }
    } else if (mainActor->position.x < ((camera->width / 2) - I2F(32))) {
        if (gBoss05PositionIndex == 0) {
            func_ov020_020f1fb4(ug, func_ov020_020f2668);
        }
    }
}

// Nonmatching
static void func_ov020_020f2a08(BtlBoss05_UG* ug) {
    BtlBoss05ShotArgs shotArgs;

    switch (ug->unk_280) {
        case 0:
            func_ov020_020f2010(ug, 6, 1);
            ug->base.actor.position.y -= I2F(15);
            if (gBoss05PositionIndex == 1) {
                ug->base.actor.position.x -= I2F(11);
                BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov020_020f732c);
                BtlSprite_SetFlip(&ug->base.sprite, 0);
            } else {
                ug->base.actor.position.x += I2F(11);
                BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov020_020f735c);
                BtlSprite_SetFlip(&ug->base.sprite, 1);
            }
            ug->unk_280++;
            break;
        case 1:
            if (SpriteMgr_IsAnimationFinished(&ug->base.sprite.sprite)) {
                ug->unk_294 = 1;
                ug->unk_264 = 0;
                ug->unk_266 = 40;
                BtlEnmMgr_LoadSprite(0, &ug->sprite_204, &BtlBoss05_Idens[2], data_ov020_020f6e4c, 17, 4, 28, 1, 2,
                                     ((const volatile s16*)data_ov020_020f6f2c)[17]);
                ug->sprite_204.sprite.animationMode = 1;
                if (gBoss05PositionIndex == 1) {
                    BtlSprite_SetFlip(&ug->sprite_204, 0);
                } else {
                    BtlSprite_SetFlip(&ug->sprite_204, 1);
                }
                BtlEnmMgr_PlaySe(0, SEIDX_SE_B010_SWORD_BOMB01, ug->base.actor.position.x);
                ug->unk_280++;
                gBoss05SfxTimer1 = 0;
            }
            break;
        case 2:
            gBoss05SfxTimer1++;
            if (gBoss05SfxTimer1 >= 6) {
                BtlEnmMgr_PlaySe(0, SEIDX_SE_B010_SWORD_BOMB01, ug->base.actor.position.x);
                gBoss05SfxTimer1 = 0;
            }
            if (ug->unk_278 > 30) {
                BtlSprite_Release(&ug->sprite_204);
                ug->unk_264 = 0;
                ug->unk_266 = 0;
                BtlEnmMgr_LoadSprite(0, &ug->sprite_204, &BtlBoss05_Idens[2], data_ov020_020f6e4c, 18, 4, 28, 1, 2,
                                     ((const volatile s16*)data_ov020_020f6f2c)[18]);
                ug->sprite_204.sprite.animationMode = 1;
                if (gBoss05PositionIndex == 1) {
                    BtlSprite_SetFlip(&ug->sprite_204, 0);
                } else {
                    BtlSprite_SetFlip(&ug->sprite_204, 1);
                }
                ug->unk_280++;
                BtlEnmMgr_PlaySe(0, SEIDX_SE_B010_SWORD_BOMB02, ug->base.actor.position.x);
                gBoss05SfxTimer1 = 0;
            }
            ug->unk_278++;
            break;
        case 3:
            gBoss05SfxTimer1++;
            if (gBoss05SfxTimer1 >= 12) {
                BtlEnmMgr_PlaySe(0, SEIDX_SE_B010_SWORD_BOMB02, ug->base.actor.position.x);
                gBoss05SfxTimer1 = 0;
            }
            if (ug->unk_278 > 60) {
                BtlEnmAi_PlaySe(&ug->base, SEIDX_KITA_N_BTL_ATCS03);
                BtlSprite_Release(&ug->sprite_204);
                ug->unk_294 = 0;
                func_ov020_020f2010(ug, 7, 1);
                if (gBoss05PositionIndex == 1) {
                    BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov020_020f7230);
                } else {
                    BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov020_020f71c4);
                }
                shotArgs.position.x = ug->base.actor.position.x;
                shotArgs.position.y = ug->base.actor.position.y + I2F(40);
                shotArgs.position.z = ug->base.actor.position.z;
                shotArgs.unk_0C     = 1;
                EasyTask_CreateTask(&gBattle->mainPool, &Tsk_BtlBoss05_ShotUG, NULL, 0, NULL, &shotArgs);
                BtlEnmMgr_PlaySe(0, SEIDX_SE_B010_LASER, ug->base.actor.position.x);
                shotArgs.position.x = ug->base.actor.position.x;
                shotArgs.position.y = ug->base.actor.position.y + I2F(72);
                shotArgs.position.z = ug->base.actor.position.z - I2F(32);
                shotArgs.unk_0C     = 3;
                func_ov020_020f21cc(0xC000, &shotArgs);
                ug->unk_280++;
            }
            ug->unk_278++;
            break;
        case 4:
            if (SpriteMgr_IsAnimationFinished(&ug->base.sprite.sprite)) {
                BtlEnmAnim_ShakeStop(&ug->scriptedMotion);
                func_ov020_020f1fb4(ug, func_ov020_020f27b4);
            }
            break;
    }
}

// Nonmatching
static void func_ov020_020f2e58(BtlBoss05_UG* ug) {
    BtlBoss05ShotArgs shotArgs;

    switch (ug->unk_280) {
        case 0:
            func_ov020_020f2010(ug, 8, 1);
            BtlSprite_SetFlip(&ug->base.sprite, 1);
            ug->unk_280++;
            break;
        case 1:
            if (SpriteMgr_IsAnimationFinished(&ug->base.sprite.sprite)) {
                ug->unk_294 = 1;
                ug->unk_264 = 18;
                ug->unk_266 = 24;
                BtlEnmMgr_LoadSprite(0, &ug->sprite_204, &BtlBoss05_Idens[2], data_ov020_020f6e4c, 17, 4, 28, 1, 2,
                                     ((const volatile s16*)data_ov020_020f6f2c)[17]);
                ug->sprite_204.sprite.animationMode = 1;
                BtlEnmMgr_PlaySe(0, SEIDX_SE_B010_SWORD_BOMB01, ug->base.actor.position.x);
                ug->unk_280++;
                gBoss05SfxTimer0 = 0;
            }
            break;
        case 2:
            gBoss05SfxTimer0++;
            if (gBoss05SfxTimer0 >= 6) {
                BtlEnmMgr_PlaySe(0, SEIDX_SE_B010_SWORD_BOMB01, ug->base.actor.position.x);
                gBoss05SfxTimer0 = 0;
            }
            if (ug->unk_278 > 30) {
                BtlSprite_Release(&ug->sprite_204);
                ug->unk_264 = 0;
                ug->unk_266 = 0;
                BtlEnmMgr_LoadSprite(0, &ug->sprite_204, &BtlBoss05_Idens[2], data_ov020_020f6e4c, 19, 4, 28, 1, 2,
                                     ((const volatile s16*)data_ov020_020f6f2c)[19]);
                ug->sprite_204.sprite.animationMode = 1;
                BtlSprite_SetFlip(&ug->sprite_204, 1);
                BtlEnmMgr_PlaySe(0, SEIDX_SE_B010_SWORD_BOMB02, ug->base.actor.position.x);
                ug->unk_280++;
                gBoss05SfxTimer0 = 0;
            }
            ug->unk_278++;
            break;
        case 3:
            gBoss05SfxTimer0++;
            if (gBoss05SfxTimer0 >= 12) {
                BtlEnmMgr_PlaySe(0, SEIDX_SE_B010_SWORD_BOMB02, ug->base.actor.position.x);
                gBoss05SfxTimer0 = 0;
            }
            if (ug->unk_278 > 60) {
                BtlEnmAi_PlaySe(&ug->base, SEIDX_KITA_N_BTL_ATCS03);
                BtlSprite_Release(&ug->sprite_204);
                ug->unk_294 = 0;
                func_ov020_020f2010(ug, 9, 1);
                BtlSprite_SetFlip(&ug->base.sprite, 1);
                shotArgs.position.x = ug->base.actor.position.x + I2F(36);
                shotArgs.position.y = ug->base.actor.position.y + I2F(68);
                shotArgs.position.z = ug->base.actor.position.z - I2F(32);
                shotArgs.unk_0C     = 0;
                EasyTask_CreateTask(&gBattle->mainPool, &Tsk_BtlBoss05_ShotUG, NULL, 0, NULL, &shotArgs);
                BtlEnmMgr_PlaySe(0, SEIDX_SE_B010_LASER, ug->base.actor.position.x);
                BtlEnmMgr_PlaySe(0, SEIDX_SE_B010_TAMA_HAKI, ug->base.actor.position.x);
                shotArgs.position.x = ug->base.actor.position.x + I2F(36);
                shotArgs.position.y = ug->base.actor.position.y + I2F(68);
                shotArgs.unk_0C     = 3;
                shotArgs.position.z = ug->base.actor.position.z - I2F(32);
                func_ov020_020f21cc(0xE000, &shotArgs);
                ug->unk_280++;
            }
            ug->unk_278++;
            break;
        case 4:
            if (SpriteMgr_IsAnimationFinished(&ug->base.sprite.sprite)) {
                func_ov020_020f1fb4(ug, func_ov020_020f27b4);
            }
            break;
    }
}

// Nonmatching
static void func_ov020_020f31f4(BtlBoss05_UG* ug) {
    BtlBoss05ShotArgs shotArgs;

    switch (ug->unk_280) {
        case 0:
            func_ov020_020f2010(ug, 8, 1);
            BtlSprite_SetFlip(&ug->base.sprite, 0);
            ug->unk_280++;
            break;
        case 1:
            if (SpriteMgr_IsAnimationFinished(&ug->base.sprite.sprite)) {
                ug->unk_294 = 1;
                ug->unk_264 = -18;
                ug->unk_266 = 24;
                BtlEnmMgr_LoadSprite(0, &ug->sprite_204, &BtlBoss05_Idens[2], data_ov020_020f6e4c, 17, 4, 28, 1, 2,
                                     ((const volatile s16*)data_ov020_020f6f2c)[17]);
                ug->sprite_204.sprite.animationMode = 2;
                BtlEnmMgr_PlaySe(0, SEIDX_SE_B010_SWORD_BOMB01, ug->base.actor.position.x);
                ug->unk_280++;
                gBoss05SfxTimer2 = 0;
            }
            break;
        case 2:
            gBoss05SfxTimer2++;
            if (gBoss05SfxTimer2 >= 6) {
                BtlEnmMgr_PlaySe(0, SEIDX_SE_B010_SWORD_BOMB01, ug->base.actor.position.x);
                gBoss05SfxTimer2 = 0;
            }
            if (ug->unk_278 > 30) {
                ug->unk_264 = 0;
                ug->unk_266 = 0;
                BtlSprite_Release(&ug->sprite_204);
                BtlEnmMgr_LoadSprite(0, &ug->sprite_204, &BtlBoss05_Idens[2], data_ov020_020f6e4c, 19, 4, 28, 1, 2,
                                     ((const volatile s16*)data_ov020_020f6f2c)[19]);
                ug->sprite_204.sprite.animationMode = 1;
                BtlSprite_SetFlip(&ug->sprite_204, 0);
                BtlEnmMgr_PlaySe(0, SEIDX_SE_B010_SWORD_BOMB02, ug->base.actor.position.x);
                ug->unk_280++;
                gBoss05SfxTimer2 = 0;
            }
            ug->unk_278++;
            break;
        case 3:
            gBoss05SfxTimer2++;
            if (gBoss05SfxTimer2 >= 12) {
                BtlEnmMgr_PlaySe(0, SEIDX_SE_B010_SWORD_BOMB02, ug->base.actor.position.x);
                gBoss05SfxTimer2 = 0;
            }
            if (ug->unk_278 > 60) {
                BtlEnmAi_PlaySe(&ug->base, SEIDX_KITA_N_BTL_ATCS03);
                BtlSprite_Release(&ug->sprite_204);
                ug->unk_294 = 0;
                func_ov020_020f2010(ug, 9, 1);
                BtlSprite_SetFlip(&ug->base.sprite, 0);
                shotArgs.position.x = ug->base.actor.position.x - I2F(36);
                shotArgs.position.y = ug->base.actor.position.y + I2F(68);
                shotArgs.unk_0C     = 2;
                shotArgs.position.z = ug->base.actor.position.z - I2F(32);
                EasyTask_CreateTask(&gBattle->mainPool, &Tsk_BtlBoss05_ShotUG, NULL, 0, NULL, &shotArgs);
                BtlEnmMgr_PlaySe(0, SEIDX_SE_B010_LASER, ug->base.actor.position.x);
                shotArgs.position.x = ug->base.actor.position.x - I2F(36);
                shotArgs.position.y = ug->base.actor.position.y + I2F(68);
                shotArgs.unk_0C     = 3;
                shotArgs.position.z = ug->base.actor.position.z - I2F(32);
                func_ov020_020f21cc(0xA000, &shotArgs);
                ug->unk_280++;
            }
            ug->unk_278++;
            break;
        case 4:
            if (SpriteMgr_IsAnimationFinished(&ug->base.sprite.sprite)) {
                func_ov020_020f1fb4(ug, func_ov020_020f27b4);
            }
            break;
    }
}

static void func_ov020_020f3584(BtlBoss05_UG* ug) {
    if (ug->unk_280 == 0) {
        ug->unk_270 = 0;
    }
    switch (gBoss05PositionIndex) {
        default:
            break;
        case 0:
            func_ov020_020f2e58(ug);
            break;
        case 1:
        case 2:
            func_ov020_020f2a08(ug);
            break;
        case 3:
            func_ov020_020f31f4(ug);
            break;
    }
    if (ug->unk_280 <= 3) {
        if (ug->unk_270 >= 500) {
            if (ug->unk_294) {
                ug->unk_294 = 0;
                BtlSprite_Release(&ug->sprite_204);
            }
            BtlEnmAnim_ShakeStop(&ug->scriptedMotion);
            func_ov020_020f1fb4(ug, func_ov020_020f27b4);
        }
    }
}

static void func_ov020_020f3634(BtlBoss05_UG* ug) {
    s32 value;

    switch (ug->unk_280) {
        case 0:
            value = 0x60000;
            if (func_ov020_020f20f8(&ug->unk_268, &value, &ug->base.actor.position.x, &ug->base.actor.position.y)) {
                ug->unk_280++;
            }
            break;
        case 1:
            if (ug->unk_278 == 0) {
                func_ov020_020f2010(ug, 10, 1);
                if (gBoss05PositionIndex == 1) {
                    BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov020_020f74ac);
                    BtlSprite_SetFlip(&ug->base.sprite, 0);
                } else {
                    BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov020_020f7530);
                    BtlSprite_SetFlip(&ug->base.sprite, 1);
                }
                BtlEnmAi_PlaySe(&ug->base, SEIDX_KITA_N_BTL_FB05);
            }
            ug->unk_278++;
            if (SpriteMgr_IsAnimationFinished(&ug->base.sprite.sprite)) {
                BtlEnmAnim_ShakeStop(&ug->scriptedMotion);
                func_ov020_020f1fb4(ug, func_ov020_020f27b4);
            }
            break;
    }
    if (ug->unk_278 == 24) {
        ug->unk_294 = 1;
        ug->unk_264 = 0;
        ug->unk_266 = 0;
        BtlEnmMgr_LoadSprite(0, &ug->sprite_204, &BtlBoss05_Idens[2], data_ov020_020f6e4c, 11, 0, 200, 0, 2,
                             (data_ov020_020f6f2c)[11]);
        ug->sprite_204.sprite.animationMode = 0;
        Sprite_ChangePalette(&ug->sprite_204.sprite, 0, ug->unk_290, 5, 1);
        if (gBoss05PositionIndex == 1) {
            BtlSprite_SetFlip(&ug->sprite_204, 0);
        } else {
            BtlSprite_SetFlip(&ug->sprite_204, 1);
        }
    }
    if (ug->unk_278 == 24) {
        BtlEnmMgr_PlaySe(0, SEIDX_SE_B010_KAMITUKI, ug->base.actor.position.x);
    }
    if ((ug->unk_278 > 24) && (ug->unk_278 <= 35)) {
        s32 hit = BtlHit_AttackAt(BtlHit_GetAttackInfo(314), &ug->base.actor.baseArgs, ug->base.actor.position.x,
                                  ug->base.actor.position.y + I2F(32), ug->base.actor.position.z);
        if (((u16)(gBoss05BindMode + 0xFFFE) <= 1) && hit) {
            gBoss05BindMode = 4;
        }
    }
    if (ug->unk_278 == 36) {
        if (ug->unk_294) {
            BtlSprite_Release(&ug->sprite_204);
        }
    }
}

static void func_ov020_020f38b0(BtlBoss05_UG* ug) {
    BtlBoss05ShotArgs shotArgs;
    BattleEnemySpawn  spawn;

    switch (ug->unk_280) {
        case 0:
            BtlEnmAi_PlaySe(&ug->base, SEIDX_KITA_N_BTL_ATCS03);
            func_ov020_020f2010(ug, 6, 1);
            if (gBoss05PositionIndex == 1) {
                ug->base.actor.position.x -= I2F(11);
                BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov020_020f732c);
                BtlSprite_SetFlip(&ug->base.sprite, 0);
            } else {
                ug->base.actor.position.x += I2F(11);
                BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov020_020f735c);
                BtlSprite_SetFlip(&ug->base.sprite, 1);
            }
            ug->base.actor.position.y -= I2F(15);
            ug->unk_280++;
            break;
        case 1:
            if (SpriteMgr_IsAnimationFinished(&ug->base.sprite.sprite)) {
                if (gBoss05PositionIndex == 1) {
                    func_ov020_020f2010(ug, 7, 1);
                    BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov020_020f7230);
                    BtlSprite_SetFlip(&ug->base.sprite, 0);
                } else {
                    func_ov020_020f2010(ug, 7, 1);
                    BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov020_020f71c4);
                    BtlSprite_SetFlip(&ug->base.sprite, 1);
                }
                if ((gBoss05BindMode == 0) && (RNG_Next(100) < 25)) {
                    spawn.group  = 50;
                    spawn.sprite = 0;
                    spawn.x      = ug->base.actor.position.x;
                    spawn.y      = ug->base.actor.position.y + I2F(72);
                    spawn.z      = ug->base.actor.position.z - I2F(32);
                    EasyTask_CreateTask(&gBattle->mainPool, &Tsk_BtlBoss05_BindShot, NULL, 0, NULL, &spawn);
                    BtlEnmMgr_PlaySe(0, SEIDX_SE_B011_KOUSOKU_DAN01, ug->base.actor.position.x);
                    gBoss05BindMode++;
                } else {
                    shotArgs.position.x = ug->base.actor.position.x;
                    shotArgs.position.y = ug->base.actor.position.y + I2F(72);
                    shotArgs.position.z = ug->base.actor.position.z - I2F(32);
                    func_ov020_020f2244(0xC000, &shotArgs);
                    BtlEnmMgr_PlaySe(0, SEIDX_SE_B010_TAMA_HAKI, ug->base.actor.position.x);
                }
                ug->unk_280++;
            }
            break;
        case 2:
            if (SpriteMgr_IsAnimationFinished(&ug->base.sprite.sprite)) {
                BtlEnmAnim_ShakeStop(&ug->scriptedMotion);
                func_ov020_020f1fb4(ug, func_ov020_020f27b4);
            }
            break;
    }
}

static void func_ov020_020f3b1c(BtlBoss05_UG* ug) {
    BtlBoss05ShotArgs shotArgs;

    switch (ug->unk_280) {
        case 0:
            BtlEnmAi_PlaySe(&ug->base, SEIDX_KITA_N_BTL_ATCS03);
            func_ov020_020f2010(ug, 8, 1);
            BtlSprite_SetFlip(&ug->base.sprite, 1);
            ug->unk_280++;
            break;
        case 1:
            if (SpriteMgr_IsAnimationFinished(&ug->base.sprite.sprite)) {
                func_ov020_020f2010(ug, 9, 1);
                BtlSprite_SetFlip(&ug->base.sprite, 1);
                BtlEnmMgr_PlaySe(0, SEIDX_SE_B010_TAMA_HAKI, ug->base.actor.position.x);
                shotArgs.position.x = ug->base.actor.position.x + I2F(36);
                shotArgs.position.y = ug->base.actor.position.y + I2F(68);
                shotArgs.position.z = ug->base.actor.position.z - I2F(32);
                func_ov020_020f2244(0xE000, &shotArgs);
                ug->unk_280++;
            }
            break;
        case 2:
            if (SpriteMgr_IsAnimationFinished(&ug->base.sprite.sprite)) {
                func_ov020_020f1fb4(ug, func_ov020_020f27b4);
            }
            break;
    }
}

static void func_ov020_020f3c3c(BtlBoss05_UG* ug) {
    BtlBoss05ShotArgs shotArgs;

    switch (ug->unk_280) {
        case 0:
            BtlEnmAi_PlaySe(&ug->base, SEIDX_KITA_N_BTL_ATCS03);
            func_ov020_020f2010(ug, 8, 1);
            BtlSprite_SetFlip(&ug->base.sprite, 0);
            ug->unk_280++;
            break;
        case 1:
            if (SpriteMgr_IsAnimationFinished(&ug->base.sprite.sprite)) {
                func_ov020_020f2010(ug, 9, 1);
                BtlSprite_SetFlip(&ug->base.sprite, 0);
                BtlEnmMgr_PlaySe(0, SEIDX_SE_B010_TAMA_HAKI, ug->base.actor.position.x);
                shotArgs.position.x = ug->base.actor.position.x - I2F(36);
                shotArgs.position.y = ug->base.actor.position.y + I2F(68);
                shotArgs.position.z = ug->base.actor.position.z - I2F(32);
                func_ov020_020f2244(0xA000, &shotArgs);
                ug->unk_280++;
            }
            break;
        case 2:
            if (SpriteMgr_IsAnimationFinished(&ug->base.sprite.sprite)) {
                func_ov020_020f1fb4(ug, func_ov020_020f27b4);
            }
            break;
    }
}

static void func_ov020_020f3d5c(BtlBoss05_UG* ug) {
    switch (gBoss05PositionIndex) {
        case 0:
            func_ov020_020f3b1c(ug);
            break;
        case 1:
        case 2:
            func_ov020_020f38b0(ug);
            break;
        case 3:
            func_ov020_020f3c3c(ug);
            break;
    }
}

static void func_ov020_020f3da0(BtlBoss05_UG* ug) {
    if (ug->unk_278 == 0) {
        if (gBoss05PendingScreen && (gBattle->encounterId != 20) && (ug->base.actor.flags & 0x2000)) {
            BtlEnmAi_GrantRewards(&ug->base);
            gBoss05PendingScreen = 0;
        }
        if ((u16)(gBoss05BindMode + 0xFFFE) <= 1) {
            gBoss05BindMode = 4;
        }
    }
    ug->unk_278++;
}

static void func_ov020_020f3e38(BtlBoss05_UG* ug) {
    if (ug->unk_278 == 0) {
        ug->unk_27C = BtlEnmAi_RollIdleTime(&ug->base);
        ug->base.actor.flags &= ~0x10;
    }
    ug->unk_278++;
    if (ug->unk_278 > ug->unk_27C) {
        func_ov020_020f1fb4(ug, func_ov020_020f3ea0);
        gBoss05AdvancingCount--;
    }
}

static void func_ov020_020f3ea0(BtlBoss05_UG* ug) {
    s32 distanceX = data_ov020_020f727c[ug->base.spriteIndex].x - ug->base.actor.position.x;
    s32 distanceY = data_ov020_020f727c[ug->base.spriteIndex].y - ug->base.actor.position.y;

    if (distanceX) {
        if (distanceX < 0) {
            ug->base.actor.position.x -= 0x1000;
        } else {
            ug->base.actor.position.x += 0x1000;
        }
    }
    if (distanceY) {
        if (distanceY < 0) {
            ug->base.actor.position.y -= 0x1000;
        } else {
            ug->base.actor.position.y += 0x1000;
        }
    }
    if ((distanceX == 0) && (distanceY == 0)) {
        func_ov020_020f1fb4(ug, func_ov020_020f3f24);
    }
}

static void func_ov020_020f3f24(BtlBoss05_UG* ug) {
    if (ug->unk_278 == 0) {
        ug->unk_27C = BtlEnmAi_RollIdleTime(&ug->base);
        ug->base.actor.flags |= 0x10;
    }
    ug->unk_278++;
    if (ug->unk_278 > ug->unk_27C) {
        if (gBoss05AdvancingCount < 2) {
            func_ov020_020f1fb4(ug, func_ov020_020f3fb4);
            gBoss05AdvancingCount++;
        } else {
            ug->unk_27C = BtlEnmAi_RollIdleTime(&ug->base);
            ug->unk_278 = 1;
        }
    }
}

static void func_ov020_020f3fb4(BtlBoss05_UG* ug) {
    if (ug->unk_278 == 0) {
        BtlEnmMgr_PlaySe(0, SEIDX_SE_B010_DOUTAI, ug->base.actor.position.x);
        ug->unk_278++;
    }
    s32 distanceX = data_ov020_020f7254[ug->base.spriteIndex].x - ug->base.actor.position.x;
    s32 distanceY = data_ov020_020f7254[ug->base.spriteIndex].y - ug->base.actor.position.y;
    if (distanceX) {
        if (distanceX < 0) {
            ug->base.actor.position.x -= 0x1000;
        } else {
            ug->base.actor.position.x += 0x1000;
        }
    }
    if (distanceY) {
        if (distanceY < 0) {
            ug->base.actor.position.y -= 0x1000;
        } else {
            ug->base.actor.position.y += 0x1000;
        }
    }
    if ((distanceX == 0) && (distanceY == 0)) {
        func_ov020_020f1fb4(ug, func_ov020_020f3e38);
    }
}

static void func_ov020_020f406c(BtlBoss05_UG* ug) {
    u16 anims[5] = {0, 12, 13, 14, 15};

    if (ug->unk_278 == 0) {
        func_ov020_020f2010(ug, anims[ug->base.spriteIndex], 0);
        ug->unk_278++;
    }
    if ((gBattle->flags & BATTLE_FLAG_SPECIAL) == 0) {
        if (ug->base.spriteIndex == 0) {
            func_ov020_020f1fb4(ug, func_ov020_020f2394);
        } else {
            func_ov020_020f1fb4(ug, ug->unk_288);
        }
    }
}

// Nonmatching
static s32 BtlBoss05_UG_Init(TaskPool* pool, Task* task, void* args) {
    BattleEnemySpawn spawn;
    Data*            data;
    Data*            data2;
    s16              i;
    BtlBoss05_UG*    ug = task->data;

    MI_CpuSet(ug, 0, sizeof(*ug));
    BtlEnmMgr_InitActor(&ug->base, args);
    BattleSpriteDesc* desc = BtlEnmMgr_GetSpriteDesc(&ug->base);
    ug->unk_294            = 0;
    ug->unk_298            = 1;
    ug->unk_29C            = 1;
    BtlEnmAnim_ShakeStop(&ug->scriptedMotion);
    ug->unk_270          = 0;
    ug->unk_274          = ug->base.actor.currentHp;
    gBoss05PendingScreen = 1;
    if (ug->base.spriteIndex == 0) {
        data_ov020_020f7644   = 0;
        gBoss05AdvancingCount = 0;
        gBoss05BindMode       = 0;
        if (BinMgr_FindById(&BtlBoss05_Idens[2]) == NULL) {
            data = DatMgr_LoadPackEntry(2, NULL, 0, &BtlBoss05_Idens[2], 10, 0);
        } else {
            data = DatMgr_LoadPackEntryDirect(2, &BtlBoss05_Idens[2], 10, 0);
        }
        ug->unk_28C = data;
        ug->unk_290 = Data_GetPackEntryData(data, 1);
        BtlEnmMgr_LoadSprite(0, &ug->base.sprite, desc->iden, desc->table, desc->entry, 0, (desc->charTiles), 0, 2,
                             data_ov020_020f6f2c[desc->entry]);
        ug->base.sprite.sprite.animationMode = 1;
        Sprite_ChangePalette(&ug->base.sprite.sprite, 0, ug->unk_290, 5, 1);
        ug->base.sprite.basePaletteSource = ug->base.sprite.sprite.unk3C;
        ug->base.sprite.basePalette       = ug->base.sprite.sprite.paletteData;
        BtlEnmAi_AddToMainList(&ug->base);
        BattleEnemyParams* params = BtlEnmMgr_GetParams(&ug->base);
        BtlCollision_Add(&ug->base.collider, 1, params->collisionRadius, params->collisionHeight);
        BtlCollision_SetDisabled(&ug->base.collider, 1);
        BtlEnmMgr_SpawnBossBar(&ug->base.actor);
        ug->base.actor.flags |= 0x8000000;
        ug->base.actor.position.x = (gBattle->stages[0].width + (gBattle->stages[0].width >> 0x1F)) >> 1;
        ug->base.homeX            = ug->base.actor.position.x;
        ug->base.actor.position.y = (gBattle->stages[0].height / 2) + I2F(88);
        ug->base.homeY            = ug->base.actor.position.y;
        ug->base.actor.position.z = 0;
        ug->base.homeZ            = 0;
        func_ov020_020f20c4(ug);
        for (i = 1; i <= 4; i++) {
            spawn.group  = ug->base.group;
            spawn.sprite = i;
            spawn.flags  = (spawn.flags & ~1) | 1;
            spawn.x      = data_ov020_020f7254[i].x;
            spawn.y      = data_ov020_020f7254[i].y;
            spawn.z      = 0;
            BtlEnmMgr_SpawnPair(&Tsk_BtlBoss05_UG, NULL, &spawn, NULL);
        }
        func_ov020_020f1fb4(ug, func_ov020_020f2394);
    } else {
        if (BinMgr_FindById(&BtlBoss05_Idens[2]) == NULL) {
            data2 = DatMgr_LoadPackEntry(2, NULL, 0, &BtlBoss05_Idens[2], 10, 0);
        } else {
            data2 = DatMgr_LoadPackEntryDirect(2, &BtlBoss05_Idens[2], 10, 0);
        }
        ug->unk_28C = data2;
        ug->unk_290 = Data_GetPackEntryData(data2, 2);
        u16 entry   = (desc->entry + ug->base.spriteIndex) - 1;
        BtlEnmMgr_LoadSprite(0, &ug->base.sprite, desc->iden, desc->table, entry, 0, (desc->charTiles), 0, 2,
                             data_ov020_020f6f2c[entry]);
        ug->base.sprite.sprite.animationMode = 1;
        Sprite_ChangePalette(&ug->base.sprite.sprite, 0, ug->unk_290, 5, 1);
        ug->base.sprite.basePaletteSource = ug->base.sprite.sprite.unk3C;
        ug->base.sprite.basePalette       = ug->base.sprite.sprite.paletteData;
        BtlEnmAi_AddToMainList(&ug->base);
        BattleEnemyParams* params2 = BtlEnmMgr_GetParams(&ug->base);
        BtlCollision_Add(&ug->base.collider, 1, params2->collisionRadius, params2->collisionHeight);
        BtlCollision_Add((BattleCollider*)&ug->subMotion, 4, params2->collisionRadius, (params2->collisionHeight));
        BtlEnmMgr_SpawnBossBar(&ug->base.actor);
        ug->base.actor.flags |= 0x8000000;
        if (gBoss05AdvancingCount < 2) {
            if (RNG_Next(100) < 60) {
                func_ov020_020f1fb4(ug, func_ov020_020f3e38);
                gBoss05AdvancingCount++;
            } else {
                ug->base.actor.position.x = data_ov020_020f727c[ug->base.spriteIndex].x;
                ug->base.actor.position.y = data_ov020_020f727c[ug->base.spriteIndex].y;
                func_ov020_020f1fb4(ug, func_ov020_020f3f24);
            }
        } else {
            ug->base.actor.position.x = data_ov020_020f727c[ug->base.spriteIndex].x;
            ug->base.actor.position.y = data_ov020_020f727c[ug->base.spriteIndex].y;
            func_ov020_020f1fb4(ug, func_ov020_020f3f24);
        }
    }
    return 1;
}

static s32 BtlBoss05_UG_Update(TaskPool* pool, Task* task, void* args) {
    BtlBoss05_UG* ug = task->data;

    func_ov020_020f20c4(ug);
    switch (BtlActor_PopPendingCommand(&ug->base.actor)) {
        case 0:
        case 4:
        case 5:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        default:
            break;
        case 1:
        case 2:
            ug->unk_270 += ug->unk_274 - ug->base.actor.currentHp;
            break;
        case 3:
            BtlCollision_SetDisabled(&ug->base.collider, 1);
            func_ov020_020f1fb4(ug, func_ov020_020f3da0);
            break;
        case 6:
            data_ov020_020f7644 = 0;
            if (ug->unk_284 != func_ov020_020f406c) {
                ug->unk_288 = ug->unk_284;
            }
            func_ov020_020f1fb4(ug, func_ov020_020f406c);
            break;
    }
    ug->unk_274 = gBattle->bossHp;
    if (ug->unk_284 != NULL) {
        ug->unk_284(ug);
    }
    if (ug->base.spriteIndex == 0) {
        void* list  = BtlCollision_GetLayerList(4);
        void* list2 = BtlCollision_GetLayerList(0);
        BtlCollision_CollideAll(list, list2);
        BattleCollider* motion = BtlList_GetHead(list2);
        while (motion != NULL) {
            if (motion->hitLayers & 0x10) {
                if (gBattle->player != NULL) {
                    gBattle->player->position.x += motion->pushX;
                    gBattle->player->position.y += motion->pushY;
                }
            }
            motion = BtlList_GetNext(&motion->node);
        }
    }
    BtlEnmAnim_ShakeApply(&ug->scriptedMotion, &ug->base.actor);
    BtlEnmAnim_ShakeUpdate(&ug->scriptedMotion);
    BtlCollision_SetPosition(&ug->base.collider, ug->base.actor.position.x + data_ov020_020f72a4[ug->base.spriteIndex].x,
                             ug->base.actor.position.y + data_ov020_020f72a4[ug->base.spriteIndex].y,
                             ug->base.actor.position.z);
    if (ug->base.spriteIndex) {
        BtlCollision_SetPosition(
            (BattleCollider*)&ug->subMotion, ug->base.actor.position.x + data_ov020_020f72a4[ug->base.spriteIndex].x,
            ug->base.actor.position.y + data_ov020_020f72a4[ug->base.spriteIndex].y, ug->base.actor.position.z);
    }
    BtlSprite_Update(&ug->base.sprite);
    if (ug->unk_294) {
        BtlSprite_Update(&ug->sprite_204);
    }
    return ug->unk_29C;
}

static s32 BtlBoss05_UG_Render(TaskPool* pool, Task* task, void* args) {
    BtlBoss05_UG* ug = task->data;

    if (BtlEnmMgr_IsSpecialActive()) {
        if (ug->unk_294) {
            BtlSprite_Release(&ug->sprite_204);
            ug->unk_294 = 0;
        }
        return 1;
    }
    if (ug->base.spriteIndex || (data_ov020_020f7644 == 1)) {
        if (ug->base.actor.flags & 0x1000) {
            ug->base.actor.flags         = ug->base.actor.flags & ~0x1000;
            ug->base.sprite.paletteTimer = 12;
            ug->base.sprite.flags |= 0x1000;
            BtlSprite_SetPaletteMode(&ug->base.sprite, 2);
        }
        s32 screenX = BtlStage_ToScreenX(0, ug->base.actor.position.x + data_ov020_020f72a4[ug->base.spriteIndex].x);
        s32 screenY = BtlStage_ToScreenY(0, ug->base.actor.position.y + data_ov020_020f72a4[ug->base.spriteIndex].y,
                                         ug->base.actor.position.z);
        BtlSprite_SetPosition(&ug->base.sprite, screenX, screenY);
        ug->base.actor.screenX = screenX - F2I(data_ov020_020f72a4[ug->base.spriteIndex].x);
        ug->base.actor.screenY = screenY - F2I(data_ov020_020f72a4[ug->base.spriteIndex].y);
        BtlSprite_SetSortKey(&ug->base.sprite,
                             (0x7FFFFFFF - ug->base.actor.position.y) + data_ov020_020f6fac[ug->base.spriteIndex]);
        BtlSprite_Render(&ug->base.sprite);
        if (ug->unk_294) {
            BtlSprite_SetPosition(&ug->sprite_204, (s16)(screenX + ug->unk_264), (s16)(screenY + ug->unk_266));
            BtlSprite_SetSortKey(&ug->sprite_204, 0x7FFFFFFE - ug->base.actor.position.y);
            BtlSprite_Render(&ug->sprite_204);
        }
    }
    return 1;
}

static s32 BtlBoss05_UG_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlBoss05_UG* ug = task->data;

    if (ug->unk_294) {
        BtlSprite_Release(&ug->sprite_204);
    }
    BtlEnmAi_ReleaseMainAttackSlot(&ug->base);
    BtlEnmAi_RemoveFromMainList(&ug->base);
    BtlSprite_Release(&ug->base.sprite);
    BtlCollision_Remove(&ug->base.collider);
    DatMgr_ReleaseData(ug->unk_28C);
    return 1;
}

static s32 BtlBoss05_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlBoss05_UG_Init,
        .update     = BtlBoss05_UG_Update,
        .render     = BtlBoss05_UG_Render,
        .cleanup    = BtlBoss05_UG_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}
