#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlCollision.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss05.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "FixedPoint.h"
#include "SpriteMgr.h"
#include <nitro/math.h>
#include <nitro/mi/cpumem.h>

struct BtlBoss05_BindShot;

typedef void (*BtlBoss05BindShotCallback)(struct BtlBoss05_BindShot*);

typedef struct BtlBoss05_BindShot {
    /* 0x000 */ BattleEnemyActor          base;
    /* 0x1C0 */ BattleAttackArgs          attackArgs;
    /* 0x1C8 */ s32                       unk_1C8;
    /* 0x1CC */ u8                        unk_1CC[4];
    /* 0x1D0 */ s32                       unk_1D0;
    /* 0x1D4 */ BtlBoss05BindShotCallback unk_1D4;
    /* 0x1D8 */ s32                       unk_1D8;
    /* 0x1DC */ s32                       unk_1DC;
    /* 0x1E0 */ u16                       unk_1E0;
    /* 0x1E2 */ s16                       unk_1E2;
    /* 0x1E4 */ s32                       unk_1E4;
    /* 0x1E8 */ s32                       unk_1E8;
    /* 0x1EC */ s32                       unk_1EC;
} BtlBoss05_BindShot; // Size: 0x1F0

static void func_ov020_020f684c(BtlBoss05_BindShot* shot);
static void func_ov020_020f68ec(BtlBoss05_BindShot* shot);
static void func_ov020_020f698c(BtlBoss05_BindShot* shot);
static void func_ov020_020f69f0(BtlBoss05_BindShot* shot);
static s32  BtlBoss05_BindShot_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlBoss05_BindShot = {"Tsk_BtlBoss05_BindShot", BtlBoss05_BindShot_RunTask, sizeof(BtlBoss05_BindShot)};

static void func_ov020_020f65c4(BtlBoss05_BindShot* shot, void (*callback)(BtlBoss05_BindShot*)) {
    BtlEnmAi_ResetState(&shot->base);
    shot->unk_1D4 = callback;
    shot->unk_1D0 = 0;
    shot->unk_1C8 = 0;
}

static void func_ov020_020f65e8(BtlBoss05_BindShot* shot) {
    BattleActor* mainActor = gBattle->player;

    if ((u16)(shot->unk_1E0 - FX_Atan2Idx(mainActor->position.y - shot->base.actor.position.y,
                                          mainActor->position.x - shot->base.actor.position.x)) < I2F(8))
    {
        shot->unk_1E0 -= 0x200;
    } else {
        shot->unk_1E0 += 0x200;
    }
}

static void func_ov020_020f6648(BtlBoss05_BindShot* shot, s32 y) {
    shot->base.actor.position.x += FX_Mul(FX_CosIdx(shot->unk_1E0), y);
    shot->base.actor.position.y += FX_Mul(FX_SinIdx(shot->unk_1E0), y);
}

static s32 func_ov020_020f66c4(BtlBoss05_BindShot* shot) {
    s32 distanceX = (gBattle->stages[0].width / 2) - shot->base.actor.position.x;
    s32 distanceY = ((gBattle->stages[0].height / 2) + I2F(96)) - shot->base.actor.position.y;
    s32 result    = 0;

    if ((u16)(shot->unk_1E0 - FX_Atan2Idx(distanceY, distanceX)) < 0x8000) {
        shot->unk_1E0 -= 0x200;
    } else {
        shot->unk_1E0 += 0x200;
    }
    distanceX = ABS(distanceX);
    if (distanceX < 0x3000) {
        distanceY = ABS(distanceY);
        if (distanceY < 0x3000) {
            result = 1;
        }
    }
    return result;
}

static void func_ov020_020f6760(BtlBoss05_BindShot* shot) {
    func_ov020_020f65e8(shot);
    func_ov020_020f6648(shot, 0x3000);
    if (shot->unk_1D8 == 0) {
        func_ov020_020f65c4(shot, func_ov020_020f69f0);
    } else if (gBattle->moveSpeed &&
               (BtlHit_AttackAt(BtlHit_GetAttackInfo(319), &shot->attackArgs, shot->base.actor.position.x,
                                shot->base.actor.position.y, shot->base.actor.position.z)))
    {
        func_ov020_020f65c4(shot, func_ov020_020f684c);
        shot->unk_1E2      = gBattle->moveSpeed;
        gBattle->moveSpeed = 0;
        gBoss05BindMode    = 2;
        BtlEnmMgr_PlaySe(0, SEIDX_SE_B011_KOUSOKU_DAN03, shot->base.actor.position.x);
    }
    shot->unk_1D8--;
}

// Nonmatching
static void func_ov020_020f684c(BtlBoss05_BindShot* shot) {
    BattleActor* mainActor = gBattle->player;

    shot->unk_1DC += 128;
    if (shot->unk_1DC >= 0x2000) {
        shot->unk_1DC = 0x2000;
        func_ov020_020f65c4(shot, func_ov020_020f68ec);
        shot->base.actor.flags &= ~0x10;
        shot->base.actor.flags &= ~0x20;
        BtlCollision_SetDisabled(&shot->base.collider, 0);
    }
    s32 posY              = shot->base.actor.position.y;
    s32 posY2             = mainActor->position.y;
    mainActor->position.x = mainActor->position.x + ((shot->base.actor.position.x - mainActor->position.x) >> 1);
    mainActor->position.y += (posY - posY2) >> 1;
    BtlStage_SetCameraTarget(0, mainActor->position.x, mainActor->position.y, 0);
}

static void func_ov020_020f68ec(BtlBoss05_BindShot* shot) {
    BattleActor* mainActor = gBattle->player;

    if (shot->unk_1C8 == 0) {
        shot->unk_1DC = 0x1000;
        BtlSprite_SetAnimFromTable(&shot->base.sprite, 1, 0);
    }
    if (func_ov020_020f66c4(shot)) {
        gBoss05BindMode = 3;
        func_ov020_020f65c4(shot, func_ov020_020f698c);
    }
    func_ov020_020f6648(shot, 0x800);
    mainActor->position.x = shot->base.actor.position.x;
    mainActor->position.y = shot->base.actor.position.y;
    BtlStage_SetCameraTarget(0, mainActor->position.x, mainActor->position.y, 0);
}

static void func_ov020_020f698c(BtlBoss05_BindShot* shot) {
    BattleActor* mainActor = gBattle->player;

    shot->unk_1C8++;
    mainActor->position.x = shot->base.actor.position.x;
    mainActor->position.y = shot->base.actor.position.y;
    if (shot->unk_1C8 > 240) {
        func_ov020_020f65c4(shot, func_ov020_020f69f0);
    }
    BtlStage_SetCameraTarget(0, mainActor->position.x, mainActor->position.y, 0);
}

static void func_ov020_020f69f0(BtlBoss05_BindShot* shot) {
    if (shot->unk_1C8 == 0) {
        shot->unk_1D8 = -1;
        BtlSprite_SetAnimFromTable(&shot->base.sprite, 2, 1);
        BtlEnmMgr_PlaySe(0, SEIDX_SE_B011_KOUSOKU_DAN02, shot->base.actor.position.x);
        if (gBattle->moveSpeed == 0) {
            gBattle->moveSpeed = shot->unk_1E2;
        }
    }
    shot->unk_1C8++;
    if (SpriteMgr_IsAnimationFinished(&shot->base.sprite.sprite)) {
        gBoss05BindMode = 0;
        shot->unk_1EC   = 0;
    }
}

static s32 BtlBoss05_BindShot_Init(TaskPool* pool, Task* task, void* args) {
    BattleEnemySpawn*   cmd  = args;
    BtlBoss05_BindShot* shot = task->data;

    MI_CpuSet(shot, 0, sizeof(*shot));
    shot->unk_1E0 = 0x4000;
    cmd->sprite   = 0;
    BtlEnmMgr_InitActor(&shot->base, args);
    BattleSpriteDesc* desc         = BtlEnmMgr_GetSpriteDesc(&shot->base);
    shot->unk_1E8                  = 1;
    shot->unk_1EC                  = 1;
    shot->unk_1E4                  = 0;
    shot->unk_1D8                  = 180;
    shot->unk_1DC                  = 0x1000;
    shot->attackArgs.power         = 0;
    shot->attackArgs.powerPercent  = 100;
    shot->attackArgs.effectPercent = 100;
    BtlEnmAi_AddToMainList(&shot->base);
    shot->base.actor.flags |= 0x30;
    BtlSprite_LoadFromTable(0, &shot->base.sprite, desc->iden, desc->table, desc->entry, (desc->paletteEntry),
                            desc->charTiles);
    BtlCollision_Add(&shot->base.collider, 1, shot->base.actor.radius, shot->base.actor.height);
    BtlCollision_SetDisabled(&shot->base.collider, 1);
    func_ov020_020f65c4(shot, func_ov020_020f6760);
    gBoss05BindMode = 1;
    return 1;
}

static s32 BtlBoss05_BindShot_Update(TaskPool* pool, Task* task, void* args) {
    BtlBoss05_BindShot* shot = task->data;

    if (BtlEnmMgr_IsSpecialActive()) {
        return 0;
    }
    switch (BtlActor_PopPendingCommand(&shot->base.actor)) {
        case 1:
        case 2:
            break;
        case 3:
            BtlCollision_SetDisabled(&shot->base.collider, 1);
            func_ov020_020f65c4(shot, func_ov020_020f69f0);
            break;
    }
    if ((shot->unk_1D4 != func_ov020_020f69f0) && (gBoss05BindMode == 4)) {
        func_ov020_020f65c4(shot, func_ov020_020f69f0);
    }
    if (shot->unk_1D4 != NULL) {
        shot->unk_1D4(shot);
    }
    BtlCollision_SetPosition(&shot->base.collider, shot->base.actor.position.x, shot->base.actor.position.y,
                             shot->base.actor.position.z);
    BtlSprite_Update(&shot->base.sprite);
    return shot->unk_1EC;
}

static s32 BtlBoss05_BindShot_Render(TaskPool* pool, Task* task, void* args) {
    s16                 posX;
    BtlBoss05_BindShot* shot    = task->data;
    s32                 screenX = BtlStage_ToScreenX(0, shot->base.actor.position.x);
    s32                 screenY = BtlStage_ToScreenY(0, shot->base.actor.position.y, shot->base.actor.position.z);

    BtlSprite_SetAffineTransform(&shot->base.sprite, 0, shot->unk_1DC, shot->unk_1DC, 1);
    s16 posY = (u16)screenY;
    posX     = (u16)screenX;
    BtlSprite_SetPosition(&shot->base.sprite, posX, posY);
    shot->base.actor.screenX = posX;
    shot->base.actor.screenY = posY;
    BtlSprite_SetSortKey(&shot->base.sprite, 480);
    BtlSprite_Render(&shot->base.sprite);
    return 1;
}

static s32 BtlBoss05_BindShot_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlBoss05_BindShot* shot = task->data;

    gBoss05BindMode = 0;
    if (gBattle->moveSpeed == 0) {
        gBattle->moveSpeed = shot->unk_1E2;
    }
    BtlCollision_Remove(&shot->base.collider);
    BtlSprite_Release(&shot->base.sprite);
    BtlEnmAi_RemoveFromMainList(&shot->base);
    return 1;
}

static s32 BtlBoss05_BindShot_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlBoss05_BindShot_Init,
        .update     = BtlBoss05_BindShot_Update,
        .render     = BtlBoss05_BindShot_Render,
        .cleanup    = BtlBoss05_BindShot_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}
