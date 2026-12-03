#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlCollision.h"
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

#include <nitro/mi/cpumem.h>

static s16 func_ov010_02126830(BtlEnm006* data, void* arg1);
static s32 func_ov010_021269d0(TaskPool* pool, Task* task, void* args, s32 stage);
static s32 func_ov010_02126a20(BtlEnm006*, void*);
static s32 func_ov010_02126a94(BtlEnm006*);

/// One corner of the hexagon the RG patrols, relative to the screen centre.
typedef struct Enm006Waypoint {
    /* 0x00 */ s32 x;
    /* 0x04 */ s32 y;
    /* 0x08 */ u16 anim;   // movement animation for the leg that ends here
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ s32 unk_0C; // facing for that leg
} Enm006Waypoint;          // Size: 0x10

static void func_ov010_021259e8(BtlEnm006*);
static void func_ov010_02125c80(BtlEnm006*);
static void func_ov010_02125b28(BtlEnm006*);
static s32  func_ov010_021265ac(BtlEnm006*, s32);
static void func_ov010_02125de4(BtlEnm006*);
static char data_ov010_021293a4[20];
static s32  func_ov010_0212688c(BtlEnm006* data);
static s32  func_ov010_021268c4(void* arg0, void* arg1);
static s32  func_ov010_02126c18(BtlEnm006* data);
static s32  func_ov010_02126c28(BtlEnm006* data);

const TaskHandle Tsk_BtlEnm006_RG = {data_ov010_021293a4, func_ov010_021269d0, 0x1FC};

/// Palette per variant (`unk_080`) and damage level (`unk_1E8`).
static const u16 data_ov010_02129238[3][4] = {
    {19, 20, 21, 22},
    {19, 20, 21, 22},
    {19, 20, 21, 22},
};

static const Enm006Waypoint data_ov010_02129250[6] = {
    { 0x60000,        0, 2, 0, 1},
    { 0x40000, -0x18000, 2, 0, 0},
    {-0x40000, -0x18000, 0, 0, 0},
    {-0x60000,        0, 1, 0, 0},
    {-0x40000,  0x18000, 1, 0, 1},
    { 0x40000,  0x18000, 0, 0, 1},
};

static char data_ov010_021293a4[20] = "Tsk_BtlEnm006_RG";

static void func_ov010_02125910(BtlEnm006* data, void* arg1) {
    BtlEnmAi_ResetState(&data->base);
    data->unk_1C8 = arg1;
    data->unk_1C4 = 0;
    data->unk_1C0 = 0;
}

static void func_ov010_02125938(BtlEnm006* data) {
    if (BtlEnmAi_ClaimSubAttackSlot(data) != 0) {
        if (RNG_Next(0x64) < 0x4B) {
            func_ov010_02125910(data, (void*)func_ov010_02125c80);
        } else {
            func_ov010_02125910(data, (void*)func_ov010_02125de4);
        }
    } else {
        func_ov010_02125910(data, (void*)func_ov010_021259e8);
    }
}

static void func_ov010_02125998(BtlEnm006* data) {
    if (data->unk_1C0 == 0) {
        data->unk_1C0++;
        data->base.unk_188 = data->base.partner->unk_188;
    }
    if (BtlEnmAi_UpdateEntrance(&data->base) != 0) {
        return;
    }
    func_ov010_02125910(data, (void*)func_ov010_021259e8);
}

static void func_ov010_021259e8(BtlEnm006* data) {
    s32 arrived;
    if (((u16*)data->base.unk_188)[1] != 0) {
        data->unk_1DC = data->unk_1E0 = data->unk_1E4 = 0;
        func_ov010_02125910(data, (void*)func_ov010_02125b28);
        return;
    }
    if (data->unk_1C0 == 0) {
        BattleEnemyParams* g       = BtlEnmMgr_GetParams(&data->base);
        data->base.subIdleBase     = ((-(data->unk_1E8 << 11) / 3 + 0x1000) * g->subIdleBase) >> 12;
        data->base.subAttackChance = ((data->unk_1E8 << 11) / 3 + 0x1000) * g->subAttackChance >> 12;
        data->unk_1C2              = BtlEnmAi_RollIdleTime(&data->base);
    }
    arrived = func_ov010_021265ac(data, data->unk_1C0);
    if (data->unk_1C0 >= data->unk_1C2 && arrived != 0 && data->base.actor.position.y == func_ov003_020cb7a4(1) >> 1) {
        if (BtlEnmAi_RollAttack(&data->base) != 0) {
            func_ov010_02125938(data);
            return;
        }
        data->unk_1C0 = 1;
        data->unk_1C2 = BtlEnmAi_RollIdleTime(&data->base);
        return;
    }
    data->unk_1C0 = data->unk_1C0 + 1;
}

static void func_ov010_02125b28(BtlEnm006* data) {
    BattleSprite* cs = &data->base.sprite;
    switch (data->unk_1C4) {
        case 0:
            if (data->unk_1C0 == 0) {
                data->unk_1C0++;
                BtlSprite_SetAnimFromTable(cs, 3, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&cs->sprite) == 0) {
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
                data->unk_1C2 = 1;
            }
            if (data->unk_1C0 < data->unk_1C2) {
                data->unk_1C0++;
                return;
            }
            data->unk_1C0 = 0;
            data->unk_1C4 = 2;
            return;
        case 2:
            if (data->unk_1C0 == 0) {
                data->unk_1C0++;
                data->base.flags18C &= ~1;
                data->base.actor.flags &= ~ACTOR_FLAG_NO_TARGET_MARKER;
                BtlSprite_SetAnimFromTable(cs, 4, 1);
                func_ov003_020cb578(&data->base.actor, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&cs->sprite) == 0) {
                return;
            }
            func_ov010_02125910(data, (void*)func_ov010_021259e8);
            return;
    }
}

static void func_ov010_02125c80(BtlEnm006* data) {
    switch (data->unk_1C4) {
        case 0:
            if (BtlEnmAi_UpdateFlash(&data->base) != 0) {
                return;
            }
            data->unk_1C0 = 0;
            data->unk_1C4 = 1;
            return;
        case 1:
            if (data->unk_1C0 == 0) {
                BtlSprite_SetAnimFromTable(&data->base.sprite, 0xC, 0);
                if (data->base.actor.position.x < func_ov003_020cb744(1) >> 1) {
                    data->unk_1D0 = (func_ov003_020cb744(1) >> 1) + 0x60000;
                } else {
                    data->unk_1D0 = (func_ov003_020cb744(1) >> 1) - 0x60000;
                }
                data->unk_1D4 = data->base.actor.position.y;
                data->unk_1D8 = data->base.actor.position.z;
                data->unk_1C2 = func_ov010_02126830(data, (void*)0x4000);
                BtlEnmAi_FaceSubCentre(&data->base);
            }
            if (data->base.sprite.sprite.cellIndex == 1 && data->base.sprite.sprite.frameTimer == 1) {
                BtlSe_PlayPanned(SEIDX_SE_006_WATER_MOVEL, BtlStage_ToScreenX(1, data->base.actor.position.x));
            }
            BtlEnmAi_AttackAt(0x51, &data->base, data->base.actor.position.x, data->base.actor.position.y,
                              data->base.actor.position.z);
            if (data->unk_1C0 < data->unk_1C2) {
                data->unk_1C0 = data->unk_1C0 + 1;
                return;
            }
            func_ov010_02125910(data, (void*)func_ov010_021259e8);
            BtlEnmAi_ReleaseSubAttackSlot(&data->base);
            return;
    }
}

static void func_ov010_02125de4(BtlEnm006* data) {
    BattleSprite* cs = &data->base.sprite;
    switch (data->unk_1C4) {
        case 0:
            if (data->unk_1C0 == 0) {
                data->unk_1C0 = data->unk_1C0 + 1;
                if ((u32)RNG_Next(0x64) < 0x1E) {
                    data->ext.rg.unk_1F4 = (data->ext.rg.unk_1F4 & ~3) | 1;
                } else {
                    data->ext.rg.unk_1F4 = data->ext.rg.unk_1F4 & ~3;
                }
                data->ext.rg.unk_1F8 = -1;
            }
            if (BtlEnmAi_UpdateFlash(&data->base) != 0) {
                return;
            }
            data->unk_1C0 = 0;
            data->unk_1C4 = 1;
            return;
        case 1:
            if (data->unk_1C0 == 0) {
                data->unk_1C0 = data->unk_1C0 + 1;
                BtlSprite_SetAnimFromTable(cs, 3, 1);
                BtlEnmAi_FaceSubCentre(&data->base);
                BtlSe_PlayPanned(SEIDX_SE_006_SPLUSH, BtlStage_ToScreenX(1, data->base.actor.position.x));
            }
            if (SpriteMgr_IsAnimationFinished(&cs->sprite) == 0) {
                return;
            }
            data->unk_1C0 = 0;
            data->unk_1C4 = 2;
            return;
        case 2:
            if (data->unk_1C0 == 0) {
                data->base.flags18C |= 1;
                data->base.actor.flags |= ACTOR_FLAG_NO_TARGET_MARKER;
                data->base.flags18C |= 1;
                func_ov003_020cb578(&data->base.actor, 0);
                s32 v = (u32)((s32)data->ext.rg.unk_1F4 << 30) >> 30;
                switch (v) {
                    case 0:
                        data->unk_1C2 = 0x3C;
                        break;
                    case 1:
                        data->unk_1C2 = 0x78;
                        break;
                    case 2:
                        data->unk_1C2 = 0x1E;
                        break;
                }
            }
            if (data->unk_1C0 < data->unk_1C2) {
                data->unk_1C0 = data->unk_1C0 + 1;
                return;
            }
            data->unk_1C0 = 0;
            data->unk_1C4 = 3;
            return;
        case 3:
            if (data->unk_1C0 == 0) {
                data->unk_1C0 = data->unk_1C0 + 1;
                BtlSprite_SetAnimFromTable(cs, 0xD, 1);
                data->base.flags18C &= ~1;
                if (data->base.actor.isFlipped == 0) {
                    data->base.actor.position.x = gBattle->stages[1].centerX + 0x10000;
                } else {
                    data->base.actor.position.x = gBattle->stages[1].centerX - 0x10000;
                }
                data->base.actor.position.y = gBattle->stages[1].centerY;
                data->base.actor.position.z = 0;
                if (data->base.actor.isFlipped == 1) {
                    data->base.actor.position.x = data->base.actor.position.x - 0xB000;
                } else {
                    data->base.actor.position.x = data->base.actor.position.x + 0xB000;
                }
            }
            if (data->base.sprite.sprite.cellIndex == 0xF && data->base.sprite.sprite.frameTimer == 1) {
                BtlSe_PlayPanned(SEIDX_SE_006_WATER_SIGN, BtlStage_ToScreenX(1, data->base.actor.position.x));
            }
            if (SpriteMgr_IsAnimationFinished(&cs->sprite) == 0) {
                return;
            }
            data->unk_1C0 = 0;
            data->unk_1C4 = 4;
            return;
        case 4:
            if (data->unk_1C0 == 0) {
                data->unk_1C0 = data->unk_1C0 + 1;
                BtlSprite_SetAnimFromTable(cs, 0xE, 1);
                data->base.actor.flags &= ~ACTOR_FLAG_NO_TARGET_MARKER;
                func_ov003_020cb578(&data->base.actor, 1);
                BtlEnmAi_TurnAround(&data->base);
                BtlSe_PlayPanned(SEIDX_SE_006_VOC_BITE, BtlStage_ToScreenX(1, data->base.actor.position.x));
            }
            if (data->base.sprite.sprite.cellIndex == 6 && data->base.sprite.sprite.frameTimer == 1) {
                BtlSe_PlayPanned(SEIDX_SE_006_BITE, BtlStage_ToScreenX(1, data->base.actor.position.x));
            }
            if (data->base.sprite.sprite.cellIndex == 9 && data->base.sprite.sprite.frameTimer == 1) {
                BtlSe_PlayPanned(SEIDX_SE_006_SPLUSH_SP, BtlStage_ToScreenX(1, data->base.actor.position.x));
            }
            if (data->base.sprite.sprite.cellIndex == 4 && data->base.sprite.sprite.frameTimer == 1) {
                void* t = gBattle->partner;
                if (func_ov010_021268c4(data, t) != 0) {
                    data->ext.rg.unk_1F8 = func_ov010_021270a8(data, t);
                }
            }
            if (data->base.sprite.sprite.cellIndex < 9) {
                if (data->base.actor.isFlipped == 0) {
                    data->base.actor.position.x = data->base.actor.position.x + 0x800;
                } else {
                    data->base.actor.position.x = data->base.actor.position.x - 0x800;
                }
            }
            if (SpriteMgr_IsAnimationFinished(&cs->sprite) == 0) {
                return;
            }
            data->unk_1C0 = 0;
            if ((u32)((s32)data->ext.rg.unk_1F4 << 30) >> 30 == 1 && data->ext.rg.unk_1F8 == -1) {
                data->ext.rg.unk_1F4 = (data->ext.rg.unk_1F4 & ~3) | 2;
                data->unk_1C4        = 2;
                return;
            }
            data->unk_1C4 = 5;
            return;
        case 5:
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
            data->unk_1C4 = 6;
            return;
        case 6:
            if (data->unk_1C0 == 0) {
                data->unk_1C0 = data->unk_1C0 + 1;
                data->base.flags18C &= ~1;
                data->base.actor.flags &= ~ACTOR_FLAG_NO_TARGET_MARKER;
                BtlSprite_SetAnimFromTable(cs, 4, 1);
                func_ov003_020cb578(&data->base.actor, 1);
                if (data->base.actor.isFlipped == 0) {
                    data->base.actor.position.x = func_ov003_020cb764(1) + 0x60000;
                } else {
                    data->base.actor.position.x = func_ov003_020cb764(1) - 0x60000;
                }
                data->base.actor.position.y = func_ov003_020cb784(1);
                data->base.actor.position.z = 0;
                BtlEnmAi_FacePartner(&data->base);
                BtlSe_PlayPanned(SEIDX_SE_006_SPLUSH, BtlStage_ToScreenX(1, data->base.actor.position.x));
            }
            if (SpriteMgr_IsAnimationFinished(&cs->sprite) == 0) {
                return;
            }
            func_ov010_02125910(data, (void*)func_ov010_021259e8);
            BtlEnmAi_ReleaseSubAttackSlot(&data->base);
            return;
    }
}

static void func_ov010_0212636c(BtlEnm006* data) {
    if (data->unk_1C0 == 0) {
        data->unk_1C0++;
        data->unk_1DC = data->unk_1E0 = data->unk_1E4 = 0;
    }
    if (BtlEnmAi_UpdateSubStagger(&data->base, 6) != 0) {
        return;
    }
    func_ov010_02125910(data, (void*)func_ov010_021259e8);
}

static void func_ov010_021263c4(BtlEnm006* data) {
    if (data->unk_1C0 == 0) {
        data->unk_1C0++;
        data->unk_1DC = data->unk_1E0 = data->unk_1E4 = 0;
    }
    if (BtlEnmAi_UpdateSpecialWait(&data->base, 0, 9) != 0) {
        return;
    }
    func_ov010_02125910(data, (void*)func_ov010_021259e8);
}

static s32 func_ov010_02126420(BtlEnm006* data) {
    s32 result = BtlEnmAi_UpdateSubDefeat(&data->base);
    if (result == 0) {
        data->unk_1CC = result = 0;
    }
    return result;
}

static s32 func_ov010_0212643c(BtlEnm006* data) {
    s32 bestD = 0x7FFFFFFF;
    s32 best  = 0x7FFFFFFF - 0x80000000;
    s32 cx    = func_ov003_020cb744(1);
    s32 cy    = func_ov003_020cb7a4(1);
    s32 i;

    for (i = 0; i < 6; i++) {
        if (data->base.actor.isFlipped == 0 && data_ov010_02129250[i].x + (cx >> 1) > data->base.actor.position.x) {
            continue;
        }
        if (data->base.actor.isFlipped == 1 && data_ov010_02129250[i].x + (cx >> 1) < data->base.actor.position.x) {
            continue;
        }
        s32 px = data_ov010_02129250[i].x;
        s32 py = data_ov010_02129250[i].y;
        s32 d  = func_ov003_020cba2c(data->base.actor.position.x, data->base.actor.position.y, px + (cx >> 1), py + (cy >> 1));
        if (d < bestD) {
            bestD = d;
            best  = i;
        }
    }
    if (best == 0x7FFFFFFF - 0x80000000) {
        best = (data->base.actor.position.x < (cx >> 1)) ? 3 : 0;
    }

    s32 next = best + 1;
    next %= 6;
    Vec toOwner;
    Vec edge;
    toOwner.x = data->base.actor.position.x - (data_ov010_02129250[best].x + (cx >> 1));
    toOwner.y = data->base.actor.position.y - (data_ov010_02129250[best].y + (cy >> 1));
    toOwner.z = 0;
    edge.x    = data_ov010_02129250[next].x - data_ov010_02129250[best].x;
    edge.y    = data_ov010_02129250[next].y - data_ov010_02129250[best].y;
    edge.z    = 0;
    if (Vec_DotProduct(&toOwner, &edge) >= 0) {
        data->ext.rg.unk_1F4 |= 4;
    } else {
        data->ext.rg.unk_1F4 &= ~4;
    }
    return best;
}

static s32 func_ov010_021265ac(BtlEnm006* data, s32 arg1) {
    if (arg1 == 0) {
        data->unk_1F0 = 0;
        data->unk_1EC = func_ov010_0212643c(data);
        if (((u32)data->ext.rg.unk_1F4 << 29) >> 31 == 1) {
            data->unk_1EC = data->unk_1EC + 1;
        } else {
            data->unk_1EC = data->unk_1EC - 1;
        }
        data->unk_1EC += 6;
        data->unk_1EC %= 6;
    }
    if (data->unk_1F0 == 0) {
        u16 v;
        if (((u32)data->ext.rg.unk_1F4 << 29) >> 31 == 1) {
            data->unk_1EC = data->unk_1EC - 1;
        } else {
            data->unk_1EC = data->unk_1EC + 1;
        }
        data->unk_1EC += 6;
        data->unk_1EC %= 6;
        data->unk_1D0 = data_ov010_02129250[data->unk_1EC].x + (func_ov003_020cb744(1) >> 1);
        data->unk_1D4 = data_ov010_02129250[data->unk_1EC].y + (func_ov003_020cb7a4(1) >> 1);
        data->unk_1D8 = 0;
        if (arg1 == 0) {
            v = 0;
            if (data->unk_1D0 < data->base.actor.position.x) {
                arg1 = 0;
            } else {
                arg1 = 1;
            }
        } else {
            if (((u32)data->ext.rg.unk_1F4 << 29) >> 31 != 1) {
                goto reflected;
            }
            {
                s32 idx = (data->unk_1EC + 1) % 6;
                v       = data_ov010_02129250[idx].anim;
                arg1    = data_ov010_02129250[idx].unk_0C ^ 1;
                if (v == 2) {
                    v = 1;
                    goto restart;
                }
                if (v == 1) {
                    v = 2;
                }
            }
            goto restart;
        reflected: {
            s32 idx = data->unk_1EC;
            v       = data_ov010_02129250[idx].anim;
            arg1    = data_ov010_02129250[idx].unk_0C;
        }
        restart:;
        }
        BtlSprite_SetAnimFromTable(&data->base.sprite, v, 0);
        BtlEnmAi_SetFacing(&data->base, arg1);
    }
    func_ov010_02126830(data, (void*)0x2000);
    if ((data->base.sprite.sprite.cellIndex - 1) % 4 == 0) {
        if (data->base.sprite.sprite.frameTimer == 1) {
            BtlSe_PlayPanned(SEIDX_SE_006_WATER_MOVES, BtlStage_ToScreenX(1, data->base.actor.position.x));
        }
    }
    if (func_ov010_0212688c(data) >= 0x2000) {
        goto bump;
    }
    data->base.homeX            = data->base.actor.position.x;
    data->base.homeY            = data->base.actor.position.y;
    data->base.homeZ            = data->base.actor.position.z;
    data->base.actor.position.x = data->unk_1D0;
    data->base.actor.position.y = data->unk_1D4;
    data->base.actor.position.z = data->unk_1D8;
    data->unk_1DC = data->unk_1E0 = data->unk_1E4 = 0;
    data->unk_1F0                                 = 0;
    return 1;
bump:
    data->unk_1F0 = data->unk_1F0 + 1;
    return 0;
}

static s16 func_ov010_02126830(BtlEnm006* data, void* arg1) {
    return func_ov003_020cb910(&data->unk_1DC, &data->unk_1E0, &data->unk_1E4, data->base.actor.position.x,
                               data->base.actor.position.y, data->base.actor.position.z, data->unk_1D0, data->unk_1D4,
                               data->unk_1D8, arg1);
}

static s32 func_ov010_0212688c(BtlEnm006* data) {
    return func_ov003_020cba54(data->base.actor.position.x, data->base.actor.position.y, data->base.actor.position.z,
                               data->unk_1D0, data->unk_1D4, data->unk_1D8);
}

static s32 func_ov010_021268c4(void* arg0, void* arg1) {
    BtlEnm006* data = arg0;
    if (func_ov003_020cc354(arg1) != 0) {
        return 0;
    }
    s32 flip = data->base.actor.isFlipped == 0 ? 0x8000 : -0x8000;
    return func_ov003_020cc38c(arg1, data->base.actor.position.x + flip, data->base.actor.position.y + 0x8000,
                               data->base.actor.position.z, 0x10000, 0x10000, 0x20000);
}

static void func_ov010_02126934(BtlEnm006* data, u16 arg1) {
    data->unk_1E8 = data->unk_1E8 + arg1;
    if (data->unk_1E8 >= 4) {
        data->unk_1E8 = 3;
    } else {
        BtlSprite_SetPaletteSource(&data->base.sprite, data_ov010_02129238[data->base.spriteIndex][data->unk_1E8]);
        data->base.sprite.basePaletteSource    = data->base.sprite.sprite.unk3C;
        data->base.sprite.basePalette          = data->base.sprite.sprite.paletteData;
        data->base.actor.baseArgs.powerPercent = (s16)((((s32)(data->unk_1E8 << 12) / 3 + 0x1000) * 0x64) >> 12);
    }
    data->base.actor.flags |= ACTOR_FLAG_NO_FLINCH;
}

static s32 func_ov010_021269d0(TaskPool* pool, Task* task, void* args, s32 stage) {
    void* data = task->data;
    switch (stage) {
        case 0:
            return func_ov010_02126a20(data, args);
        case 1:
            return func_ov010_02126a94(data);
        case 2:
            return func_ov010_02126c18(data);
        case 3:
            return func_ov010_02126c28(data);
    }
    return 1;
}

static s32 func_ov010_02126a20(BtlEnm006* data, void* arg1) {
    MI_CpuSet(data, 0, 0x1FC);
    BtlEnmMgr_InitActor(&data->base, arg1);
    BtlEnmAi_LoadSubSprite(&data->base);
    BtlEnmAi_FacePartner(&data->base);
    data->base.actor.flags |= ACTOR_FLAG_HIDDEN;
    func_ov010_02125910(data, (void*)func_ov010_02125998);
    data->unk_1CC = 1;
    data->unk_1DC = 0;
    data->unk_1E0 = 0;
    data->unk_1E4 = 0;
    data->unk_1E8 = 0;
    return 1;
}

static s32 func_ov010_02126a94(BtlEnm006* data) {
    s32 flag = 0;
    if (data->unk_1C8 != (void*)func_ov010_02125998) {
        if (BtlEnmMgr_IsPausedForSpecial(data) != 0) {
            return 1;
        }
    }
    if (data->unk_1C8 == (void*)func_ov010_02125de4) {
        flag = 1;
    }
    switch (BtlActor_PopPendingCommand(&data->base.actor)) {
        case ACTOR_CMD_HIT:
        case ACTOR_CMD_KNOCKDOWN:
            if (flag == 0) {
                BtlCollision_SetDisabled(&data->base.collider, 0);
                func_ov010_02125910(data, (void*)func_ov010_0212636c);
            }
            break;
        case ACTOR_CMD_DEFEAT:
            if (data->base.flags18C & 0x10) {
                data->base.flags18C |= 0x20;
            } else {
                func_ov010_02125910(data, (void*)func_ov010_02126420);
            }
            break;
        case ACTOR_CMD_FEAT:
            data->base.actor.flags |= ACTOR_FLAG_TOUCHED;
            if (data->base.actor.flags != 0) {
                break;
            }
            func_ov010_02125910(data, (void*)func_ov010_021263c4);
            break;
    }
    data->base.actor.position.x += data->unk_1DC;
    data->base.actor.position.y += data->unk_1E0;
    data->base.actor.position.z += data->unk_1E4;
    if (data->unk_1C8 != NULL) {
        ((void (*)(BtlEnm006*))data->unk_1C8)(data);
    }
    u16* p    = data->base.unk_188;
    u16  step = p[1];
    if (step != 0) {
        if ((data->base.flags18C & 1) || data->base.sprite.animTableIndex == 0xD) {
            func_ov010_02126934(data, step);
            p[1] = 0;
        }
    }
    data->base.actor.flags |= ACTOR_FLAG_HIDDEN;
    BtlEnmAi_UpdateSub(&data->base);
    return data->unk_1CC;
}

static s32 func_ov010_02126c18(BtlEnm006* data) {
    BtlEnmAi_RenderNoise(data);
    return 1;
}

static s32 func_ov010_02126c28(BtlEnm006* data) {
    BtlEnmAi_ReleaseNoise(data);
    return 1;
}
