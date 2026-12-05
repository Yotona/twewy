#include "Battle/BattleRegion.h"

#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Tasks/BtlField.h"
#include "Display.h"
#include "Engine/Core/DMA.h"
#include "Engine/EasyTask.h"
#include "Engine/File/DatMgr.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/ScreenMapper.h"
#include "Engine/Resources/TexVram.h"
#include "FixedPoint.h"
#include "Save/Savefile.h"

#include <nitro/gx/gx_bg.h>
#include <nitro/math.h>
#include <nitro/mi/cpumem.h>

/// The task data of the field background: the camera it follows, its resources, the two floor strips and the
/// background script state (`bgScript`) holding the palettes, tiles and animated tiles its script loaded.
typedef struct BtlFieldUG {
    /* 0x00 */ BattleStage*     stage;
    /* 0x04 */ Data*            data;
    /* 0x08 */ BgResource*      charResA;
    /* 0x0C */ BgResource*      charResB;
    /* 0x10 */ PaletteResource* palette;
    /* 0x14 */ ScreenMapEntry   rowMaps[2];
    /* 0x64 */ const void*      rowData[4]; // graphic data of each of the four floor strips
    /* 0x74 */ s16              timer;      // fade-in timer, 0 = idle
    /* 0x76 */ s16              unk_76;
    /* 0x78 */ void (*update)(struct BtlFieldUG* self);
    /* 0x7C */ BattleBgScriptState bgScript;
} BtlFieldUG; // Size: 0x108

static s32 BtlField_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlField_UG = {"Tsk_BtlField_UG", BtlField_UG_RunTask, sizeof(BtlFieldUG)};

/// Resets the fade timer and swaps in the background's scroll-update callback.
static void BtlField_UG_SetUpdate(BtlFieldUG* state, void (*update)(BtlFieldUG*)) {
    state->update = update;
    state->unk_76 = 0;
    state->timer  = 0;
}

/// Sets BG1 and BG2 of the main engine up as the two text layers the floor strips are drawn on.
static void BtlField_UG_InitDisplay(void) {
    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 0, 1, 0, 0x4004);
    Display_InitMainBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 2, 3, 1, 0x420C);
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG1].priority = 2;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG2].priority = 2;
    g_DisplaySettings.controls[DISPLAY_MAIN].layers |= LAYER_BG1 | LAYER_BG2;
}

/// Runs the background script that the save's battle index picks (the first one if it is out of range).
static void BtlField_UG_RunBgScript(BtlFieldUG* state, const BattleBgScriptWord** scripts, u16 count) {
    u16 index = gSaveData.unk_3232;

    if (scripts) {
        if (index >= count) {
            index = 0;
        }
        BtlBgScript_Run(&state->bgScript, scripts[index], state->data);
    }
}

/// Eases the camera's view point toward its target (ignoring drifts that are too small to see), keeping it inside the
/// floor's bounds.
static void BtlField_UG_EaseCamera(BattleStage* camera) {
    s32 dx = (camera->targetX - camera->viewX) >> 5;
    s32 dy = (camera->targetY - camera->focusY) >> 5;
    s32 dz = (camera->targetZ - camera->focusZ) >> 2;

    if (ABS(dx) < 0x666) {
        dx = 0;
    }
    if (ABS(dy) < 0x666) {
        dy = 0;
    }
    if (ABS(dz) < 0x666) {
        dz = 0;
    }

    camera->viewX += dx;
    camera->focusY += dy;
    camera->focusZ += dz;
    camera->viewY = camera->panOffsetY + camera->focusY + camera->focusZ;

    s32 xMin = camera->left + I2F(128);
    s32 xMax = camera->left - I2F(128) + camera->width;
    s32 yMin = camera->top + I2F(96) + camera->viewTop;
    s32 yMax = camera->height + (camera->top - I2F(80));
    if (camera->viewX < xMin) {
        camera->viewX = xMin;
    } else if (camera->viewX > xMax) {
        camera->viewX = xMax;
    }
    if (camera->viewY < yMin) {
        camera->viewY = yMin;
    } else if (camera->viewY > yMax) {
        camera->viewY = yMax;
    }
    camera->viewX += camera->shakeX;
    camera->viewY += camera->shakeY + camera->shakeZ;
}

/// Scrolls the two floor strips to the camera's view position.
static void BtlField_UG_ScrollRows(BtlFieldUG* state) {
    Display_SetBGOffset(state->rowMaps[0].engineId, state->rowMaps[0].bgLayer, state->stage->viewX - I2F(128),
                        state->stage->viewY - I2F(96));
    Display_SetBGOffset(state->rowMaps[1].engineId, state->rowMaps[1].bgLayer, state->stage->viewX - I2F(384),
                        state->stage->viewY - I2F(96));
}

/// Fades the background in with the battle's transition, then hands the task to the live update.
static void BtlField_UG_UpdateIntro(BtlFieldUG* state) {
    if (state->timer == 0) {
        if (state->stage->fieldId == 2 || state->stage->fieldId == 30) {
            state->stage->panOffsetY /= 4;
        }
        state->timer = 100;
    }
    if (state->timer > 0) {
        func_02026590(&state->stage->panOffsetY, 0, state->timer);
        state->timer--;
    }
    if (state->timer <= 0) {
        BtlField_UG_SetUpdate(state, NULL);
    }
}

/// Fetches the background's resources and seeds the tilemaps.
static s32 BtlField_UG_Init(TaskPool* pool, Task* task, void* args) {
    BtlFieldUG*          state     = task->data;
    const u16*           skipIntro = args;
    const BtlFieldDefUG* def;

    MI_CpuSet(state, 0, sizeof(*state));
    BtlField_UG_InitDisplay();
    state->stage = &gBattle->stages[0];
    state->stage->flags |= BATTLE_STAGE_FLAG_BG_IN_USE;

    def = &BtlField_UG_Defs[state->stage->fieldId];
    BtlBgScript_Init(&state->bgScript, 0, def->iden);

    state->data     = DatMgr_LoadPackEntry(1, NULL, 0, def->iden, def->charPack, 0);
    void* palData   = Data_GetPackEntryData(state->data, def->paletteIndex);
    void* charDataA = Data_GetPackEntryData(state->data, def->charIndexA);
    void* charDataB = Data_GetPackEntryData(state->data, def->charIndexB);

    state->palette = PaletteMgr_AllocPalette(g_PaletteManagers[DISPLAY_MAIN], palData, 0, 0, def->palCount);
    state->charResA =
        BgResMgr_AllocChar32(g_BgResourceManagers[DISPLAY_MAIN], charDataA,
                             g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG1].charBase, 0, def->charCountA);
    state->charResB =
        BgResMgr_AllocChar32(g_BgResourceManagers[DISPLAY_MAIN], charDataB,
                             g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[DISPLAY_BG2].charBase, 0, def->charCountB);
    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_MAIN], state->palette);
    DMA_Flush();

    BtlField_UG_RunBgScript(state, def->scripts, def->scriptCount);
    DatMgr_ReleaseData(state->data);

    state->data = DatMgr_LoadPackEntry(1, NULL, 0, def->iden, def->rowPack, 0);
    // The strips start after the 4-byte header of their pack entries.
    state->rowData[0] = BtlEnmAnim_GetTiles(state->data, def->rowIndex0);
    state->rowData[1] = BtlEnmAnim_GetTiles(state->data, def->rowIndex1);
    state->rowData[2] = BtlEnmAnim_GetTiles(state->data, def->rowIndex2);
    state->rowData[3] = BtlEnmAnim_GetTiles(state->data, def->rowIndex3);

    func_0200d1d8(&state->rowMaps[0], 0, 1, NULL, state->rowData, 1, 2);
    func_0200d1d8(&state->rowMaps[1], 0, 2, NULL, &state->rowData[2], 1, 2);
    func_0200d858(&state->rowMaps[0], 0, 0, NULL);
    func_0200d858(&state->rowMaps[1], 0, 0, NULL);

    if (*skipIntro == FALSE) {
        BtlField_Fore_Spawn(state->stage->fieldId);
        state->stage->viewX  = state->stage->targetX;
        state->stage->focusY = state->stage->targetY;
        state->stage->focusZ = state->stage->targetZ;
        BtlField_UG_SetUpdate(state, BtlField_UG_UpdateIntro);
    } else {
        state->stage->panOffsetY = 0;
        BtlField_UG_SetUpdate(state, NULL);
    }
    BtlField_UG_ScrollRows(state);
    return 1;
}

/// Advances the background every frame.
static s32 BtlField_UG_Update(TaskPool* pool, Task* task, void* args) {
    BtlFieldUG* state = task->data;

    if (gBattle->flags & BATTLE_FLAG_FIELDS_STOPPED) {
        return 0;
    }
    if (state->update) {
        state->update(state);
    }
    BtlBgScript_Update(&state->bgScript);
    BtlField_UG_EaseCamera(state->stage);
    return 1;
}

/// Re-parks the background behind the camera.
static s32 BtlField_UG_Render(TaskPool* pool, Task* task, void* args) {
    BtlField_UG_ScrollRows(task->data);
    return 1;
}

/// Releases the background's resources.
static s32 BtlField_UG_Release(TaskPool* pool, Task* task, void* args) {
    BtlFieldUG* state = task->data;

    BgResMgr_ReleaseChar(g_BgResourceManagers[DISPLAY_MAIN], state->charResA);
    BgResMgr_ReleaseChar(g_BgResourceManagers[DISPLAY_MAIN], state->charResB);
    PaletteMgr_ReleaseResource(g_PaletteManagers[DISPLAY_MAIN], state->palette);
    ScreenMapper_UnbindLayer(0, 1);
    ScreenMapper_UnbindLayer(0, 2);
    BtlBgScript_Release(&state->bgScript);
    DatMgr_ReleaseData(state->data);
    state->stage->flags &= ~BATTLE_STAGE_FLAG_BG_IN_USE;
    return 1;
}

static s32 BtlField_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlField_UG_Init,
        .update     = BtlField_UG_Update,
        .render     = BtlField_UG_Render,
        .cleanup    = BtlField_UG_Release,
    };

    return stages.iter[stage](pool, task, args);
}
