#include "Engine/IO/TouchInput.h"
#include "Engine/Overlay/OverlayDispatcher.h"
#include "Engine/Sound/SndMgr.h"
#include "Interface/Debug/NRep.h"
#include "SpriteMgr.h"
#include <nitro/fs/overlay.h>
#include <nitro/os/cache.h>
#include <nitro/reg.h>
#include <nitro/types.h>

typedef struct {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u8  unk2;
    /* 0x03 */ u8  unk3;
    /* 0x04 */ u8  optionStates[2];
} NRepMenuState;

typedef struct {
    /* 0x00 */ s32            unk_0;
    /* 0x04 */ NRepMenuState* unk_4;
} NRepMenuTaskArgs;

typedef struct {
    /* 0x00 */ Sprite         sprites[2];
    /* 0x80 */ void*          unk_80;
    /* 0x84 */ NRepMenuState* unk_84;
} NRepMenu;

static SpriteFrameInfo* func_ov043_020c70c8(Sprite* sprite, s32 arg, s32 mode);
static s32              NRepMenu_Init(TaskPool* pool, Task* task, void* args);
static s32              NRepMenu_Update(TaskPool* pool, Task* task, void* args);
static s32              NRepMenu_Render(TaskPool* pool, Task* task, void* args);
static s32              NRepMenu_Release(TaskPool* pool, Task* task, void* args);
static s32              NRepMenu_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const SpriteAnimation data_ov043_020cb4d8 = {
    .bits_0_1          = 0,
    .dataType          = 0,
    .bit_6             = 0,
    .bits_7_9          = 5,
    .bits_10_11        = 0,
    .bits_12_13        = 1,
    .bits_14_15        = 0,
    .unk_02.raw        = 0x400,
    .pos               = {80, 80},
    .frameInfoCallback = func_ov043_020c70c8,
    .callbackArg       = 0,
    .owner             = NULL,
    .binIden           = &NRep_BinIdentifiers[6],
    .unk_18            = 0,
    .packIndex         = 0,
    .unk_1C            = 1,
    .unk_1E            = 0,
    .unk_20            = 4,
    .unk_22            = 1,
    .unk_24            = 0,
    .unk_26            = 2,
    .unk_28            = 3,
    .animIndex         = 1,
};

SpriteFrameInfo* func_ov043_020c70c8(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallback(sprite, mode);
}

void NrepMenu_Load(NRepMenu* arg0, NRepMenuTaskArgs* args) {
    SpriteAnimation anim = data_ov043_020cb4d8;

    anim.dataType  = args->unk_0;
    anim.animIndex = 3;
    anim.pos.x     = 218;
    anim.pos.y     = 12;
    _Sprite_Load(&arg0->sprites[0], &anim);

    anim.animIndex = 5;
    anim.pos.x     = 243;
    anim.pos.y     = 12;
    _Sprite_Load(&arg0->sprites[1], &anim);
}

s32 NRepMenu_Init(TaskPool* pool, Task* task, void* args) {
    NRepMenu*         menu     = task->data;
    NRepMenuTaskArgs* menuArgs = args;

    menu->unk_84 = menuArgs->unk_4;
    NrepMenu_Load(menu, menuArgs);
    return 1;
}

s32 NRepMenu_Update(TaskPool* pool, Task* task, void* args) {
    NRepMenu*      menu  = task->data;
    NRepMenuState* state = menu->unk_84;

    if (state->unk0 & 0x1100) {
        return 1;
    }

    if (TouchInput_WasTouchPressed()) {
        TouchCoord touchCoord;
        TouchInput_GetCoord(&touchCoord);

        s16 hitboxIdx = func_ov043_020c6c00(touchCoord.x, touchCoord.y);

        if (hitboxIdx != -1) {
            if (state->optionStates[hitboxIdx] == 1) {
                func_ov043_020c6bac(&menu->sprites[hitboxIdx], (hitboxIdx * 2) + 3);
                state->optionStates[hitboxIdx] = 0;
            } else {
                func_ov043_020c6bac(&menu->sprites[hitboxIdx], (hitboxIdx * 2) + 4);
                state->optionStates[hitboxIdx] = 1;
            }

            if (hitboxIdx == 1) {
                state->unk0 |= 0x1000;
                SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_RETURN);
                SndMgr_StartPlayingSE(SEIDX_MENU_MEXIT);
                state->unk3 = 0;
                DebugOvlDisp_Pop();
            } else {
                SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_CURSOR);
            }
        }
    }

    for (s32 i = 0; i < 2; i++) {
        Sprite_Update(&menu->sprites[i]);
    }

    return 1;
}

s32 NRepMenu_Render(TaskPool* pool, Task* task, void* args) {
    NRepMenu* menu = task->data;

    for (s32 i = 0; i < 2; i++) {
        Sprite_RenderFrame(&menu->sprites[i]);
    }
    return 1;
}

s32 NRepMenu_Release(TaskPool* pool, Task* task, void* args) {
    NRepMenu* menu = task->data;

    for (s32 i = 0; i < 2; i++) {
        Sprite_Release(&menu->sprites[i]);
    }
    return 1;
}

s32 NRepMenu_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages data_ov043_020cb4c8 = {
        .initialize = NRepMenu_Init,
        .update     = NRepMenu_Update,
        .render     = NRepMenu_Render,
        .cleanup    = NRepMenu_Release,
    };
    return data_ov043_020cb4c8.iter[stage](pool, task, args);
}

static const TaskHandle Tsk_Nrep_icon = {"Tsk_Nrep_icon", NRepMenu_RunTask, sizeof(NRepMenu)};

s32 NRepMenu_CreateTask(TaskPool* pool, s32 arg1, void* arg2) {
    NRepMenuTaskArgs args;
    args.unk_0 = arg1;
    args.unk_4 = arg2;
    return EasyTask_CreateTask(pool, &Tsk_Nrep_icon, NULL, 0, NULL, &args);
}
