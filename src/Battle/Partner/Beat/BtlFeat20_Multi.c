#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Tasks/BtlEff.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "Engine/Resources/TexVram.h"
#include <nitro/mi/cpumem.h>

extern s32 BtlActSp00_Released;

typedef struct BtlFeat20_Multi BtlFeat20_Multi;

/// Motion state of one screen's copy of the feat sprite; both screens share the values, only
/// the sprite resources differ.
typedef struct BtlFeat20_Screen {
    /* 0x00 */ BattleSprite sprite;
    /* 0x60 */ u8           unk_060[0xC0 - 0x60];
    /* 0xC0 */ s32          updateSubAnimation; // set while the sub screen's animation still has to run
    /* 0xC4 */ s32          x;
    /* 0xC8 */ s32          y;
    /* 0xCC */ s32          z;
    /* 0xD0 */ s32          scaleX;
    /* 0xD4 */ s32          scaleY;
    /* 0xD8 */ s32          unk_D8;
    /* 0xDC */ s32          flip;
    /* 0xE0 */ u16          animIndex;
    /* 0xE2 */ u16          unk_E2;
} BtlFeat20_Screen; // Size: 0xE4

typedef struct BtlFeat20_Multi {
    /* 0x000 */ s32 (**callbacks)(BtlFeat20_Multi*);
    /* 0x004 */ s32              engine;        // engine, 0 = main screen
    /* 0x008 */ BtlFeat20_Screen screens[2];
    /* 0x1D0 */ s32              drawSubSprite; // keeps the sub sprite alive until it stops animating
    /* 0x1D4 */ u16              timer;
    /* 0x1D6 */ s16              state;         // index into `callbacks`
    /* 0x1D8 */ u8               unk_1D8[0x1EC - 0x1D8];
    /* 0x1EC */ u16              unk_1EC;
    /* 0x1EE */ u16              unk_1EE;
    /* 0x1F0 */ u16              unk_1F0;
    /* 0x1F2 */ u8               unk_1F2[0x1F4 - 0x1F2];
} BtlFeat20_Multi; // Size: 0x1F4

typedef struct BtlFeat20_Multi_Args {
    /* 0x00 */ s32 engine; // engine, 0 = main screen
    /* 0x04 */ u8  unk_04[0xCC - 0x04];
    /* 0xCC */ s32 x;
    /* 0xD0 */ s32 y;
    /* 0xD4 */ s32 z;
    /* 0xD8 */ u8  unk_D8[0xE4 - 0xD8];
    /* 0xE4 */ s32 flip;
    /* 0xE8 */ u16 animIndex;
} BtlFeat20_Multi_Args;

void func_ov006_020ebf00(BtlFeat20_Multi* multi);
void func_ov006_020ebf24(BtlFeat20_Multi* multi, s32 (**callbacks)(BtlFeat20_Multi*));
s32  func_ov006_020ebf2c(BtlFeat20_Multi* multi);
s32  func_ov006_020ebf34(BtlFeat20_Multi* multi);
s32  func_ov006_020ebf68(BtlFeat20_Multi* multi);
s32  func_ov006_020ebf88(BtlFeat20_Multi* multi);
s32  func_ov006_020ebfc8(BtlFeat20_Multi* multi);
s32  func_ov006_020ec054(BtlFeat20_Multi* multi);
s32  func_ov006_020ec070(BtlFeat20_Multi* multi);
s32  func_ov006_020ec120(BtlFeat20_Multi* multi);
s32  func_ov006_020ec144(BtlFeat20_Multi* multi);
s32  func_ov006_020ec1b8(TaskPool* pool, Task* task, void* args);
s32  func_ov006_020ec39c(TaskPool* pool, Task* task, void* args);
s32  func_ov006_020ec430(TaskPool* pool, Task* task, void* args);
s32  func_ov006_020ec578(TaskPool* pool, Task* task, void* args);
s32  func_ov006_020ec598(TaskPool* pool, Task* task, void* args, s32 stage);

/// Sub screen sprite variants (the first two rows belong to the main screen).
const BattleSpriteAnim data_ov006_020f0b40[4] = {
    {0x1C, 0x1E, 0x1D, 1},
    {0x22, 0x24, 0x23, 0},
    {0x0D, 0x0F, 0x0E, 1},
    {0x13, 0x15, 0x14, 0},
};

/// Main screen sprite variants.
const BattleSpriteAnim data_ov006_020f0b20[4] = {
    {0x3E, 0x40, 0x3F, 0},
    {0x44, 0x46, 0x45, 0},
    {0x20, 0x22, 0x21, 0},
    {0x26, 0x28, 0x27, 0},
};

const TaskStages data_ov006_020f0b10 = {
    .initialize = func_ov006_020ec1b8,
    .update     = func_ov006_020ec39c,
    .render     = func_ov006_020ec430,
    .cleanup    = func_ov006_020ec578,
};

char data_ov006_020f0eb8[0x14] = "Tsk_BtlFeat20_Multi";

const TaskHandle data_ov006_020f0b04 = {data_ov006_020f0eb8, func_ov006_020ec598, sizeof(BtlFeat20_Multi)};

/// Per-state update callbacks; `state` walks this table once per spawned sprite.
s32 (*data_ov006_020f0ef0[])(BtlFeat20_Multi*) = {
    func_ov006_020ebf34, func_ov006_020ebf68, func_ov006_020ebf88, func_ov006_020ebfc8, func_ov006_020ec054,
    func_ov006_020ec070, func_ov006_020ec120, func_ov006_020ec144, func_ov006_020ebf2c,
};

/// Same table as `data_ov006_020f0ef0`, selected when the sub screen spawned the task.
s32 (*data_ov006_020f0ecc[])(BtlFeat20_Multi*) = {
    func_ov006_020ebf34, func_ov006_020ebf68, func_ov006_020ebf88, func_ov006_020ebfc8, func_ov006_020ec054,
    func_ov006_020ec070, func_ov006_020ec120, func_ov006_020ec144, func_ov006_020ebf2c,
};

/// Advances `state` and clears the per-state counters.
void func_ov006_020ebf00(BtlFeat20_Multi* multi) {
    multi->state++;
    multi->unk_1EC = 0;
    multi->unk_1EE = 0;
    multi->unk_1F0 = 0;
}

void func_ov006_020ebf24(BtlFeat20_Multi* multi, s32 (**callbacks)(BtlFeat20_Multi*)) {
    multi->callbacks = callbacks;
}

s32 func_ov006_020ebf2c(BtlFeat20_Multi* multi) {
    return 1;
}

s32 func_ov006_020ebf34(BtlFeat20_Multi* multi) {
    multi->timer                         = 0;
    multi->screens[0].unk_D8             = 0x10000;
    multi->screens[0].scaleX             = 0x1000;
    multi->screens[0].scaleY             = 0x1000;
    multi->screens[0].updateSubAnimation = 0;
    func_ov006_020ebf00(multi);
    return 2;
}

s32 func_ov006_020ebf68(BtlFeat20_Multi* multi) {
    if (multi->timer == 0) {
        func_ov006_020ebf00(multi);
    }
    return 0;
}

s32 func_ov006_020ebf88(BtlFeat20_Multi* multi) {
    multi->timer             = RNG_Next(0xA) + 5;
    multi->screens[0].scaleX = 0x1000;
    multi->screens[0].scaleY = 0x19A;
    func_ov006_020ebf00(multi);
    return 2;
}

/// Shrinks the sprite while drifting it towards the other screen, then hands over once the
/// sub screen's copy becomes visible.
s32 func_ov006_020ebfc8(BtlFeat20_Multi* multi) {
    func_02026590(&multi->screens[0].scaleX, 0x1000, multi->timer);
    func_02026590(&multi->screens[0].scaleY, 0x1000, multi->timer);
    if (multi->screens[0].flip != 0) {
        multi->screens[0].x += 0x10000;
    } else {
        multi->screens[0].x -= 0x10000;
    }
    multi->timer--;
    if (multi->timer == 4) {
        multi->screens[0].updateSubAnimation = 1;
        multi->drawSubSprite                 = 1;
    }
    if (multi->timer == 0) {
        func_ov006_020ebf00(multi);
    }
    return 0;
}

s32 func_ov006_020ec054(BtlFeat20_Multi* multi) {
    multi->timer = 8;
    func_ov006_020ebf00(multi);
    return 2;
}

/// Spawns the hit effect on the mid-point of the flight, once per state run.
// Nonmatching: the bitfield test is materialised and the branch scheduled after the argument setup
s32 func_ov006_020ec070(BtlFeat20_Multi* multi) {
    s32 offset;
    s32 x;
    s32 y;

    multi->timer--;
    if (multi->timer == 5) {
        offset = (multi->screens[0].flip != 0) ? 0x20000 : -0x20000;
        x      = multi->screens[0].x + offset;
        y      = multi->screens[0].y - 0xA000;
        if (multi->screens[0].sprite.sprite.bits_0_1 == 0) {
            BtlEff_Splash_Spawn(2, x, y, multi->screens[0].z, 4, 1);
        } else {
            BtlEff_Splash_Spawn(1, x, y, multi->screens[0].z, 4, 1);
        }
    }
    if (multi->timer == 0) {
        func_ov006_020ebf00(multi);
    }
    return 0;
}

s32 func_ov006_020ec120(BtlFeat20_Multi* multi) {
    multi->timer         = 9;
    multi->drawSubSprite = 0;
    func_ov006_020ebf00(multi);
    return 2;
}

s32 func_ov006_020ec144(BtlFeat20_Multi* multi) {
    func_02026590(&multi->screens[0].unk_D8, 0, multi->timer);
    func_02026590(&multi->screens[0].scaleX, 0x19A, multi->timer);
    func_02026590(&multi->screens[0].scaleY, 0x2000, multi->timer);
    multi->timer--;
    if (multi->timer == 0) {
        func_ov006_020ebf00(multi);
    }
    return 0;
}

s32 func_ov006_020ec1b8(TaskPool* pool, Task* task, void* args) {
    BtlFeat20_Multi*      multi     = task->data;
    BtlFeat20_Multi_Args* multiArgs = args;

    MI_CpuSet(multi, 0, sizeof(BtlFeat20_Multi));

    multi->engine               = multiArgs->engine;
    multi->screens[0].animIndex = multiArgs->animIndex;
    multi->screens[0].x         = multiArgs->x;
    multi->screens[0].y         = multiArgs->y;
    multi->screens[0].z         = multiArgs->z;
    multi->screens[0].flip      = multiArgs->flip;
    multi->screens[0].scaleX    = 0x1000;
    multi->screens[0].scaleY    = 0;
    multi->screens[1]           = multi->screens[0];

    if (multiArgs->animIndex < 2) {
        BtlSprite_LoadFromTable(multiArgs->engine, &multi->screens[0].sprite, &Iden_BtlPly00, data_ov006_020f0b40,
                                multiArgs->animIndex, 0x3A, 0x50);
        BtlSprite_LoadFromTable(multiArgs->engine, &multi->screens[1].sprite, &Iden_BtlPly00, data_ov006_020f0b20,
                                multi->screens[1].animIndex, 0x3A, 0x50);
    } else {
        BtlSprite_LoadFromTable(multiArgs->engine, &multi->screens[0].sprite, &Iden_BtlPly03, data_ov006_020f0b40,
                                multiArgs->animIndex, 0x1F, 0x50);
        BtlSprite_LoadFromTable(multiArgs->engine, &multi->screens[1].sprite, &Iden_BtlPly03, data_ov006_020f0b20,
                                multi->screens[1].animIndex, 0x1F, 0x50);
    }

    BtlSprite_SetAnimFromTable(&multi->screens[0].sprite, multiArgs->animIndex, 1);
    BtlSprite_SetFlip(&multi->screens[0].sprite, multiArgs->flip);
    BtlSprite_SetAnimFromTable(&multi->screens[1].sprite, multi->screens[1].animIndex, 1);
    BtlSprite_SetFlip(&multi->screens[1].sprite, multi->screens[1].flip);
    BtlSprite_Update(&multi->screens[1].sprite);
    BtlSprite_Update(&multi->screens[0].sprite);
    multi->screens[0].updateSubAnimation = 0;
    multi->drawSubSprite                 = 0;
    if (multi->engine == DISPLAY_MAIN) {
        func_ov006_020ebf24(multi, data_ov006_020f0ef0);
    } else {
        func_ov006_020ebf24(multi, data_ov006_020f0ecc);
    }
    return 1;
}

// Nonmatching: the if-converted return emits its two conditional moves the other way around
s32 func_ov006_020ec39c(TaskPool* pool, Task* task, void* args) {
    BtlFeat20_Multi* multi = task->data;
    s32              result;

    if (multi->callbacks[multi->state] == NULL) {
        return 0;
    }
    do {
        result = multi->callbacks[multi->state](multi);
    } while (result == 2);
    if (result == 1) {
        return 0;
    }
    if (multi->screens[0].updateSubAnimation != 0) {
        BtlSprite_Update(&multi->screens[1].sprite);
        BtlSprite_Update(&multi->screens[1].sprite);
        BtlSprite_Update(&multi->screens[0].sprite);
        BtlSprite_Update(&multi->screens[0].sprite);
    }
    if (BtlActSp00_Released == 1) {
        return 0;
    }
    return 1;
}

// Nonmatching: instruction schedule of the second affine-transform block
s32 func_ov006_020ec430(TaskPool* pool, Task* task, void* args) {
    BtlFeat20_Multi* multi = task->data;
    s32              depth;
    s32              posX;
    s32              posY;

    // The sprite rises as it shrinks: half a tile per unit of lost height. The original keeps
    // the shifted height in a 64-bit temporary, so the halving stays two 12-bit shifts.
    depth = (s32)((0x800 + ((s64)(0x1000 - multi->screens[0].scaleY) << 16)) >> 12);
    if (multi->screens[0].sprite.sprite.bits_0_1 == 0) {
        posX = BtlStage_ToScreenX(0, multi->screens[0].x);
        posY = BtlStage_ToScreenY(0, multi->screens[0].y, multi->screens[0].z);
    } else {
        posX = BtlStage_ToScreenX(1, multi->screens[0].x);
        posY = BtlStage_ToScreenY(1, multi->screens[0].y, multi->screens[0].z);
    }
    posY = (s16)(posY - (depth >> 12));

    BtlSprite_SetPosition(&multi->screens[1].sprite, posX, posY);
    BtlSprite_SetPosition(&multi->screens[0].sprite, posX, posY);
    BtlSprite_SetAffineTransform(&multi->screens[1].sprite, 0, multi->screens[0].scaleX, multi->screens[0].scaleY, 1);
    BtlSprite_SetAffineTransform(&multi->screens[0].sprite, 0, multi->screens[0].scaleX, multi->screens[0].scaleY, 1);
    BtlSprite_SetSortKey(&multi->screens[1].sprite, 0x7FFFFFFF - multi->screens[0].y);
    BtlSprite_SetSortKey(&multi->screens[0].sprite, 0x7FFFFFFF - multi->screens[0].y);
    if (multi->drawSubSprite != 0) {
        if (SpriteMgr_IsAnimationFinished(&multi->screens[1].sprite.sprite) == 0) {
            BtlSprite_Render(&multi->screens[1].sprite);
        }
    }
    BtlSprite_Render(&multi->screens[0].sprite);
    return 1;
}

s32 func_ov006_020ec578(TaskPool* pool, Task* task, void* args) {
    BtlFeat20_Multi* multi = task->data;

    BtlSprite_Release(&multi->screens[1].sprite);
    BtlSprite_Release(&multi->screens[0].sprite);
    return 0;
}

s32 func_ov006_020ec598(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages stages = data_ov006_020f0b10;

    return stages.iter[stage](pool, task, args);
}

/// Spawns a `BtlFeat20_Multi` sub-task; `animIndex` selects the sprite variant (2/3 = sub screen).
void func_ov006_020ec5e0(s32 engine, u16 animIndex, s32 x, s32 y, s32 z, s32 flip) {
    BtlFeat20_Multi_Args multiArgs;

    multiArgs.engine    = engine;
    multiArgs.animIndex = animIndex;
    multiArgs.x         = x;
    multiArgs.y         = y;
    multiArgs.z         = z;
    multiArgs.flip      = flip;
    EasyTask_CreateTask(&gBattle->specialPool, &data_ov006_020f0b04, NULL, 0, NULL, &multiArgs);
}
