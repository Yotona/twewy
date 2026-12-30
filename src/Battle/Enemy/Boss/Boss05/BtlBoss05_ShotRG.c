#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss05.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/File/DatMgr.h"
#include <nitro/fx.h>
#include <nitro/mi/cpumem.h>

struct BtlBoss05_ShotRG;

typedef void (*BtlBoss05ShotRGCallback)(struct BtlBoss05_ShotRG*);

typedef struct BtlBoss05_ShotRG {
    /* 0x00 */ BattleSprite            sprite;
    /* 0x60 */ BattleAttackArgs        attackArgs;
    /* 0x68 */ Data*                   unk_68;
    /* 0x6C */ u8                      unk_6C[4];
    /* 0x70 */ Vec                     position;
    /* 0x7C */ BtlBoss05ShotRGCallback state;
    /* 0x80 */ u16                     unk_80;
    /* 0x82 */ u16                     unk_82;
    /* 0x84 */ s32                     unk_84;
    /* 0x88 */ s32                     unk_88;
} BtlBoss05_ShotRG; // Size: 0x8C

static s32 BtlBoss05_ShotRG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlBoss05_ShotRG = {"Tsk_BtlBoss05_ShotRG", BtlBoss05_ShotRG_RunTask, sizeof(BtlBoss05_ShotRG)};

static void func_ov020_020f5e58(BtlBoss05_ShotRG* shot, void (*state)(BtlBoss05_ShotRG*)) {
    shot->state  = state;
    shot->unk_82 = 0;
}

static void func_ov020_020f5e68(BtlBoss05_ShotRG* shot) {
    u16 angle;

    if (shot->unk_80 == 0) {
        angle = 0xA000;
    } else {
        angle = 0xE000;
    }
    shot->position.x = shot->position.x + FX_Mul(FX_CosIdx(angle), 1 << 0xE);
    shot->position.z = shot->position.z + FX_Mul(-FX_SinIdx(angle), 1 << 0xE);
    if (shot->unk_84 && (BtlHit_AttackAt(BtlHit_GetAttackInfo(307), &shot->attackArgs, shot->position.x,
                                         (gBattle->partner)->position.y, shot->position.z)))
    {
        shot->unk_84 = 0;
    }
    shot->unk_82++;
    if (shot->unk_82 > 24) {
        shot->unk_88 = 0;
    }
}

static s32 BtlBoss05_ShotRG_Init(TaskPool* pool, Task* task, void* args) {
    BtlBoss05ShotArgs* shotArgs = args;
    BtlBoss05_ShotRG*  shot     = task->data;

    MI_CpuSet(shot, 0, sizeof(*shot));
    shot->unk_88                   = 1;
    shot->unk_84                   = 1;
    shot->position.x               = shotArgs->position.x;
    shot->position.y               = shotArgs->position.y;
    shot->position.z               = shotArgs->position.z;
    shot->unk_80                   = shotArgs->unk_0C;
    shot->attackArgs.power         = 0;
    shot->attackArgs.powerPercent  = 100;
    shot->attackArgs.effectPercent = 100;
    BtlEnmMgr_LoadSprite(1, &shot->sprite, &BtlBoss05_Idens[2], data_ov020_020f6e4c, 22, 4, 160, 1, 2,
                         ((const volatile s16*)data_ov020_020f6f2c)[22]);
    func_ov020_020f5e58(shot, func_ov020_020f5e68);
    if (shot->unk_80 == 1) {
        BtlSprite_SetFlip(&shot->sprite, 1);
    }
    return shot->unk_88;
}

static s32 BtlBoss05_ShotRG_Update(TaskPool* pool, Task* task, void* args) {
    BtlBoss05_ShotRG* shot = task->data;

    if (BtlEnmMgr_IsSpecialActive()) {
        return 0;
    }
    if (shot->state != NULL) {
        shot->state(shot);
    }
    BtlSprite_Update(&shot->sprite);
    return shot->unk_88;
}

static s32 BtlBoss05_ShotRG_Render(TaskPool* pool, Task* task, void* args) {
    BtlBoss05_ShotRG* shot = task->data;

    BtlSprite_SetPosition(&shot->sprite, BtlStage_ToScreenX(1, shot->position.x),
                          BtlStage_ToScreenY(1, shot->position.y, shot->position.z));
    BtlSprite_SetSortKey(&shot->sprite, 0x7FFFFFFF - shot->position.y);
    BtlSprite_Render(&shot->sprite);
    return 1;
}

static s32 BtlBoss05_ShotRG_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlBoss05_ShotRG* shot = task->data;

    DatMgr_ReleaseData(shot->unk_68);
    BtlSprite_Release(&shot->sprite);
    return 1;
}

static s32 BtlBoss05_ShotRG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlBoss05_ShotRG_Init,
        .update     = BtlBoss05_ShotRG_Update,
        .render     = BtlBoss05_ShotRG_Render,
        .cleanup    = BtlBoss05_ShotRG_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}
