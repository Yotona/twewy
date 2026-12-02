#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlCollision.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/BtlEnm/BtlEnm003.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "SpriteMgr.h"

#include <nitro/fx.h>
#include <nitro/math.h>
#include <nitro/mi/cpumem.h>

typedef struct BtlEnm003_UG {
    /* 0x000 */ BattleEnemyActor base;
    /* 0x1C0 */ s16              unk_1C0;
    /* 0x1C2 */ u16              unk_1C2;
    /* 0x1C4 */ u16              unk_1C4;
    /* 0x1C6 */ s16              unk_1C6;
    /* 0x1C8 */ s16              unk_1C8;
    /* 0x1CA */ char             unk_1CA[0x1CC - 0x1CA];
    /* 0x1CC */ void (*stateCb)(struct BtlEnm003_UG*);
    /* 0x1D0 */ s32  unk_1D0;
    /* 0x1D4 */ Vec  unk_1D4;
    /* 0x1E0 */ char unk_1E0[0x1E4 - 0x1E0];
    /* 0x1E4 */ s16  unk_1E4;
} BtlEnm003_UG; // Size: 0x1E8

typedef struct {
    /* 0x0 */ s32 unk_0;
    /* 0x4 */ s32 unk_4;
} Enm3UGUnk;

static void func_ov009_02121930(BtlEnm003_UG* ug);
static void func_ov009_02121998(BtlEnm003_UG* ug);
static void func_ov009_02121afc(BtlEnm003_UG* ug);
static void func_ov009_02121ba8(BtlEnm003_UG* ug);
static void func_ov009_02121da8(BtlEnm003_UG* ug);
static void func_ov009_02121fa4(BtlEnm003_UG* ug);
static void func_ov009_021223a0(BtlEnm003_UG* ug);
static void func_ov009_021225b0(BtlEnm003_UG* ug);
static s32  BtlEnm003_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const Enm3UGUnk data_ov009_021247ec    = {0x1E001E, 0x140014};
static const Enm3UGUnk data_ov009_02124804[3] = {
    {0x28003C, 0x000000},
    {0x280028, 0x000014},
    {0x1E001E, 0x140014}
};

static void (*data_ov009_021255f8[])(BtlEnm003_UG*) = {
    func_ov009_02121ba8,
    func_ov009_02121da8,
    func_ov009_02121fa4,
    func_ov009_021223a0,
};

const TaskHandle Tsk_BtlEnm003_UG = {"Tsk_BtlEnm003_UG", BtlEnm003_UG_RunTask, 0x1E8};

static void func_ov009_021214b8(s32 scalar, Vec* src, Vec* dest) {
    Vec vec;
    vec.x = 0;
    vec.y = 0;
    vec.z = 0;
    Vec_MultAdd(scalar, src, &vec, dest);
}

static s16 func_ov009_021214e4(BtlEnm003_UG* ug) {
    u32 var_r0 = ((s16(*)())BtlEnmAi_RollIdleTime)();

    if (ug->unk_1C4 > 600) {
        var_r0 = (u32)((s32)((var_r0 * 3) + ((u32)((s32)(var_r0 * 3) >> 1) >> 0x1E)) >> 2);
    } else if (ug->unk_1C4 > 1800) {
        var_r0 = (u32)((s32)(var_r0 + (var_r0 >> 0x1F)) >> 1);
    }
    return var_r0;
}

static s32 func_ov009_02121534(BtlEnm003_UG* ug, BattleObsActor* arg1) {
    // if ((func_ov003_020c5a60(&ug->base, &arg1->actor) != 0) && (arg1->actor.xVelocity == 0) && (arg1->actor.yVelocity == 0)
    // &&
    //     (arg1->actor.position.z == 0)) {
    //     return 1;
    // }
    // return 0;
}

static s32 func_ov009_02121574(BtlEnm003_UG* ug, BattleObsActor* arg1) {

    if (func_ov009_02121534(ug, arg1) == 0) {
        return 0;
    }

    s32 var_r0;
    s32 var_r1;
    if (ug->base.actor.isFlipped == 0) {
        var_r1 = ug->base.actor.position.x;
        var_r0 = arg1->actor.position.x;
    } else {
        var_r1 = arg1->actor.position.x;
        var_r0 = ug->base.actor.position.x;
    }

    s32 temp_r2 = var_r1 - var_r0;
    s32 var_r3  = ABS(temp_r2);
    s32 temp_r3 = arg1->actor.position.y - ug->base.actor.position.y;
    s32 temp_r5 = (temp_r2 - arg1->actor.radius) - ug->base.actor.radius;
    s32 var_r2  = ABS(temp_r3);

    s32 temp_r0   = arg1->actor.radius + ((u32)arg1->actor.radius >> 0x1F);
    s32 temp_r1   = ug->base.actor.radius + ((u32)ug->base.actor.radius >> 0x1F);
    s32 temp_r0_2 = (temp_r3 - (temp_r0 >> 1)) - (temp_r1 >> 1);
    if ((temp_r5 >= 0) && (temp_r5 <= 0x50000) && ((s32)((var_r2 - (temp_r0 >> 1)) - (temp_r1 >> 1)) <= 0x18000)) {
        return 1;
    }
    if (((s32)((var_r3 - arg1->actor.radius) - ug->base.actor.radius) <= 0) && (temp_r0_2 >= 0) && (temp_r0_2 <= 0x18000)) {
        return 1;
    }
    return 0;
}

static BattleObsActor* func_ov009_02121638(BtlEnm003_UG* ug) {
    BattleObsActor* var_r4 = BtlList_GetHead(&gBattle->obsList);

    while (var_r4 != NULL) {
        if (func_ov009_02121574(ug, var_r4) != 0) {
            return var_r4;
        }
        var_r4 = BtlList_GetNext(&var_r4->node);
    }
    return NULL;
}

static void func_ov009_02121690(BtlEnm003_UG* ug, BattleObsActor* arg1) {
    s32 var_r3 = (ug->base.actor.isFlipped) ? 0x5000 : -0x5000;

    BtlEnmAi_Throw(&ug->base, 65, &arg1->actor, var_r3, 0, -0x3000);
    ug->unk_1C2 = 0;
}

static void func_ov009_021216e0(BtlEnm003_UG* ug) {
    BattleObsActor* var_r4 = BtlList_GetHead(&gBattle->obsList);

    while (var_r4 != NULL) {
        if (func_ov009_02121574(ug, var_r4) != 0) {
            func_ov009_02121690(ug, var_r4);
        }
        var_r4 = BtlList_GetNext(&var_r4->node);
    }
}

static void BtlEnm003_UG_SetState(BtlEnm003_UG* ug, void (*callback)(BtlEnm003_UG*)) {
    ((void (*)())BtlEnmAi_ResetState)();
    ug->stateCb = callback;
    ug->unk_1C8 = 0;
    ug->unk_1C0 = 0;
    ug->base.flags18C &= ~0x80;
}

static void func_ov009_02121770(BtlEnm003_UG* ug) {
    if (ug->base.partner != NULL && (ug->base.partner->flags18C & 0x80)) {
        BtlEnm003_UG_SetState(ug, func_ov009_021223a0);
    }
}

static void func_ov009_021217a0(BtlEnm003_UG* ug) {
    if (((s32(*)())BtlEnmAi_UpdateEntrance)() == 0) {
        BtlEnm003_UG_SetState(ug, func_ov009_02121998);
    } else {
        ug->unk_1C0++;
    }
}

static void func_ov009_021217dc(BtlEnm003_UG* ug) {
    BattleActor* temp_r4 = gBattle->player;
    s16          temp_r5 = RNG_Next(100);

    if (ug->unk_1C0 == 0) {
        BtlSprite_SetAnimFromTable(&ug->base.sprite, 0, 0);
        BtlCollision_SetDisabled(&ug->base.collider, 0);
        ug->unk_1C6 = func_ov009_021214e4(ug);
    }
    if (ug->unk_1C0 > ug->unk_1C6) {
        s32 var_r2 = temp_r4->position.x - ug->base.actor.position.x;
        s32 var_r0 = ABS(var_r2);

        if (var_r0 < 0x40000) {
            s32 var_r0_2 = temp_r4->position.y - ug->base.actor.position.y;
            if (var_r0_2 < 0) {
                var_r0_2 = -var_r0_2;
            }
            if (var_r0_2 < 0x20000) {
                BtlEnm003_UG_SetState(ug, func_ov009_02121afc);
            } else {
                goto block_11;
            }
        } else {
        block_11:
            if (ug->base.spriteIndex >= 1) {
                if (var_r2 < 0) {
                    var_r2 = -var_r2;
                }
                if (var_r2 < 0x80000) {
                    s32 var_r0_3 = temp_r4->position.y - ug->base.actor.position.y;
                    if (var_r0_3 < 0) {
                        var_r0_3 = -var_r0_3;
                    }
                    if ((var_r0_3 < 0x40000) && (temp_r5 < 50)) {
                        BtlEnm003_UG_SetState(ug, func_ov009_02121fa4);
                    } else {
                        goto block_22;
                    }
                } else {
                    goto block_22;
                }
            } else {
            block_22:
                if (temp_r5 < 80) {
                    BtlEnm003_UG_SetState(ug, func_ov009_02121998);
                } else {
                    BtlEnm003_UG_SetState(ug, func_ov009_02121930);
                }
            }
        }
    } else {
        ug->unk_1C0++;
    }
    func_ov009_02121770(ug);
}

static void func_ov009_02121930(BtlEnm003_UG* ug) {
    if (ug->unk_1C0 == 0) {
        BtlSprite_SetAnimFromTable(&ug->base.sprite, 0, 0);
        BtlCollision_SetDisabled(&ug->base.collider, 0);
    }
    if (ug->unk_1C0 <= 60) {
        ug->unk_1C0++;
    } else {
        BtlEnm003_UG_SetState(ug, func_ov009_021217dc);
    }
    func_ov009_02121770(ug);
}

static void func_ov009_02121998(BtlEnm003_UG* ug) {
    BattleActor* temp_r4 = gBattle->player;

    s32 var_r5 = ug->base.actor.position.x - temp_r4->position.x;
    if (var_r5 < 0) {
        var_r5 = -var_r5;
    }

    s32 var_r6 = ug->base.actor.position.y - temp_r4->position.y;
    if (var_r6 < 0) {
        var_r6 = -var_r6;
    }

    if (ug->unk_1C0 == 0) {
        BtlSprite_SetAnimFromTable(&ug->base.sprite, 1, 0);
        BtlCollision_SetDisabled(&ug->base.collider, 0);
        ug->unk_1C0++;
    }
    BtlEnmAi_FacePlayer(&ug->base);
    ug->unk_1D4.x = ((u32)(var_r5 << 11) / (var_r5 + var_r6));
    ug->unk_1D4.y = ((u32)(var_r6 << 11) / (var_r5 + var_r6));
    if (temp_r4->position.x < ug->base.actor.position.x) {
        ug->unk_1D4.x = -ug->unk_1D4.x;
    }
    if (temp_r4->position.y < ug->base.actor.position.y) {
        ug->unk_1D4.y = -ug->unk_1D4.y;
    }
    ug->base.actor.position.x += ug->unk_1D4.x;
    ug->base.actor.position.y += ug->unk_1D4.y;
    if (((u32)var_r5 < 0x40000) && ((u32)var_r6 < 0x20000)) {
        BtlEnm003_UG_SetState(ug, func_ov009_021217dc);
    }
    if (RNG_Next(600) == 0) {
        BtlEnm003_UG_SetState(ug, func_ov009_021217dc);
    }
    if ((func_ov009_02121638(ug) != NULL) && (ug->unk_1C2 >= 300)) {
        BtlEnm003_UG_SetState(ug, func_ov009_02121da8);
    }
    func_ov009_02121770(ug);
}

static void func_ov009_02121afc(BtlEnm003_UG* ug) {
    u16        temp_r2 = RNG_Next(100);
    Enm3UGUnk* var_r0  = &data_ov009_02124804[ug->base.spriteIndex];

    if ((ug->base.spriteIndex == 1) && ug->base.actor.currentHp < (ug->base.actor.maxHp / 2)) {
        var_r0 = &data_ov009_021247ec;
    }

    s32 temp_r0 = BtlEnmMgr_PickWeighted((u16*)var_r0, 4, temp_r2);
    BtlEnm003_UG_SetState(ug, data_ov009_021255f8[temp_r0]);
    if ((ug->unk_1E4 > 0) && (data_ov009_021255f8[temp_r0] == func_ov009_021223a0)) {
        BtlEnm003_UG_SetState(ug, data_ov009_021255f8[RNG_Next(2)]);
    }
}

static void func_ov009_02121ba8(BtlEnm003_UG* ug) {
    switch (ug->unk_1C8) {
        case 0: {
            if (ug->unk_1C0 == 0) {
                if (BtlEnmAi_ClaimMainAttackSlot(&ug->base) == 0) {
                    BtlEnm003_UG_SetState(ug, func_ov009_02121998);
                    return;
                }
                BtlSprite_SetAnimFromTable(&ug->base.sprite, 7, 1);
                BtlCollision_SetDisabled(&ug->base.collider, 0);
                BtlEnmAi_FacePlayer(&ug->base);
                BtlSe_PlayAtMainX(0x19F, ug->base.actor.position.x);
            }
            if (ug->unk_1C0 <= 20) {
                ug->unk_1C0++;
            } else {
                ug->unk_1C0 = 0;
                ug->unk_1C8++;
            }
        } break;

        case 1: {
            if (ug->unk_1C0 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.sprite, 8, 1);
                func_ov009_02120b5c(ug, 0);
                BtlCollision_SetDisabled(&ug->base.collider, 1);
                BtlSe_PlayAtMainX(412, ug->base.actor.position.x);
            }
            ug->unk_1C0++;
            if ((ug->unk_1C0 == 3) && (BtlEnmAi_AttackAt(63, &ug->base, ug->base.actor.position.x, ug->base.actor.position.y,
                                                         ug->base.actor.position.z) == 1))
            {
                BtlSe_PlayAtMainX(414, ug->base.actor.position.x);
            }
            if (ug->unk_1C0 <= 30) {
                ug->unk_1C0++;
            } else {
                ug->unk_1C0 = 0;
                ug->unk_1C8++;
            }
        } break;

        case 2: {
            if (ug->unk_1C0 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.sprite, 0, 0);
            }
            if (ug->unk_1C0 <= 60) {
                ug->unk_1C0++;
            } else {
                BtlEnmAi_FacePlayer(&ug->base);
                BtlCollision_SetDisabled(&ug->base.collider, 0);
                BtlEnmAi_ReleaseMainAttackSlot(&ug->base);
                BtlEnm003_UG_SetState(ug, func_ov009_02121998);
            }
        } break;
    }
}

static void func_ov009_02121da8(BtlEnm003_UG* ug) {
    switch (ug->unk_1C8) {
        case 0: {
            if (ug->unk_1C0 == 0) {
                if (BtlEnmAi_ClaimMainAttackSlot(&ug->base) == 0) {
                    BtlEnm003_UG_SetState(ug, func_ov009_02121998);
                    return;
                }
                BtlSprite_SetAnimFromTable(&ug->base.sprite, 9, 1);
                BtlCollision_SetDisabled(&ug->base.collider, 0);
                BtlEnmAi_FacePlayer(&ug->base);
                BtlSe_PlayAtMainX(415, ug->base.actor.position.x);
            }
            if (ug->unk_1C0 <= 40) {
                ug->unk_1C0++;
            } else {
                ug->unk_1C0 = 0;
                ug->unk_1C8++;
            }
        } break;

        case 1: {
            if (ug->unk_1C0 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.sprite, 10, 1);
                func_ov009_02120b5c(ug, 1);
                BtlSe_PlayAtMainX(412, ug->base.actor.position.x);
                BtlCollision_SetDisabled(&ug->base.collider, 1);
            }
            if (ug->unk_1C0 == 3) {
                if (BtlEnmAi_AttackAt(64, &ug->base, ug->base.actor.position.x, ug->base.actor.position.y,
                                      ug->base.actor.position.z) == 1)
                {
                    BtlSe_PlayAtMainX(414, ug->base.actor.position.x);
                }
                func_ov009_021216e0(ug);
            }
            if (ug->unk_1C0 <= 30) {
                ug->unk_1C0++;
            } else {
                ug->unk_1C0 = 0;
                ug->unk_1C8++;
            }
        } break;

        case 2: {
            if (ug->unk_1C0 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.sprite, 0, 0);
            }
            if (ug->unk_1C0 <= 120) {
                ug->unk_1C0++;
            } else {
                BtlEnmAi_FacePlayer(&ug->base);
                BtlCollision_SetDisabled(&ug->base.collider, 0);
                BtlEnmAi_ReleaseMainAttackSlot(&ug->base);
                BtlEnm003_UG_SetState(ug, func_ov009_02121998);
            }
        } break;
    }
}

static void func_ov009_02121fa4(BtlEnm003_UG* ug) {
    BattleActor* temp_r4 = gBattle->player;

    switch (ug->unk_1C8) {
        case 0: {
            if (ug->unk_1C0 == 0) {
                if (BtlEnmAi_ClaimMainAttackSlot(&ug->base) == 0) {
                    BtlEnm003_UG_SetState(ug, func_ov009_02121998);
                    return;
                }
                BtlSprite_SetAnimFromTable(&ug->base.sprite, 11, 1);
                BtlEnmAi_FacePlayer(&ug->base);
                BtlCollision_SetDisabled(&ug->base.collider, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.sprite.sprite) != 0) {
                ug->unk_1C0 = 0;
                ug->unk_1C8++;
            } else {
                ug->unk_1C0++;
            }
        } break;

        case 1: {
            if (ug->unk_1C0 == 0) {
                BtlSprite_SetAnim(&ug->base.sprite, 1, 1);
                BtlEnmAi_AttackAt(66, &ug->base, ug->base.actor.position.x, ug->base.actor.position.y,
                                  ug->base.actor.position.z);
                BtlSe_PlayAtMainX(418, ug->base.actor.position.x);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.sprite.sprite) != 0) {
                ug->unk_1C0 = 0;
                ug->unk_1C8++;
            } else {
                ug->unk_1C0++;
            }
        } break;

        case 2: {
            if (ug->unk_1C0 == 0) {
                BtlSprite_SetAnim(&ug->base.sprite, 2, 1);
                BtlSe_PlayAtMainX(419, ug->base.actor.position.x);
                ug->unk_1D4.x = temp_r4->position.x - ug->base.actor.position.x;
                ug->unk_1D4.y = temp_r4->position.y - ug->base.actor.position.y;
                ug->unk_1D4.z = 0;
                if (Vec_Magnitude(&ug->unk_1D4) > 0x28000) {
                    Vec_Normalize(&ug->unk_1D4, &ug->unk_1D4);
                    func_ov009_021214b8(0x28000, &ug->unk_1D4, &ug->unk_1D4);
                }
            }
            if (ug->unk_1C0 >= 3) {
                ug->base.actor.position.x += ug->unk_1D4.x / 31;
                ug->base.actor.position.y += ug->unk_1D4.y / 31;
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.sprite.sprite) != 0) {
                ug->unk_1C0 = 0;
                ug->unk_1C8++;
            } else {
                ug->unk_1C0++;
            }
        } break;

        case 3: {
            if (ug->unk_1C0 == 0) {
                BtlSprite_SetAnim(&ug->base.sprite, 3, 1);
                func_ov009_02120b5c(ug, 2);
                func_ov009_02120b5c(ug, 3);
                BtlSe_PlayAtMainX(413, ug->base.actor.position.x);
                if (BtlEnmAi_AttackAt(67, &ug->base, ug->base.actor.position.x, ug->base.actor.position.y,
                                      ug->base.actor.position.z) == 1)
                {
                    BtlSe_PlayAtMainX(414, ug->base.actor.position.x);
                }
                ug->unk_1C6 = 70;
            }
            if ((ug->unk_1C0 > ug->unk_1C6) && (SpriteMgr_IsAnimationFinished(&ug->base.sprite.sprite) != 0)) {
                ug->unk_1C0 = 0;
                ug->unk_1C8++;
            } else {
                ug->unk_1C0++;
            }
        } break;

        case 4: {
            if (ug->unk_1C0 == 0) {
                BtlSprite_SetAnim(&ug->base.sprite, 4, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.sprite.sprite) != 0) {
                ug->unk_1C0 = 0;
                ug->unk_1C8++;
            } else {
                ug->unk_1C0++;
            }
        } break;

        case 5: {
            if (ug->unk_1C0 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.sprite, 0, 0);
            }
            if (ug->unk_1C0 <= 60) {
                ug->unk_1C0++;
            } else {
                BtlEnmAi_FacePlayer(&ug->base);
                BtlCollision_SetDisabled(&ug->base.collider, 0);
                BtlEnmAi_ReleaseMainAttackSlot(&ug->base);
                BtlEnm003_UG_SetState(ug, func_ov009_02121998);
            }
        } break;
    }
}

static void func_ov009_021223a0(BtlEnm003_UG* ug) {
    BtlEnm003_UG* temp_r2 = (BtlEnm003_UG*)ug->base.partner;

    switch (ug->unk_1C8) {
        case 0: {
            if (ug->unk_1C0 == 0) {
                ug->base.flags18C |= 0x80;
            }
            if ((temp_r2 == NULL) || (temp_r2->base.flags18C & 0x80)) {
                ug->unk_1C0 = 0;
                ug->unk_1C8++;
            } else {
                ug->unk_1C0++;
            }
        } break;

        case 1: {
            if (ug->unk_1C0 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.sprite, 12, 1);
                BtlCollision_SetDisabled(&ug->base.collider, 0);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.sprite.sprite) != 0) {
                ug->unk_1C0 = 0;
                ug->unk_1C8++;
            } else {
                ug->unk_1C0++;
            }
        } break;

        case 2: {
            if (ug->unk_1C0 == 0) {
                BtlSprite_SetAnimFromTable(&ug->base.sprite, 13, 1);
                ug->base.flags18C &= ~0x80;
                if (ug->unk_1E4 <= 0) {
                    ug->base.actor.baseArgs.powerPercent *= 2;
                }
                ug->unk_1E4 = RNG_Next(301) + 900;
                BtlSe_PlayAtMainX(420, ug->base.actor.position.x);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->base.sprite.sprite) != 0) {
                BtlEnm003_UG_SetState(ug, func_ov009_021217dc);
            } else {
                ug->unk_1C0++;
            }
        } break;
    }
}

static void func_ov009_0212252c(BtlEnm003_UG* ug) {
    if (BtlEnmAi_UpdateMainStagger(&ug->base, 2) == 0) {
        BtlEnm003_UG_SetState(ug, func_ov009_021217dc);
    }
}

static void func_ov009_02122558(BtlEnm003_UG* ug) {
    if (BtlEnmAi_UpdateLaunch(&ug->base, 5) == 0) {
        BtlEnm003_UG_SetState(ug, func_ov009_021217dc);
    }
}

static void func_ov009_02122584(BtlEnm003_UG* ug) {
    if (BtlEnmAi_UpdateHeld(&ug->base, 5) == 0) {
        BtlEnm003_UG_SetState(ug, func_ov009_021225b0);
    }
}

static void func_ov009_021225b0(BtlEnm003_UG* ug) {
    if (BtlEnmAi_UpdateThrown(&ug->base, 5) != 0) {
        return;
    }
    BtlEnm003_UG_SetState(ug, func_ov009_021217dc);
}

static void func_ov009_021225dc(BtlEnm003_UG* ug) {
    if (((s32(*)())BtlEnmAi_UpdateMainDefeat)() == 0) {
        ug->unk_1D0 = 0;
    }
}

static void func_ov009_021225f8(BtlEnm003_UG* ug) {
    if (BtlEnmAi_UpdateSpecialWait(&ug->base, 0, 5) == 0) {
        BtlEnm003_UG_SetState(ug, func_ov009_021217dc);
    }
}

static s32 BtlEnm003_UG_Init(TaskPool* pool, Task* task, void* args) {
    BtlEnm003_UG* ug = task->data;

    MI_CpuSet(ug, 0, sizeof(BtlEnm003_UG));
    BtlEnmMgr_InitActor(&ug->base, args);
    BtlEnmAi_LoadMainSprite(&ug->base);
    BtlEnmAi_FacePlayer(&ug->base);
    ug->base.actor.flags |= ACTOR_FLAG_NO_FLINCH;
    ug->unk_1D0 = 1;
    BtlEnm003_UG_SetState(ug, func_ov009_021217a0);
    return 1;
}

static s32 BtlEnm003_UG_Update(TaskPool* pool, Task* task, void* args) {
    BtlEnm003_UG* ug = task->data;

    switch (BtlActor_PopPendingCommand(&ug->base.actor)) {
        case ACTOR_CMD_HIT:
            BtlCollision_SetDisabled(&ug->base.collider, 0);
            BtlEnm003_UG_SetState(ug, func_ov009_0212252c);
            break;
        case ACTOR_CMD_KNOCKDOWN:
            BtlCollision_SetDisabled(&ug->base.collider, 0);
            BtlEnm003_UG_SetState(ug, func_ov009_02122558);
            break;
        case ACTOR_CMD_DEFEAT:
            BtlCollision_SetDisabled(&ug->base.collider, 1);
            BtlEnm003_UG_SetState(ug, func_ov009_021225dc);
            break;
        case ACTOR_CMD_HOLD:
            BtlCollision_SetDisabled(&ug->base.collider, 0);
            BtlEnm003_UG_SetState(ug, func_ov009_02122584);
            break;
        case ACTOR_CMD_RELEASE:
            BtlCollision_SetDisabled(&ug->base.collider, 0);
            BtlEnm003_UG_SetState(ug, func_ov009_021225b0);
            break;
        case ACTOR_CMD_FEAT:
            BtlCollision_SetDisabled(&ug->base.collider, 0);
            BtlEnm003_UG_SetState(ug, func_ov009_021225f8);
            break;
    }

    if (ug->stateCb != NULL) {
        ug->stateCb(ug);
    }

    BtlEnmAi_UpdateMain(&ug->base);
    if (ug->unk_1E4 > 0) {
        ug->unk_1E4--;
        if (ug->unk_1E4 == 0) {
            ug->base.actor.baseArgs.powerPercent =
                ((s32)(ug->base.actor.baseArgs.powerPercent + ((u32)ug->base.actor.baseArgs.powerPercent >> 0x1F)) >> 1);
        }
    }
    ug->unk_1C2++;
    ug->unk_1C4++;
    return ug->unk_1D0;
}

static s32 BtlEnm003_UG_Render(TaskPool* pool, Task* task, void* args) {
    BtlEnm003_UG* ug = task->data;

    BtlEnmAi_Render(&ug->base);
    return 1;
}

static s32 BtlEnm003_UG_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlEnm003_UG* ug = task->data;

    BtlEnmAi_ReleaseMain(&ug->base);
    return 1;
}

static s32 BtlEnm003_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages stages = {
        .initialize = BtlEnm003_UG_Init,
        .update     = BtlEnm003_UG_Update,
        .render     = BtlEnm003_UG_Render,
        .cleanup    = BtlEnm003_UG_Destroy,
    };
    return stages.iter[stage](pool, task, args);
}
