#ifndef TWEWY_BATTLE_ENEMY_BTLENMAI_H
#define TWEWY_BATTLE_ENEMY_BTLENMAI_H

#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Enemy/BtlEnmMgr.h"

/// Noise currently attacking on each screen; `gBattleEnemyMgr->max*Attackers` slots are in use.
extern s32 BtlEnmAi_MainAttackers[10];
extern s32 BtlEnmAi_SubAttackers[10];

/// MARK: Lifecycle
/**
 * @brief Initialises an empty noise slot: no group, 1 HP and no hit effects
 *
 * @param actor The noise
 */
void BtlEnmAi_InitEmpty(BattleNoiseActor* actor);

/**
 * @brief Restores the noise sprite's own palette
 *
 * @param actor The noise
 */
void BtlEnmAi_ResetPalette(BattleNoiseActor* actor);

/**
 * @brief Resets the reaction sequence and the stagger, launch, hold, throw and guard flags
 *
 * @param actor The enemy actor
 */
void BtlEnmAi_ResetState(BattleEnemyActor* actor);

/**
 * @brief Forgets where the last hit came from
 *
 * @param actor The noise
 */
void BtlEnmAi_ClearHitSource(BattleNoiseActor* actor);

/**
 * @brief Rolls how long the actor waits before acting, from its per-screen base and random range
 *
 * @param actor The enemy actor
 * @return The wait, in frames
 */
s16 BtlEnmAi_RollIdleTime(BattleEnemyActor* actor);

/**
 * @brief Rolls the actor's per-screen attack chance
 *
 * @param actor The enemy actor
 * @return 1 if the actor attacks, 0 otherwise
 */
s32 BtlEnmAi_RollAttack(BattleEnemyActor* actor);

/**
 * @brief Fills a table-driven sprite load from the actor's sprite description
 *
 * @param actor The enemy actor
 * @param anim Receives the load parameters
 */
void BtlEnmAi_FillSpriteAnim(BattleEnemyActor* actor, BattleSpriteAnimation* anim);

/**
 * @brief Loads the actor's sprite and hit spark on the sub screen and adds it to the sub-screen list
 *
 * @param actor The enemy actor
 * @return The sprite load result, 0 on failure
 */
s32 BtlEnmAi_LoadSubSprite(BattleEnemyActor* actor);

/**
 * @brief Loads the actor's sprite and hit spark on the main screen, adds it to the main-screen list and gives it a collider
 *
 * @param actor The enemy actor
 * @return The sprite load result, 0 on failure
 */
s32 BtlEnmAi_LoadMainSprite(BattleEnemyActor* actor);

/**
 * @brief Same as BtlEnmAi_LoadMainSprite, loading the sprite directly instead of from its table
 *
 * @param actor The noise
 * @return The sprite load result, 0 on failure
 */
s32 BtlEnmAi_LoadMainSpriteDirect(BattleNoiseActor* actor);

/**
 * @brief Runs one frame of a sub-screen actor: effects, physics and sprites
 *
 * @param actor The enemy actor
 */
void BtlEnmAi_UpdateSub(BattleEnemyActor* actor);

/**
 * @brief Runs one frame of a main-screen actor: effects, physics, collider push, floor clamp and sprites
 *
 * @param actor The enemy actor
 */
void BtlEnmAi_UpdateMain(BattleEnemyActor* actor);

/**
 * @brief Applies the actor's x/y scale to its sprite through an affine group, or plain flipping at full scale
 *
 * @param actor The enemy actor
 */
void BtlEnmAi_UpdateAffine(BattleEnemyActor* actor);

/**
 * @brief Checks whether the actor is hidden or scaled down to nothing
 *
 * @param actor The enemy actor
 * @return 1 if nothing should be drawn
 */
s32 BtlEnmAi_IsInvisible(BattleEnemyActor* actor);

/**
 * @brief Render stage of a noise task: draws the sprite and hit spark
 *
 * @param arg The noise (BattleNoiseActor)
 */
void BtlEnmAi_RenderNoise(void* arg);

/**
 * @brief Draws the actor and its hit spark, clearing the touched flag first
 *
 * @param actor The enemy actor
 */
void BtlEnmAi_Render(BattleEnemyActor* actor);

/**
 * @brief Release stage of a sub-screen noise task: frees its attack slot, list entry and sprites
 *
 * @param arg The noise (BattleNoiseActor)
 */
void BtlEnmAi_ReleaseNoise(void* arg);

/**
 * @brief Frees a main-screen actor: attack slot, list entry, sprites and collider
 *
 * @param actor The enemy actor
 */
void BtlEnmAi_ReleaseMain(BattleEnemyActor* actor);

/// MARK: Screen lists
/**
 * @brief Adds the actor to its screen's enemy list
 *
 * @param actor The enemy actor
 */
void BtlEnmAi_AddToList(BattleEnemyActor* actor);

/**
 * @brief Adds the actor to the sub-screen enemy list, if not listed yet
 *
 * @param actor The enemy actor
 */
void BtlEnmAi_AddToSubList(BattleEnemyActor* actor);

/**
 * @brief Adds the actor to the main-screen enemy list, if not listed yet
 *
 * @param actor The enemy actor
 */
void BtlEnmAi_AddToMainList(BattleEnemyActor* actor);

/**
 * @brief Removes the actor from its screen's enemy list
 *
 * @param actor The noise
 */
void BtlEnmAi_RemoveFromList(BattleNoiseActor* actor);

/**
 * @brief Removes the actor from the sub-screen enemy list
 *
 * @param actor The enemy actor
 * @return The BtlList_Remove result, 0 if it was not listed
 */
s32 BtlEnmAi_RemoveFromSubList(BattleEnemyActor* actor);

/**
 * @brief Removes the actor from the main-screen enemy list
 *
 * @param actor The enemy actor
 * @return The BtlList_Remove result, 0 if it was not listed
 */
s32 BtlEnmAi_RemoveFromMainList(BattleEnemyActor* actor);

/**
 * @brief Looks for a noise of a group on the sub screen; the result is discarded
 *
 * @param group Noise group
 */
void BtlEnmAi_SubListHasGroup(s32 group);

/**
 * @brief Looks for a noise of a group on the main screen; the result is discarded
 *
 * @param group Noise group
 */
void BtlEnmAi_MainListHasGroup(s32 group);

/// MARK: Facing
/**
 * @brief Turns the actor
 *
 * @param actor The enemy actor
 * @param flip Nonzero faces right (flipped), 0 faces left
 */
void BtlEnmAi_SetFacing(BattleEnemyActor* actor, s32 flip);

/**
 * @brief Turns the actor towards its screen's character
 *
 * @param actor The enemy actor
 */
void BtlEnmAi_FaceTarget(BattleEnemyActor* actor);

/**
 * @brief Turns the actor towards the partner
 *
 * @param actor The enemy actor
 * @return Nothing meaningful
 */
s32 BtlEnmAi_FacePartner(BattleEnemyActor* actor);

/**
 * @brief Turns the actor towards the player
 *
 * @param actor The enemy actor
 */
void BtlEnmAi_FacePlayer(BattleEnemyActor* actor);

/**
 * @brief Turns the noise away from the partner
 *
 * @param actor The noise
 */
void BtlEnmAi_FaceAwayFromPartner(BattleNoiseActor* actor);

/**
 * @brief Turns the noise away from the player
 *
 * @param actor The noise
 */
void BtlEnmAi_FaceAwayFromPlayer(BattleNoiseActor* actor);

/**
 * @brief Turns the actor towards the centre of the sub stage
 *
 * @param actor The enemy actor
 */
void BtlEnmAi_FaceSubCentre(BattleEnemyActor* actor);

/**
 * @brief Turns the actor towards the centre of the main stage
 *
 * @param actor The enemy actor
 */
void BtlEnmAi_FaceMainCentre(BattleEnemyActor* actor);

/**
 * @brief Turns the actor the other way
 *
 * @param actor The enemy actor
 */
void BtlEnmAi_TurnAround(BattleEnemyActor* actor);

/**
 * @brief Plays a sound effect panned to the actor's position
 *
 * @param actor The enemy actor
 * @param seIdx Sound effect, 1388 plays nothing
 */
void BtlEnmAi_PlaySe(BattleEnemyActor* actor, s32 seIdx);

/// MARK: Attack slots
/**
 * @brief Looks for a free sub-screen attack slot; the result is discarded
 */
void BtlEnmAi_HasFreeSubAttackSlot(void);

/**
 * @brief Looks for a free main-screen attack slot; the result is discarded
 */
void BtlEnmAi_HasFreeMainAttackSlot(void);

/**
 * @brief Lets a noise attack on the sub screen if it holds a slot or one is free; only Shiki, Joshua and Beat can be attacked
 *
 * @param actor The noise, as an address
 * @return 1 if the noise may attack
 */
s32 BtlEnmAi_ClaimSubAttackSlot(s32 actor);

/**
 * @brief Lets a noise attack on the main screen if it holds a slot or one is free
 *
 * @param actor The noise, as an address
 * @return 1 if the noise may attack
 */
s32 BtlEnmAi_ClaimMainAttackSlot(s32 actor);

/**
 * @brief Gives up the noise's attack slot on its screen
 *
 * @param actor The noise
 */
void BtlEnmAi_ReleaseAttackSlot(BattleNoiseActor* actor);

/**
 * @brief Gives up the actor's sub-screen attack slot
 *
 * @param actor The enemy actor
 */
void BtlEnmAi_ReleaseSubAttackSlot(BattleEnemyActor* actor);

/**
 * @brief Gives up the actor's main-screen attack slot
 *
 * @param actor The enemy actor
 */
void BtlEnmAi_ReleaseMainAttackSlot(BattleEnemyActor* actor);

/// MARK: Defeat and rewards
/**
 * @brief Defeats the actor and its partner, on whichever screen it is
 *
 * @param actor The enemy actor
 */
void BtlEnmAi_Defeat(BattleEnemyActor* actor);

/**
 * @brief Defeats a sub-screen actor and its partner and starts the sub-screen hit stop
 *
 * @param actor The enemy actor
 * @return 1 if it was not defeated already
 */
s32 BtlEnmAi_DefeatSub(BattleEnemyActor* actor);

/**
 * @brief Defeats a main-screen actor and its partner and starts the main-screen hit stop
 *
 * @param actor The enemy actor
 * @return 1 if it was not defeated already
 */
s32 BtlEnmAi_DefeatMain(BattleEnemyActor* actor);

/**
 * @brief Defeats every noise on both screens
 */
void BtlEnmAi_DefeatAll(void);

/**
 * @brief Grants the experience and PP of a defeated noise and rolls its pin drop (ability 29 blocks the drop)
 *
 * @param actor The enemy actor
 */
void BtlEnmAi_GrantRewards(BattleEnemyActor* actor);

/// MARK: Movement
/**
 * @brief Moves the noise an eighth of the way to a point, at most 8 pixels per axis
 *
 * @param actor The noise
 * @param x Field x position, 20.12 fixed point
 * @param y Field y position, 20.12 fixed point
 */
void BtlEnmAi_EaseTowards(BattleNoiseActor* actor, s32 x, s32 y);

/**
 * @brief Checks whether the actor and its home position lie on opposite sides of the sub stage centre, 16 pixels apart
 *
 * @param actor The enemy actor
 * @return 1 if they do
 */
s32 BtlEnmAi_HasCrossedCentre(BattleEnemyActor* actor);

/**
 * @brief Picks a random free spot on the sub screen, on a random side
 *
 * @param actor The noise
 * @param outX Receives the x position, 20.12 fixed point
 * @param outY Receives the y position, 20.12 fixed point
 * @return 1 if a free spot was found within 100 tries
 */
s32 BtlEnmAi_FindSubSpot(BattleNoiseActor* actor, s32* outX, s32* outY);

/**
 * @brief Picks a random free spot on the sub screen, on a given side
 *
 * @param actor The noise
 * @param outX Receives the x position, 20.12 fixed point
 * @param outY Receives the y position, 20.12 fixed point
 * @param side Nonzero for the left quarter, 0 for the right
 * @return 1 if a free spot was found within 100 tries
 */
s32 BtlEnmAi_FindSubSpotOnSide(BattleNoiseActor* actor, s32* outX, s32* outY, u16 side);

/**
 * @brief Picks a random free spot on the sub screen, on the side opposite the actor's home position
 *
 * @param actor The enemy actor
 * @param out Receives the x and y position, 20.12 fixed point
 * @return 1 if a free spot was found within 100 tries
 */
s32 BtlEnmAi_FindSubSpotFromHome(BattleEnemyActor* actor, s32* out);

/// MARK: Grabbing and attacks
/**
 * @brief Checks whether the actor is staggered, defeated, launched or (on the main screen) held or thrown
 *
 * @param actor The enemy actor
 * @return The matching actor flags, 0 if none
 */
s32 BtlEnmAi_IsBusy(BattleEnemyActor* actor);

/**
 * @brief Checks whether the actor is held
 *
 * @param actor The enemy actor
 * @return The held flag
 */
s32 BtlEnmAi_IsHeld(BattleEnemyActor* actor);

/**
 * @brief Marks an actor as held
 *
 * @param target The actor
 * @return The new actor flags
 */
s32 BtlEnmAi_SetHeld(BattleActor* target);

/**
 * @brief Marks an actor as no longer held
 *
 * @param target The actor
 * @return The new actor flags
 */
s32 BtlEnmAi_ClearHeld(BattleActor* target);

/**
 * @brief Checks whether a target can be grabbed: not invincible, held, defeated or intangible
 *
 * @param self The grabbing enemy
 * @param target The actor to grab
 * @return 1 if it can be grabbed
 */
s32 func_ov003_020c5a28(BattleEnemyActor* self, BattleActor* target);

/**
 * @brief Same check as func_ov003_020c5a28
 *
 * @param self The grabbing enemy
 * @param target The actor to grab
 * @return 1 if it can be grabbed
 */
s32 func_ov003_020c5a60(BattleEnemyActor* self, BattleActor* target);

/**
 * @brief Lets go of a held actor
 *
 * @param self The holding enemy
 * @param target The held actor
 */
void BtlEnmAi_Drop(BattleEnemyActor* self, BattleActor* target);

/**
 * @brief Lets go of a held actor with a velocity and arms its impact attack
 *
 * @param self The holding enemy
 * @param attackId Attack dealt on impact
 * @param target The held actor
 * @param xVelocity X velocity, 20.12 fixed point
 * @param yVelocity Y velocity, 20.12 fixed point
 * @param zVelocity Z velocity, 20.12 fixed point
 */
void BtlEnmAi_Throw(BattleEnemyActor* self, u16 attackId, BattleActor* target, s32 xVelocity, s32 yVelocity, s32 zVelocity);

/**
 * @brief Attacks the player or the partner directly with the actor's damage arguments
 *
 * @param id Attack id
 * @param owner The attacking enemy
 * @param originX The attack's origin x, 20.12 fixed point
 * @return The BtlHit_AttackCharacter result
 */
s32 BtlEnmAi_AttackCharacter(u16 id, BattleEnemyActor* owner, s32 originX);

/**
 * @brief Attacks at a field position with the actor's damage arguments
 *
 * @param id Attack id
 * @param owner The attacking enemy
 * @param x Field x position, 20.12 fixed point
 * @param y Field y position, 20.12 fixed point
 * @param z Height, 20.12 fixed point
 * @return The BtlHit_AttackAt result
 */
s32 BtlEnmAi_AttackAt(u16 id, BattleEnemyActor* owner, s32 x, s32 y, s32 z);

/**
 * @brief Attacks at a screen position with the actor's damage arguments
 *
 * @param id Attack id
 * @param owner The attacking enemy
 * @param x Screen x position, pixels
 * @param y Screen y position, pixels
 * @return The BtlHit_AttackAtScreen result
 */
s32 BtlEnmAi_AttackAtScreen(u16 id, BattleEnemyActor* owner, s32 x, s32 y);

/**
 * @brief Attacks at a field position with an attack description and the actor's damage arguments
 *
 * @param info The attack
 * @param owner The attacking enemy
 * @param x Field x position, 20.12 fixed point
 * @param y Field y position, 20.12 fixed point
 * @param z Height, 20.12 fixed point
 * @return The BtlHit_AttackAt result
 */
s32 BtlEnmAi_AttackAtWithInfo(const BattleAttackInfo* info, BattleEnemyActor* owner, s32 x, s32 y, s32 z);

/**
 * @brief Attacks the player or the partner directly with given damage arguments
 *
 * @param id Attack id
 * @param args Damage arguments
 * @param originX The attack's origin x, 20.12 fixed point
 * @return The BtlHit_AttackCharacter result
 */
s32 BtlEnmAi_AttackCharacterWithArgs(u16 id, BattleAttackArgs* args, s32 originX);

/**
 * @brief Attacks at a field position with given damage arguments
 *
 * @param id Attack id
 * @param args Damage arguments
 * @param x Field x position, 20.12 fixed point
 * @param y Field y position, 20.12 fixed point
 * @param z Height, 20.12 fixed point
 * @return The BtlHit_AttackAt result
 */
s32 BtlEnmAi_AttackAtWithArgs(u16 id, BattleAttackArgs* args, s32 x, s32 y, s32 z);

/// MARK: Reaction sequences
/**
 * @brief Entrance sequence: hidden for a random time, grows in, blinks, then waits for the fight to start
 *
 * @param actor The enemy actor
 * @return 1 while the sequence runs, 0 once it has finished
 */
s32 BtlEnmAi_UpdateEntrance(BattleEnemyActor* actor);

/**
 * @brief Warp sequence on the sub screen: shrinks away, jumps to a free spot and grows back
 *
 * @param actor The enemy actor
 * @return 1 while the sequence runs, 0 once it has finished; 0 at once when the warp is not allowed
 */
s32 BtlEnmAi_UpdateWarp(BattleEnemyActor* actor);

/**
 * @brief Flashes the actor for 20 frames
 *
 * @param actor The enemy actor
 * @return 1 while the sequence runs, 0 once it has finished
 */
s32 BtlEnmAi_UpdateFlash(BattleEnemyActor* actor);

/**
 * @brief Stagger sequence of a sub-screen actor: recoil, slide back home and recover
 *
 * @param actor The enemy actor
 * @param anim First animation of the sequence; the next ones follow it
 * @return 1 while the sequence runs, 0 once it has finished
 */
s32 BtlEnmAi_UpdateSubStagger(BattleEnemyActor* actor, u16 anim);

/**
 * @brief Stagger sequence of a main-screen actor: recoil, knock back and recover
 *
 * @param actor The enemy actor
 * @param anim First animation of the sequence; the next ones follow it
 * @return 1 while the sequence runs, 0 once it has finished
 */
s32 BtlEnmAi_UpdateMainStagger(BattleEnemyActor* actor, u16 anim);

/**
 * @brief Launch sequence: knocked into the air, lands and gets up
 *
 * @param actor The enemy actor
 * @param anim First animation of the sequence; the next ones follow it
 * @param animCount Number of animations in the sequence (2 or 3)
 * @return 1 while the sequence runs, 0 once it has finished
 */
s32 BtlEnmAi_UpdateLaunchEx(BattleEnemyActor* actor, u16 anim, s32 animCount);

/**
 * @brief Two-animation launch sequence, see BtlEnmAi_UpdateLaunchEx
 *
 * @param actor The enemy actor
 * @param anim First animation of the sequence; the next ones follow it
 * @return 1 while the sequence runs, 0 once it has finished
 */
s32 BtlEnmAi_UpdateLaunch(BattleEnemyActor* actor, u16 anim);

/**
 * @brief Two-animation launch sequence of a noise, see BtlEnmAi_UpdateLaunchEx
 *
 * @param actor The noise
 * @param anim First animation of the sequence; the next ones follow it
 */
void BtlEnmAi_UpdateNoiseLaunch(BattleNoiseActor* actor, u16 anim);

/**
 * @brief Three-animation launch sequence, see BtlEnmAi_UpdateLaunchEx
 *
 * @param actor The enemy actor
 * @param anim First animation of the sequence; the next ones follow it
 * @return 1 while the sequence runs, 0 once it has finished
 */
s32 BtlEnmAi_UpdateLaunchLong(BattleEnemyActor* actor, u16 anim);

/**
 * @brief Main-screen stagger sequence of a noise, see BtlEnmAi_UpdateMainStagger
 *
 * @param actor The noise
 * @param anim First animation of the sequence; the next ones follow it
 */
void BtlEnmAi_UpdateNoiseMainStagger(BattleNoiseActor* actor, u16 anim);

/**
 * @brief Held sequence: plays the held animation once and stays held
 *
 * @param actor The enemy actor
 * @param anim Held animation
 * @return 1
 */
s32 BtlEnmAi_UpdateHeld(BattleEnemyActor* actor, u16 anim);

/**
 * @brief Thrown sequence: flies, lands, slides to a stop and recovers
 *
 * @param actor The enemy actor
 * @param anim First animation of the sequence; the next ones follow it
 * @return 1 while the sequence runs, 0 once it has finished
 */
s32 BtlEnmAi_UpdateThrown(BattleEnemyActor* actor, u16 anim);

/**
 * @brief Death sequence of a sub-screen actor; leaves the lists on its first frame
 *
 * @param actor The enemy actor
 * @return 1 while the sequence runs, 0 once it has finished
 */
s32 BtlEnmAi_UpdateSubDeath(BattleEnemyActor* actor);

/**
 * @brief Death sequence of a main-screen actor; gives up its attack slot on its first frame
 *
 * @param actor The enemy actor
 * @return 1 while the sequence runs, 0 once it has finished
 */
s32 BtlEnmAi_UpdateMainDeath(BattleEnemyActor* actor);

/**
 * @brief Boss death sequence: the explosion, releasing both sprites and defeating every other noise
 *
 * @param actor The enemy actor
 * @return 1 while the sequence runs, 0 once it has finished and the fade is done
 */
s32 BtlEnmAi_UpdateBossDeath(BattleEnemyActor* actor);

/**
 * @brief Defeat sequence of a sub-screen actor: the boss explosion for a killed boss, else the death sequence
 *
 * @param actor The enemy actor
 * @return 1 while the sequence runs, 0 once it has finished
 */
s32 BtlEnmAi_UpdateSubDefeat(BattleEnemyActor* actor);

/**
 * @brief Defeat sequence of a main-screen actor: the boss explosion for a killed boss, else the death sequence
 *
 * @param actor The enemy actor
 * @return 1 while the sequence runs, 0 once it has finished
 */
s32 BtlEnmAi_UpdateMainDefeat(BattleEnemyActor* actor);

/**
 * @brief Guard sequence: raises the guard, holds it, then lowers it
 *
 * @param actor The noise
 * @param anim First animation of the sequence; the next ones follow it
 * @return 1 while the sequence runs, 0 once it has finished
 */
s32 BtlEnmAi_UpdateGuard(BattleNoiseActor* actor, s32 anim);

/**
 * @brief Holds a pose while a special attack plays, then restores the actor
 *
 * @param actor The enemy actor
 * @param anim Pose for special kind 1 and others
 * @param altAnim Pose for special kind 2
 * @return 1 while the special attack plays, 0 once restored
 */
s32 BtlEnmAi_UpdateSpecialWait(BattleEnemyActor* actor, s32 anim, s32 altAnim);

#endif // TWEWY_BATTLE_ENEMY_BTLENMAI_H
