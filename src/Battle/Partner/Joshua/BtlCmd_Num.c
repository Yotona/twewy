#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlCmdDeck.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Partner/Joshua.h"
#include "Battle/Partner/JoshuaCard.h"
#include "Engine/EasyTask.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/Resources/TexVram.h"
#include <nitro/mi/cpumem.h>

struct BtlCmdNum;

typedef void (*BtlCmdNumCallback)(struct BtlCmdNum*);

typedef struct BtlCmdNum {
    /* 0x00 */ u16               unk_00;
    /* 0x02 */ u8                unk_02[0x2];
    /* 0x04 */ BattleSprite      sprite;
    /* 0x64 */ s32               unk_64;
    /* 0x68 */ s32               unk_68;
    /* 0x6C */ s32               unk_6C;
    /* 0x70 */ s32               unk_70;
    /* 0x74 */ BtlCmdNumCallback state;
    /* 0x78 */ s16               unk_78;
    /* 0x7A */ s16               unk_7A;
    /* 0x7C */ s32               unk_7C;
    /* 0x80 */ s32               unk_80;
    /* 0x84 */ s32               unk_84;
} BtlCmdNum; // Size: 0x88

/// Creation arguments of a BtlCmdNum: the number shown and its screen position.
typedef struct BtlCmdNumArgs {
    /* 0x0 */ u16 number;
    /* 0x4 */ s32 x;
    /* 0x8 */ s32 y;
} BtlCmdNumArgs;

static void func_ov005_020ead98(BtlCmdNum* number, BtlCmdNumCallback arg1);
static void func_ov005_020eadac(BattleSprite* arg0, u16 arg1);
static void func_ov005_020eae58(BtlNumberCard* card, u32 arg1);
static s32  func_ov005_020eaecc(void);
static s32  func_ov005_020eaf04(void);
static void func_ov005_020eaf54(BtlCmdNum* number);
static void func_ov005_020eb018(BtlCmdNum* number);
static void func_ov005_020eb0b4(BtlCmdNum* number);
static s32  BtlCmd_Num_Init(TaskPool* pool, Task* task, void* args);
static s32  BtlCmd_Num_Update(TaskPool* pool, Task* task, void* args);
static s32  BtlCmd_Num_Render(TaskPool* pool, Task* task, void* args);
static s32  BtlCmd_Num_Destroy(TaskPool* pool, Task* task, void* args);
static s32  BtlCmd_Num_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlCmd_Num = {"Tsk_BtlCmd_Num", BtlCmd_Num_RunTask, sizeof(BtlCmdNum)};

static void func_ov005_020ead98(BtlCmdNum* number, BtlCmdNumCallback arg1) {
    number->state  = arg1;
    number->unk_7A = 0;
    number->unk_78 = 0;
}

static void func_ov005_020eadac(BattleSprite* sprite, u16 arg1) {
    BattleSpriteAnimation animation;

    BtlSprite_InitAnim(&animation.anim, 1, &Iden_BtlCmd);
    animation.anim.unk_18     = 2;
    animation.anim.packIndex  = 3;
    animation.anim.bits_10_11 = 0;
    animation.anim.unk_1C     = 4;
    animation.anim.unk_26     = 5;
    animation.anim.unk_28     = 6;
    animation.anim.unk_20     = 7;
    animation.anim.animIndex  = arg1 + 1;
    animation.animTable       = 0;
    BtlSprite_Load(sprite, &animation);
    BtlSprite_SetAnim(sprite, arg1, 0);
    BtlSprite_SetPriority(sprite, 0);
    BtlSprite_SetSortKey(sprite, 2);
}

static void func_ov005_020eae58(BtlNumberCard* card, u32 arg1) {
    s32 var_r3;
    u16 temp_r2;

    temp_r2 = card->variant;
    var_r3  = 0;
    switch (temp_r2) {
        case 1:
            if (card->number == arg1) {
                var_r3 = 1;
            }
            break;
        case 0:
            if ((card->number) < arg1) {
                var_r3 = 1;
            }
            break;
        case 2:
            if ((card->number) > arg1) {
                var_r3 = 1;
            }
            break;
    }
    if (var_r3) {
        card->flags = (card->flags | NUMBER_CARD_CORRECT);
    }
    card->flags  = (card->flags | NUMBER_CARD_ANSWERED);
    card->number = arg1;
}

static s32 func_ov005_020eaecc(void) {
    BtlNumberCard*    card;
    BtlNumberCardMgr* mgr;
    u16               flags;

    mgr  = (BtlNumberCardMgr*)BtlCmdDeck_GetPartnerData();
    card = BtlPlayer02_FindCard(mgr, mgr->index);
    if (card) {
        flags = card->flags;
        if ((flags & NUMBER_CARD_ANSWER_ANIM_DONE) == 0 && (flags & NUMBER_CARD_ANSWERED)) {
            return 0;
        }
    }
    return 1;
}

static s32 func_ov005_020eaf04(void) {
    BtlNumberCard*    card;
    BtlNumberCardMgr* mgr;
    s32               var_r5;

    mgr    = (BtlNumberCardMgr*)BtlCmdDeck_GetPartnerData();
    var_r5 = 0;
    card   = BtlPlayer02_FindCard(mgr, mgr->index);
    if (card && (card->flags & NUMBER_CARD_CORRECT)) {
        var_r5 = BtlCmdDeck_AddProgress(1, card->x);
    }
    mgr->index = (mgr->index + 1);
    return var_r5;
}

static void func_ov005_020eaf54(BtlCmdNum* number) {
    BtlNumberCard*    card;
    BtlNumberCardMgr* mgr;
    s16               temp_r0_2;
    BtlNumberCard*    temp_r4;

    mgr     = (BtlNumberCardMgr*)BtlCmdDeck_GetPartnerData();
    card    = BtlPlayer02_FindCard(mgr, mgr->index);
    temp_r4 = card;
    if (number->unk_78 == 0) {
        number->unk_78 = 16;
    }
    temp_r0_2 = number->unk_78;
    if (temp_r0_2 > 0) {
        if (temp_r4 != NULL) {
            func_020265d4(&number->unk_64, temp_r4->x << 0xC, temp_r0_2);
            func_020265d4(&number->unk_68, temp_r4->y << 0xC, number->unk_78);
        }
        number->unk_78 = (number->unk_78 - 1);
    }
    if ((number->unk_78) > 0) {
        return;
    }
    if (temp_r4 != NULL) {
        number->unk_80 = 0;
        func_ov005_020eae58(temp_r4, number->unk_00);
        func_ov005_020ead98(number, func_ov005_020eb018);
        return;
    }
    func_ov005_020ead98(number, func_ov005_020eb0b4);
}

static void func_ov005_020eb018(BtlCmdNum* number) {

    switch (number->unk_7A) {
        case 0:
            if (func_ov005_020eaecc() == 0) {
                return;
            }
            number->unk_7A = (number->unk_7A + 1);
            return;
        case 1:
            if (func_ov005_020eaf04() == 0) {
                number->unk_84 = 0;
                return;
            }
            EasyFade_FadeBothDisplays(FADER_SMOOTH, 16, 0x1000);
            number->unk_7A = (number->unk_7A + 1);
            number->unk_78 = 0;
            return;
        case 2:
            EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x1000);
            number->unk_84 = 0;
            return;
    }
}

static void func_ov005_020eb0b4(BtlCmdNum* number) {
    s32 temp_r0_2;
    s32 temp_r1;

    switch (number->unk_7A) {
        case 0:
            BtlSprite_SetAnim(&number->sprite, (number->unk_00 + 0x14), 0);
            number->unk_7A = (number->unk_7A + 1);
            return;
        case 1:
            temp_r1        = number->unk_70 + 0x800;
            number->unk_70 = temp_r1;
            temp_r0_2      = number->unk_6C + temp_r1;
            number->unk_6C = temp_r0_2;
            if (temp_r0_2 >= 0x20000) {
                number->unk_84 = 0;
            }
            return;
    }
}

static s32 BtlCmd_Num_Init(TaskPool* pool, Task* task, void* args) {
    BtlCmdNumArgs* numberArgs = args;
    BtlCmdNum*     number     = task->data;

    MI_CpuSet(number, 0, sizeof(BtlCmdNum));
    number->unk_7C = 0;
    number->unk_80 = 1;
    number->unk_84 = 1;
    number->unk_00 = numberArgs->number;
    number->unk_64 = numberArgs->x;
    number->unk_68 = numberArgs->y;
    number->unk_6C = 0;
    number->unk_70 = 0;
    func_ov005_020eadac(&number->sprite, numberArgs->number * 2);
    func_ov005_020ead98(number, func_ov005_020eaf54);
    return 1;
}

static s32 BtlCmd_Num_Update(TaskPool* pool, Task* task, void* args) {
    BtlCmdNumCallback callback;
    BtlCmdNum*        number = task->data;

#ifdef REGION_USA
    if (gBattle->flags & (BATTLE_FLAG_SPECIAL | BATTLE_FLAG_FEAT)) {
        return 0;
    }
#endif
    callback = number->state;
    if (callback != NULL) {
        callback(number);
    }
    BtlSprite_Update(&number->sprite);
    return number->unk_84;
}

static s32 BtlCmd_Num_Render(TaskPool* pool, Task* task, void* args) {
    BtlCmdNum* number = task->data;

    if (number->unk_80) {
        BtlSprite_SetPosition(&number->sprite, (number->unk_64 * 0x10) >> 0x10,
                              ((number->unk_68 + number->unk_6C) * 0x10) >> 0x10);
        BtlSprite_Render(&number->sprite);
    }
    return 1;
}

static s32 BtlCmd_Num_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlCmdNum* number = task->data;
    BtlSprite_Release(&number->sprite);
    return 1;
}

static s32 BtlCmd_Num_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlCmd_Num_Init,
        .update     = BtlCmd_Num_Update,
        .render     = BtlCmd_Num_Render,
        .cleanup    = BtlCmd_Num_Destroy,
    };

#ifdef REGION_JP
    if (BtlMgr_IsStageFrozen(stage)) {
        return 1;
    }
#endif
    return stages.iter[stage](pool, task, args);
}

void BtlCmd_Num_CreateTask(s32 number, s32 x, s32 y) {
    BtlCmdNumArgs args;

    args.x      = x;
    args.y      = y;
    args.number = number;
    EasyTask_CreateTask(&gBattle->commonPool, &Tsk_BtlCmd_Num, NULL, 0, NULL, &args);
}
