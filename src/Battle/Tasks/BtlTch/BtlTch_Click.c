#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Tasks/BtlTch.h"
#include "FixedPoint.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlTchClick {
    /* 0x00 */ BattleSprite sprite;
    /* 0x60 */ BOOL         isActive;
} BtlTchClick; // Size: 0x64

static s32 BtlTch_Click_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlTch_Click = {"Tsk_BtlTch_Click", BtlTch_Click_RunTask, sizeof(BtlTchClick)};

static s32 BtlTch_Click_Init(TaskPool* pool, Task* task, void* args) {
    BtlTchClick* effect = task->data;
    BattleTouch* input  = &gBattle->touchWork;

    MI_CpuSet(effect, 0, sizeof(*effect));
    effect->isActive = TRUE;
    BtlSprite_LoadDirect(DISPLAY_EXTENDED, &effect->sprite, &Iden_BtlTch, 1, 3, 2, 4, 1);
    if (input->tapCount < 1) {
        BtlSprite_SetAnim(&effect->sprite, 1, 1);
    } else if (input->tapCount < 5) {
        BtlSprite_SetAnim(&effect->sprite, 2, 1);
    } else {
        BtlSprite_SetAnim(&effect->sprite, 3, 1);
    }
    BtlSprite_SetPosition(&effect->sprite, input->endX, input->endY);
    BtlSprite_SetPriority(&effect->sprite, 0);
    BtlSprite_SetSortKey(&effect->sprite, I2F(1010));
    return 1;
}

static s32 BtlTch_Click_Update(TaskPool* pool, Task* task, void* args) {
    BtlTchClick* effect = task->data;

    if (SpriteMgr_IsAnimationFinished(&effect->sprite.sprite)) {
        effect->isActive = FALSE;
    }
    BtlSprite_Update(&effect->sprite);
    return effect->isActive;
}

static s32 BtlTch_Click_Render(TaskPool* pool, Task* task, void* args) {
    BtlTchClick* effect = task->data;

    BtlSprite_Render(&effect->sprite);
    return 1;
}

static s32 BtlTch_Click_Release(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release(task->data);
    return 1;
}

static s32 BtlTch_Click_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlTch_Click_Init,
        .update     = BtlTch_Click_Update,
        .render     = BtlTch_Click_Render,
        .cleanup    = BtlTch_Click_Release,
    };

    return stages.iter[stage](pool, task, args);
}
