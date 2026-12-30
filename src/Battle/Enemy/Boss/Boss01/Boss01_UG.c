#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss01.h"
#include "Battle/Enemy/BtlEnm/BtlEnm000.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BossExp1.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Battle/Tasks/BtlEff.h"
#include "Display.h"
#include "Engine/Core/OamMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/File/DatMgr.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/Math/Random.h"
#include "Engine/Resources/PaletteMgr.h"
#include "SpriteMgr.h"
#include <nitro/fx.h>
#include <nitro/mi/cpumem.h>

/// MARK: Boss01_UG

typedef struct Boss01_UG {
    /* 0x000 */ BattleEnemyActor base;
    /* 0x1C0 */ s16              unk_1C0;
    /* 0x1C2 */ char             unk_1C2[0x1C4 - 0x1C2];
    /* 0x1C4 */ s16              unk_1C4;
    /* 0x1C6 */ s16              unk_1C6;
    /* 0x1C8 */ void (*unk_1C8)(struct Boss01_UG*);
    /* 0x1CC */ s32              unk_1CC;
    /* 0x1D0 */ s32              unk_1D0;
    /* 0x1D4 */ s32              unk_1D4;
    /* 0x1D8 */ PaletteResource* unk_1D8;
    /* 0x1DC */ s32              unk_1DC;
    /* 0x1E0 */ BattleObsActor*  unk_1E0; // the obstacle being carried
    /* 0x1E4 */ BattleObsActor*  unk_1E4; // the bus
    /* 0x1E8 */ void*            unk_1E8;
    /* 0x1EC */ s32              unk_1EC;
    /* 0x1F0 */ s32              unk_1F0;
} Boss01_UG; // Size: 0x1F4

static void func_ov016_021266f4(Boss01_UG* bossUG);
static void func_ov016_02126c24(Boss01_UG* bossUG);
static void func_ov016_02126854(Boss01_UG* bossUG);
static void func_ov016_02126d38(Boss01_UG* bossUG);
static s32  Boss01_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

extern void* data_ov009_02123540;
extern void* data_ov009_021234cc;
static s32   data_ov016_021291d8 = 1;

const TaskHandle Tsk_Boss01_UG = {"Tsk_Boss01_UG", Boss01_UG_RunTask, 0x1F4};

// Nonmatching
static void func_ov016_021262d8(Boss01_UG* bossUG) {
    if (BtlHit_CanDrawSpark() == 0) {
        return;
    }

    Data* temp_r0 = gBattle->menuData;
    void* var_r8  = Data_GetPackEntryData(temp_r0, 66);

    PaletteResource* temp_r4 = bossUG->unk_1D8;

    u16 var_r0;
    if (bossUG->base.sprite.flags & BTL_SPRITE_FLAG_FLIPPED) {
        var_r0 = OamMgr_AllocAffineGroup(&g_OamMgr[DISPLAY_EXTENDED], 0, bossUG->unk_1DC, bossUG->unk_1DC, 1);
    } else {
        var_r0 = OamMgr_AllocAffineGroup(&g_OamMgr[DISPLAY_EXTENDED], 0, bossUG->unk_1DC, bossUG->unk_1DC, 0);
    }

    bossUG->base.sprite.sprite.unk_0A.raw =
        (u16)((bossUG->base.sprite.sprite.unk_0A.raw & ~0x3E0) | ((u32)(var_r0 << 0x1B) >> 0x16));
    s16               temp_r7              = bossUG->base.sprite.sprite.scaleY;
    PaletteResource*  temp_r6              = bossUG->base.sprite.sprite.paletteData;
    UnkSmallInternal* temp_r5              = bossUG->base.sprite.sprite.unk3C;
    u32               temp_r0_2            = -temp_r7;
    bossUG->base.sprite.sprite.paletteData = temp_r4;
    bossUG->base.sprite.sprite.unk3C       = var_r8;
    bossUG->base.sprite.sprite.scaleY      = (s16)(-temp_r7 / 2);
    bossUG->base.sprite.sprite.unk_0A.raw  = (u16)((bossUG->base.sprite.sprite.unk_0A.raw & ~1) | 1);
    bossUG->base.sprite.sprite.unk_0A.raw &= ~2;
    bossUG->base.sprite.sprite.unk_0A.raw = (u16)((bossUG->base.sprite.sprite.unk_0A.raw & ~0xC) | 4);
    BtlSprite_RenderTranslucent(&bossUG->base.sprite, 8);
    bossUG->base.sprite.sprite.paletteData   = temp_r6;
    bossUG->base.sprite.sprite.unk3C         = temp_r5;
    bossUG->base.sprite.sprite.scaleY        = temp_r7;
    bossUG->base.sprite.sprite.unk_0A.unk_00 = 0;
    bossUG->base.sprite.sprite.unk_0A.unk_01 = 0;
    bossUG->base.sprite.sprite.unk_0A.unk_02 = 0;

    if (bossUG->base.sprite.flags & BTL_SPRITE_FLAG_FLIPPED) {
        bossUG->base.sprite.sprite.unk_0A.raw =
            (u16)((bossUG->base.sprite.sprite.unk_0A.raw & ~0x3E0) |
                  ((u32)((u16)((((u32)bossUG->base.sprite.sprite.unk_0A.raw << 0x16) >> 0x1B) | 8) << 0x1B) >> 0x16));
    } else {
        bossUG->base.sprite.sprite.unk_0A.raw =
            (u16)((bossUG->base.sprite.sprite.unk_0A.raw & ~0x3E0) |
                  ((u32)((u16)((((u32)bossUG->base.sprite.sprite.unk_0A.raw << 0x16) >> 0x1B) & ~8) << 0x1B) >> 0x16));
    }
}

// Nonmatching
static s32 func_ov016_02126468(Boss01_UG* bossUG) {
    BOOL var_r3 = TRUE;
    BOOL var_ip = (bossUG->base.actor.isFlipped == 0) && (bossUG->base.actor.position.x < -0x80000);

    if (var_ip == FALSE) {
        var_ip = FALSE;
        if ((bossUG->base.actor.isFlipped != 0) && (bossUG->base.actor.position.x > (gBattle->stages[0].width + 0x80000))) {
            var_ip = TRUE;
        }
    }

    if (var_ip == FALSE) {
        var_r3 = FALSE;
    }

    return var_r3;
}

static void func_ov016_021264d8(void*) {
    u8 subroutine[0x14];

    BtlEnmMgr_InitScript((BattleEnemyScript*)subroutine, 7, 3);
    BtlEnmMgr_SpawnPair((const TaskHandle*)&data_ov009_02123540, (const TaskHandle*)&data_ov009_021234cc, subroutine,
                        subroutine);
}

static s32 func_ov016_02126514(Boss01_UG* bossUG, BattleObsActor* arg1) {
    if ((func_ov003_020c5a28(&bossUG->base, &arg1->actor) != 0) && (arg1->actor.xVelocity == 0) &&
        (arg1->actor.yVelocity == 0) && (arg1->actor.position.z == 0))
    {
        return 1;
    }
    return 0;
}

static s32 func_ov016_02126554(Boss01_UG* bossUG, BattleObsActor* arg1, s32 arg2) {
    if ((arg2 != 0) && (func_ov009_020fa71c(arg1) == 0)) {
        return 0;
    }
    if ((arg2 == 0) && (func_ov009_020fa71c(arg1) != 0)) {
        return 0;
    }
    return func_ov016_02126514(bossUG, arg1);
}

static BattleObsActor* func_ov016_021265a8(Boss01_UG* bossUG, s32 arg1) {
    BattleObsActor* var_r8;
    s32             var_r9;
    BattleObsActor* var_r4;
    s32             temp_r5;

    var_r4  = NULL;
    temp_r5 = RNG_Next(func_ov003_020cc5fc(0, 0x19));
    var_r8  = BtlList_GetHead(&gBattle->obsList);

    var_r9 = 0;
    while (var_r8 != NULL) {
        if (func_ov016_02126554(bossUG, var_r8, arg1) != 0) {
            if (var_r9 < temp_r5) {
                var_r4 = var_r8;
            } else {
                return var_r8;
            }
        }
        var_r8 = BtlList_GetNext(&var_r8->node);
        var_r9++;
    }
    return var_r4;
}

static BattleObsActor* func_ov016_02126638(Boss01_UG* bossUG) {
    s16             temp_r1_2;
    BattleObsActor* temp_r1;
    BattleObsActor* temp_r4;
    BattleObsActor* var_r0;

    temp_r4   = func_ov016_021265a8(bossUG, 0);
    var_r0    = func_ov016_021265a8(bossUG, 1);
    temp_r1_2 = bossUG->base.actor.maxHp;
    if ((s32)bossUG->base.actor.currentHp <= (s32)((s32)(temp_r1_2 + ((u32)temp_r1_2 >> 0x1F)) >> 1)) {
        temp_r1 = bossUG->unk_1E4;
        if (temp_r1 != NULL) {
            return temp_r1;
        }
    }
    if (var_r0 == NULL) {
        var_r0 = temp_r4;
    }
    return var_r0;
}

static void Boss01_UG_SetState(Boss01_UG* bossUG, void (*arg1)(Boss01_UG*)) {
    ((void (*)())BtlEnmAi_ResetState)();
    bossUG->unk_1C8 = arg1;
    bossUG->unk_1C4 = 0;
    bossUG->unk_1C0 = 0;
    bossUG->unk_1EC = 0;
}

static void func_ov016_021266b4(Boss01_UG* bossUG) {
    if (func_ov003_020cb3c4(0, 7) == 0) {
        *data_ov016_021292c0 = 1;
        Boss01_UG_SetState(bossUG, func_ov016_021266f4);
    }
}

static void func_ov016_021266f4(Boss01_UG* bossUG) {
    switch (bossUG->unk_1C4) {
        case 0: {
            if (bossUG->unk_1C0 <= 180) {
                bossUG->unk_1C0++;
            } else {
                bossUG->unk_1C0 = 0;
                bossUG->unk_1C4++;
            }
        } break;

        case 1: {
            bossUG->unk_1C4++;
        } break;

        case 2: {
            Boss01_UG_SetState(bossUG, func_ov016_02126c24);
        } break;

        case 3: {
            EasyFade_FadeBothDisplays(FADER_LINEAR, -16, 0x400);
            if (EasyFade_IsFading() == FALSE) {
                bossUG->unk_1C4++;
            }
        } break;

        case 4: {
            if (bossUG->unk_1C0 == 0) {
                EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x400);
                BtlEnmMgr_SpawnBossBar(&bossUG->base.actor);
                Boss01s_LandRG_CreateTask();
                Boss01s_LandUG_CreateTask();
                Boss01s_FlyRG_Curve_CreateTask();
                Boss01s_FlyUG_CreateTask();
                for (s32 i = 0; i < 4; i++) {
                    func_ov016_021264d8(bossUG);
                }
            }
            if (EasyFade_IsFading() == FALSE) {
                *data_ov016_021292c0 = 2;
                Boss01_UG_SetState(bossUG, func_ov016_02126854);
            } else {
                bossUG->unk_1C0++;
            }
        } break;
    }
}

static void func_ov016_0212682c(Boss01_UG* bossUG) {
    if (*data_ov016_021292c0 == 2) {
        Boss01_UG_SetState(bossUG, func_ov016_02126854);
    }
}

static void func_ov016_02126854(Boss01_UG* bossUG) {
    u32          temp_r1;
    s16          temp_r1_2;
    s32          temp_r3;
    s32          temp_r3_2;
    s32          sp8;
    BattleActor* temp_r4 = gBattle->player;

    if (bossUG->unk_1C0 == 0) {
        BtlEnmAi_FaceMainCentre(&bossUG->base);
        bossUG->base.actor.flags |= ACTOR_FLAG_INTANGIBLE;
        bossUG->unk_1DC               = 0x666;
        bossUG->base.actor.position.y = temp_r4->position.y;
        bossUG->base.actor.position.z = -0x200000;
        bossUG->unk_1D0               = (bossUG->base.actor.isFlipped != 0) ? 0x3000 : -0x3000;

        if ((bossUG->base.unk_188 == 0) && (bossUG->unk_1E0 != NULL)) {
            ((void (*)())BtlObsMgr_Defeat)();
            bossUG->unk_1E8 = 0;
            bossUG->unk_1E0 = NULL;
        }
        if (bossUG->unk_1E8 != 0) {
            bossUG->unk_1EC = (RNG_Next(2) == 0) ? 1 : 0;
            if (bossUG->unk_1EC != 0) {
                temp_r3         = FX_Divide(0x2800, bossUG->unk_1E0->actor.linearDampingStep) >> 0xC;
                temp_r1         = temp_r3 * (bossUG->unk_1E0->actor.linearDampingStep * temp_r3);
                bossUG->unk_1F0 = (s32)((temp_r3 * 0x2800) - ((s32)temp_r1 / 2));
            }
        }
    }
    bossUG->base.actor.position.x += bossUG->unk_1D0;
    if (bossUG->unk_1E8 != 0) {
        sp8       = bossUG->base.actor.position.x;
        temp_r1_2 = bossUG->unk_1E0->actor.radius;
        BtlStage_ClampYToFloor(&bossUG->base.actor.position.y, ((s32)(temp_r1_2 + ((u32)temp_r1_2 >> 0x1F)) >> 1) << 0xC,
                               bossUG->base.actor.position.x);
        bossUG->unk_1E0->actor.position.x = bossUG->base.actor.position.x;
        bossUG->unk_1E0->actor.position.y = bossUG->base.actor.position.y;
        bossUG->unk_1E0->actor.position.z = bossUG->base.actor.position.z;
        if ((bossUG->unk_1EC != 0) &&
            (((temp_r3_2 = bossUG->unk_1D0, (temp_r3_2 > 0)) &&
              ((s32)bossUG->base.actor.position.x > (s32)(temp_r4->position.x - bossUG->unk_1F0))) ||
             ((temp_r3_2 < 0) && ((s32)bossUG->base.actor.position.x < (s32)(temp_r4->position.x + bossUG->unk_1F0)))) &&
            (BtlEnmMgr_ClampToStageX(&sp8, bossUG->unk_1E0->actor.radius << 0xC) == 0))
        {
            s32 var_r3 = (bossUG->base.actor.isFlipped != 0) ? 0x2800 : -0x2800;
            BtlEnmAi_Throw(&bossUG->base, 0xE5, &bossUG->unk_1E0->actor, var_r3, 0, 0);

            if (bossUG->unk_1E0 == bossUG->unk_1E4) {
                BtlEff_Fall_CreateTask((UnkStruct_Boss01*)bossUG->unk_1E0, (Boss01*)bossUG, 231);
                bossUG->unk_1E0->actor.position.z = -0x120000;
                bossUG->unk_1E4                   = 0;
            } else {
                if (func_ov009_020fa71c((UnkStruct_Boss01*)bossUG->unk_1E0) != 0) {
                    BtlEff_Fall_CreateTask((UnkStruct_Boss01*)bossUG->unk_1E0, (Boss01*)bossUG, 230);
                } else {
                    BtlEff_Fall_CreateTask((UnkStruct_Boss01*)bossUG->unk_1E0, (Boss01*)bossUG, 401);
                }
            }
            bossUG->unk_1E0      = NULL;
            bossUG->base.unk_188 = 0;
            bossUG->unk_1E8      = 0;
        }
    }
    if (func_ov016_02126468(bossUG) != 0) {
        BattleObsActor* temp_r0_3 = func_ov016_02126638(bossUG);
        if (bossUG->unk_1E8 != 0) {
            *data_ov016_021292c0 = 2;
            Boss01_UG_SetState(bossUG, func_ov016_02126854);
            return;
        }
        if ((temp_r0_3 == bossUG->unk_1E4) && (temp_r0_3 != NULL)) {
            if ((s32)bossUG->base.actor.position.x < 0) {
                *data_ov016_021292c0 = 2;
                Boss01_UG_SetState(bossUG, func_ov016_02126854);
                return;
            }
            *data_ov016_021292c0 = 3;
            Boss01_UG_SetState(bossUG, func_ov016_02126c24);
            return;
        }
        if (BtlList_GetHead(&gBattle->obsList) != 0) {
            *data_ov016_021292c0 = 3;
            Boss01_UG_SetState(bossUG, func_ov016_02126c24);
            return;
        }
        if (RNG_Next(2) != 0) {
            *data_ov016_021292c0 = 2;
            Boss01_UG_SetState(bossUG, func_ov016_02126854);
            return;
        }
        *data_ov016_021292c0 = 3;
        Boss01_UG_SetState(bossUG, func_ov016_02126c24);
        return;
    }
    bossUG->unk_1C0++;
}

static void func_ov016_02126c24(Boss01_UG* bossUG) {
    BattleActor* temp_r5 = gBattle->player;

    if (bossUG->unk_1C0 == 0) {
        BtlEnmAi_FaceMainCentre(&bossUG->base);
        bossUG->base.actor.flags      = (s32)(bossUG->base.actor.flags | ACTOR_FLAG_INTANGIBLE);
        bossUG->unk_1DC               = 0xCCD;
        bossUG->base.actor.position.y = temp_r5->position.y;
        bossUG->base.actor.position.z = -0x12C000;
        if (bossUG->base.actor.isFlipped == 0) {
            bossUG->unk_1D0 = -0x4000;
        } else {
            bossUG->unk_1D0 = 0x4000;
        }
        if (*data_ov016_021292c0 == 1) {
            BtlEnmAi_PlaySe(&bossUG->base, 498);
        }
    }
    bossUG->base.actor.position.x += bossUG->unk_1D0;
    if (func_ov016_02126468(bossUG) != 0) {
        if (*data_ov016_021292c0 == 1) {
            Boss01_UG_SetState(bossUG, func_ov016_021266f4);
            bossUG->unk_1C4 = 3;
            return;
        }
        *data_ov016_021292c0 = 4;
        Boss01_UG_SetState(bossUG, func_ov016_02126d38);
        return;
    }
    bossUG->unk_1C0++;
}

static void func_ov016_02126d38(Boss01_UG* bossUG) {
    BattleActor* temp_r4 = gBattle->player;

    if (bossUG->unk_1C0 == 0) {
        bossUG->unk_1E0 = func_ov016_02126638(bossUG);
        BtlEnmAi_FaceMainCentre(&bossUG->base);
        bossUG->base.actor.flags &= ~ACTOR_FLAG_INTANGIBLE;
        bossUG->unk_1DC = 0x1000;
        bossUG->unk_1D4 = 0;
        if (bossUG->unk_1E0 != NULL) {
            bossUG->base.actor.position.y = (s32)bossUG->unk_1E0->actor.position.y;
            s32 temp_r0_3                 = bossUG->unk_1E0->actor.height << 0xC;

            f32 var_r0;
            if ((s32)bossUG->unk_1E0->actor.height > 0) {
                var_r0 = (f32)temp_r0_3 + 0.5f;
            } else {
                var_r0 = (f32)temp_r0_3 - 0.5f;
            }
            bossUG->base.actor.position.z = -(s32)var_r0 - 0x8000;
        } else {
            bossUG->base.actor.position.y = temp_r4->position.y;
            bossUG->base.actor.position.z = -0x40000;
        }

        if (bossUG->base.actor.isFlipped != 0) {
            bossUG->unk_1D0 = 0x4000;
        } else {
            bossUG->unk_1D0 = -0x4000;
        }

        BtlEnmAi_PlaySe(&bossUG->base, 0x1F2);
    }
    bossUG->base.actor.position.x += bossUG->unk_1D0;
    if (bossUG->unk_1E0 != NULL) {
        if (bossUG->unk_1E8 != 0) {
            bossUG->unk_1E0->actor.position.x = (s32)bossUG->base.actor.position.x;
            bossUG->unk_1E0->actor.position.y = (s32)bossUG->base.actor.position.y;
            bossUG->unk_1E0->actor.position.z = -0x8000;
        }

        if ((bossUG->base.actor.position.x >= (s32)(bossUG->unk_1E0->actor.position.x - 0x4000)) &&
            (bossUG->base.actor.position.x < (s32)(bossUG->unk_1E0->actor.position.x + 0x4000)) &&
            (func_ov016_02126514(bossUG, bossUG->unk_1E0) != 0))
        {
            BtlEnmAi_SetHeld(&bossUG->unk_1E0->actor);
            bossUG->unk_1E0->actor.holderId = 6;
            bossUG->unk_1E8                 = 1;
            bossUG->base.unk_188            = (void*)bossUG->unk_1E0;
            BtlEnmAi_PlaySe(&bossUG->base, 0x1F3);

            s32 temp_r2_3 = bossUG->unk_1E0->actor.height * (bossUG->unk_1E0->actor.radius << 0xD);
            s32 temp_r1_2 = (s32)(temp_r2_3 + ((u32)(temp_r2_3 >> 5) >> 0x1A)) >> 6;
            s32 var_r1    = (s32)(temp_r1_2 + ((u32)(temp_r1_2 >> 4) >> 0x1B)) >> 5;

            if (var_r1 > 0x2000) {
                var_r1 = 0x2000;
            }
            if (bossUG->base.actor.isFlipped == 0) {
                bossUG->unk_1D0 += var_r1;
            } else {
                bossUG->unk_1D0 -= var_r1;
            }
        }
    }
    if (bossUG->unk_1D4 == 0) {
        bossUG->unk_1D4 = BtlEnmAi_AttackAt(0xE4, &bossUG->base, bossUG->base.actor.position.x, bossUG->base.actor.position.y,
                                            bossUG->base.actor.position.z);
    }
    Boss01_Eff_CreateTask((Boss01*)bossUG);
    if (func_ov016_02126468(bossUG) != 0) {
        bossUG->base.actor.flags |= ACTOR_FLAG_INTANGIBLE;
        if (bossUG->unk_1E8 == 0) {
            bossUG->unk_1E0 = NULL;
        }
        if ((bossUG->unk_1E4 != 0) && (bossUG->unk_1E0 == bossUG->unk_1E4)) {
            *data_ov016_021292c0 = 2;
            Boss01_UG_SetState(bossUG, func_ov016_0212682c);
            return;
        }
        *data_ov016_021292c0 = 5;
        Boss01_UG_SetState(bossUG, func_ov016_0212682c);
        return;
    }
    bossUG->unk_1C0++;
}

static void func_ov016_02126ff0(Boss01_UG* bossUG) {
    BattleSpriteAnimation subroutine;

    if (bossUG->unk_1C0 == 0) {
        func_ov016_021256c0(&subroutine, 0, bossUG->base.sprite.flags & BTL_SPRITE_FLAG_FLIPPED);
        BossExp1_SetAllAnims(&subroutine);
    }
    s32 temp_r5 = BossExp1_Play(&bossUG->base);
    if ((BossExp1_IsRunning() != 0) && (data_ov016_021291d8 != 0)) {
        BtlSprite_Release(&bossUG->base.sprite);
        data_ov016_021291d8 = 0;
    }
    if (temp_r5 == 0) {
        BtlEnmAi_DefeatAll();
    }
    if ((temp_r5 == 0) && (EasyFade_IsFading() == 0)) {
        bossUG->unk_1CC = NULL;
        return;
    }
    bossUG->unk_1C0++;
}

static s32 Boss01_UG_Init(TaskPool* pool, Task* task, void* args) {
    BattleSpriteAnimation subroutine;
    Boss01_UG*            bossUG = task->data;

    MI_CpuSet(bossUG, 0, 0x1F4);

    void* src       = Data_GetPackEntryData(gBattle->menuData, 66);
    bossUG->unk_1D8 = PaletteMgr_AcquireContiguous(g_PaletteManagers[DISPLAY_EXTENDED], src, 5, 1);

    BtlEnmMgr_InitActor(&bossUG->base, args);
    func_ov016_021256c0(&subroutine, 2, 0);
    BtlSprite_Load(&bossUG->base.sprite, &subroutine);
    BtlEnmAi_AddToMainList(&bossUG->base);
    BtlEnmAi_FaceMainCentre(&bossUG->base);
    bossUG->base.actor.flags |= ACTOR_FLAG_INTANGIBLE | ACTOR_FLAG_UNCLAMPED_X;
    bossUG->base.actor.zGravity   = 0;
    bossUG->base.actor.position.x = -0x80000;
    bossUG->base.actor.position.y = 0;
    bossUG->base.actor.position.z = -0x40000;
    bossUG->unk_1DC               = 0x1000;
    bossUG->unk_1CC               = 1;
    bossUG->unk_1E4               = BtlObs_Bus_CreateTask(bossUG);
    *data_ov016_021292c0          = 0;
    Boss01_UG_SetState(bossUG, func_ov016_021266b4);
    return 1;
}

static s32 Boss01_UG_Update(TaskPool* pool, Task* task, void* args) {
    Boss01_UG* bossUG = task->data;

    if (BtlEnmMgr_IsPausedForSpecial(bossUG) != 0) {
        return 1;
    }

    s32 temp_r0 = BtlActor_PopPendingCommand(&bossUG->base.actor);
    if ((temp_r0 != 1) && (temp_r0 == 3)) {
        Boss01_UG_SetState(bossUG, func_ov016_02126ff0);
    }

    if (bossUG->unk_1C8 != NULL) {
        bossUG->unk_1C8(bossUG);
    }

    if (((s32)*data_ov016_021292c0 > 1) && ((s32)func_ov003_020cb3c4(0, 7) < 4) && (RNG_Next(180) == 0) &&
        !(bossUG->base.actor.flags & ACTOR_FLAG_DEFEATED))
    {
        func_ov016_021264d8(bossUG);
    }
    BtlActor_UpdateEffects(0, &bossUG->base.actor);
    BtlSprite_Update(&bossUG->base.sprite);
    return bossUG->unk_1CC;
}

static s32 Boss01_UG_Render(TaskPool* pool, Task* task, void* args) {
    s16        spA, sp8;
    Boss01_UG* bossUG = task->data;

    if (bossUG->base.actor.flags & ACTOR_FLAG_TOUCHED) {
        bossUG->base.actor.flags &= ~ACTOR_FLAG_TOUCHED;
    }

    if (!(bossUG->base.flags18C & 1)) {
        BtlStage_WorldToScreen(0, &spA, &sp8, bossUG->base.actor.position.x, bossUG->base.actor.position.y,
                               bossUG->base.actor.position.z);
        BtlSprite_SetPosition(&bossUG->base.sprite, spA, sp8);
        BtlSprite_Render(&bossUG->base.sprite);
        bossUG->base.actor.screenX = spA;
        bossUG->base.actor.screenY = sp8 + 80;
        BtlStage_WorldToScreen(0, &spA, &sp8, bossUG->base.actor.position.x, bossUG->base.actor.position.y, 0);
        BtlSprite_SetPosition(&bossUG->base.sprite, spA, sp8);
        func_ov016_021262d8(bossUG);
    }
    return 1;
}

static s32 Boss01_UG_Destroy(TaskPool* pool, Task* task, void* args) {
    Boss01_UG* bossUG = task->data;

    PaletteMgr_ReleaseResource(g_PaletteManagers[DISPLAY_EXTENDED], bossUG->unk_1D8);
    BtlSprite_Release(&bossUG->base.sprite);
    BtlEnmAi_RemoveFromMainList(&bossUG->base);
    return 1;
}

static s32 Boss01_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages data_ov016_02128fe4 = {
        .initialize = Boss01_UG_Init,
        .update     = Boss01_UG_Update,
        .render     = Boss01_UG_Render,
        .cleanup    = Boss01_UG_Destroy,
    };
    return data_ov016_02128fe4.iter[stage](pool, task, args);
}
