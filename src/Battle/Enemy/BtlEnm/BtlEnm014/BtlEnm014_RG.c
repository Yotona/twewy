#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/BtlEnm/BtlEnm014.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "SpriteMgr.h"

#include <nitro/math.h>
#include <nitro/mi/cpumem.h>

static void func_ov012_02125de4(BtlEnm014*);
static void func_ov012_021265a4(BtlEnm014*);
static void func_ov012_0212684c(BtlEnm014*);
static s32  func_ov012_02126968(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlEnm014_RG = {"Tsk_BtlEnm014_RG", func_ov012_02126968, 0x1E8};

static const s32 data_ov012_0212794c[4] = {0x64, 0x32, 0x32, 0x41};

static s32 func_ov012_02125c48(BtlEnm014* data) {
    s32 flag = (RNG_Next(data->base.subIdleRange) == 0);

    data->unk_1E0.half.lo = data->unk_1E0.half.lo - 1;
    data->unk_1E0.half.hi = data->unk_1E0.half.hi - 1;

    if (BtlEnmAi_ClaimSubAttackSlot(data) != 0 && data->unk_1E0.half.hi < 0 && flag != 0) {
        data->unk_1E0.half.hi = data->base.subIdleBase + RNG_Next(data->base.subAttackChance);
        if (RNG_Next(0x64) < data_ov012_0212794c[data->base.spriteIndex]) {
            func_ov012_02125768(data, func_ov012_02125de4);
        } else {
            func_ov012_02125768(data, func_ov012_021265a4);
        }
        return 1;
    }

    if (data->unk_1E0.half.lo < 0 && flag != 0) {
        data->unk_1E0.half.lo = BtlEnmAi_RollIdleTime(&data->base);
        if ((u16)(data->base.spriteIndex + 0xFFFE) <= 1) {
            data->unk_1E0.half.lo = BtlEnmAi_RollIdleTime(&data->base);
        }
        func_ov012_02125768(data, func_ov012_0212684c);
        return 1;
    }
    return 0;
}

static void func_ov012_02125d84(BtlEnm014* data) {
    BtlEnmAi_FacePartner(&data->base);
    switch (data->unk_1C2) {
        case 0:
            BtlSprite_SetAnimFromTable(&data->base.sprite, 0, 0);
            data->unk_1C2 = data->unk_1C2 + 1;
            data->unk_1C0 = 0;
            break;

        case 1:
            func_ov012_02125c48(data);
            break;
    }
}

static void func_ov012_02125de4(BtlEnm014* data) {
    BattleActor* partner = gBattle->partner;

    switch (data->unk_1C2) {
        case 0:
            if (BtlEnmAi_UpdateFlash(&data->base) != 0) {
                return;
            }
            data->unk_1C2 = data->unk_1C2 + 1;
            data->unk_1C0 = 0;
            return;

        case 1: {
            s32 vel;
            BtlSprite_SetAnimFromTable(&data->base.sprite, 2, 1);
            vel           = partner->position.x - data->base.actor.position.x;
            data->unk_1DC = vel;
            data->unk_1D8 = vel;
            if (vel > 0x800) {
                vel = 0x800;
            } else if (vel < -0x800) {
                vel = -0x800;
            }
            data->unk_1D8 = vel;
            data->base.sprite.flags &= ~BTL_SPRITE_FLAG_FLIPPED;
            if (data->unk_1D8 > 0) {
                data->base.sprite.flags |= BTL_SPRITE_FLAG_FLIPPED;
            }
            data->unk_1C2 = data->unk_1C2 + 1;
            data->unk_1C0 = 0x1E;
            return;
        }

        case 2: {
            s32 vel;
            s32 bx;
            s32 px;
            data->base.actor.position.x = data->base.actor.position.x + data->unk_1D8;
            func_ov003_020ccf1c(&data->unk_1D8, 0xFFFFFFD7);
            if (SpriteMgr_IsAnimationFinished(&data->base.sprite.sprite) == 0) {
                return;
            }
            if (data->unk_1C0 == 0x1E) {
                BtlEnmAi_PlaySe(&data->base, 0x218);
            }
            data->unk_1C0 = data->unk_1C0 - 1;
            if (data->unk_1C0 > 0) {
                return;
            }
            bx = partner->position.x;
            px = data->base.actor.position.x;
            if (ABS(px - bx) < 0x3C000) {
                BtlSprite_SetAnimFromTable(&data->base.sprite, 0xC, 1);
                data->unk_1D0 = 0;
                data->unk_1C2 = 4;
                data->unk_1C0 = 0;
                return;
            }
            vel           = bx - px;
            data->unk_1DC = vel;
            data->unk_1D8 = vel;
            vel           = data->unk_1DC;
            if (vel > 0x800) {
                vel = 0x800;
            } else if (vel < -0x800) {
                vel = -0x800;
            }
            data->unk_1D8 = vel;
            BtlSprite_SetAnimFromTable(&data->base.sprite, 3, 1);
            data->unk_1C2 = data->unk_1C2 + 1;
            data->unk_1C0 = 0x1E;
            return;
        }

        case 3: {
            s32 vel;
            s32 bx;
            s32 px;
            data->base.actor.position.x = data->base.actor.position.x + data->unk_1D8;
            func_ov003_020ccf1c(&data->unk_1D8, 0xFFFFFFD7);
            if (SpriteMgr_IsAnimationFinished(&data->base.sprite.sprite) == 0) {
                return;
            }
            if (data->unk_1C0 == 0x1E) {
                BtlEnmAi_PlaySe(&data->base, 0x218);
            }
            data->unk_1C0 = data->unk_1C0 - 1;
            if (data->unk_1C0 > 0) {
                return;
            }
            bx = partner->position.x;
            px = data->base.actor.position.x;
            if (ABS(px - bx) < 0x3C000) {
                BtlSprite_SetAnimFromTable(&data->base.sprite, 0xC, 1);
                data->unk_1D0 = 0;
                data->unk_1C2 = 4;
                data->unk_1C0 = 0;
                return;
            }
            vel           = bx - px;
            data->unk_1DC = vel;
            data->unk_1D8 = vel;
            vel           = data->unk_1DC;
            if (vel > 0x800) {
                vel = 0x800;
            } else if (vel < -0x800) {
                vel = -0x800;
            }
            data->unk_1D8 = vel;
            BtlSprite_SetAnimFromTable(&data->base.sprite, 2, 1);
            data->unk_1C2 = data->unk_1C2 - 1;
            data->unk_1C0 = 0x1E;
            return;
        }

        case 4: {
            s32 d;
            s32 h;
            data->unk_1C0 = data->unk_1C0 + 1;
            if (data->unk_1C0 == 0x28) {
                BtlEnmAi_PlaySe(&data->base, 0x219);
            }
            if (data->unk_1C0 > 0x28 && data->unk_1C0 < 0x32 && data->unk_1D0 == 0) {
                d             = FX32_CONVERT(func_ov003_020cd11c(0x85));
                d             = (data->base.sprite.flags & BTL_SPRITE_FLAG_FLIPPED) ? d : -d;
                h             = BtlHit_GetAttackInfo(0x85);
                data->unk_1D0 = BtlHit_AttackAt(h, &data->base.actor.baseArgs, data->base.actor.position.x + d,
                                                data->base.actor.position.y, data->base.actor.position.z);
                if (data->unk_1D0 == 1) {
                    BtlEnmAi_PlaySe(&data->base, 0x21A);
                    partner->zVelocity = FX_Mul(partner->zVelocity, 0x1800);
                    partner->yVelocity = FX_Mul(partner->yVelocity, 0x1800);
                }
            }
            if (SpriteMgr_IsAnimationFinished(&data->base.sprite.sprite) == 0) {
                return;
            }
            BtlSprite_SetAnimFromTable(&data->base.sprite, 0xD, 1);
            data->unk_1C2 = data->unk_1C2 + 1;
            data->unk_1C0 = 0;
            return;
        }

        case 5: {
            s32 vel;
            if (SpriteMgr_IsAnimationFinished(&data->base.sprite.sprite) == 0) {
                return;
            }
            BtlEnmAi_ReleaseSubAttackSlot(&data->base);
            BtlSprite_SetAnimFromTable(&data->base.sprite, 2, 1);
            vel           = data->base.homeX - data->base.actor.position.x;
            data->unk_1DC = vel;
            data->unk_1D8 = vel;
            if (vel > 0x800) {
                vel = 0x800;
            } else if (vel < -0x800) {
                vel = -0x800;
            }
            data->unk_1D8 = vel;
            data->base.sprite.flags &= ~BTL_SPRITE_FLAG_FLIPPED;
            if (data->unk_1D8 > 0) {
                data->base.sprite.flags |= BTL_SPRITE_FLAG_FLIPPED;
            }
            data->unk_1C2 = data->unk_1C2 + 1;
            data->unk_1C0 = 0x1E;
            return;
        }

        case 6: {
            s32 vel;
            data->base.actor.position.x = data->base.actor.position.x + data->unk_1D8;
            if (data->base.sprite.flags & BTL_SPRITE_FLAG_FLIPPED) {
                if (data->base.actor.position.x >= data->base.homeX) {
                    BtlEnmAi_FacePartner(&data->base);
                    data->base.homeX = data->base.actor.position.x;
                    func_ov012_02125768(data, func_ov012_02125d84);
                    return;
                }
            } else if (data->base.actor.position.x <= data->base.homeX) {
                BtlEnmAi_FacePartner(&data->base);
                data->base.homeX = data->base.actor.position.x;
                func_ov012_02125768(data, func_ov012_02125d84);
                return;
            }
            func_ov003_020ccf1c(&data->unk_1D8, 0xFFFFFFD7);
            if (SpriteMgr_IsAnimationFinished(&data->base.sprite.sprite) == 0) {
                return;
            }
            if (data->unk_1C0 == 0x1E) {
                BtlEnmAi_PlaySe(&data->base, 0x218);
            }
            data->unk_1C0 = data->unk_1C0 - 1;
            if (data->unk_1C0 > 0) {
                return;
            }
            vel           = data->base.homeX - data->base.actor.position.x;
            data->unk_1DC = vel;
            data->unk_1D8 = vel;
            vel           = data->unk_1DC;
            if (vel > 0x800) {
                vel = 0x800;
            } else if (vel < -0x800) {
                vel = -0x800;
            }
            data->unk_1D8 = vel;
            BtlSprite_SetAnimFromTable(&data->base.sprite, 3, 1);
            data->unk_1C2 = data->unk_1C2 + 1;
            data->unk_1C0 = 0x1E;
            return;
        }

        case 7: {
            s32 vel;
            data->base.actor.position.x = data->base.actor.position.x + data->unk_1D8;
            if (data->base.sprite.flags & BTL_SPRITE_FLAG_FLIPPED) {
                if (data->base.actor.position.x >= data->base.homeX) {
                    BtlEnmAi_FacePartner(&data->base);
                    data->base.homeX = data->base.actor.position.x;
                    func_ov012_02125768(data, func_ov012_02125d84);
                    return;
                }
            } else if (data->base.actor.position.x <= data->base.homeX) {
                BtlEnmAi_FacePartner(&data->base);
                data->base.homeX = data->base.actor.position.x;
                func_ov012_02125768(data, func_ov012_02125d84);
                return;
            }
            func_ov003_020ccf1c(&data->unk_1D8, 0xFFFFFFD7);
            if (SpriteMgr_IsAnimationFinished(&data->base.sprite.sprite) == 0) {
                return;
            }
            if (data->unk_1C0 == 0x1E) {
                BtlEnmAi_PlaySe(&data->base, 0x218);
            }
            data->unk_1C0 = data->unk_1C0 - 1;
            if (data->unk_1C0 > 0) {
                return;
            }
            vel           = data->base.homeX - data->base.actor.position.x;
            data->unk_1DC = vel;
            data->unk_1D8 = vel;
            vel           = data->unk_1DC;
            if (vel > 0x800) {
                vel = 0x800;
            } else if (vel < -0x800) {
                vel = -0x800;
            }
            data->unk_1D8 = vel;
            BtlSprite_SetAnimFromTable(&data->base.sprite, 2, 1);
            data->unk_1C2 = data->unk_1C2 - 1;
            data->unk_1C0 = 0x1E;
            return;
        }
    }
}

static void func_ov012_021265a4(BtlEnm014* data) {
    switch (data->unk_1C2) {
        case 0: {
            if (BtlEnmAi_UpdateFlash(&data->base) != 0) {
                return;
            }
            data->unk_1E4 = 0;
            if (data->base.spriteIndex == 2) {
                s32 hp100 = data->base.actor.currentHp * 0x64;
                s32 pct;
                s32 threshold = 0x14;
                pct           = hp100 / data->base.actor.maxHp;
                if (pct <= 0xA) {
                    threshold = 0x64;
                } else if (pct <= 0x28) {
                    threshold = 0x3C;
                } else if (pct <= 0x46) {
                    threshold = 0x28;
                }
                if (RNG_Next(0x64) < threshold) {
                    data->unk_1E4 = 1;
                }
            }
            data->unk_1C2 = data->unk_1C2 + 1;
            data->unk_1C0 = 0;
            return;
        }

        case 1:
            BtlSprite_SetAnimFromTable(&data->base.sprite, 0xE, 1);
            data->unk_1D0 = 0;
            func_ov012_021256f0(1, data, 1);
            data->unk_1C2 = data->unk_1C2 + 1;
            data->unk_1C0 = 0;
            return;

        case 2: {
            s32 se;
            data->unk_1C0 = data->unk_1C0 + 1;
            if (data->unk_1C0 == 0x31) {
                BtlEnmAi_PlaySe(&data->base, 0x21B);
                BtlEnmAi_PlaySe(&data->base, (data->base.spriteIndex == 3) ? 0x21D : 0x21C);
            }
            if (data->unk_1C0 > 0x31 && data->unk_1C0 < 0x3C && data->unk_1D0 == 0) {
                s32 d;
                s32 h;
                se            = (data->base.spriteIndex == 3) ? 0x87 : 0x86;
                d             = FX32_CONVERT(func_ov003_020cd11c(se));
                d             = (data->base.sprite.flags & BTL_SPRITE_FLAG_FLIPPED) ? d : -d;
                h             = BtlHit_GetAttackInfo(se);
                data->unk_1D0 = BtlHit_AttackAt(h, &data->base.actor.baseArgs, data->base.actor.position.x + d,
                                                data->base.actor.position.y, data->base.actor.position.z);
            }
            if (SpriteMgr_IsAnimationFinished(&data->base.sprite.sprite) == 0) {
                return;
            }
            BtlSprite_SetAnimFromTable(&data->base.sprite, 0xF, 1);
            data->unk_1C2 = data->unk_1C2 + 1;
            data->unk_1C0 = 0;
            return;
        }

        case 3:
            if (SpriteMgr_IsAnimationFinished(&data->base.sprite.sprite) == 0) {
                return;
            }
            if (data->unk_1E4 > 0) {
                data->unk_1E4 = data->unk_1E4 - 1;
                data->unk_1C2 = 1;
                data->unk_1C0 = 0;
                return;
            }
            BtlEnmAi_ReleaseSubAttackSlot(&data->base);
            func_ov012_02125768(data, func_ov012_02125d84);
            return;
    }
}

static void func_ov012_0212684c(BtlEnm014* data) {
    if (BtlEnmAi_UpdateWarp(&data->base) != 0) {
        return;
    }
    if (data->base.flags18C & 0x20) {
        func_ov012_02125768(data, func_ov012_02125810);
    } else {
        func_ov012_02125768(data, func_ov012_02125d84);
    }
}

static s32 func_ov012_02126898(BtlEnm014* data) {
    switch (BtlActor_PopPendingCommand(&data->base.actor)) {
        case ACTOR_CMD_NONE:
            break;
        case ACTOR_CMD_HIT:
        case ACTOR_CMD_KNOCKDOWN:
            if (data->base.actor.periodicEffectMode == 4) {
                func_ov012_02125768(data, func_ov012_021257e8);
            }
            break;
        case ACTOR_CMD_DEFEAT:
            if (data->base.flags18C & 0x10) {
                data->base.flags18C |= 0x20;
            } else {
                func_ov012_02125768(data, func_ov012_02125810);
            }
            break;
        case ACTOR_CMD_HOLD:
            break;
        case ACTOR_CMD_RELEASE:
            break;
        case ACTOR_CMD_FEAT:
            func_ov012_02125768(data, func_ov012_0212582c);
            break;
    }

    func_ov012_02125958(data);
    func_ov012_02125858(data);
    if (data->unk_1C4 != NULL) {
        data->unk_1C4(data);
    }
    BtlEnmAi_UpdateSub(&data->base);
    func_ov003_020ccea8(&data->base.actor, &data->base.sprite);
    return data->unk_1CC;
}

static s32 func_ov012_02126968(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlEnm014* data = task->data;

    switch (stage) {
        case 0:
            MI_CpuSet(data, 0, 0x1E8);
            func_ov012_02125790(1, data, args, func_ov012_02125d84);
            data->unk_1E0.half.lo = BtlEnmAi_RollIdleTime(&data->base);
            data->unk_1E0.half.hi = data->base.subIdleBase + RNG_Next(data->base.subAttackChance);
            func_ov012_02125768(data, func_ov012_021257c4);
            break;
        case 1:
            return func_ov012_02126898(data);
        case 2:
            BtlEnmAi_RenderNoise(data);
            break;
        case 3:
            BtlEnmAi_ReleaseNoise(data);
            break;
    }
    return 1;
}
