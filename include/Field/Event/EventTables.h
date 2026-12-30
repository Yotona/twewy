#ifndef FIELD_EVENT_EVENTTABLES_H
#define FIELD_EVENT_EVENTTABLES_H

#include "Engine/File/BinMgr.h"
#include "Field/Event/EventManager.h"
#include "Field/Tasks/Fld_Human.h"
#include "Field/Tasks/Fld_Luck.h"

// Walking routes of an area: NPCs spawn along one of `count` segments, in
// either direction.
typedef struct {
    /* 0x0 */ FldHumanSpawnEntry* routes;
    /* 0x4 */ s16                 count;
} FldAreaRoutes; // Size: 0x8

// Two encounter id ranges; the second is used when FieldEncounter_UsesFirstRange says no.
typedef struct {
    /* 0x0 */ u16 lo1;
    /* 0x2 */ u16 hi1;
    /* 0x4 */ u16 lo2;
    /* 0x6 */ u16 hi2;
} FldEncounterRanges;

// Exclusive upper pose id of each character's bust shots.
typedef struct {
    /* 0x00 */ s32 bounds[35];
} FieldBustShotPoseTable; // Size: 0x8C

typedef s32 (*FieldEventRewardFunc)(FieldEventManager*);

extern const s16           EvScript_FocusReturn[1];
extern const s16           EvScript_MsgPageReturn[1];
extern const s16           EvScript_ScrollNextPageReturn[2];
extern const BinIdentifier Iden_FldBG;
extern const BinIdentifier Iden_FldCommonTxc;
extern const BinIdentifier Iden_NpcCeparate;
extern const BinIdentifier Iden_FldScan;
extern const BinIdentifier Iden_FldTouch;
extern const BinIdentifier Iden_ShopData;
extern const u16           FieldScriptedBattleEvents[3][2];
extern void (*const FieldSeq_ProcessStages[3])(void*);
extern const s16                FieldPresetCoords[11];
extern const BinIdentifier      Iden_FldEventPacks[3];
extern const s32                FieldPartnerTalkEvents[3][2];
extern const FldEncounterRanges FieldEncounterRangesByChapterGroup[4]; // by chapter group
extern const s16                FieldChapterGroupStoryEvents[16];
// [0] down screen, [1] upper screen BG, [2] encounter symbols, [3] subtitles.
extern const BinIdentifier Iden_FldScreens[4];
extern const u16           FieldSingleBattleEncounters[18];
extern const FldLuckEntry  FldLuckEntries_Event0108[2];
extern const FldLuckEntry  FldLuckEntries_Event1081[2];
extern const FldLuckEntry  FldLuckEntries_Event0222[2];
extern const FldLuckEntry  FldLuckEntries_Event0234[2];
extern const FldLuckEntry  FldLuckEntries_Event2090[2];
extern const FldLuckEntry  FldLuckEntries_Event0658[2];
extern const FldLuckEntry  FldLuckEntries_Event0671[2];
extern const FldLuckEntry  FldLuckEntries_Event2197[2];
extern const FldLuckEntry  FldLuckEntries_Event2087[2];
extern const s16           FieldRankLevelRanges[13][2];
extern const FldLuckEntry  FldLuckEntries_Event0680[3];
// Per-area human spawn percentages (24 areas): [0] random spawns, [1] route spawns.
extern const s16                FieldHumanSpawnPercents[24][2];
extern const FldEncounterRanges FieldEncounterRangesByRank[13]; // by brand group
// Fixed NPC placements of area 5: x, y (pixels), unk_08 (-1 = by brand ranking), unk_0A.
extern const s16                    FieldArea5HumanPlacements[14][4];
extern const FieldBustShotPoseTable FieldBustShotPoseBounds;
extern const s32                    Field_AreaTitleKinds[44];
extern s32 (*const FieldChapterEventChecks[44])(FieldEventManager*);
extern const FieldEventRewardFunc FieldChapterEventHandlers[44];
extern const FieldEventRewardFunc FieldChapterPartnerTalks[44];
extern const s32                  FieldAreaBattleBgs[44];
extern const FldEncounterRanges   FieldEncounterRangesByArea[23]; // by area
extern const FldAreaRoutes        FieldAreaRoutes[24];
extern const s32                  Field_AreaBgIndices[49];
extern char*                      Field_SequenceName;
extern s32                        Field_BrandBgIndices[13];
extern const s16*                 EventScripts[2207];

#endif // FIELD_EVENT_EVENTTABLES_H
