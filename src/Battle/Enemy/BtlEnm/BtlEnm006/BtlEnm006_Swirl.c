#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlEnm/BtlEnm006.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Engine/Core/System.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "Engine/Sound/SndMgr.h"
#include "Engine/Sound/SndMgrSeIdx.h"

#include <nitro/mi/cpumem.h>

typedef struct Enm006Swirl {
    /* 0x00 */ BtlEnm006*   unk_00; // the owning instance
    /* 0x04 */ BattleSprite sprite;
    /* 0x64 */ s16          unk_64; // one-shot "has fired" flag
    u8                      pad66[0x68 - 0x66];
    /* 0x68 */ s32          unk_68; // position.x, biased by 0x20000
    /* 0x6C */ s32          unk_6C; // position.y
    /* 0x70 */ s32          unk_70;
    /* 0x74 */ s32          unk_74; // accumulator, clamped to 0x4000
    /* 0x78 */ s32          unk_78; // wrap flag
    /* 0x7C */ u16          unk_7C; // angle, clamped to 0x200
    /* 0x7E */ u16          unk_7E;
    /* 0x80 */ s32          unk_80[8];
} Enm006Swirl; // Size: 0xA0

static s32 func_ov010_02126d04(TaskPool* pool, Task* task, void* args, s32 stage);
static s32 func_ov010_02126d54(Enm006Swirl*, Enm006Spawn*);
static s32 func_ov010_02126e58(Enm006Swirl*);
static s32 func_ov010_02126fdc(Enm006Swirl*);
static s32 func_ov010_02127094(Enm006Swirl* data);

static const s16 data_ov010_021292b0[4] = {0x17, 0x17, 0x17, 0};
const TaskHandle Tsk_BtlEnm006_Swirl    = {"Tsk_BtlEnm006_Swirl", func_ov010_02126d04, sizeof(Enm006Swirl)};

static const BattleSpriteAnim data_ov010_021292c4[3] = {
    {16, 18, 17, 4},
    {16, 18, 17, 4},
    {16, 18, 17, 4},
};

void func_ov010_02126c38(BtlEnm006* arg0) {
    BtlEnm006* self = arg0;
    TaskPool*  pool;
    if (BtlEnmMgr_IsSubScreen(&self->base.sprite) == 0) {
        pool = &gBattle->mainPool;
    } else {
        pool = &gBattle->subPool;
    }
    EasyTask_CreateTask(pool, &Tsk_BtlEnm006_Swirl, 0, 0, 0, &self);
}

static void func_ov010_02126c94(Enm006Swirl* data, s32* outX, s32* outY, s32 index) {
    func_ov003_020cbcb4(outX, outY, data->unk_7C + index * 0x10000 / 8, data->unk_70, 0x800);
    *outX += data->unk_68;
    *outY += data->unk_6C;
}

static s32 func_ov010_02126d04(TaskPool* pool, Task* task, void* args, s32 stage) {
    void* data = task->data;
    switch (stage) {
        case 0:
            return func_ov010_02126d54(data, args);
        case 1:
            return func_ov010_02126e58(data);
        case 2:
            return func_ov010_02126fdc(data);
        case 3:
            return func_ov010_02127094(data);
    }
    return 1;
}

static s32 func_ov010_02126d54(Enm006Swirl* data, Enm006Spawn* args) {
    s32 m;
    u16 v;
    s32 i;
    MI_CpuSet(data, 0, 0xA0);
    v = args->unk_00->base.spriteIndex;
    m = args->unk_00->base.sprite.sprite.bits_0_1;
    BtlSprite_LoadFromTable(m, &data->sprite, func_ov010_021256c0(v), data_ov010_021292c4, 0, data_ov010_021292b0[v], 0x30);
    BtlSprite_SetAnimFromTable(&data->sprite, 0, 0);
    data->unk_00 = args->unk_00;
    data->unk_68 = args->unk_00->base.actor.position.x;
    data->unk_6C = args->unk_00->base.actor.position.y;
    data->unk_74 = 0;
    data->unk_7E = 0;
    if (args->unk_00->base.actor.isFlipped == 0) {
        data->unk_78 = 1;
        data->unk_68 += 0x20000;
    } else {
        data->unk_78 = 0;
        data->unk_68 -= 0x20000;
    }
    for (i = 0; i < 8; i++) {
        data->unk_80[i] = 1;
    }
    return 1;
}

static s32 func_ov010_02126e58(Enm006Swirl* data) {
    s32 count = 0;
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 0;
    }
    if (data->unk_64 == 0) {
        data->unk_64++;
        BtlSe_PlayPanned(SEIDX_SE_006_WATER_SWIRL, BtlStage_ToScreenX(0, data->unk_00->base.actor.position.x));
    }
    s32 w = func_ov003_020cb744(0);
    s32 h = func_ov003_020cb7a4(0);
    BtlSprite_Update(&data->sprite);
    data->unk_70 += data->unk_74;
    s32 step = data->unk_74 + 0x9A;
    step += 0x100;
    data->unk_74 = step;
    if (data->unk_74 > 0x4000) {
        data->unk_74 = 0x4000;
    }
    if (data->unk_78 == 1) {
        data->unk_7C = data->unk_7C + data->unk_7E;
    } else {
        data->unk_7C = data->unk_7C - data->unk_7E;
    }
    data->unk_7E += 0x20;
    if (data->unk_7E > 0x200) {
        data->unk_7E = 0x200;
    }
    s32 i;
    for (i = 0; i < 8; i++) {
        if (data->unk_80[i] == 0) {
            continue;
        }
        s32 x;
        s32 y;
        func_ov010_02126c94(data, &x, &y, i);
        if (x - 0x10 < 0 || x + 0x10 >= w || y - 0x10 < 0 || y + 0x10 >= h) {
            data->unk_80[i] = 0;
        }
        BtlEnmAi_AttackAt(0x50, &data->unk_00->base, x, y, 0);
        count++;
    }
    return count != 0;
}

static s32 func_ov010_02126fdc(Enm006Swirl* data) {
    s32 flag = BtlEnmMgr_IsSubScreen(&data->sprite) != 0;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (data->unk_80[i] == 0) {
            continue;
        }
        s32 x;
        s32 y;
        s16 sx;
        s16 sy;
        func_ov010_02126c94(data, &x, &y, i);
        BtlStage_WorldToScreen(flag, &sx, &sy, x, y, 0);
        BtlSprite_SetPosition(&data->sprite, sx, sy);
        BtlSprite_SetSortKey(&data->sprite, 0x7FFFFFFF - y);
        BtlSprite_Render(&data->sprite);
    }
    return 1;
}

static s32 func_ov010_02127094(Enm006Swirl* data) {
    BtlSprite_Release(&data->sprite);
    return 1;
}
