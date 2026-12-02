#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyElementBindArgs {
    BattlePsych*      effect;
    BattleEnemyActor* unit;
    s32               kind;
    s32               attackId;
} BtlPsyElementBindArgs; // Size: 0x10

typedef struct BtlPsyElementBind {
    /* 0x00 */ BattlePsych*      effect;
    /* 0x04 */ BattleEnemyActor* unit;
    /* 0x08 */ Vec               position;
    /* 0x14 */ s16               height;
    /* 0x16 */ s16               reserved;
    /* 0x18 */ s32               kind;
    /* 0x1C */ BattleSprite      sprite;
    /* 0x7C */ s32               timer;
    /* 0x80 */ s32               attackId;
} BtlPsyElementBind; // Size: 0x84

typedef struct BtlPsyElementBindSounds {
    s32 start;
    s32 hold;
    s32 release;
} BtlPsyElementBindSounds; // Size: 0xC

static const u8                      BtlPsy_ElementBind_HoldFrames[4];
static const s32                     BtlPsy_ElementBind_Anims[2];
static const BtlPsyElementBindSounds BtlPsy_ElementBind_Sounds[2];

static const TaskHandle Tsk_BtlPsy_ElementBind;

s32 BtlPsy_ElementBind_CreateTask(BattlePsych* effect, BattleEnemyActor* unit, s32 kind, s32 attackId) {
    BtlPsyElementBindArgs args;

    args.effect   = effect;
    args.unit     = unit;
    args.kind     = kind;
    args.attackId = attackId;
    BtlPsyUtil_CreateTask(&Tsk_BtlPsy_ElementBind, &args);
    return 1;
}

// Nonmatching: the sound table is indexed differently.
static s32 BtlPsy_ElementBind_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlPsyElementBindArgs* arg = args;
    BtlPsyElementBind*     self;

    switch (stage) {
        default:
        case 0: {
            self = task->data;
            MI_CpuSet(self, 0, sizeof(*self));
            self->effect   = arg->effect;
            self->unit     = arg->unit;
            self->kind     = arg->kind;
            self->attackId = arg->attackId;
            self->timer    = 0;
            BtlPsyAnim_Load(&self->sprite, 2, 1, BtlPsy_ElementBind_Anims[self->kind], 1);
            BtlPsyMgr_UseOnce(self->effect);
            BtlPsyMgr_StartUseFlash(self->effect);
            BtlPsyUtil_Hold(arg->unit, 3);
            s32 x     = self->unit->actor.position.x;
            s32 sound = BtlPsy_ElementBind_Sounds[self->kind].start;
            if (sound < 1388) {
                BtlSe_PlayAtMainX(sound, x);
            }
            return 1;
        }
        case 1: {
            self                   = task->data;
            BattleEnemyActor* unit = self->unit;
            switch (self->sprite.animTableIndex) {
                case 0:
                    self->timer++;
                    if (self->timer == BtlPsy_ElementBind_HoldFrames[self->kind]) {
                        s32 sound = BtlPsy_ElementBind_Sounds[self->kind].hold;
                        s32 x     = self->unit->actor.position.x;
                        if (sound < 1388) {
                            BtlSe_PlayAtMainX(sound, x);
                        }
                    }
                    if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                        BtlPsyAnim_SetAnim(&self->sprite, BtlPsy_ElementBind_Anims[self->kind] + 1, 0);
                        self->timer = 0;
                    }
                    break;
                case 1:
                    if (BtlPsyUtil_CanRelease(unit, 3)) {
                        if (++self->timer != self->effect->params[0]) {
                            break;
                        }
                        BtlPsyAnim_SetAnim(&self->sprite, BtlPsy_ElementBind_Anims[self->kind] + 2, 1);
                        self->position.x = unit->actor.position.x;
                        self->position.y = unit->actor.position.y;
                        self->position.z = unit->actor.position.z;
                        self->height     = unit->actor.centerHeight;
                        s32 sound        = BtlPsy_ElementBind_Sounds[self->kind].release;
                        if (sound < 1388) {
                            BtlSe_PlayAtMainX(sound, self->position.x);
                        }
                        BtlPsyUtil_Release(unit, 3);
                    } else if ((unit->actor.flags & ACTOR_FLAG_HELD) && unit->actor.holderId == 5) {
                        BtlPsyUtil_ImpactUnit(&self->effect->streak, (u16)self->attackId, unit);
                    } else {
                        BtlPsyAnim_SetAnim(&self->sprite, BtlPsy_ElementBind_Anims[self->kind] + 2, 1);
                        self->position.x = unit->actor.position.x;
                        self->position.y = unit->actor.position.y;
                        self->position.z = unit->actor.position.z;
                        self->height     = unit->actor.centerHeight;
                        s32 sound        = BtlPsy_ElementBind_Sounds[self->kind].release;
                        if (sound < 1388) {
                            BtlSe_PlayAtMainX(sound, self->position.x);
                        }
                    }
                    break;
                case 2:
                    if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                        return 0;
                    }
                    break;
            }
            if (BtlPsyUtil_CanRelease(unit, 3)) {
                s32 width = unit->actor.radius;
                BtlStage_ClampToFloor(&unit->actor.position.x, &unit->actor.position.y, width * 4096, (width / 2) * 4096);
            }
            BtlSprite_Update(&self->sprite);
            return 1;
        }
        case 2:
            self = task->data;
            if (self->sprite.animTableIndex == 2) {
                s32 x = BtlStage_ToScreenX(0, self->position.x);
                s32 y = BtlStage_ToScreenY(0, self->position.y, self->position.z);
                BtlSprite_SetPosition(&self->sprite, x, (s16)(y - self->height));
            } else {
                BattleActor* actor = &self->unit->actor;
                BtlSprite_SetPosition(&self->sprite, actor->screenX, (s16)(actor->screenY - actor->centerHeight));
            }
            BtlSprite_SetSortKey(&self->sprite, self->unit->actor.position.y + 0x1F4000);
            BtlSprite_Render(&self->sprite);
            return 1;
        case 3:
            self = task->data;
            BtlSprite_Release(&self->sprite);
            return 1;
    }
}

static const u8                      BtlPsy_ElementBind_HoldFrames[4] = {21, 25, 0, 0};
static const s32                     BtlPsy_ElementBind_Anims[2]      = {183, 186};
static char                          BtlPsy_ElementBind_TaskName[24];
static const TaskHandle              Tsk_BtlPsy_ElementBind       = {BtlPsy_ElementBind_TaskName, BtlPsy_ElementBind_RunTask,
                                                                     sizeof(BtlPsyElementBind)};
static const BtlPsyElementBindSounds BtlPsy_ElementBind_Sounds[2] = {
    {94, 95, 96},
    {97, 98, 99}
};
static char BtlPsy_ElementBind_TaskName[24] = "Tsk_BtlPsy_ElementBind";
