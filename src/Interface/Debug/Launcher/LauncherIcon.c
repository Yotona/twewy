#include "Interface/Debug/LauncherIcon.h"
#include "Engine/Core/OamMgr.h"
#include "Engine/EasyTask.h"
#include "SpriteMgr.h"

typedef struct {
    /* 0x00 */ s32    unk_00;
    /* 0x04 */ s32    unk_04;
    /* 0x08 */ s32    unk_08;
    /* 0x0C */ s32    unk_0C;
    /* 0x10 */ Sprite sprite;
} LauncherIcon; // Size: 0x50

extern const BinIdentifier Launcher_GrpBin;

SpriteFrameInfo* LauncherIcon_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
static s32       LauncherIcon_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

SpriteAnimation LauncherIcon_Anim = {
    .bits_0_1          = 0,
    .dataType          = 0,
    .bit_6             = 0,
    .bits_7_9          = 5,
    .bits_10_11        = 0,
    .bits_12_13        = 1,
    .bits_14_15        = 0,
    .unk_02            = 0,
    .pos               = {0, 0},
    .frameInfoCallback = LauncherIcon_GetFrameInfo,
    .callbackArg       = 0,
    .owner             = NULL,
    .binIden           = &Launcher_GrpBin,
    .unk_18            = 2,
    .packIndex         = 2,
    .unk_1C            = 0,
    .unk_1E            = 0,
    .unk_20            = 10,
    .unk_22            = 2,
    .unk_24            = 0,
    .unk_26            = 0,
    .unk_28            = 0,
    .animIndex         = 1,
};

const TaskHandle Tsk_LauncherIcon = {"LauncherIcon", LauncherIcon_RunTask, sizeof(LauncherIcon)};

// Nonmatching: the first sprite flag load is hoisted above the scale check
SpriteFrameInfo* LauncherIcon_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    LauncherIcon*    icon = sprite->owner;
    SpriteFrameInfo* info = NULL;

    switch (mode) {
        case SPRITE_FRAME_UPDATE:
            g_SpriteFrameInfo.updateSteps = 1;
            return &g_SpriteFrameInfo;

        case SPRITE_FRAME_RENDER: {
            SpriteFrameInfo* temp;

            // Scaled icons go through an affine group
            if (icon->unk_08 != 0x1000 || icon->unk_0C != 0x1000) {
                sprite->unk_0A.unk_00 = 1;
                sprite->unk_0A.unk_01 = 0;
                sprite->unk_0A.unk_05 = OamMgr_AllocAffineGroup(&g_OamMgr[sprite->bits_0_1], 0, icon->unk_08, icon->unk_0C, 0);
            } else {
                sprite->unk_0A.unk_00 = 0;
                sprite->unk_0A.unk_01 = 0;
                sprite->unk_0A.unk_05 = 0;
            }
            temp = &g_SpriteFrameInfo;
            Sprite_FillFrameInfo(temp, sprite);
            // A zero scale hides the icon
            if (icon->unk_08 == 0 || icon->unk_0C == 0) {
                temp->cellPieces = NULL;
            }
            info = temp;
        } break;
    }
    return info;
}

s32 LauncherIcon_Load(LauncherIcon* icon, LauncherIcon_Args* args) {
    icon->unk_00                = 0;
    icon->unk_04                = 0;
    icon->unk_08                = 0;
    icon->unk_0C                = 0;
    LauncherIcon_Anim.dataType  = args->dataType;
    LauncherIcon_Anim.pos.x     = args->unk_8 + 16;
    LauncherIcon_Anim.pos.y     = args->unk_C + 16;
    LauncherIcon_Anim.owner     = icon;
    LauncherIcon_Anim.packIndex = 2;
    if (args->unk_4 < 10) {
        LauncherIcon_Anim.animIndex = args->unk_4 + 1;
        LauncherIcon_Anim.unk_1C    = 4;
        LauncherIcon_Anim.unk_26    = 5;
        LauncherIcon_Anim.unk_28    = 6;
    } else if (args->unk_4 < 37) {
        LauncherIcon_Anim.animIndex = args->unk_4 - 10;
        LauncherIcon_Anim.unk_1C    = 1;
        LauncherIcon_Anim.unk_26    = 2;
        LauncherIcon_Anim.unk_28    = 3;
    } else {
        LauncherIcon_Anim.animIndex = args->unk_4 - 37;
        LauncherIcon_Anim.unk_1C    = 7;
        LauncherIcon_Anim.unk_26    = 8;
        LauncherIcon_Anim.unk_28    = 9;
    }
    _Sprite_Load(&icon->sprite, &LauncherIcon_Anim);
    return 1;
}

BOOL LauncherIcon_Animate(LauncherIcon* icon) {
    BOOL result = TRUE;
    switch (icon->unk_00) {
        case 0:
            if (icon->unk_04 < 8) {
                icon->unk_04 += 1;
            } else {
                if (icon->unk_08 < 0x1000) {
                    icon->unk_08 += 0x200;
                    icon->unk_0C += 0x200;
                }
            }
            break;

        case 1:
            if (icon->unk_08 <= 0) {
                result = FALSE;
            } else {
                icon->unk_08 -= 0x200;
                icon->unk_0C -= 0x200;
            }
            break;
    }

    if (result == TRUE) {
        Sprite_UpdateAndCheck(&icon->sprite);
    }
    return result;
}

void LauncherIcon_RenderSprite(LauncherIcon* icon) {
    Sprite_Render(&icon->sprite);
}

void LauncherIcon_DestroySprite(LauncherIcon* icon) {
    Sprite_Destroy(&icon->sprite);
}

s32 LauncherIcon_Init(TaskPool* pool, Task* task, void* args) {
    LauncherIcon* icon = task->data;

    return LauncherIcon_Load(icon, args);
}

s32 LauncherIcon_Update(TaskPool* pool, Task* task, void* args) {
    LauncherIcon* icon = task->data;

    return LauncherIcon_Animate(icon);
}

s32 LauncherIcon_Render(TaskPool* pool, Task* task, void* args) {
    LauncherIcon* icon = task->data;

    LauncherIcon_RenderSprite(icon);
    return 1;
}

s32 LauncherIcon_Destroy(TaskPool* pool, Task* task, void* args) {
    LauncherIcon* icon = task->data;

    LauncherIcon_DestroySprite(icon);
    return 1;
}

s32 LauncherIcon_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages stages = {
        .initialize = LauncherIcon_Init,
        .update     = LauncherIcon_Update,
        .render     = LauncherIcon_Render,
        .cleanup    = LauncherIcon_Destroy,
    };
    return stages.iter[stage](pool, task, args);
}
