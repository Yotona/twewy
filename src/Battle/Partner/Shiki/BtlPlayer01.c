#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlCmdQueue.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlPlayerUtil.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Partner/Shiki.h"
#include "Battle/Psych/BtlAbility.h"
#include "Engine/EasyTask.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/IO/Input.h"
#include "Engine/Math/Random.h"
#include "Engine/Resources/ResourceMgr.h"
#include "Engine/Sound/SndMgr.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "Field/FieldRegion.h"
#include "Save/Inventory.h"
#include "Save/Inventory/Items.h"
#include "Save/Savefile.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPlayer01 {
    /* 0x000 */ BattleActor  actor;
    /* 0x07C */ BattleSprite unk_07C;
    /* 0x0DC */ BattleSprite unk_0DC;
    /* 0x13C */ s16          unk_13C;
    /* 0x13E */ s16          unk_13E;
    /* 0x140 */ u16          unk_140;
    /* 0x142 */ s16          unk_142;
    /* 0x144 */ s16          unk_144;
    /* 0x146 */ s16          unk_146;
    /* 0x148 */ s16          unk_148;
    /* 0x14A */ char         unk_14A[0x2];
    /* 0x14C */ void (*unk_14C)(struct BtlPlayer01*);
    /* 0x150 */ s16 unk_150;
    /* 0x152 */ s16 unk_152;
} BtlPlayer01; // Size: 0x154

void func_ov004_020e7f30(BtlPlayer01* player);
void func_ov004_020e8394(BtlPlayer01* player);
void func_ov004_020e84c4(BtlPlayer01* player);
void func_ov004_020e851c(BtlPlayer01* player);
void func_ov004_020e85d8(BtlPlayer01* player);
void func_ov004_020e8790(BtlPlayer01* player);
void func_ov004_020e8878(BtlPlayer01* player);
void func_ov004_020e8a00(BtlPlayer01* player);
void func_ov004_020e8b00(BtlPlayer01* player);
void func_ov004_020e8b94(BtlPlayer01* player);
void func_ov004_020e8d00(BtlPlayer01* player);
s32  BtlPlayer01_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlPlayer01 = {"Tsk_BtlPlayer01", BtlPlayer01_RunTask, 0x154};

static const u16 data_ov004_020f0068[4] = {3, 3, 4, 5};

static const BattleSpriteAnim data_ov004_020f008c[18] = {
    {1, 3, 2,  0},
    {1, 3, 2,  3},
    {1, 3, 2,  1},
    {1, 3, 2,  2},
    {4, 6, 5,  0},
    {4, 6, 5,  1},
    {4, 6, 5,  2},
    {4, 6, 5,  3},
    {4, 6, 5,  4},
    {4, 6, 5,  5},
    {4, 6, 5,  6},
    {4, 6, 5,  7},
    {4, 6, 5,  8},
    {4, 6, 5,  9},
    {4, 6, 5, 10},
    {4, 6, 5, 11},
    {4, 6, 5, 12},
    {4, 6, 5,  1},
};

BOOL func_ov004_020e7360(void) {
    return Inventory_GetOwnedCount(ITEM_STICKER_FUSION_BOOST_SHIKI) != 0;
}

// Nonmatching: External data access differences
u16 func_ov004_020e737c(void) {
    return data_ov004_020f0068[gSaveData.battleDifficulty];
}

// Not yet implemented, unsure of correct structure being accessed
void func_ov004_020e739c(s16* arg0, s32 arg1) {
    // s16   var_r1;
    // s32   var_r5;
    // u16   temp_r1;
    // void* var_r0;

    // BtlCmdDeck_Shuffle(&subroutine_arg0, func_ov004_020e737c());
    // var_r5 = 0;
    // var_r0 = BtlList_GetHead(arg0 + 4);
    // if (var_r0 != NULL) {
    //     do {
    //         temp_r1 = (&subroutine_arg0)[var_r5];
    //         var_r5 += 1;
    //         var_r0->unk0  = temp_r1;
    //         var_r0->unkCA = 0;
    //         if (arg1 != 0) {
    //             var_r1 = 0;
    //         } else {
    //             var_r1 = 1;
    //         }
    //         var_r0->unkC4 = var_r1;
    //         var_r0->unkC8 = 0;
    //         var_r0->unkC6 = 0;
    //         var_r0        = BtlList_GetNext(var_r0 + 0xDC);
    //     } while (var_r0 != NULL);
    // }
    // *arg0 = 0;
}

// Not yet implemented, unsure of correct structure being accessed
void* func_ov004_020e742c(s16* arg0, s16 arg1) {
    // void* var_r0;

    // var_r0 = BtlList_GetHead(arg0 + 4);
    // if (var_r0 == NULL) {
    //     return;
    // }
    // loop_2:
    // if (var_r0->unkCC == arg1) {
    //     return;
    // }
    // var_r0 = BtlList_GetNext(var_r0 + 0xDC);
    // if (var_r0 == NULL) {
    //     return;
    // }
    // goto loop_2;
}

static void func_ov004_020e7464(BtlPlayer01* player) {
    if (player->unk_142 > 0) {
        player->unk_142--;
    }

    if (player->unk_144 > 0) {
        player->unk_144--;
    }
}

static void func_ov004_020e7490(BtlPlayer01* player, s32 arg1) {
    u16 var_r1;

    switch (arg1) {
        case 0:
            var_r1 = 4;
            break;
        case 1:
            var_r1 = 5;
            break;
        case 2:
            var_r1 = 6;
            break;
        default:
            var_r1 = 5;
            break;
    }
    if (player->actor.hit.fromBehind == TRUE) {
        var_r1 += 3;
    }
    BtlSprite_SetAnimFromTable(&player->unk_07C, var_r1, 1);
    if (arg1 == 0) {
        BtlSprite_Restart(&player->unk_07C);
    }
}

static void func_ov004_020e750c(BtlPlayer01* player, s32 arg1) {
    if (arg1 != 0) {
        switch (RNG_Next(2)) {
            case 0:
                BtlSe_PlayAtSubX(SEIDX_SHIKI_BTL_DMG_L01, player->actor.position.x);
                return;
            case 1:
                BtlSe_PlayAtSubX(SEIDX_SHIKI_BTL_DMG_L02, player->actor.position.x);
                return;
        }
    } else if (player->unk_144 <= 0) {
        switch (RNG_Next(3)) {
            case 0:
                BtlSe_PlayAtSubX(SEIDX_SHIKI_BTL_DMG01, player->actor.position.x);
                break;
            case 1:
                BtlSe_PlayAtSubX(SEIDX_SHIKI_BTL_DMG02, player->actor.position.x);
                break;
            case 2:
                BtlSe_PlayAtSubX(SEIDX_SHIKI_BTL_DMG03, player->actor.position.x);
                break;
        }
        player->unk_144 = 45;
    }
}

static void func_ov004_020e75d8(BtlPlayer01* player, s32 arg1) {
    if (arg1 != 0) {
        switch (RNG_Next(9)) {
            case 0:
                BtlSe_PlayAtSubX(SEIDX_SHIKI_BTL_FB01, player->actor.position.x);
                break;
            case 1:
                BtlSe_PlayAtSubX(SEIDX_SHIKI_BTL_FB02, player->actor.position.x);
                break;
            case 2:
                BtlSe_PlayAtSubX(SEIDX_SHIKI_BTL_FB03, player->actor.position.x);
                break;
            case 3:
                BtlSe_PlayAtSubX(SEIDX_SHIKI_BTL_FB04, player->actor.position.x);
                break;
            case 4:
                BtlSe_PlayAtSubX(SEIDX_SHIKI_BTL_FB05, player->actor.position.x);
                break;
            case 5:
                BtlSe_PlayAtSubX(SEIDX_SHIKI_BTL_FB06, player->actor.position.x);
                break;
            case 6:
                BtlSe_PlayAtSubX(SEIDX_SHIKI_BTL_FB07, player->actor.position.x);
                break;
            case 7:
                BtlSe_PlayAtSubX(SEIDX_SHIKI_BTL_FB08, player->actor.position.x);
                break;
            case 8:
                BtlSe_PlayAtSubX(SEIDX_SHIKI_BTL_FB09, player->actor.position.x);
                break;
        }
    } else if (player->unk_142 <= 0) {
        switch (RNG_Next(8)) {
            case 0:
                BtlSe_PlayAtSubX(SEIDX_SHIKI_BTL_ATC01, player->actor.position.x);
                break;
            case 1:
                BtlSe_PlayAtSubX(SEIDX_SHIKI_BTL_ATC02, player->actor.position.x);
                break;
            case 2:
                BtlSe_PlayAtSubX(SEIDX_SHIKI_BTL_ATC03, player->actor.position.x);
                break;
            case 3:
                BtlSe_PlayAtSubX(SEIDX_SHIKI_BTL_ATC04, player->actor.position.x);
                break;
            case 4:
                BtlSe_PlayAtSubX(SEIDX_SHIKI_BTL_ATC05, player->actor.position.x);
                break;
            case 5:
                BtlSe_PlayAtSubX(SEIDX_SHIKI_BTL_ATC06, player->actor.position.x);
                break;
            case 6:
                BtlSe_PlayAtSubX(SEIDX_SHIKI_BTL_ATC07, player->actor.position.x);
                break;
            case 7:
                BtlSe_PlayAtSubX(SEIDX_SHIKI_BTL_ATC08, player->actor.position.x);
                break;
        }
        player->unk_142 = 45;
    }
}

static void func_ov004_020e77b4(BtlPlayer01* player, u32 arg1) {
    switch (arg1) {
        case 7: {
            if (Inventory_GetOwnedCount(ITEM_STICKER_JUMP)) {
                player->unk_14C = func_ov004_020e8b94;
                player->unk_150 = 0;
                player->unk_152 = 0;
            }
        } break;

        case 6: {
            if (Inventory_GetOwnedCount(ITEM_STICKER_BLOCK_SHIKI) && player->unk_146 <= 0) {
                BtlCmdQueue_SetPartnerReady(0);
                player->unk_14C = func_ov004_020e8b00;
                player->unk_150 = 0;
                player->unk_152 = 0;
            }
        } break;

        case 3: {
            if (Inventory_GetOwnedCount(ITEM_STICKER_BACKLASH) != 0) {
                player->unk_14C = func_ov004_020e8a00;
                player->unk_150 = 0;
                player->unk_152 = 0;
            } else {
                player->unk_14C = func_ov004_020e84c4;
                player->unk_150 = 0;
                player->unk_152 = 0;
            }
        } break;

        case 8: {
            player->unk_14C = func_ov004_020e84c4;
            player->unk_150 = 0;
            player->unk_152 = 0;
        } break;

        case 1:
        case 4:
        case 5: {
            player->unk_14C = func_ov004_020e851c;
            player->unk_150 = 0;
            player->unk_152 = 0;
        } break;

        case 2: {
            player->unk_14C = func_ov004_020e85d8;
            player->unk_150 = 0;
            player->unk_152 = 0;
        } break;
    }
}

static void func_ov004_020e7918(BtlPlayer01* player, s32 arg1) {
    switch (arg1) {
        case 3:
        case 8:
            player->unk_14C = func_ov004_020e8d00;
            player->unk_150 = 0;
            player->unk_152 = 0;
            break;

        case 1:
        case 4:
        case 5:
            player->unk_14C = func_ov004_020e8790;
            player->unk_150 = 0;
            player->unk_152 = 0;
            break;

        case 2:
            player->unk_14C = func_ov004_020e8878;
            player->unk_150 = 0;
            player->unk_152 = 0;
            break;
    }
}

static void func_ov004_020e79a8(BtlPlayer01* player, s32 arg1, s32 arg2) {
    s32 temp_r0;

    if (player->unk_140 == 0) {
        temp_r0 = BtlCmdQueue_Pop();
    }

    switch (BtlCmdQueue_TakeDirection()) {
        case 1:
            player->actor.isFlipped = 0;
            break;
        case 2:
            player->actor.isFlipped = 1;
            break;
    }
    if (arg2 != 0) {
        player->unk_13E = 0;
    }

    if (arg1 != 0) {
        func_ov004_020e7918(player, temp_r0);
    } else {
        func_ov004_020e77b4(player, temp_r0);
    }
}

// Nonmatching
void func_ov004_020e7a24(BtlPlayer01* player) {
    player->actor.isFlipped = BtlStage_ToScreenX(1, player->actor.position.x) < 0x80;

    if (gBattle->state == BATTLE_STATE_FIGHT) {
        player->unk_14C = func_ov004_020e8394;
        player->unk_150 = 0;
        player->unk_152 = 0;
    }
}

void func_ov004_020e7a84(BtlPlayer01* player) {
    switch (player->unk_150) {
        case 0: {
            if (player->unk_152 == 0) {
                gBattle->cmdCancelRequest = 1;
                player->unk_140           = 8;
                player->actor.flags |= ACTOR_FLAG_STAGGERED;
                func_ov004_020e7490(player, 0);
                func_ov004_020e750c(player, 0);
                player->unk_152++;
            }
            if (SpriteMgr_IsAnimationFinished(&player->unk_07C.sprite)) {
                player->unk_150++;
                player->unk_152 = 0;
            }
        } break;

        case 1: {
            if (player->unk_152 == 0) {
                func_ov004_020e7490(player, 1);
                player->unk_152 = player->actor.hit.stunTimer;
            }
            if (player->unk_152 > 0) {
                player->unk_152--;
            }
            if (player->unk_152 <= 0 && player->actor.periodicEffectMode != 4) {
                player->unk_150++;
                player->unk_152 = 0;
            }
        } break;

        case 2: {
            if (player->unk_152 == 0) {
                func_ov004_020e7490(player, 2);
                player->unk_152++;
            }
            if (SpriteMgr_IsAnimationFinished(&player->unk_07C.sprite)) {
                player->actor.flags &= ~ACTOR_FLAG_STAGGERED;
                player->actor.position.x = gBattle->stages[1].centerX;
                player->unk_14C          = func_ov004_020e8394;
                player->unk_150          = 0;
                player->unk_152          = 0;
            }
        } break;
    }
}

void func_ov004_020e7c14(BtlPlayer01* player) {
    switch (player->unk_150) {
        case 0: {
            if (player->unk_152 == 0) {
                gBattle->cmdCancelRequest = 1;
                player->unk_140           = 8;
                player->actor.flags |= ACTOR_FLAG_STAGGERED | ACTOR_FLAG_LAUNCHED;

                s32 val = player->actor.hit.sourceX;
                if (player->actor.position.x > val) {
                    player->actor.isFlipped = 0;
                }
                if (player->actor.position.x < val) {
                    player->actor.isFlipped = 1;
                }

                BtlSprite_SetAnimFromTable(&player->unk_07C, 10, 1);
                BtlSprite_Restart(&player->unk_07C);
                func_ov004_020e750c(player, 1);
                player->unk_152++;
            }
            if (SpriteMgr_IsAnimationFinished(&player->unk_07C.sprite)) {
                BtlSprite_SetAnimFromTable(&player->unk_07C, 11, 0);
                player->unk_150++;
                player->unk_152 = 0;
            }
        } break;

        case 1: {
            if ((InputStatus.buttonState.pressedButtons & 0xCF3) && !(player->actor.flags & ACTOR_FLAG_NO_RECOVERY) &&
                (Inventory_GetOwnedCount(ITEM_STICKER_SAFE_LANDING_SHIKI) != 0))
            {
                player->actor.flags |= ACTOR_FLAG_INTANGIBLE;
                player->actor.flags &= ~(ACTOR_FLAG_STAGGERED | ACTOR_FLAG_LAUNCHED);
                player->unk_14C = func_ov004_020e7f30;
                player->unk_150 = 0;
                player->unk_152 = 0;
                return;
            }

            if (player->unk_152 == 0 && player->actor.zVelocity >= 0) {
                BtlSprite_SetAnimFromTable(&player->unk_07C, 12, 0);
                player->unk_152++;
            }

            if (player->actor.position.z >= 0) {
                player->unk_150++;
                player->unk_152 = 0;
            }
        } break;

        case 2: {
            if (player->unk_152 == 0) {
                BtlSprite_SetAnimFromTable(&player->unk_07C, 0xDU, 1);
                player->actor.flags =
                    (s32)((player->actor.flags | ACTOR_FLAG_INTANGIBLE) & ~(ACTOR_FLAG_STAGGERED | ACTOR_FLAG_LAUNCHED));
                player->unk_152++;
            }
            if (SpriteMgr_IsAnimationFinished(&player->unk_07C.sprite) == 0) {
                return;
            }
            player->unk_150++;
            player->unk_152 = 0;
        } break;

        case 3: {
            if (player->unk_152 == 0) {
                BtlSprite_SetAnimFromTable(&player->unk_07C, 14, 0);
                player->unk_152 = 30;
            }
            player->unk_152--;
            if (player->unk_152 <= 0) {
                player->unk_150++;
                player->unk_152 = 0;
            }
        } break;

        case 4:
            if (player->unk_152 == 0) {
                BtlSprite_SetAnimFromTable(&player->unk_07C, 0xFU, 1);
                BtlSe_PlayAtMainX(0x369, gBattle->player->position.x);
                player->unk_152++;
            }
            if (SpriteMgr_IsAnimationFinished(&player->unk_07C.sprite) == 0) {
                return;
            }
            player->unk_14C = func_ov004_020e7f30;
            player->unk_150 = 0;
            player->unk_152 = 0;
            return;
    }
}

void func_ov004_020e7f30(BtlPlayer01* player) {
    switch (player->unk_150) {
        case 0: {
            if (player->unk_152 == 0) {
                s32 temp_r2 = gBattle->stages[1].centerX;
                if (player->actor.position.x > temp_r2) {
                    player->actor.isFlipped = 0;
                }
                if (player->actor.position.x < temp_r2) {
                    player->actor.isFlipped = 1;
                }
                BtlSprite_SetAnimFromTable(&player->unk_07C, 0x10, 1);
                player->actor.flags &= ~(ACTOR_FLAG_STAGGERED | ACTOR_FLAG_LAUNCHED);
                BtlActor_SetJumpDuration(&player->actor, 0x10);
                player->unk_152 = 0x10;
            }
            if (player->unk_152 > 0) {
                func_02026590(&player->actor.position.x, gBattle->stages[1].centerX, (u16)player->unk_152);
                func_02026590(&player->actor.position.y, gBattle->stages[1].centerY, (u16)player->unk_152);
                player->unk_152--;
            }
            if (player->unk_152 <= 0) {
                player->unk_150++;
                player->unk_152 = 0;
            }
        } break;

        case 1: {
            if (player->actor.position.z >= 0) {
                player->actor.flags &= ~ACTOR_FLAG_INTANGIBLE;
                player->unk_14C = func_ov004_020e8394;
                player->unk_150 = 0;
                player->unk_152 = 0;
            }
        } break;
    }
}

void func_ov004_020e808c(BtlPlayer01* player) {
    switch (player->unk_150) {
        case 0: {
            BtlSe_PlayAtSubX(SEIDX_SE_PARTNER_GUARD, player->actor.position.x);
            BtlSprite_SetAnimFromTable(&player->unk_07C, 30, 1);
            BtlSprite_Restart(&player->unk_07C);
            player->unk_150++;
        } break;

        case 1: {
            if (player->actor.xVelocity == 0) {
                player->unk_150++;
            }
        } break;

        case 2: {
            if (player->unk_152 == 0) {
                player->unk_152 = 8;
            }
            if (player->unk_152 > 0) {
                func_02026590(&player->actor.position.x, gBattle->stages[1].centerX, (u16)player->unk_152);
                player->unk_152--;
            }
            if (player->unk_152 <= 0) {
                player->unk_150++;
                player->unk_152 = 0;
            }
        } break;

        case 3: {
            if (SpriteMgr_IsAnimationFinished(&player->unk_07C.sprite)) {
                player->actor.position.x = (s32)gBattle->stages[1].centerX;
                player->actor.flags &= ~ACTOR_FLAG_GUARDING;
                player->unk_14C = func_ov004_020e8394;
                player->unk_150 = 0;
                player->unk_152 = 0;
            }
        } break;
    }
}

void func_ov004_020e81d0(BtlPlayer01* player) {
    switch (player->unk_150) {
        case 0: {
            if (player->unk_152 == 0) {
                BtlSprite_SetAnimFromTable(&player->unk_07C, 17, 1);
                BtlSprite_Restart(&player->unk_07C);
            }
            player->unk_152 = 0;
            player->unk_150++;
        } break;

        case 1: {
            if (SpriteMgr_IsAnimationFinished(&player->unk_07C.sprite)) {
                player->unk_152 = 0;
                player->unk_150++;
            } else {
                player->unk_152++;
            }
        } break;

        case 2:
            break;
    }
}

void func_ov004_020e8270(BtlPlayer01* player) {
    switch (player->unk_150) {
        case 0: {
            gBattle->cmdCancelRequest = 1;
            player->unk_140           = 8;
            player->actor.flags |= ACTOR_FLAG_INTANGIBLE;
            BtlSprite_SetPaletteMode(&player->unk_07C, BTL_SPRITE_PALETTE_FLICKER);
            BtlSprite_SetAnimFromTable(&player->unk_07C, 0x24, 1);
            player->actor.zVelocity = -0x2000;
            player->unk_150++;
        } break;

        case 1: {
            if (player->actor.zVelocity > 0) {
                player->actor.zVelocity = 0;
            }
            if (SpriteMgr_IsAnimationFinished(&player->unk_07C.sprite)) {
                BtlSprite_SetAnimFromTable(&player->unk_07C, 0, 0);
                BtlSprite_SetPaletteMode(&player->unk_07C, BTL_SPRITE_PALETTE_OWN);
                player->unk_150++;
            }
        } break;

        case 2: {
            if ((gBattle->flags & BATTLE_FLAG_LEVEL_UP) == 0) {
                player->actor.flags &= ~ACTOR_FLAG_INTANGIBLE;
                player->unk_14C = func_ov004_020e8394;
                player->unk_150 = 0;
                player->unk_152 = 0;
            }
        } break;
    }
}

void func_ov004_020e8394(BtlPlayer01* player) {
    if (player->actor.position.x != gBattle->stages[1].centerX) {
        player->unk_14C = func_ov004_020e7f30;
        player->unk_150 = 0;
        player->unk_152 = 0;
        return;
    }

    BtlCmdQueue_SetPartnerJumping(0);
    if (player->unk_150 == 0) {
        player->unk_150++;
    } else if ((player->actor.flags & ACTOR_FLAG_UNK_18) == 0) {
        BtlCmdQueue_SetPartnerReady(1);
    }

    switch (BtlPlayerUtil_UpdateIdlePose(&player->unk_13C, gBattle->partnerDamage, player->unk_152)) {
        case 1:
            BtlSprite_SetAnimFromTable(&player->unk_07C, 0, 0);
            break;
        case 2:
            BtlSprite_SetAnimFromTable(&player->unk_07C, 1, 0);
            break;
        case 3:
            if (RNG_Next(2) != 0) {
                BtlSprite_SetAnimFromTable(&player->unk_07C, 2, 0);
            } else {
                BtlSprite_SetAnimFromTable(&player->unk_07C, 3, 0);
            }
            break;
    }
    player->unk_152++;
    func_ov004_020e79a8(player, 0, 1);
}

void func_ov004_020e84c4(BtlPlayer01* player) {
    if (player->unk_152 == 0) {
        player->unk_140 = 8;
        player->unk_152 = 20;
    }
    player->unk_152--;
    if (player->unk_152 <= 0) {
        player->unk_14C = func_ov004_020e8394;
        player->unk_150 = 0;
        player->unk_152 = 0;
    }
}

void func_ov004_020e851c(BtlPlayer01* player) {
    switch (player->unk_150) {
        case 0: {
            if (player->unk_152 == 0) {
                BtlSprite_SetAnimFromTable(&player->unk_07C, 19, 1);
                BtlSprite_Restart(&player->unk_07C);
                player->unk_140 = 1;
                func_ov004_020e75d8(player, 0);
                player->unk_13E++;
                player->unk_152 = 10;
            }
            player->unk_152--;
            if (player->unk_152 <= 0) {
                player->unk_150++;
                player->unk_152 = 0;
            }
        } break;

        case 1: {
            func_ov004_020e79a8(player, 0, 0);
        } break;
    }
}

void func_ov004_020e85d8(BtlPlayer01* player) {
    switch (player->unk_150) {
        case 0: {
            if (player->unk_152 == 0) {
                player->unk_140 = 2;
                player->actor.flags |= ACTOR_FLAG_INTANGIBLE;
                player->actor.flags |= ACTOR_FLAG_UNK_18;
                BtlSprite_SetAnimFromTable(&player->unk_07C, 20, 1);
                player->unk_152++;
            }
            if (player->unk_140 == 0) {
                player->unk_150++;
                player->unk_152 = 0;
            }
        } break;

        case 1: {
            if (player->unk_152 == 0) {
                player->unk_152 = 20;
            }
            player->unk_152--;
            if (player->unk_152 <= 0) {
                player->unk_150++;
                player->unk_152 = 0;
            }
        } break;

        case 2: {
            if (player->unk_152 == 0) {
                BtlSprite_SetAnimFromTable(&player->unk_07C, 21, 0);
                BtlActor_SetJumpDuration(&player->actor, 46);
                func_ov004_020e75d8(player, 1);
                player->unk_152 = 46;
            }
            player->unk_152--;
            if (player->unk_152 <= 0) {
                player->unk_150++;
                player->unk_152 = 0;
            }
        } break;

        case 3: {
            if (player->unk_152 == 0) {
                BtlSprite_SetAnimFromTable(&player->unk_07C, 22, 1);
                player->unk_152++;
            }
            if (SpriteMgr_IsAnimationFinished(&player->unk_07C.sprite)) {
                player->actor.flags &= ~ACTOR_FLAG_INTANGIBLE;
                player->unk_14C = func_ov004_020e8394;
                player->unk_150 = 0;
                player->unk_152 = 0;
            }
        } break;
    }
}

void func_ov004_020e8790(BtlPlayer01* player) {
    player->actor.zVelocity = 0;

    switch (player->unk_150) {
        case 0: {
            if (player->unk_152 == 0) {
                BtlSprite_SetAnimFromTable(&player->unk_07C, player->unk_13E % 3 + 23, 1);
                BtlSprite_Restart(&player->unk_07C);
                player->unk_140 = 1;
                func_ov004_020e75d8(player, 0);
                player->unk_13E++;
                player->unk_152 = 10;
            }
            player->unk_152--;
            if (player->unk_152 <= 0) {
                player->unk_150++;
                player->unk_152 = 0;
            }
        } break;

        case 1: {
            func_ov004_020e79a8(player, 1, 0);
        } break;
    }
}

void func_ov004_020e8878(BtlPlayer01* player) {
    player->actor.zVelocity = 0;

    switch (player->unk_150) {
        case 0: {
            if (player->unk_152 == 0) {
                player->unk_140 = 2;
                player->actor.flags |= ACTOR_FLAG_INTANGIBLE;
                player->unk_152++;
            }
            if (player->unk_140 == 0) {
                player->unk_150++;
                player->unk_152 = 0;
            }
        } break;

        case 1: {
            if (player->unk_152 == 0) {
                BtlSprite_SetAnimFromTable(&player->unk_07C, 26, 1);
                player->unk_152 = 20;
            }
            if (player->unk_152 > 0) {
                func_020265d4(&player->actor.position.z, -0x50000, (u16)player->unk_152);
                player->unk_152--;
            }
            if (player->unk_152 <= 0) {
                player->unk_150++;
                player->unk_152 = 0;
            }
        } break;

        case 2: {
            if (player->unk_152 == 0) {
                BtlSprite_SetAnimFromTable(&player->unk_07C, 27, 1);
                func_ov004_020e75d8(player, 1);
                player->unk_152 = 8;
            }
            player->unk_152--;
            if (player->unk_152 <= 0) {
                player->actor.flags &= ~ACTOR_FLAG_INTANGIBLE;
                player->unk_14C = func_ov004_020e8d00;
                player->unk_150 = 0;
                player->unk_152 = 0;
            }
        } break;
    }
}

void func_ov004_020e8a00(BtlPlayer01* player) {
    switch (player->unk_150) {
        case 0: {
            if (player->unk_152 == 0) {
                player->unk_140 = 3;
                BtlSprite_SetAnimFromTable(&player->unk_07C, 28, 1);
                BtlSprite_Restart(&player->unk_07C);
                BtlSe_PlayAtSubX(SEIDX_SHIKI_BTL_COUNTER01, player->actor.position.x);
                player->unk_152 = 30;
            }
            player->unk_152--;
            if (player->unk_152 <= 0) {
                player->unk_150++;
                player->unk_152 = 0;
            }
        } break;

        case 1: {
            if (player->unk_152 == 0) {
                BtlSprite_SetAnimFromTable(&player->unk_07C, 29, 1);
                player->unk_152++;
            }
            if (SpriteMgr_IsAnimationFinished(&player->unk_07C.sprite)) {
                player->unk_140 = 8;
                player->unk_14C = func_ov004_020e8394;
                player->unk_150 = 0;
                player->unk_152 = 0;
            }
        } break;
    }
}

void func_ov004_020e8b00(BtlPlayer01* player) {
    if (player->unk_152 == 0) {
        player->actor.flags |= ACTOR_FLAG_GUARDING;
        BtlSprite_SetAnimFromTable(&player->unk_07C, 30, 1);
        BtlSprite_Restart(&player->unk_07C);
        player->unk_152 = 30;
    }
    player->unk_152--;
    if (player->unk_152 <= 0) {
        player->actor.flags &= ~ACTOR_FLAG_GUARDING;
        player->unk_146 = 5;
        player->unk_14C = func_ov004_020e8394;
        player->unk_150 = 0;
        player->unk_152 = 0;
    }
}

void func_ov004_020e8b94(BtlPlayer01* player) {
    switch (player->unk_150) {
        case 0: {
            if (player->unk_152 == 0) {
                player->unk_140 = 7;
                BtlCmdQueue_SetPartnerJumping(1);
                BtlSprite_SetAnimFromTable(&player->unk_07C, 31, 1);
                player->unk_152++;
            }
            if (SpriteMgr_IsAnimationFinished(&player->unk_07C.sprite)) {
                player->unk_150++;
                player->unk_152 = 0;
            }
        } break;

        case 1: {
            if (player->unk_152 == 0) {
                BtlSprite_SetAnimFromTable(&player->unk_07C, 32, 0);
                BtlActor_SetJumpDuration(&player->actor, 0x2C);
                player->unk_152++;
            }
            if (player->actor.zVelocity >= 0) {
                player->unk_150++;
                player->unk_152 = 0;
            }
        } break;

        case 2: {
            if (player->unk_152 == 0) {
                BtlSprite_SetAnimFromTable(&player->unk_07C, 33, 0);
                player->unk_152 = 4;
            }
            player->actor.zVelocity = 0;
            player->unk_152--;
            if (player->unk_152 > 0) {
                func_ov004_020e79a8(player, 1, 1);
            } else {
                player->unk_14C = func_ov004_020e8d00;
                player->unk_150 = 0;
                player->unk_152 = 0;
            }
        } break;
    }
}

void func_ov004_020e8d00(BtlPlayer01* player) {
    switch (player->unk_150) {
        case 0: {
            if (player->unk_152 == 0) {
                gBattle->cmdCancelRequest = 1;
                player->unk_140           = 8;
                BtlCmdQueue_SetPartnerJumping(0);
                BtlSprite_SetAnimFromTable(&player->unk_07C, 34, 1);
                player->unk_152++;
            }
            if (player->actor.position.z >= 0) {
                player->unk_150++;
                player->unk_152 = 0;
            }
        } break;

        case 1: {
            if (player->unk_152 == 0) {
                BtlSprite_SetAnimFromTable(&player->unk_07C, 35, 1);
                player->unk_152++;
            }
            if (SpriteMgr_IsAnimationFinished(&player->unk_07C.sprite)) {
                player->unk_14C = func_ov004_020e8394;
                player->unk_150 = 0;
                player->unk_152 = 0;
            }
        } break;
    }
}

s32 BtlPlayer01_Init(TaskPool* pool, Task* task, void* args) {
    BtlPlayer01* player = task->data;

    MI_CpuSet(player, 0, sizeof(BtlPlayer01));
    BtlActor_Init(&player->actor, ACTOR_KIND_PLAYER);
    gBattle->partner           = &player->actor;
    player->unk_13C            = 0;
    player->unk_13E            = 0;
    player->unk_146            = 0;
    player->unk_148            = 0;
    player->unk_142            = 0;
    player->unk_144            = 0;
    player->actor.isFlipped    = 0;
    player->actor.position.x   = gBattle->stages[1].centerX;
    player->actor.position.y   = gBattle->stages[1].centerY;
    player->actor.position.z   = 0;
    player->actor.radius       = 0xC;
    player->actor.height       = 0x30;
    player->actor.centerHeight = 0x18;
    player->actor.attack       = BtlMgr_GetAttack(1);
    player->actor.defense      = BtlMgr_GetDefense(1);
    if (BtlAbility_IsActiveForPartner(1) != 0) {
        player->actor.attack += (s16)BtlAbility_GetPartnerValue(1);
    }
    if (BtlAbility_IsActiveForPartner(2) != 0) {
        player->actor.defense += (s16)BtlAbility_GetPartnerValue(2);
    }
    player->actor.baseArgs.power = player->actor.attack;
    player->unk_140              = 0;
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
    player->unk_14C = func_ov004_020e7a24;
    player->unk_150 = 0;
    player->unk_152 = 0;
    if (RNG_Next(2) != 0) {
        BtlSprite_LoadFromTable(1, &player->unk_07C, &Iden_BtlPly01, data_ov004_020f008c, 2, 34, 100);
    } else {
        BtlSprite_LoadFromTable(1, &player->unk_07C, &Iden_BtlPly01, data_ov004_020f008c, 3, 34, 100);
    }
    BtlHit_LoadSparkForActor(1, &player->unk_0DC, &player->actor);
    EasyTask_CreateTask(&gBattle->subPool, &Tsk_BtlArm_Doll, NULL, 0, NULL, &player->unk_140);
    return 1;
}

s32 BtlPlayer01_Update(TaskPool* pool, Task* task, void* args) {
    BtlPlayer01* player = task->data;

    switch (BtlActor_PopPendingCommand(&player->actor)) {
        case ACTOR_CMD_HIT:
            if (BtlAbility_IsActiveForPartner(55) != 0) {
                player->actor.zVelocity = -0x3800;
                player->unk_14C         = func_ov004_020e7c14;
                player->unk_150         = 0;
                player->unk_152         = 0;
            } else {
                player->unk_14C = func_ov004_020e7a84;
                player->unk_150 = 0;
                player->unk_152 = 0;
            }
            break;

        case ACTOR_CMD_KNOCKDOWN:
            if (!(player->actor.flags & ACTOR_FLAG_NO_RECOVERY) && !(player->actor.flags & ACTOR_FLAG_LAUNCHED) &&
                (BtlAbility_IsActiveForPartner(54) != 0))
            {
                player->actor.zVelocity = 0;
                player->unk_14C         = func_ov004_020e7a84;
                player->unk_150         = 0;
                player->unk_152         = 0;
            } else {
                player->unk_14C = func_ov004_020e7c14;
                player->unk_150 = 0;
                player->unk_152 = 0;
            }
            break;

        case ACTOR_CMD_GUARD:
            player->unk_14C = func_ov004_020e808c;
            player->unk_150 = 0;
            player->unk_152 = 0;
            break;

        case ACTOR_CMD_DEFEAT:
            player->unk_14C = func_ov004_020e81d0;
            player->unk_150 = 0;
            player->unk_152 = 0;
            break;

        case ACTOR_CMD_LEVEL_UP:
            player->unk_14C = func_ov004_020e8270;
            player->unk_150 = 0;
            player->unk_152 = 0;
            break;
    }

    if (player->unk_146 > 0) {
        player->unk_146--;
    }

    if (player->unk_14C != NULL) {
        player->unk_14C(player);
    }

    BtlActor_UpdateEffects(1, &player->actor);
    BtlActor_UpdatePhysics(&player->actor);
    BtlPlayerUtil_UpdateRegen(1, &player->unk_148);
    BtlPlayerUtil_UpdateAuraInvincibility(1);
    BtlSprite_Update(&player->unk_07C);
    BtlSprite_Update(&player->unk_0DC);
    func_ov004_020e7464(player);
    return 1;
}

s32 BtlPlayer01_Render(TaskPool* pool, Task* task, void* args) {
    BtlPlayer01* player = task->data;

    BtlActor_Render(&player->actor, &player->unk_07C);
    BtlHit_DrawSparkOnActor((BattleSprite*)&player->unk_0DC, &player->actor);
    return 1;
}

s32 BtlPlayer01_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlPlayer01* player = task->data;

    BtlSprite_Release(&player->unk_07C);
    BtlSprite_Release(&player->unk_0DC);
    return 1;
}

s32 BtlPlayer01_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages stages = {
        .initialize = BtlPlayer01_Init,
        .update     = BtlPlayer01_Update,
        .render     = BtlPlayer01_Render,
        .cleanup    = BtlPlayer01_Destroy,
    };
    if (BtlMgr_IsStageFrozen(stage) != 0) {
        return 1;
    }
    return stages.iter[stage](pool, task, args);
}
