#include "Battle/Core/BtlSprite.h"
#include "Engine/File/BinMgr.h"

static char data_ov009_02124b48[28] = "Apl_Mor/Grp_BtlEnm001.bin";
static char data_ov009_02124b64[28] = "Apl_Mor/Grp_BtlEnm001a.bin";
static char data_ov009_02124b80[28] = "Apl_Mor/Grp_BtlEnm001b.bin";
static char data_ov009_02124b9c[28] = "Apl_Mor/Grp_BtlEnm001c.bin";
static char data_ov009_02124bb8[28] = "Apl_Mor/Grp_BtlEnm001d.bin";
static char data_ov009_02124bd4[28] = "Apl_Mor/Grp_BtlEnm001e.bin";
static char data_ov009_02124bf0[28] = "Apl_Mor/Grp_BtlEnm001f.bin";
static char data_ov009_02124c0c[28] = "Apl_Mor/Grp_BtlEnm001g.bin";
static char data_ov009_02124c28[28] = "Apl_Mor/Grp_BtlEnm001h.bin";

static const BinIdentifier data_ov009_02122f64[9] = {
    {3, data_ov009_02124b48},
    {3, data_ov009_02124b64},
    {3, data_ov009_02124b80},
    {3, data_ov009_02124b9c},
    {3, data_ov009_02124bb8},
    {3, data_ov009_02124bd4},
    {3, data_ov009_02124bf0},
    {3, data_ov009_02124c0c},
    {3, data_ov009_02124c28},
};

static const BattleSpriteAnim data_ov009_02122fac[20] = {
    { 1,  3,  2, 0},
    { 4,  6,  5, 0},
    { 4,  6,  5, 1},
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
    {10, 12, 11, 6},
    {10, 12, 11, 7},
    {13, 15, 14, 4},
    {13, 15, 14, 5},
    {13, 15, 14, 6},
    {13, 15, 14, 3},
};

static const BattleSpriteDesc data_ov009_02122f54 = {&data_ov009_02122f64[0], data_ov009_02122fac, 0, 19, 48};
static const BattleSpriteDesc data_ov009_02122ef4 = {&data_ov009_02122f64[1], data_ov009_02122fac, 0, 19, 48};
static const BattleSpriteDesc data_ov009_02122f24 = {&data_ov009_02122f64[2], data_ov009_02122fac, 0, 19, 48};
static const BattleSpriteDesc data_ov009_02122ec4 = {&data_ov009_02122f64[3], data_ov009_02122fac, 0, 19, 48};
static const BattleSpriteDesc data_ov009_02122f34 = {&data_ov009_02122f64[4], data_ov009_02122fac, 0, 19, 48};
static const BattleSpriteDesc data_ov009_02122ea4 = {&data_ov009_02122f64[5], data_ov009_02122fac, 0, 19, 48};
static const BattleSpriteDesc data_ov009_02122eb4 = {&data_ov009_02122f64[6], data_ov009_02122fac, 0, 19, 48};
static const BattleSpriteDesc data_ov009_02122f44 = {&data_ov009_02122f64[7], data_ov009_02122fac, 0, 19, 48};
static const BattleSpriteDesc data_ov009_02122f14 = {&data_ov009_02122f64[8], data_ov009_02122fac, 0, 19, 48};
static const BattleSpriteDesc data_ov009_02122ed4 = {&data_ov009_02122f64[1], data_ov009_02122fac, 0, 19, 48};
static const BattleSpriteDesc data_ov009_02122ee4 = {&data_ov009_02122f64[4], data_ov009_02122fac, 0, 19, 48};
static const BattleSpriteDesc data_ov009_02122f04 = {&data_ov009_02122f64[0], data_ov009_02122fac, 0, 19, 48};

const BattleSpriteDesc* data_ov009_02124c44[12] = {
    &data_ov009_02122f54, &data_ov009_02122ef4, &data_ov009_02122f24, &data_ov009_02122ec4,
    &data_ov009_02122f34, &data_ov009_02122ea4, &data_ov009_02122eb4, &data_ov009_02122f44,
    &data_ov009_02122f14, &data_ov009_02122ed4, &data_ov009_02122ee4, &data_ov009_02122f04,
};
