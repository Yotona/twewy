#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Tasks/BtlPop.h"
#include "Engine/Resources/TexVram.h"
#include "FixedPoint.h"
#include "SpriteMgr.h"

#include <nitro/mi/cpumem.h>

typedef struct BtlPop_Rate {
    /* 0x00 */ BattleSprite sprite;       // hundreds digit
    /* 0x60 */ BattleSprite tensSprite;   // tens digit
    /* 0xC0 */ s32          hundredsAnim; // hundreds digit animation, also the tens digit's x offset in half-pixels
    /* 0xC4 */ BOOL         isTensVisible;
    /* 0xC8 */ s32          x;            // world position the popup tracks
    /* 0xCC */ s32          y;
    /* 0xD0 */ s32          z;            // display Z, eased towards `targetZ`
    /* 0xD4 */ s32          targetZ;
    /* 0xD8 */ s16          timer;        // Z-slide timer; the popup ends below -30
    /* 0xDA */ s16          rate;         // rate displayed by this popup
    /* 0xDC */ BOOL         isActive;
} BtlPop_Rate;                            // Size: 0xE0

typedef struct BtlPop_RateArgs {
    /* 0x00 */ volatile s32 engine; // display engine of the popup
    /* 0x04 */ s32          x;
    /* 0x08 */ s32          y;
    /* 0x0C */ s32          z;
    /* 0x10 */ s16          rate;
} BtlPop_RateArgs; // Size: 0x14

static s32 BtlPop_Rate_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlPop_Rate = {"Tsk_BtlPop_Rate", BtlPop_Rate_RunTask, sizeof(BtlPop_Rate)};

/// Animation table of the rate digits: every entry shares the same char, palette and
/// frame indices and only varies the animation index.
static const BattleSpriteAnim BtlPop_Rate_DigitAnims[14] = {
    {10, 12, 11,  0},
    {10, 12, 11,  1},
    {10, 12, 11,  2},
    {10, 12, 11,  3},
    {10, 12, 11,  4},
    {10, 12, 11,  5},
    {10, 12, 11,  6},
    {10, 12, 11,  7},
    {10, 12, 11,  8},
    {10, 12, 11,  9},
    {10, 12, 11, 10},
    {10, 12, 11, 11},
    {10, 12, 11, 12},
    {10, 12, 11, 13},
};

/// Splits a rate into its hundreds and tens digit.
static void BtlPop_Rate_SplitDigits(s32* digits, s32 value) {
    digits[1] = value / 100;
    value %= 100;
    digits[0] = value / 10;
}

/// Selects the hundreds/tens digit animations and stores the horizontal offset between
/// the two digit sprites.
static void BtlPop_Rate_SetDigits(BtlPop_Rate* rate, s32 value) {
    s32 digits[2];

    BtlPop_Rate_SplitDigits(digits, value);
    rate->hundredsAnim  = digits[1] - 2;
    rate->isTensVisible = digits[0] != 0;
    BtlSprite_SetAnimFromTable(&rate->sprite, (s16)rate->hundredsAnim, 0);
    BtlSprite_SetAnimFromTable(&rate->tensSprite, (s16)(digits[0] + 4), 0);
}

static s32 BtlPop_Rate_Init(TaskPool* pool, Task* task, void* args) {
    BtlPop_Rate*     rate   = task->data;
    BtlPop_RateArgs* params = args;
    s32              palette;
    s32              z;

    MI_CpuSet(rate, 0, sizeof(*rate));
#ifdef REGION_USA
    rate->rate = params->rate;
#endif
    rate->x             = params->x;
    rate->y             = params->y;
    z                   = params->z;
    rate->z             = z;
    rate->targetZ       = z;
    rate->hundredsAnim  = 2;
    rate->isTensVisible = FALSE;
    rate->timer         = 20;
    rate->isActive      = TRUE;

    if (params->engine == DISPLAY_MAIN) {
        palette = 61;
    } else {
        palette = 63;
    }

    BtlSprite_LoadFromTableNoProto(params->engine, &rate->sprite, &Iden_BtlMenu, BtlPop_Rate_DigitAnims, 0, palette, 36);
    BtlSprite_SetPriority(&rate->sprite, 0);
    BtlSprite_SetSortKey(&rate->sprite, 1);
    BtlSprite_LoadFromTableNoProto(params->engine, &rate->tensSprite, &Iden_BtlMenu, BtlPop_Rate_DigitAnims, 4, palette, 4);
    BtlSprite_SetPriority(&rate->tensSprite, 0);
    BtlSprite_SetSortKey(&rate->tensSprite, 1);
    BtlPop_Rate_SetDigits(rate, params->rate);
    return 1;
}

static s32 BtlPop_Rate_Update(TaskPool* pool, Task* task, void* args) {
    BtlPop_Rate* rate = task->data;

    if (rate->timer > 0) {
        func_020265d4(&rate->z, rate->targetZ - I2F(22), rate->timer);
    }
    rate->timer--;
    if (rate->timer < -30) {
        rate->isActive = FALSE;
    }
    BtlSprite_Update(&rate->sprite);
    BtlSprite_Update(&rate->tensSprite);
    return rate->isActive;
}

static s32 BtlPop_Rate_Render(TaskPool* pool, Task* task, void* args) {
    BtlPop_Rate* rate = task->data;
    s32          posX;
    s32          posY;

    if (rate->sprite.sprite.bits_0_1 == DISPLAY_MAIN) {
        posX = BtlStage_ToScreenX(DISPLAY_MAIN, rate->x);
        posY = BtlStage_ToScreenY(DISPLAY_MAIN, rate->y, rate->z);
    } else {
        posX = BtlStage_ToScreenX(DISPLAY_SUB, rate->x);
        posY = BtlStage_ToScreenY(DISPLAY_SUB, rate->y, rate->z);
    }
    if (posX < 24) {
        posX = 24;
    }
    if (posX > 232) {
        posX = 232;
    }
    BtlSprite_SetPosition(&rate->sprite, posX, posY);
    BtlSprite_Render(&rate->sprite);
    if (rate->isTensVisible) {
        BtlSprite_SetPosition(&rate->tensSprite, (s16)(posX + rate->hundredsAnim * 2), posY);
        BtlSprite_Render(&rate->tensSprite);
    }
    return 1;
}

static s32 BtlPop_Rate_Release(TaskPool* pool, Task* task, void* args) {
    BtlPop_Rate* rate = task->data;

#ifdef REGION_USA
    if (rate->sprite.sprite.bits_0_1 == DISPLAY_MAIN) {
        if (rate->rate == gBattle->shownRateMain) {
            gBattle->shownRateMain = 0;
        }
    } else {
        if (rate->rate == gBattle->shownRateSub) {
            gBattle->shownRateSub = 0;
        }
    }
#endif
    BtlSprite_Release(&rate->sprite);
    BtlSprite_Release(&rate->tensSprite);
    return 1;
}

static s32 BtlPop_Rate_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlPop_Rate_Init,
        .update     = BtlPop_Rate_Update,
        .render     = BtlPop_Rate_Render,
        .cleanup    = BtlPop_Rate_Release,
    };
    if (BtlMgr_IsStageFrozen(stage)) {
        return 1;
    } else {
        return stages.iter[stage](pool, task, args);
    }
}

#ifdef REGION_USA
void BtlPop_Rate_Spawn(s32 engine) {
    BtlPop_RateArgs params;
    s16             rate          = gBattle->auraRate;
    BOOL            isRateChanged = FALSE;

    if (rate >= 200) {
        if (engine == DISPLAY_MAIN) {
            if (gBattle->shownRateMain != rate) {
                isRateChanged          = TRUE;
                params.x               = gBattle->player->position.x;
                params.y               = gBattle->player->position.y;
                params.z               = gBattle->player->position.z - I2F(32);
                gBattle->shownRateMain = gBattle->auraRate;
            }
        } else if (gBattle->shownRateSub != rate) {
            isRateChanged         = TRUE;
            params.x              = gBattle->partner->position.x;
            params.y              = gBattle->partner->position.y;
            params.z              = gBattle->partner->position.z - I2F(32);
            gBattle->shownRateSub = gBattle->auraRate;
        }

        if (isRateChanged) {
            params.engine = engine;
            params.rate   = gBattle->auraRate;
            EasyTask_CreateTask(&gBattle->commonPool, &Tsk_BtlPop_Rate, NULL, 0, NULL, &params);
        }
    }
}
#else
void BtlPop_Rate_Spawn(s32 engine, s16 rate) {
    BtlPop_RateArgs params;

    if (rate >= 200) {
        params.engine = engine;
        params.rate   = rate;
        if (engine == DISPLAY_MAIN) {
            params.x = gBattle->player->position.x;
            params.y = gBattle->player->position.y;
            params.z = gBattle->player->position.z - I2F(32);
        } else {
            params.x = gBattle->partner->position.x;
            params.y = gBattle->partner->position.y;
            params.z = gBattle->partner->position.z - I2F(32);
        }
        EasyTask_CreateTask(&gBattle->commonPool, &Tsk_BtlPop_Rate, NULL, 0, NULL, &params);
    }
}
#endif
