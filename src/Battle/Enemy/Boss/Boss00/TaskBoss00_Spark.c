#include "Battle/Enemy/Boss/Boss00.h"

const u32 data_ov018_020ff298[2] = {
    0x00400028,
    0x00400040,
};

const BattleSpriteAnim data_ov018_020ff2a0[4] = {
    {4, 6, 5, 0},
    {4, 6, 5, 1},
    {4, 6, 5, 2},
    {4, 6, 5, 3},
};

const TaskHandle data_ov018_020ff2c0 = {data_ov018_020ff5b4, func_ov018_020fd9a0, 0x74};

char data_ov018_020ff5b4[20] = "TaskBoss00_Spark";

u8 data_ov018_020ff658[8];

s32 func_ov018_020fd9a0(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    s16 screenX;
    s16 screenY;

    s16               temp_r3;
    Boss00Spark*      boss;
    u32               temp_r2;
    BattleEnemyActor* owner;
    BattleEnemyActor* existingOwner;

    boss          = task->data;
    existingOwner = (BattleEnemyActor*)boss->owner;
    switch (arg3) {
        case 0:
            MI_CpuSet((void*)((void*)boss), 0U, 0x74U);
            *(u8*)(void*)data_ov018_020ff658 = *(u8*)(void*)data_ov018_020ff658 + 1;
            temp_r2                          = *(u8*)(void*)data_ov018_020ff658;
            if ((u8)temp_r2 > 1U) {
                return 0;
            }
            if (BtlEnmMgr_IsSpecialActive() != 0) {
                return 0;
            }
            boss->spawn = *(const Boss00AttackSpawn*)arg2;
            owner       = func_ov003_020cb42c(0, 0x21, 0);
            boss->owner = owner;
            if (owner == NULL) {
                return 0;
            }
            temp_r3 = boss->spawn.unk_0E;
            BtlSprite_LoadFromTable(1, (void*)((BattleSprite*)boss), &data_ov018_020fec90[owner->spriteIndex],
                                    data_ov018_020ff2a0, (u16)temp_r3, 0x13U,
                                    (u16)((u16*)(void*)((const u8*)data_ov018_020ff298))[temp_r3]);
            BtlSprite_SetAnimFromTable((void*)((BattleSprite*)boss), (u16)(boss->spawn.unk_0E), 1);
            BtlSe_PlayAtSubX(0x1A5, (s32)(boss->spawn.position.x));
            if (boss->spawn.direction != 0) {
                BtlSprite_SetFlip((void*)((BattleSprite*)boss), 1);
            } else {
                BtlSprite_SetFlip((void*)((BattleSprite*)boss), 0);
            }
            break;
        case 1:
            if (BtlEnmMgr_IsSpecialActive() != 0) {
                return 0;
            }
            if (SpriteMgr_IsAnimationFinished((void*)((Sprite*)boss)) != 0) {
                return 0;
            }
            BtlSprite_Update((void*)((BattleSprite*)boss));
            break;
        case 2:
            if (BtlEnmMgr_IsSpecialActive() != 0) {
                return 0;
            }
            BtlStage_WorldToScreen(1, (void*)(&screenX), (void*)(&screenY), (s32)(boss->spawn.position.x),
                                   boss->spawn.position.y, boss->spawn.position.z);
            if (boss->spawn.unk_0E != 0) {
                BtlSprite_SetPosition((void*)((BattleSprite*)boss), (s32)screenX, (s32)screenY);
                BtlSprite_SetSortKey((void*)((BattleSprite*)boss), 0x7FFFFFFF);
            } else {
                BtlSprite_SetPosition((void*)((BattleSprite*)boss), (s32)((s32)(boss->spawn.position.x) * 0x10) >> 0x10,
                                      (s32)(boss->spawn.position.y * 0x10) >> 0x10);
                BtlSprite_SetSortKey((void*)((BattleSprite*)boss), 0);
            }
            BtlSprite_Render((void*)((BattleSprite*)boss));
            break;
        case 3:
            temp_r2                          = *(u8*)(void*)data_ov018_020ff658 - 1;
            *(u8*)(void*)data_ov018_020ff658 = temp_r2;
            if (existingOwner == NULL) {
                return 1;
            }
            if (*(s32*)&boss->sprite.sprite.frameInfoCallback != 0) {
                BtlSprite_Release((void*)((BattleSprite*)boss));
            }
            break;
        default:
            break;
    }
    return 1;
}
