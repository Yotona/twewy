#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/Boss/Boss06.h"
#include "Battle/Enemy/BtlEnmAnim.h"
#include "Engine/File/BinMgr.h"

u16 gBoss06PatternStep;

const BattleSpriteAnim data_ov021_020f7428[21] = {
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {4, 6, 5, 0},
    {4, 6, 5, 1},
    {7, 9, 8, 0},
    {7, 9, 8, 1},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 2},
};

u16 gBoss06BindMode;

static const BattleSpriteDesc data_ov021_020f7318 = {&BtlBoss06_Idens[17], data_ov021_020f7390, 0, 0, 364};

const BattleSpriteDesc data_ov021_020f7308 = {BtlBoss06_Idens, data_ov021_020f7428, 0, 0, 952};

static const BattleSpriteDesc data_ov021_020f7328 = {&BtlBoss06_Idens[17], data_ov021_020f7390, 4, 0, 232};

static const BattleSpriteDesc data_ov021_020f7358 = {&BtlBoss06_Idens[17], data_ov021_020f7390, 3, 0, 272};

const BinIdentifier BtlBoss06_Idens[24] = {
    {21,   "Apl_Mot/Grp_BtlBoss06_RG_IDLE_01.bin"},
    {21,   "Apl_Mot/Grp_BtlBoss06_RG_IDLE_02.bin"},
    {21,   "Apl_Mot/Grp_BtlBoss06_RG_IDLE_03.bin"},
    {21,   "Apl_Mot/Grp_BtlBoss06_RG_IDLE_04.bin"},
    {21, "Apl_Mot/Grp_BtlBoss06_RG_ATTACK_01.bin"},
    {21, "Apl_Mot/Grp_BtlBoss06_RG_ATTACK_02.bin"},
    {21, "Apl_Mot/Grp_BtlBoss06_RG_ATTACK_03.bin"},
    {21, "Apl_Mot/Grp_BtlBoss06_RG_ATTACK_04.bin"},
    {21, "Apl_Mot/Grp_BtlBoss06_RG_VACUUM_01.bin"},
    {21, "Apl_Mot/Grp_BtlBoss06_RG_VACUUM_02.bin"},
    {21, "Apl_Mot/Grp_BtlBoss06_RG_VACUUM_03.bin"},
    {21, "Apl_Mot/Grp_BtlBoss06_RG_VACUUM_04.bin"},
    {21,        "Apl_Mot/Grp_BtlBoss06_RG_PC.bin"},
    {21,       "Apl_Mot/Grp_BtlBoss06_RG_PAL.bin"},
    {21,       "Apl_Mot/Grp_BtlBoss06_RG_EFF.bin"},
    {21,          "Apl_Mot/Grp_BtlBoss06_RBG.bin"},
    {21,       "Apl_Mot/Grp_BtlBoss06_UBG_00.bin"},
    {21,       "Apl_Mot/Grp_BtlBoss06_UG_OBJ.bin"},
    {21,   "Apl_Mot/Grp_BtlBoss06_UG_OBJ_PAL.bin"},
    {21,         "Apl_Mot/Grp_BtlBoss06_RGBG.bin"},
    {21,         "Apl_Mot/Grp_BtlBoss06_UGBG.bin"},
    {21,  "Apl_Mot/Grp_BtlBoss06_UG_EFF1_OBJ.bin"},
    {21,  "Apl_Mot/Grp_BtlBoss06_UG_EFF2_OBJ.bin"},
    {21,  "Apl_Mot/Grp_BtlBoss06_UG_EFF3_OBJ.bin"},
};

const BattleAnimSeqStep data_ov021_020f75a0[5] = {
    {0, 0},
    {1, 1},
    {2, 2},
    {3, 3},
    -1, 65535
};

const BattleAnimSeqStep data_ov021_020f7590[4] = {
    {5, 5},
    {6, 6},
    {7, 7},
    -1, 65535
};

static const BattleSpriteAnim data_ov021_020f7378[3];

static const BattleSpriteDesc data_ov021_020f7338 = {&BtlBoss06_Idens[22], data_ov021_020f7378, 0, 4, 88};

static const BattleSpriteDesc data_ov021_020f7368;
static const BattleSpriteDesc data_ov021_020f7348;

const BattleSpriteDesc* data_ov021_020f7944[5] = {
    &data_ov021_020f7318, &data_ov021_020f7368, &data_ov021_020f7348, &data_ov021_020f7358, &data_ov021_020f7328,
};

const BattleAnimSeqStep data_ov021_020f72ec[2] = {
    {8, 8},
    -1, 65535
};

const BattleSpriteAnim data_ov021_020f75dc[10] = {
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 2},
    {1, 3, 2, 3},
    {1, 3, 2, 4},
    {1, 3, 2, 5},
    {1, 3, 2, 6},
    {1, 3, 2, 7},
    {1, 3, 2, 8},
    {1, 3, 2, 9},
};

const BattleAnimSeqStep data_ov021_020f72fc[3] = {
    { 9,  9},
    {10, 10},
    -1, 65535
};

const BattleAnimSeqStep data_ov021_020f72e4[2] = {
    {11, 11},
    -1, 65535
};

static const BattleSpriteDesc data_ov021_020f7368 = {&BtlBoss06_Idens[17], data_ov021_020f7390, 1, 0, 272};

static const BattleSpriteDesc data_ov021_020f7348 = {&BtlBoss06_Idens[17], data_ov021_020f7390, 2, 0, 232};

const BattleSpriteAnim data_ov021_020f7390[19] = {
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 1},
    {1, 3, 2, 1},
    {1, 3, 2, 1},
    {1, 3, 2, 1},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 0},
    {1, 3, 2, 1},
};

const BattleAnimSeqStep data_ov021_020f72f4[2] = {
    {4, 4},
    -1, 65535
};

const BattleSpriteDesc* data_ov021_020f7940[1] = {
    &data_ov021_020f7338,
};

const s16 data_ov021_020f75b4[20] = {
    1, 2, 3, 4, 5, 7, 8, 9, 10, 11, 7, 8, 9, 10, 11, 12, 12, 6, 6, 0,
};

static const BattleSpriteAnim data_ov021_020f7378[3] = {
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 2},
};
