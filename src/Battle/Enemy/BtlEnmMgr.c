#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss01.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmGroup.h"
#include "Battle/Enemy/BtlEnmParam.h"
#include "Battle/Enemy/Tasks/BossExp1.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Battle/Tasks/BtlBar.h"
#include "Engine/Core/Memory.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include "Engine/Math/Random.h"
#include "Engine/Sound/SndMgr.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "FixedPoint.h"
#include "Save/Savefile.h"
#include "SpriteMgr.h"

#include <fdlibm.h>
#include <nitro/fx.h>
#include <nitro/mi/cpumem.h>

/// One command of a noise formation script. A command with group 60 ends the script: its `sprite` and `point`
/// hold the main and sub screen attacker limits, and its `flag` lets the formation spawn mirrored.
typedef struct BtlEnmSpawnCmd {
    /* bits 0..5 */ u16   group  : 6; // noise group, 60 = end of script
    /* bits 6..9 */ u16   sprite : 4; // sprite index within the group
    /* bits 10..14 */ u16 point  : 5; // spawn point index
    /* bit 15 */ u16      flag   : 1; // counts towards the par time / mirror flag
} BtlEnmSpawnCmd;                     // Size: 0x2

static u8 BtlEnmMgr_Flags[];
static u8 BtlEnmMgr_Targets[];
static u8 BtlEnmMgr_Pools[];

static const u8*         BtlEnmMgr_Formations[];
static const TaskHandle* BtlEnmMgr_SubTasks[];
extern const TaskHandle* BtlEnmMgr_MainTasks[];
static const u8          BtlEnmMgr_MainSpawnPoints[];
static const u8          BtlEnmMgr_SubSpawnPoints[];
static void              BtlEnmMgr_SetCustomSlot(s32 index, s32 value);
static void              BtlEnmMgr_RefreshPalette(BattleNoiseActor* actor);
static s32               BtlEnmMgr_GetStageIndex(u32 index);
static BattleStage*      BtlEnmMgr_GetStage(u32 index);
static s32               BtlEnmMgr_GetTarget(u32 index);
static void              BtlEnmMgr_ResetWork(u16* counts);
static void              BtlEnmMgr_LinkPair(BattleEnemyActor* main, BattleEnemyActor* sub);

/// Clears every motion track of an afterimage buffer.
void BtlEnmMgr_ClearAfterimage(BattleEnemyAfterimage* tracks) {
    s32 i;

    tracks->cursor = 0;
    if ((s32)tracks->count <= 0) {
        return;
    }
    for (i = 0; i < tracks->count; i++) {
        tracks->tracks[i].x = 0;
        tracks->tracks[i].y = 0;
        tracks->tracks[i].z = 0;
    }
}

void BtlEnmMgr_InitAfterimage(BattleEnemyAfterimage* tracks, Vec* data, u16 count) {
    tracks->tracks = data;
    tracks->count  = count;
    tracks->cursor = 0;
    BtlEnmMgr_ClearAfterimage(tracks);
}

/// Draws the actor at every recorded position as a translucent afterimage, then records the current position.
void BtlEnmMgr_RenderAfterimage(BattleEnemyAfterimage* tracks, BattleNoiseActor* actor) {
    s32 limit;
    Vec saved;
    s32 current;
    s32 i;
    s32 offset;
    s32 posX;
    s32 posY;
    s32 temp;
    s32 spriteIndex;

    current = (s32)tracks->cursor % (s32)tracks->count;
    saved.x = actor->base.actor.position.x;
    saved.y = actor->base.actor.position.y;
    saved.z = actor->base.actor.position.z;
    actor->base.sprite.flags |= BTL_SPRITE_FLAG_TRANSLUCENT;
    i = 0;
    if ((s32)tracks->count > 0) {
        limit  = 0x7FFFFFFF - saved.y;
        offset = 0;
        do {
            if ((tracks->tracks[i].x) || (tracks->tracks[i].y) || (tracks->tracks[i].z)) {
                actor->base.actor.position.x = tracks->tracks[i].x;
                actor->base.actor.position.y = tracks->tracks[i].y;
                actor->base.actor.position.z = tracks->tracks[i].z;
                if (actor->base.sprite.sprite.bits_0_1 == 0) {
                    posX = BtlStage_ToScreenX(0, actor->base.actor.position.x);
                    posY = BtlStage_ToScreenY(0, actor->base.actor.position.y, actor->base.actor.position.z);
                } else {
                    posX = BtlStage_ToScreenX(1, actor->base.actor.position.x);
                    posY = BtlStage_ToScreenY(1, actor->base.actor.position.y, actor->base.actor.position.z);
                }
                if (i == current) {
                    spriteIndex = tracks->count;
                } else {
                    temp        = tracks->count;
                    spriteIndex = (temp + (current - i)) % temp;
                }
                BtlSprite_SetPosition(&actor->base.sprite, posX, posY);
                BtlSprite_SetSortKey(&actor->base.sprite, limit + (spriteIndex << 12));
                BtlSprite_Render(&actor->base.sprite);
                BtlHit_DrawSparkOnActor(&actor->base.subSprite, &actor->base.actor);
            }
            offset += 12;
            i++;
        } while (i < (s32)tracks->count);
    }
    actor->base.sprite.flags &= ~BTL_SPRITE_FLAG_TRANSLUCENT;
    tracks->tracks[current]      = saved;
    actor->base.actor.position.x = saved.x;
    actor->base.actor.position.y = saved.y;
    actor->base.actor.position.z = saved.z;
    tracks->cursor++;
}

/// Adds a formation's par time, damped by `total^0.7 / total` unless the formation counts only flagged noise.
static void BtlEnmMgr_AddParTime(s32 value, s32 total) {
    s32 v = value;

    if (gBattleEnemyMgr->flags.bits.b0 == 0) {
        v = ((f64)v * pow((f64)total, 0.7)) / (f64)total;
    }
    func_ov003_0208af9c((u16)v, 0);
}

static void func_ov003_020c2324(s32 value, s32 total) {
    s32 v = value;

    if (gBattleEnemyMgr->flags.bits.b0 == 0) {
        v = ((f64)v * pow((f64)total, 0.5)) / (f64)total;
    }
    func_ov003_0208af9c(0, (u16)v);
}

/// Spawns the custom formation kept in the save: three (group, sprite, count) triples at random positions.
// Nonmatching: the compiled body is shorter than the original.
static void BtlEnmMgr_SpawnCustomFormation(void) {
    BattleEnemySpawn   subData;
    BattleEnemySpawn   mainData;
    BattleEnemyParams* params;
    s32                total;
    s32                i;
    s32                j;
    s32                k;
    s32                sumX;
    s32                sumY;
    s32                num;
    s32                n;

    gBattleEnemyMgr->maxSubAttackers  = 3;
    gBattleEnemyMgr->maxMainAttackers = 3;
    sumX                              = 0;
    sumY                              = 0;
    num                               = 0;
    i                                 = 0;
    j                                 = 1;
    k                                 = 2;
    total                             = 0;
    do {
        s32 a = BtlEnmMgr_GetCustomSlot(i);
        u16 b = BtlEnmMgr_GetCustomSlot(j);
        s32 c = BtlEnmMgr_GetCustomSlot(k);

        params                                           = (BattleEnemyParams*)BtlEnmParam_Table[a][b];
        ((BattleEnemyMgrFlags*)BtlEnmMgr_Flags)->bits.b1 = params->flags16.bits.b10;
        ((BattleEnemyMgrFlags*)BtlEnmMgr_Flags)->bits.b2 = params->flags16.bits.b11;
        mainData.group                                   = a;
        mainData.sprite                                  = b;
        subData.group                                    = a;
        subData.sprite                                   = b;
        mainData.flags                                   = (mainData.flags & ~1) | params->flags16.bits.b8;
        subData.flags                                    = (subData.flags & ~1) | params->flags16.bits.b8;
        if (c > 0) {
            for (n = 0; n < c; n++) {
                if (a) {
                    num++;
                    sumX += params->parTime;
                    sumY += params->unk_2A;
                }
                mainData.x = I2F(RNG_Next(F2I(gBattle->stages[0].width)));
                mainData.y = I2F(RNG_Next(F2I(gBattle->stages[0].height)));
                mainData.z = 0;
                subData.x  = I2F(RNG_Next(F2I(gBattle->stages[1].width)));
                subData.z  = 0;
                subData.y  = I2F(RNG_Next(F2I(gBattle->stages[1].height)));
                BtlEnmMgr_SpawnPair(BtlEnmMgr_MainTasks[mainData.group], BtlEnmMgr_SubTasks[subData.group], (u32*)&mainData,
                                    (u32*)&subData);
            }
        }
        total++;
        i += 3;
        j += 3;
        k += 3;
    } while (total < 3);
    BtlEnmMgr_AddParTime(sumX, num);
    func_ov003_020c2324(sumY, num);
}

/// Spawns every noise pair of a formation script and adds their par time.
// Nonmatching: the compiled body is shorter than the original.
static void BtlEnmMgr_SpawnFormation(const BtlEnmSpawnCmd* script) {
    BattleEnemySpawn      subData;
    BattleEnemySpawn      mainData;
    BattleEnemyParams*    params;
    const BtlEnmSpawnCmd* cursor;
    s32                   sumX;
    s32                   sumY;
    s32                   num;
    s32                   id;

    cursor = script;
    sumX   = 0;
    sumY   = 0;
    num    = 0;
    while (cursor->group != 60) {
        ((BattleEnemyMgrFlags*)BtlEnmMgr_Flags)->bits.b0 = cursor->flag;
        params = (BattleEnemyParams*)BtlEnmParam_Table[script->group][script->sprite];
        ((BattleEnemyMgrFlags*)BtlEnmMgr_Flags)->bits.b1 = params->flags16.bits.b10;
        ((BattleEnemyMgrFlags*)BtlEnmMgr_Flags)->bits.b2 = params->flags16.bits.b11;
        cursor++;
    }
    gBattleEnemyMgr->maxMainAttackers = (u8)cursor->sprite;
    gBattleEnemyMgr->maxSubAttackers  = (u8)cursor->point;
    id                                = script->group;
    if (id != 60) {
        s32 first = cursor->flag;

        do {
            s32 point = script->point;

            params = (BattleEnemyParams*)BtlEnmParam_Table[script->group][script->sprite];
            if (gBattleEnemyMgr->flags.bits.b0) {
                if (script->flag) {
                    num++;
                    sumX += params->parTime;
                    sumY += params->unk_2A;
                }
            } else if (script->group) {
                num++;
                sumX += params->parTime;
                sumY += params->unk_2A;
            }
            mainData.group  = script->group;
            mainData.sprite = (s16)script->sprite;
            mainData.flags  = (mainData.flags & ~1) | script->flag;
            mainData.x      = ((s32*)BtlEnmMgr_MainSpawnPoints)[point * 2] +
                         ((s32)(gBattle->stages[0].width + ((u32)gBattle->stages[0].width >> 31)) >> 1);
            mainData.y = ((s32*)BtlEnmMgr_MainSpawnPoints)[point * 2 + 1] +
                         ((s32)(gBattle->stages[0].height + ((u32)gBattle->stages[0].height >> 31)) >> 1);
            mainData.z     = -(s32)I2F_RND(params->floatHeight);
            subData.group  = script->group;
            subData.sprite = (s16)script->sprite;
            subData.flags  = (subData.flags & ~1) | script->flag;
            subData.x      = ((s32*)BtlEnmMgr_SubSpawnPoints)[point * 2] +
                        ((s32)(gBattle->stages[1].width + ((u32)gBattle->stages[1].width >> 31)) >> 1);
            subData.y = ((s32*)BtlEnmMgr_SubSpawnPoints)[point * 2 + 1] +
                        ((s32)(gBattle->stages[1].height + ((u32)gBattle->stages[1].height >> 31)) >> 1);
            subData.z = -(s32)I2F_RND(params->floatHeight);
            if ((first == 1) && (RNG_Next(2))) {
                mainData.x = ((s32)(gBattle->stages[0].width + ((u32)gBattle->stages[0].width >> 31)) >> 1) -
                             ((s32*)BtlEnmMgr_MainSpawnPoints)[point * 2];
                subData.x = ((s32)(gBattle->stages[1].width + ((u32)gBattle->stages[1].width >> 31)) >> 1) -
                            ((s32*)BtlEnmMgr_SubSpawnPoints)[point * 2];
            }
            BtlEnmMgr_SpawnPair(BtlEnmMgr_MainTasks[mainData.group], BtlEnmMgr_SubTasks[subData.group], (u32*)&mainData,
                                (u32*)&subData);
            script++;
            id = script->group;
        } while (id != 60);
    }
    BtlEnmMgr_AddParTime(sumX, num);
    func_ov003_020c2324(sumY, num);
}

/// Spawns formation `index`; 0 (or anything past the table) spawns the custom formation instead.
void BtlEnmMgr_StartFormation(s32 index) {
    BtlEnmMgr_ResetWork((u16*)&BtlEnmMgr_Work);
    if (index > 1274) {
        index = 0;
    }
    if (index == 0) {
        BtlEnmMgr_SpawnCustomFormation();
        return;
    }
    BtlEnmMgr_SpawnFormation((const BtlEnmSpawnCmd*)BtlEnmMgr_Formations[index]);
}

static void BtlEnmMgr_ClearCustomSlots(void) {
    BtlEnmMgr_SetCustomSlot(0, 0);
    BtlEnmMgr_SetCustomSlot(1, 0);
    BtlEnmMgr_SetCustomSlot(2, 0);
    BtlEnmMgr_SetCustomSlot(3, 0);
    BtlEnmMgr_SetCustomSlot(4, 0);
    BtlEnmMgr_SetCustomSlot(5, 0);
    BtlEnmMgr_SetCustomSlot(6, 0);
    BtlEnmMgr_SetCustomSlot(7, 0);
    BtlEnmMgr_SetCustomSlot(8, 0);
}

/// Initialises the save-resident custom formation the first time it is used.
void BtlEnmMgr_InitSave(void) {
    if (gBattleEnemySave.magic == 0x06128248) {
        return;
    }
    MI_CpuSet(&gBattleEnemySave, 0, 52);
    BtlEnmMgr_ClearCustomSlots();
    gBattleEnemySave.topRow      = 0;
    gBattleEnemySave.selectedRow = 0;
    gBattleEnemySave.magic       = 0x06128248;
}

u32 BtlEnmMgr_GetCustomSlot(s32 index) {
    return gBattleEnemySave.slots[index];
}

static void BtlEnmMgr_SetCustomSlot(s32 index, s32 value) {
    gBattleEnemySave.slots[index] = value;
}

void func_ov003_020c2b5c(BattleNoiseActor* actor) {
    actor->unk_1E8 = -1;
}

void BtlEnmMgr_ResetNoise(BattleNoiseActor* actor) {
    BtlEnmAi_ResetState(&actor->base);
    actor->base.flags18C &= ~0x80;
    actor->base.actor.flags &= ~ACTOR_FLAG_INTANGIBLE;
    actor->state               = 0;
    actor->timerLimit          = 0;
    actor->timer               = 0;
    actor->base.actor.zGravity = BtlEnmMgr_IsSubScreen(&actor->base.sprite) ? 0 : 1024;
}

/// False when the actor is near a stage edge while the player is not near the same edge.
// Nonmatching: the compiled body is shorter than the original.
s32 func_ov003_020c2bbc(BattleNoiseActor* actor) {
    Battle*      p     = gBattle;
    BattleStage* cam   = &p->stages[0];
    BattleActor* other = p->player;

    if (actor->base.actor.position.x < I2F(80)) {
        if (other->position.x < I2F(128)) {
            return 1;
        }
        return 0;
    }
    if (actor->base.actor.position.x > cam->width - I2F(80)) {
        if (other->position.x > cam->width - I2F(128)) {
            return 1;
        }
        return 0;
    }
    return 1;
}

/// Leap towards (targetX, targetY, targetZ) over `arg5` frames: take-off, flight and landing animations from
/// `animBase` (the second set of three when leaping backwards).
// Nonmatching: the compiled body is longer than the original.
s32 BtlEnmMgr_UpdateLeap(BattleNoiseActor* actor, s32 animBase, s32 targetX, s32 targetY, s32 targetZ, s32 speed) {
    u16 anim0;
    u16 anim1;
    u16 anim2;
    u16 anim3;
    u16 anim4;
    u16 anim5;
    s32 state;

    BtlEnmMgr_GetActorTarget(actor);
    BtlEnmMgr_GetActorStage(actor);
    state = actor->state;
    anim0 = animBase;
    anim1 = animBase + 1;
    anim2 = animBase + 2;
    anim3 = animBase + 3;
    anim4 = animBase + 4;
    anim5 = animBase + 5;
    switch (state) {
        case 0:
            if (actor->timer == 0) {
                s32 dir = actor->base.actor.isFlipped;

                if (((dir == 0) && (actor->base.actor.position.x >= targetX)) ||
                    ((dir) && (actor->base.actor.position.x <= targetX)))
                {
                    BtlSprite_SetAnimFromTable(&actor->base.sprite, anim0, 1);
                } else {
                    BtlSprite_SetAnimFromTable(&actor->base.sprite, anim3, 1);
                }
            }
            if (SpriteMgr_IsAnimationFinished(&actor->base.sprite.sprite)) {
                actor->timer = 0;
                actor->state++;
            } else {
                actor->timer++;
            }
            return 1;
        case 1:
            if (actor->timer == 0) {
                s32 dir = actor->base.actor.isFlipped;

                if (((dir == 0) && (actor->base.actor.position.x >= targetX)) ||
                    ((dir) && (actor->base.actor.position.x <= targetX)))
                {
                    BtlSprite_SetAnimFromTable(&actor->base.sprite, anim1, 0);
                } else {
                    BtlSprite_SetAnimFromTable(&actor->base.sprite, anim4, 0);
                }
                actor->targetX = targetX;
                actor->targetY = targetY;
                actor->targetZ = targetZ;
                actor->timerLimit =
                    func_ov003_020cb910(&actor->velocityX, &actor->velocityY, &actor->velocityZ, actor->base.actor.position.x,
                                        actor->base.actor.position.y, actor->base.actor.position.z, actor->targetX,
                                        actor->targetY, actor->targetZ, speed);
            }
            actor->base.actor.position.x += actor->velocityX;
            actor->base.actor.position.y += actor->velocityY;
            actor->base.actor.position.z += actor->velocityZ;
            if ((actor->base.actor.isFlipped == 1 && actor->base.actor.position.x > gBattle->stages[1].width / 2) ||
                (actor->base.actor.isFlipped == 0 && actor->base.actor.position.x < gBattle->stages[1].width / 2))
            {
                actor->base.homeX = actor->targetX;
                actor->base.homeY = actor->targetY;
                actor->base.homeZ = actor->targetZ;
            }
            if (actor->timer < actor->timerLimit) {
                actor->timer++;
            } else {
                actor->timer = 0;
                actor->state++;
            }
            return 1;
        case 2:
            if (actor->timer == 0) {
                s32 dir = actor->base.actor.isFlipped;

                if (((dir == 0) && (actor->base.actor.position.x >= targetX)) ||
                    ((dir) && (actor->base.actor.position.x <= targetX)))
                {
                    BtlSprite_SetAnimFromTable(&actor->base.sprite, anim2, 1);
                } else {
                    BtlSprite_SetAnimFromTable(&actor->base.sprite, anim5, 1);
                }
                actor->base.actor.position.z = actor->targetZ;
            }
            if (SpriteMgr_IsAnimationFinished(&actor->base.sprite.sprite)) {
                return 0;
            }
            actor->timer++;
            return 1;
    }
}

/// Dash across the main screen at `speed` with a random vertical drift up to `spread`, stopping near the edges.
// Nonmatching: the compiled body is shorter than the original.
s32 BtlEnmMgr_UpdateDash(BattleNoiseActor* actor, s32 animBase, s32 speed, s32 spread) {
    s32          animFar;
    u16          anim1;
    u16          anim2;
    u16          anim3;
    u16          anim4;
    BattleActor* other;
    s32          limit;
    s32          dir;
    s32          jitter;

    anim1   = animBase + 1;
    anim2   = animBase + 2;
    anim3   = animBase + 3;
    anim4   = animBase + 4;
    animFar = animBase + 5;
    other   = gBattle->player;
    limit   = gBattle->stages[0].width;
    switch (actor->state) {
        case 0:
            if (actor->timer == 0) {
                BtlEnmAi_FacePlayer(&actor->base);
                if (actor->base.actor.position.x < I2F(80)) {
                    actor->velocityX = speed;
                } else if (actor->base.actor.position.x > limit - I2F(80)) {
                    actor->velocityX = -speed;
                } else if (actor->base.actor.position.x < other->position.x) {
                    actor->velocityX = -speed;
                } else {
                    actor->velocityX = speed;
                }
                actor->velocityY = -spread + RNG_Next(spread * 2 + 1);
                dir              = actor->base.actor.isFlipped;
                if (((dir == 0) && (actor->velocityX < 0)) || ((dir) && (actor->velocityX > 0))) {
                    BtlSprite_SetAnimFromTable(&actor->base.sprite, animBase, 1);
                } else {
                    BtlSprite_SetAnimFromTable(&actor->base.sprite, anim3, 1);
                }
            }
            if (SpriteMgr_IsAnimationFinished(&actor->base.sprite.sprite)) {
                actor->timer = 0;
                actor->state++;
            } else {
                actor->timer++;
            }
            return 1;
        case 1:
            if (actor->timer == 0) {
                dir = actor->base.actor.isFlipped;
                if (((dir == 0) && (actor->velocityX < 0)) || ((dir) && (actor->velocityX > 0))) {
                    BtlSprite_SetAnimFromTable(&actor->base.sprite, anim1, 0);
                } else {
                    BtlSprite_SetAnimFromTable(&actor->base.sprite, anim4, 0);
                }
                actor->timerLimit = 90;
            }
            actor->base.actor.position.x += actor->velocityX;
            actor->base.actor.position.y += actor->velocityY;
            jitter = (80 - actor->base.actor.radius) / (speed >> 12);
            if (actor->timer > actor->timerLimit ||
                (((actor->velocityX < 0 && actor->base.actor.position.x <= I2F(80)) ||
                  (actor->velocityX > 0 && actor->base.actor.position.x >= limit - I2F(80))) &&
                 RNG_Next(jitter / 2) == 0))
            {
                actor->timer = 0;
                actor->state++;
            } else {
                actor->timer++;
            }
            return 1;
        case 2:
            if (actor->timer == 0) {
                dir = actor->base.actor.isFlipped;
                if (((dir == 0) && (actor->velocityX < 0)) || ((dir) && (actor->velocityX > 0))) {
                    BtlSprite_SetAnimFromTable(&actor->base.sprite, anim2, 1);
                } else {
                    BtlSprite_SetAnimFromTable(&actor->base.sprite, animFar, 1);
                }
            }
            if (SpriteMgr_IsAnimationFinished(&actor->base.sprite.sprite)) {
                BtlEnmAi_FacePlayer(&actor->base);
                return 0;
            }
            actor->timer++;
            return 1;
    }
}

static void BtlEnmMgr_CopyStats(BattleNoiseActor* src, BattleNoiseActor* dst) {
    dst->base.actor.baseArgs                 = src->base.actor.baseArgs;
    dst->base.actor.periodicEffectMode       = src->base.actor.periodicEffectMode;
    dst->base.actor.periodicEffectTimer      = src->base.actor.periodicEffectTimer;
    dst->base.actor.periodicEffectAmount     = src->base.actor.periodicEffectAmount;
    dst->base.actor.damageTakenPercent       = src->base.actor.damageTakenPercent;
    dst->base.actor.effectDamageTakenPercent = src->base.actor.effectDamageTakenPercent;
    dst->base.actor.attack                   = src->base.actor.attack;
    dst->base.actor.defense                  = src->base.actor.defense;
    dst->base.actor.impactPercent            = src->base.actor.impactPercent;
    dst->base.group                          = src->base.group;
    dst->base.spriteIndex                    = src->base.spriteIndex;
    dst->base.exp                            = src->base.exp;
    dst->base.pp                             = src->base.pp;
    dst->base.unk_192                        = src->base.unk_192;
    dst->base.unk_194                        = src->base.unk_194;
    dst->base.flags196.bits.b0               = src->base.flags196.bits.b0;
    dst->base.flags196.bits.b1               = src->base.flags196.bits.b1;
    dst->base.flags196.bits.b3               = src->base.flags196.bits.b3;
    dst->base.flags196.bits.b4               = src->base.flags196.bits.b4;
    dst->base.flags196.bits.b5               = src->base.flags196.bits.b5;
    dst->base.flags196.bits.b6               = src->base.flags196.bits.b6;
    dst->base.flags196.bits.b7               = src->base.flags196.bits.b7;
    dst->base.flags196.bits.b8               = src->base.flags196.bits.b8;
    dst->base.flags196.bits.b9               = src->base.flags196.bits.b9;
    dst->base.flags196.bits.b10              = src->base.flags196.bits.b10;
    dst->base.flags196.bits.b11              = src->base.flags196.bits.b11;
    dst->base.idleBase                       = src->base.idleBase;
    dst->base.idleRange                      = src->base.idleRange;
    dst->base.attackChance                   = src->base.attackChance;
    dst->base.subIdleBase                    = src->base.subIdleBase;
    dst->base.subIdleRange                   = src->base.subIdleRange;
    dst->base.subAttackChance                = src->base.subAttackChance;
}

/// Swaps the stats of a sub-screen actor and its partner.
static void BtlEnmMgr_SwapWithPartner(BattleNoiseActor* actor) {
    BattleNoiseActor* third = (BattleNoiseActor*)actor->base.partner;
    u8                tmp[504];

    if (BtlEnmMgr_IsSubScreen(&actor->base.sprite) == 0) {
        return;
    }
    BtlEnmMgr_CopyStats(actor, (BattleNoiseActor*)tmp);
    BtlEnmMgr_CopyStats(third, actor);
    BtlEnmMgr_CopyStats((BattleNoiseActor*)tmp, third);
    BtlEnmMgr_RefreshPalette(actor);
    BtlEnmMgr_RefreshPalette(third);
}

static void BtlEnmMgr_RefreshPalette(BattleNoiseActor* actor) {
    const BattleSpriteDesc* params = BtlEnmMgr_GetSpriteDesc(&actor->base);

    BtlSprite_SetPaletteMode(&actor->base.sprite, BTL_SPRITE_PALETTE_OWN);
    BtlSprite_SetPaletteSource(&actor->base.sprite, params->paletteEntry);
    actor->base.sprite.basePaletteSource = actor->base.sprite.sprite.unk3C;
}

/// Partner swap: waits for the partner, plays `animBase`, swaps stats and plays `animBase + 1`.
// Nonmatching: the compiled body is longer than the original.
s32 BtlEnmMgr_UpdateSwap(BattleNoiseActor* actor, u16 animBase) {
    BattleNoiseActor* third = (BattleNoiseActor*)actor->base.partner;

    switch (actor->state) {
        case 0:
            if (actor->timer == 0) {
                actor->base.flags18C |= 0x80;
            }
            if (third->base.flags18C & 0x80) {
                actor->base.flags18C &= ~0x80;
                third->base.flags18C &= ~0x80;
                actor->base.actor.flags |= ACTOR_FLAG_INTANGIBLE;
                third->base.actor.flags |= ACTOR_FLAG_INTANGIBLE;
                actor->timer = 0;
                actor->state++;
                third->timer = 0;
                third->state++;
            }
            return 1;
        case 1:
            if (actor->timer == 0) {
                BtlSprite_SetAnimFromTable(&actor->base.sprite, animBase, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&actor->base.sprite.sprite)) {
                actor->timer = 0;
                actor->state++;
            } else {
                actor->timer++;
            }
            return 1;
        case 2:
            if (actor->timer == 0) {
                BtlSprite_SetAnimFromTable(&actor->base.sprite, animBase + 1, 1);
                actor->base.actor.flags &= ~ACTOR_FLAG_INTANGIBLE;
                BtlEnmMgr_SwapWithPartner(actor);
            }
            if (SpriteMgr_IsAnimationFinished(&actor->base.sprite.sprite)) {
                return 0;
            }
            actor->timer++;
            return 1;
    }
}

static void BtlEnmMgr_ScaleVec(s32 scale, Vec* src, Vec* dst) {
    Vec zero;

    zero.x = 0;
    zero.y = 0;
    zero.z = 0;
    Vec_MultAdd(scale, src, &zero, dst);
}

void BtlEnmMgr_ClampOnceInside(BattleEnemyActor* actor) {
    s32 x      = actor->actor.position.x;
    s16 radius = actor->actor.radius;
    f32 scaled;

    if (radius > 0) {
        scaled = 0.5f + (f32)(radius << 12);
    } else {
        scaled = (f32)(radius << 12) - 0.5f;
    }
    if (BtlEnmMgr_ClampToStageX(&x, scaled)) {
        return;
    }
    if ((actor->actor.flags & ACTOR_FLAG_UNCLAMPED_X) == 0) {
        return;
    }
    actor->flags18C |= 8;
    actor->actor.flags &= ~ACTOR_FLAG_UNCLAMPED_X;
}

static void BtlEnmMgr_RestoreUnclamped(BattleEnemyActor* actor) {
    if ((actor->flags18C & 8) == 0) {
        return;
    }
    actor->flags18C &= ~8;
    actor->actor.flags |= ACTOR_FLAG_UNCLAMPED_X;
}

void BtlEnmMgr_ResetState(BattleEnemyActor* actor) {
    actor->seqTimer = 0;
    actor->seqPhase = 0;
    BtlEnmMgr_RestoreUnclamped(actor);
    actor->actor.flags &= ~ACTOR_FLAG_STAGGERED;
    actor->actor.flags &= ~ACTOR_FLAG_LAUNCHED;
    actor->actor.flags &= ~ACTOR_FLAG_HELD;
    actor->actor.flags &= ~ACTOR_FLAG_THROWN;
    actor->actor.flags &= ~ACTOR_FLAG_GUARDING;
}

s32 BtlEnmMgr_IsSubScreen(BattleSprite* sprite) {
    return sprite->sprite.bits_0_1 == 1;
}

/// Fills an animation descriptor from a noise parameter table and loads it into a sprite.
void BtlEnmMgr_LoadSprite(s32 engine, BattleSprite* sprite, const BinIdentifier* iden, const u8* table, u16 index,
                          u16 paletteEntry, u16 charTiles, s16 paletteSlots, u16 loadType, s16 packIndex) {
    BattleSpriteAnimation   out;
    const BattleSpriteAnim* entry;

    BtlSprite_InitAnim(&out.anim, engine, iden);
    out.anim.bits_10_11 = 1;
    entry               = &((const BattleSpriteAnim*)table)[index];
    out.anim.unk_1C     = entry->charDataIndex;
    out.anim.unk_1E     = charTiles << 5;
    out.anim.unk_26     = entry->cellDataIndex;
    out.anim.unk_28     = entry->animDataIndex;
    out.anim.unk_20     = paletteEntry;
    out.anim.animIndex  = entry->animIndex + 1;
    out.animTable       = (const BattleSpriteAnim*)table;
    out.anim.unk_18     = loadType;
    out.anim.packIndex  = packIndex;
    out.anim.unk_22     = paletteSlots;
    BtlSprite_Load(sprite, &out);
}

s32 BtlEnmMgr_SetAnim(BattleSprite* sprite, u16 animIndex, s32 playOnce) {
    u32 mode = sprite->sprite.bits_3_4;

    if (mode == 0) {
        return BtlSprite_SetAnim(sprite, animIndex, playOnce);
    }
    if (mode != 1) {
        return 1;
    }
    return BtlSprite_SetAnimFromTable(sprite, animIndex, playOnce);
}

s32 BtlEnmMgr_StopAnim(BattleSprite* sprite) {
    sprite->animTableIndex = -1;
    Sprite_ChangeAnimation(&sprite->sprite, sprite->sprite.animData, -1, sprite->sprite.cellTable);
    return 0;
}

s32 BtlEnmMgr_GetSpriteStageIndex(BattleSprite* sprite) {
    return BtlEnmMgr_GetStageIndex(sprite->sprite.bits_0_1);
}

BattleStage* BtlEnmMgr_GetSpriteStage(BattleSprite* sprite) {
    return BtlEnmMgr_GetStage(sprite->sprite.bits_0_1);
}

static BattleActor* BtlEnmMgr_GetSpriteTarget(BattleSprite* sprite) {
    return (BattleActor*)BtlEnmMgr_GetTarget(sprite->sprite.bits_0_1);
}

static s32 BtlEnmMgr_GetStageIndex(u32 index) {
    return BtlEnmGroup_EngineStages[index];
}

/// Clamps `*value` to the main stage width minus `margin`; returns 1 if it was clamped.
s32 BtlEnmMgr_ClampToStageX(s32* value, s32 margin) {
    Battle*      p   = gBattle;
    BattleStage* cam = &p->stages[0];
    s32          v   = *value;
    s32          ret = 0;

    if (v - margin < 0) {
        *value = margin;
        ret    = 1;
    } else if (v + margin > cam->width) {
        *value = cam->width - margin;
        ret    = 1;
    }
    return ret;
}

// Nonmatching: the compiled body is longer than the original.
void func_ov003_020c39b0(Vec* src, Vec* dst) {
    s32 x  = src->x;
    s32 y  = src->y;
    s64 px = (s64)x * x + 2048;
    s64 py = (s64)y * y + 2048;
    s32 rx = ((u32)px >> 12) | ((s32)(px >> 32) << 20);
    s32 ry = ((u32)py >> 12) | ((s32)(py >> 32) << 20);
    s32 len;

    len = FX_Sqrt(FX_Divide(rx + ((ry + ((u32)(ry >> 1) >> 30)) >> 2), rx + ry));
    BtlEnmMgr_ScaleVec(len, src, dst);
}

TaskPool* BtlEnmMgr_GetPool(u32 index) {
    Battle* p = gBattle;

    gBattleEnemyMgr->poolMain  = p;
    gBattleEnemyMgr->poolSub   = &p->subPool;
    gBattleEnemyMgr->poolExtra = p;
    return ((TaskPool**)BtlEnmMgr_Pools)[index];
}

static BattleStage* BtlEnmMgr_GetStage(u32 index) {
    return &gBattle->stages[BtlEnmMgr_GetStageIndex(index)];
}

static s32 BtlEnmMgr_GetTarget(u32 index) {
    Battle* p        = gBattle;
    void*   mainTask = p->player;

    gBattleEnemyMgr->targetMain  = mainTask;
    gBattleEnemyMgr->targetSub   = p->partner;
    gBattleEnemyMgr->targetExtra = mainTask;
    return ((s32*)BtlEnmMgr_Targets)[index];
}

u32 BtlEnmMgr_GetAttackScreen(u32 id) {
    return BtlHit_GetAttackInfo(id)->flags.bits.screen;
}

void BtlEnmMgr_PlaySe(s32 engine, SndMgrSeIdx seIdx, s32 x) {
    switch (engine) {
        case 0:
            BtlSe_PlayAtMainX(seIdx, x);
            return;
        case 1:
            BtlSe_PlayAtSubX(seIdx, x);
            return;
        case 2:
            BtlSe_PlayAtMainX(seIdx, x);
            return;
    }
}

void func_ov003_020c3b1c(u16* tracks) {
    tracks[0] = 0;
    tracks[1] = 0;
    tracks[2] = 0;
}

/// Returns the first index whose cumulative weight exceeds `target`.
s32 BtlEnmMgr_PickWeighted(u16* weights, s32 count, s32 target) {
    s32 i;
    s32 sum;

    sum = 0;
    i   = 0;
    if (count <= 0) {
        return (s32)weights;
    }
    while (TRUE) {
        sum += weights[i];
        if (target < sum) {
            return i;
        }
        i++;
        if (i >= count) {
            return (s32)weights;
        }
    }
}

static void BtlEnmMgr_ResetWork(u16* counts) {
    MI_CpuSet(counts, 0, 6);
    MI_CpuSet(BtlEnmAi_SubAttackers, 0, 40);
    MI_CpuSet(BtlEnmAi_MainAttackers, 0, 40);
}

// Nonmatching: the compiled body is longer than the original.
void BtlEnmMgr_PlacePartner(s32 x, s32 y) {
    Battle*      p      = gBattle;
    BattleActor* sub    = p->partner;
    BattleStage* camera = &p->stages[1];

    camera->centerX = x;
    sub->position.x = x;
    camera->centerY = y;
    sub->position.y = y;
    BtlStage_SetCameraTarget(1, sub->position.x, y, sub->position.z);
}

s32 BtlEnmMgr_IsPausedForSpecial(void* actor) {
    if ((gBattle->flags & BATTLE_FLAG_SPECIAL) && (BossExp1_IsRunning() == 0)) {
        return 1;
    }
    return 0;
}

s32 BtlEnmMgr_IsSpecialActive(void) {
    return gBattle->flags & BATTLE_FLAG_SPECIAL;
}

/// Points a script cursor at `data` and rewinds it.
void BtlEnmMgr_InitScript(BattleEnemyScript* buffer, void* data, s16 count) {
    buffer->data  = data;
    buffer->count = count;
    buffer->flags &= ~1;
    buffer->cursor = 0;
    buffer->unk_0C = 0;
    buffer->unk_10 = 0;
}

const BattleSpriteDesc* BtlEnmMgr_GetSpriteDesc(BattleEnemyActor* actor) {
    return (const BattleSpriteDesc*)BtlEnmGroup_SpriteDescs[actor->group][actor->spriteIndex];
}

BattleEnemyParams* BtlEnmMgr_GetParams(BattleEnemyActor* actor) {
    return (BattleEnemyParams*)BtlEnmParam_Table[actor->group][actor->spriteIndex];
}

TaskPool* BtlEnmMgr_GetActorPool(BattleNoiseActor* actor) {
    return BtlEnmMgr_GetPool(actor->base.sprite.sprite.bits_0_1);
}

static s32 BtlEnmMgr_GetActorStageIndex(BattleNoiseActor* actor) {
    return BtlEnmMgr_GetSpriteStageIndex(&actor->base.sprite);
}

BattleStage* BtlEnmMgr_GetActorStage(BattleNoiseActor* actor) {
    return BtlEnmMgr_GetSpriteStage(&actor->base.sprite);
}

BattleActor* BtlEnmMgr_GetActorTarget(BattleNoiseActor* actor) {
    return BtlEnmMgr_GetSpriteTarget(&actor->base.sprite);
}

void BtlEnmMgr_SpawnPair(const TaskHandle* mainHandle, const TaskHandle* subHandle, void* mainData, void* subData) {
    s32 subId;
    s32 mainId;

    BtlEnmMgr_CreatePairTasks(subHandle, mainHandle, subData, mainData, &subId, &mainId);
}

/// Creates the main and sub screen tasks of a noise pair and links the two actors.
// Nonmatching: instruction selection differs.
s32 BtlEnmMgr_CreatePairTasks(const TaskHandle* subHandle, const TaskHandle* mainHandle, void* subData, void* mainData,
                              s32* subOut, s32* mainOut) {
    s32   mainId;
    s32   subId;
    void* mainBlock;
    void* subBlock;

    *mainOut = -1;
    *subOut  = -1;
    if ((mainHandle == NULL) && (subHandle == NULL)) {
        return 0;
    }
    if (mainHandle) {
        mainId   = EasyTask_CreateTask(&gBattle->mainPool, mainHandle, NULL, 0, NULL, mainData);
        *mainOut = mainId;
        if (mainId == -1) {
            return 0;
        }
    }
    if (subHandle) {
        subId   = EasyTask_CreateTask(&gBattle->subPool, subHandle, NULL, 0, NULL, subData);
        *subOut = subId;
        if (subId == -1) {
            if (*mainOut != -1) {
                EasyTask_DeleteTask(&gBattle->mainPool, *mainOut);
            }
            return 0;
        }
    }
    if ((subHandle) && (mainHandle)) {
        mainBlock = EasyTask_GetTaskData(&gBattle->mainPool, *mainOut);
        subBlock  = EasyTask_GetTaskData(&gBattle->subPool, *subOut);
        BtlEnmMgr_LinkPair(mainBlock, subBlock);
    }
    gBattleEnemyMgr->spawnCount++;
    return 1;
}

void func_ov003_020c3e64(BattleEnemyActor* actor) {}

static void BtlEnmMgr_LinkPair(BattleEnemyActor* main, BattleEnemyActor* sub) {
    if ((main) && (sub)) {
        main->partner           = sub;
        sub->partner            = main;
        main->actor.linkedActor = &sub->actor;
        sub->actor.linkedActor  = &main->actor;
    }
}

void BtlEnmMgr_LinkWithGroup(BattleNoiseActor* actor, s32 group) {
    s32 flag = (BtlEnmMgr_GetActorStageIndex(actor) == 0) ? 1 : 0;

    BtlEnmMgr_LinkPair(&actor->base, func_ov003_020cb42c(flag, group, 0));
}

// Nonmatching: the compiled body is longer than the original.
s32 BtlEnmMgr_SpawnBossBar(BattleActor* actor) {
    if (gBattleEnemyMgr->flags.bits.b3) {
        return 0;
    }
    BtlBarBS_Spawn(actor);
    gBattleEnemyMgr->flags.bits.b3 = 1;
    return 1;
}

/// Initialises one noise from a spawn record and its parameter block.
s32 BtlEnmMgr_InitActor(BattleEnemyActor* actor, BattleEnemySpawn* spawn) {
    BattleEnemyParams* params = (BattleEnemyParams*)BtlEnmParam_Table[spawn->group][spawn->sprite];

    BtlActor_Init(&actor->actor, ACTOR_KIND_ENEMY);
    actor->group                       = spawn->group;
    actor->spriteIndex                 = spawn->sprite;
    actor->id                          = gBattleEnemyMgr->spawnCount;
    actor->flags196.bits.b8            = spawn->spawnFlags.bits.b0;
    actor->actor.position.x            = spawn->x;
    actor->actor.position.y            = spawn->y;
    actor->actor.position.z            = spawn->z;
    actor->actor.dampingScale          = 3891 - params->damping;
    actor->actor.baseArgs.powerPercent = params->powerPercent;
    actor->actor.damageTakenPercent    = params->damageTakenPercent;
    actor->actor.impactPercent         = params->impactPercent;
    actor->actor.maxHp                 = params->maxHp;
    actor->actor.currentHp             = actor->actor.maxHp;
    actor->actor.radius                = params->radius;
    actor->actor.height                = params->height;
    actor->actor.centerOffsetX         = params->centerOffsetX;
    actor->actor.centerHeight          = params->centerHeight;
    actor->exp                         = params->exp;
    actor->pp                          = params->pp;
    actor->unk_192                     = params->unk_10;
    actor->unk_194                     = params->unk_12;
    actor->flags196.bits.b0            = params->flags16.bits.b0;
    actor->flags196.bits.b1            = params->flags16.bits.b1;
    actor->flags196.bits.b2            = params->flags16.bits.b2;
    actor->flags196.bits.b3            = params->flags16.bits.b3;
    actor->flags196.bits.b4            = params->flags16.bits.b4;
    actor->flags196.bits.b5            = params->flags16.bits.b5;
    actor->flags196.bits.b6            = params->flags16.bits.b6;
    actor->flags196.bits.b7            = params->flags16.bits.b7;
    actor->flags196.bits.b9            = params->flags16.bits.b9;
    actor->flags196.bits.b10           = params->flags16.bits.b10;
    actor->flags196.bits.b11           = params->flags16.bits.b11;
    actor->idleBase                    = params->idleBase;
    actor->idleRange                   = params->idleRange;
    actor->attackChance                = params->attackChance;
    actor->subIdleBase                 = params->subIdleBase;
    actor->subIdleRange                = params->subIdleRange;
    actor->subAttackChance             = params->subAttackChance;
    actor->partner                     = NULL;
    actor->flags18C                    = 0;
    actor->seqTimer                    = 0;
    actor->seqLength                   = 0;
    actor->seqPhase                    = 0;
    actor->homeX                       = actor->actor.position.x;
    actor->homeY                       = actor->actor.position.y;
    actor->homeZ                       = actor->actor.position.z;
    actor->scaleX                      = 0x1000;
    actor->scaleY                      = 0x1000;
    SndMgr_TrackSeqArc(BtlEnmGroup_SoundArc[actor->group]);
}

extern const TaskHandle data_ov009_02122970;
extern const TaskHandle data_ov009_021229a0;
extern const TaskHandle data_ov009_02122bfc;
extern const TaskHandle data_ov009_02122c2c;
extern const TaskHandle data_ov009_02122df4;
extern const TaskHandle data_ov009_02122e14;
extern const TaskHandle data_ov009_02122e20;
extern const TaskHandle data_ov009_021230d4;
extern const TaskHandle data_ov009_021230f0;
extern const TaskHandle data_ov009_0212325c;
extern const TaskHandle data_ov009_021232ac;
extern const TaskHandle data_ov009_02123368;
extern const TaskHandle data_ov009_02123374;
extern const TaskHandle data_ov009_021234cc;
extern const TaskHandle data_ov009_02123540;
extern const TaskHandle data_ov009_02123670;
extern const TaskHandle data_ov009_021236a0;
extern const TaskHandle data_ov009_02123b30;
extern const TaskHandle data_ov009_02123b6c;
extern const TaskHandle data_ov009_02123d5c;
extern const TaskHandle data_ov009_02123d78;
extern const TaskHandle data_ov009_021240b8;
extern const TaskHandle data_ov009_021240f8;
extern const TaskHandle data_ov009_02124584;
extern const TaskHandle data_ov009_0212459c;
extern const TaskHandle data_ov009_021247e0;
extern const TaskHandle data_ov009_0212481c;
extern const TaskHandle data_ov010_0212922c;
extern const TaskHandle data_ov010_021292e8;
extern const TaskHandle data_ov011_0212c130;
extern const TaskHandle data_ov011_0212c448;
extern const TaskHandle data_ov012_02127940;
extern const TaskHandle data_ov012_0212795c;
extern const TaskHandle data_ov013_02127510;
extern const TaskHandle data_ov013_02127528;
extern const TaskHandle data_ov014_021348f0;
extern const TaskHandle data_ov014_0213493c;
extern const TaskHandle Tsk_BtlEnm026_RG;
extern const TaskHandle Tsk_BtlEnm026_UG;
extern const TaskHandle data_ov017_02141650;
extern const TaskHandle data_ov017_02141c2c;
extern const TaskHandle data_ov017_02141c48;
extern const TaskHandle data_ov017_02141dc4;
extern const TaskHandle data_ov017_02141de0;
extern const TaskHandle data_ov017_02141e4c;
extern const TaskHandle data_ov017_02141e68;
extern const TaskHandle data_ov017_02141f14;
extern const TaskHandle data_ov017_02141f94;
extern const TaskHandle data_ov017_02141fb0;
extern const TaskHandle data_ov017_02141fcc;
extern const TaskHandle data_ov017_02141ff8;
extern const TaskHandle data_ov017_02142618;
extern const TaskHandle data_ov017_02142634;
extern const TaskHandle data_ov017_02142650;
extern const TaskHandle data_ov017_021426c4;
extern const TaskHandle data_ov017_0214273c;
extern const TaskHandle data_ov017_02142748;
extern const TaskHandle data_ov017_02142764;
extern const TaskHandle data_ov017_02142790;
extern const TaskHandle data_ov017_021427ac;
extern const TaskHandle data_ov018_020fed68;
extern const TaskHandle data_ov018_020ff104;
extern const TaskHandle data_ov018_020ff1f8;
extern const TaskHandle data_ov019_020fa4a8;
extern const TaskHandle data_ov019_020fa734;
extern const TaskHandle data_ov020_020f6f5c;
extern const TaskHandle data_ov020_020f6f90;
extern const TaskHandle data_ov020_020f7070;
extern const TaskHandle data_ov020_020f762c;
extern const TaskHandle data_ov020_020f7644;
extern const TaskHandle data_ov021_020f769c;
extern const TaskHandle data_ov021_020f785c;
extern const TaskHandle data_ov021_020f78ec;
extern const TaskHandle data_ov022_020f59b4;
extern const TaskHandle data_ov022_020f5a48;
extern const TaskHandle data_ov024_020f6710;
extern const TaskHandle data_ov024_020f674c;
extern const TaskHandle data_ov024_020f68a8;
extern const TaskHandle data_ov024_020f68d8;

static const u8 BtlEnmMgr_Formation0135[4] = {48, 128, 124, 4};
static const u8 BtlEnmMgr_Formation0007[4] = {33, 128, 124, 21};
static const u8 BtlEnmMgr_Formation0089[4] = {1, 16, 124, 4};
static const u8 BtlEnmMgr_Formation0163[4] = {19, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0053[4] = {1, 16, 124, 4};
static const u8 BtlEnmMgr_Formation0010[4] = {35, 132, 252, 12};
static const u8 BtlEnmMgr_Formation0183[4] = {88, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0023[4] = {53, 128, 124, 4};
static const u8 BtlEnmMgr_Formation0175[4] = {21, 18, 124, 132};
static const u8 BtlEnmMgr_Formation0132[4] = {67, 144, 124, 4};
static const u8 BtlEnmMgr_Formation0126[4] = {1, 16, 188, 8};
static const u8 BtlEnmMgr_Formation0142[4] = {1, 16, 124, 4};
static const u8 BtlEnmMgr_Formation0080[4] = {1, 16, 124, 4};
static const u8 BtlEnmMgr_Formation0174[4] = {213, 17, 124, 132};
static const u8 BtlEnmMgr_Formation0177[4] = {149, 18, 124, 132};
static const u8 BtlEnmMgr_Formation0064[4] = {33, 128, 124, 4};
static const u8 BtlEnmMgr_Formation1155[4] = {11, 4, 124, 4};
static const u8 BtlEnmMgr_Formation0026[4] = {53, 129, 124, 4};
/// Formation scripts: each pair of bytes is one little-endian `BtlEnmSpawnCmd`.
static const u8 BtlEnmMgr_Formation0075[4]     = {16, 16, 124, 4};
static const u8 BtlEnmMgr_Formation0018[4]     = {46, 144, 252, 12};
static const u8 BtlEnmMgr_Formation0166[4]     = {20, 16, 124, 132};
static const u8 BtlEnmMgr_Formation1227[4]     = {134, 0, 124, 4};
static const u8 BtlEnmMgr_Formation0664[4]     = {11, 4, 124, 4};
static const u8 BtlEnmMgr_Formation0140[4]     = {1, 16, 124, 4};
static const u8 BtlEnmMgr_Formation0137[4]     = {202, 132, 124, 4};
static const u8 BtlEnmMgr_Formation0048[4]     = {75, 144, 124, 132};
static const u8 BtlEnmMgr_Formation0067[4]     = {1, 16, 124, 4};
static const u8 BtlEnmMgr_Formation0128[4]     = {33, 128, 124, 4};
static const u8 BtlEnmMgr_Formation1094[4]     = {134, 4, 124, 4};
static const u8 BtlEnmMgr_Formation0160[4]     = {18, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0081[4]     = {1, 16, 124, 4};
static const u8 BtlEnmMgr_Formation0079[4]     = {1, 16, 124, 4};
static const u8 BtlEnmMgr_Formation0191[4]     = {28, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0017[4]     = {45, 144, 252, 12};
static const u8 BtlEnmMgr_Formation0193[4]     = {17, 17, 124, 132};
static const u8 BtlEnmMgr_Formation0181[4]     = {87, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0605[4]     = {134, 4, 124, 4};
static const u8 BtlEnmMgr_Formation0037[4]     = {9, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0962[4]     = {134, 4, 124, 4};
static const u8 BtlEnmMgr_Formation0084[4]     = {1, 16, 124, 4};
static const u8 BtlEnmMgr_Formation0008[4]     = {97, 128, 124, 21};
static const u8 BtlEnmMgr_Formation0096[4]     = {1, 16, 124, 4};
static const u8 BtlEnmMgr_Formation0169[4]     = {149, 0, 124, 132};
static const u8 BtlEnmMgr_Formation1057[4]     = {134, 4, 124, 4};
static const u8 BtlEnmMgr_Formation0159[4]     = {145, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0051[4]     = {193, 18, 124, 4};
static const u8 BtlEnmMgr_Formation0857[4]     = {134, 4, 124, 4};
static const u8 BtlEnmMgr_Formation0046[4]     = {78, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0012[4]     = {37, 132, 252, 12};
static const u8 BtlEnmMgr_Formation0143[4]     = {1, 16, 124, 4};
static const u8 BtlEnmMgr_Formation0066[4]     = {1, 16, 124, 4};
static const u8 BtlEnmMgr_Formation0022[4]     = {51, 128, 124, 4};
static const u8 BtlEnmMgr_Formation0172[4]     = {85, 17, 124, 132};
static const u8 BtlEnmMgr_Formation1268[4]     = {70, 4, 124, 4};
static const u8 BtlEnmMgr_Formation0087[4]     = {1, 16, 124, 4};
static const u8 BtlEnmMgr_Formation1271[4]     = {70, 4, 124, 4};
static const u8 BtlEnmMgr_Formation0120[4]     = {1, 16, 124, 4};
static const u8 BtlEnmMgr_Formation1200[4]     = {134, 4, 124, 4};
static const u8 BtlEnmMgr_Formation0998[4]     = {134, 4, 124, 4};
static const u8 BtlEnmMgr_Formation0176[4]     = {85, 18, 124, 132};
static const u8 BtlEnmMgr_Formation0091[4]     = {1, 16, 124, 4};
static const u8 BtlEnmMgr_Formation0094[4]     = {1, 16, 124, 4};
static const u8 BtlEnmMgr_Formation0016[4]     = {44, 144, 252, 12};
static const u8 BtlEnmMgr_Formation0200[4]     = {83, 17, 124, 132};
static const u8 BtlEnmMgr_Formation0039[4]     = {137, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0065[4]     = {1, 16, 124, 4};
static const u8 BtlEnmMgr_Formation0040[4]     = {201, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0015[4]     = {43, 144, 252, 12};
static const u8 BtlEnmMgr_Formation0025[4]     = {53, 129, 124, 4};
static const u8 BtlEnmMgr_Formation0014[4]     = {39, 132, 252, 12};
static const u8 BtlEnmMgr_Formation0041[4]     = {9, 17, 124, 132};
static const u8 BtlEnmMgr_Formation0204[4]     = {153, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0189[4]     = {91, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0315[4]     = {3, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0178[4]     = {22, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0615[4]     = {70, 4, 124, 4};
static const u8 BtlEnmMgr_Formation0298[4]     = {2, 16, 124, 132};
static const u8 BtlEnmMgr_Formation1004[4]     = {6, 4, 124, 4};
static const u8 BtlEnmMgr_Formation0086[4]     = {1, 16, 124, 4};
static const u8 BtlEnmMgr_Formation0826[4]     = {134, 4, 124, 4};
static const u8 BtlEnmMgr_Formation0095[4]     = {1, 16, 124, 4};
static const u8 BtlEnmMgr_Formation0033[4]     = {108, 144, 188, 8};
static const u8 BtlEnmMgr_Formation0194[4]     = {81, 17, 124, 132};
static const u8 BtlEnmMgr_Formation0610[4]     = {6, 4, 124, 4};
static const u8 BtlEnmMgr_Formation0170[4]     = {213, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0097[4]     = {1, 16, 124, 4};
static const u8 BtlEnmMgr_Formation0861[4]     = {6, 4, 124, 4};
static const u8 BtlEnmMgr_Formation0161[4]     = {82, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0814[4]     = {70, 4, 124, 4};
static const u8 BtlEnmMgr_Formation0836[4]     = {70, 4, 124, 4};
static const u8 BtlEnmMgr_Formation0011[4]     = {36, 132, 252, 12};
static const u8 BtlEnmMgr_Formation0165[4]     = {147, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0122[4]     = {1, 16, 124, 4};
static const u8 BtlEnmMgr_Formation1228[4]     = {139, 0, 124, 4};
static const u8 BtlEnmMgr_Formation0168[4]     = {85, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0195[4]     = {145, 17, 124, 132};
static const u8 BtlEnmMgr_Formation0993[4]     = {139, 4, 124, 4};
static const u8 BtlEnmMgr_Formation1174[4]     = {139, 4, 124, 4};
static const u8 BtlEnmMgr_Formation1263[4]     = {139, 4, 124, 4};
static const u8 BtlEnmMgr_Formation0158[4]     = {81, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0020[4]     = {49, 128, 124, 4};
static const u8 BtlEnmMgr_Formation0157[4]     = {17, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0173[4]     = {149, 17, 124, 132};
static const u8 BtlEnmMgr_Formation0996[4]     = {11, 4, 124, 4};
static const u8 BtlEnmMgr_Formation0984[4]     = {138, 4, 124, 132};
static const u8 BtlEnmMgr_Formation0164[4]     = {83, 16, 124, 132};
static const u8 BtlEnmMgr_Formation1093[4]     = {11, 4, 124, 4};
static const u8 BtlEnmMgr_Formation0162[4]     = {146, 16, 124, 132};
static const u8 BtlEnmMgr_Formation1168[4]     = {6, 4, 124, 4};
static const u8 BtlEnmMgr_Formation0167[4]     = {21, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0092[4]     = {1, 16, 124, 4};
static const u8 BtlEnmMgr_Formation0093[4]     = {1, 16, 124, 4};
static const u8 BtlEnmMgr_Formation1191[4]     = {11, 4, 124, 4};
static const u8 BtlEnmMgr_Formation0090[4]     = {1, 16, 124, 4};
static const u8 BtlEnmMgr_Formation0082[4]     = {1, 16, 124, 4};
static const u8 BtlEnmMgr_Formation0144[4]     = {138, 4, 124, 4};
static const u8 BtlEnmMgr_Formation0945[4]     = {139, 0, 124, 4};
static const u8 BtlEnmMgr_Formation0083[4]     = {1, 16, 124, 4};
static const u8 BtlEnmMgr_Formation0752[4]     = {70, 4, 124, 4};
static const u8 BtlEnmMgr_Formation0673[4]     = {134, 4, 124, 4};
static const u8 BtlEnmMgr_Formation0024[4]     = {181, 128, 124, 4};
static const u8 BtlEnmMgr_Formation0745[4]     = {6, 4, 124, 132};
static const u8 BtlEnmMgr_Formation0231[4]     = {1, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0019[4]     = {48, 128, 124, 4};
static const u8 BtlEnmMgr_Formation0045[4]     = {14, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0179[4]     = {86, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0188[4]     = {27, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0187[4]     = {90, 16, 124, 132};
static const u8 BtlEnmMgr_Formation1118[4]     = {94, 4, 124, 132};
static const u8 BtlEnmMgr_Formation0198[4]     = {211, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0055[4]     = {3, 16, 124, 4};
static const u8 BtlEnmMgr_Formation0119[4]     = {1, 16, 124, 4};
static const u8 BtlEnmMgr_Formation0185[4]     = {89, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0289[4]     = {3, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0180[4]     = {23, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0203[4]     = {152, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0280[4]     = {65, 18, 124, 132};
static const u8 BtlEnmMgr_Formation0679[4]     = {134, 4, 124, 4};
static const u8 BtlEnmMgr_Formation1209[4]     = {70, 4, 124, 4};
static const u8 BtlEnmMgr_Formation0184[4]     = {25, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0684[4]     = {70, 4, 124, 4};
static const u8 BtlEnmMgr_Formation0206[4]     = {217, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0201[4]     = {150, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0197[4]     = {18, 17, 124, 132};
static const u8 BtlEnmMgr_Formation0186[4]     = {26, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0205[4]     = {216, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0199[4]     = {19, 17, 124, 132};
static const u8 BtlEnmMgr_Formation0202[4]     = {151, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0042[4]     = {73, 17, 124, 132};
static const u8 BtlEnmMgr_Formation0073[4]     = {143, 144, 124, 4};
static const u8 BtlEnmMgr_Formation0955[4]     = {130, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0001[4]     = {3, 8, 124, 4};
static const u8 BtlEnmMgr_Formation0732[4]     = {11, 4, 124, 4};
static const u8 BtlEnmMgr_Formation0182[4]     = {24, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0741[4]     = {134, 4, 124, 4};
static const u8 BtlEnmMgr_Formation1013[4]     = {6, 4, 124, 4};
static const u8 BtlEnmMgr_Formation0306[4]     = {4, 16, 124, 132};
static const u8 BtlEnmMgr_Formation1255[4]     = {70, 4, 124, 4};
static const u8 BtlEnmMgr_Formation0944[4]     = {6, 0, 124, 4};
static const u8 BtlEnmMgr_Formation0323[4]     = {3, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0021[4]     = {49, 128, 124, 4};
static const u8 BtlEnmMgr_Formation0049[4]     = {198, 144, 124, 132};
static const u8 BtlEnmMgr_Formation0085[4]     = {1, 16, 124, 4};
static const u8 BtlEnmMgr_Formation0192[4]     = {209, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0935[4]     = {134, 4, 124, 4};
static const u8 BtlEnmMgr_Formation0939[4]     = {6, 4, 124, 4};
static const u8 BtlEnmMgr_Formation0580[4]     = {69, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0171[4]     = {21, 17, 124, 132};
static const u8 BtlEnmMgr_Formation1021[4]     = {134, 4, 124, 4};
static const u8 BtlEnmMgr_Formation0196[4]     = {210, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0795[4]     = {11, 4, 124, 4};
static const u8 BtlEnmMgr_Formation1098[4]     = {6, 4, 124, 4};
static const u8 BtlEnmMgr_Formation0088[4]     = {1, 16, 124, 4};
static const u8 BtlEnmMgr_Formation1235[6]     = {139, 0, 1, 18, 124, 4};
static const u8 BtlEnmMgr_Formation0027[6]     = {54, 128, 59, 132, 124, 4};
static const u8 BtlEnmMgr_Formation0934[6]     = {138, 0, 74, 8, 124, 132};
static const u8 BtlEnmMgr_Formation0283[6]     = {3, 28, 3, 64, 124, 4};
static const u8 BtlEnmMgr_Formation0583[6]     = {10, 0, 129, 34, 124, 132};
static const u8 BtlEnmMgr_Formation0308[6]     = {4, 12, 4, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0342[6]     = {9, 5, 144, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0921[6]     = {72, 8, 74, 12, 124, 132};
static const u8 BtlEnmMgr_Formation0688[6]     = {129, 18, 14, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0831[6]     = {6, 4, 201, 20, 124, 4};
static const u8 BtlEnmMgr_Formation0379[6]     = {8, 4, 3, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0419[6]     = {73, 4, 131, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0585[6]     = {15, 16, 129, 30, 124, 132};
static const u8 BtlEnmMgr_Formation0404[6]     = {31, 17, 144, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0432[6]     = {16, 12, 16, 20, 188, 132};
static const u8 BtlEnmMgr_Formation1066[6]     = {6, 4, 158, 8, 124, 4};
static const u8 BtlEnmMgr_Formation1177[6]     = {15, 4, 129, 30, 124, 132};
static const u8 BtlEnmMgr_Formation0152[6]     = {1, 13, 1, 21, 252, 12};
static const u8 BtlEnmMgr_Formation0443[6]     = {16, 16, 3, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0056[6]     = {193, 14, 193, 22, 124, 4};
static const u8 BtlEnmMgr_Formation1175[6]     = {139, 4, 193, 28, 124, 4};
static const u8 BtlEnmMgr_Formation0147[6]     = {131, 28, 131, 64, 188, 8};
static const u8 BtlEnmMgr_Formation1180[6]     = {30, 4, 15, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0446[6]     = {16, 28, 16, 64, 188, 4};
static const u8 BtlEnmMgr_Formation0403[6]     = {66, 16, 131, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0058[6]     = {193, 14, 193, 22, 124, 4};
static const u8 BtlEnmMgr_Formation0000[6]     = {66, 0, 66, 16, 188, 136};
static const u8 BtlEnmMgr_Formation1178[6]     = {15, 16, 14, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0619[6]     = {10, 0, 129, 34, 124, 132};
static const u8 BtlEnmMgr_Formation0426[6]     = {73, 12, 73, 20, 188, 132};
static const u8 BtlEnmMgr_Formation0991[6]     = {137, 8, 74, 12, 124, 132};
static const u8 BtlEnmMgr_Formation0703[6]     = {130, 24, 130, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0693[6]     = {72, 4, 15, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0691[6]     = {30, 4, 15, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0692[6]     = {30, 4, 129, 30, 124, 132};
static const u8 BtlEnmMgr_Formation0705[6]     = {72, 4, 130, 12, 124, 132};
static const u8 BtlEnmMgr_Formation1072[6]     = {69, 16, 129, 30, 124, 132};
static const u8 BtlEnmMgr_Formation1089[6]     = {65, 13, 65, 21, 124, 132};
static const u8 BtlEnmMgr_Formation1176[6]     = {10, 0, 10, 44, 124, 4};
static const u8 BtlEnmMgr_Formation1264[6]     = {139, 4, 193, 28, 124, 4};
static const u8 BtlEnmMgr_Formation0846[6]     = {94, 4, 80, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0101[6]     = {72, 4, 141, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0895[6]     = {137, 8, 74, 12, 124, 132};
static const u8 BtlEnmMgr_Formation0400[6]     = {66, 12, 66, 20, 188, 132};
static const u8 BtlEnmMgr_Formation0105[6]     = {80, 0, 74, 8, 124, 132};
static const u8 BtlEnmMgr_Formation1229[6]     = {70, 0, 1, 18, 124, 4};
static const u8 BtlEnmMgr_Formation0006[6]     = {3, 16, 3, 52, 124, 21};
static const u8 BtlEnmMgr_Formation0388[6]     = {66, 12, 66, 20, 188, 132};
static const u8 BtlEnmMgr_Formation1095[6]     = {138, 0, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0662[6]     = {30, 4, 80, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0541[6]     = {8, 1, 10, 12, 188, 132};
static const u8 BtlEnmMgr_Formation1187[6]     = {10, 0, 74, 8, 124, 132};
static const u8 BtlEnmMgr_Formation0350[6]     = {16, 12, 16, 20, 188, 132};
static const u8 BtlEnmMgr_Formation0366[6]     = {8, 4, 16, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0571[6]     = {8, 5, 131, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0570[6]     = {144, 12, 144, 20, 188, 132};
static const u8 BtlEnmMgr_Formation0102[6]     = {137, 8, 74, 12, 124, 132};
static const u8 BtlEnmMgr_Formation0300[6]     = {2, 16, 2, 52, 124, 4};
static const u8 BtlEnmMgr_Formation0596[6]     = {74, 0, 80, 24, 124, 132};
static const u8 BtlEnmMgr_Formation0582[6]     = {129, 26, 129, 34, 124, 132};
static const u8 BtlEnmMgr_Formation1104[6]     = {1, 6, 1, 30, 124, 132};
static const u8 BtlEnmMgr_Formation1192[6]     = {74, 0, 130, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0599[6]     = {74, 4, 65, 33, 124, 132};
static const u8 BtlEnmMgr_Formation1039[6]     = {10, 0, 30, 8, 124, 132};
static const u8 BtlEnmMgr_Formation0613[6]     = {6, 4, 158, 8, 124, 4};
static const u8 BtlEnmMgr_Formation0625[6]     = {159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0634[6]     = {74, 0, 80, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0322[6]     = {1, 12, 1, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0480[6]     = {66, 16, 77, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0038[6]     = {73, 12, 73, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0793[6]     = {94, 4, 137, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0790[6]     = {137, 4, 141, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0314[6]     = {2, 12, 2, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0656[6]     = {72, 4, 137, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0735[6]     = {65, 13, 141, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0666[6]     = {130, 12, 65, 21, 124, 132};
static const u8 BtlEnmMgr_Formation0667[6]     = {74, 0, 130, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0637[6]     = {65, 13, 65, 21, 124, 132};
static const u8 BtlEnmMgr_Formation1143[6]     = {15, 4, 76, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0059[6]     = {3, 16, 3, 52, 124, 4};
static const u8 BtlEnmMgr_Formation0784[6]     = {137, 4, 72, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0273[6]     = {65, 18, 3, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0121[6]     = {1, 12, 1, 20, 124, 4};
static const u8 BtlEnmMgr_Formation0223[6]     = {13, 12, 13, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0003[6]     = {193, 16, 193, 52, 124, 21};
static const u8 BtlEnmMgr_Formation0138[6]     = {144, 16, 144, 52, 124, 4};
static const u8 BtlEnmMgr_Formation0264[6]     = {9, 4, 3, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0153[6]     = {30, 16, 30, 52, 252, 12};
static const u8 BtlEnmMgr_Formation0761[6]     = {94, 4, 137, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0234[6]     = {2, 12, 2, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0233[6]     = {2, 16, 1, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0290[6]     = {65, 14, 2, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0727[6]     = {30, 4, 72, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0028[6]     = {55, 128, 120, 132, 124, 4};
static const u8 BtlEnmMgr_Formation0255[6]     = {3, 12, 3, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0052[6]     = {193, 14, 193, 22, 124, 4};
static const u8 BtlEnmMgr_Formation0734[6]     = {65, 25, 65, 33, 124, 132};
static const u8 BtlEnmMgr_Formation0736[6]     = {130, 16, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0036[6]     = {136, 144, 200, 180, 188, 8};
static const u8 BtlEnmMgr_Formation1033[6]     = {129, 18, 14, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0054[6]     = {1, 16, 1, 52, 124, 4};
static const u8 BtlEnmMgr_Formation0035[6]     = {72, 16, 72, 52, 188, 8};
static const u8 BtlEnmMgr_Formation0232[6]     = {1, 24, 1, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1122[6]     = {130, 16, 130, 52, 124, 4};
static const u8 BtlEnmMgr_Formation0032[6]     = {47, 128, 40, 132, 188, 8};
static const u8 BtlEnmMgr_Formation0299[6]     = {2, 12, 1, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0658[6]     = {30, 4, 137, 16, 124, 132};
static const u8 BtlEnmMgr_Formation1012[6]     = {72, 4, 141, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0307[6]     = {1, 16, 1, 52, 124, 4};
static const u8 BtlEnmMgr_Formation0034[6]     = {8, 16, 8, 52, 188, 8};
static const u8 BtlEnmMgr_Formation0219[6]     = {65, 6, 3, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0030[6]     = {55, 128, 58, 132, 124, 4};
static const u8 BtlEnmMgr_Formation0057[6]     = {193, 18, 193, 54, 124, 4};
static const u8 BtlEnmMgr_Formation0659[6]     = {30, 4, 72, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0031[6]     = {183, 128, 186, 132, 124, 4};
static const u8 BtlEnmMgr_Formation0642[6]     = {138, 0, 74, 8, 124, 132};
static const u8 BtlEnmMgr_Formation0214[6]     = {13, 4, 3, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0629[6]     = {15, 16, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1237[6]     = {139, 0, 1, 18, 124, 4};
static const u8 BtlEnmMgr_Formation0623[6]     = {30, 4, 14, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0631[6]     = {30, 4, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0317[6]     = {2, 16, 3, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0029[6]     = {57, 128, 122, 132, 124, 4};
static const u8 BtlEnmMgr_Formation0004[6]     = {2, 16, 2, 52, 188, 8};
static const u8 BtlEnmMgr_Formation1154[6]     = {94, 4, 80, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0481[6]     = {77, 24, 77, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0256[8]     = {9, 16, 65, 26, 65, 34, 124, 132};
static const u8 BtlEnmMgr_Formation0609[8]     = {201, 0, 201, 8, 79, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0770[8]     = {201, 4, 135, 24, 135, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0607[8]     = {158, 4, 80, 16, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0598[8]     = {137, 4, 65, 17, 80, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0600[8]     = {135, 0, 135, 8, 130, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0778[8]     = {138, 0, 135, 12, 135, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0593[8]     = {72, 4, 80, 16, 159, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1111[8]     = {30, 4, 76, 16, 14, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0288[8]     = {13, 12, 13, 20, 3, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0588[8]     = {72, 4, 129, 26, 129, 34, 124, 132};
static const u8 BtlEnmMgr_Formation1032[8]     = {66, 16, 129, 26, 129, 34, 124, 132};
static const u8 BtlEnmMgr_Formation0788[8]     = {30, 4, 137, 16, 159, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0589[8]     = {137, 4, 76, 12, 76, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0575[8]     = {71, 16, 66, 24, 66, 32, 188, 132};
static const u8 BtlEnmMgr_Formation1035[8]     = {10, 0, 129, 22, 14, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0313[8]     = {13, 16, 13, 24, 13, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0316[8]     = {2, 16, 2, 24, 2, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1036[8]     = {10, 0, 129, 22, 129, 34, 124, 132};
static const u8 BtlEnmMgr_Formation0617[8]     = {129, 12, 129, 22, 14, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1038[8]     = {30, 4, 129, 18, 129, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0566[8]     = {66, 4, 66, 16, 66, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0918[8]     = {139, 0, 201, 8, 193, 28, 124, 4};
static const u8 BtlEnmMgr_Formation0557[8]     = {10, 0, 8, 25, 31, 33, 188, 132};
static const u8 BtlEnmMgr_Formation1040[8]     = {15, 4, 159, 12, 159, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0361[8]     = {31, 13, 31, 21, 31, 29, 188, 132};
static const u8 BtlEnmMgr_Formation1159[8]     = {130, 0, 130, 8, 65, 17, 124, 132};
static const u8 BtlEnmMgr_Formation1044[8]     = {137, 4, 15, 16, 137, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0348[8]     = {31, 12, 31, 20, 13, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0812[8]     = {158, 0, 158, 8, 79, 16, 124, 132};
static const u8 BtlEnmMgr_Formation1045[8]     = {137, 0, 137, 8, 159, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0356[8]     = {9, 0, 9, 8, 95, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0543[8]     = {8, 1, 144, 16, 31, 29, 188, 132};
static const u8 BtlEnmMgr_Formation0907[8]     = {138, 4, 135, 12, 135, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0389[8]     = {66, 0, 66, 16, 66, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0544[8]     = {8, 4, 95, 24, 95, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0531[8]     = {16, 4, 8, 24, 8, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0532[8]     = {16, 4, 12, 24, 12, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0376[8]     = {73, 4, 31, 25, 31, 33, 188, 132};
static const u8 BtlEnmMgr_Formation1052[8]     = {135, 0, 135, 8, 130, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0380[8]     = {31, 12, 31, 20, 3, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0828[8]     = {158, 4, 201, 12, 201, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0545[8]     = {12, 4, 16, 16, 12, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0569[8]     = {31, 5, 31, 17, 31, 29, 188, 132};
static const u8 BtlEnmMgr_Formation0947[8]     = {74, 0, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0842[8]     = {30, 4, 15, 16, 159, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0832[8]     = {134, 4, 201, 20, 141, 32, 124, 4};
static const u8 BtlEnmMgr_Formation0392[8]     = {31, 12, 31, 20, 16, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0112[8]     = {72, 0, 72, 8, 15, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0114[8]     = {72, 16, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0513[8]     = {8, 4, 77, 24, 77, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0399[8]     = {66, 16, 16, 24, 16, 32, 188, 132};
static const u8 BtlEnmMgr_Formation1222[8]     = {193, 5, 1, 26, 1, 34, 124, 132};
static const u8 BtlEnmMgr_Formation0840[8]     = {137, 4, 15, 16, 159, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0149[8]     = {9, 17, 31, 49, 31, 57, 188, 8};
static const u8 BtlEnmMgr_Formation0499[8]     = {223, 12, 31, 20, 16, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0111[8]     = {74, 0, 137, 8, 141, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0899[8]     = {135, 0, 135, 8, 80, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0420[8]     = {8, 16, 13, 24, 13, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0422[8]     = {8, 12, 8, 20, 13, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0428[8]     = {66, 4, 95, 24, 95, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0436[8]     = {73, 4, 12, 16, 66, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0860[8]     = {158, 0, 158, 8, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1182[8]     = {72, 4, 15, 16, 129, 30, 124, 132};
static const u8 BtlEnmMgr_Formation0450[8]     = {73, 4, 16, 24, 16, 32, 188, 132};
static const u8 BtlEnmMgr_Formation1074[8]     = {69, 4, 76, 24, 76, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0471[8]     = {12, 4, 12, 16, 66, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0460[8]     = {77, 12, 77, 20, 144, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0461[8]     = {77, 16, 159, 24, 159, 32, 188, 132};
static const u8 BtlEnmMgr_Formation1071[8]     = {68, 0, 68, 8, 14, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0455[8]     = {73, 12, 77, 24, 77, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0458[8]     = {77, 16, 65, 26, 65, 34, 188, 132};
static const u8 BtlEnmMgr_Formation1273[8]     = {70, 4, 193, 24, 193, 32, 124, 4};
static const u8 BtlEnmMgr_Formation1076[8]     = {30, 4, 68, 24, 68, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0876[8]     = {94, 4, 141, 16, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0454[8]     = {73, 0, 73, 8, 77, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0473[8]     = {8, 4, 13, 16, 16, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0478[8]     = {95, 4, 95, 16, 16, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0482[8]     = {8, 16, 16, 24, 16, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0438[8]     = {66, 12, 66, 20, 95, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0127[8]     = {2, 12, 2, 20, 3, 28, 124, 4};
static const u8 BtlEnmMgr_Formation1080[8]     = {30, 4, 76, 12, 159, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0145[8]     = {8, 13, 8, 21, 144, 52, 188, 8};
static const u8 BtlEnmMgr_Formation0853[8]     = {94, 4, 80, 24, 80, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0497[8]     = {77, 12, 77, 20, 95, 28, 188, 132};
static const u8 BtlEnmMgr_Formation1082[8]     = {68, 12, 68, 20, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1179[8]     = {10, 0, 129, 10, 129, 18, 124, 132};
static const u8 BtlEnmMgr_Formation0125[8]     = {73, 145, 2, 60, 2, 68, 188, 4};
static const u8 BtlEnmMgr_Formation0504[8]     = {95, 0, 223, 8, 66, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0424[8]     = {8, 4, 8, 12, 8, 20, 188, 132};
static const u8 BtlEnmMgr_Formation0892[8]     = {137, 0, 72, 8, 159, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0136[8]     = {31, 4, 31, 24, 31, 32, 188, 8};
static const u8 BtlEnmMgr_Formation0489[8]     = {223, 4, 66, 12, 66, 20, 188, 132};
static const u8 BtlEnmMgr_Formation0488[8]     = {73, 4, 223, 16, 77, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0855[8]     = {201, 0, 201, 8, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1069[8]     = {68, 12, 68, 20, 129, 30, 124, 132};
static const u8 BtlEnmMgr_Formation0845[8]     = {72, 4, 15, 16, 80, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0113[8]     = {72, 0, 72, 8, 72, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0413[8]     = {12, 12, 12, 20, 66, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0109[8]     = {129, 6, 159, 16, 80, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0875[8]     = {141, 0, 141, 8, 65, 17, 124, 132};
static const u8 BtlEnmMgr_Formation1075[8]     = {30, 4, 76, 16, 68, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0148[8]     = {31, 13, 31, 21, 8, 53, 188, 8};
static const u8 BtlEnmMgr_Formation0468[8]     = {8, 4, 95, 24, 95, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0465[8]     = {8, 4, 8, 12, 8, 20, 188, 132};
static const u8 BtlEnmMgr_Formation1181[8]     = {30, 4, 15, 16, 1, 29, 124, 132};
static const u8 BtlEnmMgr_Formation1073[8]     = {15, 4, 68, 16, 68, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0416[8]     = {71, 16, 66, 24, 66, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0409[8]     = {12, 16, 12, 24, 12, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0407[8]     = {8, 4, 223, 16, 31, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0115[8]     = {137, 4, 15, 16, 72, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1070[8]     = {10, 0, 68, 16, 68, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0005[8]     = {193, 4, 2, 28, 193, 40, 124, 21};
static const u8 BtlEnmMgr_Formation0900[8]     = {135, 12, 135, 20, 130, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0418[8]     = {71, 16, 31, 25, 31, 33, 188, 132};
static const u8 BtlEnmMgr_Formation0398[8]     = {223, 12, 95, 20, 77, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0397[8]     = {95, 12, 223, 20, 16, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0530[8]     = {12, 4, 12, 16, 12, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0904[8]     = {94, 0, 94, 8, 74, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0394[8]     = {16, 16, 16, 24, 16, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0401[8]     = {73, 16, 129, 24, 129, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0391[8]     = {13, 16, 31, 24, 31, 32, 188, 132};
static const u8 BtlEnmMgr_Formation1184[8]     = {30, 4, 72, 16, 15, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0536[8]     = {73, 0, 73, 8, 66, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0696[8]     = {30, 4, 159, 16, 14, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0539[8]     = {10, 0, 129, 24, 129, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0540[8]     = {10, 0, 66, 20, 129, 28, 188, 132};
static const u8 BtlEnmMgr_Formation1230[8]     = {139, 0, 193, 24, 193, 32, 124, 4};
static const u8 BtlEnmMgr_Formation0393[8]     = {13, 12, 13, 20, 16, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0402[8]     = {9, 5, 95, 16, 129, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0542[8]     = {8, 5, 66, 24, 66, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0910[8]     = {158, 0, 158, 8, 74, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0830[8]     = {6, 4, 80, 20, 80, 32, 124, 4};
static const u8 BtlEnmMgr_Formation0378[8]     = {9, 5, 129, 24, 129, 32, 188, 132};
static const u8 BtlEnmMgr_Formation1185[8]     = {30, 4, 15, 16, 72, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1053[8]     = {94, 4, 135, 24, 135, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0549[8]     = {73, 0, 73, 8, 95, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0913[8]     = {138, 0, 201, 8, 201, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0837[8]     = {70, 4, 201, 16, 201, 24, 124, 4};
static const u8 BtlEnmMgr_Formation0371[8]     = {73, 16, 71, 24, 71, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0555[8]     = {9, 5, 9, 9, 10, 12, 188, 132};
static const u8 BtlEnmMgr_Formation0556[8]     = {10, 0, 31, 25, 31, 33, 188, 132};
static const u8 BtlEnmMgr_Formation0390[8]     = {13, 16, 13, 24, 13, 32, 188, 132};
static const u8 BtlEnmMgr_Formation1186[8]     = {74, 0, 72, 16, 14, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0827[8]     = {201, 4, 130, 12, 130, 20, 124, 132};
static const u8 BtlEnmMgr_Formation1049[8]     = {74, 4, 135, 12, 135, 20, 124, 132};
static const u8 BtlEnmMgr_Formation1248[8]     = {139, 0, 201, 8, 193, 28, 124, 4};
static const u8 BtlEnmMgr_Formation0368[8]     = {16, 4, 8, 16, 16, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0919[8]     = {69, 16, 76, 24, 76, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0920[8]     = {77, 12, 77, 20, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1051[8]     = {137, 0, 137, 8, 130, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0564[8]     = {8, 4, 66, 16, 66, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0369[8]     = {8, 12, 8, 20, 16, 28, 188, 132};
static const u8 BtlEnmMgr_Formation1090[8]     = {94, 4, 141, 12, 141, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0117[8]     = {72, 4, 137, 16, 80, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0567[8]     = {10, 4, 129, 24, 129, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0690[8]     = {10, 0, 129, 20, 14, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0104[8]     = {72, 4, 159, 16, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0358[8]     = {129, 24, 129, 32, 129, 60, 188, 4};
static const u8 BtlEnmMgr_Formation0923[8]     = {30, 0, 30, 8, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0354[8]     = {95, 16, 95, 24, 95, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0572[8]     = {12, 12, 12, 20, 66, 28, 188, 132};
static const u8 BtlEnmMgr_Formation1100[8]     = {138, 0, 65, 9, 65, 21, 124, 132};
static const u8 BtlEnmMgr_Formation1188[8]     = {74, 0, 30, 8, 30, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0370[8]     = {16, 4, 71, 24, 71, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0386[8]     = {8, 4, 95, 12, 95, 20, 188, 132};
static const u8 BtlEnmMgr_Formation0576[8]     = {13, 12, 13, 20, 77, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0815[8]     = {76, 12, 76, 20, 80, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0577[8]     = {129, 24, 129, 32, 129, 60, 188, 4};
static const u8 BtlEnmMgr_Formation1189[8]     = {94, 4, 15, 16, 72, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0347[8]     = {13, 12, 13, 16, 13, 20, 188, 132};
static const u8 BtlEnmMgr_Formation0584[8]     = {76, 0, 76, 8, 69, 16, 124, 132};
static const u8 BtlEnmMgr_Formation1103[8]     = {158, 0, 158, 8, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0328[8]     = {223, 12, 223, 20, 31, 28, 188, 132};
static const u8 BtlEnmMgr_Formation1233[8]     = {201, 0, 201, 8, 1, 18, 124, 132};
static const u8 BtlEnmMgr_Formation0346[8]     = {8, 5, 31, 13, 31, 21, 188, 132};
static const u8 BtlEnmMgr_Formation0799[8]     = {94, 4, 72, 16, 80, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0349[8]     = {16, 4, 13, 24, 13, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0355[8]     = {73, 4, 95, 24, 95, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0340[8]     = {66, 12, 66, 20, 144, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0339[8]     = {66, 16, 66, 24, 66, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0343[8]     = {10, 0, 66, 20, 66, 28, 188, 132};
static const u8 BtlEnmMgr_Formation1106[8]     = {129, 6, 76, 24, 76, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0936[8]     = {74, 0, 158, 8, 158, 20, 124, 132};
static const u8 BtlEnmMgr_Formation1043[8]     = {30, 4, 15, 16, 1, 29, 124, 132};
static const u8 BtlEnmMgr_Formation0806[8]     = {158, 0, 158, 8, 201, 16, 124, 132};
static const u8 BtlEnmMgr_Formation1107[8]     = {69, 4, 76, 16, 129, 30, 124, 132};
static const u8 BtlEnmMgr_Formation0336[8]     = {8, 4, 73, 16, 66, 28, 188, 132};
static const u8 BtlEnmMgr_Formation1108[8]     = {76, 4, 76, 24, 76, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0334[8]     = {8, 4, 73, 16, 16, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0807[8]     = {201, 0, 201, 8, 79, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0345[8]     = {66, 12, 129, 20, 131, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0941[8]     = {134, 4, 2, 8, 65, 33, 124, 4};
static const u8 BtlEnmMgr_Formation0608[8]     = {158, 4, 135, 12, 135, 20, 124, 132};
static const u8 BtlEnmMgr_Formation1109[8]     = {69, 4, 76, 24, 76, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1193[8]     = {80, 4, 65, 13, 65, 21, 124, 132};
static const u8 BtlEnmMgr_Formation0611[8]     = {134, 4, 65, 9, 65, 21, 124, 4};
static const u8 BtlEnmMgr_Formation1110[8]     = {30, 4, 76, 12, 76, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0331[8]     = {223, 12, 223, 20, 16, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0327[8]     = {9, 0, 9, 8, 31, 16, 188, 132};
static const u8 BtlEnmMgr_Formation0803[8]     = {201, 4, 130, 24, 130, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0324[8]     = {1, 16, 1, 24, 1, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1194[8]     = {72, 4, 130, 12, 130, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0325[8]     = {1, 12, 1, 20, 3, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0330[8]     = {8, 4, 31, 24, 31, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0804[8]     = {65, 13, 65, 21, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0949[8]     = {141, 4, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0950[8]     = {30, 4, 72, 12, 137, 20, 124, 132};
static const u8 BtlEnmMgr_Formation1113[8]     = {73, 4, 76, 24, 76, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1236[8]     = {193, 4, 79, 16, 1, 30, 124, 132};
static const u8 BtlEnmMgr_Formation0628[8]     = {30, 4, 159, 16, 14, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1195[8]     = {94, 4, 80, 12, 80, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0321[8]     = {4, 12, 4, 20, 3, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0797[8]     = {80, 4, 65, 13, 65, 21, 124, 132};
static const u8 BtlEnmMgr_Formation0098[8]     = {72, 0, 72, 8, 159, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0319[8]     = {4, 0, 4, 8, 2, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0635[8]     = {130, 16, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0636[8]     = {15, 12, 15, 20, 65, 29, 124, 132};
static const u8 BtlEnmMgr_Formation1266[8]     = {1, 6, 1, 18, 1, 30, 124, 132};
static const u8 BtlEnmMgr_Formation1037[8]     = {15, 4, 129, 26, 129, 34, 124, 132};
static const u8 BtlEnmMgr_Formation0805[8]     = {158, 4, 141, 24, 141, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0357[8]     = {13, 12, 13, 20, 77, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0421[8]     = {31, 16, 13, 24, 13, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0638[8]     = {94, 4, 80, 16, 159, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0639[8]     = {94, 4, 72, 12, 137, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0076[8]     = {31, 4, 31, 24, 31, 32, 124, 4};
static const u8 BtlEnmMgr_Formation0959[8]     = {201, 4, 72, 12, 72, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0309[8]     = {4, 12, 4, 20, 1, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0077[8]     = {1, 25, 1, 33, 1, 53, 124, 4};
static const u8 BtlEnmMgr_Formation0647[8]     = {201, 0, 201, 8, 74, 16, 124, 132};
static const u8 BtlEnmMgr_Formation1198[8]     = {74, 0, 74, 8, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0078[8]     = {3, 16, 2, 48, 2, 56, 124, 4};
static const u8 BtlEnmMgr_Formation0964[8]     = {158, 4, 201, 8, 74, 12, 124, 132};
static const u8 BtlEnmMgr_Formation0652[8]     = {139, 0, 193, 16, 193, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1120[8]     = {74, 0, 137, 8, 80, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0654[8]     = {137, 4, 159, 16, 129, 30, 124, 132};
static const u8 BtlEnmMgr_Formation1199[8]     = {138, 0, 72, 16, 80, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0069[8]     = {16, 16, 223, 36, 223, 44, 124, 4};
static const u8 BtlEnmMgr_Formation0068[8]     = {31, 12, 31, 20, 31, 52, 124, 4};
static const u8 BtlEnmMgr_Formation1201[8]     = {74, 0, 158, 8, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0301[8]     = {1, 16, 1, 24, 1, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0047[8]     = {78, 8, 14, 16, 78, 24, 252, 140};
static const u8 BtlEnmMgr_Formation0050[8]     = {1, 24, 1, 32, 1, 52, 124, 4};
static const u8 BtlEnmMgr_Formation1123[8]     = {65, 1, 65, 9, 80, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0665[8]     = {137, 0, 72, 8, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0668[8]     = {135, 0, 135, 8, 65, 29, 124, 132};
static const u8 BtlEnmMgr_Formation0787[8]     = {72, 4, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0789[8]     = {30, 0, 30, 8, 129, 18, 124, 132};
static const u8 BtlEnmMgr_Formation0062[8]     = {1, 0, 1, 8, 2, 16, 124, 4};
static const u8 BtlEnmMgr_Formation0672[8]     = {141, 12, 141, 20, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0063[8]     = {2, 20, 1, 32, 3, 64, 124, 4};
static const u8 BtlEnmMgr_Formation1215[8]     = {134, 4, 129, 21, 129, 29, 124, 4};
static const u8 BtlEnmMgr_Formation0074[8]     = {8, 0, 13, 20, 16, 64, 124, 4};
static const u8 BtlEnmMgr_Formation0061[8]     = {1, 25, 1, 33, 1, 53, 124, 4};
static const u8 BtlEnmMgr_Formation0979[8]     = {138, 4, 65, 21, 130, 24, 124, 132};
static const u8 BtlEnmMgr_Formation0980[8]     = {158, 4, 141, 16, 159, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0060[8]     = {31, 4, 31, 24, 31, 32, 124, 4};
static const u8 BtlEnmMgr_Formation0272[8]     = {1, 12, 1, 20, 3, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0099[8]     = {72, 4, 141, 16, 72, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0270[8]     = {9, 4, 13, 12, 13, 20, 124, 132};
static const u8 BtlEnmMgr_Formation1213[8]     = {6, 4, 129, 21, 129, 29, 124, 4};
static const u8 BtlEnmMgr_Formation0108[8]     = {72, 0, 137, 8, 74, 12, 124, 132};
static const u8 BtlEnmMgr_Formation0269[8]     = {65, 6, 13, 16, 13, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0274[8]     = {65, 6, 65, 16, 65, 30, 124, 132};
static const u8 BtlEnmMgr_Formation0694[8]     = {159, 12, 159, 20, 14, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0769[8]     = {74, 0, 94, 8, 137, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0265[8]     = {9, 4, 65, 26, 65, 34, 124, 132};
static const u8 BtlEnmMgr_Formation0698[8]     = {72, 0, 72, 8, 159, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0123[8]     = {1, 12, 1, 20, 2, 28, 124, 4};
static const u8 BtlEnmMgr_Formation0124[8]     = {2, 12, 2, 16, 2, 20, 124, 4};
static const u8 BtlEnmMgr_Formation0768[8]     = {94, 0, 94, 8, 141, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0266[8]     = {9, 12, 9, 20, 9, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0785[8]     = {15, 4, 1, 17, 14, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0701[8]     = {74, 0, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0989[8]     = {72, 4, 15, 16, 80, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0990[8]     = {72, 4, 159, 16, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0131[8]     = {9, 12, 9, 20, 3, 28, 124, 4};
static const u8 BtlEnmMgr_Formation0704[8]     = {130, 12, 130, 16, 130, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0258[8]     = {9, 0, 9, 8, 2, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0261[8]     = {9, 12, 9, 20, 13, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0695[8]     = {30, 4, 15, 16, 1, 29, 124, 132};
static const u8 BtlEnmMgr_Formation1205[8]     = {79, 4, 80, 16, 130, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0263[8]     = {9, 4, 2, 12, 2, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0706[8]     = {94, 0, 94, 8, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0139[8]     = {16, 12, 16, 20, 16, 28, 252, 12};
static const u8 BtlEnmMgr_Formation1130[8]     = {134, 0, 201, 8, 201, 16, 124, 4};
static const u8 BtlEnmMgr_Formation0689[8]     = {129, 14, 129, 22, 14, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0709[8]     = {137, 0, 137, 8, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0687[8]     = {129, 12, 129, 20, 14, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0710[8]     = {138, 0, 65, 21, 65, 33, 124, 132};
static const u8 BtlEnmMgr_Formation0981[8]     = {158, 4, 80, 16, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0712[8]     = {158, 4, 201, 12, 201, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0245[8]     = {13, 16, 65, 26, 65, 34, 124, 132};
static const u8 BtlEnmMgr_Formation0151[8]     = {1, 25, 1, 33, 129, 54, 252, 12};
static const u8 BtlEnmMgr_Formation1206[8]     = {138, 0, 80, 16, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0156[8]     = {158, 0, 158, 8, 158, 16, 188, 8};
static const u8 BtlEnmMgr_Formation0765[8]     = {80, 12, 141, 20, 130, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1207[8]     = {158, 0, 158, 8, 79, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0660[8]     = {80, 16, 129, 26, 129, 34, 124, 132};
static const u8 BtlEnmMgr_Formation0722[8]     = {159, 0, 159, 8, 14, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0723[8]     = {72, 4, 129, 26, 129, 34, 124, 132};
static const u8 BtlEnmMgr_Formation1000[8]     = {138, 0, 130, 16, 130, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1153[8]     = {30, 4, 72, 12, 137, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0726[8]     = {30, 0, 30, 8, 15, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0671[8]     = {201, 4, 135, 24, 135, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0670[8]     = {94, 4, 137, 16, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0669[8]     = {94, 4, 137, 12, 137, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0728[8]     = {15, 4, 80, 16, 80, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0729[8]     = {72, 4, 159, 16, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0730[8]     = {30, 4, 72, 12, 72, 20, 124, 132};
static const u8 BtlEnmMgr_Formation1003[8]     = {72, 12, 79, 16, 72, 20, 124, 132};
static const u8 BtlEnmMgr_Formation1005[8]     = {138, 0, 72, 12, 72, 20, 124, 132};
static const u8 BtlEnmMgr_Formation1141[8]     = {68, 12, 68, 20, 14, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1007[8]     = {158, 4, 79, 16, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0738[8]     = {94, 4, 80, 12, 80, 20, 124, 132};
static const u8 BtlEnmMgr_Formation1238[8]     = {79, 4, 1, 26, 1, 34, 124, 132};
static const u8 BtlEnmMgr_Formation0739[8]     = {201, 16, 141, 24, 141, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0740[8]     = {80, 12, 80, 20, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0657[8]     = {72, 4, 159, 12, 159, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0210[8]     = {65, 18, 2, 24, 2, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0212[8]     = {7, 4, 7, 12, 7, 20, 124, 132};
static const u8 BtlEnmMgr_Formation1011[8]     = {72, 0, 72, 8, 159, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0217[8]     = {2, 4, 65, 18, 2, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0218[8]     = {1, 12, 1, 20, 65, 30, 124, 132};
static const u8 BtlEnmMgr_Formation0225[8]     = {7, 12, 7, 16, 7, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0650[8]     = {158, 0, 158, 8, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0649[8]     = {201, 0, 201, 8, 138, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0209[8]     = {2, 12, 2, 20, 3, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1145[8]     = {30, 4, 68, 16, 76, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0753[8]     = {137, 16, 129, 26, 129, 34, 124, 132};
static const u8 BtlEnmMgr_Formation0754[8]     = {76, 0, 76, 8, 159, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0207[8]     = {2, 24, 65, 30, 2, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0755[8]     = {137, 4, 15, 16, 1, 29, 124, 132};
static const u8 BtlEnmMgr_Formation1211[8]     = {129, 5, 129, 13, 129, 21, 124, 132};
static const u8 BtlEnmMgr_Formation0756[8]     = {137, 16, 76, 24, 76, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0009[8]     = {34, 128, 199, 24, 199, 32, 252, 12};
static const u8 BtlEnmMgr_Formation0757[8]     = {30, 4, 76, 16, 159, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0239[8]     = {65, 14, 65, 22, 1, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1117[8]     = {72, 0, 72, 8, 137, 16, 124, 132};
static const u8 BtlEnmMgr_Formation0758[8]     = {30, 0, 30, 8, 159, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0241[8]     = {65, 14, 65, 22, 3, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1147[8]     = {137, 4, 68, 24, 68, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0002[8]     = {193, 4, 2, 28, 193, 40, 124, 21};
static const u8 BtlEnmMgr_Formation1115[8]     = {30, 4, 72, 16, 76, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0246[8]     = {65, 18, 13, 24, 13, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0118[8]     = {15, 16, 80, 24, 80, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1212[8]     = {129, 5, 79, 16, 129, 29, 124, 132};
static const u8 BtlEnmMgr_Formation0250[8]     = {9, 4, 3, 12, 3, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0627[8]     = {30, 4, 159, 16, 129, 30, 124, 132};
static const u8 BtlEnmMgr_Formation0626[8]     = {159, 16, 129, 26, 129, 34, 124, 132};
static const u8 BtlEnmMgr_Formation0251[8]     = {7, 12, 7, 20, 3, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0624[8]     = {30, 4, 129, 26, 129, 34, 124, 132};
static const u8 BtlEnmMgr_Formation1148[8]     = {72, 4, 95, 24, 68, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0622[8]     = {129, 10, 1, 17, 129, 30, 124, 132};
static const u8 BtlEnmMgr_Formation0621[8]     = {10, 4, 129, 26, 129, 34, 124, 132};
static const u8 BtlEnmMgr_Formation0746[8]     = {201, 0, 201, 8, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0254[10]    = {9, 0, 9, 4, 9, 8, 3, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0766[10]    = {76, 0, 76, 8, 65, 17, 31, 29, 124, 132};
static const u8 BtlEnmMgr_Formation0767[10]    = {65, 5, 159, 16, 80, 24, 80, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0259[10]    = {2, 16, 2, 24, 3, 28, 2, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0260[10]    = {9, 4, 65, 16, 65, 26, 65, 34, 124, 132};
static const u8 BtlEnmMgr_Formation1022[10]    = {158, 4, 141, 16, 135, 24, 135, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0262[10]    = {65, 2, 65, 10, 13, 16, 65, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1023[10]    = {158, 4, 201, 12, 201, 20, 159, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1024[10]    = {135, 4, 135, 12, 135, 20, 79, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0267[10]    = {65, 0, 65, 8, 9, 16, 65, 30, 124, 132};
static const u8 BtlEnmMgr_Formation0268[10]    = {9, 0, 9, 4, 9, 8, 3, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0772[10]    = {135, 0, 135, 8, 130, 24, 130, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1150[10]    = {30, 4, 137, 16, 68, 24, 68, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0773[10]    = {201, 4, 130, 16, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0774[10]    = {158, 4, 135, 12, 135, 20, 135, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1245[10]    = {201, 4, 80, 12, 80, 20, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0775[10]    = {158, 4, 201, 16, 135, 24, 135, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0275[10]    = {65, 0, 65, 8, 65, 26, 65, 34, 124, 132};
static const u8 BtlEnmMgr_Formation0276[10]    = {7, 0, 7, 8, 65, 18, 65, 30, 124, 132};
static const u8 BtlEnmMgr_Formation0776[10]    = {135, 4, 79, 16, 135, 24, 135, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0277[10]    = {7, 12, 1, 16, 7, 20, 3, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1027[10]    = {65, 1, 65, 9, 79, 16, 130, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0281[10]    = {1, 0, 1, 8, 65, 18, 1, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0282[10]    = {1, 0, 65, 6, 1, 8, 3, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0779[10]    = {130, 0, 130, 8, 79, 16, 65, 29, 124, 132};
static const u8 BtlEnmMgr_Formation1214[10]    = {129, 1, 129, 9, 79, 16, 129, 29, 124, 132};
static const u8 BtlEnmMgr_Formation0286[10]    = {7, 4, 65, 14, 65, 22, 3, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0287[10]    = {65, 2, 65, 10, 13, 16, 3, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0783[10]    = {135, 0, 135, 8, 79, 16, 135, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0291[10]    = {2, 4, 2, 12, 2, 20, 2, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0292[10]    = {2, 0, 2, 4, 2, 8, 3, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1030[10]    = {193, 0, 193, 8, 1, 18, 193, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0294[10]    = {7, 0, 7, 8, 65, 18, 9, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0786[10]    = {137, 4, 159, 16, 129, 26, 129, 34, 124, 132};
static const u8 BtlEnmMgr_Formation0296[10]    = {9, 4, 7, 12, 7, 20, 13, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1031[10]    = {201, 4, 80, 16, 193, 24, 193, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0297[10]    = {7, 4, 13, 16, 9, 24, 9, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0302[10]    = {7, 0, 7, 8, 7, 16, 65, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0303[10]    = {9, 0, 9, 8, 65, 18, 65, 30, 124, 132};
static const u8 BtlEnmMgr_Formation0304[10]    = {9, 4, 7, 12, 7, 20, 9, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0791[10]    = {137, 4, 72, 16, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1034[10]    = {129, 24, 129, 34, 129, 62, 129, 68, 124, 4};
static const u8 BtlEnmMgr_Formation0311[10]    = {65, 4, 13, 16, 65, 26, 65, 34, 124, 132};
static const u8 BtlEnmMgr_Formation0312[10]    = {65, 6, 13, 12, 13, 20, 65, 30, 124, 132};
static const u8 BtlEnmMgr_Formation0794[10]    = {80, 4, 77, 12, 77, 20, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1216[10]    = {65, 1, 129, 9, 65, 25, 129, 33, 124, 132};
static const u8 BtlEnmMgr_Formation0796[10]    = {77, 0, 77, 8, 141, 16, 65, 29, 124, 132};
static const u8 BtlEnmMgr_Formation1246[10]    = {80, 0, 80, 8, 1, 18, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0318[10]    = {4, 12, 4, 20, 1, 24, 1, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0320[10]    = {2, 4, 4, 12, 4, 20, 2, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0798[10]    = {159, 4, 130, 12, 130, 20, 159, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0800[10]    = {94, 0, 141, 8, 141, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1157[10]    = {76, 0, 76, 4, 76, 8, 130, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0801[10]    = {80, 0, 80, 8, 141, 16, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0802[10]    = {72, 4, 141, 12, 141, 20, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0329[10]    = {8, 4, 7, 16, 7, 24, 7, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0332[10]    = {12, 12, 12, 20, 31, 24, 31, 32, 188, 132};
static const u8 BtlEnmMgr_Formation1158[10]    = {65, 17, 159, 24, 159, 28, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1247[10]    = {201, 4, 193, 16, 193, 24, 193, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0333[10]    = {8, 0, 8, 8, 12, 24, 12, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0335[10]    = {12, 12, 12, 20, 95, 24, 95, 32, 188, 132};
static const u8 BtlEnmMgr_Formation1041[10]    = {129, 2, 129, 10, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0338[10]    = {73, 4, 12, 16, 66, 24, 66, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0808[10]    = {80, 0, 80, 8, 79, 16, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1042[10]    = {30, 4, 1, 13, 1, 21, 14, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0809[10]    = {201, 4, 80, 16, 130, 24, 130, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0344[10]    = {66, 0, 66, 8, 129, 24, 129, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0810[10]    = {141, 4, 79, 16, 65, 25, 65, 33, 124, 132};
static const u8 BtlEnmMgr_Formation0811[10]    = {158, 4, 201, 16, 141, 24, 141, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1160[10]    = {94, 4, 76, 12, 76, 20, 80, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1218[10]    = {158, 4, 79, 16, 129, 25, 129, 33, 124, 132};
static const u8 BtlEnmMgr_Formation0813[10]    = {201, 0, 201, 8, 201, 36, 201, 44, 124, 4};
static const u8 BtlEnmMgr_Formation0351[10]    = {13, 4, 13, 12, 13, 20, 16, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0353[10]    = {31, 4, 31, 16, 16, 24, 16, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0816[10]    = {133, 4, 77, 12, 77, 20, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0818[10]    = {80, 12, 80, 20, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1219[10]    = {158, 0, 158, 8, 129, 25, 129, 33, 124, 132};
static const u8 BtlEnmMgr_Formation0819[10]    = {76, 4, 130, 12, 130, 20, 76, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0363[10]    = {9, 5, 66, 12, 66, 20, 131, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0364[10]    = {7, 12, 7, 20, 31, 24, 31, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0820[10]    = {141, 4, 159, 12, 159, 20, 130, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1048[10]    = {137, 4, 135, 12, 135, 20, 135, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0365[10]    = {8, 4, 7, 12, 7, 20, 31, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0367[10]    = {7, 0, 7, 8, 223, 16, 16, 28, 188, 132};
static const u8 BtlEnmMgr_Formation1262[10]    = {1, 6, 193, 12, 193, 20, 193, 28, 124, 4};
static const u8 BtlEnmMgr_Formation1050[10]    = {159, 0, 159, 8, 135, 16, 130, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0824[10]    = {201, 4, 159, 16, 141, 24, 141, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1163[10]    = {201, 0, 201, 8, 80, 24, 80, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1269[10]    = {78, 0, 78, 8, 78, 24, 78, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0373[10]    = {8, 4, 71, 12, 71, 20, 16, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0374[10]    = {73, 4, 95, 12, 95, 20, 129, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0375[10]    = {71, 0, 71, 8, 71, 16, 129, 28, 188, 132};
static const u8 BtlEnmMgr_Formation1164[10]    = {201, 4, 130, 16, 130, 24, 130, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0377[10]    = {71, 12, 71, 16, 71, 20, 144, 28, 188, 132};
static const u8 BtlEnmMgr_Formation1220[10]    = {193, 0, 193, 8, 129, 25, 129, 33, 124, 132};
static const u8 BtlEnmMgr_Formation0829[10]    = {158, 4, 159, 16, 159, 24, 141, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0384[10]    = {8, 4, 223, 12, 223, 20, 31, 28, 188, 132};
static const u8 BtlEnmMgr_Formation1165[10]    = {65, 5, 65, 13, 65, 21, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0385[10]    = {8, 4, 8, 16, 31, 24, 31, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0387[10]    = {223, 0, 223, 8, 95, 24, 95, 32, 188, 132};
static const u8 BtlEnmMgr_Formation1054[10]    = {94, 0, 94, 8, 135, 16, 159, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0834[10]    = {158, 0, 158, 8, 201, 16, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0835[10]    = {158, 4, 80, 16, 80, 24, 80, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0396[10]    = {31, 0, 95, 8, 95, 24, 31, 32, 188, 132};
static const u8 BtlEnmMgr_Formation1166[10]    = {158, 4, 201, 16, 80, 24, 80, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1221[10]    = {1, 6, 193, 12, 193, 20, 1, 30, 124, 132};
static const u8 BtlEnmMgr_Formation0838[10]    = {137, 0, 129, 10, 129, 26, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0839[10]    = {15, 4, 1, 13, 1, 21, 14, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1167[10]    = {158, 4, 72, 12, 72, 20, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0841[10]    = {159, 4, 129, 18, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0408[10]    = {223, 12, 223, 20, 31, 24, 31, 32, 188, 132};
static const u8 BtlEnmMgr_Formation1059[10]    = {158, 4, 201, 16, 135, 24, 135, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0843[10]    = {30, 4, 159, 16, 129, 26, 129, 34, 124, 132};
static const u8 BtlEnmMgr_Formation0411[10]    = {12, 4, 12, 12, 12, 20, 12, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0412[10]    = {95, 4, 12, 16, 31, 24, 31, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0844[10]    = {72, 0, 137, 8, 159, 16, 159, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1060[10]    = {158, 0, 158, 8, 135, 24, 135, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1249[10]    = {139, 4, 193, 16, 193, 24, 193, 32, 124, 4};
static const u8 BtlEnmMgr_Formation0414[10]    = {12, 4, 66, 16, 95, 24, 95, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0415[10]    = {71, 0, 71, 8, 71, 16, 66, 28, 188, 132};
static const u8 BtlEnmMgr_Formation1169[10]    = {201, 4, 201, 16, 80, 24, 80, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0847[10]    = {30, 0, 30, 8, 137, 12, 137, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0848[10]    = {72, 0, 72, 8, 80, 20, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1062[10]    = {79, 4, 135, 12, 201, 16, 135, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0423[10]    = {13, 4, 13, 16, 31, 24, 31, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0850[10]    = {137, 0, 137, 8, 130, 16, 159, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0851[10]    = {73, 4, 72, 12, 72, 20, 65, 29, 124, 132};
static const u8 BtlEnmMgr_Formation0427[10]    = {73, 4, 223, 16, 31, 24, 31, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0852[10]    = {65, 5, 141, 16, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1064[10]    = {135, 4, 135, 16, 130, 24, 65, 33, 124, 132};
static const u8 BtlEnmMgr_Formation0430[10]    = {31, 0, 31, 8, 12, 16, 16, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0431[10]    = {12, 4, 8, 12, 8, 20, 16, 28, 188, 132};
static const u8 BtlEnmMgr_Formation1065[10]    = {158, 0, 158, 8, 79, 20, 80, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0434[10]    = {95, 0, 223, 8, 12, 16, 16, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0435[10]    = {73, 4, 95, 16, 12, 24, 12, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0856[10]    = {201, 4, 80, 12, 80, 20, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0437[10]    = {12, 0, 73, 8, 66, 24, 66, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0440[10]    = {31, 1, 95, 8, 95, 24, 31, 33, 188, 132};
static const u8 BtlEnmMgr_Formation1224[10]    = {135, 0, 135, 8, 79, 16, 135, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0441[10]    = {73, 4, 144, 16, 66, 28, 16, 64, 188, 4};
static const u8 BtlEnmMgr_Formation1172[10]    = {158, 4, 201, 16, 80, 24, 80, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1250[10]    = {201, 0, 201, 8, 1, 26, 1, 34, 124, 132};
static const u8 BtlEnmMgr_Formation0444[10]    = {31, 4, 223, 12, 223, 20, 3, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0445[10]    = {31, 12, 13, 16, 31, 20, 31, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0862[10]    = {80, 0, 80, 8, 201, 16, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0448[10]    = {12, 0, 12, 8, 16, 24, 16, 32, 188, 132};
static const u8 BtlEnmMgr_Formation1173[10]    = {158, 0, 158, 8, 201, 24, 201, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0451[10]    = {73, 4, 95, 12, 95, 20, 77, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0452[10]    = {95, 0, 223, 8, 12, 16, 66, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0865[10]    = {158, 4, 201, 16, 80, 24, 80, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0456[10]    = {13, 0, 13, 8, 13, 16, 77, 28, 188, 4};
static const u8 BtlEnmMgr_Formation0866[10]    = {158, 0, 158, 8, 80, 16, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0867[10]    = {80, 0, 80, 8, 80, 16, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0868[10]    = {80, 4, 193, 12, 193, 20, 80, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1225[10]    = {135, 0, 135, 8, 1, 18, 193, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1270[10]    = {193, 4, 193, 12, 193, 20, 193, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0463[10]    = {7, 0, 7, 8, 7, 16, 16, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0464[10]    = {8, 4, 7, 12, 7, 20, 16, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0466[10]    = {8, 0, 8, 8, 12, 24, 12, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0467[10]    = {8, 4, 12, 16, 12, 24, 12, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0469[10]    = {95, 0, 223, 8, 12, 24, 12, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0873[10]    = {65, 5, 133, 16, 76, 24, 76, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1251[10]    = {80, 0, 80, 8, 80, 16, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0472[10]    = {8, 4, 13, 16, 31, 24, 31, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0474[10]    = {8, 4, 31, 16, 13, 24, 13, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0475[10]    = {223, 0, 223, 8, 31, 16, 16, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0453[10]    = {12, 0, 12, 4, 12, 8, 66, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0477[10]    = {8, 4, 13, 12, 13, 20, 16, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0479[10]    = {8, 4, 95, 16, 13, 24, 13, 32, 188, 132};
static const u8 BtlEnmMgr_Formation1077[10]    = {159, 0, 159, 8, 68, 24, 68, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0449[10]    = {73, 4, 12, 16, 95, 24, 95, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0879[10]    = {201, 4, 135, 12, 135, 20, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0483[10]    = {8, 4, 8, 12, 31, 20, 16, 28, 188, 132};
static const u8 BtlEnmMgr_Formation1078[10]    = {159, 4, 76, 16, 68, 24, 68, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0485[10]    = {13, 4, 16, 16, 16, 24, 16, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0486[10]    = {223, 4, 73, 16, 13, 24, 13, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0487[10]    = {73, 4, 13, 16, 95, 24, 95, 32, 188, 132};
static const u8 BtlEnmMgr_Formation1079[10]    = {30, 4, 68, 12, 68, 20, 159, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0883[10]    = {158, 4, 201, 16, 141, 24, 141, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1252[10]    = {80, 4, 193, 12, 193, 20, 80, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0858[10]    = {201, 4, 65, 17, 65, 25, 65, 33, 124, 132};
static const u8 BtlEnmMgr_Formation0493[10]    = {8, 4, 16, 12, 16, 20, 16, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0494[10]    = {223, 0, 223, 8, 16, 16, 31, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0495[10]    = {8, 4, 73, 16, 31, 24, 95, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0496[10]    = {95, 0, 95, 8, 73, 16, 77, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0498[10]    = {8, 4, 223, 12, 223, 20, 31, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0433[10]    = {12, 0, 12, 8, 12, 24, 12, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0501[10]    = {8, 4, 223, 16, 31, 24, 31, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0502[10]    = {223, 0, 223, 8, 31, 16, 95, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0503[10]    = {223, 0, 223, 8, 95, 16, 16, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0429[10]    = {73, 4, 223, 16, 66, 24, 66, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0890[10]    = {193, 4, 193, 12, 193, 20, 1, 30, 124, 132};
static const u8 BtlEnmMgr_Formation0013[10]    = {38, 132, 42, 12, 42, 32, 42, 48, 252, 12};
static const u8 BtlEnmMgr_Formation0891[10]    = {193, 0, 193, 8, 193, 24, 193, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0425[10]    = {13, 0, 13, 8, 8, 12, 8, 20, 188, 132};
static const u8 BtlEnmMgr_Formation0506[10]    = {8, 4, 31, 16, 31, 24, 31, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0508[10]    = {8, 4, 13, 16, 16, 24, 16, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0510[10]    = {8, 4, 95, 16, 31, 24, 31, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0894[10]    = {80, 4, 137, 16, 76, 24, 76, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0512[10]    = {95, 0, 95, 8, 223, 16, 77, 28, 188, 132};
static const u8 BtlEnmMgr_Formation1253[10]    = {1, 6, 193, 16, 80, 24, 80, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0897[10]    = {94, 4, 76, 16, 159, 24, 76, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0417[10]    = {71, 0, 71, 8, 71, 16, 131, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0518[10]    = {7, 0, 7, 8, 7, 16, 71, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0519[10]    = {71, 0, 71, 8, 7, 24, 7, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0520[10]    = {71, 0, 71, 8, 71, 16, 66, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0898[10]    = {69, 4, 159, 16, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0522[10]    = {12, 4, 12, 16, 31, 24, 31, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0523[10]    = {12, 4, 68, 16, 95, 24, 95, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0410[10]    = {223, 0, 223, 8, 12, 16, 31, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0524[10]    = {13, 4, 12, 12, 12, 20, 12, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0525[10]    = {95, 0, 95, 8, 95, 24, 95, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0526[10]    = {223, 0, 223, 8, 95, 24, 95, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0406[10]    = {7, 4, 31, 16, 7, 24, 7, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0405[10]    = {7, 0, 7, 8, 7, 24, 7, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0901[10]    = {135, 0, 135, 8, 65, 17, 80, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0527[10]    = {12, 4, 223, 12, 223, 20, 31, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0902[10]    = {135, 12, 135, 20, 65, 25, 130, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1183[10]    = {15, 4, 1, 13, 1, 21, 14, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0529[10]    = {95, 0, 95, 8, 223, 16, 77, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0903[10]    = {94, 4, 135, 12, 135, 20, 135, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0533[10]    = {8, 4, 12, 16, 12, 24, 12, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0534[10]    = {12, 4, 12, 16, 95, 24, 95, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0905[10]    = {201, 4, 135, 16, 135, 24, 135, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0535[10]    = {73, 4, 12, 16, 12, 24, 12, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0906[10]    = {135, 0, 135, 8, 135, 24, 135, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0537[10]    = {73, 4, 12, 16, 66, 24, 66, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0538[10]    = {66, 0, 66, 8, 66, 24, 66, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0908[10]    = {65, 1, 65, 9, 130, 24, 130, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1092[10]    = {74, 0, 159, 12, 159, 20, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0909[10]    = {158, 4, 201, 16, 135, 24, 135, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0546[10]    = {8, 12, 8, 20, 95, 24, 95, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0911[10]    = {135, 4, 79, 16, 135, 24, 135, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0547[10]    = {223, 0, 223, 8, 95, 24, 95, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0548[10]    = {73, 4, 95, 16, 223, 24, 223, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0550[10]    = {73, 4, 223, 12, 223, 20, 66, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0552[10]    = {73, 4, 73, 16, 66, 24, 66, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0382[10]    = {8, 4, 31, 12, 31, 20, 3, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0381[10]    = {31, 0, 31, 8, 31, 24, 31, 32, 188, 132};
static const u8 BtlEnmMgr_Formation1231[10]    = {193, 0, 193, 8, 1, 18, 193, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0553[10]    = {129, 4, 73, 16, 129, 24, 129, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0554[10]    = {73, 4, 73, 8, 10, 12, 66, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0915[10]    = {158, 4, 79, 16, 135, 24, 135, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1096[10]    = {158, 4, 141, 24, 141, 28, 141, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0558[10]    = {8, 4, 223, 12, 223, 20, 31, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0917[10]    = {201, 4, 193, 16, 193, 24, 193, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0559[10]    = {223, 4, 8, 12, 8, 20, 8, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0372[10]    = {71, 0, 71, 8, 73, 16, 71, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0560[10]    = {8, 4, 16, 12, 16, 20, 16, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0561[10]    = {8, 4, 31, 12, 31, 20, 16, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0562[10]    = {8, 4, 223, 12, 95, 20, 31, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0563[10]    = {223, 0, 223, 8, 8, 24, 8, 32, 188, 132};
static const u8 BtlEnmMgr_Formation1254[10]    = {193, 4, 193, 12, 193, 20, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0565[10]    = {95, 0, 223, 8, 66, 24, 66, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0568[10]    = {10, 0, 66, 8, 129, 24, 129, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0922[10]    = {76, 0, 76, 8, 72, 16, 80, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1099[10]    = {79, 4, 141, 12, 141, 20, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0362[10]    = {129, 0, 129, 8, 144, 16, 66, 28, 188, 132};
static const u8 BtlEnmMgr_Formation1232[10]    = {201, 4, 80, 16, 193, 24, 193, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0573[10]    = {12, 4, 66, 16, 95, 24, 95, 32, 188, 132};
static const u8 BtlEnmMgr_Formation1162[10]    = {72, 0, 72, 8, 201, 16, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0574[10]    = {71, 0, 71, 8, 71, 16, 66, 28, 188, 132};
static const u8 BtlEnmMgr_Formation1101[10]    = {79, 4, 65, 17, 65, 25, 65, 33, 124, 132};
static const u8 BtlEnmMgr_Formation0927[10]    = {159, 0, 159, 8, 133, 16, 65, 29, 124, 132};
static const u8 BtlEnmMgr_Formation0928[10]    = {76, 0, 76, 8, 65, 25, 65, 33, 124, 132};
static const u8 BtlEnmMgr_Formation0581[10]    = {129, 0, 129, 4, 129, 8, 129, 30, 124, 132};
static const u8 BtlEnmMgr_Formation0929[10]    = {76, 0, 76, 8, 141, 16, 130, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0586[10]    = {30, 4, 129, 24, 129, 28, 129, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1190[10]    = {72, 0, 72, 4, 72, 8, 80, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0587[10]    = {30, 4, 129, 12, 129, 20, 129, 30, 124, 132};
static const u8 BtlEnmMgr_Formation0590[10]    = {30, 4, 1, 13, 1, 21, 14, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0933[10]    = {133, 4, 141, 24, 141, 28, 141, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0591[10]    = {30, 4, 1, 17, 129, 26, 129, 34, 124, 132};
static const u8 BtlEnmMgr_Formation1105[10]    = {193, 0, 193, 8, 193, 24, 193, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0595[10]    = {94, 4, 15, 16, 76, 24, 76, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0597[10]    = {72, 0, 72, 8, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0937[10]    = {158, 0, 158, 8, 80, 24, 80, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0601[10]    = {94, 4, 72, 12, 72, 20, 159, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0341[10]    = {223, 0, 223, 8, 31, 16, 31, 29, 188, 132};
static const u8 BtlEnmMgr_Formation0602[10]    = {94, 0, 30, 8, 141, 24, 141, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0603[10]    = {72, 0, 72, 8, 80, 16, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0604[10]    = {201, 4, 80, 12, 80, 20, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0337[10]    = {73, 4, 223, 16, 95, 24, 95, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0606[10]    = {65, 1, 65, 9, 130, 24, 130, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0614[10]    = {158, 0, 158, 8, 201, 24, 201, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0616[10]    = {1, 6, 193, 16, 193, 24, 193, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0946[10]    = {76, 0, 76, 8, 76, 16, 69, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0618[10]    = {66, 4, 129, 12, 129, 20, 129, 30, 124, 132};
static const u8 BtlEnmMgr_Formation0620[10]    = {66, 4, 66, 12, 129, 22, 14, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0948[10]    = {72, 4, 76, 12, 76, 20, 159, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1112[10]    = {69, 4, 76, 16, 76, 24, 76, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0951[10]    = {94, 4, 159, 12, 159, 20, 159, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1114[10]    = {30, 4, 137, 16, 1, 25, 1, 33, 124, 132};
static const u8 BtlEnmMgr_Formation0326[10]    = {8, 4, 65, 14, 65, 22, 65, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0630[10]    = {159, 4, 129, 14, 129, 22, 159, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0953[10]    = {76, 4, 159, 12, 159, 20, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0632[10]    = {94, 4, 1, 17, 129, 26, 129, 34, 124, 132};
static const u8 BtlEnmMgr_Formation0954[10]    = {65, 5, 72, 12, 72, 20, 159, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0633[10]    = {77, 0, 77, 8, 77, 16, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0956[10]    = {72, 4, 76, 12, 76, 20, 65, 29, 124, 132};
static const u8 BtlEnmMgr_Formation1196[10]    = {94, 0, 94, 8, 72, 16, 72, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0640[10]    = {201, 4, 141, 12, 141, 20, 80, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0958[10]    = {94, 4, 159, 12, 159, 20, 80, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1257[10]    = {193, 0, 193, 8, 193, 24, 193, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0643[10]    = {130, 4, 65, 13, 65, 21, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0644[10]    = {158, 4, 72, 12, 72, 20, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0645[10]    = {158, 4, 201, 16, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0961[10]    = {138, 0, 201, 8, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1119[10]    = {30, 4, 72, 28, 30, 40, 72, 64, 124, 4};
static const u8 BtlEnmMgr_Formation0648[10]    = {65, 5, 65, 13, 65, 21, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0963[10]    = {158, 4, 201, 16, 72, 24, 72, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0651[10]    = {158, 0, 158, 8, 201, 16, 80, 28, 124, 4};
static const u8 BtlEnmMgr_Formation1267[10]    = {193, 4, 78, 16, 78, 24, 78, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0653[10]    = {193, 4, 79, 16, 193, 24, 193, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0655[10]    = {137, 4, 129, 18, 129, 24, 129, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0071[10]    = {8, 4, 13, 28, 223, 48, 223, 56, 124, 4};
static const u8 BtlEnmMgr_Formation0967[10]    = {138, 0, 130, 8, 130, 16, 130, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0661[10]    = {137, 4, 159, 12, 159, 20, 129, 30, 124, 132};
static const u8 BtlEnmMgr_Formation1272[10]    = {1, 6, 193, 16, 193, 24, 193, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1274[10]    = {1, 2, 1, 10, 193, 24, 193, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0971[10]    = {133, 4, 193, 16, 193, 24, 193, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0972[10]    = {79, 4, 193, 12, 193, 20, 193, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1124[10]    = {65, 5, 137, 12, 72, 20, 65, 29, 124, 132};
static const u8 BtlEnmMgr_Formation1125[10]    = {94, 0, 94, 8, 80, 24, 80, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0070[10]    = {8, 8, 13, 28, 8, 44, 13, 64, 124, 4};
static const u8 BtlEnmMgr_Formation0674[10]    = {80, 4, 130, 16, 65, 25, 65, 33, 124, 132};
static const u8 BtlEnmMgr_Formation1126[10]    = {94, 4, 80, 28, 94, 40, 72, 52, 124, 4};
static const u8 BtlEnmMgr_Formation0675[10]    = {158, 4, 201, 16, 135, 24, 135, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0676[10]    = {158, 0, 158, 8, 137, 12, 72, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0976[10]    = {201, 12, 141, 20, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0677[10]    = {135, 4, 135, 12, 135, 20, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0678[10]    = {201, 4, 135, 12, 135, 20, 135, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1127[10]    = {201, 4, 135, 12, 135, 20, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0680[10]    = {201, 4, 65, 17, 65, 25, 65, 33, 124, 132};
static const u8 BtlEnmMgr_Formation0285[10]    = {7, 4, 65, 18, 3, 24, 3, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0978[10]    = {65, 5, 65, 17, 80, 24, 80, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0681[10]    = {158, 4, 135, 12, 135, 20, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0682[10]    = {158, 4, 201, 16, 135, 24, 135, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1128[10]    = {72, 4, 201, 16, 80, 24, 80, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1239[10]    = {133, 4, 193, 16, 193, 24, 193, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0686[10]    = {10, 0, 66, 20, 66, 28, 66, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0100[10]    = {72, 0, 72, 8, 72, 16, 159, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1129[10]    = {201, 4, 130, 12, 130, 20, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0103[10]    = {129, 2, 129, 10, 159, 16, 14, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0106[10]    = {129, 2, 129, 10, 72, 16, 14, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0107[10]    = {72, 4, 141, 12, 141, 20, 80, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1203[10]    = {79, 4, 80, 16, 80, 24, 80, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0110[10]    = {72, 4, 159, 12, 159, 20, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0271[10]    = {1, 0, 1, 8, 1, 24, 1, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1131[10]    = {158, 4, 80, 12, 80, 20, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0116[10]    = {72, 4, 72, 12, 72, 20, 80, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0986[10]    = {158, 4, 201, 16, 141, 24, 141, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1240[10]    = {79, 4, 193, 12, 193, 20, 193, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0697[10]    = {15, 4, 159, 12, 159, 20, 14, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0987[10]    = {158, 4, 201, 12, 201, 20, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0699[10]    = {30, 4, 72, 12, 72, 20, 159, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0700[10]    = {94, 4, 1, 13, 1, 21, 14, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0988[10]    = {129, 2, 129, 10, 159, 16, 14, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1204[10]    = {79, 4, 80, 12, 80, 20, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1258[10]    = {1, 6, 193, 12, 193, 20, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0702[10]    = {159, 0, 159, 8, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0130[10]    = {65, 18, 65, 28, 65, 54, 65, 60, 252, 12};
static const u8 BtlEnmMgr_Formation0257[10]    = {65, 6, 2, 12, 2, 20, 3, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0134[10]    = {34, 128, 7, 16, 7, 24, 7, 32, 252, 12};
static const u8 BtlEnmMgr_Formation0707[10]    = {94, 4, 159, 16, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0708[10]    = {72, 4, 201, 16, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0253[10]    = {7, 0, 7, 8, 9, 16, 7, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0992[10]    = {65, 5, 79, 16, 65, 25, 65, 33, 124, 132};
static const u8 BtlEnmMgr_Formation1135[10]    = {138, 0, 135, 8, 135, 20, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0146[10]    = {31, 13, 31, 21, 31, 49, 31, 57, 188, 8};
static const u8 BtlEnmMgr_Formation0711[10]    = {130, 0, 130, 8, 137, 16, 130, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0994[10]    = {133, 4, 141, 12, 141, 20, 159, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0995[10]    = {74, 0, 141, 20, 159, 28, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0714[10]    = {201, 4, 80, 12, 80, 20, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0715[10]    = {80, 4, 201, 12, 201, 20, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0155[10]    = {158, 4, 135, 12, 135, 20, 135, 28, 252, 12};
static const u8 BtlEnmMgr_Formation1259[10]    = {201, 0, 201, 8, 80, 16, 80, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0718[10]    = {158, 0, 158, 8, 80, 24, 141, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0719[10]    = {158, 0, 158, 8, 80, 16, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0720[10]    = {201, 0, 201, 8, 80, 16, 80, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0721[10]    = {201, 4, 193, 12, 193, 20, 80, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0999[10]    = {130, 12, 130, 20, 65, 49, 65, 57, 124, 4};
static const u8 BtlEnmMgr_Formation0724[10]    = {129, 2, 129, 10, 159, 16, 14, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0725[10]    = {72, 4, 15, 16, 129, 26, 129, 34, 124, 132};
static const u8 BtlEnmMgr_Formation1002[10]    = {158, 0, 158, 8, 141, 12, 141, 20, 124, 132};
static const u8 BtlEnmMgr_Formation1140[10]    = {80, 4, 135, 12, 135, 20, 193, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1208[10]    = {158, 0, 158, 8, 80, 16, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1006[10]    = {79, 4, 130, 16, 130, 24, 130, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1243[10]    = {80, 0, 80, 8, 80, 16, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1142[10]    = {68, 0, 68, 8, 68, 24, 68, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0742[10]    = {80, 4, 65, 13, 65, 21, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1009[10]    = {159, 4, 76, 16, 68, 24, 68, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0743[10]    = {158, 4, 80, 12, 80, 20, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0211[10]    = {2, 0, 2, 12, 9, 16, 2, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0213[10]    = {7, 4, 9, 16, 7, 24, 7, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0216[10]    = {1, 24, 1, 32, 1, 60, 1, 68, 124, 4};
static const u8 BtlEnmMgr_Formation1260[10]    = {201, 4, 193, 12, 193, 20, 80, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0747[10]    = {201, 4, 79, 16, 130, 24, 130, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0220[10]    = {65, 2, 65, 10, 2, 12, 2, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0748[10]    = {65, 1, 65, 9, 79, 16, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0222[10]    = {65, 14, 2, 16, 65, 22, 3, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0224[10]    = {13, 16, 65, 26, 65, 28, 65, 34, 124, 132};
static const u8 BtlEnmMgr_Formation0226[10]    = {7, 0, 7, 8, 65, 18, 9, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0751[10]    = {193, 4, 78, 16, 78, 24, 78, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0227[10]    = {7, 4, 7, 16, 9, 24, 9, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0229[10]    = {9, 4, 65, 14, 65, 22, 9, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1015[10]    = {72, 0, 72, 8, 201, 16, 159, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1146[10]    = {30, 4, 68, 16, 68, 24, 68, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0237[10]    = {65, 18, 3, 28, 65, 54, 3, 64, 124, 4};
static const u8 BtlEnmMgr_Formation0238[10]    = {65, 6, 13, 12, 65, 22, 3, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0240[10]    = {2, 0, 2, 8, 65, 18, 2, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1017[10]    = {201, 4, 135, 16, 135, 24, 135, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0242[10]    = {2, 16, 65, 26, 65, 28, 65, 34, 124, 132};
static const u8 BtlEnmMgr_Formation0759[10]    = {137, 4, 15, 16, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0243[10]    = {65, 2, 65, 10, 65, 24, 65, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0244[10]    = {65, 18, 65, 26, 3, 28, 65, 34, 124, 132};
static const u8 BtlEnmMgr_Formation0247[10]    = {65, 6, 2, 16, 2, 24, 2, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0248[10]    = {9, 16, 2, 24, 2, 28, 2, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1019[10]    = {65, 5, 201, 16, 130, 24, 130, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0249[10]    = {9, 4, 65, 14, 65, 22, 3, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1020[10]    = {201, 4, 65, 13, 65, 21, 130, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0252[10]    = {9, 4, 7, 12, 7, 20, 9, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0764[10]    = {72, 4, 137, 16, 76, 24, 76, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1244[10]    = {80, 4, 193, 12, 193, 20, 80, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1149[12]    = {30, 4, 68, 12, 68, 20, 68, 24, 68, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0771[12]    = {72, 0, 72, 8, 135, 12, 135, 20, 135, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1151[12]    = {137, 0, 137, 8, 68, 16, 68, 24, 68, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0278[12]    = {7, 0, 7, 8, 7, 16, 65, 26, 65, 34, 124, 132};
static const u8 BtlEnmMgr_Formation0777[12]    = {135, 4, 201, 12, 135, 16, 201, 20, 135, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0279[12]    = {7, 0, 7, 8, 65, 12, 65, 20, 3, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0284[12]    = {65, 0, 65, 8, 65, 18, 65, 24, 65, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0780[12]    = {158, 0, 158, 8, 135, 16, 80, 24, 80, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1152[12]    = {76, 0, 76, 8, 80, 16, 68, 24, 68, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0781[12]    = {158, 4, 135, 12, 135, 20, 135, 24, 135, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0782[12]    = {135, 0, 135, 4, 135, 8, 193, 24, 193, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0293[12]    = {65, 2, 65, 10, 2, 16, 2, 24, 2, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0295[12]    = {7, 0, 7, 8, 9, 16, 65, 24, 65, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1261[12]    = {201, 0, 201, 8, 193, 16, 193, 24, 193, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0305[12]    = {7, 0, 7, 8, 7, 12, 7, 20, 7, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0792[12]    = {30, 0, 30, 8, 159, 24, 159, 28, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0310[12]    = {4, 0, 4, 8, 65, 16, 65, 26, 65, 34, 124, 132};
static const u8 BtlEnmMgr_Formation1217[12]    = {129, 1, 65, 9, 79, 16, 129, 25, 65, 33, 124, 132};
static const u8 BtlEnmMgr_Formation0352[12]    = {223, 0, 223, 8, 13, 16, 13, 24, 13, 32, 188, 132};
static const u8 BtlEnmMgr_Formation1046[12]    = {30, 0, 30, 8, 137, 16, 1, 25, 1, 33, 124, 132};
static const u8 BtlEnmMgr_Formation1161[12]    = {94, 0, 94, 8, 159, 16, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0817[12]    = {76, 0, 76, 8, 133, 16, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0359[12]    = {13, 0, 13, 4, 13, 8, 77, 16, 66, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0360[12]    = {129, 0, 129, 8, 66, 12, 66, 20, 129, 28, 188, 132};
static const u8 BtlEnmMgr_Formation1047[12]    = {30, 0, 30, 8, 15, 16, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0821[12]    = {130, 4, 159, 12, 76, 16, 159, 20, 130, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0822[12]    = {94, 4, 76, 12, 76, 20, 76, 24, 76, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0823[12]    = {94, 0, 94, 8, 76, 12, 76, 20, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0383[12]    = {223, 0, 223, 8, 31, 16, 31, 24, 31, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0833[12]    = {201, 0, 80, 8, 130, 16, 130, 24, 130, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1055[12]    = {135, 0, 135, 8, 135, 16, 135, 24, 135, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0395[12]    = {223, 4, 31, 12, 16, 16, 31, 20, 16, 28, 188, 132};
static const u8 BtlEnmMgr_Formation1056[12]    = {201, 0, 201, 8, 135, 16, 135, 24, 135, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1058[12]    = {135, 0, 135, 8, 65, 17, 130, 24, 130, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1061[12]    = {201, 4, 135, 12, 80, 16, 135, 20, 135, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0849[12]    = {77, 0, 77, 8, 141, 16, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1063[12]    = {201, 4, 135, 12, 135, 20, 65, 25, 65, 33, 124, 132};
static const u8 BtlEnmMgr_Formation1170[12]    = {65, 1, 65, 9, 201, 16, 130, 24, 130, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1223[12]    = {135, 0, 135, 4, 135, 8, 193, 24, 193, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0854[12]    = {94, 0, 30, 4, 30, 8, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1171[12]    = {201, 0, 201, 8, 65, 13, 130, 16, 65, 21, 124, 132};
static const u8 BtlEnmMgr_Formation0439[12]    = {223, 0, 223, 8, 95, 16, 95, 24, 95, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0442[12]    = {223, 0, 223, 8, 9, 17, 95, 24, 95, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0859[12]    = {158, 4, 77, 12, 77, 16, 77, 20, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0447[12]    = {223, 0, 31, 4, 223, 8, 16, 24, 16, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0863[12]    = {201, 0, 201, 8, 65, 17, 130, 24, 130, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0864[12]    = {130, 0, 130, 8, 65, 13, 65, 21, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0459[12]    = {13, 0, 13, 4, 13, 8, 77, 16, 131, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0462[12]    = {7, 0, 7, 8, 7, 16, 7, 24, 7, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0870[12]    = {141, 4, 76, 12, 76, 20, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0871[12]    = {77, 0, 77, 8, 77, 12, 77, 20, 141, 28, 124, 4};
static const u8 BtlEnmMgr_Formation0872[12]    = {133, 4, 77, 12, 77, 16, 77, 20, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1226[12]    = {135, 0, 135, 8, 1, 18, 135, 24, 135, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0470[12]    = {223, 0, 223, 8, 12, 16, 95, 24, 95, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0874[12]    = {77, 0, 77, 4, 77, 8, 141, 16, 130, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0476[12]    = {223, 0, 223, 8, 8, 16, 31, 24, 31, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0877[12]    = {94, 0, 94, 8, 77, 12, 77, 20, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0878[12]    = {133, 4, 77, 12, 77, 16, 77, 20, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0484[12]    = {8, 0, 8, 8, 16, 16, 31, 24, 31, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0881[12]    = {141, 0, 141, 8, 130, 12, 130, 20, 65, 29, 124, 132};
static const u8 BtlEnmMgr_Formation0882[12]    = {158, 0, 158, 8, 141, 24, 141, 28, 141, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0490[12]    = {31, 0, 223, 4, 31, 8, 13, 16, 8, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0491[12]    = {8, 4, 16, 16, 31, 24, 31, 28, 31, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0492[12]    = {13, 0, 13, 8, 8, 16, 31, 24, 31, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0884[12]    = {201, 0, 201, 8, 80, 16, 141, 24, 141, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0885[12]    = {141, 0, 135, 4, 141, 8, 201, 16, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0886[12]    = {135, 12, 135, 16, 135, 20, 130, 24, 130, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1081[12]    = {69, 4, 76, 12, 76, 20, 76, 24, 76, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0887[12]    = {65, 5, 135, 12, 141, 16, 135, 20, 65, 29, 124, 132};
static const u8 BtlEnmMgr_Formation0500[12]    = {223, 0, 223, 8, 13, 16, 16, 24, 16, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0888[12]    = {158, 4, 135, 12, 201, 16, 135, 20, 135, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0889[12]    = {158, 0, 158, 8, 135, 16, 80, 24, 80, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1083[12]    = {30, 0, 30, 8, 15, 16, 68, 24, 68, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0505[12]    = {223, 0, 95, 8, 95, 16, 66, 24, 66, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0507[12]    = {223, 0, 223, 8, 16, 16, 31, 24, 31, 32, 188, 132};
static const u8 BtlEnmMgr_Formation1084[12]    = {94, 4, 68, 12, 68, 20, 68, 24, 68, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0509[12]    = {8, 4, 31, 12, 31, 16, 31, 20, 16, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0893[12]    = {76, 0, 76, 8, 69, 16, 76, 24, 76, 32, 124, 132};
const u8        BtlEnmMgr_Formation0511[12]    = {95, 0, 95, 8, 223, 16, 13, 24, 13, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0514[12]    = {7, 0, 7, 8, 7, 16, 31, 24, 31, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0515[12]    = {31, 0, 223, 8, 9, 16, 7, 24, 7, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0896[12]    = {30, 0, 30, 8, 76, 16, 76, 24, 76, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1265[12]    = {193, 0, 193, 8, 193, 16, 193, 24, 193, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0517[12]    = {7, 0, 7, 8, 223, 16, 31, 24, 31, 32, 188, 132};
static const u8 BtlEnmMgr_Formation1087[12]    = {76, 0, 76, 8, 65, 17, 76, 24, 76, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0521[12]    = {71, 4, 71, 12, 71, 20, 66, 24, 66, 32, 188, 132};
static const u8 BtlEnmMgr_Formation1088[12]    = {77, 0, 77, 4, 77, 8, 141, 16, 65, 29, 124, 132};
static const u8 BtlEnmMgr_Formation0528[12]    = {13, 0, 13, 8, 223, 12, 95, 20, 77, 28, 188, 132};
static const u8 BtlEnmMgr_Formation1091[12]    = {94, 0, 94, 8, 76, 12, 76, 20, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0912[12]    = {201, 4, 135, 12, 135, 16, 135, 20, 80, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0551[12]    = {73, 0, 73, 8, 73, 16, 95, 24, 95, 32, 188, 132};
static const u8 BtlEnmMgr_Formation0914[12]    = {201, 0, 201, 8, 65, 17, 65, 25, 65, 33, 124, 132};
static const u8 BtlEnmMgr_Formation0916[12]    = {158, 0, 158, 8, 201, 16, 135, 24, 135, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1097[12]    = {158, 0, 158, 8, 159, 12, 159, 20, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0924[12]    = {30, 0, 30, 8, 72, 16, 76, 24, 76, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0925[12]    = {76, 0, 76, 8, 133, 16, 76, 24, 76, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0926[12]    = {77, 0, 77, 8, 76, 12, 76, 20, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0578[12]    = {13, 0, 13, 4, 13, 8, 77, 16, 66, 28, 188, 132};
static const u8 BtlEnmMgr_Formation0579[12]    = {129, 0, 129, 8, 66, 12, 66, 20, 129, 28, 188, 132};
static const u8 BtlEnmMgr_Formation1102[12]    = {158, 0, 158, 8, 141, 12, 141, 20, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0930[12]    = {94, 4, 76, 12, 76, 20, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0931[12]    = {94, 4, 80, 16, 76, 24, 76, 28, 76, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0932[12]    = {74, 0, 77, 8, 77, 16, 77, 20, 141, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0592[12]    = {76, 0, 76, 8, 137, 16, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0594[12]    = {30, 0, 30, 8, 137, 16, 1, 25, 1, 33, 124, 132};
static const u8 BtlEnmMgr_Formation0938[12]    = {80, 4, 80, 12, 80, 20, 141, 24, 141, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0940[12]    = {141, 0, 141, 8, 65, 17, 65, 25, 65, 33, 124, 132};
static const u8 BtlEnmMgr_Formation1234[12]    = {201, 4, 80, 12, 80, 20, 193, 24, 193, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0942[12]    = {158, 4, 80, 12, 80, 20, 141, 24, 141, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0943[12]    = {158, 0, 158, 8, 80, 16, 80, 24, 141, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0612[12]    = {130, 0, 130, 8, 130, 16, 65, 25, 65, 33, 124, 132};
static const u8 BtlEnmMgr_Formation1116[12]    = {76, 0, 76, 8, 69, 16, 76, 24, 76, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1256[12]    = {193, 0, 193, 8, 1, 18, 193, 24, 193, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0957[12]    = {94, 4, 159, 12, 159, 20, 72, 24, 72, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1197[12]    = {72, 0, 72, 8, 80, 12, 80, 20, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0641[12]    = {137, 0, 137, 8, 159, 12, 159, 20, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0960[12]    = {72, 0, 72, 8, 141, 16, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0646[12]    = {201, 0, 201, 8, 80, 16, 141, 24, 141, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0965[12]    = {133, 4, 141, 12, 141, 20, 141, 24, 141, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0966[12]    = {135, 0, 135, 8, 201, 16, 80, 24, 80, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0043[12]    = {13, 12, 77, 16, 13, 20, 13, 24, 13, 32, 124, 21};
static const u8 BtlEnmMgr_Formation0044[12]    = {77, 12, 141, 16, 77, 20, 77, 24, 77, 32, 124, 21};
static const u8 BtlEnmMgr_Formation0968[12]    = {65, 1, 130, 8, 138, 16, 130, 24, 65, 33, 124, 132};
static const u8 BtlEnmMgr_Formation0969[12]    = {158, 4, 135, 12, 135, 20, 141, 24, 141, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0663[12]    = {94, 0, 30, 8, 1, 17, 1, 25, 1, 33, 124, 132};
static const u8 BtlEnmMgr_Formation0970[12]    = {158, 0, 158, 8, 201, 16, 135, 24, 135, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0973[12]    = {137, 0, 137, 8, 80, 16, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0974[12]    = {72, 0, 72, 8, 141, 12, 141, 20, 80, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0072[12]    = {223, 0, 31, 8, 31, 40, 31, 48, 223, 56, 124, 4};
static const u8 BtlEnmMgr_Formation0975[12]    = {133, 4, 159, 12, 159, 20, 141, 24, 141, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0977[12]    = {159, 0, 159, 8, 141, 16, 130, 24, 130, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0683[12]    = {135, 0, 135, 8, 135, 12, 135, 20, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1202[12]    = {72, 0, 158, 4, 72, 8, 159, 12, 159, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0685[12]    = {66, 0, 66, 8, 66, 16, 66, 24, 66, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0982[12]    = {201, 4, 141, 12, 80, 20, 80, 24, 141, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0983[12]    = {201, 0, 201, 8, 80, 16, 141, 24, 141, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0985[12]    = {130, 0, 65, 9, 201, 16, 65, 25, 130, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1132[12]    = {201, 0, 158, 4, 201, 8, 135, 24, 135, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0129[12]    = {5, 132, 1, 12, 1, 20, 65, 28, 65, 54, 252, 12};
static const u8 BtlEnmMgr_Formation1133[12]    = {135, 0, 135, 8, 201, 16, 80, 24, 80, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1134[12]    = {135, 0, 201, 4, 135, 8, 80, 12, 80, 20, 124, 132};
static const u8 BtlEnmMgr_Formation0141[12]    = {12, 12, 12, 20, 16, 28, 12, 52, 8, 64, 252, 12};
static const u8 BtlEnmMgr_Formation0713[12]    = {158, 4, 137, 12, 72, 20, 137, 24, 72, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1136[12]    = {135, 0, 135, 8, 130, 24, 78, 28, 130, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0716[12]    = {130, 0, 130, 8, 130, 16, 130, 24, 130, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1241[12]    = {193, 0, 193, 8, 133, 16, 193, 24, 193, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0997[12]    = {72, 4, 141, 12, 159, 16, 141, 20, 159, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1137[12]    = {158, 0, 158, 8, 135, 12, 135, 20, 80, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1138[12]    = {158, 4, 135, 12, 135, 16, 135, 20, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1242[12]    = {1, 6, 193, 12, 193, 20, 141, 24, 141, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1001[12]    = {158, 4, 72, 12, 72, 16, 72, 20, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1139[12]    = {135, 0, 135, 8, 201, 16, 193, 24, 193, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0731[12]    = {30, 0, 30, 8, 15, 16, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0733[12]    = {159, 0, 159, 8, 133, 16, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0737[12]    = {30, 0, 94, 4, 30, 8, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1008[12]    = {158, 0, 158, 8, 141, 24, 141, 28, 141, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0208[12]    = {1, 0, 1, 8, 65, 18, 1, 24, 1, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0744[12]    = {158, 4, 159, 12, 159, 20, 141, 24, 141, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1010[12]    = {69, 4, 76, 12, 76, 20, 76, 24, 76, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0215[12]    = {65, 0, 65, 8, 13, 16, 65, 26, 65, 34, 124, 132};
static const u8 BtlEnmMgr_Formation1144[12]    = {68, 0, 68, 8, 68, 16, 68, 24, 68, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1210[12]    = {193, 0, 193, 8, 1, 18, 193, 24, 193, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0221[12]    = {65, 2, 65, 10, 2, 16, 65, 24, 65, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0749[12]    = {158, 4, 141, 12, 80, 20, 80, 24, 141, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0750[12]    = {158, 0, 158, 8, 141, 12, 141, 20, 78, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0228[12]    = {9, 4, 7, 12, 7, 20, 65, 24, 65, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1014[12]    = {193, 4, 133, 16, 193, 28, 193, 40, 193, 64, 124, 132};
static const u8 BtlEnmMgr_Formation0230[12]    = {65, 0, 65, 8, 7, 12, 7, 20, 65, 30, 124, 132};
static const u8 BtlEnmMgr_Formation0235[12]    = {2, 0, 2, 8, 2, 16, 2, 24, 2, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0236[12]    = {2, 0, 2, 8, 2, 16, 65, 26, 65, 34, 124, 132};
static const u8 BtlEnmMgr_Formation1016[12]    = {72, 4, 135, 12, 135, 20, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0760[12]    = {76, 0, 76, 8, 76, 16, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1018[12]    = {201, 0, 201, 8, 135, 12, 135, 20, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0762[12]    = {30, 0, 76, 8, 76, 12, 129, 26, 129, 34, 124, 132};
static const u8 BtlEnmMgr_Formation0763[12]    = {76, 0, 76, 8, 159, 16, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1025[14]    = {135, 0, 135, 4, 135, 8, 201, 16, 141, 24, 141, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1026[14]    = {130, 0, 65, 9, 135, 12, 135, 20, 65, 25, 130, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1028[14]    = {158, 0, 158, 8, 201, 16, 135, 24, 135, 28, 135, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1029[14]    = {158, 0, 158, 8, 135, 12, 135, 16, 135, 20, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1156[14]    = {76, 0, 76, 8, 72, 12, 137, 20, 76, 24, 76, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0825[14]    = {72, 0, 72, 8, 80, 12, 80, 20, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1067[14]    = {135, 0, 135, 8, 135, 12, 135, 20, 135, 24, 135, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1068[14]    = {135, 0, 135, 8, 193, 12, 193, 20, 135, 24, 135, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0457[14]    = {13, 0, 13, 4, 13, 8, 13, 12, 13, 20, 77, 28, 188, 4};
static const u8 BtlEnmMgr_Formation0869[14]    = {77, 0, 77, 8, 133, 16, 159, 24, 141, 28, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0880[14]    = {77, 0, 77, 4, 77, 8, 141, 16, 130, 24, 130, 32, 124, 132};
static const u8 BtlEnmMgr_Formation1085[14]    = {77, 0, 77, 8, 159, 12, 133, 16, 159, 20, 141, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0516[14]    = {7, 0, 7, 8, 7, 12, 7, 20, 7, 24, 7, 32, 188, 132};
static const u8 BtlEnmMgr_Formation1086[14]    = {77, 0, 76, 4, 77, 8, 141, 16, 159, 24, 159, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0952[14]    = {159, 0, 159, 8, 76, 12, 76, 16, 76, 20, 133, 28, 124, 132};
static const u8 BtlEnmMgr_Formation1121[14]    = {76, 0, 76, 8, 76, 12, 133, 16, 76, 20, 76, 28, 124, 132};
static const u8 BtlEnmMgr_Formation0133[14]    = {9, 4, 2, 12, 2, 20, 65, 48, 2, 52, 65, 56, 188, 8};
static const u8 BtlEnmMgr_Formation0717[14]    = {130, 0, 130, 8, 130, 12, 130, 20, 130, 24, 130, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0190[14]    = {1, 2, 29, 4, 1, 10, 193, 24, 1, 30, 193, 32, 124, 132};
static const u8 BtlEnmMgr_Formation0154[16]    = {30, 4, 68, 16, 68, 24, 68, 32, 68, 52, 68, 60, 68, 68, 252, 12};
static const u8 BtlEnmMgr_Formation0150[18]    = {223, 0, 223, 8, 95, 16, 31, 24, 31, 32, 223, 52, 95, 60, 95, 68, 124, 4};
static const u8 BtlEnmMgr_MainSpawnPoints[144] = {
    0, 16,  250, 255, 0, 32,  254, 255, 0, 192, 249, 255, 0, 0, 0, 0, 0, 112, 249, 255, 0, 224, 1, 0,
    0, 80,  251, 255, 0, 112, 254, 255, 0, 0,   251, 255, 0, 0, 0, 0, 0, 176, 250, 255, 0, 144, 1, 0,
    0, 144, 252, 255, 0, 32,  254, 255, 0, 64,  252, 255, 0, 0, 0, 0, 0, 240, 251, 255, 0, 224, 1, 0,
    0, 240, 5,   0,   0, 32,  254, 255, 0, 64,  6,   0,   0, 0, 0, 0, 0, 144, 6,   0,   0, 224, 1, 0,
    0, 176, 4,   0,   0, 112, 254, 255, 0, 0,   5,   0,   0, 0, 0, 0, 0, 80,  5,   0,   0, 144, 1, 0,
    0, 112, 3,   0,   0, 32,  254, 255, 0, 192, 3,   0,   0, 0, 0, 0, 0, 16,  4,   0,   0, 224, 1, 0};
static const u8 BtlEnmMgr_SubSpawnPoints[144] = {
    0, 16,  250, 255, 0, 192, 254, 255, 0, 192, 249, 255, 0, 0, 0, 0, 0, 112, 249, 255, 0, 64, 1, 0,
    0, 80,  251, 255, 0, 0,   255, 255, 0, 0,   251, 255, 0, 0, 0, 0, 0, 176, 250, 255, 0, 0,  1, 0,
    0, 144, 252, 255, 0, 192, 254, 255, 0, 64,  252, 255, 0, 0, 0, 0, 0, 240, 251, 255, 0, 64, 1, 0,
    0, 240, 5,   0,   0, 192, 254, 255, 0, 64,  6,   0,   0, 0, 0, 0, 0, 144, 6,   0,   0, 64, 1, 0,
    0, 176, 4,   0,   0, 0,   255, 255, 0, 0,   5,   0,   0, 0, 0, 0, 0, 80,  5,   0,   0, 0,  1, 0,
    0, 112, 3,   0,   0, 192, 254, 255, 0, 192, 3,   0,   0, 0, 0, 0, 0, 16,  4,   0,   0, 64, 1, 0};
static const u8* BtlEnmMgr_Formations[1275] = {
    BtlEnmMgr_Formation0000, BtlEnmMgr_Formation0001, BtlEnmMgr_Formation0002, BtlEnmMgr_Formation0003,
    BtlEnmMgr_Formation0004, BtlEnmMgr_Formation0005, BtlEnmMgr_Formation0006, BtlEnmMgr_Formation0007,
    BtlEnmMgr_Formation0008, BtlEnmMgr_Formation0009, BtlEnmMgr_Formation0010, BtlEnmMgr_Formation0011,
    BtlEnmMgr_Formation0012, BtlEnmMgr_Formation0013, BtlEnmMgr_Formation0014, BtlEnmMgr_Formation0015,
    BtlEnmMgr_Formation0016, BtlEnmMgr_Formation0017, BtlEnmMgr_Formation0018, BtlEnmMgr_Formation0019,
    BtlEnmMgr_Formation0020, BtlEnmMgr_Formation0021, BtlEnmMgr_Formation0022, BtlEnmMgr_Formation0023,
    BtlEnmMgr_Formation0024, BtlEnmMgr_Formation0025, BtlEnmMgr_Formation0026, BtlEnmMgr_Formation0027,
    BtlEnmMgr_Formation0028, BtlEnmMgr_Formation0029, BtlEnmMgr_Formation0030, BtlEnmMgr_Formation0031,
    BtlEnmMgr_Formation0032, BtlEnmMgr_Formation0033, BtlEnmMgr_Formation0034, BtlEnmMgr_Formation0035,
    BtlEnmMgr_Formation0036, BtlEnmMgr_Formation0037, BtlEnmMgr_Formation0038, BtlEnmMgr_Formation0039,
    BtlEnmMgr_Formation0040, BtlEnmMgr_Formation0041, BtlEnmMgr_Formation0042, BtlEnmMgr_Formation0043,
    BtlEnmMgr_Formation0044, BtlEnmMgr_Formation0045, BtlEnmMgr_Formation0046, BtlEnmMgr_Formation0047,
    BtlEnmMgr_Formation0048, BtlEnmMgr_Formation0049, BtlEnmMgr_Formation0050, BtlEnmMgr_Formation0051,
    BtlEnmMgr_Formation0052, BtlEnmMgr_Formation0053, BtlEnmMgr_Formation0054, BtlEnmMgr_Formation0055,
    BtlEnmMgr_Formation0056, BtlEnmMgr_Formation0057, BtlEnmMgr_Formation0058, BtlEnmMgr_Formation0059,
    BtlEnmMgr_Formation0060, BtlEnmMgr_Formation0061, BtlEnmMgr_Formation0062, BtlEnmMgr_Formation0063,
    BtlEnmMgr_Formation0064, BtlEnmMgr_Formation0065, BtlEnmMgr_Formation0066, BtlEnmMgr_Formation0067,
    BtlEnmMgr_Formation0068, BtlEnmMgr_Formation0069, BtlEnmMgr_Formation0070, BtlEnmMgr_Formation0071,
    BtlEnmMgr_Formation0072, BtlEnmMgr_Formation0073, BtlEnmMgr_Formation0074, BtlEnmMgr_Formation0075,
    BtlEnmMgr_Formation0076, BtlEnmMgr_Formation0077, BtlEnmMgr_Formation0078, BtlEnmMgr_Formation0079,
    BtlEnmMgr_Formation0080, BtlEnmMgr_Formation0081, BtlEnmMgr_Formation0082, BtlEnmMgr_Formation0083,
    BtlEnmMgr_Formation0084, BtlEnmMgr_Formation0085, BtlEnmMgr_Formation0086, BtlEnmMgr_Formation0087,
    BtlEnmMgr_Formation0088, BtlEnmMgr_Formation0089, BtlEnmMgr_Formation0090, BtlEnmMgr_Formation0091,
    BtlEnmMgr_Formation0092, BtlEnmMgr_Formation0093, BtlEnmMgr_Formation0094, BtlEnmMgr_Formation0095,
    BtlEnmMgr_Formation0096, BtlEnmMgr_Formation0097, BtlEnmMgr_Formation0098, BtlEnmMgr_Formation0099,
    BtlEnmMgr_Formation0100, BtlEnmMgr_Formation0101, BtlEnmMgr_Formation0102, BtlEnmMgr_Formation0103,
    BtlEnmMgr_Formation0104, BtlEnmMgr_Formation0105, BtlEnmMgr_Formation0106, BtlEnmMgr_Formation0107,
    BtlEnmMgr_Formation0108, BtlEnmMgr_Formation0109, BtlEnmMgr_Formation0110, BtlEnmMgr_Formation0111,
    BtlEnmMgr_Formation0112, BtlEnmMgr_Formation0113, BtlEnmMgr_Formation0114, BtlEnmMgr_Formation0115,
    BtlEnmMgr_Formation0116, BtlEnmMgr_Formation0117, BtlEnmMgr_Formation0118, BtlEnmMgr_Formation0119,
    BtlEnmMgr_Formation0120, BtlEnmMgr_Formation0121, BtlEnmMgr_Formation0122, BtlEnmMgr_Formation0123,
    BtlEnmMgr_Formation0124, BtlEnmMgr_Formation0125, BtlEnmMgr_Formation0126, BtlEnmMgr_Formation0127,
    BtlEnmMgr_Formation0128, BtlEnmMgr_Formation0129, BtlEnmMgr_Formation0130, BtlEnmMgr_Formation0131,
    BtlEnmMgr_Formation0132, BtlEnmMgr_Formation0133, BtlEnmMgr_Formation0134, BtlEnmMgr_Formation0135,
    BtlEnmMgr_Formation0136, BtlEnmMgr_Formation0137, BtlEnmMgr_Formation0138, BtlEnmMgr_Formation0139,
    BtlEnmMgr_Formation0140, BtlEnmMgr_Formation0141, BtlEnmMgr_Formation0142, BtlEnmMgr_Formation0143,
    BtlEnmMgr_Formation0144, BtlEnmMgr_Formation0145, BtlEnmMgr_Formation0146, BtlEnmMgr_Formation0147,
    BtlEnmMgr_Formation0148, BtlEnmMgr_Formation0149, BtlEnmMgr_Formation0150, BtlEnmMgr_Formation0151,
    BtlEnmMgr_Formation0152, BtlEnmMgr_Formation0153, BtlEnmMgr_Formation0154, BtlEnmMgr_Formation0155,
    BtlEnmMgr_Formation0156, BtlEnmMgr_Formation0157, BtlEnmMgr_Formation0158, BtlEnmMgr_Formation0159,
    BtlEnmMgr_Formation0160, BtlEnmMgr_Formation0161, BtlEnmMgr_Formation0162, BtlEnmMgr_Formation0163,
    BtlEnmMgr_Formation0164, BtlEnmMgr_Formation0165, BtlEnmMgr_Formation0166, BtlEnmMgr_Formation0167,
    BtlEnmMgr_Formation0168, BtlEnmMgr_Formation0169, BtlEnmMgr_Formation0170, BtlEnmMgr_Formation0171,
    BtlEnmMgr_Formation0172, BtlEnmMgr_Formation0173, BtlEnmMgr_Formation0174, BtlEnmMgr_Formation0175,
    BtlEnmMgr_Formation0176, BtlEnmMgr_Formation0177, BtlEnmMgr_Formation0178, BtlEnmMgr_Formation0179,
    BtlEnmMgr_Formation0180, BtlEnmMgr_Formation0181, BtlEnmMgr_Formation0182, BtlEnmMgr_Formation0183,
    BtlEnmMgr_Formation0184, BtlEnmMgr_Formation0185, BtlEnmMgr_Formation0186, BtlEnmMgr_Formation0187,
    BtlEnmMgr_Formation0188, BtlEnmMgr_Formation0189, BtlEnmMgr_Formation0190, BtlEnmMgr_Formation0191,
    BtlEnmMgr_Formation0192, BtlEnmMgr_Formation0193, BtlEnmMgr_Formation0194, BtlEnmMgr_Formation0195,
    BtlEnmMgr_Formation0196, BtlEnmMgr_Formation0197, BtlEnmMgr_Formation0198, BtlEnmMgr_Formation0199,
    BtlEnmMgr_Formation0200, BtlEnmMgr_Formation0201, BtlEnmMgr_Formation0202, BtlEnmMgr_Formation0203,
    BtlEnmMgr_Formation0204, BtlEnmMgr_Formation0205, BtlEnmMgr_Formation0206, BtlEnmMgr_Formation0207,
    BtlEnmMgr_Formation0208, BtlEnmMgr_Formation0209, BtlEnmMgr_Formation0210, BtlEnmMgr_Formation0211,
    BtlEnmMgr_Formation0212, BtlEnmMgr_Formation0213, BtlEnmMgr_Formation0214, BtlEnmMgr_Formation0215,
    BtlEnmMgr_Formation0216, BtlEnmMgr_Formation0217, BtlEnmMgr_Formation0218, BtlEnmMgr_Formation0219,
    BtlEnmMgr_Formation0220, BtlEnmMgr_Formation0221, BtlEnmMgr_Formation0222, BtlEnmMgr_Formation0223,
    BtlEnmMgr_Formation0224, BtlEnmMgr_Formation0225, BtlEnmMgr_Formation0226, BtlEnmMgr_Formation0227,
    BtlEnmMgr_Formation0228, BtlEnmMgr_Formation0229, BtlEnmMgr_Formation0230, BtlEnmMgr_Formation0231,
    BtlEnmMgr_Formation0232, BtlEnmMgr_Formation0233, BtlEnmMgr_Formation0234, BtlEnmMgr_Formation0235,
    BtlEnmMgr_Formation0236, BtlEnmMgr_Formation0237, BtlEnmMgr_Formation0238, BtlEnmMgr_Formation0239,
    BtlEnmMgr_Formation0240, BtlEnmMgr_Formation0241, BtlEnmMgr_Formation0242, BtlEnmMgr_Formation0243,
    BtlEnmMgr_Formation0244, BtlEnmMgr_Formation0245, BtlEnmMgr_Formation0246, BtlEnmMgr_Formation0247,
    BtlEnmMgr_Formation0248, BtlEnmMgr_Formation0249, BtlEnmMgr_Formation0250, BtlEnmMgr_Formation0251,
    BtlEnmMgr_Formation0252, BtlEnmMgr_Formation0253, BtlEnmMgr_Formation0254, BtlEnmMgr_Formation0255,
    BtlEnmMgr_Formation0256, BtlEnmMgr_Formation0257, BtlEnmMgr_Formation0258, BtlEnmMgr_Formation0259,
    BtlEnmMgr_Formation0260, BtlEnmMgr_Formation0261, BtlEnmMgr_Formation0262, BtlEnmMgr_Formation0263,
    BtlEnmMgr_Formation0264, BtlEnmMgr_Formation0265, BtlEnmMgr_Formation0266, BtlEnmMgr_Formation0267,
    BtlEnmMgr_Formation0268, BtlEnmMgr_Formation0269, BtlEnmMgr_Formation0270, BtlEnmMgr_Formation0271,
    BtlEnmMgr_Formation0272, BtlEnmMgr_Formation0273, BtlEnmMgr_Formation0274, BtlEnmMgr_Formation0275,
    BtlEnmMgr_Formation0276, BtlEnmMgr_Formation0277, BtlEnmMgr_Formation0278, BtlEnmMgr_Formation0279,
    BtlEnmMgr_Formation0280, BtlEnmMgr_Formation0281, BtlEnmMgr_Formation0282, BtlEnmMgr_Formation0283,
    BtlEnmMgr_Formation0284, BtlEnmMgr_Formation0285, BtlEnmMgr_Formation0286, BtlEnmMgr_Formation0287,
    BtlEnmMgr_Formation0288, BtlEnmMgr_Formation0289, BtlEnmMgr_Formation0290, BtlEnmMgr_Formation0291,
    BtlEnmMgr_Formation0292, BtlEnmMgr_Formation0293, BtlEnmMgr_Formation0294, BtlEnmMgr_Formation0295,
    BtlEnmMgr_Formation0296, BtlEnmMgr_Formation0297, BtlEnmMgr_Formation0298, BtlEnmMgr_Formation0299,
    BtlEnmMgr_Formation0300, BtlEnmMgr_Formation0301, BtlEnmMgr_Formation0302, BtlEnmMgr_Formation0303,
    BtlEnmMgr_Formation0304, BtlEnmMgr_Formation0305, BtlEnmMgr_Formation0306, BtlEnmMgr_Formation0307,
    BtlEnmMgr_Formation0308, BtlEnmMgr_Formation0309, BtlEnmMgr_Formation0310, BtlEnmMgr_Formation0311,
    BtlEnmMgr_Formation0312, BtlEnmMgr_Formation0313, BtlEnmMgr_Formation0314, BtlEnmMgr_Formation0315,
    BtlEnmMgr_Formation0316, BtlEnmMgr_Formation0317, BtlEnmMgr_Formation0318, BtlEnmMgr_Formation0319,
    BtlEnmMgr_Formation0320, BtlEnmMgr_Formation0321, BtlEnmMgr_Formation0322, BtlEnmMgr_Formation0323,
    BtlEnmMgr_Formation0324, BtlEnmMgr_Formation0325, BtlEnmMgr_Formation0326, BtlEnmMgr_Formation0327,
    BtlEnmMgr_Formation0328, BtlEnmMgr_Formation0329, BtlEnmMgr_Formation0330, BtlEnmMgr_Formation0331,
    BtlEnmMgr_Formation0332, BtlEnmMgr_Formation0333, BtlEnmMgr_Formation0334, BtlEnmMgr_Formation0335,
    BtlEnmMgr_Formation0336, BtlEnmMgr_Formation0337, BtlEnmMgr_Formation0338, BtlEnmMgr_Formation0339,
    BtlEnmMgr_Formation0340, BtlEnmMgr_Formation0341, BtlEnmMgr_Formation0342, BtlEnmMgr_Formation0343,
    BtlEnmMgr_Formation0344, BtlEnmMgr_Formation0345, BtlEnmMgr_Formation0346, BtlEnmMgr_Formation0347,
    BtlEnmMgr_Formation0348, BtlEnmMgr_Formation0349, BtlEnmMgr_Formation0350, BtlEnmMgr_Formation0351,
    BtlEnmMgr_Formation0352, BtlEnmMgr_Formation0353, BtlEnmMgr_Formation0354, BtlEnmMgr_Formation0355,
    BtlEnmMgr_Formation0356, BtlEnmMgr_Formation0357, BtlEnmMgr_Formation0358, BtlEnmMgr_Formation0359,
    BtlEnmMgr_Formation0360, BtlEnmMgr_Formation0361, BtlEnmMgr_Formation0362, BtlEnmMgr_Formation0363,
    BtlEnmMgr_Formation0364, BtlEnmMgr_Formation0365, BtlEnmMgr_Formation0366, BtlEnmMgr_Formation0367,
    BtlEnmMgr_Formation0368, BtlEnmMgr_Formation0369, BtlEnmMgr_Formation0370, BtlEnmMgr_Formation0371,
    BtlEnmMgr_Formation0372, BtlEnmMgr_Formation0373, BtlEnmMgr_Formation0374, BtlEnmMgr_Formation0375,
    BtlEnmMgr_Formation0376, BtlEnmMgr_Formation0377, BtlEnmMgr_Formation0378, BtlEnmMgr_Formation0379,
    BtlEnmMgr_Formation0380, BtlEnmMgr_Formation0381, BtlEnmMgr_Formation0382, BtlEnmMgr_Formation0383,
    BtlEnmMgr_Formation0384, BtlEnmMgr_Formation0385, BtlEnmMgr_Formation0386, BtlEnmMgr_Formation0387,
    BtlEnmMgr_Formation0388, BtlEnmMgr_Formation0389, BtlEnmMgr_Formation0390, BtlEnmMgr_Formation0391,
    BtlEnmMgr_Formation0392, BtlEnmMgr_Formation0393, BtlEnmMgr_Formation0394, BtlEnmMgr_Formation0395,
    BtlEnmMgr_Formation0396, BtlEnmMgr_Formation0397, BtlEnmMgr_Formation0398, BtlEnmMgr_Formation0399,
    BtlEnmMgr_Formation0400, BtlEnmMgr_Formation0401, BtlEnmMgr_Formation0402, BtlEnmMgr_Formation0403,
    BtlEnmMgr_Formation0404, BtlEnmMgr_Formation0405, BtlEnmMgr_Formation0406, BtlEnmMgr_Formation0407,
    BtlEnmMgr_Formation0408, BtlEnmMgr_Formation0409, BtlEnmMgr_Formation0410, BtlEnmMgr_Formation0411,
    BtlEnmMgr_Formation0412, BtlEnmMgr_Formation0413, BtlEnmMgr_Formation0414, BtlEnmMgr_Formation0415,
    BtlEnmMgr_Formation0416, BtlEnmMgr_Formation0417, BtlEnmMgr_Formation0418, BtlEnmMgr_Formation0419,
    BtlEnmMgr_Formation0420, BtlEnmMgr_Formation0421, BtlEnmMgr_Formation0422, BtlEnmMgr_Formation0423,
    BtlEnmMgr_Formation0424, BtlEnmMgr_Formation0425, BtlEnmMgr_Formation0426, BtlEnmMgr_Formation0427,
    BtlEnmMgr_Formation0428, BtlEnmMgr_Formation0429, BtlEnmMgr_Formation0430, BtlEnmMgr_Formation0431,
    BtlEnmMgr_Formation0432, BtlEnmMgr_Formation0433, BtlEnmMgr_Formation0434, BtlEnmMgr_Formation0435,
    BtlEnmMgr_Formation0436, BtlEnmMgr_Formation0437, BtlEnmMgr_Formation0438, BtlEnmMgr_Formation0439,
    BtlEnmMgr_Formation0440, BtlEnmMgr_Formation0441, BtlEnmMgr_Formation0442, BtlEnmMgr_Formation0443,
    BtlEnmMgr_Formation0444, BtlEnmMgr_Formation0445, BtlEnmMgr_Formation0446, BtlEnmMgr_Formation0447,
    BtlEnmMgr_Formation0448, BtlEnmMgr_Formation0449, BtlEnmMgr_Formation0450, BtlEnmMgr_Formation0451,
    BtlEnmMgr_Formation0452, BtlEnmMgr_Formation0453, BtlEnmMgr_Formation0454, BtlEnmMgr_Formation0455,
    BtlEnmMgr_Formation0456, BtlEnmMgr_Formation0457, BtlEnmMgr_Formation0458, BtlEnmMgr_Formation0459,
    BtlEnmMgr_Formation0460, BtlEnmMgr_Formation0461, BtlEnmMgr_Formation0462, BtlEnmMgr_Formation0463,
    BtlEnmMgr_Formation0464, BtlEnmMgr_Formation0465, BtlEnmMgr_Formation0466, BtlEnmMgr_Formation0467,
    BtlEnmMgr_Formation0468, BtlEnmMgr_Formation0469, BtlEnmMgr_Formation0470, BtlEnmMgr_Formation0471,
    BtlEnmMgr_Formation0472, BtlEnmMgr_Formation0473, BtlEnmMgr_Formation0474, BtlEnmMgr_Formation0475,
    BtlEnmMgr_Formation0476, BtlEnmMgr_Formation0477, BtlEnmMgr_Formation0478, BtlEnmMgr_Formation0479,
    BtlEnmMgr_Formation0480, BtlEnmMgr_Formation0481, BtlEnmMgr_Formation0482, BtlEnmMgr_Formation0483,
    BtlEnmMgr_Formation0484, BtlEnmMgr_Formation0485, BtlEnmMgr_Formation0486, BtlEnmMgr_Formation0487,
    BtlEnmMgr_Formation0488, BtlEnmMgr_Formation0489, BtlEnmMgr_Formation0490, BtlEnmMgr_Formation0491,
    BtlEnmMgr_Formation0492, BtlEnmMgr_Formation0493, BtlEnmMgr_Formation0494, BtlEnmMgr_Formation0495,
    BtlEnmMgr_Formation0496, BtlEnmMgr_Formation0497, BtlEnmMgr_Formation0498, BtlEnmMgr_Formation0499,
    BtlEnmMgr_Formation0500, BtlEnmMgr_Formation0501, BtlEnmMgr_Formation0502, BtlEnmMgr_Formation0503,
    BtlEnmMgr_Formation0504, BtlEnmMgr_Formation0505, BtlEnmMgr_Formation0506, BtlEnmMgr_Formation0507,
    BtlEnmMgr_Formation0508, BtlEnmMgr_Formation0509, BtlEnmMgr_Formation0510, BtlEnmMgr_Formation0511,
    BtlEnmMgr_Formation0512, BtlEnmMgr_Formation0513, BtlEnmMgr_Formation0514, BtlEnmMgr_Formation0515,
    BtlEnmMgr_Formation0516, BtlEnmMgr_Formation0517, BtlEnmMgr_Formation0518, BtlEnmMgr_Formation0519,
    BtlEnmMgr_Formation0520, BtlEnmMgr_Formation0521, BtlEnmMgr_Formation0522, BtlEnmMgr_Formation0523,
    BtlEnmMgr_Formation0524, BtlEnmMgr_Formation0525, BtlEnmMgr_Formation0526, BtlEnmMgr_Formation0527,
    BtlEnmMgr_Formation0528, BtlEnmMgr_Formation0529, BtlEnmMgr_Formation0530, BtlEnmMgr_Formation0531,
    BtlEnmMgr_Formation0532, BtlEnmMgr_Formation0533, BtlEnmMgr_Formation0534, BtlEnmMgr_Formation0535,
    BtlEnmMgr_Formation0536, BtlEnmMgr_Formation0537, BtlEnmMgr_Formation0538, BtlEnmMgr_Formation0539,
    BtlEnmMgr_Formation0540, BtlEnmMgr_Formation0541, BtlEnmMgr_Formation0542, BtlEnmMgr_Formation0543,
    BtlEnmMgr_Formation0544, BtlEnmMgr_Formation0545, BtlEnmMgr_Formation0546, BtlEnmMgr_Formation0547,
    BtlEnmMgr_Formation0548, BtlEnmMgr_Formation0549, BtlEnmMgr_Formation0550, BtlEnmMgr_Formation0551,
    BtlEnmMgr_Formation0552, BtlEnmMgr_Formation0553, BtlEnmMgr_Formation0554, BtlEnmMgr_Formation0555,
    BtlEnmMgr_Formation0556, BtlEnmMgr_Formation0557, BtlEnmMgr_Formation0558, BtlEnmMgr_Formation0559,
    BtlEnmMgr_Formation0560, BtlEnmMgr_Formation0561, BtlEnmMgr_Formation0562, BtlEnmMgr_Formation0563,
    BtlEnmMgr_Formation0564, BtlEnmMgr_Formation0565, BtlEnmMgr_Formation0566, BtlEnmMgr_Formation0567,
    BtlEnmMgr_Formation0568, BtlEnmMgr_Formation0569, BtlEnmMgr_Formation0570, BtlEnmMgr_Formation0571,
    BtlEnmMgr_Formation0572, BtlEnmMgr_Formation0573, BtlEnmMgr_Formation0574, BtlEnmMgr_Formation0575,
    BtlEnmMgr_Formation0576, BtlEnmMgr_Formation0577, BtlEnmMgr_Formation0578, BtlEnmMgr_Formation0579,
    BtlEnmMgr_Formation0580, BtlEnmMgr_Formation0581, BtlEnmMgr_Formation0582, BtlEnmMgr_Formation0583,
    BtlEnmMgr_Formation0584, BtlEnmMgr_Formation0585, BtlEnmMgr_Formation0586, BtlEnmMgr_Formation0587,
    BtlEnmMgr_Formation0588, BtlEnmMgr_Formation0589, BtlEnmMgr_Formation0590, BtlEnmMgr_Formation0591,
    BtlEnmMgr_Formation0592, BtlEnmMgr_Formation0593, BtlEnmMgr_Formation0594, BtlEnmMgr_Formation0595,
    BtlEnmMgr_Formation0596, BtlEnmMgr_Formation0597, BtlEnmMgr_Formation0598, BtlEnmMgr_Formation0599,
    BtlEnmMgr_Formation0600, BtlEnmMgr_Formation0601, BtlEnmMgr_Formation0602, BtlEnmMgr_Formation0603,
    BtlEnmMgr_Formation0604, BtlEnmMgr_Formation0605, BtlEnmMgr_Formation0606, BtlEnmMgr_Formation0607,
    BtlEnmMgr_Formation0608, BtlEnmMgr_Formation0609, BtlEnmMgr_Formation0610, BtlEnmMgr_Formation0611,
    BtlEnmMgr_Formation0612, BtlEnmMgr_Formation0613, BtlEnmMgr_Formation0614, BtlEnmMgr_Formation0615,
    BtlEnmMgr_Formation0616, BtlEnmMgr_Formation0617, BtlEnmMgr_Formation0618, BtlEnmMgr_Formation0619,
    BtlEnmMgr_Formation0620, BtlEnmMgr_Formation0621, BtlEnmMgr_Formation0622, BtlEnmMgr_Formation0623,
    BtlEnmMgr_Formation0624, BtlEnmMgr_Formation0625, BtlEnmMgr_Formation0626, BtlEnmMgr_Formation0627,
    BtlEnmMgr_Formation0628, BtlEnmMgr_Formation0629, BtlEnmMgr_Formation0630, BtlEnmMgr_Formation0631,
    BtlEnmMgr_Formation0632, BtlEnmMgr_Formation0633, BtlEnmMgr_Formation0634, BtlEnmMgr_Formation0635,
    BtlEnmMgr_Formation0636, BtlEnmMgr_Formation0637, BtlEnmMgr_Formation0638, BtlEnmMgr_Formation0639,
    BtlEnmMgr_Formation0640, BtlEnmMgr_Formation0641, BtlEnmMgr_Formation0642, BtlEnmMgr_Formation0643,
    BtlEnmMgr_Formation0644, BtlEnmMgr_Formation0645, BtlEnmMgr_Formation0646, BtlEnmMgr_Formation0647,
    BtlEnmMgr_Formation0648, BtlEnmMgr_Formation0649, BtlEnmMgr_Formation0650, BtlEnmMgr_Formation0651,
    BtlEnmMgr_Formation0652, BtlEnmMgr_Formation0653, BtlEnmMgr_Formation0654, BtlEnmMgr_Formation0655,
    BtlEnmMgr_Formation0656, BtlEnmMgr_Formation0657, BtlEnmMgr_Formation0658, BtlEnmMgr_Formation0659,
    BtlEnmMgr_Formation0660, BtlEnmMgr_Formation0661, BtlEnmMgr_Formation0662, BtlEnmMgr_Formation0663,
    BtlEnmMgr_Formation0664, BtlEnmMgr_Formation0665, BtlEnmMgr_Formation0666, BtlEnmMgr_Formation0667,
    BtlEnmMgr_Formation0668, BtlEnmMgr_Formation0669, BtlEnmMgr_Formation0670, BtlEnmMgr_Formation0671,
    BtlEnmMgr_Formation0672, BtlEnmMgr_Formation0673, BtlEnmMgr_Formation0674, BtlEnmMgr_Formation0675,
    BtlEnmMgr_Formation0676, BtlEnmMgr_Formation0677, BtlEnmMgr_Formation0678, BtlEnmMgr_Formation0679,
    BtlEnmMgr_Formation0680, BtlEnmMgr_Formation0681, BtlEnmMgr_Formation0682, BtlEnmMgr_Formation0683,
    BtlEnmMgr_Formation0684, BtlEnmMgr_Formation0685, BtlEnmMgr_Formation0686, BtlEnmMgr_Formation0687,
    BtlEnmMgr_Formation0688, BtlEnmMgr_Formation0689, BtlEnmMgr_Formation0690, BtlEnmMgr_Formation0691,
    BtlEnmMgr_Formation0692, BtlEnmMgr_Formation0693, BtlEnmMgr_Formation0694, BtlEnmMgr_Formation0695,
    BtlEnmMgr_Formation0696, BtlEnmMgr_Formation0697, BtlEnmMgr_Formation0698, BtlEnmMgr_Formation0699,
    BtlEnmMgr_Formation0700, BtlEnmMgr_Formation0701, BtlEnmMgr_Formation0702, BtlEnmMgr_Formation0703,
    BtlEnmMgr_Formation0704, BtlEnmMgr_Formation0705, BtlEnmMgr_Formation0706, BtlEnmMgr_Formation0707,
    BtlEnmMgr_Formation0708, BtlEnmMgr_Formation0709, BtlEnmMgr_Formation0710, BtlEnmMgr_Formation0711,
    BtlEnmMgr_Formation0712, BtlEnmMgr_Formation0713, BtlEnmMgr_Formation0714, BtlEnmMgr_Formation0715,
    BtlEnmMgr_Formation0716, BtlEnmMgr_Formation0717, BtlEnmMgr_Formation0718, BtlEnmMgr_Formation0719,
    BtlEnmMgr_Formation0720, BtlEnmMgr_Formation0721, BtlEnmMgr_Formation0722, BtlEnmMgr_Formation0723,
    BtlEnmMgr_Formation0724, BtlEnmMgr_Formation0725, BtlEnmMgr_Formation0726, BtlEnmMgr_Formation0727,
    BtlEnmMgr_Formation0728, BtlEnmMgr_Formation0729, BtlEnmMgr_Formation0730, BtlEnmMgr_Formation0731,
    BtlEnmMgr_Formation0732, BtlEnmMgr_Formation0733, BtlEnmMgr_Formation0734, BtlEnmMgr_Formation0735,
    BtlEnmMgr_Formation0736, BtlEnmMgr_Formation0737, BtlEnmMgr_Formation0738, BtlEnmMgr_Formation0739,
    BtlEnmMgr_Formation0740, BtlEnmMgr_Formation0741, BtlEnmMgr_Formation0742, BtlEnmMgr_Formation0743,
    BtlEnmMgr_Formation0744, BtlEnmMgr_Formation0745, BtlEnmMgr_Formation0746, BtlEnmMgr_Formation0747,
    BtlEnmMgr_Formation0748, BtlEnmMgr_Formation0749, BtlEnmMgr_Formation0750, BtlEnmMgr_Formation0751,
    BtlEnmMgr_Formation0752, BtlEnmMgr_Formation0753, BtlEnmMgr_Formation0754, BtlEnmMgr_Formation0755,
    BtlEnmMgr_Formation0756, BtlEnmMgr_Formation0757, BtlEnmMgr_Formation0758, BtlEnmMgr_Formation0759,
    BtlEnmMgr_Formation0760, BtlEnmMgr_Formation0761, BtlEnmMgr_Formation0762, BtlEnmMgr_Formation0763,
    BtlEnmMgr_Formation0764, BtlEnmMgr_Formation0765, BtlEnmMgr_Formation0766, BtlEnmMgr_Formation0767,
    BtlEnmMgr_Formation0768, BtlEnmMgr_Formation0769, BtlEnmMgr_Formation0770, BtlEnmMgr_Formation0771,
    BtlEnmMgr_Formation0772, BtlEnmMgr_Formation0773, BtlEnmMgr_Formation0774, BtlEnmMgr_Formation0775,
    BtlEnmMgr_Formation0776, BtlEnmMgr_Formation0777, BtlEnmMgr_Formation0778, BtlEnmMgr_Formation0779,
    BtlEnmMgr_Formation0780, BtlEnmMgr_Formation0781, BtlEnmMgr_Formation0782, BtlEnmMgr_Formation0783,
    BtlEnmMgr_Formation0784, BtlEnmMgr_Formation0785, BtlEnmMgr_Formation0786, BtlEnmMgr_Formation0787,
    BtlEnmMgr_Formation0788, BtlEnmMgr_Formation0789, BtlEnmMgr_Formation0790, BtlEnmMgr_Formation0791,
    BtlEnmMgr_Formation0792, BtlEnmMgr_Formation0793, BtlEnmMgr_Formation0794, BtlEnmMgr_Formation0795,
    BtlEnmMgr_Formation0796, BtlEnmMgr_Formation0797, BtlEnmMgr_Formation0798, BtlEnmMgr_Formation0799,
    BtlEnmMgr_Formation0800, BtlEnmMgr_Formation0801, BtlEnmMgr_Formation0802, BtlEnmMgr_Formation0803,
    BtlEnmMgr_Formation0804, BtlEnmMgr_Formation0805, BtlEnmMgr_Formation0806, BtlEnmMgr_Formation0807,
    BtlEnmMgr_Formation0808, BtlEnmMgr_Formation0809, BtlEnmMgr_Formation0810, BtlEnmMgr_Formation0811,
    BtlEnmMgr_Formation0812, BtlEnmMgr_Formation0813, BtlEnmMgr_Formation0814, BtlEnmMgr_Formation0815,
    BtlEnmMgr_Formation0816, BtlEnmMgr_Formation0817, BtlEnmMgr_Formation0818, BtlEnmMgr_Formation0819,
    BtlEnmMgr_Formation0820, BtlEnmMgr_Formation0821, BtlEnmMgr_Formation0822, BtlEnmMgr_Formation0823,
    BtlEnmMgr_Formation0824, BtlEnmMgr_Formation0825, BtlEnmMgr_Formation0826, BtlEnmMgr_Formation0827,
    BtlEnmMgr_Formation0828, BtlEnmMgr_Formation0829, BtlEnmMgr_Formation0830, BtlEnmMgr_Formation0831,
    BtlEnmMgr_Formation0832, BtlEnmMgr_Formation0833, BtlEnmMgr_Formation0834, BtlEnmMgr_Formation0835,
    BtlEnmMgr_Formation0836, BtlEnmMgr_Formation0837, BtlEnmMgr_Formation0838, BtlEnmMgr_Formation0839,
    BtlEnmMgr_Formation0840, BtlEnmMgr_Formation0841, BtlEnmMgr_Formation0842, BtlEnmMgr_Formation0843,
    BtlEnmMgr_Formation0844, BtlEnmMgr_Formation0845, BtlEnmMgr_Formation0846, BtlEnmMgr_Formation0847,
    BtlEnmMgr_Formation0848, BtlEnmMgr_Formation0849, BtlEnmMgr_Formation0850, BtlEnmMgr_Formation0851,
    BtlEnmMgr_Formation0852, BtlEnmMgr_Formation0853, BtlEnmMgr_Formation0854, BtlEnmMgr_Formation0855,
    BtlEnmMgr_Formation0856, BtlEnmMgr_Formation0857, BtlEnmMgr_Formation0858, BtlEnmMgr_Formation0859,
    BtlEnmMgr_Formation0860, BtlEnmMgr_Formation0861, BtlEnmMgr_Formation0862, BtlEnmMgr_Formation0863,
    BtlEnmMgr_Formation0864, BtlEnmMgr_Formation0865, BtlEnmMgr_Formation0866, BtlEnmMgr_Formation0867,
    BtlEnmMgr_Formation0868, BtlEnmMgr_Formation0869, BtlEnmMgr_Formation0870, BtlEnmMgr_Formation0871,
    BtlEnmMgr_Formation0872, BtlEnmMgr_Formation0873, BtlEnmMgr_Formation0874, BtlEnmMgr_Formation0875,
    BtlEnmMgr_Formation0876, BtlEnmMgr_Formation0877, BtlEnmMgr_Formation0878, BtlEnmMgr_Formation0879,
    BtlEnmMgr_Formation0880, BtlEnmMgr_Formation0881, BtlEnmMgr_Formation0882, BtlEnmMgr_Formation0883,
    BtlEnmMgr_Formation0884, BtlEnmMgr_Formation0885, BtlEnmMgr_Formation0886, BtlEnmMgr_Formation0887,
    BtlEnmMgr_Formation0888, BtlEnmMgr_Formation0889, BtlEnmMgr_Formation0890, BtlEnmMgr_Formation0891,
    BtlEnmMgr_Formation0892, BtlEnmMgr_Formation0893, BtlEnmMgr_Formation0894, BtlEnmMgr_Formation0895,
    BtlEnmMgr_Formation0896, BtlEnmMgr_Formation0897, BtlEnmMgr_Formation0898, BtlEnmMgr_Formation0899,
    BtlEnmMgr_Formation0900, BtlEnmMgr_Formation0901, BtlEnmMgr_Formation0902, BtlEnmMgr_Formation0903,
    BtlEnmMgr_Formation0904, BtlEnmMgr_Formation0905, BtlEnmMgr_Formation0906, BtlEnmMgr_Formation0907,
    BtlEnmMgr_Formation0908, BtlEnmMgr_Formation0909, BtlEnmMgr_Formation0910, BtlEnmMgr_Formation0911,
    BtlEnmMgr_Formation0912, BtlEnmMgr_Formation0913, BtlEnmMgr_Formation0914, BtlEnmMgr_Formation0915,
    BtlEnmMgr_Formation0916, BtlEnmMgr_Formation0917, BtlEnmMgr_Formation0918, BtlEnmMgr_Formation0919,
    BtlEnmMgr_Formation0920, BtlEnmMgr_Formation0921, BtlEnmMgr_Formation0922, BtlEnmMgr_Formation0923,
    BtlEnmMgr_Formation0924, BtlEnmMgr_Formation0925, BtlEnmMgr_Formation0926, BtlEnmMgr_Formation0927,
    BtlEnmMgr_Formation0928, BtlEnmMgr_Formation0929, BtlEnmMgr_Formation0930, BtlEnmMgr_Formation0931,
    BtlEnmMgr_Formation0932, BtlEnmMgr_Formation0933, BtlEnmMgr_Formation0934, BtlEnmMgr_Formation0935,
    BtlEnmMgr_Formation0936, BtlEnmMgr_Formation0937, BtlEnmMgr_Formation0938, BtlEnmMgr_Formation0939,
    BtlEnmMgr_Formation0940, BtlEnmMgr_Formation0941, BtlEnmMgr_Formation0942, BtlEnmMgr_Formation0943,
    BtlEnmMgr_Formation0944, BtlEnmMgr_Formation0945, BtlEnmMgr_Formation0946, BtlEnmMgr_Formation0947,
    BtlEnmMgr_Formation0948, BtlEnmMgr_Formation0949, BtlEnmMgr_Formation0950, BtlEnmMgr_Formation0951,
    BtlEnmMgr_Formation0952, BtlEnmMgr_Formation0953, BtlEnmMgr_Formation0954, BtlEnmMgr_Formation0955,
    BtlEnmMgr_Formation0956, BtlEnmMgr_Formation0957, BtlEnmMgr_Formation0958, BtlEnmMgr_Formation0959,
    BtlEnmMgr_Formation0960, BtlEnmMgr_Formation0961, BtlEnmMgr_Formation0962, BtlEnmMgr_Formation0963,
    BtlEnmMgr_Formation0964, BtlEnmMgr_Formation0965, BtlEnmMgr_Formation0966, BtlEnmMgr_Formation0967,
    BtlEnmMgr_Formation0968, BtlEnmMgr_Formation0969, BtlEnmMgr_Formation0970, BtlEnmMgr_Formation0971,
    BtlEnmMgr_Formation0972, BtlEnmMgr_Formation0973, BtlEnmMgr_Formation0974, BtlEnmMgr_Formation0975,
    BtlEnmMgr_Formation0976, BtlEnmMgr_Formation0977, BtlEnmMgr_Formation0978, BtlEnmMgr_Formation0979,
    BtlEnmMgr_Formation0980, BtlEnmMgr_Formation0981, BtlEnmMgr_Formation0982, BtlEnmMgr_Formation0983,
    BtlEnmMgr_Formation0984, BtlEnmMgr_Formation0985, BtlEnmMgr_Formation0986, BtlEnmMgr_Formation0987,
    BtlEnmMgr_Formation0988, BtlEnmMgr_Formation0989, BtlEnmMgr_Formation0990, BtlEnmMgr_Formation0991,
    BtlEnmMgr_Formation0992, BtlEnmMgr_Formation0993, BtlEnmMgr_Formation0994, BtlEnmMgr_Formation0995,
    BtlEnmMgr_Formation0996, BtlEnmMgr_Formation0997, BtlEnmMgr_Formation0998, BtlEnmMgr_Formation0999,
    BtlEnmMgr_Formation1000, BtlEnmMgr_Formation1001, BtlEnmMgr_Formation1002, BtlEnmMgr_Formation1003,
    BtlEnmMgr_Formation1004, BtlEnmMgr_Formation1005, BtlEnmMgr_Formation1006, BtlEnmMgr_Formation1007,
    BtlEnmMgr_Formation1008, BtlEnmMgr_Formation1009, BtlEnmMgr_Formation1010, BtlEnmMgr_Formation1011,
    BtlEnmMgr_Formation1012, BtlEnmMgr_Formation1013, BtlEnmMgr_Formation1014, BtlEnmMgr_Formation1015,
    BtlEnmMgr_Formation1016, BtlEnmMgr_Formation1017, BtlEnmMgr_Formation1018, BtlEnmMgr_Formation1019,
    BtlEnmMgr_Formation1020, BtlEnmMgr_Formation1021, BtlEnmMgr_Formation1022, BtlEnmMgr_Formation1023,
    BtlEnmMgr_Formation1024, BtlEnmMgr_Formation1025, BtlEnmMgr_Formation1026, BtlEnmMgr_Formation1027,
    BtlEnmMgr_Formation1028, BtlEnmMgr_Formation1029, BtlEnmMgr_Formation1030, BtlEnmMgr_Formation1031,
    BtlEnmMgr_Formation1032, BtlEnmMgr_Formation1033, BtlEnmMgr_Formation1034, BtlEnmMgr_Formation1035,
    BtlEnmMgr_Formation1036, BtlEnmMgr_Formation1037, BtlEnmMgr_Formation1038, BtlEnmMgr_Formation1039,
    BtlEnmMgr_Formation1040, BtlEnmMgr_Formation1041, BtlEnmMgr_Formation1042, BtlEnmMgr_Formation1043,
    BtlEnmMgr_Formation1044, BtlEnmMgr_Formation1045, BtlEnmMgr_Formation1046, BtlEnmMgr_Formation1047,
    BtlEnmMgr_Formation1048, BtlEnmMgr_Formation1049, BtlEnmMgr_Formation1050, BtlEnmMgr_Formation1051,
    BtlEnmMgr_Formation1052, BtlEnmMgr_Formation1053, BtlEnmMgr_Formation1054, BtlEnmMgr_Formation1055,
    BtlEnmMgr_Formation1056, BtlEnmMgr_Formation1057, BtlEnmMgr_Formation1058, BtlEnmMgr_Formation1059,
    BtlEnmMgr_Formation1060, BtlEnmMgr_Formation1061, BtlEnmMgr_Formation1062, BtlEnmMgr_Formation1063,
    BtlEnmMgr_Formation1064, BtlEnmMgr_Formation1065, BtlEnmMgr_Formation1066, BtlEnmMgr_Formation1067,
    BtlEnmMgr_Formation1068, BtlEnmMgr_Formation1069, BtlEnmMgr_Formation1070, BtlEnmMgr_Formation1071,
    BtlEnmMgr_Formation1072, BtlEnmMgr_Formation1073, BtlEnmMgr_Formation1074, BtlEnmMgr_Formation1075,
    BtlEnmMgr_Formation1076, BtlEnmMgr_Formation1077, BtlEnmMgr_Formation1078, BtlEnmMgr_Formation1079,
    BtlEnmMgr_Formation1080, BtlEnmMgr_Formation1081, BtlEnmMgr_Formation1082, BtlEnmMgr_Formation1083,
    BtlEnmMgr_Formation1084, BtlEnmMgr_Formation1085, BtlEnmMgr_Formation1086, BtlEnmMgr_Formation1087,
    BtlEnmMgr_Formation1088, BtlEnmMgr_Formation1089, BtlEnmMgr_Formation1090, BtlEnmMgr_Formation1091,
    BtlEnmMgr_Formation1092, BtlEnmMgr_Formation1093, BtlEnmMgr_Formation1094, BtlEnmMgr_Formation1095,
    BtlEnmMgr_Formation1096, BtlEnmMgr_Formation1097, BtlEnmMgr_Formation1098, BtlEnmMgr_Formation1099,
    BtlEnmMgr_Formation1100, BtlEnmMgr_Formation1101, BtlEnmMgr_Formation1102, BtlEnmMgr_Formation1103,
    BtlEnmMgr_Formation1104, BtlEnmMgr_Formation1105, BtlEnmMgr_Formation1106, BtlEnmMgr_Formation1107,
    BtlEnmMgr_Formation1108, BtlEnmMgr_Formation1109, BtlEnmMgr_Formation1110, BtlEnmMgr_Formation1111,
    BtlEnmMgr_Formation1112, BtlEnmMgr_Formation1113, BtlEnmMgr_Formation1114, BtlEnmMgr_Formation1115,
    BtlEnmMgr_Formation1116, BtlEnmMgr_Formation1117, BtlEnmMgr_Formation1118, BtlEnmMgr_Formation1119,
    BtlEnmMgr_Formation1120, BtlEnmMgr_Formation1121, BtlEnmMgr_Formation1122, BtlEnmMgr_Formation1123,
    BtlEnmMgr_Formation1124, BtlEnmMgr_Formation1125, BtlEnmMgr_Formation1126, BtlEnmMgr_Formation1127,
    BtlEnmMgr_Formation1128, BtlEnmMgr_Formation1129, BtlEnmMgr_Formation1130, BtlEnmMgr_Formation1131,
    BtlEnmMgr_Formation1132, BtlEnmMgr_Formation1133, BtlEnmMgr_Formation1134, BtlEnmMgr_Formation1135,
    BtlEnmMgr_Formation1136, BtlEnmMgr_Formation1137, BtlEnmMgr_Formation1138, BtlEnmMgr_Formation1139,
    BtlEnmMgr_Formation1140, BtlEnmMgr_Formation1141, BtlEnmMgr_Formation1142, BtlEnmMgr_Formation1143,
    BtlEnmMgr_Formation1144, BtlEnmMgr_Formation1145, BtlEnmMgr_Formation1146, BtlEnmMgr_Formation1147,
    BtlEnmMgr_Formation1148, BtlEnmMgr_Formation1149, BtlEnmMgr_Formation1150, BtlEnmMgr_Formation1151,
    BtlEnmMgr_Formation1152, BtlEnmMgr_Formation1153, BtlEnmMgr_Formation1154, BtlEnmMgr_Formation1155,
    BtlEnmMgr_Formation1156, BtlEnmMgr_Formation1157, BtlEnmMgr_Formation1158, BtlEnmMgr_Formation1159,
    BtlEnmMgr_Formation1160, BtlEnmMgr_Formation1161, BtlEnmMgr_Formation1162, BtlEnmMgr_Formation1163,
    BtlEnmMgr_Formation1164, BtlEnmMgr_Formation1165, BtlEnmMgr_Formation1166, BtlEnmMgr_Formation1167,
    BtlEnmMgr_Formation1168, BtlEnmMgr_Formation1169, BtlEnmMgr_Formation1170, BtlEnmMgr_Formation1171,
    BtlEnmMgr_Formation1172, BtlEnmMgr_Formation1173, BtlEnmMgr_Formation1174, BtlEnmMgr_Formation1175,
    BtlEnmMgr_Formation1176, BtlEnmMgr_Formation1177, BtlEnmMgr_Formation1178, BtlEnmMgr_Formation1179,
    BtlEnmMgr_Formation1180, BtlEnmMgr_Formation1181, BtlEnmMgr_Formation1182, BtlEnmMgr_Formation1183,
    BtlEnmMgr_Formation1184, BtlEnmMgr_Formation1185, BtlEnmMgr_Formation1186, BtlEnmMgr_Formation1187,
    BtlEnmMgr_Formation1188, BtlEnmMgr_Formation1189, BtlEnmMgr_Formation1190, BtlEnmMgr_Formation1191,
    BtlEnmMgr_Formation1192, BtlEnmMgr_Formation1193, BtlEnmMgr_Formation1194, BtlEnmMgr_Formation1195,
    BtlEnmMgr_Formation1196, BtlEnmMgr_Formation1197, BtlEnmMgr_Formation1198, BtlEnmMgr_Formation1199,
    BtlEnmMgr_Formation1200, BtlEnmMgr_Formation1201, BtlEnmMgr_Formation1202, BtlEnmMgr_Formation1203,
    BtlEnmMgr_Formation1204, BtlEnmMgr_Formation1205, BtlEnmMgr_Formation1206, BtlEnmMgr_Formation1207,
    BtlEnmMgr_Formation1208, BtlEnmMgr_Formation1209, BtlEnmMgr_Formation1210, BtlEnmMgr_Formation1211,
    BtlEnmMgr_Formation1212, BtlEnmMgr_Formation1213, BtlEnmMgr_Formation1214, BtlEnmMgr_Formation1215,
    BtlEnmMgr_Formation1216, BtlEnmMgr_Formation1217, BtlEnmMgr_Formation1218, BtlEnmMgr_Formation1219,
    BtlEnmMgr_Formation1220, BtlEnmMgr_Formation1221, BtlEnmMgr_Formation1222, BtlEnmMgr_Formation1223,
    BtlEnmMgr_Formation1224, BtlEnmMgr_Formation1225, BtlEnmMgr_Formation1226, BtlEnmMgr_Formation1227,
    BtlEnmMgr_Formation1228, BtlEnmMgr_Formation1229, BtlEnmMgr_Formation1230, BtlEnmMgr_Formation1231,
    BtlEnmMgr_Formation1232, BtlEnmMgr_Formation1233, BtlEnmMgr_Formation1234, BtlEnmMgr_Formation1235,
    BtlEnmMgr_Formation1236, BtlEnmMgr_Formation1237, BtlEnmMgr_Formation1238, BtlEnmMgr_Formation1239,
    BtlEnmMgr_Formation1240, BtlEnmMgr_Formation1241, BtlEnmMgr_Formation1242, BtlEnmMgr_Formation1243,
    BtlEnmMgr_Formation1244, BtlEnmMgr_Formation1245, BtlEnmMgr_Formation1246, BtlEnmMgr_Formation1247,
    BtlEnmMgr_Formation1248, BtlEnmMgr_Formation1249, BtlEnmMgr_Formation1250, BtlEnmMgr_Formation1251,
    BtlEnmMgr_Formation1252, BtlEnmMgr_Formation1253, BtlEnmMgr_Formation1254, BtlEnmMgr_Formation1255,
    BtlEnmMgr_Formation1256, BtlEnmMgr_Formation1257, BtlEnmMgr_Formation1258, BtlEnmMgr_Formation1259,
    BtlEnmMgr_Formation1260, BtlEnmMgr_Formation1261, BtlEnmMgr_Formation1262, BtlEnmMgr_Formation1263,
    BtlEnmMgr_Formation1264, BtlEnmMgr_Formation1265, BtlEnmMgr_Formation1266, BtlEnmMgr_Formation1267,
    BtlEnmMgr_Formation1268, BtlEnmMgr_Formation1269, BtlEnmMgr_Formation1270, BtlEnmMgr_Formation1271,
    BtlEnmMgr_Formation1272, BtlEnmMgr_Formation1273, BtlEnmMgr_Formation1274,
};
static const TaskHandle* BtlEnmMgr_SubTasks[60] = {
    NULL,
    &data_ov009_021230d4,
    &data_ov009_0212325c,
    &data_ov009_021247e0,
    &data_ov009_02123368,
    &data_ov010_0212922c,
    &data_ov011_0212c130,
    &data_ov009_021234cc,
    &data_ov009_02123b30,
    &data_ov009_02122bfc,
    &data_ov012_02127940,
    &data_ov013_02127510,
    &data_ov009_02123d5c,
    &data_ov009_02122970,
    &data_ov009_02123670,
    &data_ov014_021348f0,
    &data_ov009_02122df4,
    &Tsk_BtlEnm026_RG,
    &Tsk_BtlEnm026_RG,
    &Tsk_BtlEnm026_RG,
    &Tsk_BtlEnm026_RG,
    &Tsk_BtlEnm026_RG,
    &Tsk_BtlEnm026_RG,
    &Tsk_BtlEnm026_RG,
    &Tsk_BtlEnm026_RG,
    &Tsk_BtlEnm026_RG,
    &Tsk_BtlEnm026_RG,
    &Tsk_BtlEnm026_RG,
    &Tsk_BtlEnm026_RG,
    &Tsk_BtlEnm026_RG,
    &data_ov009_021240b8,
    &data_ov009_02124584,
    &data_ov018_020fed68,
    &data_ov018_020ff1f8,
    &Tsk_Boss01_RG,
    &data_ov017_02141650,
    &data_ov017_02141c2c,
    &data_ov017_02141dc4,
    &data_ov017_02141e4c,
    &data_ov017_02141f14,
    &data_ov017_02141ff8,
    &data_ov017_02141f94,
    &data_ov017_02141fb0,
    &data_ov017_02142618,
    &data_ov017_02142650,
    &data_ov017_0214273c,
    &data_ov017_02142764,
    NULL,
    &data_ov019_020fa4a8,
    &data_ov020_020f6f5c,
    NULL,
    &data_ov020_020f762c,
    NULL,
    &data_ov022_020f59b4,
    NULL,
    NULL,
    &data_ov024_020f6710,
    NULL,
    &data_ov024_020f68a8,
    &data_ov021_020f785c,
};
const TaskHandle* BtlEnmMgr_MainTasks[60] = {
    &data_ov009_02122e20,
    &data_ov009_021230f0,
    &data_ov009_021232ac,
    &data_ov009_0212481c,
    &data_ov009_02123374,
    &data_ov010_021292e8,
    &data_ov011_0212c448,
    &data_ov009_02123540,
    &data_ov009_02123b6c,
    &data_ov009_02122c2c,
    &data_ov012_0212795c,
    &data_ov013_02127528,
    &data_ov009_02123d78,
    &data_ov009_021229a0,
    &data_ov009_021236a0,
    &data_ov014_0213493c,
    &data_ov009_02122e14,
    &Tsk_BtlEnm026_UG,
    &Tsk_BtlEnm026_UG,
    &Tsk_BtlEnm026_UG,
    &Tsk_BtlEnm026_UG,
    &Tsk_BtlEnm026_UG,
    &Tsk_BtlEnm026_UG,
    &Tsk_BtlEnm026_UG,
    &Tsk_BtlEnm026_UG,
    &Tsk_BtlEnm026_UG,
    &Tsk_BtlEnm026_UG,
    &Tsk_BtlEnm026_UG,
    &Tsk_BtlEnm026_UG,
    &Tsk_BtlEnm026_UG,
    &data_ov009_021240f8,
    &data_ov009_0212459c,
    NULL,
    &data_ov018_020ff104,
    &Tsk_Boss01_UG,
    NULL,
    &data_ov017_02141c48,
    &data_ov017_02141de0,
    &data_ov017_02141e68,
    NULL,
    NULL,
    NULL,
    &data_ov017_02141fcc,
    &data_ov017_02142634,
    &data_ov017_021426c4,
    &data_ov017_02142748,
    &data_ov017_02142790,
    &data_ov017_021427ac,
    &data_ov019_020fa734,
    &data_ov020_020f6f90,
    &data_ov020_020f7070,
    &data_ov021_020f769c,
    &data_ov021_020f78ec,
    &data_ov022_020f5a48,
    &data_ov020_020f7644,
    &data_ov024_020f674c,
    NULL,
    &data_ov024_020f68d8,
    NULL,
    NULL,
};
u8        BtlEnmMgr_Work[4];
static u8 BtlEnmMgr_Flags[4];
static u8 BtlEnmMgr_Targets[12];
static u8 BtlEnmMgr_Pools[12];
