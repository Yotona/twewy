#include "Battle/Enemy/Tasks/BossExp1.h"
#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmGroup.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Tasks/BtlSandstorm.h"
#include "Display.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include "Engine/File/DatMgr.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/ScreenMapper.h"
#include "Engine/Resources/TexVram.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "Field/FieldRegion.h"
#include "SpriteMgr.h"

#include <nitro/gx/gx_bg.h>
#include <nitro/mi/cpumem.h>

// The boss defeat sequence (`Tsk_BossExp1`) and the tables that describe every enemy sprite. The task replays the
// boss's cut-in sprites in four steps: sprites flash in front of the battle, a second backdrop scrolls past, a field of
// small sprites fills both screens and finally a wipe closes the scene. The first half of the unit is the actor
// helpers that the enemy tasks use to start and end their defeat animation.

struct BossExp1;

typedef void (*BossExp1State)(struct BossExp1*);

/// The sprite sheet of the sequence and the two sizes (in frames) its wipes use.
typedef struct BossExp1Sheet {
    /* 0x00 */ BinIdentifier iden;
    /* 0x08 */ s32           wipeLength;
    /* 0x0C */ s32           wipeHeight;
} BossExp1Sheet; // Size: 0x10

/// What one group of the backdrop loads: the layer it lands on and the pack entries of its characters and tilemap.
typedef struct BossExp1Group {
    /* 0x0 */ s32 layer;
    /* 0x4 */ s32 charEntry;
    /* 0x8 */ s32 screenEntry;
} BossExp1Group; // Size: 0xC

/// One flying sprite: how much char VRAM it reserves (32-byte units) and how fast its blink advances.
typedef struct BossExp1Fly {
    /* 0x0 */ s32 charTiles;
    /* 0x4 */ s32 speed;
} BossExp1Fly; // Size: 0x8

typedef struct BossExp1 {
    /* 0x000 */ Data*            data;
    /* 0x004 */ BossExp1Anims    anims;
    /* 0x0C8 */ BattleSprite     groupA[2][2]; // [engine][group]
    /* 0x248 */ s32              loadedA[2][2];
    /* 0x258 */ s32              visibleA[2][2];
    /* 0x268 */ BattleSprite     groupB[2][4];
    /* 0x568 */ s32              loadedB[2][4];
    /* 0x588 */ s32              cursor; // the flying sprite the scene is on
    /* 0x58C */ BattleSprite     groupC[2][6];
    /* 0xA0C */ s32              loadedC[2][6];
    /* 0xA3C */ s32              tintC[2][6];
    /* 0xA6C */ u16              frameC[2][6];
    /* 0xA84 */ PaletteResource* palettes[2];
    /* 0xA8C */ BgResource*      chars[4][2]; // [group][engine]
    /* 0xAAC */ ScreenMapEntry   maps[2][2];  // [layer - 1][engine]
    /* 0xB4C */ void*            bgData[2][2];
    /* 0xB5C */ BossExp1State    state;
    /* 0xB60 */ s16              timer;
    /* 0xB62 */ s16              reservedB62;
    /* 0xB64 */ s16              limit;
    /* 0xB66 */ s16              phase;
    /* 0xB68 */ s32              running;
    /* 0xB6C */ s32              tint;
    /* 0xB70 */ s32              closeB;
    /* 0xB74 */ s32              closeA;
    /* 0xB78 */ s32              stepB;
    /* 0xB7C */ s32              stepA;
    /* 0xB80 */ s32              scroll;
} BossExp1; // Size: 0xB84

/// The boss defeat burst: the animations `Tsk_BossExp1` is started with and the progress of starting it.
typedef struct BossExp1Launch {
    /* 0x00 */ s32           running; // `Tsk_BossExp1` is playing
    /* 0x04 */ BossExp1Anims anims;
    /* 0xC8 */ s32           task;    // -1 until the burst task is running
    /* 0xCC */ s16           timer;
    /* 0xCE */ s16           phase;   // 0 waiting to start the task, 1 waiting for it to finish
} BossExp1Launch;                     // Size: 0xD0

static BossExp1Launch gBossExp1Launch;

static s32 BossExp1_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BossExp1 = {"Tsk_BossExp1", BossExp1_RunTask, sizeof(BossExp1)};

static void func_ov003_020c80b8(BossExp1* self);
static void func_ov003_020c8328(BossExp1* self);
static void func_ov003_020c8520(BossExp1* self);
static void func_ov003_020c86b4(BossExp1* self);
static void func_ov003_020c8be8(BossExp1* self);
static void func_ov003_020c8ddc(BossExp1* self);

const BossExp1Sheet data_ov003_020e0a38 = {
    {3, "Apl_Mor/Grp_BossExp1.bin"},
    20, 16
};

/// The animation entries of the group B sprites.
static const BattleSpriteAnim data_ov003_020e0a64[4] = {
    { 1,  3,  2, 0},
    { 4,  6,  5, 0},
    {13, 15, 14, 0},
    {13, 15, 14, 0},
};

/// What each backdrop group loads.
static const BossExp1Group data_ov003_020e0a84[4] = {
    {1, 20, 21},
    {2, 22, 23},
    {1, 16, 17},
    {2, 18, 19},
};

/// The animation entries of the flying sprites of each engine.
static const BattleSpriteAnim data_ov003_020e0ab4[2][6] = {
    {{10, 12, 11, 0}, {10, 12, 11, 2}, {10, 12, 11, 2}, {10, 12, 11, 3}, {10, 12, 11, 4}, {10, 12, 11, 5}},
    {   {7, 9, 8, 1},    {7, 9, 8, 1},    {7, 9, 8, 2},    {7, 9, 8, 3},    {7, 9, 8, 4},    {7, 9, 8, 5}},
};

static const BossExp1Fly data_ov003_020e0b14[2][6] = {
    {  {86, 0},  {52, 32}, {52, -128}, {84, 0}, {76, 0}, {64, 0}},
    {{52, -32}, {52, 128},    {76, 0}, {84, 0}, {86, 0}, {72, 0}},
};

/// Sets BG1 and BG2 of both engines up as the text layers the sequence draws on.
// Nonmatching: the compiled body is shorter than the original.
static void func_ov003_020c73a0(void) {
    s32 e;

    for (e = 0; e <= 1; e++) {
        DisplayBGSettings* bg = &g_DisplaySettings.engineState[e].bgSettings[1];

        bg->bgMode         = DISPLAY_BGMODE_TEXT;
        bg->screenSizeText = 0;
        bg->colorMode      = 0;
        bg->screenBase     = 0;
        bg->charBase       = 1;
        bg->extPlttSlot    = 0;
        if (e == 0) {
            G2_SetBG1Control(0, 0, 0, 1, 0);
        } else if (e == 1) {
            G2S_SetBG1Control(0, 0, 0, 1, 0);
        }
        bg                 = &g_DisplaySettings.engineState[e].bgSettings[2];
        bg->bgMode         = DISPLAY_BGMODE_TEXT;
        bg->screenSizeText = 0;
        bg->colorMode      = 0;
        bg->screenBase     = 2;
        bg->charBase       = 3;
        bg->extPlttSlot    = 1;
        if (e == 0) {
            G2_SetBG2Control(0, 0, 2, 3, 0);
        } else if (e == 1) {
            G2S_SetBG2Control(0, 0, 2, 3, 0);
        }
        g_DisplaySettings.engineState[e].bgSettings[1].priority = 1;
        g_DisplaySettings.engineState[e].bgSettings[2].priority = 2;
        g_DisplaySettings.controls[e].layers                    = 16;
        Display_SetBGOffset(e, 1, 0, 0);
        Display_SetBGOffset(e, 2, 0, 0);
        g_DisplaySettings.controls[e].windows                 = 7;
        g_DisplaySettings.engineState[e].window0              = 4;
        g_DisplaySettings.engineState[e].window0Effects       = 0;
        g_DisplaySettings.engineState[e].window1              = 24;
        g_DisplaySettings.engineState[e].window1Effects       = 0;
        g_DisplaySettings.engineState[e].windowObj            = 24;
        g_DisplaySettings.engineState[e].windowObjEffects     = 0;
        g_DisplaySettings.engineState[e].windowOutside        = 30;
        g_DisplaySettings.engineState[e].windowOutsideEffects = 0;
    }
}

/// Restores the windows of the battle screens.
// Nonmatching: the compiled body is longer than the original.
static void func_ov003_020c759c(void) {
    g_DisplaySettings.controls[0].layers |= 1;
    g_DisplaySettings.controls[0].windows                 = 4;
    g_DisplaySettings.engineState[0].windowObj            = 8;
    g_DisplaySettings.engineState[0].windowObjEffects     = 0;
    g_DisplaySettings.engineState[0].windowOutside        = 23;
    g_DisplaySettings.engineState[0].windowOutsideEffects = 0;
    g_DisplaySettings.controls[1].windows                 = 4;
    g_DisplaySettings.engineState[1].windowObj            = 8;
    g_DisplaySettings.engineState[1].windowObjEffects     = 0;
    g_DisplaySettings.engineState[1].windowOutside        = 23;
    g_DisplaySettings.engineState[1].windowOutsideEffects = 0;
}

/// Loads the characters and the tilemap of backdrop group `group` onto both engines.
// Nonmatching: the compiled body is shorter than the original.
static void func_ov003_020c75ec(BossExp1* self, s32 group) {
    s32 kind = data_ov003_020e0a84[group].layer;
    u8* chars;
    u8* screen;
    s32 size;
    s32 map;

    if (kind == 1) {
        g_DisplaySettings.controls[0].layers |= 2;
        g_DisplaySettings.controls[1].layers |= 2;
    } else if (kind == 2) {
        g_DisplaySettings.controls[0].layers |= 4;
        g_DisplaySettings.controls[1].layers |= 4;
    }
    chars                 = Data_GetPackEntryData(self->data, data_ov003_020e0a84[group].charEntry);
    size                  = ((*(u32*)chars & ~0xFF) >> 8) - (((*chars & 0xF0) == 0) ? 4 : 0);
    self->chars[group][0] = BgResMgr_AllocChar32(g_BgResourceManagers[0], chars,
                                                 g_DisplaySettings.engineState[0].bgSettings[kind].charBase, 0, size);
    chars                 = Data_GetPackEntryData(self->data, data_ov003_020e0a84[group].charEntry);
    size                  = ((*(u32*)chars & ~0xFF) >> 8) - (((*chars & 0xF0) == 0) ? 4 : 0);
    self->chars[group][1] = BgResMgr_AllocChar32(g_BgResourceManagers[1], chars,
                                                 g_DisplaySettings.engineState[1].bgSettings[kind].charBase, 0, size);
    map                   = kind - 1;
    screen                = Data_GetPackEntryData(self->data, data_ov003_020e0a84[group].screenEntry);
    self->bgData[map][0]  = screen + 4;
    screen                = Data_GetPackEntryData(self->data, data_ov003_020e0a84[group].screenEntry);
    self->bgData[map][1]  = screen + 4;
    func_0200d1d8(&self->maps[map][0], 0, kind, NULL, &self->bgData[map][0], 1, 1);
    func_0200d1d8(&self->maps[map][1], 1, kind, NULL, &self->bgData[map][1], 1, 1);
    func_0200d858(&self->maps[map][0], 1, 1, NULL);
    func_0200d858(&self->maps[map][1], 1, 1, NULL);
}

/// Releases what `func_ov003_020c75ec` loaded.
// Nonmatching: the compiled body is shorter than the original.
static void func_ov003_020c7874(BossExp1* self, s32 group) {
    s32 kind = data_ov003_020e0a84[group].layer;

    if (kind == 1) {
        g_DisplaySettings.controls[0].layers &= ~2;
        g_DisplaySettings.controls[1].layers &= ~2;
    } else if (kind == 2) {
        g_DisplaySettings.controls[0].layers &= ~4;
        g_DisplaySettings.controls[1].layers &= ~4;
    }
    BgResMgr_ReleaseChar(g_BgResourceManagers[0], self->chars[group][0]);
    BgResMgr_ReleaseChar(g_BgResourceManagers[1], self->chars[group][1]);
    kind = data_ov003_020e0a84[group].layer;
    ScreenMapper_UnbindLayer(0, kind);
    ScreenMapper_UnbindLayer(1, kind);
}

/// Loads the group A sprites of `group` onto both engines.
// Nonmatching: the compiled body is shorter than the original.
static void func_ov003_020c7940(BossExp1* self, s32 group) {
    s32 e;

    for (e = 0; e <= 1; e++) {
        BattleSpriteAnimation* anim = &self->anims.slots[e * 2 + group];

        anim->anim.bits_0_1      = e;
        self->loadedA[e][group]  = BtlSprite_Load(&self->groupA[e][group], anim);
        self->visibleA[e][group] = 1;
        if (self->loadedA[e][group]) {
            self->groupA[e][group].flags |= BTL_SPRITE_FLAG_OBJ_WINDOW;
            BtlSprite_Update(&self->groupA[e][group]);
        }
    }
}

// Nonmatching: the compiled body is shorter than the original.
static void func_ov003_020c79f4(BossExp1* self, s32 group) {
    s32 e;

    for (e = 0; e <= 1; e++) {
        if (self->loadedA[e][group]) {
            BtlSprite_Release(&self->groupA[e][group]);
            self->loadedA[e][group]  = 0;
            self->visibleA[e][group] = 0;
        }
    }
}

// Nonmatching: the compiled body is shorter than the original.
static void func_ov003_020c7a54(BossExp1* self) {
    s32 e;
    s32 i;

    for (e = 0; e <= 1; e++) {
        for (i = 0; i < 2; i++) {
            if (self->loadedA[e][i] && self->visibleA[e][i]) {
                BtlSprite_Render(&self->groupA[e][i]);
            }
        }
    }
}

/// Loads the group B sprite `group` onto both engines.
// Nonmatching: the compiled body is shorter than the original.
static void func_ov003_020c7ac0(BossExp1* self, s32 group) {
    s32 e;

    for (e = 0; e <= 1; e++) {
        self->loadedB[e][group] = BtlSprite_LoadFromTable(e, &self->groupB[e][group], &data_ov003_020e0a38.iden,
                                                          data_ov003_020e0a64, (u16)group, 24, 0);
        if (self->loadedB[e][group]) {
            BtlSprite_SetPosition(&self->groupB[e][group], 128, 96);
            BtlSprite_SetPriority(&self->groupB[e][group], 0);
        }
    }
}

// Nonmatching: the compiled body is shorter than the original.
static void func_ov003_020c7b6c(BossExp1* self, s32 group) {
    s32 e;

    for (e = 0; e <= 1; e++) {
        if (self->loadedB[e][group]) {
            BtlSprite_Release(&self->groupB[e][group]);
            self->loadedB[e][group] = 0;
        }
    }
}

// Nonmatching: the compiled body is shorter than the original.
static void func_ov003_020c7bc8(BossExp1* self) {
    s32 e;
    s32 i;

    for (e = 0; e <= 1; e++) {
        for (i = 0; i <= 3; i++) {
            if (self->loadedB[e][i]) {
                BtlSprite_Update(&self->groupB[e][i]);
            }
        }
    }
}

// Nonmatching: the compiled body is shorter than the original.
static void func_ov003_020c7c34(BossExp1* self) {
    s32 e;
    s32 i;

    for (e = 0; e <= 1; e++) {
        for (i = 0; i <= 3; i++) {
            if (self->loadedB[e][i]) {
                BtlSprite_Render(&self->groupB[e][i]);
            }
        }
    }
}

/// Loads the flying sprite `group` onto both engines.
// Nonmatching: the compiled body is shorter than the original.
static void func_ov003_020c7ca0(BossExp1* self, s32 group) {
    s32 e;

    for (e = 0; e <= 1; e++) {
        self->loadedC[e][group] =
            BtlSprite_LoadFromTable(e, &self->groupC[e][group], &data_ov003_020e0a38.iden, data_ov003_020e0ab4[e], (u16)group,
                                    24, (u16)data_ov003_020e0b14[e][group].charTiles);
        if (self->loadedC[e][group]) {
            BtlSprite_SetPosition(&self->groupC[e][group], 128, 96);
            BtlSprite_SetPriority(&self->groupC[e][group], 0);
        }
    }
}

// Nonmatching: the compiled body is shorter than the original.
static void func_ov003_020c7d74(BossExp1* self) {
    s32 e;
    s32 i;

    for (e = 0; e <= 1; e++) {
        for (i = 0; i < 6; i++) {
            if (self->loadedC[e][i]) {
                BtlSprite_Release(&self->groupC[e][i]);
                self->loadedC[e][i] = 0;
            }
        }
    }
}

// Nonmatching: the compiled body is shorter than the original.
static void func_ov003_020c7de8(BossExp1* self) {
    s32 e;
    s32 i;

    for (e = 0; e <= 1; e++) {
        for (i = 0; i < 6; i++) {
            if (self->loadedC[e][i]) {
                self->frameC[e][i] = self->frameC[e][i] + data_ov003_020e0b14[e][i].speed;
                BtlSprite_Update(&self->groupC[e][i]);
            }
        }
    }
}

// Nonmatching: instruction selection differs.
static void func_ov003_020c7e84(BossExp1* self) {
    s32 e;
    s32 i;

    for (e = 0; e <= 1; e++) {
        for (i = 0; i < 6; i++) {
            if (self->loadedC[e][i]) {
                BtlSprite_SetAffineTransform(&self->groupC[e][i], 0, self->tintC[e][i], self->tintC[e][i],
                                             self->frameC[e][i] != 0 ? 1 : 0);
                BtlSprite_Render(&self->groupC[e][i]);
            }
        }
    }
}

static void func_ov003_020c7f40(BossExp1* self, BossExp1State state) {
    self->state = state;
    self->timer = 0;
    self->phase = 0;
}

/// Fades out and waits for the battle screens to be free.
// Nonmatching: instruction selection differs.
static void func_ov003_020c7f58(BossExp1* self) {
    switch (self->phase) {
        case 0:
            EasyFade_FadeBothDisplays(2, 16, 0x1000);
            gBattle->flags |= BATTLE_FLAG_FIELDS_STOPPED;
            gBattle->flags |= BATTLE_FLAG_SANDSTORM_STOPPED;
            self->phase++;
            return;
        case 1:
            if ((gBattle->flags & BATTLE_FLAG_SANDSTORM) == 0 &&
                (gBattle->stages[0].flags & BATTLE_STAGE_FLAG_BG_IN_USE) == 0 &&
                (gBattle->stages[1].flags & BATTLE_STAGE_FLAG_BG_IN_USE) == 0)
            {
                func_ov003_020c73a0();
                gBattle->specialFreeze = 1;
                gBattle->flags &= ~BATTLE_FLAG_SANDSTORM_STOPPED;
                EasyTask_CreateTask(&gBattle->controlPool, &Tsk_BtlSandstorm, NULL, 0, NULL, NULL);
                self->phase++;
                return;
            }
            self->timer++;
            return;
        case 2:
            func_ov003_020c7f40(self, func_ov003_020c80b8);
            return;
    }
}

/// Loads the sequence's resources and flashes the first sprites in.
static void func_ov003_020c80b8(BossExp1* self) {
    switch (self->phase) {
        case 0: {
            void* palette;

            self->data        = DatMgr_LoadRawData(1, NULL, 0, &data_ov003_020e0a38.iden);
            palette           = Data_GetPackEntryData(self->data, 24);
            self->palettes[0] = PaletteMgr_AllocPalette(g_PaletteManagers[0], palette, 0, 0, 1);
            self->palettes[1] = PaletteMgr_AllocPalette(g_PaletteManagers[1], palette, 0, 0, 1);
            func_ov003_020c75ec(self, 0);
            func_ov003_020c75ec(self, 1);
            func_ov003_020c7940(self, 0);
            if (self->anims.actor->group == 33) {
                BtlSe_Play(SEIDX_SE_LBAT_DYINGFX01);
            } else {
                BtlSe_Play(SEIDX_SE_BOSS_DYINGFX01);
            }
            self->phase++;
            return;
        }
        case 1:
            EasyFade_FadeBothDisplays(0, 0, 2048);
            if (EasyFade_IsFading() == FALSE) {
                self->timer = 0;
                self->phase++;
                return;
            }
            self->timer++;
            return;
        case 2:
            if (self->timer == 0) {
                self->limit = 15;
                func_ov003_020c7ac0(self, 1);
            }
            func_020265d4(&self->tint, 0x1D00, (u16)(self->limit - self->timer));
            BtlSprite_SetAffineTransform(&self->groupB[0][1], 0, self->tint, self->tint, 1);
            BtlSprite_SetAffineTransform(&self->groupB[1][1], 0, self->tint, self->tint, 1);
            if (self->timer < self->limit) {
                self->timer++;
                return;
            }
            func_ov003_020c7b6c(self, 1);
            self->timer = 0;
            self->phase++;
            return;
        case 3:
            if (self->timer == 0) {
                self->limit = 12;
            }
            if (self->timer < self->limit) {
                self->timer++;
                return;
            }
            self->timer = 0;
            self->phase++;
            return;
        case 4:
            func_ov003_020c7f40(self, func_ov003_020c8328);
            return;
    }
}

/// The first scene: the sprites of group A flicker, then the screen fades twice.
static void func_ov003_020c8328(BossExp1* self) {
    switch (self->phase) {
        case 0:
            if (self->timer == 0) {
                func_ov003_020c7940(self, 1);
            }
            if (self->timer % 6 < 3) {
                self->visibleA[0][0] = 0;
                self->visibleA[1][0] = 0;
                self->visibleA[0][1] = 1;
                self->visibleA[1][1] = 1;
            } else {
                self->visibleA[0][0] = 1;
                self->visibleA[1][0] = 1;
                self->visibleA[0][1] = 0;
                self->visibleA[1][1] = 0;
            }
            if (self->timer <= 12) {
                self->timer++;
                return;
            }
            func_ov003_020c79f4(self, 0);
            self->timer = 0;
            self->phase++;
            return;
        case 1:
            if (self->timer == 0) {
                EasyFade_FadeBothDisplays(2, 16, 0x1000);
            }
            if (self->timer > 0) {
                EasyFade_FadeBothDisplays(0, 0, 0x2000);
            }
            if (self->timer > 0 && EasyFade_IsFading() == FALSE) {
                self->timer = 0;
                self->phase++;
                return;
            }
            self->timer++;
            return;
        case 2:
            if (self->timer == 0) {
                EasyFade_FadeBothDisplays(2, 16, 0x1000);
            }
            if (self->timer > 0) {
                EasyFade_FadeBothDisplays(0, 0, 0x1000);
            }
            if (self->timer > 0 && EasyFade_IsFading() == FALSE) {
                self->timer = 0;
                self->phase++;
                return;
            }
            self->timer++;
            return;
        case 3:
            func_ov003_020c7f40(self, func_ov003_020c8520);
            return;
    }
}

/// The second scene: the flying sprites fade in one after the other.
// Nonmatching: the compiled body is shorter than the original.
static void func_ov003_020c8520(BossExp1* self) {
    switch (self->phase) {
        case 0:
            if (self->timer == 0) {
                func_ov003_020c7ca0(self, self->cursor);
                self->limit = 5;
                if (self->cursor == 2 || self->cursor == 4) {
                    EasyFade_FadeBothDisplays(2, 16, 0x1000);
                }
            }
            if (self->timer > 0) {
                if (self->cursor == 2) {
                    EasyFade_FadeBothDisplays(0, 0, 1638);
                }
                if (self->cursor == 4) {
                    EasyFade_FadeBothDisplays(0, 0, 737);
                }
            }
            if (self->timer < self->limit) {
                s32 e;

                for (e = 0; e <= 1; e++) {
                    func_020265d4(&self->tintC[e][self->cursor],
                                  data_ov003_020e0b14[e][self->cursor].speed == 0 ? 0x1000 : 0x1333,
                                  (u16)(self->limit - self->timer));
                }
            }
            if (self->timer >= 10) {
                self->timer = 0;
                self->cursor++;
                if (self->cursor < 6) {
                    return;
                }
                self->phase++;
                return;
            }
            self->timer++;
            return;
        case 1:
            func_ov003_020c7f40(self, func_ov003_020c86b4);
            return;
    }
}

/// The third scene: two wipes close over both screens.
// Nonmatching: the compiled body is shorter than the original.
static void func_ov003_020c86b4(BossExp1* self) {
    s32 width  = data_ov003_020e0a38.wipeLength;
    s32 height = data_ov003_020e0a38.wipeHeight;
    s32 half   = height / 2;

    switch (self->phase) {
        case 0: {
            s32 e;

            if (self->timer == 0) {
                self->closeB = 0;
                self->closeA = 0;
                self->stepB  = 0xC0000 / width / width;
                self->stepA  = 0xC0000 / height / height;
            }
            if (self->timer == 1) {
                func_ov003_020c7ac0(self, 2);
                for (e = 0; e <= 1; e++) {
                    self->groupB[e][2].flags |= BTL_SPRITE_FLAG_OBJ_WINDOW;
                }
            }
            EasyFade_FadeBothDisplays(0, 0, 737);
            if (self->timer <= height) {
                self->closeA = self->stepA * self->timer + self->closeA;
                if (self->closeA > 0x60000) {
                    self->closeA = 0x60000;
                }
                for (e = 0; e <= 1; e++) {
                    s32 scale = FX_Divide(self->closeA * 2, 0xC0000);

                    g_DisplaySettings.engineState[e].window1Left   = 0;
                    g_DisplaySettings.engineState[e].window1Top    = 0x60000 - self->closeA;
                    g_DisplaySettings.engineState[e].window1Right  = 0xFF000;
                    g_DisplaySettings.engineState[e].window1Bottom = (0x60000 - self->closeA) + self->closeA * 2;
                    BtlSprite_SetAffineTransform(&self->groupB[e][2], 0, 0x1000, scale, 0);
                }
            }
            if (self->timer == half + 1) {
                func_ov003_020c7ac0(self, 3);
            }
            if (self->timer >= half) {
                self->closeB = self->stepB * (self->timer - half) + self->closeB;
                if (self->closeB > 0x60000) {
                    self->closeB = 0x60000;
                }
                for (e = 0; e <= 1; e++) {
                    s32 scale = FX_Divide(self->closeB * 2, 0xC0000);

                    g_DisplaySettings.engineState[e].window0Left   = 0;
                    g_DisplaySettings.engineState[e].window0Top    = 0x60000 - self->closeB;
                    g_DisplaySettings.engineState[e].window0Right  = 0xFF000;
                    g_DisplaySettings.engineState[e].window0Bottom = (0x60000 - self->closeB) + self->closeB * 2;
                    BtlSprite_SetAffineTransform(&self->groupB[e][3], 0, 0x1000, scale, 0);
                }
            }
            if (self->timer <= half + width) {
                self->timer++;
                return;
            }
            g_DisplaySettings.controls[0].windows = 0;
            g_DisplaySettings.controls[1].windows = 0;
            EasyFade_FadeBothDisplays(2, 16, 0x1000);
            func_ov003_020c7874(self, 0);
            func_ov003_020c7874(self, 1);
            func_ov003_020c7d74(self);
            func_ov003_020c79f4(self, 1);
            func_ov003_020c7b6c(self, 2);
            func_ov003_020c7b6c(self, 3);
            self->timer = 0;
            self->phase++;
            return;
        }
        case 1:
            if (self->timer == 0) {
                self->limit = 30;
            }
            if (self->timer < self->limit) {
                self->timer++;
                return;
            }
            func_ov003_020c7f40(self, func_ov003_020c8be8);
            return;
    }
}

/// Scrolls all four backdrop layers up by twice the scroll value.
// Nonmatching: the compiled body is longer than the original.
static void func_ov003_020c8a18(BossExp1* self, s32 time) {
    func_020265d4(&self->scroll, 0xA00000, (u16)(185 - time));
    Display_SetEngineBGOffset(&g_DisplaySettings.engineState[self->maps[0][0].engineId], self->maps[0][0].bgLayer, 0,
                              self->scroll * 2);
    Display_SetEngineBGOffset(&g_DisplaySettings.engineState[self->maps[0][1].engineId], self->maps[0][1].bgLayer, 0,
                              self->scroll * 2);
    Display_SetEngineBGOffset(&g_DisplaySettings.engineState[self->maps[1][0].engineId], self->maps[1][0].bgLayer, 0,
                              self->scroll * 2);
    Display_SetEngineBGOffset(&g_DisplaySettings.engineState[self->maps[1][1].engineId], self->maps[1][1].bgLayer, 0,
                              self->scroll * 2);
}

/// The last scene: a second backdrop scrolls past and the screen fades out.
static void func_ov003_020c8be8(BossExp1* self) {
    switch (self->phase) {
        case 0:
            if (self->timer == 0) {
                EasyFade_FadeBothDisplays(2, 16, 0x1000);
                func_ov003_020c75ec(self, 2);
                func_ov003_020c75ec(self, 3);
                if (self->anims.actor->group == 33) {
                    BtlSe_Play(SEIDX_SE_LBAT_DYINGFX02);
                } else {
                    BtlSe_Play(SEIDX_SE_BOSS_DYINGFX02);
                }
            }
            if (self->timer <= 0) {
                self->timer++;
                return;
            }
            self->timer = 0;
            self->phase++;
            return;
        case 1:
            EasyFade_FadeBothDisplays(0, 0, 819);
            func_ov003_020c8a18(self, (u16)self->timer);
            self->timer++;
            if (EasyFade_IsFading()) {
                return;
            }
            self->phase++;
            return;
        case 2:
            func_ov003_020c8a18(self, (u16)self->timer);
            self->timer++;
            if (self->timer <= 90) {
                return;
            }
            self->phase++;
            return;
        case 3:
            EasyFade_FadeBothDisplays(0, -16, 614);
            func_ov003_020c8a18(self, (u16)self->timer);
            self->timer++;
            if (EasyFade_IsFading()) {
                return;
            }
            self->timer = 0;
            self->phase++;
            return;
        case 4:
            func_ov003_020c7874(self, 2);
            func_ov003_020c7874(self, 3);
            PaletteMgr_ReleaseResource(g_PaletteManagers[0], self->palettes[0]);
            PaletteMgr_ReleaseResource(g_PaletteManagers[1], self->palettes[1]);
            DatMgr_ReleaseData(self->data);
            func_ov003_020c7f40(self, func_ov003_020c8ddc);
            return;
    }
}

/// Hands the screens back to the battle.
static void func_ov003_020c8ddc(BossExp1* self) {
    func_ov003_020c759c();
    gBattle->specialFreeze = 0;
    gBattle->flags &= ~BATTLE_FLAG_FIELDS_STOPPED;
    BtlStage_StartFieldTasks(1);
    EasyFade_FadeBothDisplays(0, 0, 3277);
    self->running = 0;
}

static s32 BossExp1_Init(TaskPool* pool, Task* task, void* args) {
    BossExp1*      self  = task->data;
    BossExp1Anims* param = args;

    MI_CpuSet(self, 0, sizeof(*self));
    gBattle->flags |= BATTLE_FLAG_SPECIAL;
    gBossExp1Launch.running = 1;
    self->anims.slots[0]    = param->slots[0];
    self->anims.slots[1]    = param->slots[1];
    self->anims.slots[2]    = param->slots[2];
    self->anims.slots[3]    = param->slots[3];
    self->anims.actor       = param->actor;
    self->running           = 1;
    func_ov003_020c7f40(self, func_ov003_020c7f58);
    return 1;
}

static s32 BossExp1_Update(TaskPool* pool, Task* task, void* args) {
    BossExp1* self = task->data;

    if (self->state) {
        self->state(self);
    }
    func_ov003_020c7bc8(self);
    func_ov003_020c7de8(self);
    return self->running;
}

static s32 BossExp1_Render(TaskPool* pool, Task* task, void* args) {
    BossExp1* self = task->data;

    func_ov003_020c7a54(self);
    func_ov003_020c7c34(self);
    func_ov003_020c7e84(self);
    return 1;
}

static s32 BossExp1_Release(TaskPool* pool, Task* task, void* args) {
    gBattle->flags &= ~BATTLE_FLAG_SPECIAL;
    gBossExp1Launch.running = 0;
    return 1;
}

static s32 BossExp1_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BossExp1_Init,
        .update     = BossExp1_Update,
        .render     = BossExp1_Render,
        .cleanup    = BossExp1_Release,
    };

    return stages.iter[stage](pool, task, args);
}

s32 BossExp1_IsRunning(void) {
    return gBossExp1Launch.running;
}

void BossExp1_SetAnims(const BossExp1Anims* anims) {
    gBossExp1Launch.anims = *anims;
    gBossExp1Launch.task  = -1;
    gBossExp1Launch.timer = 0;
    gBossExp1Launch.phase = 0;
}

void BossExp1_SetAllAnims(const BattleSpriteAnimation* anim) {
    gBossExp1Launch.anims.slots[0] = *anim;
    gBossExp1Launch.anims.slots[1] = *anim;
    gBossExp1Launch.anims.slots[2] = *anim;
    gBossExp1Launch.anims.slots[3] = *anim;
    gBossExp1Launch.task           = -1;
    gBossExp1Launch.timer          = 0;
    gBossExp1Launch.phase          = 0;
}

// Nonmatching: the compiled body is shorter than the original.
void BossExp1_SetAnimsFromEnemy(BattleEnemyActor* actor) {
    BattleEnemyActor*     partner = actor->partner;
    BattleSpriteAnimation anim;
    BattleSpriteAnimation copy;

    BtlEnmAi_FillSpriteAnim(actor, &anim);
    anim.anim.pos.x                = 128;
    anim.anim.pos.y                = actor->actor.height / 2 + 96;
    copy                           = anim;
    gBossExp1Launch.anims.slots[0] = copy;
    gBossExp1Launch.anims.slots[1] = copy;
    gBossExp1Launch.anims.slots[2] = copy;
    gBossExp1Launch.anims.slots[3] = copy;
    if (partner) {
        BtlEnmAi_FillSpriteAnim(partner, &anim);
        anim.anim.pos.x = 128;
        anim.anim.pos.y = actor->actor.height / 2 + 96;
        if (BtlEnmMgr_IsSubScreen(&partner->sprite)) {
            copy                           = anim;
            gBossExp1Launch.anims.slots[2] = copy;
            gBossExp1Launch.anims.slots[3] = copy;
        } else {
            copy                           = anim;
            gBossExp1Launch.anims.slots[0] = copy;
            gBossExp1Launch.anims.slots[1] = copy;
        }
    }
    gBossExp1Launch.task  = -1;
    gBossExp1Launch.timer = 0;
    gBossExp1Launch.phase = 0;
}

s32 BossExp1_Play(BattleEnemyActor* actor) {
    s32 result = 1;

    switch (gBossExp1Launch.phase) {
        case 0:
            if (gBossExp1Launch.timer > 0 && gBossExp1Launch.task == -1 && (gBattle->flags & BATTLE_FLAG_SPECIAL_LOCKED) == 0)
            {
                gBossExp1Launch.anims.actor = actor;
                gBossExp1Launch.task =
                    EasyTask_CreateTask(&gBattle->specialPool, &Tsk_BossExp1, NULL, 0, NULL, &gBossExp1Launch.anims);
                if (gBossExp1Launch.task != -1) {
                    gBattle->flags |= BATTLE_FLAG_SPECIAL_LOCKED;
                    gBattle->flags |= BATTLE_FLAG_NO_PAUSE;
                    gBossExp1Launch.timer = 0;
                    gBossExp1Launch.phase++;
                    if (actor->actor.flags & ACTOR_FLAG_KILLED) {
                        BtlEnmAi_GrantRewards(actor);
                    }
                }
            }
            gBossExp1Launch.timer++;
            break;
        case 1:
            if ((gBattle->flags & BATTLE_FLAG_SPECIAL) == 0) {
                result = 0;
            } else {
                gBossExp1Launch.timer++;
            }
            break;
    }
    return result;
}
