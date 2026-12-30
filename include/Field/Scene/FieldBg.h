#ifndef FIELD_SCENE_FIELDBG_H
#define FIELD_SCENE_FIELDBG_H

#include "Field/Event/EventManager.h"

// What the sub screen background shows.
typedef enum {
    TOP_BG_NONE         = 0,
    TOP_BG_AREA         = 1, // the area being explored, with its name
    TOP_BG_EVENT        = 2, // the area as an event backdrop, or a shop
    TOP_BG_EVENT_LOADED = 3, // backdrop loaded by EVOP_LOAD_AREA_BG in this step
    TOP_BG_SCAN         = 4,
    TOP_BG_SCAN_ALT     = 5,
    TOP_BG_TOUCH_EVENT  = 7,
    TOP_BG_SCAN_LEVEL   = 8,  // scan background coloured by the Noise level
    TOP_BG_EVENT_OTHER  = 9,  // backdrop of an area other than the current one
    TOP_BG_RELOAD       = 10, // forces the next FieldBg_SetTopBgMode to load
} FieldTopBgMode;

enum {
    AREA_BG_CURRENT = 73, // EVOP_LOAD_AREA_BG operand for the current area
};

s32  FieldBg_IsAreaTitleDone(FieldEventManager* mgr);
void FieldBg_UpdateWalkSpeed(FieldEventManager* mgr);
void FieldBg_ResetScanSeen(FieldEventManager* mgr);
void FieldBg_LoadScanPicture(FieldEventManager* mgr);
void FieldBg_ShowEventPicture(FieldEventManager* mgr);
void FieldBg_UpdateScanPicturePalette(FieldEventManager* mgr);
void FieldBg_UpdateTopBgPalette(FieldEventManager* mgr);
void FieldBg_ReleaseSubBg0(FieldEventManager* mgr);
void FieldBg_LoadScanSubBg0(FieldEventManager* mgr);
void FieldBg_ReleaseSubBg1(FieldEventManager* mgr);
void FieldBg_LoadScanSubBg1(FieldEventManager* mgr);
void FieldBg_LoadScanFrameSubBg0(FieldEventManager* mgr);
void FieldBg_LoadDownScreenSubBg(FieldEventManager* mgr, s32 arg1);
void FieldBg_LoadScanLevelSubBg1(FieldEventManager* mgr);
void FieldBg_LoadScanSubBg3(FieldEventManager* mgr);
void FieldBg_LoadScanLevelTopBg(FieldEventManager* mgr);
s32  FieldBg_AreTrendsVisible(void);
void FieldBg_LoadAreaBg(FieldEventManager* mgr, s32 arg1, s32 arg2);
void FieldBg_SetTopBgMode(FieldEventManager* mgr, s32 arg1);
s32  FieldBg_IsBadgeTapped(FieldEventManager* mgr);
s32  FieldBg_IsBadgeHeld(FieldEventManager* mgr);
s32  FieldBg_GetTouchedHuman(FieldEventManager* mgr);
s32  FieldBg_IsPlayerNear(s32 arg0, s32 arg1, s32 arg2);
s32  FieldBg_IsPlayerInRect(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32  FieldBg_CheckExit(FieldEventManager* mgr, s32 arg1);
void FieldBg_SetAreaPopulation(s32 arg0, s32 arg1);
s32  func_ov030_02084978(FieldEventManager* mgr);

void func_ov030_0208496c(void);
s32  func_ov030_02084970(FieldEventManager* mgr);
void func_ov030_02084980(void);

#endif // FIELD_SCENE_FIELDBG_H
