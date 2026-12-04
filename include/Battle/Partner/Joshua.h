#ifndef TWEWY_BATTLE_PARTNER_JOSHUA_H
#define TWEWY_BATTLE_PARTNER_JOSHUA_H

#include "Engine/EasyTask.h"

/// Joshua's fusion features, by fusion level.
extern const TaskHandle Tsk_BtlFeat10;
extern const TaskHandle Tsk_BtlFeat11;
extern const TaskHandle Tsk_BtlFeat12;

struct BtlNumberCardMgr;

void func_ov005_020e740c(struct BtlNumberCardMgr* cards, s32 redeal);
s32  func_ov005_020e74fc(u16* queue, u32 capacity, struct BtlNumberCardMgr* cards);
void func_ov005_020eb29c(s32 number, s32 x, s32 y);

#endif // TWEWY_BATTLE_PARTNER_JOSHUA_H
