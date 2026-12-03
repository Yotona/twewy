#include "Battle/Core/BtlCmdDeck.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Psych/BtlBadgeActor.h"
#include "Battle/Psych/BtlBadgeMgr.h"
#include "Battle/Psych/Tasks/BtlBadge.h"
#include "Battle/Tasks/BtlEff.h"
#include "Engine/EasyTask.h"
#include "FixedPoint.h"
#include "Save/Savefile.h"

#include <nitro/mi/cpumem.h>

typedef struct BtlBadge_Special {
    /* 0x000 */ BattleBadgeActor actor;
    /* 0x114 */ s8               stars; // fusion stars shown, 0 = none
    /* 0x115 */ char             pad_115[0x1];
    /* 0x116 */ s16              delay; // frames until the badge can be touched
} BtlBadge_Special;                     // Size: 0x118

/// The sprite of one fusion badge.
typedef struct BtlBadgeSpecialAnim {
    /* 0x0 */ u16              packIndex;
    /* 0x2 */ BattleSpriteAnim anim;
    /* 0xA */ u16              paletteIndex;
} BtlBadgeSpecialAnim; // Size: 0xC

static s32 BtlBadge_Special_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlBadge_Special = {"Tsk_BtlBadge_Special", BtlBadge_Special_RunTask, sizeof(BtlBadge_Special)};

/// The fusion badge sprites, indexed by `partner * 3 + stars - 1`.
static const BtlBadgeSpecialAnim BtlBadge_Special_Anims[9] = {
    {2,   {1, 3, 2, 1},  4},
    {2,   {5, 7, 6, 1},  8},
    {2, {9, 11, 10, 1}, 12},
    {3,   {1, 3, 2, 1},  4},
    {3,   {5, 7, 6, 1},  8},
    {3, {9, 11, 10, 1}, 12},
    {4,   {1, 3, 2, 1},  4},
    {4,   {5, 7, 6, 1},  8},
    {4, {9, 11, 10, 1}, 12},
};

/// Loads the fusion badge of the current partner for `stars` (1..3) stars.
// Nonmatching: regswap, instruction reordering
static void BtlBadge_Special_LoadSprite(BattleSprite* sprite, s32 stars) {
    BattleSpriteAnimation      anim;
    const BtlBadgeSpecialAnim* record;
    int                        index = 0;

    if (stars > 0 && stars <= 3) {
        switch (gBattle->partnerId) {
            case 0:
                index = stars - 1;
                break;
            case 1:
                index = stars + 2;
                break;
            case 2:
                index = stars + 5;
                break;
        }
        record = &BtlBadge_Special_Anims[index];
        BtlSprite_InitAnim(&anim.anim, 2, &Iden_BtlBadge);
        anim.anim.bits_10_11 = 1;
        anim.anim.unk_18     = 2;
        anim.anim.packIndex  = record->packIndex;
        anim.anim.unk_1C     = record->anim.charDataIndex;
        anim.anim.unk_1E     = 800;
        anim.anim.unk_20     = record->paletteIndex;
        anim.anim.unk_26     = record->anim.cellDataIndex;
        anim.anim.unk_28     = record->anim.animDataIndex;
        anim.anim.animIndex  = record->anim.animIndex + 1;
        anim.animTable       = &record->anim;
        BtlSprite_Load(sprite, &anim);
        BtlSprite_SetPriority(sprite, 0);
        BtlSprite_SetSortKey(sprite, I2F(1000));
    }
}

// Nonmatching: bool not materialised
static s32 BtlBadge_Special_Init(TaskPool* pool, Task* task, void* args) {
    BtlBadge_Special* self = task->data;
    s32               zero = 0;

    MI_CpuSet(self, 0, sizeof(*self));
    if (gBattle->partnerId && gBattle->partnerId != 1 && gBattle->partnerId != 2) {
        return 0;
    }
    self->actor.state     = 3;
    self->actor.kind      = BTL_BADGE_KIND_PLAYER;
    self->actor.slot      = 6;
    self->actor.x         = I2F(gSaveData.battleTouchSlots.playerX);
    self->actor.y         = I2F(gSaveData.battleTouchSlots.playerY);
    self->actor.radius    = 23;
    self->actor.dragged   = zero;
    self->actor.total     = 1;
    self->actor.remaining = zero;
    self->stars           = 0;
    self->delay           = zero;
    BtlList_Append(&gBattle->badges, &self->actor.node, &self->actor);
    return 1;
}

static s32 BtlBadge_Special_Update(TaskPool* pool, Task* task, void* args) {
    BtlBadge_Special* self = task->data;

    if (gBattle->specialFreeze || (gBattle->flags & BATTLE_FLAG_SPECIAL)) {
        return 1;
    }
    if (self->stars > 0) {
        s32 stars = BtlCmdDeck_GetStars();

        if (self->stars != stars) {
            self->stars = stars;
            BtlSprite_Release(&self->actor.sprite);
            BtlEff_Star_Spawn(self->stars, &self->actor);
            BtlSe_Play(SEIDX_SE_GIRL_ESP_FULL);
            BtlBadge_Special_LoadSprite(&self->actor.sprite, self->stars);
        }
    } else {
        self->stars = BtlCmdDeck_GetStars();
        self->delay = 20;
        if (self->stars > 0) {
            self->actor.remaining = 1;
            BtlEff_Star_Spawn(self->stars, &self->actor);
            BtlSe_Play(SEIDX_SE_GIRL_ESP_FULL);
            BtlBadge_Special_LoadSprite(&self->actor.sprite, self->stars);
        }
    }
    if (self->stars > 0 && self->delay <= 0 && gBattle->state == BATTLE_STATE_FIGHT &&
        (gBattle->flags & BATTLE_FLAG_SPECIAL_LOCKED) == 0 && BtlBadgeActor_IsTouched(&self->actor))
    {
        gBattle->flags |= BATTLE_FLAG_SPECIAL_LOCKED;
        BtlCmdDeck_StartFusion();
        self->stars           = 0;
        self->actor.remaining = 0;
        BtlSprite_Release(&self->actor.sprite);
    }
    if (self->stars > 0) {
        if (self->delay > 0) {
            self->delay--;
        }
        BtlSprite_Update(&self->actor.sprite);
    }
    return 1;
}

static s32 BtlBadge_Special_Render(TaskPool* pool, Task* task, void* args) {
    BtlBadge_Special* self = task->data;

    if (BtlBadgeActor_IsVisible(&self->actor) == 0) {
        return 1;
    }
    if (self->stars > 0 && self->delay <= 0) {
        BtlSprite_SetPosition(&self->actor.sprite, F2Ix(self->actor.x), F2Ix(self->actor.y));
        BtlSprite_Render(&self->actor.sprite);
    }
    return 1;
}

static s32 BtlBadge_Special_Release(TaskPool* pool, Task* task, void* args) {
    BtlBadge_Special* self = task->data;

    if (self->stars > 0) {
        BtlSprite_Release(&self->actor.sprite);
    }
    return 1;
}

static s32 BtlBadge_Special_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlBadge_Special_Init,
        .update     = BtlBadge_Special_Update,
        .render     = BtlBadge_Special_Render,
        .cleanup    = BtlBadge_Special_Release,
    };
    return stages.iter[stage](pool, task, args);
}
