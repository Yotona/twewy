#ifndef TWEWY_BATTLE_PARTNER_SHIKI_H
#define TWEWY_BATTLE_PARTNER_SHIKI_H

#include "Engine/EasyTask.h"
#include <nitro/types.h>

/// Shiki's fusion features, by fusion level.
extern const TaskHandle Tsk_BtlFeat00;
extern const TaskHandle Tsk_BtlFeat01;
extern const TaskHandle Tsk_BtlFeat02;

extern const TaskHandle Tsk_BtlArm_Doll;

BOOL  func_ov004_020e7360(void);
u16   func_ov004_020e737c(void);
void  func_ov004_020e739c(s16* arg0, s32 arg1);
void* func_ov004_020e742c(s16* arg0, s16 arg1);

void BtlEff_Doll_CreateTask(u16, void*);
void Feat00_Sword_CreateTask(u32 arg0, u16 arg1, s16 arg2, s16 arg3, s32 arg4, s32 arg5);
void Feat00_EffDoll_CreateTask(s32 arg0, u16 animIndex, s16 posX, s16 posY, s32 arg4, s32 arg5);
void BtlFeat00_Multi_CreateTask(s32 arg0, u16 arg1, s16 arg2, s16 arg3, s32 arg4, s32 arg5);
void BtlCmd_Esp_CreateTask(s32 arg0, s32 arg1, s32 arg2);

#endif // TWEWY_BATTLE_PARTNER_SHIKI_H
