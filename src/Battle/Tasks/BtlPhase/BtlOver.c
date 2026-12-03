#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Tasks/BtlPhase.h"
#include "Display.h"
#include "Engine/Color.h"
#include "Engine/EasyTask.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/Math/Random.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/TexVram.h"
#include "Engine/Sound/CriSndMgr.h"
#include "Engine/Sound/SndMgr.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "Field/FieldRegion.h"
#include "FixedPoint.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

struct BtlOver;

/// One phase of the screen; it swaps itself out through `BtlOver_SetState`.
typedef void (*BtlOverState)(struct BtlOver*);

typedef struct BtlOver {
    /* 0x00 */ BattleSprite sprites[2]; // [0] main screen, [1] sub screen
    /* 0xC0 */ s32          x;
    /* 0xC4 */ s32          subX;
    /* 0xC8 */ s32          blend; // how far the blend has closed in, 20.12
    /* 0xCC */ s16          blendTimer;
    /* 0xCE */ u16          reservedCE;
    /* 0xD0 */ s32          dim; // whether the screens are darkened by the blend
    /* 0xD4 */ BtlOverState state;
    /* 0xD8 */ s16          timer;
    /* 0xDA */ s16          phase;
} BtlOver; // Size: 0xDC

static s32 BtlOver_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Task_BtlOver = {"Task_BtlOver", BtlOver_RunTask, sizeof(BtlOver)};

static void BtlOver_StateSlideIn(BtlOver* self);
static void BtlOver_StateWait(BtlOver* self);
static void BtlOver_StateHideLayers(BtlOver* self);
static void BtlOver_StateFinish(BtlOver* self);

static void BtlOver_SetState(BtlOver* self, BtlOverState state) {
    self->state = state;
    self->phase = 0;
    self->timer = 0;
}

/// Loads a banner sprite for `engine`.
// Nonmatching: regswap
static void BtlOver_LoadSprite(s32 engine, BattleSprite* sprite) {
    BattleSpriteAnimation anim;

    BtlSprite_InitAnim(&anim.anim, engine, &Iden_BtlJingle);
    anim.anim.bits_10_11 = 0;
    anim.anim.unk_18     = 2;
    anim.anim.packIndex  = 3;
    anim.anim.unk_1C     = 1;
    anim.anim.unk_26     = 2;
    anim.anim.unk_28     = 3;
    anim.anim.unk_20     = 4;
    anim.anim.animIndex  = 1;
    anim.animTable       = NULL;
    BtlSprite_Load(sprite, &anim);
    BtlSprite_SetAnim(sprite, 0, 1);
    BtlSprite_SetPriority(sprite, 0);
}

/// Plays the line of the boss of this battle. Returns 0 when the battle has no boss line.
static s32 BtlOver_PlayBossLine(void) {
    s32 result = 1;

    switch (gBattle->encounterId) {
        case 10:
            SndMgr_StartPlayingSE(SEIDX_KONISHI_N_BTL_WIN01);
            break;
        case 11:
            SndMgr_StartPlayingSE(SEIDX_KONISHI_N_BTL_WIN01);
            break;
        case 12:
            SndMgr_StartPlayingSE(SEIDX_KONISHI_N_BTL_WIN01);
            break;
        case 13:
            SndMgr_StartPlayingSE(SEIDX_KONISHI_N_BTL_WIN01);
            break;
        case 14:
            SndMgr_StartPlayingSE(SEIDX_KONISHI_N_BTL_WIN01);
            break;
        case 15:
            SndMgr_StartPlayingSE(SEIDX_MINAMI_BTL_WIN01);
            break;
        case 16:
            SndMgr_StartPlayingSE(SEIDX_MINAMI_H_BTL_WIN01);
            break;
        case 17:
            SndMgr_StartPlayingSE(SEIDX_MINAMI_EVENT_YOROKOBIL01);
            break;
        case 18:
            SndMgr_StartPlayingSE(SEIDX_MINAMI_EVENT_YOROKOBIL01);
            break;
        case 19:
            SndMgr_StartPlayingSE(SEIDX_HIGASHI_N_BTL_WIN01);
            break;
        case 20:
            SndMgr_StartPlayingSE(SEIDX_KITA_N_BTL_WIN01);
            break;
        case 21:
            SndMgr_StartPlayingSE(SEIDX_KITA_N_BTL_WIN01);
            break;
        case 22:
            SndMgr_StartPlayingSE(SEIDX_KITA_N_BTL_WIN01);
            break;
        case 23:
        case 24:
        case 25:
        case 26:
            if (RNG_Next(2)) {
                SndMgr_StartPlayingSE(SEIDX_BIITO_BTL_WIN01);
            } else {
                SndMgr_StartPlayingSE(SEIDX_BIITO_BTL_WIN03);
            }
            break;
        case 27:
            SndMgr_StartPlayingSE(SEIDX_KITA_BTL_WIN01);
            break;
        case 28:
            SndMgr_StartPlayingSE(SEIDX_KARIYA_BTL_WIN01);
            break;
        case 29:
            SndMgr_StartPlayingSE(SEIDX_YASHIRO_BTL_WIN01);
            break;
        case 30:
            if (RNG_Next(2)) {
                SndMgr_StartPlayingSE(SEIDX_KARIYA_BTL_WIN01);
            } else {
                SndMgr_StartPlayingSE(SEIDX_YASHIRO_BTL_WIN01);
            }
            break;
        case 32:
            SndMgr_StartPlayingSE(SEIDX_HANEKOMA_N_BTL_FB06);
            break;
        default:
            result = 0;
            break;
    }
    return result;
}

/// Picks and plays the line of the screen.
// Nonmatching: branches instead of predication
static void BtlOver_PlayLine(void) {
    s32 line;
    s32 other;

    if (BtlOver_PlayBossLine() == FALSE) {
        line = RNG_Next(2);
        switch (gBattle->partnerId) {
            case 0:
            case 1:
            case 2:
                other = 0;
                break;
            default:
                other = 1;
                break;
        }
        if (other || RNG_Next(2)) {
            switch (line) {
                case 0:
                    SndMgr_StartPlayingSE(SEIDX_NEKU_BTL_OVR01);
                    break;
                case 1:
                    SndMgr_StartPlayingSE(SEIDX_NEKU_BTL_OVR02);
                    break;
            }
        } else {
            if (gBattle->partnerId == 0) {
                switch (line) {
                    case 0:
                        SndMgr_StartPlayingSE(SEIDX_SHIKI_BTL_OVR01);
                        break;
                    case 1:
                        SndMgr_StartPlayingSE(SEIDX_SHIKI_BTL_OVR02);
                        break;
                }
            }
            if (gBattle->partnerId == 1) {
                switch (line) {
                    case 0:
                        SndMgr_StartPlayingSE(SEIDX_YOSHUA_BTL_OVR01);
                        break;
                    case 1:
                        SndMgr_StartPlayingSE(SEIDX_YOSHUA_BTL_OVR02);
                        break;
                }
            }
            if (gBattle->partnerId == 2) {
                switch (line) {
                    case 0:
                        SndMgr_StartPlayingSE(SEIDX_BIITO_BTL_OVR01);
                        break;
                    case 1:
                        SndMgr_StartPlayingSE(SEIDX_BIITO_BTL_OVR02);
                        break;
                }
            }
        }
    }
}

/// Returns 1 when the screens are darkened (every battle except the last four of the story).
static s32 BtlOver_IsDimmed(void) {
    switch (gBattle->encounterId) {
        case 19:
        case 20:
        case 21:
        case 22:
            return 0;
    }
    return 1;
}

/// Sets up the blend that darkens both screens.
static void BtlOver_InitBlend(BtlOver* self) {
    if (self->dim == FALSE) {
        self->blendTimer = 0;
    } else {
        g_DisplaySettings.controls[0].windows &= ~4;
        g_DisplaySettings.engineState[0].bgSettings[3].priority = 0;
        g_DisplaySettings.engineState[0].blendMode              = 1;
        Display_SetBlendLayers(0, 8, 0x37);
        Display_SetBlendCoeffs(0, 8, 8);
        g_DisplaySettings.controls[1].windows &= ~4;
        g_DisplaySettings.engineState[1].bgSettings[3].priority = 0;
        g_DisplaySettings.engineState[1].blendMode              = 1;
        Display_SetBlendLayers(1, 8, 0x37);
        Display_SetBlendCoeffs(1, 8, 8);
        self->blend      = 0;
        self->blendTimer = 80;
    }
}

/// Closes the blend in.
static void BtlOver_CloseBlend(BtlOver* self) {
    s32 amount;

    if (self->blendTimer > 0) {
        func_02026590(&self->blend, 0x8000, (u16)self->blendTimer);
        self->blendTimer--;
    }
    amount = F2I(self->blend);
    Display_SetBlendCoeffs(0, 8 - amount, amount + 8);
    Display_SetBlendCoeffs(1, 8 - amount, amount + 8);
    if (self->blendTimer <= 0) {
        g_DisplaySettings.controls[0].windows |= 4;
        g_DisplaySettings.engineState[0].bgSettings[3].priority = 3;
        g_DisplaySettings.engineState[0].blendMode              = 1;
        Display_SetBlendLayers(0, 1, 0x3E);
        Display_SetBlendCoeffs(0, 8, 8);
        g_DisplaySettings.controls[1].windows |= 4;
        g_DisplaySettings.engineState[1].bgSettings[3].priority = 3;
        g_DisplaySettings.engineState[1].blendMode              = 1;
        Display_SetBlendLayers(1, 1, 0x3E);
        Display_SetBlendCoeffs(1, 8, 8);
    }
}

/// The music stops and the screen fades.
static void BtlOver_StateStopMusic(BtlOver* self) {
    if (self->timer == 0) {
        self->timer = 30;
        func_0202fbf4(0);
        CriSndMgr_Stop(gBattle->bgmHandle);
        SndMgr_PlaySEWithPan(SEIDX_SE_GAMEOVER, 128);
        EasyFade_FadeBothDisplays(0, 0, FX32_ONE);
    }
    self->timer--;
    if (self->timer <= 0) {
        BtlOver_SetState(self, BtlOver_StateSlideIn);
    }
}

/// The banners slide in.
static void BtlOver_StateSlideIn(BtlOver* self) {
    if (self->timer == 0) {
        self->timer = 40;
    }
    if (self->timer > 0) {
        func_02026590(&self->x, I2F(128), (u16)self->timer);
        func_02026590(&self->subX, I2F(128), self->timer);
        self->timer--;
    }
    if (self->timer <= 0) {
        BtlOver_SetState(self, BtlOver_StateWait);
    }
}

/// The banners wait.
static void BtlOver_StateWait(BtlOver* self) {
    if (self->timer == 0) {
        self->timer = 60;
    }
    self->timer--;
    if (self->timer <= 0) {
        BtlOver_SetState(self, BtlOver_StateHideLayers);
    }
}

/// The background layers are switched off.
static void BtlOver_StateHideLayers(BtlOver* self) {
    if (self->timer == 0) {
        self->timer = 120;
        if (self->dim) {
            g_DisplaySettings.controls[0].windows &= ~4;
            g_DisplaySettings.engineState[0].bgSettings[3].priority = 0;
            g_PaletteBuffers[DISPLAY_MAIN].bg[0]                    = 0;
            g_DisplaySettings.controls[0].layers &= ~1;
            g_DisplaySettings.controls[0].layers &= ~2;
            g_DisplaySettings.controls[0].layers &= ~4;
            g_DisplaySettings.controls[1].windows &= ~4;
            g_DisplaySettings.engineState[1].bgSettings[3].priority = 0;
            g_PaletteBuffers[DISPLAY_SUB].bg[0]                     = 0;
            g_DisplaySettings.controls[1].layers &= ~1;
            g_DisplaySettings.controls[1].layers &= ~2;
            g_DisplaySettings.controls[1].layers &= ~4;
        } else {
            Display_SetMainLayers(0x10);
            Display_SetSubLayers(0x10);
        }
        gBattle->specialFreeze = 1;
    }
    self->timer--;
    if (self->timer <= 0) {
        EasyFade_FadeBothDisplays(2, 16, FX32_ONE);
        BtlOver_SetState(self, BtlOver_StateFinish);
    }
}

/// The banners switch to their last animation and the battle ends.
static void BtlOver_StateFinish(BtlOver* self) {
    if (self->timer == 0) {
        self->timer = 30;
        EasyFade_FadeBothDisplays(0, 0, FX32_ONE);
        BtlSprite_SetAnim(&self->sprites[0], 1, 1);
        BtlSprite_SetAnim(&self->sprites[1], 1, 1);
        g_DisplaySettings.controls[0].layers &= ~8;
        g_DisplaySettings.controls[1].layers &= ~8;
    }
    self->timer--;
    if (self->timer <= 0) {
        BtlOver_SetState(self, NULL);
        BtlMgr_SetState(BATTLE_STATE_RESULTS_DONE);
    }
}

static s32 BtlOver_Init(TaskPool* pool, Task* task, void* args) {
    BtlOver* self = task->data;

    MI_CpuSet(self, 0, sizeof(*self));
    gBattle->flags |= BATTLE_FLAG_SE_MUTED;
    BtlOver_LoadSprite(1, &self->sprites[0]);
    BtlOver_LoadSprite(0, &self->sprites[1]);
    self->phase = 0;
    self->timer = 0;
    self->x     = -I2F(384);
    self->subX  = I2F(384);
    self->dim   = BtlOver_IsDimmed();
    EasyFade_FadeBothDisplays(2, 16, FX32_ONE);
    BtlOver_InitBlend(self);
    BtlOver_SetState(self, BtlOver_StateStopMusic);
    BtlOver_PlayLine();
    return 1;
}

static s32 BtlOver_Update(TaskPool* pool, Task* task, void* args) {
    BtlOver* self = task->data;

    if (self->state) {
        self->state(self);
    }
    if (self->blendTimer > 0) {
        BtlOver_CloseBlend(self);
    }
    BtlSprite_Update(&self->sprites[0]);
    BtlSprite_Update(&self->sprites[1]);
    return 1;
}

static s32 BtlOver_Render(TaskPool* pool, Task* task, void* args) {
    BtlOver* self = task->data;

    BtlSprite_SetPosition(&self->sprites[0], F2Ix(self->x), 96);
    BtlSprite_SetSortKey(&self->sprites[0], 0);
    BtlSprite_Render(&self->sprites[0]);
    BtlSprite_SetPosition(&self->sprites[1], F2Ix(self->subX), 96);
    BtlSprite_SetSortKey(&self->sprites[1], 0);
    BtlSprite_Render(&self->sprites[1]);
    return 1;
}

static s32 BtlOver_Release(TaskPool* pool, Task* task, void* args) {
    BtlOver* self = task->data;

    BtlSprite_Release(&self->sprites[0]);
    BtlSprite_Release(&self->sprites[1]);
    return 1;
}

static s32 BtlOver_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlOver_Init,
        .update     = BtlOver_Update,
        .render     = BtlOver_Render,
        .cleanup    = BtlOver_Release,
    };

    return stages.iter[stage](pool, task, args);
}
