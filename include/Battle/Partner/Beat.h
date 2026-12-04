#ifndef TWEWY_BATTLE_PARTNER_BEAT_H
#define TWEWY_BATTLE_PARTNER_BEAT_H

#include "Battle/Core/BtlSprite.h"
#include "Engine/EasyTask.h"

/// Beat's fusion features, by fusion level.
extern const TaskHandle Tsk_BtlFeat20;
extern const TaskHandle Tsk_BtlFeat21;
typedef struct {
    /* 0x00 */ s16 xy[3][2];
} BeatFeaturePositions; // Size: 0xC

/// The third fusion task record includes its right-hand spawn coordinates.
typedef struct {
    TaskHandle           handle;
    BeatFeaturePositions rightSpawnPositions;
} BeatFeatureTask;

extern const BeatFeatureTask Tsk_BtlFeat22;

void func_ov006_020e73b8(BattleSprite* sprite, s32 anim, s32 flipped, s32 x, s32 y, s16 spacing);
struct BeatCardManager;

void func_ov006_020e74b0(struct BeatCardManager* cards, s32 redeal);
u16  func_ov006_020e7538(struct BeatCardManager* cards);
void func_ov006_020ea6c0(s32 anim, s32 x, s32 y, s32 spacing);

#endif // TWEWY_BATTLE_PARTNER_BEAT_H
