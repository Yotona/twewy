#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Psych/BtlBadgeMgr.h"
#include "Battle/Tasks/BtlPhase.h"
#include "Engine/EasyTask.h"
#include "Engine/IO/Input.h"
#include "Engine/IO/TouchInput.h"
#include "Engine/Sound/CriSndMgr.h"
#include "Engine/Sound/SndMgr.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "FixedPoint.h"
#include "Save/Savefile.h"

typedef struct BtlPause {
    /* 0x000 */ BattleSprite sprites[3];
    /* 0x120 */ s32          quitArmed;
} BtlPause; // Size: 0x124

static s32 BtlPause_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlPause = {"Tsk_BtlPause", BtlPause_RunTask, sizeof(BtlPause)};

/// Quits the battle when the "quit" button is touched twice in a row.
// Nonmatching: extra branch
static void BtlPause_HandleTouch(BtlPause* self) {
    s16  touchX;
    s16  touchY;
    BOOL overButton;

    if ((gSaveData.unk_3140 & 1) == 0 && TouchInput_WasTouchPressed()) {
        touchX = gBattle->touchWork.x;
        if (touchX >= 56 && touchX <= 200) {
            touchY = gBattle->touchWork.y;
            if (touchY >= 86 && touchY <= 106) {
                overButton = TRUE;
            } else {
                overButton = FALSE;
            }
        } else {
            overButton = FALSE;
        }
        if (overButton == FALSE) {
            self->quitArmed = FALSE;
        } else if (self->quitArmed == FALSE) {
            BtlSe_Play(SEIDX_BTL_SYSTEM_CURSOR);
            BtlSprite_SetAnim(&self->sprites[2], 2, 1);
            BtlSprite_Restart(&self->sprites[2]);
            self->quitArmed = TRUE;
        } else {
            BtlSe_Play(SEIDX_BTL_SYSTEM_EXECUTE);
            BtlMgr_SetState(BATTLE_STATE_QUIT);
        }
    }
}

static s32 BtlPause_Init(TaskPool* pool, Task* task, void* args) {
    BtlPause* self = task->data;
    s32       anim;

    self->quitArmed = 0;
    BtlSprite_LoadDirect(1, &self->sprites[0], &Iden_BtlMenu, 40, 42, 41, 63, 0);
    BtlSprite_SetPosition(&self->sprites[0], 128, 96);
    BtlSprite_SetSortKey(&self->sprites[0], 0);
    BtlSprite_SetPriority(&self->sprites[0], 0);
    // The second banner shares the file and the frame range, only its first animation differs
    // between the "new game" and the quitArmed battle.
    anim = (gSaveData.unk_3140 & 1) ? 3 : 1;
    BtlSprite_LoadDirectNoProto(0, &self->sprites[1], &Iden_BtlMenu, 40, 42, 41, 61, anim);
    BtlSprite_LoadDirect(0, &self->sprites[2], &Iden_BtlMenu, 40, 42, 41, 61, 2);
    BtlSprite_SetAnim(&self->sprites[2], 2, 1);
    BtlSprite_SetPosition(&self->sprites[1], 128, 96);
    BtlSprite_SetPosition(&self->sprites[2], 128, 96);
    BtlSprite_SetSortKey(&self->sprites[1], 0);
    BtlSprite_SetSortKey(&self->sprites[2], 0);
    BtlSprite_SetPriority(&self->sprites[1], 0);
    BtlSprite_SetPriority(&self->sprites[2], 0);
    return 1;
}

static s32 BtlPause_Update(TaskPool* pool, Task* task, void* args) {
    BtlPause* self = task->data;

    if (gBattle->flags & BATTLE_FLAG_NO_PAUSE) {
        return 1;
    }
    if (InputStatus.buttonState.pressedButtons & INPUT_BUTTON_START) {
        s32 paused = gBattle->paused == 0;

        gBattle->paused = paused;
        if (gBattle->paused) {
            self->quitArmed = 0;
            CriSndMgr_Pause(gBattle->bgmHandle, 1);
        } else {
            BtlBadgeMgr_ClearDrag();
            CriSndMgr_Pause(gBattle->bgmHandle, 0);
        }
        func_02027200(gBattle->paused);
        BtlSe_Play(SEIDX_SE_PAUSE);
    }
    if (gBattle->paused && gBattle->state == BATTLE_STATE_FIGHT) {
        BtlPause_HandleTouch(self);
    }
    if (gBattle->paused) {
        BtlSprite_Update(&self->sprites[0]);
        BtlSprite_Update(&self->sprites[1]);
        BtlSprite_Update(&self->sprites[2]);
    }
    return 1;
}

static s32 BtlPause_Render(TaskPool* pool, Task* task, void* args) {
    BtlPause* self = task->data;

    if (gBattle->paused) {
        if (gBattle->partnerId != 3) {
            BtlSprite_Render(&self->sprites[0]);
        }
        BtlSprite_Render(&self->sprites[1]);
        if (self->quitArmed) {
            BtlSprite_Render(&self->sprites[2]);
        }
    }
    return 1;
}

static s32 BtlPause_Release(TaskPool* pool, Task* task, void* args) {
    BtlPause* self = task->data;

    BtlSprite_Release(&self->sprites[0]);
    BtlSprite_Release(&self->sprites[1]);
    BtlSprite_Release(&self->sprites[2]);
    return 1;
}

static s32 BtlPause_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlPause_Init,
        .update     = BtlPause_Update,
        .render     = BtlPause_Render,
        .cleanup    = BtlPause_Release,
    };

    return stages.iter[stage](pool, task, args);
}
