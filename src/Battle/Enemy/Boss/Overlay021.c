// Boss06 (USA overlay 21). See docs/ov019-023-decomp.md for validation and matching status.
#include "Battle/Enemy/Boss/Overlay021.h"
#include <nitro/g3.h>
#include <nitro/math.h>

const BattleAnimSeqStep data_ov021_020f72e4[2] = {
    {11, 11},
    -1, 65535
};

const BattleAnimSeqStep data_ov021_020f72ec[2] = {
    {8, 8},
    -1, 65535
};

const BattleAnimSeqStep data_ov021_020f72f4[2] = {
    {4, 4},
    -1, 65535
};

const BattleAnimSeqStep data_ov021_020f72fc[3] = {
    { 9,  9},
    {10, 10},
    -1, 65535
};

const BattleSpriteDesc data_ov021_020f7308 = {data_ov021_020f74d0, data_ov021_020f7428, 0, 0, 0x3B8};

const BattleSpriteDesc data_ov021_020f7318 = {&data_ov021_020f7558, data_ov021_020f7390, 0, 0, 0x16C};

const BattleSpriteDesc data_ov021_020f7328 = {&data_ov021_020f7558, data_ov021_020f7390, 4, 0, 0xE8};

const BattleSpriteDesc data_ov021_020f7338 = {&data_ov021_020f7580, data_ov021_020f7378, 0, 4, 0x58};

const BattleSpriteDesc data_ov021_020f7348 = {&data_ov021_020f7558, data_ov021_020f7390, 2, 0, 0xE8};

const BattleSpriteDesc data_ov021_020f7358 = {&data_ov021_020f7558, data_ov021_020f7390, 3, 0, 0x110};

const BattleSpriteDesc data_ov021_020f7368 = {&data_ov021_020f7558, data_ov021_020f7390, 1, 0, 0x110};

const BattleSpriteAnim data_ov021_020f7378[3] = {
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 2},
};

const BattleSpriteAnim data_ov021_020f7390[19] = {
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 1},
    {1, 3, 2, 1},
    {1, 3, 2, 1},
    {1, 3, 2, 1},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
};

const BattleSpriteAnim data_ov021_020f7428[21] = {
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {4, 6, 5, 0},
    {4, 6, 5, 1},
    {7, 9, 8, 0},
    {7, 9, 8, 1},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 2},
};

const BinIdentifier data_ov021_020f74d0[12] = {
    {0x15, data_ov021_020f7a90},
    {0x15, data_ov021_020f7b08},
    {0x15, data_ov021_020f7ab8},
    {0x15, data_ov021_020f7ae0},
    {0x15, data_ov021_020f7bd0},
    {0x15, data_ov021_020f7bf8},
    {0x15, data_ov021_020f7c20},
    {0x15, data_ov021_020f7c48},
    {0x15, data_ov021_020f7c70},
    {0x15, data_ov021_020f7c98},
    {0x15, data_ov021_020f7cc0},
    {0x15, data_ov021_020f7ba8},
};

const BinIdentifier data_ov021_020f7530 = {0x15, data_ov021_020f79b8};

const BinIdentifier data_ov021_020f7538 = {0x00000015, data_ov021_020f79d8};

const BinIdentifier data_ov021_020f7540 = {0x15, data_ov021_020f79fc};

const BinIdentifier data_ov021_020f7548 = {0x00000015, data_ov021_020f7958};

const BinIdentifier data_ov021_020f7550 = {0x00000015, data_ov021_020f7a20};

const BinIdentifier data_ov021_020f7558 = {0x15, data_ov021_020f7a44};

const BinIdentifier data_ov021_020f7560 = {0x00000015, data_ov021_020f7a68};

const BinIdentifier data_ov021_020f7568 = {0x00000015, data_ov021_020f7978};

const BinIdentifier data_ov021_020f7570 = {0x00000015, data_ov021_020f7998};

const BinIdentifier data_ov021_020f7578 = {0x15, data_ov021_020f7b30};

const BinIdentifier data_ov021_020f7580 = {0x15, data_ov021_020f7b58};

const BinIdentifier data_ov021_020f7588 = {0x00000015, data_ov021_020f7b80};

const BattleAnimSeqStep data_ov021_020f7590[4] = {
    {5, 5},
    {6, 6},
    {7, 7},
    -1, 65535
};

const BattleAnimSeqStep data_ov021_020f75a0[5] = {
    {0, 0},
    {1, 1},
    {2, 2},
    {3, 3},
    -1, 65535
};

const s16 data_ov021_020f75b4[20] = {
    1, 2, 3, 4, 5, 7, 8, 9, 10, 11, 7, 8, 9, 10, 11, 12, 12, 6, 6, 0,
};

const BattleSpriteAnim data_ov021_020f75dc[10] = {
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 2},
    {1, 3, 2, 3},
    {1, 3, 2, 4},
    {1, 3, 2, 5},
    {1, 3, 2, 6},
    {1, 3, 2, 7},
    {1, 3, 2, 8},
    {1, 3, 2, 9},
};

const TaskHandle data_ov021_020f762c = {data_ov021_020f7e4c, func_ov021_020f23a0, 0x3AC};

const TaskStages data_ov021_020f7638 = {
    func_ov021_020f1df8,
    func_ov021_020f2038,
    func_ov021_020f21c4,
    func_ov021_020f2344,
};

const BtlBoss06PartOffsets data_ov021_020f7648 = {
    {
     {-311296, 0, -114688},
     {-32768, 0, -81920},
     {122880, 0, 188416},
     }
};

const u16 data_ov021_020f766c[24] = {
    0x0000, 0x0008, 0x0010, 0x0000, 0x0001, 0x0001, 0x0000, 0x0000, 0xC000, 0xE000, 0x0000, 0x8000,
    0xA000, 0x0002, 0x0001, 0x0000, 0x0004, 0x0003, 0x0001, 0x0002, 0x0002, 0x0002, 0x0002, 0x0000,
};

const TaskHandle data_ov021_020f769c = {data_ov021_020f7f80, func_ov021_020f447c, 0x2CC};

const u32 data_ov021_020f76a8[3] = {
    0x00002000,
    0x00003000,
    0x00003000,
};

const u32 data_ov021_020f76b4[3] = {
    0x00000000,
    0xFFFFFC00,
    0xFFFFFA00,
};

const TaskStages data_ov021_020f76c0 = {
    func_ov021_020f3e10,
    func_ov021_020f41a4,
    func_ov021_020f42d4,
    func_ov021_020f43fc,
};

const BtlBoss06UGStateTable data_ov021_020f76d0 = {
    .steps = {func_ov021_020f2f0c, func_ov021_020f338c, func_ov021_020f35c0, func_ov021_020f37f4},
};

const BattleBgAnimFrame data_ov021_020f76e0[3] = {
    {23,  1,  8},
    {24,  1, 12},
    { 0, -1,  0}
};

const BattleBgAnimFrame data_ov021_020f76f2[3] = {
    {27,  1,  8},
    {28,  1, 12},
    { 0, -1,  0}
};

const BattleBgAnimFrame data_ov021_020f7704[3] = {
    {31,  1,  8},
    {32,  1, 12},
    { 0, -1,  0}
};

const BattleBgAnimFrame data_ov021_020f7716[3] = {
    {21,  1, 16},
    {22,  1,  8},
    { 0, -1,  0}
};

const BattleBgAnimFrame data_ov021_020f7728[3] = {
    {25,  1, 16},
    {26,  1,  8},
    { 0, -1,  0}
};

const BattleBgAnimFrame data_ov021_020f773a[3] = {
    {29,  1, 16},
    {30,  1,  8},
    { 0, -1,  0}
};

const BattleBgAnimFrame data_ov021_020f774c[3] = {
    {33,  1, 16},
    {34,  1,  8},
    { 0, -1,  0}
};

const BattleBgAnimFrame data_ov021_020f775e[3] = {
    {19,  1,  8},
    {20,  1, 12},
    { 0, -1,  0}
};

const VtxXY data_ov021_020f7770[5] = {
    {  0, 44},
    { 20, 24},
    { 20, 24},
    {-20, 24},
    {-20, 24},
};

const BattleBgAnimFrame data_ov021_020f7784[5] = {
    {3,  1, 14},
    {4,  1, 16},
    {5,  1, 20},
    {6,  1, 26},
    {0, -1,  0}
};

const BattleBgAnimFrame data_ov021_020f77a2[5] = {
    { 7,  1, 20},
    { 8,  1, 26},
    { 9,  1, 14},
    {10,  1, 16},
    { 0, -1,  0}
};

const BattleBgAnimFrame data_ov021_020f77c0[5] = {
    {11,  1, 16},
    {12,  1, 20},
    {13,  1, 26},
    {14,  1, 14},
    { 0, -1,  0}
};

const BattleBgAnimFrame data_ov021_020f77de[5] = {
    {15,  1, 26},
    {16,  1, 14},
    {17,  1, 16},
    {18,  1, 20},
    { 0, -1,  0}
};

const BtlVec2 data_ov021_020f77fc[5] = {
    { 786432,  393216},
    { 442368,  655360},
    { 131072,  983040},
    {1392640, 1015808},
    {1114112,  622592},
};

const TaskHandle data_ov021_020f7824 = {data_ov021_020f7f94, func_ov021_020f4d4c, 0xD8};

const TaskStages data_ov021_020f7830 = {
    func_ov021_020f479c,
    func_ov021_020f4c30,
    func_ov021_020f4c94,
    func_ov021_020f4c9c,
};

const BattleAnimLayerFrame data_ov021_020f7840[4] = {
    {2,  1, 22, 0},
    {2,  3, 23, 0},
    {2,  5, 24, 0},
    {0, -1,  0, 0},
};

const BattleAnimLayerFrame data_ov021_020f7860[4] = {
    {2,  2, 22, 0},
    {2,  4, 23, 0},
    {2,  6, 24, 0},
    {0, -1,  0, 0},
};

const TaskHandle data_ov021_020f7880 = {data_ov021_020f7fac, func_ov021_020f5c6c, 0x1C4};

const TaskStages data_ov021_020f788c = {
    func_ov021_020f5460,
    func_ov021_020f5b30,
    func_ov021_020f5b8c,
    func_ov021_020f5b94,
};

const TaskHandle data_ov021_020f789c = {data_ov021_020f7fc4, func_ov021_020f60ac, 0x98};

const TaskStages data_ov021_020f78a8 = {
    func_ov021_020f5de8,
    func_ov021_020f5fc8,
    func_ov021_020f6004,
    func_ov021_020f6098,
};

const TaskHandle data_ov021_020f78b8 = {data_ov021_020f7fdc, func_ov021_020f65dc, 0x88};

const TaskStages data_ov021_020f78c4 = {
    func_ov021_020f6440,
    func_ov021_020f64e8,
    func_ov021_020f6524,
    func_ov021_020f65c8,
};

const u32 data_ov021_020f78d4[2] = {
    0x0000E000,
    0xA0008000,
};

const TaskStages data_ov021_020f78dc = {
    func_ov021_020f6ae8,
    func_ov021_020f6c24,
    func_ov021_020f6cd8,
    func_ov021_020f6d74,
};

const TaskHandle data_ov021_020f78ec = {data_ov021_020f7ff4, func_ov021_020f6dd0, 0x1F0};

const BtlBoss06BackdropDrawParams data_ov021_020f78f8 = {
    {           0x3E00,  0x3DC0},
    {GX_TEXFMT_PLTT256,       1},
    {          0x1C000, 0x18000},
};

const BinIdentifier data_ov021_020f7910[2] = {
    {0x15, data_ov021_020f800c},
    {0x15, data_ov021_020f8020},
};

const BattleSpriteDesc* data_ov021_020f7940[1] = {
    &data_ov021_020f7338,
};

const BattleSpriteDesc* data_ov021_020f7944[5] = {
    &data_ov021_020f7318, &data_ov021_020f7368, &data_ov021_020f7348, &data_ov021_020f7358, &data_ov021_020f7328,
};

char data_ov021_020f7958[32] = "Apl_Mot/Grp_BtlBoss06_RBG.bin";

char data_ov021_020f7978[32] = "Apl_Mot/Grp_BtlBoss06_RGBG.bin";

char data_ov021_020f7998[32] = "Apl_Mot/Grp_BtlBoss06_UGBG.bin";

char data_ov021_020f79b8[32] = "Apl_Mot/Grp_BtlBoss06_RG_PC.bin";

char data_ov021_020f79d8[36] = "Apl_Mot/Grp_BtlBoss06_RG_PAL.bin";

char data_ov021_020f79fc[36] = "Apl_Mot/Grp_BtlBoss06_RG_EFF.bin";

char data_ov021_020f7a20[36] = "Apl_Mot/Grp_BtlBoss06_UBG_00.bin";

char data_ov021_020f7a44[36] = "Apl_Mot/Grp_BtlBoss06_UG_OBJ.bin";

char data_ov021_020f7a68[40] = "Apl_Mot/Grp_BtlBoss06_UG_OBJ_PAL.bin";

char data_ov021_020f7a90[40] = "Apl_Mot/Grp_BtlBoss06_RG_IDLE_01.bin";

char data_ov021_020f7ab8[40] = "Apl_Mot/Grp_BtlBoss06_RG_IDLE_03.bin";

char data_ov021_020f7ae0[40] = "Apl_Mot/Grp_BtlBoss06_RG_IDLE_04.bin";

char data_ov021_020f7b08[40] = "Apl_Mot/Grp_BtlBoss06_RG_IDLE_02.bin";

char data_ov021_020f7b30[40] = "Apl_Mot/Grp_BtlBoss06_UG_EFF1_OBJ.bin";

char data_ov021_020f7b58[40] = "Apl_Mot/Grp_BtlBoss06_UG_EFF2_OBJ.bin";

char data_ov021_020f7b80[40] = "Apl_Mot/Grp_BtlBoss06_UG_EFF3_OBJ.bin";

char data_ov021_020f7ba8[40] = "Apl_Mot/Grp_BtlBoss06_RG_VACUUM_04.bin";

char data_ov021_020f7bd0[40] = "Apl_Mot/Grp_BtlBoss06_RG_ATTACK_01.bin";

char data_ov021_020f7bf8[40] = "Apl_Mot/Grp_BtlBoss06_RG_ATTACK_02.bin";

char data_ov021_020f7c20[40] = "Apl_Mot/Grp_BtlBoss06_RG_ATTACK_03.bin";

char data_ov021_020f7c48[40] = "Apl_Mot/Grp_BtlBoss06_RG_ATTACK_04.bin";

char data_ov021_020f7c70[40] = "Apl_Mot/Grp_BtlBoss06_RG_VACUUM_01.bin";

char data_ov021_020f7c98[40] = "Apl_Mot/Grp_BtlBoss06_RG_VACUUM_02.bin";

char data_ov021_020f7cc0[40] = "Apl_Mot/Grp_BtlBoss06_RG_VACUUM_03.bin";

BtlBoss06Keyframe data_ov021_020f7ce8[2] = {
    { 1, 5, 8},
    {-1, 0, 0},
};

BtlBoss06Keyframe data_ov021_020f7cf4[2] = {
    { 2, 5, 8},
    {-1, 0, 0},
};

BtlBoss06Keyframe data_ov021_020f7d00[2] = {
    { 2, 3, 8},
    {-1, 0, 0},
};

BtlBoss06Keyframe data_ov021_020f7d0c[2] = {
    { 1, 3, 8},
    {-1, 0, 0},
};

BtlBoss06Keyframe data_ov021_020f7d18[2] = {
    { 2, 2, 10},
    {-1, 0,  0},
};

BtlBoss06Keyframe data_ov021_020f7d24[2] = {
    { 8, 2, 4},
    {-1, 0, 0},
};

BtlBoss06Keyframe data_ov021_020f7d30[2] = {
    { 1, 2, 10},
    {-1, 0,  0},
};

BtlBoss06Keyframe data_ov021_020f7d3c[2] = {
    { 8, 6, 3},
    {-1, 0, 0},
};

BtlBoss06Keyframe data_ov021_020f7d48[2] = {
    { 8, 2, 1},
    {-1, 0, 0},
};

BtlBoss06Keyframe data_ov021_020f7d54[3] = {
    { 1, 8, 3},
    { 1, 7, 3},
    {-1, 0, 0},
};

BtlBoss06Keyframe data_ov021_020f7d66[3] = {
    { 1, 8, 6},
    { 1, 7, 6},
    {-1, 0, 0},
};

BtlBoss06Keyframe data_ov021_020f7d78[3] = {
    { 1, 13, 5},
    { 1, 12, 5},
    {-1,  0, 0},
};

BtlBoss06Keyframe data_ov021_020f7d8a[4] = {
    {12, 13, 4},
    { 4,  9, 4},
    { 8,  3, 4},
    {-1,  0, 0},
};

BtlBoss06Keyframe data_ov021_020f7da2[4] = {
    {12, 19, 3},
    { 4, 14, 3},
    { 8,  7, 2},
    {-1,  0, 0},
};

BtlBoss06Keyframe data_ov021_020f7dba[4] = {
    {12, 14, 1},
    { 4,  9, 1},
    { 8,  3, 1},
    {-1,  0, 0},
};

BtlBoss06Keyframe data_ov021_020f7dd2[5] = {
    { 1, -1, 0},
    { 1,  0, 0},
    { 1,  1, 0},
    { 1,  0, 0},
    {-1,  0, 0},
};

BtlBoss06Keyframe data_ov021_020f7df0[5] = {
    {12, -1,  1},
    {17,  2, 10},
    {18, 12,  5},
    {19,  6,  2},
    {-1,  0,  0},
};

BtlBoss06Keyframe data_ov021_020f7e0e[5] = {
    {12, -1, 1},
    {17,  3, 8},
    {18,  7, 6},
    {19,  2, 4},
    {-1,  0, 0},
};

// Five BtlBoss06Keyframe records followed by two alignment bytes in the recovered extent.
// Keep the full backing extent; the script reader stops at the fifth record's duration of -1.
u32 data_ov021_020f7e2c[8] = {
    0xFFFF000C, 0x00110001, 0x00080005, 0x00070012, 0x00130003, 0x00010002, 0x0000FFFF, 0x00000000,
};

char data_ov021_020f7e4c[20] = "Tsk_BtlBoss06_RG";

u16 data_ov021_020f7e60[6] = {0, 0, 0x3140, 0x1480, 0x47E0, 0};

const BattleBgAnimFrame* data_ov021_020f7e6c[5] = {
    NULL, data_ov021_020f775e, data_ov021_020f76e0, data_ov021_020f76f2, data_ov021_020f7704,
};

const BattleBgAnimFrame* data_ov021_020f7e80[5] = {
    NULL, data_ov021_020f7716, data_ov021_020f7728, data_ov021_020f773a, data_ov021_020f774c,
};

const BattleBgAnimFrame* data_ov021_020f7e94[5] = {
    NULL, data_ov021_020f7784, data_ov021_020f77a2, data_ov021_020f77c0, data_ov021_020f77de,
};

BattleShakeStep data_ov021_020f7ea8[3] = {
    { 8, 0,  41472, 20480},
    {11, 0, -14520, -5958},
    {-1, 0,      0,     0},
};

BattleShakeStep data_ov021_020f7ecc[4] = {
    {10, 0, -4506, -6144},
    {10, 0, -6963, -5325},
    {12, 0, -4792,  1368},
    {-1, 0,     0,     0},
};

BattleShakeStep data_ov021_020f7efc[11] = {
    { 1, 0,   16384,   77824},
    {10, 0,       0,       0},
    { 1, 0,  -98304,   61440},
    {12, 0,       0,       0},
    { 1, 0,   73728,  237568},
    {18, 0,       0,       0},
    { 1, 0,  159744,  -90112},
    { 8, 0,       0,       0},
    { 1, 0, -135168, -163840},
    { 9, 0,       0,       0},
    {-1, 0,       0,       0},
};

char data_ov021_020f7f80[20] = "Tsk_BtlBoss06_UG";

char data_ov021_020f7f94[24] = "Tsk_BtlFieldBoss06_RG";

char data_ov021_020f7fac[24] = "Tsk_BtlFieldBoss06_UG";

char data_ov021_020f7fc4[24] = "Tsk_BtlBoss06_ShotUG";

char data_ov021_020f7fdc[24] = "Tsk_BtlBoss06_SwordBom";

char data_ov021_020f7ff4[24] = "Tsk_BtlBoss06_BindShot";

char data_ov021_020f800c[20] = "Apl_Mot/b_fix.nsbtx";

char data_ov021_020f8020[32] = "Apl_Mot/b_fix_a.nsbtx";

u8                       data_ov021_020f8040[4]; // bind-shot mode (halfword); retail gives each object four bytes
u8                       data_ov021_020f8044[4]; // UG pattern-sequence step (halfword)
BtlBoss06RGContext       data_ov021_020f8048;
BtlBoss06SharedState     data_ov021_020f8050;
BtlFieldBoss06UG*        data_ov021_020f8064;
u16                      data_ov021_020f8068[32];
BtlBoss06BackdropPalette data_ov021_020f80a8;

// Nonmatching: Recovered C; instruction matching remains.
s8 func_ov021_020f1080(void) {
    s16 var_r0;
    s16 var_r0_2;
    s16 var_r0_3;
    s16 var_r2;
    s16 var_r3;
    s32 temp_z;
    s8  temp_r0;
    s8  temp_r1;

    temp_r1 = data_ov021_020f8048.boss->unk_397;
    if (temp_r1 == 0) {
        return -1;
    }
    temp_r0 = data_ov021_020f8048.boss->unk_399;
    if (temp_r0 != -1) {
        return temp_r0;
    }
    var_r0_2 = 0;
loop_5:
    if (((temp_r1 >> var_r0_2) & 1) && ((((s8)data_ov021_020f8048.boss->unk_398 >> var_r0_2) & 1) != 1)) {
        return (s8)var_r0_2;
    }
    var_r0_2 += 1;
    if ((s32)var_r0_2 >= 3) {
        var_r0_3 = 0;
        var_r3   = 0;
        do {
            temp_z = ((temp_r1 >> var_r3) & 1) == 0;
            var_r3 += 1;
            if (!temp_z) {
                var_r0_3 += 1;
            }
        } while ((s32)var_r3 < 3);
        var_r2 = (s16)RNG_Next((u32)var_r0_3);
        var_r0 = 0;
    loop_14:
        if (((s8)data_ov021_020f8048.boss->unk_397 >> var_r0) & 1) {
            if (var_r2 == 0) {
                return (s8)var_r0;
            }
            var_r2 -= 1;
            goto block_18;
        }
    block_18:
        var_r0 += 1;
        if ((s32)var_r0 >= 3) {
            return (s8)var_r0;
        }
        goto loop_14;
    }
    goto loop_5;
}

// Nonmatching: Recovered C; instruction matching remains.
s16 func_ov021_020f1174(void) {
    s32 var_r1;
    s8  temp_r2;

    temp_r2 = data_ov021_020f8048.boss->unk_396;
    if (temp_r2 == 0) {
        return 0xFF;
    }
    var_r1 = 0;
loop_3:
    if (!((temp_r2 >> var_r1) & 1)) {
        var_r1 += 1;
        if (var_r1 < 3) {
            goto loop_3;
        }
    }
    return (s16)var_r1;
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov021_020f11bc(s16 part, s32* x, s32* y, s32* z) {
    BtlBoss06PartOffsets table = data_ov021_020f7648;
    BtlBoss06RG*         boss  = data_ov021_020f8048.boss;

    if (!((boss->unk_396 >> part) & 1)) {
        return;
    }
    *x = boss->actor.position.x + table.offsets[part].x;
    *y = boss->actor.position.y + table.offsets[part].y;
    *z = boss->actor.position.z + table.offsets[part].z;
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov021_020f1268(s32 arg0) {
    data_ov021_020f8048.boss->unk_396 = (s8)(data_ov021_020f8048.boss->unk_396 | (1 << arg0));
    data_ov021_020f8048.boss->unk_399 = -1;
    switch (arg0) {
        case 0:
            BtlSprite_SetAnimFromTable(&data_ov021_020f8048.boss->sprite_230[0], 0xDU, 0);
            data_ov021_020f8048.boss->unk_382 = 1;
            break;
        case 1:
            BtlSprite_SetAnimFromTable(&data_ov021_020f8048.boss->sprite_230[1], 0xFU, 0);
            data_ov021_020f8048.boss->unk_382 = 1;
            break;
        case 2:
            BtlSprite_SetAnimFromTable(&data_ov021_020f8048.boss->sprite_230[2], 0x11U, 0);
            data_ov021_020f8048.boss->unk_382 = 1;
            break;
    }
    data_ov021_020f8048.boss->unk_39A = 0;
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov021_020f134c(void) {
    BtlSprite_SetAnimFromTable(&data_ov021_020f8048.boss->sprite_230[0], 0xCU, 0);
    BtlSprite_SetAnimFromTable(&data_ov021_020f8048.boss->sprite_230[1], 0xEU, 0);
    BtlSprite_SetAnimFromTable(&data_ov021_020f8048.boss->sprite_230[2], 0x10U, 0);
    data_ov021_020f8048.boss->unk_396 = 0;
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov021_020f13b0(void) {
    BtlSprite_SetAnimFromTable(&data_ov021_020f8048.boss->sprite_230[0], 0xCU, 0);
    BtlSprite_SetAnimFromTable(&data_ov021_020f8048.boss->sprite_230[1], 0xEU, 0);
    BtlSprite_SetAnimFromTable(&data_ov021_020f8048.boss->sprite_230[2], 0x10U, 0);
    data_ov021_020f8048.boss->unk_398 = (s8)(data_ov021_020f8048.boss->unk_398 | data_ov021_020f8048.boss->unk_396);
    data_ov021_020f8048.boss->unk_396 = 0;
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov021_020f142c(s8 arg0) {
    if (arg0 == -1) {
        return;
    }
    data_ov021_020f8048.boss->unk_397 = (s8)(data_ov021_020f8048.boss->unk_397 | (1 << arg0));
    data_ov021_020f8048.boss->unk_399 = arg0;
    data_ov021_020f8048.boss->unk_394 = 0x4B0;
}

void func_ov021_020f1474(BtlBoss06RG* rg, void (*arg1)(BtlBoss06RG*)) {
    BtlEnmAi_ResetState((void*)rg);
    rg->unk_390 = arg1;
    rg->unk_38C = 0;
    rg->unk_384 = 0;
}

void func_ov021_020f1498(BtlBoss06KeyframeAnim* anim, const BtlBoss06Keyframe* frames) {
    anim->frames = frames;
    anim->timer  = 0;
    anim->index  = 0;
    anim->x      = frames->x;
    anim->y      = frames->y;
}

void func_ov021_020f14bc(BtlBoss06KeyframeAnim* anim) {
    const BtlBoss06Keyframe* frames = anim->frames;
    const BtlBoss06Keyframe* frame;

    if (frames == NULL) {
        return;
    }
    frame   = &frames[anim->index];
    anim->x = frame->x;
    anim->y = frame->y;
    if (frame->duration == -1) {
        return;
    }
    anim->timer++;
    if (anim->timer <= frame->duration) {
        return;
    }
    anim->timer = 0;
    anim->index++;
    if (frame[1].duration == -1) {
        anim->index = 0;
    }
}

void func_ov021_020f1540(BtlBoss06KeyframeAnim* anim, s16* x, s16* y) {
    if (anim->frames == NULL) {
        return;
    }
    *x += anim->x;
    *y += anim->y;
}

void func_ov021_020f1570(BtlBoss06KeyframeAnim* anim) {
    anim->x      = 0;
    anim->y      = 0;
    anim->frames = NULL;
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov021_020f1584(BtlBoss06RG* rg) {
    s32 screenX;
    s32 screenY;
    s32 screenZ;
    s16 temp_r0;
    s8  temp_r0_2;

    temp_r0 = func_ov021_020f1174();
    if (temp_r0 != 0xFF) {
        if (rg->unk_39A == 0) {
            func_ov021_020f11bc(temp_r0, &screenX, &screenY, &screenZ);
            BtlEnmMgr_PlaySe(1, 0x325, screenX);
            rg->unk_39A = 0x44;
        }
        rg->unk_39A = (s16)(rg->unk_39A - 1);
        return;
    }
    temp_r0_2 = func_ov021_020f1080();
    if (temp_r0_2 == -1) {
        return;
    }
    rg->unk_394 = (s16)(rg->unk_394 + 1);
    if ((s32)(rg->unk_394) < 0x4B0) {
        return;
    }
    rg->unk_394 = 0;
    func_ov021_020f1268((s32)temp_r0_2);
}

void func_ov021_020f1634(BtlBoss06RG* rg) {
    if (gBoss06PatternStep != 8) {
        return;
    }
    if (rg->unk_390 == func_ov021_020f1d5c) {
        return;
    }
    func_ov021_020f1474((void*)rg, func_ov021_020f1d5c);
    func_ov021_020f134c();
    rg->unk_397 = 0;
}

void func_ov021_020f1678(BtlBoss06RG* rg) {
    if (gBattle->state != 2) {
        return;
    }
    func_ov021_020f1474((void*)rg, func_ov021_020f1bd8);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov021_020f16a8(BtlBoss06RG* rg) {
    Vec position;

    switch (rg->unk_38C) {
        default:
            return;
        case 0:
            BtlEnmAnim_SeqRestart((void*)rg, &data_ov021_020f7308, &rg->spriteSequence, data_ov021_020f72f4, 1U);
            func_ov021_020f1498(&rg->offsetAnims[3], data_ov021_020f7dd2);
            func_ov021_020f1498(&rg->offsetAnims[0], data_ov021_020f7d00);
            func_ov021_020f1498(&rg->offsetAnims[1], data_ov021_020f7cf4);
            func_ov021_020f1498(&rg->offsetAnims[2], data_ov021_020f7d18);
            BtlSprite_LoadFromTable(1, (void*)&rg->sprite_1C0, &data_ov021_020f7540, data_ov021_020f7428, 0x13U, 4U, 0x19U);
            rg->unk_3A4 = 1;
            BtlEnmMgr_PlaySe(1, 0x31B, rg->actor.position.x);
            data_ov021_020f8048.counter = 0;
            rg->unk_38C                 = (u32)(rg->unk_38C + 1);
            return;
        case 1:
            data_ov021_020f8048.counter += 1;
            if ((u32)data_ov021_020f8048.counter >= 6U) {
                BtlEnmMgr_PlaySe(1, 0x31B, rg->actor.position.x);
                data_ov021_020f8048.counter = 0;
            }
            if ((s32)(rg->unk_384) >= 0x5A) {
                BtlSprite_SetAnimFromTable((void*)&rg->sprite_1C0, 0x14U, 0);
                BtlEnmMgr_PlaySe(1, 0x31C, rg->actor.position.x);
                data_ov021_020f8048.counter = 0;
                rg->unk_38C                 = (u32)(rg->unk_38C + 1);
            }
            rg->unk_384 = (s32)(rg->unk_384 + 1);
            return;
        case 2:
            data_ov021_020f8048.counter += 1;
            if ((u32)data_ov021_020f8048.counter >= 0xCU) {
                BtlEnmMgr_PlaySe(1, 0x31C, rg->actor.position.x);
                data_ov021_020f8048.counter = 0;
            }
            if ((s32)(rg->unk_384) >= 0xB4) {
                BtlSprite_Release((void*)&rg->sprite_1C0);
                rg->unk_3A4 = 0;
                BtlEnmAnim_SeqRestart((void*)rg, &data_ov021_020f7308, &rg->spriteSequence, data_ov021_020f7590, 1U);
                func_ov021_020f1570(&rg->offsetAnims[3]);
                func_ov021_020f1498(&rg->offsetAnims[0], data_ov021_020f7d8a);
                func_ov021_020f1498(&rg->offsetAnims[1], data_ov021_020f7dba);
                func_ov021_020f1498(&rg->offsetAnims[2], data_ov021_020f7da2);
                position.x = rg->actor.position.x;
                position.y = rg->actor.position.y;
                position.z = rg->actor.position.z;
                EasyTask_CreateTask((void*)&gBattle->mainPool, (void*)&data_ov021_020f78b8, NULL, 0, NULL, &position);
                BtlEnmMgr_PlaySe(1, 0x31D, rg->actor.position.x);
                BtlEnmAi_PlaySe((void*)rg, 0x4DB);
                rg->unk_38C = (u32)(rg->unk_38C + 1);
            }
            rg->unk_384 = (s32)(rg->unk_384 + 1);
            return;
        case 3:
            if (BtlEnmAnim_SeqIsFinished(&rg->spriteSequence) == 0) {
                return;
            }
            func_ov021_020f1474((void*)rg, func_ov021_020f1bd8);
            return;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov021_020f198c(BtlBoss06RG* rg) {
    s16 temp_r5;

    rg->unk_384 = (s32)(rg->unk_384 + 1);
    switch (rg->unk_38C) {
        default:
            return;
        case 0:
            BtlEnmMgr_PlaySe(1, 0x32B, rg->actor.position.x);
            BtlEnmAnim_SeqRestart((void*)rg, &data_ov021_020f7308, &rg->spriteSequence, data_ov021_020f72ec, 1U);
            func_ov021_020f1498(&rg->offsetAnims[0], data_ov021_020f7d0c);
            func_ov021_020f1498(&rg->offsetAnims[1], data_ov021_020f7ce8);
            func_ov021_020f1498(&rg->offsetAnims[2], data_ov021_020f7d30);
            rg->unk_38C = (u32)(rg->unk_38C + 1);
            return;
        case 1:
            if (BtlEnmAnim_SeqIsFinished(&rg->spriteSequence) == 0) {
                return;
            }
            BtlEnmAnim_SeqRestart((void*)rg, &data_ov021_020f7308, &rg->spriteSequence, data_ov021_020f72fc, 0U);
            func_ov021_020f1498(&rg->offsetAnims[0], data_ov021_020f7d66);
            func_ov021_020f1498(&rg->offsetAnims[1], data_ov021_020f7d54);
            func_ov021_020f1498(&rg->offsetAnims[2], data_ov021_020f7d78);
            rg->unk_38C = (u32)(rg->unk_38C + 1);
            return;
        case 2:
            if ((s32)(rg->unk_384) <= 0x34) {
                return;
            }
            BtlEnmAnim_SeqRestart((void*)rg, &data_ov021_020f7308, &rg->spriteSequence, data_ov021_020f72e4, 1U);
            func_ov021_020f1498(&rg->offsetAnims[0], data_ov021_020f7d24);
            func_ov021_020f1498(&rg->offsetAnims[1], data_ov021_020f7d48);
            func_ov021_020f1498(&rg->offsetAnims[2], data_ov021_020f7d3c);
            rg->unk_38C = (u32)(rg->unk_38C + 1);
            return;
        case 3:
            if (BtlEnmAnim_SeqIsFinished(&rg->spriteSequence) == 0) {
                return;
            }
            func_ov021_020f1474((void*)rg, func_ov021_020f1bd8);
            rg->unk_380 = 0;
            if (func_ov021_020f1174() == 0xFF) {
                return;
            }
            func_ov021_020f134c();
            BtlSprite_SetAnimFromTable((void*)&rg->sprite_230[0], 0xCU, 0);
            BtlSprite_SetAnimFromTable((void*)&rg->sprite_230[1], 0xEU, 0);
            BtlSprite_SetAnimFromTable((void*)&rg->sprite_230[2], 0x10U, 0);
            temp_r5 = ((rg->actor.maxHp * 0xA) / 100);
            BtlMgr_AddUnitHp(1, (void*)rg, temp_r5);
            BtlPop_Num_Spawn(1, (s32)temp_r5, (void*)rg, 1);
            BtlEnmMgr_PlaySe(1, 0x32C, rg->actor.position.x);
            return;
    }
}

void func_ov021_020f1bd8(BtlBoss06RG* rg) {
    s32 temp_r1;

    if (rg->unk_384 == 0) {
        BtlEnmAnim_SeqRestart((void*)rg, &data_ov021_020f7308, &rg->spriteSequence, data_ov021_020f75a0, 0U);
        func_ov021_020f1498(&rg->offsetAnims[0], data_ov021_020f7e0e);
        func_ov021_020f1498(&rg->offsetAnims[1], (const BtlBoss06Keyframe*)data_ov021_020f7e2c);
        func_ov021_020f1498(&rg->offsetAnims[2], data_ov021_020f7df0);
        rg->unk_388 = (s32)BtlEnmAi_RollIdleTime((void*)rg);
    }
    temp_r1     = rg->unk_384 + 1;
    rg->unk_384 = temp_r1;
    if (temp_r1 >= (s32)(rg->unk_388)) {
        if (BtlEnmAi_RollAttack((void*)rg) != 0) {
            func_ov021_020f1474((void*)rg, func_ov021_020f16a8);
        } else {
            rg->unk_388 = (s32)BtlEnmAi_RollIdleTime((void*)rg);
            rg->unk_384 = 1;
        }
    }
    if (rg->unk_396 != 0) {
        rg->unk_380 = (s16)(rg->unk_380 + 1);
        if ((s32)(rg->unk_380) <= 0x258) {
            return;
        }
        func_ov021_020f1474((void*)rg, func_ov021_020f198c);
        return;
    }
    rg->unk_380 = 0;
}

void func_ov021_020f1cf0(BtlBoss06RG* rg) {
    func_ov021_020f1474((void*)rg, func_ov021_020f1bd8);
}

void func_ov021_020f1d04(void) {}

void func_ov021_020f1d08(BtlBoss06RG* rg) {
    if (rg->unk_3A4 != 0) {
        BtlSprite_Release((void*)&rg->sprite_1C0);
        rg->unk_3A4 = 0;
    }
    if (gBattle->flags & 2) {
        return;
    }
    func_ov021_020f1474((void*)rg, func_ov021_020f1bd8);
}

void func_ov021_020f1d5c(BtlBoss06RG* rg) {
    if (rg->unk_384 != 0) {
        return;
    }
    BtlEnmAnim_SeqRestart((void*)rg, &data_ov021_020f7308, &rg->spriteSequence, data_ov021_020f75a0, 0U);
    func_ov021_020f1498(&rg->offsetAnims[0], data_ov021_020f7e0e);
    func_ov021_020f1498(&rg->offsetAnims[1], (const BtlBoss06Keyframe*)data_ov021_020f7e2c);
    func_ov021_020f1498(&rg->offsetAnims[2], data_ov021_020f7df0);
    if (rg->unk_3A4 != 0) {
        BtlSprite_Release((void*)&rg->sprite_1C0);
        rg->unk_3A4 = 0;
    }
    rg->unk_384 = (s32)(rg->unk_384 + 1);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov021_020f1df8(TaskPool* pool, Task* task, void* args) {
    Data*        var_r0;
    s32          temp_r1_2;
    s32          temp_r1_4;
    void*        temp_r1_5;
    BtlBoss06RG* rg;

    rg = task->data;
    MI_CpuSet((void*)rg, 0U, 0x3ACU);
    data_ov021_020f8048.boss = rg;
    BtlEnmMgr_InitActor((void*)rg, (void*)args);
    BtlEnmMgr_GetSpriteDesc((void*)rg);
    rg->unk_3A8          = 1;
    rg->unk_3A4          = 0;
    rg->unk_396          = 0;
    rg->unk_399          = -1;
    rg->unk_397          = 0;
    rg->unk_398          = 0;
    rg->unk_394          = 0;
    rg->unk_380          = 0;
    *(s16*)&rg->unk_382  = 0;
    temp_r1_2            = (gBattle->stages[1].width / 2);
    rg->actor.position.x = temp_r1_2;
    rg->homeX            = temp_r1_2;
    temp_r1_4            = ((gBattle->stages[1].height / 2)) + 0x80000;
    rg->actor.position.y = temp_r1_4;
    rg->homeY            = temp_r1_4;
    rg->actor.position.z = -0x3B000;
    rg->homeZ            = -0x3B000;
    if (BinMgr_FindById((s32)((u8*)((const u8*)&data_ov021_020f7538))) == NULL) {
        var_r0 = DatMgr_LoadRawData(2, NULL, 0, &data_ov021_020f7538);
    } else {
        var_r0 = DatMgr_LoadUncompressedBin(2, &data_ov021_020f7538);
    }
    rg->unk_39C = var_r0;
    rg->unk_3A0 = Data_GetPackEntryData(var_r0, 1);
    BtlEnmAnim_SeqStart(1, (void*)rg, &data_ov021_020f7308, &rg->spriteSequence, data_ov021_020f75a0, (void*)rg->unk_3A0, 2U,
                        0U);
    BtlSprite_LoadFromTable(1, (void*)&rg->sprite_230[0], &data_ov021_020f7530, data_ov021_020f7428, 0xCU, 0xAU, 0x14U);
    BtlSprite_LoadFromTable(1, (void*)&rg->sprite_230[1], &data_ov021_020f7530, data_ov021_020f7428, 0xEU, 0xBU, 0x10U);
    BtlSprite_LoadFromTable(1, (void*)&rg->sprite_230[2], &data_ov021_020f7530, data_ov021_020f7428, 0x10U, 0xCU, 0x10U);
    func_ov021_020f1570(&rg->offsetAnims[3]);
    func_ov021_020f1498(&rg->offsetAnims[0], data_ov021_020f7e0e);
    func_ov021_020f1498(&rg->offsetAnims[1], (const BtlBoss06Keyframe*)data_ov021_020f7e2c);
    func_ov021_020f1498(&rg->offsetAnims[2], data_ov021_020f7df0);
    func_ov021_020f1474((void*)((BattleActor*)rg), func_ov021_020f1678);
    rg->actor.flags |= 0x08000010;
    return 1;
}

s32 func_ov021_020f2038(TaskPool* pool, Task* task, void* args) {
    BtlBoss06RGCallback temp_r1_2;
    u16                 temp_r1;
    BtlBoss06RG*        rg;

    rg = task->data;
    switch ((u32)CombatActor_PopPendingCommand((void*)&rg->actor)) {
        case 0:
        case 2:
        case 4:
        case 5:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
            break;
        default:
            break;
        case 1:
            func_ov021_020f1474((void*)&rg->actor, func_ov021_020f1cf0);
            break;
        case 3:
            temp_r1 = rg->flags18C;
            if (temp_r1 & 0x10) {
                rg->flags18C = (u16)(temp_r1 | 0x20);
            } else {
                func_ov021_020f1474((void*)&rg->actor, (void (*)(BtlBoss06RG*))func_ov021_020f1d04);
            }
            break;
        case 6:
            func_ov021_020f1474((void*)&rg->actor, func_ov021_020f1d08);
            break;
    }
    func_ov021_020f1634((void*)&rg->actor);
    func_ov021_020f1584((void*)&rg->actor);
    switch (rg->unk_382) {
        case 1:
            EasyFade_FadeBothDisplays(FADER_SMOOTH, 0x10, 0x1000);
            rg->unk_382 = 2U;
            break;
        case 2:
            EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x1000);
            rg->unk_382 = 0U;
            break;
    }
    temp_r1_2 = rg->unk_390;
    if (temp_r1_2 != NULL) {
        temp_r1_2(rg);
    }
    BtlEnmAnim_SeqUpdate((void*)rg, &data_ov021_020f7308, &rg->spriteSequence);
    BtlSprite_Update((void*)&rg->sprite);
    BtlSprite_Update((void*)&rg->sprite_230[0]);
    BtlSprite_Update((void*)&rg->sprite_230[1]);
    BtlSprite_Update((void*)&rg->sprite_230[2]);
    func_ov021_020f14bc(&rg->offsetAnims[3]);
    func_ov021_020f14bc(&rg->offsetAnims[0]);
    func_ov021_020f14bc(&rg->offsetAnims[1]);
    func_ov021_020f14bc(&rg->offsetAnims[2]);
    if (rg->unk_3A4 != 0) {
        BtlSprite_Update((void*)&rg->sprite_1C0);
    }
    return (rg->unk_3A8);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov021_020f21c4(TaskPool* pool, Task* task, void* args) {
    s16          baseX;
    s16          baseY;
    s16          offsetPos[2];
    BtlBoss06RG* rg;

    rg    = task->data;
    baseX = (s16)BtlStage_ToScreenX(1, rg->actor.position.x);
    baseY = (s16)BtlStage_ToScreenY(1, rg->actor.position.y, rg->actor.position.z);
    func_ov021_020f1540(&rg->offsetAnims[3], &baseX, &baseY);
    BtlSprite_SetPosition((void*)&rg->sprite, (s32)baseX, (s32)baseY);
    BtlSprite_SetSortKey((void*)&rg->sprite, rg->actor.position.y + 2);
    BtlSprite_Render((void*)&rg->sprite);
    offsetPos[0] = baseX;
    offsetPos[1] = baseY;
    func_ov021_020f1540(&rg->offsetAnims[0], &offsetPos[0], &offsetPos[1]);
    BtlSprite_SetPosition((void*)&rg->sprite_230[0], (s32)offsetPos[0], (s32)offsetPos[1]);
    BtlSprite_SetSortKey((void*)&rg->sprite_230[0], rg->actor.position.y + 3);
    BtlSprite_Render((void*)&rg->sprite_230[0]);
    offsetPos[0] = baseX;
    offsetPos[1] = baseY;
    func_ov021_020f1540(&rg->offsetAnims[1], &offsetPos[0], &offsetPos[1]);
    BtlSprite_SetPosition((void*)&rg->sprite_230[1], (s32)offsetPos[0], (s32)offsetPos[1]);
    BtlSprite_SetSortKey((void*)&rg->sprite_230[1], rg->actor.position.y + 1);
    BtlSprite_Render((void*)&rg->sprite_230[1]);
    offsetPos[0] = baseX;
    offsetPos[1] = baseY;
    func_ov021_020f1540(&rg->offsetAnims[2], &offsetPos[0], &offsetPos[1]);
    BtlSprite_SetPosition((void*)&rg->sprite_230[2], (s32)offsetPos[0], (s32)offsetPos[1]);
    BtlSprite_SetSortKey((void*)&rg->sprite_230[2], rg->actor.position.y + 3);
    BtlSprite_Render((void*)&rg->sprite_230[2]);
    if (rg->unk_3A4 != 0) {
        BtlSprite_SetPosition((void*)&rg->sprite_1C0, (s32)baseX, (s32)baseY);
        BtlSprite_SetSortKey((void*)&rg->sprite_1C0, rg->actor.position.y + 1);
        BtlSprite_Render((void*)&rg->sprite_1C0);
    }
    return 1;
}

s32 func_ov021_020f2344(TaskPool* pool, Task* task, void* args) {
    BtlBoss06RG* rg;

    rg = task->data;
    if (rg->unk_3A4 != 0) {
        BtlSprite_Release((void*)(&rg->sprite_1C0));
    }
    BtlEnmAi_RemoveFromSubList((void*)rg);
    BtlEnmAi_ResetPalette((void*)rg);
    BtlSprite_Release((void*)(&rg->sprite));
    BtlSprite_Release((void*)(&rg->sprite_230[0]));
    BtlSprite_Release((void*)(&rg->sprite_230[1]));
    BtlSprite_Release((void*)(&rg->sprite_230[2]));
    DatMgr_ReleaseData((void*)(rg->unk_39C));
    return 1;
}

s32 func_ov021_020f23a0(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov021_020f7638;
    return stages.iter[arg3](pool, task, arg2);
}

void func_ov021_020f23e8(void) {
    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 0, 1, 0, 0x4004);
    Display_InitMainBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 2, 1, 1, 0x4204);
    Display_InitMainBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 4, 3, 1, 0x440C);
    g_DisplaySettings.engineState[0].bgSettings[1].priority = 2;
    g_DisplaySettings.engineState[0].bgSettings[2].priority = 2;
    g_DisplaySettings.engineState[0].bgSettings[3].priority = 3;
    g_DisplaySettings.controls[0].layers |= 0xE;
    g_DisplaySettings.engineState[0].windowOutside        = 0x1F;
    g_DisplaySettings.engineState[0].windowOutsideEffects = 0;
    Display_Commit();
}

void func_ov021_020f24e0(BtlBoss06UG* ug, void (*arg1)(BtlBoss06UG*)) {
    BtlEnmAi_ResetState((void*)ug);
    ug->unk_2B8 = arg1;
    ug->unk_2B4 = 0;
    ug->unk_2AC = 0;
}

void func_ov021_020f2504(BtlBoss06UG* ug, s32 arg1) {
    BtlBoss06UGStateTable table = data_ov021_020f76d0;

    func_ov021_020f24e0(ug, table.steps[arg1]);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov021_020f253c(BtlBoss06UG* ug) {
    switch (gBoss06PatternStep) {
        default:
            return;
        case 0:
            if ((s32)(ug->unk_2A8) >= 0x53FC) {
                return;
            }
            BtlActSp00_SpawnCutInOnly(&gBattle->specialPool, 0);
            gBoss06PatternStep += 1;
            return;
        case 1:
            if (BtlEnmMgr_IsSpecialActive() != 0) {
                return;
            }
            func_ov021_020f142c(0);
            gBoss06PatternStep += 1;
            data_ov021_020f8050.patternIndex += 1;
            return;
        case 2:
            if ((s32)(ug->unk_2A8) >= 0x4650) {
                return;
            }
            BtlActSp00_SpawnCutInOnly(&gBattle->specialPool, 2);
            gBoss06PatternStep += 1;
            return;
        case 3:
            if (BtlEnmMgr_IsSpecialActive() != 0) {
                return;
            }
            func_ov021_020f142c(2);
            gBoss06PatternStep += 1;
            data_ov021_020f8050.patternIndex += 1;
            return;
        case 4:
            BtlEnmAi_PlaySe((void*)ug, 0x4DC);
            gBoss06PatternStep += 1;
            return;
        case 5:
            if ((s32)(ug->unk_2A8) >= 0x2EE0) {
                return;
            }
            BtlActSp00_SpawnCutInOnly(&gBattle->specialPool, 1);
            gBoss06PatternStep += 1;
            return;
        case 6:
            if (BtlEnmMgr_IsSpecialActive() != 0) {
                return;
            }
            func_ov021_020f142c(1);
            gBoss06PatternStep += 1;
            data_ov021_020f8050.patternIndex += 1;
            return;
        case 7:
            if ((s32)(ug->unk_2A8) > 0) {
                return;
            }
            if ((s32)gBattle->bossHp > 0) {
                return;
            }
            gBattle->flags |= 4;
            gBoss06PatternStep += 1;
            return;
        case 8:
            if (ug->unk_2B8 == func_ov021_020f39cc) {
                return;
            }
            func_ov021_020f24e0((void*)ug, func_ov021_020f39cc);
            return;
        case 9:
            if (ug->unk_2B8 == func_ov021_020f3d30) {
                return;
            }
            func_ov021_020f24e0((void*)ug, func_ov021_020f3d30);
            return;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov021_020f278c(BtlBoss06UG* ug, s32 arg1, s32 arg2) {
    BattleSpriteDesc* temp_r4;

    temp_r4 = BtlEnmMgr_GetSpriteDesc((void*)ug);
    BtlSprite_Release((void*)&ug->sprite);
    BtlEnmMgr_LoadSprite(0, (void*)&ug->sprite, temp_r4->iden, (const u8*)temp_r4->table, (u16)arg1, 0U,
                         (u16)(s32)(temp_r4->charTiles), 0, 2U, (s16)(s32)data_ov021_020f75b4[arg1]);
    Sprite_ChangePalette((void*)&ug->sprite, 0, (void*)ug->unk_23C, 5U, 1U);
    ug->sprite.basePaletteSource = ug->sprite.sprite.unk3C;
    ug->sprite.basePalette       = ug->sprite.sprite.paletteData;
    if (arg2 & 1) {
        ug->sprite.sprite.animationMode = 2;
    } else {
        ug->sprite.sprite.animationMode = 1;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov021_020f2840(BtlBoss06UG* ug, s32 arg1, s32 arg2) {
    BtlSprite_LoadFromTable(2, (void*)&ug->sprite_1D0, &data_ov021_020f7578, data_ov021_020f75dc, (u16)arg1, 4U, 0x28U);
    if (arg2 & 1) {
        ug->sprite_1D0.sprite.animationMode = 2;
    } else {
        ug->sprite_1D0.sprite.animationMode = 1;
    }
}

void func_ov021_020f28a4(BtlBoss06UG* ug, s32 arg1, s32 arg2) {
    BtlSprite_Release((void*)&ug->sprite_1D0);
    func_ov021_020f2840((void*)ug, arg1, arg2);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov021_020f28d0(BtlBoss06UG* ug) {
    s32          var_ip;
    s32          var_r0;
    s32          var_r2;
    BattleActor* temp_r3;

    temp_r3 = gBattle->player;
    var_ip  = 2;
    var_r2  = temp_r3->position.x - ug->actor.position.x;
    if (var_r2 < 0) {
        var_r2 = 0 - var_r2;
    }
    var_r0 = temp_r3->position.y - ug->actor.position.y;
    if (var_r2 <= 0x2C000) {
        if (var_r0 < 0) {
            var_r0 = 0 - var_r0;
        }
        if (var_r0 <= 0x80000) {
            var_ip = 1;
        } else {
            var_ip = 0;
        }
    }
    return var_ip;
}

s32 func_ov021_020f2928(BtlBoss06UG* ug) {
    s32          var_r0;
    s32          var_r4;
    BattleActor* temp_r0;

    temp_r0 = gBattle->player;
    var_r4  = 2;
    var_r0  = (temp_r0->position.x - ug->actor.position.x) - (temp_r0->position.y - ug->actor.position.y);
    if (var_r0 < 0) {
        var_r0 = 0 - var_r0;
    }
    if (var_r0 <= 0x2C000) {
        var_r4 = 0;
    } else if ((data_ov021_020f8050.bindShotCount == 0) && (gBoss06BindMode == 0)) {
        if ((u32)RNG_Next(0x64U) < 0xFU) {
            var_r4 = 3;
            data_ov021_020f8050.bindShotCount += 1;
        }
    }
    return var_r4;
}

s32 func_ov021_020f29c0(BtlBoss06UG* ug) {
    BattleActor* target = gBattle->player;
    s32          var_r0;
    s32          var_r4;

    var_r4 = 2;
    var_r0 = target->position.y - ug->actor.position.y;
    if (var_r0 < 0) {
        var_r0 = 0 - var_r0;
    }
    if (var_r0 <= 0x2C000) {
        var_r4 = 0;
    } else if ((data_ov021_020f8050.bindShotCount == 0) && (gBoss06BindMode == 0)) {
        if ((u32)RNG_Next(0x64U) < 0xFU) {
            var_r4 = 3;
            data_ov021_020f8050.bindShotCount += 1;
        }
    }
    return var_r4;
}

void func_ov021_020f2a48(BtlBoss06UG* ug) {
    s32 var_r1; // left unset for unknown sprite indices, as in retail

    switch (ug->spriteIndex) {
        default:
            break;
        case 0:
            var_r1 = func_ov021_020f28d0((void*)ug);
            break;
        case 1:
        case 4:
            var_r1 = func_ov021_020f2928((void*)ug);
            break;
        case 2:
        case 3:
            var_r1 = func_ov021_020f29c0((void*)ug);
            break;
    }
    func_ov021_020f2504((void*)ug, var_r1);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov021_020f2aa0(s32* arg0, s32* arg1, s32* arg2, s32* arg3) {
    s16 temp_ip;
    s16 temp_r2_2;
    s32 var_r6;
    s32 var_r7;
    u16 temp_r0;

    var_r6  = *arg0 - *arg2;
    var_r7  = *arg1 - *arg3;
    temp_r0 = FX_Atan2Idx(var_r7, var_r6);
    if (var_r6 < 0) {
        var_r6 = 0 - var_r6;
    }
    if (var_r6 < 0x1000) {
        if (var_r7 < 0) {
            var_r7 = 0 - var_r7;
        }
        if (var_r7 < 0x1000) {
            return 1;
        }

        temp_ip   = FX_CosIdx(temp_r0);
        temp_r2_2 = FX_SinIdx(temp_r0);
        *arg2 += FX_Mul(temp_ip, FX32_ONE);
        *arg3 += FX_Mul(temp_r2_2, FX32_ONE);
        return 0;
    }
    temp_ip   = FX_CosIdx(temp_r0);
    temp_r2_2 = FX_SinIdx(temp_r0);
    *arg2 += FX_Mul(temp_ip, FX32_ONE);
    *arg3 += FX_Mul(temp_r2_2, FX32_ONE);
    return 0;
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov021_020f2b74(u16 arg0, BtlBoss06ShotUGParams* shot) {
    s32 var_r5;
    s32 var_r6;
    s32 var_r8;
    u16 temp_r0;
    u16 temp_r10;
    u16 var_r10;
    u16 var_r7;

    temp_r10 = arg0 + (u16)(RNG_Next(0xE38U) + 0xFFFFF8E4);
    var_r8   = 0x1000;
    if (RNG_Next(2U) != 0) {
        var_r10 = temp_r10 - 0x2000;
    } else {
        var_r10 = temp_r10 + 0x2000;
        var_r8  = -0x1000;
    }
    if (data_ov021_020f8050.patternIndex == 3) {
        temp_r0     = RNG_Next(3U);
        shot->speed = (s32)data_ov021_020f76a8[temp_r0];
        var_r6      = data_ov021_020f76b4[temp_r0];
        var_r7      = data_ov021_020f766c[temp_r0];
    } else {
        var_r7      = data_ov021_020f766c[data_ov021_020f8050.patternIndex];
        var_r6      = data_ov021_020f76b4[data_ov021_020f8050.patternIndex];
        shot->speed = (s32)data_ov021_020f76a8[data_ov021_020f8050.patternIndex];
    }
    var_r5      = 0;
    shot->phase = 0U;
    do {
        shot->angle = var_r10;
        EasyTask_CreateTask((void*)&gBattle->mainPool, (void*)&data_ov021_020f789c, NULL, 0, NULL, (void*)shot);
        var_r5 += 1;
        shot->speed = (s32)(shot->speed + var_r6);
        shot->phase = (u16)(shot->phase + var_r7);
        var_r10 += var_r8;
    } while (var_r5 < 5);
}

s32 func_ov021_020f2cb8(const BtlBoss06Backdrop* arg0, s16 arg1, s16 arg2) {
    s32 temp_ip;
    s32 temp_r1;

    temp_ip = (arg2 << 0xC) - arg0->position.y;
    temp_r1 = (arg1 << 0xC) - arg0->position.x;
    if (FX_Sqrt(FX_Mul(temp_r1, temp_r1) + FX_Mul(temp_ip, temp_ip)) < 0x40000) {
        return 1;
    }
    return 0;
}

s32 func_ov021_020f2d0c(BtlBoss06UG* ug) {
    if ((BtlTouch_IsGesture(2U) != 0) && (func_ov021_020f2cb8(&ug->backdrop, gBattle->touchWork.x, gBattle->touchWork.y) != 0))
    {
        return 1;
    }
    if ((BtlTouch_IsGesture(3U) != 0) &&
        (func_ov021_020f2cb8(&ug->backdrop, gBattle->touchWork.endX, gBattle->touchWork.endY) != 0))
    {
        return 1;
    }
    if ((BtlTouch_IsGesture(6U) != 0) &&
        (func_ov021_020f2cb8(&ug->backdrop, gBattle->touchWork.startX, gBattle->touchWork.startY) != 0))
    {
        return 1;
    }
    return 0;
}

void func_ov021_020f2de0(BtlBoss06UG* ug) {
    if (gBattle->state != 2) {
        return;
    }
    func_ov021_020f24e0((void*)ug, func_ov021_020f2e24);
    ug->unk_240 = (s32)ug->actor.position.x;
    ug->unk_244 = (s32)ug->actor.position.y;
}

void func_ov021_020f2e24(BtlBoss06UG* ug) {
    s32 temp_r1;

    if (ug->unk_2AC == 0) {
        func_ov021_020f278c((void*)ug, (s32)(ug->spriteIndex), 0);
        BtlEnmAnim_SlotSetAnims(&ug->spriteSlot, data_ov021_020f7e94[ug->spriteIndex]);
        ug->spriteSlot.flags = (u16)((ug->spriteSlot.flags & ~1) | 1);
        ug->unk_2B0          = (s32)BtlEnmAi_RollIdleTime((void*)ug);
    }
    func_ov021_020f2aa0((void*)&ug->unk_240, (void*)&ug->unk_244, (void*)&ug->actor.position.x, (void*)&ug->actor.position.y);
    temp_r1     = ug->unk_2AC + 1;
    ug->unk_2AC = temp_r1;
    if (temp_r1 > (s32)(ug->unk_2B0)) {
        if (BtlEnmAi_RollAttack((void*)ug) != 0) {
            func_ov021_020f2a48(ug);
            return;
        }
        ug->unk_2AC = 0;
        ug->unk_2B0 = (s32)BtlEnmAi_RollIdleTime((void*)ug);
        return;
    }
    if ((ug->spriteIndex == 0) && (gBoss06BindMode == 3)) {
        func_ov021_020f24e0((void*)ug, func_ov021_020f338c);
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov021_020f2f0c(BtlBoss06UG* ug) {
    BtlBoss06ShotUGParams params;
    u16                   flips[5];
    u16                   animations[5];
    u16                   variants[5];

    u32 temp_r8;

    variants[0]   = data_ov021_020f766c[0xD];
    variants[1]   = data_ov021_020f766c[0xE];
    variants[2]   = data_ov021_020f766c[0xF];
    variants[3]   = data_ov021_020f766c[0x10];
    temp_r8       = ug->unk_2B4;
    variants[4]   = data_ov021_020f766c[0x11];
    animations[0] = data_ov021_020f766c[0x12];
    animations[1] = data_ov021_020f766c[0x13];
    animations[2] = data_ov021_020f766c[0x14];
    animations[3] = data_ov021_020f766c[0x15];
    animations[4] = data_ov021_020f766c[0x16];
    flips[0]      = data_ov021_020f766c[3];
    flips[1]      = data_ov021_020f766c[4];
    flips[2]      = data_ov021_020f766c[5];
    flips[3]      = data_ov021_020f766c[6];
    flips[4]      = data_ov021_020f766c[7];
    switch (temp_r8) {
        default:
            break;
        case 0:
            func_ov021_020f278c((void*)ug, (s32)(u16)(ug->spriteIndex + 5), 1);
            if (ug->spriteIndex == 0) {
                ug->actor.position.x -= 0xB000;
                ug->actor.position.y -= 0xF000;
                BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov021_020f7ecc);
            }
            BtlEnmAnim_SlotSetAnims(&ug->spriteSlot, data_ov021_020f7e6c[ug->spriteIndex]);
            ug->spriteSlot.flags = (u16)(ug->spriteSlot.flags & ~1);
            ug->unk_2A4          = 0;
            ug->unk_2B4          = (u32)(ug->unk_2B4 + 1);
            break;
        case 1:
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) != 0) {
                ug->unk_2C0 = 1;
                ug->unk_230 = data_ov021_020f7770[ug->spriteIndex].x;
                ug->unk_232 = data_ov021_020f7770[ug->spriteIndex].y;
                func_ov021_020f2840((void*)ug, 0, 0);
                BtlEnmMgr_PlaySe(0, 0x31B, ug->actor.position.x);
                data_ov021_020f8050.soundTimer = 0;
                ug->unk_2B4                    = (u32)(ug->unk_2B4 + 1);
            }
            break;
        case 2:
            data_ov021_020f8050.soundTimer += 1;
            if ((u32)data_ov021_020f8050.soundTimer >= 6U) {
                BtlEnmMgr_PlaySe(0, 0x31B, ug->actor.position.x);
                data_ov021_020f8050.soundTimer = 0;
            }
            if ((s32)(ug->unk_2AC) > 0x78) {
                ug->unk_230 = 0;
                ug->unk_232 = 0;
                func_ov021_020f28a4((void*)ug, (s32)animations[ug->spriteIndex], 0);
                BtlSprite_SetFlip((void*)&ug->sprite_1D0, (s32)flips[ug->spriteIndex]);
                BtlEnmMgr_PlaySe(0, 0x31C, ug->actor.position.x);
                data_ov021_020f8050.soundTimer = 0;
                ug->unk_2B4                    = (u32)(ug->unk_2B4 + 1);
            }
            ug->unk_2AC = (s32)(ug->unk_2AC + 1);
            break;
        case 3:
            data_ov021_020f8050.soundTimer += 1;
            if ((u32)data_ov021_020f8050.soundTimer >= 0xCU) {
                BtlEnmMgr_PlaySe(0, 0x31C, ug->actor.position.x);
                data_ov021_020f8050.soundTimer = 0;
            }
            if ((s32)(ug->unk_2AC) > 0xF0) {
                BtlEnmAi_PlaySe((void*)ug, 0x4D7);
                BtlEnmMgr_PlaySe(0, 0x321, ug->actor.position.x);
                BtlSprite_Release((void*)&ug->sprite_1D0);
                ug->unk_2C0 = 0;
                func_ov021_020f278c((void*)ug, (s32)(u16)(ug->spriteIndex + 0xA), 1);
                if (ug->spriteIndex == 0) {
                    BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov021_020f7ea8);
                }
                BtlEnmAnim_SlotSetAnims(&ug->spriteSlot, data_ov021_020f7e80[ug->spriteIndex]);
                ug->spriteSlot.flags = (u16)(ug->spriteSlot.flags & ~1);
                params.position.x    = ug->actor.position.x + (data_ov021_020f7770[ug->spriteIndex].x << 0xC);
                params.position.y    = ug->actor.position.y + (data_ov021_020f7770[ug->spriteIndex].y << 0xC) + 0x20000;
                params.position.z    = ug->actor.position.z - 0x20000;
                params.variant       = variants[ug->spriteIndex];
                EasyTask_CreateTask((void*)&gBattle->mainPool, (void*)&data_ov021_020f789c, NULL, 0, NULL, &params);
                ug->unk_2B4 = (u32)(ug->unk_2B4 + 1);
            }
            ug->unk_2AC = (s32)(ug->unk_2AC + 1);
            break;
        case 4:
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) != 0) {
                BtlEnmAnim_ShakeStop(&ug->scriptedMotion);
                func_ov021_020f24e0((void*)ug, func_ov021_020f2e24);
            }
            break;
    }
    if ((s32)(ug->unk_2B4) > 3) {
        return;
    }
    if ((s32)(ug->unk_2A4) < 0x12C) {
        return;
    }
    if (ug->unk_2C0 != 0) {
        ug->unk_2C0 = 0;
        BtlSprite_Release((void*)&ug->sprite_1D0);
    }
    BtlEnmAnim_ShakeStop(&ug->scriptedMotion);
    func_ov021_020f24e0((void*)ug, func_ov021_020f2e24);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov021_020f338c(BtlBoss06UG* ug) {
    s32 value;

    s32 temp_r0;
    s32 temp_r0_2;

    switch ((s32)ug->unk_2B4) {
        case 0:
            value = ug->unk_244 - 0x20000;
            if (func_ov021_020f2aa0((void*)&ug->unk_240, (void*)&value, (void*)&ug->actor.position.x,
                                    (void*)&ug->actor.position.y) != 0)
            {
                ug->unk_2B4 += 1;
            }
            break;
        case 1:
            if (ug->unk_2AC == 0) {
                BtlEnmAi_PlaySe((void*)ug, 0x4D8);
                func_ov021_020f278c((void*)ug, 0xF, 1);
                BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov021_020f7efc);
                BtlSprite_SetFlip((void*)&ug->sprite, 0);
            }
            ug->unk_2AC = (s32)(ug->unk_2AC + 1);
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) != 0) {
                BtlEnmAnim_ShakeStop(&ug->scriptedMotion);
                func_ov021_020f24e0((void*)ug, func_ov021_020f2e24);
            }
            break;
    }
    if (ug->unk_2AC == 0x18) {
        ug->unk_2C0 = 1;
        ug->unk_230 = 0;
        ug->unk_232 = 0;
        BtlEnmMgr_LoadSprite(0, (void*)&ug->sprite_1D0, &data_ov021_020f7558, (const u8*)data_ov021_020f7390, 0x10U, 0U, 0xC8U,
                             0, 2U, (s16)(s32)data_ov021_020f75b4[0x10]);
        ug->sprite_1D0.sprite.animationMode = 1;
        Sprite_ChangePalette((void*)&ug->sprite_1D0, 0, (void*)ug->unk_23C, 5U, 1U);
        ug->sprite_1D0.sprite.animationMode = 0;
    }
    if (ug->unk_2AC == 0x18) {
        BtlEnmMgr_PlaySe(0, 0x326, ug->actor.position.x);
    }
    temp_r0 = ug->unk_2AC;
    if ((temp_r0 > 0x18) && (temp_r0 <= 0x23)) {
        temp_r0_2 = BtlHit_AttackAt(BtlHit_GetAttackInfo(0x13EU), (void*)&ug->actor.baseArgs.power, ug->actor.position.x,
                                    ug->actor.position.y + 0x20000, ug->actor.position.z);
        if (((u32)(u16)(gBoss06BindMode + 0xFFFE) <= 1U) && (temp_r0_2 != 0)) {
            gBoss06BindMode = 4;
        }
    }
    if (ug->unk_2AC != 0x24) {
        return;
    }
    if (ug->unk_2C0 == 0) {
        return;
    }
    BtlSprite_Release((void*)&ug->sprite_1D0);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov021_020f35c0(BtlBoss06UG* ug) {
    BtlBoss06ShotUGParams params;
    u16                   angles[5];

    s32 temp_r1;

    temp_r1   = (s32)ug->unk_2B4;
    angles[0] = data_ov021_020f766c[8];
    angles[1] = data_ov021_020f766c[9];
    angles[2] = data_ov021_020f766c[0xA];
    angles[3] = data_ov021_020f766c[0xB];
    angles[4] = data_ov021_020f766c[0xC];
    switch (temp_r1) {
        case 0:
            BtlEnmAi_PlaySe((void*)ug, 0x4D7);
            func_ov021_020f278c((void*)ug, (s32)(u16)(ug->spriteIndex + 5), 1);
            if (ug->spriteIndex == 0) {
                ug->actor.position.x -= 0xB000;
                ug->actor.position.y -= 0xF000;
                BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov021_020f7ecc);
            }
            BtlEnmAnim_SlotSetAnims(&ug->spriteSlot, data_ov021_020f7e6c[ug->spriteIndex]);
            ug->spriteSlot.flags = (u16)(ug->spriteSlot.flags & ~1);
            ug->unk_2B4 += 1;
            return;
        case 1:
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) == 0) {
                return;
            }
            func_ov021_020f278c((void*)ug, (s32)(u16)(ug->spriteIndex + 0xA), 1);
            if (ug->spriteIndex == 0) {
                BtlEnmAnim_ShakeStart(&ug->scriptedMotion, data_ov021_020f7ea8);
            }
            BtlEnmAnim_SlotSetAnims(&ug->spriteSlot, data_ov021_020f7e80[ug->spriteIndex]);
            ug->spriteSlot.flags = (u16)(ug->spriteSlot.flags & ~1);
            params.position.x    = ug->actor.position.x + (data_ov021_020f7770[ug->spriteIndex].x << 0xC);
            params.position.y    = ug->actor.position.y + (data_ov021_020f7770[ug->spriteIndex].y << 0xC) + 0x20000;
            params.position.z    = ug->actor.position.z - 0x20000;
            params.variant       = 5;
            func_ov021_020f2b74(angles[ug->spriteIndex], &params);
            BtlEnmMgr_PlaySe(0, 0x320, ug->actor.position.x);
            ug->unk_2B4 += 1;
            return;
        case 2:
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) == 0) {
                return;
            }
            BtlEnmAnim_ShakeStop(&ug->scriptedMotion);
            func_ov021_020f24e0((void*)ug, func_ov021_020f2e24);
            return;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov021_020f37f4(BtlBoss06UG* ug) {
    BattleEnemySpawn params;

    switch ((s32)ug->unk_2B4) {
        case 0:
            func_ov021_020f278c((void*)ug, (s32)(u16)(ug->spriteIndex + 5), 1);
            BtlEnmAnim_SlotSetAnims(&ug->spriteSlot, data_ov021_020f7e6c[ug->spriteIndex]);
            ug->spriteSlot.flags = (u16)(ug->spriteSlot.flags & ~1);
            ug->unk_2B4 += 1;
            return;
        case 1:
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) == 0) {
                return;
            }
            func_ov021_020f278c((void*)ug, (s32)(u16)(ug->spriteIndex + 0xA), 1);
            BtlEnmAnim_SlotSetAnims(&ug->spriteSlot, data_ov021_020f7e80[ug->spriteIndex]);
            ug->spriteSlot.flags = (u16)(ug->spriteSlot.flags & ~1);
            params.group         = 0x34;
            params.sprite        = ug->spriteIndex - 1;
            params.x             = ug->actor.position.x + (data_ov021_020f7770[ug->spriteIndex].x << 0xC);
            params.y             = ug->actor.position.y + (data_ov021_020f7770[ug->spriteIndex].y << 0xC) + 0x20000;
            params.z             = ug->actor.position.z - 0x20000;
            EasyTask_CreateTask((void*)&gBattle->mainPool, (void*)&data_ov021_020f78ec, NULL, 0, NULL, &params);
            BtlEnmMgr_PlaySe(0, 0x322, ug->actor.position.x);
            ug->unk_2B4 += 1;
            return;
        case 2:
            if (SpriteMgr_IsAnimationFinished((void*)&ug->sprite) == 0) {
                return;
            }
            BtlEnmAnim_ShakeStop(&ug->scriptedMotion);
            data_ov021_020f8050.bindShotCount -= 1;
            func_ov021_020f24e0((void*)ug, func_ov021_020f2e24);
            return;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov021_020f39cc(BtlBoss06UG* ug) {
    s32          temp_r0_3;
    s32          temp_r0_4;
    s32          temp_r3;
    s32          temp_r3_2;
    u32          temp_r0;
    u32          temp_r0_2;
    u32          temp_r0_5;
    u32          temp_r0_6;
    u32          temp_r0_7;
    u32          temp_r0_8;
    u32          temp_r1_2;
    u32          temp_r2;
    BattleStage* camera;

    camera = &gBattle->stages[0];
    if (ug->spriteIndex != 0) {
        return;
    }
    switch (ug->unk_2B4) {
        default:
            break;
        case 0:
            if (ug->unk_2C0 != 0) {
                BtlSprite_Release((void*)&ug->sprite_1D0);
                ug->unk_2C0 = 0;
            }
            g_DisplaySettings.controls[0].brightness = 0x10;
            g_DisplaySettings.controls[1].brightness = 0x10;
            gBattle->flags |= 2;
            temp_r2 = (u32)camera->width;
            BtlEnmMgr_PlaySe(0, 0x327, ((s32)(temp_r2 + (temp_r2 >> 0x1F)) >> 1) + 0x60000);
            EasyTask_CleanupAllTasks(&gBattle->psychPool);
            ug->unk_2B4 = (u32)(ug->unk_2B4 + 1);
            break;
        case 1:
            if (ug->unk_2AC == 0) {
                temp_r0                                     = (u32)camera->width;
                ((BattleActor*)gBattle->player)->position.x = (s32)(((s32)(temp_r0 + (temp_r0 >> 0x1F)) >> 1) + 0x60000);
                temp_r0_2                                   = (u32)camera->height;
                ((BattleActor*)gBattle->player)->position.y = (s32)(((s32)(temp_r0_2 + (temp_r0_2 >> 0x1F)) >> 1) + 0x80000);
                func_ov021_020f6e18((void*)&ug->backdrop, data_ov021_020f8050.backdropIndex);
                ug->unk_2BC = 1;
            }
            temp_r0_3   = ug->unk_2AC + 1;
            ug->unk_2AC = temp_r0_3;
            if (temp_r0_3 > 5) {
                g_DisplaySettings.controls[0].brightness = 0;
                g_DisplaySettings.controls[1].brightness = 0;
                ug->unk_2AC                              = 0;
                data_ov021_020f8050.scale                = 0x1000;
                ug->unk_2B4                              = (u32)(ug->unk_2B4 + 1);
            }
            break;
        case 2:
            temp_r3                   = data_ov021_020f8050.scale + 0x400;
            data_ov021_020f8050.scale = temp_r3;
            func_ov021_020f6ef4((void*)&ug->backdrop, (u32)(temp_r3 * 0x10) >> 0x10);
            if (data_ov021_020f8050.scale == 0x1F000) {
                ug->unk_2B4 = (u32)(ug->unk_2B4 + 1);
            }
            break;
        case 3:
            g_DisplaySettings.controls[0].brightness = 0x10;
            g_DisplaySettings.controls[1].brightness = 0x10;
            func_ov021_020f6ef4((void*)&ug->backdrop, 0x1FU);
            temp_r1_2 = (u32)camera->width;
            BtlEnmMgr_PlaySe(0, 0x328, ((s32)(temp_r1_2 + (temp_r1_2 >> 0x1F)) >> 1) + 0x60000);
            ug->unk_2B4 = (u32)(ug->unk_2B4 + 1);
            break;
        case 4:
            temp_r0_4   = ug->unk_2AC + 1;
            ug->unk_2AC = temp_r0_4;
            if (temp_r0_4 > 5) {
                g_DisplaySettings.controls[0].brightness = 0;
                g_DisplaySettings.controls[1].brightness = 0;
                data_ov021_020f8050.phaseStep            = 0x1000;
                ug->unk_2B4                              = (u32)(ug->unk_2B4 + 1);
            }
            func_ov021_020f6ef4((void*)&ug->backdrop, 0x1FU);
            break;
        case 5:
            if (func_ov021_020f2d0c(ug) != 0) {
                func_ov021_020f70f4(&ug->backdrop, 0U);
                temp_r0_5 = (u32)camera->width;
                BtlEnmMgr_PlaySe(0, 0x32A, ((s32)(temp_r0_5 + (temp_r0_5 >> 0x1F)) >> 1) + 0x60000);
                ug->unk_2B4        = (u32)(ug->unk_2B4 + 1);
                gBoss06PatternStep = 9;
            } else {
                temp_r3_2                 = data_ov021_020f8050.phase + data_ov021_020f8050.phaseStep;
                data_ov021_020f8050.phase = temp_r3_2;
                func_ov021_020f70f4(&ug->backdrop, (u16)((s32)(temp_r3_2 * 0x10) >> 0x10));
                if (data_ov021_020f8050.phase == 0x10000) {
                    data_ov021_020f8050.phaseStep = -0x800;
                }
                if (data_ov021_020f8050.phase == 0) {
                    temp_r0_6 = (u32)camera->width;
                    BtlEnmMgr_PlaySe(0, 0x329, ((s32)(temp_r0_6 + (temp_r0_6 >> 0x1F)) >> 1) + 0x60000);
                    data_ov021_020f8050.phaseStep = 0x800;
                }
                func_ov021_020f6ef4((void*)&ug->backdrop, 0x1FU);
            }
            break;
    }
    temp_r0_7       = (u32)camera->width;
    camera->targetX = (s32)(camera->left + ((s32)(temp_r0_7 + (temp_r0_7 >> 0x1F)) >> 1));
    temp_r0_8       = (u32)camera->height;
    camera->targetY = (s32)(camera->top + ((s32)(temp_r0_8 + (temp_r0_8 >> 0x1F)) >> 1) + 0x80000);
}

void func_ov021_020f3d30(BtlBoss06UG* ug) {
    if (ug->spriteIndex == 0) {
        if (ug->unk_2AC == 0) {
            func_ov003_020bb570((void*)ug);
            gBattle->flags |= 0x20000000;
        }
        func_ov021_020f6ef4((void*)&ug->backdrop, 0x1FU);
    }
    ug->unk_2AC = (s32)(ug->unk_2AC + 1);
}

void func_ov021_020f3d8c(void) {}

void func_ov021_020f3d90(BtlBoss06UG* ug) {
    ug->spriteSlot.flags = (u16)(ug->spriteSlot.flags | 2);
    if (ug->unk_2C0 != 0) {
        ug->unk_2C0 = 0;
        BtlSprite_Release((void*)&ug->sprite_1D0);
    }
    if (gBattle->flags & 2) {
        return;
    }
    BtlSprite_SetFlip((void*)&ug->sprite, 0);
    func_ov021_020f24e0((void*)ug, func_ov021_020f2e24);
    ug->spriteSlot.flags = (u16)(ug->spriteSlot.flags & ~2);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov021_020f3e10(TaskPool* pool, Task* task, void* args) {
    BattleEnemySpawn spawn;

    Data*              var_r0;
    Data*              var_r0_3;
    s16                var_r5;
    u16                temp_r2;
    u16                temp_r2_2;
    u16                temp_r7;
    BattleSpriteDesc*  temp_r0;
    BattleEnemyParams* temp_r0_2;
    void*              temp_r1;
    BtlBoss06UG*       ug;

    ug = task->data;
    func_ov021_020f23e8();
    MI_CpuSet((void*)ug, 0U, 0x2CCU);
    data_ov021_020f8050.bindShotCount = 0;
    BtlEnmMgr_InitActor((void*)ug, (void*)args);
    temp_r0     = BtlEnmMgr_GetSpriteDesc((void*)ug);
    ug->unk_2BC = 0;
    ug->unk_2C4 = 1;
    ug->unk_2C8 = 1;
    BtlEnmAnim_ShakeStop(&ug->scriptedMotion);
    ug->unk_2A4 = 0;
    ug->unk_2A8 = (s32)(ug->actor.currentHp);
    if (BinMgr_FindById((s32)((u8*)((const u8*)&data_ov021_020f7560))) == NULL) {
        var_r0 = DatMgr_LoadRawData(2, NULL, 0, &data_ov021_020f7560);
    } else {
        var_r0 = DatMgr_LoadUncompressedBin(2, &data_ov021_020f7560);
    }
    ug->unk_238 = var_r0;
    ug->unk_23C = Data_GetPackEntryData(var_r0, 1);
    if (ug->spriteIndex == 0) {
        if (BinMgr_FindById((s32)((u8*)((const u8*)(&data_ov021_020f7578)))) == NULL) {
            var_r0_3 = DatMgr_LoadRawData(2, NULL, 0, (void*)&data_ov021_020f7578);
        } else {
            var_r0_3 = DatMgr_LoadUncompressedBin(2, (void*)&data_ov021_020f7578);
        }
        ug->unk_234          = var_r0_3;
        ug->actor.position.x = 0xC0000;
        ug->homeX            = 0xC0000;
        ug->actor.position.y = 0x60000;
        ug->homeY            = 0x60000;
        ug->actor.position.z = 0;
        ug->homeZ            = 0;
        temp_r2              = temp_r0->entry;
        BtlEnmMgr_LoadSprite(0, (void*)&ug->sprite, temp_r0->iden, (const u8*)((void*)temp_r0->table), (u16)(s32)temp_r2, 0U,
                             (u16)(s32)(temp_r0->charTiles), 0, 2U, (s16)(s32)data_ov021_020f75b4[temp_r2]);
        ug->sprite.sprite.animationMode = 1;
        Sprite_ChangePalette((void*)&ug->sprite, 0, (void*)ug->unk_23C, 5U, 1U);
        ug->sprite.basePaletteSource = ug->sprite.sprite.unk3C;
        var_r5                       = 1;
        ug->sprite.basePalette       = ug->sprite.sprite.paletteData;
        do {
            spawn.group  = ug->group;
            spawn.sprite = var_r5;
            spawn.flags  = (spawn.flags & ~1) | 1;
            spawn.x      = data_ov021_020f77fc[var_r5].x;
            spawn.y      = data_ov021_020f77fc[var_r5].y;
            spawn.z      = 0;
            BtlEnmMgr_SpawnPair((void*)&data_ov021_020f769c, NULL, &spawn, NULL);
            var_r5 += 1;
        } while ((s32)var_r5 <= 4);
        gBattle->goal = 2;
        gBattle->flags |= 0x200000;
        gBoss06PatternStep               = 0;
        gBoss06BindMode                  = 0;
        data_ov021_020f8050.patternIndex = 0;
    } else {
        temp_r2_2 = temp_r0->entry;
        BtlEnmMgr_LoadSprite(0, (void*)&ug->sprite, temp_r0->iden, (const u8*)((void*)temp_r0->table), (u16)(s32)temp_r2_2, 0U,
                             (u16)(s32)(temp_r0->charTiles), 0, 2U, (s16)(s32)data_ov021_020f75b4[temp_r2_2]);
        ug->sprite.sprite.animationMode = 1;
        Sprite_ChangePalette((void*)&ug->sprite, 0, (void*)ug->unk_23C, 5U, 1U);
        ug->sprite.basePaletteSource = ug->sprite.sprite.unk3C;
        ug->sprite.basePalette       = ug->sprite.sprite.paletteData;
        temp_r7                      = ug->spriteIndex;
        BtlEnmAnim_SlotInit(&ug->spriteSlot, &data_ov021_020f7550, data_ov021_020f7e94[temp_r7],
                            &((u8*)G2_GetBG1CharPtr())[data_ov021_020f7e60[temp_r7]], 1U, 0U);
    }
    BtlEnmAi_AddToMainList((void*)ug);
    temp_r0_2 = BtlEnmMgr_GetParams((void*)ug);
    BtlCollision_Add((void*)&ug->collider, 1, (s32)(temp_r0_2->collisionRadius), (s32)(temp_r0_2->collisionHeight));
    BtlEnmMgr_SpawnBossBar((void*)ug);
    ug->actor.flags |= 0x08000000;
    func_ov021_020f24e0((void*)((BattleActor*)ug), func_ov021_020f2de0);
    return 1;
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov021_020f41a4(TaskPool* pool, Task* task, void* args) {
    BtlBoss06UGCallback temp_r1;
    BtlBoss06UG*        ug;

    ug = task->data;
    switch ((u32)CombatActor_PopPendingCommand((void*)&ug->actor)) {
        default:
            break;
        case 1:
        case 2:
            ug->unk_2A4 = (s32)(ug->unk_2A4 + (ug->unk_2A8 - ug->actor.currentHp));
            break;
        case 3:
            BtlCollision_SetDisabled((void*)&ug->collider, 1);
            func_ov021_020f24e0((void*)&ug->actor, (void (*)(BtlBoss06UG*))func_ov021_020f3d8c);
            break;
        case 6:
            func_ov021_020f24e0((void*)&ug->actor, func_ov021_020f3d90);
            break;
    }
    func_ov021_020f253c((void*)&ug->actor);
    temp_r1 = ug->unk_2B8;
    if (temp_r1 != NULL) {
        temp_r1((void*)ug);
    }
    ug->unk_2A8 = (s32)gBattle->bossHp;
    if (ug->spriteIndex != 0) {
        BtlEnmAnim_SlotUpdate(&ug->spriteSlot);
    }
    BtlEnmAnim_ShakeApply(&ug->scriptedMotion, &ug->actor);
    BtlEnmAnim_ShakeUpdate(&ug->scriptedMotion);
    BtlSprite_Update((void*)&ug->sprite);
    if (ug->unk_2C0 != 0) {
        BtlSprite_Update((void*)&ug->sprite_1D0);
    }
    BtlCollision_SetPosition((void*)&ug->collider, ug->actor.position.x, ug->actor.position.y, ug->actor.position.z);
    return (ug->unk_2C8);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov021_020f42d4(TaskPool* pool, Task* task, void* args) {
    s32          temp_r1;
    s32          temp_r5;
    s32          temp_r6;
    u16          temp_r0;
    BtlBoss06UG* ug;

    ug      = task->data;
    temp_r5 = BtlStage_ToScreenX(0, ug->actor.position.x);
    temp_r1 = ug->actor.flags;
    temp_r6 = BtlStage_ToScreenY(0, ug->actor.position.y, ug->actor.position.z);
    if (temp_r1 & 0x1000) {
        ug->actor.flags         = (s32)(temp_r1 & ~0x1000);
        ug->sprite.paletteTimer = 0xC;
        ug->sprite.flags        = (u16)(ug->sprite.flags | 0x1000);
        BtlSprite_SetPaletteMode((void*)&ug->sprite, 2);
    }
    BtlSprite_SetPosition((void*)&ug->sprite, temp_r5, temp_r6);
    ug->actor.screenX = (s16)temp_r5;
    ug->actor.screenY = (s16)temp_r6;
    BtlSprite_SetSortKey((void*)&ug->sprite, 1);
    BtlSprite_Render((void*)&ug->sprite);
    if ((ug->spriteIndex != 0) && (BtlEnmMgr_IsSpecialActive() == 0)) {
        temp_r0 = ug->spriteIndex - 1;
        if (ug->sprite.paletteMode == 2) {
            func_ov021_020f4d94(temp_r0);
        } else {
            func_ov021_020f4e94(temp_r0);
        }
    }
    if (ug->unk_2C0 != 0) {
        BtlSprite_SetPosition((void*)&ug->sprite_1D0, (s32)(s16)(temp_r5 + ug->unk_230), (s32)(s16)(temp_r6 + ug->unk_232));
        BtlSprite_SetSortKey((void*)&ug->sprite_1D0, 0x1F4);
        BtlSprite_Render((void*)&ug->sprite_1D0);
    }
    return 1;
}

s32 func_ov021_020f43fc(TaskPool* pool, Task* task, void* args) {
    BtlBoss06UG* ug;

    ug = task->data;
    if (ug->unk_2C0 != 0) {
        BtlSprite_Release((void*)&ug->sprite_1D0);
    }
    if (ug->spriteIndex == 0) {
        DatMgr_ReleaseData((void*)ug->unk_234);
        if (ug->unk_2BC != 0) {
            func_ov021_020f72c8((void*)&ug->backdrop);
        }
    } else {
        BtlEnmAnim_SlotRelease(&ug->spriteSlot);
    }
    BtlEnmAi_RemoveFromMainList((void*)ug);
    BtlEnmAi_ResetPalette((void*)ug);
    BtlSprite_Release((void*)&ug->sprite);
    BtlCollision_Remove((void*)&ug->collider);
    DatMgr_ReleaseData((void*)ug->unk_238);
    return 1;
}

s32 func_ov021_020f447c(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov021_020f76c0;
    return stages.iter[arg3](pool, task, arg2);
}

void func_ov021_020f44c4(BtlFieldBoss06RG* rg, void (*arg1)(BtlFieldBoss06RG*)) {
    rg->unk_D4 = arg1;
    rg->unk_D2 = 0;
    rg->unk_D0 = 0;
}

void func_ov021_020f44d8(void) {
    Display_InitSubBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 0, 1, 0, 0x4004);
    Display_InitSubBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 2, 3, 1, 0x420C);
    g_DisplaySettings.engineState[1].bgSettings[1].priority = 2;
    g_DisplaySettings.engineState[1].bgSettings[2].priority = 3;
    g_DisplaySettings.controls[1].layers                    = ((g_DisplaySettings.controls[1].layers & ~1) | 6) & ~8;
}

void func_ov021_020f458c(BattleStage* camera) {
    s32 stepY = (camera->targetY - camera->focusY) >> 2;
    s32 stepZ = (camera->targetZ - camera->focusZ) >> 2;

    if (stepY > 0x2000) {
        stepY = 0x2000;
    } else if (stepY < -0x2000) {
        stepY = -0x2000;
    }
    if (stepZ > 0x2000) {
        stepZ = 0x2000;
    } else if (stepZ < -0x2000) {
        stepZ = -0x2000;
    }
    camera->focusY += stepY;
    camera->focusZ += stepZ;
    camera->viewY = camera->focusZ + (camera->shakeX + camera->focusY);
    if (camera->viewY < 0x178000) {
        camera->viewY = 0x178000;
    } else if (camera->viewY > 0x198000) {
        camera->viewY = 0x198000;
    }
}

void func_ov021_020f4630(BtlFieldBoss06RG* rg) {
    BattleStage* camera;
    BattleStage* temp_lr;

    camera = rg->unk_00;
    Display_SetBGOffset(rg->screenMapEntrys[0].engineId, rg->screenMapEntrys[0].bgLayer, camera->viewX - 0x80000,
                        camera->viewY - 0x150000);
    temp_lr = rg->unk_00;
    Display_SetBGOffset(rg->screenMapEntrys[1].engineId, rg->screenMapEntrys[1].bgLayer, temp_lr->viewX - 0x80000,
                        temp_lr->viewY - 0x138000);
}

void func_ov021_020f4724(BtlFieldBoss06RG* rg) {
    s16 temp_r1;

    if (rg->unk_D0 == 0) {
        rg->unk_00->shakeX = -0x48000;
        rg->unk_D0         = 0x64;
    }
    temp_r1 = rg->unk_D0;
    if ((s32)temp_r1 > 0) {
        func_02026590((void*)&rg->unk_00->shakeX, 0, (u16)temp_r1);
        rg->unk_D0 = (s16)(rg->unk_D0 - 1);
    }
    if ((s32)(rg->unk_D0) > 0) {
        return;
    }
    func_ov021_020f44c4((void*)rg, NULL);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov021_020f479c(TaskPool* pool, Task* task, void* args) {
    Data*             temp_r0;
    Data*             temp_r0_2;
    Data*             temp_r0_3;
    Data*             temp_r0_4;
    Data*             temp_r0_5;
    Data*             temp_r0_7;
    BattleStage*      camera;
    s32               temp_r5;
    u32               temp_r0_9;
    u32               temp_r1_9;
    void*             temp_r1;
    void*             temp_r1_2;
    void*             temp_r1_3;
    void*             temp_r1_4;
    void*             temp_r1_5;
    void*             temp_r1_6;
    void*             temp_r1_7;
    void*             temp_r1_8;
    BtlFieldBoss06RG* rg;

    rg     = task->data;
    camera = &gBattle->stages[1];
    func_ov021_020f44d8();
    MI_CpuSet((void*)rg, 0U, 0xD8U);
    rg->unk_00 = &gBattle->stages[1];
    gBattle->stages[1].flags |= 1;
    rg->unk_CC = 0;
    temp_r0    = DatMgr_LoadPackEntry(1, NULL, 0, &data_ov021_020f7548, 1, 0);
    rg->unk_1C = BgResMgr_AllocChar32((void*)g_BgResourceManagers[1], (void*)(Data_GetPackEntryData(temp_r0, 1)),
                                      g_DisplaySettings.engineState[1].bgSettings[1].charBase, 0, 0x7FC0);
    temp_r0_2  = DatMgr_LoadPackEntry(1, NULL, 0, &data_ov021_020f7568, 1, 0);
    rg->unk_20 = BgResMgr_AllocChar32((void*)g_BgResourceManagers[1], (void*)(Data_GetPackEntryData(temp_r0_2, 1)),
                                      g_DisplaySettings.engineState[1].bgSettings[2].charBase, 0, 0x78A0);
    DMA_Flush();
    DatMgr_ReleaseData((void*)temp_r0);
    DatMgr_ReleaseData((void*)temp_r0_2);
    temp_r0_3  = DatMgr_LoadPackEntry(1, NULL, 0, &data_ov021_020f7548, 2, 0);
    rg->unk_0C = temp_r0_3;
    rg->unk_14 =
        PaletteMgr_AllocPalette((void*)g_PaletteManagers[1], (void*)(Data_GetPackEntryData(temp_r0_3, 7)), 0U, 0xF, 1U);
    temp_r0_4  = DatMgr_LoadPackEntry(1, NULL, 0, &data_ov021_020f7568, 3, 0);
    rg->unk_10 = temp_r0_4;
    rg->unk_18 =
        PaletteMgr_AllocPalette((void*)g_PaletteManagers[1], (void*)(Data_GetPackEntryData(temp_r0_4, 1)), 0U, 0, 0xFU);
    temp_r0_5       = DatMgr_LoadPackEntry(1, NULL, 0, &data_ov021_020f7548, 2, 0);
    rg->unk_04      = temp_r0_5;
    rg->tiles[0][0] = ((BgResourceData*)(Data_GetPackEntryData(temp_r0_5, 1)))->payload;
    rg->tiles[0][1] = ((BgResourceData*)(Data_GetPackEntryData(rg->unk_04, 2)))->payload;
    func_0200d1d8((void*)&rg->screenMapEntrys[0], 1, 1, NULL, (void*)&rg->tiles[0][0], 2, 1);
    func_0200d858((void*)&rg->screenMapEntrys[0], 1, 1, 0);
    BtlEnmAnim_LayerInitLoaded(&rg->animations[0], NULL, 0, 1U, 0U, 0U);
    BtlEnmAnim_LayerInitLoaded(&rg->animations[1], NULL, 0, 1U, 0U, 0U);
    BtlEnmAnim_LayerInit(&rg->animations[0], &data_ov021_020f7548, &rg->screenMapEntrys[0], &rg->tiles[0][0],
                         data_ov021_020f7840);
    BtlEnmAnim_LayerInit(&rg->animations[1], &data_ov021_020f7548, &rg->screenMapEntrys[0], &rg->tiles[0][1],
                         data_ov021_020f7860);
    temp_r0_7       = DatMgr_LoadPackEntry(1, NULL, 0, &data_ov021_020f7568, 2, 0);
    rg->unk_08      = temp_r0_7;
    rg->tiles[1][0] = ((BgResourceData*)(Data_GetPackEntryData(temp_r0_7, 1)))->payload;
    rg->tiles[1][1] = ((BgResourceData*)(Data_GetPackEntryData(rg->unk_08, 2)))->payload;
    func_0200d1d8((void*)&rg->screenMapEntrys[1], 1, 2, NULL, (void*)&rg->tiles[1][0], 2, 1);
    func_0200d858((void*)&rg->screenMapEntrys[1], 0, 0, 0);
    gBattle->stages[1].flags = 0;
    BtlStage_SetFieldRect(1, 0x70, 0x118, 0x190, 0x1F8);
    if ((args != NULL) && (*(s32*)args != 0)) {
        func_ov021_020f44c4((void*)rg, NULL);
    } else {
        temp_r0_9 = (u32)camera->width;
        temp_r1_9 = (u32)camera->height;
        BtlStage_SetCameraTarget(1, (s32)(temp_r0_9 + (temp_r0_9 >> 0x1F)) >> 1, (s32)(temp_r1_9 + (temp_r1_9 >> 0x1F)) >> 1,
                                 0);
        camera->shakeX = 0;
        camera->viewX  = (s32)camera->targetX;
        camera->focusY = (s32)camera->targetY;
        temp_r5        = camera->targetZ;
        camera->focusZ = temp_r5;
        camera->viewY  = (s32)(temp_r5 + (camera->shakeX + camera->focusY));
        func_ov021_020f44c4((void*)rg, func_ov021_020f4724);
    }
    func_ov021_020f4630((void*)rg);
    return 1;
}

s32 func_ov021_020f4c30(TaskPool* pool, Task* task, void* args) {
    BtlBossFieldRGCallback temp_r1;
    BtlFieldBoss06RG*      rg;

    rg = task->data;
    if (gBattle->flags & 0x1000) {
        return 0;
    }
    temp_r1 = rg->unk_D4;
    if (temp_r1 != NULL) {
        temp_r1(rg);
    }
    BtlEnmAnim_LayerUpdate(&rg->animations[0]);
    BtlEnmAnim_LayerUpdate(&rg->animations[1]);
    func_ov021_020f458c((void*)rg->unk_00);
    func_ov021_020f4630((void*)rg);
    return 1;
}

s32 func_ov021_020f4c94(TaskPool* pool, Task* task, void* args) {
    return 1;
}

s32 func_ov021_020f4c9c(TaskPool* pool, Task* task, void* args) {
    BattleStage*      camera;
    BtlFieldBoss06RG* rg;

    rg = task->data;
    BgResMgr_ReleaseChar((void*)g_BgResourceManagers[1], (void*)rg->unk_1C);
    BgResMgr_ReleaseChar((void*)g_BgResourceManagers[1], (void*)rg->unk_20);
    PaletteMgr_ReleaseResource((void*)g_PaletteManagers[1], (void*)rg->unk_14);
    PaletteMgr_ReleaseResource((void*)g_PaletteManagers[1], (void*)rg->unk_18);
    ScreenMapper_UnbindLayer(1, 1);
    ScreenMapper_UnbindLayer(1, 2);
    BtlEnmAnim_LayerRelease(&rg->animations[0]);
    BtlEnmAnim_LayerRelease(&rg->animations[1]);
    DatMgr_ReleaseData((void*)rg->unk_04);
    DatMgr_ReleaseData((void*)rg->unk_08);
    DatMgr_ReleaseData((void*)rg->unk_0C);
    DatMgr_ReleaseData((void*)rg->unk_10);
    camera        = rg->unk_00;
    camera->flags = (u16)(camera->flags & ~1);
    return 1;
}

s32 func_ov021_020f4d4c(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov021_020f7830;
    return stages.iter[arg3](pool, task, arg2);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov021_020f4d94(u16 arg0) {
    if (SysControl.frameCount & 1) {
        PaletteMgr_ReleaseResource(*g_PaletteManagers, data_ov021_020f8064->palettes[arg0]);
        data_ov021_020f8064->palettes[arg0] =
            PaletteMgr_AllocPalette(*g_PaletteManagers, data_ov021_020f8064->unk_14, 0, arg0 + 1, 1);
        data_ov021_020f8064->paletteFlags[arg0] = 1;
        return;
    }
    PaletteMgr_ReleaseResource(*g_PaletteManagers, data_ov021_020f8064->palettes[arg0]);
    data_ov021_020f8064->palettes[arg0] =
        PaletteMgr_AllocPalette(*g_PaletteManagers, data_ov021_020f8064->unk_10, 0, arg0 + 1, 1);
    data_ov021_020f8064->paletteFlags[arg0] = 0;
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov021_020f4e94(u16 arg0) {
    if (data_ov021_020f8064->paletteFlags[arg0] == 0) {
        return;
    }
    PaletteMgr_ReleaseResource(*g_PaletteManagers, data_ov021_020f8064->palettes[arg0]);
    data_ov021_020f8064->palettes[arg0] =
        PaletteMgr_AllocPalette(*g_PaletteManagers, data_ov021_020f8064->unk_10, 0, arg0 + 1, 1);
    data_ov021_020f8064->paletteFlags[arg0] = 0;
}

void func_ov021_020f4f24(void) {
    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 0, 1, 0, 0x4004);
    Display_InitMainBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 2, 1, 1, 0x4204);
    Display_InitMainBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 4, 3, 1, 0x440C);
    g_DisplaySettings.engineState[0].bgSettings[1].priority = 2;
    g_DisplaySettings.engineState[0].bgSettings[2].priority = 2;
    g_DisplaySettings.engineState[0].bgSettings[3].priority = 3;
    g_DisplaySettings.controls[0].layers |= 0xF;
    G3X_AlphaBlend(TRUE);
    g_DisplaySettings.engineState[0].blendMode = 1;
    Display_SetBlendLayers(0, 1, 0x3E);
    Display_SetBlendCoeffs(0, 6, 0xA);
    g_DisplaySettings.engineState[0].windowOutside        = 0x1F;
    g_DisplaySettings.engineState[0].windowOutsideEffects = 0;
    Display_Commit();
}

void func_ov021_020f504c(BtlFieldBoss06UG* ug, void (*arg1)(BtlFieldBoss06UG*)) {
    ug->state   = arg1;
    ug->unk_1AE = 0;
    ug->unk_1AC = 0;
}

void func_ov021_020f5064(BattleStage* camera) {
    s32 stepX;
    s32 stepY;
    s32 stepZ;
    s32 minX;
    s32 maxX;
    s32 minY;
    s32 maxY;

    if (gBoss06PatternStep < 8) {
        stepX = (camera->targetX - camera->viewX) >> 5;
        stepY = (camera->targetY - camera->focusY) >> 5;
        stepZ = (camera->targetZ - camera->focusZ) >> 2;
    } else {
        stepX = camera->targetX - camera->viewX;
        stepY = camera->targetY - camera->focusY;
        stepZ = camera->targetZ - camera->focusZ;
    }
    if (ABS(stepX) < 0x666) {
        stepX = 0;
    }
    if (ABS(stepY) < 0x666) {
        stepY = 0;
    }
    if (ABS(stepZ) < 0x666) {
        stepZ = 0;
    }
    camera->viewX += stepX;
    camera->focusY += stepY;
    camera->focusZ += stepZ;
    camera->viewY = camera->focusZ + (camera->shakeX + camera->focusY);

    minX = camera->left + 0x80000;
    maxX = (camera->left - 0x80000) + camera->width;
    minY = camera->top + 0x60000 + camera->viewY;
    maxY = (camera->top - 0x60000) + camera->height;
    if (camera->viewX < minX) {
        camera->viewX = minX;
    } else if (camera->viewX > maxX) {
        camera->viewX = maxX;
    }
    if (camera->viewY < minY) {
        camera->viewY = minY;
    } else if (camera->viewY > maxY) {
        camera->viewY = maxY;
    }
    camera->viewX += camera->shakeX;
    camera->viewY += camera->shakeY + camera->shakeZ;
}

void func_ov021_020f51e4(BtlFieldBoss06UG* ug) {
    BattleStage* camera;
    BattleStage* temp_ip_2;
    BattleStage* temp_lr;

    camera = ug->unk_00;
    Display_SetBGOffset(ug->screenMapEntrys[0].engineId, ug->screenMapEntrys[0].bgLayer, camera->viewX - 0xB0000,
                        camera->viewY - 0xB0000);
    temp_ip_2 = ug->unk_00;
    Display_SetBGOffset(ug->screenMapEntrys[1].engineId, ug->screenMapEntrys[1].bgLayer, temp_ip_2->viewX - 0xB0000,
                        temp_ip_2->viewY - 0xB0000);
    temp_lr = ug->unk_00;
    Display_SetBGOffset(ug->screenMapEntrys[2].engineId, ug->screenMapEntrys[2].bgLayer, temp_lr->viewX - 0x80000,
                        temp_lr->viewY - 0x60000);
}

void func_ov021_020f534c(void) {
    BattleList*     list;
    BattleActor*    actor;
    BattleActor*    temp_r3_2;
    BattleList*     temp_r5;
    BattleCollider* motion;

    temp_r5 = BtlCollision_GetLayerList(4);
    list    = BtlCollision_GetLayerList(0);
    BtlCollision_CollideAll((void*)temp_r5, (void*)list);
    motion = BtlList_GetHead((void*)list);
    if (motion == NULL) {
        return;
    }
    do {
        if (motion->hitLayers & 0x10) {
            actor = gBattle->player;
            if (actor != NULL) {
                actor->position.x     = (s32)(actor->position.x + motion->pushX);
                temp_r3_2             = gBattle->player;
                temp_r3_2->position.y = (s32)(temp_r3_2->position.y + motion->pushY);
            }
        }
        motion = BtlList_GetNext(&motion->node);
    } while (motion != NULL);
}

void func_ov021_020f53ec(BtlFieldBoss06UG* ug) {
    s16 temp_r1;

    if (ug->unk_1AC == 0) {
        ug->unk_1AC = 0x64;
    }
    temp_r1 = ug->unk_1AC;
    if ((s32)temp_r1 > 0) {
        func_02026590((void*)&ug->unk_00->shakeX, 0, (u16)temp_r1);
        ug->unk_1AC = (s16)(ug->unk_1AC - 1);
    }
    if ((s32)(ug->unk_1AC) > 0) {
        return;
    }
    func_ov021_020f504c((void*)ug, NULL);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov021_020f5460(TaskPool* pool, Task* task, void* args) {
    Data*             temp_r0_16;
    Data*             temp_r0_2;
    Data*             temp_r0_3;
    Data*             temp_r0_4;
    Data*             temp_r0_7;
    PaletteResource*  resource;
    s32               temp_r4;
    s32               temp_r5;
    s32               var_r2;
    s32               var_r8;
    BattleStage*      camera;
    void*             temp_r1;
    void*             temp_r1_10;
    void*             temp_r1_11;
    void*             temp_r1_12;
    void*             temp_r1_13;
    void*             temp_r1_14;
    void*             temp_r1_15;
    void*             temp_r1_16;
    void*             temp_r1_17;
    void*             temp_r1_18;
    void*             temp_r1_2;
    void*             temp_r1_3;
    PaletteResource** temp_r1_4;
    void*             temp_r1_5;
    void*             temp_r1_6;
    void*             temp_r1_7;
    void*             temp_r1_8;
    void*             temp_r1_9;
    BattleActor*      mainActor;
    BtlFieldBoss06UG* ug;
    void*             var_r0;

    ug     = task->data;
    camera = &gBattle->stages[0];
    MI_CpuSet((void*)ug, 0U, 0x1C4U);
    func_ov021_020f4f24();
    var_r2              = 0;
    data_ov021_020f8064 = ug;
    do {
        ug->paletteFlags[var_r2] = 0;
        var_r2 += 1;
    } while (var_r2 < 4);
    ug->unk_00           = camera;
    camera->flags        = (u16)(camera->flags | 1);
    temp_r0_2            = DatMgr_LoadPackEntry(1, NULL, 0, &data_ov021_020f7550, 1, 0);
    ug->unk_04           = temp_r0_2;
    ug->charResources[0] = BgResMgr_AllocChar32((void*)(*g_BgResourceManagers), (void*)(Data_GetPackEntryData(temp_r0_2, 1)),
                                                g_DisplaySettings.engineState[0].bgSettings[1].charBase, 0, 0x5F00);
    temp_r0_3            = DatMgr_LoadPackEntry(1, NULL, 0, &data_ov021_020f7570, 1, 0);
    ug->unk_08           = temp_r0_3;
    ug->charResources[1] = BgResMgr_AllocChar32((void*)(*g_BgResourceManagers), (void*)(Data_GetPackEntryData(temp_r0_3, 1)),
                                                g_DisplaySettings.engineState[0].bgSettings[3].charBase, 0, 0x7F20);
    DMA_Flush();
    DatMgr_ReleaseData((void*)ug->unk_04);
    DatMgr_ReleaseData((void*)ug->unk_08);
    temp_r0_4  = DatMgr_LoadPackEntry(1, NULL, 0, &data_ov021_020f7550, 2, 0);
    ug->unk_04 = temp_r0_4;
    var_r0     = Data_GetPackEntryData(temp_r0_4, 9);
    var_r8     = 0;
    ug->unk_10 = var_r0;
    do {
        resource  = PaletteMgr_AllocPalette((void*)(*g_PaletteManagers), (void*)ug->unk_10, 0U, var_r8 + 1, 1U);
        temp_r1_4 = &ug->palettes[var_r8];
        var_r8 += 1;
        *temp_r1_4 = resource;
    } while (var_r8 < 4);
    ug->unk_14 = Data_GetPackEntryData(ug->unk_04, 10);
    temp_r0_7  = DatMgr_LoadPackEntry(1, NULL, 0, &data_ov021_020f7570, 3, 0);
    ug->unk_08 = temp_r0_7;
    ug->unk_28 = PaletteMgr_AllocPalette((void*)(*g_PaletteManagers), (void*)(Data_GetPackEntryData(temp_r0_7, 1)), 0U, 0, 1U);
    ug->tiles[0][0] = ((BgResourceData*)(Data_GetPackEntryData(ug->unk_04, 1)))->payload;
    ug->tiles[0][1] = ((BgResourceData*)(Data_GetPackEntryData(ug->unk_04, 2)))->payload;
    ug->tiles[0][2] = ((BgResourceData*)(Data_GetPackEntryData(ug->unk_04, 3)))->payload;
    ug->tiles[0][3] = ((BgResourceData*)(Data_GetPackEntryData(ug->unk_04, 4)))->payload;
    ug->tiles[1][0] = ((BgResourceData*)(Data_GetPackEntryData(ug->unk_04, 5)))->payload;
    ug->tiles[1][1] = ((BgResourceData*)(Data_GetPackEntryData(ug->unk_04, 6)))->payload;
    ug->tiles[1][2] = ((BgResourceData*)(Data_GetPackEntryData(ug->unk_04, 7)))->payload;
    ug->tiles[1][3] = ((BgResourceData*)(Data_GetPackEntryData(ug->unk_04, 8)))->payload;
    func_0200d1d8((void*)&ug->screenMapEntrys[0], 0, 1, NULL, (void*)&ug->tiles[0][0], 2, 2);
    func_0200d1d8((void*)&ug->screenMapEntrys[1], 0, 2, NULL, (void*)&ug->tiles[1][0], 2, 2);
    func_0200d858((void*)&ug->screenMapEntrys[0], 0, 0, 0);
    func_0200d858((void*)&ug->screenMapEntrys[1], 0, 0, 0);
    temp_r0_16      = DatMgr_LoadPackEntry(1, NULL, 0, &data_ov021_020f7570, 2, 0);
    ug->unk_0C      = temp_r0_16;
    ug->tiles[2][0] = ((BgResourceData*)(Data_GetPackEntryData(temp_r0_16, 1)))->payload;
    ug->tiles[2][1] = ((BgResourceData*)(Data_GetPackEntryData(ug->unk_0C, 2)))->payload;
    ug->tiles[2][2] = ((BgResourceData*)(Data_GetPackEntryData(ug->unk_0C, 3)))->payload;
    ug->tiles[2][3] = ((BgResourceData*)(Data_GetPackEntryData(ug->unk_0C, 4)))->payload;
    func_0200d1d8((void*)&ug->screenMapEntrys[2], 0, 3, NULL, (void*)&ug->tiles[2][0], 2, 2);
    func_0200d858((void*)&ug->screenMapEntrys[2], 0, 0, 0);
    gBattle->stages[0].flags = 0;
    BtlStage_SetFieldRect(0, 0x40, 0x60, 0x1C0, 0x1E0);
    camera->floorTop = 0x80000;
    camera->viewTop  = FX_Atan2Idx(0, 0x180);
    camera->viewY    = 0;
    if ((args != NULL) && (*(s32*)args != 0)) {
        func_ov021_020f504c((void*)ug, NULL);
    } else {
        temp_r5               = gBattle->stages[0].width;
        mainActor             = gBattle->player;
        mainActor->position.x = (s32)((temp_r5 / 2));
        mainActor->position.y = (s32)(((gBattle->stages[0].height / 2)) + 0x80000);
        mainActor->position.z = 0;
        BtlStage_SetCameraTarget(0, mainActor->position.x, mainActor->position.y, 0);
        camera->shakeX = -0x80000;
        camera->viewX  = (s32)camera->targetX;
        camera->focusY = (s32)camera->targetY;
        temp_r4        = camera->targetZ;
        camera->focusZ = temp_r4;
        camera->viewY  = (s32)(temp_r4 + (camera->shakeX + camera->focusY));
        func_ov021_020f504c((void*)ug, func_ov021_020f53ec);
    }
    func_ov021_020f51e4((void*)ug);
    BtlCollision_Add((void*)&ug->motions[0], 4, 0x88, 0x60);
    BtlCollision_SetPosition((void*)&ug->motions[0], 0, camera->floorTop + 0x30000, 0);
    BtlCollision_Add((void*)&ug->motions[1], 4, 0x88, 0x60);
    BtlCollision_SetPosition((void*)&ug->motions[1], camera->width, camera->floorTop + 0x30000, 0);
    BtlCollision_Add((void*)&ug->motions[2], 4, 0x60, 0x60);
    BtlCollision_SetPosition((void*)&ug->motions[2], 0, camera->floorTop + 0x68000, 0);
    BtlCollision_Add((void*)&ug->motions[3], 4, 0x60, 0x60);
    BtlCollision_SetPosition((void*)&ug->motions[3], camera->width, camera->floorTop + 0x68000, 0);
    return 1;
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov021_020f5b30(TaskPool* pool, Task* task, void* args) {
    BtlFieldBoss06UGCallback temp_r1;
    BtlFieldBoss06UG*        ug;

    ug = task->data;
    if (gBattle->flags & 0x1000) {
        return 0;
    }
    temp_r1 = ug->state;
    if (temp_r1 != NULL) {
        temp_r1(ug);
    }
    func_ov021_020f534c();
    func_ov021_020f5064((void*)ug->unk_00);
    func_ov021_020f51e4((void*)ug);
    return 1;
}

s32 func_ov021_020f5b8c(TaskPool* pool, Task* task, void* args) {
    return 1;
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov021_020f5b94(TaskPool* pool, Task* task, void* args) {
    s32               var_r4;
    s32               var_r6_2;
    BattleStage*      camera;
    BtlFieldBoss06UG* ug;

    ug     = task->data;
    var_r4 = 0;
    do {
        BtlCollision_Remove(&ug->motions[var_r4]);
        var_r4 += 1;
    } while (var_r4 < 4);
    BgResMgr_ReleaseChar((void*)(*g_BgResourceManagers), (void*)ug->charResources[0]);
    BgResMgr_ReleaseChar((void*)(*g_BgResourceManagers), (void*)ug->charResources[1]);
    var_r6_2 = 0;
    do {
        PaletteMgr_ReleaseResource(*g_PaletteManagers, ug->palettes[var_r6_2]);
        var_r6_2 += 1;
    } while (var_r6_2 < 4);
    PaletteMgr_ReleaseResource((void*)(*g_PaletteManagers), (void*)ug->unk_28);
    ScreenMapper_UnbindLayer(0, 1);
    ScreenMapper_UnbindLayer(0, 2);
    ScreenMapper_UnbindLayer(0, 3);
    DatMgr_ReleaseData((void*)ug->unk_04);
    DatMgr_ReleaseData((void*)ug->unk_08);
    DatMgr_ReleaseData((void*)ug->unk_0C);
    camera        = ug->unk_00;
    camera->flags = (u16)(camera->flags & ~1);
    return 1;
}

s32 func_ov021_020f5c6c(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov021_020f788c;
    return stages.iter[arg3](pool, task, arg2);
}

void func_ov021_020f5cb4(BtlBoss06ShotUG* shot, void (*arg1)(BtlBoss06ShotUG*)) {
    shot->state          = arg1;
    *(s16*)&shot->unk_88 = 0;
}

void func_ov021_020f5cc4(BtlBoss06ShotUG* shot) {
    s32 temp_r0;
    s32 temp_r1_3;

    shot->position.x = (s32)(shot->position.x + FX_Mul(FX_CosIdx(shot->unk_76), shot->unk_80));
    shot->position.y = (s32)(shot->position.y - FX_Mul(FX_SinIdx(shot->unk_76), shot->unk_80));
    if ((gBattle->moveSpeed != 0) && (shot->unk_8C != 0)) {
        if (BtlHit_AttackAt(BtlHit_GetAttackInfo(*(u16*)&shot->unk_7C), (void*)&shot->unk_60, shot->position.x,
                            shot->position.y, shot->position.z) != 0)
        {
            shot->unk_8C = 0;
        }
    }
    shot->unk_88 = (u16)(shot->unk_88 + 1);
    temp_r1_3    = shot->position.x;
    if ((temp_r1_3 >= -0x20000) && (temp_r1_3 <= 0x220000)) {
        temp_r0 = shot->position.y;
        if ((temp_r0 >= 0) && (temp_r0 <= 0x220000)) {
            return;
        }
    }
    shot->unk_90 = 0;
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov021_020f5de8(TaskPool* pool, Task* task, void* args) {
    const BtlBoss06ShotUGParams* params = args;
    s32                          var_r5;
    BtlBoss06ShotUG*             shot;

    shot = task->data;
    MI_CpuSet((void*)shot, 0U, 0x98U);
    shot->unk_90     = 1;
    shot->unk_8C     = 1;
    shot->position.x = (s32)params->position.x;
    shot->position.y = (s32)params->position.y;
    shot->position.z = (s32)params->position.z;
    shot->unk_74     = (u16)params->variant;
    shot->unk_60     = 0;
    shot->unk_64     = 0x64;
    shot->unk_66     = 0x64;
    switch (shot->unk_74) {
        default:
            break;
        case 0:
            shot->unk_76 = 0U;
            break;
        case 1:
            shot->unk_76 = 0xE000U;
            break;
        case 2:
            shot->unk_76 = 0xC000U;
            break;
        case 3:
            shot->unk_76 = 0xA000U;
            break;
        case 4:
            shot->unk_76 = 0x8000U;
            break;
        case 5:
            var_r5       = 0;
            shot->unk_76 = (u16)params->angle;
            break;
    }
    switch (shot->unk_74) {
        default:
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            shot->unk_80 = 0x8000;
            shot->unk_7C = 0x13D;
            shot->unk_7A = 0U;
            BtlSprite_LoadFromTable(2, (void*)&shot->sprite, &data_ov021_020f7578, data_ov021_020f75dc, 4U, 4U, 0x80U);
            BtlSprite_SetAffineTransform((void*)&shot->sprite, (u32)(u16)(0xC000 - shot->unk_76), 0x1000, 0x1000, 0);
            shot->unk_94 = 1;
            break;
        case 5:
            shot->unk_80 = (s32)params->speed;
            shot->unk_7A = (u16)params->phase;
            shot->unk_7C = 0x13C;
            BtlSprite_LoadDirect(2, (void*)&shot->sprite, &data_ov021_020f7588, 1, 3U, 2U, 4U, (u16)var_r5);
            shot->unk_94 = 0;
            break;
    }
    func_ov021_020f5cb4((void*)&shot->sprite, func_ov021_020f5cc4);
    return (shot->unk_90);
}

s32 func_ov021_020f5fc8(TaskPool* pool, Task* task, void* args) {
    BtlBoss06ShotUGCallback temp_r1;
    BtlBoss06ShotUG*        shot;

    shot = task->data;
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 0;
    }
    temp_r1 = shot->state;
    if (temp_r1 != NULL) {
        temp_r1(shot);
    }
    BtlSprite_Update((void*)&shot->sprite);
    return (shot->unk_90);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov021_020f6004(TaskPool* pool, Task* task, void* args) {
    s32              temp_r5;
    s32              temp_r6;
    BtlBoss06ShotUG* shot;

    shot    = task->data;
    temp_r5 = BtlStage_ToScreenX(0, shot->position.x);
    temp_r6 = BtlStage_ToScreenY(0, shot->position.y, shot->position.z);
    if (shot->unk_94 != 0) {
        BtlSprite_SetAffineTransform((void*)&shot->sprite, (u32)(u16)(0xC000 - shot->unk_76), 0x1000, 0x1000, 0);
    }
    BtlSprite_SetPosition((void*)&shot->sprite, temp_r5, temp_r6);
    BtlSprite_SetSortKey((void*)&shot->sprite, 0x208);
    BtlSprite_Render((void*)&shot->sprite);
    return 1;
}

s32 func_ov021_020f6098(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release((void*)((BattleSprite*)task->data));
    return 1;
}

s32 func_ov021_020f60ac(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov021_020f78a8;
    return stages.iter[arg3](pool, task, arg2);
}

void func_ov021_020f60f4(BtlBoss06SwordBom* arg0, void (*arg1)(BtlBoss06SwordBom*)) {
    arg0->state          = arg1;
    *(s16*)&arg0->unk_78 = 0;
    arg0->unk_7A         = 0;
}

void func_ov021_020f6108(BtlBoss06SwordBom* arg0) {
    s32 temp_r2;
    s32 temp_r3_2;

    if (arg0->unk_78 == 0) {
        BtlSprite_SetAnimFromTable((void*)arg0, 0x12U, 1);
    }
    if (SpriteMgr_IsAnimationFinished((void*)((Sprite*)arg0)) == 0) {
        return;
    }
    BtlSprite_Release((void*)arg0);
    temp_r3_2 = (gBattle->stages[0].width / 2);
    temp_r2   = ((BattleActor*)gBattle->player)->position.x;
    if (temp_r2 < (s32)(temp_r3_2 - 0x40000)) {
        arg0->position.x = (s32)(temp_r3_2 - 0x54000);
        arg0->position.y = (s32)(((gBattle->stages[0].height / 2)) + 0xB0000);
    } else if (temp_r2 > (s32)(temp_r3_2 + 0x40000)) {
        arg0->position.x = (s32)(temp_r3_2 + 0x54000);
        arg0->position.y = (s32)(((gBattle->stages[0].height / 2)) + 0xB0000);
    } else {
        arg0->position.x = temp_r3_2;
        arg0->position.y = (s32)(((gBattle->stages[0].height / 2)) + 0x80000);
    }
    arg0->position.z = 0;
    BtlSprite_LoadFromTable(2, (void*)arg0, &data_ov021_020f7578, data_ov021_020f75dc, 5U, 4U, 0x180U);
    arg0->sprite.sprite.animationMode = 2;
    arg0->unk_7C                      = 0;
    func_ov021_020f60f4((void*)arg0, func_ov021_020f6260);
}

void func_ov021_020f6260(BtlBoss06SwordBom* arg0) {
    if (SpriteMgr_IsAnimationFinished((void*)arg0) == 0) {
        return;
    }
    func_ov021_020f60f4((void*)((BattleSprite*)arg0), func_ov021_020f6288);
}

void func_ov021_020f6288(BtlBoss06SwordBom* arg0) {
    if (arg0->unk_78 == 0) {
        BtlSprite_SetAnimFromTable((void*)arg0, 6U, 1);
        BtlEnmMgr_PlaySe(0, 0x31E, arg0->position.x);
    }
    arg0->unk_78 = (u16)(arg0->unk_78 + 1);
    if (SpriteMgr_IsAnimationFinished((void*)((Sprite*)arg0)) == 0) {
        return;
    }
    func_ov021_020f60f4((void*)arg0, func_ov021_020f62ec);
}

void func_ov021_020f62ec(BtlBoss06SwordBom* arg0) {
    if (arg0->unk_78 == 0) {
        BtlSprite_SetAnimFromTable((void*)arg0, 7U, 1);
        BtlEnmMgr_PlaySe(0, 0x31F, arg0->position.x);
    }
    arg0->unk_78 = (u16)(arg0->unk_78 + 1);
    if (SpriteMgr_IsAnimationFinished((void*)((Sprite*)arg0)) == 0) {
        return;
    }
    func_ov021_020f60f4((void*)arg0, func_ov021_020f6350);
}

void func_ov021_020f6350(BtlBoss06SwordBom* arg0) {
    if (arg0->unk_78 == 0) {
        BtlSprite_SetAnimFromTable((void*)arg0, 8U, 0);
    }
    arg0->unk_78 = (u16)(arg0->unk_78 + 1);
    if ((gBattle->moveSpeed != 0) && (arg0->unk_80 != 0)) {
        if (BtlHit_AttackAt(BtlHit_GetAttackInfo(0x13BU), (void*)&arg0->unk_60, arg0->position.x, arg0->position.y,
                            arg0->position.z) != 0)
        {
            arg0->unk_80 = 0;
        }
    }
    if ((u32)(arg0->unk_78) < 0x1EU) {
        return;
    }
    func_ov021_020f60f4((void*)arg0, func_ov021_020f63fc);
}

void func_ov021_020f63fc(BtlBoss06SwordBom* arg0) {
    if (arg0->unk_78 == 0) {
        BtlSprite_SetAnimFromTable((void*)arg0, 9U, 1);
    }
    arg0->unk_78 = (u16)(arg0->unk_78 + 1);
    if (SpriteMgr_IsAnimationFinished((void*)((Sprite*)arg0)) != 0) {
        arg0->unk_84 = 0;
    }
}

s32 func_ov021_020f6440(TaskPool* pool, Task* task, void* args) {
    BtlBoss06SwordBom* bomb;
    const Vec*         position = args;

    bomb = task->data;
    MI_CpuSet((void*)bomb, 0U, 0x88U);
    bomb->unk_84     = 1;
    bomb->unk_80     = 1;
    bomb->unk_7C     = 1;
    bomb->position.x = position->x;
    bomb->position.y = position->y;
    bomb->position.z = position->z;
    bomb->unk_60     = 0;
    bomb->unk_64     = 0x64;
    bomb->unk_66     = 0x64;
    BtlSprite_LoadFromTable(1, (void*)&bomb->sprite, &data_ov021_020f7540, data_ov021_020f7428, 0x13U, 4U, 0x140U);
    func_ov021_020f60f4((void*)&bomb->sprite, func_ov021_020f6108);
    return (bomb->unk_84);
}

s32 func_ov021_020f64e8(TaskPool* pool, Task* task, void* args) {
    BtlBoss06SwordBomCallback temp_r1;
    BtlBoss06SwordBom*        bomb;

    bomb = task->data;
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 0;
    }
    temp_r1 = bomb->state;
    if (temp_r1 != NULL) {
        temp_r1(bomb);
    }
    BtlSprite_Update((void*)&bomb->sprite);
    return (bomb->unk_84);
}

s32 func_ov021_020f6524(TaskPool* pool, Task* task, void* args) {
    s32                temp_r1;
    BtlBoss06SwordBom* bomb;

    bomb    = task->data;
    temp_r1 = bomb->position.x;
    if (bomb->unk_7C != 0) {
        BtlSprite_SetPosition((void*)&bomb->sprite, BtlStage_ToScreenX(1, temp_r1),
                              BtlStage_ToScreenY(1, bomb->position.y, bomb->position.z));
        BtlSprite_SetSortKey((void*)&bomb->sprite, bomb->position.y);
        BtlSprite_Render((void*)&bomb->sprite);
    } else {
        BtlSprite_SetPosition((void*)&bomb->sprite, BtlStage_ToScreenX(0, temp_r1),
                              BtlStage_ToScreenY(0, bomb->position.y, bomb->position.z));
        BtlSprite_SetSortKey((void*)&bomb->sprite, 0x1F4);
        BtlSprite_Render((void*)&bomb->sprite);
    }
    return 1;
}

s32 func_ov021_020f65c8(TaskPool* pool, Task* task, void* args) {
    BtlSprite_Release((void*)((BattleSprite*)task->data));
    return 1;
}

s32 func_ov021_020f65dc(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov021_020f78c4;
    return stages.iter[arg3](pool, task, arg2);
}

void func_ov021_020f6624(BtlBoss06BindShot* shot, void (*arg1)(BtlBoss06BindShot*)) {
    BtlEnmAi_ResetState((void*)shot);
    shot->unk_1D4 = arg1;
    shot->unk_1D0 = 0;
    shot->unk_1C8 = 0;
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov021_020f6648(BtlBoss06BindShot* shot) {
    u16          temp_r2_2;
    u16          var_r0;
    BattleActor* mainActor;

    mainActor = gBattle->player;
    temp_r2_2 = shot->unk_1E0;
    if ((u32)(u16)(temp_r2_2 - FX_Atan2Idx(mainActor->position.y - shot->actor.position.y,
                                           mainActor->position.x - shot->actor.position.x)) < 0x8000U)
    {
        var_r0 = temp_r2_2 - 0x200;
    } else {
        var_r0 = temp_r2_2 + 0x200;
    }
    shot->unk_1E0 = var_r0;
}

void func_ov021_020f66a8(BtlBoss06BindShot* shot, s32 arg1) {
    shot->actor.position.x += FX_Mul(FX_CosIdx(shot->unk_1E0), arg1);
    shot->actor.position.y += FX_Mul(FX_SinIdx(shot->unk_1E0), arg1);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov021_020f6724(BtlBoss06BindShot* shot) {
    s32 temp_r1;
    s32 temp_r3;
    s32 var_r4;
    s32 var_r5;
    s32 var_r6;
    u16 temp_r2;
    u16 var_r0;

    temp_r1 = gBattle->stages[0].height;
    temp_r3 = gBattle->stages[0].width;
    var_r5  = ((s32)(temp_r3 + ((u32)temp_r3 >> 0x1F)) >> 1) - shot->actor.position.x;
    var_r6  = (((s32)(temp_r1 + ((u32)temp_r1 >> 0x1F)) >> 1) + 0x20000) - shot->actor.position.y;
    var_r4  = 0;
    temp_r2 = shot->unk_1E0;
    if ((u32)(u16)(temp_r2 - FX_Atan2Idx(var_r6, var_r5)) < 0x8000U) {
        var_r0 = temp_r2 - 0x200;
    } else {
        var_r0 = temp_r2 + 0x200;
    }
    if (var_r5 < 0) {
        var_r5 = 0 - var_r5;
    }
    shot->unk_1E0 = var_r0;
    if (var_r5 < 0x3000) {
        if (var_r6 < 0) {
            var_r6 = 0 - var_r6;
        }
        if (var_r6 < 0x3000) {
            var_r4 = 1;
        }
    }
    return var_r4;
}

void func_ov021_020f67c0(BtlBoss06BindShot* shot) {
    func_ov021_020f6648((void*)shot);
    func_ov021_020f66a8((void*)shot, 0x3000);
    if (shot->unk_1D8 == 0) {
        func_ov021_020f6624((void*)shot, func_ov021_020f6a50);
    } else if ((gBattle->moveSpeed != 0) &&
               (BtlHit_AttackAt(BtlHit_GetAttackInfo(0x13FU), (void*)&shot->unk_1C0, shot->actor.position.x,
                                shot->actor.position.y, shot->actor.position.z) != 0))
    {
        func_ov021_020f6624((void*)shot, func_ov021_020f68ac);
        shot->unk_1E2      = (s16)gBattle->moveSpeed;
        gBattle->moveSpeed = 0;
        gBoss06BindMode    = 2;
        BtlEnmMgr_PlaySe(0, 0x324, shot->actor.position.x);
    }
    shot->unk_1D8 = (s32)(shot->unk_1D8 - 1);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov021_020f68ac(BtlBoss06BindShot* shot) {
    s32          temp_r1;
    s32          temp_r2;
    s32          temp_r2_2;
    BattleActor* mainActor;

    mainActor     = gBattle->player;
    temp_r2       = shot->unk_1DC + 0x80;
    shot->unk_1DC = temp_r2;
    if (temp_r2 >= 0x2000) {
        shot->unk_1DC = 0x2000;
        func_ov021_020f6624((void*)shot, func_ov021_020f694c);
        shot->actor.flags = shot->actor.flags & ~0x10 & ~0x20;
        BtlCollision_SetDisabled((void*)&shot->collider, 0);
    }
    temp_r1               = mainActor->position.x;
    mainActor->position.x = (s32)(temp_r1 + ((s32)(shot->actor.position.x - temp_r1) >> 1));
    temp_r2_2             = mainActor->position.y + ((s32)(shot->actor.position.y - mainActor->position.y) >> 1);
    mainActor->position.y = temp_r2_2;
    BtlStage_SetCameraTarget(0, mainActor->position.x, temp_r2_2, 0);
}

void func_ov021_020f694c(BtlBoss06BindShot* shot) {
    s32          temp_r2;
    BattleActor* mainActor;

    mainActor = gBattle->player;
    if (shot->unk_1C8 == 0) {
        shot->unk_1DC = 0x1000;
        BtlSprite_SetAnimFromTable((void*)&shot->sprite, 1U, 0);
    }
    if (func_ov021_020f6724((void*)shot) != 0) {
        gBoss06BindMode = 3;
        func_ov021_020f6624((void*)shot, func_ov021_020f69ec);
    }
    func_ov021_020f66a8((void*)shot, 0x800);
    mainActor->position.x = (s32)shot->actor.position.x;
    temp_r2               = shot->actor.position.y;
    mainActor->position.y = temp_r2;
    BtlStage_SetCameraTarget(0, mainActor->position.x, temp_r2, 0);
}

void func_ov021_020f69ec(BtlBoss06BindShot* shot) {
    BattleActor* mainActor;

    mainActor             = gBattle->player;
    shot->unk_1C8         = (s32)(shot->unk_1C8 + 1);
    mainActor->position.x = (s32)shot->actor.position.x;
    mainActor->position.y = (s32)shot->actor.position.y;
    if ((s32)(shot->unk_1C8) > 0xF0) {
        func_ov021_020f6624((void*)shot, func_ov021_020f6a50);
    }
    BtlStage_SetCameraTarget(0, mainActor->position.x, mainActor->position.y, 0);
}

void func_ov021_020f6a50(BtlBoss06BindShot* shot) {
    if (shot->unk_1C8 == 0) {
        shot->unk_1D8 = -1;
        BtlSprite_SetAnimFromTable((void*)&shot->sprite, 2U, 1);
        BtlEnmMgr_PlaySe(0, 0x323, shot->actor.position.x);
        if (gBattle->moveSpeed == 0) {
            gBattle->moveSpeed = shot->unk_1E2;
        }
    }
    shot->unk_1C8 = (s32)(shot->unk_1C8 + 1);
    if (SpriteMgr_IsAnimationFinished((void*)&shot->sprite) == 0) {
        return;
    }
    gBoss06BindMode = 0;
    shot->unk_1EC   = 0;
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov021_020f6ae8(TaskPool* pool, Task* task, void* args) {
    BattleEnemySpawn*  cmd       = args;
    u16                angles[4] = {0xE000, 0, 0x8000, 0xA000};
    BattleSpriteDesc*  temp_r4;
    BtlBoss06BindShot* shot;

    shot = task->data;
    MI_CpuSet((void*)shot, 0U, 0x1F0U);
    shot->unk_1E0 = angles[cmd->sprite];
    cmd->sprite   = 0;
    BtlEnmMgr_InitActor((void*)shot, (void*)args);
    temp_r4       = BtlEnmMgr_GetSpriteDesc((void*)shot);
    shot->unk_1E8 = 1;
    shot->unk_1EC = 1;
    shot->unk_1E4 = 0;
    shot->unk_1D8 = 0xB4;
    shot->unk_1DC = 0x1000;
    shot->unk_1C0 = 0;
    shot->unk_1C4 = 0x64;
    shot->unk_1C6 = 0x64;
    BtlEnmAi_AddToMainList((void*)shot);
    shot->actor.flags |= 0x30;
    BtlSprite_LoadFromTable(2, (void*)&shot->sprite, temp_r4->iden, temp_r4->table, (u16)(s32)(temp_r4->entry),
                            (u16)(s32)(temp_r4->paletteEntry), (u16)(s32)(temp_r4->charTiles));
    BtlCollision_Add((void*)&shot->collider, 1, (s32)(shot->actor.radius), (s32)(shot->actor.height));
    BtlCollision_SetDisabled((void*)&shot->collider, 1);
    func_ov021_020f6624((void*)((BattleActor*)shot), func_ov021_020f67c0);
    gBoss06BindMode = 1;
    return 1;
}

s32 func_ov021_020f6c24(TaskPool* pool, Task* task, void* args) {
    BtlBoss06BindShotCallback temp_r1;
    BtlBoss06BindShot*        shot;

    shot = task->data;
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 0;
    }
    switch (CombatActor_PopPendingCommand((void*)&shot->actor)) {
        case 1:
        case 2:
            break;
        case 3:
            BtlCollision_SetDisabled((void*)&shot->collider, 1);
            func_ov021_020f6624((void*)&shot->actor, func_ov021_020f6a50);
            break;
    }
    if ((shot->unk_1D4 != func_ov021_020f6a50) && (gBoss06BindMode == 4)) {
        func_ov021_020f6624((void*)&shot->actor, func_ov021_020f6a50);
    }
    temp_r1 = shot->unk_1D4;
    if (temp_r1 != NULL) {
        temp_r1((void*)shot);
    }
    BtlCollision_SetPosition((void*)&shot->collider, shot->actor.position.x, shot->actor.position.y, shot->actor.position.z);
    BtlSprite_Update((void*)&shot->sprite);
    return (shot->unk_1EC);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov021_020f6cd8(TaskPool* pool, Task* task, void* args) {
    s16                temp_r5_2;
    s16                temp_r7;
    s32                temp_r2;
    s32                temp_r5;
    s32                temp_r6;
    BtlBoss06BindShot* shot;

    shot    = task->data;
    temp_r6 = BtlStage_ToScreenX(0, shot->actor.position.x);
    temp_r2 = shot->unk_1DC;
    temp_r5 = BtlStage_ToScreenY(0, shot->actor.position.y, shot->actor.position.z);
    BtlSprite_SetAffineTransform((void*)&shot->sprite, 0U, temp_r2, temp_r2, 1);
    temp_r7   = (s16)(u16)temp_r5;
    temp_r5_2 = (s16)(u16)temp_r6;
    BtlSprite_SetPosition((void*)&shot->sprite, (s32)temp_r5_2, (s32)temp_r7);
    shot->actor.screenX = temp_r5_2;
    shot->actor.screenY = temp_r7;
    BtlSprite_SetSortKey((void*)&shot->sprite, 0x190);
    BtlSprite_Render((void*)&shot->sprite);
    return 1;
}

s32 func_ov021_020f6d74(TaskPool* pool, Task* task, void* args) {
    BtlBoss06BindShot* shot;

    shot            = task->data;
    gBoss06BindMode = 0;
    if (gBattle->moveSpeed == 0) {
        gBattle->moveSpeed = shot->unk_1E2;
    }
    BtlCollision_Remove((void*)&shot->collider);
    BtlSprite_Release((void*)&shot->sprite);
    BtlEnmAi_RemoveFromMainList((void*)shot);
    return 1;
}

s32 func_ov021_020f6dd0(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov021_020f78dc;
    return stages.iter[arg3](pool, task, arg2);
}

// Nonmatching: Recovered C; instruction matching remains.
s32 func_ov021_020f6e18(BtlBoss06Backdrop* arg0, u16 arg1) {
    Data*         temp_r0;
    Data*         temp_r0_3;
    s32           temp_r4;
    NNSG3dResTex* tex;
    NNSG3dResTex* tex2;

    temp_r4            = arg1 * 2;
    arg0->position.x   = 0x80000;
    arg0->position.y   = 0x60000;
    temp_r0            = DatMgr_LoadRawData(2, NULL, 0, (BinIdentifier*)&data_ov021_020f7910[temp_r4]);
    arg0->resources[0] = temp_r0;
    tex                = func_0202bd5c((void*)temp_r0->buffer);
    func_02001b44(1, 0x1C000, (void*)((u8*)tex + tex->texOfsData), 0x4000);
    func_02001b44(2, 0x3E00, (void*)((u8*)tex + tex->plttOfsData), 0x200);
    temp_r0_3          = DatMgr_LoadRawData(2, NULL, 0, (BinIdentifier*)&data_ov021_020f7910[temp_r4 + 1]);
    arg0->resources[1] = temp_r0_3;
    tex2               = func_0202bd5c((void*)temp_r0_3->buffer);
    func_02001b44(1, 0x18000, (void*)((u8*)tex2 + tex2->texOfsData), 0x4000);
    func_02001b44(2, 0x3DC0, (void*)((u8*)tex2 + tex2->plttOfsData), 0x40);
    return 1;
}

// Nonmatching: typed const parameters fold to immediates; register allocation and scheduling differ.
void func_ov021_020f6ef4(BtlBoss06Backdrop* arg0, u32 arg1) {
    u32                                paletteBase[2];
    GXTexFmt                           textureFormat[2];
    u32                                textureBase[2];
    const BtlBoss06BackdropDrawParams* params = &data_ov021_020f78f8;
    s32                                sinAngle;
    s32                                cosAngle;
    s32                                i;
    u32                                polygonId;

    paletteBase[0]   = params->paletteBase[0];
    paletteBase[1]   = params->paletteBase[1];
    textureFormat[0] = params->textureFormat[0];
    textureFormat[1] = params->textureFormat[1];
    textureBase[0]   = params->textureBase[0];
    textureBase[1]   = params->textureBase[1];
    sinAngle         = FX_SinCosTable_[0];
    cosAngle         = FX_SinCosTable_[1];
    polygonId        = 0;
    for (i = 0; i < 2; i++, polygonId += 0x01000000) {
        G3_PushMtx();
        G3_Translate(arg0->position.x, arg0->position.y, 0);
        REG_GFX_FIFO_MATRIX_SCALE = 0x80000;
        REG_GFX_FIFO_MATRIX_SCALE = 0x80000;
        REG_GFX_FIFO_MATRIX_SCALE = 0x1000;
        func_020370cc(sinAngle, cosAngle);
        REG_GFX_FIFO_TEXTURE_PARAM = (textureFormat[i] << 26) | (textureBase[i] >> 3) | 0x62400000;
        G3_TexPlttBase(paletteBase[i], textureFormat[i]);
        REG_GFX_FIFO_POLYGON_ATTR = polygonId | 0xC0 | (arg1 << 16);
        G3_Begin(1);
        REG_GFX_FIFO_VERTEX_TEXCOORD = 0;
        G3_Vtx(0xF800, 0xF800, 0);
        REG_GFX_FIFO_VERTEX_TEXCOORD = 0x08000000;
        (*(vu32*)(REG_BASE | 0x494)) = 0x0800F800;
        REG_GFX_FIFO_VERTEX_TEXCOORD = 0x08000800;
        (*(vu32*)(REG_BASE | 0x494)) = 0x08000800;
        REG_GFX_FIFO_VERTEX_TEXCOORD = 0x800;
        (*(vu32*)(REG_BASE | 0x494)) = 0xF8000800;
        G3_End();
        G3_PopMtx(1);
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov021_020f70f4(BtlBoss06Backdrop* backdrop, u16 arg1) {
    const u16* subPalette;

    s32           temp_r10;
    s32           temp_r10_2;
    s32           var_r11;
    s32           var_r1;
    u16           temp_r0_4;
    u16           temp_r1;
    u16           temp_r3;
    u16           temp_r3_2;
    u16           temp_r6;
    u16           temp_r9;
    u32           temp_r0_2;
    u32           temp_r3_3;
    u32           temp_r5;
    u32           temp_r6_2;
    u32           temp_r6_3;
    u32           temp_r7;
    u32           temp_r8;
    u32           temp_r8_2;
    const u16*    mainPalette;
    NNSG3dResTex* tex;
    NNSG3dResTex* tex2;
    tex         = func_0202bd5c(backdrop->resources[0]->buffer);
    var_r11     = 0;
    mainPalette = (const u16*)((const u8*)tex + tex->plttOfsData);
    do {
        temp_r10 = var_r11;
        temp_r1  = mainPalette[temp_r10];
        var_r11 += 1;
        temp_r3                              = ((s32)temp_r1 >> 5) & 0x1F;
        temp_r0_2                            = temp_r1 << 6;
        temp_r8                              = (0x1F - (temp_r0_2 >> 0x10)) * arg1;
        temp_r6                              = temp_r1 & 0x1F;
        temp_r7                              = (0x1F - temp_r3) * arg1;
        temp_r6_2                            = (0x1F - temp_r6) * arg1;
        data_ov021_020f80a8.colors[temp_r10] = ((u32)(((temp_r7 / 31) + temp_r3) << 0x10) >> 0xB) +
                                               ((u32)(((temp_r8 / 31) + (temp_r0_2 >> 0x10)) << 0x10) >> 6) +
                                               (u16)((temp_r6_2 / 31) + temp_r6);
    } while (var_r11 < 0x100);
    func_02001b44(2, 0x3E00, data_ov021_020f80a8.colors, 0x200);
    tex2       = func_0202bd5c(backdrop->resources[1]->buffer);
    var_r1     = 0;
    subPalette = (const u16*)((const u8*)tex2 + tex2->plttOfsData);
    do {
        temp_r10_2 = var_r1;
        temp_r3_2  = subPalette[temp_r10_2];
        var_r1 += 1;
        temp_r9                         = ((s32)temp_r3_2 >> 5) & 0x1F;
        temp_r6_3                       = (0x1F - temp_r9) * arg1;
        temp_r0_4                       = temp_r3_2 & 0x1F;
        temp_r3_3                       = temp_r3_2 << 6;
        temp_r8_2                       = (0x1F - (temp_r3_3 >> 0x10)) * arg1;
        temp_r5                         = (0x1F - temp_r0_4) * arg1;
        data_ov021_020f8068[temp_r10_2] = ((u32)(((temp_r6_3 / 31) + temp_r9) << 0x10) >> 0xB) +
                                          ((u32)(((temp_r8_2 / 31) + (temp_r3_3 >> 0x10)) << 0x10) >> 6) +
                                          (u16)((temp_r5 / 31) + temp_r0_4);
    } while (var_r1 < 0x20);
    func_02001b44(2, 0x3DC0, data_ov021_020f8068, 0x40);
}

void func_ov021_020f72c8(BtlBoss06Backdrop* arg0) {
    DatMgr_ReleaseData((void*)arg0->resources[0]);
    DatMgr_ReleaseData((void*)arg0->resources[1]);
}
