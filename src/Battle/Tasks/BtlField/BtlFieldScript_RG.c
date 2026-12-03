#include "Battle/Tasks/BtlField.h"

static const BattleBgScriptWord BtlFieldScript_No002RG[];
static const BattleBgScriptWord BtlFieldScript_No010RG[];
static const BattleBgAnimFrame  BtlFieldScript_No002RG_Anim[];
static const BattleBgScriptWord BtlFieldScript_Ce001RG_8[];
static const BattleBgScriptWord BtlFieldScript_Ce001RG_3[];
static const BattleBgScriptWord BtlFieldScript_Ce001RG_11[];
static const BattleBgScriptWord BtlFieldScript_Ce001RG_1[];
static const BattleBgScriptWord BtlFieldScript_Ce001RG_4[];
static const BattleBgScriptWord BtlFieldScript_Ce001RG_7[];
static const BattleBgScriptWord BtlFieldScript_Ce001RG_10[];
static const BattleBgScriptWord BtlFieldScript_Ce001RG_6[];
static const BattleBgScriptWord BtlFieldScript_Ce001RG_9[];
static const BattleBgScriptWord BtlFieldScript_Ce001RG_0[];
static const BattleBgScriptWord BtlFieldScript_Ce001RG_12[];
static const BattleBgScriptWord BtlFieldScript_Ce001RG_2[];
static const BattleBgScriptWord BtlFieldScript_Ce001RG_5[];
static const BattleBgAnimFrame  BtlFieldScript_Ce001RG_2_Anim0[];
static const BattleBgAnimFrame  BtlFieldScript_Ce001RG_5_Anim0[];
static const BattleBgAnimFrame  BtlFieldScript_Ce003RG_8_Anim0[];
static const BattleBgAnimFrame  BtlFieldScript_Ce003RG_8_Anim1[];
static const BattleBgAnimFrame  BtlFieldScript_Ce003RG_3_Anim1[];
static const BattleBgAnimFrame  BtlFieldScript_Ce003RG_11_Anim0[];
static const BattleBgAnimFrame  BtlFieldScript_Ce003RG_7_Anim0[];
static const BattleBgAnimFrame  BtlFieldScript_Ce003RG_7_Anim1[];
static const BattleBgAnimFrame  BtlFieldScript_Ce003RG_10_Anim1[];
static const BattleBgAnimFrame  BtlFieldScript_Ce003RG_6_Anim0[];
static const BattleBgAnimFrame  BtlFieldScript_Ce003RG_9_Anim1[];
static const BattleBgAnimFrame  BtlFieldScript_Ce003RG_2_Anim0[];
static const BattleBgAnimFrame  BtlFieldScript_Ce003RG_5_Anim0[];
static const BattleBgAnimFrame  BtlFieldScript_Ce001RG_12_Anim0[];
static const BattleBgAnimFrame  BtlFieldScript_No010RG_Anim[];
static const BattleBgAnimFrame  BtlFieldScript_Ce001RG_11_Anim0[];
static const BattleBgAnimFrame  BtlFieldScript_Ce001RG_4_Anim0[];
static const BattleBgAnimFrame  BtlFieldScript_Ce001RG_7_Anim0[];
static const BattleBgAnimFrame  BtlFieldScript_Ce001RG_9_Anim0[];
static const BattleBgAnimFrame  BtlFieldScript_Ce003RG_12_Anim0[];
static const BattleBgAnimFrame  BtlFieldScript_Ce003RG_3_Anim0[];
static const BattleBgAnimFrame  BtlFieldScript_Ce003RG_11_Anim1[];
static const BattleBgAnimFrame  BtlFieldScript_Ce003RG_10_Anim0[];
static const BattleBgAnimFrame  BtlFieldScript_Ce003RG_6_Anim1[];
static const BattleBgAnimFrame  BtlFieldScript_Ce003RG_2_Anim1[];
static const BattleBgAnimFrame  BtlFieldScript_Ce003RG_5_Anim1[];
static const BattleBgAnimFrame  BtlFieldScript_Ce001RG_1_Anim0[];
static const BattleBgAnimFrame  BtlFieldScript_Ce001RG_10_Anim0[];
static const BattleBgAnimFrame  BtlFieldScript_Ce003RG_12_Anim1[];
static const BattleBgAnimFrame  BtlFieldScript_Ce003RG_1_Anim0[];
static const BattleBgAnimFrame  BtlFieldScript_Ce003RG_9_Anim0[];
static const BattleBgAnimFrame  BtlFieldScript_Ce001RG_8_Anim0[];
static const BattleBgAnimFrame  BtlFieldScript_Ce001RG_6_Anim0[];
static const BattleBgAnimFrame  BtlFieldScript_Ce003RG_1_Anim1[];
static const BattleBgAnimFrame  BtlFieldScript_Ce001RG_3_Anim0[];
static const BattleBgAnimFrame  BtlFieldScript_Ce003RG_4_Anim0[];
static const BattleBgAnimFrame  BtlFieldScript_Ce003RG_4_Anim1[];

const BattleBgScriptWord* BtlFieldScripts_No010RG[1] = {BtlFieldScript_No010RG};

const BattleBgScriptWord* BtlFieldScripts_No002RG[1] = {BtlFieldScript_No002RG};

static const BattleBgScriptWord BtlFieldScript_Ce002RG_13[4] = {
    {.run = BtlBgScript_CmdLoadPalette}, {.value = 0x00030001}, {.value = 0x000B0004}, {.run = BtlBgScript_CmdEnd}};

static const BattleBgAnimFrame BtlFieldScript_Ce001RG_0_Anim1[3] = {
    {65,  1, 64},
    {66,  1, 64},
    { 0, -1,  0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce001RG_2_Anim1[4] = {
    {70,  1, 12},
    {71,  1, 12},
    {72,  1, 12},
    { 0, -1,  0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce001RG_8_Anim1[4] = {
    {12,  1,  32},
    {13,  1,  32},
    {14,  1, 128},
    { 0, -1,   0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce001RG_5_Anim1[4] = {
    {76,  1, 10},
    {77,  1, 10},
    {78,  1, 10},
    { 0, -1,  0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce001RG_7_Anim1[4] = {
    {42,  1, 32},
    {43,  1, 32},
    {44,  1, 32},
    { 0, -1,  0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce001RG_6_Anim1[4] = {
    {54,  1,  64},
    {55,  1,   8},
    {56,  1, 320},
    { 0, -1,   0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce001RG_11_Anim1[4] = {
    {24,  1, 96},
    {25,  1, 96},
    {26,  1, 96},
    { 0, -1,  0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce001RG_10_Anim1[4] = {
    {48,  1,  64},
    {49,  1,  64},
    {50,  1, 320},
    { 0, -1,   0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce001RG_1_Anim1[4] = {
    {30,  1, 16},
    {31,  1, 16},
    {32,  1, 16},
    { 0, -1,  0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce001RG_3_Anim1[4] = {
    {18,  1, 8},
    {19,  1, 8},
    {20,  1, 8},
    { 0, -1, 0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce001RG_12_Anim1[4] = {
    {4,  1, 8},
    {6,  1, 8},
    {8,  1, 8},
    {0, -1, 0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce001RG_9_Anim1[4] = {
    {60,  1,  64},
    {61,  1,  64},
    {62,  1, 320},
    { 0, -1,   0}
};

static const BattleBgScriptWord BtlFieldScript_No002RG[6] = {{.run = BtlBgScript_CmdLoadSlot},
                                                             {.anims = BtlFieldScript_No002RG_Anim},
                                                             {.value = 2},
                                                             {.value = 0x01800000},
                                                             {.value = 0x000C0003},
                                                             {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_No010RG[6] = {{.run = BtlBgScript_CmdLoadSlot},
                                                             {.anims = BtlFieldScript_No010RG_Anim},
                                                             {.value = 1},
                                                             {.value = 0x01900000},
                                                             {.value = 0x000C0003},
                                                             {.run = BtlBgScript_CmdEnd}};

static const BattleBgAnimFrame BtlFieldScript_Ce001RG_4_Anim1[4] = {
    {36,  1, 16},
    {37,  1, 16},
    {38,  1, 16},
    { 0, -1,  0}
};

static const BattleBgScriptWord BtlFieldScript_Ce002RG_2[10] = {
    {.run = BtlBgScript_CmdLoadPalette}, {.value = 0x000F0003}, {.value = 0x000B0004},
    {.run = BtlBgScript_CmdLoadChar},    {.value = 0x000F0001}, {.value = 0x01A00001},
    {.run = BtlBgScript_CmdLoadChar},    {.value = 0x000F0002}, {.value = 0x01A00002},
    {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_Ce002RG_12[10] = {
    {.run = BtlBgScript_CmdLoadPalette}, {.value = 0x00040003}, {.value = 0x000B0004},
    {.run = BtlBgScript_CmdLoadChar},    {.value = 0x00040001}, {.value = 0x01A00001},
    {.run = BtlBgScript_CmdLoadChar},    {.value = 0x00040002}, {.value = 0x01A00002},
    {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_Ce002RG_7[10] = {
    {.run = BtlBgScript_CmdLoadPalette}, {.value = 0x000A0003}, {.value = 0x000B0004},
    {.run = BtlBgScript_CmdLoadChar},    {.value = 0x000A0001}, {.value = 0x01A00001},
    {.run = BtlBgScript_CmdLoadChar},    {.value = 0x000A0002}, {.value = 0x01A00002},
    {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_Ce002RG_4[10] = {
    {.run = BtlBgScript_CmdLoadPalette}, {.value = 0x00090003}, {.value = 0x000B0004},
    {.run = BtlBgScript_CmdLoadChar},    {.value = 0x00090001}, {.value = 0x01A00001},
    {.run = BtlBgScript_CmdLoadChar},    {.value = 0x00090002}, {.value = 0x01A00002},
    {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_Ce002RG_6[10] = {
    {.run = BtlBgScript_CmdLoadPalette}, {.value = 0x000C0003}, {.value = 0x000B0004},
    {.run = BtlBgScript_CmdLoadChar},    {.value = 0x000C0001}, {.value = 0x01A00001},
    {.run = BtlBgScript_CmdLoadChar},    {.value = 0x000C0002}, {.value = 0x01A00002},
    {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_Ce002RG_3[10] = {
    {.run = BtlBgScript_CmdLoadPalette}, {.value = 0x00060003}, {.value = 0x000B0004},
    {.run = BtlBgScript_CmdLoadChar},    {.value = 0x00060001}, {.value = 0x01A00001},
    {.run = BtlBgScript_CmdLoadChar},    {.value = 0x00060002}, {.value = 0x01A00002},
    {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_Ce002RG_1[10] = {
    {.run = BtlBgScript_CmdLoadPalette}, {.value = 0x00080003}, {.value = 0x000B0004},
    {.run = BtlBgScript_CmdLoadChar},    {.value = 0x00080001}, {.value = 0x01A00001},
    {.run = BtlBgScript_CmdLoadChar},    {.value = 0x00080002}, {.value = 0x01A00002},
    {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_Ce002RG_5[10] = {
    {.run = BtlBgScript_CmdLoadPalette}, {.value = 0x00100003}, {.value = 0x000B0004},
    {.run = BtlBgScript_CmdLoadChar},    {.value = 0x00100001}, {.value = 0x01A00001},
    {.run = BtlBgScript_CmdLoadChar},    {.value = 0x00100002}, {.value = 0x01A00002},
    {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_Ce002RG_9[10] = {
    {.run = BtlBgScript_CmdLoadPalette}, {.value = 0x000D0003}, {.value = 0x000B0004},
    {.run = BtlBgScript_CmdLoadChar},    {.value = 0x000D0001}, {.value = 0x01A00001},
    {.run = BtlBgScript_CmdLoadChar},    {.value = 0x000D0002}, {.value = 0x01A00002},
    {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_Ce002RG_0[10] = {
    {.run = BtlBgScript_CmdLoadPalette}, {.value = 0x000E0003}, {.value = 0x000B0004},
    {.run = BtlBgScript_CmdLoadChar},    {.value = 0x000E0001}, {.value = 0x01A00001},
    {.run = BtlBgScript_CmdLoadChar},    {.value = 0x000E0002}, {.value = 0x01A00002},
    {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_Ce002RG_8[10] = {
    {.run = BtlBgScript_CmdLoadPalette}, {.value = 0x00050003}, {.value = 0x000B0004},
    {.run = BtlBgScript_CmdLoadChar},    {.value = 0x00050001}, {.value = 0x01A00001},
    {.run = BtlBgScript_CmdLoadChar},    {.value = 0x00050002}, {.value = 0x01A00002},
    {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_Ce002RG_10[10] = {
    {.run = BtlBgScript_CmdLoadPalette}, {.value = 0x000B0003}, {.value = 0x000B0004},
    {.run = BtlBgScript_CmdLoadChar},    {.value = 0x000B0001}, {.value = 0x01A00001},
    {.run = BtlBgScript_CmdLoadChar},    {.value = 0x000B0002}, {.value = 0x01A00002},
    {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_Ce002RG_11[10] = {
    {.run = BtlBgScript_CmdLoadPalette}, {.value = 0x00070003}, {.value = 0x000B0004},
    {.run = BtlBgScript_CmdLoadChar},    {.value = 0x00070001}, {.value = 0x01A00001},
    {.run = BtlBgScript_CmdLoadChar},    {.value = 0x00070002}, {.value = 0x01A00002},
    {.run = BtlBgScript_CmdEnd}};

static const BattleBgAnimFrame BtlFieldScript_Ce003RG_0_Anim0[7] = {
    { 0, -2,  0},
    {63,  2,  0},
    {63,  1, 64},
    { 0, -2,  0},
    {64,  2,  0},
    {64,  1, 64},
    { 0, -1,  0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce001RG_0_Anim0[7] = {
    { 0, -2,  0},
    {63,  2,  0},
    {63,  1, 64},
    { 0, -2,  0},
    {64,  2,  0},
    {64,  1, 64},
    { 0, -1,  0}
};

static const BattleBgAnimFrame BtlFieldScript_No002RG_Anim[7] = {
    {0, -2,  0},
    {3,  2,  0},
    {3,  1, 64},
    {0, -2,  0},
    {4,  2,  0},
    {4,  1, 64},
    {0, -1,  0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce003RG_0_Anim1[7] = {
    { 0, -2,  0},
    {65,  2,  0},
    {65,  1, 64},
    { 0, -2,  0},
    {66,  2,  0},
    {66,  1, 64},
    { 0, -1,  0}
};

static const BattleBgScriptWord BtlFieldScript_Ce003RG_8[11] = {{.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce003RG_8_Anim0},
                                                                {.value = 1},
                                                                {.value = 0x01800000},
                                                                {.value = 0x000A0002},
                                                                {.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce003RG_8_Anim1},
                                                                {.value = 2},
                                                                {.value = 0x01A00001},
                                                                {.value = 0x000C0003},
                                                                {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_Ce003RG_3[11] = {{.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce003RG_3_Anim0},
                                                                {.value = 1},
                                                                {.value = 0x01800000},
                                                                {.value = 0x000A0002},
                                                                {.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce003RG_3_Anim1},
                                                                {.value = 2},
                                                                {.value = 0x01A00001},
                                                                {.value = 0x000C0003},
                                                                {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_Ce003RG_0[11] = {{.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce003RG_0_Anim0},
                                                                {.value = 1},
                                                                {.value = 0x01800000},
                                                                {.value = 0x000A0002},
                                                                {.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce003RG_0_Anim1},
                                                                {.value = 2},
                                                                {.value = 0x01A00001},
                                                                {.value = 0x000C0003},
                                                                {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_Ce003RG_9[11] = {{.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce003RG_9_Anim0},
                                                                {.value = 1},
                                                                {.value = 0x01800000},
                                                                {.value = 0x000A0002},
                                                                {.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce003RG_9_Anim1},
                                                                {.value = 2},
                                                                {.value = 0x01A00001},
                                                                {.value = 0x000C0003},
                                                                {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_Ce003RG_11[11] = {{.run = BtlBgScript_CmdLoadSlot},
                                                                 {.anims = BtlFieldScript_Ce003RG_11_Anim0},
                                                                 {.value = 1},
                                                                 {.value = 0x01800000},
                                                                 {.value = 0x000A0002},
                                                                 {.run = BtlBgScript_CmdLoadSlot},
                                                                 {.anims = BtlFieldScript_Ce003RG_11_Anim1},
                                                                 {.value = 2},
                                                                 {.value = 0x01A00001},
                                                                 {.value = 0x000C0003},
                                                                 {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_Ce003RG_12[11] = {{.run = BtlBgScript_CmdLoadSlot},
                                                                 {.anims = BtlFieldScript_Ce003RG_12_Anim0},
                                                                 {.value = 1},
                                                                 {.value = 0x01800000},
                                                                 {.value = 0x000A0002},
                                                                 {.run = BtlBgScript_CmdLoadSlot},
                                                                 {.anims = BtlFieldScript_Ce003RG_12_Anim1},
                                                                 {.value = 2},
                                                                 {.value = 0x01A00001},
                                                                 {.value = 0x000C0003},
                                                                 {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_Ce003RG_1[11] = {{.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce003RG_1_Anim0},
                                                                {.value = 1},
                                                                {.value = 0x01800000},
                                                                {.value = 0x000A0002},
                                                                {.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce003RG_1_Anim1},
                                                                {.value = 2},
                                                                {.value = 0x01A00001},
                                                                {.value = 0x000C0003},
                                                                {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_Ce003RG_10[11] = {{.run = BtlBgScript_CmdLoadSlot},
                                                                 {.anims = BtlFieldScript_Ce003RG_10_Anim0},
                                                                 {.value = 1},
                                                                 {.value = 0x01800000},
                                                                 {.value = 0x000A0002},
                                                                 {.run = BtlBgScript_CmdLoadSlot},
                                                                 {.anims = BtlFieldScript_Ce003RG_10_Anim1},
                                                                 {.value = 2},
                                                                 {.value = 0x01A00001},
                                                                 {.value = 0x000C0003},
                                                                 {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_Ce003RG_2[11] = {{.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce003RG_2_Anim0},
                                                                {.value = 1},
                                                                {.value = 0x01800000},
                                                                {.value = 0x000A0002},
                                                                {.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce003RG_2_Anim1},
                                                                {.value = 2},
                                                                {.value = 0x01A00001},
                                                                {.value = 0x000C0003},
                                                                {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_Ce003RG_4[11] = {{.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce003RG_4_Anim0},
                                                                {.value = 1},
                                                                {.value = 0x01800000},
                                                                {.value = 0x000A0002},
                                                                {.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce003RG_4_Anim1},
                                                                {.value = 2},
                                                                {.value = 0x01A00001},
                                                                {.value = 0x000C0003},
                                                                {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_Ce003RG_5[11] = {{.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce003RG_5_Anim0},
                                                                {.value = 1},
                                                                {.value = 0x01800000},
                                                                {.value = 0x000A0002},
                                                                {.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce003RG_5_Anim1},
                                                                {.value = 2},
                                                                {.value = 0x01A00001},
                                                                {.value = 0x000C0003},
                                                                {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_Ce003RG_6[11] = {{.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce003RG_6_Anim0},
                                                                {.value = 1},
                                                                {.value = 0x01800000},
                                                                {.value = 0x000A0002},
                                                                {.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce003RG_6_Anim1},
                                                                {.value = 2},
                                                                {.value = 0x01A00001},
                                                                {.value = 0x000C0003},
                                                                {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_Ce003RG_7[11] = {{.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce003RG_7_Anim0},
                                                                {.value = 1},
                                                                {.value = 0x01800000},
                                                                {.value = 0x000A0002},
                                                                {.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce003RG_7_Anim1},
                                                                {.value = 2},
                                                                {.value = 0x01A00001},
                                                                {.value = 0x000C0003},
                                                                {.run = BtlBgScript_CmdEnd}};

const BattleBgScriptWord* BtlFieldScripts_Ce003RG[13] = {
    BtlFieldScript_Ce003RG_0,  BtlFieldScript_Ce003RG_1, BtlFieldScript_Ce003RG_2,  BtlFieldScript_Ce003RG_3,
    BtlFieldScript_Ce003RG_4,  BtlFieldScript_Ce003RG_5, BtlFieldScript_Ce003RG_6,  BtlFieldScript_Ce003RG_7,
    BtlFieldScript_Ce003RG_8,  BtlFieldScript_Ce003RG_9, BtlFieldScript_Ce003RG_10, BtlFieldScript_Ce003RG_11,
    BtlFieldScript_Ce003RG_12,
};

const BattleBgScriptWord* BtlFieldScripts_Ce001RG[13] = {
    BtlFieldScript_Ce001RG_0,  BtlFieldScript_Ce001RG_1, BtlFieldScript_Ce001RG_2,  BtlFieldScript_Ce001RG_3,
    BtlFieldScript_Ce001RG_4,  BtlFieldScript_Ce001RG_5, BtlFieldScript_Ce001RG_6,  BtlFieldScript_Ce001RG_7,
    BtlFieldScript_Ce001RG_8,  BtlFieldScript_Ce001RG_9, BtlFieldScript_Ce001RG_10, BtlFieldScript_Ce001RG_11,
    BtlFieldScript_Ce001RG_12,
};

static const BattleBgScriptWord BtlFieldScript_Ce001RG_8[14] = {{.run = BtlBgScript_CmdLoadPalette},
                                                                {.value = 0x004F0001},
                                                                {.value = 0x000E0001},
                                                                {.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce001RG_8_Anim0},
                                                                {.value = 1},
                                                                {.value = 0x01800000},
                                                                {.value = 0x000B0003},
                                                                {.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce001RG_8_Anim1},
                                                                {.value = 2},
                                                                {.value = 0x01800001},
                                                                {.value = 0},
                                                                {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_Ce001RG_3[14] = {{.run = BtlBgScript_CmdLoadPalette},
                                                                {.value = 0x004F0001},
                                                                {.value = 0x000E0001},
                                                                {.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce001RG_3_Anim0},
                                                                {.value = 1},
                                                                {.value = 0x01800000},
                                                                {.value = 0x000B0003},
                                                                {.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce001RG_3_Anim1},
                                                                {.value = 2},
                                                                {.value = 0x01800001},
                                                                {.value = 0},
                                                                {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_Ce001RG_11[14] = {{.run = BtlBgScript_CmdLoadPalette},
                                                                 {.value = 0x004F0001},
                                                                 {.value = 0x000E0001},
                                                                 {.run = BtlBgScript_CmdLoadSlot},
                                                                 {.anims = BtlFieldScript_Ce001RG_11_Anim0},
                                                                 {.value = 1},
                                                                 {.value = 0x01800000},
                                                                 {.value = 0x000B0003},
                                                                 {.run = BtlBgScript_CmdLoadSlot},
                                                                 {.anims = BtlFieldScript_Ce001RG_11_Anim1},
                                                                 {.value = 2},
                                                                 {.value = 0x01800001},
                                                                 {.value = 0},
                                                                 {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_Ce001RG_1[14] = {{.run = BtlBgScript_CmdLoadPalette},
                                                                {.value = 0x004F0001},
                                                                {.value = 0x000E0001},
                                                                {.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce001RG_1_Anim0},
                                                                {.value = 1},
                                                                {.value = 0x01800000},
                                                                {.value = 0x000B0003},
                                                                {.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce001RG_1_Anim1},
                                                                {.value = 2},
                                                                {.value = 0x01800001},
                                                                {.value = 0},
                                                                {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_Ce001RG_4[14] = {{.run = BtlBgScript_CmdLoadPalette},
                                                                {.value = 0x004F0001},
                                                                {.value = 0x000E0001},
                                                                {.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce001RG_4_Anim0},
                                                                {.value = 1},
                                                                {.value = 0x01800000},
                                                                {.value = 0x000B0003},
                                                                {.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce001RG_4_Anim1},
                                                                {.value = 2},
                                                                {.value = 0x01800001},
                                                                {.value = 0},
                                                                {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_Ce001RG_7[14] = {{.run = BtlBgScript_CmdLoadPalette},
                                                                {.value = 0x004F0001},
                                                                {.value = 0x000E0001},
                                                                {.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce001RG_7_Anim0},
                                                                {.value = 1},
                                                                {.value = 0x01800000},
                                                                {.value = 0x000B0003},
                                                                {.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce001RG_7_Anim1},
                                                                {.value = 2},
                                                                {.value = 0x01800001},
                                                                {.value = 0},
                                                                {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_Ce001RG_10[14] = {{.run = BtlBgScript_CmdLoadPalette},
                                                                 {.value = 0x004F0001},
                                                                 {.value = 0x000E0001},
                                                                 {.run = BtlBgScript_CmdLoadSlot},
                                                                 {.anims = BtlFieldScript_Ce001RG_10_Anim0},
                                                                 {.value = 1},
                                                                 {.value = 0x01800000},
                                                                 {.value = 0x000B0003},
                                                                 {.run = BtlBgScript_CmdLoadSlot},
                                                                 {.anims = BtlFieldScript_Ce001RG_10_Anim1},
                                                                 {.value = 2},
                                                                 {.value = 0x01800001},
                                                                 {.value = 0},
                                                                 {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_Ce001RG_6[14] = {{.run = BtlBgScript_CmdLoadPalette},
                                                                {.value = 0x004F0001},
                                                                {.value = 0x000E0001},
                                                                {.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce001RG_6_Anim0},
                                                                {.value = 1},
                                                                {.value = 0x01800000},
                                                                {.value = 0x000B0003},
                                                                {.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce001RG_6_Anim1},
                                                                {.value = 2},
                                                                {.value = 0x01800001},
                                                                {.value = 0},
                                                                {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_Ce001RG_9[14] = {{.run = BtlBgScript_CmdLoadPalette},
                                                                {.value = 0x004F0001},
                                                                {.value = 0x000E0001},
                                                                {.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce001RG_9_Anim0},
                                                                {.value = 1},
                                                                {.value = 0x01800000},
                                                                {.value = 0x000B0003},
                                                                {.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce001RG_9_Anim1},
                                                                {.value = 2},
                                                                {.value = 0x01800001},
                                                                {.value = 0},
                                                                {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_Ce001RG_0[14] = {{.run = BtlBgScript_CmdLoadPalette},
                                                                {.value = 0x004F0001},
                                                                {.value = 0x000E0001},
                                                                {.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce001RG_0_Anim0},
                                                                {.value = 1},
                                                                {.value = 0x01800000},
                                                                {.value = 0x000B0003},
                                                                {.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce001RG_0_Anim1},
                                                                {.value = 2},
                                                                {.value = 0x01800001},
                                                                {.value = 0},
                                                                {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_Ce001RG_12[14] = {{.run = BtlBgScript_CmdLoadPalette},
                                                                 {.value = 0x004F0001},
                                                                 {.value = 0x000E0001},
                                                                 {.run = BtlBgScript_CmdLoadSlot},
                                                                 {.anims = BtlFieldScript_Ce001RG_12_Anim0},
                                                                 {.value = 1},
                                                                 {.value = 0x01800000},
                                                                 {.value = 0x000B0003},
                                                                 {.run = BtlBgScript_CmdLoadSlot},
                                                                 {.anims = BtlFieldScript_Ce001RG_12_Anim1},
                                                                 {.value = 2},
                                                                 {.value = 0x01800001},
                                                                 {.value = 0},
                                                                 {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_Ce001RG_2[14] = {{.run = BtlBgScript_CmdLoadPalette},
                                                                {.value = 0x004F0001},
                                                                {.value = 0x000E0001},
                                                                {.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce001RG_2_Anim0},
                                                                {.value = 1},
                                                                {.value = 0x01800000},
                                                                {.value = 0x000B0003},
                                                                {.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce001RG_2_Anim1},
                                                                {.value = 2},
                                                                {.value = 0x01800001},
                                                                {.value = 0},
                                                                {.run = BtlBgScript_CmdEnd}};

static const BattleBgScriptWord BtlFieldScript_Ce001RG_5[14] = {{.run = BtlBgScript_CmdLoadPalette},
                                                                {.value = 0x004F0001},
                                                                {.value = 0x000E0001},
                                                                {.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce001RG_5_Anim0},
                                                                {.value = 1},
                                                                {.value = 0x01800000},
                                                                {.value = 0x000B0003},
                                                                {.run = BtlBgScript_CmdLoadSlot},
                                                                {.anims = BtlFieldScript_Ce001RG_5_Anim1},
                                                                {.value = 2},
                                                                {.value = 0x01800001},
                                                                {.value = 0},
                                                                {.run = BtlBgScript_CmdEnd}};

const BattleBgScriptWord* BtlFieldScripts_Ce002RG[14] = {
    BtlFieldScript_Ce002RG_0,  BtlFieldScript_Ce002RG_1,  BtlFieldScript_Ce002RG_2,  BtlFieldScript_Ce002RG_3,
    BtlFieldScript_Ce002RG_4,  BtlFieldScript_Ce002RG_5,  BtlFieldScript_Ce002RG_6,  BtlFieldScript_Ce002RG_7,
    BtlFieldScript_Ce002RG_8,  BtlFieldScript_Ce002RG_9,  BtlFieldScript_Ce002RG_10, BtlFieldScript_Ce002RG_11,
    BtlFieldScript_Ce002RG_12, BtlFieldScript_Ce002RG_13,
};

static const BattleBgAnimFrame BtlFieldScript_Ce001RG_2_Anim0[10] = {
    { 0, -2,  0},
    {67,  2,  0},
    {67,  1, 12},
    { 0, -2,  0},
    {68,  2,  0},
    {68,  1, 12},
    { 0, -2,  0},
    {69,  2,  0},
    {69,  1, 12},
    { 0, -1,  0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce001RG_5_Anim0[10] = {
    { 0, -2,  0},
    {73,  2,  0},
    {73,  1, 10},
    { 0, -2,  0},
    {74,  2,  0},
    {74,  1, 10},
    { 0, -2,  0},
    {75,  2,  0},
    {75,  1, 10},
    { 0, -1,  0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce003RG_8_Anim0[10] = {
    { 0, -2,   0},
    { 9,  2,   0},
    { 9,  1,  32},
    { 0, -2,   0},
    {10,  2,   0},
    {10,  1,  32},
    { 0, -2,   0},
    {11,  2,   0},
    {11,  1, 128},
    { 0, -1,   0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce003RG_8_Anim1[10] = {
    { 0, -2,   0},
    {12,  2,   0},
    {12,  1,  32},
    { 0, -2,   0},
    {13,  2,   0},
    {13,  1,  32},
    { 0, -2,   0},
    {14,  2,   0},
    {14,  1, 128},
    { 0, -1,   0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce003RG_3_Anim1[10] = {
    { 0, -2, 0},
    {18,  2, 0},
    {18,  1, 8},
    { 0, -2, 0},
    {19,  2, 0},
    {19,  1, 8},
    { 0, -2, 0},
    {20,  2, 0},
    {20,  1, 8},
    { 0, -1, 0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce003RG_11_Anim0[10] = {
    { 0, -2,  0},
    {21,  2,  0},
    {21,  1, 96},
    { 0, -2,  0},
    {22,  2,  0},
    {22,  1, 96},
    { 0, -2,  0},
    {23,  2,  0},
    {23,  1, 96},
    { 0, -1,  0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce003RG_7_Anim0[10] = {
    { 0, -2,  0},
    {39,  2,  0},
    {39,  1, 32},
    { 0, -2,  0},
    {40,  2,  0},
    {40,  1, 32},
    { 0, -2,  0},
    {41,  2,  0},
    {41,  1, 32},
    { 0, -1,  0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce003RG_7_Anim1[10] = {
    { 0, -2,  0},
    {42,  2,  0},
    {42,  1, 32},
    { 0, -2,  0},
    {43,  2,  0},
    {43,  1, 32},
    { 0, -2,  0},
    {44,  2,  0},
    {44,  1, 32},
    { 0, -1,  0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce003RG_10_Anim1[10] = {
    { 0, -2,   0},
    {48,  2,   0},
    {48,  1,  64},
    { 0, -2,   0},
    {49,  2,   0},
    {49,  1,  64},
    { 0, -2,   0},
    {50,  2,   0},
    {50,  1, 320},
    { 0, -1,   0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce003RG_6_Anim0[10] = {
    { 0, -2,   0},
    {51,  2,   0},
    {51,  1,  64},
    { 0, -2,   0},
    {52,  2,   0},
    {52,  1,   8},
    { 0, -2,   0},
    {53,  2,   0},
    {53,  1, 320},
    { 0, -1,   0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce003RG_9_Anim1[10] = {
    { 0, -2,   0},
    {60,  2,   0},
    {60,  1,  64},
    { 0, -2,   0},
    {61,  2,   0},
    {61,  1,  64},
    { 0, -2,   0},
    {62,  2,   0},
    {62,  1, 320},
    { 0, -1,   0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce003RG_2_Anim0[10] = {
    { 0, -2,  0},
    {67,  2,  0},
    {67,  1, 12},
    { 0, -2,  0},
    {68,  2,  0},
    {68,  1, 12},
    { 0, -2,  0},
    {69,  2,  0},
    {69,  1, 12},
    { 0, -1,  0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce003RG_5_Anim0[10] = {
    { 0, -2,  0},
    {73,  2,  0},
    {73,  1, 10},
    { 0, -2,  0},
    {74,  2,  0},
    {74,  1, 10},
    { 0, -2,  0},
    {75,  2,  0},
    {75,  1, 10},
    { 0, -1,  0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce001RG_12_Anim0[10] = {
    {0, -2, 0},
    {3,  2, 0},
    {3,  1, 8},
    {0, -2, 0},
    {5,  2, 0},
    {5,  1, 8},
    {0, -2, 0},
    {7,  2, 0},
    {7,  1, 8},
    {0, -1, 0}
};

static const BattleBgAnimFrame BtlFieldScript_No010RG_Anim[10] = {
    {0, -2,  0},
    {3,  2,  0},
    {3,  1, 10},
    {0, -2,  0},
    {4,  2,  0},
    {4,  1, 10},
    {0, -2,  0},
    {5,  2,  0},
    {5,  1, 10},
    {0, -1,  0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce001RG_11_Anim0[10] = {
    { 0, -2,  0},
    {21,  2,  0},
    {21,  1, 96},
    { 0, -2,  0},
    {22,  2,  0},
    {22,  1, 96},
    { 0, -2,  0},
    {23,  2,  0},
    {23,  1, 96},
    { 0, -1,  0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce001RG_4_Anim0[10] = {
    { 0, -2,  0},
    {33,  2,  0},
    {33,  1, 16},
    { 0, -2,  0},
    {34,  2,  0},
    {34,  1, 16},
    { 0, -2,  0},
    {35,  2,  0},
    {35,  1, 16},
    { 0, -1,  0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce001RG_7_Anim0[10] = {
    { 0, -2,  0},
    {39,  2,  0},
    {39,  1, 32},
    { 0, -2,  0},
    {40,  2,  0},
    {40,  1, 32},
    { 0, -2,  0},
    {41,  2,  0},
    {41,  1, 32},
    { 0, -1,  0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce001RG_9_Anim0[10] = {
    { 0, -2,   0},
    {57,  2,   0},
    {57,  1,  64},
    { 0, -2,   0},
    {58,  2,   0},
    {58,  1,  64},
    { 0, -2,   0},
    {59,  2,   0},
    {59,  1, 320},
    { 0, -1,   0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce003RG_12_Anim0[10] = {
    {0, -2, 0},
    {3,  2, 0},
    {3,  1, 8},
    {0, -2, 0},
    {4,  2, 0},
    {4,  1, 8},
    {0, -2, 0},
    {5,  2, 0},
    {5,  1, 8},
    {0, -1, 0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce003RG_3_Anim0[10] = {
    { 0, -2, 0},
    {15,  2, 0},
    {15,  1, 8},
    { 0, -2, 0},
    {16,  2, 0},
    {16,  1, 8},
    { 0, -2, 0},
    {17,  2, 0},
    {17,  1, 8},
    { 0, -1, 0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce003RG_11_Anim1[10] = {
    { 0, -2,  0},
    {24,  2,  0},
    {24,  1, 96},
    { 0, -2,  0},
    {25,  2,  0},
    {25,  1, 96},
    { 0, -2,  0},
    {26,  2,  0},
    {26,  1, 96},
    { 0, -1,  0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce003RG_10_Anim0[10] = {
    { 0, -2,   0},
    {45,  2,   0},
    {45,  1,  64},
    { 0, -2,   0},
    {46,  2,   0},
    {46,  1,  64},
    { 0, -2,   0},
    {47,  2,   0},
    {47,  1, 320},
    { 0, -1,   0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce003RG_6_Anim1[10] = {
    { 0, -2,   0},
    {54,  2,   0},
    {54,  1,  64},
    { 0, -2,   0},
    {55,  2,   0},
    {55,  1,   8},
    { 0, -2,   0},
    {56,  2,   0},
    {56,  1, 320},
    { 0, -1,   0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce003RG_2_Anim1[10] = {
    { 0, -2,  0},
    {70,  2,  0},
    {70,  1, 12},
    { 0, -2,  0},
    {71,  2,  0},
    {71,  1, 12},
    { 0, -2,  0},
    {72,  2,  0},
    {72,  1, 12},
    { 0, -1,  0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce003RG_5_Anim1[10] = {
    { 0, -2,  0},
    {76,  2,  0},
    {76,  1, 10},
    { 0, -2,  0},
    {77,  2,  0},
    {77,  1, 10},
    { 0, -2,  0},
    {78,  2,  0},
    {78,  1, 10},
    { 0, -1,  0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce001RG_1_Anim0[10] = {
    { 0, -2,  0},
    {27,  2,  0},
    {27,  1, 16},
    { 0, -2,  0},
    {28,  2,  0},
    {28,  1, 16},
    { 0, -2,  0},
    {29,  2,  0},
    {29,  1, 16},
    { 0, -1,  0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce001RG_10_Anim0[10] = {
    { 0, -2,   0},
    {45,  2,   0},
    {45,  1,  64},
    { 0, -2,   0},
    {46,  2,   0},
    {46,  1,  64},
    { 0, -2,   0},
    {47,  2,   0},
    {47,  1, 320},
    { 0, -1,   0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce003RG_12_Anim1[10] = {
    {0, -2, 0},
    {6,  2, 0},
    {6,  1, 8},
    {0, -2, 0},
    {7,  2, 0},
    {7,  1, 8},
    {0, -2, 0},
    {8,  2, 0},
    {8,  1, 8},
    {0, -1, 0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce003RG_1_Anim0[10] = {
    { 0, -2,  0},
    {27,  2,  0},
    {27,  1, 16},
    { 0, -2,  0},
    {28,  2,  0},
    {28,  1, 16},
    { 0, -2,  0},
    {29,  2,  0},
    {29,  1, 16},
    { 0, -1,  0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce003RG_9_Anim0[10] = {
    { 0, -2,   0},
    {57,  2,   0},
    {57,  1,  64},
    { 0, -2,   0},
    {58,  2,   0},
    {58,  1,  64},
    { 0, -2,   0},
    {59,  2,   0},
    {59,  1, 320},
    { 0, -1,   0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce001RG_8_Anim0[10] = {
    { 0, -2,   0},
    { 9,  2,   0},
    { 9,  1,  32},
    { 0, -2,   0},
    {10,  2,   0},
    {10,  1,  32},
    { 0, -2,   0},
    {11,  2,   0},
    {11,  1, 128},
    { 0, -1,   0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce001RG_6_Anim0[10] = {
    { 0, -2,   0},
    {51,  2,   0},
    {51,  1,  64},
    { 0, -2,   0},
    {52,  2,   0},
    {52,  1,   8},
    { 0, -2,   0},
    {53,  2,   0},
    {53,  1, 320},
    { 0, -1,   0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce003RG_1_Anim1[10] = {
    { 0, -2,  0},
    {30,  2,  0},
    {30,  1, 16},
    { 0, -2,  0},
    {31,  2,  0},
    {31,  1, 16},
    { 0, -2,  0},
    {32,  2,  0},
    {32,  1, 16},
    { 0, -1,  0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce001RG_3_Anim0[10] = {
    { 0, -2, 0},
    {15,  2, 0},
    {15,  1, 8},
    { 0, -2, 0},
    {16,  2, 0},
    {16,  1, 8},
    { 0, -2, 0},
    {17,  2, 0},
    {17,  1, 8},
    { 0, -1, 0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce003RG_4_Anim0[10] = {
    { 0, -2,  0},
    {33,  2,  0},
    {33,  1, 16},
    { 0, -2,  0},
    {34,  2,  0},
    {34,  1, 16},
    { 0, -2,  0},
    {35,  2,  0},
    {35,  1, 16},
    { 0, -1,  0}
};

static const BattleBgAnimFrame BtlFieldScript_Ce003RG_4_Anim1[10] = {
    { 0, -2,  0},
    {36,  2,  0},
    {36,  1, 16},
    { 0, -2,  0},
    {37,  2,  0},
    {37,  1, 16},
    { 0, -2,  0},
    {38,  2,  0},
    {38,  1, 16},
    { 0, -1,  0}
};
