#ifndef TWEWY_BATTLE_TASKS_BTLTCH_H
#define TWEWY_BATTLE_TASKS_BTLTCH_H

#include "Battle/Core/BtlSprite.h"
#include "Engine/EasyTask.h"

/// The stylus cursor icon.
typedef struct BtlTchCursor {
    /* 0x00 */ BattleSprite sprite;
    /* 0x60 */ u16          gesture; // touch gesture the cursor animation was last picked for
    /* 0x62 */ s16          x;
    /* 0x64 */ s16          y;
    /* 0x66 */ u16          pad_66;
    /* 0x68 */ void (*update)(struct BtlTchCursor*);
    /* 0x6C */ BOOL visible;
} BtlTchCursor; // Size: 0x70

/// The stylus cursor icon that follows the touch position.
extern const TaskHandle Task_BtlTch;

/// The burst shown where the stylus was tapped, sized by the tap count.
extern const TaskHandle Tsk_BtlTch_Click;

/// The streak drawn along a stylus slash.
extern const TaskHandle Tsk_BtlTch_Slash;

#endif // TWEWY_BATTLE_TASKS_BTLTCH_H
