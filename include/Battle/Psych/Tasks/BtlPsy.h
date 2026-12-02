#ifndef TWEWY_BATTLE_PSYCH_TASKS_BTLPSY_H
#define TWEWY_BATTLE_PSYCH_TASKS_BTLPSY_H

#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Psych/BtlCameraShake.h"
#include "Battle/Psych/BtlPsyTrail.h"
#include "Engine/Core/OamMgr.h"
#include <nitro/fx.h>
#include <nitro/math.h>

/// MARK: Lock-on targets

/// An actor a lock-on psych has marked, with its marker task.
typedef struct BattlePsychTarget {
    /* 0x00 */ BattleActor*   actor;
    /* 0x04 */ u32            taskId;
    /* 0x08 */ BattleListNode node;
} BattlePsychTarget; // Size: 0x14

/**
 * @brief Removes a target from a lock-on list and deletes its marker
 *
 * @param list The lock-on target list
 * @param entry The target, may be NULL
 */
void SubTsk_BtlPsy_Thunder_RemoveEntry(BattleList* list, BattlePsychTarget* entry);

/**
 * @brief Removes the first target of a lock-on list
 *
 * @param list The lock-on target list
 */
void SubTsk_BtlPsy_Thunder_RemoveFirst(BattleList* list);

/**
 * @brief Finds the target entry of an actor
 *
 * @param list The lock-on target list
 * @param actor The actor to look for
 * @return The target, NULL if the actor is not marked
 */
BattlePsychTarget* SubTsk_BtlPsy_Thunder_Find(BattleList* list, BattleActor* actor);

/**
 * @brief Checks whether a lock-on list is empty
 *
 * @param list The lock-on target list
 * @return TRUE when no target is left
 */
s32 SubTsk_BtlPsy_Thunder_IsEmpty(BattleList* list);

/// Argument of SubTsk_BtlPsy_Thunder.
typedef struct BattlePsychThunderArgs {
    /* 0x0 */ BattlePsych* effect;
    /* 0x4 */ BattleList*  targets;  // struck targets are removed
    /* 0x8 */ s32*         finished; // set to 1 when the bolt is gone
} BattlePsychThunderArgs;            // Size: 0xC

/// A lock-on thunderbolt travelling from target to target.
typedef struct BattlePsychThunder {
    /* 0x00 */ s32                    phase;
    /* 0x04 */ BattlePsychThunderArgs args;
    /* 0x10 */ BattleActor*           target;
    /* 0x14 */ BattleSprite           sprite;
    /* 0x74 */ Vec2p                  position;
    /* 0x7C */ s32                    speed;
    /* 0x80 */ s32                    angle;
} BattlePsychThunder; // Size: 0x84

/**
 * @brief Gets the first target of a lock-on list
 *
 * @param list The lock-on target list
 * @return The target, NULL if the list is empty
 */
BattlePsychTarget* SubTsk_BtlPsy_Thunder_GetFirst(BattleList* list);

/**
 * @brief Checks whether an actor is marked
 *
 * @param list The lock-on target list
 * @param actor The actor to look for
 * @return TRUE when the actor is in the list
 */
s32 SubTsk_BtlPsy_Thunder_Contains(BattleList* list, BattleActor* actor);

/**
 * @brief Sends a thunderbolt through every target of a lock-on list, one after the other
 *
 * @param effect The psych the task belongs to
 * @param targets The lock-on target list; each target struck is removed
 * @param finished Set to 1 when the bolt is gone
 * @return The task id, -1 if it could not be created
 */
s32 SubTsk_BtlPsy_Thunder_CreateTask(BattlePsych* effect, BattleList* targets, s32* finished);

/**
 * @brief Empties a lock-on target list
 *
 * @param list The lock-on target list
 */
void SubTask_BtlPsy_Target_InitList(BattleList* list);

/**
 * @brief Removes every target from a lock-on list and deletes its markers
 *
 * @param list The lock-on target list
 */
void SubTask_BtlPsy_Target_ClearList(BattleList* list);

/**
 * @brief Marks an actor as a lock-on target, unless it is defeated or intangible
 *
 * @param list The lock-on target list
 * @param actor The actor to mark
 */
void SubTask_BtlPsy_Target_Add(BattleList* list, BattleActor* actor);

/**
 * @brief Starts the bolt dropping onto its first target
 *
 * @param self The thunderbolt
 */
void BtlPsy_LockOnThunder_D_StartDrop(BattlePsychThunder* self);

/**
 * @brief Advances a dropping bolt; it strikes when its animation ends
 *
 * @param self The thunderbolt
 */
void BtlPsy_LockOnThunder_D_UpdateDrop(BattlePsychThunder* self);

/**
 * @brief Moves a bolt towards its next target and strikes on arrival
 *
 * @param self The thunderbolt
 */
void BtlPsy_LockOnThunder_D_UpdateChase(BattlePsychThunder* self);

/**
 * @brief Advances a bolt striking the same target again
 *
 * @param self The thunderbolt
 */
void BtlPsy_LockOnThunder_D_UpdateRestrike(BattlePsychThunder* self);

/**
 * @brief Moves a bolt off the screen once no target is left
 *
 * @param self The thunderbolt
 */
void BtlPsy_LockOnThunder_D_UpdateExit(BattlePsychThunder* self);

/**
 * @brief Unmarks a lock-on target
 *
 * @param list The lock-on target list
 * @param actor The actor to unmark
 */
void SubTask_BtlPsy_Target_Remove(BattleList* list, BattleActor* actor);

/**
 * @brief Spawns a falling meteor fragment
 *
 * @param effect The psych the task belongs to
 * @param x World x, 0x1000 = 1 pixel
 * @param y World y, 0x1000 = 1 pixel
 * @param z World z (height, negative is up), 0x1000 = 1 pixel
 * @param vx X speed per frame, 0x1000 = 1 pixel
 * @param vy Y speed per frame, 0x1000 = 1 pixel
 * @param vz Z speed per frame, 0x1000 = 1 pixel
 * @param animation Psych animation of the fragment
 * @param trail Nonzero draws a trail behind it
 * @return The task id, -1 if it could not be created
 */
s32 SubTsk_BtlPsy_BrokenMeteor_CreateTask(BattlePsych* effect, s32 x, s32 y, s32 z, s32 vx, s32 vy, s32 vz, s32 animation,
                                          s32 trail);

/// MARK: Thunder and shock waves

/// Work of Task_BtlPsy_LineThunder_S.
typedef struct BattlePsychLineThunder {
    /* 0x00 */ s32          phase;
    /* 0x04 */ BattlePsych* effect;
    /* 0x08 */ u8           timer;
    /* 0x09 */ u8           reserved;
    /* 0x0A */ s16          x;
    /* 0x0C */ s16          y;
    /* 0x0E */ s16          previousX;
    /* 0x10 */ s16          previousY;
    /* 0x12 */ u16          padding;
} BattlePsychLineThunder; // Size: 0x14

/**
 * @brief Spawns a thunder strike along a line
 *
 * @param effect The psych the task belongs to
 * @param kind Strike kind, 0..3
 * @param x Screen x of the start, in pixels
 * @param y Screen y of the start, in pixels
 * @param previousX Screen x of the end, in pixels
 * @param previousY Screen y of the end, in pixels
 * @param lifetime Frames the strike lasts
 * @return The task id, -1 if it could not be created
 */
s32 SubTsk_BtlPsy_SlashThunder_CreateTask(BattlePsych* effect, s32 kind, s32 x, s32 y, s32 previousX, s32 previousY,
                                          s32 lifetime);

/// One straight shot psych, per `BattlePsych.index`.
typedef struct BattlePsychStraightShotKind {
    /* 0x00 */ s32 kind;          // shock wave kind
    /* 0x04 */ s32 alternateKind; // shock wave kind with the brand that favours it
    /* 0x08 */ u8  mode;          // shock wave mode
    /* 0x09 */ u8  reserved[3];
    /* 0x0C */ s32 angleLimit;    // largest angle from the horizontal, 0x10000 = full turn
    /* 0x10 */ u8  count;         // shock waves per shot
    /* 0x11 */ u8  padding[3];
} BattlePsychStraightShotKind;    // Size: 0x14

/// Argument of Tsk_BtlPsy_ShockWave_Body.
typedef struct BattlePsychShockWaveArgs {
    /* 0x00 */ BattlePsych* effect;
    /* 0x04 */ s32          kind;
    /* 0x08 */ Vec          position; // world position, 0x1000 = 1 pixel
    /* 0x14 */ s32          angle;    // 0x10000 = full turn
    /* 0x18 */ s32          unk_18;
    /* 0x1C */ s32          mode;
    /* 0x20 */ u8           flag;
    /* 0x21 */ u8           reserved[3];
    /* 0x24 */ s32          trail;
} BattlePsychShockWaveArgs; // Size: 0x28

/// One boomerang shot psych, per `BattlePsych.index`.
typedef struct BattlePsychBoomerangKind {
    /* 0x0 */ s32 kind;       // shock wave kind
    /* 0x4 */ u32 angleLimit; // largest angle from the horizontal, 0x10000 = full turn
} BattlePsychBoomerangKind;   // Size: 0x8

/// Work of Tsk_BtlPsy_StraightShot_T.
typedef struct BattlePsychStraightShot {
    /* 0x00 */ s32          phase;
    /* 0x04 */ BattlePsych* effect;
    /* 0x08 */ s16          x; // aim point, screen pixels
    /* 0x0A */ s16          y;
    /* 0x0C */ u8           count;
    /* 0x0D */ u8           timer;
    /* 0x0E */ u16          reserved;
    /* 0x10 */ u32          effectTaskId; // launch flash
} BattlePsychStraightShot;                // Size: 0x14

extern const BattlePsychStraightShotKind BtlPsy_StraightShot_T_Kinds[10];

/**
 * @brief Fires the shock waves of a straight shot from the player towards its aim point
 *
 * @param self The straight shot
 * @return TRUE while the badge has uses left
 */
s32 SubTsk_BtlPsy_SlashThunder_FireStraightShot(BattlePsychStraightShot* self);

/// Argument of the psych tasks that only need their psych.
typedef struct BattlePsychArgs {
    /* 0x0 */ BattlePsych* effect;
} BattlePsychArgs; // Size: 0x4

/**
 * @brief Task function of Task_BtlPsy_LineThunder_S
 *
 * @param pool The psych task pool
 * @param task The task
 * @param args The task argument
 * @param stage The task stage
 * @return The stage result
 */
s32 BtlPsy_LineThunder_S_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

/**
 * @brief Spawns one of the street live speakers
 *
 * @param effect The psych the task belongs to
 * @param x World x, 0x1000 = 1 pixel
 * @param y World y, 0x1000 = 1 pixel
 * @param kind Speaker look, 0..1
 * @param phase The parent's phase; the speaker closes when it reaches 2
 * @return The task id, -1 if it could not be created
 */
s32 SubTsk_BtlPsy_Speaker_CreateTask(BattlePsych* effect, s32 x, s32 y, s32 kind, const s32* phase);

/**
 * @brief Spawns the street live voice shock
 *
 * @param effect The psych the task belongs to
 * @param x World x, 0x1000 = 1 pixel
 * @param y World y, 0x1000 = 1 pixel
 * @return The task id, -1 if it could not be created
 */
s32 SubTsk_BtlPsy_VoiceShock_CreateTask(BattlePsych* effect, s32 x, s32 y);

/**
 * @brief Spawns the psycho territory field
 *
 * @param effect The psych the task belongs to
 * @param x Screen x, in pixels
 * @param y Screen y, in pixels
 * @param angle Angle, 0x10000 = full turn
 * @return The task id, -1 if it could not be created
 */
s32 SubTsk_BtlPsy_PsychoTerritory_S_CreateTask(BattlePsych* effect, s32 x, s32 y, s32 angle);

/// MARK: Common psych animation

/// What a `BattlePsychAnimArgs` sets up, in `flags`.
typedef enum BattlePsychAnimFlags {
    BTL_PSY_ANIM_TRANSLUCENT  = (1 << 0),  // drawn translucent at `opacity`
    BTL_PSY_ANIM_AFFINE       = (1 << 1),  // drawn rotated and scaled by `angle`, `scaleX`, `scaleY`
    BTL_PSY_ANIM_FLIP         = (1 << 2),  // drawn mirrored
    BTL_PSY_ANIM_SORT_KEY     = (1 << 3),  // drawn at `sortKey` instead of by depth
    BTL_PSY_ANIM_ON_ACTOR     = (1 << 4),  // follows `actor` until it is defeated
    BTL_PSY_ANIM_FADE         = (1 << 5),  // `opacity` changes by `opacityStep` every frame
    BTL_PSY_ANIM_MOTION       = (1 << 6),  // moves by `velocity`, which changes by `acceleration`
    BTL_PSY_ANIM_STARTED      = (1 << 7),  // set by the task after its first update
    BTL_PSY_ANIM_TIMED        = (1 << 8),  // ends after `lifetime` frames instead of with the animation
    BTL_PSY_ANIM_SCREEN_POS   = (1 << 10), // `position` is given in screen pixels
    BTL_PSY_ANIM_SCREEN_SPACE = (1 << 11), // with BTL_PSY_ANIM_SCREEN_POS: stays in screen pixels
} BattlePsychAnimFlags;

/// Parameters of the common psych animation task (CmnTsk_BtlPsy_Anm).
typedef struct BattlePsychAnimArgs {
    /* 0x00 */ u32          flags;    // BattlePsychAnimFlags
    /* 0x04 */ Vec          position; // world position (20.12), or screen pixels with BTL_PSY_ANIM_SCREEN_POS
    /* 0x10 */ BattleActor* actor;    // followed with BTL_PSY_ANIM_ON_ACTOR
    /* 0x14 */ s32          engine;
    /* 0x18 */ s32          direct;   // passed to BtlPsyAnim_Load
    /* 0x1C */ s32          kind;     // psych animation (BtlPsyAnim_Load index)
    /* 0x20 */ s32          sortKey;
    /* 0x24 */ s32          opacity;  // 20.12, 1..31
    /* 0x28 */ s32          opacityStep;
    /* 0x2C */ s32          angle;
    /* 0x30 */ s32          scaleX;
    /* 0x34 */ s32          scaleY;
    /* 0x38 */ Vec          velocity;
    /* 0x44 */ Vec          acceleration;
    /* 0x50 */ u16          lifetime; // frames, with BTL_PSY_ANIM_TIMED
    /* 0x52 */ u16          pad_52;
} BattlePsychAnimArgs;                // Size: 0x54

/**
 * @brief Spawns the sparks flying into the absorbing badges
 *
 * @param slots The absorbing badge slots
 * @param value How much was absorbed
 */
void BtlPsy_AbsorbEffect_CreateTask(BattlePsychAbsorber* slots, s32 value);

/// MARK: Psych sub-tasks

/// Argument of SubTsk_BtlPsy_Barrier.
typedef struct BattlePsychBarrierSpawn {
    /* 0x0 */ BattlePsych* effect;
    /* 0x4 */ s32          mode; // 0 = the player is casting while it is up, 1 = the player keeps acting
    /* 0x8 */ s32          kind; // 0 = shield, 1 = regenerating, 2 = absorbing
} BattlePsychBarrierSpawn;       // Size: 0xC

/**
 * @brief Spawns the barrier around the player
 *
 * @param effect The psych the task belongs to
 * @param mode 0 = the player is casting while it is up, 1 = the player keeps acting
 * @param kind 0 = shield, 1 = regenerating, 2 = absorbing
 */
void SubTsk_BtlPsy_Barrier_CreateTask(BattlePsych* effect, s32 mode, s32 kind);

/**
 * @brief Spawns a black hole that pulls in enemies
 *
 * @param effect The psych the task belongs to
 * @param screenX Screen x, in pixels
 * @param screenY Screen y, in pixels
 * @param mode 0 = tapped black hole, 1 = dragged black hole
 * @param radius Pull radius, in pixels
 * @param minSpeed Pull speed at the edge, 0x1000 = 1 pixel
 * @param maxSpeed Pull speed at the centre, 0x1000 = 1 pixel
 * @param lifetime Frames it lasts
 */
void SubTsk_BtlPsy_BlackHoll_CreateTask(BattlePsych* effect, s16 screenX, s16 screenY, s32 mode, s32 radius, s32 minSpeed,
                                        s32 maxSpeed, s32 lifetime);

/// Argument of the psych tasks spawned at a world position.
typedef struct BattlePsychPositionArgs {
    /* 0x00 */ BattlePsych* effect;
    /* 0x04 */ Vec          position;
} BattlePsychPositionArgs; // Size: 0x10

/**
 * @brief Spawns a firework bomb flying out from a point
 *
 * @param streak The attack streak the explosion hits with
 * @param kind Bomb kind, 0
 * @param x World x, 0x1000 = 1 pixel
 * @param y World y, 0x1000 = 1 pixel
 * @param z World z (height, negative is up), 0x1000 = 1 pixel
 * @param angle Angle, 0x10000 = full turn
 * @param speed Speed per frame, 0x1000 = 1 pixel
 */
void SubTsk_BtlPsy_Bomb_CreateTask(BattlePsychAttack* streak, s32 kind, s32 x, s32 y, s32 z, s32 angle, s32 speed);

/**
 * @brief Spawns a firework launcher
 *
 * @param effect The psych the task belongs to
 * @param x World x, 0x1000 = 1 pixel
 * @param y World y, 0x1000 = 1 pixel
 * @param z World z (height, negative is up), 0x1000 = 1 pixel
 */
void SubTsk_BtlPsy_FireWorks_CreateTask(BattlePsych* effect, s32 x, s32 y, s32 z);

/// The effect state plus the unit a unit-bound psych task acts on.
typedef struct BattlePsychUnitArgs {
    /* 0x0 */ BattlePsych*      effect;
    /* 0x4 */ BattleEnemyActor* unit;
} BattlePsychUnitArgs; // Size: 0x8

/**
 * @brief Makes an object explode
 *
 * @param effect The psych the task belongs to
 * @param unit The object
 */
void SubTsk_BtlPsy_ObsBomb_CreateTask(BattlePsych* effect, BattleEnemyActor* unit);

/**
 * @brief Spawns a psycho bomb
 *
 * @param effect The psych the task belongs to
 * @param x World x, 0x1000 = 1 pixel
 * @param y World y, 0x1000 = 1 pixel
 * @param z World z (height, negative is up), 0x1000 = 1 pixel
 */
void SubTsk_BtlPsy_PsychoBomb_CreateTask(BattlePsych* effect, s32 x, s32 y, s32 z);

/**
 * @brief Spawns an element orb
 *
 * @param effect The psych the task belongs to
 * @param mode Movement: 2 = homes on its target, 3 = turns at random, 4 = wanders, 5 = homes on the nearest enemy, others fly
 * straight
 * @param kind Element kind, 0..7
 * @param x World x, 0x1000 = 1 pixel
 * @param y World y, 0x1000 = 1 pixel
 * @param angle Angle, 0x10000 = full turn
 * @param speed Speed per frame, 0x1000 = 1 pixel
 * @param scale Scale, 0x1000 = 1.0
 * @param uses Hits and bounces it survives
 * @return The task id, -1 if it could not be created
 */
s32 SubTsk_BtlPsy_Element_CreateTask(BattlePsych* effect, s32 mode, s32 kind, s16 x, s16 y, s32 angle, s32 speed, s32 scale,
                                     s32 uses);

/// Work of the psych tasks that only count down.
typedef struct BattlePsychTimer {
    /* 0x0 */ BattlePsych* effect;
    /* 0x4 */ u8           timer;
    /* 0x5 */ u8           reserved[3];
} BattlePsychTimer; // Size: 0x8

/**
 * @brief Binds an enemy in ice or rock
 *
 * @param effect The psych the task belongs to
 * @param unit The enemy
 * @param kind 0 = rock, 1 = ice
 * @param attackId Attack the bind hits with
 * @return 1
 */
s32 BtlPsy_ElementBind_CreateTask(BattlePsych* effect, BattleEnemyActor* unit, s32 kind, s32 attackId);

/// Work of the unit-bound psych tasks that only count down.
typedef struct BattlePsychUnitTimer {
    /* 0x0 */ BattlePsychUnitArgs args;
    /* 0x8 */ u8                  timer;
    /* 0x9 */ u8                  reserved[3];
} BattlePsychUnitTimer; // Size: 0xC

/**
 * @brief Spawns an ice pillar
 *
 * @param effect The psych the task belongs to
 * @param x World x, 0x1000 = 1 pixel
 * @param y World y, 0x1000 = 1 pixel
 * @param attackId Attack the pillar hits with
 * @return The task id, -1 if it could not be created
 */
s32 SubTsk_BtlPsy_IcePillar_S_CreateTask(BattlePsych* effect, s32 x, s32 y, s32 attackId);

/**
 * @brief Spawns a falling psycho debris
 *
 * @param effect The psych the task belongs to
 * @param index Debris kind: 0 = tapped, 1 = dragged
 * @param x World x, 0x1000 = 1 pixel
 * @param y World y, 0x1000 = 1 pixel
 * @param z World z (height, negative is up), 0x1000 = 1 pixel, where it starts falling
 * @param zStep Fall speed per frame, 0x1000 = 1 pixel
 * @return The task id, -1 if it could not be created
 */
s32 SubTsk_BtlPsy_PsychoFall_T_CreateTask(BattlePsych* effect, s32 index, s32 x, s32 y, s32 z, s32 zStep);

/// Hit state a psychokinesis task shares with the sub-tasks it spawns on its target.
typedef struct BattlePsychoHit {
    /* 0x00 */ BattlePsych* effect;
    /* 0x04 */ s32          activated; // the parent landed its attack
    /* 0x08 */ s32          finished;  // the parent task has ended
    /* 0x0C */ BattleActor* target;
    /* 0x10 */ Vec          targetPosition;
    /* 0x1C */ u8           refCount;
} BattlePsychoHit; // Size: 0x20

/**
 * @brief Lifts an enemy into the psycho typhoon
 *
 * @param effect The psych the task belongs to
 * @param unit The enemy
 * @param releaseFlag Set when the typhoon lets go
 * @return The task id, 0 if the enemy cannot be held
 */
s32 SubTsk_BtlPsy_EnemyAirFlow_CreateTask(BattlePsych* effect, BattleEnemyActor* unit, s32* releaseFlag);

/**
 * @brief Spawns a snowflake
 *
 * @param kind Snowflake look, 0..2
 * @param x Screen x, in pixels
 * @param y Screen y, in pixels
 * @param angle Angle, 0x10000 = full turn
 * @param speed Speed per frame, 0x1000 = 1 pixel
 * @return The task id, -1 if it could not be created
 */
s32 SubTsk_BtlPsy_Snow_CreateTask(s32 kind, s32 x, s32 y, s32 angle, s32 speed);

/**
 * @brief Spawns the effect trailing the tackling player
 *
 * @param effect The psych the task belongs to
 * @return The task id, -1 if it could not be created
 */
s32 BtlPsy_DragAttack_Effect_CreateTask(BattlePsych* effect);

/**
 * @brief Lets the tackle effect fade out
 *
 * @param taskId The effect task
 */
void BtlPsy_DragAttack_Effect_Finish(s32 taskId);

/**
 * @brief Turns the tackle effect
 *
 * @param taskId The effect task
 * @param angle Angle, 0x10000 = full turn
 */
void BtlPsy_DragAttack_Effect_SetAngle(s32 taskId, u16 angle);

/**
 * @brief Spawns a spark flying out from a point
 *
 * @param streak The attack streak the spark hits with
 * @param x Screen x, in pixels
 * @param y Screen y, in pixels
 * @param angle Angle, 0x10000 = full turn
 * @param speed Speed per frame, 0x1000 = 1 pixel
 * @param scale Scale, 0x1000 = 1.0
 * @return The task id, -1 if it could not be created
 */
s32 SubTsk_BtlPsy_Spark_CreateTask(BattlePsychAttack* streak, s32 x, s32 y, s32 angle, s32 speed, s32 scale);

/**
 * @brief Spawns a fire ball
 *
 * @param effect The psych the task belongs to
 * @param x World x, 0x1000 = 1 pixel
 * @param y World y, 0x1000 = 1 pixel
 * @param kind Psych animation of the fire
 * @param attackId Attack the fire hits with
 * @param scale Scale, 0x1000 = 1.0
 * @param speed Speed per frame, 0x1000 = 1 pixel
 * @param angle Angle, 0x10000 = full turn
 * @param parentTaskId The task the fire ends with
 */
void SubTsk_BtlPsy_FireChild_CreateTask(BattlePsych* effect, s32 x, s32 y, s32 kind, s32 attackId, s32 scale, s32 speed,
                                        s32 angle, u32 parentTaskId);

/**
 * @brief Spawns a glitter effect around a point
 *
 * @param x Screen x, in pixels
 * @param y Screen y, in pixels
 * @param engine Display engine
 * @param kind Psych animation of a glitter
 * @param radius Spread radius, in pixels
 * @param fixedRadius Nonzero places every glitter at `radius`, 0 anywhere inside it
 * @param lifetime Frames it lasts
 * @return The task id, -1 if it could not be created
 */
s32 CmnTsk_BtlPsy_EffBrilliant_CreateTask(s32 x, s32 y, s32 engine, s32 kind, s32 radius, s32 fixedRadius, s32 lifetime);

/**
 * @brief Removes a glitter effect
 *
 * @param taskId The effect task
 */
void CmnTsk_BtlPsy_EffBrilliant_DeleteTask(u32 taskId);

/**
 * @brief Checks whether a glitter effect still exists
 *
 * @param taskId The effect task; set to -1 when it is gone
 * @return TRUE while it exists
 */
BOOL CmnTsk_BtlPsy_EffBrilliant_IsTaskValid(u32* taskId);

/**
 * @brief Moves a glitter effect
 *
 * @param taskId The effect task
 * @param x Screen x, in pixels
 * @param y Screen y, in pixels
 */
void CmnTsk_BtlPsy_EffBrilliant_SetPosition(u32 taskId, s32 x, s32 y);

/**
 * @brief Plays a psych animation set up with the CmnTsk_BtlPsy_Anm_* calls
 *
 * @param args The animation arguments
 * @return The task id, -1 if it could not be created
 */
s32 CmnTsk_BtlPsy_Anm_CreateTask(BattlePsychAnimArgs* args);

/**
 * @brief Sets up a psych animation at a world position
 *
 * @param args The animation arguments
 * @param x World x, 0x1000 = 1 pixel
 * @param y World y, 0x1000 = 1 pixel
 * @param z World z (height, negative is up), 0x1000 = 1 pixel
 * @param engine Display engine
 * @param kind Psych animation
 */
void CmnTsk_BtlPsy_Anm_Init(BattlePsychAnimArgs* args, s32 x, s32 y, s32 z, s32 engine, s32 kind);

/**
 * @brief Sets up a psych animation at a screen position
 *
 * @param args The animation arguments
 * @param x Screen x, in pixels
 * @param y Screen y, in pixels
 * @param engine Display engine
 * @param kind Psych animation
 */
void CmnTsk_BtlPsy_Anm_InitScreen(BattlePsychAnimArgs* args, s32 x, s32 y, s32 engine, s32 kind);

/**
 * @brief Sets up a psych animation that follows an actor
 *
 * @param args The animation arguments
 * @param actor The actor to follow
 * @param engine Display engine
 * @param kind Psych animation
 */
void CmnTsk_BtlPsy_Anm_InitOnActor(BattlePsychAnimArgs* args, BattleActor* actor, s32 engine, s32 kind);

/**
 * @brief Draws the animation at a fixed depth
 *
 * @param args The animation arguments
 * @param sortKey Depth; lower draws in front
 */
void CmnTsk_BtlPsy_Anm_SetSortKey(BattlePsychAnimArgs* args, s32 sortKey);

/**
 * @brief Draws the animation translucent
 *
 * @param args The animation arguments
 * @param opacity Opacity, 1..31
 */
void CmnTsk_BtlPsy_Anm_SetOpacity(BattlePsychAnimArgs* args, s32 opacity);

/**
 * @brief Draws the animation rotated and scaled
 *
 * @param args The animation arguments
 * @param angle Angle, 0x10000 = full turn
 * @param scaleX X scale, 0x1000 = 1.0
 * @param scaleY Y scale, 0x1000 = 1.0
 */
void CmnTsk_BtlPsy_Anm_SetAffine(BattlePsychAnimArgs* args, s32 angle, s32 scaleX, s32 scaleY);

/**
 * @brief Draws the animation mirrored
 *
 * @param args The animation arguments
 */
void CmnTsk_BtlPsy_Anm_SetFlip(BattlePsychAnimArgs* args);

/**
 * @brief Fades the animation in or out
 *
 * @param args The animation arguments
 * @param opacity Starting opacity, 0x1000 = 1, up to 31
 * @param step Opacity change per frame, 0x1000 = 1
 */
void CmnTsk_BtlPsy_Anm_SetFade(BattlePsychAnimArgs* args, s32 opacity, s32 step);

/**
 * @brief Moves the animation every frame
 *
 * @param args The animation arguments
 * @param x X speed per frame, 0x1000 = 1 pixel
 * @param y Y speed per frame, 0x1000 = 1 pixel
 * @param z Z speed per frame, 0x1000 = 1 pixel
 */
void CmnTsk_BtlPsy_Anm_SetMotion(BattlePsychAnimArgs* args, s32 x, s32 y, s32 z);

/**
 * @brief Ends the animation after a number of frames instead of with its last frame
 *
 * @param args The animation arguments
 * @param lifetime Frames it lasts
 */
void CmnTsk_BtlPsy_Anm_SetLifetime(BattlePsychAnimArgs* args, u16 lifetime);

/// MARK: Psych start functions (BtlPsyMgr_Defs)

/// MARK: BtlPsy_Tackle
/**
 * @brief Starts the tackle psych when the player is dragged for a long time
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_Tackle_Start(BattlePsychStart* context, BattlePsych* effect);

/**
 * @brief Starts the second tackle psych kind when the player is dragged for a long time
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_Tackle_StartAlt(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_Invisble_D
/**
 * @brief Starts the invisibility psych when the player is dragged for a long time at full move speed or more
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_Invisble_D_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_Sword_Slash_S
/**
 * @brief Starts the sword slash psych on a slashed enemy
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_Sword_Slash_S_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_Sword_Smash_D
/**
 * @brief Starts the charged sword smash when the player is held still
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_Sword_Smash_D_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_Sword_Pierce_S
/**
 * @brief Starts the sword pierce psych when a mostly horizontal slash crosses the player
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_Sword_Pierce_S_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_Sword_Rush_R
/**
 * @brief Starts the sword rush psych on a rapidly tapped enemy
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_Sword_Rush_R_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_Sword_Spin_Z
/**
 * @brief Starts the zigzag sword spin when the stylus drags away from the player
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_Sword_Spin_Z_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_Sword_Spin_M
/**
 * @brief Starts the microphone sword spin when the microphone picks up sound
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_Sword_Spin_M_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_AbsorbEffect
/**
 * @brief Task function of Tsk_BtlPsy_AbsorbEffect
 *
 * @param pool The psych task pool
 * @param task The task
 * @param args The task argument
 * @param stage The task stage
 * @return The stage result
 */
s32 BtlPsy_AbsorbEffect_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

/// MARK: SubTsk_BtlPsy_FireStorm_P
/**
 * @brief Starts the fire storm psych when the stylus is held still
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 SubTsk_BtlPsy_FireStorm_P_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_FireWave_D
/**
 * @brief Starts the fire wave psych when the stylus drags away from the player
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_FireWave_D_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_BadgeFormation_A
/**
 * @brief Starts the badge formation psych when its badge is released and all four badges of the set are ready
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_BadgeFormation_A_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_Barrier
/**
 * @brief Starts the shield barrier while the player is dragged
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_Barrier_StartShield(BattlePsychStart* context, BattlePsych* effect);

/**
 * @brief Starts the regenerating barrier while the player is dragged
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_Barrier_StartRegen(BattlePsychStart* context, BattlePsych* effect);

/**
 * @brief Starts the absorbing barrier, which heals on every blocked hit, while the player is dragged
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_Barrier_StartAbsorb(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_BlackHoll
/**
 * @brief Starts the black hole psych when the stylus is held still and no black hole is out
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_BlackHoll_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_BlackHoll_Z
/**
 * @brief Starts the dragged black hole when the stylus drags away from the player and no black hole is out
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_BlackHoll_Z_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_FireWorks_P
/**
 * @brief Starts the fireworks psych when the stylus is held still
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_FireWorks_P_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_ObjectBomb_S
/**
 * @brief Starts the object bomb psych when the stylus holds still on a dragged object
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_ObjectBomb_S_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_PsychoBomb_T
/**
 * @brief Starts the psycho bomb psych on a tap
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_PsychoBomb_T_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_ChargeLaser_P
/**
 * @brief Starts the charge laser when the stylus is held still and no laser of this kind is out
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_ChargeLaser_P_Start(BattlePsychStart* context, BattlePsych* effect);

/**
 * @brief Starts the paired charge laser when the stylus is held still and both badges of the pair are ready
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_ChargeLaser_P_StartPair(BattlePsychStart* context, BattlePsych* effect);

/// MARK: SubTsk_BtlPsy_ElementK
/**
 * @brief Starts the scribbled element burst on a scribble
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 SubTsk_BtlPsy_ElementK_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: SubTsk_BtlPsy_ElementR
/**
 * @brief Starts the spark element on a rapid tap
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 SubTsk_BtlPsy_ElementR_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_Element_S
/**
 * @brief Starts the slashed element shot when a slash starts on the player
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_Element_S_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_Element_T
/**
 * @brief Starts the tapped element shot on a tap
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_Element_T_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_Element_Z
/**
 * @brief Starts the dragged element shot when the stylus drags away from the player
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_Element_Z_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_IceBind
/**
 * @brief Starts the ice bind on an enemy dragged by the stylus
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_IceBind_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_RockBind
/**
 * @brief Starts the rock bind on a tapped enemy
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_RockBind_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_PsychoQuake_K
/**
 * @brief Starts the psycho quake on a scribble
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_PsychoQuake_K_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_PsychoTyphoon_M
/**
 * @brief Starts the psycho typhoon when the microphone picks up sound
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_PsychoTyphoon_M_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_FireHold
/**
 * @brief Starts the fire hold on a scribbled enemy
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_FireHold_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_IceHold
/**
 * @brief Starts the ice hold on a rapidly tapped enemy
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_IceHold_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_OpticalHold
/**
 * @brief Starts the optical hold on an enemy dragged by the stylus
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_OpticalHold_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_IcePillar_R
/**
 * @brief Starts the rapid ice pillars on a rapid tap
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_IcePillar_R_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_IcePillar_S
/**
 * @brief Starts the slashed ice pillars on an upward slash
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_IcePillar_S_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: SubTsk_BtlPsy_Lime_T
/**
 * @brief Starts the lime psych on a tap, unless one is already out
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 SubTsk_BtlPsy_Lime_T_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_LockOnThunder_D
/**
 * @brief Starts the dragged lock-on thunder when the stylus drags away from the player
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_LockOnThunder_D_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_LockOnThunder_P
/**
 * @brief Starts the held lock-on thunder when the stylus is held still
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_LockOnThunder_P_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_LockOnThunder_T
/**
 * @brief Starts the tapped lock-on thunder on a tapped enemy
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_LockOnThunder_T_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_PsychoFall_T
/**
 * @brief Starts the falling debris psych on a tap
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_PsychoFall_T_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_PsychoFall_Z
/**
 * @brief Starts the dragged falling debris psych when the stylus drags away from the player
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_PsychoFall_Z_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_Psycho_D
/**
 * @brief Starts dragging an object or enemy with psychokinesis
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_Psycho_D_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_Psycho_S
/**
 * @brief Starts throwing a slashed object or enemy with psychokinesis
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_Psycho_S_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_Psycho_T
/**
 * @brief Starts lifting a tapped object or enemy with psychokinesis
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_Psycho_T_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_Blur_
/**
 * @brief Spawns an afterimage of a spinning shock wave
 *
 * @param animation Psych animation
 * @param x World x, 0x1000 = 1 pixel
 * @param y World y, 0x1000 = 1 pixel
 * @param z World z (height, negative is up), 0x1000 = 1 pixel
 * @param angle Angle, 0x10000 = full turn
 */
void BtlPsy_ShockWaveBlur_CreateTask(s32 animation, s32 x, s32 y, s32 z, s32 angle);

/// MARK: BtlPsy_BoomerangShot_S
/**
 * @brief Starts the slashed boomerang shot when a slash starts on the player
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_BoomerangShot_S_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_BoomerangShot_T
/**
 * @brief Starts the tapped boomerang shot on a tap
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_BoomerangShot_T_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_BurstShot_T
/**
 * @brief Starts the burst shot when the stylus is held still
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_BurstShot_T_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_StraightShot_S
/**
 * @brief Starts the slashed straight shot when a slash starts on the player
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_StraightShot_S_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_StraightShot_T
/**
 * @brief Starts the tapped straight shot on a tap
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_StraightShot_T_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: SubTsk_BtlPsy_SlashThunder
/**
 * @brief Task function of SubTsk_BtlPsy_SlashThunder
 *
 * @param pool The psych task pool
 * @param task The task
 * @param args The task argument
 * @param stage The task stage
 * @return The stage result
 */
s32 SubTsk_BtlPsy_SlashThunder_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

/// MARK: BtlPsy_LineThunder_S
/**
 * @brief Starts the line thunder on a slash
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_LineThunder_S_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_Psychithunder_T
/**
 * @brief Starts the tapped thunder on a tap
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_Psychithunder_T_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: SubTsk_BtlPsy_Speaker
/**
 * @brief Task function of SubTsk_BtlPsy_Speaker
 *
 * @param pool The psych task pool
 * @param task The task
 * @param args The task argument
 * @param stage The task stage
 * @return The stage result
 */
s32 SubTsk_BtlPsy_Speaker_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

/// MARK: BtlPsy_StreetLive
/**
 * @brief Starts the street live psych when the microphone picks up sound and no street live is running
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_StreetLive_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: SubTsk_BtlPsy_PsychoTerritory_S
/**
 * @brief Attacks a tapped enemy with the psycho territory
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 SubTsk_BtlPsy_PsychoTerritory_S_StartTapAttack(BattlePsychStart* context, BattlePsych* effect);

/**
 * @brief Psycho territory kind that never starts by itself
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 SubTsk_BtlPsy_PsychoTerritory_S_StartPassive(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_PsychoTerritory_S
/**
 * @brief Starts the psycho territory on a slash
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_PsychoTerritory_S_Start(BattlePsychStart* context, BattlePsych* effect);

/// MARK: BtlPsy_FldShake
/**
 * @brief Shakes the battle field
 */
void BtlPsy_FldShake_CreateTask(void);

/// MARK: BtlPsy_Blur
/**
 * @brief Spawns the motion blur behind the tackling player
 */
void BtlPsy_Blur_CreateTask(void);

/// MARK: SubTsk_BtlPsy_Psycho_T
/**
 * @brief Lifts a tapped object or enemy with psychokinesis, if it can be held
 *
 * @param unit The object or enemy
 * @param context The hit state shared with the parent psych
 */
void SubTsk_BtlPsy_Psycho_T_CreateTask(BattleEnemyActor* unit, BattlePsychoHit* context);

/// MARK: BtlPsy_Heal
/**
 * @brief Auto-heal threshold kind: never starts by itself; BtlPsy_Heal_StartHeal reads it
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_Heal_StartPassive(BattlePsychStart* context, BattlePsych* effect);

/**
 * @brief Heals the team as soon as its HP drops below the threshold
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_Heal_StartAutoHeal(BattlePsychStart* context, BattlePsych* effect);

/**
 * @brief Heals the team as soon as the player has a status effect or the HP drops below the threshold
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_Heal_StartAutoCure(BattlePsychStart* context, BattlePsych* effect);

/**
 * @brief Heals the team when the badge is touched, or when an auto-heal badge finds the HP below its threshold
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_Heal_StartHeal(BattlePsychStart* context, BattlePsych* effect);

/**
 * @brief Heals and cures the team when the badge is touched, or when an auto-heal badge finds the HP below its threshold
 *
 * @param context Receives the task to run, its argument and its follow-up check
 * @param effect The psych being used
 * @return 1 when the psych starts, 0 when its trigger is not met
 */
s32 BtlPsy_Heal_StartCure(BattlePsychStart* context, BattlePsych* effect);

/**
 * @brief Plays the healing animation of a psych on an actor
 *
 * @param effect The healing psych
 * @param actor The healed actor
 */
void BtlPsy_Heal_PlayEffect(BattlePsych* effect, BattleActor* actor);

/**
 * @brief Checks whether a curing psych removes the status effect an actor has
 *
 * @param effect The psych
 * @param actor The actor
 * @return TRUE when the psych cures the actor
 */
s32 BtlPsy_Heal_CanCure(BattlePsych* effect, BattleActor* actor);

/// MARK: BtlPsy_ShockWave_Body
/**
 * @brief Spawns a shock wave
 *
 * @param args The shock wave to spawn
 * @return The task id, -1 if it could not be created
 */
s32 BtlPsy_ShockWave_Body_CreateTask(BattlePsychShockWaveArgs* args);

/**
 * @brief Limits an angle to a cone around the horizontal, on either side
 *
 * @param angle Angle, 0x10000 = full turn
 * @param limit Largest angle from the horizontal, 0x10000 = full turn
 * @return The limited angle
 */
u32 BtlPsy_ShockWave_Body_ClampAngle(u32 angle, u32 limit);

/**
 * @brief Task function of Tsk_BtlPsy_ShockWave_Body
 *
 * @param pool The psych task pool
 * @param task The task
 * @param args The task argument
 * @param stage The task stage
 * @return The stage result
 */
s32 BtlPsy_ShockWave_Body_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

/**
 * @brief Plays the launch flash of a shock wave
 *
 * @param x World x, 0x1000 = 1 pixel
 * @param y World y, 0x1000 = 1 pixel
 * @param z World z (height, negative is up), 0x1000 = 1 pixel
 * @param kind Shock wave kind
 * @param flip Nonzero mirrors the flash
 * @param out If not NULL: the flash task id, replacing the previous flash it names
 */
void BtlPsy_ShockWave_Body_PlayEffect(s32 x, s32 y, s32 z, s32 kind, s32 flip, u32* out);

#endif // TWEWY_BATTLE_PSYCH_TASKS_BTLPSY_H
