#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/Boss/Boss11.h"
#include "Engine/File/BinMgr.h"

static const BattleSpriteAnim data_ov023_020f74f8[4];
static const BattleSpriteAnim data_ov023_020f7518[34];

static const BinIdentifier data_ov023_020f74a0 = {3, "Apl_Mor/Grp_BtlBoss11.bin"};

static const BattleSpriteDesc data_ov023_020f74b8 = {&data_ov023_020f74a0, data_ov023_020f74f8, 2, 26, 0};

static const BattleSpriteDesc data_ov023_020f74d8 = {&data_ov023_020f74a0, data_ov023_020f74f8, 3, 26, 0};

static const BattleSpriteDesc data_ov023_020f74e8 = {&data_ov023_020f74a0, data_ov023_020f74f8, 1, 26, 0};

static const BattleSpriteDesc data_ov023_020f74c8 = {&data_ov023_020f74a0, data_ov023_020f7518, 0, 25, 196};

static const BattleSpriteDesc data_ov023_020f74a8 = {&data_ov023_020f74a0, data_ov023_020f74f8, 0, 26, 0};

static const BattleSpriteAnim data_ov023_020f74f8[4] = {
    {16, 18, 17, 0},
    {19, 21, 20, 0},
    {22, 24, 23, 0},
    {22, 24, 23, 1},
};

static const BattleSpriteAnim data_ov023_020f7518[34] = {
    { 1,  3,  2,  0},
    { 4,  6,  5,  0},
    { 4,  6,  5,  1},
    { 4,  6,  5,  2},
    { 4,  6,  5,  3},
    { 4,  6,  5,  4},
    { 4,  6,  5,  5},
    { 7,  9,  8,  0},
    { 7,  9,  8,  1},
    { 7,  9,  8,  2},
    {10, 12, 11,  0},
    {10, 12, 11,  1},
    {10, 12, 11,  2},
    {10, 12, 11,  3},
    {10, 12, 11,  4},
    {10, 12, 11,  5},
    {10, 12, 11,  6},
    {10, 12, 11,  7},
    {10, 12, 11,  8},
    {13, 15, 14,  0},
    {13, 15, 14,  1},
    {13, 15, 14,  2},
    {13, 15, 14,  3},
    {10, 12, 11,  9},
    {10, 12, 11, 10},
    {10, 12, 11, 11},
    {10, 12, 11, 12},
    {10, 12, 11, 13},
    {13, 15, 14,  4},
    {13, 15, 14,  5},
    {13, 15, 14,  6},
    {13, 15, 14,  7},
    {13, 15, 14,  8},
    {13, 15, 14,  9},
};

const BattleSpriteDesc* data_ov023_020f79a0[1] = {
    &data_ov023_020f74c8,
};

const BattleSpriteDesc* data_ov023_020f79a4[4] = {
    &data_ov023_020f74a8,
    &data_ov023_020f74e8,
    &data_ov023_020f74b8,
    &data_ov023_020f74d8,
};

s32 data_ov023_020f7c60;
