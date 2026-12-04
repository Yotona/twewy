#include "Interface/Debug/ChkBtl.h"
#include "Battle/Core/BtlDebug.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/ColorTables.h"
#include "Save/Inventory.h"

void ProcessOverlay_MenuBadge(void* state);
#include <nitro/hw.h>
#include <nitro/pad.h>

const BinIdentifier data_ov027_020e96b0 = {0x1B, data_ov027_020e9cd0};

ChkBtlBattleStage const data_ov027_020e96b8[3] = {
    func_ov027_020e8424,
    func_ov027_020e84fc,
    func_ov027_020e85b8,
};

const ChkBtlEnemyCatalog data_ov027_020e96c4[1] = {
    {
     {
            {0, 0, 2, data_ov027_020e9e44},   {0, 1, 12, data_ov027_020e9d94}, {0, 2, 3, data_ov027_020e9ec4},
            {0, 3, 3, data_ov027_020e9d4c},   {0, 4, 2, data_ov027_020e9e84},  {0, 6, 3, data_ov027_020e9d88},
            {0, 10, 4, data_ov027_020e9d34},  {0, 11, 4, data_ov027_020e9db4}, {0, 12, 5, data_ov027_020e9ed4},
            {0, 13, 6, data_ov027_020e9d64},  {0, 14, 4, data_ov027_020e9d00}, {0, 15, 3, data_ov027_020e9d10},
            {0, 19, 4, data_ov027_020e9dd4},  {0, 21, 3, data_ov027_020e9e94}, {0, 22, 2, data_ov027_020e9df4},
            {0, 23, 3, data_ov027_020e9de4},  {0, 24, 3, data_ov027_020e9d40}, {0, 26, 7, data_ov027_020e9d08},
            {0, 26, 5, data_ov027_020e9ea4},  {0, 26, 6, data_ov027_020ea020}, {0, 26, 1, data_ov027_020e9e04},
            {0, 26, 11, data_ov027_020e9f9c}, {0, 26, 3, data_ov027_020e9dc4}, {0, 26, 3, data_ov027_020e9e24},
            {0, 26, 4, data_ov027_020e9e34},  {0, 26, 4, data_ov027_020e9eb4}, {0, 26, 2, data_ov027_020e9fb0},
            {0, 26, 2, data_ov027_020e9fc4},  {0, 26, 1, data_ov027_020e9e54}, {0, 26, 1, data_ov027_020e9ee8},
            {0, 28, 6, data_ov027_020e9d28},  {0, 44, 5, data_ov027_020e9d58}, {1, 0, 2, data_ov027_020e9e74},
            {1, 0, 2, data_ov027_020e9da4},   {1, 1, 1, data_ov027_020e9d7c},  {1, 2, 1, data_ov027_020e9efc},
            {1, 2, 1, data_ov027_020e9f10},   {1, 2, 1, data_ov027_020e9f24},  {1, 2, 1, data_ov027_020e9f38},
            {1, 2, 1, data_ov027_020e9f4c},   {1, 2, 1, data_ov027_020e9ff0},  {1, 2, 2, data_ov027_020ea0cc},
            {1, 2, 1, data_ov027_020ea0e8},   {1, 3, 1, data_ov027_020ea068},  {1, 3, 3, data_ov027_020ea080},
            {1, 3, 1, data_ov027_020ea098},   {1, 3, 1, data_ov027_020ea038},  {1, 3, 1, data_ov027_020ea0b0},
            {1, 4, 1, data_ov027_020e9d70},   {1, 5, 5, data_ov027_020e9e64},  {1, 5, 1, data_ov027_020ea050},
            {1, 6, 5, data_ov027_020e9e14},   {1, 6, 1, data_ov027_020ea104},  {1, 10, 6, data_ov027_020e9f60},
            {1, 11, 1, data_ov027_020e9d20},  {1, 15, 3, data_ov027_020e9f74}, {1, 15, 3, data_ov027_020e9f88},
            {1, 16, 3, data_ov027_020ea008},  {1, 16, 3, data_ov027_020e9fd8}, {2, 1, 1, data_ov027_020e9d18},
        }, 50,
     {data_ov027_020ea198, data_ov027_020ea19c},
     }
};

ChkBtlEnemyStage const data_ov027_020e99a0[3] = {
    func_ov027_020e9494,
    func_ov027_020e955c,
    func_ov027_020e9618,
};

const u32 data_ov027_020e99ac[18] = {
    0x00000005, 0x00000006, 0x0000000A, 0x0000000B, 0x0000000F, 0x00000011, 0x00000012, 0x00000013, 0x00000014,
    0x00000015, 0x00000016, 0x00000017, 0x00000018, 0x00000019, 0x0000001A, 0x0000001B, 0x0000001C, 0x0000001D,
};

char* data_ov027_020e9a00[1] = {
    data_ov027_020e9acc,
};

ChkBtlSetting data_ov027_020e9a04[25] = {
    {data_ov027_020e9ca8, 0},
    {data_ov027_020e9b7c, 0},
    {data_ov027_020e9c80, 0},
    {data_ov027_020e9c6c, 0},
    {data_ov027_020e9c58, 0},
    {data_ov027_020e9c44, 0},
    {data_ov027_020e9c30, 0},
    {data_ov027_020e9c1c, 1},
    {data_ov027_020e9c08, 1},
    {data_ov027_020e9bf4, 1},
    {data_ov027_020e9be0, 0},
    {data_ov027_020e9ba4, 0},
    {data_ov027_020e9bcc, 0},
    {data_ov027_020e9c94, 0},
    {data_ov027_020e9b04, 0},
    {data_ov027_020e9af0, 0},
    {data_ov027_020e9b68, 0},
    {data_ov027_020e9b54, 0},
    {data_ov027_020e9b40, 0},
    {data_ov027_020e9b18, 0},
    {data_ov027_020e9bb8, 0},
    {data_ov027_020e9cbc, 0},
    {data_ov027_020e9b90, 0},
    {data_ov027_020e9adc, 0},
    {data_ov027_020e9b2c, 0},
};

char data_ov027_020e9acc[16] = "Seq_ChkBtl()";

char data_ov027_020e9adc[20] = "RG: CAMERA Y    ";

char data_ov027_020e9af0[20] = "CHAIN BATTLE    ";

char data_ov027_020e9b04[20] = "DIFFICULTY      ";

char data_ov027_020e9b18[20] = "UG: SCROLL Y    ";

char data_ov027_020e9b2c[20] = "RG: SIZE Y      ";

char data_ov027_020e9b40[20] = "UG: UNDER Y     ";

char data_ov027_020e9b54[20] = "UG: SIZE Y      ";

char data_ov027_020e9b68[20] = "UG: SIZE X      ";

char data_ov027_020e9b7c[20] = "DISP AREA       ";

char data_ov027_020e9b90[20] = "RG: SCROLL Y    ";

char data_ov027_020e9ba4[20] = "LEVEL NOW       ";

char data_ov027_020e9bb8[20] = "UG: CAMERA Y    ";

char data_ov027_020e9bcc[20] = "SYNC            ";

char data_ov027_020e9be0[20] = "LEVEL MAX       ";

char data_ov027_020e9bf4[20] = "AUTOTOUCH       ";

char data_ov027_020e9c08[20] = "BADGE FREE      ";

char data_ov027_020e9c1c[20] = "INVINCIBLE      ";

char data_ov027_020e9c30[20] = "FIELD BG NUM    ";

char data_ov027_020e9c44[20] = "ENEMY PARTY     ";

char data_ov027_020e9c58[20] = "BADGE SET       ";

char data_ov027_020e9c6c[20] = "RG CHARCTER     ";

char data_ov027_020e9c80[20] = "DISP PRM        ";

char data_ov027_020e9c94[20] = "RG AUTO ATTACK  ";

char data_ov027_020e9ca8[20] = "MODE            ";

char data_ov027_020e9cbc[20] = "RG: UNDER Y     ";

char data_ov027_020e9cd0[28] = "Apl_Fur/Grp_Selector.bin";

char data_ov027_020e9cec[4] = "%s";

char data_ov027_020e9cf0[4] = "ON ";

char data_ov027_020e9cf4[4] = "OFF";

char data_ov027_020e9cf8[4] = "%d";

char data_ov027_020e9cfc[4] = ">";

char data_ov027_020e9d00[8] = "\x83\x54\x83\x43";

char data_ov027_020e9d08[8] = "\x83\x75\x83\x5E";

char data_ov027_020e9d10[8] = "\x83\x5D\x83\x45";

char data_ov027_020e9d18[8] = "\x93\x47\x83\x56\x83\x4C";

char data_ov027_020e9d20[8] = "\x8F\xE3\x8B\x89\x82\x50";

char data_ov027_020e9d28[12] = "\x90\x6C\x8C\x5E\x83\x6D\x83\x43\x83\x59";

char data_ov027_020e9d34[12] = "\x83\x8F\x83\x43\x83\x6F\x81\x5B\x83\x93";

char data_ov027_020e9d40[12] = "\x83\x4A\x83\x93\x83\x4B\x83\x8B\x81\x5B";

char data_ov027_020e9d4c[12] = "\x83\x4E\x83\x7D\x83\x6D\x83\x43\x83\x59";

char data_ov027_020e9d58[12] = "\x83\x4A\x83\x6A\x83\x6D\x83\x43\x83\x59";

char data_ov027_020e9d64[12] = "\x83\x84\x83\x7D\x83\x41\x83\x89\x83\x56";

char data_ov027_020e9d70[12] = "\x83\x71\x83\x63\x83\x57\x83\x7B\x83\x58";

char data_ov027_020e9d7c[12] = "\x83\x7B\x83\x58\x83\x4A\x83\x89\x83\x58";

char data_ov027_020e9d88[12] = "\x83\x54\x83\x81\x83\x6D\x83\x43\x83\x59";

char data_ov027_020e9d94[16] = "\x83\x4A\x83\x47\x83\x8B\x83\x6D\x83\x43\x83\x59";

char data_ov027_020e9da4[16] = "\x83\x7B\x83\x58\x83\x52\x83\x45\x83\x82\x83\x8A";

char data_ov027_020e9db4[16] = "\x83\x4A\x83\x89\x83\x58\x83\x6D\x83\x43\x83\x59";

char data_ov027_020e9dc4[16] = "\x83\x75\x83\x5E\x81\x69\x82\x6D\x82\x8F\x81\x6A";

char data_ov027_020e9dd4[16] = "\x83\x4E\x83\x89\x83\x51\x83\x6D\x83\x43\x83\x59";

char data_ov027_020e9de4[16] = "\x83\x4C\x83\x63\x83\x6C\x83\x6D\x83\x43\x83\x59";

char data_ov027_020e9df4[16] = "\x83\x82\x83\x4F\x83\x89\x83\x6D\x83\x43\x83\x59";

char data_ov027_020e9e04[16] = "\x83\x75\x83\x5E\x81\x69\x96\xB0\x82\xE9\x81\x6A";

char data_ov027_020e9e14[16] = "\x83\x68\x83\x89\x83\x53\x83\x93\x83\x7B\x83\x58";

char data_ov027_020e9e24[16] = "\x83\x75\x83\x5E\x81\x69\x8E\x9E\x8C\xC0\x81\x6A";

char data_ov027_020e9e34[16] = "\x83\x75\x83\x5E\x81\x69\x95\xAA\x90\x67\x81\x6A";

char data_ov027_020e9e44[16] = "\x83\x49\x83\x5E\x83\x7D\x83\x6D\x83\x43\x83\x59";

char data_ov027_020e9e54[16] = "\x83\x75\x83\x5E\x81\x69\x88\xAB\x96\x82\x81\x6A";

char data_ov027_020e9e64[16] = "\x83\x52\x83\x75\x83\x89\x83\x7B\x83\x58\x93\xAA";

char data_ov027_020e9e74[16] = "\x83\x7B\x83\x58\x8F\xAC\x83\x52\x83\x45\x83\x82\x83\x8A";

char data_ov027_020e9e84[16] = "\x8E\x47\x8B\x9B\x8F\xAC\x83\x52\x83\x45\x83\x82\x83\x8A";

char data_ov027_020e9e94[16] = "\x83\x79\x83\x93\x83\x4D\x83\x93\x83\x6D\x83\x43\x83\x59";

char data_ov027_020e9ea4[16] = "\x83\x75\x83\x5E\x81\x69\x83\x81\x83\x5E\x83\x8B\x81\x6A";

char data_ov027_020e9eb4[16] = "\x83\x75\x83\x5E\x81\x69\x8F\xC1\x82\xA6\x82\xE9\x81\x6A";

char data_ov027_020e9ec4[16] = "\x83\x49\x83\x49\x83\x4A\x83\x7E\x83\x6D\x83\x43\x83\x59";

char data_ov027_020e9ed4[20] = "\x83\x4A\x83\x7D\x83\x43\x83\x5E\x83\x60\x83\x6D\x83\x43\x83\x59";

char data_ov027_020e9ee8[20] = "\x83\x75\x83\x5E\x81\x69\x82\xDC\x82\xAC\x82\xEA\x82\xE9\x81\x6A";

char data_ov027_020e9efc[20] = "\x83\x67\x83\x89\x83\x7B\x83\x58\x83\x74\x83\x46\x83\x43\x83\x59\x31";

char data_ov027_020e9f10[20] = "\x83\x67\x83\x89\x83\x7B\x83\x58\x83\x74\x83\x46\x83\x43\x83\x59\x32";

char data_ov027_020e9f24[20] = "\x83\x67\x83\x89\x83\x7B\x83\x58\x83\x74\x83\x46\x83\x43\x83\x59\x33";

char data_ov027_020e9f38[20] = "\x83\x67\x83\x89\x83\x7B\x83\x58\x83\x74\x83\x46\x83\x43\x83\x59\x34";

char data_ov027_020e9f4c[20] = "\x83\x67\x83\x89\x83\x7B\x83\x58\x83\x74\x83\x46\x83\x43\x83\x59\x35";

u32 data_ov027_020e9f60[5] = {
    0x5F90808E, 0x43837283, 0x40816783, 0x96F18931, 0x000000DA,
};

char data_ov027_020e9f74[20] = "\x92\x86\x8B\x89\x8E\x80\x90\x5F\x83\x8A\x81\x5B\x83\x5F\x81\x5B\x55\x47";

char data_ov027_020e9f88[20] = "\x92\x86\x8B\x89\x8E\x80\x90\x5F\x83\x8A\x81\x5B\x83\x5F\x81\x5B\x52\x47";

char data_ov027_020e9f9c[20] = "\x83\x75\x83\x5E\x81\x69\x83\x6F\x83\x62\x83\x57\x8C\xC0\x92\xE8\x81\x6A";

char data_ov027_020e9fb0[20] = "\x83\x75\x83\x5E\x81\x69\x83\x52\x83\x93\x83\x7B\x90\xA7\x8C\xC0\x81\x6A";

char data_ov027_020e9fc4[20] = "\x83\x75\x83\x5E\x81\x69\x83\x5E\x83\x43\x83\x7E\x83\x93\x83\x4F\x81\x6A";

char data_ov027_020e9fd8[24] = "\x92\x86\x8B\x89\x8E\x80\x90\x5F\x95\x9B\x83\x8A\x81\x5B\x83\x5F\x81\x5B\x52\x47";

char data_ov027_020e9ff0[24] = "\x83\x67\x83\x89\x83\x7B\x83\x58\x83\x56\x81\x5B\x83\x4E\x83\x8C\x83\x62\x83\x67";

char data_ov027_020ea008[24] = "\x92\x86\x8B\x89\x8E\x80\x90\x5F\x95\x9B\x83\x8A\x81\x5B\x83\x5F\x81\x5B\x55\x47";

char data_ov027_020ea020[24] = "\x83\x75\x83\x5E\x81\x69\x81\x9B\x95\x43\x82\xCC\x93\xA6\x82\xB0\x98\x66\x82\xA4\x81\x6A";

char data_ov027_020ea038[24] = "\x83\x89\x83\x43\x83\x49\x83\x93\x83\x7B\x83\x58\x83\x56\x81\x5B\x83\x50\x83\x93\x83\x58\x34";

char data_ov027_020ea050[24] = "\x83\x52\x83\x75\x83\x89\x83\x7B\x83\x58\x20\x8D\x53\x91\xA9\x83\x56\x83\x87\x83\x62\x83\x67";

char data_ov027_020ea068[24] = "\x83\x89\x83\x43\x83\x49\x83\x93\x83\x7B\x83\x58\x83\x56\x81\x5B\x83\x50\x83\x93\x83\x58\x31";

char data_ov027_020ea080[24] = "\x83\x89\x83\x43\x83\x49\x83\x93\x83\x7B\x83\x58\x83\x56\x81\x5B\x83\x50\x83\x93\x83\x58\x32";

char data_ov027_020ea098[24] = "\x83\x89\x83\x43\x83\x49\x83\x93\x83\x7B\x83\x58\x83\x56\x81\x5B\x83\x50\x83\x93\x83\x58\x33";

char data_ov027_020ea0b0[28] =
    "\x83\x89\x83\x43\x83\x49\x83\x93\x83\x7B\x83\x58\x83\x56\x81\x5B\x83\x4E\x83\x8C\x83\x62\x83\x67";

char data_ov027_020ea0cc[28] =
    "\x83\x67\x83\x89\x83\x7B\x83\x58\x83\x74\x83\x46\x83\x43\x83\x59\x33\x89\x65\x95\xAA\x90\x67\x42";

char data_ov027_020ea0e8[28] =
    "\x83\x67\x83\x89\x83\x7B\x83\x58\x83\x74\x83\x46\x83\x43\x83\x59\x34\x89\x65\x95\xAA\x90\x67\x42";

char data_ov027_020ea104[28] =
    "\x83\x68\x83\x89\x83\x53\x83\x93\x83\x7B\x83\x58\x20\x8D\x53\x91\xA9\x83\x56\x83\x87\x83\x62\x83\x67";

ChkBtlSelectorTemplate data_ov027_020ea120 = {
    .name = data_ov027_020ea210,
    .animation =
        {
                    .bits_0_1          = 1,
                    .dataType          = 0,
                    .bit_6             = 0,
                    .bits_7_9          = 5,
                    .bits_10_11        = 0,
                    .bits_12_13        = 1,
                    .bits_14_15        = 0,
                    .unk_02.raw        = 0x400,
                    .posX              = 0x80,
                    .posY              = 0x60,
                    .frameInfoCallback = func_ov027_020e91b8,
                    .callbackArg       = 0,
                    .owner             = NULL,
                    .binIden           = &data_ov027_020e96b0,
                    .unk_18            = 0,
                    .packIndex         = 0,
                    .unk_1C            = 5,
                    .unk_1E            = 0,
                    .unk_20            = 8,
                    .unk_22            = 1,
                    .unk_24            = 0,
                    .unk_26            = 6,
                    .unk_28            = 7,
                    .animIndex         = 0,
                    },
};

ChkBtlSetting data_ov027_020ea150[9] = {
    {data_ov027_020ea1b0, 0},
    {data_ov027_020ea1f8, 0},
    {data_ov027_020ea204, 0},
    {data_ov027_020ea1bc, 0},
    {data_ov027_020ea1c8, 0},
    {data_ov027_020ea1d4, 0},
    {data_ov027_020ea1a4, 0},
    {data_ov027_020ea1e0, 0},
    {data_ov027_020ea1ec, 0},
};

char data_ov027_020ea198[4] = "ENM";

char data_ov027_020ea19c[8] = "BOSS";

char data_ov027_020ea1a4[12] = "2:ENEMY ID";

char data_ov027_020ea1b0[12] = "0:ENEMY ID";

char data_ov027_020ea1bc[12] = "1:ENEMY ID";

char data_ov027_020ea1c8[12] = "1:ENEMY VER";

char data_ov027_020ea1d4[12] = "1:ENEMY NUM";

char data_ov027_020ea1e0[12] = "2:ENEMY VER";

char data_ov027_020ea1ec[12] = "2:ENEMY NUM";

char data_ov027_020ea1f8[12] = "0:ENEMY VER";

char data_ov027_020ea204[12] = "0:ENEMY NUM";

char data_ov027_020ea210[16] = "Seq_ChkBtlEnm()";

char data_ov027_020ea220[8] = "%d %s";

char data_ov027_020ea228[4] = "%d";

char data_ov027_020ea22c[4] = "%s";

char data_ov027_020ea230[36] = "\x81\x45\x8E\x9F\x82\xCC\x83\x6D\x83\x43\x83\x59\x82\xCD\x93\xAF\x8E\x9E\x82\xC9\x91\x49\x91"
                               "\xF0\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1";

char data_ov027_020ea254[12] = ">";

void func_ov027_020e7360(void) {
    Interrupts_Init();
    HBlank_Init();
    GX_Init();
    DMA_Init(0x100);
    Display_Init();
    GX_DisableBankForLcdc();
    GX_SetBankForLcdc(GX_VRAM_ALL);
    GX_SetBankForBg(GX_VRAM_A);
    GX_SetBankForObj(GX_VRAM_B);
    GX_SetBankForSubBg(GX_VRAM_C);
    GX_SetBankForSubObj(GX_VRAM_D);
    OamMgr_InitEngine(0, DISPLAY_MAIN);
    OamMgr_InitEngine(0, DISPLAY_SUB);
    MI_CpuFill(0U, HW_LCDC_VRAM, HW_LCDC_VRAM_SIZE);
    OamMgr_Reset(g_OamMgr, 0U, 0U);
    DC_PurgeRange(g_OamMgr->oam, 0x400U);
    GX_LoadOam(g_OamMgr->oam, 0U, 0x400U);
    OamMgr_Reset(&g_OamMgr[DISPLAY_SUB], 0U, 0U);
    DC_PurgeRange(g_OamMgr[DISPLAY_SUB].oam, 0x400U);
    GXs_LoadOam(g_OamMgr[DISPLAY_SUB].oam, 0U, 0x400U);
    Color_CopyRange(g_PaletteBuffers[DISPLAY_MAIN].bg, data_0205a124.data, 0, 0x200U, 1);
    Color_CopyRange(g_PaletteBuffers[DISPLAY_SUB].bg, data_0205a124.data, 0, 0x200U, 1);
}

void func_ov027_020e7484(void) {

    if (SystemStatusFlags.vblank == 0) {
        return;
    }
    Display_Commit();
    DMA_Flush();
    DC_PurgeRange(g_OamMgr->oam, 0x400U);
    GX_LoadOam(g_OamMgr->oam, 0U, 0x400U);
    DC_PurgeRange(g_OamMgr[DISPLAY_SUB].oam, 0x400U);
    GXs_LoadOam(g_OamMgr[DISPLAY_SUB].oam, 0U, 0x400U);
    DC_PurgeRange(g_PaletteBuffers[DISPLAY_MAIN].bg, 0x400U);
    GX_LoadBgPltt(g_PaletteBuffers[DISPLAY_MAIN].bg, 0, 0x200);
    GX_LoadObjPltt(g_PaletteBuffers[DISPLAY_MAIN].obj, 0, 0x200);
    DC_PurgeRange(g_PaletteBuffers[DISPLAY_SUB].bg, 0x400U);
    GXs_LoadBgPltt(g_PaletteBuffers[DISPLAY_SUB].bg, 0, 0x200);
    GXs_LoadObjPltt(g_PaletteBuffers[DISPLAY_SUB].obj, 0, 0x200);
}

void func_ov027_020e7554(void) {
    func_ov027_020e7360();
    Interrupts_RegisterVBlankCallback(func_ov027_020e7484, 1);
}

void func_ov027_020e7570(void) {
    func_ov027_020e7360();
    Interrupts_RegisterVBlankCallback(NULL, 1);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov027_020e7588(ChkBtlBattleState* state) {
    char text[64];

    TextObject* textObject;
    s32         rowY;
    s32         settingIndex;
    s32         visibleRow;
    s32*        settingValue;

    func_02010b84((void*)&state->text.text, 0x10, 8, 0xF0, 0xBA);
    textObject = &state->text.text;
    visibleRow = 0;
loop_1:
    settingIndex = visibleRow + state->common.topRow;
    if (settingIndex >= BTL_DEBUG_SETTING_COUNT) {
        return;
    }
    sprintf(text, data_ov027_020e9cec, data_ov027_020e9a04[settingIndex].label);
    rowY = (visibleRow + 1) * 8;
    Text_RenderToScreen(textObject, 0x10, rowY, text);
    settingValue = &gBattleDebugSettings.values[settingIndex];
    if (data_ov027_020e9a04[settingIndex].isBoolean != 0) {
        if (*settingValue != 0) {
            sprintf(text, data_ov027_020e9cf0);
        } else {
            sprintf(text, data_ov027_020e9cf4);
        }
    } else {
        sprintf(text, data_ov027_020e9cf8, *settingValue);
    }
    Text_RenderToScreen(textObject, 0x90, rowY, text);
    visibleRow += 1;
    if (visibleRow > 0x11) {
        return;
    }
    goto loop_1;
}

void func_ov027_020e7698(ChkBtlBattleState* state) {
    UnkStruct_usedby_02025b68 params;

    params.unk_00 = 1;
    params.unk_04 = 0;
    params.unk_08 = state->common.dataSlot;
    params.unk_0C = (s32)&data_0205c9b0;
    params.unk_10 = 0;
    params.unk_14 = 0;
    params.unk_18 = 0;
    params.unk_1A = 0;
    params.unk_1C = 0x20;
    params.unk_1E = 0x18;
    BgText_Init(&state->text, &params);
    func_ov027_020e7588(state);
    Text_RenderToScreen(&state->text.text, 0, ((state->common.selectedRow - state->common.topRow) + 1) * 8,
                        data_ov027_020e9cfc);
}

void func_ov027_020e773c(ChkBtlBattleState* state) {
    BgText_Free(&state->text);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov027_020e7750(ChkBtlBattleState* state) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r1;
    s32 temp_r1_2;
    s32 temp_r2;
    s32 temp_r4;

    temp_r2 = state->common.topRow;
    temp_r4 = state->common.selectedRow - temp_r2;
    if (InputStatus.buttonState.holdButtons & 0x100) {
        state->common.topRow      = (s32)(temp_r2 + 0x11);
        state->common.selectedRow = (s32)(state->common.selectedRow + 0x11);
        if ((s32)state->common.topRow >= 8) {
            state->common.topRow      = 7;
            state->common.selectedRow = 0x18;
        }
        func_ov027_020e7588(state);
    }
    if (InputStatus.buttonState.holdButtons & 0x200) {
        state->common.topRow      = (s32)(state->common.topRow - 0x11);
        state->common.selectedRow = (s32)(state->common.selectedRow - 0x11);
        if ((s32)state->common.topRow < 0) {
            state->common.topRow      = 0;
            state->common.selectedRow = 0;
        }
        func_ov027_020e7588(state);
    }
    if (InputStatus.buttonState.holdButtons & PAD_KEY_UP) {
        temp_r1                   = state->common.selectedRow - 1;
        state->common.selectedRow = temp_r1;
        if (temp_r1 < 0) {
            state->common.selectedRow = 0;
        }
    }
    if (InputStatus.buttonState.holdButtons & PAD_KEY_DOWN) {
        temp_r1_2                 = state->common.selectedRow + 1;
        state->common.selectedRow = temp_r1_2;
        if (temp_r1_2 >= 0x19) {
            state->common.selectedRow = 0x18;
        }
    }
    temp_r0 = state->common.topRow;
    if ((s32)state->common.selectedRow > (s32)(temp_r0 + 0x11)) {
        state->common.topRow = (s32)(temp_r0 + 1);
        func_ov027_020e7588(state);
    }
    temp_r0_2 = state->common.topRow;
    if ((s32)state->common.selectedRow < temp_r0_2) {
        state->common.topRow = (s32)(temp_r0_2 - 1);
        func_ov027_020e7588(state);
    }
    if (temp_r4 == (state->common.selectedRow - state->common.topRow)) {
        return;
    }
    func_02010b84((void*)&state->text.text, 0, (temp_r4 + 1) * 8, 8, 8);
    Text_RenderToScreen(&state->text.text, 0, ((state->common.selectedRow - state->common.topRow) + 1) * 8,
                        data_ov027_020e9cfc);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov027_020e7908(ChkBtlBattleState* state) {
    char text[64];

    s32 selectedRow;
    s32 updatedRow;
    s32 drawRow;
    s32 oldValue;
    s32 rowY;
    s32 step;

    selectedRow = state->common.selectedRow;
    oldValue    = gBattleDebugSettings.values[selectedRow];
    if (InputStatus.buttonState.currButtons & PAD_BUTTON_A) {
        step = 8;
    } else {
        step = 1;
    }
    if (InputStatus.buttonState.holdButtons & PAD_KEY_LEFT) {
        gBattleDebugSettings.values[selectedRow] -= step;
    }
    if (InputStatus.buttonState.holdButtons & PAD_KEY_RIGHT) {
        gBattleDebugSettings.values[state->common.selectedRow] += step;
    }
    BtlDebug_ValidateSettings();
    updatedRow = state->common.selectedRow;
    if (oldValue == gBattleDebugSettings.values[updatedRow]) {
        return;
    }
    rowY = ((updatedRow - state->common.topRow) + 1) * 8;
    func_02010b84((void*)&state->text.text, 0x90, rowY, 0x30, 8);
    drawRow = state->common.selectedRow;
    if (data_ov027_020e9a04[drawRow].isBoolean != 0) {
        if (gBattleDebugSettings.values[drawRow] != 0) {
            sprintf(text, data_ov027_020e9cf0, drawRow);
        } else {
            sprintf(text, data_ov027_020e9cf4, drawRow);
        }
    } else {
        sprintf(text, data_ov027_020e9cf8, gBattleDebugSettings.values[drawRow]);
    }
    Text_RenderToScreen(&state->text.text, 0x90, rowY, text);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov027_020e7a58(ChkBtlBattleState* state) {
    TouchCoord touch;
    TouchCoord sampledTouch;

    s32 pressed;
    s32 lastPressed;
    s32 previous;
    s32 buttonBottom;
    s32 button;
    s32 released;

    TouchInput_GetCoord(&sampledTouch);
    touch    = sampledTouch;
    previous = state->common.pressedAction;
    released = -1;
    if (TouchInput_IsTouchActive() != 0) {
        state->common.pressedAction = -1;
        if (touch.x > 0x80) {
            buttonBottom = 0;
            for (button = 0; button < 5; button++) {
                buttonBottom += 0x18;
                if (touch.y < buttonBottom) {
                    state->common.pressedAction = button;
                    break;
                }
            }
        }
    } else {
        lastPressed = state->common.pressedAction;
        if (lastPressed != -1) {
            released                    = lastPressed;
            state->common.pressedAction = -1;
        }
    }
    pressed = state->common.pressedAction;
    if (pressed != -1) {
        BtlSprite_SetAnim(&state->buttons[pressed], (u16)(s16)((pressed * 2) + 1), 0);
        if ((previous != -1) && (previous != state->common.pressedAction)) {
            BtlSprite_SetAnim(&state->buttons[previous], (u16)(s16)(previous * 2), 0);
        }
    } else if (previous != -1) {
        BtlSprite_SetAnim(&state->buttons[previous], (u16)(s16)(previous * 2), 0);
    }
    state->common.releasedAction = released;
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov027_020e7bbc(ChkBtlBattleState* state) {
    BattleDebugSettings* settings;
    void*                temp_r1_3;
    void*                temp_r1_4;
    void*                temp_r1_5;
    void*                temp_r1_7;
    void*                var_r1;
    void*                var_r1_5;

    settings                     = &gBattleDebugSettings;
    state->common.selectedRow    = settings->selectedRow;
    state->common.topRow         = settings->topRow;
    state->common.pressedAction  = -1;
    state->common.releasedAction = 0;
    state->common.unk11598       = 0;
    state->common.touchReleased  = 0;
    func_ov027_020e7554();
    g_DisplaySettings.controls[0].brightness = 0;
    g_DisplaySettings.controls[1].brightness = 0;
    g_DisplaySettings.unk_000                = 0;
    REG_POWER_CNT &= ~0x8000;
    g_DisplaySettings.controls[0].dispMode  = GX_DISPMODE_GRAPHICS;
    g_DisplaySettings.controls[0].bgMode    = GX_BGMODE_0;
    g_DisplaySettings.controls[0].dimension = GX2D3D_MODE_2D;
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX2D3D_MODE_2D);
    Display_InitMainBG0(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 0, 1, 0, 4);
    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 1, 1, 0, 0x104);
    Display_InitMainBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 3, 1, 1, 0x304);
    Display_InitMainBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 3, 2, 1, 0x308);
    g_DisplaySettings.engineState[0].bgSettings[0].priority = 1;
    g_DisplaySettings.engineState[0].bgSettings[1].priority = 1;
    g_DisplaySettings.engineState[0].bgSettings[2].priority = 1;
    g_DisplaySettings.engineState[0].bgSettings[3].priority = 1;
    g_DisplaySettings.engineState[0].bgSettings[0].mosaic   = 0;
    g_DisplaySettings.engineState[0].bgSettings[1].mosaic   = 0;
    g_DisplaySettings.engineState[0].bgSettings[2].mosaic   = 0;
    g_DisplaySettings.engineState[0].bgSettings[3].mosaic   = 0;
    Display_SetMainLayers(0x16);
    g_DisplaySettings.controls[1].bgMode = GX_BGMODE_0;
    GXs_SetGraphicsMode(GX_BGMODE_0);
    Display_InitSubBG0(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 0, 2, 0, 8);
    Display_InitSubBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 1, 4, 0, 0x110);
    Display_InitSubBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 2, 4, 1, 0x210);
    Display_InitSubBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 3, 4, 1, 0x310);
    g_DisplaySettings.engineState[1].bgSettings[0].priority = 0;
    g_DisplaySettings.engineState[1].bgSettings[1].priority = 1;
    g_DisplaySettings.engineState[1].bgSettings[2].priority = 1;
    g_DisplaySettings.engineState[1].bgSettings[3].priority = 1;
    g_DisplaySettings.engineState[1].bgSettings[0].mosaic   = 0;
    g_DisplaySettings.engineState[1].bgSettings[1].mosaic   = 0;
    g_DisplaySettings.engineState[1].bgSettings[2].mosaic   = 0;
    g_DisplaySettings.engineState[1].bgSettings[3].mosaic   = 0;
    Display_SetSubLayers(0x11);
    Input_Init((void*)&InputStatus, 0xC, 2, 1);
    TouchInput_Init();
    ResourceMgr_ReinitManagers((void*)state);
    state->common.dataSlot               = DatMgr_AllocateSlot();
    state->common.selectorData           = DatMgr_LoadRawData(2, NULL, 0, &data_ov027_020e96b0);
    var_r1                               = NULL;
    g_PaletteBuffers[DISPLAY_MAIN].bg[0] = 0;
    var_r1                               = Data_GetPackEntryData(state->common.selectorData, 9);
    BgResMgr_AllocChar32(g_BgResourceManagers[DISPLAY_MAIN], (void*)var_r1,
                         g_DisplaySettings.engineState[0].bgSettings[1].charBase, 0, 0x8000);
    BgResMgr_AllocScreen(g_BgResourceManagers[DISPLAY_MAIN], (void*)(Data_GetPackEntryData(state->common.selectorData, 10)),
                         g_DisplaySettings.engineState[0].bgSettings[1].screenBase,
                         g_DisplaySettings.engineState[0].bgSettings[1].screenSizeText);
    BgResMgr_AllocScreen(g_BgResourceManagers[DISPLAY_MAIN], (void*)(Data_GetPackEntryData(state->common.selectorData, 11)),
                         g_DisplaySettings.engineState[0].bgSettings[2].screenBase,
                         g_DisplaySettings.engineState[0].bgSettings[2].screenSizeText);
    PaletteMgr_AllocPalette(g_PaletteManagers[DISPLAY_MAIN], (void*)(Data_GetPackEntryData(state->common.selectorData, 12)),
                            0U, 0, 0x10U);
    var_r1_5                            = NULL;
    g_PaletteBuffers[DISPLAY_SUB].bg[0] = 0;
    var_r1_5                            = Data_GetPackEntryData(state->common.selectorData, 1);
    BgResMgr_AllocChar32((void*)g_BgResourceManagers[1], (void*)var_r1_5,
                         g_DisplaySettings.engineState[1].bgSettings[1].charBase, 0, 0x8000);
    PaletteMgr_AllocPalette((void*)g_PaletteManagers[1], (void*)(Data_GetPackEntryData(state->common.selectorData, 4)), 0U, 0,
                            0xFU);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov027_020e8054(ChkBtlBattleState* state) {
    s16 var_r10;
    s16 var_r8;
    s32 var_r7;

    BtlSprite_LoadDirect(1, &state->cursor, &data_ov027_020e96b0, 5, 7U, 6U, 8U, 0U);
    BtlSprite_SetPosition(&state->cursor, 0x80, 0xB0);
    var_r7  = 0;
    var_r10 = 0;
    var_r8  = 0;
    do {
        BtlSprite_LoadDirect(0, &state->buttons[var_r7], &data_ov027_020e96b0, 0xD, 0xFU, 0xEU, 0x10U, (u16)(s32)(u16)var_r8);
        BtlSprite_SetPosition(&state->buttons[var_r7], 0x80, (s32)var_r10);
        BtlSprite_SetPriority(&state->buttons[var_r7], 0);
        var_r7 += 1;
        var_r8 += 2;
        var_r10 += 0x18;
    } while (var_r7 < 5);
}

void func_ov027_020e8148(ChkBtlBattleState* state) {
    s32 var_r4;

    BtlSprite_Release(&state->cursor);
    var_r4 = 0;
    do {
        BtlSprite_Release(&state->buttons[var_r4]);
        var_r4 += 1;
    } while (var_r4 < 5);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov027_020e8184(ChkBtlBattleState* state) {
    OverlayTag tag;

    s32                  var_r5;
    s32                  var_r7;
    BattleDebugSettings* settings;

    func_ov027_020e7750(state);
    func_ov027_020e7908((void*)state);
    func_ov027_020e7a58((void*)state);
    BtlSprite_Update(&state->cursor);
    BtlSprite_Render(&state->cursor);
    var_r5 = 0;
    do {
        BtlSprite_Update(&state->buttons[var_r5]);
        BtlSprite_Render(&state->buttons[var_r5]);
        var_r5 += 1;
    } while (var_r5 < 5);
    if (TouchInput_IsTouchActive() == 0) {
        state->common.touchReleased = 1;
    }
    if ((state->common.touchReleased != 0) && (state->common.releasedAction != -1)) {
        settings                            = &gBattleDebugSettings;
        settings->selectedRow               = state->common.selectedRow;
        settings->topRow                    = state->common.topRow;
        gSaveData.playerStats.activePartner = (u8)BtlDebug_GetSetting(3);
        gSaveData.playerStats.partnerAI     = (u8)BtlDebug_GetSetting(0xD);
        gSaveData.playerStats.difficulty    = (u8)BtlDebug_GetSetting(0xE);
        gSaveData.battleCount               = (s16)BtlDebug_GetSetting(0xF);
        gSaveData.unk_3140                  = 0;
        gSaveData.unk_3142                  = 0;
        gSaveData.battleDifficulty          = gSaveData.playerStats.difficulty;
        gSaveData.playerStats.maxLevel      = (u16)BtlDebug_GetSetting(0xA);
        gSaveData.playerStats.currentLevel  = (u16)BtlDebug_GetSetting(0xB);
        if ((u32)gSaveData.playerStats.activePartner >= 3U) {
            gSaveData.playerStats.activePartner = 0xFF;
        } else {
            gSaveData.friendStats[gSaveData.playerStats.activePartner].sync = (s16)BtlDebug_GetSetting(0xC);
        }
        var_r7 = 0;
        do {
            gSaveData.battleEncounters[var_r7] = (u16)BtlDebug_GetSetting(5);
            var_r7 += 1;
        } while (var_r7 < 0x10);
        gSaveData.unk_3138 = BtlDebug_GetSetting(6);
        switch (state->common.releasedAction) { /* irregular */
            case 0:
                MainOvlDisp_ReplaceTop(&tag, 0x2B, (void*)ProcessOverlay_MenuBadge, NULL, PROCESS_STAGE_INIT);
                return;
            case 1:
                MainOvlDisp_ReplaceTop(&tag, 0x1B, (void*)func_ov027_020e9670, NULL, PROCESS_STAGE_INIT);
                return;
            default:
                MainOvlDisp_ReplaceTop(&tag, 3, (void*)ProcessOverlay_Battle, NULL, PROCESS_STAGE_INIT);
                return;
        }
    } else {
        if (!(InputStatus.buttonState.pressedButtons & 4)) {
            return;
        }
        gSaveData.unk_3130 = 0;
        DebugOvlDisp_Pop();
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov027_020e8424(ChkBtlBattleState* state) {
    ChkBtlBattleState* var_r5;
    s8*                temp_r4;

    var_r5 = state;
    if (var_r5 == NULL) {
        temp_r4 = data_ov027_020e9a00[0];
        var_r5  = Mem_AllocHeapTail((void*)&gDebugHeap, 0x12018);
        Mem_SetSequence((void*)&gDebugHeap, (void*)var_r5, (void*)temp_r4);
        MainOvlDisp_SetCbArg((void*)var_r5);
    }
    MI_CpuFill(0U, (void*)var_r5, (u32)Mem_GetBlockSize((void*)&gDebugHeap, (void*)var_r5));
    OvlMgr_LoadOverlay(3, 3U);
    gSaveData.unk_3130 = 3;
    BtlDebug_InitSettings();
    func_02024558();
    if (Inventory_AreAllEquippedPinSlotsEmpty() != 0) {
        Inventory_SetStarterPins();
    }
    func_ov027_020e7bbc((void*)var_r5);
    func_ov027_020e7698((void*)var_r5);
    func_ov027_020e8054((void*)var_r5);
    DebugOvlDisp_Init();
    DebugOvlDisp_Push((OverlayCB)func_ov027_020e8184, (void*)var_r5, PROCESS_STAGE_INIT);
    MainOvlDisp_NextProcessStage();
    MainOvlDisp_Run();
}

void func_ov027_020e84fc(ChkBtlBattleState* state) {
    OverlayTag value;

    TouchInput_Update();
    OamMgr_Reset(g_OamMgr, 0U, 0U);
    OamMgr_Reset(&g_OamMgr[DISPLAY_SUB], 0U, 0U);
    OamMgr_ResetCommandQueues((void*)g_OamMgr);
    OamMgr_ResetCommandQueues((void*)&g_OamMgr[1]);
    DebugOvlDisp_Run();
    if (DebugOvlDisp_IsStackAtBase() != 0) {
        state->common.unk11598 = 1;
    }
    if (state->common.unk11598 != 0) {
        MainOvlDisp_Pop((void*)&value);
        return;
    }
    OamMgr_FlushCommands((void*)g_OamMgr);
    OamMgr_FlushCommands((void*)&g_OamMgr[1]);
    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_MAIN], NULL);
    PaletteMgr_Flush((void*)g_PaletteManagers[1], NULL);
}

void func_ov027_020e85b8(ChkBtlBattleState* state) {
    if (state == NULL) {
        return;
    }
    func_ov027_020e773c((void*)state);
    func_ov027_020e8148((void*)state);
    ResourceMgr_ReleaseResource((void*)state);
    DatMgr_ClearSlot(state->common.dataSlot);
    func_ov027_020e7570();
    Mem_Free((void*)&gDebugHeap, (void*)state);
    MainOvlDisp_SetCbArg(NULL);
    OvlMgr_UnloadOverlay(3);
}

void func_ov027_020e860c(void* context) {
    ChkBtlBattleState* state = context;
    s32                temp_r0;

    temp_r0 = MainOvlDisp_GetProcessStage();
    if (temp_r0 == PROCESS_STAGE_EXIT) {
        func_ov027_020e85b8((void*)state);
        return;
    }
    data_ov027_020e96b8[temp_r0](state);
}

void func_ov027_020e864c(void) {
    Interrupts_Init();
    HBlank_Init();
    GX_Init();
    DMA_Init(0x100);
    Display_Init();
    GX_DisableBankForLcdc();
    GX_SetBankForLcdc(GX_VRAM_ALL);
    GX_SetBankForBg(GX_VRAM_A);
    GX_SetBankForObj(GX_VRAM_B);
    GX_SetBankForSubBg(GX_VRAM_C);
    GX_SetBankForSubObj(GX_VRAM_D);
    OamMgr_InitEngine(0, DISPLAY_MAIN);
    OamMgr_InitEngine(0, DISPLAY_SUB);
    MI_CpuFill(0U, HW_LCDC_VRAM, HW_LCDC_VRAM_SIZE);
    OamMgr_Reset(g_OamMgr, 0U, 0U);
    DC_PurgeRange(g_OamMgr->oam, 0x400U);
    GX_LoadOam(g_OamMgr->oam, 0U, 0x400U);
    OamMgr_Reset(&g_OamMgr[DISPLAY_SUB], 0U, 0U);
    DC_PurgeRange(g_OamMgr[DISPLAY_SUB].oam, 0x400U);
    GXs_LoadOam(g_OamMgr[DISPLAY_SUB].oam, 0U, 0x400U);
    Color_CopyRange(g_PaletteBuffers[DISPLAY_MAIN].bg, data_0205a124.data, 0, 0x200U, 1);
    Color_CopyRange(g_PaletteBuffers[DISPLAY_SUB].bg, data_0205a124.data, 0, 0x200U, 1);
}

void func_ov027_020e8770(void) {

    if (SystemStatusFlags.vblank == 0) {
        return;
    }
    Display_Commit();
    DMA_Flush();
    DC_PurgeRange(g_OamMgr->oam, 0x400U);
    GX_LoadOam(g_OamMgr->oam, 0U, 0x400U);
    DC_PurgeRange(g_OamMgr[DISPLAY_SUB].oam, 0x400U);
    GXs_LoadOam(g_OamMgr[DISPLAY_SUB].oam, 0U, 0x400U);
    DC_PurgeRange(g_PaletteBuffers[DISPLAY_MAIN].bg, 0x400U);
    GX_LoadBgPltt(g_PaletteBuffers[DISPLAY_MAIN].bg, 0, 0x200);
    GX_LoadObjPltt(g_PaletteBuffers[DISPLAY_MAIN].obj, 0, 0x200);
    DC_PurgeRange(g_PaletteBuffers[DISPLAY_SUB].bg, 0x400U);
    GXs_LoadBgPltt(g_PaletteBuffers[DISPLAY_SUB].bg, 0, 0x200);
    GXs_LoadObjPltt(g_PaletteBuffers[DISPLAY_SUB].obj, 0, 0x200);
}

void func_ov027_020e8840(void) {
    func_ov027_020e864c();
    Interrupts_RegisterVBlankCallback(func_ov027_020e8770, 1);
}

void func_ov027_020e885c(void) {
    func_ov027_020e864c();
    Interrupts_RegisterVBlankCallback(NULL, 1);
}

// Nonmatching: Instruction matching remains.
void func_ov027_020e8874(char* output, s32 index) {
    if (index % 3 == 0) {
        sprintf(output, data_ov027_020ea220, data_ov027_020e96c4[0].types[gBattleEnemySave.slots[index]].id,
                data_ov027_020e96c4[0].types[gBattleEnemySave.slots[index]].name);
    } else {
        sprintf(output, data_ov027_020ea228, gBattleEnemySave.slots[index]);
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov027_020e88f0(ChkBtlEnemyState* state) {
    char text[64];

    TextObject* textObject;
    s32         rowY;
    s32         settingIndex;
    s32         enemyIndex;
    s32         visibleRow;

    func_02010b84((void*)((s32*)&state->text.text), 0x10, 8, 0xF0, 0xBA);
    visibleRow = 0;
    textObject = &state->text.text;
    for (;;) {
        settingIndex = visibleRow + state->common.topRow;
        if (settingIndex >= 9) {
            break;
        }
        sprintf(text, data_ov027_020ea22c, data_ov027_020ea150[settingIndex].label);
        rowY = (visibleRow + 1) * 8;
        Text_RenderToScreen(textObject, 0x10, rowY, text);
        func_ov027_020e8874(text, settingIndex);
        Text_RenderToScreen(textObject, 0x70, rowY, text);
        visibleRow += 1;
        if (visibleRow > 0x11) {
            break;
        }
    }
    Text_RenderToScreen(&state->text.text, 0x10, 0x58, data_ov027_020ea230);
    enemyIndex = 0;
    do {
        Text_RenderToScreen(&state->text.text, 0x10, (enemyIndex + 0xC) * 8,
                            data_ov027_020e96c4[0].types[data_ov027_020e99ac[enemyIndex]].name);
        enemyIndex += 1;
    } while (enemyIndex < 6);
}

void func_ov027_020e8a10(ChkBtlEnemyState* state) {
    UnkStruct_usedby_02025b68 params;

    params.unk_00 = 1;
    params.unk_04 = 0;
    params.unk_08 = state->common.dataSlot;
    params.unk_0C = (s32)&data_0205c9b0;
    params.unk_10 = 0;
    params.unk_14 = 0;
    params.unk_18 = 0;
    params.unk_1A = 0;
    params.unk_1C = 0x20;
    params.unk_1E = 0x18;
    BgText_Init(&state->text, &params);
    func_ov027_020e88f0(state);
    Text_RenderToScreen(&state->text.text, 0, ((state->common.selectedRow - state->common.topRow) + 1) * 8,
                        data_ov027_020ea254);
}

void func_ov027_020e8ab4(ChkBtlEnemyState* state) {
    BgText_Free(&state->text);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov027_020e8ac8(ChkBtlEnemyState* state) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r1;
    s32 temp_r1_2;
    s32 temp_r3;
    s32 temp_r4;

    temp_r3 = state->common.selectedRow;
    temp_r4 = temp_r3 - state->common.topRow;
    if (InputStatus.buttonState.holdButtons & PAD_KEY_UP) {
        temp_r1                   = temp_r3 - 1;
        state->common.selectedRow = temp_r1;
        if (temp_r1 < 0) {
            state->common.selectedRow = 0;
        }
    }
    if (InputStatus.buttonState.holdButtons & PAD_KEY_DOWN) {
        temp_r1_2                 = state->common.selectedRow + 1;
        state->common.selectedRow = temp_r1_2;
        if (temp_r1_2 >= 9) {
            state->common.selectedRow = 8;
        }
    }
    temp_r0 = state->common.topRow;
    if ((s32)state->common.selectedRow > (s32)(temp_r0 + 0x11)) {
        state->common.topRow = (s32)(temp_r0 + 1);
        func_ov027_020e88f0(state);
    }
    temp_r0_2 = state->common.topRow;
    if ((s32)state->common.selectedRow < temp_r0_2) {
        state->common.topRow = (s32)(temp_r0_2 - 1);
        func_ov027_020e88f0(state);
    }
    if (temp_r4 == (state->common.selectedRow - state->common.topRow)) {
        return;
    }
    func_02010b84((void*)((s32*)&state->text.text), 0, (temp_r4 + 1) * 8, 8, 8);
    Text_RenderToScreen(&state->text.text, 0, ((state->common.selectedRow - state->common.topRow) + 1) * 8,
                        data_ov027_020ea254);
}

void func_ov027_020e8be8(s32 index, s32 min, s32 max) {
    u32* enemies = gBattleEnemySave.slots;
    s32  value   = enemies[index];

    if (value < min) {
        enemies[index] = min;
        return;
    }
    if (value > max) {
        enemies[index] = max;
    }
}

void func_ov027_020e8c0c(void) {
    s32 group       = 0;
    s32 typeSlot    = 0;
    s32 variantSlot = 1;
    s32 levelSlot   = 2;
    u32 enemyType;

    for (; group < 3; group++) {
        enemyType = BtlEnmMgr_GetCustomSlot(typeSlot);
        func_ov027_020e8be8(typeSlot, 0, 0x1F);
        func_ov027_020e8be8(variantSlot, 0, data_ov027_020e96c4[0].types[enemyType].variantCount - 1);
        func_ov027_020e8be8(levelSlot, 0, 0x32);
        typeSlot += 3;
        variantSlot += 3;
        levelSlot += 3;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov027_020e8c90(ChkBtlEnemyState* state) {
    s32 row = state->common.selectedRow;
    s32 old = gBattleEnemySave.slots[row];
    s32 step;

    if (InputStatus.buttonState.currButtons & PAD_BUTTON_A) {
        step = 8;
    } else {
        step = 1;
    }
    if (InputStatus.buttonState.holdButtons & PAD_KEY_LEFT) {
        gBattleEnemySave.slots[row] -= step;
    }
    if (InputStatus.buttonState.holdButtons & PAD_KEY_RIGHT) {
        gBattleEnemySave.slots[state->common.selectedRow] += step;
    }
    func_ov027_020e8c0c();
    if (old == gBattleEnemySave.slots[state->common.selectedRow]) {
        return;
    }
    func_ov027_020e88f0(state);
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov027_020e8d2c(ChkBtlEnemyState* state) {
    BattleEnemySave* settings;
    void*            temp_r1_3;
    void*            temp_r1_4;
    void*            temp_r1_5;
    void*            temp_r1_7;
    void*            var_r1;
    void*            var_r1_5;

    settings                     = &gBattleEnemySave;
    state->common.selectedRow    = settings->selectedRow;
    state->common.topRow         = settings->topRow;
    state->common.pressedAction  = 0;
    state->common.releasedAction = 0;
    func_ov027_020e8840();
    g_DisplaySettings.controls[0].brightness = 0;
    g_DisplaySettings.controls[1].brightness = 0;
    g_DisplaySettings.unk_000                = 0;
    REG_POWER_CNT &= ~0x8000;
    g_DisplaySettings.controls[0].dispMode  = GX_DISPMODE_GRAPHICS;
    g_DisplaySettings.controls[0].bgMode    = GX_BGMODE_0;
    g_DisplaySettings.controls[0].dimension = GX2D3D_MODE_2D;
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX2D3D_MODE_2D);
    Display_InitMainBG0(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 0, 1, 0, 4);
    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 1, 1, 0, 0x104);
    Display_InitMainBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 3, 1, 1, 0x304);
    Display_InitMainBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 3, 2, 1, 0x308);
    g_DisplaySettings.engineState[0].bgSettings[0].priority = 1;
    g_DisplaySettings.engineState[0].bgSettings[1].priority = 1;
    g_DisplaySettings.engineState[0].bgSettings[2].priority = 1;
    g_DisplaySettings.engineState[0].bgSettings[3].priority = 1;
    g_DisplaySettings.engineState[0].bgSettings[0].mosaic   = 0;
    g_DisplaySettings.engineState[0].bgSettings[1].mosaic   = 0;
    g_DisplaySettings.engineState[0].bgSettings[2].mosaic   = 0;
    g_DisplaySettings.engineState[0].bgSettings[3].mosaic   = 0;
    Display_SetMainLayers(0x16);
    g_DisplaySettings.controls[1].bgMode = GX_BGMODE_0;
    GXs_SetGraphicsMode(GX_BGMODE_0);
    Display_InitSubBG0(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 0, 2, 0, 8);
    Display_InitSubBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 1, 4, 0, 0x110);
    Display_InitSubBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 2, 4, 1, 0x210);
    Display_InitSubBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 3, 4, 1, 0x310);
    g_DisplaySettings.engineState[1].bgSettings[0].priority = 0;
    g_DisplaySettings.engineState[1].bgSettings[1].priority = 1;
    g_DisplaySettings.engineState[1].bgSettings[2].priority = 1;
    g_DisplaySettings.engineState[1].bgSettings[3].priority = 1;
    g_DisplaySettings.engineState[1].bgSettings[0].mosaic   = 0;
    g_DisplaySettings.engineState[1].bgSettings[1].mosaic   = 0;
    g_DisplaySettings.engineState[1].bgSettings[2].mosaic   = 0;
    g_DisplaySettings.engineState[1].bgSettings[3].mosaic   = 0;
    Display_SetSubLayers(0x11);
    Input_Init((void*)&InputStatus, 0xC, 2, 1);
    TouchInput_Init();
    ResourceMgr_ReinitManagers((void*)state);
    state->common.dataSlot               = DatMgr_AllocateSlot();
    state->common.selectorData           = DatMgr_LoadRawData(2, NULL, 0, &data_ov027_020e96b0);
    var_r1                               = NULL;
    g_PaletteBuffers[DISPLAY_MAIN].bg[0] = 0;
    var_r1                               = Data_GetPackEntryData(state->common.selectorData, 9);
    BgResMgr_AllocChar32(g_BgResourceManagers[DISPLAY_MAIN], (void*)var_r1,
                         g_DisplaySettings.engineState[0].bgSettings[1].charBase, 0, 0x8000);
    BgResMgr_AllocScreen(g_BgResourceManagers[DISPLAY_MAIN], (void*)(Data_GetPackEntryData(state->common.selectorData, 10)),
                         g_DisplaySettings.engineState[0].bgSettings[1].screenBase,
                         g_DisplaySettings.engineState[0].bgSettings[1].screenSizeText);
    BgResMgr_AllocScreen(g_BgResourceManagers[DISPLAY_MAIN], (void*)(Data_GetPackEntryData(state->common.selectorData, 11)),
                         g_DisplaySettings.engineState[0].bgSettings[2].screenBase,
                         g_DisplaySettings.engineState[0].bgSettings[2].screenSizeText);
    PaletteMgr_AllocPalette(g_PaletteManagers[DISPLAY_MAIN], (void*)(Data_GetPackEntryData(state->common.selectorData, 12)),
                            0U, 0, 0x10U);
    var_r1_5                            = NULL;
    g_PaletteBuffers[DISPLAY_SUB].bg[0] = 0;
    var_r1_5                            = Data_GetPackEntryData(state->common.selectorData, 1);
    BgResMgr_AllocChar32((void*)g_BgResourceManagers[1], (void*)var_r1_5,
                         g_DisplaySettings.engineState[1].bgSettings[1].charBase, 0, 0x8000);
    PaletteMgr_AllocPalette((void*)g_PaletteManagers[1], (void*)(Data_GetPackEntryData(state->common.selectorData, 4)), 0U, 0,
                            0xFU);
}

SpriteFrameInfo* func_ov027_020e91b8(Sprite* sprite, s32 unused1, s32 arg2) {
    switch (arg2) {
        case SPRITE_FRAME_UPDATE:
            g_SpriteFrameInfo.updateSteps = 1;
            return &g_SpriteFrameInfo;
        case SPRITE_FRAME_RENDER: {
            SpriteFrameInfo* info = &g_SpriteFrameInfo;
            Sprite_FillFrameInfo(info, sprite);
            return info;
        }
        default:
            return NULL;
    }
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov027_020e9258(ChkBtlEnemyState* state) {
    data_ov027_020ea120.animation.posX      = 0x80;
    data_ov027_020ea120.animation.posY      = 0xB0;
    data_ov027_020ea120.animation.owner     = state;
    data_ov027_020ea120.animation.animIndex = 1;
    BtlSprite_LoadDirect(1, &state->selector, &data_ov027_020e96b0, 5, 7U, 6U, 8U, 0U);
    BtlSprite_SetPosition(&state->selector, 0x80, 0xB0);
}

s8 func_ov027_020e92dc(s32 unused0, s32 enemyType) {
    s32 index;

    for (index = 0; (u32)index < sizeof(data_ov027_020e99ac) / sizeof(data_ov027_020e99ac[0]); index++) {
        if (enemyType == data_ov027_020e99ac[index]) {
            if (enemyType < 0x11) {
                return (s8)index;
            }
            return 5;
        }
    }
    return -1;
}

s32 func_ov027_020e931c(s32 arg0) {
    s32 var_r5;
    s32 var_r6;
    s32 var_r7;
    s32 var_r8;
    s32 var_r9;
    s8  temp_r0;
    u32 temp_r4;

    var_r6 = -1;
    BtlDebug_SetCurrent(-1);
    var_r5 = 0;
    var_r7 = 0;
    var_r8 = 1;
    var_r9 = 2;
loop_1:
    temp_r4 = BtlEnmMgr_GetCustomSlot(var_r7);
    BtlEnmMgr_GetCustomSlot(var_r8);
    if (BtlEnmMgr_GetCustomSlot(var_r9) != 0) {
        temp_r0 = func_ov027_020e92dc(arg0, (s32)temp_r4);
        if ((var_r6 >= 0) && ((s32)temp_r0 >= 0)) {
            if (var_r6 != temp_r0) {
                return 0;
            }
        }
        if ((s32)temp_r0 >= 0) {
            var_r6 = (s32)temp_r0;
        }
        goto block_10;
    }
block_10:
    var_r5 += 1;
    var_r7 += 3;
    var_r8 += 3;
    var_r9 += 3;
    if (var_r5 >= 3) {
        BtlDebug_SetCurrent(var_r6);
        return 1;
    }
    goto loop_1;
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov027_020e93b8(ChkBtlEnemyState* state) {
    OverlayTag value;

    BattleEnemySave* settings;

    func_ov027_020e8ac8((void*)state);
    func_ov027_020e8c90((void*)state);
    BtlSprite_Update(&state->selector);
    BtlSprite_Render(&state->selector);
    if (TouchInput_IsTouchActive() == 0) {
        state->common.releasedAction = 1;
    }
    if ((state->common.releasedAction != 0) && (TouchInput_WasTouchPressed() != 0)) {
        settings              = &gBattleEnemySave;
        settings->selectedRow = state->common.selectedRow;
        settings->topRow      = state->common.topRow;
        if (func_ov027_020e931c((s32)state) == 0) {
            return;
        }
        MainOvlDisp_ReplaceTop((void*)&value, 0x1B, (void*)func_ov027_020e860c, NULL, PROCESS_STAGE_INIT);
        return;
    }
    if (!(InputStatus.buttonState.pressedButtons & 4)) {
        return;
    }
    DebugOvlDisp_Pop();
}

// Nonmatching: Recovered C; instruction matching remains.
void func_ov027_020e9494(ChkBtlEnemyState* state) {
    ChkBtlEnemyState* var_r5;
    const char*       temp_r4;

    var_r5 = state;
    if (var_r5 == NULL) {
        temp_r4 = data_ov027_020ea120.name;
        var_r5  = Mem_AllocHeapTail((void*)&gDebugHeap, 0x11E70);
        Mem_SetSequence(&gDebugHeap, var_r5, temp_r4);
        MainOvlDisp_SetCbArg((void*)var_r5);
    }
    MI_CpuFill(0U, (void*)var_r5, (u32)Mem_GetBlockSize((void*)&gDebugHeap, (void*)var_r5));
    OvlMgr_LoadOverlay(3, 3U);
    gSaveData.unk_3130 = 3;
    BtlDebug_InitSettings();
    BtlEnmMgr_InitSave();
    func_ov027_020e8d2c((void*)var_r5);
    func_ov027_020e8a10((void*)var_r5);
    func_ov027_020e9258((void*)((s8*)var_r5));
    DebugOvlDisp_Init();
    DebugOvlDisp_Push((void (*)(void*))func_ov027_020e93b8, (void*)var_r5, PROCESS_STAGE_INIT);
    MainOvlDisp_NextProcessStage();
    MainOvlDisp_Run();
}

void func_ov027_020e955c(ChkBtlEnemyState* state) {
    OverlayTag value;

    TouchInput_Update();
    OamMgr_Reset(g_OamMgr, 0U, 0U);
    OamMgr_Reset(&g_OamMgr[DISPLAY_SUB], 0U, 0U);
    OamMgr_ResetCommandQueues((void*)g_OamMgr);
    OamMgr_ResetCommandQueues((void*)&g_OamMgr[1]);
    DebugOvlDisp_Run();
    if (DebugOvlDisp_IsStackAtBase() != 0) {
        state->common.pressedAction = 1;
    }
    if (state->common.pressedAction != 0) {
        MainOvlDisp_Pop((void*)&value);
        return;
    }
    OamMgr_FlushCommands((void*)g_OamMgr);
    OamMgr_FlushCommands((void*)&g_OamMgr[1]);
    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_MAIN], NULL);
    PaletteMgr_Flush((void*)g_PaletteManagers[1], NULL);
}

void func_ov027_020e9618(ChkBtlEnemyState* state) {
    if (state == NULL) {
        return;
    }
    func_ov027_020e8ab4((void*)state);
    BtlSprite_Release(&state->selector);
    ResourceMgr_ReleaseResource((void*)state);
    DatMgr_ClearSlot(state->common.dataSlot);
    func_ov027_020e885c();
    Mem_Free((void*)&gDebugHeap, (void*)state);
    MainOvlDisp_SetCbArg(NULL);
    OvlMgr_UnloadOverlay(3);
}

void func_ov027_020e9670(void* context) {
    ChkBtlEnemyState* state = context;
    s32               temp_r0;

    temp_r0 = MainOvlDisp_GetProcessStage();
    if (temp_r0 == PROCESS_STAGE_EXIT) {
        func_ov027_020e9618((void*)state);
        return;
    }
    data_ov027_020e99a0[temp_r0](state);
}
