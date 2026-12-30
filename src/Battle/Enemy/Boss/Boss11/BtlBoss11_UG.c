#include "Battle/BattleRegion.h"
#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlCollision.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss11.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "Engine/Resources/TexVram.h"
#include "Engine/Sound/SndMgr.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "FixedPoint.h"
#include "SpriteMgr.h"
#include <nitro/fx.h>
#include <nitro/fx/fx_division.h>
#include <nitro/math.h>
#include <nitro/mi/cpumem.h>

struct BtlBoss11_UG;

typedef void (*BtlBoss11UGCallback)(struct BtlBoss11_UG*);

typedef struct BtlBoss11_UG {
    /* 0x000 */ BattleNoiseActor    base;
    /* 0x1F8 */ s16                 unk_1F8;
    /* 0x1FA */ s16                 unk_1FA;
    /* 0x1FC */ s16                 unk_1FC;
    /* 0x1FE */ u8                  unk_1FE[2];
    /* 0x200 */ BtlBoss11UGCallback unk_200;
    /* 0x204 */ s32                 unk_204;
    /* 0x208 */ s32                 unk_208;
    /* 0x20C */ s32                 unk_20C;
    /* 0x210 */ u8                  unk_210[4];
    /* 0x214 */ s32                 unk_214;
    /* 0x218 */ s32                 unk_218;
    /* 0x21C */ u8                  unk_21C[4];
    /* 0x220 */ s32                 unk_220;
    /* 0x224 */ s32                 unk_224;
    /* 0x228 */ s32                 unk_228;
    /* 0x22C */ s32                 unk_22C;
    /* 0x230 */ union {
        s32 arcPhase;
        struct {
            u16 arcAngle;
            u16 arcPhaseHigh;
        };
    };
    /* 0x234 */ u32 shotTaskIds[2];
    /* 0x23C */ Vec shotPositions[2];
    /* 0x254 */ u8  unk_254;
    /* 0x255 */ u8  unk_255;
    /* 0x256 */ s16 unk_256;
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ s32 unk_25C;
} BtlBoss11_UG; // Size: 0x260

static void func_ov023_020f13dc(BtlBoss11_UG* ug);
static void func_ov023_020f146c(BtlBoss11_UG* ug);
static void func_ov023_020f14d4(BtlBoss11_UG* ug);
static void func_ov023_020f1c18(BtlBoss11_UG* ug);
static void func_ov023_020f1e8c(BtlBoss11_UG* ug);
static void func_ov023_020f21d8(BtlBoss11_UG* ug);
static void func_ov023_020f2534(BtlBoss11_UG* ug);
static void func_ov023_020f2818(BtlBoss11_UG* ug);
static void func_ov023_020f2b28(BtlBoss11_UG* ug);
static s32  BtlBoss11_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static void func_ov023_020f1080(BtlBoss11_UG* ug, s32* posX, s32* posY) {
    BattleActor* mainActor = gBattle->player;

    *posX = mainActor->position.x;
    *posY = mainActor->position.y;
    if (mainActor->position.x < ug->base.base.actor.position.x) {
        *posX -= 0x28000;
    } else {
        *posX += 0x28000;
    }
    BtlStage_ClampToFloor(posX, posY, I2F(ug->base.base.actor.radius), I2F(ug->base.base.actor.radius / 2));
}

static void func_ov023_020f10e8(BtlBoss11_UG* ug, s32* roll, s32* roll2) {
    BattleStage* camera = &gBattle->stages[0];

    *roll  = I2F(RNG_Next(F2I(camera->width) + 1));
    *roll2 = I2F(RNG_Next(F2I(camera->height) + 1));
    BtlStage_ClampToFloor(roll, roll2, I2F(ug->base.base.actor.radius), I2F(ug->base.base.actor.radius / 2));
}

static void func_ov023_020f1160(BtlBoss11_UG* ug) {
    if (ug->unk_25C == 0) {
        if ((gBattle->bossDamageByPartner + gBattle->bossDamageByPlayer) >= (gBattle->bossMaxHp * 3) / 4) {
            ug->unk_25C = 1;
            BtlEnmAi_PlaySe(&ug->base.base, SEIDX_KITA_BTL_PNC01);
        }
    }
}

static void func_ov023_020f11bc(BtlBoss11_UG* ug, void (*callback)(BtlBoss11_UG*)) {
    BtlEnmMgr_ResetNoise(&ug->base);
    ug->unk_200 = callback;
    ug->unk_1FC = 0;
    ug->unk_1F8 = 0;
}

static void func_ov023_020f11e4(BtlBoss11_UG* ug) {
    if (BtlEnmAi_UpdateEntrance(&ug->base.base) == 0) {
        func_ov023_020f11bc(ug, func_ov023_020f13dc);
    }
}

static void func_ov023_020f120c(BtlBoss11_UG* ug) {
    BattleActor* mainActor  = gBattle->player;
    s32          stageWidth = gBattle->stages[0].width + ((u32)gBattle->stages[0].width >> 0x1F);
    s32          distanceX  = ug->base.base.actor.position.x - (stageWidth >> 1);

    distanceX  = ABS(distanceX);
    s32 chance = FX_Divide(distanceX, stageWidth >> 1) * 100;
    if (RNG_Next(100) < F2I(chance)) {
        if (RNG_Next(2)) {
            func_ov023_020f11bc(ug, func_ov023_020f1c18);
        } else {
            func_ov023_020f11bc(ug, func_ov023_020f1e8c);
        }
    } else if (EasyTask_ValidateTaskId(&gBattle->mainPool, &ug->shotTaskIds[0]) ||
               EasyTask_ValidateTaskId(&gBattle->mainPool, &ug->shotTaskIds[1]))
    {
        func_ov023_020f11bc(ug, func_ov023_020f21d8);
    } else if (RNG_Next(2)) {
        func_ov023_020f11bc(ug, func_ov023_020f21d8);
    } else {
        func_ov023_020f11bc(ug, func_ov023_020f2534);
    }
    if (RNG_Next(2)) {
        if (ABS(ug->base.base.actor.position.x - mainActor->position.x) < I2F(128)) {
            if (ABS(ug->base.base.actor.position.y - mainActor->position.y) < I2F(32)) {
                func_ov023_020f11bc(ug, func_ov023_020f2818);
            } else {
                func_ov023_020f11bc(ug, func_ov023_020f2b28);
            }
        }
    }
}

static void func_ov023_020f1370(BtlBoss11_UG* ug) {
    if ((s32)RNG_Next(100) < 70) {
        if (RNG_Next(2)) {
            func_ov023_020f1080(ug, &ug->unk_220, &ug->unk_224);
        } else {
            func_ov023_020f10e8(ug, &ug->unk_220, &ug->unk_224);
        }
        func_ov023_020f11bc(ug, func_ov023_020f14d4);
    } else {
        func_ov023_020f11bc(ug, func_ov023_020f146c);
    }
}

static void func_ov023_020f13dc(BtlBoss11_UG* ug) {
    if (ug->unk_1F8 == 0) {
        BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 0, 0);
        ug->unk_1FA = BtlEnmAi_RollIdleTime(&ug->base.base);
    }
    if (ug->unk_1F8 > ug->unk_1FA) {
        if (BtlEnmAi_RollAttack(&ug->base.base) && BtlEnmAi_ClaimMainAttackSlot(ug)) {
            func_ov023_020f120c(ug);
        } else {
            func_ov023_020f1370(ug);
        }
    } else {
        ug->unk_1F8++;
    }
}

static void func_ov023_020f146c(BtlBoss11_UG* ug) {
    if (ug->unk_1F8 == 0) {
        BtlEnmAi_PlaySe(&ug->base.base, SEIDX_SE_B009_MOVE);
    }
    if (BtlEnmMgr_UpdateDash(&ug->base, 1, 0x4000, 0x800) == 0) {
        func_ov023_020f11bc(ug, func_ov023_020f13dc);
    } else {
        ug->unk_1F8++;
    }
}

static void func_ov023_020f14d4(BtlBoss11_UG* ug) {
    s32          posY;
    BattleStage* camera = &gBattle->stages[0];

    switch (ug->unk_1FC) {
        case 0:
            if (ug->unk_1F8 == 0) {
                BtlEnmAi_FacePlayer(&ug->base.base);
                if (ug->base.base.actor.position.x < ug->unk_220) {
                    if (ug->base.base.actor.isFlipped == 0) {
                        BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 4, 1);
                    } else {
                        BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 1, 1);
                    }
                } else if (ug->base.base.actor.isFlipped == 0) {
                    BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 1, 1);
                } else {
                    BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 4, 1);
                }
                ug->unk_214  = ug->base.base.actor.position.x;
                ug->unk_218  = ug->base.base.actor.position.y;
                ug->unk_1FA  = 60;
                ug->unk_22C  = 0x30000;
                ug->arcAngle = 0;
                BtlEnmAi_PlaySe(&ug->base.base, SEIDX_SE_B009_MOVE);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.base.sprite.sprite)) {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            } else {
                ug->unk_1F8++;
            }
            break;
        case 1:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 2, 0);
                ug->unk_1F8 = ug->unk_1FA;
            }
            if (ug->unk_1F8 > 0) {
                func_020265d4(&ug->base.base.actor.position.x, ug->unk_220, ug->unk_1F8);
                func_020265d4(&ug->arcPhase, 0x5B00, ug->unk_1F8);
                if (ug->unk_218 < (camera->height / 2)) {
                    posY = ug->unk_218 + (FX_SinIdx(ug->arcAngle) * 48);
                } else {
                    posY = ug->unk_218 - (FX_SinIdx(ug->arcAngle) * 48);
                }
                ug->base.base.actor.position.y = posY;
                ug->unk_1F8--;
            }
            BtlEnmAi_FacePlayer(&ug->base.base);
            if (ug->base.base.actor.position.x < ug->unk_220) {
                if (ug->base.base.actor.isFlipped == 0) {
                    BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 5, 0);
                } else {
                    BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 2, 0);
                }
            } else {
                if (ug->base.base.actor.isFlipped == 0) {
                    BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 2, 0);
                } else {
                    BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 5, 0);
                }
            }
            if (ug->unk_1F8 <= 0) {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            }
            break;
        case 2:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, ug->base.base.sprite.animTableIndex + 1, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.base.sprite.sprite)) {
                func_ov023_020f11bc(ug, func_ov023_020f13dc);
            } else {
                ug->unk_1F8++;
            }
            break;
    }
}

static void func_ov023_020f17c4(BtlBoss11_UG* ug) {
    s32          ratio;
    s32          ratio2;
    s32          distanceX;
    s32          distanceY;
    BattleActor* mainActor = gBattle->player;

    switch (ug->unk_1FC) {
        default:
            break;
        case 0:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 1, 1);
                BtlEnmAi_FacePlayer(&ug->base.base);
                BtlEnmAi_PlaySe(&ug->base.base, SEIDX_SE_B009_MOVE);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.base.sprite.sprite)) {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            } else {
                ug->unk_1F8++;
            }
            break;
        case 1:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 2, 0);
            }
            BtlEnmAi_FacePlayer(&ug->base.base);
            ug->unk_220 = mainActor->position.x;
            ug->unk_224 = mainActor->position.y;
            ug->unk_228 = 0;
            if (ug->base.base.actor.position.x < mainActor->position.x) {
                ug->unk_220 -= 0x28000;
            } else {
                ug->unk_220 += 0x28000;
            }
            distanceX   = ABS(ug->base.base.actor.position.x - ug->unk_220);
            distanceY   = ABS(ug->base.base.actor.position.y - ug->unk_224);
            ratio       = FX_Divide(distanceX, distanceX + distanceY);
            ug->unk_208 = FX_Mul(ug->unk_258, ratio);
            ratio2      = FX_Divide(distanceY, distanceX + distanceY);
            ug->unk_20C = FX_Mul(ug->unk_258, ratio2);
            if (ug->unk_220 < ug->base.base.actor.position.x) {
                ug->unk_208 = 0 - ug->unk_208;
            }
            if (ug->unk_224 < ug->base.base.actor.position.y) {
                ug->unk_20C = 0 - ug->unk_20C;
            }
            ug->base.base.actor.position.x += ug->unk_208;
            ug->base.base.actor.position.y += ug->unk_20C;
            if ((ABS(ug->base.base.actor.position.x - mainActor->position.x) < I2F(80)) && (distanceY < ug->unk_258)) {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            } else {
                if (ug->unk_1F8 <= 300) {
                    ug->unk_1F8++;
                } else {
                    ug->unk_1F8 = 0;
                    ug->unk_1FC += 2;
                }
            }
            break;
        case 2:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 3, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.base.sprite.sprite)) {
                BtlEnmAi_FacePlayer(&ug->base.base);
                func_ov023_020f11bc(ug, func_ov023_020f2818);
            } else {
                ug->unk_1F8++;
            }
            break;
        case 3:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 3, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.base.sprite.sprite)) {
                BtlEnmAi_FacePlayer(&ug->base.base);
                func_ov023_020f11bc(ug, func_ov023_020f13dc);
            } else {
                ug->unk_1F8++;
            }
            break;
    }
}

static void func_ov023_020f1aac(BtlBoss11_UG* ug) {
    BattleEnemyShotSource        shot1;
    BattleEnemyShotSource        shot0;
    BattleEnemyShotRootLaserArgs generator;
    BattleStage*                 camera = &gBattle->stages[0];

    func_ov003_020cc834(&shot1, &ug->base, data_ov023_020f79a4[0], 275);
    func_ov003_020cc834(&shot0, &ug->base, NULL, 275);
    if (ug->base.base.actor.isFlipped == 0) {
        shot1.core.position.x -= I2F(36);
    } else {
        shot1.core.position.x += I2F(36);
    }
    shot1.core.position.z -= I2F(51);
    if (ug->base.base.actor.isFlipped == 0) {
        shot0.core.position.x -= I2F(36);
    } else {
        shot0.core.position.x += I2F(36);
    }
    shot0.core.position.z -= I2F(51);
    shot0.animationMode      = 1;
    shot1.sound              = 785;
    generator.source         = &shot1;
    generator.ownerAnimation = 1;
    generator.childSource    = &shot0;
    generator.childAnimation = 2;
    generator.kind           = 0;
    generator.animation      = -1;
    generator.spacing        = 8;
    s16 horizontalMin        = (u16)(F2I(camera->width) / generator.spacing);
    generator.horizontalMin  = horizontalMin;
    generator.horizontalMax  = horizontalMin;
    generator.verticalMin    = 1;
    generator.verticalMax    = 1;
    generator.speed          = 0x5000;
    generator.delay          = 0;
    generator.length         = 5;
    generator.override       = 0;
    generator.sound          = 782;
    generator.sound2         = 1388;
    func_ov003_020d1538(&generator);
}

static void func_ov023_020f1c18(BtlBoss11_UG* ug) {
    switch (ug->unk_1FC) {
        case 0:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 12, 1);
                BtlEnmAi_FacePlayer(&ug->base.base);
            }
            if (ug->unk_1F8 == 16) {
                BtlEnmAi_PlaySe(&ug->base.base, SEIDX_KITA_BTL_ATCS01);
            }
            if (ug->unk_1F8 == 36) {
                BtlEnmAi_PlaySe(&ug->base.base, SEIDX_SE_B009_SHOT_LAZER);
                BtlEnmAi_PlaySe(&ug->base.base, SEIDX_SE_B009_ROOTLAZER02);
                func_ov023_020f1aac(ug);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.base.sprite.sprite)) {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            } else {
                ug->unk_1F8++;
            }
            break;
        case 1:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 13, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.base.sprite.sprite)) {
                func_ov023_020f11bc(ug, func_ov023_020f13dc);
            } else {
                ug->unk_1F8++;
            }
            break;
    }
}

static void func_ov023_020f1d44(BtlBoss11_UG* ug, s32 delay, u16 override) {
    BattleEnemyShotSource        shot1;
    BattleEnemyShotSource        shot0;
    BattleEnemyShotRootLaserArgs generator;

    func_ov003_020cc834(&shot1, &ug->base, data_ov023_020f79a4[0], 275);
    func_ov003_020cc834(&shot0, &ug->base, data_ov023_020f79a4[0], 275);
    if (ug->base.base.actor.isFlipped == 0) {
        shot1.core.position.x -= I2F(36);
    } else {
        shot1.core.position.x += I2F(36);
    }
    shot1.core.position.z -= I2F(51);
    if (ug->base.base.actor.isFlipped == 0) {
        shot0.core.position.x -= I2F(36);
    } else {
        shot0.core.position.x += I2F(36);
    }
    shot0.core.position.z -= I2F(51);
    shot0.animationMode      = 1;
    shot1.sound              = 785;
    shot0.sound              = 783;
    generator.source         = &shot1;
    generator.ownerAnimation = 1;
    generator.childSource    = &shot0;
    generator.childAnimation = 2;
    generator.kind           = 0;
    generator.animation      = 3;
    generator.spacing        = 8;
    generator.horizontalMin  = 5;
    generator.horizontalMax  = 8;
    generator.verticalMin    = 4;
    generator.verticalMax    = 9;
    generator.speed          = 0x5000;
    generator.delay          = delay;
    generator.length         = 5;
    generator.override       = override;
    generator.sound          = 1388;
    generator.sound2         = 784;
    func_ov003_020d1538(&generator);
}

static void func_ov023_020f1e8c(BtlBoss11_UG* ug) {
    switch (ug->unk_1FC) {
        default:
            break;
        case 0:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 10, 1);
                BtlEnmAi_FacePlayer(&ug->base.base);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.base.sprite.sprite)) {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            } else {
                ug->unk_1F8++;
            }
            break;
        case 1:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 11, 0);
                ug->unk_255 = RNG_Next(2) + 1;
                ug->unk_1FA = (u8)(ug->unk_255 * 34);
                if (data_ov023_020f7c60) {
                    func_ov023_020f1d44(ug, ug->unk_256, (s16)(ug->unk_255 - 1));
                } else {
                    func_ov023_020f1d44(ug, ug->unk_1FA + 36, (s16)(ug->unk_255 - 1));
                }
            }
            if ((ug->unk_255 == 2) && (ug->unk_1F8 == 34)) {
                if (data_ov023_020f7c60) {
                    func_ov023_020f1d44(ug, ug->unk_256, 2);
                } else {
                    func_ov023_020f1d44(ug, 70, 2);
                }
            }
            if (ug->unk_1F8 <= ug->unk_1FA) {
                ug->unk_1F8++;
            } else {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            }
            break;
        case 2:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 12, 1);
            }
            if (ug->unk_1F8 == 16) {
                BtlEnmAi_PlaySe(&ug->base.base, SEIDX_KITA_BTL_ATCS01);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.base.sprite.sprite)) {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            } else {
                ug->unk_1F8++;
            }
            break;
        case 3:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 13, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.base.sprite.sprite)) {
                if (data_ov023_020f7c60) {
                    ug->unk_258 = 0x8000;
                    func_ov023_020f11bc(ug, func_ov023_020f17c4);
                } else {
                    func_ov023_020f11bc(ug, func_ov023_020f13dc);
                }
            } else {
                ug->unk_1F8++;
            }
            break;
    }
}

static void func_ov023_020f213c(BtlBoss11_UG* ug, const Vec* position) {
    BattleEnemyShotSource shot;

    func_ov003_020cc834(&shot, &ug->base, data_ov023_020f79a4[1], 276);
    shot.core.flags |= 0x44;
    shot.core.timer      = 300;
    shot.core.position.x = position->x;
    shot.core.position.y = position->y;
    shot.core.position.z = position->z;
    shot.sound           = 780;
    func_ov003_020d33f0(&shot, 0x2000, 0, 3584, 4, 10, 6, 3072);
}

static void func_ov023_020f21d8(BtlBoss11_UG* ug) {
    Vec position;

    switch (ug->unk_1FC) {
        default:
            break;
        case 0:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 14, 1);
                if (data_ov023_020f7c60) {
                    if ((ug->unk_254 % 2)) {
                        BtlEnmAi_TurnAround(&ug->base.base);
                    }
                } else {
                    BtlEnmAi_FacePlayer(&ug->base.base);
                }
                BtlEnmAi_PlaySe(&ug->base.base, SEIDX_SE_B009_WIND_MILL01);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.base.sprite.sprite)) {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            } else {
                ug->unk_1F8++;
            }
            break;
        case 1:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 15, 1);
                ug->unk_1FA = 10;
            }
            if (ug->unk_1F8 <= ug->unk_1FA) {
                ug->unk_1F8++;
            } else {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            }
            break;
        case 2:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 16, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.base.sprite.sprite)) {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            } else {
                ug->unk_1F8++;
            }
            break;
        case 3:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 17, 0);
                if (data_ov023_020f7c60) {
                    ug->unk_1FA = 6;
                } else {
                    ug->unk_1FA = 50;
                }
                if (ug->base.base.actor.isFlipped == 0) {
                    position.x = ug->base.base.actor.position.x - I2F(48);
                } else {
                    position.x = ug->base.base.actor.position.x + I2F(48);
                }
                position.y = ug->base.base.actor.position.y;
                position.z = -I2F(48);
                if (data_ov023_020f7c60) {
                    ug->shotPositions[ug->unk_254] = position;
                    ug->unk_254++;
                } else {
                    func_ov023_020f213c(ug, &position);
                }
                if (SndMgr_IsSEPlaying(SEIDX_KITA_BTL_ATCM03) == 0) {
                    BtlEnmAi_PlaySe(&ug->base.base, SEIDX_KITA_BTL_ATCM03);
                }
            }
            if (ug->unk_1F8 <= ug->unk_1FA) {
                ug->unk_1F8++;
            } else {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            }
            break;
        case 4:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 18, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.base.sprite.sprite)) {
                if (data_ov023_020f7c60) {
                    if (ug->unk_254 < 2) {
                        func_ov023_020f11bc(ug, func_ov023_020f21d8);
                    } else {
                        ug->unk_258 = 0x6000;
                        func_ov023_020f11bc(ug, func_ov023_020f17c4);
                    }
                } else {
                    func_ov023_020f11bc(ug, func_ov023_020f13dc);
                }
            } else {
                ug->unk_1F8++;
            }
            break;
    }
}

static void func_ov023_020f2534(BtlBoss11_UG* ug) {
    BattleEnemyShotSource shot1;
    BattleEnemyShotSource shot0;

    switch (ug->unk_1FC) {
        default:
            break;
        case 0:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 19, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.base.sprite.sprite)) {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            } else {
                ug->unk_1F8++;
            }
            break;
        case 1:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 20, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.base.sprite.sprite)) {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            } else {
                ug->unk_1F8++;
            }
            break;
        case 2:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 21, 0);
                ug->unk_1FA = 60;
                func_ov003_020cc834(&shot1, &ug->base, data_ov023_020f79a4[2], 277);
                shot1.core.flags &= ~1;
                shot1.core.position.z -= I2F(32);
                shot1.sound = 773;
                func_ov003_020cc834(&shot0, &ug->base, data_ov023_020f79a4[3], 277);
                shot0.core.flags |= 0x44;
                shot0.animation  = 1;
                shot0.core.timer = 300;
                shot0.sound      = 774;
                ug->shotTaskIds[0] =
                    func_ov003_020cec78(&shot1, 0, 0x3000, 251, &shot0, 0x4000, 3584, 0x1800, 25, 600, 0x1000);
                ug->shotTaskIds[1] =
                    func_ov003_020cec78(&shot1, 0x8000, 0x3000, 251, &shot0, 0xC000, 0xF1FF, 0x1800, 25, 600, 0x1000);
                BtlEnmAi_PlaySe(&ug->base.base, SEIDX_KITA_BTL_ATCM02);
            }
            if (ug->unk_1F8 <= ug->unk_1FA) {
                ug->unk_1F8++;
            } else {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            }
            break;
        case 3:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 22, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.base.sprite.sprite)) {
                func_ov023_020f11bc(ug, func_ov023_020f13dc);
            } else {
                ug->unk_1F8++;
            }
            break;
    }
}

static void func_ov023_020f2818(BtlBoss11_UG* ug) {
    switch (ug->unk_1FC) {
        default:
            break;
        case 0:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 28, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.base.sprite.sprite)) {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            } else {
                ug->unk_1F8++;
            }
            break;
        case 1:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 29, 1);
                BtlEnmAi_PlaySe(&ug->base.base, SEIDX_KITA_BTL_FB06);
                ug->unk_1FA = 30;
            }
            if (ug->unk_1F8 <= ug->unk_1FA) {
                ug->unk_1F8++;
            } else {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            }
            break;
        case 2:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 30, 1);
                BtlEnmAi_PlaySe(&ug->base.base, SEIDX_SE_B009_HEBI_DASHI01);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.base.sprite.sprite)) {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            } else {
                ug->unk_1F8++;
            }
            break;
        case 3:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 31, 1);
            }
            if (ug->unk_1F8 == 14) {
                BtlEnmAi_PlaySe(&ug->base.base, SEIDX_SE_B009_HEBI_DASHI02);
            }
            if (ug->unk_1F8 == 26) {
                if (ug->base.base.actor.isFlipped == 0) {
                    BtlEnmAi_AttackAt(278, &ug->base.base, ug->base.base.actor.position.x - I2F(56),
                                      ug->base.base.actor.position.y, ug->base.base.actor.position.z);
                } else {
                    BtlEnmAi_AttackAt(278, &ug->base.base, ug->base.base.actor.position.x + I2F(56),
                                      ug->base.base.actor.position.y, ug->base.base.actor.position.z);
                }
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.base.sprite.sprite)) {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            } else {
                ug->unk_1F8++;
            }
            break;
        case 4:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 32, 1);
                ug->unk_1FA = 0;
            }
            if (ug->unk_1F8 <= ug->unk_1FA) {
                ug->unk_1F8++;
            } else {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            }
            break;
        case 5:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 33, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.base.sprite.sprite)) {
                func_ov023_020f11bc(ug, func_ov023_020f13dc);
            } else {
                ug->unk_1F8++;
            }
            break;
    }
}

static void func_ov023_020f2b28(BtlBoss11_UG* ug) {
    BattleStage* camera = &gBattle->stages[0];

    switch (ug->unk_1FC) {
        default:
            break;
        case 0:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 23, 1);
                BtlEnmAi_PlaySe(&ug->base.base, SEIDX_KITA_BTL_FB07);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.base.sprite.sprite)) {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            } else {
                ug->unk_1F8++;
            }
            break;
        case 1:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 24, 0);
                ug->unk_1FA = 30;
                BtlEnmAi_PlaySe(&ug->base.base, SEIDX_SE_B009_JIKAN_TEISI01);
            }
            if (ug->unk_1F8 <= ug->unk_1FA) {
                ug->unk_1F8++;
            } else {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            }
            break;
        case 2:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 25, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.base.sprite.sprite)) {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            } else {
                ug->unk_1F8++;
            }
            break;
        case 3:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 26, 1);
            }
            if (ug->unk_1F8 == 6) {
                if (gBattle->flags & BATTLE_FLAG_SPECIAL_LOCKED) {
                    SndMgr_StopPlayingSE(SEIDX_KITA_BTL_FB07);
                    func_ov023_020f11bc(ug, func_ov023_020f13dc);
                } else {
                    gBattle->flags |= BATTLE_FLAG_ACTORS_FROZEN;
                    gBattle->flags |= BATTLE_FLAG_SPECIAL_LOCKED;
                    data_ov023_020f7c60 = 1;
                    ug->unk_256         = 0x270F;
                    BtlEnmAi_PlaySe(&ug->base.base, SEIDX_SE_B009_JIKAN_TEISI02);
                }
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.base.sprite.sprite)) {
                ug->unk_1F8 = 0;
                ug->unk_1FC++;
            } else {
                ug->unk_1F8++;
            }
            break;
        case 4:
            if (ug->unk_1F8 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.base.sprite, 27, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.base.sprite.sprite)) {
                s32 distanceX = FX_Divide(ABS(ug->base.base.actor.position.x - (camera->width / 2)), camera->width / 2) * 100;
                if (RNG_Next(100) < F2I(distanceX)) {
                    ug->unk_256 = 180;
                    func_ov023_020f11bc(ug, func_ov023_020f1e8c);
                } else {
                    ug->unk_256 = 234;
                    ug->unk_254 = 0;
                    func_ov023_020f11bc(ug, func_ov023_020f21d8);
                }
            } else {
                ug->unk_1F8++;
            }
            break;
    }
}

static void func_ov023_020f2e3c(BtlBoss11_UG* ug) {
    if (BtlEnmAi_UpdateLaunchLong(&ug->base.base, 7) == 0) {
        func_ov023_020f11bc(ug, func_ov023_020f13dc);
    }
}

static void func_ov023_020f2e68(BtlBoss11_UG* ug) {
    if (BtlEnmAi_UpdateMainDefeat(&ug->base.base) == 0) {
        ug->unk_204 = 0;
    }
}

static void func_ov023_020f2e84(BtlBoss11_UG* ug) {
    if (BtlEnmAi_UpdateSpecialWait(&ug->base.base, 0, 0) == 0) {
        func_ov023_020f11bc(ug, func_ov023_020f13dc);
    }
}

const TaskHandle Tsk_BtlBoss11_UG = {"Tsk_BtlBoss11_UG", BtlBoss11_UG_RunTask, sizeof(BtlBoss11_UG)};

static void func_ov023_020f2eb4(void) {
    // Retail defines these, but only the pan offset is used.
    const s16 unused_120 = 288;
    const s16 unused_58  = 88;
    const s16 unused_0   = 0;
    const s16 unused_180 = 384;
    const s16 unused_7C  = 124;
    const s16 panOffsetY = -64;

    BattleStage* camera = &gBattle->stages[0];
    BtlStage_SetFieldRect(0, 80, 372, 448, 496);
    camera->floorSlope = FX_Atan2Idx(0, camera->width);
    camera->floorTop   = 0;
    camera->panOffsetY = I2F(panOffsetY);
}

static void func_ov023_020f2f14(void) {
    BattleStage* camera = &gBattle->stages[1];

    BtlStage_SetFieldRect(1, 112, 424, 400, 0x200);
    camera->panOffsetY = 0;
}

static void func_ov023_020f2f5c(BtlBoss11_UG* ug) {
    gBattle->stages[0].flags = 0;
    gBattle->stages[1].flags = 0;
    func_ov023_020f2eb4();
    func_ov023_020f2f14();
}

static void func_ov023_020f2f94(BtlBoss11_UG* ug) {
    s32 i;

    for (i = 0; i < 30; i++) {
        BtlPiranha_CreateTask(ug, i);
    }
}

static s32 BtlBoss11_UG_Init(TaskPool* pool, Task* task, void* args) {
    BtlBoss11_UG* ug = task->data;

    MI_CpuSet(ug, 0, sizeof(*ug));
    func_ov023_020f2f5c(ug);
    BtlEnmMgr_InitActor(&ug->base.base, args);
    BtlEnmAi_LoadMainSprite(&ug->base.base);
    BtlEnmAi_FacePlayer(&ug->base.base);
    BtlEnmMgr_LinkWithGroup(&ug->base, 59);
    func_ov003_020c2b5c(&ug->base);
    ug->unk_204         = 1;
    data_ov023_020f7c60 = 0;
    func_ov023_020f2f94(ug);
    func_ov023_020f11bc(ug, func_ov023_020f11e4);
    return 1;
}

static s32 BtlBoss11_UG_Update(TaskPool* pool, Task* task, void* args) {
    BtlBoss11_UG* ug = task->data;

    switch (BtlActor_PopPendingCommand(&ug->base.base.actor)) {
        default:
            break;
        case 1:
            if ((SndMgr_IsSEPlaying(SEIDX_KITA_BTL_DMG01) == 0) && (SndMgr_IsSEPlaying(SEIDX_KITA_BTL_DMG02) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_KITA_BTL_DMG_L01) == 0) && (SndMgr_IsSEPlaying(SEIDX_KITA_BTL_DMG_L02) == 0))
            {
                if (RNG_Next(2)) {
                    BtlEnmAi_PlaySe(&ug->base.base, SEIDX_KITA_BTL_DMG01);
                } else {
                    BtlEnmAi_PlaySe(&ug->base.base, SEIDX_KITA_BTL_DMG02);
                }
            }
            break;
        case 2:
            func_ov023_020f11bc(ug, func_ov023_020f2e3c);
            if ((SndMgr_IsSEPlaying(SEIDX_KITA_BTL_DMG01) == 0) && (SndMgr_IsSEPlaying(SEIDX_KITA_BTL_DMG02) == 0) &&
                (SndMgr_IsSEPlaying(SEIDX_KITA_BTL_DMG_L01) == 0) && (SndMgr_IsSEPlaying(SEIDX_KITA_BTL_DMG_L02) == 0))
            {
                if (RNG_Next(2)) {
                    BtlEnmAi_PlaySe(&ug->base.base, SEIDX_KITA_BTL_DMG_L01);
                } else {
                    BtlEnmAi_PlaySe(&ug->base.base, SEIDX_KITA_BTL_DMG_L02);
                }
            }
            break;
        case 3:
            BtlCollision_SetDisabled(&ug->base.base.collider, 1);
            func_ov023_020f11bc(ug, func_ov023_020f2e68);
            break;
        case 6:
            func_ov023_020f11bc(ug, func_ov023_020f2e84);
            break;
    }
    if (ug->unk_200 != NULL) {
        ug->unk_200(ug);
    }
    if (ug->unk_256 > 0) {
        ug->unk_256--;
        if (ug->unk_256 == 0) {
            for (s32 index = 0; index < ug->unk_254; index++) {
                func_ov023_020f213c(ug, &ug->shotPositions[index]);
            }
            ug->unk_254         = 0;
            data_ov023_020f7c60 = 0;
            gBattle->flags &= ~BATTLE_FLAG_ACTORS_FROZEN;
            gBattle->flags &= ~BATTLE_FLAG_SPECIAL_LOCKED;
        }
    }
    func_ov023_020f1160(ug);
    BtlEnmAi_UpdateMain(&ug->base.base);
    return ug->unk_204;
}

static s32 BtlBoss11_UG_Render(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_Render(task->data);
    return 1;
}

static s32 BtlBoss11_UG_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_ReleaseMain(task->data);
    return 1;
}

static s32 BtlBoss11_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlBoss11_UG_Init,
        .update     = BtlBoss11_UG_Update,
        .render     = BtlBoss11_UG_Render,
        .cleanup    = BtlBoss11_UG_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}
