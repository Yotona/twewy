#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlPlayerUtil.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Partner/Beat.h"
#include "Engine/EasyTask.h"
#include <nitro/fx.h>
#include <nitro/mi/cpumem.h>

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

static s32 BtlEff_Board_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const BattleSpriteAnim BtlEff_Board_Anim[4] = {
    {32, 34, 33, 0},
    {35, 37, 36, 0},
    {38, 40, 39, 0},
    {41, 43, 42, 0},
};

/// Sound effect played when the board effect spawns, indexed by animation.
static const u32 BtlEff_Board_SpawnSe[4] = {
    SEIDX_SE_BEAT_EFFECT_ATK0,
    SEIDX_SE_BEAT_EFFECT_ATK1,
    SEIDX_SE_BEAT_EFFECT_ATK2,
    SEIDX_SE_BEAT_EFFECT_ATK3,
};

static const TaskHandle Tsk_BtlEff_Board = {"Tsk_BtlEff_Board", BtlEff_Board_RunTask, sizeof(BtlEff_Board)};

static s32 BtlEff_Board_Init(TaskPool* pool, Task* task, void* args) {
    BtlEff_Board*      board     = task->data;
    BattleActor*       parent    = gBattle->partner;
    BtlEff_Board_Args* boardArgs = args;

    MI_CpuSet(board, 0, sizeof(BtlEff_Board));
    board->animIndex = boardArgs->animIndex;
    board->unk_62    = 0;
    board->flip      = parent->isFlipped == FALSE;
    board->posX      = parent->position.x;
    board->posY      = parent->position.y;
    board->posZ      = parent->position.z;
    BtlSprite_LoadFromTable(DISPLAY_SUB, &board->sprite, &Iden_BtlPly03, BtlEff_Board_Anim, boardArgs->animIndex, 31, 80);
    BtlSprite_SetAnimFromTable(&board->sprite, boardArgs->animIndex, 1);
    if (parent->isFlipped == FALSE) {
        BtlSprite_SetFlip(&board->sprite, FALSE);
    } else {
        BtlSprite_SetFlip(&board->sprite, TRUE);
    }
    BtlSe_PlayAtSubX(BtlEff_Board_SpawnSe[boardArgs->animIndex], board->posX);
    return 1;
}

static s32 BtlEff_Board_Update(TaskPool* pool, Task* task, void* args) {
    BtlEff_Board* board  = task->data;
    s32           result = 0;

    if (gBattle->flags & BATTLE_FLAG_ACTORS_FROZEN) {
        return 1;
    }
    if (BtlPlayerUtil_IsPlayerDown()) {
        return 0;
    }
    if (SpriteMgr_IsAnimationFinished(&board->sprite.sprite) == FALSE) {
        BtlSprite_Update(&board->sprite);
        result = 1;
    }
    if (board->animIndex == 1) {
        BattleActor* parent = gBattle->partner;
        board->posX         = parent->position.x;
        board->posY         = parent->position.y;
        board->posZ         = parent->position.z;
    }
    return result;
}

static s32 BtlEff_Board_Render(TaskPool* pool, Task* task, void* args) {
    BtlEff_Board* board = task->data;
    s32           posX  = BtlStage_ToScreenX(DISPLAY_SUB, board->posX);
    s32           posY  = BtlStage_ToScreenY(DISPLAY_SUB, board->posY, board->posZ);
    // Drawn one step in front of the player.
    s32 sortKey = 0x7FFFFFFF - (board->posY + FX32_ONE);

    BtlSprite_SetPosition(&board->sprite, posX, posY);
    BtlSprite_SetSortKey(&board->sprite, sortKey);
    BtlSprite_Render(&board->sprite);
    return 1;
}

static s32 BtlEff_Board_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release(task->data);
    return 1;
}

static s32 BtlEff_Board_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages stages = {
        .initialize = BtlEff_Board_Init,
        .update     = BtlEff_Board_Update,
        .render     = BtlEff_Board_Render,
        .cleanup    = BtlEff_Board_Destroy,
    };

    if (BtlMgr_IsStageFrozen(stage)) {
        return 1;
    }
    return stages.iter[stage](pool, task, args);
}

void BtlEff_Board_CreateTask(s16 animIndex) {
    BtlEff_Board_Args args;

    args.animIndex = animIndex;
    if (animIndex == 1) {
        EasyTask_CreateTask(&gBattle->subPool, &Tsk_BtlEff_Board, NULL, 0, NULL, &args);
    } else {
        EasyTask_CreateTask(&gBattle->commonPool, &Tsk_BtlEff_Board, NULL, 0, NULL, &args);
    }
}
