#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/Boss/Boss10.h"
#include "Engine/File/BinMgr.h"
#include "Save/Savefile.h"

static const BattleSpriteAnim data_ov022_020f53bc[32];

static const BattleSpriteDesc data_ov022_020f53ac = {&data_ov022_020f538c, data_ov022_020f53bc, 0, 47, 116};

const BinIdentifier data_ov022_020f538c = {3, "Apl_Mor/Grp_BtlBoss10.bin"};

static const BattleSpriteAnim data_ov022_020f53bc[32] = {
    { 1,  3,  2, 0},
    { 4,  6,  5, 0},
    { 4,  6,  5, 1},
    { 4,  6,  5, 2},
    {40, 42, 41, 0},
    {40, 42, 41, 1},
    { 7,  9,  8, 0},
    { 7,  9,  8, 1},
    { 7,  9,  8, 2},
    { 7,  9,  8, 3},
    {10, 12, 11, 0},
    {10, 12, 11, 1},
    {16, 18, 17, 0},
    {16, 18, 17, 1},
    {16, 18, 17, 2},
    {16, 18, 17, 3},
    {16, 18, 17, 4},
    {22, 24, 23, 0},
    {22, 24, 23, 1},
    {22, 24, 23, 2},
    {22, 24, 23, 3},
    {22, 24, 23, 4},
    {22, 24, 23, 5},
    {28, 30, 29, 0},
    {28, 30, 29, 1},
    {28, 30, 29, 2},
    {28, 30, 29, 3},
    {28, 30, 29, 4},
    {34, 36, 35, 0},
    {43, 45, 44, 0},
    {43, 45, 44, 1},
    {43, 45, 44, 2},
};

static const BattleSpriteAnim data_ov022_020f5394[1] = {
    {37, 39, 38, 0},
};

static const BattleSpriteDesc data_ov022_020f539c = {&data_ov022_020f538c, data_ov022_020f53bc, 0, 46, 116};

const BattleSpriteDesc data_ov022_020f54bc = {&data_ov022_020f538c, data_ov022_020f5394, 0, 48, 0};

const BattleSpriteDesc* data_ov022_020f5a60[6] = {
    &data_ov022_020f539c, &data_ov022_020f53ac, &data_ov022_020f539c,
    &data_ov022_020f53ac, &data_ov022_020f539c, &data_ov022_020f53ac,
};

void func_ov022_020f1080(void) {
    if (gBattle->encounterId != 26) {
        if (gSaveData.battleClearTime > 1980) {
            gBattle->goal = 2;
            gBattle->flags |= BATTLE_FLAG_SCRIPTED_GOAL_MET;
            gBattle->flags |= BATTLE_FLAG_SCRIPTED_END;
        }
    }
}
