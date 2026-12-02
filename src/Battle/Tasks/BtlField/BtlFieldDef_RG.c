#include "Battle/Tasks/BtlField.h"

/// The background pack of each sub-screen field, indexed like BtlField_RG_Defs.
static const BinIdentifier BtlField_RG_Idens[27] = {
    {3, "Apl_Fur/Grp_BtlFld_Ce001RG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_Ce001RG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_Ce002RG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_Ce003RG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_Ce004RG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_No001RG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_No002RG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_No003RG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_No004RG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_No005RG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_No006RG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_No006RG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_No008RG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_No009RG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_No010RG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_Ea001RG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_Ea002RG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_Ea003RG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_So001RG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_So002RG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_We001RG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_Mk014RG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_We003RG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_We004RG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_Ex001RG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_Ex001RG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_So001RG.bin"},
};

/// The stage layout of each sub-screen field, indexed like BtlField_RG_Defs.
static const BtlFieldRectRG BtlField_RG_Rects[27] = {
    { 8, 54, -40}, // Ce001RG
    { 8, 54, -40}, // Ce001RG
    { 8, 58, -40}, // Ce002RG
    { 8, 54, -40}, // Ce003RG
    { 8, 54, -40}, // Ce004RG
    { 8, 72, -40}, // No001RG
    { 8, 58, -40}, // No002RG
    { 8, 56, -40}, // No003RG
    { 8, 60, -40}, // No004RG
    { 8, 56, -40}, // No005RG
    { 8, 48, -40}, // No006RG
    { 8, 48, -40}, // No006RG
    { 8, 48, -40}, // No008RG
    { 8, 56, -40}, // No009RG
    { 8, 56, -40}, // No010RG
    {61, 51,   0}, // Ea001RG
    { 8, 52, -40}, // Ea002RG
    { 8, 64, -40}, // Ea003RG
    { 8, 56, -40}, // So001RG
    { 8, 54, -40}, // So002RG
    { 8, 52, -40}, // We001RG
    { 8, 40, -40}, // Mk014RG
    { 8, 48, -40}, // We003RG
    { 8, 56, -40}, // We004RG
    { 8, 40, -40}, // Ex001RG
    { 8, 40, -40}, // Ex001RG
    { 8, 56, -40}, // So001RG
};

const BtlFieldExtraRG BtlField_RG_Extras[3] = {
    {5, 15040, 3, 4},
    {4,  5568, 3, 4},
    {4,  3264, 3, 4},
};

const BtlFieldDefRG BtlField_RG_Defs[41] = {
    { &BtlField_RG_Idens[0],  &BtlField_RG_Rects[0], BtlFieldScripts_Ce001RG, 1, 2, 3, 11, 1, 2, 28032, 26752, 1, 2, 13, 255, 0,
     0                                                                                                                            },
    { &BtlField_RG_Idens[1],  &BtlField_RG_Rects[1], BtlFieldScripts_Ce001RG, 1, 2, 3, 11, 1, 2, 28032, 26752, 1, 2, 13, 255, 0,
     0                                                                                                                            },
    { &BtlField_RG_Idens[2],  &BtlField_RG_Rects[2], BtlFieldScripts_Ce002RG, 1, 2, 3, 11, 1, 2, 30144, 27648, 1, 2, 14, 255, 0,
     0                                                                                                                            },
    { &BtlField_RG_Idens[3],  &BtlField_RG_Rects[3], BtlFieldScripts_Ce003RG, 1, 2, 3, 10, 1, 2, 24576, 26624, 1, 2, 13, 255, 0,
     0                                                                                                                            },
    { &BtlField_RG_Idens[4],  &BtlField_RG_Rects[4],                    NULL, 1, 2, 3, 15, 1, 2, 31744, 31424, 1, 2,  0,   0, 0, 0},
    { &BtlField_RG_Idens[5],  &BtlField_RG_Rects[5],                    NULL, 1, 2, 3, 15, 1, 2, 30080, 30144, 1, 2,  0, 255, 0, 0},
    { &BtlField_RG_Idens[6],  &BtlField_RG_Rects[6], BtlFieldScripts_No002RG, 1, 2, 3, 12, 1, 2, 25152, 25152, 1, 2,  1, 255, 0,
     0                                                                                                                            },
    { &BtlField_RG_Idens[7],  &BtlField_RG_Rects[7],                    NULL, 1, 2, 3, 15, 1, 2, 30592, 29824, 1, 2,  0,   1, 0, 0},
    { &BtlField_RG_Idens[8],  &BtlField_RG_Rects[8],                    NULL, 1, 2, 3, 15, 1, 2, 26752, 27968, 1, 2,  0, 255, 0, 0},
    { &BtlField_RG_Idens[9],  &BtlField_RG_Rects[9],                    NULL, 1, 2, 3, 15, 1, 2, 26624, 30272, 1, 2,  0, 255, 0, 0},
    {&BtlField_RG_Idens[10], &BtlField_RG_Rects[10],                    NULL, 1, 2, 3, 15, 1, 2, 30720, 30208, 1, 2,  0, 255, 0, 0},
    {&BtlField_RG_Idens[11], &BtlField_RG_Rects[11],                    NULL, 1, 2, 3, 15, 1, 2, 30720, 30208, 1, 2,  0, 255, 0, 0},
    {&BtlField_RG_Idens[12], &BtlField_RG_Rects[12],                    NULL, 1, 2, 3, 15, 1, 2, 24320, 32704, 1, 2,  0, 255, 0, 0},
    {&BtlField_RG_Idens[13], &BtlField_RG_Rects[13],                    NULL, 1, 2, 3, 15, 1, 2, 29760, 21824, 1, 2,  0, 255, 0, 0},
    {&BtlField_RG_Idens[14], &BtlField_RG_Rects[14], BtlFieldScripts_No010RG, 1, 2, 3, 12, 1, 2, 27520, 24640, 1, 2,  1, 255, 0,
     0                                                                                                                            },
    {&BtlField_RG_Idens[15], &BtlField_RG_Rects[15],                    NULL, 1, 2, 3, 15, 1, 2, 29440, 28480, 1, 2,  0, 255, 0, 0},
    {&BtlField_RG_Idens[16], &BtlField_RG_Rects[16],                    NULL, 1, 2, 3, 15, 1, 2, 27712, 23424, 1, 2,  0, 255, 0, 0},
    {&BtlField_RG_Idens[17], &BtlField_RG_Rects[17],                    NULL, 1, 2, 3, 15, 1, 2, 32768, 26880, 1, 2,  0, 255, 0, 0},
    {&BtlField_RG_Idens[18], &BtlField_RG_Rects[18],                    NULL, 1, 2, 3, 15, 1, 2, 32256, 31808, 1, 2,  0, 255, 0, 0},
    {&BtlField_RG_Idens[19], &BtlField_RG_Rects[19],                    NULL, 1, 2, 3, 15, 1, 2, 27904, 26048, 1, 2,  0, 255, 0, 0},
    {&BtlField_RG_Idens[20], &BtlField_RG_Rects[20],                    NULL, 1, 2, 3, 15, 1, 2, 31168, 30592, 1, 2,  0,   2, 0, 0},
    {&BtlField_RG_Idens[21], &BtlField_RG_Rects[21],                    NULL, 1, 2, 3, 15, 1, 2, 24000, 26432, 1, 2,  0, 255, 0, 0},
    {&BtlField_RG_Idens[22], &BtlField_RG_Rects[22],                    NULL, 1, 2, 3, 15, 1, 2, 31808, 25280, 1, 2,  0, 255, 0, 0},
    {&BtlField_RG_Idens[23], &BtlField_RG_Rects[23],                    NULL, 1, 2, 3, 15, 1, 2, 31296, 32768, 1, 2,  0, 255, 0, 0},
    {&BtlField_RG_Idens[24], &BtlField_RG_Rects[24],                    NULL, 1, 2, 3, 15, 1, 2, 17664, 12032, 1, 2,  0, 255, 0, 0},
    {&BtlField_RG_Idens[25], &BtlField_RG_Rects[25],                    NULL, 1, 2, 3, 15, 1, 2, 17664, 12032, 1, 2,  0, 255, 0, 0},
    {&BtlField_RG_Idens[18], &BtlField_RG_Rects[18],                    NULL, 1, 2, 3, 15, 1, 2, 32256, 31808, 1, 2,  0, 255, 0, 0},
    { &BtlField_RG_Idens[6],  &BtlField_RG_Rects[6],                    NULL, 1, 2, 4, 15, 1, 2, 25152, 25152, 1, 2,  0, 255, 0, 0},
    {&BtlField_RG_Idens[13], &BtlField_RG_Rects[13],                    NULL, 1, 2, 4, 15, 1, 2, 29760, 21824, 1, 2,  0, 255, 0, 0},
    {&BtlField_RG_Idens[17], &BtlField_RG_Rects[17],                    NULL, 1, 2, 4, 15, 1, 2, 32768, 26880, 1, 2,  0, 255, 0, 0},
    { &BtlField_RG_Idens[2],  &BtlField_RG_Rects[2],                    NULL, 1, 2, 4, 15, 1, 2, 30144, 27648, 1, 2,  0, 255, 0, 0},
    {&BtlField_RG_Idens[14], &BtlField_RG_Rects[14],                    NULL, 1, 2, 4, 15, 1, 2, 27520, 24640, 1, 2,  0, 255, 0, 0},
    {&BtlField_RG_Idens[10], &BtlField_RG_Rects[10],                    NULL, 1, 2, 4, 15, 1, 2, 30720, 30208, 1, 2,  0, 255, 0, 0},
    {&BtlField_RG_Idens[12], &BtlField_RG_Rects[12],                    NULL, 1, 2, 4, 15, 1, 2, 24320, 32704, 1, 2,  0, 255, 0, 0},
    { &BtlField_RG_Idens[9],  &BtlField_RG_Rects[9],                    NULL, 1, 2, 4, 15, 1, 2, 26624, 30272, 1, 2,  0, 255, 0, 0},
    {&BtlField_RG_Idens[23], &BtlField_RG_Rects[23],                    NULL, 1, 2, 4, 15, 1, 2, 31296, 32768, 1, 2,  0, 255, 0, 0},
    { &BtlField_RG_Idens[4],  &BtlField_RG_Rects[4],                    NULL, 1, 2, 4, 15, 1, 2, 31744, 31424, 1, 2,  0,   0, 0, 0},
    {&BtlField_RG_Idens[22], &BtlField_RG_Rects[22],                    NULL, 1, 2, 4, 15, 1, 2, 31808, 25280, 1, 2,  0, 255, 0, 0},
    { &BtlField_RG_Idens[5],  &BtlField_RG_Rects[5],                    NULL, 1, 2, 4, 15, 1, 2, 30080, 30144, 1, 2,  0, 255, 0, 0},
    { &BtlField_RG_Idens[1],  &BtlField_RG_Rects[1],                    NULL, 1, 2, 4, 15, 1, 2, 28032, 26752, 1, 2,  0, 255, 0, 0},
    {&BtlField_RG_Idens[21], &BtlField_RG_Rects[21],                    NULL, 1, 2, 3, 15, 1, 2, 24000, 26432, 1, 2,  0, 255, 0, 0},
};
