#include "Battle/Enemy/Tasks/BtlEff_SideMove.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Tasks/BtlEff.h"
#include "Engine/EasyTask.h"
#include "FixedPoint.h"
#include <nitro/mi/cpumem.h>

/// One sprite that flies out of the boss.
typedef struct BtlEffSideMove {
    /* 0x00 */ BattleSprite      sprite;
    /* 0x60 */ BattleNoiseActor* actor;
    /* 0x64 */ Vec               position;
    /* 0x70 */ s32               velocityX;
    /* 0x74 */ s32               velocityY;
    /* 0x78 */ s32               fall;
    /* 0x7C */ s16               frame;
    /* 0x7E */ u16               reserved7E;
} BtlEffSideMove; // Size: 0x80

static s32 BtlEff_SideMove_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle BtlEff_SideMove = {"BtlEff_SideMove", BtlEff_SideMove_RunTask, sizeof(BtlEffSideMove)};

/// The animation table of the flying pieces.
static const BattleSpriteAnim BtlEff_SideMove_Anims[2] = {
    {31, 33, 32, 0},
    {31, 33, 32, 1},
};

static s32 BtlEff_SideMove_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlEffSideMove* self   = task->data;
    s32             result = 1;

    if (self) {
        switch (stage) {
            case 0: {
                s16 x;
                s16 y;

                MI_CpuSet(self, 0, sizeof(*self));
                self->actor      = args;
                self->position.x = self->actor->base.actor.position.x;
                self->position.y = self->actor->base.actor.position.y;
                self->position.z = self->actor->base.actor.position.z;
                self->velocityX  = (self->actor->base.homeX - self->actor->base.actor.position.x) / 30;
                self->velocityY  = (self->actor->base.homeY - self->actor->base.actor.position.y) / 20;
                self->fall       = -I2F(10);
                self->frame      = 0;
                BtlSprite_LoadFromTable(1, &self->sprite, &Iden_BtlMenu, BtlEff_SideMove_Anims, 0, 63, 0);
                BtlSprite_SetAnimFromTable(&self->sprite, 0, 1);
                if (self->actor->base.actor.position.x > gBattle->partner->position.x) {
                    BtlSprite_SetFlip(&self->sprite, 1);
                    self->position.x -= I2F(24);
                } else {
                    BtlSprite_SetFlip(&self->sprite, 0);
                    self->position.x += I2F(24);
                }
                self->position.y += 0x8000;
                break;
            }
            case 1:
                if (SpriteMgr_IsAnimationFinished(&self->sprite.sprite)) {
                    result = 0;
                }
                BtlSprite_Update(&self->sprite);
                self->position.x += self->velocityX;
                self->position.y += self->velocityY;
                self->position.z += self->fall + FX32_CONVERT(self->frame);
                self->frame++;
                break;
            case 2: {
                s16 x;
                s16 y;

                BtlStage_WorldToScreen(1, &x, &y, self->position.x, self->position.y, self->position.z);
                BtlSprite_SetPosition(&self->sprite, x, y);
                BtlSprite_SetSortKey(&self->sprite, 0x7FFFFFFF - (self->position.y + 0x8000));
                BtlSprite_Render(&self->sprite);
                break;
            }
            case 3:
                BtlSprite_Release(&self->sprite);
                break;
        }
    }
    return result;
}
