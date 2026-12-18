#ifndef INTERFACE_DEBUG_LAUNCHERICON_H
#define INTERFACE_DEBUG_LAUNCHERICON_H

#include "Engine/EasyTask.h"
#include <nitro/types.h>

typedef struct {
    /* 0x0 */ s32 dataType;
    /* 0x4 */ s32 unk_4; // icon animation
    /* 0x8 */ s32 unk_8; // x position
    /* 0xC */ s32 unk_C; // y position
} LauncherIcon_Args;     // Size: 0x10

extern const TaskHandle Tsk_LauncherIcon;

#endif // INTERFACE_DEBUG_LAUNCHERICON_H
