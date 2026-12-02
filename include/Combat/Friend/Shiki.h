#ifndef COMBAT_FRIEND_SHIKI_H
#define COMBAT_FRIEND_SHIKI_H

#include "Battle/Core/BtlSprite.h"
#include "Engine/EasyTask.h"
#include <nitro/types.h>

/// Shiki's fusion features, by fusion level.
extern const TaskHandle Tsk_BtlFeat00;
extern const TaskHandle Tsk_BtlFeat01;
extern const TaskHandle Tsk_BtlFeat02;

u16 func_ov004_020e737c(void);
s32 func_ov004_020e7360(void);

void func_ov004_020e739c(s16* arg0, s32 arg1);

#endif // COMBAT_FRIEND_SHIKI_H
