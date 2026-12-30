#include "Battle/BattleRegion.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss11.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include "Engine/Math/Random.h"
#include "Engine/Resources/TexVram.h"
#include "FixedPoint.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPiranha {
    /* 0x00 */ BattleSprite sprite;
    /* 0x60 */ BtlVec2      position;
    /* 0x68 */ u8           index;
    /* 0x69 */ u8           moveTimer;
    /* 0x6A */ u16          angle;
} BtlPiranha; // Size: 0x6C

static s32 BtlPiranha_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const BinIdentifier data_ov023_020f7868 = {3, "Apl_Mor/Grp_BtlPiranha.bin"};

static const TaskHandle Tsk_BtlPiranha = {"Tsk_BtlPiranha", BtlPiranha_RunTask, sizeof(BtlPiranha)};

static BtlPiranha* gBtlPiranhas[30];

static u16 func_ov023_020f557c(s32 angle) {
    if (angle < 0x1000) {
        return 0;
    }
    if (angle < 0x4000) {
        return 6;
    }
    if (angle < 0x7000) {
        return 7;
    }
    if (angle < 0x9000) {
        return 1;
    }
    if (angle < 0xC000) {
        return 4;
    }
    if (angle < 0xF000) {
        return 3;
    }
    return 0;
}

static u16 func_ov023_020f55c8(BtlPiranha* piranha) {
    return FX_Atan2Idx(gBattle->player->position.y - piranha->position.y, gBattle->player->position.x - piranha->position.x);
}

static s32 func_ov023_020f5600(BtlPiranha* piranha, BtlPiranha* piranha2) {
    s32 posX  = piranha2->position.x;
    s32 posX2 = piranha->position.x;

    if (((posX - 0x10000) < posX2) && (posX2 < (posX + 0x10000))) {
        s32 posY = piranha2->position.y;
        if (((posY - I2F(16)) < piranha->position.y) && (piranha->position.y < (posY + I2F(16)))) {
            return 1;
        }
    }
    return 0;
}

static s32 func_ov023_020f5644(BtlPiranha* piranha) {
    s32 end;
    s32 index;

    if (piranha->index < 15) {
        index = 0;
        end   = 15;
    } else {
        index = 15;
        end   = 30;
    }
    for (; index < end; index++) {
        if ((index != piranha->index) && func_ov023_020f5600(piranha, gBtlPiranhas[index])) {
            return 1;
        }
    }
    return 0;
}

static s32 BtlPiranha_Init(TaskPool* pool, Task* task, void* args) {
    BattleSpriteAnimation anim;
    BtlPiranha*           piranha = task->data;
    BattleStage*          camera  = &gBattle->stages[0];

    MI_CpuSet(piranha, 0, sizeof(*piranha));
    piranha->index               = *(const u8*)args;
    gBtlPiranhas[piranha->index] = piranha;
    piranha->position.x          = I2F(RNG_Next(F2I(camera->width) - 31) + 16);
    piranha->position.y          = I2F(RNG_Next(F2I(camera->height) - 31) + 16);
    piranha->angle               = func_ov023_020f55c8(piranha);
    piranha->moveTimer           = RNG_Next(120) / 10;
    BtlSprite_InitAnim(&anim.anim, piranha->sprite.sprite.bits_0_1, &data_ov023_020f7868);
    u16 animId           = func_ov023_020f557c(piranha->angle);
    u16 roll             = RNG_Next(3);
    anim.anim.animIndex  = animId + 1;
    anim.anim.unk_20     = roll + 4;
    anim.anim.bits_10_11 = 0;
    anim.anim.unk_1C     = 1;
    anim.anim.unk_26     = 2;
    anim.anim.unk_28     = 3;
    anim.animTable       = 0;
    anim.anim.unk_02.raw = (anim.anim.unk_02.raw & ~0xC00) | 0xC00;
    BtlSprite_Load(&piranha->sprite, &anim);
    return 1;
}

static u16 func_ov023_020f57ec(BattleSprite* sprite) {
    if (sprite->sprite.animIndex <= 2) {
        return 2;
    }
    if (sprite->sprite.animIndex <= 5) {
        return 5;
    }
    return 8;
}

static s32 BtlPiranha_Update(TaskPool* pool, Task* task, void* args) {
    BtlVec2     previous;
    BtlPiranha* piranha;
    s32         i;
    u16         angle;
    s32         roll;

    piranha = task->data;
    if (BtlEnmMgr_IsSpecialActive()) {
        return 1;
    }
    if (data_ov023_020f7c60) {
        return 1;
    }
    if (piranha->moveTimer) {
        piranha->moveTimer--;
        BtlMgr_MoveByAngle(&piranha->position.x, &piranha->position.y, piranha->angle, 0x119A);
    } else {
        previous           = piranha->position;
        piranha->moveTimer = 12;
        angle              = piranha->angle;
        piranha->angle     = func_ov023_020f55c8(piranha);
        if (((u32)RNG_Next(128) >> 6)) {
            roll = RNG_Next(0x2000);
        } else {
            roll = -RNG_Next(0x2000);
        }
        for (i = 0; i < 4; i++) {
            BtlMgr_MoveByAngle(&piranha->position.x, &piranha->position.y, piranha->angle, 0x119A);
            if (func_ov023_020f5644(piranha) == 0) {
                break;
            }
            piranha->position = previous;
            piranha->angle += roll;
        }
        if (func_02026528(piranha->angle, angle) >= 0x3000) {
            BtlSprite_SetAnim(&piranha->sprite, func_ov023_020f57ec(&piranha->sprite) + 0, 0);
        } else if (BtlSprite_SetAnim(&piranha->sprite, func_ov023_020f557c(piranha->angle), 0)) {
            piranha->sprite.sprite.frameTimer = RNG_Next(310) / 10 + 1;
        }
    }
    if (piranha->position.y < 0) {
        piranha->position.y = 0;
    }
    BtlSprite_Update(&piranha->sprite);
    return 1;
}

static s32 BtlPiranha_Render(TaskPool* pool, Task* task, void* args) {
    s16         screenX;
    s16         screenY;
    BtlPiranha* piranha = task->data;

    if (BtlEnmMgr_IsSpecialActive()) {
        return 1;
    }
    BtlStage_WorldToScreen(BtlEnmMgr_GetSpriteStageIndex(&piranha->sprite), &screenX, &screenY, piranha->position.x,
                           piranha->position.y, I2F(16));
    s32 distanceY = 0x801FFFFF - piranha->position.y;
    BtlSprite_SetPosition(&piranha->sprite, screenX, screenY);
    BtlSprite_SetSortKey(&piranha->sprite, distanceY);
    BtlSprite_Render(&piranha->sprite);
    return 1;
}

static s32 BtlPiranha_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release(&((BtlPiranha*)task->data)->sprite);
    return 1;
}

static s32 BtlPiranha_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlPiranha_Init,
        .update     = BtlPiranha_Update,
        .render     = BtlPiranha_Render,
        .cleanup    = BtlPiranha_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}

s32 BtlPiranha_CreateTask(s32 unused0, s32 index) {
    s8 args = index;

    return EasyTask_CreateTask(&gBattle->subPool, &Tsk_BtlPiranha, NULL, 0, NULL, &args);
}
