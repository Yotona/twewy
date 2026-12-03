#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Tasks/BtlPhase.h"
#include "Engine/EasyTask.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/Math/Random.h"
#include "Engine/Resources/TexVram.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "Field/FieldRegion.h"
#include "FixedPoint.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

struct BtlWin;

/// One phase of the screen; it swaps itself out through `BtlWin_SetState`.
typedef void (*BtlWinState)(struct BtlWin*);

typedef struct BtlWin {
    /* 0x00 */ BattleSprite sprites[2]; // [0] main screen, [1] sub screen
    /* 0xC0 */ s32          x;          // the main screen banner
    /* 0xC4 */ s32          subX;       // the sub screen banner
    /* 0xC8 */ BtlWinState  state;
    /* 0xCC */ s16          timer;
    /* 0xCE */ s16          phase;
    /* 0xD0 */ s32          running;
} BtlWin; // Size: 0xD4

static s32 BtlWin_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlWin = {"Tsk_BtlWin", BtlWin_RunTask, sizeof(BtlWin)};

static void BtlWin_StateWait(BtlWin* self);
static void BtlWin_StateSlideOut(BtlWin* self);

static void BtlWin_SetState(BtlWin* self, BtlWinState state) {
    self->state = state;
    self->phase = 0;
    self->timer = 0;
}

/// Loads a banner sprite for `engine`.
// Nonmatching: instruction reordering
static void BtlWin_LoadSprite(s32 engine, BattleSprite* sprite) {
    BattleSpriteAnimation anim;

    BtlSprite_InitAnim(&anim.anim, engine, &Iden_BtlJingle);
    anim.anim.bits_10_11 = 0;
    anim.anim.unk_18     = 2;
    anim.anim.packIndex  = 2;
    anim.anim.unk_1C     = 1;
    anim.anim.unk_26     = 2;
    anim.anim.unk_28     = 3;
    anim.anim.unk_20     = 4;
    anim.anim.animIndex  = 1;
    anim.animTable       = NULL;
    BtlSprite_Load(sprite, &anim);
    BtlSprite_SetSortKey(sprite, 0);
    BtlSprite_SetPriority(sprite, 0);
}

/// The generic victory line; `weak` picks the line for a hard fought win.
static void BtlWin_PlayNekuLine(s32 weak) {
    u16 line;

    if (weak) {
        BtlSe_Play(SEIDX_NEKU_BTL_WIN04);
    } else {
        line = RNG_Next(0xFFFF) % 3;
        switch (line) {
            case 0:
                BtlSe_Play(SEIDX_NEKU_BTL_WIN01);
                break;
            case 1:
                BtlSe_Play(SEIDX_NEKU_BTL_WIN02);
                break;
            case 2:
                BtlSe_Play(SEIDX_NEKU_BTL_WIN03);
                break;
        }
    }
}

/// The partner's own victory line.
static void BtlWin_PlayPartnerLine(s32 weak) {
    s32 line;

    if (weak) {
        switch (gBattle->partnerId) {
            case 0:
                BtlSe_Play(SEIDX_SHIKI_BTL_WIN04);
                break;
            case 1:
                BtlSe_Play(SEIDX_YOSHUA_BTL_WIN04);
                break;
            case 2:
                BtlSe_Play(SEIDX_BIITO_BTL_WIN04);
                break;
        }
    } else {
        line = RNG_Next(3);
        if (gBattle->partnerId == 0) {
            switch (line) {
                case 0:
                    BtlSe_Play(SEIDX_SHIKI_BTL_WIN01);
                    break;
                case 1:
                    BtlSe_Play(SEIDX_SHIKI_BTL_WIN02);
                    break;
                case 2:
                    BtlSe_Play(SEIDX_SHIKI_BTL_WIN03);
                    break;
            }
        }
        if (gBattle->partnerId == 1) {
            switch (line) {
                case 0:
                    BtlSe_Play(SEIDX_YOSHUA_BTL_WIN01);
                    break;
                case 1:
                    BtlSe_Play(SEIDX_YOSHUA_BTL_WIN02);
                    break;
                case 2:
                    BtlSe_Play(SEIDX_YOSHUA_BTL_WIN03);
                    break;
            }
        }
        if (gBattle->partnerId == 2) {
            switch (line) {
                case 0:
                    BtlSe_Play(SEIDX_BIITO_BTL_WIN01);
                    break;
                case 1:
                    BtlSe_Play(SEIDX_BIITO_BTL_WIN02);
                    break;
                case 2:
                    BtlSe_Play(SEIDX_BIITO_BTL_WIN03);
                    break;
            }
        }
    }
}

/// Plays the victory line of the boss of this battle. Returns 0 when the battle has no boss line.
static s32 BtlWin_PlayBossLine(void) {
    s32 result = 1;

    switch (gBattle->encounterId) {
        case 13:
            BtlSe_Play(SEIDX_KONISHI_N_BTL_OTHER01);
            break;
        case 33:
            BtlSe_Play(result + 1280);
            break;
        case 16:
            BtlSe_Play(result + 1280);
            break;
        case 18:
            BtlSe_Play(SEIDX_MINAMI_N_BTL_OVR01);
            break;
        case 19:
            BtlSe_Play(SEIDX_HIGASHI_N_BTL_OVR02);
            break;
        case 20:
            BtlSe_Play(SEIDX_KITA_N_BTL_OVR01);
            break;
        case 21:
            BtlSe_Play(SEIDX_KITA_N_BTL_OVR01);
            break;
        case 23:
            BtlSe_Play(SEIDX_BIITO_BTL_OVR01);
            break;
        case 24:
            BtlSe_Play(SEIDX_BIITO_BTL_OVR01);
            break;
        case 25:
            BtlSe_Play(SEIDX_BIITO_BTL_OVR01);
            break;
        case 26:
            BtlSe_Play(SEIDX_BIITO_BTL_OVR01);
            break;
        case 27:
            BtlSe_Play(SEIDX_KITA_BTL_OVR01);
            break;
        case 28:
            BtlSe_Play(SEIDX_KARIYA_BTL_OVR01);
            break;
        case 29:
            BtlSe_Play(SEIDX_YASHIRO_BTL_OVR01);
            break;
        case 30:
            if (RNG_Next(2)) {
                BtlSe_Play(SEIDX_KARIYA_BTL_OVR01);
            } else {
                BtlSe_Play(SEIDX_YASHIRO_BTL_OVR01);
            }
            break;
        case 31:
            if (RNG_Next(2)) {
                BtlSe_Play(SEIDX_KARIYA_B_BTL_OVR01);
            } else {
                BtlSe_Play(SEIDX_YASHIRO_B_BTL_OVR01);
            }
            break;
        case 32:
            BtlSe_Play(SEIDX_HANEKOMA_N_EVENT_YOROKOBIS01);
        default:
            result = 0;
            break;
    }
    return result;
}

/// Picks and plays the victory line.
static void BtlWin_PlayLine(void) {
    s32 weak = 0;
    s32 other;

    if (BtlWin_PlayBossLine() == 0) {
        if (gBattle->teamHp < gBattle->teamMaxHp / 2) {
            weak = 1;
        }
        if (gBattle->partnerId != 0 && gBattle->partnerId != 1 && gBattle->partnerId != 2) {
            other = 1;
        } else {
            other = 0;
        }
        if (other || RNG_Next(2)) {
            BtlWin_PlayNekuLine(weak);
        } else {
            BtlWin_PlayPartnerLine(weak);
        }
    }
}

/// The banners slide in.
static void BtlWin_StateSlideIn(BtlWin* self) {
    if (self->timer == 0) {
        self->timer = 30;
        BtlSe_PlayPanned(SEIDX_SE_NOISEERASED01, 128);
    }
    if (self->timer > 0) {
        func_020265d4(&self->x, I2F(128), (u16)self->timer);
        func_020265d4(&self->subX, I2F(128), self->timer);
        self->timer--;
    }
    if (self->timer <= 0) {
        BtlWin_SetState(self, BtlWin_StateWait);
    }
}

/// The victory line plays while the banners wait.
static void BtlWin_StateWait(BtlWin* self) {
    if (self->timer == 0) {
        BtlWin_PlayLine();
        self->timer = 100;
    }
    self->timer--;
    if (self->timer <= 0) {
        BtlWin_SetState(self, BtlWin_StateSlideOut);
    }
}

/// The banners slide out and the screen fades.
static void BtlWin_StateSlideOut(BtlWin* self) {
    switch (self->phase) {
        case 0:
            if (self->timer == 0) {
                self->timer = 30;
                BtlSe_PlayPanned(SEIDX_SE_NOISEERASED02, 128);
            }
            if (self->timer > 0) {
                func_020265d4(&self->x, I2F(384), (u16)self->timer);
                func_020265d4(&self->subX, -I2F(384), self->timer);
                self->timer--;
            }
            if (self->timer <= 0) {
                EasyFade_FadeBothDisplays(0, 16, 2048);
                BtlSe_Play(SEIDX_SE_BATTLE_OUT);
                self->phase++;
                self->timer = 0;
            }
            break;
        case 1:
            if (EasyFade_IsFading() == FALSE) {
                BtlMgr_SetState(BATTLE_STATE_RESULTS_DONE);
                self->running = FALSE;
            }
            break;
    }
}

static s32 BtlWin_Init(TaskPool* pool, Task* task, void* args) {
    BtlWin* self = task->data;

    MI_CpuSet(self, 0, sizeof(*self));
    BtlWin_LoadSprite(1, &self->sprites[0]);
    BtlWin_LoadSprite(0, &self->sprites[1]);
    self->x       = -I2F(384);
    self->subX    = I2F(384);
    self->running = 1;
    BtlWin_SetState(self, BtlWin_StateSlideIn);
    return 1;
}

static s32 BtlWin_Update(TaskPool* pool, Task* task, void* args) {
    BtlWin* self = task->data;

    if (self->state) {
        self->state(self);
    }
    BtlSprite_Update(&self->sprites[0]);
    BtlSprite_Update(&self->sprites[1]);
    return self->running;
}

static s32 BtlWin_Render(TaskPool* pool, Task* task, void* args) {
    BtlWin* self = task->data;

    BtlSprite_SetPosition(&self->sprites[1], F2Ix(self->subX), 96);
    BtlSprite_Render(&self->sprites[1]);
    if (gBattle->partnerId == 3) {
        return 1;
    }
    BtlSprite_SetPosition(&self->sprites[0], F2Ix(self->x), 96);
    BtlSprite_Render(&self->sprites[0]);
    return 1;
}

static s32 BtlWin_Release(TaskPool* pool, Task* task, void* args) {
    BtlWin* self = task->data;

    BtlSprite_Release(&self->sprites[0]);
    BtlSprite_Release(&self->sprites[1]);
    return 1;
}

static s32 BtlWin_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlWin_Init,
        .update     = BtlWin_Update,
        .render     = BtlWin_Render,
        .cleanup    = BtlWin_Release,
    };

    return stages.iter[stage](pool, task, args);
}
