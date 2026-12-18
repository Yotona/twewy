#include "Battle/BattleRegion.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Partner/Joshua.h"
#include "Battle/Tasks/BtlCutIn.h"
#include "Battle/Tasks/BtlFeat.h"
#include "Display.h"
#include "Engine/EasyTask.h"
#include "Engine/File/DatMgr.h"
#include "Engine/File/PacMgr.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include <nitro/gx/gx_bg.h>
#include <nitro/mi/cpumem.h>

typedef struct BtlFeat10 BtlFeat10;

typedef struct {
    u16 command;
    u16 x;
    u16 delay;
    u16 variant;
} BtlFeat10ScriptEntry;

typedef struct {
    BtlFeat10ScriptEntry entries[19];
} BtlFeat10Script;

/// One step of the state list; 2 runs the next step at once.
typedef s32 (*BtlFeat10State)(BtlFeat10*);

struct BtlFeat10 {
    /* 0x00 */ BtlFeat10State*  states;
    /* 0x04 */ u8               unk_04[0x4];
    /* 0x08 */ void*            unk_08;
    /* 0x0C */ Data*            unk_0C;
    /* 0x10 */ Data*            unk_10;
    /* 0x14 */ s32              unk_14;
    /* 0x18 */ s32              unk_18;
    /* 0x1C */ s32              unk_1C;
    /* 0x20 */ s32              unk_20;
    /* 0x24 */ PaletteResource* unk_24;
    /* 0x28 */ PaletteResource* unk_28;
    /* 0x2C */ s32              unk_2C;
    /* 0x30 */ void*            unk_30;
    /* 0x34 */ void*            unk_34;
    /* 0x38 */ u8               unk_38[0x82];
    /* 0xBA */ s16              unk_BA;
    /* 0xBC */ s16              unk_BC;
    /* 0xBE */ u16              unk_BE;
    /* 0xC0 */ u16              unk_C0;
    /* 0xC2 */ u8               unk_C2[0xE];
    /* 0xD0 */ s16              unk_D0;
    /* 0xD2 */ s16              unk_D2;
    /* 0xD4 */ s16              unk_D4;
    /* 0xD6 */ u8               unk_D6[0x2];
}; // Size: 0xD8

static void func_ov005_020eb9e4(BtlFeat10* feat);
static void func_ov005_020eba08(BtlFeat10* feat, BtlFeat10State* states, void*);
static s32  func_ov005_020eba14(BtlFeat10* feat);
static s32  func_ov005_020eba58(BtlFeat10* feat);
static s32  func_ov005_020ebbbc(BtlFeat10* feat);
static s32  func_ov005_020ebbe8(BtlFeat10* feat);
static s32  func_ov005_020ebc00(BtlFeat10* feat);
static s32  func_ov005_020ebc18(BtlFeat10* feat);
static s32  func_ov005_020ebc30(BtlFeat10* feat);
static s32  func_ov005_020ebc54(BtlFeat10* feat);
static void func_ov005_020ebc7c(BtlFeat10* feat);
static s32  BtlFeat10_Init(TaskPool* pool, Task* task, void* args);
static s32  BtlFeat10_Update(TaskPool* pool, Task* task, void* args);
static s32  BtlFeat10_Render(TaskPool* pool, Task* task, void* args);
static void func_ov005_020ec130(BtlFeat10* feat);
static s32  BtlFeat10_Destroy(TaskPool* pool, Task* task, void* args);
static s32  BtlFeat10_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

u32 BtlFeat10_Ended[1];

static BtlFeat10State data_ov005_020f08c0[10] = {
    func_ov005_020eba14, func_ov005_020eba58, func_ov005_020ebbe8, func_ov005_020ebc30, func_ov005_020ebc00,
    func_ov005_020ebc30, func_ov005_020ebc54, func_ov005_020ebc18, func_ov005_020ebc30, func_ov005_020ebbbc,
};

const TaskHandle Tsk_BtlFeat10 = {"Tsk_BtlFeat10", BtlFeat10_RunTask, sizeof(BtlFeat10)};

static const BtlFeat10Script data_ov005_020f058c = {
    {
     {0, 30, 13, 2},  {0, 226, 10, 0}, {1, 90, 13, 2},  {1, 166, 10, 1},   {2, 80, 13, 0},
     {2, 176, 10, 2}, {3, 10, 13, 2},  {3, 246, 10, 1}, {5, 80, 13, 2},    {5, 176, 10, 0},
     {6, 60, 13, 2},  {6, 196, 10, 2}, {7, 10, 13, 0},  {7, 246, 60, 1},   {8, 60, 3, 0},
     {9, 190, 10, 0}, {9, 60, 3, 1},   {8, 190, 3, 1},  {0xFFFF, 0, 0, 0},
     }
};

// The initializer checks for a missing pack before reading the sub-screen palette.
static inline void* BtlPlayer02_GetSubPaletteData(Data* pack) {
    PackEntry* entries = (pack->buffer + sizeof(PackHeader));
    return (u8*)entries + entries[1].offset;
}

static void func_ov005_020eb9e4(BtlFeat10* feat) {
    feat->unk_BC = (feat->unk_BC + 1);
    feat->unk_BA = 0;
    feat->unk_D0 = 0;
    feat->unk_D2 = 0;
    feat->unk_D4 = 0;
}

static void func_ov005_020eba08(BtlFeat10* feat, BtlFeat10State* states, void* arg2) {
    feat->states = states;
    feat->unk_08 = arg2;
}

static s32 func_ov005_020eba14(BtlFeat10* feat) {
    feat->unk_BE = 0;
    feat->unk_C0 = 0;
    BtlFeat_SplashEnm_Spawn(4, 45, 372);
    PaletteMgr_UnknownLoop(g_PaletteManagers[1]);
    func_ov005_020eb9e4(feat);
    return 0;
}

static s32 func_ov005_020eba58(BtlFeat10* feat) {
    BtlFeat10Script script = data_ov005_020f058c;
    u16             command;
    u16             x;
    if (feat->unk_C0) {
        --feat->unk_C0;
        return 0;
    }
    command = script.entries[feat->unk_BE].command;
    x       = script.entries[feat->unk_BE].x;
    if ((command & 0xFFF0) != 0xFFF0) {
        BtlFeat10_Obj_CreateTask(command, x << 12, script.entries[feat->unk_BE].variant);
    }
    feat->unk_C0 = script.entries[feat->unk_BE].delay;
    ++feat->unk_BE;
    command = script.entries[feat->unk_BE].command;
    switch (command) {
        case 61166:
            EasyFade_FadeBothDisplays(FADER_LINEAR, 16, 0x800);
            ++feat->unk_BE;
            break;
        case 65533:
            BtlFeat10_Ended[0] = 1;
            break;
        case 65534:
            BtlFeat10_Ended[0] = 0;
            break;
    }
    if (script.entries[feat->unk_BE].command == 0xFFFF) {
        func_ov005_020eb9e4(feat);
    }
    return 0;
}

static s32 func_ov005_020ebbbc(BtlFeat10* feat) {
    BtlFeat10_Ended[0] = 1;
    PaletteMgr_UnknownLoop(g_PaletteManagers[1]);
    return 1;
}

static s32 func_ov005_020ebbe8(BtlFeat10* feat) {
    feat->unk_BE = 10;
    func_ov005_020eb9e4(feat);
    return 2;
}

static s32 func_ov005_020ebc00(BtlFeat10* feat) {
    feat->unk_BE = 30;
    func_ov005_020eb9e4(feat);
    return 2;
}

static s32 func_ov005_020ebc18(BtlFeat10* feat) {
    feat->unk_BE = 60;
    func_ov005_020eb9e4(feat);
    return 2;
}

static s32 func_ov005_020ebc30(BtlFeat10* feat) {
    u16 temp_r1;

    temp_r1 = *&feat->unk_BE;
    if (temp_r1) {
        *&feat->unk_BE = (temp_r1 - 1);
    } else {
        func_ov005_020eb9e4(feat);
    }
    return 0;
}

static s32 func_ov005_020ebc54(BtlFeat10* feat) {
    EasyFade_FadeBothDisplays(FADER_LINEAR, 16, 0x1000);
    func_ov005_020eb9e4(feat);
    return 0;
}

static void func_ov005_020ebc7c(BtlFeat10* feat) {
    Data* temp_r0;
    Data* subPalettePack;
    Data* temp_r2;
    Data* temp_r2_4;
    void* var_r1;
    void* var_r1_2;
    void* var_r4;
    void* subPaletteData;
    void* var_r5;
    void* var_r5_2;

    g_DisplaySettings.engineState[0].bgSettings[1].priority = 2;
    g_DisplaySettings.controls[0].layers &= ~LAYER_BG2;
    g_DisplaySettings.controls[0].layers &= ~LAYER_BG3;
    Display_SetBGOffset(DISPLAY_MAIN, DISPLAY_BG1, 0, 0);
    g_DisplaySettings.engineState[1].bgSettings[1].priority = 2;
    g_DisplaySettings.controls[1].layers &= ~LAYER_BG2;
    g_DisplaySettings.controls[1].layers &= ~LAYER_BG3;
    Display_SetBGOffset(DISPLAY_SUB, DISPLAY_BG1, 0, 0);
    feat->unk_10 = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial2, 1, 0);
    feat->unk_0C = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial2, 2, 0);
    temp_r2      = feat->unk_10;
    var_r1       = Data_GetPackEntryData(temp_r2, 3);
    var_r4       = Data_GetPackEntryData(temp_r2, 4);
    temp_r0      = feat->unk_0C;
    var_r5       = Data_GetPackEntryData(temp_r0, 2);
    feat->unk_14 = BgResMgr_AllocChar32(g_BgResourceManagers[0], var_r1,
                                        g_DisplaySettings.engineState[0].bgSettings[1].charBase, 0, 31584);
    feat->unk_1C =
        BgResMgr_AllocScreen(g_BgResourceManagers[0], var_r4, g_DisplaySettings.engineState[0].bgSettings[1].screenBase,
                             g_DisplaySettings.engineState[0].bgSettings[1].screenSizeText);
    feat->unk_24 = PaletteMgr_AllocPalette(g_PaletteManagers[0], var_r5, 0, 0, 1);
    PaletteMgr_Flush(g_PaletteManagers[0], feat->unk_24);
    temp_r2_4      = feat->unk_10;
    var_r1_2       = Data_GetPackEntryData(temp_r2_4, 1);
    var_r5_2       = Data_GetPackEntryData(temp_r2_4, 2);
    subPalettePack = feat->unk_0C;
    if (subPalettePack == NULL) {
        subPaletteData = NULL;
    } else {
        subPaletteData = BtlPlayer02_GetSubPaletteData(subPalettePack);
    }
    feat->unk_18 = BgResMgr_AllocChar32(g_BgResourceManagers[1], var_r1_2,
                                        g_DisplaySettings.engineState[1].bgSettings[1].charBase, 0, 31584);
    feat->unk_20 =
        BgResMgr_AllocScreen(g_BgResourceManagers[1], var_r5_2, g_DisplaySettings.engineState[1].bgSettings[1].screenBase,
                             g_DisplaySettings.engineState[1].bgSettings[1].screenSizeText);
    feat->unk_28 = PaletteMgr_AllocPalette(g_PaletteManagers[1], subPaletteData, 0, 0, 1);
    PaletteMgr_Flush(g_PaletteManagers[1], feat->unk_28);
    feat->unk_2C = 0;
}

static s32 BtlFeat10_Init(TaskPool* pool, Task* task, void* args) {
    BtlFeat10* feat = task->data;

    MI_CpuSet(feat, 0, sizeof(BtlFeat10));
    BtlFeat10_Ended[0] = 0;
    BtlFeat10_Aura_CreateTask(&gBattle->specialPool, 0, 0);
    BtlFeat10_Aura_CreateTask(&gBattle->specialPool, 1, 0);
    func_0203aafc(3, G2_GetBG1CharPtr(), 0, 0x10000);
    func_0203aafc(3, G2S_GetBG1CharPtr(), 0, 0x10000);
    feat->unk_30 = BtlList_GetHead(&gBattle->enemiesMain);
    feat->unk_34 = BtlList_GetHead(&gBattle->enemiesSub);
    func_ov005_020ebc7c(feat);
    EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x800);
    func_ov005_020eba08(feat, data_ov005_020f08c0, "prcset_Main");
    return 1;
}

static s32 BtlFeat10_Update(TaskPool* pool, Task* task, void* args) {
    s32        temp_r0;
    s32        temp_r2;
    BtlFeat10* feat = task->data;

    if (feat->states[feat->unk_BC] == 0) {
        return 0;
    }
    temp_r2      = feat->unk_2C + 0x6000;
    feat->unk_2C = temp_r2;
    Display_SetBGOffset(DISPLAY_MAIN, DISPLAY_BG1, 0, temp_r2);
    Display_SetBGOffset(DISPLAY_SUB, DISPLAY_BG1, 0, feat->unk_2C);
    do {
        temp_r0 = feat->states[feat->unk_BC](feat);
    } while (temp_r0 == 2);
    if (temp_r0 != 1) {
        return 1;
    }
    return 0;
}

static s32 BtlFeat10_Render(TaskPool* pool, Task* task, void* args) {
    return 1;
}

static void func_ov005_020ec130(BtlFeat10* feat) {
    BgResMgr_ReleaseScreen(g_BgResourceManagers[0], (*(BgResource**)&feat->unk_1C));
    PaletteMgr_ReleaseResource(g_PaletteManagers[0], feat->unk_24);
    BgResMgr_ReleaseChar(g_BgResourceManagers[0], (*(BgResource**)&feat->unk_14));
    BgResMgr_ReleaseScreen(g_BgResourceManagers[1], (*(BgResource**)&feat->unk_20));
    PaletteMgr_ReleaseResource(g_PaletteManagers[1], feat->unk_28);
    BgResMgr_ReleaseChar(g_BgResourceManagers[1], (*(BgResource**)&feat->unk_18));
    DatMgr_ReleaseData(feat->unk_0C);
    DatMgr_ReleaseData(feat->unk_10);
}

static s32 BtlFeat10_Destroy(TaskPool* pool, Task* task, void* args) {
    func_ov005_020ec130(task->data);
    return 0;
}

static s32 BtlFeat10_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlFeat10_Init,
        .update     = BtlFeat10_Update,
        .render     = BtlFeat10_Render,
        .cleanup    = BtlFeat10_Destroy,
    };
    return stages.iter[stage](pool, task, args);
}
