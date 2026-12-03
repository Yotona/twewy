#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "SpriteMgr.h"
#include <nitro/math.h>
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyFireChildArgs {
    /* 0x00 */ BattlePsych* effect;
    /* 0x04 */ Vec2p        position;
    /* 0x0C */ s32          kind;
    /* 0x10 */ s32          attackId;
    /* 0x14 */ s32          scale;
    /* 0x18 */ s32          speed;
    /* 0x1C */ s32          angle;
    /* 0x20 */ u32          parentTaskId;
} BtlPsyFireChildArgs; // Size: 0x24

typedef struct BtlPsyFireChild {
    /* 0x00 */ s32            state;
    /* 0x04 */ BattlePsych*   effect;
    /* 0x08 */ Vec2p          position;
    /* 0x10 */ BattleSprite   sprite;
    /* 0x70 */ s32            attackId;
    /* 0x74 */ s32            speed;
    /* 0x78 */ s32            angle;
    /* 0x7C */ OamAffineParam affine;
    /* 0x8C */ s32            scale;
    /* 0x90 */ s32            opacity;
    /* 0x94 */ u32            parentTaskId;
} BtlPsyFireChild; // Size: 0x98

static const TaskHandle SubTsk_BtlPsy_FireChild;

void SubTsk_BtlPsy_FireChild_CreateTask(BattlePsych* effect, s32 x, s32 y, s32 kind, s32 attackId, s32 scale, s32 speed,
                                        s32 angle, u32 parentTaskId) {
    BtlPsyFireChildArgs args;
    args.effect       = effect;
    args.position.x   = x;
    args.position.y   = y;
    args.kind         = kind;
    args.attackId     = attackId;
    args.scale        = scale;
    args.speed        = speed;
    args.angle        = angle;
    args.parentTaskId = parentTaskId;
    BtlPsyUtil_CreateTask(&SubTsk_BtlPsy_FireChild, &args);
}

static s32 SubTsk_BtlPsy_FireChild_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlPsyFireChildArgs* arg = args;
    BtlPsyFireChild*     child;

    switch (stage) {
        default:
        case 0:
            child = task->data;
            MI_CpuSet(child, 0, sizeof(*child));
            child->state        = 0;
            child->effect       = arg->effect;
            child->position.x   = arg->position.x;
            child->position.y   = arg->position.y;
            child->scale        = arg->scale;
            child->speed        = arg->speed;
            child->angle        = arg->angle;
            child->parentTaskId = arg->parentTaskId;
            child->attackId     = arg->attackId;
            child->scale -= RNG_Next(820) + 410;
            child->opacity = 0x1F000;
            BtlPsyAnim_Load(&child->sprite, 2, 1, arg->kind, 1);
            if (RNG_Next(2)) {
                BtlSprite_SetFlip(&child->sprite, 1);
            }
            BtlSe_PlayAtMainX(329, child->position.x);
            return 1;
        case 1:
            child = task->data;
            if (SpriteMgr_IsAnimationFinished(&child->sprite.sprite)) {
                return 0;
            }
            switch (child->state) {
                case 0:
                    child->state = 1;
                    break;
                case 1:
                    if (BtlPsyUtil_IsTaskValid(&child->parentTaskId) == 0) {
                        child->state = 2;
                        break;
                    }
                    child->position.x += FX_Mul(child->speed, COS2(FX_SinCosTable_, child->angle));
                    child->position.y += FX_Mul(child->speed, SIN2(FX_SinCosTable_, child->angle));
                    if (BtlPsyUtil_AttackAt(&child->effect->streak, (u16)child->attackId, child->position.x, child->position.y,
                                            0, 0, 0) == 1)
                    {
                        child->speed = 0;
                    }
                    break;
                case 2:
                    child->opacity -= 0x1800;
                    if (child->opacity < 0x1000) {
                        return 0;
                    }
                    break;
            }
            BtlSprite_Update(&child->sprite);
            return 1;
        case 2: {
            s32 y;
            child                  = task->data;
            child->affine.rotation = 0;
            child->affine.scaleX   = (child->sprite.flags & BTL_SPRITE_FLAG_FLIPPED) ? -child->scale : child->scale;
            child->affine.scaleY   = child->scale;
            child->affine.unk_0C   = 0;
            child->affine.unk_0E   = 0;
            child->sprite.sprite.unk_0A.unk_00 = 1;
            child->sprite.affine               = &child->affine;
            y                                  = BtlStage_ToScreenY(0, child->position.y, 0);
            BtlSprite_SetPosition(&child->sprite, BtlStage_ToScreenX(0, child->position.x), y);
            BtlSprite_SetSortKey(&child->sprite, child->position.y + 0x1F4000);
            if (child->opacity < 0x1F000) {
                BtlSprite_RenderTranslucent(&child->sprite, child->opacity >> 12);
            } else {
                BtlSprite_Render(&child->sprite);
            }
            return 1;
        }
        case 3:
            child = task->data;
            BtlSprite_Release(&child->sprite);
            return 1;
    }
}

static const TaskHandle SubTsk_BtlPsy_FireChild = {"SubTsk_BtlPsy_FireChild", SubTsk_BtlPsy_FireChild_RunTask,
                                                   sizeof(BtlPsyFireChild)};
