#include "Battle/Tasks/BtlField.h"

const BinIdentifier BtlField_UG_Idens[27] = {
    {3, "Apl_Fur/Grp_BtlFld_No001UG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_Ce001UG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_Ce002UG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_Ce003UG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_Ce004UG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_No001UG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_No002UG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_No003UG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_No004UG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_No005UG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_No006UG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_No006UG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_No008UG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_No009UG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_No010UG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_Ea001UG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_Ea002UG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_Ea003UG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_So001UG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_So002UG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_We001UG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_Mk014UG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_We003UG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_We004UG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_Ex001UG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_Ex001UG.bin"},
    {3, "Apl_Fur/Grp_BtlFld_Ex003UG.bin"},
};

/// The stage layout of each main-screen field, indexed like BtlField_UG_Defs.
static const BtlFieldRectUG BtlField_UG_Rects[27] = {
    {384, 112, 112, 384}, // No001UG
    {512, 192, 192, 384}, // Ce001UG
    {384,  80,  80, 272}, // Ce002UG
    {384, 128, 128, 320}, // Ce003UG
    {304,  80,  80, 272}, // Ce004UG
    {384, 128, 128, 384}, // No001UG
    {384, 128, 128, 320}, // No002UG
    {464,  80,  80, 272}, // No003UG
    {384, 128, 128, 320}, // No004UG
    {464, 144, 144, 320}, // No005UG
    {304,  88, 120, 320}, // No006UG
    {304,  88, 120, 320}, // No006UG
    {384, 128, 128, 320}, // No008UG
    {384, 160, 160, 352}, // No009UG
    {384, 128, 128, 320}, // No010UG
    {384,  96, 144, 320}, // Ea001UG
    {384,  80,  80, 272}, // Ea002UG
    {464,  80,  80, 288}, // Ea003UG
    {384, 128, 128, 336}, // So001UG
    {464,  80,  80, 272}, // So002UG
    {464, 128,  80, 320}, // We001UG
    {384, 156, 156, 352}, // Mk014UG
    {304, 128, 128, 296}, // We003UG
    {464, 128, 128, 336}, // We004UG
    {384, 128, 128, 352}, // Ex001UG
    {384, 128, 128, 352}, // Ex001UG
    {384, 128, 128, 336}, // Ex003UG
};

const BtlFieldDefUG BtlField_UG_Defs[41] = {
    { &BtlField_UG_Idens[5],  &BtlField_UG_Rects[5],                    NULL, 1, 2, 3, 15, 1, 2, 22784, 22720, 1, 2, 3, 4, 0,  4},
    { &BtlField_UG_Idens[1],  &BtlField_UG_Rects[1],                    NULL, 1, 2, 3, 15, 1, 2, 31744, 32768, 1, 2, 3, 4, 0,  0},
    { &BtlField_UG_Idens[2],  &BtlField_UG_Rects[2],                    NULL, 1, 2, 3, 15, 1, 2, 21504, 18784, 1, 2, 3, 4, 0,  1},
    { &BtlField_UG_Idens[3],  &BtlField_UG_Rects[3],                    NULL, 1, 2, 3, 15, 1, 2, 24896, 23360, 1, 2, 3, 4, 0,  2},
    { &BtlField_UG_Idens[4],  &BtlField_UG_Rects[4], BtlFieldScripts_Ce004UG, 1, 2, 3, 13, 1, 2, 25280, 25280, 1, 2, 3, 4, 2,  3},
    { &BtlField_UG_Idens[5],  &BtlField_UG_Rects[5],                    NULL, 1, 2, 3, 15, 1, 2, 22784, 22720, 1, 2, 3, 4, 0,  4},
    { &BtlField_UG_Idens[6],  &BtlField_UG_Rects[6], BtlFieldScripts_No002UG, 1, 2, 3, 13, 1, 2, 21504, 24576, 1, 2, 3, 4, 1,  5},
    { &BtlField_UG_Idens[7],  &BtlField_UG_Rects[7],                    NULL, 1, 2, 3, 15, 1, 2, 28512, 28704, 1, 2, 3, 4, 0,  6},
    { &BtlField_UG_Idens[8],  &BtlField_UG_Rects[8],                    NULL, 1, 2, 3, 15, 1, 2, 24224, 22528, 1, 2, 3, 4, 0,  7},
    { &BtlField_UG_Idens[9],  &BtlField_UG_Rects[9],                    NULL, 1, 2, 3, 15, 1, 2, 30208, 32672, 1, 2, 3, 4, 0,  8},
    {&BtlField_UG_Idens[10], &BtlField_UG_Rects[10],                    NULL, 1, 2, 3, 15, 1, 2, 24192, 23648, 1, 2, 3, 4, 0,  9},
    {&BtlField_UG_Idens[11], &BtlField_UG_Rects[11],                    NULL, 1, 2, 3, 15, 1, 2, 24192, 23648, 1, 2, 3, 4, 0,  9},
    {&BtlField_UG_Idens[12], &BtlField_UG_Rects[12],                    NULL, 1, 2, 3, 15, 1, 2, 18976, 19392, 1, 2, 3, 4, 0, 10},
    {&BtlField_UG_Idens[13], &BtlField_UG_Rects[13],                    NULL, 1, 2, 3, 15, 1, 2, 23584, 25824, 1, 2, 3, 4, 0, 11},
    {&BtlField_UG_Idens[14], &BtlField_UG_Rects[14],                    NULL, 1, 2, 3, 15, 1, 2, 26688, 26336, 1, 2, 3, 4, 0, 12},
    {&BtlField_UG_Idens[15], &BtlField_UG_Rects[15],                    NULL, 1, 2, 3, 15, 1, 2, 29568, 30528, 1, 2, 3, 4, 0, 13},
    {&BtlField_UG_Idens[16], &BtlField_UG_Rects[16],                    NULL, 1, 2, 3, 15, 1, 2, 23072, 22432, 1, 2, 3, 4, 0, 14},
    {&BtlField_UG_Idens[17], &BtlField_UG_Rects[17],                    NULL, 1, 2, 3, 15, 1, 2, 28160, 27936, 1, 2, 3, 4, 0, 15},
    {&BtlField_UG_Idens[18], &BtlField_UG_Rects[18],                    NULL, 1, 2, 3, 15, 1, 2, 25152, 25248, 1, 2, 3, 4, 0, 16},
    {&BtlField_UG_Idens[19], &BtlField_UG_Rects[19],                    NULL, 1, 2, 3, 15, 1, 2, 28928, 28384, 1, 2, 3, 4, 0, 17},
    {&BtlField_UG_Idens[20], &BtlField_UG_Rects[20],                    NULL, 1, 2, 3, 15, 1, 2, 29568, 32672, 1, 2, 3, 4, 0, 18},
    {&BtlField_UG_Idens[21], &BtlField_UG_Rects[21],                    NULL, 1, 2, 3, 15, 1, 2, 30784, 30560, 1, 2, 3, 4, 0, 19},
    {&BtlField_UG_Idens[22], &BtlField_UG_Rects[22],                    NULL, 1, 2, 3, 15, 1, 2, 14688, 18496, 1, 2, 3, 4, 0, 20},
    {&BtlField_UG_Idens[23], &BtlField_UG_Rects[23],                    NULL, 1, 2, 3, 15, 1, 2, 29792, 32416, 1, 2, 3, 4, 0, 21},
    {&BtlField_UG_Idens[24], &BtlField_UG_Rects[24],                    NULL, 1, 2, 3, 15, 1, 2, 23776, 22464, 1, 2, 3, 4, 0, 22},
    {&BtlField_UG_Idens[25], &BtlField_UG_Rects[25],                    NULL, 1, 2, 3, 15, 1, 2, 23776, 22464, 1, 2, 3, 4, 0, 22},
    {&BtlField_UG_Idens[26], &BtlField_UG_Rects[26],                    NULL, 1, 2, 3, 15, 1, 2, 25056, 24416, 1, 2, 3, 4, 0, 16},
    { &BtlField_UG_Idens[6],  &BtlField_UG_Rects[6],                    NULL, 1, 2, 4, 15, 1, 2, 21504, 24576, 1, 2, 3, 4, 0,  5},
    {&BtlField_UG_Idens[13], &BtlField_UG_Rects[13],                    NULL, 1, 2, 4, 15, 1, 2, 23584, 25824, 1, 2, 3, 4, 0, 11},
    {&BtlField_UG_Idens[17], &BtlField_UG_Rects[17],                    NULL, 1, 2, 4, 15, 1, 2, 28160, 27936, 1, 2, 3, 4, 0, 15},
    { &BtlField_UG_Idens[2],  &BtlField_UG_Rects[2],                    NULL, 1, 2, 4, 15, 1, 2, 21504, 18784, 1, 2, 3, 4, 0,  1},
    {&BtlField_UG_Idens[14], &BtlField_UG_Rects[14],                    NULL, 1, 2, 4, 15, 1, 2, 26688, 26336, 1, 2, 3, 4, 0, 12},
    {&BtlField_UG_Idens[10], &BtlField_UG_Rects[10],                    NULL, 1, 2, 4, 15, 1, 2, 24192, 23648, 1, 2, 3, 4, 0,  9},
    {&BtlField_UG_Idens[12], &BtlField_UG_Rects[12],                    NULL, 1, 2, 4, 15, 1, 2, 18976, 19392, 1, 2, 3, 4, 0, 10},
    { &BtlField_UG_Idens[9],  &BtlField_UG_Rects[9],                    NULL, 1, 2, 4, 15, 1, 2, 30208, 32672, 1, 2, 3, 4, 0,  8},
    {&BtlField_UG_Idens[23], &BtlField_UG_Rects[23],                    NULL, 1, 2, 4, 15, 1, 2, 29792, 32416, 1, 2, 3, 4, 0, 21},
    { &BtlField_UG_Idens[4],  &BtlField_UG_Rects[4],                    NULL, 1, 2, 4, 15, 1, 2, 25280, 25280, 1, 2, 3, 4, 0,  3},
    {&BtlField_UG_Idens[22], &BtlField_UG_Rects[22],                    NULL, 1, 2, 4, 15, 1, 2, 14688, 18496, 1, 2, 3, 4, 0, 20},
    { &BtlField_UG_Idens[5],  &BtlField_UG_Rects[5],                    NULL, 1, 2, 4, 15, 1, 2, 22784, 22720, 1, 2, 3, 4, 0,  4},
    { &BtlField_UG_Idens[1],  &BtlField_UG_Rects[1],                    NULL, 1, 2, 4, 15, 1, 2, 31744, 32768, 1, 2, 3, 4, 0,  0},
    {&BtlField_UG_Idens[21], &BtlField_UG_Rects[21],                    NULL, 1, 2, 3, 15, 1, 2, 30784, 30560, 1, 2, 3, 4, 0, 19},
};
