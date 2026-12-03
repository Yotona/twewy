#ifndef TWEWY_BATTLE_TASKS_BTLFIELD_H
#define TWEWY_BATTLE_TASKS_BTLFIELD_H

#include "Battle/Core/BtlBgScript.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include "nitro/types.h"

/// The sub-screen field background: the camera-driven BG tilemap and its scrolling floor strips.
extern const TaskHandle Tsk_BtlField_RG;

/// The main-screen field background: the camera-driven BG tilemap and its scrolling floor rows.
extern const TaskHandle Tsk_BtlField_UG;

/// The stage layout of a sub-screen field, in pixels; heights are measured up from the bottom of the 512-pixel
/// background.
typedef struct BtlFieldRectRG {
    /* 0x0 */ s16 floorBottom;   // height of the field's bottom edge
    /* 0x2 */ s16 floorHeight;   // height of the field from its bottom edge to its top edge
    /* 0x4 */ s16 targetOffsetZ; // added to every camera target's height
} BtlFieldRectRG;                // Size: 0x6

/// The stage layout of a main-screen field, in pixels; heights are measured up from the bottom of the 512-pixel
/// background.
typedef struct BtlFieldRectUG {
    /* 0x0 */ s16 width;         // field width, centred in the background
    /* 0x2 */ s16 floorTopLeft;  // height of the floor's top edge at the field's left edge
    /* 0x4 */ s16 floorTopRight; // height of the floor's top edge at the field's right edge
    /* 0x6 */ s16 viewTop;       // height of the highest point the camera may show
} BtlFieldRectUG;                // Size: 0x8

/// One sub-screen field: its background pack, camera rectangle, background scripts and BG layout.
typedef struct BtlFieldDefRG {
    /* 0x00 */ const BinIdentifier*       iden;     // pack the background is cut from
    /* 0x04 */ const BtlFieldRectRG*      rect;
    /* 0x08 */ const BattleBgScriptWord** scripts;  // background script of each battle index
    /* 0x0C */ u8                         charPack; // pack indices inside the entry's data
    /* 0x0D */ u8                         rowPack;
    /* 0x0E */ u8                         paletteIndex;
    /* 0x0F */ u8                         palCount;
    /* 0x10 */ u8                         charIndexA;
    /* 0x11 */ u8                         charIndexB;
    /* 0x12 */ u16                        charCountA;
    /* 0x14 */ u16                        charCountB;
    /* 0x16 */ u8                         rowIndex0;
    /* 0x17 */ u8                         rowIndex1;
    /* 0x18 */ u8                         scriptCount; // entries in `scripts`
    /* 0x19 */ u8                         extraIndex;  // 0xFF when the background has no third strip
    /* 0x1A */ u8                         unk_1A[2];
} BtlFieldDefRG;                                       // Size: 0x1C

/// The characters and tilemaps of the third strip.
typedef struct BtlFieldExtraRG {
    /* 0x0 */ u16 charPack;
    /* 0x2 */ u16 charCount;
    /* 0x4 */ u16 rowIndex0;
    /* 0x6 */ u16 rowIndex1;
} BtlFieldExtraRG; // Size: 0x8

/// One main-screen field: its background pack, camera rectangle, background scripts and BG layout.
typedef struct BtlFieldDefUG {
    /* 0x00 */ const BinIdentifier*       iden;     // pack the background is cut from
    /* 0x04 */ const BtlFieldRectUG*      rect;
    /* 0x08 */ const BattleBgScriptWord** scripts;  // background script of each battle index
    /* 0x0C */ u8                         charPack; // pack indices inside the entry's data
    /* 0x0D */ u8                         rowPack;
    /* 0x0E */ u8                         paletteIndex;
    /* 0x0F */ u8                         palCount;
    /* 0x10 */ u8                         charIndexA;
    /* 0x11 */ u8                         charIndexB;
    /* 0x12 */ u16                        charCountA;
    /* 0x14 */ u16                        charCountB;
    /* 0x16 */ u8                         rowIndex0;
    /* 0x17 */ u8                         rowIndex1;
    /* 0x18 */ u8                         rowIndex2;
    /* 0x19 */ u8                         rowIndex3;
    /* 0x1A */ u8                         scriptCount; // entries in `scripts`
    /* 0x1B */ u8                         obsGroup;    // field-object spawn group (`BtlObsSpawn_FieldLists`)
} BtlFieldDefUG;                                       // Size: 0x1C

extern const BattleBgScriptWord* BtlFieldScripts_No010RG[1];
extern const BattleBgScriptWord* BtlFieldScripts_No002RG[1];
extern const BattleBgScriptWord* BtlFieldScripts_Ce003RG[13];
extern const BattleBgScriptWord* BtlFieldScripts_Ce001RG[13];
extern const BattleBgScriptWord* BtlFieldScripts_Ce002RG[14];

extern const BattleBgScriptWord* BtlFieldScripts_No002UG[1];
extern const BattleBgScriptWord* BtlFieldScripts_Ce004UG[2];

extern const BtlFieldExtraRG BtlField_RG_Extras[3];
extern const BtlFieldDefRG   BtlField_RG_Defs[41];

/// The background pack of each main-screen field
extern const BinIdentifier BtlField_UG_Idens[27];
extern const BtlFieldDefUG BtlField_UG_Defs[41];

/**
 * @brief Spawns the foreground task when a main-screen field background has any bands
 *
 * @param bgIndex The field id, an index into BtlField_UG_Defs
 */
void BtlField_Fore_Spawn(s32 bgIndex);

#endif // TWEWY_BATTLE_TASKS_BTLFIELD_H
