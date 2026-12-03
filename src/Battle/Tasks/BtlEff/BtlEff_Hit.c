#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Tasks/BtlEff.h"
#include "Engine/EasyTask.h"
#include "SpriteMgr.h"

#include <nitro/mi/cpumem.h>

typedef struct BtlEff_HitArgs {
    /* 0x00 */ u8  id; // index into the hit-effect table
    /* 0x01 */ u8  unk_01[3];
    /* 0x04 */ s32 x;
    /* 0x08 */ s32 y;
    /* 0x0C */ s32 z;
    /* 0x10 */ s32 flip;
} BtlEff_HitArgs; // Size: 0x14

static s32 BtlEff_Hit_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlEff_Hit = {"Tsk_BtlEff_Hit", BtlEff_Hit_RunTask, sizeof(BattleHitEffect)};

static const BattleHitParams BtlEff_Hit_Params[26] = {
    {  {8, 10, 9, 0}, 1, 4, 64,  1,  SEIDX_SE_BTLEFFECT_UG_SLASH_S},
    {{11, 13, 12, 0}, 1, 4, 80,  1,  SEIDX_SE_BTLEFFECT_UG_SLASH_L},
    {{20, 22, 21, 0}, 1, 4, 64,  1, SEIDX_SE_BTLEFFECT_UG_STRIKE_S},
    {{23, 25, 24, 0}, 1, 4, 72,  1, SEIDX_SE_BTLEFFECT_UG_STRIKE_L},
    {{32, 34, 33, 0}, 1, 4, 32,  1,   SEIDX_SE_BTLEFFECT_UG_POKE_S},
    {{35, 37, 36, 0}, 1, 4, 64,  1,   SEIDX_SE_BTLEFFECT_UG_POKE_L},
    {{44, 46, 45, 0}, 1, 4, 16,  1,  SEIDX_SE_BTLEFFECT_UG_ENEMY_S},
    {{47, 49, 48, 0}, 1, 4, 80,  1,  SEIDX_SE_BTLEFFECT_UG_ENEMY_L},
    {   {2, 4, 3, 0}, 2, 4, 64,  1,  SEIDX_SE_BTLEFFECT_UG_SLASH_S},
    {   {5, 7, 6, 0}, 2, 4, 80,  1,  SEIDX_SE_BTLEFFECT_UG_SLASH_L},
    {{14, 16, 15, 0}, 2, 4, 64,  1, SEIDX_SE_BTLEFFECT_UG_STRIKE_S},
    {{17, 19, 18, 0}, 2, 4, 72,  1, SEIDX_SE_BTLEFFECT_UG_STRIKE_L},
    {{26, 28, 27, 0}, 2, 4, 32,  1,   SEIDX_SE_BTLEFFECT_UG_POKE_S},
    {{29, 31, 30, 0}, 2, 4, 64,  1,   SEIDX_SE_BTLEFFECT_UG_POKE_L},
    {{38, 40, 39, 0}, 2, 4, 16,  1,  SEIDX_SE_BTLEFFECT_UG_ENEMY_S},
    {{41, 43, 42, 0}, 2, 4, 80,  1,  SEIDX_SE_BTLEFFECT_UG_ENEMY_L},
    {{59, 61, 60, 0}, 2, 4, 32, 62,   SEIDX_SE_BTLEFFECT_UG_BOMB_S},
    {{63, 65, 64, 0}, 2, 4, 64, 66,   SEIDX_SE_BTLEFFECT_UG_BOMB_L},
    {{67, 69, 68, 0}, 2, 4, 32, 70,    SEIDX_SE_BTLEFFECT_UG_LIGHT},
    {{71, 73, 72, 0}, 2, 4, 40, 74,      SEIDX_SE_BTLEFFECT_UG_ICE},
    {{75, 77, 76, 0}, 2, 4, 36, 78,    SEIDX_SE_BTLEFFECT_UG_WATER},
    {{79, 81, 80, 0}, 2, 4, 32, 82,     SEIDX_SE_BTLEFFECT_UG_FIRE},
    {{83, 85, 84, 0}, 2, 4, 32, 86, SEIDX_SE_BTLEFFECT_UG_BLUEFIRE},
    {{87, 89, 88, 0}, 2, 4, 36, 90,     SEIDX_SE_BTLEFFECT_UG_DARK},
    {{91, 93, 92, 0}, 2, 4, 40, 94,  SEIDX_SE_BTLEFFECT_UG_THUNDER},
    {{95, 97, 96, 0}, 2, 4, 36, 98,    SEIDX_SE_BTLEFFECT_UG_BLACK},
};

/// Loads the hit sprite from record `args->id`, positions it, plays its SE and accounts for it in
/// the per-screen live effect count. Returns 0 when the sprite could not be loaded.
static s32 BtlEff_Hit_Init(TaskPool* pool, Task* task, void* args) {
    BattleHitEffect* eff     = task->data;
    BtlEff_HitArgs*  hitArgs = args;

    MI_CpuSet(eff, 0, sizeof(*eff));
    BattleEffect* effect = &eff->effect;

    effect->active     = TRUE;
    eff->kind          = hitArgs->id;
    effect->position.x = hitArgs->x;
    effect->position.y = hitArgs->y;
    effect->position.z = hitArgs->z;

    const BattleHitParams* def = &BtlEff_Hit_Params[hitArgs->id];
    BtlSprite_LoadFromTable(def->engine, &effect->sprite, &Iden_BtlPly00 + def->pack, &def->anim, 0, def->paletteEntry,
                            def->charTiles);
    if (effect->sprite.flags & BTL_SPRITE_FLAG_LOAD_FAILED) {
        return 0;
    }

    BtlSprite_SetAnimFromTable(&effect->sprite, 0, 1);
    BtlSprite_SetFlip(&effect->sprite, hitArgs->flip);

    if (effect->sprite.sprite.bits_0_1 == DISPLAY_SUB) {
        gBattle->liveEffectsSub++;
        BtlSe_PlayAtSubX(def->sound, effect->position.x);
    } else {
        gBattle->liveEffectsMain++;
        BtlSe_PlayAtMainX(def->sound, effect->position.x);
    }
    return 1;
}

/// Advances the hit sprite and stops it once its animation has played out.
static s32 BtlEff_Hit_Update(TaskPool* pool, Task* task, void* args) {
    BattleHitEffect* eff = task->data;

    if (SpriteMgr_IsAnimationFinished(&eff->effect.sprite.sprite)) {
        eff->effect.active = FALSE;
    }
    BtlSprite_Update(&eff->effect.sprite);
    return eff->effect.active;
}

/// Draws the hit sprite at its world position, depth-sorted by Y. The main-screen half is drawn a
/// little lower than its projected Y.
static s32 BtlEff_Hit_Render(TaskPool* pool, Task* task, void* args) {
    BattleHitEffect* eff = task->data;
    s32              posX;
    s32              posY;
    s32              sortKey;

    if (eff->effect.sprite.sprite.bits_0_1 == DISPLAY_SUB) {
        posX    = BtlStage_ToScreenX(DISPLAY_SUB, eff->effect.position.x);
        posY    = BtlStage_ToScreenY(DISPLAY_SUB, eff->effect.position.y, eff->effect.position.z);
        sortKey = 0x7FFFFFFF - (eff->effect.position.y + 0x8000);
    } else {
        posX    = BtlStage_ToScreenX(DISPLAY_MAIN, eff->effect.position.x);
        posY    = BtlStage_ToScreenY(DISPLAY_MAIN, eff->effect.position.y, eff->effect.position.z);
        sortKey = posY + 8;
    }
    BtlSprite_SetPosition(&eff->effect.sprite, posX, posY);
    BtlSprite_SetSortKey(&eff->effect.sprite, sortKey);
    BtlSprite_Render(&eff->effect.sprite);
    return 1;
}

/// Releases the hit sprite and drops it from the per-screen live effect count.
static s32 BtlEff_Hit_Release(TaskPool* pool, Task* task, void* args) {
    BattleHitEffect* eff = task->data;

    if (eff->effect.sprite.sprite.bits_0_1 == DISPLAY_SUB) {
        gBattle->liveEffectsSub--;
    } else {
        gBattle->liveEffectsMain--;
    }
    BtlSprite_Release(&eff->effect.sprite);
    return 1;
}

static s32 BtlEff_Hit_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlEff_Hit_Init,
        .update     = BtlEff_Hit_Update,
        .render     = BtlEff_Hit_Render,
        .cleanup    = BtlEff_Hit_Release,
    };

    if (BtlMgr_IsStageFrozen(stage)) {
        return 1;
    } else {
        return stages.iter[stage](pool, task, args);
    }
}

void BtlEff_Hit_Spawn(u8 id, s32 x, s32 y, s32 z, s32 flip) {
    BtlEff_HitArgs args;
    s32            live;

    if (BtlEff_Hit_Params[id].engine == DISPLAY_SUB) {
        live = gBattle->liveEffectsSub;
    } else {
        live = gBattle->liveEffectsMain;
    }
    live = live < 10;
    if (live) {
        args.id   = id;
        args.x    = x;
        args.y    = y;
        args.z    = z;
        args.flip = flip;

        EasyTask_CreateTask(&gBattle->commonPool, &Tsk_BtlEff_Hit, NULL, 0, NULL, &args);
    }
}
