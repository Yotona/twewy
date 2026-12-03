#include "Battle/Enemy/BtlEnm/BtlEnm024.h"

static char data_ov009_02124a40[28] = "Apl_Hor/Grp_BtlEnm024.bin";
static char data_ov009_02124a5c[28] = "Apl_Hor/Grp_BtlEnm024a.bin";
static char data_ov009_02124a78[28] = "Apl_Hor/Grp_BtlEnm024b.bin";

static const BinIdentifier data_ov009_02122c84[3] = {
    {3, data_ov009_02124a40},
    {3, data_ov009_02124a5c},
    {3, data_ov009_02124a78},
};

static const BattleSpriteAnim data_ov009_02122c9c[5] = {
    { 7,  9,  8, 0},
    {10, 12, 11, 0},
    {10, 12, 11, 1},
    {10, 12, 11, 2},
    {10, 12, 11, 3},
};

static const BattleSpriteAnim data_ov009_02122cc4[31] = {
    {1, 3, 2,  0},
    {1, 3, 2,  1},
    {1, 3, 2,  2},
    {1, 3, 2,  3},
    {1, 3, 2,  4},
    {4, 6, 5,  0},
    {4, 6, 5,  1},
    {4, 6, 5,  2},
    {4, 6, 5,  3},
    {4, 6, 5,  4},
    {4, 6, 5,  5},
    {4, 6, 5,  6},
    {4, 6, 5,  7},
    {4, 6, 5,  8},
    {4, 6, 5,  9},
    {4, 6, 5, 10},
    {4, 6, 5, 11},
    {4, 6, 5, 12},
    {4, 6, 5, 13},
    {4, 6, 5, 14},
    {4, 6, 5, 15},
    {4, 6, 5, 16},
    {4, 6, 5, 17},
    {4, 6, 5, 18},
    {4, 6, 5, 19},
    {4, 6, 5, 20},
    {4, 6, 5, 21},
    {4, 6, 5, 22},
    {4, 6, 5, 23},
    {4, 6, 5, 24},
    {4, 6, 5, 25},
};

static const BattleSpriteDesc data_ov009_02122c64 = {&data_ov009_02122c84[2], data_ov009_02122cc4, 0, 13, 152};
static const BattleSpriteDesc data_ov009_02122c54 = {&data_ov009_02122c84[1], data_ov009_02122cc4, 0, 13, 152};
static const BattleSpriteDesc data_ov009_02122c74 = {&data_ov009_02122c84[0], data_ov009_02122cc4, 0, 13, 104};

const BattleSpriteDesc* data_ov009_02124a34[3] = {
    &data_ov009_02122c74,
    &data_ov009_02122c54,
    &data_ov009_02122c64,
};

const BinIdentifier* func_ov009_020f6f88(s32 index) {
    return &data_ov009_02122c84[index];
}

const BattleSpriteAnim* func_ov009_020f6f98(void) {
    return data_ov009_02122c9c;
}
