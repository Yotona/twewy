#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyShockWaveBlurArgs {
    /* 0x00 */ s32 animation;
    /* 0x04 */ Vec position;
    /* 0x10 */ s32 angle;
} BtlPsyShockWaveBlurArgs; // Size: 0x14

typedef struct BtlPsyShockWaveBlur {
    /* 0x00 */ BattleSprite sprite;
    /* 0x60 */ Vec          position;
    /* 0x6C */ s8           opacity;
    /* 0x6D */ u8           reserved[3];
    /* 0x70 */ s32          fixedOpacity;
    /* 0x74 */ s32          angle;
} BtlPsyShockWaveBlur; // Size: 0x78

static s32 BtlPsy_ShockWaveBlur_Init(TaskPool* pool, Task* task, void* args);
static s32 BtlPsy_ShockWaveBlur_Update(TaskPool* pool, Task* task, void* args);
static s32 BtlPsy_ShockWaveBlur_Render(TaskPool* pool, Task* task, void* args);
static s32 BtlPsy_ShockWaveBlur_Release(TaskPool* pool, Task* task, void* args);

static const TaskHandle Tsk_BtlPsy_ShockWaveBlur;

void BtlPsy_ShockWaveBlur_CreateTask(s32 animation, s32 x, s32 y, s32 z, s32 angle) {
    BtlPsyShockWaveBlurArgs args;

    args.animation  = animation;
    args.position.x = x;
    args.position.y = y;
    args.position.z = z;
    args.angle      = angle;
    BtlPsyUtil_CreateTask(&Tsk_BtlPsy_ShockWaveBlur, &args);
}

static s32 BtlPsy_ShockWaveBlur_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlPsy_ShockWaveBlur_Init,
        .update     = BtlPsy_ShockWaveBlur_Update,
        .render     = BtlPsy_ShockWaveBlur_Render,
        .cleanup    = BtlPsy_ShockWaveBlur_Release,
    };
    return stages.iter[stage](pool, task, args);
}

static const TaskHandle Tsk_BtlPsy_ShockWaveBlur = {"Tsk_BtlPsy_Blur", BtlPsy_ShockWaveBlur_RunTask,
                                                    sizeof(BtlPsyShockWaveBlur)};

static s32 BtlPsy_ShockWaveBlur_Init(TaskPool* pool, Task* task, void* args) {
    BtlPsyShockWaveBlur*     self = task->data;
    BtlPsyShockWaveBlurArgs* arg  = args;

    MI_CpuSet(self, 0, sizeof(*self));
    self->position.x   = arg->position.x;
    self->position.y   = arg->position.y;
    self->position.z   = arg->position.z;
    self->fixedOpacity = 0x13000;
    self->angle        = arg->angle;
    BtlPsyAnim_Load(&self->sprite, 2, 1, arg->animation, 0);
    return 1;
}

static s32 BtlPsy_ShockWaveBlur_Update(TaskPool* pool, Task* task, void* args) {
    BtlPsyShockWaveBlur* self = task->data;

    BtlSprite_Update(&self->sprite);
    self->fixedOpacity -= 0x1000;
    self->opacity = self->fixedOpacity >> 12;
    return self->opacity >= 5;
}

static s32 BtlPsy_ShockWaveBlur_Render(TaskPool* pool, Task* task, void* args) {
    BtlPsyShockWaveBlur* self = task->data;

    if (self->opacity > 0) {
        s32 x = BtlStage_ToScreenX(0, self->position.x);
        s32 y = BtlStage_ToScreenY(0, self->position.y, self->position.z);
        BtlSprite_SetPosition(&self->sprite, x, y);
        BtlSprite_SetAffineTransform(&self->sprite, self->angle, 0x1000, 0x1000, 0);
        BtlSprite_RenderTranslucent(&self->sprite, self->opacity);
    }
    return 1;
}

static s32 BtlPsy_ShockWaveBlur_Release(TaskPool* pool, Task* task, void* args) {
    BtlPsyShockWaveBlur* self = task->data;

    BtlSprite_Release(&self->sprite);
    return 1;
}
