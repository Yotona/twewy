#include "Battle/Core/BtlSprite.h"
#include "Engine/File/BinMgr.h"

static const BattleSpriteDesc data_ov009_02123b88;
static const BattleSpriteDesc data_ov009_02123ba8;

static char data_ov009_02125250[28] = "Apl_Suy/Grp_BtlEnm019.bin";
static char data_ov009_021252a4[28] = "Apl_Suy/Grp_BtlEnm019a.bin";
static char data_ov009_0212526c[28] = "Apl_Suy/Grp_BtlEnm019c.bin";
static char data_ov009_02125288[28] = "Apl_Suy/Grp_BtlEnm019b.bin";

const BinIdentifier data_ov009_02123bb8[4] = {
    {3, data_ov009_02125250},
    {3, data_ov009_02125288},
    {3, data_ov009_021252a4},
    {3, data_ov009_0212526c},
};

static const BattleSpriteAnim data_ov009_02123bd8[20] = {
    { 1,  3,  2, 0},
    { 1,  3,  2, 1},
    { 1,  3,  2, 2},
    { 1,  3,  2, 3},
    { 1,  3,  2, 0},
    { 4,  6,  5, 0},
    { 4,  6,  5, 1},
    { 4,  6,  5, 2},
    { 7,  9,  8, 0},
    { 7,  9,  8, 1},
    { 7,  9,  8, 2},
    { 7,  9,  8, 3},
    { 7,  9,  8, 4},
    {10, 12, 11, 0},
    {13, 15, 14, 0},
    { 1,  3,  2, 0},
    { 1,  3,  2, 0},
    { 1,  3,  2, 0},
    {16, 18, 17, 0},
    {16, 18, 17, 1},
};

static const BattleSpriteAnim data_ov009_02123c78[20] = {
    { 1,  3,  2, 0},
    { 1,  3,  2, 1},
    { 1,  3,  2, 2},
    { 1,  3,  2, 3},
    { 1,  3,  2, 0},
    { 4,  6,  5, 0},
    { 4,  6,  5, 1},
    { 4,  6,  5, 2},
    { 7,  9,  8, 0},
    { 7,  9,  8, 1},
    { 7,  9,  8, 2},
    { 7,  9,  8, 3},
    { 7,  9,  8, 4},
    {10, 12, 11, 0},
    {13, 15, 14, 0},
    {16, 18, 17, 0},
    {16, 18, 17, 1},
    {16, 18, 17, 2},
    {19, 21, 20, 0},
    {19, 21, 20, 1},
};

static const BattleSpriteDesc data_ov009_02123b98 = {&data_ov009_02123bb8[3], data_ov009_02123c78, 19, 25, 128};
static const BattleSpriteDesc data_ov009_02123b78 = {&data_ov009_02123bb8[0], data_ov009_02123bd8, 0, 22, 96};

const BattleSpriteDesc* data_ov009_02125240[4] = {
    &data_ov009_02123b78,
    &data_ov009_02123b88,
    &data_ov009_02123ba8,
    &data_ov009_02123b98,
};

static const BattleSpriteDesc data_ov009_02123ba8 = {&data_ov009_02123bb8[2], data_ov009_02123bd8, 19, 22, 96};
static const BattleSpriteDesc data_ov009_02123b88 = {&data_ov009_02123bb8[1], data_ov009_02123c78, 0, 25, 128};
