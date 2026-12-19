#include "Battle/Enemy/Boss/Boss00.h"

const u16 data_ov018_020ff368[4] = {
    37,
    38,
    38,
    39,
};

const TaskStages data_ov018_020ff370 = {
    func_ov018_020fe7c8,
    func_ov018_020fe8b8,
    func_ov018_020fe9a4,
    func_ov018_020fe9e8,
};

const BattleSpriteAnim data_ov018_020ff380[4] = {
    {22, 24, 23, 0},
    {25, 27, 26, 0},
    {25, 27, 26, 0},
    {28, 30, 29, 0},
};

const TaskHandle data_ov018_020ff3a0 = {data_ov018_020ff614, func_ov018_020fea10, 0x194};

char data_ov018_020ff5f0[36] = "Apl_Mor/Grp_BtlFldBoss00OBJ_UG.bin";

char data_ov018_020ff614[44] = "Tsk_BtlObsBoss00";

void func_ov018_020fe5d8(BtlObsBoss00* arg0, void (*arg1)(BtlObsBoss00*)) {
    arg0->unk_184     = arg1;
    arg0->unk_188     = 0;
    arg0->unk_18A     = 0;
    arg0->actor.flags = (s32)(arg0->actor.flags & ~0x200 & ~0x400);
}

s32 func_ov018_020fe600(BattleActor* actor) {
    if ((actor->xVelocity == 0) && (actor->yVelocity == 0)) {
        if ((s32)actor->position.z >= 0) {
            return 1;
        }
        return 0;
    }
    return 0;
}

void func_ov018_020fe62c(BtlObsBoss00* arg0) {
    if (arg0->unk_9C == 0) {
        return;
    }
    arg0->actor.position.x = (s32)(arg0->actor.position.x + ((s32)(arg0->unk_A0) >> 5));
    arg0->actor.position.y = (s32)(arg0->actor.position.y + ((s32)(arg0->unk_A4) >> 5));
}

void func_ov018_020fe65c(BtlObsBoss00* arg0) {
    arg0->unk_190 = 0;
}

void func_ov018_020fe668(BtlObsBoss00* arg0) {
    if (arg0->unk_188 != 0) {
        return;
    }
    arg0->actor.flags |= 0x200;
    BtlCollision_SetDisabled((void*)&arg0->unk_80[0], 1);
    arg0->unk_188 = (s16)(arg0->unk_188 + 1);
}

void func_ov018_020fe6ac(BtlObsBoss00* arg0) {
    if (arg0->unk_188 == 0) {
        arg0->actor.flags |= 0x400;
        arg0->unk_188 = (s16)(arg0->unk_188 + 1);
    }
    if (func_ov018_020fe600(&arg0->actor) != 0) {
        BtlObsMgr_PlaySe(0, (s32)(arg0->unk_02), arg0->actor.position.x);
        arg0->actor.flags &= ~0x400;
        BtlCollision_SetDisabled((void*)&arg0->unk_80[0], 0);
        func_ov018_020fe5d8((void*)arg0, func_ov018_020fe62c);
    }
    BtlHit_ActorImpact((void*)&arg0->actor);
}

void func_ov018_020fe730(BtlObsBoss00* arg0) {
    if (arg0->unk_18A == 0) {
        arg0->actor.flags |= 0x10;
    }

    if (arg0->unk_18A < 20) {
        arg0->unk_18C = !arg0->unk_18C;
    } else if (arg0->unk_18A % 3 == 0) {
        arg0->unk_18C = 1;
    } else {
        arg0->unk_18C = 0;
    }

    if (arg0->unk_18A > 60) {
        arg0->unk_18C = 0;
        arg0->unk_190 = 0;
    } else {
        arg0->unk_18A++;
    }
}

s32 func_ov018_020fe7c8(TaskPool* pool, Task* task, void* args) {
    BattleSpriteAnimation animation;

    BtlObsBoss00* boss;

    boss = task->data;
    BtlObsMgr_Setup((void*)boss, (void*)args);
    boss->actor.position.x = 0x64000;
    boss->actor.position.y = 0x64000;
    BtlSprite_InitAnim(&animation.anim, 0, &data_ov018_020ff2f0);
    animation.anim.bits_10_11 = 1;
    animation.anim.unk_1C     = 0x19;
    animation.anim.unk_1E     = 0x400;
    animation.anim.unk_26     = 0x1A;
    animation.anim.unk_28     = 0x1B;
    animation.animTable       = data_ov018_020ff380;
    animation.anim.unk_20     = 0x26;
    animation.anim.animIndex  = 1;
    BtlSprite_Load((void*)&boss->sprites[0], &animation);
    BtlObsMgr_LoadHitEffect(0, (void*)&boss->sprites[1], ((u16*)args)[1]);
    boss->unk_18C = 1;
    boss->unk_190 = 1;
    func_ov018_020fe5d8((void*)boss, func_ov018_020fe62c);
    if (BtlAbility_IsActive(0xD) != 0) {
        boss->actor.currentHp = (s16)(boss->actor.currentHp * BtlAbility_GetValue(0xD));
    }
    return 1;
}

s32 func_ov018_020fe8b8(TaskPool* pool, Task* task, void* args) {
    s32 (*temp_r1)(void*);
    u16           temp_r5;
    BtlObsBoss00* boss;

    boss = task->data;
    switch ((u32)CombatActor_PopPendingCommand((void*)&boss->actor)) {
        default:
            break;
        case 1:
            func_ov018_020fe5d8((void*)boss, func_ov018_020fe730);
            break;
        case 3:
            func_ov018_020fe5d8((void*)boss, func_ov018_020fe65c);
            break;
        case 4:
            func_ov018_020fe5d8((void*)boss, func_ov018_020fe668);
            break;
        case 5:
            func_ov018_020fe5d8((void*)boss, func_ov018_020fe6ac);
            break;
    }
    temp_r1 = ((s32(*)(void*))boss->unk_184);
    if (temp_r1 != NULL) {
        temp_r1(boss);
    }
    temp_r5 = data_ov018_020ff646 & 3;
    BtlSprite_SetAnimFromTable((void*)&boss->sprites[0], temp_r5, 0);
    BtlSprite_SetPaletteSource((void*)&boss->sprites[0], (s32)data_ov018_020ff368[temp_r5]);
    BtlObsMgr_Update((void*)boss);
    BtlSprite_Update((void*)&boss->sprites[0]);
    BtlSprite_Update((void*)&boss->sprites[1]);
    return (boss->unk_190);
}

s32 func_ov018_020fe9a4(TaskPool* pool, Task* task, void* args) {
    BtlObsBoss00* boss;

    boss = task->data;
    if (func_ov003_0208656c() == 0) {
        return 1;
    }
    if (boss->unk_18C != 0) {
        CombatActor_Render((void*)&boss->actor, (void*)&boss->sprites[0]);
        BtlHit_DrawSparkOnActor((void*)&boss->sprites[1], (void*)&boss->actor);
    }
    return 1;
}

s32 func_ov018_020fe9e8(TaskPool* pool, Task* task, void* args) {
    BtlObsBoss00* boss;

    boss = task->data;
    BtlSprite_Release((void*)&boss->sprites[0]);
    BtlSprite_Release((void*)&boss->sprites[1]);
    BtlObsMgr_Remove((void*)boss);
    return 1;
}

s32 func_ov018_020fea10(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov018_020ff370;
    return stages.iter[arg3](pool, task, arg2);
}
