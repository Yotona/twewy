#ifndef TWEWY_BATTLE_PSYCH_BTLPSYUTIL_H
#define TWEWY_BATTLE_PSYCH_BTLPSYUTIL_H

#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Engine/EasyTask.h"

/// MARK: Sprite rings

/**
 * @brief Advances a ring of psych sprites that drift out from a centre and fade
 *
 * A slot without a loaded animation loads `BtlPsyUtil_SpriteAnims[animSet]`; a slot whose radius has shrunk to zero
 * restarts with a new random angle.
 *
 * @param sprites The sprite slots
 * @param count How many slots `sprites` holds
 * @param animSet The animation set: 0 or 1
 * @param radius The radius a slot restarts at, 0x1000 = 1 pixel
 * @param shrink How much the radius shrinks per frame at the start, 0x1000 = 1 pixel
 * @param shrinkStep How much `shrink` grows per frame, 0x1000 = 1 pixel
 */
void BtlPsyUtil_UpdateSprites(BattlePsychSprite* sprites, s32 count, s32 animSet, s32 radius, s32 shrink, s32 shrinkStep);

/**
 * @brief Draws the live slots of a sprite ring around a screen position
 *
 * @param sprites The sprite slots
 * @param count How many slots `sprites` holds
 * @param x Screen x of the centre, in pixels
 * @param y Screen y of the centre, in pixels
 */
void BtlPsyUtil_RenderSprites(BattlePsychSprite* sprites, s32 count, s32 x, s32 y);

/**
 * @brief Releases the live slots of a sprite ring
 *
 * @param sprites The sprite slots
 * @param count How many slots `sprites` holds
 */
void BtlPsyUtil_ReleaseSprites(BattlePsychSprite* sprites, s32 count);

/// MARK: Psych task pool

/**
 * @brief Creates a task in the psych task pool
 *
 * @param handle The task to create
 * @param arg The argument handed to the task's init stage
 * @return The task id, -1 if it could not be created
 */
s32 BtlPsyUtil_CreateTask(const TaskHandle* handle, void* arg);

/**
 * @brief Checks whether a psych task still exists
 *
 * @param id The task id; set to -1 when the task is gone
 * @return TRUE while the task exists
 */
BOOL BtlPsyUtil_IsTaskValid(u32* id);

/**
 * @brief Deletes a psych task
 *
 * @param id The task id
 */
void BtlPsyUtil_DeleteTask(u32 id);

/**
 * @brief Gets the work data of a psych task
 *
 * @param id The task id
 * @return The task's data
 */
void* BtlPsyUtil_GetTaskData(u32 id);

/// MARK: Holding noise

/**
 * @brief Checks whether a psych may let go of a noise it holds
 *
 * @param unit The noise
 * @param holderId The id the psych grabbed it with
 * @return 1 if the noise is held by `holderId` and can still act, 0 otherwise
 */
s32 BtlPsyUtil_CanRelease(BattleEnemyActor* unit, s32 holderId);

/**
 * @brief Checks whether a psych may grab a noise
 *
 * A noise held by a lower holder id can be taken over.
 *
 * @param unit The noise
 * @param holderId The id the psych grabs with
 * @return 1 if the noise can be grabbed, 0 otherwise
 */
s32 BtlPsyUtil_CanHold(BattleEnemyActor* unit, s32 holderId);

/**
 * @brief Grabs a noise
 *
 * @param unit The noise
 * @param holderId The id the psych grabs with
 * @return 1 if the noise was grabbed, 0 if it could not be
 */
s32 BtlPsyUtil_Hold(BattleEnemyActor* unit, u16 holderId);

/**
 * @brief Lets go of a held noise and lets it fall
 *
 * @param unit The noise
 * @param holderId The id the psych grabbed it with
 */
void BtlPsyUtil_Release(BattleEnemyActor* unit, s32 holderId);

/**
 * @brief Lets go of a noise and throws it as an attack
 *
 * @param unit The noise
 * @param holderId The id the psych grabbed it with
 * @param attackId The attack info record the throw hits with
 * @param args The power of the attack
 * @param angle The direction, 0x10000 = full turn
 * @param speed The ground speed, 0x1000 = 1 pixel per frame
 * @param zVelocity The upward speed, 0x1000 = 1 pixel per frame
 */
void BtlPsyUtil_Throw(BattleEnemyActor* unit, u16 holderId, s32 attackId, BattleAttackArgs* args, s32 angle, s32 speed,
                      s32 zVelocity);

/// MARK: Geometry

/**
 * @brief Gets the battle's touch state
 *
 * @return The touch state
 */
BattleTouch* BtlPsyUtil_GetTouch(void);

/**
 * @brief Gets the direction from one fixed-point position to another
 *
 * @param x1 Start x, 0x1000 = 1 pixel
 * @param y1 Start y, 0x1000 = 1 pixel
 * @param x2 End x, 0x1000 = 1 pixel
 * @param y2 End y, 0x1000 = 1 pixel
 * @return The angle, 0x10000 = full turn
 */
s32 BtlPsyUtil_GetAngle(s32 x1, s32 y1, s32 x2, s32 y2);

/**
 * @brief Gets the direction from one pixel position to another
 *
 * @param x1 Start x, in pixels
 * @param y1 Start y, in pixels
 * @param x2 End x, in pixels
 * @param y2 End y, in pixels
 * @return The angle, 0x10000 = full turn
 */
s32 BtlPsyUtil_GetAnglePx(s32 x1, s32 y1, s32 x2, s32 y2);

/**
 * @brief Gets the distance between two fixed-point positions
 *
 * @param x1 First x, 0x1000 = 1 pixel
 * @param y1 First y, 0x1000 = 1 pixel
 * @param x2 Second x, 0x1000 = 1 pixel
 * @param y2 Second y, 0x1000 = 1 pixel
 * @return The distance, 0x1000 = 1 pixel
 */
s32 BtlPsyUtil_GetDistance(s32 x1, s32 y1, s32 x2, s32 y2);

/**
 * @brief Gets the distance between two pixel positions
 *
 * @param x1 First x, in pixels
 * @param y1 First y, in pixels
 * @param x2 Second x, in pixels
 * @param y2 Second y, in pixels
 * @return The distance, 0x1000 = 1 pixel
 */
s32 BtlPsyUtil_GetDistancePx(s32 x1, s32 y1, s32 x2, s32 y2);

/**
 * @brief Checks whether a screen position lies on the 256x192 screen, widened by a margin
 *
 * @param x Screen x, in pixels
 * @param y Screen y, in pixels
 * @param margin How far outside the screen still counts, in pixels
 * @return 1 if the position is inside, 0 otherwise
 */
s32 BtlPsyUtil_IsOnScreen(s32 x, s32 y, s32 margin);

/// MARK: Player state

/**
 * @brief Checks whether a running psych has to stop
 *
 * @param psych The psych
 * @return 1 if its badge can no longer be used (L/R mode) or the player is down, 0 otherwise
 */
s32 BtlPsyUtil_ShouldStop(BattlePsych* psych);

/**
 * @brief Checks whether the stylus is held still on empty ground
 *
 * @return 1 while a drag that does not start on the player has not moved for 12 frames or more, 0 otherwise
 */
s32 BtlPsyUtil_IsDragHeldStill(void);

/**
 * @brief Gets the player's battle actor
 *
 * @return The player
 */
BattleActor* BtlPsyUtil_GetPlayer(void);

/// @brief Makes the player invincible for 10 frames.
void BtlPsyUtil_ShieldPlayer(void);

/**
 * @brief Sets whether the player holds the casting pose of a psych
 *
 * @param casting TRUE while a psych is being cast
 */
void BtlPsyUtil_SetCasting(s32 casting);

/**
 * @brief Turns the casting player towards a world position
 *
 * @param x World x to face, 0x1000 = 1 pixel
 */
void BtlPsyUtil_FaceX(s32 x);

/**
 * @brief Turns the casting player towards a position on the main screen
 *
 * @param x Screen x to face, in pixels
 */
void BtlPsyUtil_FaceScreenX(s16 x);

/// @brief Keeps the casting player facing the way it already faces.
void BtlPsyUtil_KeepFacing(void);

/// MARK: Attacks

/**
 * @brief Fills a psych's attack power from the player and its badge
 *
 * @param psych The psych
 * @param powerPercent The percentage of the power the attack deals
 */
void BtlPsyUtil_InitPower(BattlePsych* psych, s16 powerPercent);

/**
 * @brief Attacks a noise with a psych
 *
 * Every hit counts towards the psych's hit streak; once the streak reaches its limit the hit becomes a finisher, which
 * resets the streak and splashes.
 *
 * @param streak The psych's attack
 * @param attackId The attack info record
 * @param unit The noise to hit
 * @param x The world x the hit comes from, 0x1000 = 1 pixel
 * @param finisher Nonzero to force a finisher
 * @param statusEffect The status effect to inflict, 0 to keep the record's
 * @return 1 if the attack hit
 */
s32 BtlPsyUtil_AttackUnit(BattlePsychAttack* streak, u16 attackId, BattleEnemyActor* unit, s32 x, s32 finisher,
                          u16 statusEffect);

/**
 * @brief Attacks every noise at a world position with a psych
 *
 * @param streak The psych's attack
 * @param attackId The attack info record
 * @param x World x, 0x1000 = 1 pixel
 * @param y World y, 0x1000 = 1 pixel
 * @param z World z, 0x1000 = 1 pixel
 * @param finisher Nonzero to force a finisher
 * @param statusEffect The status effect to inflict, 0 to keep the record's
 * @return 1 if the attack hit
 */
s32 BtlPsyUtil_AttackAt(BattlePsychAttack* streak, u16 attackId, s32 x, s32 y, s32 z, s32 finisher, u16 statusEffect);

/**
 * @brief Attacks every noise at a position on the main screen with a psych
 *
 * @param streak The psych's attack
 * @param attackId The attack info record
 * @param x Screen x, in pixels
 * @param y Screen y, in pixels
 * @param finisher Nonzero to force a finisher
 * @param statusEffect The status effect to inflict, 0 to keep the record's
 * @return 1 if the attack hit
 */
s32 BtlPsyUtil_AttackAtScreen(BattlePsychAttack* streak, u16 attackId, s32 x, s32 y, s32 finisher, u16 statusEffect);

/**
 * @brief Attacks every main-screen noise a screen segment crosses
 *
 * @param streak The psych's attack
 * @param attackId The attack info record
 * @param x1 Segment start x, in pixels
 * @param y1 Segment start y, in pixels
 * @param x2 Segment end x, in pixels
 * @param y2 Segment end y, in pixels
 * @param x The world x the hits come from, 0x1000 = 1 pixel
 * @return 1 if any noise was hit
 */
s32 BtlPsyUtil_AttackAlongSegment(BattlePsychAttack* streak, u16 attackId, s32 x1, s32 y1, s32 x2, s32 y2, s32 x);

/**
 * @brief Hits a noise with the psych's attack directly, as an impact
 *
 * @param streak The psych's attack
 * @param attackId The attack info record
 * @param unit The noise
 * @return The impact result
 */
s32 BtlPsyUtil_ImpactUnit(BattlePsychAttack* streak, u16 attackId, BattleEnemyActor* unit);

/// MARK: Brand trends

/**
 * @brief Gets how brand trends affect pins right now
 *
 * Needs the Brand Awareness sticker.
 *
 * @return 0 = no effect, 1 = areas below 21, 2 = areas 22 to 34, where only the area's featured brand keeps its
 * abilities
 */
s32 BtlPsyUtil_GetBrandMode(void);

/**
 * @brief Gets a brand's ranking in the current area
 *
 * @param brand The brand
 * @return The rank, 0 = top, 12 if it is not ranked
 */
s32 BtlPsyUtil_GetBrandRank(s32 brand);

/**
 * @brief Checks whether a brand's pins lose their abilities in the current area
 *
 * @param brand The brand
 * @return TRUE if the brand is suppressed: in brand mode 2, every brand but the area's featured one
 */
BOOL BtlPsyUtil_IsBrandSuppressed(s32 brand);

#endif // TWEWY_BATTLE_PSYCH_BTLPSYUTIL_H
