#include "Engine/Sound/SndMgr.h"
#include "Engine/Core/Memory.h"
#include "Engine/Sound/CriSndMgr.h"
#include "common_data.h"

SndMgr sndMgr = {};

const SequenceData g_SequenceDataTable[SEIDX_COUNT] = {
    [SEIDX_SE_BATTLE_IN]                    = { 0, 1,   0},
    [SEIDX_SE_BATTLE_OUT]                   = { 0, 1,   1},
    [SEIDX_SE_PAUSE]                        = { 0, 4,   2},
    [SEIDX_SE_FOOT01]                       = { 0, 2,   3},
    [SEIDX_SE_FOOT02]                       = { 0, 2,   4},
    [SEIDX_SE_FIELD_WO]                     = { 0, 2,   5},
    [SEIDX_SE_NOISE_CHECK]                  = { 0, 2,   6},
    [SEIDX_SE_NOISE_CHECK02]                = { 0, 2,   7},
    [SEIDX_SE_NOISE_CHECK03]                = { 0, 2,   8},
    [SEIDX_SE_NOISE_CHECK04]                = { 0, 2,   9},
    [SEIDX_SE_NOISE_CHECK05]                = { 0, 2,  10},
    [SEIDX_SE_NOISE_CHECK06]                = { 0, 2,  11},
    [SEIDX_SE_NOISE_CHECK07]                = { 0, 2,  12},
    [SEIDX_SE_NOISE_CHECK08]                = { 0, 2,  13},
    [SEIDX_SE_NOISE_CHECK09]                = { 0, 2,  14},
    [SEIDX_SE_PENEFFECTS]                   = { 1, 2,   0},
    [SEIDX_SE_PENEFFECTM]                   = { 1, 2,   1},
    [SEIDX_SE_PENEFFECTL]                   = { 1, 2,   2},
    [SEIDX_SE_ENEMY_APPEAR]                 = { 1, 2,   4},
    [SEIDX_SE_ENEMY_DISAPPEAR]              = { 1, 2,   5},
    [SEIDX_SE_READY01]                      = { 1, 2,   6},
    [SEIDX_SE_READY02]                      = { 1, 2,   7},
    [SEIDX_SE_NOISEERASED01]                = { 1, 2,   8},
    [SEIDX_SE_NOISEERASED02]                = { 1, 2,   9},
    [SEIDX_SE_GAMEOVER]                     = { 1, 2,  10},
    [SEIDX_SE_QUICKJUMP01]                  = { 1, 2,  11},
    [SEIDX_SE_QUICKJUMP02]                  = { 1, 2,  12},
    [SEIDX_SE_QUICKJUMP03]                  = { 1, 2,  13},
    [SEIDX_SE_FLASH]                        = { 1, 2,  14},
    [SEIDX_SE_WARNING]                      = { 1, 1,  15},
    [SEIDX_SE_FINISHMOVE]                   = { 1, 2,  16},
    [SEIDX_SE_FINISHMOVE_HIT]               = { 1, 2,  17},
    [SEIDX_SE_GREEN_LIGHT]                  = { 1, 2,  18},
    [SEIDX_SE_GREEN_LIGHT02]                = { 1, 2,  19},
    [SEIDX_SE_APPEAR_VERSION]               = { 1, 2,  20},
    [SEIDX_SE_OBJE_CAR]                     = { 1, 2,  21},
    [SEIDX_SE_OBJE_CORN]                    = { 1, 2,  22},
    [SEIDX_BTL_RESULT_BADGEGET]             = { 1, 1, 160},
    [SEIDX_BTL_RESULT_BADGEUP]              = { 1, 1, 161},
    [SEIDX_BTL_RESULT_COUNTERLOOP]          = { 1, 1, 162},
    [SEIDX_BTL_RESULT_COUNTERSTOP]          = { 1, 1, 163},
    [SEIDX_BTL_RESULT_RANK]                 = { 1, 1, 164},
    [SEIDX_BTL_SYSTEM_CURSOR]               = { 1, 1, 167},
    [SEIDX_BTL_SYSTEM_EXECUTE]              = { 1, 1, 168},
    [SEIDX_SE_COIN_GET]                     = { 1, 2,  23},
    [SEIDX_SE_PSY_FULL]                     = { 1, 1, 136},
    [SEIDX_SE_PSY_EMPTY]                    = { 1, 1, 137},
    [SEIDX_SE_OBJ_SS01]                     = { 1, 2, 156},
    [SEIDX_SE_OBJ_S01]                      = { 1, 2, 157},
    [SEIDX_SE_OBJ_M01]                      = { 1, 2, 158},
    [SEIDX_SE_OBJ_L01]                      = { 1, 2, 159},
    [SEIDX_SE_WEAPON_SWITCH]                = { 1, 1,   3},
    [SEIDX_SE_PSY_ICEPILLAR01]              = { 1, 2,  26},
    [SEIDX_SE_PSY_PSYCOFALL01]              = { 1, 2,  29},
    [SEIDX_SE_PSY_PSYCOFALL01_GROUND]       = { 1, 2,  31},
    [SEIDX_SE_PSY_SWORDPIERCE01]            = { 1, 2,  32},
    [SEIDX_SE_PSY_SWORDPIERCE01_HIT]        = { 1, 2,  33},
    [SEIDX_SE_PSY_SHOURYUUKEN01]            = { 1, 2,  34},
    [SEIDX_SE_PSY_SHOURYUUKEN01_HIT]        = { 1, 2,  35},
    [SEIDX_SE_PSY_TELEPORT01_01]            = { 1, 2,  42},
    [SEIDX_SE_PSY_TELEPORT01_02]            = { 1, 2,  43},
    [SEIDX_SE_PSY_PSYCOTERRITORY01_01]      = { 1, 2,  44},
    [SEIDX_SE_PSY_PSYCOTERRITORY01_02]      = { 1, 2,  45},
    [SEIDX_SE_PSY_PSYCOTERRITORY01_HIT]     = { 1, 2,  46},
    [SEIDX_SE_PSY_OBJBOMB01_01]             = { 1, 2,  47},
    [SEIDX_SE_PSY_OBJBOMB01_01_CANCEL]      = { 1, 2,  48},
    [SEIDX_SE_PSY_OBJBOMB01_02]             = { 1, 2,  49},
    [SEIDX_SE_PSY_OBJBOMB01_03]             = { 1, 2,  50},
    [SEIDX_SE_PSY_OBJBOMB01_04]             = { 1, 2,  51},
    [SEIDX_SE_PSY_FIREBALL01_01]            = { 1, 2,  52},
    [SEIDX_SE_PSY_FIREBALL01_02]            = { 1, 2,  53},
    [SEIDX_SE_PSY_FIREBALL01_03]            = { 1, 2,  54},
    [SEIDX_SE_PSY_FIREBALL01_HIT]           = { 1, 2,  55},
    [SEIDX_SE_PSY_FIREBALL02_01]            = { 1, 2,  56},
    [SEIDX_SE_PSY_FIREBALL02_02]            = { 1, 2,  57},
    [SEIDX_SE_PSY_FIREBALL02_HIT]           = { 1, 2,  58},
    [SEIDX_SE_PSY_WATERBALL01_01]           = { 1, 2,  59},
    [SEIDX_SE_PSY_WATERBALL01_02]           = { 1, 2,  60},
    [SEIDX_SE_PSY_WATERBALL01_HIT]          = { 1, 2,  61},
    [SEIDX_SE_PSY_OPTICALHOLD01_01]         = { 1, 2,  62},
    [SEIDX_SE_PSY_OPTICALHOLD01_02]         = { 1, 2,  63},
    [SEIDX_SE_PSY_OPTICALHOLD01_HIT]        = { 1, 2,  64},
    [SEIDX_SE_PSY_FIREWORKS01_01]           = { 1, 2,  65},
    [SEIDX_SE_PSY_FIREWORKS01_01_CANCEL]    = { 1, 2,  66},
    [SEIDX_SE_PSY_FIREWORKS01_02]           = { 1, 2,  67},
    [SEIDX_SE_PSY_FIREWORKS01_03]           = { 1, 2,  68},
    [SEIDX_SE_PSY_FIREWORKS01_HIT]          = { 1, 2,  69},
    [SEIDX_SE_PSY_BOOMERANG01]              = { 1, 2,  70},
    [SEIDX_SE_PSY_BOOMERANG01_HIT]          = { 1, 2,  71},
    [SEIDX_SE_PSY_PSYCOTHUNDER01]           = { 1, 2,  72},
    [SEIDX_SE_PSY_STREETLIVE01]             = { 1, 2,  73},
    [SEIDX_SE_PSY_PSYCOKINESIS01]           = { 1, 2,  74},
    [SEIDX_SE_PSY_PSYCOKINESIS01_CANCEL]    = { 1, 2,  75},
    [SEIDX_SE_PSY_PSYCOKINESIS02]           = { 1, 2,  76},
    [SEIDX_SE_PSY_ROCKBIND01]               = { 1, 2,  80},
    [SEIDX_SE_PSY_ROCKBIND02]               = { 1, 2,  81},
    [SEIDX_SE_PSY_ROCKBIND03]               = { 1, 2,  82},
    [SEIDX_SE_PSY_ICEBIND01]                = { 1, 2,  83},
    [SEIDX_SE_PSY_ICEBIND02]                = { 1, 2,  84},
    [SEIDX_SE_PSY_ICEBIND03]                = { 1, 2,  85},
    [SEIDX_SE_PSY_VELOCITYATTACK01]         = { 1, 2,  86},
    [SEIDX_SE_PSY_VELOCITYATTACK_HIT]       = { 1, 2,  87},
    [SEIDX_SE_PSY_ROCKONTHUNDER_DRAG01]     = { 1, 2,  88},
    [SEIDX_SE_PSY_SYCOKINESIS_S]            = { 1, 2,  90},
    [SEIDX_SE_PSY_BURSTSHOT01]              = { 1, 2,  38},
    [SEIDX_SE_PSY_BURSTSHOT01_02]           = { 1, 2,  39},
    [SEIDX_SE_PSY_BURSTSHOT01_HIT]          = { 1, 2,  41},
    [SEIDX_SE_PSY_SYCOQUAKE01]              = { 1, 2,  91},
    [SEIDX_SE_PSY_STRAIGHTSHOT01]           = { 1, 2,  27},
    [SEIDX_SE_PSY_STRAIGHTSHOT01_HIT]       = { 1, 2,  28},
    [SEIDX_SE_PSY_BURSTSHOT01_03]           = { 1, 2,  40},
    [SEIDX_SE_BOSS_DYINGFX01]               = { 1, 2, 170},
    [SEIDX_SE_BOSS_DYINGFX02]               = { 1, 2, 171},
    [SEIDX_SE_BTLEFFECT_UG_SLASH_S]         = { 1, 2, 138},
    [SEIDX_SE_BTLEFFECT_UG_SLASH_L]         = { 1, 2, 139},
    [SEIDX_SE_BTLEFFECT_UG_STRIKE_S]        = { 1, 2, 140},
    [SEIDX_SE_BTLEFFECT_UG_STRIKE_L]        = { 1, 2, 141},
    [SEIDX_SE_BTLEFFECT_UG_POKE_S]          = { 1, 2, 142},
    [SEIDX_SE_BTLEFFECT_UG_POKE_L]          = { 1, 2, 143},
    [SEIDX_SE_BTLEFFECT_UG_ENEMY_S]         = { 1, 2, 144},
    [SEIDX_SE_BTLEFFECT_UG_ENEMY_L]         = { 1, 2, 145},
    [SEIDX_SE_BTLEFFECT_UG_BOMB_S]          = { 1, 2, 146},
    [SEIDX_SE_BTLEFFECT_UG_BOMB_L]          = { 1, 2, 147},
    [SEIDX_SE_BTLEFFECT_UG_LIGHT]           = { 1, 2, 148},
    [SEIDX_SE_BTLEFFECT_UG_ICE]             = { 1, 2, 149},
    [SEIDX_SE_BTLEFFECT_UG_WATER]           = { 1, 2, 150},
    [SEIDX_SE_BTLEFFECT_UG_FIRE]            = { 1, 2, 151},
    [SEIDX_SE_BTLEFFECT_UG_BLUEFIRE]        = { 1, 2, 152},
    [SEIDX_SE_BTLEFFECT_UG_DARK]            = { 1, 2, 153},
    [SEIDX_SE_BTLEFFECT_UG_THUNDER]         = { 1, 2, 154},
    [SEIDX_SE_BTLEFFECT_UG_BLACK]           = { 1, 2, 155},
    [SEIDX_BTL_RESULT_EVO_FLASH]            = { 1, 2, 165},
    [SEIDX_BTL_RESULT_EVO_LVUP]             = { 1, 2, 166},
    [SEIDX_SE_PARTNER_GUARD]                = { 1, 2,  24},
    [SEIDX_BTL_SYSTEM_FOOD]                 = { 1, 2, 169},
    [SEIDX_SE_PSY_PIRRAR_NOBIRU01_01]       = { 1, 2,  92},
    [SEIDX_SE_PSY_PIRRAR_TOBU01_01]         = { 1, 2,  93},
    [SEIDX_SE_PSY_TYPHOON_BLOW01_01]        = { 1, 2,  94},
    [SEIDX_SE_PSY_TYPHOON_BLOW01_HIT]       = { 1, 2,  95},
    [SEIDX_SE_PSY_BEAT_STAB01_01]           = { 1, 2,  96},
    [SEIDX_SE_PSY_DOWNSTAB_STAB01_01]       = { 1, 2,  97},
    [SEIDX_SE_PSY_DOWNSTAB_STAB01_02]       = { 1, 2,  98},
    [SEIDX_SE_PSY_PIERCESTAB_STAB01_01]     = { 1, 2,  99},
    [SEIDX_SE_PSY_ROLLINGCUT_CUT01_01]      = { 1, 2, 100},
    [SEIDX_SE_PSY_FIREHOLD_FIRE01_01]       = { 1, 2, 101},
    [SEIDX_SE_PSY_ICEHOLD_BOOT01_01]        = { 1, 2, 103},
    [SEIDX_SE_PSY_ICEHOLD_HOLD01_01]        = { 1, 2, 104},
    [SEIDX_SE_PSY_BLACKHALL_HALL01_01]      = { 1, 2, 105},
    [SEIDX_SE_PSY_DARKSEALD_BOOT01_01]      = { 1, 2, 106},
    [SEIDX_SE_PSY_DARKSEALD_DARK01_01]      = { 1, 2, 107},
    [SEIDX_SE_PSY_PSYCOBOMB_BOMB01_01]      = { 1, 2, 108},
    [SEIDX_SE_PSY_PSYCOBOMB_BOMB01_02]      = { 1, 2, 109},
    [SEIDX_SE_PSY_PSYCOBOMB_BOMB01_03]      = { 1, 2, 110},
    [SEIDX_SE_PSY_EGENERATE_BOOT01_01]      = { 1, 2, 115},
    [SEIDX_SE_PSY_HVSWORD_SWISH01_01]       = { 1, 2, 112},
    [SEIDX_SE_PSY_BADGE_PUSH]               = { 1, 2, 130},
    [SEIDX_SE_PSY_PSYCOKINESIS03_01]        = { 1, 2,  77},
    [SEIDX_SE_PSY_PSYCOKINESIS03_02]        = { 1, 2,  78},
    [SEIDX_SE_PSY_PSYCOKINESIS03_03]        = { 1, 2,  79},
    [SEIDX_SE_PSY_HADO_01_01]               = { 1, 2, 117},
    [SEIDX_SE_PSY_HADO_01_02]               = { 1, 2, 118},
    [SEIDX_SE_PSY_RHYME_FLY01_01]           = { 1, 2, 119},
    [SEIDX_SE_PSY_RHYME_FLY01_02]           = { 1, 2, 120},
    [SEIDX_SE_PSY_RHYME_FLY01_03]           = { 1, 2, 121},
    [SEIDX_SE_PSY_STRAIGHTSHOT02_01]        = { 1, 2, 123},
    [SEIDX_SE_PSY_STRAIGHTSHOT02_02]        = { 1, 2, 124},
    [SEIDX_SE_PSY_STRAIGHTSHOT03]           = { 1, 2, 125},
    [SEIDX_SE_PSY_STRAIGHTSHOT04]           = { 1, 2, 126},
    [SEIDX_SE_PSY_STRAIGHTSHOT05]           = { 1, 2, 127},
    [SEIDX_SE_PSY_STRAIGHTSHOT06]           = { 1, 2, 128},
    [SEIDX_SE_PSY_STRAIGHTSHOT07]           = { 1, 2, 129},
    [SEIDX_SE_PSY_PSYCOFALL02]              = { 1, 2,  30},
    [SEIDX_SE_PSY_FIREHOLD_FIRE01_02]       = { 1, 2, 102},
    [SEIDX_SE_PSY_PSYCOBOMB_BOMB01_HIT]     = { 1, 2, 111},
    [SEIDX_SE_PSY_EGENERATE_SHOT01_01]      = { 1, 2, 116},
    [SEIDX_SE_PSY_RHYME_FLY01_HIT]          = { 1, 2, 122},
    [SEIDX_SE_PSY_WATERBARRIER_BOOT01]      = { 1, 2, 131},
    [SEIDX_SE_PSY_WATERBARRIER_FX01]        = { 1, 2, 132},
    [SEIDX_SE_PSY_FIREBARRIER_BOOT01]       = { 1, 2, 133},
    [SEIDX_SE_PSY_FIREBARRIER_FX01]         = { 1, 2, 134},
    [SEIDX_SE_PSY_BADGEBEAM01]              = { 1, 2, 135},
    [SEIDX_SE_PSY_HVSWORD_TAME01_01]        = { 1, 2, 113},
    [SEIDX_SE_PSY_HVSWORD_TAME01_02]        = { 1, 2, 114},
    [SEIDX_SE_RENSEN_WHITEOUT]              = { 1, 2,  25},
    [SEIDX_SE_SCANS_OPEN]                   = { 2, 1,   0},
    [SEIDX_SE_SCANS_CLOSE]                  = { 2, 1,   1},
    [SEIDX_SE_SCANL_OPEN]                   = { 2, 1,   2},
    [SEIDX_SE_SCANL_CLOSE]                  = { 2, 1,   3},
    [SEIDX_SE_SCANR_OPEN]                   = { 2, 1,   4},
    [SEIDX_SE_SCANR_HIT]                    = { 2, 1,   5},
    [SEIDX_SE_SCAN_STOP]                    = { 2, 1,   6},
    [SEIDX_SE_DIALOG_CUTIN]                 = { 2, 1,   7},
    [SEIDX_SE_DIALOG_BOX]                   = { 2, 2,   8},
    [SEIDX_SE_DIALOG_BOXL]                  = { 2, 1,   9},
    [SEIDX_SE_DIALOG_NEXT]                  = { 2, 1,  10},
    [SEIDX_SE_DIALOG_SIGN]                  = { 2, 1,  11},
    [SEIDX_SE_KEYWORD_SWITCH]               = { 2, 1,  12},
    [SEIDX_SE_ITEM_TWINKLE_LOOP]            = { 2, 1,  13},
    [SEIDX_SE_ITEM_TWINKLE_STOP]            = { 2, 1,  14},
    [SEIDX_SE_HACHIKOU_TOUCH]               = { 2, 2,  15},
    [SEIDX_SE_MAPJUMP_GUARD]                = { 2, 2,  16},
    [SEIDX_SE_GET_ITEM]                     = { 2, 1,  17},
    [SEIDX_SE_GET_KEYWORD]                  = { 2, 1,  18},
    [SEIDX_FD_PARASITE_BOMB]                = { 2, 1,  20},
    [SEIDX_FD_GAME_START]                   = { 2, 1,  21},
    [SEIDX_FD_FLASH]                        = { 2, 1,  22},
    [SEIDX_BG_HWV_IMD]                      = { 2, 1,  23},
    [SEIDX_BG_A109_IMD]                     = { 2, 1,  24},
    [SEIDX_BG_SPAIN_IMD73]                  = { 2, 1,  25},
    [SEIDX_EV_SE_MAIL]                      = { 2, 1,  43},
    [SEIDX_EV_SE_TIMER_FLASH]               = { 2, 1,  44},
    [SEIDX_EV_SE_TIMER]                     = { 2, 1,  45},
    [SEIDX_EV_SE_ENE_APPEAR]                = { 2, 1,  46},
    [SEIDX_EV_SE_MAIL_ERASE]                = { 2, 1,  50},
    [SEIDX_EV_SE_BARRIER_HIT]               = { 2, 1,  51},
    [SEIDX_EV_SE_TIMER_DISAPPEAR]           = { 2, 1,  52},
    [SEIDX_EV_SE_TRAINBG01]                 = { 2, 1,  53},
    [SEIDX_EV_SE_TRAINBG02]                 = { 2, 1,  54},
    [SEIDX_EV_SE_NOISE_DISAPPEAR]           = { 2, 1,  55},
    [SEIDX_EV_SE_NOISE_APPROACH_LOOPED]     = { 2, 1,  56},
    [SEIDX_EV_SE_TIMER_LOOPED]              = { 2, 1,  57},
    [SEIDX_EV_SE_MAIL_OTHERS]               = { 2, 1,  58},
    [SEIDX_EV_SE_LIME_DISAPPEAR]            = { 2, 1,  59},
    [SEIDX_EV_SE_TEL_RING_LOOPED]           = { 2, 1,  60},
    [SEIDX_EV_SE_TEL_RING_STOP]             = { 2, 1,  61},
    [SEIDX_EV_SE_LIGHTNNING]                = { 2, 1,  62},
    [SEIDX_EV_SE_KEY_GET]                   = { 2, 1,  63},
    [SEIDX_EV_SE_MAINPOWER01]               = { 2, 1,  65},
    [SEIDX_EV_SE_MAINPOWER02]               = { 2, 1,  66},
    [SEIDX_EV_SE_CHEER]                     = { 2, 1,  67},
    [SEIDX_EV_SE_FOOTSTEPS]                 = { 2, 1,  68},
    [SEIDX_EV_SE_LOOP_STOP]                 = { 2, 1,  69},
    [SEIDX_EV_SE_BADGE]                     = { 2, 1,  42},
    [SEIDX_EV_SE_BGNOISE01]                 = { 2, 1,  70},
    [SEIDX_EV_SE_BGNOISE02]                 = { 2, 1,  71},
    [SEIDX_EV_SE_BARRIER_CANCEL]            = { 2, 1,  72},
    [SEIDX_EV_SE_MAIL_KEYWORD]              = { 2, 1,  73},
    [SEIDX_EV_SE_EXCLAMATION]               = { 2, 1,  74},
    [SEIDX_EV_SE_SHUTTER]                   = { 2, 1,  75},
    [SEIDX_EV_SE_DETECTION_ON]              = { 2, 1,  76},
    [SEIDX_EV_SE_DETECTION_LOW]             = { 2, 1,  77},
    [SEIDX_EV_SE_DETECTION_HIGH]            = { 2, 1,  78},
    [SEIDX_EV_SE_HEADACHE]                  = { 2, 1,  79},
    [SEIDX_EV_SE_AGREEMENT]                 = { 2, 1,  80},
    [SEIDX_EV_SE_SHIKI_WARP]                = { 2, 1,  81},
    [SEIDX_EV_SE_BATTLE_ALLARM]             = { 2, 1,  82},
    [SEIDX_EV_SE_BOSSNOISE_DIAAPPEAR]       = { 2, 1,  83},
    [SEIDX_EV_SE_EVPRE_EXPL]                = { 2, 1,  84},
    [SEIDX_EV_SE_EV_EXPL]                   = { 2, 1,  85},
    [SEIDX_EV_SE_ENE_APPEAR_SP]             = { 2, 1,  86},
    [SEIDX_EV_SE_NPC_HIT]                   = { 2, 1,  87},
    [SEIDX_EV_SE_PENDANT]                   = { 2, 1,  88},
    [SEIDX_EV_SE_ENTRYFEE]                  = { 2, 1,  89},
    [SEIDX_EV_SE_CHOKER]                    = { 2, 1,  90},
    [SEIDX_EV_SE_NEGATIVE_PEOPLE]           = { 2, 1,  91},
    [SEIDX_EV_SE_GRA082]                    = { 2, 1,  92},
    [SEIDX_EV_SE_CELL_CALL]                 = { 2, 1,  93},
    [SEIDX_EV_SE_BARRIAR_BREAK]             = { 2, 1,  94},
    [SEIDX_EV_SE_BRAINWASH]                 = { 2, 1,  95},
    [SEIDX_EV_SE_BADGE_REDSKULL]            = { 2, 1,  96},
    [SEIDX_BG_CITY_AMBIS]                   = { 2, 1,  26},
    [SEIDX_BG_CITY_AMBIM]                   = { 2, 1,  27},
    [SEIDX_BG_CITY_AMBIL]                   = { 2, 1,  28},
    [SEIDX_BG_CITY_TRAIN]                   = { 2, 1,  29},
    [SEIDX_BG_CITY_TRAIN_EA001RTOL]         = { 2, 1,  30},
    [SEIDX_BG_CITY_TRAIN_EA001LTOR]         = { 2, 1,  31},
    [SEIDX_BG_CITY_TRAIN_NO010RTOL]         = { 2, 1,  32},
    [SEIDX_BG_CITY_TRAIN_NO010LTOR]         = { 2, 1,  33},
    [SEIDX_BG_CITY_CARPASS_SLOW]            = { 2, 2,  34},
    [SEIDX_BG_CITY_CARPASS_FAST]            = { 2, 2,  35},
    [SEIDX_BG_CITY_CAR_SLOW]                = { 2, 3,  41},
    [SEIDX_BG_CITY_WATER_SEWER]             = { 2, 3,  36},
    [SEIDX_BG_CITY_WATER_ROOM]              = { 2, 1,  37},
    [SEIDX_SN_SE_NZSYMBOL_APPEAR]           = { 2, 2, 107},
    [SEIDX_SN_SE_NZTRIGER_TOUCH]            = { 2, 2, 109},
    [SEIDX_SN_SE_NZSYMBOL_ACTIVETOUCH]      = { 2, 2, 110},
    [SEIDX_SN_SE_NZ_CHAIN]                  = { 2, 2, 111},
    [SEIDX_SN_SE_NZ_LUCK_RISE]              = { 2, 1, 112},
    [SEIDX_MENU_MENTER]                     = { 2, 1, 130},
    [SEIDX_MENU_MEXIT]                      = { 2, 1, 131},
    [SEIDX_MENU_MSCRATCH]                   = { 2, 1, 132},
    [SEIDX_MENU_MSYSTEM_SCROLL]             = { 2, 1, 133},
    [SEIDX_MENU_MSYSTEM_CURSOR]             = { 2, 1, 134},
    [SEIDX_MENU_MSYSTEM_RETURN]             = { 2, 1, 135},
    [SEIDX_MENU_MSYSTEM_EXECUTE]            = { 2, 1, 136},
    [SEIDX_EV_SE_WHITEOUTS]                 = { 2, 2,  47},
    [SEIDX_EV_SE_WHITEOUTM]                 = { 2, 2,  48},
    [SEIDX_EV_SE_WHITEOUTL]                 = { 2, 2,  49},
    [SEIDX_EV_SE_SELECT_APPEAR]             = { 2, 2,  64},
    [SEIDX_DEV_SE_SCANBADGE_APPEAR01]       = { 2, 1, 117},
    [SEIDX_DEV_SE_SCANBADGE_APPEAR02]       = { 2, 1, 118},
    [SEIDX_DEV_SE_SCANBADGE_SUSTEN]         = { 2, 1, 119},
    [SEIDX_DEV_SE_SCANBADGE_SUSTEN_TOUCH]   = { 2, 1, 120},
    [SEIDX_BG_CITY_ELE_ARRIVALSIGN]         = { 2, 2,  38},
    [SEIDX_BG_CITY_ELE_OPEN]                = { 2, 2,  39},
    [SEIDX_BG_CITY_ELE_CLOSE]               = { 2, 2,  40},
    [SEIDX_MENU_MSYSTEM_CLICK01]            = { 2, 2, 137},
    [SEIDX_MENU_MSYSTEM_CLICK02]            = { 2, 2, 138},
    [SEIDX_DEV_SE_SCANBADGE_TOUCH]          = { 2, 2, 121},
    [SEIDX_DEV_SE_SURIKOMIBADGE_APPEAR]     = { 2, 2, 122},
    [SEIDX_DEV_SE_SURIKOMIBADGE_TOUCH]      = { 2, 2, 123},
    [SEIDX_DEV_SE_SURIKOMIBADGE_CURSOR]     = { 2, 2, 124},
    [SEIDX_DEV_SE_SURIKOMIBADGE_EXECUTE]    = { 2, 2, 125},
    [SEIDX_DEV_SE_SURIKOMIBADGE_COMPLETE]   = { 2, 2, 126},
    [SEIDX_SE_JYOUKYUU01_DOOR]              = { 2, 2,  19},
    [SEIDX_SG_SHINIGAMISAN_TOUCH]           = { 2, 2, 127},
    [SEIDX_SG_SHINIGAMISAN_RELEASE]         = { 2, 2, 128},
    [SEIDX_SG_SHINIGAMISAN_KETTEI]          = { 2, 2, 129},
    [SEIDX_EV_SE_RESERVE01]                 = { 2, 2,  97},
    [SEIDX_EV_SE_RESERVE02]                 = { 2, 2,  98},
    [SEIDX_EV_SE_RESERVE03]                 = { 2, 2,  99},
    [SEIDX_EV_SE_RESERVE04]                 = { 2, 2, 100},
    [SEIDX_EV_SE_RESERVE05]                 = { 2, 2, 101},
    [SEIDX_EV_SE_RESERVE06]                 = { 2, 2, 102},
    [SEIDX_EV_SE_RESERVE07]                 = { 2, 2, 103},
    [SEIDX_EV_SE_RESERVE08]                 = { 2, 2, 104},
    [SEIDX_EV_SE_RESERVE09]                 = { 2, 2, 105},
    [SEIDX_EV_SE_RESERVE10]                 = { 2, 2, 106},
    [SEIDX_MENU_SHOP_ABILITY]               = { 2, 2, 139},
    [SEIDX_MENU_SHOP_LVUP]                  = { 2, 2, 140},
    [SEIDX_MENU_SAVE]                       = { 2, 2, 141},
    [SEIDX_MENU_MSYSTEM_KINSHI]             = { 2, 2, 142},
    [SEIDX_MENU_MSYSTEM_STOCK_MASTER_IN]    = { 2, 2, 143},
    [SEIDX_SN_SE_NZSYMBOLBUTA]              = { 2, 2, 115},
    [SEIDX_SN_SE_NZSYMBOLBUTA_APPEAR]       = { 2, 2, 116},
    [SEIDX_SE_BOY_SWISHHIT]                 = { 3, 2,   0},
    [SEIDX_SE_BOY_SWISHA]                   = { 3, 2,   1},
    [SEIDX_SE_BOY_SWISHB]                   = { 3, 2,   2},
    [SEIDX_SE_BOY_SWISHHIT2]                = { 3, 2,   3},
    [SEIDX_SE_BOY_FIRES]                    = { 3, 2,   4},
    [SEIDX_SE_BOY_FIREE]                    = { 3, 2,   5},
    [SEIDX_SE_BOY_THUNDER]                  = { 3, 2,   6},
    [SEIDX_SE_BOY_THUNDER_CURSOR]           = { 3, 2,   7},
    [SEIDX_SE_BOY_DART]                     = { 3, 2,   8},
    [SEIDX_SE_BOY_RECOVER_DRINK]            = { 3, 2,   9},
    [SEIDX_SE_BOY_LEVELUP]                  = { 3, 1,  10},
    [SEIDX_SE_BOY_FLOAT]                    = { 3, 2,  11},
    [SEIDX_SE_GIRL_DART_THROW]              = { 4, 2,   1},
    [SEIDX_SE_GIRL_DART_HIT]                = { 4, 2,   2},
    [SEIDX_SE_GIRL_DART_HIT2]               = { 4, 2,   3},
    [SEIDX_SE_GIRL_DART_CURSOR01]           = { 1, 1, 172},
    [SEIDX_SE_GIRL_DART_CURSOR02]           = { 1, 1, 173},
    [SEIDX_SE_GIRL_ESP_FULL]                = { 1, 1, 174},
    [SEIDX_SE_GIRL_BEAR_ATTACK]             = { 4, 2,   4},
    [SEIDX_SE_GIRL_BEAR_ATTACKSP]           = { 4, 2,   5},
    [SEIDX_SE_GIRL_SP_LV2_01]               = { 4, 2,   8},
    [SEIDX_SE_GIRL_SP_LV2_02]               = { 4, 1,   9},
    [SEIDX_SE_GIRL_SP_LV3_01]               = { 4, 1,  10},
    [SEIDX_SE_GIRL_SP_LV3_02]               = { 4, 2,  11},
    [SEIDX_SE_GIRL_SP_LV3_03]               = { 4, 1,  12},
    [SEIDX_SE_GIRL_SP_LV3_04]               = { 4, 1,  13},
    [SEIDX_SE_GIRL_SP_LV3_05]               = { 4, 2,  14},
    [SEIDX_SE_GIRL_SP_LV3_06]               = { 4, 1,  15},
    [SEIDX_SE_GIRL_AIRATTACK]               = { 4, 2,   6},
    [SEIDX_SE_GIRL_AIRATTACK_HIT]           = { 4, 2,   7},
    [SEIDX_SE_GIRL_AYATSU_TELEPORT_UP]      = { 4, 2,  16},
    [SEIDX_SE_GIRL_AYATSU_TELEPORT_DOWN]    = { 4, 2,  17},
    [SEIDX_SE_GIRL_APPEAR]                  = { 4, 2,   0},
    [SEIDX_SE_GIRL_AYATSU_BLACKSHADOW]      = { 4, 2,  18},
    [SEIDX_SE_JOSHUA_BEAM]                  = { 5, 2,   0},
    [SEIDX_SE_JOSHUA_BEAM_ANGEL]            = { 5, 2,   1},
    [SEIDX_SE_JOSHUA_BEAM_SP]               = { 5, 1,   2},
    [SEIDX_SE_JOSHUA_OBJ_FALL]              = { 5, 2,   3},
    [SEIDX_SE_JOSHUA_SWISH]                 = { 5, 2,   4},
    [SEIDX_SE_JOSHUA_TELEPORT_UP]           = { 5, 2,   5},
    [SEIDX_SE_JOSHUA_TELEPORT_DOWN]         = { 5, 2,   6},
    [SEIDX_SE_JOSHUA_SP_COMMON]             = { 5, 1,   7},
    [SEIDX_SE_JOSHUA_SP_LV2_01]             = { 5, 1,   9},
    [SEIDX_SE_JOSHUA_SP_LV2_02]             = { 5, 2,  10},
    [SEIDX_SE_JOSHUA_SP_LV3_01]             = { 5, 1,  11},
    [SEIDX_SE_JOSHUA_SP_LV3_02]             = { 5, 2,  12},
    [SEIDX_SE_JOSHUA_SP_LV3_03]             = { 5, 2,  13},
    [SEIDX_SE_JOSHUA_SP_LV1_01]             = { 5, 2,   8},
    [SEIDX_SE_JOSHUA_GEKISHA]               = { 5, 2,  14},
    [SEIDX_SE_BEAT_SP_LV3_01]               = { 6, 1,   0},
    [SEIDX_SE_BEAT_SP_LV3_02]               = { 6, 1,   1},
    [SEIDX_SE_BEAT_SP_LV3_03]               = { 6, 1,   2},
    [SEIDX_SE_BEAT_SP_LV3_HIT]              = { 6, 2,   3},
    [SEIDX_SE_BEAT_EFFECT_ATK0]             = { 6, 2,   6},
    [SEIDX_SE_BEAT_EFFECT_ATK1]             = { 6, 2,   7},
    [SEIDX_SE_BEAT_EFFECT_ATK2]             = { 6, 2,   8},
    [SEIDX_SE_BEAT_EFFECT_ATK3]             = { 6, 2,   9},
    [SEIDX_SE_BEAT_SP_LV2_01]               = { 6, 2,   4},
    [SEIDX_SE_BEAT_SP_LV2_HIT]              = { 6, 2,   5},
    [SEIDX_SE_BEAT_SKATE]                   = { 6, 2,  10},
    [SEIDX_SE_FROG_APPEAR]                  = { 7, 2,   0},
    [SEIDX_SE_FROG_JUMPS]                   = { 7, 2,   1},
    [SEIDX_SE_FROG_JUMPL]                   = { 7, 2,   2},
    [SEIDX_SE_FROG_JUMPHIT]                 = { 7, 2,   3},
    [SEIDX_SE_FROG_JUMPKICK]                = { 7, 2,   4},
    [SEIDX_SE_FROG_LAND]                    = { 7, 2,   5},
    [SEIDX_SE_FROG_VOC_ATTACK]              = { 7, 2,   6},
    [SEIDX_SE_FROG_VOC_DAMAGE]              = { 7, 2,   7},
    [SEIDX_SE_FROG_VOC_DYING]               = { 7, 2,   8},
    [SEIDX_SE_FROG_VOC_IDLE]                = { 7, 2,   9},
    [SEIDX_SE_FROG_BABBLE]                  = { 7, 2,  10},
    [SEIDX_SE_OTAMA_REDEYE]                 = { 7, 2,  11},
    [SEIDX_SE_OTAMA_JUMP01]                 = { 7, 2,  12},
    [SEIDX_SE_OTAMA_JUMP02]                 = { 7, 2,  13},
    [SEIDX_SE_OTAMA_ROLLINGDAMAGE]          = { 7, 2,  14},
    [SEIDX_SE_OTAMA_ROLLINGAROUND]          = { 7, 2,  15},
    [SEIDX_SE_OTAMA_VOC_DYING]              = { 7, 2,  16},
    [SEIDX_SE_WOLF_APPEAR]                  = { 8, 2,   0},
    [SEIDX_SE_WOLF_TRANSFER]                = { 8, 2,   1},
    [SEIDX_SE_WOLF_FOOT]                    = { 8, 2,   2},
    [SEIDX_SE_WOLF_TAIL]                    = { 8, 2,   3},
    [SEIDX_SE_WOLF_TRANFER_HIT]             = { 8, 2,   4},
    [SEIDX_SE_WOLF_JUMP_HIT]                = { 8, 2,   5},
    [SEIDX_SE_WOLF_VOC_ATTACK]              = { 8, 2,   6},
    [SEIDX_SE_WOLF_VOC_DAMAGE]              = { 8, 2,   7},
    [SEIDX_SE_WOLF_VOC_DYING]               = { 8, 2,   8},
    [SEIDX_SE_BEAR_APPEAR]                  = { 9, 2,   0},
    [SEIDX_SE_BEAR_ATTACK]                  = { 9, 2,   1},
    [SEIDX_SE_BEAR_ATTACKSP]                = { 9, 2,   2},
    [SEIDX_SE_BEAR_ATTACKHIT]               = { 9, 2,   3},
    [SEIDX_SE_BEAR_VOC_ATTACK]              = { 9, 2,   4},
    [SEIDX_SE_BEAR_VOC_DAMAGE]              = { 9, 2,   5},
    [SEIDX_SE_BEAR_VOC_DYING]               = { 9, 2,   6},
    [SEIDX_SE_BEAR_PREATTACKNAIL]           = { 9, 2,   7},
    [SEIDX_SE_BEAR_PREATTACKJUMP]           = { 9, 2,   8},
    [SEIDX_SE_BEAR_VOC_SHOUT]               = { 9, 2,   9},
    [SEIDX_SE_SBAT_SPARK]                   = {10, 2,   0},
    [SEIDX_SE_SBAT_VOC_SLOWATTACK]          = {10, 2,   1},
    [SEIDX_SE_SBAT_VOC_FASTATTACK]          = {10, 2,   2},
    [SEIDX_SE_SBAT_HIT]                     = {10, 2,   3},
    [SEIDX_SE_SBAT_VOC_DAMAGE]              = {10, 2,   4},
    [SEIDX_SE_SBAT_VOC_DYING]               = {10, 2,   5},
    [SEIDX_SE_SBAT_ROLLINGATTACK01]         = {10, 2,   6},
    [SEIDX_SE_SBAT_ROLLINGATTACK02]         = {10, 2,   7},
    [SEIDX_SE_SBAT_FIRSTAPPEAR]             = {10, 1,   8},
    [SEIDX_SE_SBAT_APPEAR]                  = {10, 1,   9},
    [SEIDX_SE_SBAT_APPEARALONE]             = {10, 2,  10},
    [SEIDX_SE_SBAT_SPOTLIGHT]               = {10, 2,  11},
    [SEIDX_SE_SBAT_APPEAR02]                = {10, 2,  12},
    [SEIDX_SE_LBAT_FLAP]                    = {11, 2,   0},
    [SEIDX_SE_LBAT_FLAP_SMALL]              = {11, 2,   1},
    [SEIDX_SE_LBAT_FLAP_LARGE]              = {11, 2,   2},
    [SEIDX_SE_LBAT_FLAP_LARGE_HIT]          = {11, 2,   3},
    [SEIDX_SE_LBAT_BEAM]                    = {11, 2,   4},
    [SEIDX_SE_LBAT_HIT]                     = {11, 2,   5},
    [SEIDX_SE_LBAT_VOC_ATTACK]              = {11, 2,   6},
    [SEIDX_SE_LBAT_VOC_DAMAGE]              = {11, 2,   7},
    [SEIDX_SE_LBAT_VOC_DYING]               = {11, 2,   8},
    [SEIDX_SE_LBAT_UPPER]                   = {11, 2,   9},
    [SEIDX_SE_LBAT_STRECHFX]                = {11, 2,  10},
    [SEIDX_SE_LBAT_FLYINGATTACK]            = {11, 2,  11},
    [SEIDX_SE_LBAT_CROSSFLAP]               = {11, 2,  12},
    [SEIDX_SE_LBAT_CROSSINITIAL]            = {11, 2,  13},
    [SEIDX_SE_LBAT_SP]                      = {11, 1,  14},
    [SEIDX_SE_LBAT_SFLYING01]               = {11, 2,  15},
    [SEIDX_SE_LBAT_SFLYING02]               = {11, 2,  16},
    [SEIDX_SE_LBAT_HANG]                    = {11, 2,  17},
    [SEIDX_SE_LBAT_DYINGFX01]               = {11, 2,  18},
    [SEIDX_SE_LBAT_DYINGFX02]               = {11, 2,  19},
    [SEIDX_SE_006_APPEAR]                   = {12, 2,   0},
    [SEIDX_SE_006_VOC_DAMAGE]               = {12, 2,   1},
    [SEIDX_SE_006_VOC_DYING]                = {12, 2,   2},
    [SEIDX_SE_006_VOC_BITE]                 = {12, 2,   3},
    [SEIDX_SE_006_BITE]                     = {12, 2,   4},
    [SEIDX_SE_006_SPLUSH_SP]                = {12, 2,   5},
    [SEIDX_SE_006_SPLUSH]                   = {12, 2,   6},
    [SEIDX_SE_006_WATER_SIGN]               = {12, 2,   7},
    [SEIDX_SE_006_WATER_MOVES]              = {12, 2,   8},
    [SEIDX_SE_006_WATER_MOVEL]              = {12, 2,   9},
    [SEIDX_SE_006_WATER_SWIRL]              = {12, 2,  10},
    [SEIDX_SE_006_WATER_IN]                 = {12, 2,  11},
    [SEIDX_SE_010_APPEAR]                   = {13, 2,   0},
    [SEIDX_SE_010_VOC_ATTACK]               = {13, 2,   1},
    [SEIDX_SE_010_VOC_DAMAGE]               = {13, 2,   2},
    [SEIDX_SE_010_VOC_DYING]                = {13, 2,   3},
    [SEIDX_SE_010_FOOTSTEP]                 = {13, 2,   4},
    [SEIDX_SE_010_TAILATTACK]               = {13, 2,   5},
    [SEIDX_SE_010_TAILATTACK_HIT]           = {13, 2,   6},
    [SEIDX_SE_010_BUBBLEATTACK]             = {13, 2,   7},
    [SEIDX_SE_010_BUBBLEATTACK_HIT]         = {13, 2,   8},
    [SEIDX_SE_010_FIREATTACK]               = {13, 2,   9},
    [SEIDX_SE_010_FIREATTACK_HIT]           = {13, 2,  10},
    [SEIDX_SE_010_LAZERATTACK]              = {13, 2,  12},
    [SEIDX_SE_010_SPIRALATTACK]             = {13, 2,  13},
    [SEIDX_SE_010_TATOO_KIRI]               = {13, 2,  14},
    [SEIDX_SE_010_TATOO_TOBASHI01]          = {13, 2,  15},
    [SEIDX_SE_010_TATOO_TOBASHI02]          = {13, 2,  16},
    [SEIDX_SE_010_TOSSHIN_KIDOU]            = {13, 2,  17},
    [SEIDX_SE_010_TOSSHIN_TOBU]             = {13, 2,  18},
    [SEIDX_SE_010_TOSSHIN_IDOU]             = {13, 2,  19},
    [SEIDX_SE_010_LAZERATTACK_TAME]         = {13, 2,  11},
    [SEIDX_SE_011_APPEAR]                   = {14, 2,   0},
    [SEIDX_SE_011_VOC_DAMAGE]               = {14, 2,   2},
    [SEIDX_SE_011_VOC_DYING]                = {14, 2,   3},
    [SEIDX_SE_011_IDLE]                     = {14, 2,   4},
    [SEIDX_SE_011_MOVE]                     = {14, 2,   5},
    [SEIDX_SE_011_FOOT]                     = {14, 2,   7},
    [SEIDX_SE_011_WING]                     = {14, 2,   9},
    [SEIDX_SE_011_MOVE_HIT]                 = {14, 2,   6},
    [SEIDX_SE_011_FOOT_HIT]                 = {14, 2,   8},
    [SEIDX_SE_011_WING_HIT]                 = {14, 2,  10},
    [SEIDX_SE_011_BADGE_GET]                = {14, 2,  11},
    [SEIDX_SE_011_OBJ_FALL]                 = {14, 2,  12},
    [SEIDX_SE_011B_SP01]                    = {15, 2,   0},
    [SEIDX_SE_011B_OBJ_CATCH]               = {15, 2,   1},
    [SEIDX_SE_011B_OBJ_FALL]                = {15, 2,   2},
    [SEIDX_SE_011B_OBJ_GROUND]              = {15, 2,   3},
    [SEIDX_SE_012_APPEAR]                   = {16, 2,   0},
    [SEIDX_SE_012_VOC_DAMAGE]               = {16, 2,   2},
    [SEIDX_SE_012_VOC_DYING]                = {16, 2,   3},
    [SEIDX_SE_012_IDLESTART]                = {16, 2,   4},
    [SEIDX_SE_012_IDLEEND]                  = {16, 2,   5},
    [SEIDX_SE_012_ATTACK00]                 = {16, 2,   6},
    [SEIDX_SE_012_ATTACK00HIT]              = {16, 2,   8},
    [SEIDX_SE_012_ATTACK01]                 = {16, 2,   9},
    [SEIDX_SE_012_ATTACK01HIT]              = {16, 2,  10},
    [SEIDX_SE_012_MOVESTART]                = {16, 2,  11},
    [SEIDX_SE_012_MOVEEND]                  = {16, 2,  12},
    [SEIDX_SE_012_ATTACK00_01]              = {16, 2,   7},
    [SEIDX_SE_012_TORNADE_START]            = {16, 2,  13},
    [SEIDX_SE_012_TORNADE_END]              = {16, 2,  14},
    [SEIDX_SE_013_APPEAR]                   = {17, 2,   0},
    [SEIDX_SE_013_VOC_ATTACK]               = {17, 2,   1},
    [SEIDX_SE_013_VOC_DAMAGE]               = {17, 2,   2},
    [SEIDX_SE_013_VOC_DYING]                = {17, 2,   3},
    [SEIDX_SE_013_NEEDLEFX]                 = {17, 2,   4},
    [SEIDX_SE_013_NEEDLEHIT]                = {17, 2,   5},
    [SEIDX_SE_013_BOMB_OUT]                 = {17, 2,   6},
    [SEIDX_SE_013_BOMB_DROP]                = {17, 2,   7},
    [SEIDX_SE_013_BOMB_STICK]               = {17, 2,   8},
    [SEIDX_SE_013_BOMB_TARGETS]             = {17, 2,   9},
    [SEIDX_SE_013_BOMB_TARGETM]             = {17, 2,  10},
    [SEIDX_SE_013_BOMB_TARGETL]             = {17, 2,  11},
    [SEIDX_SE_013_BOMB_TIMER01]             = {17, 2,  12},
    [SEIDX_SE_013_BOMB_TIMER02]             = {17, 2,  13},
    [SEIDX_SE_013_BOMB_EXPS]                = {17, 2,  14},
    [SEIDX_SE_013_BOMB_EXPM]                = {17, 2,  15},
    [SEIDX_SE_013_BOMB_EXPL]                = {17, 2,  16},
    [SEIDX_SE_014_APPEAR]                   = {18, 2,   0},
    [SEIDX_SE_014_VOC_DAMAGE]               = {18, 2,   2},
    [SEIDX_SE_014_VOC_DYING]                = {18, 2,   3},
    [SEIDX_SE_014_FOOTSTEP]                 = {18, 2,   4},
    [SEIDX_SE_014_HORNATTACK]               = {18, 2,   5},
    [SEIDX_SE_014_HORNATTACK_HIT]           = {18, 2,   6},
    [SEIDX_SE_014_TATAKITSUKE_SWISH]        = {18, 2,   7},
    [SEIDX_SE_014_TATAKITSUKE_HIT]          = {18, 2,   8},
    [SEIDX_SE_014_TATAKITSUKE_HITSP]        = {18, 2,   9},
    [SEIDX_SE_014_GUARD]                    = {18, 2,  10},
    [SEIDX_SE_015_APPEAR]                   = {19, 2,   0},
    [SEIDX_SE_015_VOC_ATTACK]               = {19, 2,   1},
    [SEIDX_SE_015_VOC_DAMAGE]               = {19, 2,   2},
    [SEIDX_SE_015_VOC_DYING]                = {19, 2,   3},
    [SEIDX_SE_015_FOOTSTEP]                 = {19, 2,   4},
    [SEIDX_SE_015_NOSEATTACK]               = {19, 2,   5},
    [SEIDX_SE_015_NOSEATTACK_HIT]           = {19, 2,   6},
    [SEIDX_SE_015_FOOTSTAMP01]              = {19, 2,   7},
    [SEIDX_SE_015_FOOTSTAMP02]              = {19, 2,   8},
    [SEIDX_SE_015_FOOTSTAMP_HIT]            = {19, 2,   9},
    [SEIDX_SE_019_APPEAR]                   = {20, 2,   0},
    [SEIDX_SE_019_VOC_DAMAGE]               = {20, 2,   2},
    [SEIDX_SE_019_VOC_DYING]                = {20, 2,   3},
    [SEIDX_SE_019_TENTCLE_OPEN_START]       = {20, 2,   4},
    [SEIDX_SE_019_TENTCLE_OPEN_DECAY]       = {20, 2,   5},
    [SEIDX_SE_019_MOVE]                     = {20, 2,   7},
    [SEIDX_SE_019_SEGMENT_START]            = {20, 2,   8},
    [SEIDX_SE_019_SEGMENT_END]              = {20, 2,   9},
    [SEIDX_SE_019_NEEDLEA]                  = {20, 2,  10},
    [SEIDX_SE_019_NEEDLEB01]                = {20, 2,  11},
    [SEIDX_SE_019_NEEDLEB02]                = {20, 2,  13},
    [SEIDX_SE_019_SLOWFLASH]                = {20, 2,  14},
    [SEIDX_SE_019_TENTCLE_OPEN_HIT]         = {20, 2,   6},
    [SEIDX_SE_019_NEEDLE_HIT]               = {20, 2,  12},
    [SEIDX_SE_019_DENGEKI]                  = {20, 2,  15},
    [SEIDX_SE_021_APPEAR]                   = {21, 2,   0},
    [SEIDX_SE_021_VOC_ATTACK]               = {21, 2,   1},
    [SEIDX_SE_021_VOC_DAMAGE]               = {21, 2,   2},
    [SEIDX_SE_021_VOC_DYING]                = {21, 2,   3},
    [SEIDX_SE_021_FLIPPER]                  = {21, 2,   4},
    [SEIDX_SE_021_FLIPPERJUMP]              = {21, 2,   5},
    [SEIDX_SE_021_FLIPPERHIT]               = {21, 2,   6},
    [SEIDX_SE_021_GYORAI]                   = {21, 2,   7},
    [SEIDX_SE_021_GYORAIJUMP]               = {21, 2,   8},
    [SEIDX_SE_021_GYORAIHIT]                = {21, 2,   9},
    [SEIDX_SE_022_VOC_ATTACK]               = {22, 2,   0},
    [SEIDX_SE_022_VOC_DAMAGE]               = {22, 2,   1},
    [SEIDX_SE_022_VOC_DYING]                = {22, 2,   2},
    [SEIDX_SE_022_HOLEOUT01]                = {22, 2,   3},
    [SEIDX_SE_022_HOLEOUT02]                = {22, 2,   4},
    [SEIDX_SE_022_HOLEIN01]                 = {22, 2,   5},
    [SEIDX_SE_022_HOLEIN02]                 = {22, 2,   6},
    [SEIDX_SE_022_BOMB_THROW]               = {22, 2,   7},
    [SEIDX_SE_022_BOMB_PRE]                 = {22, 2,   8},
    [SEIDX_SE_022_BOMB_EXP]                 = {22, 2,   9},
    [SEIDX_SE_022_SWINGATTACK]              = {22, 2,  10},
    [SEIDX_SE_022_SWINGHIT]                 = {22, 2,  11},
    [SEIDX_SE_022_DRIL_JUMP]                = {22, 2,  12},
    [SEIDX_SE_022_DRIL_SCREW]               = {22, 2,  13},
    [SEIDX_SE_022_DRIL_HOLE]                = {22, 2,  14},
    [SEIDX_SE_022_DRIL_HOLEIN]              = {22, 2,  15},
    [SEIDX_SE_022_DRIL_HIT]                 = {22, 2,  16},
    [SEIDX_SE_022_DRIL_GRIND]               = {22, 2,  17},
    [SEIDX_SE_023_APPEAR]                   = {23, 2,   0},
    [SEIDX_SE_023_VOC_DAMAGE]               = {23, 2,   1},
    [SEIDX_SE_023_VOC_DYING]                = {23, 2,   2},
    [SEIDX_SE_023_OTAKEBI]                  = {23, 2,   3},
    [SEIDX_SE_023_MUSHROOM01]               = {23, 2,   4},
    [SEIDX_SE_023_CHANGE01]                 = {23, 2,   5},
    [SEIDX_SE_023_CHANGE02]                 = {23, 2,   6},
    [SEIDX_SE_023_MOYAI_FALL]               = {23, 2,   7},
    [SEIDX_SE_023_MOYAI_GROUND]             = {23, 2,   8},
    [SEIDX_SE_023_GASHA_SUIKOMI]            = {23, 2,   9},
    [SEIDX_SE_023_HITODAMA_APPEAR]          = {23, 2,  10},
    [SEIDX_SE_023_JITODAMA_ROLL]            = {23, 2,  11},
    [SEIDX_SE_023_BAHA01_WHITEOUT]          = {23, 2,  12},
    [SEIDX_SE_023_BAHA02_MOVE01]            = {23, 2,  13},
    [SEIDX_SE_023_BAHA03_MOVE02]            = {23, 2,  14},
    [SEIDX_SE_023_BAHA04_BEAM01]            = {23, 2,  15},
    [SEIDX_SE_023_BAHA05_BEAM02]            = {23, 2,  16},
    [SEIDX_SE_023_BAHA05_BEAM03]            = {23, 2,  17},
    [SEIDX_SE_024_APPEAR]                   = {24, 2,   0},
    [SEIDX_SE_024_VOC_DAMAGE]               = {24, 2,   2},
    [SEIDX_SE_024_VOC_DYING]                = {24, 2,   3},
    [SEIDX_SE_024_CHILD_OUT]                = {24, 2,   4},
    [SEIDX_SE_024_CHILD_IN]                 = {24, 2,   5},
    [SEIDX_SE_024_JUMP]                     = {24, 2,   6},
    [SEIDX_SE_024_LAND]                     = {24, 2,   7},
    [SEIDX_SE_024_JUMPKICK]                 = {24, 2,   9},
    [SEIDX_SE_024_UPJUMP_JUMP]              = {24, 2,  11},
    [SEIDX_SE_024_UPJUMP_PRELAND]           = {24, 2,  12},
    [SEIDX_SE_024_UPJUMP_LAND]              = {24, 2,  13},
    [SEIDX_SE_024_TARGET]                   = {24, 2,  14},
    [SEIDX_SE_024_UPPER]                    = {24, 2,  15},
    [SEIDX_SE_024_JUMPKICK_HIT]             = {24, 2,  10},
    [SEIDX_SE_024_UPPER_HIT]                = {24, 2,  16},
    [SEIDX_SE_026_APPEAR]                   = {25, 2,   0},
    [SEIDX_SE_026_VOC_DAMAGE]               = {25, 2,   2},
    [SEIDX_SE_026_VOC_DYING]                = {25, 2,   3},
    [SEIDX_SE_026_VOC_ODOROKI]              = {25, 2,   4},
    [SEIDX_SE_026_VOC_IBIKI]                = {25, 2,   5},
    [SEIDX_SE_026_VOC_ESCAPE]               = {25, 2,   6},
    [SEIDX_SE_026_FS_WALK]                  = {25, 2,   7},
    [SEIDX_SE_026_FS_RUN]                   = {25, 2,   8},
    [SEIDX_SE_026_TIMER]                    = {25, 2,   9},
    [SEIDX_SE_026_TIMER0]                   = {25, 2,  10},
    [SEIDX_SE_026_MOVE_QUICK]               = {25, 2,  11},
    [SEIDX_SE_026_TOSSHIN]                  = {25, 2,  12},
    [SEIDX_SE_026_INVISIBLE]                = {25, 2,  13},
    [SEIDX_SE_044_APPEAR]                   = {26, 2,   0},
    [SEIDX_SE_044_VOC_DAMAGE]               = {26, 2,   2},
    [SEIDX_SE_044_VOC_DYING]                = {26, 2,   3},
    [SEIDX_SE_044_MOVE]                     = {26, 2,   4},
    [SEIDX_SE_044_GUARD]                    = {26, 2,   5},
    [SEIDX_SE_044_GUARD_HIT]                = {26, 2,   6},
    [SEIDX_SE_044_ATTACK0]                  = {26, 2,   7},
    [SEIDX_SE_044_ATTACK0_HIT]              = {26, 2,   8},
    [SEIDX_SE_044_ATTACK2_A01]              = {26, 2,   9},
    [SEIDX_SE_044_ATTACK2_A01_HIT]          = {26, 2,  10},
    [SEIDX_SE_044_ATTACK2_A02]              = {26, 2,  11},
    [SEIDX_SE_044_ATTACK2_A02_HIT]          = {26, 2,  12},
    [SEIDX_SE_044_ATTACK1_B]                = {26, 2,  13},
    [SEIDX_SE_044_ATTACK1_B_HIT]            = {26, 2,  14},
    [SEIDX_SE_044_ATTACK3_C01]              = {26, 2,  15},
    [SEIDX_SE_044_ATTACK3_C02]              = {26, 2,  16},
    [SEIDX_SE_044_ATTACK3_C_HIT]            = {26, 2,  17},
    [SEIDX_SE_044_ATTACK4_D_START]          = {26, 2,  18},
    [SEIDX_SE_044_ATTACK4_D_END]            = {26, 2,  19},
    [SEIDX_SE_044_ATTACK4_D_HIT]            = {26, 2,  20},
    [SEIDX_SE_044_BOOMERANG]                = {26, 2,  21},
    [SEIDX_SE_B000_APPEAR]                  = {27, 2,   0},
    [SEIDX_SE_B000_SHADOW]                  = {27, 2,   1},
    [SEIDX_SE_B000_FIRING_SINGLE]           = {27, 2,   2},
    [SEIDX_SE_B000_FIRING_WAVE]             = {27, 2,   3},
    [SEIDX_SE_B000_FIRING_MACHINE]          = {27, 2,   4},
    [SEIDX_SE_B000_FIRING_SHOT]             = {27, 2,   5},
    [SEIDX_SE_B000_MOVE]                    = {27, 2,   6},
    [SEIDX_SE_B001_APPEAR]                  = {28, 2,   0},
    [SEIDX_SE_B001_CHARGE01]                = {28, 2,   1},
    [SEIDX_SE_B001_CHARGE02]                = {28, 2,   2},
    [SEIDX_SE_B001_CHARGE03]                = {28, 2,   3},
    [SEIDX_SE_B001_FOCUS]                   = {28, 2,   4},
    [SEIDX_SE_B001_MACHINE_GUN]             = {28, 2,   7},
    [SEIDX_SE_B001_OPTION01]                = {28, 2,   8},
    [SEIDX_SE_B001_OPTION02]                = {28, 2,   9},
    [SEIDX_SE_B001_KAGE_MACHINE_GUN]        = {28, 2,  10},
    [SEIDX_SE_B001_KUUKANN_TENNI_DISAPPEAR] = {28, 2,  11},
    [SEIDX_SE_B001_KUUKANN_TENNI_APPEAR]    = {28, 2,  12},
    [SEIDX_SE_B001_MOVE]                    = {28, 2,  13},
    [SEIDX_SE_B001_SP01]                    = {28, 2,  14},
    [SEIDX_SE_B001_SP02]                    = {28, 2,  15},
    [SEIDX_SE_B002_APPEAR]                  = {29, 2,   0},
    [SEIDX_SE_B002_BLOSSOM]                 = {29, 2,   1},
    [SEIDX_SE_B002_FUKU_MACHINE_GUN]        = {29, 2,   2},
    [SEIDX_SE_B002_HOMING]                  = {29, 2,   3},
    [SEIDX_SE_B002_KAIFUKU]                 = {29, 2,   4},
    [SEIDX_SE_B002_KAGE_BLOSSOM]            = {29, 2,   5},
    [SEIDX_SE_B002_KAGE_FUKU_MACHINE_GUN]   = {29, 2,   6},
    [SEIDX_SE_B002_KAGE_HOMING]             = {29, 2,   7},
    [SEIDX_SE_B002_KUUKANN_TENNI_DISAPPEAR] = {29, 2,   8},
    [SEIDX_SE_B002_KUUKANN_TENNI_APPEAR]    = {29, 2,   9},
    [SEIDX_SE_B002_MOVE]                    = {29, 2,  10},
    [SEIDX_SE_B003_APPEAR]                  = {30, 2,   0},
    [SEIDX_SE_B003_MOVE]                    = {30, 2,   1},
    [SEIDX_SE_B003_JUMP_ATTACK]             = {30, 2,   2},
    [SEIDX_SE_B003_JUMP_ATTACK_HIT]         = {30, 2,   3},
    [SEIDX_SE_B003_KINKYORI_KOUGEKI]        = {30, 2,   4},
    [SEIDX_SE_B003_TOBI_DOUGU]              = {30, 2,   5},
    [SEIDX_SE_B003_TSUIBI_KOUGEKI]          = {30, 2,   6},
    [SEIDX_SE_B003_KUUKANN_TENNI_DISAPPEAR] = {30, 2,   7},
    [SEIDX_SE_B003_KUUKANN_TENNI_APPEAR]    = {30, 2,   8},
    [SEIDX_SE_B003_SKATE]                   = {30, 2,   9},
    [SEIDX_SE_B004_RAIN]                    = {31, 2,   0},
    [SEIDX_SE_B004_THUNDER01]               = {31, 2,   1},
    [SEIDX_SE_B004_VOC_ATTACK01]            = {31, 2,   3},
    [SEIDX_SE_B004_VOC_ATTACK02]            = {31, 2,   4},
    [SEIDX_SE_B004_VOC_DYING]               = {31, 2,   7},
    [SEIDX_SE_B004_VOC_IDLE]                = {31, 2,   8},
    [SEIDX_SE_B004_VOC_PRE_ATTACK]          = {31, 2,   9},
    [SEIDX_SE_B004_PUNCH_GROUND]            = {31, 2,  10},
    [SEIDX_SE_B004_PUNCH_GROUND_HIT]        = {31, 2,  11},
    [SEIDX_SE_B004_PUNCH_BIG]               = {31, 2,  12},
    [SEIDX_SE_B004_PUNCH_BIG_HIT]           = {31, 2,  13},
    [SEIDX_SE_B004_BIG_SWISH]               = {31, 2,  14},
    [SEIDX_SE_B004_BIG_SWISH_HIT]           = {31, 2,  15},
    [SEIDX_SE_B004_VACUUM]                  = {31, 2,  16},
    [SEIDX_SE_B004_SPATTACK01]              = {31, 2,  17},
    [SEIDX_SE_B004_SPATTACK02]              = {31, 2,  18},
    [SEIDX_SE_B004_SPATTACK03]              = {31, 2,  19},
    [SEIDX_SE_B004_SPATTACK04]              = {31, 2,  20},
    [SEIDX_SE_B004_SPATTACK_HIT]            = {31, 2,  21},
    [SEIDX_SE_B004_FLASH01]                 = {31, 2,  22},
    [SEIDX_SE_B004_FLASH02]                 = {31, 2,  23},
    [SEIDX_SE_B005_APPEAR]                  = {32, 2,   0},
    [SEIDX_SE_B005_BADGE_NAGE01]            = {32, 2,   1},
    [SEIDX_SE_B005_FIRING_SPLIT]            = {32, 2,   2},
    [SEIDX_SE_B005_FIRING_SHOT]             = {32, 2,   3},
    [SEIDX_SE_B005_FIRING_SPIRAL]           = {32, 2,   4},
    [SEIDX_SE_B005_KUUKANN_TENNI_DISAPPEAR] = {32, 2,   7},
    [SEIDX_SE_B005_KUUKANN_TENNI_APPEAR]    = {32, 2,   8},
    [SEIDX_SE_B005_TSUUJYOU_IDOU]           = {32, 2,   9},
    [SEIDX_SE_B005_LION_NINGEN_HENSHIN]     = {32, 1,  10},
    [SEIDX_SE_B005_NINGEN_LION_HENSHIN]     = {32, 2,  11},
    [SEIDX_SE_B005_KINDAN_NOISE_BULLET01]   = {32, 2,  26},
    [SEIDX_SE_B005_KINDAN_NOISE_BULLET02]   = {32, 2,  27},
    [SEIDX_SE_B005_FIRING_RAPID_SLOW]       = {32, 2,   5},
    [SEIDX_SE_B005_FIRING_BURST]            = {32, 2,   6},
    [SEIDX_SE_B006_KINNKYORI_KOUGEKI_S]     = {32, 2,  14},
    [SEIDX_SE_B006_KINNKYORI_KOUGEKI_L]     = {32, 2,  15},
    [SEIDX_SE_B006_TUKAMIKOUGEKI_01]        = {32, 2,  16},
    [SEIDX_SE_B006_TUKAMIKOUGEKI_02]        = {32, 2,  17},
    [SEIDX_SE_B006_KUUKANN_TENNI_DISAPPEAR] = {32, 2,  18},
    [SEIDX_SE_B006_KUUKANN_TENNI_APPEAR]    = {32, 2,  19},
    [SEIDX_SE_B007_KINNKYORI_KOUGEKI_S]     = {32, 2,  23},
    [SEIDX_SE_B007_KINNKYORI_KOUGEKI_L]     = {32, 2,  24},
    [SEIDX_SE_B007_BLION_TOSSHIN_KOUGEKI]   = {32, 2,  25},
    [SEIDX_SE_B006_APPEAR]                  = {32, 2,  13},
    [SEIDX_SE_B007_APPEAR]                  = {32, 2,  22},
    [SEIDX_SE_B006_FOOTSTEP]                = {32, 2,  20},
    [SEIDX_SE_B006_WINDOW_NOISE]            = {32, 2,  21},
    [SEIDX_SE_B005_NINGEN_LION_HENSHIN02]   = {32, 2,  12},
    [SEIDX_SE_B008_APPEAR]                  = {33, 2,   0},
    [SEIDX_SE_B008_KAGEBUNNSHINA_HASSEI]    = {33, 2,   1},
    [SEIDX_SE_B008_KAGEBUNNSHINA_TOBASHI]   = {33, 2,   2},
    [SEIDX_SE_B008_KAGEBUNNSHINB_HASSEI]    = {33, 2,   3},
    [SEIDX_SE_B008_JITTAIKA]                = {33, 2,   5},
    [SEIDX_SE_B008_JITTAIKA_MODORU]         = {33, 2,   6},
    [SEIDX_SE_B008_KAGE_FUMI]               = {33, 2,   7},
    [SEIDX_SE_B008_KAGE_FUMARE]             = {33, 2,   8},
    [SEIDX_SE_B008_CHAOS_FUKIAGARI]         = {33, 2,   9},
    [SEIDX_SE_B008_CHAOS_S]                 = {33, 1,  10},
    [SEIDX_SE_B008_CHAOS_L]                 = {33, 2,  11},
    [SEIDX_SE_B008_KAGEBUNNSHINB_SHOUMETSU] = {33, 2,   4},
    [SEIDX_SE_B008_GENKAKUHOUKAI]           = {33, 1,  14},
    [SEIDX_SE_B008_KUUKANN_TENNI_DISAPPEAR] = {33, 2,  15},
    [SEIDX_SE_B008_KUUKANN_TENNI_APPEAR]    = {33, 2,  16},
    [SEIDX_SE_B008_CHAOS_S02]               = {33, 1,  12},
    [SEIDX_SE_B008_CHAOS_L02]               = {33, 2,  13},
    [SEIDX_SE_B008_BADGE]                   = {33, 2,  17},
    [SEIDX_SE_B009_APPEAR]                  = {34, 2,   0},
    [SEIDX_SE_B009_GENELATOR01]             = {34, 2,   1},
    [SEIDX_SE_B009_GENELATOR02]             = {34, 2,   2},
    [SEIDX_SE_B009_HEBI_DASHI01]            = {34, 2,   3},
    [SEIDX_SE_B009_HEBI_DASHI02]            = {34, 2,   4},
    [SEIDX_SE_B009_JIKAN_TEISI01]           = {34, 2,   5},
    [SEIDX_SE_B009_JIKAN_TEISI02]           = {34, 2,   6},
    [SEIDX_SE_B009_WIND_MILL01]             = {34, 2,   7},
    [SEIDX_SE_B009_WIND_MILL02]             = {34, 2,   8},
    [SEIDX_SE_B009_MOVE]                    = {34, 2,   9},
    [SEIDX_SE_B009_SHOT_LAZER]              = {34, 2,  10},
    [SEIDX_SE_B009_ROOTLAZER01]             = {34, 2,  11},
    [SEIDX_SE_B009_ROOTLAZER02]             = {34, 2,  12},
    [SEIDX_SE_B009_ROOTLAZER03]             = {34, 2,  13},
    [SEIDX_SE_B010_ATAMA_IDOU]              = {35, 2,   0},
    [SEIDX_SE_B010_ATAMA_MODORI]            = {35, 2,   1},
    [SEIDX_SE_B010_SHITA_SASHI]             = {35, 2,   2},
    [SEIDX_SE_B010_TAMA_HAKI]               = {35, 2,   3},
    [SEIDX_SE_B010_KAMITUKI]                = {35, 2,   4},
    [SEIDX_SE_B010_SWORD_BOMB01]            = {35, 2,   5},
    [SEIDX_SE_B010_SWORD_BOMB02]            = {35, 2,   6},
    [SEIDX_SE_B010_LASER]                   = {35, 2,   7},
    [SEIDX_SE_B010_DOUTAI]                  = {35, 2,   8},
    [SEIDX_SE_B011_SWORD_BOMB01]            = {36, 2,   0},
    [SEIDX_SE_B011_SWORD_BOMB02]            = {36, 2,   1},
    [SEIDX_SE_B011_SWORD_BOMB03]            = {36, 2,   2},
    [SEIDX_SE_B011_SWORD_BOMB04]            = {36, 2,   3},
    [SEIDX_SE_B011_SWORD_BOMB05]            = {36, 2,   4},
    [SEIDX_SE_B011_TAMA_HAKI]               = {36, 2,   6},
    [SEIDX_SE_B011_LASER]                   = {36, 2,   7},
    [SEIDX_SE_B011_KOUSOKU_DAN01]           = {36, 2,   8},
    [SEIDX_SE_B011_KOUSOKU_DAN02]           = {36, 2,   9},
    [SEIDX_SE_B011_KOUSOKU_DAN03]           = {36, 2,  10},
    [SEIDX_SE_B011_KOUKYUU_OKURI]           = {36, 2,  11},
    [SEIDX_SE_B011_KAMITUKI]                = {36, 2,  12},
    [SEIDX_SE_B011_DYING_BADGE01]           = {36, 1,  13},
    [SEIDX_SE_B011_DYING_BADGE02]           = {36, 1,  14},
    [SEIDX_SE_B011_DYING_BADGE03]           = {36, 1,  15},
    [SEIDX_SE_B011_DYING_BADGE04]           = {36, 1,  16},
    [SEIDX_SE_B011_KOUKYUU_KYUUSHUU01]      = {36, 1,  18},
    [SEIDX_SE_B011_KOUKYUU_KYUUSHUU02]      = {36, 1,  19},
    [SEIDX_SE_BAYBADGE_ARROW]               = {38, 2,   0},
    [SEIDX_SE_BAYBADGE_MOVE]                = {38, 2,   1},
    [SEIDX_SE_BAYBADGE_HIT]                 = {38, 2,   3},
    [SEIDX_SE_BAYBADGE_PIYORI]              = {38, 2,   4},
    [SEIDX_SE_BAYBADGE_METEOR01]            = {38, 2,   5},
    [SEIDX_SE_BAYBADGE_METEOR02]            = {38, 2,   6},
    [SEIDX_SE_BAYBADGE_METEOR_HIT]          = {38, 2,   8},
    [SEIDX_SE_BAYBADGE_NEEDLE01]            = {38, 2,   9},
    [SEIDX_SE_BAYBADGE_NEEDLE02]            = {38, 2,  10},
    [SEIDX_SE_BAYBADGE_NEEDLE03]            = {38, 2,  11},
    [SEIDX_SE_BAYBADGE_NEEDLE_HIT]          = {38, 2,  12},
    [SEIDX_SE_BAYBADGE_HUMMER01]            = {38, 2,  13},
    [SEIDX_SE_BAYBADGE_HUMMER02]            = {38, 2,  14},
    [SEIDX_SE_BAYBADGE_HUMMER03]            = {38, 2,  15},
    [SEIDX_SE_BAYBADGE_HUMMER_HIT]          = {38, 2,  16},
    [SEIDX_SE_BAYBADGE_DISAPPEAR]           = {38, 2,  18},
    [SEIDX_SE_BAYBADGE_PIYORI_HIT]          = {38, 2,  19},
    [SEIDX_SE_BAYBADGE_COUNTDOWN]           = {38, 1,  20},
    [SEIDX_SE_BAYBADGE_ALIVE]               = {38, 2,  21},
    [SEIDX_SE_BAYBADGE_BPGET]               = {38, 2,  22},
    [SEIDX_SE_BAYBADGE_METEOR_GROUND]       = {38, 2,  23},
    [SEIDX_SE_BAYBADGE_TURN01]              = {38, 2,  25},
    [SEIDX_SE_BAYBADGE_WARP]                = {38, 2,  27},
    [SEIDX_SE_BAYBADGE_JUMP]                = {38, 2,  28},
    [SEIDX_SE_BAYBADGE_ACCEL]               = {38, 2,  29},
    [SEIDX_SE_BAYBADGE_MENU_CURSOR]         = {38, 1,  31},
    [SEIDX_SE_BAYBADGE_MENU_EXECUTE]        = {38, 1,  32},
    [SEIDX_SE_BAYBADGE_MENU_CANCEL]         = {38, 1,  33},
    [SEIDX_SE_BAYBADGE_START01]             = {38, 1,  34},
    [SEIDX_SE_BAYBADGE_START02]             = {38, 1,  35},
    [SEIDX_SE_BAYBADGE_FINISH01]            = {38, 1,  36},
    [SEIDX_SE_BAYBADGE_FINISH02]            = {38, 1,  37},
    [SEIDX_SE_BAYBADGE_MOVE_TAME]           = {38, 2,   2},
    [SEIDX_SE_BAYBADGE_TURN02]              = {38, 2,  26},
    [SEIDX_NEKU_BTL_OP01]                   = {-1, 6,   6},
    [SEIDX_NEKU_BTL_OP03]                   = {-1, 6,   7},
    [SEIDX_NEKU_BTL_OP_DANGER01]            = {-1, 6,   8},
    [SEIDX_NEKU_BTL_ATC01]                  = {-1, 6,   9},
    [SEIDX_NEKU_BTL_ATC02]                  = {-1, 6,  10},
    [SEIDX_NEKU_BTL_ATC03]                  = {-1, 6,  11},
    [SEIDX_NEKU_BTL_ATC04]                  = {-1, 6,  12},
    [SEIDX_NEKU_BTL_ATC05]                  = {-1, 6,  13},
    [SEIDX_NEKU_BTL_ATC06]                  = {-1, 6,  14},
    [SEIDX_NEKU_BTL_ATC07]                  = {-1, 6,  15},
    [SEIDX_NEKU_BTL_ATC08]                  = {-1, 6,  16},
    [SEIDX_NEKU_BTL_FB01]                   = {-1, 6,  17},
    [SEIDX_NEKU_BTL_FB02]                   = {-1, 6,  18},
    [SEIDX_NEKU_BTL_FB03]                   = {-1, 6,  19},
    [SEIDX_NEKU_BTL_FB04]                   = {-1, 6,  20},
    [SEIDX_NEKU_BTL_FB05]                   = {-1, 6,  21},
    [SEIDX_NEKU_BTL_FB06]                   = {-1, 6,  22},
    [SEIDX_NEKU_BTL_FB07]                   = {-1, 6,  23},
    [SEIDX_NEKU_BTL_FB08]                   = {-1, 6,  24},
    [SEIDX_NEKU_BTL_FB09]                   = {-1, 6,  25},
    [SEIDX_NEKU_BTL_FB_TAME01]              = {-1, 6,  26},
    [SEIDX_NEKU_BTL_COUNTER01]              = {-1, 6,  27},
    [SEIDX_NEKU_BTL_CAT01]                  = {-1, 6,  28},
    [SEIDX_NEKU_BTL_CAT02]                  = {-1, 6,  29},
    [SEIDX_NEKU_BTL_PRS01]                  = {-1, 6,  30},
    [SEIDX_NEKU_BTL_PRS02]                  = {-1, 6,  31},
    [SEIDX_NEKU_BTL_KIZUKAI01]              = {-1, 6,  32},
    [SEIDX_NEKU_BTL_DMG01]                  = {-1, 6,  33},
    [SEIDX_NEKU_BTL_DMG02]                  = {-1, 6,  34},
    [SEIDX_NEKU_BTL_DMG03]                  = {-1, 6,  35},
    [SEIDX_NEKU_BTL_DMG_L01]                = {-1, 6,  36},
    [SEIDX_NEKU_BTL_DMG_L02]                = {-1, 6,  37},
    [SEIDX_NEKU_BTL_PNC01]                  = {-1, 6,  38},
    [SEIDX_NEKU_BTL_OVR01]                  = {-1, 6,  39},
    [SEIDX_NEKU_BTL_OVR02]                  = {-1, 6,  40},
    [SEIDX_NEKU_BTL_WIN01]                  = {-1, 6,  50},
    [SEIDX_NEKU_BTL_WIN02]                  = {-1, 6,  51},
    [SEIDX_NEKU_BTL_WIN03]                  = {-1, 6,  52},
    [SEIDX_NEKU_BTL_WIN04]                  = {-1, 6,  53},
    [SEIDX_NEKU_BTL_RIZALT01]               = {-1, 6,  54},
    [SEIDX_NEKU_BTL_RIZALT02]               = {-1, 6,  55},
    [SEIDX_SHIKI_BTL_OP01]                  = {-1, 6,  78},
    [SEIDX_SHIKI_BTL_OP03]                  = {-1, 6,  79},
    [SEIDX_SHIKI_BTL_OP_DANGER01]           = {-1, 6,  80},
    [SEIDX_SHIKI_BTL_ATC01]                 = {-1, 6,  81},
    [SEIDX_SHIKI_BTL_ATC02]                 = {-1, 6,  82},
    [SEIDX_SHIKI_BTL_ATC03]                 = {-1, 6,  83},
    [SEIDX_SHIKI_BTL_ATC04]                 = {-1, 6,  84},
    [SEIDX_SHIKI_BTL_ATC05]                 = {-1, 6,  85},
    [SEIDX_SHIKI_BTL_ATC06]                 = {-1, 6,  86},
    [SEIDX_SHIKI_BTL_ATC07]                 = {-1, 6,  87},
    [SEIDX_SHIKI_BTL_ATC08]                 = {-1, 6,  88},
    [SEIDX_SHIKI_BTL_FB01]                  = {-1, 6,  89},
    [SEIDX_SHIKI_BTL_FB02]                  = {-1, 6,  90},
    [SEIDX_SHIKI_BTL_FB03]                  = {-1, 6,  91},
    [SEIDX_SHIKI_BTL_FB04]                  = {-1, 6,  92},
    [SEIDX_SHIKI_BTL_FB05]                  = {-1, 6,  93},
    [SEIDX_SHIKI_BTL_FB06]                  = {-1, 6,  94},
    [SEIDX_SHIKI_BTL_FB07]                  = {-1, 6,  95},
    [SEIDX_SHIKI_BTL_FB08]                  = {-1, 6,  96},
    [SEIDX_SHIKI_BTL_FB09]                  = {-1, 6,  97},
    [SEIDX_SHIKI_BTL_COUNTER01]             = {-1, 6,  98},
    [SEIDX_SHIKI_BTL_CAT01]                 = {-1, 6,  99},
    [SEIDX_SHIKI_BTL_CAT02]                 = {-1, 6, 100},
    [SEIDX_SHIKI_BTL_PRS01]                 = {-1, 6, 101},
    [SEIDX_SHIKI_BTL_PRS02]                 = {-1, 6, 102},
    [SEIDX_SHIKI_BTL_KIZUKAI01]             = {-1, 6, 103},
    [SEIDX_SHIKI_BTL_DMG01]                 = {-1, 6, 104},
    [SEIDX_SHIKI_BTL_DMG02]                 = {-1, 6, 105},
    [SEIDX_SHIKI_BTL_DMG03]                 = {-1, 6, 106},
    [SEIDX_SHIKI_BTL_DMG_L01]               = {-1, 6, 107},
    [SEIDX_SHIKI_BTL_DMG_L02]               = {-1, 6, 108},
    [SEIDX_SHIKI_BTL_PNC01]                 = {-1, 6, 109},
    [SEIDX_SHIKI_BTL_OVR01]                 = {-1, 6, 110},
    [SEIDX_SHIKI_BTL_OVR02]                 = {-1, 6, 111},
    [SEIDX_SHIKI_BTL_WIN01]                 = {-1, 6, 115},
    [SEIDX_SHIKI_BTL_WIN02]                 = {-1, 6, 116},
    [SEIDX_SHIKI_BTL_WIN03]                 = {-1, 6, 117},
    [SEIDX_SHIKI_BTL_WIN04]                 = {-1, 6, 118},
    [SEIDX_SHIKI_BTL_RIZALT01]              = {-1, 6, 119},
    [SEIDX_SHIKI_BTL_RIZALT02]              = {-1, 6, 120},
    [SEIDX_YOSHUA_BTL_OP01]                 = {-1, 6, 144},
    [SEIDX_YOSHUA_BTL_OP03]                 = {-1, 6, 145},
    [SEIDX_YOSHUA_BTL_OP_DANGER01]          = {-1, 6, 146},
    [SEIDX_YOSHUA_BTL_ATC01]                = {-1, 6, 147},
    [SEIDX_YOSHUA_BTL_ATC02]                = {-1, 6, 148},
    [SEIDX_YOSHUA_BTL_ATC03]                = {-1, 6, 149},
    [SEIDX_YOSHUA_BTL_ATC04]                = {-1, 6, 150},
    [SEIDX_YOSHUA_BTL_ATC05]                = {-1, 6, 151},
    [SEIDX_YOSHUA_BTL_ATC06]                = {-1, 6, 152},
    [SEIDX_YOSHUA_BTL_ATC07]                = {-1, 6, 153},
    [SEIDX_YOSHUA_BTL_ATC08]                = {-1, 6, 154},
    [SEIDX_YOSHUA_BTL_FB01]                 = {-1, 6, 155},
    [SEIDX_YOSHUA_BTL_FB02]                 = {-1, 6, 156},
    [SEIDX_YOSHUA_BTL_FB03]                 = {-1, 6, 157},
    [SEIDX_YOSHUA_BTL_FB04]                 = {-1, 6, 158},
    [SEIDX_YOSHUA_BTL_FB05]                 = {-1, 6, 159},
    [SEIDX_YOSHUA_BTL_FB06]                 = {-1, 6, 160},
    [SEIDX_YOSHUA_BTL_FB07]                 = {-1, 6, 161},
    [SEIDX_YOSHUA_BTL_FB08]                 = {-1, 6, 162},
    [SEIDX_YOSHUA_BTL_FB09]                 = {-1, 6, 163},
    [SEIDX_YOSHUA_BTL_COUNTER01]            = {-1, 6, 164},
    [SEIDX_YOSHUA_BTL_CAT01]                = {-1, 6, 165},
    [SEIDX_YOSHUA_BTL_CAT02]                = {-1, 6, 166},
    [SEIDX_YOSHUA_BTL_PRS01]                = {-1, 6, 167},
    [SEIDX_YOSHUA_BTL_PRS02]                = {-1, 6, 168},
    [SEIDX_YOSHUA_BTL_KIZUKAI01]            = {-1, 6, 169},
    [SEIDX_YOSHUA_BTL_DMG01]                = {-1, 6, 170},
    [SEIDX_YOSHUA_BTL_DMG02]                = {-1, 6, 171},
    [SEIDX_YOSHUA_BTL_DMG03]                = {-1, 6, 172},
    [SEIDX_YOSHUA_BTL_DMG_L01]              = {-1, 6, 173},
    [SEIDX_YOSHUA_BTL_DMG_L02]              = {-1, 6, 174},
    [SEIDX_YOSHUA_BTL_PNC01]                = {-1, 6, 175},
    [SEIDX_YOSHUA_BTL_OVR01]                = {-1, 6, 176},
    [SEIDX_YOSHUA_BTL_OVR02]                = {-1, 6, 177},
    [SEIDX_YOSHUA_BTL_WIN01]                = {-1, 6, 181},
    [SEIDX_YOSHUA_BTL_WIN02]                = {-1, 6, 182},
    [SEIDX_YOSHUA_BTL_WIN03]                = {-1, 6, 183},
    [SEIDX_YOSHUA_BTL_WIN04]                = {-1, 6, 184},
    [SEIDX_YOSHUA_BTL_RIZALT01]             = {-1, 6, 185},
    [SEIDX_YOSHUA_BTL_RIZALT02]             = {-1, 6, 186},
    [SEIDX_BIITO_BTL_OP01]                  = {-1, 6, 206},
    [SEIDX_BIITO_BTL_OP03]                  = {-1, 6, 207},
    [SEIDX_BIITO_BTL_OP_DANGER01]           = {-1, 6, 208},
    [SEIDX_BIITO_BTL_ATC01]                 = {-1, 6, 209},
    [SEIDX_BIITO_BTL_ATC02]                 = {-1, 6, 210},
    [SEIDX_BIITO_BTL_ATC03]                 = {-1, 6, 211},
    [SEIDX_BIITO_BTL_ATC04]                 = {-1, 6, 212},
    [SEIDX_BIITO_BTL_ATC05]                 = {-1, 6, 213},
    [SEIDX_BIITO_BTL_ATC06]                 = {-1, 6, 214},
    [SEIDX_BIITO_BTL_ATC07]                 = {-1, 6, 215},
    [SEIDX_BIITO_BTL_ATC08]                 = {-1, 6, 216},
    [SEIDX_BIITO_BTL_FB01]                  = {-1, 6, 217},
    [SEIDX_BIITO_BTL_FB02]                  = {-1, 6, 218},
    [SEIDX_BIITO_BTL_FB03]                  = {-1, 6, 219},
    [SEIDX_BIITO_BTL_FB04]                  = {-1, 6, 220},
    [SEIDX_BIITO_BTL_FB05]                  = {-1, 6, 221},
    [SEIDX_BIITO_BTL_FB06]                  = {-1, 6, 222},
    [SEIDX_BIITO_BTL_FB07]                  = {-1, 6, 223},
    [SEIDX_BIITO_BTL_FB08]                  = {-1, 6, 224},
    [SEIDX_BIITO_BTL_FB09]                  = {-1, 6, 225},
    [SEIDX_BIITO_BTL_COUNTER01]             = {-1, 6, 226},
    [SEIDX_BIITO_BTL_CAT01]                 = {-1, 6, 227},
    [SEIDX_BIITO_BTL_CAT02]                 = {-1, 6, 228},
    [SEIDX_BIITO_BTL_PRS01]                 = {-1, 6, 229},
    [SEIDX_BIITO_BTL_PRS02]                 = {-1, 6, 230},
    [SEIDX_BIITO_BTL_KIZUKAI01]             = {-1, 6, 231},
    [SEIDX_BIITO_BTL_DMG01]                 = {-1, 6, 232},
    [SEIDX_BIITO_BTL_DMG02]                 = {-1, 6, 233},
    [SEIDX_BIITO_BTL_DMG03]                 = {-1, 6, 234},
    [SEIDX_BIITO_BTL_DMG_L01]               = {-1, 6, 235},
    [SEIDX_BIITO_BTL_DMG_L02]               = {-1, 6, 236},
    [SEIDX_BIITO_BTL_PNC01]                 = {-1, 6, 237},
    [SEIDX_BIITO_BTL_OVR01]                 = {-1, 6, 238},
    [SEIDX_BIITO_BTL_OVR02]                 = {-1, 6, 239},
    [SEIDX_BIITO_BTL_WIN01]                 = {-1, 6, 243},
    [SEIDX_BIITO_BTL_WIN02]                 = {-1, 6, 244},
    [SEIDX_BIITO_BTL_WIN03]                 = {-1, 6, 245},
    [SEIDX_BIITO_BTL_WIN04]                 = {-1, 6, 246},
    [SEIDX_BIITO_BTL_RIZALT01]              = {-1, 6, 247},
    [SEIDX_BIITO_BTL_RIZALT02]              = {-1, 6, 248},
    [SEIDX_SHIKI_BTL_SPC_01]                = {-1, 6, 112},
    [SEIDX_NEKU_BTL_SPC_SHIKI01]            = {-1, 6,  41},
    [SEIDX_SHIKI_BTL_SPC_02]                = {-1, 6, 113},
    [SEIDX_NEKU_BTL_SPC_SHIKI02]            = {-1, 6,  42},
    [SEIDX_SHIKI_BTL_SPC_03]                = {-1, 6, 114},
    [SEIDX_NEKU_BTL_SPC_SHIKI03]            = {-1, 6,  43},
    [SEIDX_YOSHUA_BTL_SPC_01]               = {-1, 6, 178},
    [SEIDX_NEKU_BTL_SPC_YOSHUA01]           = {-1, 6,  44},
    [SEIDX_YOSHUA_BTL_SPC_02]               = {-1, 6, 179},
    [SEIDX_NEKU_BTL_SPC_YOSHUA02]           = {-1, 6,  45},
    [SEIDX_NEKU_BTL_SPC_YOSHUA03]           = {-1, 6,  46},
    [SEIDX_YOSHUA_BTL_SPC_03]               = {-1, 6, 180},
    [SEIDX_BIITO_BTL_SPC_01]                = {-1, 6, 240},
    [SEIDX_NEKU_BTL_SPC_BIITO01]            = {-1, 6,  47},
    [SEIDX_BIITO_BTL_SPC_02]                = {-1, 6, 241},
    [SEIDX_NEKU_BTL_SPC_BIITO02]            = {-1, 6,  48},
    [SEIDX_NEKU_BTL_SPC_BIITO03]            = {-1, 6,  49},
    [SEIDX_BIITO_BTL_SPC_03]                = {-1, 6, 242},
    [SEIDX_NEKU_FLD_01]                     = {-1, 6,  56},
    [SEIDX_NEKU_FLD_02]                     = {-1, 6,  57},
    [SEIDX_NEKU_FLD_PARTNER01]              = {-1, 6,  58},
    [SEIDX_NEKU_FLD_PARTNER02]              = {-1, 6,  59},
    [SEIDX_SHIKI_FLD_PARTNER01]             = {-1, 6, 124},
    [SEIDX_SHIKI_FLD_PARTNER02]             = {-1, 6, 125},
    [SEIDX_YOSHUA_FLD_PARTNER01]            = {-1, 6, 187},
    [SEIDX_YOSHUA_FLD_PARTNER02]            = {-1, 6, 188},
    [SEIDX_BIITO_FLD_PARTNER01]             = {-1, 6, 249},
    [SEIDX_BIITO_FLD_PARTNER02]             = {-1, 6, 250},
    [SEIDX_NEKU_FLD_GOOT_L01]               = {-1, 6,  60},
    [SEIDX_NEKU_FLD_GOOT_S01]               = {-1, 6,  61},
    [SEIDX_NEKU_FLD_AVERAGE01]              = {-1, 6,  62},
    [SEIDX_NEKU_FLD_NOTGOOT_S01]            = {-1, 6,  63},
    [SEIDX_NEKU_FLD_NOTGOOT_L01]            = {-1, 6,  64},
    [SEIDX_SHIKI_FLD_GOOT_L01]              = {-1, 6, 126},
    [SEIDX_SHIKI_FLD_GOOT_S01]              = {-1, 6, 127},
    [SEIDX_SHIKI_FLD_AVERAGE01]             = {-1, 6, 128},
    [SEIDX_SHIKI_FLD_NOTGOOT_S01]           = {-1, 6, 129},
    [SEIDX_SHIKI_FLD_NOTGOOT_L01]           = {-1, 6, 130},
    [SEIDX_YOSHUA_FLD_GOOT_L01]             = {-1, 6, 189},
    [SEIDX_YOSHUA_FLD_GOOT_S01]             = {-1, 6, 190},
    [SEIDX_YOSHUA_FLD_AVERAGE01]            = {-1, 6, 191},
    [SEIDX_YOSHUA_FLD_NOTGOOT_S01]          = {-1, 6, 192},
    [SEIDX_YOSHUA_FLD_NOTGOOT_L01]          = {-1, 6, 193},
    [SEIDX_BIITO_FLD_GOOT_L01]              = {-1, 6, 251},
    [SEIDX_BIITO_FLD_GOOT_S01]              = {-1, 6, 252},
    [SEIDX_BIITO_FLD_AVERAGE01]             = {-1, 6, 253},
    [SEIDX_BIITO_FLD_NOTGOOT_S01]           = {-1, 6, 254},
    [SEIDX_BIITO_FLD_NOTGOOT_L01]           = {-1, 6, 255},
    [SEIDX_EV_STRMSE_CHEER]                 = {-1, 6,   0},
    [SEIDX_EV_STRMSE_WOLF_ROAR]             = {-1, 6,   1},
    [SEIDX_EV_STRMSE_RAMEN]                 = {-1, 6,   2},
    [SEIDX_EV_STRMSE_GIRLS]                 = {-1, 6,   3},
    [SEIDX_EV_STRMSE_BADGE_THROW]           = {-1, 6,   4},
    [SEIDX_EV_STRMSE_BADGE_BREAK]           = {-1, 6,   5},
    [SEIDX_M_KOUKYU01]                      = {-1, 6, 566},
    [SEIDX_M_KOUKYU02]                      = {-1, 6, 567},
    [SEIDX_M_KOUKYU03]                      = {-1, 6, 568},
    [SEIDX_M_KOUKYU04]                      = {-1, 6, 569},
    [SEIDX_M_SHOMIN01]                      = {-1, 6, 570},
    [SEIDX_M_SHOMIN02]                      = {-1, 6, 571},
    [SEIDX_M_SHOMIN03]                      = {-1, 6, 572},
    [SEIDX_M_SHOMIN04]                      = {-1, 6, 573},
    [SEIDX_M_KAWARIMONO01]                  = {-1, 6, 574},
    [SEIDX_M_KAWARIMONO02]                  = {-1, 6, 575},
    [SEIDX_M_KAWARIMONO03]                  = {-1, 6, 576},
    [SEIDX_M_KAWARIMONO04]                  = {-1, 6, 577},
    [SEIDX_M_FASTFOOD01]                    = {-1, 6, 578},
    [SEIDX_M_FASTFOOD02]                    = {-1, 6, 579},
    [SEIDX_M_FASTFOOD03]                    = {-1, 6, 580},
    [SEIDX_M_FASTFOOD04]                    = {-1, 6, 581},
    [SEIDX_M_SARU01_01]                     = {-1, 6, 582},
    [SEIDX_M_SARU01_02]                     = {-1, 6, 583},
    [SEIDX_M_SARU01_03]                     = {-1, 6, 584},
    [SEIDX_M_SARU02]                        = {-1, 6, 585},
    [SEIDX_M_SARU03]                        = {-1, 6, 586},
    [SEIDX_M_SARU04]                        = {-1, 6, 587},
    [SEIDX_M_ROUJIN01]                      = {-1, 6, 588},
    [SEIDX_M_ROUJIN02]                      = {-1, 6, 589},
    [SEIDX_M_ROUJIN03]                      = {-1, 6, 590},
    [SEIDX_M_ROUJIN04]                      = {-1, 6, 591},
    [SEIDX_W_KOUKYU01]                      = {-1, 6, 592},
    [SEIDX_W_KOUKYU02]                      = {-1, 6, 593},
    [SEIDX_W_KOUKYU03]                      = {-1, 6, 594},
    [SEIDX_W_KOUKYU04]                      = {-1, 6, 595},
    [SEIDX_W_SHOMIN01]                      = {-1, 6, 596},
    [SEIDX_W_SHOMIN02]                      = {-1, 6, 597},
    [SEIDX_W_SHOMIN03]                      = {-1, 6, 598},
    [SEIDX_W_SHOMIN04]                      = {-1, 6, 599},
    [SEIDX_W_GAL01]                         = {-1, 6, 600},
    [SEIDX_W_GAL02]                         = {-1, 6, 601},
    [SEIDX_W_GAL03]                         = {-1, 6, 602},
    [SEIDX_W_GAL04]                         = {-1, 6, 603},
    [SEIDX_W_FASTFOOD01]                    = {-1, 6, 604},
    [SEIDX_W_FASTFOOD02]                    = {-1, 6, 605},
    [SEIDX_W_FASTFOOD03]                    = {-1, 6, 606},
    [SEIDX_W_FASTFOOD04]                    = {-1, 6, 607},
    [SEIDX_SHOPM_RAMEN01]                   = {-1, 6, 608},
    [SEIDX_SHOPM_RAMEN02]                   = {-1, 6, 609},
    [SEIDX_SHOPM_RAMEN03]                   = {-1, 6, 610},
    [SEIDX_SHOPM_RAMEN04]                   = {-1, 6, 611},
    [SEIDX_NEKU_EVENT_ODOROKIS01]           = {-1, 6,  65},
    [SEIDX_NEKU_EVENT_ODOROKIL01]           = {-1, 6,  66},
    [SEIDX_NEKU_EVENT_ODOROKIL02]           = {-1, 6,  67},
    [SEIDX_NEKU_EVENT_YOROKOBIS01]          = {-1, 6,  68},
    [SEIDX_NEKU_EVENT_YOROKOBIL01]          = {-1, 6,  69},
    [SEIDX_NEKU_EVENT_IKARIL01]             = {-1, 6,  70},
    [SEIDX_NEKU_EVENT_IKARIL02]             = {-1, 6,  71},
    [SEIDX_NEKU_EVENT_ODOROKI01]            = {-1, 6,  72},
    [SEIDX_NEKU_EVENT_KUMON01]              = {-1, 6,  73},
    [SEIDX_NEKU_EVENT_AKIRE01]              = {-1, 6,  74},
    [SEIDX_NEKU_EVENT_NEOKI01]              = {-1, 6,  75},
    [SEIDX_NEKU_EVENT_QUESTION01]           = {-1, 6,  76},
    [SEIDX_NEKU_EVENT_QUESTION02]           = {-1, 6,  77},
    [SEIDX_SHIKI_EVENT_ODOROKIS01]          = {-1, 6, 131},
    [SEIDX_SHIKI_EVENT_ODOROKIS02]          = {-1, 6, 132},
    [SEIDX_SHIKI_EVENT_ODOROKIL01]          = {-1, 6, 133},
    [SEIDX_SHIKI_EVENT_ODOROKIL02]          = {-1, 6, 134},
    [SEIDX_SHIKI_EVENT_YOROKOBIS01]         = {-1, 6, 135},
    [SEIDX_SHIKI_EVENT_YOROKOBIL01]         = {-1, 6, 136},
    [SEIDX_SHIKI_EVENT_IKARIL01]            = {-1, 6, 137},
    [SEIDX_SHIKI_EVENT_IKARIL02]            = {-1, 6, 138},
    [SEIDX_SHIKI_EVENT_ODOROKI01]           = {-1, 6, 139},
    [SEIDX_SHIKI_EVENT_KUMON01]             = {-1, 6, 140},
    [SEIDX_SHIKI_EVENT_AKIRE01]             = {-1, 6, 141},
    [SEIDX_SHIKI_EVENT_QUESTION01]          = {-1, 6, 142},
    [SEIDX_SHIKI_EVENT_QUESTION02]          = {-1, 6, 143},
    [SEIDX_YOSHUA_EVENT_ODOROKIS01]         = {-1, 6, 194},
    [SEIDX_YOSHUA_EVENT_ODOROKIL01]         = {-1, 6, 195},
    [SEIDX_YOSHUA_EVENT_ODOROKIL02]         = {-1, 6, 196},
    [SEIDX_YOSHUA_EVENT_YOROKOBIS01]        = {-1, 6, 197},
    [SEIDX_YOSHUA_EVENT_YOROKOBIL01]        = {-1, 6, 198},
    [SEIDX_YOSHUA_EVENT_IKARIL01]           = {-1, 6, 199},
    [SEIDX_YOSHUA_EVENT_IKARIL02]           = {-1, 6, 200},
    [SEIDX_YOSHUA_EVENT_ODOROKI01]          = {-1, 6, 201},
    [SEIDX_YOSHUA_EVENT_KUMON01]            = {-1, 6, 202},
    [SEIDX_YOSHUA_EVENT_AKIRE01]            = {-1, 6, 203},
    [SEIDX_YOSHUA_EVENT_QUESTION01]         = {-1, 6, 204},
    [SEIDX_YOSHUA_EVENT_QUESTION02]         = {-1, 6, 205},
    [SEIDX_BIITO_EVENT_ODOROKIS01]          = {-1, 6, 256},
    [SEIDX_BIITO_EVENT_ODOROKIL01]          = {-1, 6, 257},
    [SEIDX_BIITO_EVENT_ODOROKIL02]          = {-1, 6, 258},
    [SEIDX_BIITO_EVENT_YOROKOBIS01]         = {-1, 6, 259},
    [SEIDX_BIITO_EVENT_YOROKOBIL01]         = {-1, 6, 260},
    [SEIDX_BIITO_EVENT_IKARIL01]            = {-1, 6, 261},
    [SEIDX_BIITO_EVENT_IKARIL02]            = {-1, 6, 262},
    [SEIDX_BIITO_EVENT_ODOROKI01]           = {-1, 6, 263},
    [SEIDX_BIITO_EVENT_KUMON01]             = {-1, 6, 264},
    [SEIDX_BIITO_EVENT_AKIRE01]             = {-1, 6, 265},
    [SEIDX_BIITO_EVENT_QUESTION01]          = {-1, 6, 266},
    [SEIDX_BIITO_EVENT_QUESTION02]          = {-1, 6, 267},
    [SEIDX_RYME_EVENT_ODOROKIS01]           = {-1, 6, 268},
    [SEIDX_RYME_EVENT_YOROKOBIS01]          = {-1, 6, 269},
    [SEIDX_RYME_EVENT_YOROKOBIM01]          = {-1, 6, 270},
    [SEIDX_RYME_EVENT_YOROKOBIL01]          = {-1, 6, 271},
    [SEIDX_RYME_EVENT_AKIRE01]              = {-1, 6, 272},
    [SEIDX_RYME_EVENT_QUESTION01]           = {-1, 6, 273},
    [SEIDX_KARIYA_EVENT_ODOROKIS01]         = {-1, 6, 300},
    [SEIDX_KARIYA_EVENT_YOROKOBIS01]        = {-1, 6, 301},
    [SEIDX_KARIYA_EVENT_YOROKOBIM01]        = {-1, 6, 302},
    [SEIDX_KARIYA_EVENT_YOROKOBIL01]        = {-1, 6, 303},
    [SEIDX_KARIYA_EVENT_IKARIL01]           = {-1, 6, 304},
    [SEIDX_KARIYA_EVENT_IKARIL02]           = {-1, 6, 305},
    [SEIDX_KARIYA_EVENT_MEIREI]             = {-1, 6, 306},
    [SEIDX_KARIYA_EVENT_AKIRE01]            = {-1, 6, 307},
    [SEIDX_KARIYA_EVENT_QUESTION01]         = {-1, 6, 308},
    [SEIDX_YASHIRO_EVENT_ODOROKIS01]        = {-1, 6, 349},
    [SEIDX_YASHIRO_EVENT_YOROKOBIS01]       = {-1, 6, 350},
    [SEIDX_YASHIRO_EVENT_YOROKOBIM01]       = {-1, 6, 351},
    [SEIDX_YASHIRO_EVENT_YOROKOBIL01]       = {-1, 6, 352},
    [SEIDX_YASHIRO_EVENT_IKARIL01]          = {-1, 6, 353},
    [SEIDX_YASHIRO_EVENT_IKARIL02]          = {-1, 6, 354},
    [SEIDX_YASHIRO_EVENT_MEIREI]            = {-1, 6, 355},
    [SEIDX_YASHIRO_EVENT_AKIRE01]           = {-1, 6, 356},
    [SEIDX_YASHIRO_EVENT_QUESTION01]        = {-1, 6, 357},
    [SEIDX_HIGASHI_N_EVENT_ODOROKIS01]      = {-1, 6, 397},
    [SEIDX_HIGASHI_N_EVENT_YOROKOBIS01]     = {-1, 6, 398},
    [SEIDX_HIGASHI_N_EVENT_YOROKOBIM01]     = {-1, 6, 399},
    [SEIDX_HIGASHI_N_EVENT_YOROKOBIL01]     = {-1, 6, 400},
    [SEIDX_HIGASHI_N_EVENT_IKARIL01]        = {-1, 6, 401},
    [SEIDX_HIGASHI_N_EVENT_IKARIL02]        = {-1, 6, 402},
    [SEIDX_HIGASHI_N_EVENT_MEIREI]          = {-1, 6, 403},
    [SEIDX_HIGASHI_N_EVENT_AKIRE01]         = {-1, 6, 404},
    [SEIDX_HIGASHI_N_EVENT_QUESTION01]      = {-1, 6, 405},
    [SEIDX_KITA_EVENT_ODOROKIS01]           = {-1, 6, 436},
    [SEIDX_KITA_EVENT_YOROKOBIS01]          = {-1, 6, 437},
    [SEIDX_KITA_EVENT_YOROKOBIM01]          = {-1, 6, 438},
    [SEIDX_KITA_EVENT_YOROKOBIL01]          = {-1, 6, 439},
    [SEIDX_KITA_EVENT_IKARIL01]             = {-1, 6, 440},
    [SEIDX_KITA_EVENT_IKARIL02]             = {-1, 6, 441},
    [SEIDX_KITA_EVENT_AKIRE01]              = {-1, 6, 442},
    [SEIDX_KITA_EVENT_QUESTION01]           = {-1, 6, 443},
    [SEIDX_HANEKOMA_N_EVENT_ODOROKIS01]     = {-1, 6, 467},
    [SEIDX_HANEKOMA_N_EVENT_YOROKOBIS01]    = {-1, 6, 468},
    [SEIDX_HANEKOMA_N_EVENT_YOROKOBIM01]    = {-1, 6, 469},
    [SEIDX_HANEKOMA_N_EVENT_YOROKOBIL01]    = {-1, 6, 470},
    [SEIDX_HANEKOMA_N_EVENT_IKARIL01]       = {-1, 6, 471},
    [SEIDX_HANEKOMA_N_EVENT_IKARIL02]       = {-1, 6, 472},
    [SEIDX_HANEKOMA_N_EVENT_AKIRE01]        = {-1, 6, 473},
    [SEIDX_HANEKOMA_N_EVENT_QUESTION01]     = {-1, 6, 474},
    [SEIDX_KONISHI_N_EVENT_ODOROKIS01]      = {-1, 6, 500},
    [SEIDX_KONISHI_N_EVENT_YOROKOBIS01]     = {-1, 6, 501},
    [SEIDX_KONISHI_N_EVENT_YOROKOBIM01]     = {-1, 6, 502},
    [SEIDX_KONISHI_N_EVENT_YOROKOBIL01]     = {-1, 6, 503},
    [SEIDX_KONISHI_N_EVENT_IKARIL01]        = {-1, 6, 504},
    [SEIDX_KONISHI_N_EVENT_IKARIL02]        = {-1, 6, 505},
    [SEIDX_KONISHI_N_EVENT_MEIREI]          = {-1, 6, 506},
    [SEIDX_KONISHI_N_EVENT_AKIRE01]         = {-1, 6, 507},
    [SEIDX_KONISHI_N_EVENT_QUESTION01]      = {-1, 6, 508},
    [SEIDX_MINAMI_EVENT_ODOROKIS01]         = {-1, 6, 535},
    [SEIDX_MINAMI_EVENT_YOROKOBIS01]        = {-1, 6, 536},
    [SEIDX_MINAMI_EVENT_YOROKOBIM01]        = {-1, 6, 537},
    [SEIDX_MINAMI_EVENT_YOROKOBIL01]        = {-1, 6, 538},
    [SEIDX_MINAMI_EVENT_IKARIL01]           = {-1, 6, 539},
    [SEIDX_MINAMI_EVENT_IKARIL02]           = {-1, 6, 540},
    [SEIDX_MINAMI_EVENT_MEIREI]             = {-1, 6, 541},
    [SEIDX_MINAMI_EVENT_AKIRE01]            = {-1, 6, 542},
    [SEIDX_MINAMI_EVENT_QUESTION01]         = {-1, 6, 543},
    [SEIDX_KITA_BTL_ATCS01]                 = {-1, 6, 414},
    [SEIDX_KITA_BTL_ATCM03]                 = {-1, 6, 420},
    [SEIDX_KITA_BTL_ATCM02]                 = {-1, 6, 419},
    [SEIDX_KITA_BTL_FB06]                   = {-1, 6, 426},
    [SEIDX_KITA_BTL_FB07]                   = {-1, 6, 427},
    [SEIDX_KITA_BTL_DMG01]                  = {-1, 6, 428},
    [SEIDX_KITA_BTL_DMG02]                  = {-1, 6, 429},
    [SEIDX_KITA_BTL_DMG_L01]                = {-1, 6, 431},
    [SEIDX_KITA_BTL_DMG_L02]                = {-1, 6, 432},
    [SEIDX_KITA_BTL_PNC01]                  = {-1, 6, 433},
    [SEIDX_KITA_BTL_WIN01]                  = {-1, 6, 434},
    [SEIDX_KITA_BTL_OVR01]                  = {-1, 6, 435},
    [SEIDX_KITA_N_BTL_ATCS01]               = {-1, 6, 444},
    [SEIDX_KITA_N_BTL_ATCS02]               = {-1, 6, 445},
    [SEIDX_KITA_N_BTL_ATCS03]               = {-1, 6, 446},
    [SEIDX_KITA_N_BTL_FB05]                 = {-1, 6, 447},
    [SEIDX_KITA_N_BTL_WIN01]                = {-1, 6, 450},
    [SEIDX_KITA_N_BTL_OVR01]                = {-1, 6, 451},
    [SEIDX_KITA_N_BTL_FB06]                 = {-1, 6, 448},
    [SEIDX_KITA_N_BTL_PNC01]                = {-1, 6, 449},
    [SEIDX_KONISHI_N_BTL_ATCM04]            = {-1, 6, 482},
    [SEIDX_KONISHI_N_BTL_FB01]              = {-1, 6, 483},
    [SEIDX_KONISHI_N_BTL_ATCM03]            = {-1, 6, 481},
    [SEIDX_KONISHI_N_BTL_DMG01]             = {-1, 6, 490},
    [SEIDX_KONISHI_N_BTL_DMG_L01]           = {-1, 6, 493},
    [SEIDX_KONISHI_N_BTL_DMG02]             = {-1, 6, 491},
    [SEIDX_KONISHI_N_BTL_PNC01]             = {-1, 6, 495},
    [SEIDX_KONISHI_N_BTL_WIN01]             = {-1, 6, 496},
    [SEIDX_KONISHI_N_BTL_OTHER01]           = {-1, 6, 498},
    [SEIDX_KONISHI_N_BTL_FB06]              = {-1, 6, 488},
    [SEIDX_KONISHI_N_BTL_DMG03]             = {-1, 6, 492},
    [SEIDX_KONISHI_N_BTL_FB05]              = {-1, 6, 487},
    [SEIDX_KONISHI_N_BTL_FB07]              = {-1, 6, 489},
    [SEIDX_KONISHI_N_BTL_DMG_L02]           = {-1, 6, 494},
    [SEIDX_KONISHI_N_BTL_OTHER02]           = {-1, 6, 499},
    [SEIDX_MINAMI_BTL_ATCM04]               = {-1, 6, 516},
    [SEIDX_MINAMI_BTL_FB05]                 = {-1, 6, 521},
    [SEIDX_MINAMI_BTL_FB07]                 = {-1, 6, 523},
    [SEIDX_MINAMI_BTL_DMG01]                = {-1, 6, 524},
    [SEIDX_MINAMI_BTL_DMG02]                = {-1, 6, 525},
    [SEIDX_MINAMI_BTL_PNC01]                = {-1, 6, 529},
    [SEIDX_MINAMI_BTL_WIN01]                = {-1, 6, 530},
    [SEIDX_MINAMI_BTL_OVR01]                = {-1, 6, 531},
    [SEIDX_MINAMI_BTL_FB04]                 = {-1, 6, 520},
    [SEIDX_MINAMI_BTL_ATCM02]               = {-1, 6, 514},
    [SEIDX_MINAMI_BTL_ATCS03]               = {-1, 6, 511},
    [SEIDX_MINAMI_BTL_OTHER01]              = {-1, 6, 532},
    [SEIDX_MINAMI_BTL_OTHER02]              = {-1, 6, 533},
    [SEIDX_MINAMI_BTL_FB03]                 = {-1, 6, 519},
    [SEIDX_MINAMI_BTL_FB06]                 = {-1, 6, 522},
    [SEIDX_MINAMI_BTL_FB01]                 = {-1, 6, 517},
    [SEIDX_MINAMI_H_BTL_ATCS03]             = {-1, 6, 546},
    [SEIDX_MINAMI_H_BTL_ATCS01]             = {-1, 6, 544},
    [SEIDX_MINAMI_H_BTL_ATCS02]             = {-1, 6, 545},
    [SEIDX_MINAMI_H_BTL_FB07]               = {-1, 6, 548},
    [SEIDX_MINAMI_H_BTL_WIN01]              = {-1, 6, 549},
    [SEIDX_MINAMI_H_BTL_OVR01]              = {-1, 6, 550},
    [SEIDX_MINAMI_H_BTL_FB06]               = {-1, 6, 547},
    [SEIDX_MINAMI_N_BTL_ATCS02]             = {-1, 6, 552},
    [SEIDX_MINAMI_N_BTL_ATCS03]             = {-1, 6, 553},
    [SEIDX_MINAMI_N_BTL_FB06]               = {-1, 6, 561},
    [SEIDX_MINAMI_N_BTL_FB04]               = {-1, 6, 559},
    [SEIDX_MINAMI_N_BTL_FB05]               = {-1, 6, 560},
    [SEIDX_MINAMI_N_BTL_DMG01]              = {-1, 6, 562},
    [SEIDX_MINAMI_N_BTL_DMG02]              = {-1, 6, 563},
    [SEIDX_MINAMI_N_BTL_OVR01]              = {-1, 6, 565},
    [SEIDX_MINAMI_N_BTL_ATCM03]             = {-1, 6, 557},
    [SEIDX_MINAMI_N_BTL_ATCM04]             = {-1, 6, 558},
    [SEIDX_HIGASHI_N_BTL_FB05]              = {-1, 6, 384},
    [SEIDX_HIGASHI_N_BTL_ATCM03]            = {-1, 6, 378},
    [SEIDX_HIGASHI_N_BTL_ATCM04]            = {-1, 6, 379},
    [SEIDX_HIGASHI_N_BTL_FB04]              = {-1, 6, 383},
    [SEIDX_HIGASHI_N_BTL_FB03]              = {-1, 6, 382},
    [SEIDX_HIGASHI_N_BTL_FB06]              = {-1, 6, 385},
    [SEIDX_HIGASHI_N_BTL_PNC01]             = {-1, 6, 392},
    [SEIDX_HIGASHI_N_BTL_WIN01]             = {-1, 6, 393},
    [SEIDX_HIGASHI_N_BTL_OVR02]             = {-1, 6, 395},
    [SEIDX_HIGASHI_N_BTL_FB07]              = {-1, 6, 386},
    [SEIDX_HIGASHI_N_BTL_OTHER03]           = {-1, 6, 396},
    [SEIDX_KARIYA_BTL_FB01]                 = {-1, 6, 282},
    [SEIDX_KARIYA_BTL_FB05]                 = {-1, 6, 286},
    [SEIDX_KARIYA_BTL_FB02]                 = {-1, 6, 283},
    [SEIDX_KARIYA_BTL_ATCM04]               = {-1, 6, 281},
    [SEIDX_KARIYA_BTL_FB04]                 = {-1, 6, 285},
    [SEIDX_KARIYA_BTL_FB06]                 = {-1, 6, 287},
    [SEIDX_KARIYA_BTL_FB07]                 = {-1, 6, 288},
    [SEIDX_KARIYA_BTL_DMG01]                = {-1, 6, 289},
    [SEIDX_KARIYA_BTL_DMG02]                = {-1, 6, 290},
    [SEIDX_KARIYA_BTL_DMG_L01]              = {-1, 6, 292},
    [SEIDX_KARIYA_BTL_PNC01]                = {-1, 6, 294},
    [SEIDX_KARIYA_BTL_WIN01]                = {-1, 6, 295},
    [SEIDX_KARIYA_BTL_OVR01]                = {-1, 6, 296},
    [SEIDX_KARIYA_BTL_OTHER01]              = {-1, 6, 297},
    [SEIDX_KARIYA_BTL_OTHER02]              = {-1, 6, 298},
    [SEIDX_KARIYA_BTL_OTHER03]              = {-1, 6, 299},
    [SEIDX_KARIYA_B_BTL_ATCS01]             = {-1, 6, 309},
    [SEIDX_KARIYA_B_BTL_ATCS02]             = {-1, 6, 310},
    [SEIDX_KARIYA_B_BTL_ATCS03]             = {-1, 6, 311},
    [SEIDX_KARIYA_B_BTL_ATCS04]             = {-1, 6, 312},
    [SEIDX_KARIYA_B_BTL_ATCM04]             = {-1, 6, 316},
    [SEIDX_KARIYA_B_BTL_DMG01]              = {-1, 6, 317},
    [SEIDX_KARIYA_B_BTL_DMG02]              = {-1, 6, 318},
    [SEIDX_KARIYA_B_BTL_DMG03]              = {-1, 6, 319},
    [SEIDX_KARIYA_B_BTL_OVR01]              = {-1, 6, 322},
    [SEIDX_YASHIRO_BTL_FB01]                = {-1, 6, 331},
    [SEIDX_YASHIRO_BTL_FB05]                = {-1, 6, 335},
    [SEIDX_YASHIRO_BTL_ATCM04]              = {-1, 6, 330},
    [SEIDX_YASHIRO_BTL_ATCM03]              = {-1, 6, 329},
    [SEIDX_YASHIRO_BTL_FB06]                = {-1, 6, 336},
    [SEIDX_YASHIRO_BTL_FB07]                = {-1, 6, 337},
    [SEIDX_YASHIRO_BTL_DMG01]               = {-1, 6, 338},
    [SEIDX_YASHIRO_BTL_DMG02]               = {-1, 6, 339},
    [SEIDX_YASHIRO_BTL_DMG_L02]             = {-1, 6, 342},
    [SEIDX_YASHIRO_BTL_PNC01]               = {-1, 6, 343},
    [SEIDX_YASHIRO_BTL_WIN01]               = {-1, 6, 344},
    [SEIDX_YASHIRO_BTL_OVR01]               = {-1, 6, 345},
    [SEIDX_YASHIRO_BTL_OTHER01]             = {-1, 6, 346},
    [SEIDX_YASHIRO_BTL_OTHER02]             = {-1, 6, 347},
    [SEIDX_YASHIRO_BTL_FB04]                = {-1, 6, 334},
    [SEIDX_YASHIRO_BTL_OTHER03]             = {-1, 6, 348},
    [SEIDX_YASHIRO_B_BTL_ATCS02]            = {-1, 6, 359},
    [SEIDX_YASHIRO_B_BTL_ATCS04]            = {-1, 6, 361},
    [SEIDX_YASHIRO_B_BTL_ATCS03]            = {-1, 6, 360},
    [SEIDX_YASHIRO_B_BTL_ATCM04]            = {-1, 6, 365},
    [SEIDX_YASHIRO_B_BTL_DMG01]             = {-1, 6, 366},
    [SEIDX_YASHIRO_B_BTL_DMG02]             = {-1, 6, 367},
    [SEIDX_YASHIRO_B_BTL_DMG_L02]           = {-1, 6, 370},
    [SEIDX_YASHIRO_B_BTL_OVR01]             = {-1, 6, 371},
    [SEIDX_H_SHINI_BTL_ATCS01]              = {-1, 6, 406},
    [SEIDX_H_SHINI_BTL_ATCS02]              = {-1, 6, 407},
    [SEIDX_H_SHINI_BTL_ATCM02]              = {-1, 6, 408},
    [SEIDX_H_SHINI_BTL_DMG01]               = {-1, 6, 410},
    [SEIDX_H_SHINI_BTL_DMG02]               = {-1, 6, 411},
    [SEIDX_H_SHINI_BTL_DMG_L01]             = {-1, 6, 412},
    [SEIDX_H_SHINI_BTL_DMG_L02]             = {-1, 6, 413},
    [SEIDX_HANEKOMA_N_BTL_ATCM01]           = {-1, 6, 456},
    [SEIDX_HANEKOMA_N_BTL_ATCM04]           = {-1, 6, 459},
    [SEIDX_HANEKOMA_N_BTL_DMG01]            = {-1, 6, 464},
    [SEIDX_HANEKOMA_N_BTL_DMG03]            = {-1, 6, 466},
    [SEIDX_HANEKOMA_N_BTL_ATCS01]           = {-1, 6, 452},
    [SEIDX_HANEKOMA_N_BTL_FB07]             = {-1, 6, 463},
    [SEIDX_HANEKOMA_N_BTL_FB05]             = {-1, 6, 461},
    [SEIDX_HANEKOMA_N_BTL_FB04]             = {-1, 6, 460},
    [SEIDX_HANEKOMA_N_BTL_FB06]             = {-1, 6, 462},
    [SEIDX_SHIKI_AYATSU_BTL_DMG01]          = {-1, 6, 121},
    [SEIDX_SHIKI_AYATSU_BTL_DMG02]          = {-1, 6, 122},
    [SEIDX_SHIKI_AYATSU_BTL_DMG03]          = {-1, 6, 123},
    [SEIDX_MC_01]                           = {-1, 6, 612},
    [SEIDX_MC_02_01]                        = {-1, 6, 613},
    [SEIDX_MC_02_02]                        = {-1, 6, 614},
    [SEIDX_MC_03]                           = {-1, 6, 615},
    [SEIDX_MC_04]                           = {-1, 6, 616},
    [SEIDX_MC_05]                           = {-1, 6, 617},
    [SEIDX_EV_STRMSE_RESERVE01]             = {-1, 6, 618},
    [SEIDX_EV_STRMSE_RESERVE02]             = {-1, 6, 619},
    [SEIDX_EV_STRMSE_RESERVE03]             = {-1, 6, 620},
    [SEIDX_EV_STRMSE_RESERVE04]             = {-1, 6, 621},
    [SEIDX_EV_STRMSE_RESERVE05]             = {-1, 6, 622},
    [SEIDX_EV_STRMSE_RESERVE06]             = {-1, 6, 623},
    [SEIDX_EV_STRMSE_RESERVE07]             = {-1, 6, 624},
    [SEIDX_EV_STRMSE_RESERVE08]             = {-1, 6, 625},
    [SEIDX_EV_STRMSE_RESERVE09]             = {-1, 6, 626},
    [SEIDX_EV_STRMSE_RESERVE10]             = {-1, 6, 627},
};

typedef struct UnkStruct_usedby_020310e8 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8  volume;
} UnkStruct_usedby_020310e8;
extern UnkStruct_usedby_020310e8* func_020310e8(s16);

typedef struct {
    /* 0x0 */ s16 unk_00;
    /* 0x2 */ u8  volume;
} UnkStruct_usedby_02030f78;
extern UnkStruct_usedby_02030f78* func_02030f78(u32 param_1, u32 param_2); // External function to lookup sound data in archive

static void SndMgr_ClearSeqArcTracking(void) {
    sndMgr.trackedSeqArcsCount = 0;
    for (u32 i = 0; i < 3; i++) {
        sndMgr.trackedSeqArcs[i] = -1;
    }
}

static BOOL SndMgr_IsSeqArcAlreadyTracked(s16 param_1) {
    if ((param_1 < 7) || (param_1 > 37)) {
        return TRUE;
    }

    for (u32 i = 0; i < 3; i++) {
        if (param_1 == sndMgr.trackedSeqArcs[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

void SndMgr_Init(void) {
    SndMgr_SetPriorityLoadFlag(0);
    void* heap = Mem_AllocHeapTail(&gMainHeap, 0x40000);
    Mem_SetSequence(&gMainHeap, heap, "SndMgr");
    MI_CpuFill(0, heap, Mem_GetBlockSize(&gMainHeap, heap));
    sndMgr.heapPointer = heap;
    SndMgr_ClearSeqArcTracking();
    func_0202f8a0();
    sndMgr.heapHandle = snd_initHeapHandle(sndMgr.heapPointer, 0x40000);
    snd_initSdatFile(&sndMgr.sdatInfo, "/Sound/sound_data.sdat", sndMgr.heapHandle, 0);
    func_02031f34(sndMgr.heapHandle);
    func_020316d0(0, sndMgr.heapHandle);
    func_020316fc(0, sndMgr.heapHandle);

    for (s32 i = 0; i < 5; i++) {
        sndMgr.playbackSlots[i].index = -1; // uninitialized
        func_0202fc84(&sndMgr.playbackSlots[i].handle);
    }

    SndMgr_InitStreamHandle();
    func_02031510(sndMgr.heapHandle);
    SndMgr_LoadSEVolumes();
    CriSndMgr_Init();
}

void SndMgr_Finalize(void) {
    func_02027330();
    func_0202f928();
}

s32 SndMgr_StopPlaybackForTrack(s32 idx) { // Stops playback of one of the 5 playback tracks.
    s32 sVar1 = sndMgr.playbackSlots[idx].index;
    func_0202fb80(&sndMgr.playbackSlots[idx].handle, 1);
    sndMgr.playbackSlots[idx].index = -1;
    return sVar1;
}

void SndMgr_StartPlayingSeqWithCustomSeqArc(s32 currentSeIdx, s32 seqArc, s32 se) {
    SndMgr_LoadSeqArc(g_SequenceDataTable[se].seqArc);
    func_02031fd0(&sndMgr.playbackSlots[currentSeIdx].handle, seqArc, se);
}

void SndMgr_StartPlayingSE(SndMgrSeIdx seIdx) {
    s32 seqArc = g_SequenceDataTable[seIdx].seqArc;
    if (seqArc < 0) {
        SndMgr_PlayStreamSequence(seIdx);
        return;
    }

    SndMgr_LoadSeqArc(seqArc);
    s32** psVar2 = &sndMgr.playbackSlots[g_SequenceDataTable[seIdx].playbackSlot].handle;
    func_02031fd0(psVar2, seqArc, g_SequenceDataTable[seIdx].se);
    func_0202fd24(psVar2, sndMgr.seIdxVolume[seIdx]);
}

void SndMgr_StopPlayingSE(SndMgrSeIdx seIdx) {
    if (g_SequenceDataTable[seIdx].seqArc < 0) {
        SndMgr_StopStreamPlayback(0);
    } else {
        func_0202fb90(g_SequenceDataTable[seIdx].seqArc, g_SequenceDataTable[seIdx].se, 0);
    }
}

static s32 SndMgr_GetDefaultSEVolume(s16 seqID) {
    return func_020310e8(seqID)->volume;
}

static u8 SndMgr_GetSeIdxVolumeFromFile(u32 seqArc, u32 seqID) {
    UnkStruct_usedby_02030f78* iVar2 = func_02030f78(seqArc, seqID);
    if (iVar2 == NULL) {
        return 0;
    }
    return iVar2->volume;
}

void SndMgr_LoadSEVolumes(void) {
    u32 uVar2 = -1;
    s8  seqArc;

    for (s32 seIdx = 0; seIdx < SEIDX_COUNT; seIdx++) {
        seqArc = g_SequenceDataTable[seIdx].seqArc;
        if (seqArc < 0) {
            sndMgr.seIdxVolume[seIdx] = SndMgr_GetDefaultSEVolume(g_SequenceDataTable[seIdx].se);
        } else {
            if (uVar2 != seqArc) {
                uVar2 = seqArc;
                func_0203155c(sndMgr.heapHandle, 1);
                SndMgr_LoadSeqArc(seqArc);
            }
            sndMgr.seIdxVolume[seIdx] = SndMgr_GetSeIdxVolumeFromFile(seqArc, g_SequenceDataTable[seIdx].se);
        }
    }
    func_0203155c(sndMgr.heapHandle, 1);
}

s32 SndMgr_GetSeIdxVolume(SndMgrSeIdx seIdx) {
    return sndMgr.seIdxVolume[seIdx];
}

void SndMgr_SetSeIdxVolume(SndMgrSeIdx seIdx, s32 seIdxVolume) {
    sndMgr.seIdxVolume[seIdx] = seIdxVolume;
    if (g_SequenceDataTable[seIdx].seqArc >= 0) {
        func_0202fd24(&sndMgr.playbackSlots[g_SequenceDataTable[seIdx].playbackSlot].handle, seIdxVolume);
    }
}

void SndMgr_UpdateSEPan(SndMgrSeIdx seIdx, s32 sePan) {
    u32 uVar2 = g_SequenceDataTable[seIdx].playbackSlot;

    if ((uVar2 + 0xfe & 0xff) <= 1) {
        func_0202fd78(&sndMgr.playbackSlots[uVar2].handle, 0xffff, SndMgr_ConvertPanToSigned(sePan));
    } else if (uVar2 == 6) {
        func_020323fc(&sndMgr.streamHandle, 0, SndMgr_ConvertPanToVolume(sePan));
    }
}

void SndMgr_PlaySEWithPan(SndMgrSeIdx seIdx, s32 sePan) {
    SndMgr_StartPlayingSE(seIdx);
    SndMgr_UpdateSEPan(seIdx, sePan);
}

s32 SndMgr_ConvertPanToSigned(s32 sePan) {
    if (sePan < 0) {
        return -0x80;
    }
    if (sePan >= 0x100) {
        return 0x7f;
    }
    return sePan - 0x80;
}

s32 SndMgr_ConvertPanToVolume(s32 sePan) {
    if (sePan < 0) {
        return 0;
    }
    if (sePan >= 0x100) {
        return 0x7f;
    }
    return sePan / 2;
}

void SndMgr_InitStreamHandle(void) {
    func_02032114(10, sndMgr.heapHandle);
    func_02032418(&sndMgr.streamHandle);
}

BOOL SndMgr_PlayStreamSequence(SndMgrSeIdx seIdx) {
    return func_0203235c(&sndMgr.streamHandle, g_SequenceDataTable[seIdx].se, 0);
}

BOOL SndMgr_PlayStreamSequenceWithSeqID(s32 se) {
    return func_0203235c(&sndMgr.streamHandle, se, 0);
}

void SndMgr_StopStreamPlayback(s32 param_1) {
    func_02032384(param_1);
}

void func_02026e50(s32 param_1) {
    func_020323c8(&sndMgr.streamHandle, param_1, 0);
    func_020323c8(&sndMgr.streamHandle, param_1, 0);
}

s32 SndMgr_GetBankForSeqArc(s32 seqArc) {
    switch (seqArc) {
        case 0:
            return 0;
        case 2:
            return 2;
        case 1:
        case 3:
        case 4:
        case 5:
        case 6:
            return 1;
        case 7:
            return 3;
        case 8:
            return 4;
        case 9:
            return 5;
        case 10:
            return 6;
        case 11:
            return 7;
        case 12:
            return 8;
        case 13:
            return 9;
        case 14:
            return 10;
        case 15:
            return 11;
        case 16:
            return 12;
        case 17:
            return 13;
        case 18:
            return 14;
        case 19:
            return 15;
        case 20:
            return 16;
        case 21:
            return 17;
        case 22:
            return 18;
        case 23:
            return 19;
        case 24:
            return 20;
        case 25:
            return 21;
        case 26:
            return 22;
        case 27:
            return 23;
        case 28:
            return 24;
        case 29:
            return 25;
        case 30:
            return 26;
        case 31:
            return 27;
        case 32:
            return 28;
        case 33:
            return 29;
        case 34:
            return 30;
        case 35:
            return 31;
        case 36:
            return 32;
        case 38:
            return 34;
        case 37:
        default:
            return -1;
    }
}

u32 SndMgr_LoadSeqArc(s32 seqArc) {
    SndMgr_IsSeqArcAlreadyTracked(seqArc); // Why is this call here? It doesn't do anything with the return value.

    s32* seqArcMetadata = func_02030fbc(seqArc);
    s32  uVar3          = func_020312fc(*seqArcMetadata);

    if (uVar3 != 0) {
        return uVar3;
    }
    func_020316d0(seqArc, sndMgr.heapHandle);

    uVar3 = SndMgr_GetBankForSeqArc(seqArc);
    if (uVar3 >= 0) {
        if ((uVar3 >= 3) && (sndMgr.priorityFlag != FALSE)) {
            uVar3 = func_02031728(uVar3, 2, sndMgr.heapHandle);
        } else {
            uVar3 = func_020316fc(uVar3, sndMgr.heapHandle);
        }
    }
    if (seqArc != 1) {
        return uVar3;
    }

    return func_02031510(sndMgr.heapHandle);
}

void SndMgr_ResetSequenceHeap(void) {
    func_0203155c(sndMgr.heapHandle, 1);
    SndMgr_ClearSeqArcTracking();
}

void SndMgr_DeepResetSequenceHeap(void) {
    func_0203155c(sndMgr.heapHandle, 2);
    SndMgr_ClearSeqArcTracking();
}

BOOL SndMgr_IsSEPlaying(SndMgrSeIdx seIdx) {
    BOOL result;

    if (g_SequenceDataTable[seIdx].seqArc < 0) {
        result = func_0203243c(&sndMgr.streamHandle);
    } else {
        result = func_0202fcb0(g_SequenceDataTable[seIdx].seqArc, g_SequenceDataTable[seIdx].se);
    }

    if (result == 0) {
        return FALSE;
    }
    return TRUE;
}

void func_02027170(s32 param_1, s32 param_2) {
    if (g_SequenceDataTable[param_1].seqArc < 0) {
        func_02026e50(param_2);
    } else {
        func_0202fd10(&sndMgr.playbackSlots[g_SequenceDataTable[param_1].playbackSlot].handle, param_2);
    }
}

void SndMgr_SetSequenceSoundPitch(SndMgrSeIdx seIdx, s32 sePitch) {
    if (g_SequenceDataTable[seIdx].seqArc >= 0) {
        func_0202fd58(&sndMgr.playbackSlots[g_SequenceDataTable[seIdx].playbackSlot].handle, 0xFFFF, sePitch);
    }
}

void func_02027200(u32 param_1) {
    func_0202fc34(param_1);
    if (param_1 != 0) {
        SndMgr_StopStreamPlayback(0);
    }
}

void SndMgr_SetPriorityLoadFlag(s32 flag) {
    sndMgr.priorityFlag = flag;
}

void SndMgr_TrackSeqArc(s32 seqArc) {
    for (u32 i = 0; i < 3; i++) {
        if (sndMgr.trackedSeqArcs[i] == seqArc) {
            return;
        }
        if (sndMgr.trackedSeqArcs[i] < 0) {
            sndMgr.trackedSeqArcs[i] = seqArc;
            sndMgr.trackedSeqArcsCount++;
            return;
        }
    }
}
