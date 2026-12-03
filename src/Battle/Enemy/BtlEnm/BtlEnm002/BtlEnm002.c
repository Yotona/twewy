#include "Battle/Core/BtlSprite.h"
#include "Engine/File/BinMgr.h"

static const BinIdentifier    data_ov009_0212317c[2];
static const BattleSpriteAnim data_ov009_021231bc[15];

static char data_ov009_02124cec[28] = "Apl_Mor/Grp_BtlEnm002a.bin";
static char data_ov009_02124cd0[28] = "Apl_Mor/Grp_BtlEnm002.bin";

static const BattleSpriteDesc data_ov009_021231ac = {&data_ov009_0212317c[1], data_ov009_021231bc, 0, 22, 72};

static const BattleSpriteAnim data_ov009_021231bc[15] = {
    { 1,  3,  2, 0},
    { 4,  6,  5, 0},
    { 7,  9,  8, 0},
    { 7,  9,  8, 1},
    { 7,  9,  8, 2},
    { 7,  9,  8, 3},
    { 7,  9,  8, 4},
    {10, 12, 11, 0},
    {10, 12, 11, 1},
    {10, 12, 11, 2},
    {10, 12, 11, 3},
    {10, 12, 11, 4},
    {10, 12, 11, 5},
    {13, 15, 14, 0},
    {13, 15, 14, 1},
};

static const BattleSpriteDesc data_ov009_0212318c = {&data_ov009_0212317c[0], data_ov009_021231bc, 0, 22, 72};

static const BinIdentifier data_ov009_0212317c[2] = {
    {3, data_ov009_02124cd0},
    {3, data_ov009_02124cec},
};

static const BattleSpriteDesc data_ov009_0212319c = {&data_ov009_0212317c[0], data_ov009_021231bc, 0, 23, 72};

const BattleSpriteDesc* data_ov009_02124cc4[3] = {
    &data_ov009_0212318c,
    &data_ov009_021231ac,
    &data_ov009_0212319c,
};
