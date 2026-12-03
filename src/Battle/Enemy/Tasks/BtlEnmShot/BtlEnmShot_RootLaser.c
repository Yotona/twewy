#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "Engine/Sound/SndMgr.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlEnmShotRootLaser {
    /* 0x00 */ BattleEnemyShotSource owner;  // the source snapshot
    /* 0x2C */ BattleEnemyShotSource source; // the root shot source
    /* 0x58 */ u16                   kind;
    /* 0x5A */ u16                   reserved5A;
    /* 0x5C */ BattleSprite          sprite;
    /* 0xBC */ s16                   spacing;
    /* 0xBE */ s16                   horizontalMin;
    /* 0xC0 */ s16                   horizontalMax;
    /* 0xC2 */ s16                   verticalMin;
    /* 0xC4 */ s16                   verticalMax;
    /* 0xC6 */ u16                   reservedC6;
    /* 0xC8 */ s32                   speed;
    /* 0xCC */ s16                   delay;
    /* 0xCE */ s16                   length;
    /* 0xD0 */ BattleList            list; // the roots placed so far
    /* 0xD8 */ s16                   timer;
    /* 0xDA */ s16                   state;
    /* 0xDC */ s16                   override; // 2 forces the next root downwards, other non-zero values upwards
    /* 0xDE */ u16                   reservedDE;
    /* 0xE0 */ SndMgrSeIdx           sound;
    /* 0xE4 */ SndMgrSeIdx           sound2;
} BtlEnmShotRootLaser; // Size: 0xE8

static const TaskHandle Tsk_BtlEnmShot_RootLaser;

void func_ov003_020d1538(BattleEnemyShotRootLaserArgs* args) {
    EasyTask_CreateTask(&gBattle->mainPool, &Tsk_BtlEnmShot_RootLaser, NULL, 0, NULL, args);
}

/// Lays the roots of the beam across the screen from the shot's position, alternating a vertical and a horizontal
/// root, and stops once the next root would fall outside the camera.
// Nonmatching: the compiled body is longer than the original.
static s32 func_ov003_020d1570(BtlEnmShotRootLaser* self) {
    BattleActor* target = gBattle->player;
    BattleStage* camera = &gBattle->stages[0];
    u16          parity = 0;
    s32          scale;
    s32          x, y, z;
    s32          limit;
    s32          half;
    u16          angle;
    s32          result;

    half  = FX32_CONVERT(target->height);
    z     = self->owner.core.position.z;
    x     = self->owner.core.position.x;
    y     = self->owner.core.position.y;
    limit = target->position.y - (half >> 1) - z;
    while (x <= camera->width && x >= 0) {
        parity = (u16)((parity + 1) % 2);
        if (parity == 0) {
            f32 jitter = RNG_Next(self->verticalMax - self->verticalMin + 1) > 0
                             ? 0.5f + (f32)(RNG_Next(self->verticalMax - self->verticalMin + 1) << 12)
                             : (f32)(RNG_Next(self->verticalMax - self->verticalMin + 1) << 12) - 0.5f;
            scale      = FX32_CONVERT(self->verticalMin) + (s32)jitter;
            angle      = (y < limit) ? 0xC000 : 0x4000;
            if (self->override) {
                angle          = (self->override == 2) ? 0xC000 : 0x4000;
                self->override = 0;
            }
            result = func_ov003_020d1228(&self->source, &self->list, angle, x, y, z, 0x1000, scale);
            if (angle == 0xC000) {
                x += FX_Mul(scale, FX32_CONVERT(self->spacing));
            } else {
                x += FX_Mul(scale, FX32_CONVERT(-self->spacing));
            }
        } else {
            f32 jitter = RNG_Next(self->horizontalMax - self->horizontalMin + 1) > 0
                             ? 0.5f + (f32)(RNG_Next(self->horizontalMax - self->horizontalMin + 1) << 12)
                             : (f32)(RNG_Next(self->horizontalMax - self->horizontalMin + 1) << 12) - 0.5f;
            scale      = FX32_CONVERT(self->horizontalMin) + (s32)jitter;
            angle      = (self->owner.core.owner->base.sprite.flags & BTL_SPRITE_FLAG_FLIPPED) ? 0x8000 : 0;
            result     = func_ov003_020d1228(&self->source, &self->list, angle, x, y, z, scale, 0x1000);
            if (angle == 0x8000) {
                x += FX_Mul(scale, FX32_CONVERT(self->spacing));
            } else {
                x += FX_Mul(scale, FX32_CONVERT(-self->spacing));
            }
        }
        if (result == -1) {
            return 0;
        }
    }
    return 1;
}

static s32 BtlEnmShot_RootLaser_Init(BtlEnmShotRootLaser* self, BattleEnemyShotRootLaserArgs* args) {
    MI_CpuSet(self, 0, sizeof(*self));
    MI_CpuCopyU8(args->source, &self->owner, sizeof(BattleEnemyShotSource));
    self->owner.animation = args->ownerAnimation;
    MI_CpuCopyU8(args->childSource, &self->source, sizeof(BattleEnemyShotSource));
    self->source.animation = args->childAnimation;
    self->kind             = args->kind;
    self->spacing          = args->spacing;
    self->horizontalMin    = args->horizontalMin;
    self->horizontalMax    = args->horizontalMax;
    self->verticalMin      = args->verticalMin;
    self->verticalMax      = args->verticalMax;
    self->speed            = args->speed;
    self->delay            = args->delay;
    self->length           = args->length;
    self->override         = args->override;
    self->sound            = args->sound;
    self->sound2           = args->sound2;
    BtlList_Init(&self->list);
    if (args->animation >= 0) {
        const BattleSpriteDesc* visual = args->childSource->visual;
        const BattleSpriteAnim* entry  = &visual->table[visual->entry];
        BtlSprite_LoadDirect(2, &self->sprite, visual->iden, entry->charDataIndex, entry->animDataIndex, entry->cellDataIndex,
                             visual->paletteEntry, entry->animIndex);
        BtlSprite_SetAnim(&self->sprite, args->animation, self->source.animationMode);
    }
    func_ov003_020d1570(self);
    self->timer = self->delay;
    return 1;
}

static s32 BtlEnmShot_RootLaser_Update(BtlEnmShotRootLaser* self) {
    if (BtlEnmMgr_IsSpecialActive()) {
        return 0;
    }
    switch (self->state) {
        case 0: {
            s32 flags = self->owner.core.owner->base.actor.flags;
            if ((flags & ACTOR_FLAG_STAGGERED) || (flags & ACTOR_FLAG_DEFEATED) || (flags & ACTOR_FLAG_LAUNCHED) ||
                (flags & ACTOR_FLAG_HELD))
            {
                return 0;
            }
            self->timer--;
            if (self->timer >= 0) {
                break;
            }
            if (SndMgr_IsSEPlaying(self->sound) == FALSE && self->sound != 1388) {
                BtlSe_PlayPanned(self->sound, BtlStage_ToScreenX(0, self->owner.core.position.x));
            }
            if (SndMgr_IsSEPlaying(self->sound2) == FALSE && self->sound2 != 1388) {
                BtlSe_PlayPanned(self->sound2, BtlStage_ToScreenX(0, self->owner.core.position.x));
            }
            BattleEnemyShotRoot* root = BtlList_GetHead(&self->list);
            if (root == NULL) {
                return 0;
            }
            func_ov003_020d07a8(&self->owner, &self->list, root, self->kind, self->spacing,
                                self->horizontalMax > self->verticalMax ? self->horizontalMax : self->verticalMax, self->speed,
                                self->length);
            self->state++;
            break;
        }
        case 1:
            if (BtlList_GetHead(&self->list) == NULL) {
                return 0;
            }
            break;
    }
    if (self->sprite.sprite.resourceData) {
        BtlSprite_Update(&self->sprite);
        if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
            BtlSprite_Release(&self->sprite);
            self->sprite.sprite.resourceData = NULL;
        }
    }
    return 1;
}

static s32 BtlEnmShot_RootLaser_Render(BtlEnmShotRootLaser* self) {
    s16 x, y;
    s32 rootX, rootY, rootZ;

    if (self->sprite.sprite.resourceData) {
        BattleEnemyShotRoot* root = BtlList_GetHead(&self->list);
        if (root == NULL) {
            return 1;
        }
        func_ov003_020d11b8(root, NULL, NULL, NULL, &rootX, &rootY, &rootZ);
        BtlStage_WorldToScreen(0, &x, &y, rootX, rootY, rootZ);
        BtlSprite_SetPosition(&self->sprite, x, y);
        BtlSprite_SetSortKey(&self->sprite, 0);
        BtlSprite_Render(&self->sprite);
    }
    return 1;
}

static s32 BtlEnmShot_RootLaser_Release(BtlEnmShotRootLaser* self) {
    func_ov003_020d117c(&self->list);
    if (self->sprite.sprite.resourceData) {
        BtlSprite_Release(&self->sprite);
    }
    return 1;
}

static s32 BtlEnmShot_RootLaser_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlEnmShotRootLaser* self = task->data;

    switch (stage) {
        case 0:
            return BtlEnmShot_RootLaser_Init(self, args);
        case 1:
            return BtlEnmShot_RootLaser_Update(self);
        case 2:
            return BtlEnmShot_RootLaser_Render(self);
        case 3:
            return BtlEnmShot_RootLaser_Release(self);
        default:
            return 1;
    }
}

static char             BtlEnmShot_RootLaser_TaskName[28] = "Tsk_BtlEnmShot_RootLaser";
static const TaskHandle Tsk_BtlEnmShot_RootLaser          = {BtlEnmShot_RootLaser_TaskName, BtlEnmShot_RootLaser_RunTask,
                                                             sizeof(BtlEnmShotRootLaser)};

/// Fires `count` copies of the shot on a circle of `radius`, spread `step` apart (in angle units) and centred on `angle`.
// Nonmatching: the compiled body is longer than the original.
void func_ov003_020d1dc0(BattleEnemyShotSource* source, s32 radius, u16 angle, u16 step, u16 count) {
    s32 i;
    s32 n = count;
    s32 current;

    current = (n % 2 != 0) ? angle - ((n - 1) >> 1) * step : angle - (n >> 1) * step - (step >> 1);
    if (n <= 0) {
        return;
    }
    for (i = 0; i < n; i++) {
        func_ov003_020d1ec4(source, FX_Mul(FX_CosIdx((u16)current), radius), FX_Mul(FX_SinIdx((u16)current), radius), 0, 1);
        current = (u16)(current + step);
    }
}

/// Thin wrapper that forwards to the beam builder with the trailing arguments zeroed.
s32 func_ov003_020d1ec4(BattleEnemyShotSource* source, s32 a1, s32 a2, s32 a3, s32 a4) {
    return func_ov003_020d1eec(source, a1, a2, a3, a4, 0, 0);
}
