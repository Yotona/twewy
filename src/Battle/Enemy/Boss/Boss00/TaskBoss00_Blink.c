#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss00.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"
#include <nitro/fx.h>
#include <nitro/mi/cpumem.h>

typedef struct Boss00BlinkParams {
    /* 0x00 */ Vec position;
    /* 0x0C */ s16 flipped;
    /* 0x0E */ s16 duration;
} Boss00BlinkParams; // Size: 0x10

typedef struct Boss00Blink {
    /* 0x00 */ BattleSprite      sprites[2];
    /* 0xC0 */ Boss00BlinkParams initial;
    /* 0xD0 */ Vec               position;
    /* 0xDC */ s32               xStep;
    /* 0xE0 */ s32               unk_E0;
    /* 0xE4 */ s32               zStep;
    /* 0xE8 */ s32               frame;
    /* 0xEC */ s32               period;
} Boss00Blink; // Size: 0xF0

static s32 TaskBoss00_BlinkUG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);
static s32 TaskBoss00_BlinkRG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const BattleSpriteAnim data_ov018_020ff288[2] = {
    {1, 3, 2, 1},
    {1, 3, 2, 2},
};

static s32 func_ov018_020fd274(TaskPool* pool, Task* task, Boss00BlinkParams* boss, s32 stage) {
    f32          xStep2;
    f32          rounded;
    f32          zStep;
    s32          xStep;
    Boss00Blink* boss2 = task->data;

    MI_CpuSet(boss2, 0, sizeof(*boss2));
    boss2->initial    = *boss;
    boss2->position.x = boss2->initial.position.x;
    boss2->position.y = boss2->initial.position.y;
    boss2->position.z = boss2->initial.position.z;
    BtlEnmMgr_LoadSprite(stage, &boss2->sprites[0], &Boss00Lrg_Idens[1], data_ov018_020ff288, 0, 4, 64, 2, 0, 0);
    BtlSprite_SetFlip(&boss2->sprites[0], boss2->initial.flipped);
    boss2->period     = (s16)(boss2->initial.duration % 100);
    boss2->position.x = boss2->initial.position.x;
    boss2->position.y = boss2->initial.position.y - 0x1000;
    boss2->position.z = boss2->initial.position.z;
    if (boss2->sprites[0].flags & 1) {
        if ((16.0f / boss2->period) > 0.0f) {
            xStep2 = 0.5f + (4096.0f * (16.0f / boss2->period));
        } else {
            xStep2 = (4096.0f * (16.0f / boss2->period)) - 0.5f;
        }
        xStep = xStep2;
    } else {
        if ((16.0f / boss2->period) > 0.0f) {
            rounded = 0.5f + (4096.0f * (16.0f / boss2->period));
        } else {
            rounded = (4096.0f * (16.0f / boss2->period)) - 0.5f;
        }
        xStep = 0 - (s32)rounded;
    }
    boss2->xStep  = xStep;
    boss2->unk_E0 = 0;
    if ((16.0f / boss2->period) > 0.0f) {
        zStep = 0.5f + (4096.0f * (16.0f / boss2->period));
    } else {
        zStep = (4096.0f * (16.0f / boss2->period)) - 0.5f;
    }
    boss2->zStep = zStep;
    if (boss2->period > 5) {
        boss2->sprites[0].flags |= 4;
    }
    if (boss2->initial.duration > 100) {
        for (boss2->frame = 0; boss2->frame <= boss2->period; boss2->frame++) {
            boss2->position.x -= boss2->xStep * boss2->frame;
            boss2->position.z -= boss2->zStep * boss2->frame;
        }
        boss2->frame = 0;
    }
    return 1;
}

static s32 TaskBoss00_BlinkUG_Init(TaskPool* pool, Task* task, void* args) {
    Boss00Blink* boss = task->data;

    func_ov018_020fd274(pool, task, args, 0);
    BtlHit_LoadSpark(0, &boss->sprites[1], 2);
    return 1;
}

static s32 TaskBoss00_BlinkRG_Init(TaskPool* pool, Task* task, void* args) {
    Boss00Blink* boss = task->data;

    func_ov018_020fd274(pool, task, args, 1);
    BtlHit_LoadSpark(1, &boss->sprites[1], 2);
    return 1;
}

static s32 TaskBoss00_BlinkUG_Update(TaskPool* pool, Task* task, void* args) {
    Boss00Blink* boss = task->data;

    if (boss->frame == 0) {
        BtlSprite_SetAnimFromTable(&boss->sprites[0], 0, 0);
    }
    if (boss->initial.duration > 100) {
        boss->position.x = (boss->xStep * (u16)(boss->period - boss->frame)) + boss->position.x;
        boss->position.z = (boss->zStep * (u16)(boss->period - boss->frame)) + boss->position.z;
    } else {
        boss->position.x = (boss->xStep * boss->frame) + boss->position.x;
        boss->position.z = (boss->zStep * boss->frame) + boss->position.z;
    }
    if ((boss->frame == boss->period - 1) && (boss->initial.duration > 100)) {
        BtlSprite_SetAnimFromTable(&boss->sprites[0], 1, 0);
    }
    BtlSprite_Update(&boss->sprites[0]);
    BtlSprite_Update(&boss->sprites[1]);
    if (boss->frame >= boss->period) {
        return 0;
    }
    boss->frame++;
    return 1;
}

static s32 TaskBoss00_BlinkUG_Render(TaskPool* pool, Task* task, void* args) {
    Boss00Blink* boss      = task->data;
    s32          screenX   = BtlStage_ToScreenX(0, boss->position.x);
    s32          screenY   = BtlStage_ToScreenY(0, boss->position.y, boss->position.z);
    s32          distanceY = 0x7FFFFFFF - boss->position.y;

    BtlSprite_SetPosition(&boss->sprites[0], screenX, screenY);
    BtlSprite_SetSortKey(&boss->sprites[0], distanceY);
    BtlSprite_Render(&boss->sprites[0]);
    BtlHit_DrawSpark(&boss->sprites[1], boss->position.x, boss->position.y);
    return 1;
}

static s32 TaskBoss00_BlinkRG_Render(TaskPool* pool, Task* task, void* args) {
    Boss00Blink* boss      = task->data;
    s32          screenX   = BtlStage_ToScreenX(1, boss->position.x);
    s32          screenY   = BtlStage_ToScreenY(1, boss->position.y, boss->position.z);
    s32          distanceY = 0x7FFFFFFF - boss->position.y;

    BtlSprite_SetPosition(&boss->sprites[0], screenX, screenY);
    BtlSprite_SetSortKey(&boss->sprites[0], distanceY);
    BtlSprite_Render(&boss->sprites[0]);
    BtlHit_DrawSpark(&boss->sprites[1], boss->position.x, boss->position.y);
    return 1;
}

static s32 TaskBoss00_BlinkUG_Destroy(TaskPool* pool, Task* task, void* args) {
    Boss00Blink* boss = task->data;

    BtlSprite_Release(&boss->sprites[0]);
    BtlSprite_Release(&boss->sprites[1]);
    return 1;
}

static s32 TaskBoss00_BlinkUG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = TaskBoss00_BlinkUG_Init,
        .update     = TaskBoss00_BlinkUG_Update,
        .render     = TaskBoss00_BlinkUG_Render,
        .cleanup    = TaskBoss00_BlinkUG_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}

static s32 TaskBoss00_BlinkRG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = TaskBoss00_BlinkRG_Init,
        .update     = TaskBoss00_BlinkUG_Update,
        .render     = TaskBoss00_BlinkRG_Render,
        .cleanup    = TaskBoss00_BlinkUG_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}

static const TaskHandle Tsk_TaskBoss00_BlinkUG = {"TaskBoss00_BlinkUG", TaskBoss00_BlinkUG_RunTask, sizeof(Boss00Blink)};

static const TaskHandle Tsk_TaskBoss00_BlinkRG = {"TaskBoss00_BlinkRG", TaskBoss00_BlinkRG_RunTask, sizeof(Boss00Blink)};

// Nonmatching
void func_ov018_020fd858(Boss00Lrg* boss, s32 isShort) {
    Boss00BlinkParams params;
    TaskPool*         pool;
    const TaskHandle* handle;
    s16               durationBase = isShort ? 0 : 100;

    if (BtlEnmMgr_IsSubScreen(&boss->base.sprite) == 0) {
        handle = &Tsk_TaskBoss00_BlinkUG;
        pool   = &gBattle->mainPool;
    } else {
        handle = &Tsk_TaskBoss00_BlinkRG;
        pool   = &gBattle->subPool;
    }
    params.position = boss->base.actor.position;
    params.flipped  = boss->base.sprite.flags & 1;
    params.duration = durationBase + 5;
    EasyTask_CreateTask(pool, handle, NULL, 0, NULL, &params);
    params.duration = durationBase + 6;
    EasyTask_CreateTask(pool, handle, NULL, 0, NULL, &params);
    params.duration = durationBase + 7;
    EasyTask_CreateTask(pool, handle, NULL, 0, NULL, &params);
    params.duration = durationBase + 8;
    EasyTask_CreateTask(pool, handle, NULL, 0, NULL, &params);
    params.duration = durationBase + 9;
    EasyTask_CreateTask(pool, handle, NULL, 0, NULL, &params);
}
