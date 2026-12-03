#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Tasks/BtlCutIn.h"
#include "Battle/Tasks/BtlEff.h"
#include "Battle/Tasks/BtlFeat.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "Engine/Sound/SndMgr.h"
#include "FixedPoint.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

struct BtlFeatSplashEnm;

/// One step of a script: returns 2 to run the next step at once, 1 when the task is done and 0 to wait a frame.
typedef s32 (*BtlFeatSplashEnmStep)(struct BtlFeatSplashEnm*);

/// The task parameter.
typedef struct BtlFeatSplashEnmArgs {
    /* 0x00 */ u16 start; // frames between two splashes at the start
    /* 0x02 */ u16 end;   // ... and at the end
    /* 0x04 */ u16 count; // splashes in total (mode 0) or per enemy list (mode 1)
    /* 0x06 */ u16 rounds;
    /* 0x08 */ u16 mode;
    /* 0x0A */ u16 reserved0A;
    /* 0x0C */ s32 sound;
} BtlFeatSplashEnmArgs; // Size: 0x10

typedef struct BtlFeatSplashEnm {
    /* 0x00 */ BtlFeatSplashEnmStep* steps;
    /* 0x04 */ BtlFeatSplashEnmArgs  args;
    /* 0x14 */ u16                   delay;     // frames between the next two splashes
    /* 0x16 */ u16                   reserved16;
    /* 0x18 */ BattleNoiseActor*     subEnemy;  // the enemy of the sub screen list that is next
    /* 0x1C */ BattleNoiseActor*     mainEnemy; // ... and of the main screen list
    /* 0x20 */ s16                   step;
    /* 0x22 */ u16                   timer;
    /* 0x24 */ u16                   shots;
    /* 0x26 */ u16                   ticks;
    /* 0x28 */ u16                   rounds;
    /* 0x2A */ u8                    reserved2A[0x40 - 0x2A];
} BtlFeatSplashEnm; // Size: 0x40

static s32 BtlFeat_SplashEnm_StepStartEnemies(BtlFeatSplashEnm* self);
static s32 BtlFeat_SplashEnm_StepSplashEnemies(BtlFeatSplashEnm* self);
static s32 BtlFeat_SplashEnm_StepFinish(BtlFeatSplashEnm* self);
static s32 BtlFeat_SplashEnm_StepStartRandom(BtlFeatSplashEnm* self);
static s32 BtlFeat_SplashEnm_StepSplashRandom(BtlFeatSplashEnm* self);

/// The script of mode 1: both enemy lists in turn.
static BtlFeatSplashEnmStep BtlFeat_SplashEnm_EnemySteps[3] = {
    BtlFeat_SplashEnm_StepStartEnemies, BtlFeat_SplashEnm_StepSplashEnemies, BtlFeat_SplashEnm_StepFinish};
/// The script of mode 0: random splashes.
static BtlFeatSplashEnmStep BtlFeat_SplashEnm_RandomSteps[3] = {
    BtlFeat_SplashEnm_StepStartRandom, BtlFeat_SplashEnm_StepSplashRandom, BtlFeat_SplashEnm_StepFinish};

static s32 BtlFeat_SplashEnm_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlFeat_SplashEnm = {"Tsk_BtlFeat_SplashEnm", BtlFeat_SplashEnm_RunTask, sizeof(BtlFeatSplashEnm)};

static void BtlFeat_SplashEnm_NextStep(BtlFeatSplashEnm* self) {
    self->step++;
}

static void BtlFeat_SplashEnm_SetSteps(BtlFeatSplashEnm* self, BtlFeatSplashEnmStep* steps) {
    self->steps = steps;
}

static s32 BtlFeat_SplashEnm_StepFinish(BtlFeatSplashEnm* self) {
    return 1;
}

static s32 BtlFeat_SplashEnm_StepStartEnemies(BtlFeatSplashEnm* self) {
    self->timer  = 0;
    self->shots  = 0;
    self->ticks  = 0;
    self->rounds = 0;
    BtlFeat_SplashEnm_NextStep(self);
    return 2;
}

static s32 BtlFeat_SplashEnm_StepSplashEnemies(BtlFeatSplashEnm* self) {
    self->ticks++;
    if (self->timer == 0) {
        self->timer = self->args.start;
        if (self->mainEnemy == NULL && self->subEnemy == NULL) {
            self->rounds++;
            self->subEnemy  = BtlList_GetHead(&gBattle->enemiesMain);
            self->mainEnemy = BtlList_GetHead(&gBattle->enemiesSub);
        }
        if (self->rounds >= self->args.rounds || self->shots >= self->args.count) {
            BtlFeat_SplashEnm_NextStep(self);
            return 2;
        }
        if ((self->shots & 1) && self->mainEnemy) {
            s32 x = self->mainEnemy->base.actor.position.x;
            BtlEff_Splash_Spawn(1, x, self->mainEnemy->base.actor.position.y, self->mainEnemy->base.actor.position.z, 4, 1);
            if (self->args.sound != -1) {
                SndMgr_PlaySEWithPan(self->args.sound, BtlStage_ToScreenX(1, x));
            }
            self->mainEnemy = BtlList_GetNext(&self->mainEnemy->base.node);
        } else if (self->subEnemy) {
            s32 x = self->subEnemy->base.actor.position.x;
            BtlEff_Splash_Spawn(2, x, self->subEnemy->base.actor.position.y, self->subEnemy->base.actor.position.z, 4, 1);
            if (self->args.sound != -1) {
                SndMgr_PlaySEWithPan(self->args.sound, BtlStage_ToScreenX(0, x));
            }
            self->subEnemy = BtlList_GetNext(&self->subEnemy->base.node);
        }
        self->shots++;
    } else {
        self->timer--;
    }
    return 0;
}

static s32 BtlFeat_SplashEnm_StepStartRandom(BtlFeatSplashEnm* self) {
    self->timer = 0;
    self->shots = 0;
    self->delay = self->args.start;
    BtlFeat_SplashEnm_NextStep(self);
    return 0;
}

// Nonmatching: arithmetic codegen
static s32 BtlFeat_SplashEnm_StepSplashRandom(BtlFeatSplashEnm* self) {
    s32 x;
    s32 y;
    s32 z;
    u16 timer;
    s32 randX;
    s32 randY;
    u16 bitX;
    u16 bitY;
    s32 odd;

    if (self->shots == 0) {
        self->shots = self->delay;
    } else {
        self->shots--;
        return 0;
    }
    randX = RNG_Next(129);
    randY = RNG_Next(97);
    timer = self->timer;
    bitX  = (timer >> 1) & 1;
    odd   = timer & 1;
    x     = (s32)I2F_RND(bitX * 128) + I2F(randX);
    bitY  = (timer >> 2) & 1;
    y     = (s32)I2F_RND(bitY * 96) + I2F(randY);
    if (odd) {
        z = BtlStage_ToWorldY(0, F2Ix(y), 0);
        BtlEff_Splash_Spawn(2, x, z, 0, 4, 1);
        if (self->args.sound != -1) {
            SndMgr_PlaySEWithPan(self->args.sound, BtlStage_ToScreenX(0, x));
        }
    } else {
        z = BtlStage_ToWorldY(1, F2Ix(y), 0);
        BtlEff_Splash_Spawn(1, x, z, 0, 4, 1);
        if (self->args.sound != -1) {
            SndMgr_PlaySEWithPan(self->args.sound, BtlStage_ToScreenX(1, x));
        }
    }
    self->timer++;
    timer       = self->timer;
    self->delay = (u16)((double)self->args.start * (1.0 - (double)timer / self->args.count) +
                        (double)self->args.end * ((double)timer / self->args.count));
    if (self->timer == self->args.count) {
        BtlFeat_SplashEnm_NextStep(self);
    }
    return 0;
}

static s32 BtlFeat_SplashEnm_Init(TaskPool* pool, Task* task, void* args) {
    BtlFeatSplashEnm*     self  = task->data;
    BtlFeatSplashEnmArgs* param = args;

    MI_CpuSet(self, 0, sizeof(*self));
    self->args      = *param;
    self->subEnemy  = BtlList_GetHead(&gBattle->enemiesMain);
    self->mainEnemy = BtlList_GetHead(&gBattle->enemiesSub);
    switch (param->mode) {
        case 1:
            BtlFeat_SplashEnm_SetSteps(self, BtlFeat_SplashEnm_EnemySteps);
            break;
        case 0:
            BtlFeat_SplashEnm_SetSteps(self, BtlFeat_SplashEnm_RandomSteps);
            break;
    }
    return 1;
}

static s32 BtlFeat_SplashEnm_Update(TaskPool* pool, Task* task, void* args) {
    BtlFeatSplashEnm* self = task->data;
    s32               result;

    if (self->steps[self->step] == NULL) {
        return 0;
    }
    do {
        result = self->steps[self->step](self);
    } while (result == 2);
    if (result == 1) {
        return 0;
    }
    return BtlActSp00_Released != TRUE;
}

static s32 BtlFeat_SplashEnm_Render(TaskPool* pool, Task* task, void* args) {
    return 1;
}

static s32 BtlFeat_SplashEnm_Release(TaskPool* pool, Task* task, void* args) {
    return 0;
}

static s32 BtlFeat_SplashEnm_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlFeat_SplashEnm_Init,
        .update     = BtlFeat_SplashEnm_Update,
        .render     = BtlFeat_SplashEnm_Render,
        .cleanup    = BtlFeat_SplashEnm_Release,
    };

    return stages.iter[stage](pool, task, args);
}

void BtlFeat_SplashEnm_Spawn(u16 start, u16 count, s32 sound) {
    BtlFeatSplashEnmArgs args;

    args.count = count;
    args.mode  = 0;
    args.start = start;
    args.end   = start;
    args.sound = sound;
    EasyTask_CreateTask(&gBattle->specialPool, &Tsk_BtlFeat_SplashEnm, NULL, 0, NULL, &args);
}
