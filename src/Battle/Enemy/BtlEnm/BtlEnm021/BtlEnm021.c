#include "Battle/Core/BtlSprite.h"
#include "Engine/File/BinMgr.h"

static char data_ov009_02124868[28] = "Apl_Mot/Grp_BtlEnm021b.bin";
static char data_ov009_02124884[28] = "Apl_Mot/Grp_BtlEnm021a.bin";
static char data_ov009_0212484c[28] = "Apl_Mot/Grp_BtlEnm021.bin";

static const BinIdentifier data_ov009_02122894[3] = {
    {3, data_ov009_0212484c},
    {3, data_ov009_02124884},
    {3, data_ov009_02124868},
};

static const BattleSpriteAnim data_ov009_021228ac[20] = {
    { 1,  3,  2, 0},
    { 1,  3,  2, 1},
    { 1,  3,  2, 2},
    { 1,  3,  2, 3},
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
    {13, 15, 14, 0},
    {13, 15, 14, 1},
    {13, 15, 14, 2},
    {13, 15, 14, 3},
    {13, 15, 14, 4},
    {16, 18, 17, 0},
};

static const BattleSpriteDesc data_ov009_02122874 = {&data_ov009_02122894[0], data_ov009_021228ac, 0, 19, 80};
static const BattleSpriteDesc data_ov009_02122864 = {&data_ov009_02122894[1], data_ov009_021228ac, 0, 16, 80};
static const BattleSpriteDesc data_ov009_02122884 = {&data_ov009_02122894[2], data_ov009_021228ac, 0, 19, 144};

const BattleSpriteDesc* data_ov009_02124840[3] = {
    &data_ov009_02122874,
    &data_ov009_02122864,
    &data_ov009_02122884,
};
