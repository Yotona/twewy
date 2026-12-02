#ifndef COMBAT_CORE_COMBATAPI_H
#define COMBAT_CORE_COMBATAPI_H

/// Umbrella of the battle headers for the code still under Combat.

#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackQueue.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlCmdDeck.h"
#include "Battle/Core/BtlCmdQueue.h"
#include "Battle/Core/BtlDebug.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlPlayerUtil.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmAnim.h"
#include "Battle/Enemy/BtlEnmGroup.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/BtlEnmParam.h"
#include "Battle/Enemy/Tasks/BossExp1.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Battle/Psych/BtlAbility.h"
#include "Battle/Psych/BtlBadgeActor.h"
#include "Battle/Psych/BtlBadgeMgr.h"
#include "Battle/Psych/BtlCameraShake.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyTrail.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlBadge.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Battle/Tasks/BtlPrizeItem.h"
#include "Combat/Core/Combat.h"
#include "Field/FieldRegion.h"

void func_0202fbf4(s32 arg0);
void func_ov005_020e740c(s32, s32);
s32  func_ov005_020e74fc(void* queue, s32 capacity, s32 arg2);
void func_ov005_020eb29c(s32, s32, s32);

#endif // COMBAT_CORE_COMBATAPI_H
