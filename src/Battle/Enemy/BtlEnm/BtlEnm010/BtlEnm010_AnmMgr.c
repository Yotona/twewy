#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/BtlEnm/BtlEnm010.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"

#include <nitro/mi/cpumem.h>

typedef struct BtlEnm010Bss {
    /* 0x00 */ Task* task;
    /* 0x04 */ u8    tail[0x1C];
} BtlEnm010Bss;

typedef struct BtlEnm010AnmMgr {
    /* 0x00 */ BtlBinSet   bins;
    /* 0x14 */ BtlBinEntry entries[4];
    /* 0x34 */ s32         unk_34;
    /* 0x38 */ u16         unk_38;
    /* 0x3A */ u16         pad_3A;
} BtlEnm010AnmMgr;

static s32 func_ov011_021259d0(TaskPool* pool, Task* task, void* args, s32 stage);
static s32 func_ov011_02125a08(BtlEnm010AnmMgr* data, u16* arg1);
static s32 func_ov011_02125b88(BtlEnm010AnmMgr* data);

typedef struct BtlEnm010Pair {
    s32 max;
    s32 sec;
} BtlEnm010Pair;

static const u16 data_ov011_0212bf78[3] = {4, 4, 4};

static const u16 data_ov011_0212bf7e[3] = {448, 128, 112};

static const BattleSpriteAnim data_ov011_0212bf94[1] = {
    {1, 3, 2, 0},
};

static const BattleSpriteAnim data_ov011_0212bf9c[1] = {
    {1, 3, 2, 0},
};

static const BattleSpriteAnim data_ov011_0212bf8c[1] = {
    {1, 3, 2, 0},
};

static const BattleSpriteAnim data_ov011_0212bf84[1] = {
    {1, 3, 2, 0},
};

static const TaskHandle data_ov011_0212bfa4 = {"Task_BtlEnm010_AnmMgr", func_ov011_021259d0, sizeof(BtlEnm010AnmMgr)};

static const BattleSpriteAnim data_ov011_0212bfd0[2] = {
    {1, 3, 2, 0},
    {1, 3, 2, 1},
};

static const BattleSpriteAnim data_ov011_0212bfc0[2] = {
    {1, 3, 2, 0},
    {1, 3, 2, 1},
};

static const BattleSpriteAnim data_ov011_0212bfb0[2] = {
    {1, 3, 2, 0},
    {1, 3, 2, 1},
};

static const u16 data_ov011_0212bfe0[10] = {288, 328, 332, 384, 512, 420, 312, 336, 332, 332};

static const u16 data_ov011_0212bff4[10] = {7, 4, 4, 4, 4, 4, 4, 4, 4, 4};

static const BattleSpriteAnim data_ov011_0212c008[3] = {
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 2},
};

static const BattleSpriteAnim data_ov011_0212c020[4] = {
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 2},
    {1, 3, 2, 3},
};

static const BattleSpriteAnim data_ov011_0212c040[4] = {
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 2},
    {1, 3, 2, 3},
};

static const BattleSpriteAnim data_ov011_0212c090[6] = {
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 2},
    {1, 3, 2, 3},
    {1, 3, 2, 4},
    {1, 3, 2, 5},
};

static const BattleSpriteAnim data_ov011_0212c060[6] = {
    {1, 3, 2, 0},
    {4, 6, 5, 0},
    {4, 6, 5, 1},
    {4, 6, 5, 2},
    {4, 6, 5, 3},
    {4, 6, 5, 4},
};

static const BattleSpriteAnim data_ov011_0212c0c0[11] = {
    {1, 3, 2,  0},
    {1, 3, 2,  1},
    {1, 3, 2,  2},
    {1, 3, 2,  3},
    {1, 3, 2,  4},
    {1, 3, 2,  5},
    {1, 3, 2,  6},
    {1, 3, 2,  7},
    {1, 3, 2,  8},
    {1, 3, 2,  9},
    {1, 3, 2, 10},
};

static const void* data_ov011_0212cadc[3] = {data_ov011_0212bf8c, data_ov011_0212c0c0, data_ov011_0212c090};

static const void* data_ov011_0212cae8[3] = {&data_ov011_0212bdd8, &data_ov011_0212be50, &data_ov011_0212be48};

static const void* data_ov011_0212caf4[10] = {
    data_ov011_0212c060, data_ov011_0212bf9c, data_ov011_0212c040, data_ov011_0212bfd0, data_ov011_0212bf94,
    data_ov011_0212bfb0, data_ov011_0212bf84, data_ov011_0212c008, data_ov011_0212bfc0, data_ov011_0212c020};

static const void* data_ov011_0212cb1c[4][10] = {
    {    data_ov011_0212be28,     data_ov011_0212beb8,     data_ov011_0212bef8,     data_ov011_0212be78,data_ov011_0212bf38,
     data_ov011_0212bf58,     data_ov011_0212be98,     data_ov011_0212bf18,data_ov011_0212bed8,     data_ov011_0212be58                                                                           },
    {    data_ov011_0212be28,     data_ov011_0212beb8,     data_ov011_0212bef8,     data_ov011_0212be78, data_ov011_0212bf38,
     data_ov011_0212bf58,     data_ov011_0212be98,     data_ov011_0212bf18, data_ov011_0212bed8,     data_ov011_0212be58},
    {    data_ov011_0212be28,     data_ov011_0212beb8,     data_ov011_0212bef8,     data_ov011_0212be78, data_ov011_0212bf38,
     data_ov011_0212bf58,     data_ov011_0212be98,     data_ov011_0212bf18, data_ov011_0212bed8,     data_ov011_0212be58},
    {&data_ov011_0212be28[3], &data_ov011_0212beb8[3], &data_ov011_0212bef8[3], &data_ov011_0212be78[3],
     &data_ov011_0212bf38[3], &data_ov011_0212bf58[3], &data_ov011_0212be98[3], &data_ov011_0212bf18[3],
     &data_ov011_0212bed8[3], &data_ov011_0212be58[3]                                                                   },
};

static BtlEnm010Bss data_ov011_0212cca0;

void func_ov011_021256c0(u16 arg0) {
    u16   param              = arg0;
    u32   zero               = 0;
    Task* t                  = EasyTask_CreateTask(&gBattle->commonPool, &data_ov011_0212bfa4, 0, 0, zero, &param);
    data_ov011_0212cca0.task = t;
}

void func_ov011_02125714(void) {
    Task* t = EasyTask_GetTaskById(&gBattle->commonPool, data_ov011_0212cca0.task);
    if (t != NULL) {
        t->flags |= 0x10;
    }
}

void func_ov011_02125750(s32 arg0, BattleSprite* arg1, s32 arg2) {
    s32              flag = (arg1->flags & BTL_SPRITE_FLAG_FLIPPED) ? 1 : 0;
    void*            bin;
    BtlEnm010AnmMgr* data;
    s32              slot;
    s32              size;
    u16              phase;

    BtlSprite_Release(arg1);
    data = EasyTask_GetTaskData(&gBattle->commonPool, data_ov011_0212cca0.task);
    bin  = data_ov011_0212cb1c[data->unk_38][arg2];
    if (func_ov003_020cb32c(&data->bins, bin) == 0) {
        slot = 0;
        do {
            if (func_ov003_020cb348(&data->bins, (u16)slot) <= 1) {
                break;
            }
            slot++;
        } while (slot < 2);
        func_ov003_020cb304(&data->bins, (u16)slot);
        if (slot == 0) {
            size = 0;
        } else {
            size = data->unk_34 - func_ov003_020cb368(bin);
        }
        func_ov003_020cb128(&data->entries[slot].id, bin, size);
        func_ov003_020cb200(&data->bins, (u16)slot);
    }
    phase = data_ov011_0212bff4[arg2];
    if (data->unk_38 != 3) {
        phase = phase + data->unk_38;
    }
    BtlSprite_LoadFromTable(arg0, arg1, (const BinIdentifier*)bin, (const BattleSpriteAnim*)data_ov011_0212caf4[arg2], 0,
                            phase, data_ov011_0212bfe0[arg2]);
    if (flag == 1) {
        arg1->flags |= BTL_SPRITE_FLAG_FLIPPED;
    }
}

void func_ov011_021258b4(s32 arg0, BattleSprite* arg1, s32 arg2) {
    void*            bin;
    BtlEnm010AnmMgr* data;
    s32              slot;
    s32              size;
    u16              elem;
    u16              pal;

    data = EasyTask_GetTaskData(&gBattle->commonPool, data_ov011_0212cca0.task);
    bin  = data_ov011_0212cae8[arg2];
    if (func_ov003_020cb32c(&data->bins, bin) == 0) {
        slot = 2;
        do {
            if (func_ov003_020cb348(&data->bins, (u16)slot) <= 1) {
                break;
            }
            slot++;
        } while (slot < 4);
        func_ov003_020cb304(&data->bins, (u16)slot);
        if (slot == 2) {
            size = data->unk_34;
        } else {
            s32 base = data->bins.size;
            size     = base - func_ov003_020cb368(bin);
        }
        func_ov003_020cb128(&data->entries[slot].id, bin, size);
        func_ov003_020cb200(&data->bins, (u16)slot);
    }
    elem = data_ov011_0212bf78[arg2];
    pal  = data_ov011_0212bf7e[arg2];
    BtlSprite_LoadFromTable(arg0, arg1, (const BinIdentifier*)bin, (const BattleSpriteAnim*)data_ov011_0212cadc[arg2], 0, elem,
                            pal);
}

static s32 func_ov011_021259d0(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlEnm010AnmMgr* data = task->data;

    switch (stage) {
        case 0:
            return func_ov011_02125a08(data, args);
        case 3:
            return func_ov011_02125b88(data);
        default:
            return 1;
    }
}

static s32 func_ov011_02125a08(BtlEnm010AnmMgr* data, u16* arg1) {
    BtlEnm010Pair p10 = {0, 0};
    BtlEnm010Pair p3  = {0, 0};
    s32           i;
    s32           size;

    MI_CpuSet(data, 0, 0x3C);
    for (i = 0; i < 10; i++) {
        size = func_ov003_020cb368(data_ov011_0212cb1c[arg1[0]][i]);
        if ((u32)size > (u32)p10.max) {
            p10.sec = p10.max;
            p10.max = size;
        } else if ((u32)size > (u32)p10.sec) {
            p10.sec = size;
        }
    }
    for (i = 0; i < 3; i++) {
        size = func_ov003_020cb368(data_ov011_0212cae8[i]);
        if ((u32)size > (u32)p3.max) {
            p3.sec = p3.max;
            p3.max = size;
        } else if ((u32)size > (u32)p3.sec) {
            p3.sec = size;
        }
    }
    func_ov003_020cb128(&data->entries[0].id, data_ov011_0212cb1c[arg1[0]][0], 0);
    func_ov003_020cb128(&data->entries[1].id, 0, 0);
    func_ov003_020cb128(&data->entries[2].id, 0, 0);
    func_ov003_020cb128(&data->entries[3].id, 0, 0);
    func_ov003_020cb130(&data->bins, data->entries, 4, p10.max + p10.sec + p3.max + p3.sec, "BtlEnm010_AnmMgr");
    func_ov003_020cb150(&data->bins);
    func_ov003_020cb200(&data->bins, 0);
    data->unk_38 = arg1[0];
    data->unk_34 = p10.max + p10.sec;
    return 1;
}

static s32 func_ov011_02125b88(BtlEnm010AnmMgr* data) {
    func_ov003_020cb194(&data->bins);
    return 1;
}
