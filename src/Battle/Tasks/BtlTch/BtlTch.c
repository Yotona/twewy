#include "Battle/Tasks/BtlTch.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlTouch.h"
#include "FixedPoint.h"
#include <nitro/mi/cpumem.h>

static s32 BtlTch_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Task_BtlTch = {"Task_BtlTch", BtlTch_RunTask, sizeof(BtlTchCursor)};

static void BtlTch_UpdateHold(BtlTchCursor* icon);
static void BtlTch_UpdateDrag(BtlTchCursor* icon);

static void BtlTch_SetUpdate(BtlTchCursor* icon, void (*update)(BtlTchCursor*)) {
    icon->update = update;
}

/// Switches the cursor animation whenever the recognised touch gesture changes.
static void BtlTch_FollowGesture(BtlTchCursor* icon) {
    if (icon->gesture != gBattle->touchWork.gesture) {
        icon->gesture = gBattle->touchWork.gesture;

        switch (icon->gesture) {
            case BTL_TOUCH_GESTURE_HOLD:
                BtlSprite_SetAnim(&icon->sprite, 4, 1);
                BtlTch_SetUpdate(icon, BtlTch_UpdateHold);
                icon->visible = TRUE;
                break;

            case BTL_TOUCH_GESTURE_DRAG:
            case BTL_TOUCH_GESTURE_SCRIBBLE:
                BtlTch_SetUpdate(icon, BtlTch_UpdateDrag);
                icon->visible = TRUE;
                break;

            case BTL_TOUCH_GESTURE_DOWN:
                BtlSprite_SetAnim(&icon->sprite, 0, 0);
                BtlTch_SetUpdate(icon, NULL);
                icon->visible = TRUE;
                break;

            default:
                BtlTch_SetUpdate(icon, NULL);
                icon->visible = FALSE;
                break;
        }
    }
}

/// Plays the hold animation to its end, then loops the held pose.
static void BtlTch_UpdateHold(BtlTchCursor* icon) {
    if (SpriteMgr_IsAnimationFinished(&icon->sprite.sprite)) {
        BtlSprite_SetAnim(&icon->sprite, 5, 0);
        BtlTch_SetUpdate(icon, NULL);
    }
}

/// Picks the drag animation from how long the stylus has been scribbling.
static void BtlTch_UpdateDrag(BtlTchCursor* icon) {
    if (gBattle->touchWork.sweepFrames < 2) {
        BtlSprite_SetAnim(&icon->sprite, 6, 0);
    } else if (gBattle->touchWork.sweepFrames < 8) {
        BtlSprite_SetAnim(&icon->sprite, 7, 0);
    } else {
        BtlSprite_SetAnim(&icon->sprite, 8, 0);
    }
}

static s32 BtlTch_Init(TaskPool* pool, Task* task, void* args) {
    BtlTchCursor* icon = task->data;

    MI_CpuSet(icon, 0, sizeof(*icon));
    icon->visible = FALSE;
    icon->gesture = BTL_TOUCH_GESTURE_NONE;
    BtlTch_SetUpdate(icon, NULL);
    BtlSprite_LoadDirect(DISPLAY_EXTENDED, &icon->sprite, &Iden_BtlTch, 1, 3, 2, 4, 0);
    BtlSprite_SetAnim(&icon->sprite, 0, 0);
    BtlSprite_SetPriority(&icon->sprite, 0);
    BtlSprite_SetSortKey(&icon->sprite, I2F(1010));
    return 1;
}

static s32 BtlTch_Update(TaskPool* pool, Task* task, void* args) {
    BtlTchCursor* icon = task->data;

    BtlTch_FollowGesture(icon);
    if (icon->update) {
        icon->update(icon);
    }
    if (icon->visible) {
        icon->x = gBattle->touchWork.x;
        icon->y = gBattle->touchWork.y;
        BtlSprite_Update(&icon->sprite);
    }
    return 1;
}

static s32 BtlTch_Render(TaskPool* pool, Task* task, void* args) {
    BtlTchCursor* icon = task->data;

    if (icon->visible) {
        BtlSprite_SetPosition(&icon->sprite, icon->x, icon->y);
        BtlSprite_Render(&icon->sprite);
    }
    return 1;
}

static s32 BtlTch_Release(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release(task->data);
    return 1;
}

static s32 BtlTch_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlTch_Init,
        .update     = BtlTch_Update,
        .render     = BtlTch_Render,
        .cleanup    = BtlTch_Release,
    };

    return stages.iter[stage](pool, task, args);
}
