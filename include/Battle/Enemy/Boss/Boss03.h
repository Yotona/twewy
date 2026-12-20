#ifndef TWEWY_BATTLE_ENEMY_BOSS_BOSS03_H
#define TWEWY_BATTLE_ENEMY_BOSS_BOSS03_H

#include "Engine/EasyTask.h"
#include "Engine/Sound/SndMgr.h"
#include "SpriteMgr.h"
#include <nitro/types.h>

typedef struct {
    /* 0x000 */ char unk_000[0x1A4];
    /* 0x1A4 */ s16  unk_1A4;
    /* 0x1A6 */ s16  unk_1A6;
    /* 0x1A8 */ s16  unk_1A8;
} Unk_From_NoisAppr;

typedef struct Boss03 Boss03;

typedef struct {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ s32 unk4;
    /* 0x8 */ s32 unk8;
    /* 0xC */ union {
        s32 unkC;
        s16 unkC_16;
    };
} SubroutineArgs;

typedef struct {
    /* 0x00 */ union {
        u16 unk0;
        s16 unk0_s16;
    };
    /* 0x02 */ union {
        u16 unk2;
        s16 unk2_s16;
    };
    /* 0x04 */ union {
        u16 unk4;
        s16 unk4_16;
    };
    /* 0x06 */ union {
        u16 unk6;
        s16 unk6_s16;
    };
    /* 0x08 */ union {
        s32 unk8_32;
        struct {
            u16 unk8;
            u16 unkA;
        };
        struct {
            s16 unk8_s16;
            s16 unkA_s16;
        };
    };
    /* 0x0C */ union {
        s32   unkC_32;
        void* unkC_ptr;
        struct {
            u16 unkC;
            u16 unkE;
        };
    };
    /* 0x10 */ void* unk10;
    /* 0x14 */ char  pad_14[0x8];
    /* 0x1C */ s32   unk1C;
    /* 0x20 */ void* unk20;
    /* 0x24 */ s32   unk24;
    /* 0x28 */ s32   unk28;
    /* 0x2C */ s32   unk2C;
} Boss03DataStruct;

struct Boss03 {
    /* 0x000 */ union {
        s32 unk0;
        u16 unk0_u16;
        struct {
            s16 unk0_16;
            u8  unk2;
            u8  unk3;
        };
        struct {
            s16 pad_000_2;
            u16 unk2_16;
        };
        struct {
            s16 pad_000_2b;
            s16 unk2_s16;
        };
    };
    /* 0x004 */ union {
        s32 unk4;
        u8  unk4_8;
        struct {
            s16 unk4_16;
            u8  unk6;
            u8  unk7;
        };
        struct {
            u16 unk4_u16;
            u8  pad_006;
            u8  pad_007;
        };
        struct {
            s16 pad_004;
            s16 unk6_16;
        };
        struct {
            s16 pad_004b;
            u16 unk6_u16;
        };
    };
    /* 0x008 */ union {
        s32 unk8;
        struct {
            s16 unk8_16;
            u16 unkA;
        };
        struct {
            u16 unk8_u16;
            u16 pad_00A;
        };
    };
    /* 0x00C */ union {
        s32 unkC;
        s16 unkC_16;
        u16 unkC_u16;
    };
    /* 0x010 */ union {
        s32 unk10;
        struct {
            s16 unk10_16;
            s16 unk12;
        };
    };
    /* 0x014 */ union {
        s32 unk14;
        s16 unk14_16;
    };
    /* 0x018 */ void* unk18;
    /* 0x01C */ union {
        s32 unk1C;
        struct {
            s16 unk1C_16;
            union {
                s16 unk1E;
                u16 unk1E_u16;
            };
        };
    };
    /* 0x020 */ s32 unk20;
    /* 0x024 */ union {
        s32 unk24;
        struct {
            s16 unk24_16;
            s16 unk26;
        };
    };
    /* 0x028 */ union {
        s32 unk28;
        struct {
            s16 unk28_16;
            s16 unk2A;
        };
    };
    /* 0x02C */ union {
        s32 unk2C;
        struct {
            s16 unk2C_16;
            s16 unk2E;
        };
    };
    /* 0x030 */ union {
        s32 unk30;
        struct {
            s16 unk30_16;
            s16 unk32;
        };
    };
    /* 0x034 */ union {
        s32 unk34_32;
        struct {
            s16 unk34;
            s16 unk36;
        };
    };
    /* 0x038 */ union {
        s32   unk38_32;
        void* unk38_ptr;
        struct {
            s16 unk38;
            union {
                s16 unk3A;
                u16 unk3A_u16;
            };
        };
    };
    /* 0x03C */ union {
        s32 unk3C_32;
        u8  unk3C_u8;
        struct {
            s16 unk3C;
            s16 unk3E;
        };
    };
    /* 0x040 */ union {
        s32 unk40;
        struct {
            s16 unk40_16;
            s16 unk42;
        };
    };
    /* 0x044 */ s32  unk44;
    /* 0x048 */ s32  unk48;
    /* 0x04C */ s32  unk4C;
    /* 0x050 */ s32  unk50;
    /* 0x054 */ s32  unk54;
    /* 0x058 */ s32  unk58;
    /* 0x05C */ u16  unk5C;
    /* 0x05E */ char pad_05E[0x2];
    /* 0x060 */ union {
        s32   unk60_32;
        void* unk60_ptr;
        struct {
            u16 unk60;
            s16 unk62;
        };
    };
    /* 0x064 */ union {
        s32 unk64_32;
        struct {
            union {
                s16 unk64;
                u16 unk64_u16;
            };
            u16 unk66;
        };
    };
    /* 0x068 */ s32 unk68;
    /* 0x06C */ union {
        s32 unk6C_32;
        struct {
            s16 unk6C;
            u16 unk6E;
        };
        struct {
            s16 pad_06C;
            s16 unk6E_16;
        };
    };
    /* 0x070 */ union {
        s32 unk70_32;
        struct {
            s16 unk70;
            s16 unk72;
        };
    };
    /* 0x074 */ union {
        s32 unk74_32;
        struct {
            s16 unk74;
            s16 unk76;
        };
        struct {
            u16 unk74_u16;
            u16 pad_076;
        };
    };
    /* 0x078 */ s32 unk78;
    /* 0x07C */ union {
        s32   unk7C_32;
        void* unk7C_ptr;
        struct {
            u16 unk7C;
            u16 unk7E;
        };
    };
    /* 0x080 */ union {
        s32 unk80;
        u16 unk80_16;
    };
    /* 0x084 */ union {
        s32 unk84;
        s16 unk84_16;
        struct {
            s16 unk84_s16;
            s16 unk86;
        };
    };
    /* 0x088 */ union {
        s32 unk88_32;
        struct {
            s16 unk88;
            u16 unk8A;
        };
        struct {
            u16 unk88_u16;
            u16 pad_08A;
        };
    };
    /* 0x08C */ union {
        s32 unk8C;
        struct {
            s16 unk8C_16;
            s16 pad_08E;
        };
    };
    /* 0x090 */ union {
        s32 unk90;
        s16 unk90_16;
    };
    /* 0x094 */ union {
        s32 unk94;
        s16 unk94_16;
    };
    /* 0x098 */ union {
        s32 unk98_32;
        struct {
            s16 unk98;
            s16 unk9A;
        };
    };
    /* 0x09C */ s32  unk9C;
    /* 0x0A0 */ s32  unkA0;
    /* 0x0A4 */ s32  unkA4;
    /* 0x0A8 */ s32  unkA8;
    /* 0x0AC */ s32  unkAC;
    /* 0x0B0 */ s32  unkB0;
    /* 0x0B4 */ s32  unkB4;
    /* 0x0B8 */ char pad_0B8[0x8];
    /* 0x0C0 */ s32  unkC0;
    /* 0x0C4 */ char pad_0C4[0x4];
    /* 0x0C8 */ s16  unkC8;
    /* 0x0CA */ u16  unkCA;
    /* 0x0CC */ char pad_0CC[0x4];
    /* 0x0D0 */ union {
        u16 unkD0;
        s16 unkD0_16;
    };
    /* 0x0D2 */ u16 unkD2;
    /* 0x0D4 */ s32 unkD4;
    /* 0x0D8 */ s16 unkD8;
    /* 0x0DA */ s16 unkDA;
    /* 0x0DC */ s32 unkDC;
    /* 0x0E0 */ s16 unkE0;
    /* 0x0E2 */ s16 unkE2;
    /* 0x0E4 */ union {
        s32 unkE4_32;
        struct {
            s16 unkE4;
            s16 pad_0E6;
        };
    };
    /* 0x0E8 */ s32 unkE8;
    /* 0x0EC */ s32 unkEC;
    /* 0x0F0 */ s32 unkF0;
    /* 0x0F4 */ s32 unkF4;
    /* 0x0F8 */ union {
        s32 unkF8_32;
        struct {
            u16 unkF8;
            u16 unkFA;
        };
    };
    /* 0x0FC */ union {
        s32 unkFC_32;
        struct {
            u16 unkFC;
            u16 pad_0FE;
        };
    };
    /* 0x100 */ s32 unk100;
    /* 0x104 */ s32 unk104;
    /* 0x108 */ union {
        s32 unk108;
        u8  unk108_u8;
    };
    /* 0x10C */ char pad_10C[0xC];
    /* 0x118 */ s32  unk118;
    /* 0x11C */ char pad_11C[0x8];
    /* 0x124 */ s32  unk124;
    /* 0x128 */ s32  unk128;
    /* 0x12C */ char pad_12C[0x4];
    /* 0x130 */ s32  unk130;
    /* 0x134 */ char pad_134[0x4];
    /* 0x138 */ s32  unk138;
    /* 0x13C */ char pad_13C[0x5];
    /* 0x141 */ u8   unk141;
    /* 0x142 */ char pad_142[0x42];
    /* 0x184 */ union {
        void* unk184;
        u16   unk184_u16;
        s16   unk184_16;
    };
    /* 0x188 */ void* unk188;
    /* 0x18C */ u16   unk18C;
    /* 0x18E */ s16   unk18E;
    /* 0x190 */ char  pad_190[0x2];
    /* 0x192 */ s16   unk192;
    /* 0x194 */ s16   unk194;
    /* 0x196 */ u16   unk196;
    /* 0x198 */ char  pad_198[0xC];
    /* 0x1A4 */ s16   unk1A4;
    /* 0x1A6 */ s16   unk1A6;
    /* 0x1A8 */ s16   unk1A8;
    /* 0x1AA */ char  pad_1AA[0x2];
    /* 0x1AC */ s32   unk1AC;
    /* 0x1B0 */ s32   unk1B0;
    /* 0x1B4 */ s32   unk1B4;
    /* 0x1B8 */ char  pad_1B8[0x8];
    /* 0x1C0 */ union {
        s32 unk1C0_32;
        struct {
            s16 unk1C0;
            s16 unk1C2;
        };
    };
    /* 0x1C4 */ union {
        s32 unk1C4;
        struct {
            s16 unk1C4_16;
            s16 pad_1C6;
        };
    };
    /* 0x1C8 */ void (*unk1C8)(void*);
    /* 0x1CC */ void (*unk1CC)(void*);
    /* 0x1D0 */ union {
        s32 unk1D0_32;
        struct {
            u16 unk1D0;
            s16 unk1D2;
        };
        struct {
            s16 unk1D0_16;
            u16 unk1D2_u16;
        };
    };
    /* 0x1D4 */ union {
        s32 unk1D4_32;
        struct {
            u16 unk1D4;
            s16 unk1D6;
        };
    };
    /* 0x1D8 */ union {
        s32 unk1D8;
        struct {
            s16 unk1D8_16;
            s16 pad_1DA;
        };
    };
    /* 0x1DC */ s32 unk1DC;
    /* 0x1E0 */ union {
        s32 unk1E0;
        s16 unk1E0_16;
    };
    /* 0x1E4 */ s32 unk1E4;
    /* 0x1E8 */ union {
        s32 unk1E8_32;
        struct {
            s16 unk1E8;
            s16 unk1EA;
        };
    };
    /* 0x1EC */ union {
        s32 unk1EC;
        s16 unk1EC_16;
    };
    /* 0x1F0 */ s32 unk1F0;
    /* 0x1F4 */ union {
        s32 unk1F4_32;
        struct {
            s16 unk1F4;
            s16 unk1F6;
        };
    };
    /* 0x1F8 */ union {
        s16 unk1F8;
        struct {
            u8 unk1F8_8;
            u8 unk1F8_hi;
        };
        struct {
            u8 unk1F8_0 : 1;
            u8 unk1F8_1 : 1;
            u8 unk1F8_2 : 1;
            u8 unk1F8_3 : 1;
            u8 unk1F8_4 : 1;
            u8 unk1F8_5 : 1;
            u8 unk1F8_6 : 1;
            u8 unk1F8_7 : 1;
        };
    };
    /* 0x1FA */ union {
        s16 unk1FA;
        struct {
            u8 unk1FA_8;
            u8 unk1FA_hi;
        };
        struct {
            u8 unk1FA_0 : 1;
            u8 unk1FA_1 : 1;
            u8 unk1FA_2 : 1;
            u8 unk1FA_3 : 1;
            u8 unk1FA_4 : 1;
            u8 unk1FA_5 : 1;
            u8 unk1FA_6 : 1;
            u8 unk1FA_7 : 1;
        };
    };
    /* 0x1FC */ s32 unk1FC;
    /* 0x200 */ union {
        s16 unk200;
        u8  unk200_u8;
        struct {
            u8 unk200_0 : 1;
            u8 unk200_1 : 1;
            u8 unk200_2 : 1;
            u8 unk200_3 : 1;
            u8 unk200_4 : 1;
            u8 unk200_5 : 1;
            u8 unk200_6 : 1;
            u8 unk200_7 : 1;
        };
    };
    /* 0x202 */ s16 unk202;
    /* 0x204 */ s32 unk204;
    /* 0x208 */ union {
        s32 unk208_32;
        s16 unk208;
        struct {
            s16 unk208_s16;
            s16 unk20A;
        };
        struct {
            u8  unk208_8;
            u8  unk208_hi;
            u16 unk20A_hi;
        };
        struct {
            u8 unk208_0 : 1;
            u8 unk208_1 : 1;
            u8 unk208_2 : 1;
            u8 unk208_3 : 1;
            u8 unk208_4 : 1;
            u8 unk208_5 : 1;
            u8 unk208_6 : 1;
            u8 unk208_7 : 1;
        };
    };
    /* 0x20C */ union {
        s32 unk20C_32;
        struct {
            s16 unk20C;
        };
    };
    /* 0x210 */ union {
        s32 unk210_32;
        struct {
            s16 unk210;
            s16 unk212;
        };
    };
    /* 0x214 */ s32  unk214;
    /* 0x218 */ u16  unk218;
    /* 0x21A */ char pad_21A[0x2];
    /* 0x21C */ s32  unk21C;
    /* 0x220 */ s32  unk220;
    /* 0x224 */ u16  unk224;
    /* 0x226 */ char pad_226[0x2];
    /* 0x228 */ char pad_228[0x10];
    /* 0x238 */ s32  unk238;
    /* 0x23C */ s32  unk23C;
    /* 0x240 */ s32  unk240;
    /* 0x244 */ s32  unk244;
    /* 0x248 */ s32  unk248;
    /* 0x24C */ s32  unk24C;
    /* 0x250 */ s32  unk250;
    /* 0x254 */ s32  unk254;
    /* 0x258 */ char pad_258[0x4];
    /* 0x25C */ s32  unk25C;
    /* 0x260 */ s16  unk260;
    /* 0x262 */ s16  unk262;
    /* 0x264 */ char pad_264[0x1C];
    /* 0x280 */ s32  unk280;
    /* 0x284 */ s32  unk284;
    /* 0x288 */ s32  unk288;
    /* 0x28C */ void (*unk28C)(void*);
    /* 0x290 */ union {
        u16 unk290;
        s16 unk290_s16;
    };
    /* 0x292 */ u16  unk292;
    /* 0x294 */ s32  unk294;
    /* 0x298 */ s32  unk298;
    /* 0x29C */ s32  unk29C;
    /* 0x2A0 */ char pad_2A0[0x244];
    /* 0x4E4 */ s32  unk4E4;
    /* 0x4E8 */ s32  unk4E8;
    /* 0x4EC */ char pad_4EC[0x28];
    /* 0x514 */ s32  unk514;
    /* 0x518 */ s32  unk518;
    /* 0x51C */ char pad_51C[0x28];
    /* 0x544 */ s32  unk544;
    /* 0x548 */ s32  unk548;
    /* 0x54C */ s32  unk54C;
    /* 0x550 */ char pad_550[0x30];
    /* 0x580 */ s16  unk580;
    /* 0x582 */ char pad_582[0x2];
    /* 0x584 */ char pad_584[0x2];
    /* 0x586 */ u16  unk586;
    /* 0x588 */ u16  unk588;
    /* 0x58A */ char pad_58A[0x6];
};

void func_ov017_021302f0(void*);
s32  func_ov017_02137bd0(TaskPool* pool, Task* task, void* args, s32 stage);

#endif /* TWEWY_BATTLE_ENEMY_BOSS_BOSS03_H */
