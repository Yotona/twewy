#ifndef INTERFACE_SCREEN_DEPART_H
#define INTERFACE_SCREEN_DEPART_H

#include "Engine/EasyTask.h"
#include "Engine/Resources/ResourceMgr.h"
#include "Interface/MenuCommon.h"
#include "SpriteMgr.h"

// One department-store floor (shop) shown on the directory board.
typedef struct {
    /* 0x0 */ u16 shopId; // 0xFFFF = empty slot
    /* 0x2 */ u16 itemID;
    /* 0x4 */ u16 unk_4;
} DepartFloor; // Size: 0x6

typedef struct {
    /* 0x00 */ u16            unk_00;
    /* 0x02 */ u8             unk_02;
    /* 0x03 */ u8             unk_03;
    /* 0x04 */ s16            unk_04;
    /* 0x06 */ u16            unk_06;
    /* 0x08 */ u16            unk_08;
    /* 0x0A */ u16            unk_0A;
    /* 0x0C */ u16            unk_0C;
    /* 0x0E */ DepartFloor    floors[5];
    /* 0x2C */ char           unk_2C[0x4];
    /* 0x30 */ u8             unk_30;
    /* 0x31 */ u8             unk_31;
    /* 0x32 */ char           unk_32[0x2];
    /* 0x34 */ MenuBgResource resources[8];
} DepartObject;

typedef struct {
    /* 0x00000 */ MenuStateBase base;
    /* 0x21618 */ s32           taskId_Exit;
    /* 0x2161C */ s32           taskIds_Panel[5];
    /* 0x21630 */ s32           taskIds_Board[5];
    /* 0x21644 */ s32           taskId_Cur;
    /* 0x21648 */ s32           taskId_TextScr;
    /* 0x2164C */ s32           taskId_TextScrU;
    /* 0x21650 */ s32           unk_21650;
    /* 0x21654 */ s16           unk_21654;
    /* 0x21656 */ s16           unk_21656;
    /* 0x21658 */ char          unk_21658[0x4];
    /* 0x2165C */ DepartObject  unk_2165C;
} DepartState; // Size: 0x21770

extern VtxXY               Depart_FloorPositions[6];
extern s32                 Depart_BrandBgOrder[13];
extern const BinIdentifier Depart_BinIdentifiers[14];

// DepartData.c
s32  Depart_IsPointInRect(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s16 arg4, s16 arg5);
void Depart_SetSpriteFrame(Sprite* sprite, s16 frame);
void Depart_SetupFloors(DepartObject* depart);
void Depart_DestroyObject(DepartObject* depart);
BOOL Depart_IsExitTouched(s16 x, s16 y);
s16  Depart_GetTouchedFloor(s16 x, s16 y, s32 floorCount);
void Depart_LoadBackgrounds(DepartObject* depart);
void Depart_UpdateBackgrounds(DepartObject* depart);
void Depart_ReleaseBackgrounds(DepartObject* depart);

s32 DepartPanel_CreateTask(TaskPool* pool, s32 dataType, u16 arg2, DepartObject* depart);
s32 DepartBoard_CreateTask(TaskPool* pool, s32 dataType, u16 arg2, DepartObject* depart);

s32 DepartTextScr_CreateTask(TaskPool* pool, s32 dataType, DepartObject* depart);
s32 Depart_textScrU_CreateTask(TaskPool* pool, s32 dataType, DepartObject* depart);

s32 DepartExit_CreateTask(TaskPool* pool, s32 dataType, DepartObject* depart);
s32 Depart_cur_CreateTask(TaskPool* pool, s32 dataType, DepartObject* depart);

#endif // INTERFACE_SCREEN_DEPART_H