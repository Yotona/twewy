#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss16.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Battle/Partner/Beat.h"
#include "Battle/Partner/Joshua.h"
#include "Battle/Partner/Shiki.h"
#include "Battle/Tasks/BtlCutIn.h"
#include "Battle/Tasks/BtlFeat.h"
#include "Display.h"
#include "Engine/Core/Memory.h"
#include "Engine/EasyTask.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Sound/SndMgr.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "FixedPoint.h"
#include "SpriteMgr.h"
#include <nitro/gx.h>
#include <nitro/mi/cpumem.h>
#include <nitro/reg.h>

typedef struct BtlActSpArgs {
    union {
        struct {
            u16 character, level;
        };

        u32 selection;
    };

    s32 skipFeature;
} BtlActSpArgs; // Size: 0x8

typedef struct BtlActSp {
    /* 0x00 */ u32 taskId;
    /* 0x04 */ void (*update)(struct BtlActSp*);
    /* 0x08 */ s16          phase;
    /* 0x0A */ s16          timer;
    /* 0x0C */ BtlActSpArgs args;
    /* 0x14 */ s32          active;
} BtlActSp; // Size: 0x18

typedef struct BtlActSpCutins {
    const TaskHandle* entries[3];
} BtlActSpCutins;

typedef struct BtlActSpFeatures {
    const TaskHandle* entries[3][3];
} BtlActSpFeatures;

typedef struct BtlActSpAttackTable {
    u16 entries[3][3];
} BtlActSpAttackTable;

static s32 BtlActSp00_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlActSp00 = {"Tsk_BtlActSp00", BtlActSp00_RunTask, sizeof(BtlActSp)};

u8   BtlActSp00_Character;
u8   BtlActSp00_Level;
s32  BtlActSp00_Unused;
BOOL BtlActSp00_Released;

static void BtlActSp00_StateRun(BtlActSp*);

static const BtlActSpCutins BtlActSp00_CutIns = {
    {&Tsk_BtlCutIn00, &Tsk_BtlCutIn01, &Tsk_BtlCutIn02}
};
static const BtlActSpAttackTable BtlActSp00_SubAttacks = {
    {{34, 36, 38}, {40, 42, 44}, {46, 48, 50}}
};
static const BtlActSpAttackTable BtlActSp00_MainAttacks = {
    {{33, 35, 37}, {39, 41, 43}, {45, 47, 49}}
};
static const BtlActSpFeatures BtlActSp00_Features = {
    {{&Tsk_BtlFeat00, &Tsk_BtlFeat01, &Tsk_BtlFeat02},
     {&Tsk_BtlFeat10, &Tsk_BtlFeat11, &Tsk_BtlFeat12},
     {&Tsk_BtlFeat20, &Tsk_BtlFeat21, &Tsk_BtlFeat22.handle}}
};

static void BtlActSp00_ClearUnused(void) {
    BtlActSp00_Unused = 0;
}

static void BtlActSp00_SetUpdate(BtlActSp* self, void (*update)(BtlActSp*)) {
    self->update = update;
    self->phase  = 0;
    self->timer  = 0;
}

/// Hits every enemy on both screens with the fusion attack of `character` and `level`, and heals the team by 20%,
/// 50% or 100% of its HP.
// Nonmatching: extra s16 narrowing
static void BtlActSp00_HitAndHeal(u16 character, u16 level) {
    BtlActSpAttackTable subAttacks  = BtlActSp00_SubAttacks;
    BtlActSpAttackTable mainAttacks = BtlActSp00_MainAttacks;
    BattleActor*        mainActor   = gBattle->player;
    BattleAttackArgs    args;

    args.power             = mainActor->attack;
    args.powerPercent      = 100;
    args.effectPercent     = 100;
    args.comboFrames       = 90;
    BattleEnemyActor* unit = BtlList_GetHead(&gBattle->enemiesSub);
    if (unit) {
        u16 attack = subAttacks.entries[character][level];
        do {
            BattleActor* owner = gBattle->partner;
            BtlHit_AttackActor(BtlHit_GetAttackInfo(attack), &owner->baseArgs, &unit->actor, owner->position.x);
            unit = BtlList_GetNext(&unit->node);
        } while (unit);
    }
    unit = BtlList_GetHead(&gBattle->enemiesMain);
    if (unit) {
        u16 attack = mainAttacks.entries[character][level];
        do {
            BattleActor* owner = gBattle->player;
            BtlHit_AttackActor(BtlHit_GetAttackInfo(attack), &args, &unit->actor, owner->position.x);
            unit = BtlList_GetNext(&unit->node);
        } while (unit);
    }
    s16 heal;
    switch (level) {
        case 0:
            heal = gBattle->teamMaxHp * 20 / 100;
            break;
        case 1:
            heal = gBattle->teamMaxHp * 50 / 100;
            break;
        case 2:
            heal = gBattle->teamMaxHp * 100 / 100;
            break;
    }
    s32 missing = gBattle->teamMaxHp - gBattle->teamHp;
    if (missing < heal) {
        heal = missing;
    }
    s32 rounded = heal + ((u32)heal >> 31);
    BtlMgr_AddTeamHp(0, (heal & 1) + (rounded >> 1));
    BtlMgr_AddTeamHp(1, (s16)((rounded << 15) >> 16));
    BtlActor_ClearPeriodicEffect(gBattle->partner);
    BtlActor_ClearPeriodicEffect(gBattle->player);
}

/// Sets up both screens' backgrounds, blending and windows for the cut-in.
// Nonmatching: regswap
static void BtlActSp00_InitDisplay(void) {
    Display_SetMainBrightness(16);
    Display_SetSubBrightness(16);
    Display_CommitSynced();
    g_DisplaySettings.unk_000 = 0;
    GX_SetDispSelect(GX_DISP_SELECT_SUB_MAIN);
    g_DisplaySettings.controls[0].dispMode  = GX_DISPMODE_GRAPHICS;
    g_DisplaySettings.controls[0].bgMode    = GX_BGMODE_0;
    g_DisplaySettings.controls[0].dimension = GX2D3D_MODE_3D;
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX2D3D_MODE_3D);
    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 0, 1, 0, 0x4004);
    Display_InitMainBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 2, 3, 1, 0x420C);
    Display_InitMainBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 4, 1, 1, 0x404);
    g_DisplaySettings.engineState[0].bgSettings[0].priority = 1;
    g_DisplaySettings.engineState[0].bgSettings[1].priority = 2;
    g_DisplaySettings.engineState[0].bgSettings[2].priority = 2;
    g_DisplaySettings.engineState[0].bgSettings[3].priority = 3;
    g_DisplaySettings.engineState[0].bgSettings[0].mosaic   = 0;
    g_DisplaySettings.engineState[0].bgSettings[1].mosaic   = 0;
    g_DisplaySettings.engineState[0].bgSettings[2].mosaic   = 0;
    g_DisplaySettings.engineState[0].bgSettings[3].mosaic   = 0;
    Display_SetMainLayers(0x1F);
    g_DisplaySettings.controls[1].bgMode = GX_BGMODE_0;
    GXs_SetGraphicsMode(GX_BGMODE_0);
    Display_InitSubBG0(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_256, 6, 5, 0, 0x4694);
    Display_InitSubBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_256, 0, 1, 0, 0x4084);
    Display_InitSubBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_256, 2, 3, 1, 0x428C);
    Display_InitSubBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_256, 4, 5, 1, 0x494);
    g_DisplaySettings.engineState[1].bgSettings[0].priority = 1;
    g_DisplaySettings.engineState[1].bgSettings[1].priority = 2;
    g_DisplaySettings.engineState[1].bgSettings[2].priority = 2;
    g_DisplaySettings.engineState[1].bgSettings[3].priority = 3;
    g_DisplaySettings.engineState[1].bgSettings[0].mosaic   = 0;
    g_DisplaySettings.engineState[1].bgSettings[1].mosaic   = 0;
    g_DisplaySettings.engineState[1].bgSettings[2].mosaic   = 0;
    g_DisplaySettings.engineState[1].bgSettings[3].mosaic   = 0;
    Display_SetSubLayers(0x1E);
    g_DisplaySettings.engineState[0].blendMode = 1;
    Display_SetBlendLayers(0, 1, 0x3E);
    Display_SetBlendCoeffs(0, 6, 10);
    g_DisplaySettings.engineState[1].blendMode = 1;
    Display_SetBlendLayers(1, 1, 0x3E);
    Display_SetBlendCoeffs(1, 6, 10);
    g_DisplaySettings.controls[0].windows |= 4;
    g_DisplaySettings.engineState[0].windowObj            = 8;
    g_DisplaySettings.engineState[0].windowObjEffects     = 0;
    g_DisplaySettings.engineState[0].windowOutside        = 0x17;
    g_DisplaySettings.engineState[0].windowOutsideEffects = 0;
    g_DisplaySettings.controls[1].windows |= 4;
    g_DisplaySettings.engineState[1].windowObj            = 8;
    g_DisplaySettings.engineState[1].windowObjEffects     = 0;
    g_DisplaySettings.engineState[1].windowOutside        = 0x17;
    g_DisplaySettings.engineState[1].windowOutsideEffects = 0;
    Display_Commit();
}

/// Restores the blending and windows after a cut-in that had no feature.
static void BtlActSp00_ResetWindows(void) {
    g_DisplaySettings.engineState[0].blendMode = 1;
    Display_SetBlendLayers(0, 1, 0x3E);
    Display_SetBlendCoeffs(0, 6, 10);
    g_DisplaySettings.engineState[1].blendMode = 1;
    Display_SetBlendLayers(1, 1, 0x3E);
    Display_SetBlendCoeffs(1, 6, 10);
    g_DisplaySettings.controls[0].windows |= 4;
    g_DisplaySettings.engineState[0].windowObj            = 0;
    g_DisplaySettings.engineState[0].windowObjEffects     = 0;
    g_DisplaySettings.engineState[0].windowOutside        = 0x1F;
    g_DisplaySettings.engineState[0].windowOutsideEffects = 0;
    g_DisplaySettings.controls[1].windows |= 4;
    g_DisplaySettings.engineState[1].windowObj            = 0;
    g_DisplaySettings.engineState[1].windowObjEffects     = 0;
    g_DisplaySettings.engineState[1].windowOutside        = 0x1F;
    g_DisplaySettings.engineState[1].windowOutsideEffects = 0;
    Display_Commit();
}

/// Fades both screens out and stops the fields and the sandstorm, then sets up the cut-in display.
// Nonmatching: regswap
static void BtlActSp00_StateFadeOut(BtlActSp* self) {
    s16 phase = self->phase;

    switch (phase) {
        case 0:
            SndMgr_PlaySEWithPan(SEIDX_SE_FINISHMOVE, 128);
            EasyFade_FadeBothDisplays(2, 16, FX32_ONE);
            gBattle->flags |= BATTLE_FLAG_FIELDS_STOPPED;
            gBattle->flags |= BATTLE_FLAG_SANDSTORM_STOPPED;
            self->phase++;
            return;
        case 1:
            if (gBattle->flags & BATTLE_FLAG_SANDSTORM) {
                return;
            }
            if (gBattle->stages[0].flags & BATTLE_STAGE_FLAG_BG_IN_USE) {
                return;
            }
            if (gBattle->stages[1].flags & BATTLE_STAGE_FLAG_BG_IN_USE) {
                return;
            }
            BtlActSp00_InitDisplay();
            BtlActSp00_SetUpdate(self, BtlActSp00_StateRun);
            return;
    }
}

/// Runs the cut-in, then the feature, then the hit, and ends the special.
static void BtlActSp00_StateRun(BtlActSp* self) {
    BtlActSpCutins   cutins   = BtlActSp00_CutIns;
    BtlActSpFeatures features = BtlActSp00_Features;

    switch (self->phase) {
        case 0:
            PaletteMgr_UnknownLoop(g_PaletteManagers[1]);
            gBattle->flags |= BATTLE_FLAG_NO_PAUSE;
            gBattle->specialFreeze = 1;
            gBattle->psychCasting  = 0;
            EasyTask_CleanupAllTasks(&gBattle->psychPool);
            Mem_ValidateSequences(&gMainHeap);
            if (self->args.character == 3) {
                self->taskId = BtlCutIn00_CreateKariyaYashiroTask(&gBattle->specialPool);
            } else {
                self->taskId =
                    EasyTask_CreateTask(&gBattle->specialPool, cutins.entries[self->args.level], NULL, 0, NULL, NULL);
            }
            self->phase++;
            BtlCutIn_SetSpecialKind(1);
            BtlFeat_HaltEnm();
            return;
        case 1:
            if (EasyTask_ValidateTaskId(&gBattle->specialPool, &self->taskId)) {
                return;
            }
            gBattle->specialFreeze = 0;
            gBattle->unk3D888      = 1;
            gBattle->flags |= BATTLE_FLAG_FEAT;
            BtlFeat_SaveEnmPos();
            if (self->args.skipFeature) {
                self->phase++;
                return;
            }
            if (self->args.character == 3) {
                self->taskId = EasyTask_CreateTask(&gBattle->specialPool, &Tsk_BtlFeat30, NULL, 0, NULL, NULL);
            } else {
                self->taskId = EasyTask_CreateTask(
                    &gBattle->specialPool, features.entries[self->args.character][self->args.level], NULL, 0, NULL, NULL);
            }
            self->phase++;
            self->timer = 2;
            return;
        case 2:
            if (EasyTask_ValidateTaskId(&gBattle->specialPool, &self->taskId)) {
                return;
            }
            BtlActSp00_Released = TRUE;
            self->phase++;
            self->timer--;
            if (self->timer) {
                return;
            }
            PaletteMgr_UnknownLoop(g_PaletteManagers[1]);
            return;
        case 3:
            if (EasyTask_ValidateTaskId(&gBattle->specialPool, &self->taskId)) {
                return;
            }
            gBattle->flags &= ~BATTLE_FLAG_FEAT;
            BtlFeat_RestoreEnmPos();
            gBattle->unk3D888 = 0;
            self->phase++;
            self->timer = 0;
            gBattle->flags &= ~BATTLE_FLAG_FIELDS_STOPPED;
            gBattle->flags &= ~BATTLE_FLAG_SANDSTORM_STOPPED;
            BtlStage_StartFieldTasks(1);
            BtlStage_StartSandstorm();
            if (self->args.character == 3) {
                return;
            }
            EasyFade_FadeBothDisplays(0, 0, 2048);
            return;
        case 4:
            if (self->args.character == 3) {
                if (self->timer == 0) {
                    BattleEnemyActor* unit  = BtlList_GetHead(&gBattle->enemiesSub);
                    BattleActor*      owner = gBattle->partner;
                    BtlHit_AttackCharacter(BtlHit_GetAttackInfo(301), &unit->actor.baseArgs, owner->position.x);
                    unit  = BtlList_GetHead(&gBattle->enemiesMain);
                    owner = gBattle->player;
                    BtlHit_AttackCharacter(BtlHit_GetAttackInfo(302), &unit->actor.baseArgs, owner->position.x);
                }
                gBattle->flags &= ~BATTLE_FLAG_NO_PAUSE;
                self->active = FALSE;
                EasyFade_FadeBothDisplays(0, 0, 2048);
                self->timer++;
                return;
            }
            if (self->args.skipFeature == FALSE) {
                BtlActSp00_HitAndHeal(self->args.character, self->args.level);
            } else {
                BtlActSp00_ResetWindows();
            }
            gBattle->flags &= ~BATTLE_FLAG_NO_PAUSE;
            self->active = FALSE;
            return;
    }
}

// Nonmatching: instruction reordering
static s32 BtlActSp00_Init(TaskPool* pool, Task* task, void* args) {
    BtlActSp*     self  = task->data;
    BtlActSpArgs* spawn = args;

    gBattle->flags |= BATTLE_FLAG_SPECIAL;
    MI_CpuSet(self, 0, sizeof(*self));
    BtlActSp00_Released    = FALSE;
    self->args.selection   = spawn->selection;
    self->args.skipFeature = spawn->skipFeature;
    BtlActSp00_Level       = spawn->level;
    BtlActSp00_Character   = self->args.character;
    self->active           = TRUE;
    BtlActSp00_SetUpdate(self, BtlActSp00_StateFadeOut);
    return 1;
}

static s32 BtlActSp00_Update(TaskPool* pool, Task* task, void* args) {
    BtlActSp* self = task->data;

    if (self->update) {
        self->update(self);
    }
    return self->active;
}

static s32 BtlActSp00_Render(TaskPool* pool, Task* task, void* args) {
    return 1;
}

static s32 BtlActSp00_Release(TaskPool* pool, Task* task, void* args) {
    EasyTask_CleanupAllTasks(&gBattle->specialPool);
    BtlFeat_RestoreEnmPos();
    gBattle->flags &= ~BATTLE_FLAG_SPECIAL;
    gBattle->flags &= ~BATTLE_FLAG_SPECIAL_LOCKED;
    Mem_ValidateSequences(&gMainHeap);
    return 1;
}

static s32 BtlActSp00_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlActSp00_Init,
        .update     = BtlActSp00_Update,
        .render     = BtlActSp00_Render,
        .cleanup    = BtlActSp00_Release,
    };

    return stages.iter[stage](pool, task, args);
}

void BtlActSp00_Spawn(TaskPool* pool, u16 level) {
    BtlActSpArgs args;
    u16          character;

    switch (gBattle->partnerId) {
        case 1:
            character = 1;
            break;
        case 2:
            character = 2;
            break;
        default:
        case 0:
            character = 0;
            break;
    }
    args.level       = level;
    args.character   = character;
    args.skipFeature = FALSE;
    EasyTask_CreateTask(pool, &Tsk_BtlActSp00, NULL, 0, NULL, &args);
}

s32 BtlActSp00_SpawnCutInOnly(TaskPool* pool, s32 character) {
    BtlActSpArgs args;

    switch (character) {
        case 1:
            args.character = 1;
            break;
        case 2:
            args.character = 2;
            break;
        default:
        case 0:
            args.character = 0;
            break;
    }
    args.level       = 1;
    args.skipFeature = TRUE;
    return EasyTask_CreateTask(pool, &Tsk_BtlActSp00, NULL, 0, NULL, &args);
}

s32 BtlActSp00_SpawnKariyaYashiro(TaskPool* pool) {
    BtlActSpArgs args;

    args.character     = 3;
    args.level         = 0;
    args.skipFeature   = FALSE;
    BattleActor* owner = gBattle->partner;
    owner->flags &= ~ACTOR_FLAG_GUARDING;
    return EasyTask_CreateTask(pool, &Tsk_BtlActSp00, NULL, 0, NULL, &args);
}
