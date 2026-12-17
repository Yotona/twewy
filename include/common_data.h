#ifndef COMMON_DATA_H
#define COMMON_DATA_H

#include <nitro/types.h>

extern struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} data_0206a890;

typedef struct {
    /* 0x0 */ char pad_00[0x28];
    /* 0x28 */ u16 unk_28;
} UnkStruct_02074E10;
extern UnkStruct_02074E10 data_02074e10;

#endif // COMMON_DATA_H