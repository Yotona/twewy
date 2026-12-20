#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Partner/Joshua.h"
#include "Battle/Tasks/BtlCutIn.h"
#include "Display.h"
#include "Engine/EasyTask.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlFeat11Meteo BtlFeat11Meteo;

/// One step of the state list; 2 runs the next step at once.
typedef s32 (*BtlFeat11MeteoState)(BtlFeat11Meteo*);

typedef struct BtlFeat11MeteoParams {
    /* 0x00 */ s32          engine;
    /* 0x04 */ BattleSprite sprites[2];
    /* 0xC4 */ s32          x;
    /* 0xC8 */ s32          y;
    /* 0xCC */ u8           unk_D0[8];
    /* 0xD4 */ s32          unk_D8;
    /* 0xD8 */ s32          flipped;
    /* 0xDC */ u16          variant;
    /* 0xDE */ u8           padding[2];
} BtlFeat11MeteoParams; // Size: 0xE0

struct BtlFeat11Meteo {
    /* 0x00 */ BtlFeat11MeteoState* states;
    /* 0x04 */ BtlFeat11MeteoParams params;
    /* 0xE4 */ u16                  unk_E4;
    /* 0xE6 */ s16                  unk_E6;
    /* 0xE8 */ u16                  unk_E8;
    /* 0xEA */ u8                   unk_EA[0x6];
    /* 0xF0 */ s32                  unk_F0;
    /* 0xF4 */ s32                  unk_F4;
    /* 0xF8 */ u8                   unk_F8[0x4];
    /* 0xFC */ s16                  unk_FC;
    /* 0xFE */ s16                  unk_FE;
    /* 0x100 */ s16                 unk_100;
    /* 0x102 */ u8                  unk_102[0x2];
}; // Size: 0x104

static void func_ov005_020ee084(BtlFeat11Meteo* feat);
static void func_ov005_020ee0a8(BtlFeat11Meteo* meteo, BtlFeat11MeteoState* states);
static s32  func_ov005_020ee0b0(BtlFeat11Meteo* meteo);
static s32  func_ov005_020ee0b8(BtlFeat11Meteo* meteo);
static s32  func_ov005_020ee0e0(BtlFeat11Meteo* meteo);
static s32  func_ov005_020ee10c(BtlFeat11Meteo* meteo);
static s32  func_ov005_020ee144(BtlFeat11Meteo* meteo);
static s32  BtlFeat11_Meteo_Init(TaskPool* pool, Task* task, void* args);
static s32  BtlFeat11_Meteo_Update(TaskPool* pool, Task* task, void* args);
static s32  BtlFeat11_Meteo_Render(TaskPool* pool, Task* task, void* args);
static s32  BtlFeat11_Meteo_Destroy(TaskPool* pool, Task* task, void* args);
static s32  BtlFeat11_Meteo_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static char data_ov005_020f0a50[20] = "Tsk_BtlFeat11_Meteo";

static BtlFeat11MeteoState data_ov005_020f0a3c[5] = {
    func_ov005_020ee0b8, func_ov005_020ee0e0, func_ov005_020ee10c, func_ov005_020ee144, func_ov005_020ee0b0,
};

static const TaskHandle Tsk_BtlFeat11_Meteo = {data_ov005_020f0a50, BtlFeat11_Meteo_RunTask, sizeof(BtlFeat11Meteo)};

static void func_ov005_020ee084(BtlFeat11Meteo* feat) {
    feat->unk_E6  = (feat->unk_E6 + 1);
    feat->unk_FC  = 0;
    feat->unk_FE  = 0;
    feat->unk_100 = 0;
}

static void func_ov005_020ee0a8(BtlFeat11Meteo* feat, BtlFeat11MeteoState* states) {
    feat->states = states;
}

static s32 func_ov005_020ee0b0(BtlFeat11Meteo* feat) {
    return 1;
}

static s32 func_ov005_020ee0b8(BtlFeat11Meteo* feat) {
    *&feat->unk_E4 = 0;
    feat->unk_F0   = 0;
    feat->unk_F4   = 1434;
    func_ov005_020ee084(feat);
    return 2;
}

static s32 func_ov005_020ee0e0(BtlFeat11Meteo* feat) {
    if (feat->unk_E4 == 0) {
        func_ov005_020ee084(feat);
    }
    feat->unk_E4 = (feat->unk_E4 - 1);
    return 0;
}

static s32 func_ov005_020ee10c(BtlFeat11Meteo* feat) {
    *&feat->unk_E4 = 0x23;
    feat->unk_F0   = 6758;
    feat->unk_F4   = 13517;
    *&feat->unk_E8 = 0;
    func_ov005_020ee084(feat);
    return 2;
}

static s32 func_ov005_020ee144(BtlFeat11Meteo* feat) {
    s32 nextY;

    if (feat->params.engine == DISPLAY_MAIN) {
        feat->params.x -= feat->unk_F0;
    } else {
        feat->params.x += feat->unk_F0;
    }
    nextY          = feat->params.y + feat->unk_F4;
    feat->params.y = nextY;
    if ((nextY > 0x140000) || BtlFeat11_Ended[0]) {
        BtlSprite_Release(&feat->params.sprites[0]);
        func_ov005_020ee084(feat);
    }
    feat->unk_E8 = (feat->unk_E8 + 1);
    feat->unk_E4 = (feat->unk_E4 - 1);
    return 0;
}

static s32 BtlFeat11_Meteo_Init(TaskPool* pool, Task* task, void* args) {
    const BtlFeat11MeteoParams* params = args;
    BtlFeat11Meteo*             feat   = task->data;

    MI_CpuSet(feat, 0, sizeof(BtlFeat11Meteo));
    feat->params.engine  = params->engine;
    feat->params.variant = params->variant;
    feat->params.flipped = params->flipped;
    feat->params.x       = params->x;
    feat->params.y       = -0x14000;
    if (((const BtlFeat11MeteoParams*)args)->engine == DISPLAY_MAIN) {
        BtlSprite_LoadDirect(params->engine, &feat->params.sprites[0], &Iden_BtlSpecialYoshua1, 5, 7, 6, 8, 0);
    } else {
        BtlSprite_LoadDirect(params->engine, &feat->params.sprites[0], &Iden_BtlSpecialYoshua1, 1, 3, 2, 4, 0);
    }
    BtlSprite_SetAnim(&feat->params.sprites[0], 0, 0);
    BtlSprite_SetPriority(&feat->params.sprites[0], 3);
    BtlSprite_SetFlip(&feat->params.sprites[0], feat->params.flipped);
    func_ov005_020ee0a8(feat, data_ov005_020f0a3c);
    return 1;
}

static s32 BtlFeat11_Meteo_Update(TaskPool* pool, Task* task, void* args) {
    s32             temp_r0;
    BtlFeat11Meteo* feat = task->data;

    if (feat->states[feat->unk_E6] == 0) {
        return 0;
    }
    do {
        temp_r0 = feat->states[feat->unk_E6](feat);
    } while (temp_r0 == 2);
    if (temp_r0 == 1) {
        return 0;
    }
    BtlSprite_Update(&feat->params.sprites[0]);
    if (feat->params.unk_D8) {
        if (SpriteMgr_IsAnimationFinished(&feat->params.sprites[1].sprite)) {
            feat->params.unk_D8 = 0;
        } else {
            BtlSprite_Update(&feat->params.sprites[1]);
            BtlSprite_Update(&feat->params.sprites[1]);
            BtlSprite_Update(&feat->params.sprites[1]);
        }
    }
    if (BtlActSp00_Released != 1) {
        return 1;
    }
    return 0;
}

static s32 BtlFeat11_Meteo_Render(TaskPool* pool, Task* task, void* args) {
    BtlFeat11Meteo* feat = task->data;

    BtlSprite_SetPosition(&feat->params.sprites[0], (feat->params.x * 0x10) >> 0x10, (feat->params.y * 0x10) >> 0x10);
    BtlSprite_SetSortKey(&feat->params.sprites[0], 0x7FFFFFFF - feat->params.y);
    BtlSprite_SetPriority(&feat->params.sprites[1], 1);
    BtlSprite_Render(&feat->params.sprites[0]);
    return 1;
}

static s32 BtlFeat11_Meteo_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlFeat11Meteo* feat = task->data;

    BtlSprite_Release(&feat->params.sprites[0]);
    return 0;
}

static s32 BtlFeat11_Meteo_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlFeat11_Meteo_Init,
        .update     = BtlFeat11_Meteo_Update,
        .render     = BtlFeat11_Meteo_Render,
        .cleanup    = BtlFeat11_Meteo_Destroy,
    };
    return stages.iter[stage](pool, task, args);
}

void BtlFeat11_Meteo_CreateTask(s32 arg0, s32 arg1) {
    BtlFeat11MeteoParams params;

    params.x       = arg1;
    params.engine  = arg0;
    params.flipped = 0;
    // Retail leaves variant uninitialized; the task stores it but never uses it.
    EasyTask_CreateTask(&gBattle->specialPool, &Tsk_BtlFeat11_Meteo, NULL, 0, NULL, &params);
}
