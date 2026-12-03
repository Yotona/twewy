#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include "Engine/Math/Random.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlEnmShotEffectArgs {
    /* 0x00 */ BattleSprite* source;
    /* 0x04 */ Vec           position;
    /* 0x10 */ s32           flip;
    /* 0x14 */ s32           kind;
} BtlEnmShotEffectArgs; // Size: 0x18

typedef struct BtlEnmShotEffect {
    /* 0x00 */ BattleSprite sprite;
    /* 0x60 */ Vec          position;
    /* 0x6C */ u16          kind;
    /* 0x6E */ u16          reserved;
} BtlEnmShotEffect; // Size: 0x70

typedef struct BtlEnmShotEffectCounts {
    /* 0x00 */ u32 reserved00;
    /* 0x04 */ s32 activeParticles;
    /* 0x08 */ u8  reserved08[0x18];
} BtlEnmShotEffectCounts; // Size: 0x20

static const BinIdentifier    data_ov003_020e0c30;
static const TaskHandle       Tsk_BtlEnmShot_Eff;
static BtlEnmShotEffectCounts data_ov003_020e7340;

static s32 func_ov003_020cde74(BattleSprite* source, s32 x, s32 y, s32 z, s32 flip, s32 kind) {
    if (kind == 1 && data_ov003_020e7340.activeParticles > 48) {
        return -1;
    }
    BtlEnmShotEffectArgs args;
    MI_CpuSet(&args, 0, sizeof(args));
    args.source     = source;
    args.position.x = x;
    args.position.y = y;
    args.position.z = z;
    args.flip       = flip;
    args.kind       = kind;
    TaskPool* pool;
    if (source->sprite.bits_0_1 == 0) {
        pool = &gBattle->mainPool;
    } else {
        pool = &gBattle->subPool;
    }
    return EasyTask_CreateTask(pool, &Tsk_BtlEnmShot_Eff, NULL, 0, NULL, &args);
}

static s32 func_ov003_020cdf34(u32 flags, s32 x, s32 y, s32 z, BattleSprite* source, const s16* timer, s32 flip, s32 kind) {
    switch (kind) {
        case 0:
            if (flags & 0x8000) {
                return func_ov003_020cde74(source, x, y, z, flip, kind);
            }
            break;
        case 1:
            if ((flags & 0x4000) && *timer % 4 == 0) {
                return func_ov003_020cde74(source, x, y, z, 0, kind);
            }
            break;
    }
    return -1;
}

s32 func_ov003_020cdfbc(BattleEnemyShotSource* source, s32 flip, s32 kind) {
    return func_ov003_020cdf34(source->core.flags, source->core.position.x, source->core.position.y, source->core.position.z,
                               source->core.sprite, &source->core.timer, flip, kind);
}

s32 func_ov003_020cdff4(BattleEnemyShotCore* source, s32 flip, s32 kind) {
    return func_ov003_020cdf34(source->flags, source->position.x, source->position.y, source->position.z, source->sprite,
                               &source->timer, flip, kind);
}

static s32 BtlEnmShot_Eff_Init(BtlEnmShotEffect* self, BtlEnmShotEffectArgs* args) {
    u16 animation;

    MI_CpuSet(self, 0, sizeof(*self));
    self->position.x = args->position.x;
    self->position.y = args->position.y;
    self->position.z = args->position.z;
    self->kind       = args->kind;
    switch (args->kind) {
        case 0:
            animation = 0;
            BtlSprite_LoadDirect(args->source->sprite.bits_0_1, &self->sprite, &data_ov003_020e0c30, 1, 3, 2, 0, 0);
            break;
        case 1:
            animation = RNG_Next(2);
            BtlSprite_LoadDirect(args->source->sprite.bits_0_1, &self->sprite, &data_ov003_020e0c30, 4, 6, 5, 0, 0);
            self->position.x = args->position.x + FX32_CONVERT(RNG_Next(12) - 6);
            self->position.y = args->position.y + FX32_CONVERT(RNG_Next(12) - 6);
            data_ov003_020e7340.activeParticles++;
            break;
    }
    Sprite_ChangePalette(&self->sprite.sprite, args->source->sprite.bits_0_1, args->source->sprite.unk3C, 5, 1);
    self->sprite.basePalette       = self->sprite.sprite.paletteData;
    self->sprite.basePaletteSource = self->sprite.sprite.unk3C;
    BtlSprite_SetAnim(&self->sprite, animation, 1);
    if (args->kind == 0) {
        BtlSprite_SetFlip(&self->sprite, args->flip);
    }
    return 1;
}

static s32 BtlEnmShot_Eff_Update(BtlEnmShotEffect* self) {
    if (BtlEnmMgr_IsSpecialActive()) {
        return 0;
    }
    if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
        return 0;
    }
    BtlSprite_Update(&self->sprite);
    return 1;
}

static s32 BtlEnmShot_Eff_Render(BtlEnmShotEffect* self) {
    s16 x, y;

    BtlStage_WorldToScreen(BtlEnmMgr_IsSubScreen(&self->sprite) ? 1 : 0, &x, &y, self->position.x, self->position.y,
                           self->position.z);
    BtlSprite_SetPosition(&self->sprite, x, y);
    s32 offset = (self->position.y + (self->kind == 1)) ? -10 : 10;
    BtlSprite_SetSortKey(&self->sprite, 0x7FFFFFFF - offset);
    BtlSprite_Render(&self->sprite);
    return 1;
}

static s32 BtlEnmShot_Eff_Release(BtlEnmShotEffect* self) {
    BtlSprite_Release(&self->sprite);
    if (self->kind == 1) {
        data_ov003_020e7340.activeParticles--;
    }
    return 1;
}

static s32 BtlEnmShot_Eff_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlEnmShotEffect* self = task->data;

    switch (stage) {
        case 0:
            return BtlEnmShot_Eff_Init(self, args);
        case 1:
            return BtlEnmShot_Eff_Update(self);
        case 2:
            return BtlEnmShot_Eff_Render(self);
        case 3:
            return BtlEnmShot_Eff_Release(self);
        default:
            return 0;
    }
}

static char                data_ov003_020e6c40[32]     = "Apl_Hor/Grp_BtlEnmShot_Eff.bin";
static const BinIdentifier data_ov003_020e0c30         = {3, data_ov003_020e6c40};
static char                BtlEnmShot_Eff_TaskName[20] = "Tsk_BtlEnmShot_Eff";
static const TaskHandle    Tsk_BtlEnmShot_Eff = {BtlEnmShot_Eff_TaskName, BtlEnmShot_Eff_RunTask, sizeof(BtlEnmShotEffect)};
