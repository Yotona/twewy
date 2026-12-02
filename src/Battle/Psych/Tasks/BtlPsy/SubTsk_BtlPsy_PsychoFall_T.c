#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "SpriteMgr.h"
#include <nitro/math.h>
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyPsychoFallKind {
    /* 0x00 */ s32 animation;
    /* 0x04 */ u16 frames;
    /* 0x06 */ s16 pad_06;
    /* 0x08 */ s32 shake;
    /* 0x0C */ s32 attackId;
    /* 0x10 */ s32 particleCount;
    /* 0x14 */ s32 radiusBase;
    /* 0x18 */ s32 trail;
} BtlPsyPsychoFallKind; // Size: 0x1C

typedef struct BtlPsyPsychoFallArgs {
    /* 0x00 */ BattlePsych* effect;
    /* 0x04 */ s32          index;
    /* 0x08 */ s32          x;
    /* 0x0C */ s32          y;
    /* 0x10 */ s32          z;
    /* 0x14 */ s32          zStep;
} BtlPsyPsychoFallArgs; // Size: 0x18

typedef struct BtlPsyPsychoFall {
    /* 0x000 */ BattlePsych* effect;
    /* 0x004 */ s32          index;
    /* 0x008 */ s32          phase;
    /* 0x00C */ BattleSprite sprite;
    /* 0x06C */ s32          x;
    /* 0x070 */ s32          y;
    /* 0x074 */ s32          z;
    /* 0x078 */ s32          baseZ;
    /* 0x07C */ s32          zStep;
    /* 0x080 */ BattleSprite icon;
    /* 0x0E0 */ u16          variant;
    /* 0x0E2 */ u8           pad_E2[2];
} BtlPsyPsychoFall; // Size: 0xE4

static const BtlPsyPsychoFallKind SubTsk_BtlPsy_PsychoFall_T_Kinds[2] = {
    {100, 2, 0, 0, 333, 2, 0x3000, 0},
    { 94, 4, 0, 1, 334, 4, 0x4000, 1},
};

static const s32 SubTsk_BtlPsy_PsychoFall_T_DebrisAngles[4];
static const s32 SubTsk_BtlPsy_PsychoFall_T_DebrisAnims[2][4];

static void SubTsk_BtlPsy_PsychoFall_T_UpdateIcon(BtlPsyPsychoFall* self);

static const TaskHandle SubTsk_BtlPsy_PsychoFall_T;

s32 SubTsk_BtlPsy_PsychoFall_T_CreateTask(BattlePsych* effect, s32 index, s32 x, s32 y, s32 z, s32 zStep) {
    BtlPsyPsychoFallArgs args;

    args.effect = effect;
    args.index  = index;
    args.x      = x;
    args.y      = y;
    args.z      = z;
    args.zStep  = zStep;
    return BtlPsyUtil_CreateTask(&SubTsk_BtlPsy_PsychoFall_T, &args);
}

static s32 SubTsk_BtlPsy_PsychoFall_T_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlPsyPsychoFallArgs* arg = args;
    BtlPsyPsychoFall*     self;

    switch (stage) {
        default:
        case 0: {
            self = task->data;
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect = arg->effect;
            self->phase  = 0;
            self->index  = arg->index;
            self->zStep  = arg->zStep;
            self->x      = arg->x;
            self->y      = arg->y;
            self->z = self->baseZ = arg->z;
            self->variant         = 0;
            BtlStage_ClampToFloor(&self->x, &self->y, 0, 0);
            BtlPsyAnim_Load(&self->sprite, 2, 1, SubTsk_BtlPsy_PsychoFall_T_Kinds[self->index].animation, 0);
            BtlHit_LoadSpark(0, &self->icon, self->variant);
            BtlSe_PlayAtMainX(53, self->x);
            return 1;
        }
        case 1: {
            BtlPsyPsychoFall* self = task->data;
            switch (self->phase) {
                case 0:
                    self->z += self->zStep;
                    if (self->z >= 0) {
                        BtlSe_PlayAtMainX(54, self->x);
                        self->z     = 0;
                        self->phase = 1;
                        BtlPsyAnim_SetAnim(&self->sprite, SubTsk_BtlPsy_PsychoFall_T_Kinds[self->index].animation + 1, 0);
                        BattlePsychAnimArgs effect;
                        CmnTsk_BtlPsy_Anm_Init(&effect, self->x, self->y - 0x1000, self->z, 2, 93);
                        if (self->index == 0) {
                            CmnTsk_BtlPsy_Anm_SetAffine(&effect, 0, 2048, 2048);
                        }
                        CmnTsk_BtlPsy_Anm_CreateTask(&effect);
                        CmnTsk_BtlPsy_Anm_Init(&effect, self->x, self->y + 0x1000, self->z, 2, 92);
                        if (self->index == 0) {
                            CmnTsk_BtlPsy_Anm_SetAffine(&effect, 0, 2048, 2048);
                        }
                        CmnTsk_BtlPsy_Anm_CreateTask(&effect);
                        if (SubTsk_BtlPsy_PsychoFall_T_Kinds[self->index].shake) {
                            BtlPsy_FldShake_CreateTask();
                        }
                    } else {
                        self->zStep += 819;
                    }
                    break;
                case 1: {
                    s32 angle;
                    s32 rand = RNG_Next(4);
                    s32 trail;
                    s32 radiusBase;
                    s32 i;
                    radiusBase = SubTsk_BtlPsy_PsychoFall_T_Kinds[self->index].radiusBase;
                    trail      = SubTsk_BtlPsy_PsychoFall_T_Kinds[self->index].trail;
                    for (i = 0; i < SubTsk_BtlPsy_PsychoFall_T_Kinds[self->index].particleCount; i++) {
                        s32 tilt;
                        s32 radius;
                        angle  = SubTsk_BtlPsy_PsychoFall_T_DebrisAngles[(rand + i) % 4] + RNG_Next(512) - 256;
                        radius = RNG_Next(3) * 410 + radiusBase;
                        tilt   = 1024;
                        if ((rand + i) % 2) {
                            tilt = -1024;
                        }
                        SubTsk_BtlPsy_BrokenMeteor_CreateTask(self->effect, self->x, self->y, self->z,
                                                              FX_Mul(radius, COS2(FX_SinCosTable_, angle)), tilt,
                                                              -FX_Mul(radius, SIN2(FX_SinCosTable_, angle)),
                                                              SubTsk_BtlPsy_PsychoFall_T_DebrisAnims[self->index][i], trail);
                    }
                    self->phase = 2;
                    break;
                }
                case 2:
                    return 0;
            }
            BtlPsyUtil_AttackAt(&self->effect->streak, (u16)SubTsk_BtlPsy_PsychoFall_T_Kinds[self->index].attackId, self->x,
                                self->y, self->z, 0, 0);
            SubTsk_BtlPsy_PsychoFall_T_UpdateIcon(self);
            BtlSprite_Update(&self->sprite);
            BtlSprite_Update(&self->icon);
            return 1;
        }
        case 2: {
            BtlPsyPsychoFall* self = task->data;
            s32               y    = BtlStage_ToScreenY(0, self->y, self->z);
            BtlSprite_SetPosition(&self->sprite, BtlStage_ToScreenX(0, self->x), y);
            BtlSprite_SetSortKey(&self->sprite, self->y + 0x1F4000);
            BtlSprite_Render(&self->sprite);
            BtlHit_DrawSpark(&self->icon, self->x, self->y);
            return 1;
        }
        case 3: {
            BtlPsyPsychoFall* self = task->data;
            BtlSprite_Release(&self->sprite);
            BtlSprite_Release(&self->icon);
            return 1;
        }
    }
}

/// Re-picks the impact icon's frame from the shard's remaining fall distance.
static void SubTsk_BtlPsy_PsychoFall_T_UpdateIcon(BtlPsyPsychoFall* self) {
    u16 frames = SubTsk_BtlPsy_PsychoFall_T_Kinds[self->index].frames;
    u16 frame  = frames - (FX_Mul(frames << 12, FX_Divide(-self->z, -self->baseZ)) >> 12);

    if (frame == self->variant) {
        return;
    }
    BtlSprite_SetAnim(&self->icon, frame, 1);
}

static char             SubTsk_BtlPsy_PsychoFall_T_TaskName[28] = "SubTsk_BtlPsy_PsychoFall_T";
static const TaskHandle SubTsk_BtlPsy_PsychoFall_T = {SubTsk_BtlPsy_PsychoFall_T_TaskName, SubTsk_BtlPsy_PsychoFall_T_RunTask,
                                                      sizeof(BtlPsyPsychoFall)};
static const s32        SubTsk_BtlPsy_PsychoFall_T_DebrisAngles[4]   = {0x2800, 0x3800, 0x4800, 0x5800};
static const s32        SubTsk_BtlPsy_PsychoFall_T_DebrisAnims[2][4] = {
    {103, 103, 103, 103},
    { 97,  99, 101, 103}
};
