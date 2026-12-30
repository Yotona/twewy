#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/Boss/Boss04.h"
#include "Engine/File/BinMgr.h"

const BinIdentifier BtlBoss04_Idens[9] = {
    {3,    "Apl_Mor/Grp_BtlFldBoss04_RG_0.bin"},
    {3,    "Apl_Mor/Grp_BtlFldBoss04_UG_0.bin"},
    {3, "Apl_Mor/Grp_BtlFldBoss04_Rain_RG.bin"},
    {3, "Apl_Mor/Grp_BtlFldBoss04_Rain_UG.bin"},
    {3,      "Apl_Mor/Grp_BtlBoss04OBJ_RG.bin"},
    {3,      "Apl_Mor/Grp_BtlBoss04OBJ_UG.bin"},
    {3,   "Apl_Mor/Grp_Boss04OBJ_UG_Upper.bin"},
    {3,     "Apl_Mor/Grp_BtlBoss04_effect.bin"},
    {3,       "Apl_Mor/Grp_BtlBoss04_exp1.bin"},
};

s32 gBoss04LightningFlash;

s32 gBoss04IsAltForm;

static const BattleSpriteDesc data_ov019_020fa138 = {&BtlBoss04_Idens[4], data_ov019_020fa190, 22, 14, 0x200};

const BattleSpriteAnim data_ov019_020fa190[29] = {
    {1, 3, 2,  0},
    {1, 3, 2,  1},
    {1, 3, 2,  2},
    {1, 3, 2,  3},
    {1, 3, 2,  4},
    {1, 3, 2,  5},
    {1, 3, 2,  6},
    {1, 3, 2,  7},
    {1, 3, 2,  8},
    {1, 3, 2,  9},
    {1, 3, 2, 10},
    {1, 3, 2, 11},
    {1, 3, 2, 12},
    {1, 3, 2, 13},
    {1, 3, 2, 14},
    {1, 3, 2, 15},
    {1, 3, 2, 16},
    {1, 3, 2, 17},
    {1, 3, 2, 18},
    {1, 3, 2, 19},
    {1, 3, 2, 20},
    {1, 3, 2, 21},
    {1, 3, 2, 22},
    {1, 3, 2, 23},
    {1, 3, 2, 24},
    {1, 3, 2, 25},
    {1, 3, 2, 26},
    {1, 3, 2, 27},
    {1, 3, 2, 28},
};

const BattleSpriteDesc* data_ov019_020fa7a0[1] = {
    &data_ov019_020fa138,
};

s8 gBoss04DamageLevel;

s32 gBoss04LightningEnabled;

const BattleSpriteAnim data_ov019_020fa278[6] = {
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 2},
    {1, 3, 2, 3},
    {1, 3, 2, 4},
    {1, 3, 2, 5},
};
