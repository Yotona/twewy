#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Engine/EasyTask.h"
#include "Engine/Math/Random.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

/// The task parameter: the root of the beam to follow and how the beam grows along it.
typedef struct BtlEnmShotLaserSubArgs {
    /* 0x00 */ BattleEnemyShotSource* source;
    /* 0x04 */ BattleList*            list;  // the roots of the beam
    /* 0x08 */ BattleEnemyShotRoot*   root;  // the root this segment lies on
    /* 0x0C */ u16                    animation;
    /* 0x0E */ s16                    inset; // half width of the beam, pixels
    /* 0x10 */ s16                    length;
    /* 0x14 */ s32                    step;  // growth per frame
    /* 0x18 */ s16                    delay;
} BtlEnmShotLaserSubArgs;                    // Size: 0x1C

typedef struct BtlEnmShotLaserSub {
    /* 0x000 */ BattleSprite           sprite;  // the main beam
    /* 0x060 */ BattleSprite           sprite2; // the glow
    /* 0x0C0 */ BattleEnemyShotSource* source;
    /* 0x0C4 */ BattleList*            list;
    /* 0x0C8 */ BattleEnemyShotRoot*   root; // the next root, spawns the next segment when this one has finished
    /* 0x0CC */ u16                    direction;
    /* 0x0CE */ u16                    reservedCE;
    /* 0x0D0 */ s32                    x;
    /* 0x0D4 */ s32                    y;
    /* 0x0D8 */ s32                    z;
    /* 0x0DC */ s32                    step;
    /* 0x0E0 */ s16                    inset;
    /* 0x0E2 */ s16                    length;
    /* 0x0E4 */ u16                    animation;
    /* 0x0E6 */ s16                    delay;
    /* 0x0E8 */ s16                    timer;
    /* 0x0EA */ s16                    phase;
    /* 0x0EC */ s32                    growX;
    /* 0x0F0 */ s32                    growY;
    /* 0x0F4 */ s32                    growTotal;
    /* 0x0F8 */ s32                    targetX;
    /* 0x0FC */ s32                    targetY;
} BtlEnmShotLaserSub; // Size: 0x100

static const TaskHandle Tsk_BtlEnmShot_LaserSub;

void func_ov003_020d07a8(BattleEnemyShotSource* source, BattleList* list, BattleEnemyShotRoot* root, u16 animation, s16 inset,
                         s16 length, s32 step, s16 delay) {
    BtlEnmShotLaserSubArgs args;
    MI_CpuSet(&args, 0, sizeof(args));
    args.source    = source;
    args.list      = list;
    args.root      = root;
    args.animation = animation;
    args.inset     = inset;
    args.length    = length;
    args.step      = step;
    args.delay     = delay;
    EasyTask_CreateTask(&gBattle->mainPool, &Tsk_BtlEnmShot_LaserSub, NULL, 0, NULL, &args);
}

static s32 BtlEnmShot_LaserSub_Init(BtlEnmShotLaserSub* self, BtlEnmShotLaserSubArgs* args) {
    const BattleSpriteDesc* visual = args->source->visual;
    const BattleSpriteAnim* entry  = &visual->table[visual->entry];

    MI_CpuSet(self, 0, sizeof(*self));
    self->source    = args->source;
    self->list      = args->list;
    self->growX     = 0x1000;
    self->growY     = 0x1000;
    self->animation = args->animation;
    self->inset     = args->inset;
    self->length    = args->length;
    self->step      = args->step;
    self->delay     = args->delay;
    BtlSprite_LoadDirect(2, &self->sprite, visual->iden, entry->charDataIndex, entry->animDataIndex, entry->cellDataIndex,
                         visual->paletteEntry, entry->animIndex);
    BtlSprite_SetAnim(&self->sprite, args->source->animation, 0);
    BtlSprite_LoadDirect(2, &self->sprite2, visual->iden, entry->charDataIndex, entry->animDataIndex, entry->cellDataIndex,
                         visual->paletteEntry, entry->animIndex);
    BtlSprite_SetAnim(&self->sprite2, self->animation, 0);
    if (args->root == NULL) {
        func_ov003_020d117c(self->list);
        return 0;
    }
    self->root =
        func_ov003_020d11b8(args->root, &self->direction, &self->targetX, &self->targetY, &self->x, &self->y, &self->z);
    return 1;
}

static s32 BtlEnmShot_LaserSub_Update(BtlEnmShotLaserSub* self) {
    BattleAttackInfo info;
    s16              x, y;
    s32              boxX, boxY, boxZ;
    s32              halfWidth, halfHeight;

    if (gBattle->flags & BATTLE_FLAG_ACTORS_FROZEN) {
        return 1;
    }
    if (BtlEnmMgr_IsSpecialActive()) {
        func_ov003_020d117c(self->list);
        return 0;
    }
    switch (self->phase) {
        case 0:
            if (self->direction == 0x4000 || self->direction == 0xC000) {
                self->growY += self->step;
                self->growTotal += self->step;
                if (self->growY >= self->targetY) {
                    self->growY     = self->targetY;
                    self->growTotal = self->targetY;
                    self->phase++;
                    if (self->direction == 0x4000) {
                        self->y -= FX_Mul(self->targetY, FX32_CONVERT(self->inset));
                    } else {
                        self->y += FX_Mul(self->targetY, FX32_CONVERT(self->inset));
                    }
                    self->direction += 0x8000;
                }
            } else {
                self->growX += self->step;
                self->growTotal += self->step;
                if (self->growX >= self->targetX) {
                    self->growX     = self->targetX;
                    self->growTotal = self->targetX;
                    self->phase++;
                    if (self->direction == 0) {
                        self->x -= FX_Mul(self->targetX, FX32_CONVERT(self->inset));
                    } else {
                        self->x += FX_Mul(self->targetX, FX32_CONVERT(self->inset));
                    }
                    self->direction += 0x8000;
                }
            }
            break;
        case 1:
            if (self->direction == 0x4000 || self->direction == 0xC000) {
                self->growY -= self->step;
                if (self->growY <= 0x1000) {
                    self->phase++;
                    self->growX = 0;
                    self->growY = 0;
                }
            } else {
                self->growX -= self->step;
                if (self->growX <= 0x1000) {
                    self->phase++;
                    self->growX = 0;
                    self->growY = 0;
                }
            }
            break;
        case 2:
            self->timer++;
            if (self->timer > self->delay) {
                if (self->root) {
                    func_ov003_020d07a8(self->source, self->list, self->root, self->animation, self->inset, self->length,
                                        self->step, self->delay);
                    func_ov003_020cccf0(0, self->source);
                } else {
                    func_ov003_020d117c(self->list);
                }
                self->phase++;
            }
            break;
        case 3:
            return 0;
    }
    info      = *BtlHit_GetAttackInfo(self->source->core.attackId);
    halfWidth = FX_Mul(self->growX, FX32_CONVERT(self->inset)) >> 1;
    if (halfWidth < 0x1000) {
        halfWidth = 0x1000;
    }
    halfHeight = FX_Mul(self->growY, FX32_CONVERT(self->inset)) >> 1;
    if (halfHeight < 0x1000) {
        halfHeight = 0x1000;
    }
    info.halfWidth  = halfWidth >> 12;
    info.halfHeight = halfHeight >> 12;
    boxX            = self->x;
    boxY            = self->y;
    boxZ            = self->z;
    switch (self->direction) {
        case 0:
            boxX -= FX_Mul(self->growX, FX32_CONVERT(self->inset)) >> 1;
            break;
        case 0x8000:
            boxX += FX_Mul(self->growX, FX32_CONVERT(self->inset)) >> 1;
            break;
        case 0x4000:
            boxY -= FX_Mul(self->growY, FX32_CONVERT(self->inset)) >> 1;
            break;
        case 0xC000:
            boxY += FX_Mul(self->growY, FX32_CONVERT(self->inset)) >> 1;
            break;
    }
    BtlStage_WorldToScreen(0, &x, &y, boxX, boxY, boxZ);
    BtlHit_AttackAtScreen(&info, &self->source->core.owner->base.actor.baseArgs, x, y);
    BtlSprite_Update(&self->sprite);
    BtlSprite_Update(&self->sprite2);
    return 1;
}

// Nonmatching: the compiled body is longer than the original.
static s32 BtlEnmShot_LaserSub_Render(BtlEnmShotLaserSub* self) {
    s16 x, y;
    s32 scaleX  = self->growX;
    s32 yOffset = 0;
    s32 xOffset = 0;
    s32 scaleY  = self->growY;

    if (self->direction == 0x4000 || self->direction == 0xC000) {
        scaleX = self->growY;
        scaleY = self->growX;
    }
    switch (self->direction) {
        case 0x8000:
            yOffset = -1;
            break;
        case 0x4000:
            xOffset = -1;
            break;
    }
    BtlStage_WorldToScreen(0, &x, &y, self->x, self->y, self->z);
    BtlSprite_SetPosition(&self->sprite, (s16)(x + xOffset), (s16)(y + yOffset));
    BtlSprite_SetAffineTransform(&self->sprite, self->direction, scaleX, scaleY, 1);
    BtlSprite_SetSortKey(&self->sprite, 0x96000);
    BtlSprite_Render(&self->sprite);
    BtlStage_WorldToScreen(0, &x, &y, self->x, self->y, self->z);
    BtlSprite_SetPosition(&self->sprite2, x, y);
    BtlSprite_SetSortKey(&self->sprite2, 0x12C000);
    BtlSprite_Render(&self->sprite2);
    return 1;
}

static s32 BtlEnmShot_LaserSub_Release(BtlEnmShotLaserSub* self) {
    BtlSprite_Release(&self->sprite);
    BtlSprite_Release(&self->sprite2);
    return 1;
}

static s32 BtlEnmShot_LaserSub_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlEnmShotLaserSub* self = task->data;

    switch (stage) {
        case 0:
            return BtlEnmShot_LaserSub_Init(self, args);
        case 1:
            return BtlEnmShot_LaserSub_Update(self);
        case 2:
            return BtlEnmShot_LaserSub_Render(self);
        case 3:
            return BtlEnmShot_LaserSub_Release(self);
        default:
            return 1;
    }
}

void func_ov003_020d117c(BattleList* list) {
    BattleEnemyShotRoot* node = BtlList_GetHead(list);

    if (node == NULL) {
        return;
    }
    for (; node != NULL; node = BtlList_GetNext(&node->node)) {
        node->active = 0;
    }
    BtlList_Init(list);
}

BattleEnemyShotRoot* func_ov003_020d11b8(BattleEnemyShotRoot* root, u16* angle, s32* scaleX, s32* scaleY, s32* x, s32* y,
                                         s32* z) {
    if (root == NULL) {
        return NULL;
    }
    if (angle) {
        *angle = root->angle;
    }
    if (scaleX) {
        *scaleX = root->scaleX;
    }
    if (scaleY) {
        *scaleY = root->scaleY;
    }
    if (x) {
        *x = root->position.x;
    }
    if (y) {
        *y = root->position.y;
    }
    if (z) {
        *z = root->position.z;
    }
    return BtlList_GetNext(&root->node);
}

static const TaskHandle Tsk_BtlEnmShot_LaserSub = {"Tsk_BtlEnmShot_LaserSub", BtlEnmShot_LaserSub_RunTask,
                                                   sizeof(BtlEnmShotLaserSub)};
