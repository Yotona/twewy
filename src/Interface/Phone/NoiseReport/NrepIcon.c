#include "Engine/Sound/SndMgr.h"
#include "Interface/Phone/NoiseReport.h"
#include <nitro/mi/cpumem.h>

typedef struct {
    /* 0x00 */ Sprite sprites[2];
    /* 0x80 */ u8     toggled[2];
    /* 0x82 */ s16    timer;
} NrepIcon; // Size: 0x84

static s32 NrepIcon_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

#ifdef REGION_USA
static const BinIdentifier NrepIcon_BinIdentifier = {43, "Apl_Tak/Grp_MenuIcon.bin"};
#else
static const BinIdentifier NrepIcon_BinIdentifier = {42, "Apl_Tak/Grp_MenuIcon.bin"};
#endif

static const TaskHandle Tsk_NrepIcon = {"Tsk_NrepIcon", NrepIcon_RunTask, sizeof(NrepIcon)};

void NrepIcon_CreateTask(void) {
    EasyTask_CreateTask(gNoiseReport->pool, &Tsk_NrepIcon, NULL, 0, NULL, 0);
}

static s16 NrepIcon_GetButtonAtPoint(s16 x, s16 y) {
    s16 pos[2][2] = {
        {205, 2},
        {230, 2},
    };
    s16 size[2] = {23, 19};

    for (s16 i = 0; i < 2; i++) {
        if (NoiseReportData_IsPointInRect(x, y, pos[i][0], pos[i][1], size[0], size[1])) {
            return i;
        }
    }
    return -1;
}

static SpriteFrameInfo* NrepIcon_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallback(sprite, mode);
}

static const SpriteAnimation NrepIcon_Anim = {
    .bits_0_1          = 0,
    .dataType          = 0,
    .bit_6             = 0,
    .bits_7_9          = 5,
    .bits_10_11        = 0,
    .bits_12_13        = 1,
    .bits_14_15        = 0,
    .unk_02.raw        = 0x400,
    .posX              = 80,
    .posY              = 80,
    .frameInfoCallback = NrepIcon_GetFrameInfo,
    .callbackArg       = 0,
    .owner             = NULL,
    .binIden           = &NrepIcon_BinIdentifier,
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

static void NrepIcon_Load(NrepIcon* icon) {
    SpriteAnimation anim = NrepIcon_Anim;

    anim.dataType  = gNoiseReport->dataSlot;
    anim.animIndex = 3;
    anim.posX      = 218;
    anim.posY      = 12;
    _Sprite_Load(&icon->sprites[0], &anim);
    anim.animIndex = 5;
    anim.posX      = 243;
    anim.posY      = 12;
    _Sprite_Load(&icon->sprites[1], &anim);
}

static s32 NrepIcon_Init(TaskPool* pool, Task* task, void* args) {
    NrepIcon* icon = task->data;

    MI_CpuSet(icon, 0, sizeof(NrepIcon));
    icon->toggled[0] = 0;
    icon->toggled[1] = 0;
    NrepIcon_Load(icon);
    for (s32 i = 0; i < 2; i++) {
        Sprite_Update(&icon->sprites[i]);
    }
    return 1;
}

static s32 NrepIcon_Update(TaskPool* pool, Task* task, void* args) {
    NrepIcon* icon = task->data;

    if (gNoiseReport->touchPressed && gNoiseReport->status.helpOpen == 0) {
        s16 button = NrepIcon_GetButtonAtPoint(gNoiseReport->touch.x, gNoiseReport->touch.y);
        if (button != -1) {
            if (icon->toggled[button] == 1) {
                icon->toggled[button] = 0;
            } else {
                icon->toggled[button] = 1;
            }
            if (button == 1) {
                gNoiseReportRequest->exitRequested = 1;
                NoiseReportData_SetAnimation(&icon->sprites[button], (icon->toggled[button] == 1) ? 6 : 5);
                SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_RETURN);
                SndMgr_StartPlayingSE(SEIDX_MENU_MEXIT);
            } else {
                gNoiseReportRequest->helpOpen = 1;
                gNoiseReportRequest->helpPage = 1;
                NoiseReportData_SetAnimation(&icon->sprites[button], (icon->toggled[button] == 1) ? 4 : 3);
                icon->timer = 12;
                SndMgr_StartPlayingSE(SEIDX_MENU_MSYSTEM_EXECUTE);
            }
        }
    }
    if (icon->toggled[0] == 1) {
        icon->timer--;
        if (icon->timer < 0) {
            NoiseReportData_SetAnimation(&icon->sprites[0], 3);
            icon->toggled[0] = 0;
        }
    }
    for (s32 i = 0; i < 2; i++) {
        Sprite_Update(&icon->sprites[i]);
    }
    return 1;
}

static s32 NrepIcon_Render(TaskPool* pool, Task* task, void* args) {
    NrepIcon* icon = task->data;

    for (s32 i = 0; i < 2; i++) {
        Sprite_RenderFrame(&icon->sprites[i]);
    }
    return 1;
}

static s32 NrepIcon_Destroy(TaskPool* pool, Task* task, void* args) {
    NrepIcon* icon = task->data;

    for (s32 i = 0; i < 2; i++) {
        Sprite_Release(&icon->sprites[i]);
    }
    return 1;
}

static s32 NrepIcon_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = NrepIcon_Init,
        .update     = NrepIcon_Update,
        .render     = NrepIcon_Render,
        .cleanup    = NrepIcon_Destroy,
    };
    return stages.iter[stage](pool, task, args);
}
