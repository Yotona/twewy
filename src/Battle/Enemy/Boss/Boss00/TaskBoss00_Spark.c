#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss00.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Engine/EasyTask.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct TaskBoss00_Spark {
    /* 0x00 */ BattleSprite      sprite;
    /* 0x60 */ Boss00AttackSpawn spawn;
    /* 0x70 */ BattleEnemyActor* owner;
} TaskBoss00_Spark; // Size: 0x74

static s32 func_ov018_020fd9a0(TaskPool* pool, Task* task, void* args, s32 stage);

static const u32 data_ov018_020ff298[2] = {
    0x400028,
    0x400040,
};

static const BattleSpriteAnim data_ov018_020ff2a0[4] = {
    {4, 6, 5, 0},
    {4, 6, 5, 1},
    {4, 6, 5, 2},
    {4, 6, 5, 3},
};

const TaskHandle Tsk_TaskBoss00_Spark = {"TaskBoss00_Spark", func_ov018_020fd9a0, sizeof(TaskBoss00_Spark)};

static u8 data_ov018_020ff658;

static s32 func_ov018_020fd9a0(TaskPool* pool, Task* task, void* args, s32 stage) {
    s16               screenX;
    s16               screenY;
    TaskBoss00_Spark* boss          = task->data;
    BattleEnemyActor* existingOwner = boss->owner;

    switch (stage) {
        case 0:
            MI_CpuSet(boss, 0, sizeof(*boss));
            data_ov018_020ff658++;
            if (data_ov018_020ff658 > 1) {
                return 0;
            }
            if (BtlEnmMgr_IsSpecialActive()) {
                return 0;
            }
            boss->spawn = *(const Boss00AttackSpawn*)args;
            boss->owner = func_ov003_020cb42c(0, 33, 0);
            if (boss->owner == NULL) {
                return 0;
            }
            BtlSprite_LoadFromTable(1, &boss->sprite, &data_ov018_020fec90[boss->owner->spriteIndex], data_ov018_020ff2a0,
                                    boss->spawn.unk_0E, 19, ((u16*)(data_ov018_020ff298))[boss->spawn.unk_0E]);
            BtlSprite_SetAnimFromTable(&boss->sprite, boss->spawn.unk_0E, 1);
            BtlSe_PlayAtSubX(SEIDX_SE_SBAT_SPARK, boss->spawn.position.x);
            if (boss->spawn.direction) {
                BtlSprite_SetFlip(&boss->sprite, 1);
            } else {
                BtlSprite_SetFlip(&boss->sprite, 0);
            }
            break;
        case 1:
            if (BtlEnmMgr_IsSpecialActive()) {
                return 0;
            }
            if (SpriteMgr_IsAnimationFinished(&boss->sprite.sprite)) {
                return 0;
            }
            BtlSprite_Update(&boss->sprite);
            break;
        case 2:
            if (BtlEnmMgr_IsSpecialActive()) {
                return 0;
            }
            BtlStage_WorldToScreen(1, &screenX, &screenY, boss->spawn.position.x, boss->spawn.position.y,
                                   boss->spawn.position.z);
            if (boss->spawn.unk_0E) {
                BtlSprite_SetPosition(&boss->sprite, screenX, screenY);
                BtlSprite_SetSortKey(&boss->sprite, 0x7FFFFFFF);
            } else {
                BtlSprite_SetPosition(&boss->sprite, ((boss->spawn.position.x) * 16) >> 0x10,
                                      (boss->spawn.position.y * 16) >> 0x10);
                BtlSprite_SetSortKey(&boss->sprite, 0);
            }
            BtlSprite_Render(&boss->sprite);
            break;
        case 3:
            data_ov018_020ff658--;
            if (existingOwner == NULL) {
                return 1;
            }
            if (boss->sprite.sprite.frameInfoCallback != 0) {
                BtlSprite_Release(&boss->sprite);
            }
            break;
        default:
            break;
    }
    return 1;
}
