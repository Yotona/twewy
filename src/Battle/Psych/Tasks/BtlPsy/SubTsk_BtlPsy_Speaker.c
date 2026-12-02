#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsySpeakerArgs {
    BattlePsych* effect;
    s32          x;
    s32          y;
    s32          kind;
    const s32*   phase;
} BtlPsySpeakerArgs; // Size: 0x14

typedef struct BtlPsySpeaker {
    /* 0x000 */ BattlePsych* effect;
    /* 0x004 */ s32          phase;
    /* 0x008 */ Vec          position;
    /* 0x014 */ s32          kind;
    /* 0x018 */ const s32*   parentPhase;
    /* 0x01C */ BattleSprite sprites[3];
    /* 0x13C */ const Vec2p* scales[3];
    /* 0x148 */ s32          frame;
} BtlPsySpeaker; // Size: 0x14C

static const s32   SubTsk_BtlPsy_Speaker_Anims[2];
static const Vec2p SubTsk_BtlPsy_Speaker_CloseScales[6];
static const Vec2p SubTsk_BtlPsy_Speaker_OpenScales[8];
static const Vec2p SubTsk_BtlPsy_Speaker_PulseScales[9];
static const Vec2p SubTsk_BtlPsy_Speaker_PulseScalesLeft[9];
static const Vec2p SubTsk_BtlPsy_Speaker_PulseScalesRight[9];

static const TaskHandle SubTsk_BtlPsy_Speaker;

s32 SubTsk_BtlPsy_Speaker_CreateTask(BattlePsych* effect, s32 x, s32 y, s32 kind, const s32* phase) {
    BtlPsySpeakerArgs args;

    args.effect = effect;
    args.x      = x;
    args.y      = y;
    args.kind   = kind;
    args.phase  = phase;
    return BtlPsyUtil_CreateTask(&SubTsk_BtlPsy_Speaker, &args);
}

// Nonmatching: phase-2 conditional execution and sprite-loop register allocation differ.
s32 SubTsk_BtlPsy_Speaker_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlPsySpeakerArgs* arg = args;
    BtlPsySpeaker*     self;

    switch (stage) {
        default:
        case 0:
            self = task->data;
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect      = arg->effect;
            self->position.x  = arg->x;
            self->position.y  = arg->y;
            self->position.z  = 0;
            self->kind        = arg->kind;
            self->parentPhase = arg->phase;
            for (s32 i = 0; i < 3; i++) {
                self->scales[i] = NULL;
            }
            self->effect->unk_0A++;
            self->phase = 0;
            BtlPsyAnim_Load(&self->sprites[0], 2, 1, SubTsk_BtlPsy_Speaker_Anims[self->kind], 0);
            self->frame = 0;
            return 1;
        case 1:
            self = task->data;
            switch (self->phase) {
                case 0:
                    if (self->frame == 8) {
                        self->scales[0] = NULL;
                        self->phase     = 1;
                        BtlPsyAnim_SetAnim(&self->sprites[0], SubTsk_BtlPsy_Speaker_Anims[self->kind] + 1, 0);
                        if (self->kind == 0) {
                            BtlPsyAnim_Load(&self->sprites[1], 2, 1, 215, 0);
                            BtlPsyAnim_Load(&self->sprites[2], 2, 1, 216, 0);
                        }
                    } else {
                        self->scales[0] = &SubTsk_BtlPsy_Speaker_OpenScales[self->frame];
                        self->frame++;
                    }
                    break;
                case 1:
                    switch (*self->parentPhase) {
                        case 1:
                            self->phase = 2;
                            self->frame = 0;
                            BtlPsyAnim_SetAnim(&self->sprites[0], SubTsk_BtlPsy_Speaker_Anims[self->kind] + 2, 0);
                            break;
                        case 2:
                            self->phase = 3;
                            self->frame = 0;
                            break;
                    }
                    break;
                case 2:
                    if (*self->parentPhase == 2) {
                        for (s32 i = 0; i < 3; i++) {
                            self->scales[i] = NULL;
                        }
                        self->phase = 3;
                        self->frame = 0;
                        break;
                    }
                    if (self->kind) {
                        self->scales[0] = &SubTsk_BtlPsy_Speaker_PulseScales[self->frame];
                    } else {
                        self->scales[1] = &SubTsk_BtlPsy_Speaker_PulseScalesLeft[self->frame];
                        self->scales[2] = &SubTsk_BtlPsy_Speaker_PulseScalesRight[self->frame];
                    }
                    self->frame++;
                    if (self->frame >= 9) {
                        self->frame = 0;
                    }
                    break;
                case 3:
                    if (self->frame == 6) {
                        return 0;
                    }
                    if (self->frame == 2) {
                        BtlPsyAnim_SetAnim(&self->sprites[0], SubTsk_BtlPsy_Speaker_Anims[self->kind], 0);
                        if (self->kind == 0) {
                            BtlSprite_Release(&self->sprites[1]);
                            BtlSprite_Release(&self->sprites[2]);
                        }
                    }
                    self->scales[0] = &SubTsk_BtlPsy_Speaker_CloseScales[self->frame];
                    self->frame++;
                    break;
            }
            for (s32 i = 0; i < 3; i++) {
                if (Sprite_HasAnimation(&self->sprites[i].sprite)) {
                    BtlSprite_Update(&self->sprites[i]);
                }
            }
            return 1;
        case 2: {
            self           = task->data;
            s32 projectedX = BtlStage_ToScreenX(0, self->position.x);
            s32 projectedY = BtlStage_ToScreenY(0, self->position.y, self->position.z);
            s16 x          = projectedX;
            s16 y          = projectedY;
            s16 topY       = projectedY - 24;
            for (s32 i = 0; i < 3; i++) {
                if (Sprite_HasAnimation(&self->sprites[i].sprite)) {
                    switch (i) {
                        case 1:
                        case 2:
                            BtlSprite_SetPosition(&self->sprites[i], x, topY);
                            break;
                        default:
                            BtlSprite_SetPosition(&self->sprites[i], x, y);
                            break;
                    }
                    if (self->scales[i]) {
                        BtlSprite_SetAffineTransform(&self->sprites[i], 0, self->scales[i]->x, self->scales[i]->y, 0);
                    } else {
                        BtlSprite_SetAffineTransform(&self->sprites[i], 0, 0x1000, 0x1000, 0);
                    }
                    BtlSprite_SetSortKey(&self->sprites[i], self->position.y + i * 0x1000 + 0x1F4000);
                    BtlSprite_Render(&self->sprites[i]);
                }
            }
            return 1;
        }
        case 3:
            self = task->data;
            for (s32 i = 0; i < 3; i++) {
                if (Sprite_HasAnimation(&self->sprites[i].sprite)) {
                    BtlSprite_Release(&self->sprites[i]);
                }
            }
            self->effect->unk_0A--;
            return 1;
    }
}

static const s32        SubTsk_BtlPsy_Speaker_Anims[2]       = {212, 217};
static char             SubTsk_BtlPsy_Speaker_TaskName[24]   = "SubTsk_BtlPsy_Speaker";
static const TaskHandle SubTsk_BtlPsy_Speaker                = {SubTsk_BtlPsy_Speaker_TaskName, SubTsk_BtlPsy_Speaker_RunTask,
                                                                sizeof(BtlPsySpeaker)};
static const Vec2p      SubTsk_BtlPsy_Speaker_CloseScales[6] = {
    {0x1000, 0x1000},
    {0x1000, 0x1000},
    {0x1000, 0x1000},
    {0x1000, 0x1000},
    {  2048,   2048},
    {  2048,   2048}
};

static const Vec2p SubTsk_BtlPsy_Speaker_OpenScales[8] = {
    {  2048,   2048},
    {  2048,   2048},
    {0x2000,   1229},
    {0x2000,   1229},
    {0x1666, 0x1CCD},
    {0x1666, 0x1CCD},
    {0x1000, 0x1000},
    {0x1000, 0x1000}
};

static const Vec2p SubTsk_BtlPsy_Speaker_PulseScales[9] = {
    {0x1000, 0x1000},
    {0x1000, 0x1000},
    {0x1000, 0x1000},
    {0x1333, 0x1000},
    {0x1333, 0x1000},
    {0x1333, 0x1000},
    {0x1000, 0x1333},
    {0x1000, 0x1333},
    {0x1000, 0x1333}
};

static const Vec2p SubTsk_BtlPsy_Speaker_PulseScalesLeft[9] = {
    {0x1000, 0x1000},
    {0x1000, 0x1000},
    {0x1000, 0x1000},
    {0x1333, 0x1333},
    {0x1333, 0x1333},
    {0x1333, 0x1333},
    {0x1333, 0x1333},
    {0x1333, 0x1333},
    {0x1333, 0x1333}
};

static const Vec2p SubTsk_BtlPsy_Speaker_PulseScalesRight[9] = {
    {0x1000, 0x1000},
    {0x1000, 0x1000},
    {0x1000, 0x1000},
    {0x1000, 0x1000},
    {0x1000, 0x1000},
    {0x1000, 0x1000},
    {0x1000, 0x1000},
    {0x1333, 0x1333},
    {0x1333, 0x1333}
};
