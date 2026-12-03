#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Tasks/BtlPop.h"
#include "Engine/Resources/TexVram.h"
#include "FixedPoint.h"

#include <nitro/mi/cpumem.h>

typedef struct BtlPop_Message {
    /* 0x00 */ BattleSprite sprite;
    /* 0x60 */ s32          x;     // world position the popup tracks
    /* 0x64 */ s32          y;
    /* 0x68 */ s32          z;     // display Z, eased towards `targetZ`
    /* 0x6C */ s32          targetZ;
    /* 0x70 */ s16          phase; // 0 = slide in, 1 = fade out
    /* 0x72 */ s16          timer;
    /* 0x74 */ BOOL         isActive;
} BtlPop_Message; // Size: 0x78

typedef struct BtlPop_MessageArgs {
    /* 0x00 */ s32 engine;   // screen selector, also the sprite loader flag
    /* 0x04 */ u16 animBase; // added to the base animation index of the message sprite
    /* 0x08 */ s32 x;
    /* 0x0C */ s32 y;
    /* 0x10 */ s32 z;
} BtlPop_MessageArgs; // Size: 0x14

static s32 BtlPop_Message_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlPop_Message = {"Tsk_BtlPop_Message", BtlPop_Message_RunTask, sizeof(BtlPop_Message)};

static s32 BtlPop_Message_Init(TaskPool* pool, Task* task, void* args) {
    BtlPop_Message*     message = task->data;
    BtlPop_MessageArgs* params  = args;
    s32                 palette;
    s32                 z;

    MI_CpuSet(message, 0, sizeof(*message));
    message->isActive = TRUE;
    message->x        = params->x;
    message->y        = params->y;
    z                 = params->z;
    message->z        = z;
    message->targetZ  = z - I2F(32);
    message->phase    = 0;
    message->timer    = 0;

    if (params->engine == DISPLAY_MAIN) {
        palette = 61;
        gBattle->popupCountMain++;
    } else {
        palette = 63;
        gBattle->popupCountSub++;
    }
    BtlSprite_LoadDirectNoProto(params->engine, &message->sprite, &Iden_BtlMenu, 37, 39, 38, palette,
                                (u16)(params->animBase + 50));
    BtlSprite_SetPriority(&message->sprite, 0);
    BtlSprite_SetSortKey(&message->sprite, 1);
    return 1;
}

static s32 BtlPop_Message_Update(TaskPool* pool, Task* task, void* args) {
    BtlPop_Message* message = task->data;

    switch (message->phase) {
        case 0:
            if (message->timer == 0) {
                message->timer = 30;
            }
            func_020265d4(&message->z, message->targetZ, message->timer);
            message->timer--;
            if (message->timer <= 0) {
                message->phase++;
                message->timer = 0;
            }
            break;

        case 1:
            if (message->timer == 0) {
                message->timer = 8;
            }
            message->timer--;
            if (message->timer <= 0) {
                message->isActive = FALSE;
            }
            break;
    }
    BtlSprite_Update(&message->sprite);
    return message->isActive;
}

static s32 BtlPop_Message_Render(TaskPool* pool, Task* task, void* args) {
    BtlPop_Message* message = task->data;
    s32             posX;
    s32             posY;

    if (message->sprite.sprite.bits_0_1 == DISPLAY_MAIN) {
        posX = BtlStage_ToScreenX(DISPLAY_MAIN, message->x);
        posY = BtlStage_ToScreenY(DISPLAY_MAIN, message->y, message->z);
    } else {
        posX = BtlStage_ToScreenX(DISPLAY_SUB, message->x);
        posY = BtlStage_ToScreenY(DISPLAY_SUB, message->y, message->z);
    }
    BtlSprite_SetPosition(&message->sprite, posX, posY);
    BtlSprite_Render(&message->sprite);
    return 1;
}

static s32 BtlPop_Message_Release(TaskPool* pool, Task* task, void* args) {
    BtlPop_Message* message = task->data;

    if (message->sprite.sprite.bits_0_1 == DISPLAY_MAIN) {
        gBattle->popupCountMain--;
    } else {
        gBattle->popupCountSub--;
    }
    BtlSprite_Release(&message->sprite);
    return 1;
}

static s32 BtlPop_Message_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlPop_Message_Init,
        .update     = BtlPop_Message_Update,
        .render     = BtlPop_Message_Render,
        .cleanup    = BtlPop_Message_Release,
    };
    if (BtlMgr_IsStageFrozen(stage)) {
        return 1;
    } else {
        return stages.iter[stage](pool, task, args);
    }
}

void BtlPop_Message_Spawn(s32 engine, s32 animBase, s32 x, s32 y, s32 z) {
    BtlPop_MessageArgs params;
    s32                popupCount;

    if (engine == DISPLAY_MAIN) {
        popupCount = gBattle->popupCountMain;
    } else {
        popupCount = gBattle->popupCountSub;
    }

    popupCount = popupCount < 10;
    if (popupCount) {
        params.engine   = engine;
        params.animBase = animBase;
        params.x        = x;
        params.y        = y;
        params.z        = z;
        EasyTask_CreateTask(&gBattle->commonPool, &Tsk_BtlPop_Message, NULL, 0, NULL, &params);
    }
}
