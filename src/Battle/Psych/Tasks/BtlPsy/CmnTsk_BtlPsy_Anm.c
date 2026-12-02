#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "FixedPoint.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

// Runtime form of the common psych animation, including its optional affine transform.
typedef struct BtlPsyAnm {
    /* 0x00 */ u32            flags; // BattlePsychAnimFlags
    /* 0x04 */ Vec            position;
    /* 0x10 */ BattleActor*   actor;
    /* 0x14 */ BattleSprite   sprite;
    /* 0x74 */ OamAffineParam affine;
    /* 0x84 */ s32            sortKey;
    /* 0x88 */ s32            opacity;
    /* 0x8C */ s32            opacityStep;
    /* 0x90 */ s32            angle;
    /* 0x94 */ s32            scaleX;
    /* 0x98 */ s32            scaleY;
    /* 0x9C */ Vec            velocity;
    /* 0xA8 */ Vec            acceleration;
    /* 0xB4 */ u16            timer;
    /* 0xB6 */ u16            pad_B6;
} BtlPsyAnm; // Size: 0xB8

static const TaskHandle CmnTsk_BtlPsy_Anm;

s32 CmnTsk_BtlPsy_Anm_CreateTask(BattlePsychAnimArgs* args) {
    return BtlPsyUtil_CreateTask(&CmnTsk_BtlPsy_Anm, args);
}

void CmnTsk_BtlPsy_Anm_Init(BattlePsychAnimArgs* args, s32 x, s32 y, s32 z, s32 engine, s32 kind) {
    MI_CpuSet(args, 0, sizeof(*args));
    args->position.x = x;
    args->position.y = y;
    args->position.z = z;
    args->engine     = engine;
    args->direct     = 1;
    args->kind       = kind;
}

void CmnTsk_BtlPsy_Anm_InitScreen(BattlePsychAnimArgs* args, s32 x, s32 y, s32 engine, s32 kind) {
    MI_CpuSet(args, 0, sizeof(*args));
    args->flags |= BTL_PSY_ANIM_SCREEN_POS;
    args->position.x = x;
    args->position.y = y;
    args->position.z = 0x1000;
    args->engine     = engine;
    args->direct     = 1;
    args->kind       = kind;
}

void CmnTsk_BtlPsy_Anm_InitOnActor(BattlePsychAnimArgs* args, BattleActor* actor, s32 engine, s32 kind) {
    MI_CpuSet(args, 0, sizeof(*args));
    args->flags |= BTL_PSY_ANIM_ON_ACTOR;
    args->actor  = actor;
    args->engine = engine;
    args->direct = 1;
    args->kind   = kind;
}

void CmnTsk_BtlPsy_Anm_SetSortKey(BattlePsychAnimArgs* args, s32 sortKey) {
    args->flags |= BTL_PSY_ANIM_SORT_KEY;
    args->sortKey = sortKey;
}

void CmnTsk_BtlPsy_Anm_SetOpacity(BattlePsychAnimArgs* args, s32 opacity) {
    args->flags |= BTL_PSY_ANIM_TRANSLUCENT;
    args->opacity = I2F(opacity);
}

void CmnTsk_BtlPsy_Anm_SetAffine(BattlePsychAnimArgs* args, s32 angle, s32 scaleX, s32 scaleY) {
    args->flags |= BTL_PSY_ANIM_AFFINE;
    args->angle  = angle;
    args->scaleX = scaleX;
    args->scaleY = scaleY;
}

void CmnTsk_BtlPsy_Anm_SetFlip(BattlePsychAnimArgs* args) {
    args->flags |= BTL_PSY_ANIM_FLIP;
}

void CmnTsk_BtlPsy_Anm_SetFade(BattlePsychAnimArgs* args, s32 opacity, s32 step) {
    args->flags |= BTL_PSY_ANIM_TRANSLUCENT | BTL_PSY_ANIM_FADE;
    args->opacity     = opacity;
    args->opacityStep = step;
}

void CmnTsk_BtlPsy_Anm_SetMotion(BattlePsychAnimArgs* args, s32 x, s32 y, s32 z) {
    args->flags |= BTL_PSY_ANIM_MOTION;
    args->velocity.x = x;
    args->velocity.y = y;
    args->velocity.z = z;
}

void CmnTsk_BtlPsy_Anm_SetLifetime(BattlePsychAnimArgs* args, u16 lifetime) {
    args->flags |= BTL_PSY_ANIM_TIMED;
    args->lifetime = lifetime;
}

static s32 CmnTsk_BtlPsy_Anm_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BattlePsychAnimArgs* arg = args;
    BtlPsyAnm*           anim;

    switch (stage) {
        default:
        case 0: {
            u16 autoFinish;
            anim = task->data;
            MI_CpuSet(anim, 0, sizeof(*anim));
            anim->flags    = arg->flags;
            anim->position = arg->position;
            if ((arg->flags & BTL_PSY_ANIM_SCREEN_POS) && (arg->flags & BTL_PSY_ANIM_SCREEN_SPACE) == 0) {
                anim->position.x = BtlStage_ToWorldX(0, (s16)anim->position.x);
                anim->position.y = BtlStage_ToWorldY(0, (s16)anim->position.y, anim->position.z);
            }
            if (anim->flags & BTL_PSY_ANIM_ON_ACTOR) {
                anim->actor = arg->actor;
            }
            if (anim->flags & BTL_PSY_ANIM_TRANSLUCENT) {
                anim->opacity     = arg->opacity;
                anim->opacityStep = arg->opacityStep;
            }
            if (anim->flags & BTL_PSY_ANIM_MOTION) {
                anim->velocity     = arg->velocity;
                anim->acceleration = arg->acceleration;
            }
            if (anim->flags & BTL_PSY_ANIM_SORT_KEY) {
                anim->sortKey = arg->sortKey;
            }
            if (anim->flags & BTL_PSY_ANIM_AFFINE) {
                anim->angle  = arg->angle;
                anim->scaleX = arg->scaleX;
                anim->scaleY = arg->scaleY;
            }
            autoFinish = 1;
            if (anim->flags & BTL_PSY_ANIM_TIMED) {
                anim->timer = arg->lifetime;
                autoFinish  = 0;
            }
            BtlPsyAnim_Load(&anim->sprite, arg->engine, arg->direct, arg->kind, autoFinish);
            return 1;
        }
        case 1:
            anim = task->data;
            if (anim->flags & BTL_PSY_ANIM_TIMED) {
                anim->timer--;
                if (anim->timer == 0) {
                    return 0;
                }
            } else if (SpriteMgr_IsAnimationFinished(&anim->sprite.sprite)) {
                return 0;
            }
            if (anim->flags & BTL_PSY_ANIM_STARTED) {
                if (anim->flags & BTL_PSY_ANIM_MOTION) {
                    Vec_Add(&anim->position, &anim->velocity, &anim->position);
                    Vec_Add(&anim->velocity, &anim->acceleration, &anim->velocity);
                }
                if (anim->flags & BTL_PSY_ANIM_FADE) {
                    anim->opacity += anim->opacityStep;
                    if (anim->opacity > 0x1F000) {
                        anim->opacity = 0x1F000;
                    } else if (anim->opacity < 0x1000) {
                        anim->opacity = 0x1000;
                    }
                }
            }
            if ((anim->flags & BTL_PSY_ANIM_ON_ACTOR) && (anim->actor->flags & ACTOR_FLAG_DEFEATED)) {
                anim->position.x = anim->actor->position.x;
                anim->position.y = anim->actor->position.y;
                anim->position.z = anim->actor->position.z;
                anim->flags &= ~BTL_PSY_ANIM_ON_ACTOR;
            }
            BtlSprite_Update(&anim->sprite);
            anim->flags |= BTL_PSY_ANIM_STARTED;
            return 1;
        case 2: {
            BtlPsyAnm* anim = task->data;
            s32        y, x;
            if (anim->flags & BTL_PSY_ANIM_ON_ACTOR) {
                x = BtlStage_ToScreenX(0, anim->actor->position.x);
                y = BtlStage_ToScreenY(0, anim->actor->position.y, anim->actor->position.z);
                BtlSprite_SetSortKey(&anim->sprite, anim->actor->position.y + 0x1F4000);
            } else if (anim->flags & BTL_PSY_ANIM_SCREEN_SPACE) {
                x = (s16)anim->position.x;
                y = (s16)anim->position.y;
                BtlSprite_SetSortKey(&anim->sprite, (BtlStage_ToWorldY(0, y, anim->position.z) << 12) + 0x384000);
            } else {
                x = BtlStage_ToScreenX(0, anim->position.x);
                y = BtlStage_ToScreenY(0, anim->position.y, anim->position.z);
                BtlSprite_SetSortKey(&anim->sprite, anim->position.y + 0x1F4000);
            }
            BtlSprite_SetPosition(&anim->sprite, x, y);
            if (anim->flags & BTL_PSY_ANIM_SORT_KEY) {
                BtlSprite_SetSortKey(&anim->sprite, (anim->sortKey << 12) + 0x384000);
            }
            if (anim->flags & BTL_PSY_ANIM_AFFINE) {
                s32 scaleY            = anim->scaleY;
                s32 scaleX            = anim->scaleX;
                anim->affine.rotation = anim->angle;
                if (anim->sprite.flags & BTL_SPRITE_FLAG_FLIPPED) {
                    scaleX = -scaleX;
                }
                anim->affine.scaleX               = scaleX;
                anim->affine.scaleY               = scaleY;
                anim->affine.unk_0C               = 0;
                anim->affine.unk_0E               = 0;
                anim->sprite.affine               = &anim->affine;
                anim->sprite.sprite.unk_0A.unk_00 = 1;
            }
            if (anim->flags & BTL_PSY_ANIM_FLIP) {
                BtlSprite_SetFlip(&anim->sprite, 1);
            }
            if (anim->flags & BTL_PSY_ANIM_TRANSLUCENT) {
                BtlSprite_RenderTranslucent(&anim->sprite, anim->opacity >> 12);
            } else {
                BtlSprite_Render(&anim->sprite);
            }
            return 1;
        }
        case 3:
            anim = task->data;
            BtlSprite_Release(&anim->sprite);
            return 1;
    }
}

static char             CmnTsk_BtlPsy_Anm_TaskName[20] = "CmnTsk_BtlPsy_Anm";
static const TaskHandle CmnTsk_BtlPsy_Anm = {CmnTsk_BtlPsy_Anm_TaskName, CmnTsk_BtlPsy_Anm_RunTask, sizeof(BtlPsyAnm)};
