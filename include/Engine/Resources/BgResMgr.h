#ifndef ENGINE_BGRESMGR_H
#define ENGINE_BGRESMGR_H

#include "Display.h"
#include "Engine/Core/DMA.h"

enum {
    RESTYPE_CHAR_SM = 0,
    RESTYPE_CHAR_MD = 1,
    RESTYPE_CHAR_LG = 2,
};

typedef union BgResourceHeader {
    u32 raw;    // 0xFFFFFF00: size in bytes, 0x000000F0: format
    u8  format; // Low byte of `raw`, accessed on its own
} BgResourceHeader;

/// The graphics resource header followed by its raw or compressed data.
typedef struct BgResourceData {
    BgResourceHeader header;
    u8               payload[];
} BgResourceData;

typedef struct {
    /* 0x00 */ BgResourceHeader header;
    /* 0x04 */ DmaRequest       request;
} UnkSmallStruct_DispBG;

typedef struct BgResource {
    /* 0x00 */ struct BgResource*     next;
    /* 0x04 */ u16                    flags;
    /* 0x06 */ u16                    refCount;
    /* 0x08 */ u16                    resourceType;
    /* 0x0A */ u16                    unk_0A;
    /* 0x0C */ s32                    unk_0C;
    /* 0x10 */ s32                    bitmapIndex; // Index in the VRAM allocation bitmap
    /* 0x14 */ u32                    vramOffset;  // Offset from vramBase to the resource's VRAM location
    /* 0x18 */ u32                    size;
    /* 0x1C */ UnkSmallStruct_DispBG* unk_1C;
} BgResource; // Size: 0x20

/**
 * @struct BgResMgr
 * @brief Background Resource Manager
 */
typedef struct {
    /* 0x0000 */ s32        engine;
    /* 0x0004 */ s32        unk_04;
    /* 0x0008 */ s32        vramBase; // Base address of VRAM allocated for backgrounds
    /* 0x000C */ s32        vramSize; // Total size in bytes of VRAM allocated for backgrounds
    /* 0x0010 */ s32        unk_10;
    /* 0x0014 */ char       unk_14[0xC];
    /* 0x0020 */ BgResource activeList; // Linked list of active allocated resources
    /* 0x0040 */ BgResource freeList;   // Linked list of available resource slots
    /* 0x0060 */ BgResource resourcePool[64];
    /* 0x0860 */ s16        unk_860[(0x1C80 - 0x860) / 2];
} BgResMgr; // Size: 0x1C80

extern BgResMgr* g_BgResourceManagers[2];

void BgResMgr_Init(BgResMgr* mgr, DisplayEngine engine);

void*       BgResMgr_AllocChar32(BgResMgr* mgr, void* charData, s32 charBase, u32 offset, u32 size);
BgResource* BgResMgr_AllocScreen(BgResMgr* mgr, void* screenData, s32 screenBase, GXBGScreenSizeText screenSize);
BOOL        BgResMgr_ReleaseChar(BgResMgr* mgr, BgResource* resource);

BOOL BgResMgr_ReleaseScreen(BgResMgr* mgr, BgResource* resource);

// BgResMgr.c
void*       BgResMgr_AllocChar64(BgResMgr* arg0, void* arg1, s32 arg2, u32 arg3, u32 arg4);
BgResource* BgResMgr_AllocCharAligned(BgResMgr* mgr, UnkSmallStruct_DispBG* arg1, s32 arg2, u32 arg3, u32 arg4);
void*       BgResMgr_AllocCharExtended(BgResMgr* arg0, void* arg1, s32 arg2, u32 arg3, u32 arg4);

void BgResMgr_LoadCharToVram(BgResMgr* arg0, BgResource* arg1, UnkSmallStruct_DispBG* arg2);
void BgResMgr_LoadScreenToVram(BgResMgr* arg0, BgResource* arg1, UnkSmallStruct_DispBG* arg2);

#endif // ENGINE_BGRESMGR_H