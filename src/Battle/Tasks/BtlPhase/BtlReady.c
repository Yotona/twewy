#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Tasks/BtlPhase.h"
#include "Engine/EasyTask.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/Math/Random.h"
#include "Engine/Resources/TexVram.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "Field/FieldRegion.h"
#include "FixedPoint.h"
#include "Save/Savefile.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

struct BtlReady;

/// One phase of the banner; it swaps itself out through `BtlReady_SetState`.
typedef void (*BtlReadyState)(struct BtlReady*);

typedef struct BtlReady {
    /* 0x000 */ BattleSprite  sprites[6]; // 0/1 background, 2/3 "READY", 4/5 battle number; even entries are main screen
    /* 0x240 */ s32           x;          // the main screen sprites
    /* 0x244 */ s32           subX;       // the sub screen sprites
    /* 0x248 */ s16           y;
    /* 0x24A */ u16           reserved24A;
    /* 0x24C */ BtlReadyState state;
    /* 0x250 */ s16           phase;
    /* 0x252 */ s16           timer;
    /* 0x254 */ s32           speaks; // whether the partner calls out a line
    /* 0x258 */ s32           running;
} BtlReady;                           // Size: 0x25C

static s32 BtlReady_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlReady = {"Tsk_BtlReady", BtlReady_RunTask, sizeof(BtlReady)};

static void BtlReady_StateSlideIn(BtlReady* self);
static void BtlReady_StateWait(BtlReady* self);
static void BtlReady_StateSlideOut(BtlReady* self);

/// The animations of the banner sprites: the first two are the frame and the "READY" text, the rest the battle numbers.
static const BattleSpriteAnim BtlReady_Anims[18] = {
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
    {1, 3, 2, 11},
    {1, 3, 2, 12},
    {1, 3, 2, 13},
    {1, 3, 2, 14},
    {1, 3, 2, 15},
    {1, 3, 2, 16},
    {1, 3, 2, 17},
};

static void BtlReady_SetState(BtlReady* self, BtlReadyState state) {
    self->state = state;
    self->timer = 0;
    self->phase = 0;
}

/// Loads sprite `index` of the banner table on screen `engine`, reserving `charTiles` 32-byte units of char VRAM.
// Nonmatching: load order
static void BtlReady_LoadSprite(s32 engine, BattleSprite* sprite, u16 index, u16 charTiles) {
    BattleSpriteAnimation anim;
    u16                   charIndex;
    u16                   animDataIndex;
    u16                   cellIndex;
    s16                   animIndex;

    BtlSprite_InitAnim(&anim.anim, engine, &Iden_BtlJingle);
    anim.anim.bits_10_11 = 1;
    charIndex            = BtlReady_Anims[index].charDataIndex;
    animDataIndex        = BtlReady_Anims[index].animDataIndex;
    cellIndex            = BtlReady_Anims[index].cellDataIndex;
    animIndex            = BtlReady_Anims[index].animIndex;
    anim.anim.unk_1E     = charTiles << 5;
    anim.anim.unk_18     = 2;
    anim.anim.unk_1C     = charIndex;
    anim.anim.packIndex  = 1;
    anim.anim.unk_26     = cellIndex;
    anim.anim.unk_28     = animDataIndex;
    anim.anim.unk_20     = 4;
    anim.anim.animIndex  = animIndex + 1;
    anim.animTable       = BtlReady_Anims;
    BtlSprite_Load(sprite, &anim);
    BtlSprite_SetAnimFromTable(sprite, index, 0);
    BtlSprite_SetSortKey(sprite, 0);
    BtlSprite_SetPriority(sprite, 0);
}

/// The generic line.
static void BtlReady_PlayNekuLine(s32 weak) {
    if (weak) {
        BtlSe_Play(SEIDX_NEKU_BTL_OP_DANGER01);
    } else if (RNG_Next(2)) {
        BtlSe_Play(SEIDX_NEKU_BTL_OP01);
    } else {
        BtlSe_Play(SEIDX_NEKU_BTL_OP03);
    }
}

/// The partner's own line.
static void BtlReady_PlayPartnerLine(s32 weak) {
    s32 line;

    if (weak) {
        switch (gBattle->partnerId) {
            case 0:
                BtlSe_Play(SEIDX_SHIKI_BTL_OP_DANGER01);
                break;
            case 1:
                BtlSe_Play(SEIDX_YOSHUA_BTL_OP_DANGER01);
                break;
            case 2:
                BtlSe_Play(SEIDX_BIITO_BTL_OP_DANGER01);
                break;
        }
    } else {
        line = RNG_Next(2);
        if (gBattle->partnerId == 0) {
            switch (line) {
                case 0:
                    BtlSe_Play(SEIDX_SHIKI_BTL_OP01);
                    break;
                case 1:
                    BtlSe_Play(SEIDX_SHIKI_BTL_OP03);
                    break;
            }
        }
        if (gBattle->partnerId == 1) {
            switch (line) {
                case 0:
                    BtlSe_Play(SEIDX_YOSHUA_BTL_OP01);
                    break;
                case 1:
                    BtlSe_Play(SEIDX_YOSHUA_BTL_OP03);
                    break;
            }
        }
        if (gBattle->partnerId == 2) {
            switch (line) {
                case 0:
                    BtlSe_Play(SEIDX_BIITO_BTL_OP01);
                    break;
                case 1:
                    BtlSe_Play(SEIDX_BIITO_BTL_OP03);
                    break;
            }
        }
    }
}

/// Picks and plays the opening line.
static void BtlReady_PlayLine(void) {
    s32 weak = 0;
    s32 other;

    if (gBattle->teamHp < gBattle->teamMaxHp / 2) {
        weak = 1;
    }
    if (gBattle->partnerId != 0 && gBattle->partnerId != 1 && gBattle->partnerId != 2) {
        other = 1;
    } else {
        other = 0;
    }
    if (other || RNG_Next(2)) {
        BtlReady_PlayNekuLine(weak);
    } else {
        BtlReady_PlayPartnerLine(weak);
    }
}

/// Waits before the banner appears.
static void BtlReady_StateDelay(BtlReady* self) {
    if (self->timer == 0) {
        self->timer = 130;
    }
    self->timer--;
    if (self->timer <= 0) {
        BtlReady_SetState(self, BtlReady_StateSlideIn);
    }
}

/// The banners slide in.
static void BtlReady_StateSlideIn(BtlReady* self) {
    if (self->timer == 0) {
        self->timer = 30;
        if (self->speaks) {
            BtlSe_Play(SEIDX_SE_READY01);
        }
    }
    if (self->timer > 0) {
        func_020265d4(&self->x, I2F(128), (u16)self->timer);
        func_020265d4(&self->subX, I2F(128), self->timer);
        self->timer--;
    }
    if (self->timer <= 0) {
        BtlReady_SetState(self, BtlReady_StateWait);
    }
}

/// The line plays while the banners wait, then the screen fades.
static void BtlReady_StateWait(BtlReady* self) {
    switch (self->phase) {
        case 0:
            if (self->timer == 0) {
                self->timer = 130;
            }
            if (self->speaks && self->timer == 70) {
                BtlReady_PlayLine();
            }
            self->timer--;
            if (self->timer <= 0) {
                EasyFade_FadeBothDisplays(2, 13, FX32_ONE);
                self->phase++;
                self->timer = 0;
            }
            break;
        case 1:
            EasyFade_FadeBothDisplays(0, 0, 2048);
            BtlMgr_SetState(BATTLE_STATE_FIGHT);
            BtlTouch_Clear();
            BtlReady_SetState(self, BtlReady_StateSlideOut);
            break;
    }
}

/// The banners slide out.
static void BtlReady_StateSlideOut(BtlReady* self) {
    if (self->timer == 0) {
        self->timer = 30;
        BtlSe_Play(SEIDX_SE_READY02);
    }
    if (self->timer > 0) {
        func_020265d4(&self->x, I2F(384), (u16)self->timer);
        func_020265d4(&self->subX, -I2F(128), self->timer);
        self->timer--;
    }
    if (self->timer <= 0) {
        self->running = 0;
    }
}

// Nonmatching: instruction reordering
static s32 BtlReady_Init(TaskPool* pool, Task* task, void* args) {
    BtlReady* self = task->data;
    u16       number;

    MI_CpuSet(self, 0, sizeof(*self));
    if (gSaveData.unk_3130 != 3) {
        gBattle->flags |= BATTLE_FLAG_NO_PAUSE;
    }
    number = gBattle->chainIndex + 2;
    BtlReady_LoadSprite(1, &self->sprites[0], 0, 144);
    BtlReady_LoadSprite(0, &self->sprites[3], 0, 144);
    BtlReady_LoadSprite(1, &self->sprites[1], 1, 108);
    BtlReady_LoadSprite(0, &self->sprites[4], 1, 108);
    BtlReady_LoadSprite(1, &self->sprites[2], number, 48);
    BtlReady_LoadSprite(0, &self->sprites[5], number, 48);
    self->x    = -I2F(128);
    self->subX = I2F(384);
    if (gBattle->flags & BATTLE_FLAG_CHAIN) {
        self->y = 80;
    } else {
        self->y = 96;
    }
    self->speaks  = (gBattle->flags & BATTLE_FLAG_SILENT_READY) == 0;
    self->running = 1;
    BtlReady_SetState(self, BtlReady_StateDelay);
    return 1;
}

static s32 BtlReady_Update(TaskPool* pool, Task* task, void* args) {
    BtlReady* self = task->data;

    if (gBattle->flags & (BATTLE_FLAG_SPECIAL | BATTLE_FLAG_FEAT)) {
        return 0;
    }
    if (self->state) {
        self->state(self);
    }
    BtlSprite_Update(&self->sprites[0]);
    BtlSprite_Update(&self->sprites[3]);
    if (gBattle->flags & BATTLE_FLAG_CHAIN) {
        BtlSprite_Update(&self->sprites[1]);
        BtlSprite_Update(&self->sprites[4]);
        BtlSprite_Update(&self->sprites[2]);
        BtlSprite_Update(&self->sprites[5]);
    }
    return self->running;
}

// Nonmatching: regswap
static s32 BtlReady_Render(TaskPool* pool, Task* task, void* args) {
    BtlReady* self = task->data;
    s32       x;
    s32       subX;

    if (self->speaks == 0) {
        return 1;
    }
    subX = F2Ix(self->subX);
    x    = F2Ix(self->x);
    BtlSprite_SetPosition(&self->sprites[3], subX, self->y);
    BtlSprite_Render(&self->sprites[3]);
    if (gBattle->flags & BATTLE_FLAG_CHAIN) {
        BtlSprite_SetPosition(&self->sprites[4], x, self->y);
        BtlSprite_Render(&self->sprites[4]);
        BtlSprite_SetPosition(&self->sprites[5], x, self->y);
        BtlSprite_Render(&self->sprites[5]);
    }
    if (gBattle->partnerId == 3) {
        return 1;
    }
    BtlSprite_SetPosition(&self->sprites[0], x, self->y);
    BtlSprite_Render(&self->sprites[0]);
    if (gBattle->flags & BATTLE_FLAG_CHAIN) {
        BtlSprite_SetPosition(&self->sprites[1], subX, self->y);
        BtlSprite_Render(&self->sprites[1]);
        BtlSprite_SetPosition(&self->sprites[2], subX, self->y);
        BtlSprite_Render(&self->sprites[2]);
    }
    return 1;
}

static s32 BtlReady_Release(TaskPool* pool, Task* task, void* args) {
    BtlReady* self = task->data;

    BtlSprite_Release(&self->sprites[0]);
    BtlSprite_Release(&self->sprites[3]);
    BtlSprite_Release(&self->sprites[1]);
    BtlSprite_Release(&self->sprites[4]);
    BtlSprite_Release(&self->sprites[2]);
    BtlSprite_Release(&self->sprites[5]);
    if (gBattle->state == BATTLE_STATE_FIGHT) {
        gBattle->flags &= ~BATTLE_FLAG_NO_PAUSE;
    }
    return 1;
}

static s32 BtlReady_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlReady_Init,
        .update     = BtlReady_Update,
        .render     = BtlReady_Render,
        .cleanup    = BtlReady_Release,
    };

    return stages.iter[stage](pool, task, args);
}
