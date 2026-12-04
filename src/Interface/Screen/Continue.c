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

static void func_ov025_020e7f90(ContinueObject* contObj);
static void func_ov025_020e7fdc(ContinueObject* contObj);

static const char* data_ov025_020e8320 = "Seq_Continue( )";

static const BinIdentifier data_ov025_020e8308 = {25, "Apl_Fur/Grp_Continue.bin"};

static void func_ov025_020e7360(void) {
    Interrupts_Init();
    HBlank_Init();
    GX_Init();
    DMA_Init(0x100);
    Display_Init();
    GX_DisableBankForLcdc();
    GX_SetBankForLcdc(GX_VRAM_ALL);
    GX_SetBankForBg(GX_VRAM_A);
    GX_SetBankForObj(GX_VRAM_B);
    GX_SetBankForSubBg(GX_VRAM_C);
    GX_SetBankForSubObj(GX_VRAM_D);
    g_DisplaySettings.controls[0].objTileMode = GX_OBJTILEMODE_1D_128K;
    g_DisplaySettings.controls[1].objTileMode = GX_OBJTILEMODE_1D_128K;
    OamMgr_InitEngine(0, DISPLAY_MAIN);
    OamMgr_InitEngine(0, DISPLAY_SUB);
    MI_CpuFill(0, 0x06800000, 0xA4000);
    OamMgr_ResetAndCommit();
    Color_CopyRange(g_PaletteBuffers[DISPLAY_MAIN].bg, data_0205a124.data, 0, 0x200, 1);
    Color_CopyRange(g_PaletteBuffers[DISPLAY_SUB].bg, data_0205a124.data, 0, 0x200, 1);
}

static void func_ov025_020e749c(void) {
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
    func_ov025_020e7360();
    func_ov025_020e749c();
    Interrupts_RegisterVBlankCallback(Continue_VBlank, TRUE);
}

static void Continue_ReleaseVBlank(void) {
    func_ov025_020e7360();
    Interrupts_RegisterVBlankCallback(NULL, TRUE);
}

static void func_ov025_020e76b4(ContinueObject* arg0) {
    arg0->unk_11E0C = DatMgr_LoadRawData(1, NULL, 0, &data_ov025_020e8308);

    void* var_r1 = Data_GetPackEntryData(arg0->unk_11E0C, 1);
    void* var_r4 = Data_GetPackEntryData(arg0->unk_11E0C, 2);
    void* var_r5 = Data_GetPackEntryData(arg0->unk_11E0C, 3);

    BgResMgr_AllocChar32(g_BgResourceManagers[DISPLAY_SUB], var_r1, g_DisplaySettings.engineState[1].bgSettings[1].charBase, 0,
                         0x6000);
    BgResMgr_AllocScreen(g_BgResourceManagers[DISPLAY_SUB], var_r4, g_DisplaySettings.engineState[1].bgSettings[1].screenBase,
                         g_DisplaySettings.engineState[1].bgSettings[1].screenSizeText);
    PaletteMgr_AllocPalette(g_PaletteManagers[DISPLAY_SUB], var_r5, 0, 0, 7);

    void* var_r1_2 = Data_GetPackEntryData(arg0->unk_11E0C, 4);
    void* var_r5_2 = Data_GetPackEntryData(arg0->unk_11E0C, 5);
    void* var_r4_2 = Data_GetPackEntryData(arg0->unk_11E0C, 6);

    BgResMgr_AllocChar32(g_BgResourceManagers[DISPLAY_MAIN], var_r1_2, g_DisplaySettings.engineState[0].bgSettings[1].charBase,
                         0, 0x6000);
    BgResMgr_AllocScreen(g_BgResourceManagers[DISPLAY_MAIN], var_r5_2,
                         g_DisplaySettings.engineState[0].bgSettings[1].screenBase,
                         g_DisplaySettings.engineState[0].bgSettings[1].screenSizeText);
    PaletteMgr_AllocPalette(g_PaletteManagers[DISPLAY_MAIN], var_r4_2, 0, 0, 7);
}

static void func_ov025_020e785c(ContinueUnkStruct* arg0, s16 arg1, s32 arg2, s16 posX, s16 posY) {
    arg0->unk_60 = arg1;
    arg0->unk_62 = posX;
    arg0->unk_64 = posY;
    BtlSprite_LoadDirect(0, &arg0->sprite, &data_ov025_020e8308, 7, 9, 8, 10, arg2);
    BtlSprite_SetPosition(&arg0->sprite, posX, posY);
}

// Nonmatching: Unreachable branch?
// Scratch: heKBA
static void func_ov025_020e78c8(ContinueObject* contObj, u32 arg1) {
    contObj->unk_120D0 = arg1;

    if ((s32)contObj->unk_120D0 <= 3) {
        if ((s32)contObj->unk_120D0 < 0 || (s32)contObj->unk_120D0 == 0xFFFF) {
            return;
        }
        switch (contObj->unk_120D0) {
            case 0:
                BtlSprite_SetPosition(&contObj->unk_11FB0, 0x80, 0x56);
                break;
            case 1:
                BtlSprite_SetPosition(&contObj->unk_11FB0, 0x80, 0x6B);
                break;
            case 2:
                BtlSprite_SetPosition(&contObj->unk_11FB0, 0x80, 0x80);
                break;
            case 3:
                BtlSprite_SetPosition(&contObj->unk_11FB0, 0x80, 0x95);
                break;
        }
        BtlSprite_Restart(&contObj->unk_11FB0);
    }
}

static s32 func_ov025_020e797c(ContinueObject* arg0) {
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

static void func_ov025_020e7a20(ContinueObject* arg0) {
    if (TouchInput_WasTouchPressed() == FALSE) {
        return;
    }

    s32 temp_r0 = func_ov025_020e797c(arg0);

    if (temp_r0 != arg0->unk_120D0) {
        if (temp_r0 != 0xFFFF) {
            SndMgr_StartPlayingSE(SEIDX_BTL_SYSTEM_CURSOR);
        }
        func_ov025_020e78c8(arg0, temp_r0);
    } else if (arg0->unk_120D0 != 0xFFFF) {
        SndMgr_StartPlayingSE(SEIDX_BTL_SYSTEM_EXECUTE);
        arg0->unk_120DC = 0;
        arg0->unk_120DE = 0;
        DebugOvlDisp_ReplaceTop((OverlayCB)func_ov025_020e7f90, arg0, PROCESS_STAGE_INIT);
    }
}

static void func_ov025_020e7aac(ContinueObject* contObj) {
    func_ov025_020e76b4(contObj);
    func_ov025_020e785c(&contObj->unk_11E10[0], 0, 1, 0x80, 0x56);
    func_ov025_020e785c(&contObj->unk_11E10[1], 1, 2, 0x80, 0x6B);
    func_ov025_020e785c(&contObj->unk_11E10[3], 3, 3, 0x80, 0x95);
    if (gSaveData.unk_3140 & 1) {
        func_ov025_020e785c(&contObj->unk_11E10[2], 2, 5, 0x80, 0x80);
    } else {
        func_ov025_020e785c(&contObj->unk_11E10[2], 2, 4, 0x80, 0x80);
    }
    BtlSprite_LoadDirect(0, &contObj->unk_11FB0, &data_ov025_020e8308, 7, 9, 8, 10, 0);
    BtlSprite_SetAnim(&contObj->unk_11FB0, 0, 1);
    func_ov025_020e78c8(contObj, 0xFFFF);
    BtlSprite_LoadDirect(0, &contObj->unk_12010, &data_ov025_020e8308, 7, 9, 8, 10, 6);
    BtlSprite_LoadDirect(0, &contObj->unk_12070, &data_ov025_020e8308, 7, 9, 8, 10, 7);
    contObj->unk_120D4 = 0x148000;
    contObj->unk_120D8 = -0x48000;
}

static void func_ov025_020e7c40(ContinueObject* contObj) {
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

static void func_ov025_020e7cb8(ContinueObject* contObj) {
    if (contObj->unk_120D0 != 0xFFFF) {
        BtlSprite_Render(&contObj->unk_11FB0);
    }
    BtlSprite_Render(&contObj->unk_11E10[0].sprite);
    BtlSprite_Render(&contObj->unk_11E10[1].sprite);
    BtlSprite_Render(&contObj->unk_11E10[2].sprite);
    BtlSprite_Render(&contObj->unk_11E10[3].sprite);
    BtlSprite_SetPosition(&contObj->unk_12010, contObj->unk_120D4, 0x60);
    BtlSprite_SetPosition(&contObj->unk_12070, contObj->unk_120D8, 0x60);
    BtlSprite_Render(&contObj->unk_12010);
    BtlSprite_Render(&contObj->unk_12070);
}

static void func_ov025_020e7d70(ContinueObject* contObj) {
    BtlSprite_Release(&contObj->unk_11FB0);
    BtlSprite_Release(&contObj->unk_11E10[0].sprite);
    BtlSprite_Release(&contObj->unk_11E10[1].sprite);
    BtlSprite_Release(&contObj->unk_11E10[2].sprite);
    BtlSprite_Release(&contObj->unk_11E10[3].sprite);
    BtlSprite_Release(&contObj->unk_12010);
    BtlSprite_Release(&contObj->unk_12070);
}

static void func_ov025_020e7dd0(ContinueObject* contObj) {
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
                gSaveData.unk_24B4 = 5;
            } else {
                gSaveData.unk_24B4 = 3;
            }
            OverlayTag tag;
            MainOvlDisp_ReplaceTop(&tag, &OVERLAY_30_ID, &func_ov030_020ae92c, NULL, PROCESS_STAGE_INIT);
        } break;

        default:
        case 3: {

            if (gSaveData.unk_3130 == 3) {
                OverlayTag tag;
                MainOvlDisp_ReplaceTop(&tag, &OVERLAY_27_ID, &func_ov027_020e860c, NULL, PROCESS_STAGE_INIT);
            } else {
                OverlayTag tag;
                MainOvlDisp_ReplaceTop(&tag, &OVERLAY_37_ID, &ProcessOverlay_OpenEnd, NULL, PROCESS_STAGE_INIT);
            }
        } break;
    }
}

static void func_ov025_020e7f28(ContinueObject* contObj) {
    if (contObj->unk_120DC == 0) {
        EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x1000);
        contObj->unk_120DC++;
    }
    if (EasyFade_IsFading() == FALSE) {
        contObj->unk_120DC = 0;
        contObj->unk_120DE = 0;
        DebugOvlDisp_ReplaceTop((OverlayCB)func_ov025_020e7fdc, contObj, PROCESS_STAGE_INIT);
    }
}

static void func_ov025_020e7f90(ContinueObject* contObj) {
    if (contObj->unk_120DC == 0) {
        EasyFade_FadeBothDisplays(FADER_LINEAR, 16, 0x1000);
        contObj->unk_120DC++;
    }
    if (EasyFade_IsFading() == FALSE) {
        DebugOvlDisp_Pop();
    }
}

static void func_ov025_020e7fdc(ContinueObject* contObj) {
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
    func_ov025_020e7a20(contObj);
}

static void Continue_Init(ContinueObject* contObj) {
    if (contObj == NULL) {
        const char* sequence = data_ov025_020e8320;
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
    func_ov025_020e7aac(contObj);
    DebugOvlDisp_Init();
    DebugOvlDisp_Push((OverlayCB)func_ov025_020e7f28, contObj, 0);
    MainOvlDisp_NextProcessStage();
    MainOvlDisp_Run();
}

static void Continue_Update(ContinueObject* contObj) {
    TouchInput_Update();
    OamMgr_Reset(&g_OamMgr[DISPLAY_MAIN], 0, 0);
    OamMgr_Reset(&g_OamMgr[DISPLAY_SUB], 0, 0);
    OamMgr_ResetCommandQueues(&g_OamMgr[DISPLAY_MAIN]);
    OamMgr_ResetCommandQueues(&g_OamMgr[DISPLAY_SUB]);
    func_ov025_020e7c40(contObj);
    func_ov025_020e7cb8(contObj);
    DebugOvlDisp_Run();

    if (DebugOvlDisp_IsStackAtBase() != 0) {
        func_ov025_020e7dd0(contObj);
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
        func_ov025_020e7d70(contObj);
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
