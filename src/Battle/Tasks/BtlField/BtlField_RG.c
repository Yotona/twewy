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
#include <nitro/mi/cpumem.h>

typedef struct BtlFieldRG {
    /* 0x00 */ BattleStage*     stage;
    /* 0x04 */ Data*            data;
    /* 0x08 */ PaletteResource* palette;
    /* 0x0C */ BgResource*      charResA;
    /* 0x10 */ BgResource*      charResB;
    /* 0x14 */ ScreenMapEntry   rowMaps[2];
    /* 0x64 */ const void*      rowData[2];
    /* 0x6C */ BOOL             hasExtra; // the third strip is in use
    /* 0x70 */ BgResource*      extraChars;
    /* 0x74 */ ScreenMapEntry   extraMap;
    /* 0x9C */ const void*      extraData[2];
    /* 0xA4 */ s16              timer; // fade-in timer, 0 = idle
    /* 0xA6 */ s16              unk_A6;
    /* 0xA8 */ void (*update)(struct BtlFieldRG* self);
    /* 0xAC */ BattleBgScriptState bgScript;
} BtlFieldRG; // Size: 0x138

static s32 BtlField_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlField_RG = {"Tsk_BtlField_RG", BtlField_RG_RunTask, sizeof(BtlFieldRG)};

/// Resets the fade timer and swaps in the background's scroll-update callback.
static void BtlField_RG_SetUpdate(BtlFieldRG* state, void (*update)(BtlFieldRG*)) {
    state->update = update;
    state->unk_A6 = 0;
    state->timer  = 0;
}

/// Sets BG1 and BG2 of the sub engine up as the two text layers the floor strips are drawn on.
static void BtlField_RG_InitDisplay(void) {
    Display_InitSubBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_256, 0, 1, 0, 0x4084);
    Display_InitSubBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_256, 2, 3, 1, 0x428C);
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[DISPLAY_BG1].priority = 2;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[DISPLAY_BG2].priority = 2;
    g_DisplaySettings.controls[DISPLAY_SUB].layers |= LAYER_BG1 | LAYER_BG2;
}

/// Runs the background script that the save's battle index picks (the first one if it is out of range).
static void BtlField_RG_RunBgScript(BtlFieldRG* state, const BattleBgScriptWord** scripts, u16 count) {
    u16 index = gSaveData.unk_3232;

    if (scripts) {
        if (index >= count) {
            index = 0;
        }
        BtlBgScript_Run(&state->bgScript, scripts[index], state->data);
    }
}

/// Loads the characters of the third strip. Returns NULL when the background has none.
static BgResource* BtlField_RG_LoadExtraChars(BtlFieldRG* state, u8 index) {
    BgResource* result = NULL;

    if (index != 0xFF) {
        const BtlFieldExtraRG* extra = &BtlField_RG_Extras[index];
        void*                  chars = Data_GetPackEntryData(state->data, extra->charPack);

        result = BgResMgr_AllocCharExtended(g_BgResourceManagers[DISPLAY_SUB], chars,
                                            g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[DISPLAY_BG0].charBase, 0,
                                            extra->charCount);
    }
    return result;
}

/// Sets the third strip up on BG0. Returns FALSE when the background has none.
static BOOL BtlField_RG_SetUpExtra(BtlFieldRG* state, u8 index) {
    const BtlFieldExtraRG* extra;
    BOOL                   result = FALSE;

    if (index != 0xFF) {
        extra               = &BtlField_RG_Extras[index];
        state->extraData[0] = BtlEnmAnim_GetTiles(state->data, extra->rowIndex0);
        state->extraData[1] = BtlEnmAnim_GetTiles(state->data, extra->rowIndex1);
        func_0200d1d8(&state->extraMap, 1, 0, NULL, state->extraData, 2, 1);
        func_0200d858(&state->extraMap, 0, 1, NULL);
        g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[DISPLAY_BG0].priority = 0;
        g_DisplaySettings.controls[DISPLAY_SUB].layers |= LAYER_BG0;
        result = TRUE;
    }
    return result;
}

/// Fades the background in with the battle's transition, then hands the task to the live update.
static void BtlField_RG_UpdateIntro(BtlFieldRG* state) {
    if (state->timer == 0) {
        state->stage->panOffsetY = -I2F(72);
        state->timer             = 100;
    }
    if (state->timer > 0) {
        func_02026590(&state->stage->panOffsetY, 0, state->timer);
        state->timer--;
    }
    if (state->timer <= 0) {
        BtlField_RG_SetUpdate(state, NULL);
    }
}

/// Eases the camera's view point toward its target, keeping it inside the floor's bounds.
static void BtlField_RG_EaseCamera(BattleStage* camera) {
    s32 dx = (camera->targetX - camera->viewX) >> 2;
    s32 dy = (camera->targetY - camera->focusY) >> 2;
    s32 dz = (camera->targetZ - camera->focusZ) >> 2;

    if (dx > I2F(2)) {
        dx = I2F(2);
    } else if (dx < -I2F(2)) {
        dx = -I2F(2);
    }
    if (dy > I2F(2)) {
        dy = I2F(2);
    } else if (dy < -I2F(2)) {
        dy = -I2F(2);
    }
    if (dz > I2F(2)) {
        dz = I2F(2);
    } else if (dz < -I2F(2)) {
        dz = -I2F(2);
    }

    camera->viewX += dx;
    camera->focusY += dy;
    camera->focusZ += dz;
    camera->viewY = camera->panOffsetY + camera->focusY + camera->focusZ;

    s32 xMin = camera->left + I2F(128);
    s32 xMax = camera->left - I2F(128) + camera->width;
    if (camera->viewX < xMin) {
        camera->viewX = xMin;
    } else if (camera->viewX > xMax) {
        camera->viewX = xMax;
    }
    if (camera->viewY < I2F(376)) {
        camera->viewY = I2F(376);
    } else if (camera->viewY > I2F(408)) {
        camera->viewY = I2F(408);
    }
#ifdef REGION_USA
    camera->viewX += camera->shakeX;
    camera->viewY += camera->shakeY + camera->shakeZ;
#endif
}

/// Scrolls the floor strips (and the third strip) to the camera's view position.
static void BtlField_RG_ScrollRows(BtlFieldRG* state) {
    Display_SetBGOffset(state->rowMaps[0].engineId, state->rowMaps[0].bgLayer, state->stage->viewX - I2F(128),
                        state->stage->viewY - I2F(96));
    Display_SetBGOffset(state->rowMaps[1].engineId, state->rowMaps[1].bgLayer, state->stage->viewX - I2F(384),
                        state->stage->viewY - I2F(96));
    if (state->hasExtra) {
        Display_SetBGOffset(state->extraMap.engineId, state->extraMap.bgLayer, state->stage->viewX - I2F(128),
                            state->stage->viewY - I2F(96));
    }
}

/// Fetches the background's resources and seeds the tilemaps.
static s32 BtlField_RG_Init(TaskPool* pool, Task* task, void* args) {
    BtlFieldRG*          state     = task->data;
    const u16*           skipIntro = args;
    const BtlFieldDefRG* def;

    MI_CpuSet(state, 0, sizeof(*state));
    BtlField_RG_InitDisplay();
    state->stage = &gBattle->stages[1];
    state->stage->flags |= BATTLE_STAGE_FLAG_BG_IN_USE;

    def = &BtlField_RG_Defs[state->stage->fieldId];
    BtlBgScript_Init(&state->bgScript, 1, def->iden);

    state->data     = DatMgr_LoadPackEntry(1, NULL, 0, def->iden, def->charPack, 0);
    void* palData   = Data_GetPackEntryData(state->data, def->paletteIndex);
    void* charDataA = Data_GetPackEntryData(state->data, def->charIndexA);
    void* charDataB = Data_GetPackEntryData(state->data, def->charIndexB);

    state->palette    = PaletteMgr_AllocPalette(g_PaletteManagers[DISPLAY_SUB], palData, 0, 0, def->palCount);
    state->charResA   = BgResMgr_AllocCharExtended(g_BgResourceManagers[DISPLAY_SUB], charDataA,
                                                   g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[DISPLAY_BG1].charBase,
                                                   0, def->charCountA);
    state->charResB   = BgResMgr_AllocCharExtended(g_BgResourceManagers[DISPLAY_SUB], charDataB,
                                                   g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[DISPLAY_BG2].charBase,
                                                   0, def->charCountB);
    state->extraChars = BtlField_RG_LoadExtraChars(state, def->extraIndex);
    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_SUB], state->palette);
    DMA_Flush();

    BtlField_RG_RunBgScript(state, def->scripts, def->scriptCount);
    DatMgr_ReleaseData(state->data);

    state->data = DatMgr_LoadPackEntry(1, NULL, 0, def->iden, def->rowPack, 0);
    // The strips start after the 4-byte header of their pack entries.
    state->rowData[0] = BtlEnmAnim_GetTiles(state->data, def->rowIndex0);
    state->rowData[1] = BtlEnmAnim_GetTiles(state->data, def->rowIndex1);

    func_0200d1d8(&state->rowMaps[0], 1, 1, NULL, &state->rowData[0], 1, 1);
    func_0200d1d8(&state->rowMaps[1], 1, 2, NULL, &state->rowData[1], 1, 1);
    func_0200d858(&state->rowMaps[0], 0, 1, NULL);
    func_0200d858(&state->rowMaps[1], 0, 1, NULL);
    state->hasExtra = BtlField_RG_SetUpExtra(state, def->extraIndex);

    if (*skipIntro == FALSE) {
        state->stage->viewX  = state->stage->targetX;
        state->stage->focusY = state->stage->targetY;
        state->stage->focusZ = state->stage->targetZ;
        BtlField_RG_SetUpdate(state, BtlField_RG_UpdateIntro);
    } else {
        state->stage->panOffsetY = 0;
        BtlField_RG_SetUpdate(state, NULL);
    }
    BtlField_RG_ScrollRows(state);
    return 1;
}

/// Advances the background every frame.
static s32 BtlField_RG_Update(TaskPool* pool, Task* task, void* args) {
    BtlFieldRG* state = task->data;

    if (gBattle->flags & BATTLE_FLAG_FIELDS_STOPPED) {
        return 0;
    }
    if (state->update) {
        state->update(state);
    }
    BtlBgScript_Update(&state->bgScript);
    BtlField_RG_EaseCamera(state->stage);
    return 1;
}

/// Re-parks the background behind the camera.
static s32 BtlField_RG_Render(TaskPool* pool, Task* task, void* args) {
    BtlField_RG_ScrollRows(task->data);
    return 1;
}

/// Releases the background's resources.
static s32 BtlField_RG_Release(TaskPool* pool, Task* task, void* args) {
    BtlFieldRG* state = task->data;

    BgResMgr_ReleaseChar(g_BgResourceManagers[DISPLAY_SUB], state->charResA);
    BgResMgr_ReleaseChar(g_BgResourceManagers[DISPLAY_SUB], state->charResB);
    PaletteMgr_ReleaseResource(g_PaletteManagers[DISPLAY_SUB], state->palette);
    ScreenMapper_UnbindLayer(1, 1);
    ScreenMapper_UnbindLayer(1, 2);
    BtlBgScript_Release(&state->bgScript);
    if (state->extraChars) {
        BgResMgr_ReleaseChar(g_BgResourceManagers[DISPLAY_SUB], state->extraChars);
    }
    if (state->hasExtra) {
        ScreenMapper_UnbindLayer(1, 0);
    }
    DatMgr_ReleaseData(state->data);
    state->stage->flags &= ~BATTLE_STAGE_FLAG_BG_IN_USE;
    return 1;
}

static s32 BtlField_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlField_RG_Init,
        .update     = BtlField_RG_Update,
        .render     = BtlField_RG_Render,
        .cleanup    = BtlField_RG_Release,
    };

    return stages.iter[stage](pool, task, args);
}
