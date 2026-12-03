#include "Battle/Tasks/BtlEff.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Display.h"
#include "Engine/EasyTask.h"
#include "SpriteMgr.h"

#include <nitro/mi/cpumem.h>

typedef struct BtlEffArgs {
    /* 0x00 */ DisplayEngine engine;
    /* 0x04 */ u8            id;
    /* 0x05 */ u8            unk_05[3];
    /* 0x08 */ s32           x;
    /* 0x0C */ s32           y;
    /* 0x10 */ s32           z;
    /* 0x14 */ s32           flip;
} BtlEffArgs; // Size: 0x18

static s32 BtlEff_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlEff = {"Tsk_BtlEff", BtlEff_RunTask, sizeof(BattleEffect)};

static const BattleEffectParams BtlEff_Params[26] = {
    {{50, 52, 51, 0}, 4, 64, 1, 0, 0},
    {{56, 58, 57, 0}, 4, 36, 1, 0, 0},
};

/// Loads the effect sprite from the record `args->id` selects, positions it and accounts for it in
/// the per-screen live effect count. Returns 0 when the sprite could not be loaded.
static s32 BtlEff_Init(TaskPool* pool, Task* task, void* args) {
    BattleEffect*             eff = task->data;
    BtlEffArgs*               p   = args;
    const BattleEffectParams* def;

    MI_CpuSet(eff, 0, sizeof(*eff));

    def             = &BtlEff_Params[p->id];
    eff->position.x = p->x;
    eff->position.y = p->y;
    eff->position.z = p->z;
    eff->active     = TRUE;

    // The pack identifiers sit in pack-id order: the four player packs, then the shared effects.
    BtlSprite_LoadFromTable(p->engine, &eff->sprite, &Iden_BtlPly00 + def->pack, &def->anim, 0, def->paletteEntry,
                            def->charTiles);
    if (eff->sprite.flags & BTL_SPRITE_FLAG_LOAD_FAILED) {
        return 0;
    }

    BtlSprite_SetAnimFromTable(&eff->sprite, 0, 1);
    BtlSprite_SetFlip(&eff->sprite, p->flip);

    if (p->engine != DISPLAY_SUB) {
        gBattle->liveEffectsMain++;
    } else {
        gBattle->liveEffectsSub++;
    }
    return 1;
}

/// Advances the effect and stops it once its animation has played out.
static s32 BtlEff_Update(TaskPool* pool, Task* task, void* args) {
    BattleEffect* eff = task->data;

    if (SpriteMgr_IsAnimationFinished(&eff->sprite.sprite)) {
        eff->active = FALSE;
    }
    BtlSprite_Update(&eff->sprite);
    return eff->active;
}

/// Draws the effect at its world position, depth-sorted by Y.
static s32 BtlEff_Render(TaskPool* pool, Task* task, void* args) {
    BattleEffect* eff = task->data;
    s32           posX;
    s32           posY;
    s32           sortKey;

    if (eff->sprite.sprite.bits_0_1 != DISPLAY_SUB) {
        posX    = BtlStage_ToScreenX(DISPLAY_MAIN, eff->position.x);
        posY    = BtlStage_ToScreenY(DISPLAY_MAIN, eff->position.y, eff->position.z);
        sortKey = 0x7FFFFFFF - (eff->position.y + 0x8000);
    } else {
        posX    = BtlStage_ToScreenX(DISPLAY_SUB, eff->position.x);
        posY    = BtlStage_ToScreenY(DISPLAY_SUB, eff->position.y, eff->position.z);
        sortKey = 0x7FFFFFFF - (eff->position.y + 0x8000);
    }
    BtlSprite_SetPosition(&eff->sprite, posX, posY);
    BtlSprite_SetSortKey(&eff->sprite, sortKey);
    BtlSprite_Render(&eff->sprite);
    return 1;
}

/// Releases the effect sprite and drops it from the per-screen live effect count.
static s32 BtlEff_Release(TaskPool* pool, Task* task, void* args) {
    BattleEffect* eff = task->data;

    if (eff->sprite.sprite.bits_0_1 != DISPLAY_SUB) {
        gBattle->liveEffectsMain--;
    } else {
        gBattle->liveEffectsSub--;
    }
    BtlSprite_Release(&eff->sprite);
    return 1;
}

static s32 BtlEff_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlEff_Init,
        .update     = BtlEff_Update,
        .render     = BtlEff_Render,
        .cleanup    = BtlEff_Release,
    };

    if (BtlMgr_IsStageFrozen(stage)) {
        return 1;
    } else {
        return stages.iter[stage](pool, task, args);
    }
}

void BtlEff_Spawn(DisplayEngine engine, s32 id, s32 x, s32 y, s32 z, s32 flip) {
    BtlEffArgs args;
    s32        live;

    if (engine != DISPLAY_SUB) {
        live = gBattle->liveEffectsMain;
    } else {
        live = gBattle->liveEffectsSub;
    }
    live = live < 10;
    if (live) {
        args.engine = engine;
        args.id     = id;
        args.x      = x;
        args.y      = y;
        args.z      = z;
        args.flip   = flip;

        EasyTask_CreateTask(&gBattle->commonPool, &Tsk_BtlEff, NULL, 0, NULL, &args);
    }
}
