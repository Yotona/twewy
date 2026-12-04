#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Engine/EasyTask.h"
#include <nitro/mi/cpumem.h>

extern s32 BtlPlayerUtil_IsPlayerDown(void);
extern s32 BtlMgr_IsStageFrozen(u16 stage);

/// Actor that owns the board effect; only its facing flag and position are read.

/// Board/trail effect task data: one BattleSprite trailing the player.
typedef struct BtlEff_Board {
    /* 0x00 */ BattleSprite sprite;
    /* 0x60 */ u16          animIndex;
    /* 0x62 */ u16          unk_62;
    /* 0x64 */ s32          flip;
    /* 0x68 */ s32          posX;
    /* 0x6C */ s32          posY;
    /* 0x70 */ s32          posZ;
} BtlEff_Board; // Size: 0x74

typedef struct BtlEff_Board_Args {
    /* 0x0 */ u16 animIndex;
} BtlEff_Board_Args;

s32 func_ov006_020ea080(TaskPool* pool, Task* task, void* args, s32 stage);
s32 func_ov006_020e9e7c(TaskPool* pool, Task* task, void* args);
s32 func_ov006_020e9f74(TaskPool* pool, Task* task, void* args);
s32 func_ov006_020ea008(TaskPool* pool, Task* task, void* args);
s32 func_ov006_020ea06c(TaskPool* pool, Task* task, void* args);

const BattleSpriteAnim data_ov006_020f0a58[4] = {
    {0x20, 0x22, 0x21, 0},
    {0x23, 0x25, 0x24, 0},
    {0x26, 0x28, 0x27, 0},
    {0x29, 0x2B, 0x2A, 0},
};

/// Sound effect played when the board effect spawns, indexed by player.
const u32 data_ov006_020f0a48[4] = {0x17A, 0x17B, 0x17C, 0x17D};

const TaskStages data_ov006_020f0a38 = {
    .initialize = func_ov006_020e9e7c,
    .update     = func_ov006_020e9f74,
    .render     = func_ov006_020ea008,
    .cleanup    = func_ov006_020ea06c,
};

char data_ov006_020f0e50[0x14] = "Tsk_BtlEff_Board";

const TaskHandle data_ov006_020f0a2c = {data_ov006_020f0e50, func_ov006_020ea080, 0x74};

s32 func_ov006_020e9e7c(TaskPool* pool, Task* task, void* args) {
    BtlEff_Board*      board     = task->data;
    BattleActor*       parent    = (BattleActor*)gBattle->partner;
    BtlEff_Board_Args* boardArgs = args;

    MI_CpuSet(board, 0, sizeof(BtlEff_Board));
    board->animIndex = boardArgs->animIndex;
    board->unk_62    = 0;
    board->flip      = (parent->isFlipped == 0);
    board->posX      = parent->position.x;
    board->posY      = parent->position.y;
    board->posZ      = parent->position.z;
    BtlSprite_LoadFromTable(1, &board->sprite, &Iden_BtlPly03, data_ov006_020f0a58, boardArgs->animIndex, 0x1F, 0x50);
    BtlSprite_SetAnimFromTable(&board->sprite, boardArgs->animIndex, 1);
    if (parent->isFlipped == 0) {
        BtlSprite_SetFlip(&board->sprite, 0);
    } else {
        BtlSprite_SetFlip(&board->sprite, 1);
    }
    BtlSe_PlayAtSubX(data_ov006_020f0a48[boardArgs->animIndex], board->posX);
    return 1;
}

s32 func_ov006_020e9f74(TaskPool* pool, Task* task, void* args) {
    BtlEff_Board* board  = task->data;
    s32           result = 0;

    if (gBattle->flags & BATTLE_FLAG_ACTORS_FROZEN) {
        return 1;
    }
    if (BtlPlayerUtil_IsPlayerDown() != 0) {
        return 0;
    }
    if (SpriteMgr_IsAnimationFinished(&board->sprite.sprite) == 0) {
        BtlSprite_Update(&board->sprite);
        result = 1;
    }
    if (board->animIndex == 1) {
        BattleActor* parent = (BattleActor*)gBattle->partner;
        board->posX         = parent->position.x;
        board->posY         = parent->position.y;
        board->posZ         = parent->position.z;
    }
    return result;
}

s32 func_ov006_020ea008(TaskPool* pool, Task* task, void* args) {
    BtlEff_Board* board = task->data;
    s32           posX  = BtlStage_ToScreenX(1, board->posX);
    s32           posY  = BtlStage_ToScreenY(1, board->posY, board->posZ);
    // Drawn one step in front of the player.
    s32 sortKey = 0x7FFFFFFF - (board->posY + 0x1000);

    BtlSprite_SetPosition(&board->sprite, posX, posY);
    BtlSprite_SetSortKey(&board->sprite, sortKey);
    BtlSprite_Render(&board->sprite);
    return 1;
}

s32 func_ov006_020ea06c(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release(task->data);
    return 1;
}

s32 func_ov006_020ea080(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages stages = data_ov006_020f0a38;

    if (BtlMgr_IsStageFrozen(stage) != 0) {
        return 1;
    }
    return stages.iter[stage](pool, task, args);
}

void func_ov006_020ea0e8(s16 arg0) {
    s16 animIndex = arg0;

    if (arg0 == 1) {
        EasyTask_CreateTask(&gBattle->subPool, &data_ov006_020f0a2c, NULL, 0, NULL, &animIndex);
    } else {
        EasyTask_CreateTask(&gBattle->commonPool, &data_ov006_020f0a2c, NULL, 0, NULL, &animIndex);
    }
}
