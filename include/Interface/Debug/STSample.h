#ifndef INTERFACE_DEBUG_STSAMPLE_H
#define INTERFACE_DEBUG_STSAMPLE_H

#include "Engine/Resources/ResourceMgr.h"
#include <nitro/types.h>
#include <nitro/wm.h>

typedef struct {
    /* 0x0 */ u8 bytes[6];
} STSampleBssid;

typedef struct {
    /* 0x000 */ STSampleBssid bssid;
    /* 0x006 */ u8            nickname[0x16];
    /* 0x01C */ u8            comment[0x36];
    /* 0x052 */ u8            pattern[0x100]; // Test payload: byte i holds i
} STSamplePacket;                             // Size: 0x152

typedef struct {
    /* 0x00 */ u8         unk_00[0xE];
    /* 0x0E */ u16        count;
    /* 0x10 */ WMBssDesc* entries[16];
} STSampleScanList;

typedef struct {
    /* 0x00000 */ ResourceManager  unk_00000;
    /* 0x11580 */ ResourceManager* unk_11580;
    /* 0x11584 */ s32              unk_11584;
    /* 0x11588 */ char             pad_11588[0x1000C];
    /* 0x21594 */ s32              unk_21594;
    /* 0x21598 */ char             pad_21598[0x8];
    /* 0x215A0 */ s32              unk_215A0;
    /* 0x215A4 */ char             pad_215A4[0x40C];
    /* 0x219B0 */ s32              unk_219B0;
    /* 0x219B4 */ char             unk_219B4[0x4AC];
    /* 0x21E60 */ s32              unk_21E60;
    /* 0x21E64 */ s32              unk_21E64;
    /* 0x21E68 */ s32              peerCount;
    /* 0x21E6C */ STSampleBssid    peers[32]; // already met
    /* 0x21F2C */ s32              unk_21F2C;
    /* 0x21F30 */ STSamplePacket   ownPacket; // broadcast to nearby consoles
    /* 0x22082 */ u8               pad_22082[2];
    /* 0x22084 */ s32              unk_22084;
    /* 0x22088 */ s32              unk_22088;
    /* 0x2208C */ STSamplePacket   entries[8];
} STSampleState; // Size: 0x22B1C

#endif           // INTERFACE_DEBUG_STSAMPLE_H