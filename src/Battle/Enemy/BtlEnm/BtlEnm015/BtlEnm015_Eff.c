#include "Battle/Enemy/BtlEnm/BtlEnm015.h"

#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"
#include "SpriteMgr.h"
#include <nitro/mi/cpumem.h>

typedef struct BtlEnm015Eff {
    /* 0x00 */ BattleSprite sprite;
    /* 0x60 */ s32          unk_60;
    /* 0x64 */ s32          unk_64;
    /* 0x68 */ s32          unk_68;
    /* 0x6C */ BtlEnm015*   unk_6C;
} BtlEnm015Eff; // Size: 0x70

static s32 func_ov013_021260e8(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlEnm015_Eff = {"Tsk_BtlEnm015_Eff", func_ov013_021260e8, 0x70};

static void func_ov013_02125fd0(BtlEnm015Eff* data, Enm015Spawn* args) {
    BtlEnm015* owner = args->unk_00;
    s32        flag  = 0;

    MI_CpuSet(data, 0, sizeof(BtlEnm015Eff));
    data->unk_6C = args->unk_00;
    data->unk_60 = args->unk_08;
    data->unk_64 = args->unk_0C;
    data->unk_68 = args->unk_10;

    if (args->unk_04 == 1) {
        flag = 0x118;
    }
    s32 engine = owner->base.sprite.sprite.bits_0_1;

    BattleSpriteAnimation anim;
    BtlSprite_InitAnim(&anim.anim, engine, func_ov013_021256c0(owner->base.spriteIndex));
    s16               unk20 = func_ov013_021256d0(owner->base.spriteIndex);
    BattleSpriteAnim* table = func_ov013_021256e4();
    BattleSpriteAnim* entry = &table[args->unk_04];
    anim.anim.bits_10_11    = 1;
    anim.anim.unk_1C        = entry->charDataIndex;
    anim.anim.unk_1E        = (s16)(flag << 5);
    anim.anim.unk_26        = entry->cellDataIndex;
    anim.anim.unk_28        = entry->animDataIndex;
    anim.anim.unk_20        = unk20;
    anim.anim.unk_22        = 2;
    anim.anim.animIndex     = entry->animIndex + 1;
    anim.animTable          = table;
    BtlSprite_Load(&data->sprite, &anim);
    BtlSprite_SetAnimFromTable(&data->sprite, args->unk_04, 1);
    BtlSprite_SetFlip(&data->sprite, data->unk_6C->base.sprite.flags & BTL_SPRITE_FLAG_FLIPPED);
}

static s32 func_ov013_021260e8(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlEnm015Eff* data  = task->data;
    BtlEnm015*    owner = data->unk_6C;

    switch (stage) {
        case 0:
            func_ov013_02125fd0(data, (Enm015Spawn*)args);
            break;
        case 1:
            if (BtlEnmMgr_IsSpecialActive() != 0) {
                return 0;
            }
            if (owner->base.actor.flags & ACTOR_FLAG_DEFEATED) {
                return 0;
            }
            if (SpriteMgr_IsAnimationFinished(&data->sprite.sprite) != 0) {
                return 0;
            }
            BtlSprite_Update(&data->sprite);
            break;
        case 2: {
            s16 x;
            s16 y;
            BtlStage_WorldToScreen(BtlEnmMgr_IsSubScreen(&data->sprite) ? 1 : 0, &x, &y, data->unk_60, data->unk_64,
                                   data->unk_68);
            BtlSprite_SetPosition(&data->sprite, x, y);
            BtlSprite_SetSortKey(&data->sprite, 0x7FFFFFFF - data->unk_64);
            BtlSprite_Render(&data->sprite);
        } break;
        case 3:
            BtlSprite_Release(&data->sprite);
            break;
    }
    return 1;
}
