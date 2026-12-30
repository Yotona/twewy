#ifndef TWEWY_BATTLE_ENEMY_BOSS_BOSS00_H
#define TWEWY_BATTLE_ENEMY_BOSS_BOSS00_H

#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include "Engine/Resources/BgLayer.h"
#include <nitro/fx.h>

/// Where an attack task appears, copied whole from its creation arguments.
/// Three-phase bounce driven by func_ov018_020fdecc: each phase eases the velocity down over `duration` frames.
typedef struct Boss00Bounce {
    /* 0x0 */ s16 timer;
    /* 0x2 */ s16 duration;
    /* 0x4 */ s16 phase;
} Boss00Bounce; // Size: 0x6

typedef struct Boss00AttackSpawn {
    /* 0x00 */ Vec position;
    /* 0x0C */ s16 direction;
    /* 0x0E */ union {
        s16 unk_0E;
        u16 variant;
    };
} Boss00AttackSpawn; // Size: 0x10

/// Creation arguments of the Boss00 attack tasks.
typedef struct Boss00AttackArgs {
    /* 0x00 */ BattleActor*       owner;
    /* 0x04 */ Boss00AttackSpawn* spawn;
} Boss00AttackArgs; // Size: 0x8

struct Boss00Lrg;

typedef void (*Boss00LrgCallback)(struct Boss00Lrg*);

typedef struct Boss00Lrg {
    /* 0x000 */ BattleEnemyActor  base;
    /* 0x1C0 */ BattleSprite      sprite_1C0;
    /* 0x220 */ Boss00Bounce      bounce;
    /* 0x226 */ s16               unk_226;
    /* 0x228 */ s16               unk_228;
    /* 0x22A */ s16               unk_22A;
    /* 0x22C */ s16               unk_22C;
    /* 0x22E */ s16               unk_22E;
    /* 0x230 */ s16               unk_230;
    /* 0x232 */ s16               unk_232;
    /* 0x234 */ s16               unk_234;
    /* 0x236 */ s16               unk_236;
    /* 0x238 */ s16               unk_238;
    /* 0x23A */ u8                unk_23A[0x2];
    /* 0x23C */ Boss00LrgCallback unk_23C;
    /* 0x240 */ s32               unk_240;
    /* 0x244 */ s32               unk_244;
    /* 0x248 */ u8                unk_248[0x8];
    /* 0x250 */ s32               unk_250;
    /* 0x254 */ s32               unk_254;
    /* 0x258 */ s32               unk_258;
    /* 0x25C */ s32               unk_25C;
    /* 0x260 */ s32               unk_260;
    /* 0x264 */ u16               unk_264;
    /* 0x266 */ u8                unk_266[0x2];
    /* 0x268 */ s32               unk_268;
    /* 0x26C */ u16               unk_26C;
    /* 0x26E */ u8                unk_26E[0x2];
    /* 0x270 */ s32               unk_270;
} Boss00Lrg; // Size: 0x274

/// Creation arguments of Task_Boss00Sml_RG_Spl: the spawn record plus where the small Noise flies.
typedef struct Boss00SmlSplArgs {
    /* 0x00 */ BattleEnemySpawn spawn;
    /* 0x14 */ s32              unk_14;
    /* 0x18 */ s32              unk_18;
    /* 0x1C */ s32              unk_1C;
    /* 0x20 */ u16              unk_20;
    /* 0x22 */ s16              unk_22;
} Boss00SmlSplArgs; // Size: 0x24

struct BtlFldBoss00;

typedef void (*BtlFldBoss00Callback)(struct BtlFldBoss00*);

typedef struct BtlFldBoss00 {
    /* 0x00 */ BgLayer              layer;
    /* 0xBC */ BattleStage*         camera;
    /* 0xC0 */ s16                  stateTimer;
    /* 0xC2 */ s16                  stateStep;
    /* 0xC4 */ BtlFldBoss00Callback state;
} BtlFldBoss00; // Size: 0xC8

// Boss00Light_RG.c
extern const TaskHandle Tsk_Boss00Light_RG;

// Boss00Lrg.c
extern const BinIdentifier    Boss00Lrg_Idens[3];
extern u16                    data_ov018_020ff648;
extern s32                    data_ov018_020ff64c;
extern s32                    data_ov018_020ff650;
extern s32                    data_ov018_020ff654;
extern const TaskHandle       Tsk_Boss00Lrg;
extern const BattleSpriteDesc data_ov018_020fede0;
extern u32                    data_ov018_020ff4b0[2];

// TaskBoss00OBJ_UG.c
extern const BinIdentifier data_ov018_020ff2f0;
/**
 * @brief Advances a drop-in bounce: up, down past the ground, then settle.
 *
 * @param bounce   Bounce progress.
 * @param position Height being moved.
 * @param velocity Vertical speed used by the bounce.
 * @return FALSE once the bounce has settled, TRUE while it runs.
 */
s32 func_ov018_020fdecc(Boss00Bounce* bounce, s32* position, s32* velocity);

/**
 * @brief Spawns the five scenery props of the Boss00 field.
 */
void TaskBoss00OBJ_UG_CreateTask(void);

// Boss00Sml_RG.c
extern const BinIdentifier     data_ov018_020fec90[2];
extern const BattleSpriteDesc* data_ov018_020ff42c[2];
extern const TaskHandle        Tsk_Boss00Sml_RG_Spl;
extern const TaskHandle        Tsk_Boss00Sml_RG;

// Boss00f_RG.c
extern const TaskHandle Tsk_Boss00f_RG;

// BtlFldBoss00_RG.c
extern const TaskHandle Tsk_BtlFldBoss00_RG;
extern u16              data_ov018_020ff640;
extern u16              data_ov018_020ff646;
extern u16              data_ov018_020ff642;
extern u16              data_ov018_020ff644;

// BtlFldBoss00_UG.c
extern const TaskHandle Tsk_BtlFldBoss00_UG;

// BtlObsBoss00.c
extern const TaskHandle Tsk_BtlObsBoss00;

// TaskBoss00_Blink.c
/**
 * @brief Leaves five afterimages of the boss on its own screen.
 *
 * @param boss    The boss to copy.
 * @param isShort TRUE for afterimages that fade almost at once, FALSE for long ones.
 */
void func_ov018_020fd858(Boss00Lrg* boss, s32 isShort);

// TaskBoss00_Cross.c
/**
 * @brief Spawns the crossing-bat attack.
 *
 * @param boss  The attacking boss.
 * @param spawn Where the attack appears and which way it flies.
 */
void TaskBoss00_Cross_CreateTask(Boss00Lrg* boss, Boss00AttackSpawn* spawn);

// TaskBoss00_Darkness.c
/**
 * @brief Spawns the darkness attack.
 *
 * @param boss  The attacking boss.
 * @param spawn Where the attack appears and which way it faces.
 */
void TaskBoss00_Darkness_CreateTask(Boss00Lrg* boss, Boss00AttackSpawn* spawn);

/**
 * @brief Spawns one glowing eye of the darkness attack.
 *
 * @param boss  The attacking boss.
 * @param spawn Where the eye appears and which way it faces.
 */
void TaskBoss00_DarkEye_CreateTask(Boss00Lrg* boss, Boss00AttackSpawn* spawn);

// TaskBoss00_Glide.c
/**
 * @brief Spawns the hit area that follows the gliding boss.
 *
 * @param boss The attacking boss.
 */
void TaskBoss00_Glide_CreateTask(Boss00Lrg* boss);

// TaskBoss00_Sonic.c
/**
 * @brief Spawns one sonic beam.
 *
 * @param boss  The attacking boss.
 * @param spawn Where the beam starts, which way it goes and how far.
 */
void TaskBoss00_Sonic_CreateTask(Boss00Lrg* boss, Boss00AttackSpawn* spawn);

// TaskBoss00_Spark.c
extern const TaskHandle Tsk_TaskBoss00_Spark;

// TaskBoss00_Supple.c
extern const TaskHandle Tsk_TaskBoss00_Supple;

#endif
