#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss05.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include "Engine/File/DatMgr.h"
#include "Engine/Math/Random.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "FixedPoint.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

static void func_ov020_020f16e0(BtlBoss05_RG* rg);
static void func_ov020_020f1708(BtlBoss05_RG* rg);
static s32  BtlBoss05_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlBoss05_RG = {"Tsk_BtlBoss05_RG", BtlBoss05_RG_RunTask, sizeof(BtlBoss05_RG)};

u16                  data_ov020_020f7644;
static u16           gBoss05RGSfxTimer;
static BtlBoss05_RG* gBoss05RGParts[2]; // by spriteIndex

static void func_ov020_020f1080(BtlBoss05_RG* rg, void (*callback)(BtlBoss05_RG*)) {
    BtlEnmAi_ResetState(&rg->base);
    rg->unk_298 = callback;
    rg->unk_294 = 0;
    rg->unk_28C = 0;
}

static void func_ov020_020f10a4(BtlBoss05_RG* rg, u16 animIndex, s32 playOnce) {
    BtlSprite_Release(&rg->base.sprite);
    // Retail reads the template from memory instead of folding its constant fields, so it is read through a cast.
    BtlEnmMgr_LoadSprite(1, &rg->base.sprite, (&data_ov020_020f6f0c)->iden, (&data_ov020_020f6f0c)->table, animIndex, 0,
                         (&data_ov020_020f6f0c)->charTiles, 0, 2, data_ov020_020f6f1c[animIndex]);
    Sprite_ChangePalette(&rg->base.sprite.sprite, 1, rg->unk_288, 5, 1);
    rg->base.sprite.basePaletteSource = rg->base.sprite.sprite.unk3C;
    rg->base.sprite.basePalette       = rg->base.sprite.sprite.paletteData;
    if (playOnce & 1) {
        rg->base.sprite.sprite.animationMode = 2;
    } else {
        rg->base.sprite.sprite.animationMode = 1;
    }
}

static void func_ov020_020f1158(BtlBoss05_RG* rg) {
    if (gBattle->state == 2) {
        func_ov020_020f1080(rg, func_ov020_020f1708);
    }
}

// Nonmatching
static void func_ov020_020f1188(BtlBoss05_RG* rg) {
    switch (rg->unk_294) {
        case 0:
            func_ov020_020f10a4(rg, 4, 1);
            rg->unk_294++;
            break;
        case 1:
            if (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite)) {
                rg->unk_2AC = 1;
                BtlEnmMgr_LoadSprite(1, &rg->sprite_220, &BtlBoss05_Idens[2], data_ov020_020f6e4c, 17, 4, 28, 1, 2,
                                     (data_ov020_020f6f2c)[17]);
                rg->sprite_220.sprite.animationMode = 1;
                if (rg->unk_2A8 == 0) {
                    rg->unk_280 = -44;
                    BtlSprite_SetFlip(&rg->sprite_220, 0);
                } else {
                    rg->unk_280 = 44;
                    BtlSprite_SetFlip(&rg->sprite_220, 1);
                }
                rg->unk_282 = -43;
                BtlEnmMgr_PlaySe(1, SEIDX_SE_B010_SWORD_BOMB01, rg->base.actor.position.x);
                rg->unk_294++;
                gBoss05RGSfxTimer = 0;
            }
            break;
        case 2:
            gBoss05RGSfxTimer++;
            if (gBoss05RGSfxTimer >= 6) {
                BtlEnmMgr_PlaySe(1, SEIDX_SE_B010_SWORD_BOMB01, rg->base.actor.position.x);
                gBoss05RGSfxTimer = 0;
            }
            if (rg->unk_28C > 30) {
                BtlSprite_Release(&rg->sprite_220);
                rg->unk_280 = 0;
                rg->unk_282 = 0;
                BtlEnmMgr_LoadSprite(1, &rg->sprite_220, &BtlBoss05_Idens[2], data_ov020_020f6e4c, 20, 4, 28, 1, 2,
                                     (data_ov020_020f6f2c)[20]);
                rg->sprite_220.sprite.animationMode = 1;
                if (rg->unk_2A8 == 0) {
                    BtlSprite_SetFlip(&rg->sprite_220, 0);
                } else {
                    BtlSprite_SetFlip(&rg->sprite_220, 1);
                }
                rg->unk_294++;
            }
            rg->unk_28C++;
            break;
        case 3:
            gBoss05RGSfxTimer++;
            if (gBoss05RGSfxTimer >= 12) {
                BtlEnmMgr_PlaySe(1, SEIDX_SE_B010_SWORD_BOMB02, rg->base.actor.position.x);
                gBoss05RGSfxTimer = 0;
            }
            if (rg->unk_28C > 60) {
                BtlEnmMgr_PlaySe(1, SEIDX_SE_B010_LASER, rg->base.actor.position.x);
                BtlEnmAi_PlaySe(&rg->base, SEIDX_KITA_N_BTL_ATCS02);
                BtlSprite_Release(&rg->sprite_220);
                rg->unk_2AC = 0;
                func_ov020_020f10a4(rg, 5, 1);
                rg->unk_294++;
                EasyTask_CreateTask(&gBattle->subPool, &Tsk_BtlBoss05_ShotRG, NULL, 0, NULL, &rg->unk_29C);
            }
            rg->unk_28C++;
            break;
        case 4:
            if (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite)) {
                func_ov020_020f1080(rg, func_ov020_020f1708);
            }
            break;
    }
}

static void func_ov020_020f14c8(BtlBoss05_RG* rg) {
    s32 hitX;

    rg->unk_28C++;
    if (rg->unk_2B0 && (rg->unk_28C > 43)) {
        if (rg->unk_2A8 == 0) {
            hitX = rg->base.actor.position.x - I2F(136);
        } else {
            hitX = rg->base.actor.position.x + I2F(136);
        }
        if (BtlHit_AttackAt(BtlHit_GetAttackInfo(311), &rg->base.actor.baseArgs, hitX, (gBattle->partner)->position.y, 0)) {
            rg->unk_2B0 = 0;
        }
    }
    switch (rg->unk_294) {
        case 0:
            BtlEnmAi_PlaySe(&rg->base, SEIDX_KITA_N_BTL_ATCS01);
            func_ov020_020f10a4(rg, 6, 1);
            rg->unk_294++;
            rg->unk_2B0 = 1;
            break;
        case 1:
            if (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite)) {
                func_ov020_020f10a4(rg, 7, 1);
                BtlEnmMgr_PlaySe(1, SEIDX_SE_B010_SHITA_SASHI, rg->base.actor.position.x);
                rg->unk_294++;
            }
            break;
        case 2:
            if (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite)) {
                func_ov020_020f1080(rg, func_ov020_020f1708);
            }
            break;
    }
}

static void func_ov020_020f160c(BtlBoss05_RG* rg) {
    if (rg->unk_28C == 0) {
        func_ov020_020f10a4(rg, 1, 1);
        BtlEnmMgr_PlaySe(1, SEIDX_SE_B010_ATAMA_IDOU, rg->base.actor.position.x);
    }
    rg->unk_28C++;
    if (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite)) {
        func_ov020_020f10a4(rg, 2, 0);
        data_ov020_020f7644 = 1;
        func_ov020_020f1080(rg, func_ov020_020f16e0);
    }
}

static void func_ov020_020f1690(BtlBoss05_RG* rg) {
    if (rg->unk_28C == 0) {
        func_ov020_020f10a4(rg, 3, 1);
    }
    rg->unk_28C++;
    if (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite)) {
        func_ov020_020f1080(rg, func_ov020_020f1708);
    }
}

static void func_ov020_020f16e0(BtlBoss05_RG* rg) {
    if (data_ov020_020f7644 == 0) {
        func_ov020_020f1080(rg, func_ov020_020f1690);
    }
}

static void func_ov020_020f1708(BtlBoss05_RG* rg) {
    if (rg->unk_28C == 0) {
        func_ov020_020f10a4(rg, 0, 0);
        rg->unk_290 = BtlEnmAi_RollIdleTime(&rg->base);
    }
    rg->unk_28C++;
    if (rg->unk_28C >= rg->unk_290) {
        if (BtlEnmAi_RollAttack(&rg->base)) {
            if (RNG_Next(100) < 50) {
                func_ov020_020f1080(rg, func_ov020_020f1188);
            } else {
                func_ov020_020f1080(rg, func_ov020_020f14c8);
            }
        } else {
            if (RNG_Next(100) < 50) {
                func_ov020_020f1080(rg, func_ov020_020f160c);
            } else {
                rg->unk_28C = 1;
                rg->unk_290 = BtlEnmAi_RollIdleTime(&rg->base);
            }
        }
    }
}

static void func_ov020_020f17cc(BtlBoss05_RG* rg) {
    if (data_ov020_020f7644 == 0) {
        rg->base.actor.flags &= ~0x10;
    } else {
        rg->base.actor.flags |= 0x10;
    }
}

static void func_ov020_020f17f0(BtlBoss05_RG* rg) {
    if (rg->base.spriteIndex == 0) {
        if (data_ov020_020f7644 == 0) {
            func_ov020_020f1080(rg, func_ov020_020f1708);
        } else {
            func_ov020_020f1080(rg, func_ov020_020f16e0);
        }
    } else {
        func_ov020_020f1080(rg, func_ov020_020f17cc);
    }
}

static void func_ov020_020f1844(BtlBoss05_RG* rg) {
    if ((rg->unk_28C == 0) && gBoss05PendingScreen && (gBattle->encounterId != 20) && (rg->base.actor.flags & 0x2000)) {
        BtlEnmAi_GrantRewards(&rg->base);
        gBoss05PendingScreen = 0;
    }
    rg->unk_28C++;
}

static void func_ov020_020f18b4(BtlBoss05_RG* rg) {
    if (rg->base.spriteIndex == 1) {
        rg->base.actor.flags |= 0x10;
    }
    if ((rg->base.spriteIndex == 0) && (rg->unk_28C == 0)) {
        func_ov020_020f10a4(rg, 0, 0);
        rg->unk_28C++;
    }
    if ((gBattle->flags & BATTLE_FLAG_SPECIAL) == 0) {
        if (rg->base.spriteIndex == 0) {
            func_ov020_020f1080(rg, func_ov020_020f1708);
        } else {
            rg->base.actor.flags &= ~0x10;
            func_ov020_020f1080(rg, func_ov020_020f17cc);
        }
    }
}

// Nonmatching
static s32 BtlBoss05_RG_Init(TaskPool* pool, Task* task, void* args) {
    BattleEnemySpawn spawn;
    Data*            data;
    s32              flags;
    BtlBoss05_RG*    rg = task->data;

    MI_CpuSet(rg, 0, sizeof(*rg));
    BtlEnmMgr_InitActor(&rg->base, args);
    rg->unk_2B4 = 1;
    rg->unk_2AC = 0;
    if (rg->base.spriteIndex == 0) {
        gBoss05RGParts[0] = rg;
        if (BinMgr_FindById(&BtlBoss05_Idens[0]) == NULL) {
            data = DatMgr_LoadPackEntry(2, NULL, 0, &BtlBoss05_Idens[0], 5, 0);
        } else {
            data = DatMgr_LoadPackEntryDirect(2, &BtlBoss05_Idens[0], 5, 0);
        }
        rg->unk_284 = data;
        rg->unk_288 = Data_GetPackEntryData(data, 1);
        // Read through a cast for the same reason as in func_ov020_020f10a4.
        BattleSpriteDesc* desc = (const BattleSpriteDesc*)&data_ov020_020f6f0c;
        BtlEnmMgr_LoadSprite(1, &rg->base.sprite, desc->iden, desc->table, desc->entry, 0, desc->charTiles, 0, 2,
                             data_ov020_020f6f1c[desc->entry]);
        rg->base.sprite.sprite.animationMode = 1;
        Sprite_ChangePalette(&rg->base.sprite.sprite, 1, rg->unk_288, 5, 1);
        rg->base.sprite.basePaletteSource = rg->base.sprite.sprite.unk3C;
        rg->base.sprite.basePalette       = rg->base.sprite.sprite.paletteData;
        BtlEnmAi_AddToSubList(&rg->base);
        rg->base.actor.flags |= 0x40000000;
        s32 stageWidth = gBattle->stages[1].width;
        if (gBattle->encounterId == 20) {
            rg->base.actor.position.x = (stageWidth / 2) + I2F(43);
            rg->base.homeX            = (stageWidth / 2) + I2F(43);
            rg->base.actor.position.y = gBattle->stages[1].centerY + 0x70000;
            rg->base.homeY            = rg->base.actor.position.y;
            rg->unk_29C               = rg->base.actor.position.x - I2F(88);
            rg->unk_2A8               = 0;
            spawn.x                   = rg->base.actor.position.x - I2F(32);
            flags                     = gBattle->flags | BATTLE_FLAG_SCRIPTED_END;
        } else {
            rg->base.actor.position.x = (stageWidth / 2) - I2F(43);
            rg->base.homeX            = (stageWidth / 2) - I2F(43);
            rg->base.actor.position.y = gBattle->stages[1].centerY + 0x62000;
            rg->base.homeY            = rg->base.actor.position.y;
            rg->unk_29C               = rg->base.actor.position.x + I2F(88);
            rg->unk_2A8               = 1;
            spawn.x                   = rg->base.actor.position.x + I2F(32);
            flags                     = gBattle->flags | BATTLE_FLAG_SILENT_READY;
        }
        gBattle->flags            = flags;
        rg->base.actor.position.z = 0;
        rg->base.homeZ            = 0;
        rg->unk_2A0               = rg->base.actor.position.y + I2F(80);
        rg->unk_2A4               = rg->base.actor.position.z - I2F(80);
        BtlEnmMgr_SpawnBossBar(&rg->base.actor);
        rg->base.actor.flags |= 0x8000000;
        gBattle->goal = 1;
        func_ov020_020f1080(rg, func_ov020_020f1158);
        spawn.sprite = 1;
        spawn.group  = rg->base.group;
        spawn.flags  = (spawn.flags & ~1) | 1;
        spawn.y      = rg->base.actor.position.y + I2F(16);
        spawn.z      = -I2F(64);
        BtlEnmMgr_SpawnPair(&Tsk_BtlBoss05_RG, NULL, &spawn, NULL);
    } else {
        gBoss05RGParts[1] = rg;
        BtlEnmAi_AddToSubList(&rg->base);
        rg->base.actor.flags |= 0x48000000;
        func_ov020_020f1080(rg, func_ov020_020f17cc);
    }
    return 1;
}

static s32 BtlBoss05_RG_Update(TaskPool* pool, Task* task, void* args) {
    BtlBoss05_RG* rg = task->data;

    switch (BtlActor_PopPendingCommand(&rg->base.actor)) {
        default:
            break;
        case 1:
        case 2:
            func_ov020_020f1080(rg, func_ov020_020f17f0);
            break;
        case 3:
            func_ov020_020f1080(rg, func_ov020_020f1844);
            break;
        case 6:
            func_ov020_020f1080(rg, func_ov020_020f18b4);
            break;
        case 4:
        case 5:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
            break;
    }
    if (rg->unk_298 != NULL) {
        rg->unk_298(rg);
    }
    if (rg->base.spriteIndex == 0) {
        s32 partner = (gBattle->partner)->position.x;
        if (rg->base.actor.position.x > partner) {
            rg->base.actor.isFlipped = 0;
        }
        if (rg->base.actor.position.x < partner) {
            rg->base.actor.isFlipped = 1;
        }
        BtlActor_UpdateEffects(1, &rg->base.actor);
        BtlSprite_Update(&rg->base.sprite);
        if (rg->unk_2AC) {
            BtlSprite_Update(&rg->sprite_220);
        }
    }
    return rg->unk_2B4;
}

static s32 BtlBoss05_RG_Render(TaskPool* pool, Task* task, void* args) {
    BtlBoss05_RG* rg = task->data;

    if (rg->base.spriteIndex) {
        return 1;
    }
    if (BtlEnmMgr_IsSpecialActive()) {
        if (rg->unk_2AC) {
            BtlSprite_Release(&rg->sprite_220);
            rg->unk_2AC = 0;
        }
        return 1;
    }
    if (rg->unk_2A8 == 0) {
        BtlSprite_SetFlip(&rg->base.sprite, 0);
    } else {
        BtlSprite_SetFlip(&rg->base.sprite, 1);
    }
    if ((rg->base.actor.flags & 0x1000) || (gBoss05RGParts[1]->base.actor.flags & 0x1000)) {
        rg->base.actor.flags &= ~0x1000;
        gBoss05RGParts[1]->base.actor.flags &= ~0x1000;
        rg->base.sprite.paletteTimer = 12;
        rg->base.sprite.flags |= 0x1000;
        BtlSprite_SetPaletteMode(&rg->base.sprite, 2);
    }
    s32 screenX = BtlStage_ToScreenX(1, rg->base.actor.position.x);
    s32 screenY = BtlStage_ToScreenY(1, rg->base.actor.position.y, rg->base.actor.position.z);
    BtlSprite_SetPosition(&rg->base.sprite, screenX, screenY);
    rg->base.actor.screenX = screenX;
    rg->base.actor.screenY = screenY;
    BtlSprite_SetSortKey(&rg->base.sprite, 0x7FFFFFFF - rg->base.actor.position.y);
    BtlSprite_Render(&rg->base.sprite);
    rg->base.actor.screenX = screenX;
    rg->base.actor.screenY = screenY;
    if (rg->unk_2AC) {
        BtlSprite_SetPosition(&rg->sprite_220, (s16)(screenX + rg->unk_280), (s16)(screenY + rg->unk_282));
        BtlSprite_SetSortKey(&rg->sprite_220, 1);
        BtlSprite_Render(&rg->sprite_220);
    }
    return 1;
}

static s32 BtlBoss05_RG_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlBoss05_RG* rg = task->data;

    if (rg->base.spriteIndex == 0) {
        BtlEnmAi_ReleaseSubAttackSlot(&rg->base);
        BtlEnmAi_RemoveFromSubList(&rg->base);
        BtlSprite_Release(&rg->base.sprite);
        DatMgr_ReleaseData(rg->unk_284);
    } else {
        BtlEnmAi_RemoveFromSubList(&rg->base);
    }
    return 1;
}

static s32 BtlBoss05_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlBoss05_RG_Init,
        .update     = BtlBoss05_RG_Update,
        .render     = BtlBoss05_RG_Render,
        .cleanup    = BtlBoss05_RG_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}
