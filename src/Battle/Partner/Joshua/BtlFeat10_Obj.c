#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Partner/Joshua.h"
#include "Battle/Tasks/BtlCutIn.h"
#include "Battle/Tasks/BtlEff.h"
#include "Engine/EasyTask.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>
#include <nitro/os.h>

/// One entry of the falling-object pattern table.
struct BtlFeat10ObjPattern {
    /* 0x0 */ u16 unk0;
    /* 0x2 */ u16 unk2;
    /* 0x4 */ u16 unk4;
    /* 0x6 */ u16 unk6;
    /* 0x8 */ u16 unk8;
}; // Size: 0xA

typedef struct BtlFeat10Obj BtlFeat10Obj;

/// One step of the state list; 2 runs the next step at once.
typedef s32 (*BtlFeat10ObjState)(BtlFeat10Obj*);

typedef struct BtlFeat10ObjParams {
    /* 0x00 */ u8           unk_00[4];
    /* 0x04 */ s32          mode;
    /* 0x08 */ BattleSprite sprites[2];
    /* 0xC8 */ s32          x;
    /* 0xCC */ s32          y;
    /* 0xD0 */ s32          unk_D4;
    /* 0xD4 */ s32          unk_D8;
    /* 0xD8 */ s32          unk_DC;
    /* 0xDC */ u8           unk_E0[8];
    /* 0xE4 */ s32          shadowVisible;
    /* 0xE8 */ s32          flipped;
    /* 0xEC */ u16          variant;
    /* 0xEE */ u8           padding[2];
} BtlFeat10ObjParams; // Size: 0xF0

struct BtlFeat10Obj {
    /* 0x00 */ BtlFeat10ObjState* states;
    /* 0x04 */ BtlFeat10ObjParams params;
    /* 0xF4 */ u16                unk_F4;
    /* 0xF6 */ s16                unk_F6;
    /* 0xF8 */ u16                unk_F8;
    /* 0xFA */ u8                 unk_FA[0x6];
    /* 0x100 */ s32               unk_100;
    /* 0x104 */ s32               unk_104;
    /* 0x108 */ u8                unk_108[0x4];
    /* 0x10C */ s16               unk_10C;
    /* 0x10E */ s16               unk_10E;
    /* 0x110 */ s16               unk_110;
    /* 0x112 */ u8                unk_112[0x2];
}; // Size: 0x114

static void func_ov005_020ec9b0(BtlFeat10Obj* feat);
static void func_ov005_020ec9d4(BtlFeat10Obj* obj, BtlFeat10ObjState* states);
static void func_ov005_020ec9dc(BtlFeat10Obj* feat);
static s32  func_ov005_020eca84(BtlFeat10Obj* obj);
static s32  func_ov005_020eca8c(BtlFeat10Obj* obj);
static s32  func_ov005_020ecab4(BtlFeat10Obj* obj);
static void func_ov005_020ecae0(BtlFeat10Obj* feat);
static s32  func_ov005_020ecb54(BtlFeat10Obj* obj);
static s32  func_ov005_020ecb88(BtlFeat10Obj* obj);
static s32  BtlFeat10_Obj_Init(TaskPool* pool, Task* task, void* args);
static s32  BtlFeat10_Obj_Update(TaskPool* pool, Task* task, void* args);
static s32  BtlFeat10_Obj_Render(TaskPool* pool, Task* task, void* args);
static s32  BtlFeat10_Obj_Destroy(TaskPool* pool, Task* task, void* args);
static s32  BtlFeat10_Obj_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static BtlFeat10ObjState data_ov005_020f09f4[5] = {
    func_ov005_020eca8c, func_ov005_020ecab4, func_ov005_020ecb54, func_ov005_020ecb88, func_ov005_020eca84,
};

static const TaskHandle Tsk_BtlFeat10_Obj = {"Tsk_BtlFeat10_Obj", BtlFeat10_Obj_RunTask, sizeof(BtlFeat10Obj)};

static const struct BtlFeat10ObjPattern data_ov005_020f06a4[10] = {
    {45, 47, 46, 48, 0},
    {45, 47, 46, 48, 1},
    {45, 47, 46, 48, 2},
    {49, 51, 50, 52, 0},
    {49, 51, 50, 52, 1},
    {45, 47, 46, 48, 3},
    {49, 51, 50, 52, 2},
    {45, 47, 46, 48, 4},
    {53, 55, 54, 56, 0},
    {57, 59, 58, 60, 0},
};

static void func_ov005_020ec9b0(BtlFeat10Obj* feat) {
    feat->unk_F6  = (feat->unk_F6 + 1);
    feat->unk_10C = 0;
    feat->unk_10E = 0;
    feat->unk_110 = 0;
}

static void func_ov005_020ec9d4(BtlFeat10Obj* feat, BtlFeat10ObjState* states) {
    feat->states = states;
}

static void func_ov005_020ec9dc(BtlFeat10Obj* feat) {
    const struct BtlFeat10ObjPattern* pattern;

    pattern = &data_ov005_020f06a4[feat->params.variant];
    if ((feat->params.y) < 0xE0000) {
        return;
    }
    if (feat->params.sprites[0].sprite.bits_0_1 == 0) {
        return;
    }
    BtlSprite_Release((&feat->params.sprites[0]));
    BtlSprite_LoadDirect(0, (&feat->params.sprites[0]), &Iden_BtlPly02, pattern->unk0, pattern->unk2, pattern->unk4,
                         pattern->unk6, pattern->unk8);
    BtlSprite_SetAnim((&feat->params.sprites[0]), pattern->unk8, 0);
    BtlSprite_SetFlip((&feat->params.sprites[0]), feat->params.flipped);
}

static s32 func_ov005_020eca84(BtlFeat10Obj* feat) {
    return 1;
}

static s32 func_ov005_020eca8c(BtlFeat10Obj* feat) {
    *&feat->unk_F4 = 0;
    feat->unk_100  = 0;
    feat->unk_104  = 1434;
    func_ov005_020ec9b0(feat);
    return 2;
}

static s32 func_ov005_020ecab4(BtlFeat10Obj* feat) {
    if (feat->unk_F4 == 0) {
        func_ov005_020ec9b0(feat);
    }
    feat->unk_F4 = (feat->unk_F4 - 1);
    return 0;
}

static void func_ov005_020ecae0(BtlFeat10Obj* feat) {

    switch (feat->params.variant) {
        case 0:
        case 1:
        case 2:
        case 3:
            BtlSe_PlayAtMainX(SEIDX_SE_OBJ_S01, feat->params.x);
            return;
        case 5:
        case 6:
        case 7:
            BtlSe_PlayAtMainX(SEIDX_SE_OBJ_M01, feat->params.x);
            return;
        case 8:
        case 9:
            BtlSe_PlayAtMainX(SEIDX_SE_OBJ_L01, feat->params.x);
            return;
        default:
        case 4:
            OS_WaitForever();
            return;
    }
}

static s32 func_ov005_020ecb54(BtlFeat10Obj* feat) {
    *&feat->unk_F4 = 0x23;
    feat->unk_100  = 0x2000;
    feat->unk_104  = 2458;
    *&feat->unk_F8 = 0;
    func_ov005_020ec9b0(feat);
    return 2;
}

static s32 func_ov005_020ecb88(BtlFeat10Obj* feat) {
    s32 temp_r0_2;
    s32 var_r0;
    s32 var_r1;
    u32 temp_r2;

    temp_r2 = feat->params.sprites[0].sprite.bits_0_1;
    feat->params.y += feat->unk_100;
    if (feat->params.unk_DC) {
        var_r0 = feat->unk_100 + 1229;
    } else {
        var_r0 = feat->unk_100 + feat->unk_104;
    }
    feat->unk_100 = var_r0;
    switch (feat->params.mode) {
        case 1:
            if ((temp_r2 == 1) && (feat->params.unk_DC == 0)) {
                if ((feat->params.y) > 0x64000) {
                    feat->unk_100       = -0x5000;
                    feat->params.unk_DC = 1;
                    func_ov005_020ecae0(feat);
                    feat->params.unk_D8 = 0;
                    feat->params.unk_D4 = 0x5000;
                }
            }
            break;
        case 0:
            if ((temp_r2 == 0) && (feat->params.unk_DC == 0)) {
                if ((u16)(feat->params.variant + 65528) <= 1) {
                    var_r1 = 0x18C000;
                } else {
                    var_r1 = 0x164000;
                }
                if ((feat->params.y) > var_r1) {
                    feat->unk_100       = -0x5000;
                    feat->params.unk_DC = 1;
                    func_ov005_020ecae0(feat);
                    feat->params.unk_D8 = 0;
                    feat->params.unk_D4 = 0x5000;
                }
            }
            break;
        case 2:
        default:
            break;
    }
    func_ov005_020ec9dc(feat);
    if (feat->params.unk_DC) {
        temp_r0_2           = feat->params.unk_D4 - 0x1000;
        feat->params.unk_D4 = temp_r0_2;
        if (temp_r0_2 < 0) {
            feat->params.unk_D4 = 0x5000;
            feat->params.unk_D8 = (feat->params.unk_D8 + 0x1000);
        }
        if ((feat->params.unk_D8) >= 0x5000) {
            func_ov005_020ec9b0(feat);
        }
        return 0;
    }
    if ((u16)(feat->params.variant + 65528) <= 1) {
        if (feat->unk_F8 % 5) {
            BtlEff_Splash_Spawn(feat->params.sprites[0].sprite.bits_0_1, feat->params.x, feat->params.y, 0, 4, 1);
        }
    }
    if ((feat->params.y) > 0x1E0000) {
        func_ov005_020ec9b0(feat);
    }
    feat->unk_F8 = (feat->unk_F8 + 1);
    feat->unk_F4 = (feat->unk_F4 - 1);
    return 0;
}

static s32 BtlFeat10_Obj_Init(TaskPool* pool, Task* task, void* args) {
    const BtlFeat10ObjParams*         params = args;
    const struct BtlFeat10ObjPattern* temp_r5_2;
    u16                               temp_r5;
    BtlFeat10Obj*                     feat = task->data;

    MI_CpuSet(feat, 0, sizeof(BtlFeat10Obj));
    feat->params.variant = params->variant;
    feat->params.flipped = params->flipped;
    feat->params.x       = params->x;
    feat->params.y       = -0x14000;
    feat->params.mode    = params->mode;
    temp_r5              = feat->params.variant;
    temp_r5_2            = &data_ov005_020f06a4[temp_r5];
    BtlSprite_LoadDirect(1, &feat->params.sprites[0], &Iden_BtlPly02, data_ov005_020f06a4[temp_r5].unk0, temp_r5_2->unk2,
                         temp_r5_2->unk4, temp_r5_2->unk6, temp_r5_2->unk8);
    BtlSprite_SetAnim(&feat->params.sprites[0], temp_r5_2->unk8, 0);
    BtlSprite_SetFlip(&feat->params.sprites[0], feat->params.flipped);
    BtlSprite_LoadDirect(1, &feat->params.sprites[1], &Iden_BtlPly02, 0x1F, 0x21, 0x20, 0x2CU, 0);
    BtlSprite_SetAnim(&feat->params.sprites[1], 0, 1);
    BtlSprite_SetPriority(&feat->params.sprites[1], 0);
    feat->params.shadowVisible = 1;
    BtlSe_PlayAtSubX(SEIDX_SE_JOSHUA_OBJ_FALL, feat->params.x);
    func_ov005_020ec9d4(feat, data_ov005_020f09f4);
    return 1;
}

static s32 BtlFeat10_Obj_Update(TaskPool* pool, Task* task, void* args) {
    s32           temp_r0;
    BtlFeat10Obj* feat = task->data;

    if (feat->states[feat->unk_F6] == 0) {
        return 0;
    }
    do {
        temp_r0 = feat->states[feat->unk_F6](feat);
    } while (temp_r0 == 2);
    if (temp_r0 == 1) {
        return 0;
    }
    BtlSprite_Update(&feat->params.sprites[0]);
    if (feat->params.shadowVisible) {
        if (SpriteMgr_IsAnimationFinished(&feat->params.sprites[1].sprite)) {
            feat->params.shadowVisible = 0;
        } else {
            BtlSprite_Update(&feat->params.sprites[1]);
            BtlSprite_Update(&feat->params.sprites[1]);
            BtlSprite_Update(&feat->params.sprites[1]);
        }
    }
    if (BtlFeat10_Ended[0]) {
        return 0;
    }
    if (BtlActSp00_Released != 1) {
        return 1;
    }
    return 0;
}

static s32 BtlFeat10_Obj_Render(TaskPool* pool, Task* task, void* args) {
    BtlFeat10Obj* feat = task->data;
    s32           screenX;
    s32           screenY;

    if ((feat->params.unk_D4) < (feat->params.unk_D8)) {
        return 1;
    }
    screenX = (s16)(feat->params.x >> 12);
    screenY = (s16)(feat->params.y >> 12);
    if (feat->params.sprites[0].sprite.bits_0_1 == 0) {
        screenY = (s16)(screenY - 256);
    }
    if (feat->params.shadowVisible) {
        BtlSprite_SetPosition(&feat->params.sprites[1], screenX, 0x60);
        BtlSprite_SetSortKey(&feat->params.sprites[1], 0x7FFFEFFF - feat->params.y);
        BtlSprite_SetPriority(&feat->params.sprites[1], 2);
        BtlSprite_Render(&feat->params.sprites[1]);
    }
    BtlSprite_SetPosition(&feat->params.sprites[0], screenX, screenY);
    BtlSprite_SetSortKey(&feat->params.sprites[0], 0x7FFFFFFF - feat->params.y);
    BtlSprite_SetPriority(&feat->params.sprites[1], 1);
    BtlSprite_Render(&feat->params.sprites[0]);
    return 1;
}

static s32 BtlFeat10_Obj_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlFeat10Obj* feat = task->data;

    BtlSprite_Release(&feat->params.sprites[1]);
    BtlSprite_Release(&feat->params.sprites[0]);
    return 0;
}

static s32 BtlFeat10_Obj_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlFeat10_Obj_Init,
        .update     = BtlFeat10_Obj_Update,
        .render     = BtlFeat10_Obj_Render,
        .cleanup    = BtlFeat10_Obj_Destroy,
    };
    return stages.iter[stage](pool, task, args);
}

void BtlFeat10_Obj_CreateTask(u16 arg0, s32 arg1, s32 arg2) {
    BtlFeat10ObjParams params;

    params.x       = arg1;
    params.variant = arg0;
    params.flipped = 0;
    params.mode    = arg2;
    EasyTask_CreateTask(&gBattle->specialPool, &Tsk_BtlFeat10_Obj, NULL, 0, NULL, &params);
}
