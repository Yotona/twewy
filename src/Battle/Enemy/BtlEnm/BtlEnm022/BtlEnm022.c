#include "Battle/Core/BtlSprite.h"
#include "Engine/File/BinMgr.h"

static char data_ov009_02124ea8[28] = "Apl_Mor/Grp_BtlEnm022a.bin";
static char data_ov009_02124e8c[28] = "Apl_Mor/Grp_BtlEnm022.bin";

static const BinIdentifier data_ov009_0212356c[2] = {
    {3, data_ov009_02124e8c},
    {3, data_ov009_02124ea8},
};

static const BattleSpriteAnim data_ov009_0212357c[26] = {
    { 4,  6,  5,  0},
    { 4,  6,  5,  1},
    { 7,  9,  8,  0},
    { 7,  9,  8,  1},
    { 7,  9,  8,  2},
    { 7,  9,  8,  3},
    { 7,  9,  8,  4},
    { 7,  9,  8,  5},
    { 7,  9,  8,  6},
    {10, 12, 11,  0},
    {10, 12, 11,  1},
    {10, 12, 11,  2},
    {10, 12, 11,  3},
    {10, 12, 11,  4},
    {10, 12, 11,  5},
    {10, 12, 11,  6},
    {10, 12, 11,  7},
    {10, 12, 11,  8},
    {10, 12, 11,  9},
    {10, 12, 11, 10},
    {13, 15, 14,  0},
    {19, 21, 20,  0},
    {37, 39, 38,  0},
    {37, 39, 38,  1},
    {37, 39, 38,  2},
    {37, 39, 38,  3},
};

static const BattleSpriteDesc data_ov009_0212354c = {&data_ov009_0212356c[0], data_ov009_0212357c, 0, 37, 96};
static const BattleSpriteDesc data_ov009_0212355c = {&data_ov009_0212356c[1], data_ov009_0212357c, 0, 43, 96};

const BattleSpriteDesc* data_ov009_02124e84[2] = {
    &data_ov009_0212354c,
    &data_ov009_0212355c,
};
