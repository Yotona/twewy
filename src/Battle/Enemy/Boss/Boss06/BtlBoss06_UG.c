#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlCollision.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Enemy/Boss/Boss06.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmAnim.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Battle/Tasks/BtlCutIn.h"
#include "Battle/Tasks/BtlPrizeItem.h"
#include "Display.h"
#include "Engine/Core/OamMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include "Engine/File/DatMgr.h"
#include "Engine/Math/Random.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "FixedPoint.h"
#include "SpriteMgr.h"
#include <nitro/fx.h>
#include <nitro/fx/fx_division.h>
#include <nitro/gx/gx_bg.h>
#include <nitro/gx/gx_bgcnt.h>
#include <nitro/math.h>
#include <nitro/mi/cpumem.h>

struct BtlBoss06_UG;

static const u16 data_ov021_020f766c[3] = {0, 8, 16};

static const BattleBgAnimFrame data_ov021_020f774c[3] = {
    {33,  1, 16},
    {34,  1,  8},
    { 0, -1,  0}
};

typedef void (*BtlBoss06UGCallback)(struct BtlBoss06_UG*);

static const BattleBgAnimFrame data_ov021_020f77c0[5] = {
    {11,  1, 16},
    {12,  1, 20},
    {13,  1, 26},
    {14,  1, 14},
    { 0, -1,  0}
};

static BattleShakeStep data_ov021_020f7ea8[3] = {
    { 8, 0,  41472, 20480},
    {11, 0, -14520, -5958},
    {-1, 0,      0,     0},
};

static const u32 data_ov021_020f76a8[3] = {
    0x2000,
    0x3000,
    0x3000,
};

static u16 gBoss06BackdropIndex;

static u16 gBoss06BindShotCount;

static const BattleBgAnimFrame data_ov021_020f77de[5];
static const BattleBgAnimFrame data_ov021_020f77a2[5];
static const BattleBgAnimFrame data_ov021_020f7784[5];

static const BattleBgAnimFrame* data_ov021_020f7e94[5] = {
    NULL, data_ov021_020f7784, data_ov021_020f77a2, data_ov021_020f77c0, data_ov021_020f77de,
};

static const BattleBgAnimFrame data_ov021_020f775e[3] = {
    {19,  1,  8},
    {20,  1, 12},
    { 0, -1,  0}
};

typedef struct BtlBoss06_UG {
    /* 0x000 */ BattleEnemyActor    base;
    /* 0x1C0 */ BattleShake         scriptedMotion;
    /* 0x1D0 */ BattleSprite        sprite_1D0;
    /* 0x230 */ s16                 unk_230;
    /* 0x232 */ s16                 unk_232;
    /* 0x234 */ Data*               unk_234;
    /* 0x238 */ Data*               unk_238;
    /* 0x23C */ void*               unk_23C;
    /* 0x240 */ s32                 unk_240;
    /* 0x244 */ s32                 unk_244;
    /* 0x248 */ BattleBgAnimSlot    spriteSlot;
    /* 0x270 */ BtlBoss06Backdrop   backdrop;
    /* 0x2A4 */ s32                 unk_2A4;
    /* 0x2A8 */ s32                 unk_2A8;
    /* 0x2AC */ s32                 unk_2AC;
    /* 0x2B0 */ s32                 unk_2B0;
    /* 0x2B4 */ u32                 unk_2B4;
    /* 0x2B8 */ BtlBoss06UGCallback unk_2B8;
    /* 0x2BC */ s32                 unk_2BC;
    /* 0x2C0 */ s32                 unk_2C0;
    /* 0x2C4 */ s32                 unk_2C4;
    /* 0x2C8 */ s32                 unk_2C8;
} BtlBoss06_UG; // Size: 0x2CC

static void func_ov021_020f2e24(BtlBoss06_UG* ug);
static void func_ov021_020f2f0c(BtlBoss06_UG* ug);
static void func_ov021_020f338c(BtlBoss06_UG* ug);

static u16 gBoss06PatternIndex;

static const BattleBgAnimFrame data_ov021_020f77de[5] = {
    {15,  1, 26},
    {16,  1, 14},
    {17,  1, 16},
    {18,  1, 20},
    { 0, -1,  0}
};

static s32 gBoss06Scale;

static void func_ov021_020f35c0(BtlBoss06_UG* ug);
static void func_ov021_020f37f4(BtlBoss06_UG* ug);
static void func_ov021_020f39cc(BtlBoss06_UG* ug);
static void func_ov021_020f3d30(BtlBoss06_UG* ug);
static s32  BtlBoss06_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static BattleShakeStep data_ov021_020f7ecc[4] = {
    {10, 0, -4506, -6144},
    {10, 0, -6963, -5325},
    {12, 0, -4792,  1368},
    {-1, 0,     0,     0},
};

static const BattleBgAnimFrame data_ov021_020f7784[5] = {
    {3,  1, 14},
    {4,  1, 16},
    {5,  1, 20},
    {6,  1, 26},
    {0, -1,  0}
};

static u16 data_ov021_020f7e60[6] = {0, 0, 0x3140, 0x1480, 0x47E0, 0};

static const BattleBgAnimFrame data_ov021_020f76e0[3] = {
    {23,  1,  8},
    {24,  1, 12},
    { 0, -1,  0}
};

static const BattleBgAnimFrame data_ov021_020f76f2[3];
static const BattleBgAnimFrame data_ov021_020f7704[3];

static const BattleBgAnimFrame* data_ov021_020f7e6c[5] = {
    NULL, data_ov021_020f775e, data_ov021_020f76e0, data_ov021_020f76f2, data_ov021_020f7704,
};

static u16 gBoss06SfxTimer;

static void func_ov021_020f23e8(void) {
    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 0, 1, 0, 0x4004);
    Display_InitMainBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 2, 1, 1, 0x4204);
    Display_InitMainBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 4, 3, 1, 0x440C);
    g_DisplaySettings.engineState[0].bgSettings[1].priority = 2;
    g_DisplaySettings.engineState[0].bgSettings[2].priority = 2;
    g_DisplaySettings.engineState[0].bgSettings[3].priority = 3;
    g_DisplaySettings.controls[0].layers |= 0xE;
    g_DisplaySettings.engineState[0].windowOutside        = 31;
    g_DisplaySettings.engineState[0].windowOutsideEffects = 0;
    Display_Commit();
}

static void func_ov021_020f24e0(BtlBoss06_UG* ug, void (*callback)(BtlBoss06_UG*)) {
    BtlEnmAi_ResetState(&ug->base);
    ug->unk_2B8 = callback;
    ug->unk_2B4 = 0;
    ug->unk_2AC = 0;
}

static const BattleBgAnimFrame data_ov021_020f76f2[3] = {
    {27,  1,  8},
    {28,  1, 12},
    { 0, -1,  0}
};

static void func_ov021_020f2504(BtlBoss06_UG* ug, s32 index) {
    BtlBoss06UGCallback states[4] = {func_ov021_020f2f0c, func_ov021_020f338c, func_ov021_020f35c0, func_ov021_020f37f4};

    func_ov021_020f24e0(ug, states[index]);
}

static void func_ov021_020f253c(BtlBoss06_UG* ug) {
    switch (gBoss06PatternStep) {
        case 0:
#ifdef REGION_USA
            if (ug->unk_2A8 >= 21500) {
#else
            if (ug->unk_2A8 >= ug->base.actor.maxHp / 4 * 3) {
#endif
                return;
            }
            BtlActSp00_SpawnCutInOnly(&gBattle->specialPool, 0);
            gBoss06PatternStep++;
            break;
        case 1:
            if (BtlEnmMgr_IsSpecialActive()) {
                return;
            }
            func_ov021_020f142c(0);
            gBoss06PatternIndex++;
            gBoss06PatternStep++;
            break;
        case 2:
#ifdef REGION_USA
            if (ug->unk_2A8 >= 18000) {
#else
            if (ug->unk_2A8 >= ug->base.actor.maxHp / 2) {
#endif
                return;
            }
            BtlActSp00_SpawnCutInOnly(&gBattle->specialPool, 2);
            gBoss06PatternStep++;
            break;
        case 3:
            if (BtlEnmMgr_IsSpecialActive()) {
                return;
            }
            func_ov021_020f142c(2);
            gBoss06PatternIndex++;
            gBoss06PatternStep++;
            break;
        case 4:
            BtlEnmAi_PlaySe(&ug->base, SEIDX_KITA_N_BTL_PNC01);
            gBoss06PatternStep++;
            break;
        case 5:
#ifdef REGION_USA
            if (ug->unk_2A8 >= 12000) {
#else
            if (ug->unk_2A8 >= ug->base.actor.maxHp / 4) {
#endif
                return;
            }
            BtlActSp00_SpawnCutInOnly(&gBattle->specialPool, 1);
            gBoss06PatternStep++;
            break;
        case 6:
            if (BtlEnmMgr_IsSpecialActive()) {
                return;
            }
            func_ov021_020f142c(1);
            gBoss06PatternIndex++;
            gBoss06PatternStep++;
            break;
        case 7:
            if (ug->unk_2A8 > 0) {
                return;
            }
            if (gBattle->bossHp > 0) {
                return;
            }
            gBattle->flags |= BATTLE_FLAG_FEAT;
            gBoss06PatternStep++;
            break;
        case 8:
            if (ug->unk_2B8 == func_ov021_020f39cc) {
                return;
            }
            func_ov021_020f24e0(ug, func_ov021_020f39cc);
            break;
        case 9:
            if (ug->unk_2B8 == func_ov021_020f3d30) {
                return;
            }
            func_ov021_020f24e0(ug, func_ov021_020f3d30);
            break;
    }
}

static void func_ov021_020f278c(BtlBoss06_UG* ug, u16 animIndex, s32 playOnce) {
    BattleSpriteDesc* desc = BtlEnmMgr_GetSpriteDesc(&ug->base);

    BtlSprite_Release(&ug->base.sprite);
    BtlEnmMgr_LoadSprite(0, &ug->base.sprite, desc->iden, desc->table, animIndex, 0, (desc->charTiles), 0, 2,
                         data_ov021_020f75b4[animIndex]);
    Sprite_ChangePalette(&ug->base.sprite.sprite, 0, ug->unk_23C, 5, 1);
    ug->base.sprite.basePaletteSource = ug->base.sprite.sprite.unk3C;
    ug->base.sprite.basePalette       = ug->base.sprite.sprite.paletteData;
    if (playOnce & 1) {
        ug->base.sprite.sprite.animationMode = 2;
    } else {
        ug->base.sprite.sprite.animationMode = 1;
    }
}

static s32 gBoss06PhaseStep;

static const BattleBgAnimFrame data_ov021_020f7704[3] = {
    {31,  1,  8},
    {32,  1, 12},
    { 0, -1,  0}
};

static const BtlVec2 data_ov021_020f77fc[5] = {
    { 786432,  393216},
    { 442368,  655360},
    { 131072,  983040},
    {1392640, 1015808},
    {1114112,  622592},
};

static void func_ov021_020f2840(BtlBoss06_UG* ug, s32 animIndex, s32 playOnce) {
    BtlSprite_LoadFromTableNoProto(2, &ug->sprite_1D0, &BtlBoss06_Idens[21], data_ov021_020f75dc, animIndex, 4, 40);
    if (playOnce & 1) {
        ug->sprite_1D0.sprite.animationMode = 2;
    } else {
        ug->sprite_1D0.sprite.animationMode = 1;
    }
}

static void func_ov021_020f28a4(BtlBoss06_UG* ug, s32 animIndex, s32 playOnce) {
    BtlSprite_Release(&ug->sprite_1D0);
    func_ov021_020f2840(ug, animIndex, playOnce);
}

static s32 func_ov021_020f28d0(BtlBoss06_UG* ug) {
    BattleActor* player    = gBattle->player;
    s32          nextState = 2;
    s32          distanceX = ABS(player->position.x - ug->base.actor.position.x);
    s32          distanceY = player->position.y - ug->base.actor.position.y;

    if (distanceX <= 0x2C000) {
        if (ABS(distanceY) <= 0x80000) {
            nextState = 1;
        } else {
            nextState = 0;
        }
    }
    return nextState;
}

static s32 func_ov021_020f2928(BtlBoss06_UG* ug) {
    s32 nextState = 2;
    s32 distanceX =
        (gBattle->player->position.x - ug->base.actor.position.x) - (gBattle->player->position.y - ug->base.actor.position.y);

    distanceX = ABS(distanceX);
    if (distanceX <= 0x2C000) {
        nextState = 0;
    } else if ((gBoss06BindShotCount == 0) && (gBoss06BindMode == 0)) {
        if (RNG_Next(100) < 15) {
            nextState = 3;
            gBoss06BindShotCount++;
        }
    }
    return nextState;
}

static const BattleBgAnimFrame data_ov021_020f7716[3] = {
    {21,  1, 16},
    {22,  1,  8},
    { 0, -1,  0}
};

static s32 gBoss06Phase;

static s32 func_ov021_020f29c0(BtlBoss06_UG* ug) {
    BattleActor* target    = gBattle->player;
    s32          nextState = 2;
    s32          distanceY = target->position.y - ug->base.actor.position.y;

    distanceY = ABS(distanceY);
    if (distanceY <= 0x2C000) {
        nextState = 0;
    } else if ((gBoss06BindShotCount == 0) && (gBoss06BindMode == 0)) {
        if (RNG_Next(100) < 15) {
            nextState = 3;
            gBoss06BindShotCount++;
        }
    }
    return nextState;
}

const TaskHandle Tsk_BtlBoss06_UG = {"Tsk_BtlBoss06_UG", BtlBoss06_UG_RunTask, sizeof(BtlBoss06_UG)};

static void func_ov021_020f2a48(BtlBoss06_UG* ug) {
    s32 nextState; // left unset for unknown sprite indices, as in retail

    switch (ug->base.spriteIndex) {
        default:
            break;
        case 0:
            nextState = func_ov021_020f28d0(ug);
            break;
        case 1:
        case 4:
            nextState = func_ov021_020f2928(ug);
            break;
        case 2:
        case 3:
            nextState = func_ov021_020f29c0(ug);
            break;
    }
    func_ov021_020f2504(ug, nextState);
}

static s32 func_ov021_020f2aa0(s32* targetX, s32* targetY, s32* posX, s32* posY) {
    s32 x     = *targetX - *posX;
    s32 y     = *targetY - *posY;
    u16 angle = FX_Atan2Idx(y, x);

    x = ABS(x);
    if (x < 0x1000) {
        y = ABS(y);
        if (y < 0x1000) {
            return 1;
        }
    }
    *posX += FX_Mul(FX_CosIdx(angle), FX32_ONE);
    *posY += FX_Mul(FX_SinIdx(angle), FX32_ONE);
    return 0;
}

static const BattleBgAnimFrame data_ov021_020f773a[3];
static const BattleBgAnimFrame data_ov021_020f7728[3];

static const BattleBgAnimFrame* data_ov021_020f7e80[5] = {
    NULL, data_ov021_020f7716, data_ov021_020f7728, data_ov021_020f773a, data_ov021_020f774c,
};

static const BattleBgAnimFrame data_ov021_020f773a[3] = {
    {29,  1, 16},
    {30,  1,  8},
    { 0, -1,  0}
};

static const u32 data_ov021_020f76b4[3];

// Nonmatching
static void func_ov021_020f2b74(u16 baseAngle, BtlBoss06ShotUGParams* shot) {
    s32 i;
    s32 speed;
    u16 phase;
    s32 angleStep;
    u16 angle;

    angle = baseAngle + (u16)(RNG_Next(3640) + 0xFFFFF8E4);
    if (RNG_Next(2) == 0) {
        angle += 0x2000;
        angleStep = -0x1000;
    } else {
        angle -= 0x2000;
        angleStep = 0x1000;
    }
    if (gBoss06PatternIndex == 3) {
        u16 roll2   = RNG_Next(3);
        shot->speed = data_ov021_020f76a8[roll2];
        speed       = data_ov021_020f76b4[roll2];
        phase       = data_ov021_020f766c[roll2];
    } else {
        phase       = data_ov021_020f766c[gBoss06PatternIndex];
        speed       = data_ov021_020f76b4[gBoss06PatternIndex];
        shot->speed = data_ov021_020f76a8[gBoss06PatternIndex];
    }
    shot->phase = 0;
    for (i = 0; i < 5; i++) {
        shot->angle = angle;
        EasyTask_CreateTask(&gBattle->mainPool, &Tsk_BtlBoss06_ShotUG, NULL, 0, NULL, shot);
        angle += angleStep;
        shot->speed += speed;
        shot->phase += phase;
    }
}

static s32 func_ov021_020f2cb8(const BtlBoss06Backdrop* backdrop, s16 x, s16 y) {
    s32 distanceY = I2F(y) - backdrop->position.y;
    s32 distanceX = I2F(x) - backdrop->position.x;

    if (FX_Sqrt(FX_Mul(distanceX, distanceX) + FX_Mul(distanceY, distanceY)) < 0x40000) {
        return 1;
    }
    return 0;
}

static s32 func_ov021_020f2d0c(BtlBoss06_UG* ug) {
    if (BtlTouch_IsGesture(2) && func_ov021_020f2cb8(&ug->backdrop, gBattle->touchWork.x, gBattle->touchWork.y)) {
        return 1;
    }
    if (BtlTouch_IsGesture(3) && func_ov021_020f2cb8(&ug->backdrop, gBattle->touchWork.endX, gBattle->touchWork.endY)) {
        return 1;
    }
    if (BtlTouch_IsGesture(6) && func_ov021_020f2cb8(&ug->backdrop, gBattle->touchWork.startX, gBattle->touchWork.startY)) {
        return 1;
    }
    return 0;
}

static void func_ov021_020f2de0(BtlBoss06_UG* ug) {
    if (gBattle->state == 2) {
        func_ov021_020f24e0(ug, func_ov021_020f2e24);
        ug->unk_240 = ug->base.actor.position.x;
        ug->unk_244 = ug->base.actor.position.y;
    }
}

static BattleShakeStep data_ov021_020f7efc[11] = {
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

static const u32 data_ov021_020f76b4[3] = {
    0,
    0xFFFFFC00,
    0xFFFFFA00,
};

static void func_ov021_020f2e24(BtlBoss06_UG* ug) {
    if (ug->unk_2AC == 0) {
        func_ov021_020f278c(ug, ug->base.spriteIndex, 0);
        BtlEnmAnim_SlotSetAnims(&ug->spriteSlot, data_ov021_020f7e94[ug->base.spriteIndex]);
        ug->spriteSlot.flags = (ug->spriteSlot.flags & ~1) | 1;
        ug->unk_2B0          = BtlEnmAi_RollIdleTime(&ug->base);
    }
    func_ov021_020f2aa0(&ug->unk_240, &ug->unk_244, &ug->base.actor.position.x, &ug->base.actor.position.y);
    ug->unk_2AC++;
    if (ug->unk_2AC > ug->unk_2B0) {
        if (BtlEnmAi_RollAttack(&ug->base)) {
            func_ov021_020f2a48(ug);
        } else {
            ug->unk_2AC = 0;
            ug->unk_2B0 = BtlEnmAi_RollIdleTime(&ug->base);
        }
    } else if ((ug->base.spriteIndex == 0) && (gBoss06BindMode == 3)) {
        func_ov021_020f24e0(ug, func_ov021_020f338c);
    }
}

static const VtxXY data_ov021_020f7770[5];

// Nonmatching
static void func_ov021_020f2f0c(BtlBoss06_UG* ug) {
    BtlBoss06ShotUGParams params;
    u16                   variants[5]   = {2, 1, 0, 4, 3};
    u16                   animations[5] = {1, 2, 2, 2, 2};
    u16                   flips[5]      = {0, 1, 1, 0, 0};

    switch (ug->unk_2B4) {
        default:
            break;
        case 0:
            func_ov021_020f278c(ug, ug->base.spriteIndex + 5, 1);
            if (ug->base.spriteIndex == 0) {
                ug->base.actor.position.x -= I2F(11);
                ug->base.actor.position.y -= I2F(15);
                BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov021_020f7ecc);
            }
            BtlEnmAnim_SlotSetAnims(&ug->spriteSlot, data_ov021_020f7e6c[ug->base.spriteIndex]);
            ug->spriteSlot.flags &= ~1;
            ug->unk_2A4 = 0;
            ug->unk_2B4++;
            break;
        case 1:
            if (SpriteMgr_IsAnimationFinished(&ug->base.sprite.sprite)) {
                ug->unk_2C0 = 1;
                ug->unk_230 = data_ov021_020f7770[ug->base.spriteIndex].x;
                ug->unk_232 = data_ov021_020f7770[ug->base.spriteIndex].y;
                func_ov021_020f2840(ug, 0, 0);
                BtlEnmMgr_PlaySe(0, SEIDX_SE_B011_SWORD_BOMB01, ug->base.actor.position.x);
                ug->unk_2B4++;
                gBoss06SfxTimer = 0;
            }
            break;
        case 2:
            gBoss06SfxTimer++;
            if (gBoss06SfxTimer >= 6) {
                BtlEnmMgr_PlaySe(0, SEIDX_SE_B011_SWORD_BOMB01, ug->base.actor.position.x);
                gBoss06SfxTimer = 0;
            }
            if (ug->unk_2AC > 120) {
                ug->unk_230 = 0;
                ug->unk_232 = 0;
                func_ov021_020f28a4(ug, animations[ug->base.spriteIndex], 0);
                BtlSprite_SetFlip(&ug->sprite_1D0, flips[ug->base.spriteIndex]);
                BtlEnmMgr_PlaySe(0, SEIDX_SE_B011_SWORD_BOMB02, ug->base.actor.position.x);
                ug->unk_2B4++;
                gBoss06SfxTimer = 0;
            }
            ug->unk_2AC++;
            break;
        case 3:
            gBoss06SfxTimer++;
            if (gBoss06SfxTimer >= 12) {
                BtlEnmMgr_PlaySe(0, SEIDX_SE_B011_SWORD_BOMB02, ug->base.actor.position.x);
                gBoss06SfxTimer = 0;
            }
            if (ug->unk_2AC > 240) {
                BtlEnmAi_PlaySe(&ug->base, SEIDX_KITA_N_BTL_ATCS03);
                BtlEnmMgr_PlaySe(0, SEIDX_SE_B011_LASER, ug->base.actor.position.x);
                BtlSprite_Release(&ug->sprite_1D0);
                ug->unk_2C0 = 0;
                func_ov021_020f278c(ug, ug->base.spriteIndex + 10, 1);
                if (ug->base.spriteIndex == 0) {
                    BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov021_020f7ea8);
                }
                BtlEnmAnim_SlotSetAnims(&ug->spriteSlot, data_ov021_020f7e80[ug->base.spriteIndex]);
                ug->spriteSlot.flags &= ~1;
                params.position.x = ug->base.actor.position.x + I2F(data_ov021_020f7770[ug->base.spriteIndex].x);
                params.position.y = ug->base.actor.position.y + I2F(data_ov021_020f7770[ug->base.spriteIndex].y) + I2F(32);
                params.position.z = ug->base.actor.position.z - I2F(32);
                params.variant    = variants[ug->base.spriteIndex];
                EasyTask_CreateTask(&gBattle->mainPool, &Tsk_BtlBoss06_ShotUG, NULL, 0, NULL, &params);
                ug->unk_2B4++;
            }
            ug->unk_2AC++;
            break;
        case 4:
            if (SpriteMgr_IsAnimationFinished(&ug->base.sprite.sprite)) {
                BtlEnmAnim_ShakeStop(&ug->scriptedMotion);
                func_ov021_020f24e0(ug, func_ov021_020f2e24);
            }
            break;
    }
    if ((s32)(ug->unk_2B4) <= 3) {
        if (ug->unk_2A4 >= 300) {
            if (ug->unk_2C0) {
                ug->unk_2C0 = 0;
                BtlSprite_Release(&ug->sprite_1D0);
            }
            BtlEnmAnim_ShakeStop(&ug->scriptedMotion);
            func_ov021_020f24e0(ug, func_ov021_020f2e24);
        }
    }
}

static void func_ov021_020f338c(BtlBoss06_UG* ug) {
    s32 value;

    switch (ug->unk_2B4) {
        case 0:
            value = ug->unk_244 - 0x20000;
            if (func_ov021_020f2aa0(&ug->unk_240, &value, &ug->base.actor.position.x, &ug->base.actor.position.y)) {
                ug->unk_2B4++;
            }
            break;
        case 1:
            if (ug->unk_2AC == 0) {
                BtlEnmAi_PlaySe(&ug->base, SEIDX_KITA_N_BTL_FB05);
                func_ov021_020f278c(ug, 15, 1);
                BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov021_020f7efc);
                BtlSprite_SetFlip(&ug->base.sprite, 0);
            }
            ug->unk_2AC++;
            if (SpriteMgr_IsAnimationFinished(&ug->base.sprite.sprite)) {
                BtlEnmAnim_ShakeStop(&ug->scriptedMotion);
                func_ov021_020f24e0(ug, func_ov021_020f2e24);
            }
            break;
    }
    if (ug->unk_2AC == 24) {
        ug->unk_2C0 = 1;
        ug->unk_230 = 0;
        ug->unk_232 = 0;
        BtlEnmMgr_LoadSprite(0, &ug->sprite_1D0, &BtlBoss06_Idens[17], data_ov021_020f7390, 16, 0, 200, 0, 2,
                             (data_ov021_020f75b4)[16]);
        ug->sprite_1D0.sprite.animationMode = 1;
        Sprite_ChangePalette(&ug->sprite_1D0.sprite, 0, ug->unk_23C, 5, 1);
        ug->sprite_1D0.sprite.animationMode = 0;
    }
    if (ug->unk_2AC == 24) {
        BtlEnmMgr_PlaySe(0, SEIDX_SE_B011_KAMITUKI, ug->base.actor.position.x);
    }
    if ((ug->unk_2AC > 24) && (ug->unk_2AC <= 35)) {
        s32 hit = BtlHit_AttackAt(BtlHit_GetAttackInfo(318), &ug->base.actor.baseArgs, ug->base.actor.position.x,
                                  ug->base.actor.position.y + I2F(32), ug->base.actor.position.z);
        if (((u16)(gBoss06BindMode + 0xFFFE) <= 1) && hit) {
            gBoss06BindMode = 4;
        }
    }
    if (ug->unk_2AC == 36) {
        if (ug->unk_2C0) {
            BtlSprite_Release(&ug->sprite_1D0);
        }
    }
}

static const BattleBgAnimFrame data_ov021_020f77a2[5] = {
    { 7,  1, 20},
    { 8,  1, 26},
    { 9,  1, 14},
    {10,  1, 16},
    { 0, -1,  0}
};

static void func_ov021_020f35c0(BtlBoss06_UG* ug) {
    BtlBoss06ShotUGParams params;
    u16                   angles[5] = {0xC000, 0xE000, 0, 0x8000, 0xA000};

    switch (ug->unk_2B4) {
        case 0:
            BtlEnmAi_PlaySe(&ug->base, SEIDX_KITA_N_BTL_ATCS03);
            func_ov021_020f278c(ug, ug->base.spriteIndex + 5, 1);
            if (ug->base.spriteIndex == 0) {
                ug->base.actor.position.x -= I2F(11);
                ug->base.actor.position.y -= I2F(15);
                BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov021_020f7ecc);
            }
            BtlEnmAnim_SlotSetAnims(&ug->spriteSlot, data_ov021_020f7e6c[ug->base.spriteIndex]);
            ug->spriteSlot.flags &= ~1;
            ug->unk_2B4++;
            break;
        case 1:
            if (SpriteMgr_IsAnimationFinished(&ug->base.sprite.sprite)) {
                func_ov021_020f278c(ug, ug->base.spriteIndex + 10, 1);
                if (ug->base.spriteIndex == 0) {
                    BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov021_020f7ea8);
                }
                BtlEnmAnim_SlotSetAnims(&ug->spriteSlot, data_ov021_020f7e80[ug->base.spriteIndex]);
                ug->spriteSlot.flags &= ~1;
                params.position.x = ug->base.actor.position.x + I2F(data_ov021_020f7770[ug->base.spriteIndex].x);
                params.position.y = ug->base.actor.position.y + I2F(data_ov021_020f7770[ug->base.spriteIndex].y) + I2F(32);
                params.position.z = ug->base.actor.position.z - I2F(32);
                params.variant    = 5;
                func_ov021_020f2b74(angles[ug->base.spriteIndex], &params);
                BtlEnmMgr_PlaySe(0, SEIDX_SE_B011_TAMA_HAKI, ug->base.actor.position.x);
                ug->unk_2B4++;
            }
            break;
        case 2:
            if (SpriteMgr_IsAnimationFinished(&ug->base.sprite.sprite)) {
                BtlEnmAnim_ShakeStop(&ug->scriptedMotion);
                func_ov021_020f24e0(ug, func_ov021_020f2e24);
            }
            break;
    }
}

static void func_ov021_020f37f4(BtlBoss06_UG* ug) {
    BattleEnemySpawn params;

    switch (ug->unk_2B4) {
        case 0:
            func_ov021_020f278c(ug, ug->base.spriteIndex + 5, 1);
            BtlEnmAnim_SlotSetAnims(&ug->spriteSlot, data_ov021_020f7e6c[ug->base.spriteIndex]);
            ug->spriteSlot.flags &= ~1;
            ug->unk_2B4++;
            break;
        case 1:
            if (SpriteMgr_IsAnimationFinished(&ug->base.sprite.sprite)) {
                func_ov021_020f278c(ug, ug->base.spriteIndex + 10, 1);
                BtlEnmAnim_SlotSetAnims(&ug->spriteSlot, data_ov021_020f7e80[ug->base.spriteIndex]);
                ug->spriteSlot.flags &= ~1;
                params.group  = 52;
                params.sprite = ug->base.spriteIndex - 1;
                params.x      = ug->base.actor.position.x + I2F(data_ov021_020f7770[ug->base.spriteIndex].x);
                params.y      = ug->base.actor.position.y + I2F(data_ov021_020f7770[ug->base.spriteIndex].y) + I2F(32);
                params.z      = ug->base.actor.position.z - I2F(32);
                EasyTask_CreateTask(&gBattle->mainPool, &Tsk_BtlBoss06_BindShot, NULL, 0, NULL, &params);
                BtlEnmMgr_PlaySe(0, SEIDX_SE_B011_KOUSOKU_DAN01, ug->base.actor.position.x);
                ug->unk_2B4++;
            }
            break;
        case 2:
            if (SpriteMgr_IsAnimationFinished(&ug->base.sprite.sprite)) {
                BtlEnmAnim_ShakeStop(&ug->scriptedMotion);
                gBoss06BindShotCount--;
                func_ov021_020f24e0(ug, func_ov021_020f2e24);
            }
            break;
    }
}

static const VtxXY data_ov021_020f7770[5] = {
    {  0, 44},
    { 20, 24},
    { 20, 24},
    {-20, 24},
    {-20, 24},
};

// Nonmatching
static void func_ov021_020f39cc(BtlBoss06_UG* ug) {
    BattleStage* camera = &gBattle->stages[0];

    if (ug->base.spriteIndex) {
        return;
    }
    switch (ug->unk_2B4) {
        default:
            break;
        case 0:
            if (ug->unk_2C0) {
                BtlSprite_Release(&ug->sprite_1D0);
                ug->unk_2C0 = 0;
            }
            g_DisplaySettings.controls[0].brightness = 16;
            g_DisplaySettings.controls[1].brightness = 16;
            gBattle->flags |= BATTLE_FLAG_SPECIAL;
            BtlEnmMgr_PlaySe(0, SEIDX_SE_B011_DYING_BADGE01, (camera->width / 2) + I2F(96));
#ifdef REGION_USA
            EasyTask_CleanupAllTasks(&gBattle->psychPool);
#endif
            ug->unk_2B4++;
            break;
        case 1:
            if (ug->unk_2AC == 0) {
                (gBattle->player)->position.x = (camera->width / 2) + I2F(96);
                (gBattle->player)->position.y = (camera->height / 2) + I2F(128);
                func_ov021_020f6e18(&ug->backdrop, gBoss06BackdropIndex);
                ug->unk_2BC = 1;
            }
            ug->unk_2AC++;
            if (ug->unk_2AC > 5) {
                g_DisplaySettings.controls[0].brightness = 0;
                g_DisplaySettings.controls[1].brightness = 0;
                ug->unk_2AC                              = 0;
                gBoss06Scale                             = 0x1000;
                ug->unk_2B4++;
            }
            break;
        case 2:
            gBoss06Scale += 0x400;
            func_ov021_020f6ef4(&ug->backdrop, (u32)(gBoss06Scale * 16) >> 0x10);
            if (gBoss06Scale == 0x1F000) {
                ug->unk_2B4++;
            }
            break;
        case 3:
            g_DisplaySettings.controls[0].brightness = 16;
            g_DisplaySettings.controls[1].brightness = 16;
            func_ov021_020f6ef4(&ug->backdrop, 31);
            BtlEnmMgr_PlaySe(0, SEIDX_SE_B011_DYING_BADGE02, (camera->width / 2) + I2F(96));
            ug->unk_2B4++;
            break;
        case 4:
            ug->unk_2AC++;
            if (ug->unk_2AC > 5) {
                g_DisplaySettings.controls[0].brightness = 0;
                g_DisplaySettings.controls[1].brightness = 0;
                gBoss06PhaseStep                         = 0x1000;
                ug->unk_2B4++;
            }
            func_ov021_020f6ef4(&ug->backdrop, 31);
            break;
        case 5:
            if (func_ov021_020f2d0c(ug)) {
                func_ov021_020f70f4(&ug->backdrop, 0);
                BtlEnmMgr_PlaySe(0, SEIDX_SE_B011_DYING_BADGE04, (camera->width / 2) + I2F(96));
                ug->unk_2B4++;
                gBoss06PatternStep = 9;
            } else {
                gBoss06Phase += gBoss06PhaseStep;
                func_ov021_020f70f4(&ug->backdrop, (gBoss06Phase * 16) >> 0x10);
                if (gBoss06Phase == 0x10000) {
                    gBoss06PhaseStep = -0x800;
                }
                if (gBoss06Phase == 0) {
                    BtlEnmMgr_PlaySe(0, SEIDX_SE_B011_DYING_BADGE03, (camera->width / 2) + I2F(96));
                    gBoss06PhaseStep = 0x800;
                }
                func_ov021_020f6ef4(&ug->backdrop, 31);
            }
            break;
    }
    camera->targetX = camera->left + (camera->width / 2);
    camera->targetY = camera->top + (camera->height / 2) + I2F(128);
}

static void func_ov021_020f3d30(BtlBoss06_UG* ug) {
    if (ug->base.spriteIndex == 0) {
        if (ug->unk_2AC == 0) {
            func_ov003_020bb570((BattleNoiseActor*)ug);
            gBattle->flags |= BATTLE_FLAG_SCRIPTED_GOAL_MET;
        }
        func_ov021_020f6ef4(&ug->backdrop, 31);
    }
    ug->unk_2AC++;
}

static void func_ov021_020f3d8c(BtlBoss06_UG* ug) {}

static void func_ov021_020f3d90(BtlBoss06_UG* ug) {
    ug->spriteSlot.flags |= 2;
    if (ug->unk_2C0) {
        ug->unk_2C0 = 0;
        BtlSprite_Release(&ug->sprite_1D0);
    }
    if ((gBattle->flags & BATTLE_FLAG_SPECIAL) == 0) {
        BtlSprite_SetFlip(&ug->base.sprite, 0);
        func_ov021_020f24e0(ug, func_ov021_020f2e24);
        ug->spriteSlot.flags &= ~2;
    }
}

static s32 BtlBoss06_UG_Init(TaskPool* pool, Task* task, void* args) {
    BattleEnemySpawn spawn;
    BtlBoss06_UG*    ug;
    Data*            data;
    Data*            data2;
    s32              i;

    ug = task->data;
    func_ov021_020f23e8();
    MI_CpuSet(ug, 0, sizeof(*ug));
    gBoss06BindShotCount = 0;
    BtlEnmMgr_InitActor(&ug->base, args);
    BattleSpriteDesc* desc = BtlEnmMgr_GetSpriteDesc(&ug->base);
    ug->unk_2BC            = 0;
    ug->unk_2C4            = 1;
    ug->unk_2C8            = 1;
    BtlEnmAnim_ShakeStop(&ug->scriptedMotion);
    ug->unk_2A4 = 0;
    ug->unk_2A8 = ug->base.actor.currentHp;
    if (BinMgr_FindById(&BtlBoss06_Idens[18]) == NULL) {
        data = DatMgr_LoadRawData(2, NULL, 0, &BtlBoss06_Idens[18]);
    } else {
        data = DatMgr_LoadUncompressedBin(2, &BtlBoss06_Idens[18]);
    }
    ug->unk_238 = data;
    ug->unk_23C = Data_GetPackEntryData(data, 1);
    if (ug->base.spriteIndex == 0) {
        if (BinMgr_FindById(&BtlBoss06_Idens[21]) == NULL) {
            data2 = DatMgr_LoadRawData(2, NULL, 0, &BtlBoss06_Idens[21]);
        } else {
            data2 = DatMgr_LoadUncompressedBin(2, &BtlBoss06_Idens[21]);
        }
        ug->unk_234    = data2;
        ug->base.homeX = ug->base.actor.position.x = I2F(192);
        ug->base.homeY = ug->base.actor.position.y = I2F(96);
        ug->base.homeZ = ug->base.actor.position.z = 0;
        BtlEnmMgr_LoadSprite(0, &ug->base.sprite, desc->iden, desc->table, desc->entry, 0, (desc->charTiles), 0, 2,
                             data_ov021_020f75b4[desc->entry]);
        ug->base.sprite.sprite.animationMode = 1;
        Sprite_ChangePalette(&ug->base.sprite.sprite, 0, ug->unk_23C, 5, 1);
        ug->base.sprite.basePaletteSource = ug->base.sprite.sprite.unk3C;
        ug->base.sprite.basePalette       = ug->base.sprite.sprite.paletteData;
        for (i = 1; i <= 4; i++) {
            spawn.group  = ug->base.group;
            spawn.sprite = i;
            spawn.flags  = (spawn.flags & ~1) | 1;
            spawn.x      = data_ov021_020f77fc[i].x;
            spawn.y      = data_ov021_020f77fc[i].y;
            spawn.z      = 0;
            BtlEnmMgr_SpawnPair(&Tsk_BtlBoss06_UG, NULL, &spawn, NULL);
        }
        gBattle->goal = 2;
        gBattle->flags |= BATTLE_FLAG_SCRIPTED_END;
        gBoss06PatternStep  = 0;
        gBoss06BindMode     = 0;
        gBoss06PatternIndex = 0;
    } else {
        BtlEnmMgr_LoadSprite(0, &ug->base.sprite, desc->iden, desc->table, desc->entry, 0, (desc->charTiles), 0, 2,
                             data_ov021_020f75b4[desc->entry]);
        ug->base.sprite.sprite.animationMode = 1;
        Sprite_ChangePalette(&ug->base.sprite.sprite, 0, ug->unk_23C, 5, 1);
        ug->base.sprite.basePaletteSource = ug->base.sprite.sprite.unk3C;
        ug->base.sprite.basePalette       = ug->base.sprite.sprite.paletteData;
        BtlEnmAnim_SlotInit(&ug->spriteSlot, &BtlBoss06_Idens[16], data_ov021_020f7e94[ug->base.spriteIndex],
                            &((u8*)G2_GetBG1CharPtr())[data_ov021_020f7e60[ug->base.spriteIndex]], 1, 0);
    }
    BtlEnmAi_AddToMainList(&ug->base);
    BattleEnemyParams* params = BtlEnmMgr_GetParams(&ug->base);
    BtlCollision_Add(&ug->base.collider, 1, params->collisionRadius, params->collisionHeight);
    BtlEnmMgr_SpawnBossBar(&ug->base.actor);
    ug->base.actor.flags |= 0x8000000;
    func_ov021_020f24e0(ug, func_ov021_020f2de0);
    return 1;
}

static s32 BtlBoss06_UG_Update(TaskPool* pool, Task* task, void* args) {
    BtlBoss06_UG* ug = task->data;

    switch (BtlActor_PopPendingCommand(&ug->base.actor)) {
        default:
            break;
        case 1:
        case 2:
            ug->unk_2A4 += ug->unk_2A8 - ug->base.actor.currentHp;
            break;
        case 3:
            BtlCollision_SetDisabled(&ug->base.collider, 1);
            func_ov021_020f24e0(ug, func_ov021_020f3d8c);
            break;
        case 6:
            func_ov021_020f24e0(ug, func_ov021_020f3d90);
            break;
        case 4:
        case 5:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
            break;
    }
    func_ov021_020f253c(ug);
    if (ug->unk_2B8 != NULL) {
        ug->unk_2B8(ug);
    }
    ug->unk_2A8 = gBattle->bossHp;
    if (ug->base.spriteIndex) {
        BtlEnmAnim_SlotUpdate(&ug->spriteSlot);
    }
    BtlEnmAnim_ShakeApply(&ug->scriptedMotion, &ug->base.actor);
    BtlEnmAnim_ShakeUpdate(&ug->scriptedMotion);
    BtlSprite_Update(&ug->base.sprite);
    if (ug->unk_2C0) {
        BtlSprite_Update(&ug->sprite_1D0);
    }
    BtlCollision_SetPosition(&ug->base.collider, ug->base.actor.position.x, ug->base.actor.position.y,
                             ug->base.actor.position.z);
    return ug->unk_2C8;
}

static s32 BtlBoss06_UG_Render(TaskPool* pool, Task* task, void* args) {
    BtlBoss06_UG* ug      = task->data;
    s32           screenX = BtlStage_ToScreenX(0, ug->base.actor.position.x);
    s32           screenY = BtlStage_ToScreenY(0, ug->base.actor.position.y, ug->base.actor.position.z);

    if (ug->base.actor.flags & 0x1000) {
        ug->base.actor.flags         = ug->base.actor.flags & ~0x1000;
        ug->base.sprite.paletteTimer = 12;
        ug->base.sprite.flags |= 0x1000;
        BtlSprite_SetPaletteMode(&ug->base.sprite, 2);
    }
    BtlSprite_SetPosition(&ug->base.sprite, screenX, screenY);
    ug->base.actor.screenX = screenX;
    ug->base.actor.screenY = screenY;
    BtlSprite_SetSortKey(&ug->base.sprite, 1);
    BtlSprite_Render(&ug->base.sprite);
    if (ug->base.spriteIndex && (BtlEnmMgr_IsSpecialActive() == 0)) {
        if (ug->base.sprite.paletteMode == 2) {
            func_ov021_020f4d94(ug->base.spriteIndex - 1);
        } else {
            func_ov021_020f4e94(ug->base.spriteIndex - 1);
        }
    }
    if (ug->unk_2C0) {
        BtlSprite_SetPosition(&ug->sprite_1D0, (s16)(screenX + ug->unk_230), (s16)(screenY + ug->unk_232));
        BtlSprite_SetSortKey(&ug->sprite_1D0, 500);
        BtlSprite_Render(&ug->sprite_1D0);
    }
    return 1;
}

static s32 BtlBoss06_UG_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlBoss06_UG* ug = task->data;

    if (ug->unk_2C0) {
        BtlSprite_Release(&ug->sprite_1D0);
    }
    if (ug->base.spriteIndex == 0) {
        DatMgr_ReleaseData(ug->unk_234);
        if (ug->unk_2BC) {
            func_ov021_020f72c8(&ug->backdrop);
        }
    } else {
        BtlEnmAnim_SlotRelease(&ug->spriteSlot);
    }
    BtlEnmAi_RemoveFromMainList(&ug->base);
    BtlEnmAi_ResetPalette((BattleNoiseActor*)ug);
    BtlSprite_Release(&ug->base.sprite);
    BtlCollision_Remove(&ug->base.collider);
    DatMgr_ReleaseData(ug->unk_238);
    return 1;
}

static const BattleBgAnimFrame data_ov021_020f7728[3] = {
    {25,  1, 16},
    {26,  1,  8},
    { 0, -1,  0}
};

static s32 BtlBoss06_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlBoss06_UG_Init,
        .update     = BtlBoss06_UG_Update,
        .render     = BtlBoss06_UG_Render,
        .cleanup    = BtlBoss06_UG_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}
