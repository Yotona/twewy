#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/Boss/Boss05.h"
#include "Engine/File/BinMgr.h"

u16 gBoss05BindMode;

const s16 data_ov020_020f6f2c[24] = {
    1, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 8, 8, 9, 9, 9, 9, 9, 9, 9, 9,
};

static const BattleSpriteDesc data_ov020_020f6db4 = {&BtlBoss05_Idens[2], data_ov020_020f6e4c, 0, 0, 594};

const BinIdentifier BtlBoss05_Idens[6] = {
    {20,      "Apl_Mot/Grp_BtlBoss05_RG.bin"},
    {20,     "Apl_Mot/Grp_BtlBoss05_RBG.bin"},
    {20,      "Apl_Mot/Grp_BtlBoss05_UG.bin"},
    {20,    "Apl_Mot/Grp_BtlBoss05_RGBG.bin"},
    {20,    "Apl_Mot/Grp_BtlBoss05_UGBG.bin"},
    {20, "Apl_Mot/Grp_BtlBoss05_UG_eff2.bin"},
};

static const BattleSpriteDesc data_ov020_020f6d84 = {&BtlBoss05_Idens[2], data_ov020_020f6e4c, 12, 0, 140};

const BattleSpriteAnim data_ov020_020f6e4c[24] = {
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 2},
    {1, 3, 2, 3},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 2},
    {1, 3, 2, 3},
    {1, 3, 2, 4},
    {1, 3, 2, 5},
    {1, 3, 2, 6},
    {1, 3, 2, 7},
};

static const BattleSpriteAnim data_ov020_020f6e0c[8] = {
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 2},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
};

static const BattleSpriteDesc data_ov020_020f6d94 = {&BtlBoss05_Idens[2], data_ov020_020f6e4c, 12, 0, 276};

static const BattleSpriteAnim data_ov020_020f6dc4[3];

static const BattleSpriteDesc data_ov020_020f6da4 = {&BtlBoss05_Idens[5], data_ov020_020f6dc4, 0, 4, 88};

const BattleSpriteDesc data_ov020_020f6f0c = {&BtlBoss05_Idens[0], data_ov020_020f6e0c, 0, 1, 444};

const s16 data_ov020_020f6f1c[8] = {
    1, 2, 2, 2, 3, 3, 4, 4,
};

const BattleSpriteDesc* data_ov020_020f70a0[1] = {
    &data_ov020_020f6da4,
};

static const BattleSpriteAnim data_ov020_020f6dc4[3] = {
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 2},
};

const BattleSpriteDesc* data_ov020_020f70a4[5] = {
    &data_ov020_020f6db4, &data_ov020_020f6d94, &data_ov020_020f6d94, &data_ov020_020f6d84, &data_ov020_020f6d84,
};
