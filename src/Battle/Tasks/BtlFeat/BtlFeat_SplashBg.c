#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Tasks/BtlCutIn.h"
#include "Battle/Tasks/BtlFeat.h"
#include "Display.h"
#include "Engine/Core/Memory.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include "Engine/File/DatMgr.h"
#include "Engine/Math/Random.h"
#include "Engine/Resources/BgResMgr.h"
#include "FixedPoint.h"
#include <nitro/fx.h>
#include <nitro/mi/cpumem.h>
#include <nitro/os/cache.h>

struct BtlFeatSplashBg;

/// One step of a script: returns 2 to run the next step at once, 1 when the task is done and 0 to wait a frame.
typedef s32 (*BtlFeatSplashBgStep)(struct BtlFeatSplashBg*);

/// The task parameter.
typedef struct BtlFeatSplashBgArgs {
    /* 0x0 */ s32 screen; // 1 for the sub screen
    /* 0x4 */ u16 group;  // picks the pack and the row of the tables
    /* 0x6 */ u16 variant;
    /* 0x8 */ u16 duration;
    /* 0xA */ u16 reserved0A;
} BtlFeatSplashBgArgs; // Size: 0xC

typedef struct BtlFeatSplashBg {
    /* 0x00 */ BtlFeatSplashBgStep* steps;
    /* 0x04 */ BtlFeatSplashBgArgs  args;
    /* 0x10 */ Data*                pack;
    /* 0x14 */ BgResource*          characters;
    /* 0x18 */ BgResource*          screen;
    /* 0x1C */ u8                   flips;  // bit 1 mirrors horizontally, bit 0 vertically
    /* 0x1D */ u8                   reserved1D;
    /* 0x1E */ u16                  buffer; // the screen buffer that is rebuilt next
    /* 0x20 */ void*                buffers[2];
    /* 0x28 */ s32                  scroll;
    /* 0x2C */ u16                  tile;
    /* 0x2E */ u16                  reserved2E;
    /* 0x30 */ s32                  speed;
    /* 0x34 */ s32                  reserved34;
    /* 0x38 */ const char*          name;
    /* 0x3C */ s16                  step;
    /* 0x3E */ u16                  timer;
    /* 0x40 */ u8                   reserved40[0x5C - 0x40];
} BtlFeatSplashBg; // Size: 0x5C

static s32 BtlFeat_SplashBg_StepStart(BtlFeatSplashBg* self);
static s32 BtlFeat_SplashBg_StepScroll(BtlFeatSplashBg* self);
static s32 BtlFeat_SplashBg_StepFinish(BtlFeatSplashBg* self);

/// The script of the task: set up and scroll.
static BtlFeatSplashBgStep BtlFeat_SplashBg_Steps[3] = {BtlFeat_SplashBg_StepStart, BtlFeat_SplashBg_StepScroll,
                                                        BtlFeat_SplashBg_StepFinish};

/// The characters to load per group row; 0xFFFF for none.
static u16 BtlFeat_SplashBg_SubChars[9]  = {0xFFFF, 1, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF};
static u16 BtlFeat_SplashBg_MainChars[9] = {0xFFFF, 2, 0xFFFF, 0xFFFF, 0xFFFF, 1, 0xFFFF, 0xFFFF, 0xFFFF};

static s32 BtlFeat_SplashBg_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlFeat_SplashBg = {"Tsk_BtlFeat_SplashBg", BtlFeat_SplashBg_RunTask, sizeof(BtlFeatSplashBg)};

static void BtlFeat_SplashBg_NextStep(BtlFeatSplashBg* self) {
    self->step++;
}

static void BtlFeat_SplashBg_SetSteps(BtlFeatSplashBg* self, BtlFeatSplashBgStep* steps, const char* name) {
    self->steps = steps;
    self->name  = name;
}

/// Copies the 0x20 by 0x1A tile map `src` to `dst`, optionally mirrored.
// Nonmatching: regswap, instruction reordering
static void BtlFeat_SplashBg_CopyMap(u16* src, u16* dst, s32 flipX, s32 flipY) {
    u16 y;
    u16 x;

    for (y = 0; y < 26; y++) {
        for (x = 0; x < 32; x++) {
            u16 tile = src[y * 32 + x];
            s32 row  = flipY ? 25 - y : y;
            s32 col  = flipX ? 31 - x : x;
            u16 dstIndex;

            if (flipX) {
                tile ^= 0x400;
            }
            dstIndex = col + row * 32;
            if (flipY) {
                tile ^= 0x800;
            }
            dst[dstIndex] = tile;
        }
    }
}

/// Rebuilds screen buffer `buffer` from the tile map `index` of the pack and shows it.
static void BtlFeat_SplashBg_ShowMap(BtlFeatSplashBg* self, s32 index, s32 flipX, s32 flipY, u16 buffer) {
    s32 screen          = self->args.screen;
    u16 half            = screen != 1;
    u16 row             = self->args.group * 3 + self->args.variant;
    s32 table[2][9][11] = {
        {
         {3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13},
         {3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13},
         {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11},
         {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11},
         {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11},
         {2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12},
         {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11},
         {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11},
         {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11},
         },
        {
         {14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24},
         {14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24},
         {12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22},
         {12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22},
         {12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22},
         {13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23},
         {12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22},
         {12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22},
         {12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22},
         },
    };
    u16* map;
    u16* dst;

    if (self->screen) {
        if (screen == 1) {
            BgResMgr_ReleaseScreen(g_BgResourceManagers[1], self->screen);
        } else {
            BgResMgr_ReleaseScreen(g_BgResourceManagers[0], self->screen);
        }
    }
    map    = Data_GetPackEntryData(self->pack, table[half][row][index]);
    dst    = self->buffers[buffer];
    dst[0] = map[0];
    dst[1] = map[1];
    BtlFeat_SplashBg_CopyMap(map + 2, dst + 2, flipX, flipY);
    DC_PurgeAll();
    if (self->args.screen == 1) {
        self->screen = BgResMgr_AllocScreen(g_BgResourceManagers[1], self->buffers[buffer],
                                            g_DisplaySettings.engineState[1].bgSettings[1].screenBase,
                                            g_DisplaySettings.engineState[1].bgSettings[1].screenSizeText);
    } else {
        self->screen = BgResMgr_AllocScreen(g_BgResourceManagers[0], self->buffers[buffer],
                                            g_DisplaySettings.engineState[0].bgSettings[1].screenBase,
                                            g_DisplaySettings.engineState[0].bgSettings[1].screenSizeText);
    }
}

/// Loads the characters of the group, when it has any.
static void BtlFeat_SplashBg_LoadChars(BtlFeatSplashBg* self) {
    s32   screen = self->args.screen;
    u16   row    = self->args.group * 3 + self->args.variant;
    u16   entry  = (screen == 1) ? BtlFeat_SplashBg_SubChars[row] : BtlFeat_SplashBg_MainChars[row];
    void* data;

    if (entry != 0xFFFF) {
        data = Data_GetPackEntryData(self->pack, entry);
        if (screen == 1) {
            self->characters = BgResMgr_AllocChar32(g_BgResourceManagers[1], data,
                                                    g_DisplaySettings.engineState[1].bgSettings[1].charBase, 0, 0x4000);
        } else {
            self->characters = BgResMgr_AllocChar32(g_BgResourceManagers[0], data,
                                                    g_DisplaySettings.engineState[0].bgSettings[1].charBase, 0, 0x4000);
        }
    }
}

static s32 BtlFeat_SplashBg_StepFinish(BtlFeatSplashBg* self) {
    return 1;
}

static s32 BtlFeat_SplashBg_StepStart(BtlFeatSplashBg* self) {
    BtlFeat_SplashBg_ShowMap(self, 0, 0, 0, self->buffer);
    self->scroll = 0;
    self->tile   = 0;
    self->timer  = 0;
    BtlFeat_SplashBg_NextStep(self);
    return 0;
}

// Nonmatching: regswap
static s32 BtlFeat_SplashBg_StepScroll(BtlFeatSplashBg* self) {
    u32 tile;

    self->scroll += self->speed;
    if (self->scroll >= I2F(11)) {
        self->scroll -= I2F(11);
        self->flips = RNG_Next(100) & 3;
    }
    tile = (u32)(self->scroll << 4) >> 16;
    if (self->tile != tile) {
        self->tile = tile;
        BtlFeat_SplashBg_ShowMap(self, tile, self->flips & 2, self->flips & 1, self->buffer);
        self->buffer++;
        self->buffer &= 1;
        self->speed = I2F(RNG_Next(3) + 2);
        self->speed = FX_Divide(self->speed, I2F(10));
    }
    if (self->timer != self->args.duration) {
        self->timer++;
    }
    return 0;
}

static void BtlFeat_SplashBg_Load(BtlFeatSplashBg* self) {
    u16 packs[9] = {0xFFFF, 1, 2, 0xFFFF, 1, 2, 0xFFFF, 15, 16};
    u16 i;

    for (i = 0; i < 2; i++) {
        void* buffer = Mem_AllocHeapTail(&gMainHeap, 1668);

        Mem_SetSequence(&gMainHeap, buffer, "SplashBg");
        self->buffers[i] = buffer;
    }
    self->speed = 0x4CD;
    {
        const BinIdentifier* ids[3] = {&Iden_BtlSpecial2_Shiki, &Iden_BtlSpecial2_Yoshua, &Iden_BtlSpecial2_Bito};
        u16                  row    = self->args.group * 3 + self->args.variant;

        self->pack = DatMgr_LoadPackEntry(1, NULL, 0, ids[self->args.group], packs[row], 0);
    }
    BtlFeat_SplashBg_LoadChars(self);
    BtlFeat_SplashBg_ShowMap(self, 0, 0, 0, self->buffer);
}

static void BtlFeat_SplashBg_Unload(BtlFeatSplashBg* self) {
    u16 i;

    if (self->screen) {
        if (self->args.screen == 1) {
            BgResMgr_ReleaseScreen(g_BgResourceManagers[1], self->screen);
        } else {
            BgResMgr_ReleaseScreen(g_BgResourceManagers[0], self->screen);
        }
    }
    if (self->characters) {
        if (self->args.screen == 1) {
            BgResMgr_ReleaseChar(g_BgResourceManagers[1], self->characters);
        } else {
            BgResMgr_ReleaseChar(g_BgResourceManagers[0], self->characters);
        }
    }
    DatMgr_ReleaseData(self->pack);
    for (i = 0; i < 2; i++) {
        Mem_Free(&gMainHeap, self->buffers[i]);
    }
}

static s32 BtlFeat_SplashBg_Init(TaskPool* pool, Task* task, void* args) {
    BtlFeatSplashBg*     self  = task->data;
    BtlFeatSplashBgArgs* param = args;

    MI_CpuSet(self, 0, sizeof(*self));
    self->args = *param;
    BtlFeat_SplashBg_Load(self);
    BtlFeat_SplashBg_SetSteps(self, BtlFeat_SplashBg_Steps, "prcset_BtlFeat_SplashBg");
    return 1;
}

static s32 BtlFeat_SplashBg_Update(TaskPool* pool, Task* task, void* args) {
    BtlFeatSplashBg* self = task->data;
    s32              result;

    if (self->steps[self->step] == NULL) {
        return 0;
    }
    do {
        result = self->steps[self->step](self);
    } while (result == 2);
    if (result == 1) {
        return 0;
    }
    return BtlActSp00_Released != TRUE;
}

static s32 BtlFeat_SplashBg_Render(TaskPool* pool, Task* task, void* args) {
    return 1;
}

static s32 BtlFeat_SplashBg_Release(TaskPool* pool, Task* task, void* args) {
    BtlFeat_SplashBg_Unload(task->data);
    return 0;
}

static s32 BtlFeat_SplashBg_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlFeat_SplashBg_Init,
        .update     = BtlFeat_SplashBg_Update,
        .render     = BtlFeat_SplashBg_Render,
        .cleanup    = BtlFeat_SplashBg_Release,
    };

    return stages.iter[stage](pool, task, args);
}

void BtlFeat_SplashBg_Spawn(s32 screen, u16 group, u16 variant, u16 duration) {
    BtlFeatSplashBgArgs args;

    args.screen   = screen;
    args.group    = group;
    args.variant  = variant;
    args.duration = duration;
    EasyTask_CreateTask(&gBattle->specialPool, &Tsk_BtlFeat_SplashBg, NULL, 0, NULL, &args);
}
