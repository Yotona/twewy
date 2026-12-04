#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Tasks/BtlFeat.h"
#include "Engine/EasyTask.h"
#include "Engine/File/DatMgr.h"
#include <nitro/fx.h>
#include <nitro/mi/cpumem.h>

extern BinIdentifier Iden_BtlSpecialBito;
extern s32           BtlActSp00_Released;

extern u16 _dfix(f64 x);

/// Rounds a double to a 12-bit fixed point value (repo-wide rounding idiom).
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

/// Values `BtlFeat21_Multi_Init` block-copies from the creation args into the task data
/// (task data offset 0x08 onwards).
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

/// Sub-task of psych feat 21: one shard of the burst, with two sprites (a small direct-loaded
/// one and a table-driven trail) flying along a straight path.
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

s32 func_ov006_020ed58c(TaskPool* pool, Task* task, void* args);
s32 func_ov006_020ed79c(TaskPool* pool, Task* task, void* args);
s32 func_ov006_020ed814(TaskPool* pool, Task* task, void* args);
s32 func_ov006_020ed894(TaskPool* pool, Task* task, void* args);
s32 func_ov006_020ed8b4(TaskPool* pool, Task* task, void* args, s32 stage);

void func_ov006_020ed3f4(BtlFeat21_Multi* multi);
void func_ov006_020ed418(BtlFeat21_Multi* multi, s32 (**table)(BtlFeat21_Multi*));
s32  func_ov006_020ed420(BtlFeat21_Multi* multi);
s32  func_ov006_020ed428(BtlFeat21_Multi* multi);
s32  func_ov006_020ed468(BtlFeat21_Multi* multi);
s32  func_ov006_020ed4f8(BtlFeat21_Multi* multi);
s32  func_ov006_020ed514(BtlFeat21_Multi* multi);

/// Sprite frames for the small shard; index 0 uses the first pair, everything else the second.
const BattleSpriteAnim data_ov006_020f0be0[4] = {
    {0x06, 0x08, 0x07, 0},
    {0x06, 0x08, 0x07, 1},
    {0x0E, 0x10, 0x0F, 0},
    {0x0E, 0x10, 0x0F, 1},
};

const BattleSpriteAnim data_ov006_020f0c00[4] = {
    {0x03, 0x05, 0x04, 0},
    {0x03, 0x05, 0x04, 1},
    {0x0B, 0x0D, 0x0C, 0},
    {0x0B, 0x0D, 0x0C, 2},
};

const BattleSpriteAnim data_ov006_020f0c20[4] = {
    {0x06, 0x08, 0x07, 0},
    {0x06, 0x08, 0x07, 1},
    {0x0E, 0x10, 0x0F, 0},
    {0x0E, 0x10, 0x0F, 1},
};

const BattleSpriteAnim data_ov006_020f0c40[4] = {
    {0x03, 0x05, 0x04, 0},
    {0x03, 0x05, 0x04, 1},
    {0x0B, 0x0D, 0x0C, 0},
    {0x0B, 0x0D, 0x0C, 1},
};

/// [row][column] flight paths indexed by the spawn parameters.
const BtlFeat21_Multi_Path data_ov006_020f0c60[2][2] = {
    {{160, 0, 64, 192, 0}, {0x100, 48, 0, 112, 0}},
    {{92, 0, 140, 192, 0}, {0x100, 190, 0, 56, 0}},
};

const BtlFeat21_Multi_Path data_ov006_020f0cb0[2][2] = {
    {{224, 0, 128, 192, 0}, {0, 164, 0x100, 96, 1}},
    { {51, 0, 100, 192, 0}, {0x100, 143, 0, 19, 0}},
};

char data_ov006_020f0f84[0x14]                  = "Tsk_BtlFeat21_Multi";
s32 (*data_ov006_020f0f5c[5])(BtlFeat21_Multi*) = {
    func_ov006_020ed428, func_ov006_020ed468, func_ov006_020ed4f8, func_ov006_020ed514, func_ov006_020ed420,
};
s32 (*data_ov006_020f0f70[5])(BtlFeat21_Multi*) = {
    func_ov006_020ed428, func_ov006_020ed468, func_ov006_020ed4f8, func_ov006_020ed514, func_ov006_020ed420,
};

const TaskStages data_ov006_020f0bd0 = {
    .initialize = func_ov006_020ed58c,
    .update     = func_ov006_020ed79c,
    .render     = func_ov006_020ed814,
    .cleanup    = func_ov006_020ed894,
};

const TaskHandle data_ov006_020f0bc4 = {data_ov006_020f0f84, func_ov006_020ed8b4, sizeof(BtlFeat21_Multi)};

void func_ov006_020ed3f4(BtlFeat21_Multi* multi) {
    multi->stateIndex++;
    multi->unk_1F0 = 0;
    multi->unk_1F2 = 0;
    multi->unk_1F4 = 0;
}

void func_ov006_020ed418(BtlFeat21_Multi* multi, s32 (**table)(BtlFeat21_Multi*)) {
    multi->stateTable = table;
}

s32 func_ov006_020ed420(BtlFeat21_Multi* multi) {
    return 1;
}

s32 func_ov006_020ed428(BtlFeat21_Multi* multi) {
    multi->timer         = 50 - (multi->state.speed >> 12);
    multi->state.unk_0D8 = 0x10000;
    multi->curSpeed      = multi->state.speed;
    multi->speedStep     = 0x19A;
    func_ov006_020ed3f4(multi);
    return 2;
}

s32 func_ov006_020ed468(BtlFeat21_Multi* multi) {
    s32 stepX = FX_Mul(multi->state.velX, multi->curSpeed);
    s32 stepY = FX_Mul(multi->state.velY, multi->curSpeed);

    multi->state.posX += stepX;
    multi->state.posY += stepY;
    multi->curSpeed += multi->speedStep;
    if (multi->timer == 0) {
        func_ov006_020ed3f4(multi);
    }
    multi->timer--;
    return 0;
}

s32 func_ov006_020ed4f8(BtlFeat21_Multi* multi) {
    multi->timer = 15;
    func_ov006_020ed3f4(multi);
    return 2;
}

s32 func_ov006_020ed514(BtlFeat21_Multi* multi) {
    multi->state.posX += FX_Mul(multi->state.velX, multi->curSpeed);
    multi->state.posY += FX_Mul(multi->state.velY, multi->curSpeed);
    if (multi->timer != 0) {
        multi->timer--;
    } else {
        func_ov006_020ed3f4(multi);
    }
    return 0;
}

// Nonmatching: the two LoadDirect branches are register-allocated differently (the target keeps
// the entry halfwords in r3, this build in r1) and the constant 1 is materialised a block later.
s32 func_ov006_020ed58c(TaskPool* pool, Task* task, void* args) {
    BtlFeat21_Multi*        multi     = task->data;
    BtlFeat21_Multi_Args*   multiArgs = args;
    const BattleSpriteAnim* entries   = multiArgs->screen == DISPLAY_MAIN ? data_ov006_020f0c00 : data_ov006_020f0c40;
    const BattleSpriteAnim* entries2  = multiArgs->screen == DISPLAY_MAIN ? data_ov006_020f0c20 : data_ov006_020f0be0;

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
                             entries2[index].animDataIndex, entries2[index].cellDataIndex, 1, (u16)entries2[index].animIndex);
        BtlSprite_SetAnim(&multi->state.sprite, (u16)entries2[index].animIndex, 0);
    }
    BtlSprite_SetFlip(&multi->state.sprite, multiArgs->state.flip);

    if (multiArgs->state.animIndex == 0) {
        BtlSprite_LoadFromTable(multi->screen, &multi->sprite2, &Iden_BtlSpecialBito, entries,
                                (u16)(multiArgs->state.animIndex2 + 2), 9, 0x9C);
    } else {
        BtlSprite_LoadFromTable(multi->screen, &multi->sprite2, &Iden_BtlSpecialBito, entries2,
                                (u16)(multiArgs->state.animIndex2 + 2), 10, 0x9C);
    }
    BtlSprite_SetAnimFromTable(&multi->sprite2, (u16)(multiArgs->state.animIndex2 + 2), 0);
    BtlSprite_SetFlip(&multi->sprite2, 0);

    if (multiArgs->screen == DISPLAY_MAIN) {
        func_ov006_020ed418(multi, data_ov006_020f0f5c);
    } else {
        func_ov006_020ed418(multi, data_ov006_020f0f70);
    }
    return 1;
}

s32 func_ov006_020ed79c(TaskPool* pool, Task* task, void* args) {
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

// Nonmatching: `posX`/`posY` land in r5/r6 swapped relative to the target (same instructions).
s32 func_ov006_020ed814(TaskPool* pool, Task* task, void* args) {
    BtlFeat21_Multi* multi = task->data;
    fx32             posX;
    fx32             posY;

    multi->lastPosX = multi->state.posX;
    multi->lastPosY = multi->state.posY;
    posX            = (multi->state.posX << 4) >> 16;
    posY            = (multi->state.posY << 4) >> 16;

    BtlSprite_SetPosition(&multi->sprite2, posX, posY);
    BtlSprite_SetSortKey(&multi->sprite2, 2);
    BtlSprite_Render(&multi->sprite2);

    BtlSprite_SetPosition(&multi->state.sprite, posX, posY);
    BtlSprite_SetSortKey(&multi->state.sprite, 3);
    BtlSprite_Render(&multi->state.sprite);
    return 1;
}

s32 func_ov006_020ed894(TaskPool* pool, Task* task, void* args) {
    BtlFeat21_Multi* multi = task->data;

    BtlSprite_Release(&multi->state.sprite);
    BtlSprite_Release(&multi->sprite2);
    return 0;
}

s32 func_ov006_020ed8b4(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages stages = data_ov006_020f0bd0;
    return stages.iter[stage](pool, task, args);
}

/// Spawns one shard: picks the flight path for `row`/`column`, turns it into a position,
/// a normalised direction and a speed, then hands the pre-filled state to a new task.
// Nonmatching: only the field load order inside the two path-selection branches differs (the
// scheduler picks endY before endX and keeps the shifted start values in different registers).
void func_ov006_020ed8fc(u16 screen, u16 row, u16 column, u16 frame) {
    BtlFeat21_Multi_Args args;
    BtlFeat21_Multi_Path pathsSub[2][2];
    BtlFeat21_Multi_Path pathsMain[2][2];
    fx32                 dx;
    fx32                 dy;
    fx32                 length;
    s32                  deltaX;
    s32                  deltaY;

    pathsSub  = data_ov006_020f0c60;
    pathsMain = data_ov006_020f0cb0;

    args.screen = screen;
    if (screen == 0) {
        deltaX          = pathsMain[row][column].endX - pathsMain[row][column].startX;
        deltaY          = pathsMain[row][column].endY - pathsMain[row][column].startY;
        args.state.flip = pathsMain[row][column].flip;
        args.state.posX = pathsMain[row][column].startX << 12;
        args.state.posY = pathsMain[row][column].startY << 12;
    } else {
        deltaX          = pathsSub[row][column].endX - pathsSub[row][column].startX;
        deltaY          = pathsSub[row][column].endY - pathsSub[row][column].startY;
        args.state.flip = pathsSub[row][column].flip;
        args.state.posX = pathsSub[row][column].startX << 12;
        args.state.posY = pathsSub[row][column].startY << 12;
    }

    dx              = deltaX << 12;
    dy              = deltaY << 12;
    length          = FX_Sqrt(FX_Mul(dx, dx) + FX_Mul(dy, dy));
    args.state.velX = FX_Divide(dx, length);
    args.state.velY = FX_Divide(dy, length);

    args.state.animIndex  = row;
    args.state.animIndex2 = column;
    args.state.posX += -args.state.velX * 20;
    args.state.posY += -args.state.velY * 20;
    args.state.speed = ROUND_FX(frame * 0.9) + 0x5000;

    EasyTask_CreateTask(&gBattle->specialPool, &data_ov006_020f0bc4, NULL, 0, NULL, &args);
}
