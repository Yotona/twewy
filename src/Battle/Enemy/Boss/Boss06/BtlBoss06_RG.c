#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss06.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmAnim.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Tasks/BtlPop.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include "Engine/File/DatMgr.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/Math/Random.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "FixedPoint.h"
#include <nitro/fx.h>
#include <nitro/mi/cpumem.h>

struct BtlBoss06_RG;

typedef void (*BtlBoss06RGCallback)(struct BtlBoss06_RG*);

/// One step of a keyframed offset: show (x, y) for `duration` frames; a duration of -1 ends the list.
typedef struct BtlBoss06Keyframe {
    /* 0x0 */ s16 duration;
    /* 0x2 */ s16 x;
    /* 0x4 */ s16 y;
} BtlBoss06Keyframe;

/// Plays a BtlBoss06Keyframe list; x/y hold the current offset.
typedef struct BtlBoss06KeyframeAnim {
    /* 0x0 */ s16                      timer;
    /* 0x2 */ s16                      index;
    /* 0x4 */ const BtlBoss06Keyframe* frames;
    /* 0x8 */ s16                      x;
    /* 0xA */ s16                      y;
} BtlBoss06KeyframeAnim;

typedef struct BtlBoss06_RG {
    /* 0x000 */ BattleEnemyActor      base;
    /* 0x1C0 */ BattleSprite          sprite_1C0;
    /* 0x220 */ u8                    unk_220[4];
    /* 0x224 */ BattleAnimSeq         spriteSequence;
    /* 0x230 */ BattleSprite          sprite_230[3];
    /* 0x350 */ BtlBoss06KeyframeAnim offsetAnims[4];
    /* 0x380 */ s16                   unk_380;
    /* 0x382 */ u16                   unk_382;
    /* 0x384 */ s32                   unk_384;
    /* 0x388 */ s32                   unk_388;
    /* 0x38C */ u32                   unk_38C;
    /* 0x390 */ BtlBoss06RGCallback   unk_390;
    /* 0x394 */ s16                   unk_394;
    /* 0x396 */ s8                    unk_396;
    /* 0x397 */ s8                    unk_397;
    /* 0x398 */ s8                    unk_398;
    /* 0x399 */ s8                    unk_399;
    /* 0x39A */ s16                   unk_39A;
    /* 0x39C */ Data*                 unk_39C;
    /* 0x3A0 */ void*                 unk_3A0;
    /* 0x3A4 */ s32                   unk_3A4;
    /* 0x3A8 */ s32                   unk_3A8;
} BtlBoss06_RG; // Size: 0x3AC

static void func_ov021_020f1bd8(BtlBoss06_RG* rg);
static void func_ov021_020f1d5c(BtlBoss06_RG* rg);
static s32  BtlBoss06_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlBoss06_RG = {"Tsk_BtlBoss06_RG", BtlBoss06_RG_RunTask, sizeof(BtlBoss06_RG)};

static BtlBoss06Keyframe data_ov021_020f7d3c[2] = {
    { 8, 6, 3},
    {-1, 0, 0},
};

static BtlBoss06Keyframe data_ov021_020f7d48[2] = {
    { 8, 2, 1},
    {-1, 0, 0},
};

static BtlBoss06Keyframe data_ov021_020f7d30[2] = {
    { 1, 2, 10},
    {-1, 0,  0},
};

static BtlBoss06Keyframe data_ov021_020f7cf4[2] = {
    { 2, 5, 8},
    {-1, 0, 0},
};

static BtlBoss06Keyframe data_ov021_020f7d24[2] = {
    { 8, 2, 4},
    {-1, 0, 0},
};

static BtlBoss06Keyframe data_ov021_020f7d00[2] = {
    { 2, 3, 8},
    {-1, 0, 0},
};

static BtlBoss06Keyframe data_ov021_020f7d0c[2] = {
    { 1, 3, 8},
    {-1, 0, 0},
};

static BtlBoss06Keyframe data_ov021_020f7d18[2] = {
    { 2, 2, 10},
    {-1, 0,  0},
};

static BtlBoss06Keyframe data_ov021_020f7ce8[2] = {
    { 1, 5, 8},
    {-1, 0, 0},
};

static BtlBoss06Keyframe data_ov021_020f7d54[3] = {
    { 1, 8, 3},
    { 1, 7, 3},
    {-1, 0, 0},
};

static BtlBoss06Keyframe data_ov021_020f7d66[3] = {
    { 1, 8, 6},
    { 1, 7, 6},
    {-1, 0, 0},
};

static BtlBoss06Keyframe data_ov021_020f7d78[3] = {
    { 1, 13, 5},
    { 1, 12, 5},
    {-1,  0, 0},
};

static BtlBoss06Keyframe data_ov021_020f7d8a[4] = {
    {12, 13, 4},
    { 4,  9, 4},
    { 8,  3, 4},
    {-1,  0, 0},
};

static BtlBoss06Keyframe data_ov021_020f7da2[4] = {
    {12, 19, 3},
    { 4, 14, 3},
    { 8,  7, 2},
    {-1,  0, 0},
};

static BtlBoss06Keyframe data_ov021_020f7dba[4] = {
    {12, 14, 1},
    { 4,  9, 1},
    { 8,  3, 1},
    {-1,  0, 0},
};

static BtlBoss06Keyframe data_ov021_020f7e0e[5] = {
    {12, -1, 1},
    {17,  3, 8},
    {18,  7, 6},
    {19,  2, 4},
    {-1,  0, 0},
};

static BtlBoss06Keyframe data_ov021_020f7dd2[5] = {
    { 1, -1, 0},
    { 1,  0, 0},
    { 1,  1, 0},
    { 1,  0, 0},
    {-1,  0, 0},
};

static BtlBoss06Keyframe data_ov021_020f7df0[5] = {
    {12, -1,  1},
    {17,  2, 10},
    {18, 12,  5},
    {19,  6,  2},
    {-1,  0,  0},
};

static BtlBoss06Keyframe data_ov021_020f7e2c[5] = {
    {12, -1, 1},
    {17,  5, 8},
    {18,  7, 3},
    {19,  2, 1},
    {-1,  0, 0},
};

static u16 gBoss06RGCounter;

static BtlBoss06_RG* gBoss06RG;

static s16 func_ov021_020f1080(void) {
    s16 i;

    if (gBoss06RG->unk_397 == 0) {
        return 255;
    }
    if (gBoss06RG->unk_399 != -1) {
        return gBoss06RG->unk_399;
    }
    for (i = 0; i < 3; i++) {
        if ((gBoss06RG->unk_397 >> i) & 1) {
            if (((gBoss06RG->unk_398 >> i) & 1) != 1) {
                return i;
            }
        }
    }
    s16 count = 0;
    for (i = 0; i < 3; i++) {
        if ((gBoss06RG->unk_397 >> i) & 1) {
            count++;
        }
    }
    s16 rnd = RNG_Next(count);
    for (i = 0; i < 3; i++) {
        if ((gBoss06RG->unk_397 >> i) & 1) {
            if (rnd == 0) {
                return i;
            }
            rnd--;
        }
    }
    return i;
}

s16 func_ov021_020f1174(void) {
    s32 result;

    if (gBoss06RG->unk_396 == 0) {
        return 255;
    }
    for (result = 0; result < 3; result++) {
        if ((gBoss06RG->unk_396 >> result) & 1) {
            break;
        }
    }
    return result;
}

void func_ov021_020f11bc(s16 part, s32* x, s32* y, s32* z) {
    BtlBoss06_RG* boss       = gBoss06RG;
    Vec           offsets[3] = {
        {-311296, 0, -114688},
        { -32768, 0,  -81920},
        { 122880, 0,  188416}
    };

    if (!((boss->unk_396 >> part) & 1)) {
        return;
    }
    *x = boss->base.actor.position.x + offsets[part].x;
    *y = boss->base.actor.position.y + offsets[part].y;
    *z = boss->base.actor.position.z + offsets[part].z;
}

static void func_ov021_020f1268(s32 part) {
    gBoss06RG->unk_396 |= 1 << part;
    gBoss06RG->unk_399 = -1;
    switch (part) {
        case 0:
            BtlSprite_SetAnimFromTable(&gBoss06RG->sprite_230[0], 13, 0);
#ifdef REGION_USA
            gBoss06RG->unk_382 = 1;
#endif
            break;
        case 1:
            BtlSprite_SetAnimFromTable(&gBoss06RG->sprite_230[1], 15, 0);
#ifdef REGION_USA
            gBoss06RG->unk_382 = 1;
#endif
            break;
        case 2:
            BtlSprite_SetAnimFromTable(&gBoss06RG->sprite_230[2], 17, 0);
#ifdef REGION_USA
            gBoss06RG->unk_382 = 1;
#endif
            break;
    }
    gBoss06RG->unk_39A = 0;
}

static void func_ov021_020f134c(void) {
    BtlSprite_SetAnimFromTable(&gBoss06RG->sprite_230[0], 12, 0);
    BtlSprite_SetAnimFromTable(&gBoss06RG->sprite_230[1], 14, 0);
    BtlSprite_SetAnimFromTable(&gBoss06RG->sprite_230[2], 16, 0);
    gBoss06RG->unk_396 = 0;
}

void func_ov021_020f13b0(void) {
    BtlSprite_SetAnimFromTable(&gBoss06RG->sprite_230[0], 12, 0);
    BtlSprite_SetAnimFromTable(&gBoss06RG->sprite_230[1], 14, 0);
    BtlSprite_SetAnimFromTable(&gBoss06RG->sprite_230[2], 16, 0);
    gBoss06RG->unk_398 = gBoss06RG->unk_398 | gBoss06RG->unk_396;
    gBoss06RG->unk_396 = 0;
}

void func_ov021_020f142c(u8 part) {
    if (part != 255) {
        gBoss06RG->unk_397 |= 1 << part;
        gBoss06RG->unk_399 = part;
        gBoss06RG->unk_394 = 1200;
    }
}

static void func_ov021_020f1474(BtlBoss06_RG* rg, void (*callback)(BtlBoss06_RG*)) {
    BtlEnmAi_ResetState(&rg->base);
    rg->unk_390 = callback;
    rg->unk_38C = 0;
    rg->unk_384 = 0;
}

static void func_ov021_020f1498(BtlBoss06KeyframeAnim* anim, const BtlBoss06Keyframe* frames) {
    anim->frames = frames;
    anim->timer  = 0;
    anim->index  = 0;
    anim->x      = frames->x;
    anim->y      = frames->y;
}

static void func_ov021_020f14bc(BtlBoss06KeyframeAnim* anim) {
    const BtlBoss06Keyframe* frames = anim->frames;

    if (frames != NULL) {
        BtlBoss06Keyframe* frame = &frames[anim->index];
        anim->x                  = frame->x;
        anim->y                  = frame->y;
        if (frame->duration != -1) {
            anim->timer++;
            if (anim->timer > frame->duration) {
                anim->timer = 0;
                anim->index++;
                if (frame[1].duration == -1) {
                    anim->index = 0;
                }
            }
        }
    }
}

static void func_ov021_020f1540(BtlBoss06KeyframeAnim* anim, s16* x, s16* y) {
    if (anim->frames != NULL) {
        *x += anim->x;
        *y += anim->y;
    }
}

static void func_ov021_020f1570(BtlBoss06KeyframeAnim* anim) {
    anim->x      = 0;
    anim->y      = 0;
    anim->frames = NULL;
}

static void func_ov021_020f1584(BtlBoss06_RG* rg) {
    s32 screenX;
    s32 screenY;
    s32 screenZ;
    s16 part = func_ov021_020f1174();

    if (part != 255) {
        if (rg->unk_39A == 0) {
            func_ov021_020f11bc(part, &screenX, &screenY, &screenZ);
            BtlEnmMgr_PlaySe(1, SEIDX_SE_B011_KOUKYUU_OKURI, screenX);
            rg->unk_39A = 68;
        }
        rg->unk_39A--;
    } else {
        s32 nextPart = func_ov021_020f1080();
        if (nextPart != 255) {
            rg->unk_394++;
            if (rg->unk_394 >= 1200) {
                rg->unk_394 = 0;
                func_ov021_020f1268(nextPart);
            }
        }
    }
}

static void func_ov021_020f1634(BtlBoss06_RG* rg) {
    if (gBoss06PatternStep == 8) {
        if (rg->unk_390 != func_ov021_020f1d5c) {
            func_ov021_020f1474(rg, func_ov021_020f1d5c);
            func_ov021_020f134c();
            rg->unk_397 = 0;
        }
    }
}

static void func_ov021_020f1678(BtlBoss06_RG* rg) {
    if (gBattle->state == 2) {
        func_ov021_020f1474(rg, func_ov021_020f1bd8);
    }
}

// Nonmatching
static void func_ov021_020f16a8(BtlBoss06_RG* rg) {
    Vec position;

    switch (rg->unk_38C) {
        case 0:
            BtlEnmAnim_SeqRestart(&rg->base, &data_ov021_020f7308, &rg->spriteSequence, data_ov021_020f72f4, 1);
            func_ov021_020f1498(&rg->offsetAnims[3], data_ov021_020f7dd2);
            func_ov021_020f1498(&rg->offsetAnims[0], data_ov021_020f7d00);
            func_ov021_020f1498(&rg->offsetAnims[1], data_ov021_020f7cf4);
            func_ov021_020f1498(&rg->offsetAnims[2], data_ov021_020f7d18);
            BtlSprite_LoadFromTable(1, &rg->sprite_1C0, &BtlBoss06_Idens[14], data_ov021_020f7428, 19, 4, 25);
            rg->unk_3A4 = 1;
            BtlEnmMgr_PlaySe(1, SEIDX_SE_B011_SWORD_BOMB01, rg->base.actor.position.x);
            gBoss06RGCounter = 0;
            rg->unk_38C++;
            break;
        case 1:
            gBoss06RGCounter++;
            if (gBoss06RGCounter >= 6) {
                BtlEnmMgr_PlaySe(1, SEIDX_SE_B011_SWORD_BOMB01, rg->base.actor.position.x);
                gBoss06RGCounter = 0;
            }
            if (rg->unk_384 >= 90) {
                BtlSprite_SetAnimFromTable(&rg->sprite_1C0, 20, 0);
                BtlEnmMgr_PlaySe(1, SEIDX_SE_B011_SWORD_BOMB02, rg->base.actor.position.x);
                rg->unk_38C++;
                gBoss06RGCounter = 0;
            }
            rg->unk_384++;
            break;
        case 2:
            gBoss06RGCounter++;
            if (gBoss06RGCounter >= 12) {
                BtlEnmMgr_PlaySe(1, SEIDX_SE_B011_SWORD_BOMB02, rg->base.actor.position.x);
                gBoss06RGCounter = 0;
            }
            if (rg->unk_384 >= 180) {
                BtlSprite_Release(&rg->sprite_1C0);
                rg->unk_3A4 = 0;
                BtlEnmAnim_SeqRestart(&rg->base, &data_ov021_020f7308, &rg->spriteSequence, data_ov021_020f7590, 1);
                func_ov021_020f1570(&rg->offsetAnims[3]);
                func_ov021_020f1498(&rg->offsetAnims[0], data_ov021_020f7d8a);
                func_ov021_020f1498(&rg->offsetAnims[1], data_ov021_020f7dba);
                func_ov021_020f1498(&rg->offsetAnims[2], data_ov021_020f7da2);
                position.x = rg->base.actor.position.x;
                position.y = rg->base.actor.position.y;
                position.z = rg->base.actor.position.z;
                EasyTask_CreateTask(&gBattle->mainPool, &Tsk_BtlBoss06_SwordBom, NULL, 0, NULL, &position);
                BtlEnmMgr_PlaySe(1, SEIDX_SE_B011_SWORD_BOMB03, rg->base.actor.position.x);
                BtlEnmAi_PlaySe(&rg->base, SEIDX_KITA_N_BTL_FB06);
                rg->unk_38C++;
            }
            rg->unk_384++;
            break;
        case 3:
            if (BtlEnmAnim_SeqIsFinished(&rg->spriteSequence)) {
                func_ov021_020f1474(rg, func_ov021_020f1bd8);
            }
            break;
    }
}

static void func_ov021_020f198c(BtlBoss06_RG* rg) {
    rg->unk_384++;
    switch (rg->unk_38C) {
        default:
            break;
        case 0:
            BtlEnmMgr_PlaySe(1, SEIDX_SE_B011_KOUKYUU_KYUUSHUU01, rg->base.actor.position.x);
            BtlEnmAnim_SeqRestart(&rg->base, &data_ov021_020f7308, &rg->spriteSequence, data_ov021_020f72ec, 1);
            func_ov021_020f1498(&rg->offsetAnims[0], data_ov021_020f7d0c);
            func_ov021_020f1498(&rg->offsetAnims[1], data_ov021_020f7ce8);
            func_ov021_020f1498(&rg->offsetAnims[2], data_ov021_020f7d30);
            rg->unk_38C++;
            break;
        case 1:
            if (BtlEnmAnim_SeqIsFinished(&rg->spriteSequence)) {
                BtlEnmAnim_SeqRestart(&rg->base, &data_ov021_020f7308, &rg->spriteSequence, data_ov021_020f72fc, 0);
                func_ov021_020f1498(&rg->offsetAnims[0], data_ov021_020f7d66);
                func_ov021_020f1498(&rg->offsetAnims[1], data_ov021_020f7d54);
                func_ov021_020f1498(&rg->offsetAnims[2], data_ov021_020f7d78);
                rg->unk_38C++;
            }
            break;
        case 2:
            if (rg->unk_384 > 52) {
                BtlEnmAnim_SeqRestart(&rg->base, &data_ov021_020f7308, &rg->spriteSequence, data_ov021_020f72e4, 1);
                func_ov021_020f1498(&rg->offsetAnims[0], data_ov021_020f7d24);
                func_ov021_020f1498(&rg->offsetAnims[1], data_ov021_020f7d48);
                func_ov021_020f1498(&rg->offsetAnims[2], data_ov021_020f7d3c);
                rg->unk_38C++;
            }
            break;
        case 3:
            if (BtlEnmAnim_SeqIsFinished(&rg->spriteSequence)) {
                func_ov021_020f1474(rg, func_ov021_020f1bd8);
                rg->unk_380 = 0;
                if (func_ov021_020f1174() != 255) {
                    func_ov021_020f134c();
                    BtlSprite_SetAnimFromTable(&rg->sprite_230[0], 12, 0);
                    BtlSprite_SetAnimFromTable(&rg->sprite_230[1], 14, 0);
                    BtlSprite_SetAnimFromTable(&rg->sprite_230[2], 16, 0);
                    s16 maxHp = (rg->base.actor.maxHp * 10) / 100;
                    BtlMgr_AddUnitHp(1, &rg->base.actor, maxHp);
                    BtlPop_Num_Spawn(1, maxHp, &rg->base.actor, 1);
                    BtlEnmMgr_PlaySe(1, SEIDX_SE_B011_KOUKYUU_KYUUSHUU02, rg->base.actor.position.x);
                }
            }
            break;
    }
}

static void func_ov021_020f1bd8(BtlBoss06_RG* rg) {
    if (rg->unk_384 == 0) {
        BtlEnmAnim_SeqRestart(&rg->base, &data_ov021_020f7308, &rg->spriteSequence, data_ov021_020f75a0, 0);
        func_ov021_020f1498(&rg->offsetAnims[0], data_ov021_020f7e0e);
        func_ov021_020f1498(&rg->offsetAnims[1], data_ov021_020f7e2c);
        func_ov021_020f1498(&rg->offsetAnims[2], data_ov021_020f7df0);
        rg->unk_388 = BtlEnmAi_RollIdleTime(&rg->base);
    }
    rg->unk_384++;
    if (rg->unk_384 >= rg->unk_388) {
        if (BtlEnmAi_RollAttack(&rg->base)) {
            func_ov021_020f1474(rg, func_ov021_020f16a8);
        } else {
            rg->unk_388 = BtlEnmAi_RollIdleTime(&rg->base);
            rg->unk_384 = 1;
        }
    }
    if (rg->unk_396) {
        rg->unk_380++;
        if (rg->unk_380 > 600) {
            func_ov021_020f1474(rg, func_ov021_020f198c);
        }
    } else {
        rg->unk_380 = 0;
    }
}

static void func_ov021_020f1cf0(BtlBoss06_RG* rg) {
    func_ov021_020f1474(rg, func_ov021_020f1bd8);
}

static void func_ov021_020f1d04(BtlBoss06_RG* rg) {}

static void func_ov021_020f1d08(BtlBoss06_RG* rg) {
    if (rg->unk_3A4) {
        BtlSprite_Release(&rg->sprite_1C0);
        rg->unk_3A4 = 0;
    }
    if ((gBattle->flags & BATTLE_FLAG_SPECIAL) == 0) {
        func_ov021_020f1474(rg, func_ov021_020f1bd8);
    }
}

static void func_ov021_020f1d5c(BtlBoss06_RG* rg) {
    if (rg->unk_384 == 0) {
        BtlEnmAnim_SeqRestart(&rg->base, &data_ov021_020f7308, &rg->spriteSequence, data_ov021_020f75a0, 0);
        func_ov021_020f1498(&rg->offsetAnims[0], data_ov021_020f7e0e);
        func_ov021_020f1498(&rg->offsetAnims[1], data_ov021_020f7e2c);
        func_ov021_020f1498(&rg->offsetAnims[2], data_ov021_020f7df0);
        if (rg->unk_3A4) {
            BtlSprite_Release(&rg->sprite_1C0);
            rg->unk_3A4 = 0;
        }
        rg->unk_384++;
    }
}

static s32 BtlBoss06_RG_Init(TaskPool* pool, Task* task, void* args) {
    Data*         data;
    BtlBoss06_RG* rg = task->data;

    MI_CpuSet(rg, 0, sizeof(*rg));
    gBoss06RG = rg;
    BtlEnmMgr_InitActor(&rg->base, args);
    BtlEnmMgr_GetSpriteDesc(&rg->base);
    rg->unk_3A8 = 1;
    rg->unk_3A4 = 0;
    rg->unk_396 = 0;
    rg->unk_399 = -1;
    rg->unk_397 = 0;
    rg->unk_398 = 0;
    rg->unk_394 = 0;
    rg->unk_380 = 0;
#ifdef REGION_USA
    rg->unk_382 = 0;
#endif
    rg->base.actor.position.x = gBattle->stages[1].width / 2;
    rg->base.homeX            = rg->base.actor.position.x;
    rg->base.actor.position.y = (gBattle->stages[1].height / 2) + I2F(128);
    rg->base.homeY            = rg->base.actor.position.y;
    rg->base.actor.position.z = -I2F(59);
    rg->base.homeZ            = -I2F(59);
    if (BinMgr_FindById(&BtlBoss06_Idens[13]) == NULL) {
        data = DatMgr_LoadRawData(2, NULL, 0, &BtlBoss06_Idens[13]);
    } else {
        data = DatMgr_LoadUncompressedBin(2, &BtlBoss06_Idens[13]);
    }
    rg->unk_39C = data;
    rg->unk_3A0 = Data_GetPackEntryData(data, 1);
    BtlEnmAnim_SeqStart(1, &rg->base, &data_ov021_020f7308, &rg->spriteSequence, data_ov021_020f75a0, rg->unk_3A0, 2, 0);
#ifdef REGION_USA
    BtlSprite_LoadFromTable(1, &rg->sprite_230[0], &BtlBoss06_Idens[12], data_ov021_020f7428, 12, 10, 20);
#else
    BtlSprite_LoadFromTable(1, &rg->sprite_230[0], &BtlBoss06_Idens[12], data_ov021_020f7428, 12, 10, 16);
#endif
    BtlSprite_LoadFromTable(1, &rg->sprite_230[1], &BtlBoss06_Idens[12], data_ov021_020f7428, 14, 11, 16);
    BtlSprite_LoadFromTable(1, &rg->sprite_230[2], &BtlBoss06_Idens[12], data_ov021_020f7428, 16, 12, 16);
    func_ov021_020f1570(&rg->offsetAnims[3]);
    func_ov021_020f1498(&rg->offsetAnims[0], data_ov021_020f7e0e);
    func_ov021_020f1498(&rg->offsetAnims[1], data_ov021_020f7e2c);
    func_ov021_020f1498(&rg->offsetAnims[2], data_ov021_020f7df0);
    func_ov021_020f1474(rg, func_ov021_020f1678);
    rg->base.actor.flags |= 0x8000000;
    rg->base.actor.flags |= 0x10;
    return 1;
}

static s32 BtlBoss06_RG_Update(TaskPool* pool, Task* task, void* args) {
    BtlBoss06_RG* rg = task->data;

    switch (BtlActor_PopPendingCommand(&rg->base.actor)) {
        case 0:
        case 2:
        case 4:
        case 5:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
            break;
        default:
            break;
        case 1:
            func_ov021_020f1474(rg, func_ov021_020f1cf0);
            break;
        case 3:
            if (rg->base.flags18C & 0x10) {
                rg->base.flags18C = rg->base.flags18C | 0x20;
            } else {
                func_ov021_020f1474(rg, func_ov021_020f1d04);
            }
            break;
        case 6:
            func_ov021_020f1474(rg, func_ov021_020f1d08);
            break;
    }
    func_ov021_020f1634(rg);
    func_ov021_020f1584(rg);
#ifdef REGION_USA
    switch (rg->unk_382) {
        case 1:
            EasyFade_FadeBothDisplays(FADER_SMOOTH, 16, 0x1000);
            rg->unk_382 = 2;
            break;
        case 2:
            EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x1000);
            rg->unk_382 = 0;
            break;
    }
#endif
    if (rg->unk_390 != NULL) {
        rg->unk_390(rg);
    }
    BtlEnmAnim_SeqUpdate(&rg->base, &data_ov021_020f7308, &rg->spriteSequence);
    BtlSprite_Update(&rg->base.sprite);
    BtlSprite_Update(&rg->sprite_230[0]);
    BtlSprite_Update(&rg->sprite_230[1]);
    BtlSprite_Update(&rg->sprite_230[2]);
    func_ov021_020f14bc(&rg->offsetAnims[3]);
    func_ov021_020f14bc(&rg->offsetAnims[0]);
    func_ov021_020f14bc(&rg->offsetAnims[1]);
    func_ov021_020f14bc(&rg->offsetAnims[2]);
    if (rg->unk_3A4) {
        BtlSprite_Update(&rg->sprite_1C0);
    }
    return rg->unk_3A8;
}

// Nonmatching
static s32 BtlBoss06_RG_Render(TaskPool* pool, Task* task, void* args) {
    BtlBoss06_RG* rg    = task->data;
    s16           baseX = BtlStage_ToScreenX(1, rg->base.actor.position.x);
    s16           baseY = BtlStage_ToScreenY(1, rg->base.actor.position.y, rg->base.actor.position.z);

    func_ov021_020f1540(&rg->offsetAnims[3], &baseX, &baseY);
    BtlSprite_SetPosition(&rg->base.sprite, baseX, baseY);
    BtlSprite_SetSortKey(&rg->base.sprite, rg->base.actor.position.y + 2);
    BtlSprite_Render(&rg->base.sprite);
    s16 posX = baseX;
    s16 posY = baseY;
    func_ov021_020f1540(&rg->offsetAnims[0], &posX, &posY);
    BtlSprite_SetPosition(&rg->sprite_230[0], posX, posY);
    BtlSprite_SetSortKey(&rg->sprite_230[0], rg->base.actor.position.y + 3);
    BtlSprite_Render(&rg->sprite_230[0]);
    posX = baseX;
    posY = baseY;
    func_ov021_020f1540(&rg->offsetAnims[1], &posX, &posY);
    BtlSprite_SetPosition(&rg->sprite_230[1], posX, posY);
    BtlSprite_SetSortKey(&rg->sprite_230[1], rg->base.actor.position.y + 1);
    BtlSprite_Render(&rg->sprite_230[1]);
    posX = baseX;
    posY = baseY;
    func_ov021_020f1540(&rg->offsetAnims[2], &posX, &posY);
    BtlSprite_SetPosition(&rg->sprite_230[2], posX, posY);
    BtlSprite_SetSortKey(&rg->sprite_230[2], rg->base.actor.position.y + 3);
    BtlSprite_Render(&rg->sprite_230[2]);
    if (rg->unk_3A4) {
        BtlSprite_SetPosition(&rg->sprite_1C0, baseX, baseY);
        BtlSprite_SetSortKey(&rg->sprite_1C0, rg->base.actor.position.y + 1);
        BtlSprite_Render(&rg->sprite_1C0);
    }
    return 1;
}

static s32 BtlBoss06_RG_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlBoss06_RG* rg = task->data;

    if (rg->unk_3A4) {
        BtlSprite_Release(&rg->sprite_1C0);
    }
    BtlEnmAi_RemoveFromSubList(&rg->base);
    BtlEnmAi_ResetPalette((BattleNoiseActor*)rg);
    BtlSprite_Release(&rg->base.sprite);
    BtlSprite_Release(&rg->sprite_230[0]);
    BtlSprite_Release(&rg->sprite_230[1]);
    BtlSprite_Release(&rg->sprite_230[2]);
    DatMgr_ReleaseData(rg->unk_39C);
    return 1;
}

static s32 BtlBoss06_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlBoss06_RG_Init,
        .update     = BtlBoss06_RG_Update,
        .render     = BtlBoss06_RG_Render,
        .cleanup    = BtlBoss06_RG_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}
