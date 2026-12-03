#include "Battle/Tasks/BtlField.h"

static const BattleBgAnimFrame  BtlFieldScript_No002UG_0_Anim[7];
static const BattleBgScriptWord BtlFieldScript_Ce004UG_0[4];
static const BattleBgScriptWord BtlFieldScript_No002UG_0[6];
static const BattleBgScriptWord BtlFieldScript_Ce004UG_1[10];

const BattleBgScriptWord* BtlFieldScripts_No002UG[1] = {BtlFieldScript_No002UG_0};

const BattleBgScriptWord* BtlFieldScripts_Ce004UG[2] = {BtlFieldScript_Ce004UG_0, BtlFieldScript_Ce004UG_1};

static const BattleBgScriptWord BtlFieldScript_Ce004UG_0[4] = {
    {.run = BtlBgScript_CmdLoadPalette},
    {.value = 0x00030001},
    {.value = 0x000D0002},
    {.run = BtlBgScript_CmdEnd},
};

static const BattleBgScriptWord BtlFieldScript_No002UG_0[6] = {
    {.run = BtlBgScript_CmdLoadSlot},
    {.anims = BtlFieldScript_No002UG_0_Anim},
    {.value = 0x00000002},
    {.value = 0x03000000},
    {.value = 0x000D0001},
    {.run = BtlBgScript_CmdEnd},
};

static const BattleBgScriptWord BtlFieldScript_Ce004UG_1[10] = {
    {.run = BtlBgScript_CmdLoadPalette}, {.value = 0x00040003}, {.value = 0x000D0002},
    {.run = BtlBgScript_CmdLoadChar},    {.value = 0x00040001}, {.value = 0x03000001},
    {.run = BtlBgScript_CmdLoadChar},    {.value = 0x00040002}, {.value = 0x03000002},
    {.run = BtlBgScript_CmdEnd},
};

static const BattleBgAnimFrame BtlFieldScript_No002UG_0_Anim[7] = {
    {0, -2,  0},
    {3,  2,  0},
    {3,  1, 64},
    {0, -2,  0},
    {4,  2,  0},
    {4,  1, 64},
    {0, -1,  0},
};
