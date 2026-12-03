#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlCollision.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlEnm/BtlEnm006.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "SpriteMgr.h"

#include <nitro/fx.h>
#include <nitro/math.h>
#include <nitro/mi/cpumem.h>

typedef struct Enm006SpriteAlt3 {
    u8             pad00[0xF6];
    /* 0xF6 */ u16 unk_F6;
} Enm006SpriteAlt3;

typedef struct Enm006SpriteAlt4 {
    u8             pad00[0xF6];
    /* 0xF6 */ u16 unk_F6;
    /* 0xF8 */ u16 unk_F8;
} Enm006SpriteAlt4;

static void func_ov010_02127650(BtlEnm006* data);
static void func_ov010_02127cc0(BtlEnm006* data);
static s16  func_ov010_02128a6c(BtlEnm006* data, void* arg1);
typedef struct Enm006PickCtx {
    /* 0x00 */ s32        remaining; // counts down to the randomly chosen unit
    /* 0x04 */ BtlEnm006* picked;
} Enm006PickCtx;

static BattleActor* func_ov010_02128b48(void);
static s32          func_ov010_02128c3c(void* arg0, BtlEnm006* unit);
static s32          func_ov010_02128c6c(s32 arg0, BtlEnm006* unit, Enm006PickCtx* ctx);
static s32          func_ov010_02128dbc(TaskPool* pool, Task* task, void* args, s32 stage);
static s32          func_ov010_02128e80(BtlEnm006*);
static s32          func_ov010_02128cbc(s32, BtlEnm006*, BtlEnm006*);
static s32          func_ov010_02128bcc(void*, void*);
static s32          func_ov010_02128a08(BtlEnm006*, s32);

typedef struct Enm006CmdTbl {
    u8            pad00[5];
    /* 0x05 */ u8 unk_05;
    u8            pad06[6];
} Enm006CmdTbl;

static void func_ov010_02127764(BtlEnm006*);
static char data_ov010_021293e0[32];
static s32  func_ov010_02128ac8(BtlEnm006* data);
static s32  func_ov010_02128b00(void);
static s32  func_ov010_02128e0c(BtlEnm006* data, void* arg1);
static s32  func_ov010_02128fe8(BtlEnm006* data);
static s32  func_ov010_02128ff8(BtlEnm006* data);

const TaskHandle Tsk_BtlEnm006_UG = {data_ov010_021293e0, func_ov010_02128dbc, 0x200};

/// Palette per variant (`unk_080`) and damage level (`unk_1E8`).
static const u16 data_ov010_021292f4[3][4] = {
    {19, 20, 21, 22},
    {19, 20, 21, 22},
    {19, 20, 21, 22},
};

static char data_ov010_021293e0[32] = "Tsk_BtlEnm006_UG";

static void func_ov010_02127460(BtlEnm006* data, void* arg1) {
    BtlEnmAi_ResetState(&data->base);
    data->unk_1C8 = arg1;
    data->unk_1C4 = 0;
    data->unk_1C0 = 0;
}

static void func_ov010_02127488(BtlEnm006* data) {
    if (data->base.spriteIndex != 0) {
        if (RNG_Next(0x64) >= 0x5A) {
            goto big;
        }
    }
    if ((u32)RNG_Next(0x64) < (u32)func_ov010_02128b00()) {
        func_ov010_02127460(data, (void*)func_ov010_02127764);
    } else {
        func_ov010_02127460(data, (void*)func_ov010_02127650);
    }
    return;
big:
    func_ov010_02127460(data, (void*)func_ov010_02127cc0);
}

static void func_ov010_02127500(BtlEnm006* data) {
    if (data->unk_1C0 == 0) {
        data->unk_1C0++;
        data->base.unk_188 = data->ext.ug.unk_1F6;
    }
    if (BtlEnmAi_UpdateEntrance(&data->base) != 0) {
        return;
    }
    func_ov010_02127460(data, (void*)func_ov010_02127764);
}

static void func_ov010_02127550(BtlEnm006* data) {
    if (data->unk_1C0 == 0) {
        BattleEnemyParams* g    = BtlEnmMgr_GetParams(&data->base);
        data->base.idleBase     = ((-(data->unk_1E8 << 11) / 3 + 0x1000) * g->idleBase) >> 12;
        data->base.attackChance = ((data->unk_1E8 << 11) / 3 + 0x1000) * g->attackChance >> 12;
        data->unk_1C2           = BtlEnmAi_RollIdleTime(&data->base);
    }
    func_ov010_02128a08(data, data->unk_1C0);
    if (data->unk_1C0 < data->unk_1C2) {
        goto bump;
    }
    if (BtlEnmAi_RollAttack(&data->base) != 0) {
        data->unk_1DC = data->unk_1E0 = data->unk_1E4 = 0;
        func_ov010_02127488(data);
        return;
    }
    data->unk_1C0 = 1;
    data->unk_1C2 = BtlEnmAi_RollIdleTime(&data->base);
    return;
bump:
    data->unk_1C0 = data->unk_1C0 + 1;
}

static void func_ov010_02127650(BtlEnm006* data) {
    if (data->unk_1C0 == 0) {
        BtlSprite_SetAnimFromTable(&data->base.sprite, 0xC, 0);
        s32 mid = func_ov003_020cb744(0);
        if (data->base.actor.position.x < mid >> 1) {
            data->unk_1D0 = data->base.actor.position.x + 0x80000;
        } else {
            data->unk_1D0 = data->base.actor.position.x - 0x80000;
        }
        data->unk_1D4 = data->base.actor.position.y;
        data->unk_1D8 = data->base.actor.position.z;
        data->unk_1C2 = func_ov010_02128a6c(data, (void*)0x4000);
        if (data->unk_1DC < 0) {
            BtlEnmAi_SetFacing(&data->base, 0);
        } else {
            BtlEnmAi_SetFacing(&data->base, 1);
        }
    }
    if (data->base.sprite.sprite.cellIndex == 1 && data->base.sprite.sprite.frameTimer == 1) {
        BtlSe_PlayPanned(SEIDX_SE_006_WATER_MOVEL, BtlStage_ToScreenX(0, data->base.actor.position.x));
    }
    BtlEnmAi_AttackAt(0x4C, &data->base, data->base.actor.position.x, data->base.actor.position.y,
                      data->base.actor.position.z);
    if (data->unk_1C0 < data->unk_1C2) {
        data->unk_1C0 = data->unk_1C0 + 1;
        return;
    }
    func_ov010_02127460(data, (void*)func_ov010_02127550);
}

static void func_ov010_02127764(BtlEnm006* data) {
    switch (data->unk_1C4) {
        case 0:
            if (data->unk_1C0 == 0) {
                data->unk_1C0 = data->unk_1C0 + 1;
                BtlSprite_SetAnimFromTable(&data->base.sprite, 3, 1);
                BtlEnmAi_FaceMainCentre(&data->base);
                if (data->base.actor.flags & ACTOR_FLAG_NO_FLINCH) {
                    data->ext.ug.unk_1F5 |= 2;
                } else {
                    data->ext.ug.unk_1F5 &= ~2;
                    data->base.actor.flags |= ACTOR_FLAG_NO_FLINCH;
                }
                BtlSe_PlayPanned(SEIDX_SE_006_SPLUSH, BtlStage_ToScreenX(0, data->base.actor.position.x));
            }
            if (SpriteMgr_IsAnimationFinished(&data->base.sprite.sprite) == 0) {
                return;
            }
            data->unk_1C0 = 0;
            data->unk_1C4 = 1;
            return;
        case 1:
            if (data->unk_1C0 == 0) {
                data->base.flags18C |= 1;
                data->base.actor.flags |= ACTOR_FLAG_NO_TARGET_MARKER;
                data->base.flags18C |= 1;
                func_ov003_020cb578(&data->base.actor, 0);
                data->unk_1C2 = 0x3C;
            }
            if (data->unk_1C0 < data->unk_1C2) {
                data->unk_1C0 = data->unk_1C0 + 1;
                return;
            }
            data->unk_1C0 = 0;
            data->unk_1C4 = 2;
            return;
        case 2: {
            if (data->unk_1C0 == 0) {
                data->unk_1C0      = data->unk_1C0 + 1;
                BattleActor* other = func_ov010_02128b48();
                if (other != NULL) {
                    if (other->kind == ACTOR_KIND_ENEMY) {
                        data->ext.ug.unk_1F4 = 1;
                    } else {
                        data->ext.ug.unk_1F4 = 0;
                    }
                }
                BtlSprite_SetAnimFromTable(&data->base.sprite, 0xD, 1);
                data->base.flags18C &= ~1;
                if (data->base.actor.position.x < other->position.x) {
                    BtlEnmAi_SetFacing(&data->base, 1);
                } else {
                    BtlEnmAi_SetFacing(&data->base, 0);
                }
                data->base.actor.position.y = other->position.y;
                data->base.actor.position.z = 0;
                if (data->base.actor.position.y < 0x20000) {
                    data->base.actor.position.y = 0x20000;
                }
                if (data->base.actor.isFlipped == 0) {
                    data->base.actor.position.x = other->position.x + 0x1C000;
                } else {
                    data->base.actor.position.x = other->position.x - 0x1C000;
                }
                if (func_ov003_020cc300(&data->base, 0) == 0) {
                    BtlEnmAi_TurnAround(&data->base);
                    if (data->base.actor.isFlipped == 0) {
                        data->base.actor.position.x = other->position.x + 0x1C000;
                    } else {
                        data->base.actor.position.x = other->position.x - 0x1C000;
                    }
                }
            }
            if (data->base.sprite.sprite.cellIndex == 0xF && data->base.sprite.sprite.frameTimer == 1) {
                BtlSe_PlayPanned(SEIDX_SE_006_WATER_SIGN, BtlStage_ToScreenX(0, data->base.actor.position.x));
            }
            if (SpriteMgr_IsAnimationFinished(&data->base.sprite.sprite) == 0) {
                return;
            }
            data->unk_1C0 = 0;
            data->unk_1C4 = 3;
            return;
        }
        case 3:
            if (data->unk_1C0 == 0) {
                data->unk_1C0 = data->unk_1C0 + 1;
                BtlSprite_SetAnimFromTable(&data->base.sprite, 0xE, 1);
                data->base.actor.flags &= ~ACTOR_FLAG_NO_TARGET_MARKER;
                if (data->ext.ug.unk_1F4 == 0) {
                    func_ov003_020cb578(&data->base.actor, 1);
                }
                BtlEnmAi_TurnAround(&data->base);
                BtlSe_PlayPanned(SEIDX_SE_006_VOC_BITE, BtlStage_ToScreenX(0, data->base.actor.position.x));
            }
            if (data->base.sprite.sprite.cellIndex == 6 && data->base.sprite.sprite.frameTimer == 1) {
                BtlSe_PlayPanned(SEIDX_SE_006_BITE, BtlStage_ToScreenX(0, data->base.actor.position.x));
            }
            if (data->base.sprite.sprite.cellIndex == 9 && data->base.sprite.sprite.frameTimer == 1) {
                BtlSe_PlayPanned(SEIDX_SE_006_SPLUSH_SP, BtlStage_ToScreenX(0, data->base.actor.position.x));
            }
            if (data->base.sprite.sprite.cellIndex == 4 && data->base.sprite.sprite.frameTimer == 1) {
                void* t = gBattle->player;
                if (func_ov010_02128bcc(data, t) != 0) {
                    func_ov010_021270a8(data, t);
                }
                data->ext.ug.unk_1F6[0] = func_ov003_020cb498(0, 0x3C, (void*)func_ov010_02128cbc, data);
                data->ext.ug.unk_1F6[1] = data->ext.ug.unk_1F6[0];
            }
            if (data->base.sprite.sprite.cellIndex < 9) {
                if (data->base.actor.isFlipped == 0) {
                    data->base.actor.position.x = data->base.actor.position.x + 0x800;
                } else {
                    data->base.actor.position.x = data->base.actor.position.x - 0x800;
                }
            }
            if (SpriteMgr_IsAnimationFinished(&data->base.sprite.sprite) == 0) {
                return;
            }
            data->unk_1C0 = 0;
            data->unk_1C4 = 4;
            return;
        case 4:
            if (data->unk_1C0 == 0) {
                data->base.flags18C |= 1;
                data->base.actor.flags |= ACTOR_FLAG_NO_TARGET_MARKER;
                func_ov003_020cb578(&data->base.actor, 0);
                data->unk_1C2 = 0x3C;
            }
            if (data->unk_1C0 < data->unk_1C2) {
                data->unk_1C0 = data->unk_1C0 + 1;
                return;
            }
            data->unk_1C0 = 0;
            data->unk_1C4 = 5;
            return;
        case 5:
            if (data->unk_1C0 == 0) {
                data->unk_1C0 = data->unk_1C0 + 1;
                data->base.flags18C &= ~1;
                data->base.actor.flags &= ~ACTOR_FLAG_NO_TARGET_MARKER;
                BtlSprite_SetAnimFromTable(&data->base.sprite, 4, 1);
                func_ov003_020cb578(&data->base.actor, 1);
                BtlEnmAi_FaceMainCentre(&data->base);
                data->base.actor.position.x = RNG_Next((func_ov003_020cb744(0) >> 12) + 1) << 12;
                data->base.actor.position.y = RNG_Next((func_ov003_020cb7a4(0) >> 12) + 1) << 12;
                data->base.actor.position.z = 0;
                BtlSe_PlayPanned(SEIDX_SE_006_SPLUSH, BtlStage_ToScreenX(0, data->base.actor.position.x));
            }
            if (SpriteMgr_IsAnimationFinished(&data->base.sprite.sprite) == 0) {
                return;
            }
            if (((u32)data->ext.ug.unk_1F5 << 30) >> 31 == 0) {
                data->base.actor.flags &= ~ACTOR_FLAG_NO_FLINCH;
            }
            func_ov010_02127460(data, (void*)func_ov010_02127550);
            return;
    }
}

static void func_ov010_02127cc0(BtlEnm006* data) {
    s32 n;
    s32 v;
    switch (data->unk_1C4) {
        case 0:
            if (data->unk_1C0 == 0) {
                data->unk_1C0 = data->unk_1C0 + 1;
                BtlSprite_SetAnimFromTable(&data->base.sprite, 3, 1);
                BtlSe_PlayPanned(SEIDX_SE_006_SPLUSH, BtlStage_ToScreenX(0, data->base.actor.position.x));
            }
            if (SpriteMgr_IsAnimationFinished(&data->base.sprite.sprite) == 0) {
                return;
            }
            data->unk_1C0 = 0;
            data->unk_1C4 = 1;
            return;
        case 1:
            if (data->unk_1C0 == 0) {
                data->base.flags18C |= 1;
                data->base.actor.flags |= ACTOR_FLAG_NO_TARGET_MARKER;
                data->base.flags18C |= 1;
                func_ov003_020cb578(&data->base.actor, 0);
                data->unk_1C2 = 0x3C;
            }
            if (data->unk_1C0 < data->unk_1C2) {
                data->unk_1C0 = data->unk_1C0 + 1;
                return;
            }
            data->unk_1C0 = 0;
            data->unk_1C4 = 2;
            return;
        case 2:
            if (data->unk_1C0 == 0) {
                data->unk_1C0 = data->unk_1C0 + 1;
                BtlSprite_SetAnimFromTable(&data->base.sprite, 0xF, 1);
                data->base.flags18C &= ~1;
                if (data->base.actor.position.x < gBattle->player->position.x) {
                    BtlEnmAi_SetFacing(&data->base, 0);
                } else {
                    BtlEnmAi_SetFacing(&data->base, 1);
                }
                data->base.actor.position.y = gBattle->player->position.y;
                data->base.actor.position.z = 0;
                if (data->base.actor.position.y < 0x20000) {
                    data->base.actor.position.y = 0x20000;
                }
                if (data->base.actor.isFlipped == 0) {
                    data->base.actor.position.x = gBattle->player->position.x - 0x60000;
                } else {
                    data->base.actor.position.x = gBattle->player->position.x + 0x60000;
                }
                if (func_ov003_020cc300(&data->base, 0) == 0) {
                    BtlEnmAi_TurnAround(&data->base);
                    if (data->base.actor.isFlipped == 0) {
                        data->base.actor.position.x = gBattle->player->position.x - 0x60000;
                    } else {
                        data->base.actor.position.x = gBattle->player->position.x + 0x60000;
                    }
                }
            }
            if (data->base.sprite.sprite.cellIndex == 0xC && data->base.sprite.sprite.frameTimer == 1) {
                BtlSe_PlayPanned(SEIDX_SE_006_WATER_SIGN, BtlStage_ToScreenX(0, data->base.actor.position.x));
            }
            if (SpriteMgr_IsAnimationFinished(&data->base.sprite.sprite) == 0) {
                return;
            }
            data->unk_1C0 = 0;
            data->unk_1C4 = 3;
            return;
        case 3:
            if (data->unk_1C0 == 0) {
                BtlSprite_SetAnimFromTable(&data->base.sprite, 0x10, 1);
                data->base.flags18C &= ~1;
                data->base.actor.flags &= ~ACTOR_FLAG_NO_TARGET_MARKER;
                func_ov003_020cb578(&data->base.actor, 1);
            }
            if (data->base.sprite.sprite.cellIndex == 0xF && data->base.sprite.sprite.frameTimer == 1) {
                if (data->base.spriteIndex == 2) {
                    func_ov010_02126c38(data);
                }
                BtlSe_PlayPanned(SEIDX_SE_006_WATER_IN, BtlStage_ToScreenX(0, data->base.actor.position.x));
            }
            if (data->base.spriteIndex == 1) {
                v = 0xF;
                n = 0x4E;
            } else {
                if (data->base.spriteIndex == 2) {
                    v = 0xE;
                    n = 0x4F;
                }
            }
            if (data->base.sprite.sprite.cellIndex == v && data->base.sprite.sprite.frameTimer == 1) {
                s32 t = BtlHit_GetAttackInfo(n)->halfWidth;
                s32 x;
                if (data->base.actor.isFlipped == 0) {
                    x = data->base.actor.position.x - 0x48000 +
                        (s32)(t != 0 ? (f32)(t * 0x1000) + 0.5f : (f32)(t * 0x1000) - 0.5f);
                } else {
                    x = data->base.actor.position.x + 0x48000 -
                        (s32)(t != 0 ? (f32)(t * 0x1000) + 0.5f : (f32)(t * 0x1000) - 0.5f);
                }
                BtlEnmAi_AttackAt(n, &data->base, x, data->base.actor.position.y, data->base.actor.position.z);
            }
            if (data->unk_1C0 == 0x19) {
                if (data->base.actor.isFlipped == 0) {
                    data->base.actor.position.x = data->base.actor.position.x + 0x48000;
                } else {
                    data->base.actor.position.x = data->base.actor.position.x - 0x48000;
                }
            }
            if (SpriteMgr_IsAnimationFinished(&data->base.sprite.sprite) != 0) {
                data->unk_1C0 = 0;
                data->unk_1C4 = 4;
                return;
            }
            data->unk_1C0 = data->unk_1C0 + 1;
            return;
        case 4:
            if (data->unk_1C0 == 0) {
                data->base.flags18C |= 1;
                data->base.actor.flags |= ACTOR_FLAG_NO_TARGET_MARKER;
                func_ov003_020cb578(&data->base.actor, 0);
                data->unk_1C2 = 0x3C;
            }
            if (data->unk_1C0 < data->unk_1C2) {
                data->unk_1C0 = data->unk_1C0 + 1;
                return;
            }
            data->unk_1C0 = 0;
            data->unk_1C4 = 5;
            return;
        case 5:
            if (data->unk_1C0 == 0) {
                data->unk_1C0 = data->unk_1C0 + 1;
                BtlSprite_SetAnimFromTable(&data->base.sprite, 4, 1);
                data->base.flags18C &= ~1;
                data->base.actor.flags &= ~ACTOR_FLAG_NO_TARGET_MARKER;
                BtlSprite_SetAnimFromTable(&data->base.sprite, 4, 1);
                func_ov003_020cb578(&data->base.actor, 1);
                BtlEnmAi_FaceMainCentre(&data->base);
                data->base.actor.position.x = RNG_Next((func_ov003_020cb744(0) >> 12) + 1) << 12;
                data->base.actor.position.y = RNG_Next((func_ov003_020cb7a4(0) >> 12) + 1) << 12;
                data->base.actor.position.z = 0;
                BtlSe_PlayPanned(SEIDX_SE_006_SPLUSH, BtlStage_ToScreenX(0, data->base.actor.position.x));
            }
            if (SpriteMgr_IsAnimationFinished(&data->base.sprite.sprite) == 0) {
                return;
            }
            func_ov010_02127460(data, (void*)func_ov010_02127550);
            return;
    }
}

static void func_ov010_021282b8(BtlEnm006* data) {
    if (data->unk_1C0 == 0) {
        data->unk_1C0++;
        data->base.actor.zVelocity = data->unk_1DC = data->unk_1E0 = data->unk_1E4 = 0;
    }
    if (BtlEnmAi_UpdateMainStagger(&data->base, 6) != 0) {
        return;
    }
    func_ov010_02127460(data, (void*)func_ov010_02127550);
}

static void func_ov010_02128314(BtlEnm006* data) {
    if (data->unk_1C0 == 0) {
        data->unk_1C0++;
        data->unk_1E4              = 0;
        data->unk_1E0              = 0;
        data->unk_1DC              = 0;
        data->base.actor.zVelocity = 0;
        data->base.actor.xVelocity = FX_Mul(data->base.actor.xVelocity, 0x2800);
        if (((u32)data->ext.ug.unk_1F5 << 30) >> 31 == 0) {
            data->base.actor.flags &= ~ACTOR_FLAG_NO_FLINCH;
        }
        data->base.actor.flags &= ~ACTOR_FLAG_LAUNCHED;
    }
    if (BtlEnmAi_UpdateMainStagger(&data->base, 9) != 0) {
        return;
    }
    func_ov010_02127460(data, (void*)func_ov010_02127550);
}

static void func_ov010_021283c0(BtlEnm006* data) {
    if (data->unk_1C0 == 0) {
        data->unk_1C0++;
        data->unk_1DC = data->unk_1E0 = data->unk_1E4 = 0;
        if (((u32)data->ext.ug.unk_1F5 << 30) >> 31 == 0) {
            data->base.actor.flags &= ~ACTOR_FLAG_NO_FLINCH;
        }
    }
    if (BtlEnmAi_UpdateSpecialWait(&data->base, 0, 9) != 0) {
        return;
    }
    func_ov010_02127460(data, (void*)func_ov010_02127550);
}

static void func_ov010_02128434(BtlEnm006* data) {
    if (data->unk_1C0 == 0) {
        data->unk_1C0++;
        data->unk_1DC = data->unk_1E0 = data->unk_1E4 = 0;
    }
    if (BtlEnmAi_UpdateMainDefeat(&data->base) == 0) {
        data->unk_1CC = 0;
    }
}

static void func_ov010_0212847c(s32* outX, s32* outY, BtlEnm006* data, s32 index) {
    s32 i = index;
    s32 lo;
    s32 hi;
    s32 midLo;
    s32 midHi;
    s32 rad;

    if (i < 0) {
        s32 d = i - 5;
        i     = i + 10 * (ABS(d) / 6);
    }
    i %= 10;

    s32 v = data->base.actor.radius;
    rad   = (s32)(v > 0 ? (f32)(v * 0x1000) + 0.5f : (f32)(v * 0x1000) - 0.5f);

    lo    = func_ov003_020cb744(0);
    hi    = func_ov003_020cb7a4(0);
    midLo = lo >> 1;
    midHi = hi >> 1;

    switch (i) {
        case 0:
            *outX = rad;
            *outY = midHi;
            return;
        case 1:
            *outX = rad + 0x30000;
            *outY = midHi - 0x20000;
            return;
        case 2:
            *outX = midLo - 0x30000;
            *outY = midHi - 0x20000;
            return;
        case 3:
            *outX = midLo + 0x30000;
            *outY = midHi + 0x20000;
            return;
        case 4:
            *outX = lo - 0x31000 - rad;
            *outY = midHi + 0x20000;
            return;
        case 5:
            *outX = lo - 0x1000 - rad;
            *outY = midHi;
            return;
        case 6:
            *outX = lo - 0x31000 - rad;
            *outY = midHi - 0x20000;
            return;
        case 7:
            *outX = midLo + 0x30000;
            *outY = midHi - 0x20000;
            return;
        case 8:
            *outX = midLo - 0x30000;
            *outY = midHi + 0x20000;
            return;
        case 9:
            *outX = rad + 0x30000;
            *outY = midHi + 0x20000;
            return;
        default:
            return;
    }
}

static s32 func_ov010_02128624(BtlEnm006* data) {
    s32 bestD = 0x7FFFFFFF;
    s32 bestI = -1;
    s32 x;
    s32 y;
    s32 i;
    for (i = 0; i < 10; i++) {
        func_ov010_0212847c(&x, &y, data, i);
        s32 flip = data->base.actor.isFlipped;
        if (flip == 0) {
            if (x > data->base.actor.position.x) {
                continue;
            }
        }
        if (flip == 1) {
            if (x < data->base.actor.position.x) {
                continue;
            }
        }
        s32 d = func_ov003_020cba2c(data->base.actor.position.x, data->base.actor.position.y, x, y);
        if (d < bestD) {
            bestD = d;
            bestI = i;
        }
    }
    if (bestI == -1) {
        if (data->base.actor.position.x < func_ov003_020cb764(1)) {
            bestI = 0;
        } else {
            bestI = 5;
        }
    }
    return bestI;
}

static s32 func_ov010_021286e8(BtlEnm006* data, s32 x1, s32 y1, s16* outHalf, s32* outWord) {
    u16 sector[4];
    u16 a;
    u16 b;
    s32 angle;
    s32 i;

    angle     = func_ov003_020cba14(data->base.actor.position.x, data->base.actor.position.y, x1, y1);
    a         = 0x182D;
    b         = 0x67D2;
    sector[0] = a;
    sector[1] = b;
    sector[2] = a + 0x8000;
    sector[3] = b + 0x8000;

    for (i = 0; i < 4; i++) {
        u32 d = (u16)(sector[i] - angle);
        if (d < 0xAAA || d > 0xF6BE) {
            break;
        }
    }

    switch (i) {
        case 0:
            *outHalf = 1;
            *outWord = 1;
            return 1;
        case 1:
            *outHalf = 1;
            *outWord = 0;
            return 0;
        case 2:
            *outHalf = 2;
            *outWord = 0;
            return 0;
        case 3:
            *outHalf = 2;
            *outWord = 1;
            return 1;
    }
    *outHalf = 0;
    s32 v    = data->base.actor.position.x;
    if (v < x1) {
        v        = 1;
        *outWord = 1;
    } else {
        *outWord = 0;
    }
    return v;
}

static void func_ov010_02128820(BtlEnm006* data, s32 arg1) {
    s16 h;
    s32 o1a;
    s32 o1b;
    s32 o2a;
    s32 o2b;
    s32 w;

    if (arg1 == 0) {
        data->unk_1EC = func_ov010_02128624(data);
        data->unk_1F0 = 0;
    }
    if (data->unk_1F0 != 0) {
        goto tail;
    }

    func_ov010_0212847c(&o1a, &o1b, data, data->unk_1EC);
    func_ov010_0212847c(&o2a, &o2b, data, data->unk_1EC + 1);

    if (arg1 == 0) {
        Vec toOwner;
        Vec edge;
        toOwner.x = data->base.actor.position.x - o1a;
        toOwner.y = data->base.actor.position.y - o1b;
        toOwner.z = 0;
        edge.x    = o2a - o1a;
        edge.y    = o2b - o1b;
        edge.z    = 0;
        if (Vec_DotProduct(&toOwner, &edge) >= 0) {
            data->ext.ug.unk_1F5 = (data->ext.ug.unk_1F5 & ~1) | 1;
        } else {
            data->ext.ug.unk_1F5 &= ~1;
        }
    }

    data->unk_1D0 = o1a;
    data->unk_1D4 = o1b;
    data->unk_1D8 = 0;
    func_ov010_021286e8(data, o1a, o1b, &h, &w);
    BtlSprite_SetAnimFromTable(&data->base.sprite, h, 0);
    BtlEnmAi_SetFacing(&data->base, w);
    data->unk_1F2 = func_ov010_02128a6c(data, (void*)0x2800);

    if ((u32)(data->ext.ug.unk_1F5 << 31) >> 31 == 1) {
        data->unk_1EC -= 1;
    } else {
        data->unk_1EC += 1;
    }
    data->unk_1EC += 10;
    data->unk_1EC %= 10;

tail:
    if (data->unk_1F0 < data->unk_1F2) {
        if (func_ov010_02128ac8(data) >= 0x2800) {
            goto bump;
        }
    }
    data->unk_1DC = data->unk_1E0 = data->unk_1E4 = data->unk_1F0 = 0;
    return;
bump:
    data->unk_1F0 = data->unk_1F0 + 1;
}

static s32 func_ov010_02128a08(BtlEnm006* data, s32 arg1) {
    if (arg1 == 0) {
        data->unk_1F0 = 0;
    }
    func_ov010_02128820(data, arg1);
    if ((data->base.sprite.sprite.cellIndex - 1) % 4 == 0) {
        if (data->base.sprite.sprite.frameTimer == 1) {
            BtlSe_PlayPanned(SEIDX_SE_006_WATER_MOVES, BtlStage_ToScreenX(0, data->base.actor.position.x));
        }
    }
    return 1;
}

static s16 func_ov010_02128a6c(BtlEnm006* data, void* arg1) {
    return func_ov003_020cb910(&data->unk_1DC, &data->unk_1E0, &data->unk_1E4, data->base.actor.position.x,
                               data->base.actor.position.y, data->base.actor.position.z, data->unk_1D0, data->unk_1D4,
                               data->unk_1D8, arg1);
}

static s32 func_ov010_02128ac8(BtlEnm006* data) {
    return func_ov003_020cba54(data->base.actor.position.x, data->base.actor.position.y, data->base.actor.position.z,
                               data->unk_1D0, data->unk_1D4, data->unk_1D8);
}

static s32 func_ov010_02128b00(void) {
    s32 lo = func_ov003_020cb3c4(0, 5);
    s32 hi = func_ov003_020cb3c4(0, 0x3C);
    s32 t  = ((hi - lo) << 11) + 0x1000;
    return ((u32)FX_Divide(t * 0x64, t + 0x3000) << 4) >> 16;
}

static BattleActor* func_ov010_02128b48(void) {
    s32           hits = func_ov003_020cb498(0, 0x3C, (void*)func_ov010_02128c3c, 0);
    Enm006PickCtx ctx;
    if (hits != 0 && RNG_Next(0x64) >= 0x14) {
        goto pick;
    }
    return gBattle->player;
pick:
    ctx.remaining = RNG_Next(hits);
    func_ov003_020cb498(0, 0x3C, (void*)func_ov010_02128c6c, &ctx);
    return &ctx.picked->base.actor;
}

static s32 func_ov010_02128bcc(void* arg0, void* arg1) {
    BtlEnm006* data = arg0;
    if (func_ov003_020cc354(arg1) != 0) {
        return 0;
    }
    s32 flip = data->base.actor.isFlipped == 0 ? 0x8000 : -0x8000;
    return func_ov003_020cc38c(arg1, data->base.actor.position.x + flip, data->base.actor.position.y + 0x8000,
                               data->base.actor.position.z, 0x18000, 0x20000, 0x20000);
}

static s32 func_ov010_02128c3c(void* arg0, BtlEnm006* unit) {
    s32 v = unit->base.group;
    if (v < -1) {
        goto zero;
    }
    if (v == 5) {
        goto zero;
    }
    if (v < 0x3C) {
        goto one;
    }
zero:
    return 0;
one:
    return 1;
}

static s32 func_ov010_02128c6c(s32 arg0, BtlEnm006* unit, Enm006PickCtx* ctx) {
    s32 v = unit->base.group;
    if (v < -1) {
        goto zero;
    }
    if (v == 5) {
        goto zero;
    }
    if (v < 0x3C) {
        goto body;
    }
zero:
    return 0;
body:
    s32 c = ctx->remaining;
    if (c < 0) {
        return 0;
    }
    if (c == 0) {
        ctx->picked = unit;
    }
    ctx->remaining = ctx->remaining - 1;
    return 0;
}

static s32 func_ov010_02128cbc(s32 arg0, BtlEnm006* unit, BtlEnm006* data) {
    if (unit->base.group == 5) {
        return 0;
    }
    if (unit->base.actor.flags & ACTOR_FLAG_DEFEATED) {
        return 0;
    }
    if (func_ov010_02128bcc(data, unit) == 0) {
        goto zero;
    }
    func_ov010_02127110(data, unit);
    return arg0 == 0;
zero:
    return 0;
}

static void func_ov010_02128d20(BtlEnm006* data, u16 arg1) {
    data->unk_1E8 = data->unk_1E8 + arg1;
    if (data->unk_1E8 >= 4) {
        data->unk_1E8 = 3;
    } else {
        BtlSprite_SetPaletteSource(&data->base.sprite, data_ov010_021292f4[data->base.spriteIndex][data->unk_1E8]);
        data->base.sprite.basePaletteSource    = data->base.sprite.sprite.unk3C;
        data->base.sprite.basePalette          = data->base.sprite.sprite.paletteData;
        data->base.actor.baseArgs.powerPercent = (s16)((((s32)(data->unk_1E8 << 12) / 3 + 0x1000) * 0x64) >> 12);
    }
    data->base.actor.flags |= ACTOR_FLAG_NO_FLINCH;
}

static s32 func_ov010_02128dbc(TaskPool* pool, Task* task, void* args, s32 stage) {
    void* data = task->data;
    switch (stage) {
        case 0:
            return func_ov010_02128e0c(data, args);
        case 1:
            return func_ov010_02128e80(data);
        case 2:
            return func_ov010_02128fe8(data);
        case 3:
            return func_ov010_02128ff8(data);
    }
    return 1;
}

static s32 func_ov010_02128e0c(BtlEnm006* data, void* arg1) {
    MI_CpuSet(data, 0, 0x200);
    BtlEnmMgr_InitActor(&data->base, arg1);
    BtlEnmAi_LoadMainSprite(&data->base);
    BtlEnmAi_FacePlayer(&data->base);
    BtlCollision_SetDisabled(&data->base.collider, 1);
    func_ov010_02127460(data, (void*)func_ov010_02127500);
    data->unk_1CC = 1;
    data->unk_1DC = 0;
    data->unk_1E0 = 0;
    data->unk_1E4 = 0;
    data->unk_1E8 = 0;
    return 1;
}

static s32 func_ov010_02128e80(BtlEnm006* data) {
    data->base.actor.zVelocity = 0;
    if (data->unk_1C8 != (void*)func_ov010_02127500) {
        if (BtlEnmMgr_IsPausedForSpecial(data) != 0) {
            return 1;
        }
    }
    switch (BtlActor_PopPendingCommand(&data->base.actor)) {
        case ACTOR_CMD_HIT:
            func_ov010_02127460(data, (void*)func_ov010_021282b8);
            data->base.actor.zVelocity = 0;
            break;
        case ACTOR_CMD_KNOCKDOWN:
            func_ov010_02127460(data, (void*)func_ov010_02128314);
            break;
        case ACTOR_CMD_DEFEAT:
            func_ov010_02127460(data, (void*)func_ov010_02128434);
            break;
        case ACTOR_CMD_FEAT:
            data->base.actor.flags |= ACTOR_FLAG_TOUCHED;
            if (data->base.actor.flags != 0) {
                break;
            }
            func_ov010_02127460(data, (void*)func_ov010_021283c0);
            break;
    }
    data->base.actor.position.x += data->unk_1DC;
    data->base.actor.position.y += data->unk_1E0;
    data->base.actor.position.z += data->unk_1E4;
    if (data->unk_1C8 != NULL) {
        ((void (*)(BtlEnm006*))data->unk_1C8)(data);
    }
    u16 flag = data->ext.ug.unk_1F6[0];
    if (flag != 0) {
        if ((data->base.flags18C & 1) || data->base.sprite.animTableIndex == 0xD || data->base.sprite.animTableIndex == 0xF) {
            func_ov010_02128d20(data, flag);
            data->ext.ug.unk_1F6[0] = 0;
        }
    }
    data->base.actor.flags |= ACTOR_FLAG_HIDDEN;
    BtlEnmAi_UpdateMain(&data->base);
    return data->unk_1CC;
}

static s32 func_ov010_02128fe8(BtlEnm006* data) {
    BtlEnmAi_Render(&data->base);
    return 1;
}

static s32 func_ov010_02128ff8(BtlEnm006* data) {
    BtlEnmAi_ReleaseMain(&data->base);
    return 1;
}
