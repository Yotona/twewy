#ifndef TWEWY_BATTLE_PARTNER_BEAT_H
#define TWEWY_BATTLE_PARTNER_BEAT_H

#include "Battle/Core/BtlSprite.h"
#include "Engine/EasyTask.h"

/// Beat's fusion features, by fusion level.
extern const TaskHandle Tsk_BtlFeat20;
extern const TaskHandle Tsk_BtlFeat21;
extern const TaskHandle Tsk_BtlFeat22;

void func_ov006_020e73b8(BattleSprite*, s32, s32, s32, s16, s16);
void func_ov006_020e74b0(s32, s32);
u16  func_ov006_020e7538(s32);
void func_ov006_020ea6c0(s32, s32, s32);

#endif // TWEWY_BATTLE_PARTNER_BEAT_H
