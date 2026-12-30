#include "Interface/Screen/Continue.h"
#include "Display.h"
#include "EasyList.h"
#include "Engine/ColorTables.h"
#include "Engine/Core/DMA.h"
#include "Engine/Core/HBlank.h"
#include "Engine/Core/Interrupts.h"
#include "Engine/Core/OamMgr.h"
#include "Engine/Core/System.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/IO/Input.h"
#include "Engine/IO/TouchInput.h"
#include "Engine/Overlay/OverlayDispatcher.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/TexVram.h"
#include "Engine/Sound/CriSndMgr.h"
#include "Engine/Sound/SndMgr.h"
#include "Engine/Text/Text.h"
#include "Field/FieldRegion.h"
#include "Field/Scene/FieldSeq.h"
#include "Save/Savefile.h"
#include "SpriteMgr.h"
#include "common_data.h"

#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Engine/Color.h"
#include "Engine/Core/Memory.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include "Engine/File/DatMgr.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/ResourceMgr.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include <nitro/mi/cpumem.h>

static void Continue_FadeOutStage(ContinueObject* contObj);
static void Continue_SelectStage(ContinueObject* contObj);

#ifdef REGION_USA
    #define CONTINUE_OVL_OPENEND OVERLAY_37_ID
#else
    #define CONTINUE_OVL_OPENEND OVERLAY_36_ID
#endif

static const char* Continue_SequenceName = "Seq_Continue( )";

static const BinIdentifier Continue_GrpBin = {25, "Apl_Fur/Grp_Continue.bin"};

static void Continue_ResetDisplay(void) {
    Interrupts_Init();
    HBlank_Init();
    GX_Init();
    DMA_Init(0x100);
    Display_Init();
    GX_DisableBankForLCDC();
    GX_SetBankForLCDC(GX_VRAM_ALL);
    GX_SetBankForBG(GX_VRAM_A);
    GX_SetBankForOBJ(GX_VRAM_B);
    GX_SetBankForSubBG(GX_VRAM_C);
    GX_SetBankForSubOBJ(GX_VRAM_D);
    g_DisplaySettings.controls[0].objTileMode = GX_OBJTILEMODE_1D_128K;
    g_DisplaySettings.controls[1].objTileMode = GX_OBJTILEMODE_1D_128K;
    OamMgr_InitEngine(0, DISPLAY_MAIN);
    OamMgr_InitEngine(0, DISPLAY_SUB);
    MI_CpuFill(0, 0x06800000, 0xA4000);
    OamMgr_ResetAndCommit();
    Color_CopyRange(g_PaletteBuffers[DISPLAY_MAIN].bg, data_0205a124.data, 0, 0x200, 1);
    Color_CopyRange(g_PaletteBuffers[DISPLAY_SUB].bg, data_0205a124.data, 0, 0x200, 1);
}

static void Continue_InitDisplay(void) {
    Display_SetMainBrightness(16);
    Display_SetSubBrightness(16);
    Display_CommitSynced();
    g_DisplaySettings.unk_000 = 0;

    REG_POWER_CNT &= ~0x8000;

    g_DisplaySettings.controls[0].dispMode  = GX_DISPMODE_GRAPHICS;
    g_DisplaySettings.controls[0].bgMode    = GX_BGMODE_0;
    g_DisplaySettings.controls[0].dimension = GX2D3D_MODE_2D;
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX2D3D_MODE_2D);

    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 1, 1, 0, 0x104);

    g_DisplaySettings.engineState[0].bgSettings[1].priority = 2;
    g_DisplaySettings.engineState[0].bgSettings[1].mosaic   = 0;

    Display_SetMainLayers(LAYER_BG1 | LAYER_OBJ);
    g_DisplaySettings.controls[1].bgMode = GX_BGMODE_0;

    GXs_SetGraphicsMode(GX_BGMODE_0);

    Display_InitSubBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 1, 4, 0, 0x110);

    g_DisplaySettings.engineState[1].bgSettings[1].priority = 2;
    g_DisplaySettings.engineState[1].bgSettings[1].mosaic   = 0;

    Display_SetSubLayers(LAYER_BG1);
}

static void Continue_VBlank(void) {
    if (SystemStatusFlags.vblank) {
        Display_Commit();
        DMA_Flush();
        OamMgr_Commit();
        DC_PurgeRange(g_PaletteBuffers[DISPLAY_MAIN].bg, 0x400);
        GX_LoadBgPltt(g_PaletteBuffers[DISPLAY_MAIN].bg, 0, 0x200);
        GX_LoadObjPltt(g_PaletteBuffers[DISPLAY_MAIN].obj, 0, 0x200);
        DC_PurgeRange(g_PaletteBuffers[DISPLAY_SUB].bg, 0x400);
        GXs_LoadBgPltt(g_PaletteBuffers[DISPLAY_SUB].bg, 0, 0x200);
        GXs_LoadObjPltt(g_PaletteBuffers[DISPLAY_SUB].obj, 0, 0x200);
    }
}

static void Continue_RegisterVBlank(void) {
    Continue_ResetDisplay();
    Continue_InitDisplay();
    Interrupts_RegisterVBlankCallback(Continue_VBlank, TRUE);
}

static void Continue_ReleaseVBlank(void) {
    Continue_ResetDisplay();
    Interrupts_RegisterVBlankCallback(NULL, TRUE);
}

/**
 * @brief Upload one engine's BG layer 1 char, screen and palette from consecutive pack entries.
 *
 * @param data Loaded pack holding the BG data.
 * @param engine Display engine to upload to (DISPLAY_MAIN or DISPLAY_SUB).
 * @param firstEntry Pack entry of the char data; the screen and palette follow it.
 */
static inline void Continue_LoadBg(Data* data, DisplayEngine engine, s32 firstEntry) {
    void* charData   = Data_GetPackEntryData(data, firstEntry);
    void* screenData = Data_GetPackEntryData(data, firstEntry + 1);
    void* palette    = Data_GetPackEntryData(data, firstEntry + 2);

    BgResMgr_AllocChar32(g_BgResourceManagers[engine], charData, g_DisplaySettings.engineState[engine].bgSettings[1].charBase,
                         0, 0x6000);
    BgResMgr_AllocScreen(g_BgResourceManagers[engine], screenData,
                         g_DisplaySettings.engineState[engine].bgSettings[1].screenBase,
                         g_DisplaySettings.engineState[engine].bgSettings[1].screenSizeText);
    PaletteMgr_AllocPalette(g_PaletteManagers[engine], palette, 0, 0, 7);
}

static void Continue_LoadBackgrounds(ContinueObject* contObj) {
    contObj->unk_11E0C = DatMgr_LoadRawData(1, NULL, 0, &Continue_GrpBin);

    void* subChar    = Data_GetPackEntryData(contObj->unk_11E0C, 1);
    void* subScreen  = Data_GetPackEntryData(contObj->unk_11E0C, 2);
    void* subPalette = Data_GetPackEntryData(contObj->unk_11E0C, 3);

    BgResMgr_AllocChar32(g_BgResourceManagers[DISPLAY_SUB], subChar, g_DisplaySettings.engineState[1].bgSettings[1].charBase,
                         0, 0x6000);
    BgResMgr_AllocScreen(g_BgResourceManagers[DISPLAY_SUB], subScreen,
                         g_DisplaySettings.engineState[1].bgSettings[1].screenBase,
                         g_DisplaySettings.engineState[1].bgSettings[1].screenSizeText);
    PaletteMgr_AllocPalette(g_PaletteManagers[DISPLAY_SUB], subPalette, 0, 0, 7);

    Continue_LoadBg(contObj->unk_11E0C, DISPLAY_MAIN, 4);
}

static void Continue_LoadOption(ContinueUnkStruct* arg0, s16 arg1, u16 arg2, s16 posX, s16 posY) {
    arg0->unk_60 = arg1;
    arg0->unk_62 = posX;
    arg0->unk_64 = posY;
    BtlSprite_LoadDirect(0, &arg0->sprite, &Continue_GrpBin, 7, 9, 8, 10, arg2);
    BtlSprite_SetPosition(&arg0->sprite, posX, posY);
}

static void Continue_SetCursor(ContinueObject* contObj, u32 arg1) {
    contObj->unk_120D0 = arg1;

    switch (contObj->unk_120D0) {
        case 0:
            BtlSprite_SetPosition(&contObj->unk_11FB0, 128, 86);
            break;
        case 1:
            BtlSprite_SetPosition(&contObj->unk_11FB0, 128, 107);
            break;
        case 2:
            BtlSprite_SetPosition(&contObj->unk_11FB0, 128, 128);
            break;
        case 3:
            BtlSprite_SetPosition(&contObj->unk_11FB0, 128, 149);
            break;
        case 0xFFFF:
            break;
    }
    BtlSprite_Restart(&contObj->unk_11FB0);
}

static s32 Continue_GetTouchedOption(ContinueObject* arg0) {
    u16 result = 0xFFFF;

    TouchCoord touchCoord;
    TouchInput_GetCoord(&touchCoord);

    for (s32 index = 0; index < 4; index++) {
        ContinueUnkStruct* blob = &arg0->unk_11E10[index];

        if ((touchCoord.x >= (blob->unk_62 - 72)) && (touchCoord.x <= (blob->unk_62 + 72)) &&
            (touchCoord.y >= (blob->unk_64 - 10)) && (touchCoord.y <= (blob->unk_64 + 10)))
        {
            result = blob->unk_60;
            break;
        }
    }

    if ((result == 2) && (gSaveData.unk_3140 & 1)) {
        result = 0xFFFF;
    }

    return result;
}

static void Continue_HandleTouch(ContinueObject* arg0) {
    if (TouchInput_WasTouchPressed() == FALSE) {
        return;
    }

    s32 temp_r0 = Continue_GetTouchedOption(arg0);

    if (temp_r0 != arg0->unk_120D0) {
        if (temp_r0 != 0xFFFF) {
            SndMgr_StartPlayingSE(SEIDX_BTL_SYSTEM_CURSOR);
        }
        Continue_SetCursor(arg0, temp_r0);
    } else if (arg0->unk_120D0 != 0xFFFF) {
        SndMgr_StartPlayingSE(SEIDX_BTL_SYSTEM_EXECUTE);
        arg0->unk_120DC = 0;
        arg0->unk_120DE = 0;
        DebugOvlDisp_ReplaceTop((OverlayCB)Continue_FadeOutStage, arg0, PROCESS_STAGE_INIT);
    }
}

static void Continue_LoadSprites(ContinueObject* contObj) {
    Continue_LoadBackgrounds(contObj);
    Continue_LoadOption(&contObj->unk_11E10[0], 0, 1, 0x80, 0x56);
    Continue_LoadOption(&contObj->unk_11E10[1], 1, 2, 0x80, 0x6B);
    Continue_LoadOption(&contObj->unk_11E10[3], 3, 3, 0x80, 0x95);
    if (gSaveData.unk_3140 & 1) {
        Continue_LoadOption(&contObj->unk_11E10[2], 2, 5, 0x80, 0x80);
    } else {
        Continue_LoadOption(&contObj->unk_11E10[2], 2, 4, 0x80, 0x80);
    }
    BtlSprite_LoadDirect(0, &contObj->unk_11FB0, &Continue_GrpBin, 7, 9, 8, 10, 0);
    BtlSprite_SetAnim(&contObj->unk_11FB0, 0, 1);
    Continue_SetCursor(contObj, 0xFFFF);
    BtlSprite_LoadDirect(0, &contObj->unk_12010, &Continue_GrpBin, 7, 9, 8, 10, 6);
    BtlSprite_LoadDirect(0, &contObj->unk_12070, &Continue_GrpBin, 7, 9, 8, 10, 7);
    contObj->unk_120D4 = 0x148000;
    contObj->unk_120D8 = -0x48000;
}

static void Continue_UpdateSprites(ContinueObject* contObj) {
    if (contObj->unk_120D0 != 0xFFFF) {
        BtlSprite_Update(&contObj->unk_11FB0);
    }
    BtlSprite_Update(&contObj->unk_11E10[0].sprite);
    BtlSprite_Update(&contObj->unk_11E10[1].sprite);
    BtlSprite_Update(&contObj->unk_11E10[2].sprite);
    BtlSprite_Update(&contObj->unk_11E10[3].sprite);
    BtlSprite_Update(&contObj->unk_12010);
    BtlSprite_Update(&contObj->unk_12070);
}

static void Continue_RenderSprites(ContinueObject* contObj) {
    if (contObj->unk_120D0 != 0xFFFF) {
        BtlSprite_Render(&contObj->unk_11FB0);
    }
    BtlSprite_Render(&contObj->unk_11E10[0].sprite);
    BtlSprite_Render(&contObj->unk_11E10[1].sprite);
    BtlSprite_Render(&contObj->unk_11E10[2].sprite);
    BtlSprite_Render(&contObj->unk_11E10[3].sprite);
    BtlSprite_SetPosition(&contObj->unk_12010, (s16)F2I(contObj->unk_120D4), 96);
    BtlSprite_SetPosition(&contObj->unk_12070, (s16)F2I(contObj->unk_120D8), 96);
    BtlSprite_Render(&contObj->unk_12010);
    BtlSprite_Render(&contObj->unk_12070);
}

static void Continue_ReleaseSprites(ContinueObject* contObj) {
    BtlSprite_Release(&contObj->unk_11FB0);
    BtlSprite_Release(&contObj->unk_11E10[0].sprite);
    BtlSprite_Release(&contObj->unk_11E10[1].sprite);
    BtlSprite_Release(&contObj->unk_11E10[2].sprite);
    BtlSprite_Release(&contObj->unk_11E10[3].sprite);
    BtlSprite_Release(&contObj->unk_12010);
    BtlSprite_Release(&contObj->unk_12070);
}

static void Continue_ApplySelection(ContinueObject* contObj) {
    switch (contObj->unk_120D0) {
        case 0: {
            gSaveData.unk_3142         = 0;
            gSaveData.battleDifficulty = gSaveData.playerStats.difficulty;

            OverlayTag tag;
            MainOvlDisp_ReplaceTop(&tag, &OVERLAY_3_ID, &ProcessOverlay_Battle, NULL, PROCESS_STAGE_INIT);
        } break;

        case 1: {
            gSaveData.unk_3142         = 0;
            gSaveData.battleDifficulty = 0;

            OverlayTag tag;
            MainOvlDisp_ReplaceTop(&tag, &OVERLAY_3_ID, &ProcessOverlay_Battle, NULL, PROCESS_STAGE_INIT);
        } break;

        case 2: {
            if (gSaveData.unk_3140 & 2) {
                gSaveData.fieldEntryReason = 5;
            } else {
                gSaveData.fieldEntryReason = 3;
            }
            OverlayTag tag;
            MainOvlDisp_ReplaceTop(&tag, &OVERLAY_30_ID, &func_ov030_020ae92c, NULL, PROCESS_STAGE_INIT);
        } break;

        default:
        case 3: {

            if (gSaveData.unk_3130 == 3) {
                OverlayTag tag;
                MainOvlDisp_ReplaceTop(&tag, &OVERLAY_27_ID, &ProcessOverlay_ChkBtl, NULL, PROCESS_STAGE_INIT);
            } else {
                OverlayTag tag;
                MainOvlDisp_ReplaceTop(&tag, &CONTINUE_OVL_OPENEND, &ProcessOverlay_OpenEnd, NULL, PROCESS_STAGE_INIT);
            }
        } break;
    }
}

static void Continue_FadeInStage(ContinueObject* contObj) {
    if (contObj->unk_120DC == 0) {
        EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x1000);
        contObj->unk_120DC++;
    }
    if (EasyFade_IsFading() == FALSE) {
        contObj->unk_120DC = 0;
        contObj->unk_120DE = 0;
        DebugOvlDisp_ReplaceTop((OverlayCB)Continue_SelectStage, contObj, PROCESS_STAGE_INIT);
    }
}

static void Continue_FadeOutStage(ContinueObject* contObj) {
    if (contObj->unk_120DC == 0) {
        EasyFade_FadeBothDisplays(FADER_LINEAR, 16, 0x1000);
        contObj->unk_120DC++;
    }
    if (EasyFade_IsFading() == FALSE) {
        DebugOvlDisp_Pop();
    }
}

static void Continue_SelectStage(ContinueObject* contObj) {
    if (contObj->unk_120DC == 0) {
        if (contObj->unk_120DE == 0) {
            contObj->unk_120DE = 16;
        }
        if (contObj->unk_120DE > 0) {
            func_020265d4(&contObj->unk_120D4, 0x80000, contObj->unk_120DE);
            func_020265d4(&contObj->unk_120D8, 0x80000, contObj->unk_120DE);
            contObj->unk_120DE--;
        }
        if (contObj->unk_120DE <= 0) {
            contObj->unk_120DC = 0;
            contObj->unk_120DE = 0;
        }
    }
    Continue_HandleTouch(contObj);
}

static void Continue_Init(ContinueObject* contObj) {
    if (contObj == NULL) {
        const char* sequence = Continue_SequenceName;
        contObj              = Mem_AllocHeapTail(&gDebugHeap, sizeof(ContinueObject));
        Mem_SetSequence(&gDebugHeap, contObj, sequence);
        MainOvlDisp_SetCbArg(contObj);
    }
    MI_CpuFill(0, contObj, Mem_GetBlockSize(&gDebugHeap, contObj));
    OvlMgr_LoadOverlay(3, &OVERLAY_3_ID);
    Mem_InitializeHeap(&contObj->heap, contObj->memBuffer, sizeof(contObj->memBuffer));
    EasyTask_InitializePool(&contObj->taskPool, &contObj->heap, 8, NULL, NULL);
    Continue_RegisterVBlank();
    ResourceMgr_ReinitManagers(&contObj->unk_0088C);
    g_PaletteBuffers[DISPLAY_MAIN].bg[0] = 0;
    g_PaletteBuffers[DISPLAY_SUB].bg[0]  = 0;
    Input_Init(&InputStatus, 12, 2, 1);
    TouchInput_Init();
    EasyTask_CreateTask(&contObj->taskPool, &Task_EasyFade, NULL, 0, NULL, NULL);
    Continue_LoadSprites(contObj);
    DebugOvlDisp_Init();
    DebugOvlDisp_Push((OverlayCB)Continue_FadeInStage, contObj, 0);
    MainOvlDisp_NextProcessStage();
    MainOvlDisp_Run();
}

static void Continue_Update(ContinueObject* contObj) {
    TouchInput_Update();
    OamMgr_Reset(&g_OamMgr[DISPLAY_MAIN], 0, 0);
    OamMgr_Reset(&g_OamMgr[DISPLAY_SUB], 0, 0);
    OamMgr_ResetCommandQueues(&g_OamMgr[DISPLAY_MAIN]);
    OamMgr_ResetCommandQueues(&g_OamMgr[DISPLAY_SUB]);
    Continue_UpdateSprites(contObj);
    Continue_RenderSprites(contObj);
    DebugOvlDisp_Run();

    if (DebugOvlDisp_IsStackAtBase() != 0) {
        Continue_ApplySelection(contObj);
    } else {
        EasyTask_UpdatePool(&contObj->taskPool);
        OamMgr_FlushCommands(&g_OamMgr[DISPLAY_MAIN]);
        OamMgr_FlushCommands(&g_OamMgr[DISPLAY_SUB]);
        PaletteMgr_Flush(g_PaletteManagers[DISPLAY_MAIN], NULL);
        PaletteMgr_Flush(g_PaletteManagers[DISPLAY_SUB], NULL);
    }
}

static void Continue_Destroy(ContinueObject* contObj) {
    if (contObj != NULL) {
        Continue_ReleaseSprites(contObj);
        ResourceMgr_ReleaseResource(
            (Resource*)&contObj->unk_0088C); // BUG: Attempts to release the ResourceManager, not a Resource
        DatMgr_ReleaseData(contObj->unk_11E0C);
        Continue_ReleaseVBlank();
        EasyTask_DestroyPool(&contObj->taskPool);
        Mem_Free(&gDebugHeap, contObj);
        MainOvlDisp_SetCbArg(NULL);
        OvlMgr_UnloadOverlay(3);
    }
}

static const OverlayProcess OvlProc_Continue = {
    .init = Continue_Init,
    .main = Continue_Update,
    .exit = Continue_Destroy,
};

void ProcessOverlay_Continue(void* object) {
    s32 stage = MainOvlDisp_GetProcessStage();
    if (stage == PROCESS_STAGE_EXIT) {
        Continue_Destroy(object);
    } else {
        OvlProc_Continue.funcs[stage](object);
    }
}
