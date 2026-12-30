#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss06.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"
#include "FixedPoint.h"
#include <nitro/fx.h>
#include <nitro/mi/cpumem.h>

struct BtlBoss06_ShotUG;

typedef void (*BtlBoss06ShotUGCallback)(struct BtlBoss06_ShotUG*);

typedef struct BtlBoss06_ShotUG {
    /* 0x00 */ BattleSprite            sprite;
    /* 0x60 */ BattleAttackArgs        attackArgs;
    /* 0x68 */ Vec                     position;
    /* 0x74 */ u16                     unk_74;
    /* 0x76 */ u16                     unk_76;
    /* 0x78 */ u8                      unk_78[2];
    /* 0x7A */ u16                     unk_7A;
    /* 0x7C */ s16                     unk_7C;
    /* 0x7E */ u8                      unk_7E[2];
    /* 0x80 */ s32                     unk_80;
    /* 0x84 */ BtlBoss06ShotUGCallback state;
    /* 0x88 */ u16                     unk_88;
    /* 0x8A */ u8                      unk_8A[2];
    /* 0x8C */ s32                     unk_8C;
    /* 0x90 */ s32                     unk_90;
    /* 0x94 */ s32                     unk_94;
} BtlBoss06_ShotUG; // Size: 0x98

static s32 BtlBoss06_ShotUG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlBoss06_ShotUG = {"Tsk_BtlBoss06_ShotUG", BtlBoss06_ShotUG_RunTask, sizeof(BtlBoss06_ShotUG)};

static void func_ov021_020f5cb4(BtlBoss06_ShotUG* shot, void (*state)(BtlBoss06_ShotUG*)) {
    shot->state  = state;
    shot->unk_88 = 0;
}

static void func_ov021_020f5cc4(BtlBoss06_ShotUG* shot) {
    shot->position.x = shot->position.x + FX_Mul(FX_CosIdx(shot->unk_76), shot->unk_80);
    shot->position.y = shot->position.y - FX_Mul(FX_SinIdx(shot->unk_76), shot->unk_80);
    if (gBattle->moveSpeed && shot->unk_8C) {
        if (BtlHit_AttackAt(BtlHit_GetAttackInfo(shot->unk_7C), &shot->attackArgs, shot->position.x, shot->position.y,
                            shot->position.z))
        {
            shot->unk_8C = 0;
        }
    }
    shot->unk_88++;
    if ((shot->position.x >= -I2F(32)) && (shot->position.x <= I2F(544))) {
        if ((shot->position.y >= 0) && (shot->position.y <= I2F(544))) {
            return;
        }
    }
    shot->unk_90 = 0;
}

static s32 BtlBoss06_ShotUG_Init(TaskPool* pool, Task* task, void* args) {
    const BtlBoss06ShotUGParams* params = args;
    BtlBoss06_ShotUG*            shot;
    u16                          animIndex;

    shot = task->data;
    MI_CpuSet(shot, 0, sizeof(*shot));
    shot->unk_90                   = 1;
    shot->unk_8C                   = 1;
    shot->position.x               = params->position.x;
    shot->position.y               = params->position.y;
    shot->position.z               = params->position.z;
    shot->unk_74                   = params->variant;
    shot->attackArgs.power         = 0;
    shot->attackArgs.powerPercent  = 100;
    shot->attackArgs.effectPercent = 100;
    switch (shot->unk_74) {
        default:
            break;
        case 0:
            shot->unk_76 = 0;
            break;
        case 1:
            shot->unk_76 = 0xE000;
            break;
        case 2:
            shot->unk_76 = 0xC000;
            break;
        case 3:
            shot->unk_76 = 0xA000;
            break;
        case 4:
            shot->unk_76 = 0x8000;
            break;
        case 5:
            animIndex    = 0;
            shot->unk_76 = params->angle;
            break;
    }
    switch (shot->unk_74) {
        default:
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            shot->unk_80 = 0x8000;
            shot->unk_7C = 317;
            shot->unk_7A = 0;
            BtlSprite_LoadFromTable(2, &shot->sprite, &BtlBoss06_Idens[21], data_ov021_020f75dc, 4, 4, 128);
            BtlSprite_SetAffineTransform(&shot->sprite, (u16)(0xC000 - shot->unk_76), 0x1000, 0x1000, 0);
            shot->unk_94 = 1;
            break;
        case 5:
            shot->unk_80 = params->speed;
            shot->unk_7A = params->phase;
            shot->unk_7C = 316;
            BtlSprite_LoadDirect(2, &shot->sprite, &BtlBoss06_Idens[23], 1, 3, 2, 4, animIndex);
            shot->unk_94 = 0;
            break;
    }
    func_ov021_020f5cb4(shot, func_ov021_020f5cc4);
    return shot->unk_90;
}

static s32 BtlBoss06_ShotUG_Update(TaskPool* pool, Task* task, void* args) {
    BtlBoss06_ShotUG* shot = task->data;

    if (BtlEnmMgr_IsSpecialActive()) {
        return 0;
    }
    if (shot->state != NULL) {
        shot->state(shot);
    }
    BtlSprite_Update(&shot->sprite);
    return shot->unk_90;
}

static s32 BtlBoss06_ShotUG_Render(TaskPool* pool, Task* task, void* args) {
    BtlBoss06_ShotUG* shot    = task->data;
    s32               screenX = BtlStage_ToScreenX(0, shot->position.x);
    s32               screenY = BtlStage_ToScreenY(0, shot->position.y, shot->position.z);

    if (shot->unk_94) {
        BtlSprite_SetAffineTransform(&shot->sprite, (u16)(0xC000 - shot->unk_76), 0x1000, 0x1000, 0);
    }
    BtlSprite_SetPosition(&shot->sprite, screenX, screenY);
    BtlSprite_SetSortKey(&shot->sprite, 520);
    BtlSprite_Render(&shot->sprite);
    return 1;
}

static s32 BtlBoss06_ShotUG_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release(task->data);
    return 1;
}

static s32 BtlBoss06_ShotUG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlBoss06_ShotUG_Init,
        .update     = BtlBoss06_ShotUG_Update,
        .render     = BtlBoss06_ShotUG_Render,
        .cleanup    = BtlBoss06_ShotUG_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}
