#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Partner/Beat.h"
#include "Battle/Tasks/BtlCutIn.h"
#include "Battle/Tasks/BtlFeat.h"
#include "Engine/EasyTask.h"
#include "Engine/File/DatMgr.h"
#include "FixedPoint.h"
#include <nitro/fx.h>
#include <nitro/mi/cpumem.h>

extern u16 _dfix(f64 x);

/// Rounds a double to a 12-bit fixed point value.
#define ROUND_FX(value) (_dfix((value) > 0 ? (f64)((value) * 0x1000) + 0.5 : (f64)((value) * 0x1000) - 0.5))

/// Straight flight path of one shard: a start point and an end point in whole pixels,
/// plus the sprite facing to use.
typedef struct BtlFeat21_Multi_Path {
    /* 0x00 */ s32 startX;
    /* 0x04 */ s32 startY;
    /* 0x08 */ s32 endX;
    /* 0x0C */ s32 endY;
    /* 0x10 */ s32 flip;
} BtlFeat21_Multi_Path; // Size: 0x14

/// The part of the task data that Init copies over from the creation args.
typedef struct BtlFeat21_Multi_State {
    /* 0x000 */ BattleSprite sprite; // small shard, loaded directly from a pack entry
    /* 0x060 */ u8           unk_060[0xC0 - 0x060];
    /* 0x0C0 */ fx32         posX;   // fx32
    /* 0x0C4 */ fx32         posY;   // fx32
    /* 0x0C8 */ fx32         velX;   // fx32 per-frame step
    /* 0x0CC */ fx32         velY;
    /* 0x0D0 */ u8           unk_0D0[0xD8 - 0x0D0];
    /* 0x0D8 */ s32          unk_0D8;
    /* 0x0DC */ fx32         speed; // initial speed, drives the per-step timer
    /* 0x0E0 */ s32          flip;
    /* 0x0E4 */ u16          animIndex;
    /* 0x0E6 */ u16          animIndex2;
} BtlFeat21_Multi_State; // Size: 0xE8

typedef struct BtlFeat21_Multi_Args {
    /* 0x000 */ s32                   screen;
    /* 0x004 */ BtlFeat21_Multi_State state;
} BtlFeat21_Multi_Args; // Size: 0xEC

/// One shard of the second fusion's volley: two sprites (a small direct-loaded one and a
/// table-driven trail) flying along a straight path.
typedef struct BtlFeat21_Multi {
    /* 0x000 */ s32 (**stateTable)(struct BtlFeat21_Multi*);
    /* 0x004 */ s32                   screen;
    /* 0x008 */ BtlFeat21_Multi_State state;
    /* 0x0F0 */ BattleSprite          sprite2;
    /* 0x150 */ u8                    unk_150[0x1B0 - 0x150];
    /* 0x1B0 */ fx32                  lastPosX;
    /* 0x1B4 */ fx32                  lastPosY;
    /* 0x1B8 */ u8                    unk_1B8[0x1D8 - 0x1B8];
    /* 0x1D8 */ u16                   timer;
    /* 0x1DA */ s16                   stateIndex;
    /* 0x1DC */ u8                    unk_1DC[0x1E4 - 0x1DC];
    /* 0x1E4 */ fx32                  curSpeed;
    /* 0x1E8 */ fx32                  speedStep;
    /* 0x1EC */ u8                    unk_1EC[0x1F0 - 0x1EC];
    /* 0x1F0 */ u16                   unk_1F0;
    /* 0x1F2 */ u16                   unk_1F2;
    /* 0x1F4 */ u16                   unk_1F4;
    /* 0x1F6 */ u8                    unk_1F6[0x1F8 - 0x1F6];
} BtlFeat21_Multi; // Size: 0x1F8

static s32 BtlFeat21_Multi_End(BtlFeat21_Multi* multi);
static s32 BtlFeat21_Multi_Start(BtlFeat21_Multi* multi);
static s32 BtlFeat21_Multi_Fly(BtlFeat21_Multi* multi);
static s32 BtlFeat21_Multi_StartCoast(BtlFeat21_Multi* multi);
static s32 BtlFeat21_Multi_Coast(BtlFeat21_Multi* multi);
static s32 BtlFeat21_Multi_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

/// Shard sprites by spawn row (0 or 1) and screen, indexed by spawn column.
static const BattleSpriteAnim BtlFeat21_Multi_AnimSubRow1[4] = {
    { 6,  8,  7, 0},
    { 6,  8,  7, 1},
    {14, 16, 15, 0},
    {14, 16, 15, 1},
};

static const BattleSpriteAnim BtlFeat21_Multi_AnimMainRow0[4] = {
    { 3,  5,  4, 0},
    { 3,  5,  4, 1},
    {11, 13, 12, 0},
    {11, 13, 12, 2},
};

static const BattleSpriteAnim BtlFeat21_Multi_AnimMainRow1[4] = {
    { 6,  8,  7, 0},
    { 6,  8,  7, 1},
    {14, 16, 15, 0},
    {14, 16, 15, 1},
};

static const BattleSpriteAnim BtlFeat21_Multi_AnimSubRow0[4] = {
    { 3,  5,  4, 0},
    { 3,  5,  4, 1},
    {11, 13, 12, 0},
    {11, 13, 12, 1},
};

/// [row][column] flight paths, in pixels.
static const BtlFeat21_Multi_Path BtlFeat21_Multi_PathsSub[2][2] = {
    {{160, 0, 64, 192, 0}, {256, 48, 0, 112, 0}},
    {{92, 0, 140, 192, 0}, {256, 190, 0, 56, 0}},
};

static const BtlFeat21_Multi_Path BtlFeat21_Multi_PathsMain[2][2] = {
    {{224, 0, 128, 192, 0}, {0, 164, 256, 96, 1}},
    { {51, 0, 100, 192, 0}, {256, 143, 0, 19, 0}},
};

static const TaskHandle Tsk_BtlFeat21_Multi = {"Tsk_BtlFeat21_Multi", BtlFeat21_Multi_RunTask, sizeof(BtlFeat21_Multi)};

/// State steps: 0 = keep running, 1 = end the task, 2 = run the next state this frame.
static s32 (*BtlFeat21_Multi_StatesSub[5])(BtlFeat21_Multi*) = {
    BtlFeat21_Multi_Start, BtlFeat21_Multi_Fly, BtlFeat21_Multi_StartCoast, BtlFeat21_Multi_Coast, BtlFeat21_Multi_End,
};

static s32 (*BtlFeat21_Multi_StatesMain[5])(BtlFeat21_Multi*) = {
    BtlFeat21_Multi_Start, BtlFeat21_Multi_Fly, BtlFeat21_Multi_StartCoast, BtlFeat21_Multi_Coast, BtlFeat21_Multi_End,
};

static void BtlFeat21_Multi_NextState(BtlFeat21_Multi* multi) {
    multi->stateIndex++;
    multi->unk_1F0 = 0;
    multi->unk_1F2 = 0;
    multi->unk_1F4 = 0;
}

static void BtlFeat21_Multi_SetStates(BtlFeat21_Multi* multi, s32 (**table)(BtlFeat21_Multi*)) {
    multi->stateTable = table;
}

static s32 BtlFeat21_Multi_End(BtlFeat21_Multi* multi) {
    return 1;
}

static s32 BtlFeat21_Multi_Start(BtlFeat21_Multi* multi) {
    multi->timer         = 50 - F2I(multi->state.speed);
    multi->state.unk_0D8 = I2F(16);
    multi->curSpeed      = multi->state.speed;
    multi->speedStep     = 0x19A;
    BtlFeat21_Multi_NextState(multi);
    return 2;
}

static s32 BtlFeat21_Multi_Fly(BtlFeat21_Multi* multi) {
    s32 stepX = FX_Mul(multi->state.velX, multi->curSpeed);
    s32 stepY = FX_Mul(multi->state.velY, multi->curSpeed);

    multi->state.posX += stepX;
    multi->state.posY += stepY;
    multi->curSpeed += multi->speedStep;
    if (multi->timer == 0) {
        BtlFeat21_Multi_NextState(multi);
    }
    multi->timer--;
    return 0;
}

static s32 BtlFeat21_Multi_StartCoast(BtlFeat21_Multi* multi) {
    multi->timer = 15;
    BtlFeat21_Multi_NextState(multi);
    return 2;
}

static s32 BtlFeat21_Multi_Coast(BtlFeat21_Multi* multi) {
    multi->state.posX += FX_Mul(multi->state.velX, multi->curSpeed);
    multi->state.posY += FX_Mul(multi->state.velY, multi->curSpeed);
    if (multi->timer != 0) {
        multi->timer--;
    } else {
        BtlFeat21_Multi_NextState(multi);
    }
    return 0;
}

// Nonmatching: register allocation
static s32 BtlFeat21_Multi_Init(TaskPool* pool, Task* task, void* args) {
    BtlFeat21_Multi*        multi     = task->data;
    BtlFeat21_Multi_Args*   multiArgs = args;
    const BattleSpriteAnim* entries =
        multiArgs->screen == DISPLAY_MAIN ? BtlFeat21_Multi_AnimMainRow0 : BtlFeat21_Multi_AnimSubRow0;
    const BattleSpriteAnim* entries2 =
        multiArgs->screen == DISPLAY_MAIN ? BtlFeat21_Multi_AnimMainRow1 : BtlFeat21_Multi_AnimSubRow1;

    MI_CpuSet(multi, 0, sizeof(BtlFeat21_Multi));
    multi->screen = multiArgs->screen;
    multi->state  = multiArgs->state;

    u16 index = multiArgs->state.animIndex2;

    if (multiArgs->state.animIndex == 0) {
        BtlSprite_LoadDirect(multi->screen, &multi->state.sprite, &Iden_BtlSpecialBito, entries[index].charDataIndex,
                             entries[index].animDataIndex, entries[index].cellDataIndex, 1, (u16)entries[index].animIndex);
        BtlSprite_SetAnim(&multi->state.sprite, (u16)entries[index].animIndex, 0);
    } else {
        BtlSprite_LoadDirect(multi->screen, &multi->state.sprite, &Iden_BtlSpecialBito, entries2[index].charDataIndex,
                             entries2[index].animDataIndex, entries2[index].cellDataIndex, 2, (u16)entries2[index].animIndex);
        BtlSprite_SetAnim(&multi->state.sprite, (u16)entries2[index].animIndex, 0);
    }
    BtlSprite_SetFlip(&multi->state.sprite, multiArgs->state.flip);

    if (multiArgs->state.animIndex == 0) {
        BtlSprite_LoadFromTable(multi->screen, &multi->sprite2, &Iden_BtlSpecialBito, entries,
                                (u16)(multiArgs->state.animIndex2 + 2), 9, 156);
    } else {
        BtlSprite_LoadFromTable(multi->screen, &multi->sprite2, &Iden_BtlSpecialBito, entries2,
                                (u16)(multiArgs->state.animIndex2 + 2), 10, 156);
    }
    BtlSprite_SetAnimFromTable(&multi->sprite2, (u16)(multiArgs->state.animIndex2 + 2), 0);
    BtlSprite_SetFlip(&multi->sprite2, FALSE);

    if (multi->screen == DISPLAY_MAIN) {
        BtlFeat21_Multi_SetStates(multi, BtlFeat21_Multi_StatesMain);
    } else {
        BtlFeat21_Multi_SetStates(multi, BtlFeat21_Multi_StatesSub);
    }
    return 1;
}

static s32 BtlFeat21_Multi_Update(TaskPool* pool, Task* task, void* args) {
    BtlFeat21_Multi* multi = task->data;
    s32              result;

    if (multi->stateTable[multi->stateIndex] == NULL) {
        return 0;
    }
    do {
        result = multi->stateTable[multi->stateIndex](multi);
    } while (result == 2);
    if (result == 1) {
        return 0;
    }
    BtlSprite_Update(&multi->state.sprite);
    BtlSprite_Update(&multi->sprite2);
    return BtlActSp00_Released == 1 ? 0 : 1;
}

static s32 BtlFeat21_Multi_Render(TaskPool* pool, Task* task, void* args) {
    BtlFeat21_Multi* multi = task->data;
    s32              posX;
    s32              posY;

    multi->lastPosX = multi->state.posX;
    multi->lastPosY = multi->state.posY;
    posX            = (s16)F2I(multi->state.posX);
    posY            = (s16)F2I(multi->state.posY);

    BtlSprite_SetPosition(&multi->sprite2, posX, posY);
    BtlSprite_SetSortKey(&multi->sprite2, 2);
    BtlSprite_Render(&multi->sprite2);

    BtlSprite_SetPosition(&multi->state.sprite, posX, posY);
    BtlSprite_SetSortKey(&multi->state.sprite, 3);
    BtlSprite_Render(&multi->state.sprite);
    return 1;
}

static s32 BtlFeat21_Multi_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlFeat21_Multi* multi = task->data;

    BtlSprite_Release(&multi->state.sprite);
    BtlSprite_Release(&multi->sprite2);
    return 0;
}

static s32 BtlFeat21_Multi_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages stages = {
        .initialize = BtlFeat21_Multi_Init,
        .update     = BtlFeat21_Multi_Update,
        .render     = BtlFeat21_Multi_Render,
        .cleanup    = BtlFeat21_Multi_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}

/// Spawns one shard: picks the flight path for `row`/`column`, turns it into a position,
/// a normalised direction and a speed, then hands the pre-filled state to a new task.
void BtlFeat21_Multi_CreateTask(u16 screen, u16 row, u16 column, u16 frame) {
    BtlFeat21_Multi_Args args;
    BtlFeat21_Multi_Path pathsSub[2][2];
    BtlFeat21_Multi_Path pathsMain[2][2];
    fx32                 dx;
    fx32                 dy;
    fx32                 length;

    pathsSub  = BtlFeat21_Multi_PathsSub;
    pathsMain = BtlFeat21_Multi_PathsMain;

    args.screen = screen;
    if (screen == DISPLAY_MAIN) {
        args.state.posX = I2F(pathsMain[row][column].startX);
        args.state.posY = I2F(pathsMain[row][column].startY);
        args.state.flip = pathsMain[row][column].flip;
        dx              = (pathsMain[row][column].endX - pathsMain[row][column].startX) * FX32_ONE;
        dy              = (pathsMain[row][column].endY - pathsMain[row][column].startY) * FX32_ONE;
    } else {
        args.state.posX = I2F(pathsSub[row][column].startX);
        args.state.posY = I2F(pathsSub[row][column].startY);
        args.state.flip = pathsSub[row][column].flip;
        dx              = (pathsSub[row][column].endX - pathsSub[row][column].startX) * FX32_ONE;
        dy              = (pathsSub[row][column].endY - pathsSub[row][column].startY) * FX32_ONE;
    }

    length          = FX_Sqrt(FX_Mul(dx, dx) + FX_Mul(dy, dy));
    args.state.velX = FX_Divide(dx, length);
    args.state.velY = FX_Divide(dy, length);

    args.state.animIndex  = row;
    args.state.animIndex2 = column;
    args.state.posX += -args.state.velX * 20;
    args.state.posY += -args.state.velY * 20;
    args.state.speed = ROUND_FX(frame * 0.9) + I2F(5);

    EasyTask_CreateTask(&gBattle->specialPool, &Tsk_BtlFeat21_Multi, NULL, 0, NULL, &args);
}
