#include "Battle/Tasks/BtlObs.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Engine/Math/Random.h"

typedef struct BtlObs {
    /* 0x000 */ BattleObsActor object;
    /* 0x0C4 */ BattleSprite   sprites[2];
    /* 0x184 */ void (*update)(struct BtlObs*);
    /* 0x188 */ s16  state;
    /* 0x18A */ s16  timer;
    /* 0x18C */ BOOL visible;
    /* 0x190 */ BOOL active;
} BtlObs; // Size: 0x194

static s32 BtlObs_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlObs = {"Tsk_BtlObs", BtlObs_RunTask, sizeof(BtlObs)};

static void BtlObs_SetUpdate(BtlObs* obs, void (*update)(BtlObs*)) {
    obs->update = update;
    obs->state  = 0;
    obs->timer  = 0;
    obs->object.actor.flags &= ~ACTOR_FLAG_HELD;
    obs->object.actor.flags &= ~ACTOR_FLAG_THROWN;
}

static s32 BtlObs_HasLanded(BattleActor* actor) {
    if (actor->xVelocity || actor->yVelocity) {
        return 0;
    }
    return actor->position.z >= 0;
}

static void BtlObs_UpdateIdle(BtlObs* obs) {
    if (obs->state == 0) {
        if (obs->object.body.flags & 1) {
            BtlSprite_SetAnimFromTable(&obs->sprites[0], 2, 0);
        } else {
            BtlSprite_SetAnimFromTable(&obs->sprites[0], 0, 0);
        }
        obs->state++;
    }
    if (obs->object.body.collider.hitLayers) {
        obs->object.actor.position.x += obs->object.body.collider.pushX >> 5;
        obs->object.actor.position.y += obs->object.body.collider.pushY >> 5;
    }
}

static void BtlObs_UpdateRemove(BtlObs* obs) {
    obs->active = FALSE;
}

static void BtlObs_UpdateHeld(BtlObs* obs) {
    if (obs->state == 0) {
        obs->object.actor.flags |= ACTOR_FLAG_HELD;
        BtlCollision_SetDisabled(&obs->object.body.collider, TRUE);
        BtlSprite_SetAnimFromTable(&obs->sprites[0], 1, 0);
        obs->state++;
    }
}

static void BtlObs_UpdateThrown(BtlObs* obs) {
    if (obs->state == 0) {
        obs->object.actor.flags |= ACTOR_FLAG_THROWN;
        if (obs->object.kind == 0) {
            BtlSprite_SetAnimFromTable(&obs->sprites[0], 2, 0);
        } else {
            BtlSprite_SetAnimFromTable(&obs->sprites[0], 1, 0);
        }
        obs->state++;
    }
    if (BtlObs_HasLanded(&obs->object.actor)) {
        BtlObsMgr_PlaySe(DISPLAY_MAIN, obs->object.configId, obs->object.actor.position.x);
        obs->object.actor.flags &= ~ACTOR_FLAG_THROWN;
        BtlCollision_SetDisabled(&obs->object.body.collider, FALSE);
        if (obs->object.kind == 2) {
            obs->object.body.flags |= 1;
        }
        BtlObs_SetUpdate(obs, BtlObs_UpdateIdle);
    }
    BtlHit_ActorImpact(&obs->object.actor);
}

static void BtlObs_UpdateBreak(BtlObs* obs) {
    if (obs->timer == 0) {
        obs->object.actor.flags |= ACTOR_FLAG_INTANGIBLE;
    }
    if (obs->timer < 20) {
        obs->visible = obs->visible == FALSE;
    } else if (obs->timer % 3 == 0) {
        obs->visible = TRUE;
    } else {
        obs->visible = FALSE;
    }
    if (obs->timer > 60) {
        obs->visible = FALSE;
        obs->active  = FALSE;
    } else {
        obs->timer++;
    }
}

static s32 BtlObs_Init(TaskPool* pool, Task* task, void* args) {
    BtlObs*         obs   = task->data;
    BattleObsSpawn* spawn = args;

    BtlObsMgr_Setup(&obs->object, spawn);
    BtlObsMgr_LoadSprite(DISPLAY_MAIN, &obs->sprites[0], spawn->configId);
    BtlObsMgr_LoadHitEffect(DISPLAY_MAIN, &obs->sprites[1], spawn->configId);
    obs->visible = TRUE;
    obs->active  = TRUE;
    BtlObs_SetUpdate(obs, BtlObs_UpdateIdle);
    if (BtlAbility_IsActive(13)) {
        obs->object.actor.currentHp *= (s16)BtlAbility_GetValue(13);
    }
    BtlSprite_SetAnimFromTable(&obs->sprites[0], 0, 0);
    if (RNG_Next(2)) {
        BtlSprite_SetFlip(&obs->sprites[0], TRUE);
    }
    return 1;
}

static s32 BtlObs_Update(TaskPool* pool, Task* task, void* args) {
    BtlObs* obs = task->data;

    switch (BtlActor_PopPendingCommand(&obs->object.actor)) {
        case ACTOR_CMD_HIT:
            BtlObs_SetUpdate(obs, BtlObs_UpdateBreak);
            break;
        case ACTOR_CMD_DEFEAT:
            BtlObs_SetUpdate(obs, BtlObs_UpdateRemove);
            break;
        case ACTOR_CMD_HOLD:
            BtlObs_SetUpdate(obs, BtlObs_UpdateHeld);
            break;
        case ACTOR_CMD_RELEASE:
            BtlObs_SetUpdate(obs, BtlObs_UpdateThrown);
            break;
        default:
            break;
    }
    if (obs->update) {
        obs->update(obs);
    }
    BtlObsMgr_Update(&obs->object);
    BtlSprite_Update(&obs->sprites[0]);
    BtlSprite_Update(&obs->sprites[1]);
    return obs->active;
}

static s32 BtlObs_Render(TaskPool* pool, Task* task, void* args) {
    BtlObs* obs = task->data;

    if (obs->visible) {
        BtlActor_Render(&obs->object.actor, &obs->sprites[0]);
        BtlHit_DrawSparkOnActor(&obs->sprites[1], &obs->object.actor);
    }
    return 1;
}

static s32 BtlObs_Release(TaskPool* pool, Task* task, void* args) {
    BtlObs* obs = task->data;

    BtlSprite_Release(&obs->sprites[0]);
    BtlSprite_Release(&obs->sprites[1]);
    BtlObsMgr_Remove(&obs->object);
    return 1;
}

static s32 BtlObs_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlObs_Init,
        .update     = BtlObs_Update,
        .render     = BtlObs_Render,
        .cleanup    = BtlObs_Release,
    };

    if (BtlMgr_IsStageFrozen(stage)) {
        return 1;
    }
    return stages.iter[stage](pool, task, args);
}
