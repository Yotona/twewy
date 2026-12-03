#ifndef TWEWY_BATTLE_TASKS_BTLBAR_H
#define TWEWY_BATTLE_TASKS_BTLBAR_H

#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlSprite.h"
#include "Engine/EasyTask.h"

/// Task data shared by the HP bar and the boss (BS) bar HUDs. The bar is vertical and spans both screens: the partner's
/// share starts at the top of the sub screen, the player's at the bottom of the main screen, and a share longer than
/// 80 pixels overflows onto the other screen. The per-frame state machine publishes the segment offsets (in pixels;
/// the player's are negative) and `flags` for the render stage.
typedef struct BtlBar {
    /* 0x000 */ BattleSprite sprites[10];           // 0..4 on the main screen, 5..9 on the sub screen
    /* 0x3C0 */ s16          partnerOffset;         // end of the partner's share on the sub screen
    /* 0x3C2 */ s16          playerOffset;          // end of the player's share on the main screen
    /* 0x3C4 */ s16          playerOverflowOffset;  // part of the player's share overflowing onto the sub screen
    /* 0x3C6 */ s16          partnerOverflowOffset; // part of the partner's share overflowing onto the main screen
    /* 0x3C8 */ s16          partnerFillOffset;     // end of the partner's filling segment
    /* 0x3CA */ s16          playerFillOffset;      // end of the player's filling segment
    /* 0x3CC */ s16          partnerDrainOffset;    // end of the partner's draining segment
    /* 0x3CE */ s16          playerDrainOffset;     // end of the player's draining segment
    /* 0x3D0 */ s16          playerFillOverflowOffset;
    /* 0x3D2 */ s16          partnerFillOverflowOffset;
    /* 0x3D4 */ s16          playerDrainOverflowOffset;
    /* 0x3D6 */ s16          partnerDrainOverflowOffset;
    /* 0x3D8 */ u16          flags;             // bit set = draw the matching bar segment
    /* 0x3DA */ s16          partnerValue;      // partner-side gauge value last sampled
    /* 0x3DC */ s16          playerValue;       // player-side gauge value last sampled
    /* 0x3DE */ s16          partnerTimer;      // frames left of the partner's width animation
    /* 0x3E0 */ s16          playerTimer;       // frames left of the player's width animation
    /* 0x3E2 */ s16          unk_3E2;
    /* 0x3E4 */ s32          partnerShownWidth; // partner width being animated, 0x1000 = 1 pixel
    /* 0x3E8 */ s32          playerShownWidth;  // player width being animated, 0x1000 = 1 pixel
    /* 0x3EC */ s16          partnerWidth;      // partner width of the sampled value, in pixels
    /* 0x3EE */ s16          playerWidth;       // player width of the sampled value, in pixels
    /* 0x3F0 */ s32          partnerDrainState; // 0 = still, 1 = the value grew, 2 = the value shrank
    /* 0x3F4 */ s32          playerDrainState;
    /* 0x3F8 */ s32          alert; // HP bar: the low-HP warning blinks; BS bar: the boss is below a quarter of its HP
} BtlBar;                           // Size: 0x3FC

/// The HP bar HUD of the player and the partner.
extern const TaskHandle Tsk_BtlBarHP;

/**
 * @brief Spawns the boss HP bar HUD (`Tsk_BtlBarBS`)
 *
 * The bar is split between the two screens by the damage each side has dealt to the boss.
 *
 * @param actor The boss the bar shows; it and its linked actor get ACTOR_FLAG_BOSS_GAUGE_HP
 */
void BtlBarBS_Spawn(BattleActor* actor);

#endif // TWEWY_BATTLE_TASKS_BTLBAR_H
