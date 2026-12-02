#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyBrilliantArgs {
    /* 0x00 */ Vec2p position;
    /* 0x08 */ s32   engine;
    /* 0x0C */ s32   kind;
    /* 0x10 */ s32   sortKey;
    /* 0x14 */ s32   radius;
    /* 0x18 */ s32   fixedRadius;
    /* 0x1C */ s32   lifetime;
} BtlPsyBrilliantArgs; // Size: 0x20

typedef struct BtlPsyBrilliant {
    /* 0x00 */ BattleSprite sprite;
    /* 0x60 */ Vec2p        position;
    /* 0x68 */ Vec2p        offset;
    /* 0x70 */ s32          kind;
    /* 0x74 */ s32          radius;
    /* 0x78 */ s32          fixedRadius;
    /* 0x7C */ s32          lifetime;
} BtlPsyBrilliant; // Size: 0x80

static const TaskHandle CmnTsk_BtlPsy_EffBrilliant;
static Vec2p            CmnTsk_BtlPsy_EffBrilliant_RandomOffset(s32 radius, s32 fixedRadius);

s32 CmnTsk_BtlPsy_EffBrilliant_CreateTask(s32 x, s32 y, s32 engine, s32 kind, s32 radius, s32 fixedRadius, s32 lifetime) {
    BtlPsyBrilliantArgs args;

    args.position.x  = x;
    args.position.y  = y;
    args.engine      = engine;
    args.kind        = kind;
    args.sortKey     = -1;
    args.radius      = radius;
    args.fixedRadius = fixedRadius;
    args.lifetime    = lifetime;
    return BtlPsyUtil_CreateTask(&CmnTsk_BtlPsy_EffBrilliant, &args);
}

static s32 CmnTsk_BtlPsy_EffBrilliant_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlPsyBrilliantArgs* arg = args;
    BtlPsyBrilliant*     effect;

    switch (stage) {
        default:
        case 0: {
            effect = task->data;
            MI_CpuSet(effect, 0, sizeof(*effect));
            effect->position    = arg->position;
            effect->kind        = arg->kind;
            effect->radius      = arg->radius;
            effect->fixedRadius = arg->fixedRadius;
            effect->lifetime    = arg->lifetime;
            BtlPsyAnim_Load(&effect->sprite, arg->engine, 1, arg->kind, 1);
            BtlSprite_SetSortKey(&effect->sprite, arg->sortKey);
            effect->offset = CmnTsk_BtlPsy_EffBrilliant_RandomOffset(effect->radius, effect->fixedRadius);
            return 1;
        }
        case 1:
            effect = task->data;
            BtlSprite_Update(&effect->sprite);
            if (SpriteMgr_IsAnimationFinished(&effect->sprite.sprite)) {
                effect->offset = CmnTsk_BtlPsy_EffBrilliant_RandomOffset(effect->radius, effect->fixedRadius);
                BtlSprite_Restart(&effect->sprite);
            }
            if (effect->lifetime > 0) {
                if (--effect->lifetime == 0) {
                    return 0;
                }
            }
            return 1;
        case 2:
            effect = task->data;
            BtlSprite_SetPosition(&effect->sprite, (s16)(effect->position.x + effect->offset.x),
                                  (s16)(effect->position.y + effect->offset.y));
            BtlSprite_Render(&effect->sprite);
            return 1;
        case 3:
            effect = task->data;
            BtlSprite_Release(&effect->sprite);
            return 1;
    }
}

static Vec2p CmnTsk_BtlPsy_EffBrilliant_RandomOffset(s32 radius, s32 fixedRadius) {
    Vec2p offset;
    u16   angle;

    if (fixedRadius == 0) {
        radius = RNG_Next(radius + 1);
    }
    angle    = RNG_Next(0x10000);
    offset.x = (radius * FX_CosIdx(angle)) >> 12;
    offset.y = (radius * FX_SinIdx(angle)) >> 12;
    return offset;
}

void CmnTsk_BtlPsy_EffBrilliant_DeleteTask(u32 id) {
    EasyTask_DeleteTask(&gBattle->psychPool, id);
}

BOOL CmnTsk_BtlPsy_EffBrilliant_IsTaskValid(u32* id) {
    return EasyTask_ValidateTaskId(&gBattle->psychPool, id);
}

void CmnTsk_BtlPsy_EffBrilliant_SetPosition(u32 id, s32 x, s32 y) {
    BtlPsyBrilliant* effect = BtlPsyUtil_GetTaskData(id);

    if (effect) {
        effect->position.x = x;
        effect->position.y = y;
    }
}

static char             CmnTsk_BtlPsy_EffBrilliant_TaskName[28] = "CmnTsk_BtlPsy_EffBrilliant";
static const TaskHandle CmnTsk_BtlPsy_EffBrilliant = {CmnTsk_BtlPsy_EffBrilliant_TaskName, CmnTsk_BtlPsy_EffBrilliant_RunTask,
                                                      sizeof(BtlPsyBrilliant)};
