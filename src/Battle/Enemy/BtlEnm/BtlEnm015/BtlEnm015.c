#include "Battle/Enemy/BtlEnm/BtlEnm015.h"
#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlCollision.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include "Engine/Math/Random.h"
#include "SpriteMgr.h"

#include <nitro/mi/cpumem.h>

static void func_ov013_02125eb4(BtlEnm015*);

static const BinIdentifier data_ov013_02127484 = {3, "Apl_Hor/Grp_BtlEnm015.bin"};
static const BinIdentifier data_ov013_0212748c = {3, "Apl_Hor/Grp_BtlEnm015b.bin"};
static const BinIdentifier data_ov013_02127494 = {3, "Apl_Hor/Grp_BtlEnm015a.bin"};

static const BattleSpriteAnim data_ov013_02127454[2] = {
    {0x10, 0x12, 0x11, 0},
    {0x16, 0x18, 0x17, 0},
};

static const BattleSpriteAnim data_ov013_0212749c[8] = {
    {0x1, 0x3, 0x2, 0},
    {0x4, 0x6, 0x5, 0},
    {0x4, 0x6, 0x5, 1},
    {0x4, 0x6, 0x5, 2},
    {0x7, 0x9, 0x8, 0},
    {0x7, 0x9, 0x8, 1},
    {0x7, 0x9, 0x8, 2},
    {0xA, 0xC, 0xB, 0},
};

const BattleSpriteAnim data_ov013_021274dc[2] = {
    { 0xD,  0xF,  0xE, 0},
    {0x13, 0x15, 0x14, 0},
};

static const BattleSpriteDesc data_ov013_02127444 = {&data_ov013_02127484, data_ov013_0212749c, 0, 0x19, 0x2BC};

static const BattleSpriteDesc data_ov013_02127474 = {&data_ov013_0212748c, data_ov013_0212749c, 0, 0x19, 0x2BC};

static const BattleSpriteDesc data_ov013_02127464 = {&data_ov013_02127494, data_ov013_0212749c, 0, 0x19, 0x2C8};

const BattleSpriteDesc* data_ov013_02127540[3] = {
    &data_ov013_02127444,
    &data_ov013_02127474,
    &data_ov013_02127464,
};

s32 data_ov013_02127644;

s32 data_ov013_02127640;

BinIdentifier* func_ov013_021256c0(s32 index) {
    return (BinIdentifier*)&data_ov013_02127484 + index;
}

u16 func_ov013_021256d0(s32 index) {
    return data_ov013_02127540[index]->paletteEntry;
}

BattleSpriteAnim* func_ov013_021256e4(void) {
    return data_ov013_02127454;
}

void func_ov013_021256f0(BtlEnm015* arg0, u16 arg1, void* arg2, void* arg3, void* arg4) {
    Enm015Spawn spawn;
    MI_CpuSet(&spawn, 0, sizeof(spawn));
    spawn.unk_00 = arg0;
    spawn.unk_04 = arg1;
    spawn.unk_08 = (s32)arg2;
    spawn.unk_0C = (s32)arg3;
    spawn.unk_10 = (s32)arg4;

    TaskPool* pool;
    if (BtlEnmMgr_IsSubScreen(&arg0->base.sprite) == 0) {
        pool = &gBattle->mainPool;
    } else {
        pool = &gBattle->subPool;
    }

    if (arg1 != 0) {
        EasyTask_CreateTask(pool, &Tsk_BtlEnm015_Eff, NULL, 0, NULL, &spawn);
    } else {
        EasyTask_CreateTask(pool, &Tsk_BtlEnm015_EffStampSub, NULL, 0, NULL, &spawn);
    }
}

void func_ov013_021257a4(BtlEnm015* arg0, s32 arg1) {
    Enm015Spawn spawn;
    MI_CpuSet(&spawn, 0, sizeof(spawn));
    spawn.unk_14 = (arg1 != 0);
    spawn.unk_00 = arg0;
    spawn.unk_08 = arg0->base.actor.position.x;
    spawn.unk_0C = arg0->base.actor.position.y;

    TaskPool* pool;
    if (BtlEnmMgr_IsSubScreen(&arg0->base.sprite) == 0) {
        pool = &gBattle->mainPool;
    } else {
        pool = &gBattle->subPool;
    }
    EasyTask_CreateTask(pool, &Tsk_BtlEnm015_EffStamp, NULL, 0, NULL, &spawn);
}

void func_ov013_02125838(BtlEnm015* arg0) {
    TaskPool* pool;

    if (BtlEnmMgr_IsSubScreen(&arg0->base.sprite) != 0) {
        if (data_ov013_02127640 != -1) {
            return;
        }
        pool                = &gBattle->subPool;
        data_ov013_02127640 = EasyTask_CreateTask(pool, &Tsk_BtlEnm015_Shake, NULL, 0, NULL, arg0);
    } else {
        if (data_ov013_02127644 != -1) {
            return;
        }
        pool                = &gBattle->mainPool;
        data_ov013_02127644 = EasyTask_CreateTask(pool, &Tsk_BtlEnm015_Shake, NULL, 0, NULL, arg0);
    }
}

static s16 func_ov013_021258f0(BtlEnm015* arg0) {
    s16 maxHp = arg0->base.actor.maxHp;
    s16 v     = arg0->unk_1D6;
    s32 ten   = maxHp / 10;
    s32 diff  = maxHp - (v + 1);

    if (diff <= 0) {
        return (s16)((RNG_Next(3) + 2) * 0x3C);
    }

    s32 ratio = diff / ten;
    if (ratio >= 8) {
        return (s16)((RNG_Next(7) + 0x11) * 0x3C);
    }
    if (ratio >= 6) {
        return (s16)((RNG_Next(5) + 0xA) * 0x3C);
    }
    if (ratio >= 4) {
        return (s16)((RNG_Next(5) + 6) * 0x3C);
    }
    if (ratio >= 1) {
        return (s16)((RNG_Next(3) + 4) * 0x3C);
    }
    return (s16)((RNG_Next(3) + 2) * 0x3C);
}

s32 func_ov013_02125a04(BtlEnm015* arg0, s32 arg1, s32 arg2, s32 arg3) {
    arg0->unk_1D8--;
    arg0->unk_1DA--;

    if (RNG_Next(arg3) == 0) {
        return 0;
    }

    if (arg0->unk_1D8 < 0) {
        arg0->unk_1D8 = func_ov013_021258f0(arg0);

        if (BtlEnmMgr_IsSubScreen(&arg0->base.sprite) != 0) {
            if (BtlEnmAi_ClaimSubAttackSlot(arg0) == 0) {
                return 0;
            }
        } else {
            s16 x = BtlStage_ToScreenX(0, arg0->base.actor.position.x);
            if (x >= 0xDC || x <= 0x1E) {
                return 0;
            }
            if (BtlStage_ToScreenY(0, arg0->base.actor.position.y, arg0->base.actor.position.z) <= 0x32) {
                return 0;
            }
        }
        func_ov013_02125b64(arg0, arg1);
        return 1;
    }

    if (arg0->unk_1DA < 0) {
        if (BtlEnmMgr_IsSubScreen(&arg0->base.sprite) != 0) {
            arg0->unk_1DA = (s16)(arg0->base.subIdleBase + RNG_Next(arg0->base.subAttackChance));
            if (BtlEnmAi_ClaimSubAttackSlot(arg0) == 0) {
                return 0;
            }
        } else {
            arg0->unk_1DA = (s16)(arg0->base.idleBase + RNG_Next(arg0->base.attackChance));
        }
        func_ov013_02125b64(arg0, arg2);
        return 1;
    }

    return 0;
}

void func_ov013_02125b64(BtlEnm015* arg0, s32 arg1) {
    BtlEnmAi_ResetState(&arg0->base);
    arg0->unk_1C4 = (void (*)(BtlEnm015*))arg1;
    arg0->unk_1C2 = 0;
    arg0->unk_1C0 = 0;
}

void func_ov013_02125b8c(s32 arg0, BtlEnm015* data, s32 arg2, s32 arg3) {
    data->unk_1CC = 1;
    data->unk_1C8 = arg3;
    BtlEnmMgr_InitActor(&data->base, (void*)arg2);
    data->base.actor.flags |= ACTOR_FLAG_UNCLAMPED_X;

    BattleSpriteDesc*  variant = data_ov013_02127540[data->base.spriteIndex];
    BattleEnemyParams* r4      = BtlEnmMgr_GetParams(&data->base);

    BattleSpriteAnimation anim;
    BtlSprite_InitAnim(&anim.anim, arg0, variant->iden);
    BattleSpriteAnim* animTable = variant->table;
    BattleSpriteAnim* entry     = &animTable[variant->entry];
    anim.anim.unk_1E            = (s16)(variant->charTiles << 5);
    anim.anim.bits_10_11        = 1;
    anim.anim.unk_20            = variant->paletteEntry;
    anim.anim.unk_1C            = entry->charDataIndex;
    anim.anim.unk_26            = entry->cellDataIndex;
    anim.anim.unk_28            = entry->animDataIndex;
    anim.anim.unk_22            = 2;
    anim.anim.animIndex         = entry->animIndex + 1;
    anim.animTable              = animTable;
    BtlSprite_Load(&data->base.sprite, &anim);
    BtlSprite_SetAnimFromTable(&data->base.sprite, 0, 0);

    BtlHit_LoadSparkForActor(arg0, &data->base.subSprite, &data->base.actor);
    BtlEnmAi_AddToList(&data->base);
    if (arg0 == 0) {
        BtlCollision_Add(&data->base.collider, 1, r4->collisionRadius, r4->collisionHeight);
    }
    BtlEnmAi_SetFacing(&data->base, 0);

    data->unk_1D8 = (s16)((RNG_Next(7) + 0x11) * 0x3C);
    {
        s16 timer;
        if (arg0 == 0) {
            timer = data->base.idleBase + RNG_Next(data->base.attackChance);
        } else {
            timer = data->base.subIdleBase + RNG_Next(data->base.subAttackChance);
        }
        data->unk_1DA = timer;
    }
    data_ov013_02127644 = -1;
    data_ov013_02127640 = -1;
}

s32 func_ov013_02125d24(BtlEnm015* arg0) {
    switch (BtlActor_PopPendingCommand(&arg0->base.actor)) {
        case ACTOR_CMD_NONE:
            break;
        case ACTOR_CMD_HIT: {
            arg0->unk_1D6 = (s16)(arg0->unk_1D6 + (s16)(arg0->unk_1D4 - arg0->base.actor.currentHp));
        } break;
        case ACTOR_CMD_KNOCKDOWN:
            break;
        case ACTOR_CMD_DEFEAT: {
            BtlCollision_SetDisabled(&arg0->base.collider, 1);
            if (arg0->base.flags18C & 0x10) {
                arg0->base.flags18C |= 0x20;
            } else {
                func_ov013_02125b64(arg0, (s32)func_ov013_02125eb4);
            }
        } break;
        case ACTOR_CMD_HOLD:
            break;
        case ACTOR_CMD_RELEASE:
            break;
        case ACTOR_CMD_FEAT:
            func_ov013_02125b64(arg0, (s32)func_ov013_02125ed0);
            break;
    }

    arg0->unk_1D4 = arg0->base.actor.currentHp;
    if (arg0->unk_1C4 != NULL) {
        arg0->unk_1C4(arg0);
    }
    if (BtlEnmMgr_IsSubScreen(&arg0->base.sprite) != 0) {
        BtlEnmAi_UpdateSub(&arg0->base);
    } else {
        BtlEnmAi_UpdateMain(&arg0->base);
    }
    if (gBattle->state == BATTLE_STATE_FIGHT && BtlEnmMgr_IsSpecialActive() == 0 && arg0->base.sprite.animTableIndex == 0) {
        u16 diff;
        if (SpriteMgr_IsFrameFinished(&arg0->base.sprite.sprite)) {
            diff = arg0->base.sprite.sprite.currentFrame - arg0->base.sprite.sprite.loopFrame + 1;
        } else {
            diff = arg0->base.sprite.sprite.currentFrame - arg0->base.sprite.sprite.loopFrame;
        }
        if (diff == 4) {
            BtlEnmAi_PlaySe(&arg0->base, 0x223);
        }
    }
    func_ov003_020ccea8(&arg0->base.actor, &arg0->base.sprite);
    return arg0->unk_1CC;
}

void func_ov013_02125e90(BtlEnm015* arg0) {
    if (BtlEnmAi_UpdateEntrance(&arg0->base) != 0) {
        return;
    }
    func_ov013_02125b64(arg0, arg0->unk_1C8);
}

static void func_ov013_02125eb4(BtlEnm015* arg0) {
    if (func_ov003_020ccfec(&arg0->base) == 0) {
        arg0->unk_1CC = 0;
    }
}

void func_ov013_02125ed0(BtlEnm015* arg0) {
    if (BtlEnmAi_UpdateSpecialWait(&arg0->base, 0, 5) != 0) {
        return;
    }
    func_ov013_02125b64(arg0, arg0->unk_1C8);
}

void func_ov013_02125efc(BtlEnm015* arg0) {
    if (BtlEnmAi_IsInvisible(&arg0->base) != 0) {
        return;
    }
    BtlEnmAi_SetFacing(&arg0->base, 0);
    BtlEnmAi_UpdateAffine(&arg0->base);

    s32 x                       = arg0->base.actor.position.x;
    s32 y                       = arg0->base.actor.position.y;
    arg0->base.actor.position.x = x + 0xC000;
    arg0->base.actor.position.y += 0xA000;
    if (arg0->base.actor.flags & ACTOR_FLAG_TOUCHED) {
        arg0->base.actor.flags &= ~ACTOR_FLAG_TOUCHED;
    }

    if (gBattle->paused != 0 && arg0->base.sprite.paletteMode == BTL_SPRITE_PALETTE_FLASH) {
        BtlSprite_SetPaletteMode(&arg0->base.sprite, BTL_SPRITE_PALETTE_OWN);
        BtlActor_Render(&arg0->base.actor, &arg0->base.sprite);
        BtlSprite_SetPaletteMode(&arg0->base.sprite, BTL_SPRITE_PALETTE_FLASH);
    } else {
        BtlActor_Render(&arg0->base.actor, &arg0->base.sprite);
    }

    arg0->base.actor.position.x = x;
    arg0->base.actor.position.y = y;
    if (BtlHit_CanDrawSpark() != 0) {
        BtlHit_DrawSparkOnActor(&arg0->base.subSprite, &arg0->base.actor);
    }
}
