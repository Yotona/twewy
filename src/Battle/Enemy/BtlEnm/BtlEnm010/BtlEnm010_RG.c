#include "Battle/Core/BtlActor.h"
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
#include "Engine/Sound/SndMgrSeIdx.h"
#include "SpriteMgr.h"

#include <nitro/mi/cpumem.h>

typedef struct BtlEnm010RGAim {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ s16 unk_02;
} BtlEnm010RGAim;

static char data_ov011_0212cbfc[20];
static void func_ov011_0212681c(BtlEnm010RG* data);
static void func_ov011_02126aec(BtlEnm010RG* data);
static void func_ov011_02126b2c(BtlEnm010RG* data);
static void func_ov011_02126e80(BtlEnm010RG* data);
static void func_ov011_02127240(BtlEnm010RG* data);
static void func_ov011_02127370(BtlEnm010RG* data);
static void func_ov011_02127474(BtlEnm010RG* data);
static s32  func_ov011_02127758(void* p, s32 arg1);
static s32  func_ov011_021277c8(void* p, s16* arg1, s16* arg2, s32 arg3);
static s32  func_ov011_021278d4(TaskPool* pool, Task* task, void* args, s32 stage);
static s32  func_ov011_0212791c(TaskPool* pool, Task* task, void* args);
static s32  func_ov011_02127a64(TaskPool* pool, Task* task, void* args);
static s32  func_ov011_02127b98(TaskPool* pool, Task* task, void* args);
static s32  func_ov011_02127bdc(TaskPool* pool, Task* task, void* args);
static s32  func_ov011_02127bf0(BtlEnm010RG* data, s32 arg1);
static s32  func_ov011_02127c4c(BtlEnm010RG* data);

static void func_ov011_02126bf8(BtlEnm010RG* data);
static void func_ov011_02126fb0(BtlEnm010RG* data);

const TaskHandle data_ov011_0212c130 = {data_ov011_0212cbfc, func_ov011_021278d4, 0x00000208};

static const BtlEnm010RGAim data_ov011_0212c13c[3] = {
    {0x0000, 10},
    {0x0400, 10},
    {0xFC00, 10}
};

static const s32 data_ov011_0212c148[4] = {0, 1, 0, 3};

static const TaskStages data_ov011_0212c158 = {
    .initialize = func_ov011_0212791c,
    .update     = func_ov011_02127a64,
    .render     = func_ov011_02127b98,
    .cleanup    = func_ov011_02127bdc,
};

static const s32 data_ov011_0212c168[4] = {1, 2, 0, 3};

static const s32 data_ov011_0212c178[5] = {7, 4, 8, 4, 9};

static const s32 data_ov011_0212c18c[5] = {2, 4, 1, 2, 0};

static const s32 data_ov011_0212c1a0[6] = {2, 1, 5, 4, 2, 0};

static const s32 data_ov011_0212c1b8[7] = {0, 2, 1, 4, 3, 5, 9};

static char data_ov011_0212cbfc[20] = {0x54, 0x73, 0x6B, 0x5F, 0x42, 0x74, 0x6C, 0x45, 0x6E, 0x6D,
                                       0x30, 0x31, 0x30, 0x5F, 0x52, 0x47, 0x00, 0x00, 0x00, 0x00};

static void func_ov011_021265d4(BtlEnm010RG* data, void (*func)(struct BtlEnm010RG*)) {
    BtlEnmAi_ResetState(&data->base);
    data->unk_1C8 = func;
    data->unk_1C4 = 0;
    data->unk_1C0 = 0;
}

static void func_ov011_021265fc(BtlEnm010RG* data) {
    s32   i;
    void* func;

    i    = 0;
    func = NULL;
    switch (data->base.spriteIndex) {
        case 0:
            i = data_ov011_0212c18c[(u32)data->unk_1F4 % 5];
            break;
        case 1:
            i = data_ov011_0212c1a0[(u32)data->unk_1F4 % 6];
            break;
        case 2:
            i = data_ov011_0212c178[(u32)data->unk_1F4 % 5];
            break;
        case 3:
            i = data_ov011_0212c1b8[(u32)data->unk_1F4 % 7];
            break;
    }
    data->unk_1F4 = data->unk_1F4 + 1;
    switch (i) {
        case 0:
            func = func_ov011_02126b2c;
            break;
        case 1:
            func          = func_ov011_02126bf8;
            data->unk_1F6 = (data->unk_1F6 & ~1) | 1;
            data->unk_1F6 = data->unk_1F6 & ~2;
            break;
        case 2:
            func          = func_ov011_02126bf8;
            data->unk_1F6 = data->unk_1F6 & ~1;
            data->unk_1F6 = data->unk_1F6 | 2;
            break;
        case 3:
            func          = func_ov011_02126bf8;
            data->unk_1F6 = (data->unk_1F6 & ~1) | 1;
            data->unk_1F6 = data->unk_1F6 | 2;
            break;
        case 4:
            func = func_ov011_02126e80;
            break;
        case 5:
            func = func_ov011_02126fb0;
            break;
        case 7:
            func = func_ov011_02127240;
            break;
        case 8:
            func = func_ov011_02127370;
            break;
        case 9:
            func = func_ov011_02127474;
            break;
    }
    func_ov011_021265d4(data, func);
}

static void func_ov011_021267f4(BtlEnm010RG* data) {
    if (BtlEnmAi_UpdateEntrance(&data->base) != 0) {
        return;
    }
    func_ov011_021265d4(data, func_ov011_0212681c);
}

static void func_ov011_0212681c(BtlEnm010RG* data) {
    if (data->base.actor.isFlipped == 0) {
        func_ov011_021265d4(data, func_ov011_02126aec);
        return;
    }
    if (data->unk_1C0 == 0) {
        func_ov011_02125750(1, &data->base.sprite, 0);
        BtlSprite_SetAnimFromTable(&data->base.sprite, 0, 0);
        data->unk_1C2 = BtlEnmAi_RollIdleTime(&data->base);
    }
    if (data->unk_1FC == -1 && data->unk_1C0 >= data->unk_1C2) {
        func_ov011_021265fc(data);
        return;
    }
    data->unk_1C0 = data->unk_1C0 + 1;
}

static void func_ov011_021268c4(BtlEnm010RG* data) {
    BattleSprite* sp;
    s32           t;

    switch (data->unk_1C4) {
        case 0:
            data->unk_1C0 = 0;
            data->unk_1C4 = 1;
            return;
        case 1:
            if (data->unk_1C0 == 0) {
                sp = &data->base.sprite;
                func_ov011_02125750(1, sp, 1);
                BtlSprite_SetAnimFromTable(sp, 0, 0);
                data->unk_1DC = (func_ov003_020cb744(1) >> 1) - 0x40000;
                data->unk_1E0 = func_ov003_020cb7a4(1) >> 1;
                data->unk_1E4 = 0;
                func_ov011_02127bf0(data, 0x1800);
                BtlEnmAi_SetFacing(&data->base, data->unk_1D0 >= 0 ? 1 : 0);
            }
            sp = &data->base.sprite;
            t  = sp->sprite.cellIndex;
            if (t == 1 && sp->sprite.frameTimer == 1) {
                BtlSe_PlayPanned(SEIDX_SE_010_FOOTSTEP, BtlStage_ToScreenX(1, data->base.actor.position.x));
            }
            if (data->unk_1C0 < data->unk_1C2) {
                data->unk_1C0 = data->unk_1C0 + 1;
                return;
            }
            data->unk_1D4 = 0;
            data->unk_1D0 = 0;
            data->unk_1C0 = 0;
            data->unk_1C4 = 2;
            return;
        case 2:
            func_ov011_021265d4(data, func_ov011_0212681c);
            return;
    }
}

static void func_ov011_02126a04(BtlEnm010RG* data) {
    BattleSprite* sp;
    s32           v;

    sp = &data->base.sprite;
    if (data->unk_1C0 == 0) {
        func_ov011_02125750(1, sp, 6);
        BtlSprite_SetAnimFromTable(sp, 0, 1);
        BtlEnmAi_TurnAround(&data->base);
        v                           = 0 - 0x40000;
        data->base.actor.position.z = v;
        if (data->base.actor.isFlipped == 0) {
            data->unk_1D0 = v + 0x38000;
        } else {
            data->unk_1D0 = 0x8000;
        }
        data->unk_1C0 = data->unk_1C0 + 1;
        BtlSe_PlayPanned(SEIDX_SE_010_TOSSHIN_TOBU, BtlStage_ToScreenX(1, data->base.actor.position.x));
    }
    if (sp->sprite.cellIndex == 3 && sp->sprite.frameTimer == 1) {
        data->unk_1D8 = 0x2800;
    }
    if (data->base.actor.position.z < 0) {
        return;
    }
    data->unk_1D8 = 0;
    data->unk_1D0 = 0;
    func_ov003_020cb520(&data->base.actor, 1);
    func_ov003_020cb594(&data->base, 1);
    func_ov011_021265d4(data, func_ov011_0212681c);
}

static void func_ov011_02126aec(BtlEnm010RG* data) {
    s32 r;

    r             = func_ov011_02127758(data, data->unk_1C0);
    data->unk_1C0 = data->unk_1C0 + 1;
    if (r != 0) {
        return;
    }
    func_ov011_021265d4(data, func_ov011_0212681c);
}

static void func_ov011_02126b2c(BtlEnm010RG* data) {
    s32 r;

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
                data->unk_1F8 = 0x1E;
                data->unk_1FA = 0xBD;
            }
            r             = func_ov011_021277c8(data, (s16*)&data->unk_1F8, &data->unk_1FA, data->unk_1C0);
            data->unk_1C0 = data->unk_1C0 + 1;
            if (data->unk_1F8 == 0 && data->unk_1FA == 0xBD) {
                data->unk_1FC = func_ov011_02127c84(&data->base);
            }
            if (r != 0) {
                return;
            }
            func_ov011_021265d4(data, func_ov011_0212681c);
            return;
    }
}

static void func_ov011_02126bf8(BtlEnm010RG* data) {
    s32 bit1;
    s32 n;
    s32 r;
    s32 slot;
    s32 count;
    s32 i;
    s32 flags[2];
    s32 bias;
    s32 angle;

    bit1  = (data->unk_1F6 << 30) >> 31;
    count = data_ov011_0212c168[data->base.spriteIndex];
    if (bit1 != 0 && ((data->unk_1F6 << 31) >> 31) != 0) {
        count = 2;
    }
    flags[0] = bit1;
    flags[1] = (data->unk_1F6 << 31) >> 31;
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
                data->unk_1F8 = 0x14;
                data->unk_1FA = 0x1E;
            }
            r             = func_ov011_021277c8(data, (s16*)&data->unk_1F8, &data->unk_1FA, data->unk_1C0);
            data->unk_1C0 = data->unk_1C0 + 1;
            if (data->unk_1F8 == 0 && data->unk_1FA % 5 == 0) {
                slot = (0x1E - data->unk_1FA) / 5;
                if (slot == 0) {
                    if (data->base.actor.isFlipped == 0) {
                        data->unk_1D0 = 0x2000;
                        data->unk_1E8 = 5 - 0x338;
                    } else {
                        data->unk_1D0 = 0 - 0x2000;
                        data->unk_1E8 = 0x338 - 5;
                    }
                }
                for (i = 0; i < 2; i++) {
                    if (flags[i] != 0 && slot < count) {
                        if (data->base.actor.isFlipped == 0) {
                            if (i == 0) {
                                angle = 0x8000;
                            }
                            bias = 0 - 0x40000;
                            if (i != 0) {
                                angle = 0x8C00;
                            }
                        } else {
                            if (i == 0) {
                                angle = 0;
                            }
                            bias = 0x40000;
                            if (i != 0) {
                                angle = 0xF400;
                            }
                        }
                        data->unk_1FC = func_ov011_02127f6c(&data->base, bias, 0, (0 - 0x40000) + 0x30000, 1,
                                                            (u16)(angle + data_ov011_0212c13c[slot].unk_00), 0, 0x333,
                                                            data_ov011_0212c13c[slot].unk_02);
                    }
                }
            }
            if (data->unk_1D0 > 0) {
                if (data->unk_1D0 + data->unk_1E8 < 0) {
                    data->unk_1D0 = 0;
                    data->unk_1E8 = 0;
                }
            } else if (data->unk_1D0 < 0) {
                if (data->unk_1D0 + data->unk_1E8 > 0) {
                    data->unk_1D0 = 0;
                    data->unk_1E8 = 0;
                }
            }
            if (r != 0) {
                return;
            }
            func_ov011_021265d4(data, func_ov011_021268c4);
            return;
    }
}

static void func_ov011_02126e80(BtlEnm010RG* data) {
    s32 bias;

    bias = (data->base.actor.isFlipped == 0) ? 0 - 0x60000 : 0x60000;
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
                data->unk_1C0 = data->unk_1C0 + 1;
                func_ov011_02125750(1, &data->base.sprite, 3);
                BtlSprite_SetAnimFromTable(&data->base.sprite, 1, 1);
                BtlSe_PlayPanned(SEIDX_SE_010_TAILATTACK, BtlStage_ToScreenX(1, data->base.actor.position.x));
            }
            if (data->base.sprite.sprite.cellIndex == 6 && data->base.sprite.sprite.frameTimer == 1) {
                BtlSe_PlayPanned(SEIDX_SE_010_TAILATTACK_HIT, BtlStage_ToScreenX(1, data->base.actor.position.x));
            }
            if (data->base.sprite.sprite.cellIndex >= 5 && data->base.sprite.sprite.cellIndex <= 7) {
                BtlEnmAi_AttackAt(0x5D, (s32)(u32)data, data->base.actor.position.x + bias, data->base.actor.position.y,
                                  data->base.actor.position.z);
            }
            if (SpriteMgr_IsAnimationFinished(&data->base.sprite.sprite) == 0) {
                return;
            }
            func_ov011_021265d4(data, func_ov011_0212681c);
            return;
    }
}

static void func_ov011_02126fb0(BtlEnm010RG* data) {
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
                data->unk_1C0 = data->unk_1C0 + 1;
                func_ov011_02125750(1, &data->base.sprite, 9);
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
                data->unk_1FC = func_ov011_02125b98(&data->base, 0);
                data->unk_1C2 = 0x4B;
            }
            if (data->unk_1C0 >= 0x28) {
                s32 y = data->unk_1C0 - 0x28;

                if (y % 15 == 0) {
                    s32 q = y / 15;

                    if (q > 0 && q < data_ov011_0212c148[data->base.spriteIndex]) {
                        data->unk_1FC = func_ov011_02125b98(&data->base, q);
                    }
                }
            }
            if (data->unk_1C0 >= 0x3C) {
                s32 y = data->unk_1C0 - 0x3C;

                if (y % 15 == 0) {
                    s32 q = y / 15;

                    if (q < data_ov011_0212c148[data->base.spriteIndex]) {
                        data->unk_1D0 = (data->base.actor.isFlipped == 0) ? 0x4000 : 0 - 0x4000;
                        data->unk_1E8 = 0;
                    }
                    if (q == data_ov011_0212c148[data->base.spriteIndex] - 1) {
                        BtlSprite_SetAnimFromTable(&data->base.sprite, 3, 1);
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
            if (SpriteMgr_IsAnimationFinished(&data->base.sprite.sprite) != 0) {
                func_ov011_021265d4(data, func_ov011_021268c4);
                return;
            }
            data->unk_1C0 = data->unk_1C0 + 1;
            return;
    }
}

static void func_ov011_02127240(BtlEnm010RG* data) {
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
                func_ov011_02125750(1, &data->base.sprite, 8);
                BtlSprite_SetAnimFromTable(&data->base.sprite, 0, 1);
                BtlSe_PlayPanned(SEIDX_SE_010_TATOO_TOBASHI01, BtlStage_ToScreenX(1, data->base.actor.position.x));
            }
            if (data->unk_1C0 == 0x1C) {
                data->unk_1FC = func_ov011_02128c44(&data->base);
            }
            if (SpriteMgr_IsAnimationFinished(&data->base.sprite.sprite) != 0) {
                data->unk_1C0 = 0;
                data->unk_1C4 = 2;
                return;
            }
            data->unk_1C0 = data->unk_1C0 + 1;
            return;
        case 2:
            if (data->unk_1C0 == 0) {
                data->unk_1C0 = data->unk_1C0 + 1;
                BtlSprite_SetAnimFromTable(&data->base.sprite, 1, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&data->base.sprite.sprite) == 0) {
                return;
            }
            func_ov011_021265d4(data, func_ov011_0212681c);
            return;
    }
}

static void func_ov011_02127370(BtlEnm010RG* data) {
    s32 bias;

    bias = (data->base.actor.isFlipped == 0) ? 0 - 0x80000 : 0x80000;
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
                data->unk_1C0 = data->unk_1C0 + 1;
                func_ov011_02125750(1, &data->base.sprite, 4);
                BtlSprite_SetAnimFromTable(&data->base.sprite, 0, 1);
                BtlSe_PlayPanned(SEIDX_SE_010_TATOO_KIRI, BtlStage_ToScreenX(1, data->base.actor.position.x));
            }
            if (data->base.sprite.sprite.cellIndex >= 3 && data->base.sprite.sprite.cellIndex <= 4) {
                BtlEnmAi_AttackAt(0x60, (s32)(u32)data, data->base.actor.position.x + bias, data->base.actor.position.y,
                                  data->base.actor.position.z);
            }
            if (SpriteMgr_IsAnimationFinished(&data->base.sprite.sprite) == 0) {
                return;
            }
            func_ov011_021265d4(data, func_ov011_0212681c);
            return;
    }
}

static void func_ov011_02127474(BtlEnm010RG* data) {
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
                func_ov011_02125750(1, &data->base.sprite, 5);
                BtlSprite_SetAnimFromTable(&data->base.sprite, 0, 1);
                func_ov003_020cb520(&data->base.actor, 0);
                data->unk_1C0 = data->unk_1C0 + 1;
                BtlSe_PlayPanned(SEIDX_SE_010_TOSSHIN_KIDOU, BtlStage_ToScreenX(1, data->base.actor.position.x));
            }
            if (SpriteMgr_IsAnimationFinished(&data->base.sprite.sprite) == 0) {
                return;
            }
            data->unk_1C0 = 0;
            data->unk_1C4 = 2;
            return;
        case 2:
            if (data->unk_1C0 == 0) {
                BtlSprite_SetAnimFromTable(&data->base.sprite, 1, 0);
                data->unk_1DC = func_ov003_020cb744(1) + 0xC0000;
                data->unk_1E0 = data->base.actor.position.y;
                data->unk_1E4 = 0 - 0x20000;
                func_ov011_02127bf0(data, 0x8000);
                data->unk_1C0 = data->unk_1C0 + 1;
                BtlSe_PlayPanned(SEIDX_SE_010_TOSSHIN_TOBU, BtlStage_ToScreenX(1, data->base.actor.position.x));
            }
            BtlEnmAi_AttackAt(0x61, (s32)(u32)data, data->base.actor.position.x, data->base.actor.position.y,
                              data->base.actor.position.z);
            if (func_ov011_02127c4c(data) >= 0x8000) {
                return;
            }
            func_ov011_021265d4(data, func_ov011_02126a04);
            return;
    }
}

static void func_ov011_02127628(BtlEnm010RG* data) {
    if (data->unk_1C0 == 0) {
        data->unk_1C0 = data->unk_1C0 + 1;
        func_ov003_020cb520(&data->base.actor, 1);
        func_ov011_02125750(1, &data->base.sprite, 0);
        data->unk_1D8 = 0;
        data->unk_1D4 = 0;
        data->unk_1D0 = 0;
    }
    if (BtlEnmAi_UpdateSubStagger(&data->base, 1) != 0) {
        return;
    }
    func_ov011_021265d4(data, func_ov011_0212681c);
}

static void func_ov011_02127698(BtlEnm010RG* data) {
    if (data->unk_1C0 == 0) {
        data->unk_1C0 = data->unk_1C0 + 1;
        func_ov011_02125750(1, &data->base.sprite, 0);
    }
    if (BtlEnmAi_UpdateSubDefeat(&data->base) == 0) {
        data->unk_1CC = 0;
    }
}

static void func_ov011_021276e0(BtlEnm010RG* data) {
    if (data->unk_1C0 == 0) {
        data->unk_1C0 = data->unk_1C0 + 1;
        func_ov011_02125750(1, &data->base.sprite, 0);
        func_ov003_020cb520(&data->base.actor, 1);
        data->unk_1D8 = 0;
        data->unk_1D4 = 0;
        data->unk_1D0 = 0;
    }
    if (BtlEnmAi_UpdateSpecialWait(&data->base, 0, 4) != 0) {
        return;
    }
    func_ov011_021265d4(data, func_ov011_0212681c);
}

static s32 func_ov011_02127758(void* p, s32 arg1) {
    BtlEnm010RG*  data;
    BattleSprite* sp;

    data = (BtlEnm010RG*)p;
    sp   = &data->base.sprite;
    if (arg1 == 0) {
        func_ov011_02125750(1, sp, 3);
        BtlSprite_SetAnimFromTable(sp, 0, 1);
    }
    if (SpriteMgr_IsAnimationFinished(&sp->sprite) == 0) {
        return 1;
    }
    func_ov011_02125750(1, sp, 0);
    BtlSprite_SetAnimFromTable(sp, 0, 0);
    BtlEnmAi_TurnAround(&data->base);
    return 0;
}

static s32 func_ov011_021277c8(void* p, s16* arg1, s16* arg2, s32 arg3) {
    BtlEnm010RG*  data;
    BattleSprite* sp;

    data = (BtlEnm010RG*)p;
    sp   = &data->base.sprite;
    if (arg3 == 0) {
        func_ov011_02125750(1, sp, 2);
        BtlSprite_SetAnimFromTable(sp, 0, 1);
    }
    switch (sp->animTableIndex) {
        case 0:
            if (sp->sprite.cellIndex == 4 && sp->sprite.frameTimer == 1) {
                BtlSe_PlayPanned(SEIDX_SE_010_VOC_ATTACK, BtlStage_ToScreenX(1, data->base.actor.position.x));
            }
            if (SpriteMgr_IsAnimationFinished(&sp->sprite) != 0) {
                *arg1 = *arg1 - 1;
                if (*arg1 <= 0) {
                    BtlSprite_SetAnimFromTable(sp, 1, 0);
                }
            }
            break;
        case 1:
            *arg2 = *arg2 - 1;
            if (*arg2 <= 0) {
                BtlSprite_SetAnimFromTable(sp, 3, 1);
            }
            break;
        case 3:
            if (SpriteMgr_IsAnimationFinished(&sp->sprite) != 0) {
                return 0;
            }
            break;
    }
    return 1;
}

static s32 func_ov011_021278d4(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = data_ov011_0212c158;
    return stages.iter[stage](pool, task, args);
}

static s32 func_ov011_0212791c(TaskPool* pool, Task* task, void* args) {
    BtlEnm010RG* data;
    BattleActor* t;
    s32          v;

    data = task->data;
    t    = gBattle->partner;
    MI_CpuSet(data, 0, 0x208);
    t->position.x              = (func_ov003_020cb744(1) >> 1) + 0x40000;
    t->position.y              = func_ov003_020cb7a4(1) >> 1;
    t->position.z              = 0;
    gBattle->flags             = gBattle->flags | BATTLE_FLAG_NO_GUARD_TURN;
    gBattle->stages[1].centerX = (func_ov003_020cb744(1) >> 1) + 0x40000;
    gBattle->stages[1].centerY = func_ov003_020cb7a4(1) >> 1;
    BtlEnmMgr_InitActor(&data->base, args);
    BtlEnmAi_LoadSubSprite(&data->base);
    data->unk_1CC = 1;
    v             = data->unk_1CC - 2;
    data->unk_1FC = v;
    data->unk_200 = v;
    func_ov011_021265d4(data, func_ov011_021267f4);
    data->base.homeX            = (func_ov003_020cb744(1) >> 1) - 0x40000;
    data->base.actor.position.x = data->base.homeX;
    data->base.homeY            = func_ov003_020cb7a4(1) >> 1;
    data->base.actor.position.y = data->base.homeY;
    data->base.homeZ            = 0;
    data->base.actor.position.z = 0;
    BtlEnmAi_FacePartner(&data->base);
    data->unk_1F4 = 0;
    data->base.actor.flags |= ACTOR_FLAG_NO_FLINCH;
    return 1;
}

static s32 func_ov011_02127a64(TaskPool* pool, Task* task, void* args) {
    BtlEnm010RG* data;

    data = task->data;
    switch (BtlActor_PopPendingCommand(&data->base.actor)) {
        case ACTOR_CMD_KNOCKDOWN:
            func_ov011_021265d4(data, func_ov011_02127628);
            break;
        case ACTOR_CMD_DEFEAT:
            if (data->base.flags18C & 0x10) {
                data->base.flags18C = data->base.flags18C | 0x20;
            } else {
                func_ov011_021265d4(data, func_ov011_02127698);
            }
            break;
        case ACTOR_CMD_FEAT:
            func_ov011_021265d4(data, func_ov011_021276e0);
            break;
    }
    EasyTask_ValidateTaskId(&gBattle->subPool, (u32*)&data->unk_1FC);
    if (data->unk_200 != -1) {
        data->unk_204 = data->unk_204 + 1;
    }
    if (data->unk_1C8 != NULL) {
        data->unk_1C8(data);
    }
    data->base.actor.position.x = data->base.actor.position.x + data->unk_1D0;
    data->base.actor.position.y = data->base.actor.position.y + data->unk_1D4;
    data->base.actor.position.z = data->base.actor.position.z + data->unk_1D8;
    data->unk_1D0               = data->unk_1D0 + data->unk_1E8;
    data->unk_1D4               = data->unk_1D4 + data->unk_1EC;
    data->unk_1D8               = data->unk_1D8 + data->unk_1F0;
    BtlEnmAi_UpdateSub(&data->base);
    return data->unk_1CC;
}

static s32 func_ov011_02127b98(TaskPool* pool, Task* task, void* args) {
    BtlEnm010RG* data;

    data = task->data;
    if (data->unk_200 == -1 || data->unk_204 == 0) {
        BtlEnmAi_RenderNoise(data);
    } else {
        BtlEnmAi_UpdateAffine(&data->base);
        BtlHit_DrawSparkOnActor(&data->base.subSprite, &data->base.actor);
    }
    return 1;
}

static s32 func_ov011_02127bdc(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_ReleaseNoise(task->data);
    return 1;
}

static s32 func_ov011_02127bf0(BtlEnm010RG* data, s32 arg1) {
    s32 r;

    r             = func_ov003_020cb910(&data->unk_1D0, &data->unk_1D4, &data->unk_1D8, data->base.actor.position.x,
                                        data->base.actor.position.y, data->base.actor.position.z, data->unk_1DC, data->unk_1E0,
                                        data->unk_1E4, arg1);
    data->unk_1C2 = r;
    return r;
}

static s32 func_ov011_02127c4c(BtlEnm010RG* data) {
    func_ov003_020cba54(data->base.actor.position.x, data->base.actor.position.y, data->base.actor.position.z, data->unk_1DC,
                        data->unk_1E0, data->unk_1E4);
}
