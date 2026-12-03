#include "Battle/Enemy/BtlEnm/BtlEnm010.h"
#include "Battle/Core/BtlSprite.h"
#include "Engine/File/BinMgr.h"

const BinIdentifier           data_ov011_0212bdd8    = {3, "Apl_Suy/Grp_BtlEnm010_EffRange.bin"};
static const BattleSpriteAnim data_ov011_0212bde0[1] = {
    {1, 3, 2, 0}
};
const BinIdentifier data_ov011_0212be28[4] = {
    {3,  "Apl_Suy/Grp_BtlEnm010_MotIdleDamage.bin"},
    {3, "Apl_Suy/Grp_BtlEnm010a_MotIdleDamage.bin"},
    {3, "Apl_Suy/Grp_BtlEnm010b_MotIdleDamage.bin"},
    {3, "Apl_Suy/Grp_BtlEnm010c_MotIdleDamage.bin"},
};
static const BattleSpriteDesc data_ov011_0212bde8    = {&data_ov011_0212be28[0], data_ov011_0212bde0, 0, 8, 0x180};
static const BattleSpriteDesc data_ov011_0212bdf8    = {&data_ov011_0212be28[0], data_ov011_0212bde0, 0, 7, 0x180};
static const BattleSpriteDesc data_ov011_0212be08    = {&data_ov011_0212be28[3], data_ov011_0212bde0, 0, 7, 0x180};
static const BattleSpriteDesc data_ov011_0212be18    = {&data_ov011_0212be28[0], data_ov011_0212bde0, 0, 9, 0x180};
const BinIdentifier           data_ov011_0212be48    = {3, "Apl_Suy/Grp_BtlEnm010_EffShot.bin"};
const BinIdentifier           data_ov011_0212be50    = {3, "Apl_Suy/Grp_BtlEnm010_EffTattoo.bin"};
const BinIdentifier           data_ov011_0212be58[4] = {
    {3,  "Apl_Suy/Grp_BtlEnm010_MotLaser.bin"},
    {3, "Apl_Suy/Grp_BtlEnm010a_MotLaser.bin"},
    {3, "Apl_Suy/Grp_BtlEnm010b_MotLaser.bin"},
    {3, "Apl_Suy/Grp_BtlEnm010c_MotLaser.bin"},
};
const BinIdentifier data_ov011_0212be78[4] = {
    {3,  "Apl_Suy/Grp_BtlEnm010_MotTurn.bin"},
    {3, "Apl_Suy/Grp_BtlEnm010a_MotTurn.bin"},
    {3, "Apl_Suy/Grp_BtlEnm010b_MotTurn.bin"},
    {3, "Apl_Suy/Grp_BtlEnm010c_MotTurn.bin"},
};
const BinIdentifier data_ov011_0212be98[4] = {
    {3,  "Apl_Suy/Grp_BtlEnm010_MotRushOut.bin"},
    {3, "Apl_Suy/Grp_BtlEnm010a_MotRushOut.bin"},
    {3, "Apl_Suy/Grp_BtlEnm010b_MotRushOut.bin"},
    {3, "Apl_Suy/Grp_BtlEnm010c_MotRushOut.bin"},
};
const BinIdentifier data_ov011_0212beb8[4] = {
    {3,  "Apl_Suy/Grp_BtlEnm010_MotMove.bin"},
    {3, "Apl_Suy/Grp_BtlEnm010a_MotMove.bin"},
    {3, "Apl_Suy/Grp_BtlEnm010b_MotMove.bin"},
    {3, "Apl_Suy/Grp_BtlEnm010c_MotMove.bin"},
};
const BinIdentifier data_ov011_0212bed8[4] = {
    {3,  "Apl_Suy/Grp_BtlEnm010_MotTattoo.bin"},
    {3, "Apl_Suy/Grp_BtlEnm010a_MotTattoo.bin"},
    {3, "Apl_Suy/Grp_BtlEnm010b_MotTattoo.bin"},
    {3, "Apl_Suy/Grp_BtlEnm010c_MotTattoo.bin"},
};
const BinIdentifier data_ov011_0212bef8[4] = {
    {3,  "Apl_Suy/Grp_BtlEnm010_MotBreath.bin"},
    {3, "Apl_Suy/Grp_BtlEnm010a_MotBreath.bin"},
    {3, "Apl_Suy/Grp_BtlEnm010b_MotBreath.bin"},
    {3, "Apl_Suy/Grp_BtlEnm010c_MotBreath.bin"},
};
const BinIdentifier data_ov011_0212bf18[4] = {
    {3,  "Apl_Suy/Grp_BtlEnm010_MotMoveRush.bin"},
    {3, "Apl_Suy/Grp_BtlEnm010a_MotMoveRush.bin"},
    {3, "Apl_Suy/Grp_BtlEnm010b_MotMoveRush.bin"},
    {3, "Apl_Suy/Grp_BtlEnm010c_MotMoveRush.bin"},
};
const BinIdentifier data_ov011_0212bf38[4] = {
    {3,  "Apl_Suy/Grp_BtlEnm010_MotSword.bin"},
    {3, "Apl_Suy/Grp_BtlEnm010a_MotSword.bin"},
    {3, "Apl_Suy/Grp_BtlEnm010b_MotSword.bin"},
    {3, "Apl_Suy/Grp_BtlEnm010c_MotSword.bin"},
};
const BinIdentifier data_ov011_0212bf58[4] = {
    {3,  "Apl_Suy/Grp_BtlEnm010_MotRushIn.bin"},
    {3, "Apl_Suy/Grp_BtlEnm010a_MotRushIn.bin"},
    {3, "Apl_Suy/Grp_BtlEnm010b_MotRushIn.bin"},
    {3, "Apl_Suy/Grp_BtlEnm010c_MotRushIn.bin"},
};
const BattleSpriteDesc* data_ov011_0212c460[4] = {&data_ov011_0212bdf8, &data_ov011_0212bde8, &data_ov011_0212be18,
                                                  &data_ov011_0212be08};

static const BinIdentifier* BtlEnm010_GetRangeBin(void) {
    return &data_ov011_0212bdd8;
}
