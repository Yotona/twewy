#ifndef TWEWY_BATTLE_TASKS_BTLCUTIN_H
#define TWEWY_BATTLE_TASKS_BTLCUTIN_H

#include "Battle/Tasks/BtlFeat.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"

/// Pack entries of the palettes a cut-in overlay switches between.
typedef struct BattleCutInPalettes {
    s32 entries[3];
} BattleCutInPalettes;

/// The fusion level of the running special, 0..2.
extern u8 BtlActSp00_Level;

/// The partner of the running special: PARTNER_SHIKI, PARTNER_JOSHUA or PARTNER_BEAT; 3 = the Kariya and Yashiro
/// special.
extern u8 BtlActSp00_Character;

/// Whether the feature of the running special has finished.
extern BOOL BtlActSp00_Released;

/// The partner's cut-in.
extern const TaskHandle Tsk_BtlCutIn00;

/// The first fusion cut-in.
extern const TaskHandle Tsk_BtlCutIn01;

/// The second fusion cut-in.
extern const TaskHandle Tsk_BtlCutIn02;

/**
 * @brief Spawns the Kariya and Yashiro variant of the partner's cut-in
 *
 * @param pool Task pool the cut-in runs in
 * @return The result of `EasyTask_CreateTask`
 */
s32 BtlCutIn00_CreateKariyaYashiroTask(TaskPool* pool);

/**
 * @brief Screen-space x of a saved enemy
 *
 * @param screen 1 = the sub screen, anything else the main screen
 * @param entry  Saved enemy whose actor position is read
 * @return The actor's x on `screen`
 */
s32 BtlCutIn_GetSnapshotScreenX(s32 screen, BtlFeatEnmSnapshot* entry);

/**
 * @brief Screen-space y of a saved enemy, from its actor's y and z
 *
 * @param screen 1 = the sub screen, anything else the main screen
 * @param entry  Saved enemy whose actor position is read
 * @return The actor's y on `screen`
 */
s32 BtlCutIn_GetSnapshotScreenY(s32 screen, BtlFeatEnmSnapshot* entry);

/**
 * @brief Moves a saved enemy's actor to screen-space x
 *
 * @param screen 1 = the sub screen, anything else the main screen
 * @param entry  Saved enemy whose actor is moved
 * @param x      Target x on `screen`
 */
void BtlCutIn_SetSnapshotScreenX(s32 screen, BtlFeatEnmSnapshot* entry, s32 x);

/**
 * @brief Moves a saved enemy's actor to screen-space y, keeping its z
 *
 * @param screen 1 = the sub screen, anything else the main screen
 * @param entry  Saved enemy whose actor is moved
 * @param y      Target y on `screen`
 */
void BtlCutIn_SetSnapshotScreenY(s32 screen, BtlFeatEnmSnapshot* entry, s32 y);

/**
 * @brief Records which special the running cut-in belongs to
 *
 * @param kind Special kind, read back by `BtlCutIn_GetSpecialKind`
 */
void BtlCutIn_SetSpecialKind(s32 kind);

/**
 * @brief The special kind last recorded by `BtlCutIn_SetSpecialKind`
 *
 * @return The special kind
 */
s32 BtlCutIn_GetSpecialKind(void);

/**
 * @brief Plays the partner's first cut-in voice line
 *
 * @param kind  Partner (`PARTNER_SHIKI`, `PARTNER_JOSHUA` or `PARTNER_BEAT`)
 * @param level Fusion level, selects the line
 */
void BtlCutIn_PlayFirstVoice(s32 kind, s32 level);

/**
 * @brief Plays the partner's second cut-in voice line
 *
 * @param kind  Partner (`PARTNER_SHIKI`, `PARTNER_JOSHUA` or `PARTNER_BEAT`)
 * @param level Fusion level, selects the line
 */
void BtlCutIn_PlaySecondVoice(s32 kind, s32 level);

/**
 * @brief Spawns the fusion special of the current partner (`Tsk_BtlActSp00`)
 *
 * Plays the cut-in of the fusion level, then the partner's feature, then hits every enemy and heals the team.
 *
 * @param pool  Task pool the special runs in
 * @param level Fusion level, 0..2
 */
void BtlActSp00_Spawn(TaskPool* pool, u16 level);

/**
 * @brief Spawns a partner's fusion level 1 cut-in on its own, without the feature or the hit
 *
 * @param pool      Task pool the special runs in
 * @param character Partner (`PARTNER_SHIKI`, `PARTNER_JOSHUA` or `PARTNER_BEAT`); other values act as Shiki
 * @return The result of `EasyTask_CreateTask`
 */
s32 BtlActSp00_SpawnCutInOnly(TaskPool* pool, s32 character);

/**
 * @brief Spawns the Kariya and Yashiro special, taking the partner out of its guard
 *
 * @param pool Task pool the special runs in
 * @return The result of `EasyTask_CreateTask`
 */
s32 BtlActSp00_SpawnKariyaYashiro(TaskPool* pool);

/// The cut-ins' graphics.
extern const BinIdentifier Iden_BtlSpecial3;

/// Graphics shared by the Feats.
extern const BinIdentifier Iden_BtlSpecial2;

/// Shiki's Feat graphics.
extern const BinIdentifier Iden_BtlSpecialSiki;
extern const BinIdentifier Iden_BtlSpecial2_Shiki;

/// Joshua's Feat graphics.
extern const BinIdentifier Iden_BtlSpecialYoshua;
extern const BinIdentifier Iden_BtlSpecialYoshua1;
extern const BinIdentifier Iden_BtlSpecialYoshua2a;
extern const BinIdentifier Iden_BtlSpecialYoshua2b;
extern const BinIdentifier Iden_BtlSpecial2_Yoshua;

/// Beat's Feat graphics.
extern const BinIdentifier Iden_BtlSpecialBito;
extern const BinIdentifier Iden_BtlSpecial2_Bito;
extern const BinIdentifier Iden_BtlBgEff22_SCR;

/// The Reaper (shinigami) Feat's graphics.
extern const BinIdentifier Iden_BtlSpecial2_Sini;

#endif // TWEWY_BATTLE_TASKS_BTLCUTIN_H
