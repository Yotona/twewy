#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlCollision.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/BtlEnm/BtlEnm026.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Battle/Psych/BtlBadgeActor.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Engine/Core/System.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "Engine/Sound/SndMgr.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "SpriteMgr.h"

#include <nitro/math.h>
#include <nitro/mi/cpumem.h>

static void func_ov015_0212736c(BtlEnm026*);
static void func_ov015_02127594(BtlEnm026*);
static s32  func_ov015_021275fc(TaskPool* pool, Task* task, void* args, s32 stage);
static char data_ov015_021284d4[44];

const TaskHandle Tsk_BtlEnm026_UG = {data_ov015_021284d4, func_ov015_021275fc, 0x1F4};

static char data_ov015_021284d4[44] = "Tsk_BtlEnm026_UG";

static void func_ov015_02126fd8(BtlEnm026* data) {
    BattleActor* player = gBattle->player;

    switch (data->unk_1C2) {
        case 0:
            BtlSprite_SetAnimFromTable(&data->base.sprite, 2, 0);
            BtlEnmAi_PlaySe(&data->base, 0x27F);
            data->unk_1C2 = data->unk_1C2 + 1;
            return;

        case 1: {
            s32 angle;
            s16 sin;
            s16 cos;
            s32 mag;
            s32 tx;

            tx    = player->position.x + ((player->position.x > data->base.actor.position.x) ? -0x50000 : 0x50000);
            angle = FX_Atan2Idx(player->position.y - data->base.actor.position.y, tx - data->base.actor.position.x) >> 4;
            sin   = FX_SinCosTable_[angle * 2 + 1];
            cos   = FX_SinCosTable_[angle * 2];
            mag   = FX_Mul(ABS(sin), 0x2000);
            mag += 0x1000;
            data->unk_1E8               = FX_Mul(sin, mag);
            data->unk_1EC               = FX_Mul(cos, mag);
            data->base.actor.position.x = data->base.actor.position.x + data->unk_1E8;
            data->base.actor.position.y = data->base.actor.position.y + data->unk_1EC;
            BtlEnmAi_SetFacing(&data->base, (data->unk_1E8 > 0) ? 1 : 0);
            if (data->base.actor.position.x < player->position.x - 0x5A000 ||
                data->base.actor.position.x > player->position.x + 0x5A000 ||
                data->base.actor.position.y < player->position.y - 0xA000 ||
                data->base.actor.position.y > player->position.y + 0xA000)
            {
                return;
            }
            BtlSprite_SetAnimFromTable(&data->base.sprite, 0xA, 1);
            data->unk_1C2 = data->unk_1C2 + 1;
            data->unk_1C0 = 2;
            return;
        }

        case 2: {
            s32 dx;

            BtlEnmAi_FacePlayer(&data->base);
            if (SpriteMgr_IsAnimationFinished(&data->base.sprite.sprite) == 0) {
                return;
            }
            data->unk_1C0 = data->unk_1C0 - 1;
            if (data->unk_1C0 >= 0) {
                Sprite_Restart(&data->base.sprite.sprite);
                return;
            }
            BtlSprite_SetAnimFromTable(&data->base.sprite, 0xB, 0);
            data->unk_1C2 = data->unk_1C2 + 1;
            dx            = player->position.x - data->base.actor.position.x;
            data->unk_1C0 = ABS(dx) / 0x8000 + 5;
            BtlEnmAi_PlaySe(&data->base, 0x280);
            return;
        }

        case 3: {
            s32 dy;
            s32 h;

            data->base.actor.position.x += (data->base.sprite.flags & BTL_SPRITE_FLAG_FLIPPED) ? 0x8000 : -0x8000;
            dy = player->position.y - data->base.actor.position.y;
            if (dy > 0x800) {
                dy = 0x800;
            } else if (dy < -0x800) {
                dy = -0x800;
            }
            data->base.actor.position.y = data->base.actor.position.y + dy;
            h                           = BtlHit_GetAttackInfo(0xB8);
            if (BtlHit_AttackAt(h, &data->base.actor.baseArgs, data->base.actor.position.x, data->base.actor.position.y,
                                data->base.actor.position.z) == BTL_HIT_RESULT_LANDED)
            {
                data->unk_1F0 = 0;
            }
            data->unk_1C0 = data->unk_1C0 - 1;
            if (data->unk_1C0 >= 0) {
                return;
            }
            data->unk_1E8 = (data->base.sprite.flags & BTL_SPRITE_FLAG_FLIPPED) ? 0x8000 : -0x8000;
            BtlSprite_SetAnimFromTable(&data->base.sprite, 0xC, 1);
            data->unk_1C2 = data->unk_1C2 + 1;
            return;
        }

        case 4:
            func_ov003_020ccf1c(&data->unk_1E8, -0x400);
            data->base.actor.position.x = data->base.actor.position.x + data->unk_1E8;
            if (data->unk_1E8 != 0) {
                return;
            }
            data->unk_1F0 = data->unk_1F0 - 1;
            if (data->unk_1F0 <= 0) {
                func_ov015_02125a64(data, (s32)func_ov015_0212736c);
            } else {
                func_ov015_02125a64(data, (s32)func_ov015_02126fd8);
            }
            return;
    }
}

static void func_ov015_0212736c(BtlEnm026* data) {
    if (data_ov015_02128500.variant == 0x11 && data->unk_1D8 == 1) {
        s32 count;

        data->unk_1D8 = 0;
        count         = RNG_Next(3) + 3;
        data->unk_1F0 = count;
        func_ov015_02125a64(data, (s32)func_ov015_02126fd8);
        return;
    }
    if (data_ov015_02128500.flag08 != 0 || data_ov015_02128500.result10 == -1) {
        if (data->unk_1D4 == 1 && data->unk_1E4 == 0) {
            BtlEnmAi_PlaySe(&data->base, 0x27A);
            data->unk_1E4 = 1;
        }
        func_ov015_02125a64(data, (s32)func_ov015_02127594);
        return;
    }
    if (data_ov015_02128500.variant == 0xB) {
        return;
    }
    switch (data->unk_1C2) {
        case 0:
            BtlSprite_SetAnimFromTable(&data->base.sprite, 0, 0);
            data->unk_1C2 = data->unk_1C2 + 1;
            data->unk_1C0 = BtlEnmAi_RollIdleTime(&data->base);
            break;

        case 1: {
            s32 r;
            s16 sin;
            s16 cos;

            data->unk_1C0 = data->unk_1C0 - 1;
            if (data->unk_1C0 >= 0) {
                return;
            }
            BtlSprite_SetAnimFromTable(&data->base.sprite, 2, 0);
            r             = RNG_Next(0xFFFF);
            sin           = COS2(FX_SinCosTable_, r);
            cos           = SIN2(FX_SinCosTable_, r);
            data->unk_1E8 = FX_Mul(sin, data->unk_1D0);
            data->unk_1EC = FX_Mul(cos, data->unk_1D0) >> 1;
            BtlEnmAi_SetFacing(&data->base, (data->unk_1E8 > 0) ? 1 : 0);
            data->unk_1C2 = data->unk_1C2 + 1;
            data->unk_1C0 = RNG_Next(data->base.idleBase);
            break;
        }

        case 2:
            data->base.actor.position.x = data->base.actor.position.x + data->unk_1E8;
            data->base.actor.position.y = data->base.actor.position.y + data->unk_1EC;
            data->unk_1C0               = data->unk_1C0 - 1;
            if (data->unk_1C0 < 0) {
                data->unk_1C2 = 0;
            }
            break;
    }
}

static void func_ov015_02127594(BtlEnm026* data) {
    if (data_ov015_02128500.result10 != -1) {
        BtlSprite_SetAnimFromTable(&data->base.sprite, 2, 0);
    } else {
        BtlSprite_SetAnimFromTable(&data->base.sprite, 3, 0);
    }
    data->base.actor.position.x += data->unk_1D0;
    BtlEnmAi_SetFacing(&data->base, (data->unk_1D0 > 0) ? 1 : 0);
}

static s32 func_ov015_021275fc(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlEnm026* data = task->data;
    s32        ret  = 1;

    switch (stage) {
        case 0:
            MI_CpuSet(data, 0, 0x1F4);
            func_ov015_02125a8c(0, data, args, (s32)func_ov015_0212736c);
            break;

        case 1:
            ret = func_ov015_02125b08(data);
            break;

        case 2:
            BtlEnmAi_Render(&data->base);
            break;

        case 3:
            data_ov015_02128500.initialized = 0;
            BtlEnmAi_ReleaseMain(&data->base);
            break;
    }
    return ret;
}

void func_ov015_02127690(BtlEnm026* data) {
    if (BtlEnmMgr_IsSubScreen(&data->base.sprite) == 0) {
        if (data->unk_1D4 == 1) {
            data_ov015_02128500.unk_28 = data->base.spriteIndex;
        }
    }
}

void func_ov015_021276c4() {}

void func_ov015_021276c8(void) {
    if (data_ov015_02128500.unk_24 == 0) {
        BattleBadgeActor* badge = BtlList_GetHead(&gBattle->badges);
        badge                   = BtlList_GetNext(&badge->node);
        while (badge != 0) {
            if (badge->remaining < badge->total) {
                u32 state = badge->state;
                if (state != 4) {
                    data_ov015_02128500.unk_24 = (u32)badge;
                    return;
                }
            }
            badge = BtlList_GetNext(&badge->node);
        }
        return;
    }
    BtlBadgeActor_Request(data_ov015_02128500.unk_24, 4);
    data_ov015_02128500.unk_24 = 0;
}

void func_ov015_02127758(BtlEnm026* data) {
    data_ov015_02128500.flag08 = 0;
    data_ov015_02128500.unk_1E = 5;
    data_ov015_02128500.unk_20 = 0;
    if (BtlEnmMgr_IsSubScreen(&data->base.sprite) == 0) {
        return;
    }
    func_ov003_020ccec0(&data->base.actor, 1);
    data->base.actor.damageTakenPercent = 0;
}

void func_ov015_021277a4(BtlEnm026* data) {
    if (BtlEnmMgr_IsSubScreen(&data->base.sprite) == 0 && data_ov015_02128500.flag08 == 0) {
        if (data_ov015_02128500.unk_20 != 0) {
            if (gBattle->comboCount != 0) {
                return;
            }
            data_ov015_02128500.unk_20 = 0;
            data_ov015_02128500.unk_1E = data_ov015_02128500.unk_1E - 1;
            if (data_ov015_02128500.unk_1E > 0) {
                return;
            }
            if (data->base.actor.currentHp != 0) {
                if (data->base.partner->actor.currentHp != 0) {
                    data_ov015_02128500.result10 = -1;
                }
            }
            return;
        }
        if (gBattle->comboCount != 0) {
            data_ov015_02128500.unk_20 = 1;
        }
        return;
    }
    func_ov003_020ccec0(&data->base.actor, 1);
    data->base.actor.damageTakenPercent = 0;
}

void func_ov015_0212786c(BtlEnm026* data) {
    BtlEnm026* twin;

    if (BtlEnmMgr_IsSubScreen(&data->base.sprite) == 0) {
        return;
    }
    twin = data->base.partner->unk_188;
    if (data_ov015_02128500.unk14 == 2) {
        func_ov015_02125a64(twin, (s32)func_ov015_02125e5c);
    }
}

void func_ov015_021278b0(BtlEnm026* data) {
    if (BtlEnmMgr_IsSubScreen(&data->base.sprite) == 0) {
        return;
    }
    if (data->unk_1D4 != 1) {
        return;
    }
    func_ov015_02125d0c(data, 2, &Tsk_BtlEnm026_UG, &Tsk_BtlEnm026_RG);
}

void func_ov015_021278f8(BtlEnm026* data) {
    if (data->base.actor.pendingCommand == ACTOR_CMD_DEFEAT && (data->base.actor.flags & ACTOR_FLAG_KILLED)) {
        data_ov015_02128500.counter1C = data_ov015_02128500.counter1C + 1;
        data->unk_1D4                 = (data_ov015_02128500.counter1C > 2) ? 1 : 3;
        return;
    }
    data->unk_1D4 = 3;
}

void func_ov015_02127950(BtlEnm026* data) {
    data_ov015_02128500.flag08 = 0;
    data->base.flags196.raw &= ~0x2;
}

void func_ov015_02127974(BtlEnm026* data) {
    if ((u32)(data_ov015_02128500.unk14 - 1) > 1) {
        return;
    }
    if (BtlEnmMgr_IsSubScreen(&data->base.sprite) != 0) {
        data->base.flags196.raw |= 0x2;
    }
    data->unk_1D8 = 1;
}

void func_ov015_021279c0(BtlEnm026* data) {
    if (BtlEnmMgr_IsSubScreen(&data->base.sprite) == 0 && data->unk_1D4 == 1) {
        data->base.actor.flags |= ACTOR_FLAG_NO_TARGET_MARKER | ACTOR_FLAG_HIDDEN;
        data->base.flags18C |= 0x1;
        return;
    }
    data->base.flags196.raw &= ~0x2;
}

void func_ov015_02127a14(BtlEnm026* data) {
    BtlEnm026* twin;

    if (BtlEnmMgr_IsSubScreen(&data->base.sprite) == 0) {
        return;
    }
    twin = data->base.partner->unk_188;
    twin->base.flags18C |= 0x1;
    if (data->base.sprite.animTableIndex != 0) {
        twin->base.flags18C &= ~0x1;
    }
}

void func_ov015_02127a60(BtlEnm026* data) {
    data->base.flags196.raw |= 0x200;
}

void func_ov015_02127a74(BtlEnm026* data) {
    BtlCollision_SetDisabled(&data->base.collider, 1);
    if (BtlEnmMgr_IsSubScreen(&data->base.sprite) == 0) {
        return;
    }
    if (data->unk_1D4 != 1) {
        return;
    }
    func_ov015_02125d0c(data, 5, &Tsk_BtlEnm026_UG, NULL);
}

void func_ov015_02127ac4(BtlEnm026* data) {
    BtlEnm026* twin;
    BtlEnm026* node;

    if (data->unk_1D4 != 1) {
        if (func_ov015_02125c94(data) != 0) {
            data->unk_1CC = 0;
        }
    }
    if (BtlEnmMgr_IsSubScreen(&data->base.sprite) != 0) {
        twin = data->base.partner->unk_188;
        BtlSprite_SetPaletteMode(&twin->base.sprite, BTL_SPRITE_PALETTE_OWN);
        if ((u32)(data_ov015_02128500.unk14 - 1) <= 1) {
            BtlSprite_SetPaletteMode(&twin->base.sprite, BTL_SPRITE_PALETTE_FLICKER);
        }
        if (data->unk_1C4 != (void (*)(BtlEnm026*))data->unk_1C8) {
            return;
        }
        if (RNG_Next(data->base.subIdleBase) == 0) {
            func_ov015_02125a64(data, (s32)func_ov015_02125f48);
        }
    }
    if (data->unk_1D4 != 1 || data_ov015_02128500.unk14 != 3) {
        return;
    }
    node = BtlList_GetHead(&gBattle->enemiesMain);
    while (node != 0) {
        BtlEnmAi_Defeat(&node->base);
        node = BtlList_GetNext(&node->base.node);
    }
}

void func_ov015_02127bc0(BtlEnm026* data) {
    data->unk_1D0 = data->unk_1D0 * 2;
}

void func_ov015_02127bd0(BtlEnm026* data) {
    if (BtlEnmMgr_IsSubScreen(&data->base.sprite) == 0) {
        return;
    }
    if (data->unk_1D4 != 1) {
        return;
    }
    func_ov015_02125d0c(data, 2, &Tsk_BtlEnm026_UG, &Tsk_BtlEnm026_RG);
}

void func_ov015_02127c18(BtlEnm026* data) {
    if (data->base.actor.pendingCommand != ACTOR_CMD_DEFEAT) {
        return;
    }
    if (BtlEnmMgr_IsSubScreen(&data->base.sprite) != 0) {
        return;
    }
    if (data->unk_1D4 == data_ov015_02128500.counter1C + 1) {
        data_ov015_02128500.counter1C++;
    } else {
        data_ov015_02128500.result10 = -1;
    }
}

void func_ov015_02127c68(BtlEnm026* data) {
    data_ov015_02128500.flag08 = 0;
    BtlSprite_SetAnimFromTable(&data->base.sprite, 1, 0);
    data->base.flags196.raw &= ~0x2;
}

void func_ov015_02127ca0(BtlEnm026* data) {
    s32 flag;

    data->base.actor.pendingCommand = ACTOR_CMD_NONE;
    if ((u32)data_ov015_02128500.unk14 - 1 <= 2) {
        data_ov015_02128500.result10 = -1;
    }
    flag = SystemStatusFlags.unk_10 != 0;
    if (flag == 0) {
        return;
    }
    if (gBattle->state != BATTLE_STATE_FIGHT) {
        return;
    }
    if (data_ov015_02128500.result10 == -1) {
        return;
    }
    BtlActor_SetPendingCommand(&data->base.actor, ACTOR_CMD_DEFEAT);
    if (BtlEnmMgr_IsSubScreen(&data->base.sprite) == 0) {
        data->base.actor.flags |= ACTOR_FLAG_KILLED;
    }
    if (SndMgr_IsSEPlaying(SEIDX_SE_026_VOC_IBIKI) == 0) {
        return;
    }
    SndMgr_StopPlayingSE(SEIDX_SE_026_VOC_IBIKI);
}

void func_ov015_02127d64(void) {
    data_ov015_02128500.timer18   = 0x258;
    data_ov015_02128500.seconds1A = data_ov015_02128500.timer18 / 60;
    data_ov015_02128500.flag08    = 0;
}

void func_ov015_02127da4(BtlEnm026* data) {
    s32 q;

    if (BtlEnmMgr_IsSubScreen(&data->base.sprite) != 0 || data->unk_1D4 != 1) {
        return;
    }
    if (gBattle->state != BATTLE_STATE_FIGHT) {
        return;
    }
    if (data->base.actor.flags & ACTOR_FLAG_DEFEATED) {
        return;
    }
    data_ov015_02128500.timer18 = data_ov015_02128500.timer18 - 1;
    {
        s32 t = data_ov015_02128500.timer18;
        if (t > 0) {
            q = t / 60;
        } else {
            q = 0;
        }
    }
    data_ov015_02128500.seconds1A = q + 1;
    if (data_ov015_02128500.timer18 >= 0) {
        return;
    }
    data_ov015_02128500.timer18   = 0;
    data_ov015_02128500.seconds1A = 0;
    data_ov015_02128500.result10  = -1;
}

void func_ov015_02127e5c(BtlEnm026* data) {
    data->base.actor.flags |= ACTOR_FLAG_IGNORES_HITS;
    data->base.flags196.raw &= ~0x2;
}

void func_ov015_02127e7c(BtlEnm026* data) {
    BtlEnm026* twin = data->base.partner->unk_188;

    data->unk_1DC = data->unk_1DC - 1;
    if (data->unk_1DC == 0) {
        func_ov003_020ccf1c(&data->unk_1D0, 0x100);
        func_ov003_020ccf1c(&twin->unk_1D0, 0x100);
        data->base.actor.flags |= ACTOR_FLAG_IGNORES_HITS;
        twin->base.actor.flags |= ACTOR_FLAG_IGNORES_HITS;
    } else if (data->unk_1DC < 0) {
        data->unk_1DC = 0;
    }

    if (data_ov015_02128500.unk14 == 7) {
        if (twin->base.actor.flags & ACTOR_FLAG_IGNORES_HITS) {
            twin->base.actor.flags &= ~ACTOR_FLAG_IGNORES_HITS;
            data->unk_1DC = 0xF;
            return;
        }
    }
    if (data_ov015_02128500.unk14 != 1 && data_ov015_02128500.unk14 != 2 && data_ov015_02128500.unk14 != 7) {
        return;
    }
    if (twin->unk_1DC > 0) {
        func_ov015_02125a64(data, (s32)func_ov015_02125e5c);
        func_ov015_02125a64(twin, (s32)func_ov015_02125e5c);
        twin->unk_1D8 = 0;
        data->unk_1D8 = 0;
        twin->unk_1DC = 0;
        data->unk_1DC = 0;
        data->base.actor.flags |= ACTOR_FLAG_IGNORES_HITS;
        twin->base.actor.flags |= ACTOR_FLAG_IGNORES_HITS;
    }
}

void func_ov015_02127f90(BtlEnm026* data) {
    if (data_ov015_02128500.unk14 == 3) {
        data_ov015_02128500.result10 = -1;
    }
    if (gBattle->microphone.detected == 0) {
        return;
    }
    if (gBattle->state == BATTLE_STATE_FIGHT) {
        data->base.actor.pendingCommand = ACTOR_CMD_DEFEAT;
    }
}
