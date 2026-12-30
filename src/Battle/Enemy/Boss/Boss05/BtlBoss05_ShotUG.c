#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss05.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/File/DatMgr.h"
#include "FixedPoint.h"
#include <nitro/fx.h>
#include <nitro/mi/cpumem.h>

struct BtlBoss05_ShotUG;

typedef void (*BtlBoss05ShotUGCallback)(struct BtlBoss05_ShotUG*);

typedef struct BtlBoss05_ShotUG {
    /* 0x00 */ BattleSprite            sprite;
    /* 0x60 */ BattleAttackArgs        attackArgs;
    /* 0x68 */ Data*                   unk_68;
    /* 0x6C */ u8                      unk_6C[4];
    /* 0x70 */ Vec                     position;
    /* 0x7C */ u16                     unk_7C;
    /* 0x7E */ u16                     unk_7E;
    /* 0x80 */ s32                     unk_80;
    /* 0x84 */ BtlBoss05ShotUGCallback state;
    /* 0x88 */ s16                     unk_88;
    /* 0x8A */ u16                     unk_8A;
    /* 0x8C */ s32                     unk_8C;
    /* 0x90 */ s32                     unk_90;
} BtlBoss05_ShotUG; // Size: 0x94

static s32 BtlBoss05_ShotUG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlBoss05_ShotUG = {"Tsk_BtlBoss05_ShotUG", BtlBoss05_ShotUG_RunTask, sizeof(BtlBoss05_ShotUG)};

static void func_ov020_020f6154(BtlBoss05_ShotUG* shot, void (*state)(BtlBoss05_ShotUG*)) {
    shot->state  = state;
    shot->unk_8A = 0;
}

static void func_ov020_020f6164(BtlBoss05_ShotUG* shot) {
    shot->position.x = shot->position.x + FX_Mul(FX_CosIdx(shot->unk_7E), shot->unk_80);
    shot->position.y = shot->position.y - FX_Mul(FX_SinIdx(shot->unk_7E), shot->unk_80);
    if (gBattle->moveSpeed && shot->unk_8C) {
        if (BtlHit_AttackAt(BtlHit_GetAttackInfo(shot->unk_88), &shot->attackArgs, shot->position.x, shot->position.y,
                            shot->position.z))
        {
            shot->unk_8C = 0;
        }
    }
    shot->unk_8A++;
    if ((shot->position.x >= -I2F(32)) && (shot->position.x <= I2F(544))) {
        if ((shot->position.y >= 0) && (shot->position.y <= I2F(544))) {
            return;
        }
    }
    shot->unk_90 = 0;
}

// Nonmatching
static s32 BtlBoss05_ShotUG_Init(TaskPool* pool, Task* task, void* args) {
    BtlBoss05_ShotUG*  shot     = task->data;
    BtlBoss05ShotArgs* shotArgs = args;
    s32                index;
    s32                paletteEntry;

    MI_CpuSet(shot, 0, sizeof(*shot));
    shot->unk_90                   = 1;
    shot->unk_8C                   = 1;
    shot->position.x               = shotArgs->position.x;
    shot->position.y               = shotArgs->position.y;
    shot->position.z               = shotArgs->position.z;
    shot->unk_7C                   = shotArgs->unk_0C;
    shot->attackArgs.power         = 0;
    shot->attackArgs.powerPercent  = 100;
    shot->attackArgs.effectPercent = 100;
    switch (shot->unk_7C) {
        default:
            break;
        case 0:
            shot->unk_7E = 0xE000;
            index        = 22;
            break;
        case 1:
            shot->unk_7E = 0xC000;
            index        = 21;
            break;
        case 2:
            shot->unk_7E = 0xA000;
            index        = 22;
            break;
        case 3:
            index        = 16;
            shot->unk_7E = shotArgs->angle;
            shot->unk_88 = 312;
            paletteEntry = 4;
            break;
        case 4:
            index        = 16;
            shot->unk_7E = shotArgs->angle;
            shot->unk_88 = 308;
            paletteEntry = 5;
            break;
        case 5:
            index        = 16;
            shot->unk_7E = shotArgs->angle;
            shot->unk_88 = 309;
            paletteEntry = 6;
            break;
        case 6:
            index        = 16;
            shot->unk_7E = shotArgs->angle;
            shot->unk_88 = 310;
            paletteEntry = 7;
            break;
    }
    if (shot->unk_7C && (shot->unk_7C != 1) && (shot->unk_7C != 2)) {
        shot->unk_80 = 0x2000;
        BtlEnmMgr_LoadSprite(0, &shot->sprite, &BtlBoss05_Idens[2], data_ov020_020f6e4c, index, paletteEntry, 16, 1, 2,
                             data_ov020_020f6f2c[index]);
    } else {
        shot->unk_80 = 0x8000;
        shot->unk_88 = 313;
        BtlEnmMgr_LoadSprite(0, &shot->sprite, &BtlBoss05_Idens[2], data_ov020_020f6e4c, index, 4, 160, 1, 2,
                             data_ov020_020f6f2c[index]);
    }
    func_ov020_020f6154(shot, func_ov020_020f6164);
    if ((shot->unk_7E > 0x4000) && (shot->unk_7E < 0xC000)) {
        BtlSprite_SetFlip(&shot->sprite, 0);
    } else {
        BtlSprite_SetFlip(&shot->sprite, 1);
    }
    return shot->unk_90;
}

static s32 BtlBoss05_ShotUG_Update(TaskPool* pool, Task* task, void* args) {
    BtlBoss05_ShotUG* shot = task->data;

    if (BtlEnmMgr_IsSpecialActive()) {
        return 0;
    }
    if (shot->state != NULL) {
        shot->state(shot);
    }
    BtlSprite_Update(&shot->sprite);
    return shot->unk_90;
}

static s32 BtlBoss05_ShotUG_Render(TaskPool* pool, Task* task, void* args) {
    BtlBoss05_ShotUG* shot = task->data;

    BtlSprite_SetPosition(&shot->sprite, BtlStage_ToScreenX(0, shot->position.x),
                          BtlStage_ToScreenY(0, shot->position.y, shot->position.z));
    BtlSprite_SetSortKey(&shot->sprite, 0x7FFFFFFF - shot->position.y);
    BtlSprite_Render(&shot->sprite);
    return 1;
}

static s32 BtlBoss05_ShotUG_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlBoss05_ShotUG* shot = task->data;

    DatMgr_ReleaseData(shot->unk_68);
    BtlSprite_Release(&shot->sprite);
    return 1;
}

static s32 BtlBoss05_ShotUG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlBoss05_ShotUG_Init,
        .update     = BtlBoss05_ShotUG_Update,
        .render     = BtlBoss05_ShotUG_Render,
        .cleanup    = BtlBoss05_ShotUG_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}
