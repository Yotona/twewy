#include "Battle/BattleRegion.h"
#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss00.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/File/DatMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/TexVram.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "FixedPoint.h"
#include <nitro/fx/fx_division.h>
#include <nitro/mi/cpumem.h>

typedef struct TaskBoss00_Cross {
    /* 0x00 */ BattleSprite      sprites[2];
    /* 0xC0 */ BattleEnemyActor* unk_C0;
    /* 0xC4 */ BattleAttackArgs  attackArgs;
    /* 0xCC */ Boss00AttackSpawn spawn;
    /* 0xDC */ u8                unk_DC;
    /* 0xDD */ u8                unk_DD[3];
    /* 0xE0 */ s32               unk_E0;
    /* 0xE4 */ s32               unk_E4;
    /* 0xE8 */ s32               unk_E8;
    /* 0xEC */ s32               unk_EC;
    /* 0xF0 */ s32               unk_F0;
    /* 0xF4 */ s32               unk_F4;
    /* 0xF8 */ s32               unk_F8;
    /* 0xFC */ s32               unk_FC;
    /* 0x100 */ s32              unk_100;
    /* 0x104 */ s32              unk_104;
    /* 0x108 */ u32              unk_108;
    /* 0x10C */ u32              unk_10C;
    /* 0x110 */ s32              unk_110;
} TaskBoss00_Cross; // Size: 0x114

static s32 TaskBoss00_Cross_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const BattleSpriteAnim data_ov018_020ff1e8[2] = {
    {1, 3, 2, 0},
    {1, 3, 2, 0},
};

static const TaskHandle Tsk_TaskBoss00_Cross = {"TaskBoss00_Cross", TaskBoss00_Cross_RunTask, sizeof(TaskBoss00_Cross)};

static s32 TaskBoss00_Cross_Init(TaskPool* pool, Task* task, void* args) {
    Boss00AttackArgs* taskArgs = args;
    s32               flipped;
    s32               flipped2;
    TaskBoss00_Cross* boss = task->data;

    MI_CpuSet(boss, 0, sizeof(*boss));
    boss->unk_C0     = (BattleEnemyActor*)taskArgs->owner;
    boss->attackArgs = taskArgs->owner->baseArgs;
    boss->spawn      = *taskArgs->spawn;
    boss->unk_E8     = boss->spawn.position.x;
    boss->unk_EC     = boss->spawn.position.y;
    boss->unk_F0     = boss->spawn.position.z;
    boss->unk_DC     = boss->unk_C0->spriteIndex * 5;
    boss->unk_E0     = 1;
    BtlEnmMgr_LoadSprite(0, &boss->sprites[0], &Boss00Lrg_Idens[2], data_ov018_020ff1e8, 0, boss->unk_DC + 4, 0, 1, 2, 5);
    if (boss->unk_E8 < (gBattle->stages[1].width / 2)) {
        flipped = 1;
    } else {
        flipped = 0;
    }
    BtlSprite_SetFlip(&boss->sprites[0], flipped);
    BtlEnmMgr_LoadSprite(0, &boss->sprites[1], &Boss00Lrg_Idens[2], data_ov018_020ff1e8, 1, 4, 0, 1, 2, 6);
    if (boss->unk_E8 < (gBattle->stages[1].width / 2)) {
        flipped2 = 1;
    } else {
        flipped2 = 0;
    }
    BtlSprite_SetFlip(&boss->sprites[1], flipped2);
    if (boss->sprites[0].flags & 1) {
        boss->unk_F4 = (s32)I2F_RND(boss->spawn.direction) / 20;
    } else {
        boss->unk_F4 = (0 - (s32)I2F_RND(boss->spawn.direction)) / 20;
    }
    boss->unk_F8  = boss->unk_EC + 0x10000;
    boss->unk_FC  = 0;
    boss->unk_100 = ((0 - boss->unk_F4) / boss->spawn.direction) * 360;
    return 1;
}

static void func_ov018_020fc5fc(TaskBoss00_Cross* boss) {
    u16 entryIndex;
    u16 entryIndex2;
    u16 entryIndex3;
    u16 entryIndex4;
    u16 entryIndex5;

    switch ((s32)boss->unk_108 % 50) {
        case 0:
            PaletteMgr_ReleaseResource(*g_PaletteManagers, boss->sprites[0].sprite.paletteData);
            entryIndex                    = boss->unk_DC + 4;
            boss->sprites[0].sprite.unk3C = Data_GetPackEntryData(boss->sprites[0].sprite.resourceData, entryIndex);
            boss->sprites[0].sprite.paletteData =
                PaletteMgr_AcquireContiguous(*g_PaletteManagers, boss->sprites[0].sprite.unk3C, 5, 1);
            break;
        case 10:
            PaletteMgr_ReleaseResource(*g_PaletteManagers, boss->sprites[0].sprite.paletteData);
            entryIndex2                   = boss->unk_DC + 5;
            boss->sprites[0].sprite.unk3C = Data_GetPackEntryData(boss->sprites[0].sprite.resourceData, entryIndex2);
            boss->sprites[0].sprite.paletteData =
                PaletteMgr_AcquireContiguous(*g_PaletteManagers, boss->sprites[0].sprite.unk3C, 5, 1);
            break;
        case 20:
            PaletteMgr_ReleaseResource(*g_PaletteManagers, boss->sprites[0].sprite.paletteData);
            entryIndex3                   = boss->unk_DC + 6;
            boss->sprites[0].sprite.unk3C = Data_GetPackEntryData(boss->sprites[0].sprite.resourceData, entryIndex3);
            boss->sprites[0].sprite.paletteData =
                PaletteMgr_AcquireContiguous(*g_PaletteManagers, boss->sprites[0].sprite.unk3C, 5, 1);
            break;
        case 30:
            PaletteMgr_ReleaseResource(*g_PaletteManagers, boss->sprites[0].sprite.paletteData);
            entryIndex4                   = boss->unk_DC + 7;
            boss->sprites[0].sprite.unk3C = Data_GetPackEntryData(boss->sprites[0].sprite.resourceData, entryIndex4);
            boss->sprites[0].sprite.paletteData =
                PaletteMgr_AcquireContiguous(*g_PaletteManagers, boss->sprites[0].sprite.unk3C, 5, 1);
            break;
        case 40:
            PaletteMgr_ReleaseResource(*g_PaletteManagers, boss->sprites[0].sprite.paletteData);
            entryIndex5                   = boss->unk_DC + 8;
            boss->sprites[0].sprite.unk3C = Data_GetPackEntryData(boss->sprites[0].sprite.resourceData, entryIndex5);
            boss->sprites[0].sprite.paletteData =
                PaletteMgr_AcquireContiguous(*g_PaletteManagers, boss->sprites[0].sprite.unk3C, 5, 1);
            break;
    }
    boss->unk_108++;
}

static s32 TaskBoss00_Cross_Update(TaskPool* pool, Task* task, void* args) {
    const s32         maxAnimSpeed = 0x6000;
    s32               i;
    s32               speed;
    s32               denom;
    s32               animSpeed;
    s32               flipped;
    s32               elapsed;
    TaskBoss00_Cross* boss = task->data;

    if (BtlEnmMgr_IsSpecialActive()) {
        return 0;
    }
    switch (boss->unk_110) {
        case 0:
            if (boss->unk_104 == 0) {
                boss->unk_10C = boss->spawn.unk_0E;
                BtlSe_PlayAtMainX(SEIDX_SE_LBAT_CROSSFLAP, boss->unk_E8);
            }
            func_ov018_020fc5fc(boss);
            if (boss->unk_104 <= (s32)(boss->unk_10C)) {
                boss->unk_104++;
            } else {
                boss->unk_104 = 0;
                boss->unk_110++;
            }
            break;
        case 1:
            if (boss->unk_104 == 0) {
                boss->unk_10C = (2500 / boss->spawn.direction) * 20;
                BtlSe_PlayAtMainX(SEIDX_SE_LBAT_CROSSINITIAL, boss->unk_E8);
            }
            if (boss->unk_104 < 30) {
                elapsed = 0;
            } else {
                elapsed = boss->unk_104 - 30;
            }
            func_02026590(&boss->unk_EC, boss->unk_F8, (u16)(((s32)boss->unk_10C / 2) - elapsed));
            boss->unk_E8 += boss->unk_F4;
            func_02026590(&boss->unk_F4, boss->unk_100, (u16)(boss->unk_10C - boss->unk_104));
            if (BtlEnmAi_AttackAtWithArgs(225, &boss->attackArgs, boss->unk_E8, boss->unk_EC, boss->unk_F0) == 1) {
                BtlSe_PlayAtMainX(SEIDX_SE_LBAT_HIT, boss->unk_E8);
            }
            func_ov018_020fc5fc(boss);
            denom = boss->unk_F4;
            if (denom) {
                if (denom < 0) {
                    denom = 0 - denom;
                }
                animSpeed = ((boss->spawn.direction * FX_Divide(maxAnimSpeed, denom)) / 20) / 10;
                if (animSpeed > maxAnimSpeed) {
                    animSpeed = maxAnimSpeed;
                }
            } else {
                animSpeed = maxAnimSpeed;
            }
            for (i = 0; i < F2I(animSpeed); i++) {
                BtlSprite_Update(&boss->sprites[0]);
            }
            speed = boss->unk_F4;
            if (speed < 0) {
                speed = -speed;
            }
            if (speed < 0x2000) {
                boss->unk_E4 = 0;
            } else {
                boss->unk_E4 = 1;
            }
            if (boss->unk_F4 > 0) {
                flipped = 1;
            } else {
                flipped = 0;
            }
            BtlSprite_SetFlip(&boss->sprites[1], flipped);
            BtlSprite_Update(&boss->sprites[1]);
            if (((boss->spawn.position.x > (gBattle->stages[0].width / 2)) &&
                 (boss->unk_E8 > (gBattle->stages[0].width + 100))) ||
                ((boss->spawn.position.x < (gBattle->stages[0].width / 2)) && (boss->unk_E8 < -100)))
            {
                boss->unk_E0 = 0;
            } else {
                boss->unk_104++;
            }
            break;
    }
    BtlSprite_Update(&boss->sprites[0]);
    BtlSprite_Update(&boss->sprites[0]);
    return boss->unk_E0;
}

static s32 TaskBoss00_Cross_Render(TaskPool* pool, Task* task, void* args) {
    TaskBoss00_Cross* boss    = task->data;
    s32               screenX = BtlStage_ToScreenX(0, boss->unk_E8);
    s32               screenY = BtlStage_ToScreenY(0, boss->unk_EC, boss->unk_F0);
    s32               sortKey = 0x7FFFFFFF - boss->unk_EC;

    BtlSprite_SetPosition(&boss->sprites[0], screenX, screenY);
    BtlSprite_SetSortKey(&boss->sprites[0], sortKey);
    BtlSprite_Render(&boss->sprites[0]);
    if (boss->unk_E4) {
        BtlSprite_SetPosition(&boss->sprites[1], screenX, screenY);
        BtlSprite_SetSortKey(&boss->sprites[1], sortKey);
        BtlSprite_Render(&boss->sprites[1]);
    }
    return 1;
}

static s32 TaskBoss00_Cross_Destroy(TaskPool* pool, Task* task, void* args) {
    TaskBoss00_Cross* boss = task->data;

    BtlSprite_Release(&boss->sprites[0]);
    BtlSprite_Release(&boss->sprites[1]);
    return 1;
}

static s32 TaskBoss00_Cross_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = TaskBoss00_Cross_Init,
        .update     = TaskBoss00_Cross_Update,
        .render     = TaskBoss00_Cross_Render,
        .cleanup    = TaskBoss00_Cross_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}

void TaskBoss00_Cross_CreateTask(Boss00Lrg* boss, Boss00AttackSpawn* spawn) {
    Boss00AttackArgs args;

    args.owner = &boss->base.actor;
    args.spawn = spawn;
    EasyTask_CreateTask(BtlEnmMgr_GetActorPool(&boss->base), &Tsk_TaskBoss00_Cross, NULL, 0, NULL, &args);
}
