#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Tasks/BtlEff.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include <nitro/mi/cpumem.h>

/// One screen's half of the effect.
typedef struct BtlEffLvUpHalf {
    /* 0x00 */ BattleSprite sprites[2]; // banner, burst
} BtlEffLvUpHalf;                       // Size: 0xC0

static s32 BtlEff_LvUp_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlEff_LvUp = {"Tsk_BtlEff_LvUp", BtlEff_LvUp_RunTask, sizeof(BtlEffLvUpHalf[2])};

static const BattleSpriteAnim BtlEff_LvUp_Anims[2];

static void BtlEff_LvUp_LoadHalf(s32 engine, BtlEffLvUpHalf* data) {
    s32 palette = (engine == DISPLAY_MAIN) ? 62 : 64;

    BtlSprite_LoadFromTableNoProto(engine, &data->sprites[1], &Iden_BtlMenu, BtlEff_LvUp_Anims, 1, palette, 72);
    BtlSprite_SetAnimFromTable(&data->sprites[1], 1, 1);
    BtlSprite_SetPriority(&data->sprites[1], 2);
    BtlSprite_LoadFromTableNoProto(engine, &data->sprites[0], &Iden_BtlMenu, BtlEff_LvUp_Anims, 0, palette, 52);
    BtlSprite_SetAnimFromTable(&data->sprites[0], 0, 1);
    BtlSprite_SetPriority(&data->sprites[0], 2);
}

static s32 BtlEff_LvUp_UpdateHalf(BtlEffLvUpHalf* data) {
    BtlSprite_Update(&data->sprites[0]);
    BtlSprite_Update(&data->sprites[1]);
    return SpriteMgr_IsAnimationFinished(&data->sprites[0].sprite) == FALSE;
}

static void BtlEff_LvUp_RenderHalf(BtlEffLvUpHalf* data) {
    BattleActor* actor;
    s32          x;

    if (data->sprites[0].sprite.bits_0_1 == DISPLAY_MAIN) {
        actor = gBattle->player;
        x     = BtlStage_ToScreenX(DISPLAY_MAIN, actor->position.x);
    } else {
        actor = gBattle->partner;
        x     = BtlStage_ToScreenX(DISPLAY_SUB, actor->position.x);
    }
    BtlSprite_SetPosition(&data->sprites[1], x, 96);
    BtlSprite_SetSortKey(&data->sprites[1], 0x7FFFFFFF - actor->position.y);
    BtlSprite_Render(&data->sprites[1]);
    BtlSprite_SetPosition(&data->sprites[0], x, 96);
    BtlSprite_SetSortKey(&data->sprites[0], 0);
    BtlSprite_Render(&data->sprites[0]);
}

static void BtlEff_LvUp_ReleaseHalf(BtlEffLvUpHalf* data) {
    BtlSprite_Release(&data->sprites[0]);
    BtlSprite_Release(&data->sprites[1]);
}

static s32 BtlEff_LvUp_Init(TaskPool* pool, Task* task, void* args) {
    BtlEffLvUpHalf* data = task->data;

    MI_CpuSet(data, 0, sizeof(BtlEffLvUpHalf[2]));
    gBattle->flags |= BATTLE_FLAG_LEVEL_UP;
    BtlEff_LvUp_LoadHalf(DISPLAY_MAIN, &data[0]);
    BtlEff_LvUp_LoadHalf(DISPLAY_SUB, &data[1]);
    BtlSe_Play(SEIDX_SE_BOY_LEVELUP);
    return 1;
}

static s32 BtlEff_LvUp_Update(TaskPool* pool, Task* task, void* args) {
    BtlEffLvUpHalf* data   = task->data;
    s32             active = BtlEff_LvUp_UpdateHalf(&data[0]);

    BtlEff_LvUp_UpdateHalf(&data[1]);
    s32 x = BtlStage_ToScreenX(DISPLAY_MAIN, gBattle->player->position.x);
    BtlHit_AttackAtScreen(BtlHit_GetAttackInfo(31), &gBattle->partner->baseArgs, x, 0);
    x = BtlStage_ToScreenX(DISPLAY_SUB, gBattle->partner->position.x);
    BtlHit_AttackAtScreen(BtlHit_GetAttackInfo(32), &gBattle->partner->baseArgs, x, 0);
    return active;
}

static s32 BtlEff_LvUp_Render(TaskPool* pool, Task* task, void* args) {
    BtlEffLvUpHalf* data = task->data;

    BtlEff_LvUp_RenderHalf(&data[0]);
    BtlEff_LvUp_RenderHalf(&data[1]);
    return 1;
}

static s32 BtlEff_LvUp_Release(TaskPool* pool, Task* task, void* args) {
    BtlEffLvUpHalf* data = task->data;

    BtlEff_LvUp_ReleaseHalf(&data[0]);
    BtlEff_LvUp_ReleaseHalf(&data[1]);
    gBattle->flags &= ~BATTLE_FLAG_LEVEL_UP;
    return 1;
}

static s32 BtlEff_LvUp_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlEff_LvUp_Init,
        .update     = BtlEff_LvUp_Update,
        .render     = BtlEff_LvUp_Render,
        .cleanup    = BtlEff_LvUp_Release,
    };

    if (BtlMgr_IsStageFrozen(stage)) {
        return 1;
    } else {
        return stages.iter[stage](pool, task, args);
    }
}

static const BattleSpriteAnim BtlEff_LvUp_Anims[2] = {
    {4, 6, 5, 0},
    {4, 6, 5, 1}
};
