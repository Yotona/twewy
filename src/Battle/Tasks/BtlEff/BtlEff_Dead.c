#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Tasks/BtlEff.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "Save/Savefile.h"

#include <nitro/mi/cpumem.h>

/// The task data of the death burst.
typedef struct BtlEffDead {
    /* 0x00 */ BattleSprite sprite;
    /* 0x60 */ Vec          position;  // world position, 0x1000 = 1 pixel
    /* 0x6C */ s32          playVoice; // play the finishing voice line once the burst is over
    /* 0x70 */ s32          active;
} BtlEffDead;                          // Size: 0x74

/// The death effect's spawn parameter, handed to the init stage by `EasyTask_CreateTask`.
typedef struct BtlEffDeadSpawn {
    /* 0x00 */ s32 engine; // display engine the effect plays on
    /* 0x04 */ s32 x;
    /* 0x08 */ s32 y;
    /* 0x0C */ s32 z;
    /* 0x10 */ s32 playVoice;
} BtlEffDeadSpawn; // Size: 0x14

static s32 BtlEff_Dead_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlEff_Dead = {"Tsk_BtlEff_Dead", BtlEff_Dead_RunTask, sizeof(BtlEffDead)};

static const BattleSpriteAnim BtlEff_Dead_Anims[];

/// Plays one of the active partner's two finishing voice lines.
static void BtlEff_Dead_PlayPartnerVoice(void) {
    u16 rnd = RNG_Next(2);

    if (gBattle->partnerId == PARTNER_SHIKI) {
        switch (rnd) {
            case 0:
                BtlSe_PlayAtSubX(SEIDX_SHIKI_BTL_PRS01, gBattle->partner->position.x);
                break;
            case 1:
                BtlSe_PlayAtSubX(SEIDX_SHIKI_BTL_PRS02, gBattle->partner->position.x);
                break;
        }
    }
    if (gBattle->partnerId == PARTNER_JOSHUA) {
        switch (rnd) {
            case 0:
                BtlSe_PlayAtSubX(SEIDX_YOSHUA_BTL_PRS01, gBattle->partner->position.x);
                break;
            case 1:
                BtlSe_PlayAtSubX(SEIDX_YOSHUA_BTL_PRS02, gBattle->partner->position.x);
                break;
        }
    }
    if (gBattle->partnerId == PARTNER_BEAT) {
        switch (rnd) {
            case 0:
                BtlSe_PlayAtSubX(SEIDX_BIITO_BTL_PRS01, gBattle->partner->position.x);
                break;
            case 1:
                BtlSe_PlayAtSubX(SEIDX_BIITO_BTL_PRS02, gBattle->partner->position.x);
                break;
        }
    }
}

/// Plays one of Neku's two finishing voice lines.
static void BtlEff_Dead_PlayPlayerVoice(void) {
    u16 rnd = RNG_Next(2);

    if (rnd) {
        BtlSe_PlayAtMainX(SEIDX_NEKU_BTL_PRS01, gBattle->player->position.x);
    } else {
        BtlSe_PlayAtMainX(SEIDX_NEKU_BTL_PRS02, gBattle->player->position.x);
    }
}

/// Half of the time, plays the finishing voice line of the fighter on `engine`'s screen.
static void BtlEff_Dead_PlayVoice(u32 engine) {
    if (RNG_Next(2) == 0) {
        if (engine == DISPLAY_MAIN) {
            BtlEff_Dead_PlayPartnerVoice();
        } else {
            BtlEff_Dead_PlayPlayerVoice();
        }
    }
}

/// Copies the spawn position and loads the death animation for the effect's screen.
// Nonmatching: extra u16 narrowing
static s32 BtlEff_Dead_Init(TaskPool* pool, Task* task, void* args) {
    BtlEffDead*      state = task->data;
    BtlEffDeadSpawn* spawn = args;

    MI_CpuSet(state, 0, sizeof(BtlEffDead));
    state->active     = 1;
    state->position.x = spawn->x;
    state->position.y = spawn->y;
    state->position.z = spawn->z;
    state->playVoice  = spawn->playVoice;
    BtlSprite_LoadFromTable(spawn->engine, &state->sprite, &Iden_BtlMenu, BtlEff_Dead_Anims, 0, (spawn->engine == 0) ? 61 : 63,
                            32);
    BtlSprite_SetAnimFromTable(&state->sprite, 0, 1);
    state->sprite.flags |= BTL_SPRITE_FLAG_OBJ_WINDOW;
    return 1;
}

/// Waits for the animation, then plays the death sound and reports the task done.
static s32 BtlEff_Dead_Update(TaskPool* pool, Task* task, void* args) {
    BtlEffDead* state = task->data;

    if (SpriteMgr_IsAnimationFinished(&state->sprite.sprite)) {
        state->active = 0;
        if (state->playVoice) {
            u8 partner = 0xFF;

            if (state->sprite.sprite.bits_0_1 == 1) {
                switch (gBattle->partnerId) {
                    case 0:
                        partner = 0;
                        break;
                    case 1:
                        partner = 1;
                        break;
                    case 2:
                        partner = 2;
                        break;
                }
            }
            gSaveData.battlePartner = partner;
            BtlEff_Dead_PlayVoice(state->sprite.sprite.bits_0_1);
        }
    }
    BtlSprite_Update(&state->sprite);
    return state->active;
}

/// Places the death sprite over the dying enemy and sorts it in front of it.
static s32 BtlEff_Dead_Render(TaskPool* pool, Task* task, void* args) {
    BtlEffDead* state  = task->data;
    s32         engine = state->sprite.sprite.bits_0_1;
    s32         posX;
    s32         posY;

    if (engine == 0) {
        posX = BtlStage_ToScreenX(0, state->position.x);
        posY = BtlStage_ToScreenY(0, state->position.y, state->position.z);
    } else {
        posX = BtlStage_ToScreenX(1, state->position.x);
        posY = BtlStage_ToScreenY(1, state->position.y, state->position.z);
    }
    BtlSprite_SetPosition(&state->sprite, posX, posY);
    BtlSprite_SetSortKey(&state->sprite, 0x7FFFFFFF - (state->position.y + 0x8000));
    BtlSprite_Render(&state->sprite);
    return 1;
}

/// Releases the death sprite.
static s32 BtlEff_Dead_Release(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release(task->data);
    return 1;
}

static s32 BtlEff_Dead_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlEff_Dead_Init,
        .update     = BtlEff_Dead_Update,
        .render     = BtlEff_Dead_Render,
        .cleanup    = BtlEff_Dead_Release,
    };

    if (BtlMgr_IsStageFrozen(stage)) {
        return 1;
    } else {
        return stages.iter[stage](pool, task, args);
    }
}

void BtlEff_Dead_Spawn(s32 engine, s32 x, s32 y, s32 z, s32 playVoice) {
    BtlEffDeadSpawn spawn;

    spawn.engine    = engine;
    spawn.x         = x;
    spawn.y         = y;
    spawn.z         = z;
    spawn.playVoice = playVoice;
    EasyTask_CreateTask(&gBattle->commonPool, &Tsk_BtlEff_Dead, NULL, 0, NULL, &spawn);
}

static const BattleSpriteAnim BtlEff_Dead_Anims[1] = {
    {34, 36, 35, 0},
};
