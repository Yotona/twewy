#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Engine/EasyTask.h"
#include "Engine/Resources/TexVram.h"
#include "Field/FieldRegion.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlEnmShotSplit {
    /* 0x00 */ BattleEnemyShotSource       source;
    /* 0x2C */ BattleEnemyShotSource       childSource;
    /* 0x58 */ BattleSprite                sprite;
    /* 0xB8 */ s16                         travelFrames;
    /* 0xBA */ u16                         reserved;
    /* 0xBC */ Vec                         target;
    /* 0xC8 */ BattleEnemyShotSplitPattern pattern;
    /* 0xD8 */ s32                         yScale;
} BtlEnmShotSplit; // Size: 0xDC

static const TaskHandle Tsk_BtlEnmShot_Split;

s32 func_ov003_020d2bc0(BattleEnemyShotSplitArgs* args) {
    TaskPool* pool;

    if (args->source->core.owner->base.sprite.sprite.bits_0_1 == 0) {
        pool = &gBattle->mainPool;
    } else {
        pool = &gBattle->subPool;
    }
    return EasyTask_CreateTask(pool, &Tsk_BtlEnmShot_Split, NULL, 0, NULL, args);
}

static s32 BtlEnmShot_Split_Init(BtlEnmShotSplit* self, BattleEnemyShotSplitArgs* args) {
    const BattleSpriteDesc* visual = args->source->visual;

    MI_CpuSet(self, 0, sizeof(*self));
    MI_CpuCopyU8(args->source, &self->source, sizeof(self->source));
    MI_CpuCopyU8(args->childSource, &self->childSource, sizeof(self->childSource));
    self->travelFrames      = args->travelFrames;
    self->target.x          = args->target.x;
    self->target.y          = args->target.y;
    self->target.z          = args->target.z;
    self->pattern.delay     = args->pattern.delay;
    self->pattern.count     = args->pattern.count;
    self->pattern.speed     = args->pattern.speed;
    self->pattern.velocityZ = args->pattern.velocityZ;
    self->pattern.damping   = args->pattern.damping;
    self->yScale            = args->yScale;
    if (visual) {
        const BattleSpriteAnim* entry = &visual->table[visual->entry];
        BtlSprite_LoadDirect(self->source.core.owner->base.sprite.sprite.bits_0_1, &self->sprite, visual->iden,
                             entry->charDataIndex, entry->animDataIndex, entry->cellDataIndex, visual->paletteEntry,
                             entry->animIndex);
        BtlSprite_SetAnim(&self->sprite, self->source.animation, self->source.animationMode);
    }
    return 1;
}

static s32 BtlEnmShot_Split_Update(BtlEnmShotSplit* self) {
    if (func_ov003_020ccb9c(&self->source, &self->sprite)) {
        return 0;
    }
    func_020265d4(&self->source.core.position.x, self->target.x, (u16)self->travelFrames);
    func_020265d4(&self->source.core.position.y, self->target.y, (u16)self->travelFrames);
    func_020265d4(&self->source.core.position.z, self->target.z, (u16)self->travelFrames);
    if (self->travelFrames <= 0) {
        if (self->pattern.delay <= 0) {
            s32 i;
            s32 step = 0x10000 / self->pattern.count;
            i        = 0;
            if (i < self->pattern.count) {
                s32 angle = 0;
                do {
                    self->childSource.core.position.x = self->source.core.position.x;
                    self->childSource.core.position.y = self->source.core.position.y;
                    self->childSource.core.position.z = self->source.core.position.z;
                    func_ov003_020d281c(&self->childSource, FX_Mul(self->pattern.speed, FX_CosIdx((u16)angle)),
                                        FX_Mul(FX_Mul(self->pattern.speed, FX_SinIdx((u16)angle)), self->yScale),
                                        FX_Mul(self->pattern.velocityZ, FX32_ONE), self->pattern.damping);
                    i++;
                    angle += step;
                } while (i < self->pattern.count);
            }
            return 0;
        }
        self->pattern.delay--;
    } else {
        self->travelFrames--;
    }
    if (self->source.visual) {
        BtlSprite_Update(&self->sprite);
    }
    return 1;
}

static s32 BtlEnmShot_Split_Render(BtlEnmShotSplit* self) {
    if (self->source.visual) {
        s16 x, y;
        BtlStage_WorldToScreen(BtlEnmMgr_IsSubScreen(&self->sprite) ? 1 : 0, &x, &y, self->source.core.position.x,
                               self->source.core.position.y, self->source.core.position.z);
        BtlSprite_SetPosition(&self->sprite, x, y);
        BtlSprite_SetSortKey(&self->sprite, 0x7FFFFFFF - self->source.core.position.y);
        BtlSprite_Render(&self->sprite);
    }
    return 1;
}

static s32 BtlEnmShot_Split_Release(BtlEnmShotSplit* self) {
    if (self->source.visual) {
        BtlSprite_Release(&self->sprite);
    }
    return 1;
}

static s32 BtlEnmShot_Split_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlEnmShotSplit* self = task->data;

    switch (stage) {
        case 0:
            return BtlEnmShot_Split_Init(self, args);
        case 1:
            return BtlEnmShot_Split_Update(self);
        case 2:
            return BtlEnmShot_Split_Render(self);
        case 3:
            return BtlEnmShot_Split_Release(self);
        default:
            return 1;
    }
}

static char             BtlEnmShot_Split_TaskName[24] = "Tsk_BtlEnmShot_Split";
static const TaskHandle Tsk_BtlEnmShot_Split = {BtlEnmShot_Split_TaskName, BtlEnmShot_Split_RunTask, sizeof(BtlEnmShotSplit)};
