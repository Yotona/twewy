#include "Battle/Core/BtlSprite.h"
#include "Engine/File/BinMgr.h"

static const BattleSpriteDesc data_ov009_021233a8;
static const BattleSpriteDesc data_ov009_021233c8;
static const BattleSpriteDesc data_ov009_02123398;

static char data_ov009_02124dd0[28] = "Apl_Mor/Grp_BtlEnm011.bin";

const BinIdentifier data_ov009_02123390[1] = {
    {3, data_ov009_02124dd0},
};

static const BattleSpriteAnim data_ov009_021233d8[17] = {
    { 1,  3,  2, 0},
    { 4,  6,  5, 0},
    { 1,  3,  2, 0},
    { 1,  3,  2, 1},
    { 7,  9,  8, 0},
    { 7,  9,  8, 1},
    { 7,  9,  8, 2},
    { 7,  9,  8, 3},
    { 7,  9,  8, 4},
    {10, 12, 11, 0},
    {10, 12, 11, 1},
    {10, 12, 11, 2},
    {13, 15, 14, 0},
    {13, 15, 14, 1},
    { 1,  3,  2, 2},
    { 1,  3,  2, 3},
    {16, 18, 17, 0},
};

static const BattleSpriteDesc data_ov009_021233b8 = {&data_ov009_02123390[0], data_ov009_021233d8, 0, 21, 128};

const BattleSpriteDesc* data_ov009_02124dc0[4] = {
    &data_ov009_021233a8,
    &data_ov009_021233c8,
    &data_ov009_021233b8,
    &data_ov009_02123398,
};

static const BattleSpriteDesc data_ov009_021233c8 = {&data_ov009_02123390[0], data_ov009_021233d8, 0, 20, 128};
static const BattleSpriteDesc data_ov009_021233a8 = {&data_ov009_02123390[0], data_ov009_021233d8, 0, 19, 128};
static const BattleSpriteDesc data_ov009_02123398 = {&data_ov009_02123390[0], data_ov009_021233d8, 0, 19, 128};
