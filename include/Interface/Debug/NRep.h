#ifndef INTERFACE_DEBUG_NREP_H
#define INTERFACE_DEBUG_NREP_H

#include "Engine/Core/Memory.h"
#include "Engine/EasyTask.h"
#include "Engine/File/DatMgr.h"
#include "Engine/Resources/ResourceMgr.h"
#include "Interface/MenuCommon.h"
#include "SpriteMgr.h"

typedef struct {
    /* 0x00 */ u16            unk_00;
    /* 0x02 */ u8             unk_02;
    /* 0x03 */ u8             unk_03;
    /* 0x04 */ u8             unk_04;
    /* 0x05 */ u8             unk_05;
    /* 0x06 */ u8             unk_06;
    /* 0x07 */ u8             unk_07;
    /* 0x08 */ MenuBgResource subRes[4];
    /* 0x78 */ MenuBgResource mainRes[4];
} NRepContext; // Size: 0xE8

typedef struct {
    /* 0x00000 */ ResourceManager  unk_00000;
    /* 0x11580 */ ResourceManager* unk_11580;
    /* 0x11584 */ s32              unk_11584;
    /* 0x11588 */ s32              unk_11588;
    /* 0x1158C */ Heap             heap;
    /* 0x11598 */ u8               heapBuffer[0x10000];
    /* 0x21598 */ TaskPool         taskPool;
    /* 0x21618 */ s32              taskId_Menu;
    /* 0x2161C */ s32              taskId_Text;
    /* 0x21620 */ s32              taskIds_Cursor[24];
    /* 0x21680 */ s32              unk_21680;
    /* 0x21684 */ s16              unk_21684;
    /* 0x21686 */ s16              unk_21686;
    /* 0x21688 */ s16              unk_21688;
    /* 0x2168C */ NRepContext      context;
} NRepState; // Size: 0x21774

extern const BinIdentifier NRep_BinIdentifiers[8];

// NRepData.c
s32  func_ov043_020c6b70(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s16 arg4, s16 arg5);
void func_ov043_020c6bac(Sprite* sprite, s16 frame);
void func_ov043_020c6bf8(NRepContext* ctx);
void func_ov043_020c6bfc(NRepContext* ctx);
s16  func_ov043_020c6c00(s16 x, s16 y);
void func_ov043_020c6ca8(MenuBgResource* res, s32 engine, s32 layer, s32 binIndex, s32 palStart, u32 palCount);
void func_ov043_020c6ea8(MenuBgResource* arg0, s32 arg1);
void func_ov043_020c6f30(MenuBgResource* arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void func_ov043_020c6f78(MenuBgResource* arg0);
void func_ov043_020c6f9c(NRepContext* ctx);
void func_ov043_020c707c(NRepContext* ctx);
void func_ov043_020c7080(NRepContext* ctx);

// NRep/Nrep_icon.c, NRep/Nrep_textScr.c, NRep/Nrep_bdg.c
s32 NRepMenu_CreateTask(TaskPool* pool, s32 dataType, void* context);
s32 NRepText_CreateTask(TaskPool* pool, s32 dataType, void* context);
s32 NRepCursor_CreateTask(TaskPool* pool, s32 dataType, u16 index, NRepContext* context);

#endif // INTERFACE_DEBUG_NREP_H