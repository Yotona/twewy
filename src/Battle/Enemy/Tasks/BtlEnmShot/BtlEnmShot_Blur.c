#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Engine/EasyTask.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlEnmShotBlurArgs {
    BattleEnemyShotSource* source;
    s32                    opacity;
    s32                    decay;
} BtlEnmShotBlurArgs; // Size: 0xC

typedef struct BtlEnmShotBlur {
    /* 0x00 */ BattleSprite sprite;
    /* 0x60 */ Vec          position;
    /* 0x6C */ s32          opacity;
    /* 0x70 */ s32          decay;
} BtlEnmShotBlur; // Size: 0x74

static const TaskHandle Tsk_BtlEnmShot_Blur;

s32 func_ov003_020cd6f4(BattleEnemyShotSource* source, s32 opacity, s32 decay) {
    BtlEnmShotBlurArgs args;

    MI_CpuSet(&args, 0, sizeof(args));
    args.source  = source;
    args.opacity = opacity;
    args.decay   = decay;
    TaskPool* pool;
    if (source->core.owner->base.sprite.sprite.bits_0_1 == 0) {
        pool = &gBattle->mainPool;
    } else {
        pool = &gBattle->subPool;
    }
    return EasyTask_CreateTask(pool, &Tsk_BtlEnmShot_Blur, NULL, 0, NULL, &args);
}

static s32 BtlEnmShot_Blur_Init(BtlEnmShotBlur* self, BtlEnmShotBlurArgs* args) {
    const BattleSpriteDesc* visual = args->source->visual;
    const BattleSpriteAnim* entry  = &visual->table[visual->entry];

    BtlEnmMgr_IsSubScreen(&args->source->core.owner->base.sprite);
    MI_CpuSet(self, 0, sizeof(*self));
    self->position.x = args->source->core.position.x;
    self->position.y = args->source->core.position.y;
    self->position.z = args->source->core.position.z;
    self->opacity    = args->opacity * 32 - 0x1000;
    self->decay      = args->decay * 32 - 0x1000;
    BtlSprite_LoadDirect(BtlEnmMgr_IsSubScreen(&args->source->core.owner->base.sprite) ? 1 : 0, &self->sprite, visual->iden,
                         entry->charDataIndex, entry->animDataIndex, entry->cellDataIndex, visual->paletteEntry,
                         entry->animIndex);
    BtlSprite_SetAnim(&self->sprite, args->source->animation, args->source->animationMode);
    return 1;
}

static s32 BtlEnmShot_Blur_Update(BtlEnmShotBlur* self) {
    if (BtlEnmMgr_IsSpecialActive()) {
        return 0;
    }
    BtlSprite_Update(&self->sprite);
    self->opacity -= self->decay;
    return self->opacity > 0x1000;
}

static s32 BtlEnmShot_Blur_Render(BtlEnmShotBlur* self) {
    if (self->opacity > 0x1000) {
        s16 x, y;
        BtlStage_WorldToScreen(BtlEnmMgr_IsSubScreen(&self->sprite) ? 1 : 0, &x, &y, self->position.x, self->position.y,
                               self->position.z);
        BtlSprite_SetPosition(&self->sprite, x, y);
        BtlSprite_SetSortKey(&self->sprite, 0x7FFFFFFF);
        BtlSprite_RenderTranslucent(&self->sprite, self->opacity >> 12);
    }
    return 1;
}

static s32 BtlEnmShot_Blur_Release(BtlEnmShotBlur* self) {
    BtlSprite_Release(&self->sprite);
    return 1;
}

static s32 BtlEnmShot_Blur_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlEnmShotBlur* self = task->data;

    switch (stage) {
        case 0:
            return BtlEnmShot_Blur_Init(self, args);
        case 1:
            return BtlEnmShot_Blur_Update(self);
        case 2:
            return BtlEnmShot_Blur_Render(self);
        case 3:
            return BtlEnmShot_Blur_Release(self);
        default:
            return 1;
    }
}

static const TaskHandle Tsk_BtlEnmShot_Blur = {"Tsk_BtlEnmShot_Blur", BtlEnmShot_Blur_RunTask, sizeof(BtlEnmShotBlur)};
