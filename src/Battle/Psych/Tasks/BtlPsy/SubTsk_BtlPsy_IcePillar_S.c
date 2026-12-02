#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyMgr.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Engine/EasyTask.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlPsyIcePillarArgs {
    BattlePsych* effect;
    Vec2p        position;
    s32          attackId;
} BtlPsyIcePillarArgs; // Size: 0x10

typedef struct BtlPsyIcePillar {
    /* 0x000 */ BtlPsyIcePillarArgs args;
    /* 0x010 */ BattleSprite        sprites[4];
} BtlPsyIcePillar; // Size: 0x190

static const s32 SubTsk_BtlPsy_IcePillar_S_Anims[3];

static const TaskHandle SubTsk_BtlPsy_IcePillar_S;

/// Starts the ice-pillar sibling task with the four arguments it consumes.
s32 SubTsk_BtlPsy_IcePillar_S_CreateTask(BattlePsych* effect, s32 x, s32 y, s32 attackId) {
    BtlPsyIcePillarArgs args;

    args.effect     = effect;
    args.position.x = x;
    args.position.y = y;
    args.attackId   = attackId;
    return BtlPsyUtil_CreateTask(&SubTsk_BtlPsy_IcePillar_S, &args);
}

static s32 SubTsk_BtlPsy_IcePillar_S_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlPsyIcePillarArgs* arg = args;
    BtlPsyIcePillar*     self;

    switch (stage) {
        default:
        case 0:
            self = task->data;
            MI_CpuSet(self, 0, sizeof(*self));
            self->args.effect     = arg->effect;
            self->args.position.x = arg->position.x;
            self->args.position.y = arg->position.y;
            BtlStage_ClampToFloor(&self->args.position.x, &self->args.position.y, 0, 0);
            self->args.attackId = arg->attackId;
            BtlPsyAnim_Load(&self->sprites[0], 2, 1, SubTsk_BtlPsy_IcePillar_S_Anims[self->args.effect->index], 1);
            BtlPsyAnim_Load(&self->sprites[1], 2, 1, SubTsk_BtlPsy_IcePillar_S_Anims[self->args.effect->index], 1);
            BtlPsyAnim_Load(&self->sprites[2], 2, 1, SubTsk_BtlPsy_IcePillar_S_Anims[self->args.effect->index], 1);
            BtlPsyAnim_Load(&self->sprites[3], 2, 1, SubTsk_BtlPsy_IcePillar_S_Anims[self->args.effect->index], 1);
            BtlSprite_SetAnim(&self->sprites[0], 2, 1);
            BtlSprite_SetAnim(&self->sprites[1], 3, 1);
            BtlSprite_SetAnim(&self->sprites[2], 0, 1);
            BtlSprite_SetAnim(&self->sprites[3], 1, 1);
            return 1;
        case 1:
            self = task->data;
            BtlSprite_Update(&self->sprites[0]);
            BtlSprite_Update(&self->sprites[1]);
            BtlSprite_Update(&self->sprites[3]);
            BtlSprite_Update(&self->sprites[2]);
            BtlPsyUtil_AttackAt(&self->args.effect->streak, (u16)self->args.attackId, self->args.position.x,
                                self->args.position.y, 0, 0, 0);
            return SpriteMgr_IsAnimationFinished(&self->sprites[0].sprite) ? 0 : 1;
        case 2: {
            self  = task->data;
            s32 x = BtlStage_ToScreenX(0, self->args.position.x);
            s32 y = BtlStage_ToScreenY(0, self->args.position.y, 0);
            BtlSprite_SetPosition(&self->sprites[2], x, y);
            BtlSprite_SetPosition(&self->sprites[0], x, y);
            BtlSprite_SetPosition(&self->sprites[1], x, y);
            BtlSprite_SetPosition(&self->sprites[3], x, y);
            BtlSprite_SetSortKey(&self->sprites[2], self->args.position.y + 0x1F3000);
            BtlSprite_SetSortKey(&self->sprites[0], self->args.position.y + 0x1F4000);
            BtlSprite_SetSortKey(&self->sprites[1], self->args.position.y + 0x1F5000);
            BtlSprite_SetSortKey(&self->sprites[3], self->args.position.y + 0x1F6000);
            if (SpriteMgr_IsAnimationFinished(&self->sprites[2].sprite) == 0) {
                BtlSprite_Render(&self->sprites[2]);
            }
            if (SpriteMgr_IsAnimationFinished(&self->sprites[0].sprite) == 0) {
                BtlSprite_Render(&self->sprites[0]);
            }
            if (SpriteMgr_IsAnimationFinished(&self->sprites[1].sprite) == 0) {
                BtlSprite_Render(&self->sprites[1]);
            }
            if (SpriteMgr_IsAnimationFinished(&self->sprites[3].sprite) == 0) {
                BtlSprite_Render(&self->sprites[3]);
            }
            return 1;
        }
        case 3:
            self = task->data;
            BtlSprite_Release(&self->sprites[2]);
            BtlSprite_Release(&self->sprites[0]);
            BtlSprite_Release(&self->sprites[1]);
            BtlSprite_Release(&self->sprites[3]);
            return 1;
    }
}

static char             SubTsk_BtlPsy_IcePillar_S_TaskName[28] = "SubTsk_BtlPsy_IcePillar_S";
static const TaskHandle SubTsk_BtlPsy_IcePillar_S = {SubTsk_BtlPsy_IcePillar_S_TaskName, SubTsk_BtlPsy_IcePillar_S_RunTask,
                                                     sizeof(BtlPsyIcePillar)};
static const s32        SubTsk_BtlPsy_IcePillar_S_Anims[3] = {139, 139, 140};
