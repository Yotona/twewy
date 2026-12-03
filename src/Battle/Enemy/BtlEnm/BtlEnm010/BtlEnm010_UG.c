#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlCollision.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlEnm/BtlEnm010.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "SpriteMgr.h"

#include <nitro/mi/cpumem.h>

typedef struct BtlEnm010Cooldown {
    /* 0x00 */ s16 unk_00; // base
    /* 0x02 */ s16 unk_02; // spread
} BtlEnm010Cooldown;

typedef struct BtlEnm010RngeShot {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ u16 unk_06;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
} BtlEnm010RngeShot; // Size: 0x10

static char data_ov011_0212cc8c[20];
static void func_ov011_0212a134(BtlEnm010UG* data);
static void func_ov011_0212a2ec(BtlEnm010UG* data);
static void func_ov011_0212a420(BtlEnm010UG* data);
static void func_ov011_0212a634(BtlEnm010UG* data);
static void func_ov011_0212a674(BtlEnm010UG* data);
static void func_ov011_0212aa20(BtlEnm010UG* data);
static void func_ov011_0212aee8(BtlEnm010UG* data);
static void func_ov011_0212af94(BtlEnm010UG* data);
static void func_ov011_0212b0a4(BtlEnm010UG* data);
static void func_ov011_0212b168(BtlEnm010UG* data);
static void func_ov011_0212b388(BtlEnm010UG* data);
static s32  func_ov011_0212b5d8(BtlEnm010UG* data, s32 arg1);
static s32  func_ov011_0212b6e0(BtlEnm010UG* data, s32 arg1);
static s32  func_ov011_0212b800(BtlEnm010UG* data, s32 arg1);
static s32  func_ov011_0212b890(BtlEnm010UG* data, s16* p, s16* q, s32 arg3);
static s32  func_ov011_0212b99c(TaskPool* pool, Task* task, void* args, s32 stage);
static s32  func_ov011_0212b9e4(TaskPool* pool, Task* task, void* args);
static s32  func_ov011_0212bac8(TaskPool* pool, Task* task, void* args);
static s32  func_ov011_0212bc84(TaskPool* pool, Task* task, void* args);
static s32  func_ov011_0212bcc8(TaskPool* pool, Task* task, void* args);
static s16  func_ov011_0212bce0(BtlEnm010UG* data, s32 arg1);
static void func_ov011_0212bd3c(BtlEnm010UG* p, s32 i);
static void func_ov011_0212bd90(BtlEnm010UG* p, s32 i);
static s32  func_ov011_0212bdbc(BtlEnm010UG* p, s32 i);

static void func_ov011_0212a78c(BtlEnm010UG* data);
static void func_ov011_0212ac0c(BtlEnm010UG* data);

/// Per-slot cooldown: a random value in `unk_00 +/- unk_02` frames.
static const BtlEnm010Cooldown data_ov011_0212c30c[1] = {
    {1200, 60},
};

static const char data_ov011_0212c310[8] = {0x00, 0x00, 0x32, 0x00, 0x32, 0x00, 0x00, 0x00};

static const char data_ov011_0212c318[8] = {0x00, 0x00, 0x32, 0x00, 0x32, 0x00, 0x00, 0x00};

static const char data_ov011_0212c320[8] = {0x00, 0x00, 0x32, 0x00, 0x32, 0x00, 0x00, 0x00};

static const char data_ov011_0212c328[8] = {0x00, 0x00, 0x32, 0x00, 0x32, 0x00, 0x00, 0x00};

static const s32 data_ov011_0212c330[3] = {4, 7, 2};

static const s32 data_ov011_0212c33c[4] = {0, 1, 0, 3};

static const s32 data_ov011_0212c34c[4] = {1, 1, 0, 2};

static const s32 data_ov011_0212c35c[4] = {30, 40, 50, 60};

static const TaskStages data_ov011_0212c36c = {
    .initialize = func_ov011_0212b9e4,
    .update     = func_ov011_0212bac8,
    .render     = func_ov011_0212bc84,
    .cleanup    = func_ov011_0212bcc8,
};

static const s32 data_ov011_0212c37c[5] = {1, 1, 2, 1, 0};

static const s32 data_ov011_0212c390[6] = {3, 1, 2, 1, 3, 0};

static const s32 data_ov011_0212c3a8[4][2] = {
    {1, 0},
    {1, 0},
    {2, 2},
    {3, 3},
};

/// `Tsk_BtlEnm010_Rnge` burst parameters, per variant slot and shot.
static const BtlEnm010RngeShot data_ov011_0212c3c8[4][2] = {
    {{3, 8192, 0, 819, 10, 0},        {0, 0, 0, 0, 0, 0}},
    {{5, 8192, 0, 819, 10, 0},        {0, 0, 0, 0, 0, 0}},
    {      {0, 0, 0, 0, 0, 0},        {0, 0, 0, 0, 0, 0}},
    {{4, 8192, 0, 819, 10, 0}, {3, 5462, 0, 1638, 30, 0}},
};

const TaskHandle data_ov011_0212c448 = {data_ov011_0212cc8c, func_ov011_0212b99c, 0x00000214};

static const void* data_ov011_0212cc7c[4] = {data_ov011_0212c310, data_ov011_0212c328, data_ov011_0212c318,
                                             data_ov011_0212c320};

static char data_ov011_0212cc8c[20] = {0x54, 0x61, 0x73, 0x6B, 0x5F, 0x42, 0x74, 0x6C, 0x45, 0x6E,
                                       0x6D, 0x30, 0x31, 0x30, 0x5F, 0x55, 0x47, 0x00, 0x00, 0x00};

static void func_ov011_02129ed0(BtlEnm010UG* data, void (*func)(BtlEnm010UG*)) {
    BtlEnmAi_ResetState(&data->base);
    data->unk_1C8 = func;
    data->unk_1C4 = 0;
    data->unk_1C0 = 0;
}

static void func_ov011_02129ef8(BtlEnm010UG* data) {
    void (*f)(BtlEnm010UG*);

    f = NULL;
    switch (func_ov003_020cb888(data_ov011_0212cc7c[data->base.spriteIndex], 4, RNG_Next(0x64))) {
        case 0:
            f = func_ov011_0212a134;
            break;
        case 1:
            f = func_ov011_0212a2ec;
            break;
        case 2:
            f = func_ov011_0212a420;
            break;
        case 3:
            f = func_ov011_0212a634;
            break;
    }
    func_ov011_02129ed0(data, f);
}

static void func_ov011_02129f80(BtlEnm010UG* data) {
    void (*f)(BtlEnm010UG*);
    s32 v;

    v = 0;
    f = NULL;
    switch (data->base.spriteIndex) {
        case 0:
            v = data_ov011_0212c37c[(u32)(data->unk_1F6) % 5];
            break;
        case 1:
            v = data_ov011_0212c390[(u32)(data->unk_1F6) % 6];
            break;
        case 2:
            if (func_ov011_0212bdbc(data, 0) != 0) {
                v = 5;
            } else {
                v = data_ov011_0212c330[RNG_Next(3)];
            }
            break;
        case 3:
            v = data_ov011_0212c3a8[((u32)data->unk_1F6 << 30) >> 30][(u32)RNG_Next(2)];
            break;
    }
    data->unk_1F6 = data->unk_1F6 + 1;
    switch (v) {
        case 0:
            f = func_ov011_0212a674;
            break;
        case 1:
            f = func_ov011_0212a78c;
            break;
        case 2:
            f = func_ov011_0212aa20;
            break;
        case 3:
            f = func_ov011_0212ac0c;
            break;
        case 4:
            f = func_ov011_0212aee8;
            break;
        case 5:
            f = func_ov011_0212af94;
            break;
        case 6:
            f = func_ov011_0212b0a4;
            break;
        case 7:
            f = func_ov011_0212b168;
            break;
    }
    func_ov011_02129ed0(data, f);
}

static void func_ov011_0212a10c(BtlEnm010UG* data) {
    if (BtlEnmAi_UpdateEntrance(&data->base) != 0) {
        return;
    }
    func_ov011_02129ed0(data, func_ov011_0212a134);
}

static void func_ov011_0212a134(BtlEnm010UG* data) {
    s32 v;

    switch (data->unk_1C4) {
        case 0:
            data->unk_1C2 = BtlEnmAi_RollIdleTime(&data->base);
            data->unk_1FC = 0;
            data->unk_1C0 = 0;
            data->unk_1C4 = 2;
            break;
        case 1:
            if (func_ov011_0212b800(data, data->unk_1C0) == 0) {
                data->unk_1C0 = 0;
                data->unk_1C4 = 2;
                break;
            }
            data->unk_1C0 = data->unk_1C0 + 1;
            break;
        case 2:
            v = data->base.actor.isFlipped;
            if ((v == 0 && data->base.actor.position.x < gBattle->player->position.x) ||
                (v == 1 && data->base.actor.position.x > gBattle->player->position.x))
            {
                if (data->unk_1FC == 3) {
                    func_ov011_02129ed0(data, func_ov011_0212aa20);
                    data->unk_1FC = 0;
                    return;
                }
                data->unk_1FC = data->unk_1FC + 1;
                data->unk_1C0 = 0;
                data->unk_1C4 = 1;
                return;
            }
            if (data->unk_1C0 == 0) {
                func_ov011_02125750(0, &data->base.sprite, 0);
                BtlSprite_SetAnimFromTable(&data->base.sprite, 0, 0);
                BtlSprite_Restart(&data->base.sprite);
            }
            if (data->unk_1C2 > 0) {
                data->unk_1C0 = data->unk_1C0 + 1;
            } else if (BtlEnmAi_RollAttack(&data->base) != 0) {
                func_ov011_02129f80(data);
            } else {
                func_ov011_02129ef8(data);
            }
            break;
    }
    data->unk_1C2 = data->unk_1C2 - 1;
}

static void func_ov011_0212a2ec(BtlEnm010UG* data) {
    s32 v;

    switch (data->unk_1C4) {
        case 0:
            if (data->unk_1C0 == 0) {
                data->unk_1DC = RNG_Next((func_ov003_020cb744(0) >> 12) + 1) << 12;
                data->unk_1E0 = RNG_Next((func_ov003_020cb7a4(0) >> 12) + 1) << 12;
                data->unk_1E4 = 0;
                v             = data->base.actor.isFlipped;
                if ((v == 0 && data->unk_1DC < data->base.actor.position.x) ||
                    (v == 1 && data->unk_1DC >= data->base.actor.position.x))
                {
                    data->unk_1C0 = 0;
                    data->unk_1C4 = 1;
                    return;
                }
            }
            if (func_ov011_0212b800(data, data->unk_1C0) == 0) {
                data->unk_1C0 = 0;
                data->unk_1C4 = 1;
                return;
            }
            data->unk_1C0 = data->unk_1C0 + 1;
            return;
        case 1:
            if (func_ov011_0212b5d8(data, data->unk_1C0) == 0) {
                func_ov011_02129ed0(data, func_ov011_0212a134);
                return;
            }
            data->unk_1C0 = data->unk_1C0 + 1;
            return;
    }
}

static void func_ov011_0212a420(BtlEnm010UG* data) {
    s32 v;

    switch (data->unk_1C4) {
        case 0:
            if (data->unk_1C0 == 0) {
                data->unk_1DC = RNG_Next((func_ov003_020cb744(0) >> 12) + 1) << 12;
                data->unk_1E0 = data->base.actor.position.y;
                data->unk_1E4 = 0;
                v             = data->base.actor.isFlipped;
                if ((v == 0 && data->unk_1DC < data->base.actor.position.x) ||
                    (v == 1 && data->unk_1DC >= data->base.actor.position.x))
                {
                    data->unk_1C0 = 0;
                    data->unk_1C4 = 1;
                    return;
                }
            }
            if (func_ov011_0212b800(data, data->unk_1C0) == 0) {
                data->unk_1C0 = 0;
                data->unk_1C4 = 1;
                return;
            }
            data->unk_1C0 = data->unk_1C0 + 1;
            return;
        case 1:
            if (func_ov011_0212b6e0(data, data->unk_1C0) == 0) {
                func_ov011_02129ed0(data, func_ov011_0212a134);
                return;
            }
            data->unk_1C0 = data->unk_1C0 + 1;
            return;
    }
}

static void func_ov011_0212a540(BtlEnm010UG* data) {
    s32 v;

    if (data->unk_1C0 == 0) {
        func_ov011_02125750(0, &data->base.sprite, 6);
        BtlSprite_SetAnimFromTable(&data->base.sprite, 0, 1);
        BtlEnmAi_FacePlayer(&data->base);
        v                           = 0 - 0x40000;
        data->base.actor.position.z = v;
        data->unk_1D0               = (data->base.actor.isFlipped == 0) ? v + 0x38000 : 0x8000;
        data->unk_1C0               = data->unk_1C0 + 1;
        BtlSe_PlayPanned(SEIDX_SE_010_TOSSHIN_TOBU, BtlStage_ToScreenX(0, data->base.actor.position.x));
    }
    if (data->base.sprite.sprite.cellIndex == 3 && data->base.sprite.sprite.frameTimer == 1) {
        data->unk_1D8 = 0x2800;
    }
    if (data->base.actor.position.z < 0) {
        return;
    }
    data->unk_1D8          = 0;
    data->unk_1D0          = 0;
    data->base.actor.flags = data->base.actor.flags & ~ACTOR_FLAG_UNCLAMPED_X;
    func_ov003_020cb520(&data->base.actor, 1);
    func_ov003_020cb594(&data->base, 1);
    func_ov011_02129ed0(data, func_ov011_0212a134);
}

static void func_ov011_0212a634(BtlEnm010UG* data) {
    s32 r;

    r             = func_ov011_0212b800(data, data->unk_1C0);
    data->unk_1C0 = data->unk_1C0 + 1;
    if (r != 0) {
        return;
    }
    func_ov011_02129ed0(data, func_ov011_0212a134);
}

static void func_ov011_0212a674(BtlEnm010UG* data) {
    s32 v;

    switch (data->unk_1C4) {
        case 0:
            v             = data->base.actor.position.x;
            data->unk_1DC = v;
            data->unk_1E0 = gBattle->player->position.y;
            v             = 0;
            data->unk_1E4 = v;
            if (func_ov011_0212b5d8(data, data->unk_1C0) == 0 || data->unk_1C0 >= 0x3C) {
                data->unk_1C0 = 0;
                data->unk_1C4 = 1;
                return;
            }
            data->unk_1C0 = data->unk_1C0 + 1;
            return;
        case 1:
            if (data->unk_1C0 == 0) {
                data->unk_1F8 = 0x1E;
                data->unk_1FA = 0xBD;
            }
            {
                s32 r;
                s32 old;

                old           = data->unk_1C0;
                data->unk_1C0 = old + 1;
                r             = func_ov011_0212b890(data, (s16*)&data->unk_1F8, &data->unk_1FA, old);
                if (data->unk_1F8 == 0 && data->unk_1FA == 0xBD) {
                    data->unk_208 = func_ov011_02127c84(&data->base);
                }
                if (r != 0) {
                    return;
                }
                func_ov011_02129ed0(data, func_ov011_0212a134);
            }
            return;
    }
}

static void func_ov011_0212a78c(BtlEnm010UG* data) {
    s32 v;
    s16 limit;
    s32 r;

    switch (data->unk_1C4) {
        case 0:
            v             = data->base.actor.position.x;
            data->unk_1DC = v;
            data->unk_1E0 = gBattle->player->position.y;
            v             = 0;
            data->unk_1E4 = v;
            if (func_ov011_0212b5d8(data, data->unk_1C0) == 0 || data->unk_1C0 >= 0x3C) {
                data->unk_1C0 = 0;
                data->unk_1C4 = 1;
                return;
            }
            data->unk_1C0 = data->unk_1C0 + 1;
            return;
        case 1:
            limit = data_ov011_0212c34c[data->base.spriteIndex] * 10 + 0x14;
            if (data->unk_1C0 == 0) {
                data->unk_1F8 = 0x14;
                data->unk_1FA = limit;
            }
            {
                s32 old;

                old           = data->unk_1C0;
                data->unk_1C0 = old + 1;
                r             = func_ov011_0212b890(data, (s16*)&data->unk_1F8, &data->unk_1FA, old);
            }
            if (data->unk_1F8 == 0 && data->unk_1FA % 10 == 0) {
                s32 q = (limit - data->unk_1FA) / 10;

                if (q < data_ov011_0212c34c[data->base.spriteIndex]) {
                    s32 bias;
                    u16 a5;

                    if (data->base.actor.isFlipped != 0) {
                        data->unk_1D0 = 0 - 0x4000;
                        bias          = 0x40000;
                        a5            = 0;
                    } else {
                        data->unk_1D0 = 0x4000;
                        bias          = 0 - 0x40000;
                        a5            = 0x8000;
                    }
                    data->unk_1E8 = 0;
                    {
                        s32 slot = data->base.spriteIndex;

                        data->unk_208 =
                            func_ov011_02127f6c(&data->base, bias, 0, 0 - 0x10000, data_ov011_0212c3c8[slot][q].unk_00, a5,
                                                data_ov011_0212c3c8[slot][q].unk_04, data_ov011_0212c3c8[slot][q].unk_08,
                                                data_ov011_0212c3c8[slot][q].unk_0C);
                    }
                }
            }
            if (data->unk_1D0 > 0) {
                data->unk_1E8 -= 0x333;
                if (data->unk_1D0 + data->unk_1E8 <= 0) {
                    data->unk_1D0 = 0;
                    data->unk_1E8 = 0;
                }
            } else if (data->unk_1D0 < 0) {
                data->unk_1E8 += 0x333;
                if (data->unk_1D0 + data->unk_1E8 >= 0) {
                    data->unk_1D0 = 0;
                    data->unk_1E8 = 0;
                }
            }
            if (r != 0) {
                return;
            }
            data->unk_1D0 = 0;
            data->unk_1E8 = 0;
            func_ov011_02129ed0(data, func_ov011_0212a134);
            return;
    }
}

static void func_ov011_0212aa20(BtlEnm010UG* data) {
    s32 bias;

    bias = (data->base.actor.isFlipped == 0) ? 0 - 0x60000 : 0x60000;
    if (data->unk_1C4 == 0 && data->unk_1C0 == 0) {
        data->unk_1C4 = (func_ov003_020cba2c(data->base.actor.position.x, data->base.actor.position.y,
                                             gBattle->player->position.x, gBattle->player->position.y) < 0x80000)
                            ? 1
                            : 0;
        data->unk_1C0 = 0;
    }
    switch (data->unk_1C4) {
        case 0:
            if (data->unk_1C0 == 0) {
                data->unk_1DC = (data->base.actor.position.x < gBattle->player->position.x)
                                    ? gBattle->player->position.x - 0x60000
                                    : gBattle->player->position.x + 0x60000;
                data->unk_1E0 = data->base.actor.position.y;
                data->unk_1E4 = 0;
            }
            if (func_ov011_0212b6e0(data, data->unk_1C0) == 0) {
                data->unk_1C0 = 0;
                data->unk_1C4 = 1;
                return;
            }
            data->unk_1C0 = data->unk_1C0 + 1;
            return;
        case 1:
            if (data->unk_1C0 == 0) {
                data->unk_1C0 = data->unk_1C0 + 1;
                func_ov011_02125750(0, &data->base.sprite, 3);
                BtlSprite_SetAnimFromTable(&data->base.sprite, 1, 1);
                BtlSe_PlayPanned(SEIDX_SE_010_TAILATTACK, BtlStage_ToScreenX(0, data->base.actor.position.x));
            }
            if (data->base.sprite.sprite.cellIndex == 6 && data->base.sprite.sprite.frameTimer == 1) {
                BtlSe_PlayPanned(SEIDX_SE_010_TAILATTACK_HIT, BtlStage_ToScreenX(0, data->base.actor.position.x));
            }
            if (data->base.sprite.sprite.cellIndex >= 5 && data->base.sprite.sprite.cellIndex <= 7) {
                BtlEnmAi_AttackAt(0x55, &data->base, data->base.actor.position.x + bias, data->base.actor.position.y,
                                  data->base.actor.position.z);
            }
            if (SpriteMgr_IsAnimationFinished(&data->base.sprite.sprite) == 0) {
                return;
            }
            func_ov011_02129ed0(data, func_ov011_0212a134);
            return;
    }
}

static void func_ov011_0212ac0c(BtlEnm010UG* data) {
    s32 v;

    switch (data->unk_1C4) {
        case 0:
            v             = data->base.actor.position.x;
            data->unk_1DC = v;
            data->unk_1E0 = gBattle->player->position.y;
            v             = 0;
            data->unk_1E4 = v;
            if (func_ov011_0212b5d8(data, data->unk_1C0) == 0 || data->unk_1C0 >= 0x3C) {
                data->unk_1C0 = 0;
                data->unk_1C4 = 1;
                return;
            }
            data->unk_1C0 = data->unk_1C0 + 1;
            return;
        case 1:
            if (data->unk_1C0 == 0) {
                data->unk_1C0 = data->unk_1C0 + 1;
                func_ov011_02125750(0, &data->base.sprite, 9);
                BtlSprite_SetAnimFromTable(&data->base.sprite, 0, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&data->base.sprite.sprite) == 0) {
                return;
            }
            data->unk_1C0 = 0;
            data->unk_1C4 = 2;
            return;
        case 2:
            if (data->unk_1C0 == 0) {
                BtlSprite_SetAnimFromTable(&data->base.sprite, 2, 0);
                data->unk_208 = func_ov011_02125b98(&data->base, 0);
                data->unk_1C2 = 0x4B;
            }
            if (data->unk_1C0 >= 0x28 && (data->unk_1C0 - 0x28) % 15 == 0) {
                s32 q = (data->unk_1C0 - 0x28) / 15;

                if (q > 0 && q < data_ov011_0212c33c[data->base.spriteIndex]) {
                    data->unk_208 = func_ov011_02125b98(&data->base, q);
                }
            }
            if (data->unk_1C0 >= 0x3C && (data->unk_1C0 - 0x3C) % 15 == 0) {
                s32 q = (data->unk_1C0 - 0x3C) / 15;

                if (q < data_ov011_0212c33c[data->base.spriteIndex]) {
                    data->unk_1D0 = (data->base.actor.isFlipped != 0) ? 0 - 0x4000 : 0x4000;
                    data->unk_1E8 = 0;
                }
                if (q == data_ov011_0212c33c[data->base.spriteIndex] - 1) {
                    BtlSprite_SetAnimFromTable(&data->base.sprite, 3, 1);
                }
            }
            if (data->unk_1D0 > 0) {
                data->unk_1E8 -= 0x333;
                if (data->unk_1D0 + data->unk_1E8 <= 0) {
                    data->unk_1D0 = 0;
                    data->unk_1E8 = 0;
                }
            } else if (data->unk_1D0 < 0) {
                data->unk_1E8 += 0x333;
                if (data->unk_1D0 + data->unk_1E8 >= 0) {
                    data->unk_1D0 = 0;
                    data->unk_1E8 = 0;
                }
            }
            if (SpriteMgr_IsAnimationFinished(&data->base.sprite.sprite) != 0) {
                func_ov011_02129ed0(data, func_ov011_0212a134);
                return;
            }
            data->unk_1C0 = data->unk_1C0 + 1;
            return;
    }
}

static void func_ov011_0212aee8(BtlEnm010UG* data) {
    s32 r;

    if (data->unk_1C0 == 0) {
        data->unk_1F8 = 0x14;
        data->unk_1FA = 0x1E;
    }
    {
        s32 old;

        old           = data->unk_1C0;
        data->unk_1C0 = old + 1;
        r             = func_ov011_0212b890(data, (s16*)&data->unk_1F8, &data->unk_1FA, old);
    }
    if (data->unk_1F8 == 0 && data->unk_1FA == 0x1E) {
        data->unk_208 = func_ov011_02128718(&data->base);
        BtlSe_PlayPanned(SEIDX_SE_010_SPIRALATTACK, BtlStage_ToScreenX(0, data->base.actor.position.x));
    }
    if (r != 0) {
        return;
    }
    func_ov011_02129ed0(data, func_ov011_0212a134);
}

static void func_ov011_0212af94(BtlEnm010UG* data) {
    switch (data->unk_1C4) {
        case 0:
            if (data->unk_1C0 == 0) {
                func_ov011_02125750(0, &data->base.sprite, 8);
                BtlSprite_SetAnimFromTable(&data->base.sprite, 0, 1);
                BtlSe_PlayPanned(SEIDX_SE_010_TATOO_TOBASHI01, BtlStage_ToScreenX(0, data->base.actor.position.x));
            }
            if (data->unk_1C0 == 0x1C) {
                data->unk_208 = func_ov011_02128c44(&data->base);
            }
            if (SpriteMgr_IsAnimationFinished(&data->base.sprite.sprite) != 0) {
                data->unk_1C0 = 0;
                data->unk_1C4 = 1;
                return;
            }
            data->unk_1C0 = data->unk_1C0 + 1;
            return;
        case 1:
            if (data->unk_1C0 == 0) {
                data->unk_1C0 = data->unk_1C0 + 1;
                BtlSprite_SetAnimFromTable(&data->base.sprite, 1, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&data->base.sprite.sprite) == 0) {
                return;
            }
            func_ov011_02129ed0(data, func_ov011_0212a134);
            func_ov011_0212bd3c(data, 0);
            return;
    }
}

static void func_ov011_0212b0a4(BtlEnm010UG* data) {
    s32 bias;

    bias = (data->base.actor.isFlipped == 0) ? 0 - 0x80000 : 0x80000;
    if (data->unk_1C0 == 0) {
        data->unk_1C0 = data->unk_1C0 + 1;
        func_ov011_02125750(0, &data->base.sprite, 4);
        BtlSprite_SetAnimFromTable(&data->base.sprite, 0, 1);
        BtlSe_PlayPanned(SEIDX_SE_010_TATOO_KIRI, BtlStage_ToScreenX(0, data->base.actor.position.x));
    }
    if (data->base.sprite.sprite.cellIndex >= 3 && data->base.sprite.sprite.cellIndex <= 4) {
        BtlEnmAi_AttackAt(0x59, &data->base, data->base.actor.position.x + bias, data->base.actor.position.y,
                          data->base.actor.position.z);
    }
    if (SpriteMgr_IsAnimationFinished(&data->base.sprite.sprite) == 0) {
        return;
    }
    func_ov011_02129ed0(data, func_ov011_0212a134);
}

static void func_ov011_0212b168(BtlEnm010UG* data) {
    s16 a;
    s16 b;

    switch (data->unk_1C4) {
        case 0:
            if (data->unk_1C0 == 0) {
                func_ov011_02125750(0, &data->base.sprite, 5);
                BtlSprite_SetAnimFromTable(&data->base.sprite, 0, 1);
                func_ov003_020cb520(&data->base.actor, 0);
                func_ov003_020cb594(&data->base, 0);
                data->base.actor.flags = data->base.actor.flags | ACTOR_FLAG_UNCLAMPED_X;
                data->unk_1C0          = data->unk_1C0 + 1;
                BtlSe_PlayPanned(SEIDX_SE_010_TOSSHIN_KIDOU, BtlStage_ToScreenX(0, data->base.actor.position.x));
            }
            if (SpriteMgr_IsAnimationFinished(&data->base.sprite.sprite) == 0) {
                return;
            }
            data->unk_1C0 = 0;
            data->unk_1C4 = 1;
            return;
        case 1:
            if (data->unk_1C0 == 0) {
                BtlSprite_SetAnimFromTable(&data->base.sprite, 1, 0);
                data->unk_1D0 = (data->base.actor.isFlipped == 0) ? 0 - 0x8000 : 0x8000;
                BtlSe_PlayPanned(SEIDX_SE_010_TOSSHIN_TOBU, BtlStage_ToScreenX(0, data->base.actor.position.x));
                data->unk_1C0 = data->unk_1C0 + 1;
            }
            BtlEnmAi_AttackAt(0x5A, &data->base, data->base.actor.position.x, data->base.actor.position.y,
                              data->base.actor.position.z);
            BtlStage_WorldToScreen(0, &a, &b, data->base.actor.position.x, data->base.actor.position.y,
                                   data->base.actor.position.z);
            if (func_ov003_020cc7c0(a, b, 0x100) != 0) {
                return;
            }
            data->unk_1D0 = 0;
            func_ov011_02129ed0(data, func_ov011_0212a540);
            return;
    }
}

static void func_ov011_0212b318(BtlEnm010UG* data) {
    s32 r;

    if (data->unk_1C0 == 0) {
        data->unk_1C0          = data->unk_1C0 + 1;
        data->unk_1D8          = 0;
        data->unk_1D4          = 0;
        data->unk_1D0          = 0;
        data->base.actor.flags = data->base.actor.flags & ~ACTOR_FLAG_UNCLAMPED_X;
        func_ov011_02125750(0, &data->base.sprite, 0);
    }
    if (BtlEnmAi_UpdateHeld(&data->base, 4) != 0) {
        return;
    }
    func_ov011_02129ed0(data, func_ov011_0212b388);
}

static void func_ov011_0212b388(BtlEnm010UG* data) {
    if (data->unk_1C0 == 0) {
        data->unk_1C0 = data->unk_1C0 + 1;
        data->unk_1D8 = 0;
        data->unk_1D4 = 0;
        data->unk_1D0 = 0;
        func_ov011_02125750(0, &data->base.sprite, 0);
    }
    if (BtlEnmAi_UpdateThrown(&data->base, 5) != 0) {
        return;
    }
    func_ov011_02129ed0(data, func_ov011_0212a134);
}

static void func_ov011_0212b3ec(BtlEnm010UG* data) {
    s32 v;

    if (data->unk_1C0 == 0) {
        data->unk_1C0 = data->unk_1C0 + 1;
        func_ov003_020cb520(&data->base.actor, 1);
        func_ov011_02125750(0, &data->base.sprite, 0);
        data->unk_1D8          = 0;
        data->unk_1D4          = 0;
        data->unk_1D0          = 0;
        data->base.actor.flags = data->base.actor.flags & ~ACTOR_FLAG_UNCLAMPED_X;
    }
    if (BtlEnmAi_UpdateLaunch(&data->base, 4) != 0) {
        return;
    }
    if (RNG_Next(0x64) < data_ov011_0212c35c[data->base.spriteIndex]) {
        v = data->base.actor.isFlipped;
        if ((v == 0 && gBattle->player->position.x < data->base.actor.position.x) ||
            (v == 1 && gBattle->player->position.x > data->base.actor.position.x))
        {
            func_ov011_02129ed0(data, func_ov011_0212aa20);
            return;
        }
    }
    func_ov011_02129ed0(data, func_ov011_0212a134);
}

static void func_ov011_0212b4f4(BtlEnm010UG* data) {
    if (data->unk_1C0 == 0) {
        data->unk_1C0 = data->unk_1C0 + 1;
        func_ov011_02125750(0, &data->base.sprite, 0);
        data->unk_1D8          = 0;
        data->unk_1D4          = 0;
        data->unk_1D0          = 0;
        data->base.actor.flags = data->base.actor.flags & ~ACTOR_FLAG_UNCLAMPED_X;
    }
    if (BtlEnmAi_UpdateMainDefeat(&data->base) == 0) {
        data->unk_1CC = 0;
    }
}

static void func_ov011_0212b558(BtlEnm010UG* data) {
    if (data->unk_1C0 == 0) {
        data->unk_1C0 = data->unk_1C0 + 1;
        func_ov003_020cb520(&data->base.actor, 1);
        func_ov011_02125750(0, &data->base.sprite, 0);
        data->unk_1D0          = 0;
        data->unk_1D4          = 0;
        data->unk_1D0          = 0;
        data->base.actor.flags = data->base.actor.flags & ~ACTOR_FLAG_UNCLAMPED_X;
    }
    if (BtlEnmAi_UpdateSpecialWait(&data->base, 0, 4) != 0) {
        return;
    }
    func_ov011_02129ed0(data, func_ov011_0212a134);
}

static s32 func_ov011_0212b5d8(BtlEnm010UG* data, s32 arg1) {
    if (arg1 == 0) {
        func_ov011_02125750(0, &data->base.sprite, 1);
        BtlSprite_SetAnimFromTable(&data->base.sprite, 0, 0);
        data->unk_1FE = func_ov011_0212bce0(data, 0x1800);
        data->unk_200 = 0;
    }
    if ((data->base.sprite.sprite.cellIndex - 1) % 2 == 0 && data->base.sprite.sprite.frameTimer == 1) {
        BtlSe_PlayPanned(SEIDX_SE_010_FOOTSTEP, BtlStage_ToScreenX(0, data->base.actor.position.x));
    }
    if (arg1 == -1) {
        data->unk_1E4 = 0;
        data->unk_1E0 = 0;
        data->unk_1DC = 0;
        data->unk_200 = 0;
        data->unk_1FE = 0;
        return 0;
    }
    if (data->unk_200 < data->unk_1FE) {
        data->unk_200 = data->unk_200 + 1;
        return 1;
    }
    data->unk_1E4 = 0;
    data->unk_1E0 = 0;
    data->unk_1DC = 0;
    data->unk_1D8 = 0;
    data->unk_1D4 = 0;
    data->unk_1D0 = 0;
    data->unk_200 = 0;
    data->unk_1FE = 0;
    return 0;
}

static s32 func_ov011_0212b6e0(BtlEnm010UG* data, s32 arg1) {
    if (arg1 == 0) {
        data->unk_204 = 0;
        data->unk_202 = 0;
        func_ov011_02125750(0, &data->base.sprite, 7);
        BtlSprite_SetAnimFromTable(&data->base.sprite, 0, 1);
        func_ov003_020cb520(&data->base.actor, 0);
    }
    switch (data->base.sprite.animTableIndex) {
        case 0:
            if (SpriteMgr_IsAnimationFinished(&data->base.sprite.sprite) != 0) {
                BtlSprite_SetAnimFromTable(&data->base.sprite, 1, 0);
                data->unk_202 = func_ov011_0212bce0(data, 0x8000);
                BtlSe_PlayPanned(SEIDX_SE_010_TOSSHIN_IDOU, BtlStage_ToScreenX(0, data->base.actor.position.x));
            }
            goto out;
        case 1:
            if (data->unk_204 < data->unk_202) {
                data->unk_204 = data->unk_204 + 1;
                goto out;
            }
            BtlSprite_SetAnimFromTable(&data->base.sprite, 2, 1);
            data->unk_1D4 = 0;
            data->unk_1D0 = 0;
            goto out;
        case 2:
            if (SpriteMgr_IsAnimationFinished(&data->base.sprite.sprite) != 0) {
                func_ov003_020cb520(&data->base.actor, 1);
                return 0;
            }
            goto out;
    }
out:
    return 1;
}

static s32 func_ov011_0212b800(BtlEnm010UG* data, s32 arg1) {
    if (arg1 == 0) {
        func_ov011_02125750(0, &data->base.sprite, 3);
        BtlSprite_SetAnimFromTable(&data->base.sprite, 0, 1);
    }
    if (SpriteMgr_IsAnimationFinished(&data->base.sprite.sprite) != 0) {
        func_ov011_02125750(0, &data->base.sprite, 0);
        BtlSprite_SetAnimFromTable(&data->base.sprite, 0, 0);
        BtlEnmAi_TurnAround(&data->base);
        if (data->base.actor.isFlipped == 0) {
            data->base.actor.position.x = data->base.actor.position.x + 0x10000;
        } else {
            data->base.actor.position.x = data->base.actor.position.x - 0x10000;
        }
        return 0;
    }
    return 1;
}

static s32 func_ov011_0212b890(BtlEnm010UG* data, s16* p, s16* q, s32 arg3) {
    if (arg3 == 0) {
        func_ov011_02125750(0, &data->base.sprite, 2);
        BtlSprite_SetAnimFromTable(&data->base.sprite, 0, 1);
    }
    switch (data->base.sprite.animTableIndex) {
        case 0:
            if (data->base.sprite.sprite.cellIndex == 4 && data->base.sprite.sprite.frameTimer == 1) {
                BtlSe_PlayPanned(SEIDX_SE_010_VOC_ATTACK, BtlStage_ToScreenX(0, data->base.actor.position.x));
            }
            if (SpriteMgr_IsAnimationFinished(&data->base.sprite.sprite) != 0) {
                *p = *p - 1;
                if (*p <= 0) {
                    BtlSprite_SetAnimFromTable(&data->base.sprite, 1, 0);
                }
            }
            goto out;
        case 1:
            *q = *q - 1;
            if (*q <= 0) {
                BtlSprite_SetAnimFromTable(&data->base.sprite, 3, 1);
            }
            goto out;
        case 3:
            if (SpriteMgr_IsAnimationFinished(&data->base.sprite.sprite) != 0) {
                return 0;
            }
            goto out;
    }
out:
    return 1;
}

static s32 func_ov011_0212b99c(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = data_ov011_0212c36c;
    return stages.iter[stage](pool, task, args);
}

static s32 func_ov011_0212b9e4(TaskPool* pool, Task* task, void* args) {
    BtlEnm010UG*      data;
    BattleEnemySpawn* cmd;

    data = task->data;
    cmd  = args;
    MI_CpuSet(data, 0, 0x214);
    func_ov011_021256c0(cmd->sprite);
    BtlEnmMgr_InitActor(&data->base, cmd);
    BtlEnmAi_LoadMainSprite(&data->base);
    BtlEnmAi_FacePlayer(&data->base);
    data->unk_1C0 = 0;
    data->unk_1C2 = 0;
    data->unk_1C4 = 0;
    data->unk_1CC = 1;
    data->unk_1D8 = 0;
    data->unk_1D4 = 0;
    data->unk_1D0 = 0;
    data->unk_1E4 = 0;
    data->unk_1E0 = 0;
    data->unk_1DC = 0;
    data->unk_1F0 = 0;
    data->unk_1EC = 0;
    data->unk_1E8 = 0;
    data->unk_1F6 = 0;
    data->unk_1F8 = 0;
    data->unk_1FA = 0;
    data->unk_208 = -1;
    data->unk_20C = -1;
    func_ov011_0212bd90((void*)data, 0);
    func_ov011_02129ed0((void*)data, func_ov011_0212a10c);
    data->unk_206          = (data->unk_206 & 0xFE) | 1;
    data->base.actor.flags = data->base.actor.flags | ACTOR_FLAG_NO_FLINCH;
    data->base.flags18C    = data->base.flags18C | 4;
}

static s32 func_ov011_0212bac8(TaskPool* pool, Task* task, void* args) {
    BtlEnm010UG* data;

    data = task->data;
    switch (BtlActor_PopPendingCommand(&data->base.actor)) {
        case ACTOR_CMD_KNOCKDOWN:
            if (((u32)(data->unk_206 << 31) >> 31) == 0) {
                break;
            }
            BtlCollision_SetDisabled(&data->base.collider, 0);
            func_ov011_02129ed0(data, func_ov011_0212b3ec);
            break;
        case ACTOR_CMD_DEFEAT:
            BtlCollision_SetDisabled(&data->base.collider, 1);
            func_ov011_02129ed0(data, func_ov011_0212b4f4);
            break;
        case ACTOR_CMD_HOLD:
            BtlCollision_SetDisabled(&data->base.collider, 0);
            func_ov011_02129ed0(data, func_ov011_0212b318);
            break;
        case ACTOR_CMD_RELEASE:
            BtlCollision_SetDisabled(&data->base.collider, 0);
            func_ov011_02129ed0(data, func_ov011_0212b388);
            break;
        case ACTOR_CMD_FEAT:
            func_ov011_02129ed0(data, func_ov011_0212b558);
            break;
    }
    if (gBattle->state == BATTLE_STATE_FIGHT) {
        if (BtlEnmMgr_IsPausedForSpecial(data) == 0) {
            func_ov011_0212bd90(data, 0);
        }
    }
    EasyTask_ValidateTaskId(&gBattle->mainPool, (u32*)&data->unk_208);
    if (data->unk_20C != -1) {
        data->unk_210 = data->unk_210 + 1;
    }
    if (data->unk_1C8 != NULL) {
        (*(void (**)(void*))(&data->unk_1C8))(data);
    }
    data->base.actor.position.x = data->base.actor.position.x + data->unk_1D0;
    data->base.actor.position.y = data->base.actor.position.y + data->unk_1D4;
    data->base.actor.position.z = data->base.actor.position.z + data->unk_1D8;
    data->unk_1D0               = data->unk_1D0 + data->unk_1E8;
    data->unk_1D4               = data->unk_1D4 + data->unk_1EC;
    data->unk_1D8               = data->unk_1D8 + data->unk_1F0;
    BtlEnmAi_UpdateMain(&data->base);
    return data->unk_1CC;
}

static s32 func_ov011_0212bc84(TaskPool* pool, Task* task, void* args) {
    BtlEnm010UG* p;

    p = task->data;
    if (p->unk_20C == -1 || p->unk_210 == 0) {
        BtlEnmAi_Render(&p->base);
    } else {
        BtlEnmAi_UpdateAffine(&p->base);
        BtlHit_DrawSparkOnActor(&p->base.subSprite, &p->base.actor);
    }
    return 1;
}

static s32 func_ov011_0212bcc8(TaskPool* pool, Task* task, void* args) {
    s32 r;

    BtlEnmAi_ReleaseMain(task->data);
    func_ov011_02125714();
    return 1;
}

static s16 func_ov011_0212bce0(BtlEnm010UG* data, s32 arg1) {
    return func_ov003_020cb910(&data->unk_1D0, &data->unk_1D4, &data->unk_1D8, data->base.actor.position.x,
                               data->base.actor.position.y, data->base.actor.position.z, data->unk_1DC, data->unk_1E0,
                               data->unk_1E4, arg1);
}

static void func_ov011_0212bd3c(BtlEnm010UG* p, s32 i) {
    s32 lo;
    s32 hi;
    s32 r;

    lo            = data_ov011_0212c30c[i].unk_02;
    r             = RNG_Next(lo * 2 + 1);
    hi            = data_ov011_0212c30c[i].unk_00;
    p->unk_1F4[i] = hi + (r - lo);
}

static void func_ov011_0212bd90(BtlEnm010UG* p, s32 i) {
    s16* q;

    if (p->unk_1F4[i] <= 0) {
        return;
    }
    q    = &p->unk_1F4[0];
    q[i] = q[i] - 1;
}

static s32 func_ov011_0212bdbc(BtlEnm010UG* p, s32 i) {
    return p->unk_1F4[i] <= 0;
}
