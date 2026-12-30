#ifndef TWEWY_BATTLE_ENEMY_BTLENMMGR_H
#define TWEWY_BATTLE_ENEMY_BTLENMMGR_H

#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlCollision.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlSprite.h"
#include "Engine/EasyTask.h"
#include "Engine/File/DatMgr.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/ScreenMapper.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include <nitro/types.h>

/// Bit view shared by the noise parameter flags (`flags16`) and the actor flags (`flags196`).
typedef union BattleEnemyFlags {
    /* 0x0 */ u16 raw;
    struct {
        /* bit 0 */ u16       b0   : 1;
        /* bit 1 */ u16       b1   : 1;
        /* bit 2 */ u16       b2   : 1;
        /* bit 3 */ u16       b3   : 1;
        /* bit 4 */ u16       b4   : 1;
        /* bit 5 */ u16       b5   : 1;
        /* bit 6 */ u16       b6   : 1;
        /* bit 7 */ u16       b7   : 1;
        /* bit 8 */ u16       b8   : 1;
        /* bit 9 */ u16       b9   : 1;
        /* bit 10 */ u16      b10  : 1;
        /* bit 11 */ u16      b11  : 1;
        /* bits 12..15 */ u16 rest : 4;
    } bits;
} BattleEnemyFlags; // Size: 0x2

/// The battle actor every cut-in, enemy shot and noise enemy starts with: what `BtlEnmAi_InitEmpty` resets.
/// Types built on it open with a `BattleEnemyActor base;` member, and `&x->base` is what the shared actor functions
/// take.
typedef struct BattleEnemyActor {
    /* 0x000 */ BattleActor              actor;
    /* 0x07C */ s32                      group; // index into BtlEnmParam_Table
    /* 0x080 */ u16                      spriteIndex;
    /* 0x082 */ u16                      id;    // running cut-in instance id
    /* 0x084 */ BattleSprite             sprite;
    /* 0x0E4 */ BattleSprite             subSprite;
    /* 0x144 */ BattleCollider           collider;
    /* 0x178 */ BattleListNode           node;
    /* 0x184 */ struct BattleEnemyActor* partner; // the actor this one is paired with (UG/RG twin, cut-in partner)
    /* 0x188 */ void*                    unk_188; // per-type pointer: a twin's shared state, a spawn list, ...
    /* 0x18C */ u16                      flags18C;
    /* 0x18E */ s16                      exp;     // experience granted on defeat
    /* 0x190 */ s16                      pp;      // PP granted on defeat
    /* 0x192 */ s16                      unk_192;
    /* 0x194 */ s16                      unk_194;
    /* 0x196 */ BattleEnemyFlags         flags196;     // { ...; hasPalette : 1 @0x100; ... }
    /* 0x198 */ s16                      idleBase;     // main screen: frames waited before acting
    /* 0x19A */ s16                      idleRange;    // main screen: random extra frames
    /* 0x19C */ s16                      attackChance; // main screen: percent chance to attack
    /* 0x19E */ s16                      subIdleBase;  // sub screen counterparts
    /* 0x1A0 */ s16                      subIdleRange;
    /* 0x1A2 */ s16                      subAttackChance;
    /* 0x1A4 */ s16                      seqTimer;  // frames into the current reaction sequence phase
    /* 0x1A6 */ s16                      seqLength; // length of the current phase
    /* 0x1A8 */ s16                      seqPhase;  // reaction sequence phase
    /* 0x1AA */ s16                      unk_1AA;
    /* 0x1AC */ s32                      homeX;     // spawn position, where the actor returns to
    /* 0x1B0 */ s32                      homeY;
    /* 0x1B4 */ s32                      homeZ;
    /* 0x1B8 */ s32                      scaleX; // sprite scale, 20.12 fixed point
    /* 0x1BC */ s32                      scaleY;
} BattleEnemyActor;                              // Size: 0x1C0

/// Per-actor battle parameters, `BtlEnmParam_Table[group][spriteIndex]`: stats, hit box and drop table.
typedef struct BattleEnemyParams {
    /* 0x00 */ u8               unk_00;
    /* 0x01 */ u8               radius;          // pixels
    /* 0x02 */ u8               height;          // pixels
    /* 0x03 */ u8               collisionRadius; // pixels
    /* 0x04 */ u8               collisionHeight; // pixels
    /* 0x05 */ s8               centerOffsetX;
    /* 0x06 */ s8               centerHeight;
    /* 0x07 */ u8               pp;  // PP granted on defeat
    /* 0x08 */ u16              exp; // experience granted on defeat
    /* 0x0A */ s16              maxHp;
    /* 0x0C */ s16              powerPercent;
    /* 0x0E */ s16              damageTakenPercent;
    /* 0x10 */ s16              unk_10;
    /* 0x12 */ s16              unk_12;
    /* 0x14 */ u16              impactPercent;
    /* 0x16 */ BattleEnemyFlags flags16;
    /* 0x18 */ s8               damping;     // subtracted from the actor's damping scale
    /* 0x19 */ s8               floatHeight; // pixels above the floor it hovers at
    /* 0x1A */ u16              unk_1A;
    /* 0x1C */ s16              idleBase;    // see BattleEnemyActor
    /* 0x1E */ s16              idleRange;
    /* 0x20 */ s16              attackChance;
    /* 0x22 */ s16              subIdleBase;
    /* 0x24 */ s16              subIdleRange;
    /* 0x26 */ s16              subAttackChance;
    /* 0x28 */ u16              parTime; // added to the battle par time when spawned
    /* 0x2A */ u16              unk_2A;
    /* 0x2C */ u16              dropItems[4];
    /* 0x34 */ s16              dropRates[4];
} BattleEnemyParams; // Size: 0x3C

/// A regular noise: the enemy actor plus the movement state its approach, attack and leave state machines run on.
typedef struct BattleNoiseActor {
    /* 0x000 */ BattleEnemyActor base;
    /* 0x1C0 */ BattleSpriteDesc shotLoadParams;
    /* 0x1D0 */ s32              velocityX;
    /* 0x1D4 */ s32              velocityY;
    /* 0x1D8 */ s32              velocityZ;
    /* 0x1DC */ s32              targetX;
    /* 0x1E0 */ s32              targetY;
    /* 0x1E4 */ s32              targetZ;
    /* 0x1E8 */ s32              unk_1E8;
    /* 0x1EC */ s32              timer;
    /* 0x1F0 */ s32              timerLimit;
    /* 0x1F4 */ s32              state;
} BattleNoiseActor; // Size: 0x1F8

/// Bit view of the enemy manager's state byte (`gBattleEnemyMgr->flags`).
typedef union BattleEnemyMgrFlags {
    /* 0x0 */ u8 raw;
    struct {
        /* bit 0 */ u8     b0   : 1;
        /* bit 1 */ u8     b1   : 1;
        /* bit 2 */ u8     b2   : 1;
        /* bit 3 */ u8     b3   : 1;
        /* bits 4..7 */ u8 rest : 4;
    } bits;
} BattleEnemyMgrFlags; // Size: 0x1

/// Global state of the enemy manager: the formation's attacker limits and the per-engine targets and task pools.
/// Engine index 2 aliases the main screen.
typedef struct BattleEnemyMgrWork {
    /* 0x00 */ u16                 spawnCount;       // noise pairs spawned so far; seeds `BattleEnemyActor::id`
    /* 0x02 */ u8                  maxSubAttackers;  // size of `BtlEnmAi_SubAttackers` in use
    /* 0x03 */ u8                  maxMainAttackers; // size of `BtlEnmAi_MainAttackers` in use
    /* 0x04 */ BattleEnemyMgrFlags flags;
    /* 0x05 */ u8                  unk_05[0x8 - 0x5];
    /* 0x08 */ void*               targetMain; // the actor main-screen noise go after (the player)
    /* 0x0C */ void*               targetSub;  // the actor sub-screen noise go after (the partner)
    /* 0x10 */ void*               targetExtra;
    /* 0x14 */ void*               poolMain;   // task pool per engine
    /* 0x18 */ void*               poolSub;
    /* 0x1C */ void*               poolExtra;
} BattleEnemyMgrWork; // Size: 0x20

extern u8 BtlEnmMgr_Work[];
#define gBattleEnemyMgr ((BattleEnemyMgrWork*)BtlEnmMgr_Work)

/// One task-spawn record produced while parsing a cut-in script; also the data block the
/// EasyTask callbacks receive.
typedef struct BattleEnemySpawn {
    /* 0x00 */ s32 group;
    /* 0x04 */ u16 sprite;
    /* 0x06 */ union {
        u16              flags;
        BattleEnemyFlags spawnFlags;
    };

    /* 0x08 */ s32 x;
    /* 0x0C */ s32 y;
    /* 0x10 */ s32 z;
} BattleEnemySpawn; // Size: 0x14

/// Cursor over a noise's script data, handed to its main and sub screen tasks.
typedef struct BattleEnemyScript {
    /* 0x00 */ void* data;
    /* 0x04 */ u16   count;
    /* 0x06 */ u16   flags;
    /* 0x08 */ s32   cursor;
    /* 0x0C */ s32   unk_0C;
    /* 0x10 */ s32   unk_10;
} BattleEnemyScript; // Size: 0x14

/// A circular buffer of motion tracks plus the playback cursor.
typedef struct BattleEnemyAfterimage {
    /* 0x00 */ Vec* tracks;
    /* 0x04 */ u16  count;
    /* 0x06 */ u16  cursor;
} BattleEnemyAfterimage; // Size: 0x8

/// MARK: Afterimages
/**
 * @brief Forgets every recorded position of an afterimage buffer
 *
 * @param tracks The afterimage buffer
 */
void BtlEnmMgr_ClearAfterimage(BattleEnemyAfterimage* tracks);

/**
 * @brief Sets up an afterimage buffer over caller-owned storage and clears it
 *
 * @param tracks The afterimage buffer
 * @param data Storage for the recorded positions
 * @param count Number of positions it holds
 */
void BtlEnmMgr_InitAfterimage(BattleEnemyAfterimage* tracks, Vec* data, u16 count);

/**
 * @brief Draws the noise translucently at every recorded position, then records its current position
 *
 * @param tracks The afterimage buffer
 * @param actor The noise
 */
void BtlEnmMgr_RenderAfterimage(BattleEnemyAfterimage* tracks, BattleNoiseActor* actor);

/// MARK: Formations
/**
 * @brief Spawns a noise formation
 *
 * @param index Formation index; 0 or past the last formation spawns the custom formation
 */
void BtlEnmMgr_StartFormation(s32 index);

/**
 * @brief Clears the custom formation kept in the save the first time it is used
 */
void BtlEnmMgr_InitSave(void);

/**
 * @brief Reads one value of the custom formation: group, sprite and count for each of three noise
 *
 * @param index Slot index, 0-8
 * @return The slot value
 */
u32 BtlEnmMgr_GetCustomSlot(s32 index);

/**
 * @brief Spawns a noise pair: one task on each screen, linked as partners
 *
 * @param mainHandle Task of the main-screen half, NULL for none
 * @param subHandle Task of the sub-screen half, NULL for none
 * @param mainData Spawn record of the main-screen half
 * @param subData Spawn record of the sub-screen half
 */
void BtlEnmMgr_SpawnPair(const TaskHandle* mainHandle, const TaskHandle* subHandle, void* mainData, void* subData);

/**
 * @brief Creates the tasks of a noise pair and links their actors; the main task is deleted again if the sub task fails
 *
 * @param subHandle Task of the sub-screen half, NULL for none
 * @param mainHandle Task of the main-screen half, NULL for none
 * @param subData Spawn record of the sub-screen half
 * @param mainData Spawn record of the main-screen half
 * @param subOut Receives the main task id, -1 if none
 * @param mainOut Receives the sub task id, -1 if none
 * @return 1 on success
 */
s32 BtlEnmMgr_CreatePairTasks(const TaskHandle* subHandle, const TaskHandle* mainHandle, void* subData, void* mainData,
                              s32* subOut, s32* mainOut);

/**
 * @brief Initialises an enemy actor from its spawn record and its group's parameters
 *
 * @param actor The enemy actor
 * @param spawn The spawn record
 * @return Nothing meaningful
 */
s32 BtlEnmMgr_InitActor(BattleEnemyActor* actor, BattleEnemySpawn* spawn);

/**
 * @brief Spawns the boss HP bar for an actor, once per battle
 *
 * @param actor The boss actor
 * @return 1 if the bar was spawned
 */
s32 BtlEnmMgr_SpawnBossBar(BattleActor* actor);

/// MARK: Movement sequences
/**
 * @brief Sets the noise field at 0x1E8 to -1
 *
 * @param actor The noise
 */
void func_ov003_020c2b5c(BattleNoiseActor* actor);

/**
 * @brief Resets a noise to its idle state; main-screen noise get gravity back
 *
 * @param actor The noise
 */
void BtlEnmMgr_ResetNoise(BattleNoiseActor* actor);

/**
 * @brief Checks the noise against the main stage edges: near an edge, only when the player is near the same edge
 *
 * @param actor The noise
 * @return 0 when the noise is near an edge the player is not near, else 1
 */
s32 func_ov003_020c2bbc(BattleNoiseActor* actor);

/**
 * @brief Leap sequence: take-off, flight to a target and landing; the second animation set plays when leaping backwards
 *
 * @param actor The noise
 * @param animBase First of six animations
 * @param targetX Target x, 20.12 fixed point
 * @param targetY Target y, 20.12 fixed point
 * @param targetZ Target height, 20.12 fixed point
 * @param speed Flight speed, 20.12 fixed point per frame
 * @return 1 while the sequence runs, 0 once it has finished
 */
s32 BtlEnmMgr_UpdateLeap(BattleNoiseActor* actor, s32 animBase, s32 targetX, s32 targetY, s32 targetZ, s32 speed);

/**
 * @brief Dash sequence across the main screen with a random vertical drift, ending near an edge or after 90 frames
 *
 * @param actor The noise
 * @param animBase First of six animations
 * @param speed Horizontal speed, 20.12 fixed point per frame
 * @param spread Largest vertical speed, 20.12 fixed point per frame
 * @return 1 while the sequence runs, 0 once it has finished
 */
s32 BtlEnmMgr_UpdateDash(BattleNoiseActor* actor, s32 animBase, s32 speed, s32 spread);

/**
 * @brief Partner swap sequence: waits until the partner is ready too, then both swap stats between their animations
 *
 * @param actor The noise
 * @param animBase First of two animations
 * @return 1 while the sequence runs, 0 once it has finished
 */
s32 BtlEnmMgr_UpdateSwap(BattleNoiseActor* actor, u16 animBase);

/**
 * @brief Turns the stage clamp back on for an unclamped actor once it is inside the stage
 *
 * @param actor The enemy actor
 */
void BtlEnmMgr_ClampOnceInside(BattleEnemyActor* actor);

/**
 * @brief Resets the reaction sequence and the stagger, launch, hold, throw and guard flags
 *
 * @param actor The enemy actor
 */
void BtlEnmMgr_ResetState(BattleEnemyActor* actor);

/**
 * @brief Clamps an x position into the main stage
 *
 * @param value The x position, 20.12 fixed point
 * @param margin Distance to keep from the edges, 20.12 fixed point
 * @return 1 if it was clamped
 */
s32 BtlEnmMgr_ClampToStageX(s32* value, s32 margin);

/**
 * @brief Scales a vector by a factor computed from its x and y lengths
 *
 * @param src The vector
 * @param dst Receives the scaled vector
 */
void func_ov003_020c39b0(Vec* src, Vec* dst);

/**
 * @brief Moves the partner and the sub-screen camera to a position
 *
 * @param x Field x position, 20.12 fixed point
 * @param y Field y position, 20.12 fixed point
 */
void BtlEnmMgr_PlacePartner(s32 x, s32 y);

/// MARK: Sprites
/**
 * @brief Checks whether a sprite is on the sub screen
 *
 * @param sprite The sprite
 * @return 1 on the sub screen
 */
s32 BtlEnmMgr_IsSubScreen(BattleSprite* sprite);

/**
 * @brief Loads a table-driven sprite
 *
 * @param engine Screen engine
 * @param sprite The sprite
 * @param iden The graphics file
 * @param table Animation table
 * @param index Table entry to start on
 * @param paletteEntry Palette entry in the file
 * @param charTiles Character tiles to reserve, in 32-tile units
 * @param paletteSlots Palette slots to reserve
 * @param loadType How the resources are loaded
 * @param packIndex Entry of the file inside its pack
 */
void BtlEnmMgr_LoadSprite(s32 engine, BattleSprite* sprite, const BinIdentifier* iden, const BattleSpriteAnim* table,
                          u16 index, u16 paletteEntry, u16 charTiles, s16 paletteSlots, u16 loadType, s16 packIndex);

/**
 * @brief Changes a sprite's animation, directly or through its table depending on how it was loaded
 *
 * @param sprite The sprite
 * @param animIndex Animation, or table entry
 * @param playOnce Nonzero plays it once instead of looping
 * @return The BtlSprite result, 1 for other sprite kinds
 */
s32 BtlEnmMgr_SetAnim(BattleSprite* sprite, u16 animIndex, s32 playOnce);

/**
 * @brief Clears a sprite's animation
 *
 * @param sprite The sprite
 * @return 0
 */
s32 BtlEnmMgr_StopAnim(BattleSprite* sprite);

/// MARK: Per-screen lookups
/**
 * @brief Looks up the stage of a sprite's screen
 *
 * @param sprite The sprite
 * @return Stage index, 0 main or 1 sub
 */
s32 BtlEnmMgr_GetSpriteStageIndex(BattleSprite* sprite);

/**
 * @brief Looks up the stage of a sprite's screen
 *
 * @param sprite The sprite
 * @return Nothing meaningful
 */
struct BattleStage;
struct BattleStage* BtlEnmMgr_GetSpriteStage(BattleSprite* sprite);

/**
 * @brief Refreshes the per-screen task pool table and looks up a screen's pool
 *
 * @param index Screen engine
 * @return The screen's task pool
 */
TaskPool* BtlEnmMgr_GetPool(u32 index);

/**
 * @brief Looks up the task pool of the noise's screen
 *
 * @param actor The noise
 * @return The task pool
 */
TaskPool* BtlEnmMgr_GetActorPool(BattleEnemyActor* actor);

/**
 * @brief Looks up the stage of the noise's screen; the result is discarded
 *
 * @param actor The noise
 */
struct BattleStage* BtlEnmMgr_GetActorStage(BattleNoiseActor* actor);

/**
 * @brief Refreshes the per-screen target table; the looked up target is discarded
 *
 * @param actor The noise
 */
BattleActor* BtlEnmMgr_GetActorTarget(BattleNoiseActor* actor);

/**
 * @brief Looks up which screen an attack hits
 *
 * @param id Attack id
 * @return The attack's screen
 */
u32 BtlEnmMgr_GetAttackScreen(u32 id);

/**
 * @brief Plays a sound effect panned on a screen
 *
 * @param engine Screen engine; 2 plays on the main screen
 * @param seIdx Sound effect
 * @param x Field x position to pan to, 20.12 fixed point
 */
void BtlEnmMgr_PlaySe(s32 engine, SndMgrSeIdx seIdx, s32 x);

/// MARK: Misc
/**
 * @brief Zeroes three halfwords
 *
 * @param tracks The halfwords
 */
void func_ov003_020c3b1c(u16* tracks);

/**
 * @brief Picks an entry from cumulative weights
 *
 * @param weights Weight of each entry
 * @param count Number of entries
 * @param target Random value below the total weight
 * @return The first entry whose running total exceeds target; the weights pointer if none does
 */
s32 BtlEnmMgr_PickWeighted(u16* weights, s32 count, s32 target);

/**
 * @brief Checks whether noise should hold still: a special attack runs and no boss explosion plays
 *
 * @param actor The asking actor (unused)
 * @return 1 when paused
 */
s32 BtlEnmMgr_IsPausedForSpecial(void* actor);

/**
 * @brief Checks whether a special attack is running
 *
 * @return The special-attack battle flag
 */
s32 BtlEnmMgr_IsSpecialActive(void);

/**
 * @brief Points a script cursor at script data and rewinds it
 *
 * @param buffer The cursor
 * @param data Script data
 * @param count Number of entries
 */
void BtlEnmMgr_InitScript(BattleEnemyScript* buffer, void* data, s16 count);

/**
 * @brief Looks up the sprite description of the actor's group and sprite
 *
 * @param actor The enemy actor
 * @return The sprite description
 */
const BattleSpriteDesc* BtlEnmMgr_GetSpriteDesc(BattleEnemyActor* actor);

/**
 * @brief Looks up the battle parameters of the actor's group and sprite
 *
 * @param actor The enemy actor
 * @return The parameters
 */
BattleEnemyParams* BtlEnmMgr_GetParams(BattleEnemyActor* actor);

/**
 * @brief Does nothing
 *
 * @param actor The enemy actor
 */
void func_ov003_020c3e64(BattleEnemyActor* actor);

/**
 * @brief Links the noise with a noise of the given group on the other screen
 *
 * @param actor The noise
 * @param group Group of the partner to find
 */
void BtlEnmMgr_LinkWithGroup(BattleNoiseActor* actor, s32 group);

/// Noise state kept across battles (`magic` marks it initialised).
typedef struct BattleEnemySave {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 slots[9];
    /* 0x28 */ s32 topRow;
    /* 0x2C */ s32 selectedRow;
    /* 0x30 */ u32 magic;
} BattleEnemySave; // Size: 0x34

extern BattleEnemySave gBattleEnemySave;

#endif // TWEWY_BATTLE_ENEMY_BTLENMMGR_H
