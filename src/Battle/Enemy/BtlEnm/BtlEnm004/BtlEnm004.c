#include "Battle/Core/BtlSprite.h"
#include "Engine/File/BinMgr.h"

static char data_ov009_02124d7c[28] = "Apl_Mor/Grp_BtlEnm004a.bin";
static char data_ov009_02124d60[28] = "Apl_Mor/Grp_BtlEnm004.bin";

const BinIdentifier data_ov009_021232d8[2] = {
    {3, data_ov009_02124d60},
    {3, data_ov009_02124d7c},
};

static const BattleSpriteAnim data_ov009_021232e8[13] = {
    { 1,  3,  2, 1},
    { 1,  3,  2, 0},
    { 4,  6,  5, 0},
    { 4,  6,  5, 1},
    { 4,  6,  5, 2},
    { 4,  6,  5, 3},
    { 4,  6,  5, 4},
    { 7,  9,  8, 0},
    { 7,  9,  8, 1},
    { 7,  9,  8, 2},
    {10, 12, 11, 0},
    {10, 12, 11, 1},
    {10, 12, 11, 2},
};

static const BattleSpriteDesc data_ov009_021232b8 = {&data_ov009_021232d8[0], data_ov009_021232e8, 0, 13, 64};
static const BattleSpriteDesc data_ov009_021232c8 = {&data_ov009_021232d8[1], data_ov009_021232e8, 0, 13, 64};

const BattleSpriteDesc* data_ov009_02124d58[2] = {
    &data_ov009_021232b8,
    &data_ov009_021232c8,
};
