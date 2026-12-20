#include "Battle/Core/BtlSprite.h"
#include "Battle/Partner/Joshua.h"
#include "Battle/Tasks/BtlCutIn.h"
#include "Engine/EasyTask.h"
#include "Engine/Sound/SndMgr.h"
#include <nitro/fx.h>
#include <nitro/mi/cpumem.h>

typedef struct BtlFeat10Aura BtlFeat10Aura;

/// One step of the aura's state list; returns 2 to run the next step at once, 1 to delete the task.
typedef s32 (*BtlFeat10AuraState)(BtlFeat10Aura*);

/// Creation arguments of the aura task, copied whole into it.
typedef struct BtlFeat10AuraArgs {
    /* 0x0 */ s32 engine; // screen the aura is drawn on; also picks the state list
    /* 0x4 */ u16 variant;
    /* 0x6 */ u16 unk_06;
} BtlFeat10AuraArgs; // Size: 0x8

struct BtlFeat10Aura {
    /* 0x000 */ BtlFeat10AuraArgs   args;
    /* 0x008 */ BtlFeat10AuraState* states;
    /* 0x00C */ s32                 unk_0C;
    /* 0x010 */ BattleSprite        sprite_10;
    /* 0x070 */ s32                 unk_70;
    /* 0x074 */ s32                 unk_74;
    /* 0x078 */ BattleSprite        sprite_78;
    /* 0x0D8 */ s32                 unk_D8;
    /* 0x0DC */ s32                 unk_DC;
    /* 0x0E0 */ BattleSprite        sprite_E0;
    /* 0x140 */ s32                 unk_140;
    /* 0x144 */ s32                 unk_144;
    /* 0x148 */ u8                  unk_148[0x8];
    /* 0x150 */ s32                 unk_150;
    /* 0x154 */ u8                  unk_154[0x2];
    /* 0x156 */ u16                 unk_156;
    /* 0x158 */ u16                 unk_158;
    /* 0x15A */ s16                 unk_15A;
    /* 0x15C */ s16                 unk_15C;
    /* 0x15E */ u8                  unk_15E[0xA];
    /* 0x168 */ s32                 unk_168;
    /* 0x16C */ s32                 unk_16C;
}; // Size: 0x170

static void func_ov005_020ec210(BtlFeat10Aura* aura);
static void func_ov005_020ec22c(BtlFeat10Aura* aura, BtlFeat10AuraState* states);
static s32  func_ov005_020ec234(BtlFeat10Aura* aura);
static s32  func_ov005_020ec23c(BtlFeat10Aura* aura);
static s32  func_ov005_020ec35c(BtlFeat10Aura* aura);
static s32  func_ov005_020ec470(BtlFeat10Aura* aura);
static s32  func_ov005_020ec4a4(BtlFeat10Aura* aura);
static s32  func_ov005_020ec4d8(BtlFeat10Aura* aura);
static s32  func_ov005_020ec50c(BtlFeat10Aura* aura);
static s32  func_ov005_020ec534(BtlFeat10Aura* aura);
static s32  func_ov005_020ec55c(BtlFeat10Aura* aura);
static s32  func_ov005_020ec584(BtlFeat10Aura* aura);
static s32  func_ov005_020ec5b0(BtlFeat10Aura* aura);
static s32  func_ov005_020ec5dc(BtlFeat10Aura* aura);
static s32  func_ov005_020ec608(BtlFeat10Aura* aura);
static s32  func_ov005_020ec698(BtlFeat10Aura* aura);
static s32  BtlFeat10_Aura_Init(TaskPool* pool, Task* task, void* args);
static s32  BtlFeat10_Aura_Update(TaskPool* pool, Task* task, void* args);
static s32  BtlFeat10_Aura_Render(TaskPool* pool, Task* task, void* args);
static s32  BtlFeat10_Aura_Destroy(TaskPool* pool, Task* task, void* args);
static s32  BtlFeat10_Aura_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

u32 data_ov005_020f0c24[1];

static BtlFeat10AuraState data_ov005_020f0908[9] = {
    func_ov005_020ec23c, func_ov005_020ec698, func_ov005_020ec4a4, func_ov005_020ec608, func_ov005_020ec534,
    func_ov005_020ec608, func_ov005_020ec5b0, func_ov005_020ec608, func_ov005_020ec234,
};

static BtlFeat10AuraState data_ov005_020f092c[9] = {
    func_ov005_020ec35c, func_ov005_020ec698, func_ov005_020ec4a4, func_ov005_020ec608, func_ov005_020ec534,
    func_ov005_020ec608, func_ov005_020ec5b0, func_ov005_020ec608, func_ov005_020ec234,
};

static BtlFeat10AuraState data_ov005_020f0950[9] = {
    func_ov005_020ec23c, func_ov005_020ec698, func_ov005_020ec4d8, func_ov005_020ec608, func_ov005_020ec55c,
    func_ov005_020ec608, func_ov005_020ec5dc, func_ov005_020ec608, func_ov005_020ec234,
};

static BtlFeat10AuraState data_ov005_020f0974[9] = {
    func_ov005_020ec23c, func_ov005_020ec698, func_ov005_020ec470, func_ov005_020ec608, func_ov005_020ec50c,
    func_ov005_020ec608, func_ov005_020ec584, func_ov005_020ec608, func_ov005_020ec234,
};

static BtlFeat10AuraState data_ov005_020f0998[9] = {
    func_ov005_020ec35c, func_ov005_020ec698, func_ov005_020ec470, func_ov005_020ec608, func_ov005_020ec50c,
    func_ov005_020ec608, func_ov005_020ec584, func_ov005_020ec608, func_ov005_020ec234,
};

static BtlFeat10AuraState data_ov005_020f09bc[9] = {
    func_ov005_020ec35c, func_ov005_020ec698, func_ov005_020ec4d8, func_ov005_020ec608, func_ov005_020ec55c,
    func_ov005_020ec608, func_ov005_020ec5dc, func_ov005_020ec608, func_ov005_020ec234,
};

static const TaskHandle Tsk_BtlFeat10_Aura = {"Tsk_BtlFeat10_Aura", BtlFeat10_Aura_RunTask, sizeof(BtlFeat10Aura)};

static const BattleSpriteAnim data_ov005_020f0640[3] = {
    {5,  7,  6, 0},
    {9, 11, 10, 1},
    {9, 11, 10, 0},
};

/// The aura's state lists, by [variant][args->unk_00 == 0].
static BtlFeat10AuraState* const data_ov005_020f0658[6] = {
    data_ov005_020f0974, data_ov005_020f0998, data_ov005_020f0908,
    data_ov005_020f092c, data_ov005_020f0950, data_ov005_020f09bc,
};

static const BattleSpriteAnim data_ov005_020f0670[3] = {
    {1,  3,  2, 0},
    {9, 11, 10, 1},
    {9, 11, 10, 0},
};

static void func_ov005_020ec210(BtlFeat10Aura* feat) {
    feat->unk_15A   = (feat->unk_15A + 1);
    *&feat->unk_156 = 0;
}

static void func_ov005_020ec22c(BtlFeat10Aura* feat, BtlFeat10AuraState* states) {
    feat->states = states;
}

static s32 func_ov005_020ec234(BtlFeat10Aura* feat) {
    return 1;
}

static s32 func_ov005_020ec23c(BtlFeat10Aura* feat) {
    data_ov005_020f0c24[0] = 0;
    feat->unk_70           = 0x80000;
    feat->unk_74           = 0x91000;
    BtlSprite_LoadFromTable(feat->args.engine, &feat->sprite_10, &Iden_BtlSpecialYoshua, data_ov005_020f0640, 0, 8, 80);
    BtlSprite_SetAnimFromTable(&feat->sprite_10, 0, 0);
    feat->unk_D8 = (feat->unk_70);
    feat->unk_DC = (feat->unk_74 - 0x14000);
    BtlSprite_LoadFromTable(feat->args.engine, &feat->sprite_78, &Iden_BtlSpecialYoshua, data_ov005_020f0640, 1, 12, 80);
    BtlSprite_SetAnimFromTable(&feat->sprite_78, 1, 0);
    feat->unk_140 = (feat->unk_70);
    feat->unk_144 = (feat->unk_74 + 0x38000);
    BtlSprite_LoadFromTable(feat->args.engine, &feat->sprite_E0, &Iden_BtlSpecialYoshua, data_ov005_020f0640, 2, 12, 80);
    BtlSprite_SetAnimFromTable(&feat->sprite_E0, 2, 0);
    func_ov005_020ec210(feat);
    return 2;
}

static s32 func_ov005_020ec35c(BtlFeat10Aura* feat) {
    feat->unk_70 = 0x80000;
    feat->unk_74 = 0x87000;
    BtlSprite_LoadFromTable(feat->args.engine, &feat->sprite_10, &Iden_BtlSpecialYoshua, data_ov005_020f0670, 0, 4, 80);
    BtlSprite_SetAnimFromTable(&feat->sprite_10, 0, 0);
    feat->unk_D8 = (feat->unk_70);
    feat->unk_DC = (feat->unk_74 - 0x14000);
    BtlSprite_LoadFromTable(feat->args.engine, &feat->sprite_78, &Iden_BtlSpecialYoshua, data_ov005_020f0670, 1, 12, 80);
    BtlSprite_SetAnimFromTable(&feat->sprite_78, 1, 0);
    feat->unk_140 = (feat->unk_70);
    feat->unk_144 = (feat->unk_74 - 0x38000);
    BtlSprite_LoadFromTable(feat->args.engine, &feat->sprite_E0, &Iden_BtlSpecialYoshua, data_ov005_020f0670, 2, 12, 80);
    BtlSprite_SetAnimFromTable(&feat->sprite_E0, 2, 0);
    func_ov005_020ec210(feat);
    return 2;
}

static s32 func_ov005_020ec470(BtlFeat10Aura* feat) {
    feat->unk_15C = 20;
    feat->unk_168 = 0xFFFFFD9A;
    feat->unk_16C = 0xFFFFFEE1;
    func_ov005_020ec210(feat);
    return 2;
}

static s32 func_ov005_020ec4a4(BtlFeat10Aura* feat) {
    feat->unk_15C = 20;
    feat->unk_168 = 0xFFFFFD9A;
    feat->unk_16C = 0xFFFFFEE1;
    func_ov005_020ec210(feat);
    return 2;
}

static s32 func_ov005_020ec4d8(BtlFeat10Aura* feat) {
    feat->unk_15C = 20;
    feat->unk_168 = 0xFFFFFD9A;
    feat->unk_16C = 0xFFFFFEE1;
    func_ov005_020ec210(feat);
    return 2;
}

static s32 func_ov005_020ec50c(BtlFeat10Aura* feat) {
    feat->unk_15C = 10;
    feat->unk_168 = 0xFFFFFEE1;
    func_ov005_020ec210(feat);
    return 2;
}

static s32 func_ov005_020ec534(BtlFeat10Aura* feat) {
    feat->unk_15C = 10;
    feat->unk_168 = -0x800;
    func_ov005_020ec210(feat);
    return 2;
}

static s32 func_ov005_020ec55c(BtlFeat10Aura* feat) {
    feat->unk_15C = 10;
    feat->unk_168 = -0x800;
    func_ov005_020ec210(feat);
    return 2;
}

static s32 func_ov005_020ec584(BtlFeat10Aura* feat) {
    feat->unk_15C = 250;
    feat->unk_168 = -82;
    feat->unk_16C = 0;
    func_ov005_020ec210(feat);
    return 2;
}

static s32 func_ov005_020ec5b0(BtlFeat10Aura* feat) {
    feat->unk_15C = 210;
    feat->unk_168 = -82;
    feat->unk_16C = 0;
    func_ov005_020ec210(feat);
    return 2;
}

static s32 func_ov005_020ec5dc(BtlFeat10Aura* feat) {
    feat->unk_15C = 360;
    feat->unk_168 = -82;
    feat->unk_16C = 0;
    func_ov005_020ec210(feat);
    return 2;
}

static s32 func_ov005_020ec608(BtlFeat10Aura* feat) {
    s32 temp_r5;

    feat->unk_74  = (feat->unk_74 + feat->unk_168);
    feat->unk_DC  = (feat->unk_DC + feat->unk_168);
    feat->unk_144 = (feat->unk_144 + feat->unk_168);
    temp_r5       = feat->unk_16C;
    if (((f32)temp_r5 / 4096.0f) < 0.0f) {
        feat->unk_168 = (feat->unk_168 + temp_r5);
    }
    *&feat->unk_15C = (*(u16*)&feat->unk_15C - 1);
    if (*(u16*)&feat->unk_15C == 0) {
        func_ov005_020ec210(feat);
    }
    return 0;
}

static s32 func_ov005_020ec698(BtlFeat10Aura* feat) {
    if (feat->unk_156 == 0) {
        feat->unk_156 = 5;
        feat->unk_150 = 0x10000;
    }
    feat->unk_156 = (feat->unk_156 - 1);
    if (feat->unk_156 == 0) {
        func_ov005_020ec210(feat);
    }
    return 0;
}

static s32 BtlFeat10_Aura_Init(TaskPool* pool, Task* task, void* args) {
    typedef struct {
        BtlFeat10AuraState* states[2];
    } Choice;
    typedef struct {
        Choice rows[3];
    } ChoiceTable;
    ChoiceTable    choices;
    BtlFeat10Aura* aura = task->data;

    MI_CpuSet(aura, 0, sizeof(BtlFeat10Aura));
    aura->args    = *(const BtlFeat10AuraArgs*)args;
    aura->unk_158 = 0;
    choices       = *(const ChoiceTable*)data_ov005_020f0658;
    if (aura->args.engine == 0) {
        func_ov005_020ec22c(aura, choices.rows[aura->args.variant].states[1]);
    } else {
        func_ov005_020ec22c(aura, choices.rows[aura->args.variant].states[0]);
    }
    return 1;
}

static s32 BtlFeat10_Aura_Update(TaskPool* pool, Task* task, void* args) {
    s32            temp_r0;
    BtlFeat10Aura* feat = task->data;

    if (feat->states[feat->unk_15A] == 0) {
        return 0;
    }
    do {
        temp_r0 = feat->states[feat->unk_15A](feat);
    } while (temp_r0 == 2);
    if (temp_r0 == 1) {
        return 0;
    }
    if (data_ov005_020f0c24[0]) {
        return 0;
    }
    BtlSprite_Update(&feat->sprite_10);
    BtlSprite_Update(&feat->sprite_78);
    BtlSprite_Update(&feat->sprite_E0);
    if (feat->unk_0C == 0) {
        if ((feat->unk_158 % 36) == 0) {
            SndMgr_StartPlayingSE(366);
        }
    }
    return 1;
}

// Nonmatching
static s32 BtlFeat10_Aura_Render(TaskPool* pool, Task* task, void* args) {
    BtlFeat10Aura* feat = task->data;

    BtlSprite_SetPosition(&feat->sprite_78, (s16)(feat->unk_D8 >> FX32_SHIFT), (s16)(feat->unk_DC >> FX32_SHIFT));
    BtlSprite_SetSortKey(&feat->sprite_78, 0x7FFFFFFF - feat->unk_74);
    BtlSprite_Render(&feat->sprite_78);
    BtlSprite_SetPosition(&feat->sprite_10, (s16)(feat->unk_70 >> FX32_SHIFT), (s16)(feat->unk_74 >> FX32_SHIFT));
    BtlSprite_SetSortKey(&feat->sprite_10, 0x7FFFFFFF - feat->unk_74);
    BtlSprite_Render(&feat->sprite_10);
    BtlSprite_SetPosition(&feat->sprite_E0, (s16)(feat->unk_140 >> FX32_SHIFT), (s16)(feat->unk_144 >> FX32_SHIFT));
    BtlSprite_SetSortKey(&feat->sprite_E0, 0x7FFFFFFF - feat->unk_144);
    BtlSprite_Render(&feat->sprite_E0);
    return 1;
}

static s32 BtlFeat10_Aura_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlFeat10Aura* feat = task->data;

    BtlSprite_Release(&feat->sprite_10);
    BtlSprite_Release(&feat->sprite_78);
    BtlSprite_Release(&feat->sprite_E0);
    return 0;
}

static s32 BtlFeat10_Aura_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlFeat10_Aura_Init,
        .update     = BtlFeat10_Aura_Update,
        .render     = BtlFeat10_Aura_Render,
        .cleanup    = BtlFeat10_Aura_Destroy,
    };
    return stages.iter[stage](pool, task, args);
}

void BtlFeat10_Aura_CreateTask(TaskPool* pool, s32 arg1, s16 arg2) {
    struct {
        s32 sp8;
        s16 spC;
    } params;

    params.sp8 = arg1;
    params.spC = arg2;
    EasyTask_CreateTask(pool, &Tsk_BtlFeat10_Aura, NULL, 0, NULL, &params.sp8);
}
