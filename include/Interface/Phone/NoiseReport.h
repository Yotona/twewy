#ifndef INTERFACE_PHONE_NOISEREPORT_H
#define INTERFACE_PHONE_NOISEREPORT_H

#include "Engine/EasyTask.h"
#include "Engine/File/DatMgr.h"
#include "Engine/IO/TouchInput.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/ResourceMgr.h"
#include "SpriteMgr.h"
#include "common_data.h"

/// Report state the tasks request through `gNoiseReportRequest`; copied into NoiseReport.status every frame.
typedef struct {
    /* 0x0 */ BOOL exitRequested;
    /* 0x4 */ BOOL helpOpen;
    /* 0x8 */ s16  helpPage; // 1-5
    /* 0xA */ s16  tab;      // 0: drop rates scaled by the player's drop rate, 1: unscaled
    /* 0xC */ s16  page;     // page of 8 noise entries
    /* 0xE */ s16  selected; // noise report index, 96 = none
} NoiseReportStatus;         // Size: 0x10

typedef struct {
    /* 0x00 */ s32               dataSlot;
    /* 0x04 */ TaskPool*         pool;
    /* 0x08 */ NoiseReportStatus status;
    /* 0x18 */ NoiseReportStatus request;
    /* 0x28 */ u16               pressedButtons;
    /* 0x2A */ u16               currButtons;
    /* 0x2C */ BOOL              touchPressed;
    /* 0x30 */ TouchCoord        touch;
    /* 0x38 */ s16               inputDelay; // frames to ignore input before the first help screen
} NoiseReport;                               // Size: 0x3C

/// Save data snapshot of one noise report entry.
typedef struct {
    /* 0x0 */ s8  level;     // minimum battle level it was beaten on
    /* 0x1 */ s8  dropFlags; // one bit per drop slot already obtained
    /* 0x2 */ s16 count;     // times beaten, 0 = not reported yet
    /* 0x4 */ u32 bestTime;
} NrepRecord;                // Size: 0x8

/// One BG layer of the report screens, loaded from a NrepBgDesc.
typedef struct {
    /* 0x00 */ Data*            data;
    /* 0x04 */ void*            charResource;
    /* 0x08 */ BgResource*      screenResource;
    /* 0x0C */ PaletteResource* paletteResource;
    /* 0x10 */ s32              engine;
    /* 0x14 */ s32              layer;
    /* 0x18 */ s32              hOffset;
    /* 0x1C */ s32              vOffset;
    /* 0x20 */ BOOL             visible;
    /* 0x24 */ s32              priority;
    /* 0x28 */ s32              blendCoeff0;
    /* 0x2C */ s32              blendCoeff1;
    /* 0x30 */ s32              blendLayer1; // 0 = no blending
} NrepBgLayer;                               // Size: 0x34

/// Where a NrepBgLayer's char data, screen map and palette come from.
typedef struct {
    /* 0x00 */ const BinIdentifier* binIden;
    /* 0x04 */ s32                  packIndex; // <= 0: the bin is not a pack
    /* 0x08 */ s32                  charIndex;
    /* 0x0C */ s32                  screenIndex;
    /* 0x10 */ s32                  paletteIndex;
    /* 0x14 */ u32                  charSize;
    /* 0x18 */ s32                  palStart;
    /* 0x1C */ u32                  palCount;
    /* 0x20 */ s32                  engine;
    /* 0x24 */ s32                  layer;
    /* 0x28 */ s32                  priority;
} NrepBgDesc; // Size: 0x2C

typedef struct {
    /* 0x00000 */ ResourceManager  resMgr;
    /* 0x11580 */ ResourceManager* prevResMgr;
    /* 0x11584 */ Heap             heap;
    /* 0x11590 */ MemBlock         memBlock;
    /* 0x115B0 */ char             heapBuffer[0xFFE0];
    /* 0x21590 */ TaskPool         taskPool;
    /* 0x21610 */ NoiseReport      report;
    /* 0x2164C */ u16              exitMode; // 0: running, 1: back to the phone menu, 2: to the field
    /* 0x2164E */ char             unk_2164E[2];
} NoiseReportState;                          // Size: 0x21650

extern NoiseReport*       gNoiseReport;
extern NoiseReportStatus* gNoiseReportRequest;

// NoiseReport.c
const struct BattleEnemyParams* NoiseReport_GetEnemyParams(s16 index);
void                            NoiseReport_LoadBgLayer(NrepBgLayer* layer, const NrepBgDesc* desc);
void                            NoiseReport_ApplyBgLayer(NrepBgLayer* layer);
void                            NoiseReport_ReleaseBgLayer(NrepBgLayer* layer);
void                            NoiseReport_Init(TaskPool* pool, NoiseReport* report);
BOOL                            NoiseReport_Update(TaskPool* pool, NoiseReport* report);
void                            NoiseReport_Destroy(TaskPool* pool, NoiseReport* report);

// NoiseReportData.c
SpriteFrameInfo* NoiseReportData_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
void NoiseReportData_InitAnim(SpriteAnimation* anim, s32 bits_0_1, s32 dataType, const BinIdentifier* binIden, s16 unk_1C,
                              s16 unk_26, s16 unk_28, s16 unk_20);
void NoiseReportData_SetDigits(Sprite* digits, s16 frame, u32 value, s16 count, BOOL showZeros);
BOOL NoiseReportData_IsPointInRect(s16 x, s16 y, s16 left, s16 top, s16 width, s16 height);
s32  NoiseReportData_ChangeAnimation(Sprite* sprite, s16 frame, s32 animEntry, s32 cellEntry);
void NoiseReportData_SetAnimation(Sprite* sprite, s16 frame);
BOOL NoiseReportData_IsHelpSeen(void);
#ifndef REGION_USA
void NoiseReportData_SetHelpSeen(BOOL seen);
#endif
NrepRecord* NoiseReportData_GetRecord(s32 index);
BOOL        NoiseReportData_IsUnreported(s16 index);
void        NoiseReportData_LoadRecords(NoiseReport* report);

// Task creators
void NrepBG_CreateTask(void);
void NrepFont_CreateTask(void);
void NrepIcon_CreateTask(void);
void NrepInterD_CreateTask(void);
void NrepInterU_CreateTask(void);
void NrepPreview_CreateTask(const BinIdentifier* binIden);
void NrepSeal_CreateTask(const BinIdentifier* binIden);

#endif // INTERFACE_PHONE_NOISEREPORT_H