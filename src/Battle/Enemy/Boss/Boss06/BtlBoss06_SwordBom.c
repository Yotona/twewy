#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss06.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "FixedPoint.h"
#include "SpriteMgr.h"
#include <nitro/fx.h>
#include <nitro/mi/cpumem.h>

struct BtlBoss06_SwordBom;

typedef void (*BtlBoss06SwordBomCallback)(struct BtlBoss06_SwordBom*);

typedef struct BtlBoss06_SwordBom {
    /* 0x00 */ BattleSprite              sprite;
    /* 0x60 */ BattleAttackArgs          attackArgs;
    /* 0x68 */ Vec                       position;
    /* 0x74 */ BtlBoss06SwordBomCallback state;
    /* 0x78 */ u16                       unk_78;
    /* 0x7A */ s16                       unk_7A;
    /* 0x7C */ s32                       unk_7C;
    /* 0x80 */ s32                       unk_80;
    /* 0x84 */ s32                       unk_84;
} BtlBoss06_SwordBom; // Size: 0x88

static void func_ov021_020f6260(BtlBoss06_SwordBom* bomb);
static void func_ov021_020f6288(BtlBoss06_SwordBom* bomb);
static void func_ov021_020f62ec(BtlBoss06_SwordBom* bomb);
static void func_ov021_020f6350(BtlBoss06_SwordBom* bomb);
static void func_ov021_020f63fc(BtlBoss06_SwordBom* bomb);
static s32  BtlBoss06_SwordBom_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlBoss06_SwordBom = {"Tsk_BtlBoss06_SwordBom", BtlBoss06_SwordBom_RunTask, sizeof(BtlBoss06_SwordBom)};

static void func_ov021_020f60f4(BtlBoss06_SwordBom* bomb, void (*state)(BtlBoss06_SwordBom*)) {
    bomb->state  = state;
    bomb->unk_78 = 0;
    bomb->unk_7A = 0;
}

static void func_ov021_020f6108(BtlBoss06_SwordBom* bomb) {
    if (bomb->unk_78 == 0) {
        BtlSprite_SetAnimFromTable(&bomb->sprite, 18, 1);
    }
    if (SpriteMgr_IsAnimationFinished(&bomb->sprite.sprite)) {
        BtlSprite_Release(&bomb->sprite);
        if ((gBattle->player)->position.x < ((gBattle->stages[0].width / 2) - I2F(64))) {
            bomb->position.x = (gBattle->stages[0].width / 2) - I2F(84);
            bomb->position.y = (gBattle->stages[0].height / 2) + I2F(176);
        } else if ((gBattle->player)->position.x > ((gBattle->stages[0].width / 2) + I2F(64))) {
            bomb->position.x = (gBattle->stages[0].width / 2) + I2F(84);
            bomb->position.y = (gBattle->stages[0].height / 2) + I2F(176);
        } else {
            bomb->position.x = gBattle->stages[0].width / 2;
            bomb->position.y = (gBattle->stages[0].height / 2) + I2F(128);
        }
        bomb->position.z = 0;
        BtlSprite_LoadFromTable(2, &bomb->sprite, &BtlBoss06_Idens[21], data_ov021_020f75dc, 5, 4, 384);
        bomb->sprite.sprite.animationMode = 2;
        bomb->unk_7C                      = 0;
        func_ov021_020f60f4(bomb, func_ov021_020f6260);
    }
}

static void func_ov021_020f6260(BtlBoss06_SwordBom* bomb) {
    if (SpriteMgr_IsAnimationFinished(&bomb->sprite.sprite)) {
        func_ov021_020f60f4(bomb, func_ov021_020f6288);
    }
}

static void func_ov021_020f6288(BtlBoss06_SwordBom* bomb) {
    if (bomb->unk_78 == 0) {
        BtlSprite_SetAnimFromTable(&bomb->sprite, 6, 1);
        BtlEnmMgr_PlaySe(0, SEIDX_SE_B011_SWORD_BOMB04, bomb->position.x);
    }
    bomb->unk_78++;
    if (SpriteMgr_IsAnimationFinished(&bomb->sprite.sprite)) {
        func_ov021_020f60f4(bomb, func_ov021_020f62ec);
    }
}

static void func_ov021_020f62ec(BtlBoss06_SwordBom* bomb) {
    if (bomb->unk_78 == 0) {
        BtlSprite_SetAnimFromTable(&bomb->sprite, 7, 1);
        BtlEnmMgr_PlaySe(0, SEIDX_SE_B011_SWORD_BOMB05, bomb->position.x);
    }
    bomb->unk_78++;
    if (SpriteMgr_IsAnimationFinished(&bomb->sprite.sprite)) {
        func_ov021_020f60f4(bomb, func_ov021_020f6350);
    }
}

static void func_ov021_020f6350(BtlBoss06_SwordBom* bomb) {
    if (bomb->unk_78 == 0) {
        BtlSprite_SetAnimFromTable(&bomb->sprite, 8, 0);
    }
    bomb->unk_78++;
    if (gBattle->moveSpeed && bomb->unk_80) {
        if (BtlHit_AttackAt(BtlHit_GetAttackInfo(315), &bomb->attackArgs, bomb->position.x, bomb->position.y,
                            bomb->position.z))
        {
            bomb->unk_80 = 0;
        }
    }
    if (bomb->unk_78 >= 30) {
        func_ov021_020f60f4(bomb, func_ov021_020f63fc);
    }
}

static void func_ov021_020f63fc(BtlBoss06_SwordBom* bomb) {
    if (bomb->unk_78 == 0) {
        BtlSprite_SetAnimFromTable(&bomb->sprite, 9, 1);
    }
    bomb->unk_78++;
    if (SpriteMgr_IsAnimationFinished(&bomb->sprite.sprite)) {
        bomb->unk_84 = 0;
    }
}

static s32 BtlBoss06_SwordBom_Init(TaskPool* pool, Task* task, void* args) {
    const Vec*          position = args;
    BtlBoss06_SwordBom* bomb     = task->data;

    MI_CpuSet(bomb, 0, sizeof(*bomb));
    bomb->unk_84                   = 1;
    bomb->unk_80                   = 1;
    bomb->unk_7C                   = 1;
    bomb->position.x               = position->x;
    bomb->position.y               = position->y;
    bomb->position.z               = position->z;
    bomb->attackArgs.power         = 0;
    bomb->attackArgs.powerPercent  = 100;
    bomb->attackArgs.effectPercent = 100;
    BtlSprite_LoadFromTable(1, &bomb->sprite, &BtlBoss06_Idens[14], data_ov021_020f7428, 19, 4, 320);
    func_ov021_020f60f4(bomb, func_ov021_020f6108);
    return bomb->unk_84;
}

static s32 BtlBoss06_SwordBom_Update(TaskPool* pool, Task* task, void* args) {
    BtlBoss06_SwordBom* bomb = task->data;

    if (BtlEnmMgr_IsSpecialActive()) {
        return 0;
    }
    if (bomb->state != NULL) {
        bomb->state(bomb);
    }
    BtlSprite_Update(&bomb->sprite);
    return bomb->unk_84;
}

static s32 BtlBoss06_SwordBom_Render(TaskPool* pool, Task* task, void* args) {
    BtlBoss06_SwordBom* bomb = task->data;

    if (bomb->unk_7C) {
        BtlSprite_SetPosition(&bomb->sprite, BtlStage_ToScreenX(1, bomb->position.x),
                              BtlStage_ToScreenY(1, bomb->position.y, bomb->position.z));
        BtlSprite_SetSortKey(&bomb->sprite, bomb->position.y);
        BtlSprite_Render(&bomb->sprite);
    } else {
        BtlSprite_SetPosition(&bomb->sprite, BtlStage_ToScreenX(0, bomb->position.x),
                              BtlStage_ToScreenY(0, bomb->position.y, bomb->position.z));
        BtlSprite_SetSortKey(&bomb->sprite, 500);
        BtlSprite_Render(&bomb->sprite);
    }
    return 1;
}

static s32 BtlBoss06_SwordBom_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release(task->data);
    return 1;
}

static s32 BtlBoss06_SwordBom_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlBoss06_SwordBom_Init,
        .update     = BtlBoss06_SwordBom_Update,
        .render     = BtlBoss06_SwordBom_Render,
        .cleanup    = BtlBoss06_SwordBom_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}
