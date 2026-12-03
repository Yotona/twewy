#include "Battle/Core/BtlSprite.h"
#include "Engine/File/BinMgr.h"

static char data_ov009_02125570[28] = "Apl_Mor/Grp_BtlEnm003.bin";
static char data_ov009_0212558c[28] = "Apl_Mor/Grp_BtlEnm003a.bin";
static char data_ov009_021255a8[28] = "Apl_Mor/Grp_BtlEnm003b.bin";

const BinIdentifier data_ov009_02124610[3] = {
    {3, data_ov009_02125570},
    {3, data_ov009_0212558c},
    {3, data_ov009_021255a8},
};

static const BattleSpriteAnim data_ov009_02124628[14] = {
    { 1,  3,  2, 0},
    { 4,  6,  5, 0},
    { 7,  9,  8, 0},
    { 7,  9,  8, 1},
    { 7,  9,  8, 2},
    { 7,  9,  8, 3},
    { 7,  9,  8, 4},
    {10, 12, 11, 0},
    {13, 15, 14, 0},
    {19, 21, 20, 0},
    {22, 24, 23, 0},
    { 0,  0,  0, 0},
    { 0,  0,  0, 0},
    { 0,  0,  0, 0},
};

static const BattleSpriteAnim data_ov009_02124698[14] = {
    { 1,  3,  2, 0},
    { 4,  6,  5, 0},
    { 7,  9,  8, 0},
    { 7,  9,  8, 1},
    { 7,  9,  8, 2},
    { 7,  9,  8, 3},
    { 7,  9,  8, 4},
    {10, 12, 11, 0},
    {13, 15, 14, 0},
    {19, 21, 20, 0},
    {22, 24, 23, 0},
    {28, 30, 29, 0},
    {37, 39, 38, 0},
    {40, 42, 41, 0},
};

static const BattleSpriteAnim data_ov009_02124708[14] = {
    { 1,  3,  2, 0},
    { 4,  6,  5, 0},
    { 7,  9,  8, 0},
    { 7,  9,  8, 1},
    { 7,  9,  8, 2},
    { 7,  9,  8, 3},
    { 7,  9,  8, 4},
    {10, 12, 11, 0},
    {13, 15, 14, 0},
    {19, 21, 20, 0},
    {22, 24, 23, 0},
    {28, 30, 29, 0},
    {37, 39, 38, 0},
    {40, 42, 41, 0},
};

static const BattleSpriteDesc data_ov009_02124600 = {&data_ov009_02124610[0], data_ov009_02124628, 0, 28, 204};
static const BattleSpriteDesc data_ov009_021245f0 = {&data_ov009_02124610[1], data_ov009_02124698, 0, 43, 292};
static const BattleSpriteDesc data_ov009_021245e0 = {&data_ov009_02124610[2], data_ov009_02124708, 0, 43, 292};

const BattleSpriteDesc* data_ov009_02125564[3] = {
    &data_ov009_02124600,
    &data_ov009_021245f0,
    &data_ov009_021245e0,
};
