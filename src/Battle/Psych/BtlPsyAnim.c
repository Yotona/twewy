#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlSprite.h"
#include "Engine/File/BinMgr.h"

/// One psych animation: the file it is in and how to load it.
typedef struct BtlPsyAnimEntry {
    /* 0x00 */ const BinIdentifier* binIden;
    /* 0x04 */ u16                  loadType;
    /* 0x06 */ s16                  packIndex;
    /* 0x08 */ BattleSpriteAnim     entry;
    /* 0x10 */ u16                  animTableIndex; // animation shown once loaded
    /* 0x12 */ u16                  paletteEntry;   // palette data entry
    /* 0x14 */ u16                  charTiles;      // char VRAM to reserve, in 32-byte units
    /* 0x16 */ u16                  pad_16;
} BtlPsyAnimEntry;                                  // Size: 0x18

static char Path_BtlCircle[0x1C] = "Apl_Hir/Grp_BtlCircle.bin";

static char Path_BtlPsy_Hold[0x1C] = "Apl_Hir/Grp_BtlPsy_Hold.bin";

static char Path_BtlPsy_Lime[0x1C] = "Apl_Hir/Grp_BtlPsy_Lime.bin";

static char Path_BtlPsy_Bomb[0x1C] = "Apl_Hir/Grp_BtlPsy_Bomb.bin";

static char Path_BtlPsy_Element[0x20] = "Apl_Hir/Grp_BtlPsy_Element.bin";

static char Path_BtlPsy_Recover[0x20] = "Apl_Hir/Grp_BtlPsy_Recover.bin";

static char Path_BtlPsy_Barrier[0x20] = "Apl_Hir/Grp_BtlPsy_Barrier.bin";

static char Path_BtlPsy_BlackHoll[0x24] = "Apl_Hir/Grp_BtlPsy_BlackHoll.bin";

static char Path_BtlPsy_ShockWave[0x24] = "Apl_Hir/Grp_BtlPsy_ShockWave.bin";

static char Path_BtlPsy_Territory[0x24] = "Apl_Hir/Grp_BtlPsy_Territory.bin";

static char Path_BtlPsy_IcePillar[0x24] = "Apl_Hir/Grp_BtlPsy_IcePillar.bin";

static char Path_BtlPsy_FieldShake[0x24] = "Apl_Hir/Grp_BtlPsy_FieldShake.bin";

static char Path_BtlPsy_DragAttack[0x24] = "Apl_Hir/Grp_BtlPsy_DragAttack.bin";

static char Path_BtlPsy_StreetLive[0x24] = "Apl_Hir/Grp_BtlPsy_StreetLive.bin";

static char Path_BtlPsy_MeteorFall[0x24] = "Apl_Hir/Grp_BtlPsy_MeteorFall.bin";

static char Path_BtlPsy_ChargeLaser[0x24] = "Apl_Hir/Grp_BtlPsy_ChargeLaser.bin";

static char Path_BtlPsy_AttackPaint[0x24] = "Apl_Hir/Grp_BtlPsy_AttackPaint.bin";

static char Path_BtlPsy_ElectricGen[0x24] = "Apl_Hir/Grp_BtlPsy_ElectricGen.bin";

static char Path_BtlPsy_ElementBind[0x24] = "Apl_Hir/Grp_BtlPsy_ElementBind.bin";

static char Path_BtlPsy_SlashThunder[0x24] = "Apl_Hir/Grp_BtlPsy_SlashThunder.bin";

static char Path_BtlPsy_AbsorbEffect[0x24] = "Apl_Hir/Grp_BtlPsy_AbsorbEffect.bin";

static char Path_BtlPsy_Psychokinesis[0x28] = "Apl_Hir/Grp_BtlPsy_Psychokinesis.bin";

static char Path_BtlPsy_LockOnThunder[0x28] = "Apl_Hir/Grp_BtlPsy_LockOnThunder.bin";

static char Path_BtlPsy_BadgeFormation[0x28] = "Apl_Hir/Grp_BtlPsy_BadgeFormation.bin";

static const BinIdentifier Iden_BtlPsy_DragAttack = {3, Path_BtlPsy_DragAttack};

static const BinIdentifier Iden_BtlPsy_LockOnThunder = {3, Path_BtlPsy_LockOnThunder};

static const BinIdentifier Iden_BtlPsy_BlackHoll = {3, Path_BtlPsy_BlackHoll};

static const BinIdentifier Iden_BtlPsy_FieldShake = {3, Path_BtlPsy_FieldShake};

static const BinIdentifier Iden_BtlPsy_Element = {3, Path_BtlPsy_Element};

static const BinIdentifier Iden_BtlPsy_ElementBind = {3, Path_BtlPsy_ElementBind};

static const BinIdentifier Iden_BtlPsy_IcePillar = {3, Path_BtlPsy_IcePillar};

static const BinIdentifier Iden_BtlPsy_BadgeFormation = {3, Path_BtlPsy_BadgeFormation};

static const BinIdentifier Iden_BtlPsy_Territory = {3, Path_BtlPsy_Territory};

static const BinIdentifier Iden_BtlPsy_Bomb = {3, Path_BtlPsy_Bomb};

static const BinIdentifier Iden_BtlPsy_Psychokinesis = {3, Path_BtlPsy_Psychokinesis};

static const BinIdentifier Iden_BtlPsy_AbsorbEffect = {3, Path_BtlPsy_AbsorbEffect};

static const BinIdentifier Iden_BtlPsy_ElectricGen = {3, Path_BtlPsy_ElectricGen};

static const BinIdentifier Iden_BtlCircle = {3, Path_BtlCircle};

static const BinIdentifier Iden_BtlPsy_ShockWave = {3, Path_BtlPsy_ShockWave};

static const BinIdentifier Iden_BtlPsy_Recover = {3, Path_BtlPsy_Recover};

static const BinIdentifier Iden_BtlPsy_Lime = {3, Path_BtlPsy_Lime};

static const BinIdentifier Iden_BtlPsy_Barrier = {3, Path_BtlPsy_Barrier};

static const BinIdentifier Iden_BtlPsy_StreetLive = {3, Path_BtlPsy_StreetLive};

static const BinIdentifier Iden_BtlPsy_SlashThunder = {3, Path_BtlPsy_SlashThunder};

static const BinIdentifier Iden_BtlPsy_MeteorFall = {3, Path_BtlPsy_MeteorFall};

static const BinIdentifier Iden_BtlPsy_AttackPaint = {3, Path_BtlPsy_AttackPaint};

static const BinIdentifier Iden_BtlPsy_Hold = {3, Path_BtlPsy_Hold};

static const BinIdentifier Iden_BtlPsy_ChargeLaser = {3, Path_BtlPsy_ChargeLaser};

static const BtlPsyAnimEntry BtlPsyAnim_Table[258] = {
    { &Iden_BtlPsy_LockOnThunder, 3,  1,    {1, 3, 2, 0}, 0,  4, 128, 0},
    { &Iden_BtlPsy_LockOnThunder, 3,  1,    {1, 3, 2, 0}, 0,  5, 128, 0},
    { &Iden_BtlPsy_LockOnThunder, 3,  1,    {1, 3, 2, 0}, 0,  6, 128, 0},
    { &Iden_BtlPsy_LockOnThunder, 3,  1,    {1, 3, 2, 0}, 0,  7, 128, 0},
    { &Iden_BtlPsy_LockOnThunder, 3,  2,    {1, 3, 2, 0}, 0,  4, 128, 0},
    { &Iden_BtlPsy_LockOnThunder, 3,  2,    {1, 3, 2, 0}, 0,  5, 128, 0},
    { &Iden_BtlPsy_LockOnThunder, 3,  2,    {1, 3, 2, 0}, 0,  6, 128, 0},
    { &Iden_BtlPsy_LockOnThunder, 3,  2,    {1, 3, 2, 0}, 0,  7, 128, 0},
    { &Iden_BtlPsy_LockOnThunder, 3,  3,    {1, 3, 2, 0}, 0,  4, 128, 0},
    { &Iden_BtlPsy_LockOnThunder, 3,  3,    {1, 3, 2, 0}, 0,  5, 128, 0},
    { &Iden_BtlPsy_LockOnThunder, 3,  3,    {1, 3, 2, 0}, 0,  6, 128, 0},
    { &Iden_BtlPsy_LockOnThunder, 3,  3,    {1, 3, 2, 0}, 0,  7, 128, 0},
    { &Iden_BtlPsy_LockOnThunder, 3,  4,    {1, 3, 2, 0}, 0,  4, 128, 0},
    { &Iden_BtlPsy_LockOnThunder, 3,  4,    {1, 3, 2, 0}, 0,  5, 128, 0},
    { &Iden_BtlPsy_LockOnThunder, 3,  4,    {1, 3, 2, 0}, 0,  6, 128, 0},
    { &Iden_BtlPsy_LockOnThunder, 3,  4,    {1, 3, 2, 0}, 0,  7, 128, 0},
    { &Iden_BtlPsy_LockOnThunder, 3,  5,    {1, 3, 2, 0}, 0,  4, 128, 0},
    { &Iden_BtlPsy_LockOnThunder, 3,  5,    {1, 3, 2, 0}, 1,  4, 128, 0},
    { &Iden_BtlPsy_LockOnThunder, 3,  6,    {1, 3, 2, 0}, 1,  4, 128, 0},
    { &Iden_BtlPsy_LockOnThunder, 3,  6,    {1, 3, 2, 0}, 1,  5, 128, 0},
    { &Iden_BtlPsy_LockOnThunder, 3,  6,    {1, 3, 2, 0}, 1,  6, 128, 0},
    {  &Iden_BtlPsy_SlashThunder, 3,  1,    {1, 3, 2, 0}, 0,  4, 256, 0},
    {  &Iden_BtlPsy_SlashThunder, 3,  1,    {1, 3, 2, 0}, 1,  4, 256, 0},
    {  &Iden_BtlPsy_SlashThunder, 3,  1,    {1, 3, 2, 0}, 2,  4, 256, 0},
    {  &Iden_BtlPsy_SlashThunder, 3,  2,    {1, 3, 2, 0}, 0,  4, 256, 0},
    {  &Iden_BtlPsy_SlashThunder, 3,  2,    {1, 3, 2, 0}, 1,  4, 256, 0},
    {  &Iden_BtlPsy_SlashThunder, 3,  2,    {1, 3, 2, 0}, 2,  4, 256, 0},
    {  &Iden_BtlPsy_SlashThunder, 3,  1,    {1, 3, 2, 0}, 0,  5, 256, 0},
    {  &Iden_BtlPsy_SlashThunder, 3,  1,    {1, 3, 2, 0}, 1,  5, 256, 0},
    {  &Iden_BtlPsy_SlashThunder, 3,  1,    {1, 3, 2, 0}, 2,  5, 256, 0},
    {  &Iden_BtlPsy_SlashThunder, 3,  3,    {1, 3, 2, 0}, 0,  4, 256, 0},
    {  &Iden_BtlPsy_SlashThunder, 3,  3,    {1, 3, 2, 0}, 1,  4, 256, 0},
    {  &Iden_BtlPsy_SlashThunder, 3,  3,    {1, 3, 2, 0}, 2,  4, 256, 0},
    {       &Iden_BtlPsy_Element, 3,  3,    {1, 3, 2, 0}, 0,  4,  16, 0},
    {       &Iden_BtlPsy_Element, 3,  1,    {1, 3, 2, 0}, 0,  4,  16, 0},
    {       &Iden_BtlPsy_Element, 3,  2,    {1, 3, 2, 0}, 0,  4,  16, 0},
    {       &Iden_BtlPsy_Element, 3,  4,    {1, 3, 2, 0}, 0,  4,  16, 0},
    {       &Iden_BtlPsy_Element, 3,  4,    {1, 3, 2, 0}, 0,  5,  16, 0},
    {       &Iden_BtlPsy_Element, 3,  4,    {1, 3, 2, 0}, 0,  6,  16, 0},
    {       &Iden_BtlPsy_Element, 3,  4,    {1, 3, 2, 0}, 0,  7,  16, 0},
    {     &Iden_BtlPsy_ShockWave, 3,  1,    {1, 3, 2, 0}, 1,  4,  48, 0},
    {     &Iden_BtlPsy_ShockWave, 3,  1,    {1, 3, 2, 0}, 2,  4,  32, 0},
    {     &Iden_BtlPsy_ShockWave, 3,  1,    {1, 3, 2, 0}, 3,  4,  32, 0},
    {     &Iden_BtlPsy_ShockWave, 3,  2,    {1, 3, 2, 0}, 1,  4,  48, 0},
    {     &Iden_BtlPsy_ShockWave, 3,  2,    {1, 3, 2, 0}, 2,  4,  32, 0},
    {     &Iden_BtlPsy_ShockWave, 3,  2,    {1, 3, 2, 0}, 3,  4,  32, 0},
    {     &Iden_BtlPsy_ShockWave, 3,  3,    {1, 3, 2, 0}, 1,  4,  48, 0},
    {     &Iden_BtlPsy_ShockWave, 3,  3,    {1, 3, 2, 0}, 2,  4,  32, 0},
    {     &Iden_BtlPsy_ShockWave, 3,  3,    {1, 3, 2, 0}, 3,  4,  32, 0},
    {     &Iden_BtlPsy_ShockWave, 3,  4,    {1, 3, 2, 0}, 1,  4,  48, 0},
    {     &Iden_BtlPsy_ShockWave, 3,  4,    {1, 3, 2, 0}, 2,  4,  32, 0},
    {     &Iden_BtlPsy_ShockWave, 3,  4,    {1, 3, 2, 0}, 3,  4,  32, 0},
    {     &Iden_BtlPsy_ShockWave, 3,  6,    {1, 3, 2, 0}, 1,  4,  48, 0},
    {     &Iden_BtlPsy_ShockWave, 3,  6,    {1, 3, 2, 0}, 2,  4,  32, 0},
    {     &Iden_BtlPsy_ShockWave, 3,  6,    {1, 3, 2, 0}, 3,  4,  32, 0},
    {     &Iden_BtlPsy_ShockWave, 3,  5,    {1, 3, 2, 0}, 1,  4,  48, 0},
    {     &Iden_BtlPsy_ShockWave, 3,  5,    {1, 3, 2, 0}, 2,  4,  32, 0},
    {     &Iden_BtlPsy_ShockWave, 3,  5,    {1, 3, 2, 0}, 3,  4,  32, 0},
    {     &Iden_BtlPsy_ShockWave, 3,  7,    {1, 3, 2, 0}, 2,  4,  32, 0},
    {     &Iden_BtlPsy_ShockWave, 3,  7,    {1, 3, 2, 0}, 3,  4,  32, 0},
    {     &Iden_BtlPsy_ShockWave, 3,  8,    {1, 3, 2, 0}, 2,  4,  32, 0},
    {     &Iden_BtlPsy_ShockWave, 3,  8,    {1, 3, 2, 0}, 3,  4,  32, 0},
    {     &Iden_BtlPsy_ShockWave, 3,  9,    {1, 3, 2, 0}, 2,  4,  32, 0},
    {     &Iden_BtlPsy_ShockWave, 3,  9,    {1, 3, 2, 0}, 3,  4,  32, 0},
    {     &Iden_BtlPsy_ShockWave, 3, 10,    {1, 3, 2, 0}, 2,  4,  32, 0},
    {     &Iden_BtlPsy_ShockWave, 3, 10,    {1, 3, 2, 0}, 3,  4,  32, 0},
    {     &Iden_BtlPsy_ShockWave, 3, 11,    {1, 3, 2, 0}, 2,  4,  32, 0},
    {     &Iden_BtlPsy_ShockWave, 3, 11,    {1, 3, 2, 0}, 3,  4,  32, 0},
    {     &Iden_BtlPsy_ShockWave, 3, 11,    {1, 3, 2, 0}, 2,  5,  32, 0},
    {     &Iden_BtlPsy_ShockWave, 3, 11,    {1, 3, 2, 0}, 3,  5,  32, 0},
    {     &Iden_BtlPsy_ShockWave, 3, 12,    {1, 3, 2, 0}, 2,  4,  32, 0},
    {     &Iden_BtlPsy_ShockWave, 3, 12,    {1, 3, 2, 0}, 3,  4,  32, 0},
    {     &Iden_BtlPsy_ShockWave, 3, 13,    {1, 3, 2, 0}, 2,  4,  32, 0},
    {     &Iden_BtlPsy_ShockWave, 3, 13,    {1, 3, 2, 0}, 3,  4,  32, 0},
    {     &Iden_BtlPsy_ShockWave, 3, 14,    {1, 3, 2, 0}, 1,  4,  32, 0},
    {     &Iden_BtlPsy_ShockWave, 3,  9,    {1, 3, 2, 0}, 1,  4,  32, 0},
    {     &Iden_BtlPsy_ShockWave, 3, 17,    {1, 3, 2, 0}, 0,  4,  64, 0},
    {     &Iden_BtlPsy_ShockWave, 3, 17,    {1, 3, 2, 0}, 0,  5,  64, 0},
    {     &Iden_BtlPsy_ShockWave, 3, 18,    {1, 3, 2, 0}, 0,  4,  64, 0},
    {     &Iden_BtlPsy_ShockWave, 3, 18,    {1, 3, 2, 0}, 0,  5,  64, 0},
    {     &Iden_BtlPsy_ShockWave, 3, 16,    {1, 3, 2, 0}, 3,  4, 128, 0},
    {     &Iden_BtlPsy_ShockWave, 3, 16,    {1, 3, 2, 0}, 0,  4, 128, 0},
    {     &Iden_BtlPsy_ShockWave, 3, 16,    {1, 3, 2, 0}, 1,  4,  32, 0},
    {     &Iden_BtlPsy_ShockWave, 3, 16,    {1, 3, 2, 0}, 4,  4, 128, 0},
    {     &Iden_BtlPsy_ShockWave, 3, 16,    {1, 3, 2, 0}, 2,  4, 128, 0},
    {     &Iden_BtlPsy_ShockWave, 3, 16,    {1, 3, 2, 0}, 3,  5, 128, 0},
    {     &Iden_BtlPsy_ShockWave, 3, 16,    {1, 3, 2, 0}, 0,  5, 128, 0},
    {     &Iden_BtlPsy_ShockWave, 3, 16,    {1, 3, 2, 0}, 1,  5,  32, 0},
    {     &Iden_BtlPsy_ShockWave, 3, 16,    {1, 3, 2, 0}, 4,  5, 128, 0},
    {     &Iden_BtlPsy_ShockWave, 3, 16,    {1, 3, 2, 0}, 2,  5, 128, 0},
    {     &Iden_BtlPsy_ShockWave, 3, 15,    {1, 3, 2, 0}, 1,  4,  64, 0},
    {     &Iden_BtlPsy_ShockWave, 3, 15,    {1, 3, 2, 0}, 1,  5,  64, 0},
    {    &Iden_BtlPsy_MeteorFall, 3,  1, {16, 18, 17, 0}, 0, 19,  72, 0},
    {    &Iden_BtlPsy_MeteorFall, 3,  1, {16, 18, 17, 0}, 1, 19,  72, 0},
    {    &Iden_BtlPsy_MeteorFall, 3,  1,    {1, 3, 2, 0}, 0, 19,  64, 0},
    {    &Iden_BtlPsy_MeteorFall, 3,  1,    {1, 3, 2, 0}, 1, 19,  64, 0},
    {    &Iden_BtlPsy_MeteorFall, 3,  1,    {4, 6, 5, 0}, 0, 19,  64, 0},
    {    &Iden_BtlPsy_MeteorFall, 3,  1,    {4, 6, 5, 0}, 1, 19,  64, 0},
    {    &Iden_BtlPsy_MeteorFall, 3,  1,    {7, 9, 8, 0}, 0, 19,  64, 0},
    {    &Iden_BtlPsy_MeteorFall, 3,  1,    {7, 9, 8, 0}, 1, 19,  64, 0},
    {    &Iden_BtlPsy_MeteorFall, 3,  1, {10, 12, 11, 0}, 0, 19,  64, 0},
    {    &Iden_BtlPsy_MeteorFall, 3,  1, {10, 12, 11, 0}, 1, 19,  64, 0},
    {    &Iden_BtlPsy_MeteorFall, 3,  1, {13, 15, 14, 0}, 0, 19,  64, 0},
    {    &Iden_BtlPsy_MeteorFall, 3,  1, {13, 15, 14, 0}, 1, 19,  64, 0},
    {   &Iden_BtlPsy_AttackPaint, 3,  1,    {1, 3, 2, 0}, 0,  4, 128, 0},
    {   &Iden_BtlPsy_AttackPaint, 3,  2,    {1, 3, 2, 0}, 0,  4, 128, 0},
    {   &Iden_BtlPsy_AttackPaint, 3,  1,    {1, 3, 2, 0}, 0,  6, 128, 0},
    {   &Iden_BtlPsy_AttackPaint, 3,  1,    {1, 3, 2, 0}, 1,  5, 128, 0},
    {   &Iden_BtlPsy_ElectricGen, 3,  1,    {5, 7, 6, 0}, 1,  8,  90, 0},
    {   &Iden_BtlPsy_ElectricGen, 3,  1,    {5, 7, 6, 0}, 2,  8,  90, 0},
    {   &Iden_BtlPsy_ElectricGen, 3,  1,    {5, 7, 6, 0}, 3,  8,  90, 0},
    {   &Iden_BtlPsy_ElectricGen, 3,  1,    {5, 7, 6, 0}, 4,  8,  90, 0},
    {   &Iden_BtlPsy_ElectricGen, 3,  1,    {1, 3, 2, 0}, 0,  4,   4, 0},
    {   &Iden_BtlPsy_ElectricGen, 3,  1,    {1, 3, 2, 0}, 1,  4,   8, 0},
    {   &Iden_BtlPsy_ElectricGen, 3,  1,    {1, 3, 2, 0}, 2,  4,  16, 0},
    {   &Iden_BtlPsy_ElectricGen, 3,  1,    {1, 3, 2, 0}, 3,  4,  16, 0},
    {   &Iden_BtlPsy_ElectricGen, 3,  2,    {1, 3, 2, 0}, 1,  4, 128, 0},
    {   &Iden_BtlPsy_ElectricGen, 3,  2,    {1, 3, 2, 0}, 3,  4, 128, 0},
    {   &Iden_BtlPsy_ElectricGen, 3,  2,    {1, 3, 2, 0}, 4,  4, 128, 0},
    {   &Iden_BtlPsy_ElectricGen, 3,  2,    {1, 3, 2, 0}, 4,  4, 128, 0},
    {   &Iden_BtlPsy_ElectricGen, 3,  2,    {1, 3, 2, 0}, 4,  4, 128, 0},
    {   &Iden_BtlPsy_ElectricGen, 3,  2,    {1, 3, 2, 0}, 2,  4, 128, 0},
    {   &Iden_BtlPsy_ElectricGen, 3,  2,    {1, 3, 2, 0}, 0,  4,  48, 0},
    {   &Iden_BtlPsy_ElectricGen, 3,  2,    {1, 3, 2, 0}, 5,  4,  48, 0},
    {   &Iden_BtlPsy_ElectricGen, 3,  2,    {1, 3, 2, 0}, 6,  4,  48, 0},
    {   &Iden_BtlPsy_ElectricGen, 3,  2,    {1, 3, 2, 0}, 7,  4,  48, 0},
    {   &Iden_BtlPsy_ElectricGen, 3,  2,    {1, 3, 2, 0}, 0,  4,  48, 0},
    {   &Iden_BtlPsy_ElectricGen, 3,  2,    {1, 3, 2, 0}, 5,  4,  48, 0},
    {   &Iden_BtlPsy_ElectricGen, 3,  2,    {1, 3, 2, 0}, 8,  4,  48, 0},
    {   &Iden_BtlPsy_ElectricGen, 3,  2,    {1, 3, 2, 0}, 9,  4,  48, 0},
    {   &Iden_BtlPsy_ElectricGen, 3,  3,    {1, 3, 2, 0}, 0,  4,  48, 0},
    {       &Iden_BtlPsy_Barrier, 3,  1,    {1, 3, 2, 0}, 0,  7,   1, 0},
    {       &Iden_BtlPsy_Barrier, 3,  1,    {4, 6, 5, 0}, 0,  7,  96, 0},
    {       &Iden_BtlPsy_Barrier, 3,  2,    {1, 3, 2, 0}, 0,  7,   1, 0},
    {       &Iden_BtlPsy_Barrier, 3,  2,    {4, 6, 5, 0}, 0,  7,  48, 0},
    {       &Iden_BtlPsy_Barrier, 3,  3,    {1, 3, 2, 0}, 0,  7,   1, 0},
    {       &Iden_BtlPsy_Barrier, 3,  3,    {4, 6, 5, 0}, 0,  7,  48, 0},
    {       &Iden_BtlPsy_Barrier, 3,  4,    {1, 3, 2, 0}, 0,  7,   1, 0},
    {       &Iden_BtlPsy_Barrier, 3,  4,    {4, 6, 5, 0}, 0,  7,  48, 0},
    {     &Iden_BtlPsy_IcePillar, 3,  1,    {1, 3, 2, 0}, 0,  4,  64, 0},
    {     &Iden_BtlPsy_IcePillar, 3,  2,    {1, 3, 2, 0}, 0,  4,  64, 0},
    {     &Iden_BtlPsy_IcePillar, 3,  3,    {1, 3, 2, 0}, 0,  4,  64, 0},
    {     &Iden_BtlPsy_IcePillar, 3,  3,    {1, 3, 2, 0}, 0,  5,  64, 0},
    {          &Iden_BtlPsy_Bomb, 3,  2,    {1, 3, 2, 0}, 0,  4, 128, 0},
    {          &Iden_BtlPsy_Bomb, 3,  2,    {1, 3, 2, 0}, 1,  4, 128, 0},
    {          &Iden_BtlPsy_Bomb, 3,  2,    {1, 3, 2, 0}, 1,  5, 128, 0},
    {          &Iden_BtlPsy_Bomb, 3,  2,    {1, 3, 2, 0}, 1,  6, 128, 0},
    {          &Iden_BtlPsy_Bomb, 3,  2,    {1, 3, 2, 0}, 2,  4, 128, 0},
    {          &Iden_BtlPsy_Bomb, 3,  2,    {1, 3, 2, 0}, 3,  4, 128, 0},
    {          &Iden_BtlPsy_Bomb, 3,  2,    {1, 3, 2, 0}, 3,  5, 128, 0},
    {          &Iden_BtlPsy_Bomb, 3,  2,    {1, 3, 2, 0}, 3,  6, 128, 0},
    {          &Iden_BtlPsy_Bomb, 3,  6,    {1, 3, 2, 0}, 1,  4,  32, 0},
    {          &Iden_BtlPsy_Bomb, 3,  4,    {1, 3, 2, 0}, 1,  4, 208, 0},
    {          &Iden_BtlPsy_Bomb, 3,  1,    {1, 3, 2, 0}, 4,  4,  40, 0},
    {          &Iden_BtlPsy_Bomb, 3,  1,    {1, 3, 2, 0}, 5,  4,  40, 0},
    {          &Iden_BtlPsy_Bomb, 3,  1,    {1, 3, 2, 0}, 6,  4,  40, 0},
    {          &Iden_BtlPsy_Bomb, 3,  1,    {1, 3, 2, 0}, 3,  4,  40, 0},
    {          &Iden_BtlPsy_Bomb, 3,  6,    {1, 3, 2, 0}, 1,  4,  32, 0},
    {          &Iden_BtlPsy_Bomb, 3,  6,    {1, 3, 2, 0}, 2,  4,  32, 0},
    {          &Iden_BtlPsy_Bomb, 3,  3,    {1, 3, 2, 0}, 0,  4,  40, 0},
    {          &Iden_BtlPsy_Bomb, 3,  3,    {1, 3, 2, 0}, 1,  4,  40, 0},
    {          &Iden_BtlPsy_Bomb, 3,  4,    {1, 3, 2, 0}, 0,  4, 208, 0},
    {          &Iden_BtlPsy_Bomb, 3,  5,    {1, 3, 2, 0}, 1,  4,  96, 0},
    {     &Iden_BtlPsy_BlackHoll, 3,  1,    {1, 3, 2, 0}, 0,  4,  64, 0},
    {     &Iden_BtlPsy_BlackHoll, 3,  1,    {1, 3, 2, 0}, 1,  4,  64, 0},
    {     &Iden_BtlPsy_BlackHoll, 3,  1,    {1, 3, 2, 0}, 2,  4,  64, 0},
    {    &Iden_BtlPsy_DragAttack, 3,  1,    {4, 6, 5, 0}, 0,  8,  64, 0},
    {    &Iden_BtlPsy_DragAttack, 3,  1,    {4, 6, 5, 0}, 0,  9,  64, 0},
    {    &Iden_BtlPsy_DragAttack, 3,  1,    {4, 6, 5, 0}, 0, 10,  64, 0},
    {    &Iden_BtlPsy_DragAttack, 3,  1,    {4, 6, 5, 0}, 0, 11,  64, 0},
    {    &Iden_BtlPsy_DragAttack, 3,  1,    {1, 3, 2, 0}, 0,  7,  64, 0},
    { &Iden_BtlPsy_Psychokinesis, 3,  2,    {1, 3, 2, 0}, 0,  4,  64, 0},
    { &Iden_BtlPsy_Psychokinesis, 3,  3,    {1, 3, 2, 0}, 1,  4,  32, 0},
    { &Iden_BtlPsy_Psychokinesis, 3,  3,    {1, 3, 2, 0}, 0,  4,  32, 0},
    { &Iden_BtlPsy_Psychokinesis, 3,  1,    {1, 3, 2, 0}, 0,  4,  34, 0},
    {          &Iden_BtlPsy_Lime, 3,  1,    {1, 3, 2, 0}, 0,  4,  64, 0},
    {  &Iden_BtlPsy_AbsorbEffect, 3,  1,    {1, 3, 2, 0}, 2,  4,   1, 0},
    {  &Iden_BtlPsy_AbsorbEffect, 3,  1,    {1, 3, 2, 0}, 3,  4,   1, 0},
    {  &Iden_BtlPsy_AbsorbEffect, 3,  1,    {1, 3, 2, 0}, 4,  4,   1, 0},
    {  &Iden_BtlPsy_AbsorbEffect, 3,  1,    {1, 3, 2, 0}, 5,  4,   1, 0},
    {  &Iden_BtlPsy_AbsorbEffect, 3,  1,    {1, 3, 2, 0}, 6,  4,   1, 0},
    {            &Iden_BtlCircle, 3,  1,    {1, 3, 2, 0}, 2,  4,   4, 0},
    {            &Iden_BtlCircle, 3,  1,    {1, 3, 2, 0}, 3,  4,   6, 0},
    {   &Iden_BtlPsy_ElementBind, 3,  1,    {1, 3, 2, 0}, 0,  4,  96, 0},
    {   &Iden_BtlPsy_ElementBind, 3,  1,    {1, 3, 2, 0}, 1,  4,  48, 0},
    {   &Iden_BtlPsy_ElementBind, 3,  1,    {1, 3, 2, 0}, 2,  4,  96, 0},
    {   &Iden_BtlPsy_ElementBind, 3,  2,    {1, 3, 2, 0}, 0,  4,  96, 0},
    {   &Iden_BtlPsy_ElementBind, 3,  2,    {1, 3, 2, 0}, 1,  4,  48, 0},
    {   &Iden_BtlPsy_ElementBind, 3,  2,    {1, 3, 2, 0}, 2,  4,  96, 0},
    {    &Iden_BtlPsy_FieldShake, 3,  1,    {1, 3, 2, 0}, 1,  4,  96, 0},
    {    &Iden_BtlPsy_FieldShake, 3,  1,    {1, 3, 2, 0}, 3,  4,  96, 0},
    {    &Iden_BtlPsy_FieldShake, 3,  2,    {1, 3, 2, 0}, 0,  4,  96, 0},
    {    &Iden_BtlPsy_FieldShake, 3,  2,    {1, 3, 2, 0}, 1,  4,  96, 0},
    {    &Iden_BtlPsy_FieldShake, 3,  2,    {1, 3, 2, 0}, 2,  4,  96, 0},
    {          &Iden_BtlPsy_Hold, 3,  2,    {1, 3, 2, 0}, 1,  4,  96, 0},
    {          &Iden_BtlPsy_Hold, 3,  2,    {1, 3, 2, 0}, 2,  4,  96, 0},
    {          &Iden_BtlPsy_Hold, 3,  2,    {1, 3, 2, 0}, 3,  4,  96, 0},
    {          &Iden_BtlPsy_Hold, 3,  2,    {1, 3, 2, 0}, 4,  4,  96, 0},
    {          &Iden_BtlPsy_Hold, 3,  2,    {5, 7, 6, 0}, 0,  8,  96, 0},
    {          &Iden_BtlPsy_Hold, 3,  3,    {1, 3, 2, 0}, 0,  4,  96, 0},
    {          &Iden_BtlPsy_Hold, 3,  3,    {1, 3, 2, 0}, 1,  4,  96, 0},
    {          &Iden_BtlPsy_Hold, 3,  3,    {1, 3, 2, 0}, 3,  4,  96, 0},
    {          &Iden_BtlPsy_Hold, 3,  3,    {1, 3, 2, 0}, 8,  4,  96, 0},
    {          &Iden_BtlPsy_Hold, 3,  3,    {1, 3, 2, 0}, 2,  4,  96, 0},
    {          &Iden_BtlPsy_Hold, 3,  1,    {1, 3, 2, 0}, 1,  4,  96, 0},
    {          &Iden_BtlPsy_Hold, 3,  1,    {1, 3, 2, 0}, 3,  4,  96, 0},
    {          &Iden_BtlPsy_Hold, 3,  1,    {1, 3, 2, 0}, 4,  4,  96, 0},
    {          &Iden_BtlPsy_Hold, 3,  1,    {1, 3, 2, 0}, 5,  4,  96, 0},
    {          &Iden_BtlPsy_Hold, 3,  4,    {1, 3, 2, 0}, 1,  4,  96, 0},
    {          &Iden_BtlPsy_Hold, 3,  4,    {1, 3, 2, 0}, 2,  4,  96, 0},
    {          &Iden_BtlPsy_Hold, 3,  4,    {1, 3, 2, 0}, 3,  4,  96, 0},
    {          &Iden_BtlPsy_Hold, 3,  4,    {1, 3, 2, 0}, 4,  4,  96, 0},
    {    &Iden_BtlPsy_StreetLive, 3,  1,    {1, 3, 2, 0}, 1,  4,  80, 0},
    {    &Iden_BtlPsy_StreetLive, 3,  1,    {1, 3, 2, 0}, 2,  4,  80, 0},
    {    &Iden_BtlPsy_StreetLive, 3,  1,    {1, 3, 2, 0}, 3,  4,  80, 0},
    {    &Iden_BtlPsy_StreetLive, 3,  1,    {1, 3, 2, 0}, 4,  4,  16, 0},
    {    &Iden_BtlPsy_StreetLive, 3,  1,    {1, 3, 2, 0}, 5,  4,   4, 0},
    {    &Iden_BtlPsy_StreetLive, 3,  1,    {1, 3, 2, 0}, 6,  4,  20, 0},
    {    &Iden_BtlPsy_StreetLive, 3,  1,    {1, 3, 2, 0}, 7,  4,  20, 0},
    {    &Iden_BtlPsy_StreetLive, 3,  1,    {1, 3, 2, 0}, 8,  4,  20, 0},
    {    &Iden_BtlPsy_StreetLive, 3,  1,    {5, 7, 6, 0}, 1,  8,  80, 0},
    {    &Iden_BtlPsy_StreetLive, 3,  1,    {5, 7, 6, 0}, 1,  8,  80, 0},
    {    &Iden_BtlPsy_StreetLive, 3,  1,    {5, 7, 6, 0}, 1,  8,  80, 0},
    {    &Iden_BtlPsy_StreetLive, 3,  1,    {5, 7, 6, 0}, 1,  9,  80, 0},
    {    &Iden_BtlPsy_StreetLive, 3,  1,    {5, 7, 6, 0}, 2,  8,  80, 0},
    {    &Iden_BtlPsy_StreetLive, 3,  1,    {5, 7, 6, 0}, 3,  8,  80, 0},
    {    &Iden_BtlPsy_StreetLive, 3,  1,    {5, 7, 6, 0}, 5,  8,  80, 0},
    {    &Iden_BtlPsy_StreetLive, 3,  1,    {5, 7, 6, 0}, 2,  9,  80, 0},
    {    &Iden_BtlPsy_StreetLive, 3,  1,    {5, 7, 6, 0}, 4,  8,  80, 0},
    {    &Iden_BtlPsy_StreetLive, 3,  1,    {5, 7, 6, 0}, 6,  8,  80, 0},
    {    &Iden_BtlPsy_StreetLive, 3,  1,    {5, 7, 6, 0}, 7,  8,  80, 0},
    {    &Iden_BtlPsy_StreetLive, 3,  1,    {5, 7, 6, 0}, 8,  8,  80, 0},
    {    &Iden_BtlPsy_StreetLive, 3,  1,    {5, 7, 6, 0}, 6,  9,  80, 0},
    {     &Iden_BtlPsy_Territory, 3,  1,    {1, 3, 2, 0}, 0,  4,  16, 0},
    {     &Iden_BtlPsy_Territory, 3,  1,    {1, 3, 2, 0}, 1,  4,  16, 0},
    {     &Iden_BtlPsy_Territory, 3,  1,    {1, 3, 2, 0}, 5,  4,  16, 0},
    {   &Iden_BtlPsy_ChargeLaser, 3,  1,    {1, 3, 2, 0}, 0,  4, 220, 0},
    {   &Iden_BtlPsy_ChargeLaser, 3,  1,    {1, 3, 2, 0}, 0,  5, 220, 0},
    {   &Iden_BtlPsy_ChargeLaser, 3,  1,    {6, 8, 7, 0}, 0,  9,  64, 0},
    {   &Iden_BtlPsy_ChargeLaser, 3,  1,    {6, 8, 7, 0}, 0, 10,  64, 0},
    {   &Iden_BtlPsy_ChargeLaser, 3,  1,    {1, 3, 2, 0}, 2,  4, 220, 0},
    {   &Iden_BtlPsy_ChargeLaser, 3,  1,    {1, 3, 2, 0}, 2,  5, 220, 0},
    {       &Iden_BtlPsy_Recover, 3,  1,    {1, 3, 2, 0}, 0,  4,  32, 0},
    {       &Iden_BtlPsy_Recover, 3,  1,    {1, 3, 2, 0}, 1,  4,  32, 0},
    {       &Iden_BtlPsy_Recover, 3,  1,    {1, 3, 2, 0}, 2,  4,  32, 0},
    {       &Iden_BtlPsy_Recover, 3,  1,    {1, 3, 2, 0}, 0,  5,  32, 0},
    {       &Iden_BtlPsy_Recover, 3,  1,    {1, 3, 2, 0}, 1,  5,  32, 0},
    {       &Iden_BtlPsy_Recover, 3,  1,    {1, 3, 2, 0}, 2,  5,  32, 0},
    {       &Iden_BtlPsy_Recover, 3,  1,    {1, 3, 2, 0}, 0,  6,  32, 0},
    {       &Iden_BtlPsy_Recover, 3,  1,    {1, 3, 2, 0}, 1,  6,  32, 0},
    {       &Iden_BtlPsy_Recover, 3,  1,    {1, 3, 2, 0}, 2,  6,  32, 0},
    {          &Iden_BtlPsy_Hold, 3,  3,    {1, 3, 2, 0}, 4,  4,  96, 0},
    {          &Iden_BtlPsy_Hold, 3,  3,    {1, 3, 2, 0}, 5,  4,  96, 0},
    {          &Iden_BtlPsy_Hold, 3,  3,    {1, 3, 2, 0}, 6,  4,  96, 0},
    {          &Iden_BtlPsy_Hold, 3,  3,    {1, 3, 2, 0}, 7,  4,  96, 0},
    {&Iden_BtlPsy_BadgeFormation, 3,  1,    {1, 3, 2, 0}, 1,  4,  48, 0},
    {&Iden_BtlPsy_BadgeFormation, 3,  1,    {1, 3, 2, 0}, 0,  4,  48, 0},
    {&Iden_BtlPsy_BadgeFormation, 3,  1,    {1, 3, 2, 0}, 2,  4,  48, 0},
};

// Nonmatching: the BattleSpriteAnimation field stores are scheduled differently.
s32 BtlPsyAnim_Load(BattleSprite* cSprite, s32 engine, s32 direct, s32 index, u16 playOnce) {
    const BtlPsyAnimEntry* params = &BtlPsyAnim_Table[index];
    BattleSpriteAnimation  anim;

    BtlSprite_InitAnim(&anim.anim, engine, params->binIden);
    anim.anim.bits_7_9  = 6;
    anim.anim.unk_18    = params->loadType;
    anim.anim.packIndex = params->packIndex;
    if (direct == 0) {
        anim.anim.bits_10_11 = 1;
        anim.anim.unk_1C     = params->entry.charDataIndex;
        anim.anim.unk_1E     = params->charTiles << 5;
        anim.anim.unk_26     = params->entry.cellDataIndex;
        anim.anim.unk_28     = params->entry.animDataIndex;
        anim.anim.unk_20     = params->paletteEntry;
        anim.anim.animIndex  = params->entry.animIndex + 1;
        anim.animTable       = &params->entry;
    } else {
        anim.anim.bits_10_11 = 0;
        anim.anim.unk_1C     = params->entry.charDataIndex;
        anim.anim.unk_26     = params->entry.cellDataIndex;
        anim.anim.unk_28     = params->entry.animDataIndex;
        anim.anim.unk_20     = params->paletteEntry;
        anim.anim.animIndex  = 1;
        anim.animTable       = NULL;
    }
    if (BtlSprite_Load(cSprite, &anim) == 0) {
        return 0;
    }
    BtlSprite_SetAnim(cSprite, params->animTableIndex, playOnce);
    return 1;
}

void BtlPsyAnim_SetAnim(BattleSprite* cSprite, s32 index, s32 playOnce) {
    const BtlPsyAnimEntry* params = &BtlPsyAnim_Table[index];

    BtlSprite_SetAnim(cSprite, params->animTableIndex, playOnce);
}
