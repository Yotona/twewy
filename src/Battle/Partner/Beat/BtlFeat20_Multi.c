#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Partner/Beat.h"
#include "Battle/Tasks/BtlCutIn.h"
#include "Battle/Tasks/BtlEff.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "Engine/Resources/TexVram.h"
#include "FixedPoint.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlFeat20_Multi BtlFeat20_Multi;

/// One of the two sprites of a dashing partner: the primary sprite and a secondary one
/// that is drawn on top while the dash ends. Both share the same motion values.
typedef struct BtlFeat20_Multi_Sprite {
    /* 0x00 */ BattleSprite sprite;
    /* 0x60 */ u8           unk_060[0xC0 - 0x60];
    /* 0xC0 */ s32          updateSubAnimation; // set while the secondary sprite's animation still has to run
    /* 0xC4 */ s32          x;
    /* 0xC8 */ s32          y;
    /* 0xCC */ s32          z;
    /* 0xD0 */ s32          scaleX;
    /* 0xD4 */ s32          scaleY;
    /* 0xD8 */ s32          unk_D8;
    /* 0xDC */ s32          flip;
    /* 0xE0 */ u16          animIndex;
    /* 0xE2 */ u16          unk_E2;
} BtlFeat20_Multi_Sprite; // Size: 0xE4

typedef struct BtlFeat20_Multi {
    /* 0x000 */ s32 (**callbacks)(BtlFeat20_Multi*);
    /* 0x004 */ s32                    engine;        // engine, 0 = main screen
    /* 0x008 */ BtlFeat20_Multi_Sprite screens[2];
    /* 0x1D0 */ s32                    drawSubSprite; // keeps the secondary sprite drawn until it stops animating
    /* 0x1D4 */ u16                    timer;
    /* 0x1D6 */ s16                    state;         // index into `callbacks`
    /* 0x1D8 */ u8                     unk_1D8[0x1EC - 0x1D8];
    /* 0x1EC */ u16                    unk_1EC;
    /* 0x1EE */ u16                    unk_1EE;
    /* 0x1F0 */ u16                    unk_1F0;
    /* 0x1F2 */ u8                     unk_1F2[0x1F4 - 0x1F2];
} BtlFeat20_Multi; // Size: 0x1F4

typedef struct BtlFeat20_Multi_Args {
    /* 0x00 */ s32 engine; // engine, 0 = main screen
    /* 0x04 */ u8  unk_04[0xCC - 0x04];
    /* 0xCC */ s32 x;
    /* 0xD0 */ s32 y;
    /* 0xD4 */ s32 z;
    /* 0xD8 */ u8  unk_D8[0xE4 - 0xD8];
    /* 0xE4 */ s32 flip;
    /* 0xE8 */ u16 animIndex;
} BtlFeat20_Multi_Args;

static s32 BtlFeat20_Multi_End(BtlFeat20_Multi* multi);
static s32 BtlFeat20_Multi_Start(BtlFeat20_Multi* multi);
static s32 BtlFeat20_Multi_Wait(BtlFeat20_Multi* multi);
static s32 BtlFeat20_Multi_StartDash(BtlFeat20_Multi* multi);
static s32 BtlFeat20_Multi_Dash(BtlFeat20_Multi* multi);
static s32 BtlFeat20_Multi_StartSplash(BtlFeat20_Multi* multi);
static s32 BtlFeat20_Multi_Splash(BtlFeat20_Multi* multi);
static s32 BtlFeat20_Multi_StartVanish(BtlFeat20_Multi* multi);
static s32 BtlFeat20_Multi_Vanish(BtlFeat20_Multi* multi);
static s32 BtlFeat20_Multi_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

/// Secondary sprite, by animation index.
static const BattleSpriteAnim BtlFeat20_Multi_AnimSecondary[4] = {
    {62, 64, 63, 0},
    {68, 70, 69, 0},
    {32, 34, 33, 0},
    {38, 40, 39, 0},
};

/// Primary sprite, by animation index: 0-1 are the player's, 2-3 the partner's.
static const BattleSpriteAnim BtlFeat20_Multi_AnimPrimary[4] = {
    {28, 30, 29, 1},
    {34, 36, 35, 0},
    {13, 15, 14, 1},
    {19, 21, 20, 0},
};

static const TaskHandle Tsk_BtlFeat20_Multi = {"Tsk_BtlFeat20_Multi", BtlFeat20_Multi_RunTask, sizeof(BtlFeat20_Multi)};

/// State steps: 0 = keep running, 1 = end the task, 2 = run the next state this frame.
static s32 (*BtlFeat20_Multi_StatesMain[])(BtlFeat20_Multi*) = {
    BtlFeat20_Multi_Start,       BtlFeat20_Multi_Wait,        BtlFeat20_Multi_StartDash,
    BtlFeat20_Multi_Dash,        BtlFeat20_Multi_StartSplash, BtlFeat20_Multi_Splash,
    BtlFeat20_Multi_StartVanish, BtlFeat20_Multi_Vanish,      BtlFeat20_Multi_End,
};

/// Same steps as BtlFeat20_Multi_StatesMain, used on the sub screen.
static s32 (*BtlFeat20_Multi_StatesSub[])(BtlFeat20_Multi*) = {
    BtlFeat20_Multi_Start,       BtlFeat20_Multi_Wait,        BtlFeat20_Multi_StartDash,
    BtlFeat20_Multi_Dash,        BtlFeat20_Multi_StartSplash, BtlFeat20_Multi_Splash,
    BtlFeat20_Multi_StartVanish, BtlFeat20_Multi_Vanish,      BtlFeat20_Multi_End,
};

static void BtlFeat20_Multi_NextState(BtlFeat20_Multi* multi) {
    multi->state++;
    multi->unk_1EC = 0;
    multi->unk_1EE = 0;
    multi->unk_1F0 = 0;
}

static void BtlFeat20_Multi_SetStates(BtlFeat20_Multi* multi, s32 (**callbacks)(BtlFeat20_Multi*)) {
    multi->callbacks = callbacks;
}

static s32 BtlFeat20_Multi_End(BtlFeat20_Multi* multi) {
    return 1;
}

static s32 BtlFeat20_Multi_Start(BtlFeat20_Multi* multi) {
    multi->timer                         = 0;
    multi->screens[0].unk_D8             = I2F(16);
    multi->screens[0].scaleX             = FX32_ONE;
    multi->screens[0].scaleY             = FX32_ONE;
    multi->screens[0].updateSubAnimation = 0;
    BtlFeat20_Multi_NextState(multi);
    return 2;
}

static s32 BtlFeat20_Multi_Wait(BtlFeat20_Multi* multi) {
    if (multi->timer == 0) {
        BtlFeat20_Multi_NextState(multi);
    }
    return 0;
}

static s32 BtlFeat20_Multi_StartDash(BtlFeat20_Multi* multi) {
    multi->timer             = RNG_Next(10) + 5;
    multi->screens[0].scaleX = FX32_ONE;
    multi->screens[0].scaleY = 0x19A;
    BtlFeat20_Multi_NextState(multi);
    return 2;
}

/// Dashes across the screen while the sprite springs back to full size; the secondary
/// sprite appears four frames before the end.
static s32 BtlFeat20_Multi_Dash(BtlFeat20_Multi* multi) {
    func_02026590(&multi->screens[0].scaleX, FX32_ONE, multi->timer);
    func_02026590(&multi->screens[0].scaleY, FX32_ONE, multi->timer);
    if (multi->screens[0].flip) {
        multi->screens[0].x += I2F(16);
    } else {
        multi->screens[0].x -= I2F(16);
    }
    multi->timer--;
    if (multi->timer == 4) {
        multi->screens[0].updateSubAnimation = TRUE;
        multi->drawSubSprite                 = TRUE;
    }
    if (multi->timer == 0) {
        BtlFeat20_Multi_NextState(multi);
    }
    return 0;
}

static s32 BtlFeat20_Multi_StartSplash(BtlFeat20_Multi* multi) {
    multi->timer = 8;
    BtlFeat20_Multi_NextState(multi);
    return 2;
}

/// Splashes once, in front of the sprite, three frames into the state.
static s32 BtlFeat20_Multi_Splash(BtlFeat20_Multi* multi) {
    s32 offset;
    s32 x;
    s32 y;

    multi->timer--;
    if (multi->timer == 5) {
        u32 screen = multi->screens[0].sprite.sprite.bits_0_1;
        offset     = multi->screens[0].flip ? I2F(32) : -I2F(32);
        x          = multi->screens[0].x + offset;
        y          = multi->screens[0].y - I2F(10);
        if (screen == DISPLAY_MAIN) {
            BtlEff_Splash_Spawn(2, x, y, multi->screens[0].z, 4, 1);
        } else {
            BtlEff_Splash_Spawn(1, x, y, multi->screens[0].z, 4, 1);
        }
    }
    if (multi->timer == 0) {
        BtlFeat20_Multi_NextState(multi);
    }
    return 0;
}

static s32 BtlFeat20_Multi_StartVanish(BtlFeat20_Multi* multi) {
    multi->timer         = 9;
    multi->drawSubSprite = FALSE;
    BtlFeat20_Multi_NextState(multi);
    return 2;
}

static s32 BtlFeat20_Multi_Vanish(BtlFeat20_Multi* multi) {
    func_02026590(&multi->screens[0].unk_D8, 0, multi->timer);
    func_02026590(&multi->screens[0].scaleX, 0x19A, multi->timer);
    func_02026590(&multi->screens[0].scaleY, I2F(2), multi->timer);
    multi->timer--;
    if (multi->timer == 0) {
        BtlFeat20_Multi_NextState(multi);
    }
    return 0;
}

static s32 BtlFeat20_Multi_Init(TaskPool* pool, Task* task, void* args) {
    BtlFeat20_Multi*      multi     = task->data;
    BtlFeat20_Multi_Args* multiArgs = args;

    MI_CpuSet(multi, 0, sizeof(BtlFeat20_Multi));

    multi->engine               = multiArgs->engine;
    multi->screens[0].animIndex = multiArgs->animIndex;
    multi->screens[0].x         = multiArgs->x;
    multi->screens[0].y         = multiArgs->y;
    multi->screens[0].z         = multiArgs->z;
    multi->screens[0].flip      = multiArgs->flip;
    multi->screens[0].scaleX    = FX32_ONE;
    multi->screens[0].scaleY    = 0;
    multi->screens[1]           = multi->screens[0];

    if (multiArgs->animIndex < 2) {
        BtlSprite_LoadFromTable(multiArgs->engine, &multi->screens[0].sprite, &Iden_BtlPly00, BtlFeat20_Multi_AnimPrimary,
                                multiArgs->animIndex, 58, 80);
        BtlSprite_LoadFromTable(multiArgs->engine, &multi->screens[1].sprite, &Iden_BtlPly00, BtlFeat20_Multi_AnimSecondary,
                                multi->screens[1].animIndex, 58, 80);
    } else {
        BtlSprite_LoadFromTable(multiArgs->engine, &multi->screens[0].sprite, &Iden_BtlPly03, BtlFeat20_Multi_AnimPrimary,
                                multiArgs->animIndex, 31, 80);
        BtlSprite_LoadFromTable(multiArgs->engine, &multi->screens[1].sprite, &Iden_BtlPly03, BtlFeat20_Multi_AnimSecondary,
                                multi->screens[1].animIndex, 31, 80);
    }

    BtlSprite_SetAnimFromTable(&multi->screens[0].sprite, multiArgs->animIndex, 1);
    BtlSprite_SetFlip(&multi->screens[0].sprite, multiArgs->flip);
    BtlSprite_SetAnimFromTable(&multi->screens[1].sprite, multi->screens[1].animIndex, 1);
    BtlSprite_SetFlip(&multi->screens[1].sprite, multi->screens[1].flip);
    BtlSprite_Update(&multi->screens[1].sprite);
    BtlSprite_Update(&multi->screens[0].sprite);
    multi->screens[0].updateSubAnimation = FALSE;
    multi->drawSubSprite                 = FALSE;
    if (multi->engine == DISPLAY_MAIN) {
        BtlFeat20_Multi_SetStates(multi, BtlFeat20_Multi_StatesMain);
    } else {
        BtlFeat20_Multi_SetStates(multi, BtlFeat20_Multi_StatesSub);
    }
    return 1;
}

static s32 BtlFeat20_Multi_Update(TaskPool* pool, Task* task, void* args) {
    BtlFeat20_Multi* multi = task->data;
    s32              result;

    if (multi->callbacks[multi->state] == NULL) {
        return 0;
    }
    do {
        result = multi->callbacks[multi->state](multi);
    } while (result == 2);
    if (result == 1) {
        return 0;
    }
    if (multi->screens[0].updateSubAnimation) {
        BtlSprite_Update(&multi->screens[1].sprite);
        BtlSprite_Update(&multi->screens[1].sprite);
        BtlSprite_Update(&multi->screens[0].sprite);
        BtlSprite_Update(&multi->screens[0].sprite);
    }
    if (BtlActSp00_Released == 1) {
        return 0;
    }
    return 1;
}

// Nonmatching: instruction scheduling
static s32 BtlFeat20_Multi_Render(TaskPool* pool, Task* task, void* args) {
    BtlFeat20_Multi*        multi     = task->data;
    BtlFeat20_Multi_Sprite* primary   = &multi->screens[0];
    BtlFeat20_Multi_Sprite* secondary = &multi->screens[1];
    fx32                    lift;
    s32                     posX;
    s32                     posY;

    // The sprite rises as it shrinks.
    lift = (fx32)(((FX32_ONE / 2) + (s64)(FX32_ONE - primary->scaleY) * (16 * FX32_ONE)) >> FX32_SHIFT);
    if (primary->sprite.sprite.bits_0_1 == DISPLAY_MAIN) {
        posX = BtlStage_ToScreenX(DISPLAY_MAIN, primary->x);
        posY = BtlStage_ToScreenY(DISPLAY_MAIN, primary->y, primary->z);
    } else {
        posX = BtlStage_ToScreenX(DISPLAY_SUB, primary->x);
        posY = BtlStage_ToScreenY(DISPLAY_SUB, primary->y, primary->z);
    }
    posY = (s16)(posY - (lift >> FX32_SHIFT));

    BtlSprite_SetPosition(&secondary->sprite, posX, posY);
    BtlSprite_SetPosition(&primary->sprite, posX, posY);
    BtlSprite_SetAffineTransform(&secondary->sprite, 0, primary->scaleX, primary->scaleY, 1);
    BtlSprite_SetAffineTransform(&primary->sprite, 0, primary->scaleX, primary->scaleY, 1);
    BtlSprite_SetSortKey(&secondary->sprite, 0x7FFFFFFF - primary->y);
    BtlSprite_SetSortKey(&primary->sprite, 0x7FFFFFFF - primary->y);
    if (multi->drawSubSprite) {
        if (SpriteMgr_IsAnimationFinished(&secondary->sprite.sprite) == FALSE) {
            BtlSprite_Render(&secondary->sprite);
        }
    }
    BtlSprite_Render(&primary->sprite);
    return 1;
}

static s32 BtlFeat20_Multi_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlFeat20_Multi* multi = task->data;

    BtlSprite_Release(&multi->screens[1].sprite);
    BtlSprite_Release(&multi->screens[0].sprite);
    return 0;
}

static s32 BtlFeat20_Multi_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages stages = {
        .initialize = BtlFeat20_Multi_Init,
        .update     = BtlFeat20_Multi_Update,
        .render     = BtlFeat20_Multi_Render,
        .cleanup    = BtlFeat20_Multi_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}

void BtlFeat20_Multi_CreateTask(s32 engine, u16 animIndex, s32 x, s32 y, s32 z, s32 flip) {
    BtlFeat20_Multi_Args args;

    args.engine    = engine;
    args.animIndex = animIndex;
    args.x         = x;
    args.y         = y;
    args.z         = z;
    args.flip      = flip;
    EasyTask_CreateTask(&gBattle->specialPool, &Tsk_BtlFeat20_Multi, NULL, 0, NULL, &args);
}
