#include "Battle/Psych/Tasks/BtlPsy.h"

#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Engine/EasyTask.h"

typedef struct BtlPsy_Blur {
    /* 0x00 */ BattleSprite sprite;
    /* 0x60 */ s32          captured;
    /* 0x64 */ Vec          position;
    /* 0x70 */ s8           opacity;
    /* 0x71 */ u8           pad_71[3];
    /* 0x74 */ s32          fixedOpacity;
    /* 0x78 */ s32          active;
} BtlPsy_Blur; // Size: 0x7C

static const TaskHandle Tsk_BtlPsy_Blur;

void BtlPsy_Blur_CreateTask(void) {
    s32 args[4];

    BtlPsyUtil_CreateTask(&Tsk_BtlPsy_Blur, args);
}

static s32 BtlPsy_Blur_Init(TaskPool* pool, Task* task, void* args);
static s32 BtlPsy_Blur_Update(TaskPool* pool, Task* task, void* args);
static s32 BtlPsy_Blur_Render(TaskPool* pool, Task* task, void* args);
static s32 BtlPsy_Blur_Release(TaskPool* pool, Task* task, void* args);

static s32 BtlPsy_Blur_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlPsy_Blur_Init,
        .update     = BtlPsy_Blur_Update,
        .render     = BtlPsy_Blur_Render,
        .cleanup    = BtlPsy_Blur_Release,
    };

    return stages.iter[stage](pool, task, args);
}

static s32 BtlPsy_Blur_Init(TaskPool* pool, Task* task, void* args) {
    BtlPsy_Blur* self = task->data;

    MI_CpuSet(self, 0, sizeof(*self));
    self->active       = 1;
    self->captured     = 0;
    self->fixedOpacity = 0x15000;
    BtlPsyAnim_Load(&self->sprite, 2, 1, 170, 0);
    return 1;
}

static s32 BtlPsy_Blur_Update(TaskPool* pool, Task* task, void* args) {
    BtlPsy_Blur* self = task->data;

    self->fixedOpacity -= 0x1800;
    self->opacity = self->fixedOpacity >> 12;
    if (self->opacity < 0) {
        self->active = 0;
    }
    if (self->captured == 0) {
        BattleActor* player = gBattle->player;
        self->position.x    = player->position.x;
        self->position.y    = player->position.y;
        self->position.z    = player->position.z;
        BtlSprite_SetFlip(&self->sprite, player->isFlipped ? 1 : 0);
        self->captured = 1;
    }
    BtlSprite_Update(&self->sprite);
    return self->active;
}

static s32 BtlPsy_Blur_Render(TaskPool* pool, Task* task, void* args) {
    BtlPsy_Blur* self = task->data;

    if (self->opacity > 0) {
        s32 x = BtlStage_ToScreenX(0, self->position.x);
        s32 y = BtlStage_ToScreenY(0, self->position.y, self->position.z);
        BtlSprite_SetPosition(&self->sprite, x, y);
        BtlSprite_SetSortKey(&self->sprite, self->position.y + 0x1F4000);
        BtlSprite_RenderTranslucent(&self->sprite, self->opacity);
    }
    return 1;
}

static s32 BtlPsy_Blur_Release(TaskPool* pool, Task* task, void* args) {
    BtlPsy_Blur* self = task->data;

    BtlSprite_Release(&self->sprite);
    return 1;
}

static const TaskHandle Tsk_BtlPsy_Blur = {"Tsk_BtlPsy_Blur", BtlPsy_Blur_RunTask, sizeof(BtlPsy_Blur)};
