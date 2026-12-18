#include "Interface/Debug/STSample.h"
#include "Display.h"
#include "Engine/Core/DMA.h"
#include "Engine/Core/Interrupts.h"
#include "Engine/Core/Memory.h"
#include "Engine/Core/OamMgr.h"
#include "Engine/Core/System.h"
#include "Engine/Overlay/OverlayDispatcher.h"
#include "Engine/Overlay/OverlayManager.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/ResourceMgr.h"
#include "Engine/Text/BgText.h"
#include "common_data.h"
#include <nitro/os/cache.h>
#include <nitro/os/os_owner.h>

// The wireless library (USA overlay 40, JP overlay 39) is not decompiled yet.
#ifdef REGION_USA
    #define Comm_Init   func_ov040_0209dfdc
    #define Comm_Exit   func_ov040_0209e028
    #define Comm_IsBusy func_ov040_0209e03c
    #define Comm_Start  func_ov040_0209e888
    #define Comm_Stop   func_ov040_0209e900
    #define Comm_VBlank func_ov040_0209e91c
#else
    #define Comm_Init           func_ov039_0209e95c
    #define Comm_Exit           func_ov039_0209e9a8
    #define Comm_IsBusy         func_ov039_0209e9bc
    #define Comm_Start          func_ov039_0209f208
    #define Comm_Stop           func_ov039_0209f280
    #define Comm_VBlank         func_ov039_0209f29c
    #define func_ov040_0209cb98 func_ov039_0209d518
    #define func_ov040_0209da10 func_ov039_0209e390
    #define func_0203a96c       func_0203b2d0
#endif

void func_0203a96c(u8* macAddress);

extern s32 DAT_0206aae0;
extern s32 DAT_0206b3d0;

static char* STSample_SequenceName = "Seq_STSample()";

void STSample_RegisterVBlank(void);

u16 STSample_FilterScanResults(STSampleState* state, STSampleScanList* list, u32 skipMask) {
    u16 rejected = 0;
    s32 i;
    s32 j;

    for (i = 0; i < list->count; i++) {
        for (j = 0; j < state->peerCount; j++) {
            u8* bssid = list->entries[i]->bssid;

            if ((bssid[0] == state->peers[j].bytes[0]) && (bssid[1] == state->peers[j].bytes[1]) &&
                (bssid[2] == state->peers[j].bytes[2]) && (bssid[3] == state->peers[j].bytes[3]) &&
                (bssid[4] == state->peers[j].bytes[4]) && (bssid[5] == state->peers[j].bytes[5]))
            {
                break;
            }
        }

        if ((j == state->peerCount) && (state->peerCount < 32)) {
            if ((skipMask & (1 << i)) == 0) {
                state->unk_21F2C++;
                state->unk_21E64++;
                WMBssDesc* bss = list->entries[i];

                state->peers[j].bytes[0] = bss->bssid[0];
                state->peers[j].bytes[1] = bss->bssid[1];
                state->peers[j].bytes[2] = bss->bssid[2];
                state->peers[j].bytes[3] = bss->bssid[3];
                state->peers[j].bytes[4] = bss->bssid[4];
                state->peers[j].bytes[5] = bss->bssid[5];
                state->peerCount++;
                func_ov040_0209cb98(list->entries[i]);
            }
        } else {
            rejected |= 1 << i;
        }
    }
    return rejected;
}

void STSample_ReceivePacket(STSampleState* state, s32 unused, STSamplePacket* packet, u32 size) {
    s32 i;

    if (state->unk_22084 >= 8) {
        return;
    }

    for (i = 0; i < state->unk_22084; i++) {
        if ((packet->bssid.bytes[0] == state->entries[i].bssid.bytes[0]) &&
            (packet->bssid.bytes[1] == state->entries[i].bssid.bytes[1]) &&
            (packet->bssid.bytes[2] == state->entries[i].bssid.bytes[2]) &&
            (packet->bssid.bytes[3] == state->entries[i].bssid.bytes[3]) &&
            (packet->bssid.bytes[4] == state->entries[i].bssid.bytes[4]) &&
            (packet->bssid.bytes[5] == state->entries[i].bssid.bytes[5]))
        {
            return;
        }
    }

    MI_CpuCopyU8(packet, &state->entries[state->unk_22084], size);
    state->unk_22084++;
    state->unk_21E64++;

    if (state->peerCount < 32) {
        u8* peer = state->peers[state->peerCount].bytes;

        peer[0] = packet->bssid.bytes[0];
        peer[1] = packet->bssid.bytes[1];
        peer[2] = packet->bssid.bytes[2];
        peer[3] = packet->bssid.bytes[3];
        peer[4] = packet->bssid.bytes[4];
        peer[5] = packet->bssid.bytes[5];
        state->peerCount++;
    }
}

void STSample_InitText(STSampleState* state) {
    UnkStruct_usedby_02025b68 local_30;

    local_30.unk_00 = 1;
    local_30.unk_04 = 0;
    local_30.unk_08 = state->unk_11584;
    local_30.unk_0C = &data_0205c9b0;
    local_30.unk_10 = 0;
    local_30.unk_14 = NULL;
    local_30.unk_18 = 0;
    local_30.unk_1A = 0;
    local_30.unk_1C = 0x20;
    local_30.unk_1E = 0x18;
    BgText_Init(&state->unk_21594, &local_30);
    Text_RenderToScreen(&state->unk_215A0, 0, 0, "すれちがいサンプル"); // "StreetPass Sample"
}

void STSample_FreeText(STSampleState* state) {
    BgText_Free(&state->unk_21594);
}

void STSample_Setup(STSampleState* state) {
    OSOwnerInfo owner;

    STSample_InitText(state);
    Comm_Init(&state->unk_219B0, STSample_FilterScanResults, state, STSample_ReceivePacket, state, &state->ownPacket,
              sizeof(STSamplePacket));
    state->unk_21E60 = 0;
    state->unk_22084 = 0;
    state->unk_22088 = 0;
    state->peerCount = 0;
    state->unk_21F2C = 0;
    state->unk_21E64 = 0;
    func_0203a96c(state->ownPacket.bssid.bytes);
    OS_GetOwnerInfo(&owner);
    MI_CpuSet(state->ownPacket.nickname, 0, sizeof(state->ownPacket.nickname));
    func_ov040_0209da10(state->ownPacket.nickname, owner.nickName, owner.nickNameLength);
    MI_CpuSet(state->ownPacket.comment, 0, sizeof(state->ownPacket.comment));
    func_ov040_0209da10(state->ownPacket.comment, owner.message, owner.messageLength);

    for (s32 idx = 0; idx < 256; idx++) {
        state->ownPacket.pattern[idx] = idx;
    }

    MI_CpuSet(state->peers, 0xff, sizeof(state->peers));
    MI_CpuSet(&state->entries[0], 0, sizeof(STSamplePacket));
}

void STSample_Teardown(STSampleState* state) {
    STSample_FreeText(state);
    Comm_Exit(&state->unk_219B0);
}

void STSample_ControlMenu(STSampleState* state) {
    s32        idx;
    OverlayTag tag;

    switch (SysControl.buttonState.pressedButtons) {
        case INPUT_BUTTON_A:
            if (state->unk_21E60 == 0) {
                Comm_Start(&state->unk_219B0);
            }
            break;
        case INPUT_BUTTON_B:
            if (state->unk_21E60 != 0) {
                Comm_Stop(&state->unk_219B0);
            }
            break;
        case INPUT_BUTTON_X:
            break;
    }

    if ((state->unk_21E60 != 0) && (state->unk_21E64 >= 10)) {
        Comm_Stop(&state->unk_219B0);
    }

    if (state->unk_22084 > state->unk_22088) {
        for (idx = 0; idx < 256; idx++) {
            if ((u8)idx != state->entries[state->unk_22088].pattern[idx]) {
                break;
            }
        }
        Text_RenderToScreen(&state->unk_215A0, 8, (state->unk_22088 + 1) * 8, "データ受信"); // "Data Received"
        state->unk_22088++;
    }

    state->unk_21E60 = Comm_IsBusy(&state->unk_219B0);
    if (state->unk_21E60 != 0) {
        return;
    }

    // Return to main debug menu
    if (SysControl.buttonState.pressedButtons & INPUT_BUTTON_SELECT) {
        MainOvlDisp_Pop(&tag);
    }
}

void STSample_Init(STSampleState* state) {
    char* sequence;

    OvlMgr_LoadOverlay(3, &OVERLAY_40_ID);
    sequence = STSample_SequenceName;
    state    = Mem_AllocHeapTail(&gDebugHeap, sizeof(STSampleState));
    Mem_SetSequence(&gDebugHeap, state, sequence);
    MainOvlDisp_SetCbArg(state);
    state->unk_11584 = DatMgr_AllocateSlot();
    STSample_RegisterVBlank();
    state->unk_11580                                    = ResourceMgr_ReinitManagers(&state->unk_00000);
    g_PaletteBuffers[DISPLAY_MAIN].bg[0]                = 0;
    g_DisplaySettings.controls[DISPLAY_MAIN].brightness = 0;
    g_DisplaySettings.controls[DISPLAY_SUB].brightness  = 0;
    g_PaletteBuffers[DISPLAY_SUB].bg[0]                 = 0;
    STSample_Setup(state);
    MainOvlDisp_NextProcessStage();
}

void STSample_Main(STSampleState* state) {
    OamMgr_Reset(&g_OamMgr[DISPLAY_MAIN], 0, 0);
    OamMgr_Reset(&g_OamMgr[DISPLAY_SUB], 0, 0);
    OamMgr_ResetCommandQueues(&g_OamMgr[DISPLAY_MAIN]);
    OamMgr_ResetCommandQueues(&g_OamMgr[DISPLAY_SUB]);
    STSample_ControlMenu(state);
    OamMgr_FlushCommands(&g_OamMgr[DISPLAY_MAIN]);
    OamMgr_FlushCommands(&g_OamMgr[DISPLAY_SUB]);
    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_MAIN], NULL);
    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_SUB], NULL);
}

void STSample_Exit(STSampleState* state) {
    STSample_Teardown(state);
    ResourceMgr_ReinitManagers(NULL);
    DatMgr_ClearSlot(state->unk_11584);
    Mem_Free(&gDebugHeap, state);
    OvlMgr_UnloadOverlay(3);
}

static const OverlayProcess OvlProc_STSample = {
    .init = STSample_Init,
    .main = STSample_Main,
    .exit = STSample_Exit,
};

void ProcessOverlay_STSample(STSampleState* state) {
    s32 stage = MainOvlDisp_GetProcessStage();
    if (stage == PROCESS_STAGE_EXIT) {
        STSample_Exit(state);
        return;
    }
    OvlProc_STSample.funcs[stage](state);
}

// Nonmatching: sub layer store is folded to a constant, plus BG1 register scheduling
void STSample_InitDisplay(void) {
    Interrupts_Init();
    HBlank_Init();
    GX_Init();
    func_0202b878();
    DMA_Init(0x100);
    Display_Init();
    GX_DisableBankForLCDC();
    GX_SetBankForLCDC(GX_VRAM_ALL);
    GX_SetBankForTex(GX_VRAM_AB);
    GX_SetBankForTexPltt(GX_VRAM_G);
    GX_SetBankForBG(GX_VRAM_F);
    GX_SetBankForOBJ(GX_VRAM_E);
    GX_SetBankForSubOBJ(GX_VRAM_D);
    GX_SetBankForSubBG(GX_VRAM_C);
    GX_SetBankForSubOBJExtPltt(GX_VRAM_I);
    GX_SetBankForSubBGExtPltt(GX_VRAM_H);
    MI_CpuFill(0, 0x06800000, 0xA4000);
    MI_CpuFill(0, 0x06000000, 0x80000);
    MI_CpuFill(0, 0x06200000, 0x20000);
    MI_CpuFill(0, 0x06400000, 0x40000);
    MI_CpuFill(0, 0x06600000, 0x20000);
    MI_CpuFill(0, 0x06800000, 0xA4000);
    Display_CommitSynced();

    g_DisplaySettings.controls[DISPLAY_MAIN].dispMode  = GX_DISPMODE_GRAPHICS;
    g_DisplaySettings.controls[DISPLAY_MAIN].bgMode    = GX_BGMODE_0;
    g_DisplaySettings.controls[DISPLAY_MAIN].dimension = GX2D3D_MODE_3D;
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX2D3D_MODE_3D);

    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 16, 0, 0, 0x1000);

    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[0].priority = 1;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[1].priority = 1;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[2].priority = 1;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[3].priority = 1;

    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[0].mosaic = FALSE;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[1].mosaic = FALSE;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[2].mosaic = FALSE;
    g_DisplaySettings.engineState[DISPLAY_MAIN].bgSettings[3].mosaic = FALSE;

    g_DisplaySettings.controls[DISPLAY_MAIN].objTileMode = GX_OBJTILEMODE_1D_32K;
    g_DisplaySettings.controls[DISPLAY_MAIN].objBmpMode  = GX_OBJBMPMODE_1D_128K;
    g_DisplaySettings.controls[DISPLAY_SUB].objTileMode  = GX_OBJTILEMODE_1D_128K;
    g_DisplaySettings.controls[DISPLAY_SUB].objBmpMode   = GX_OBJBMPMODE_1D_128K;
    Display_SetMainLayers(LAYER_BG0 | LAYER_OBJ);
    data_0206aa78 = 0x300010;
    data_0206aa7c = 0x400040;

    g_DisplaySettings.controls[DISPLAY_SUB].bgMode = GX_BGMODE_0;
    GXs_SetGraphicsMode(GX_BGMODE_0);

    Display_InitSubBG0(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 0, 1, 0, 0x4);

    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[0].priority = 3;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[1].priority = 3;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[2].priority = 3;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[3].priority = 3;

    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[0].mosaic = FALSE;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[1].mosaic = FALSE;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[2].mosaic = FALSE;
    g_DisplaySettings.engineState[DISPLAY_SUB].bgSettings[3].mosaic = FALSE;

    g_DisplaySettings.controls[DISPLAY_SUB].objTileMode = GX_OBJTILEMODE_1D_128K;
    g_DisplaySettings.controls[DISPLAY_SUB].objBmpMode  = GX_OBJBMPMODE_1D_128K;
    g_DisplaySettings.controls[DISPLAY_SUB].layers      = LAYER_BG0 | LAYER_OBJ;

    REG_POWER_CNT &= ~0x8000;
    OamMgr_Init3DSpritePipeline();

    g_DisplaySettings.engineState[DISPLAY_MAIN].blendMode   = 1;
    g_DisplaySettings.engineState[DISPLAY_MAIN].blendLayer0 = 1;
    g_DisplaySettings.engineState[DISPLAY_MAIN].blendLayer1 = 0x3F;
    g_DisplaySettings.engineState[DISPLAY_MAIN].blendCoeff0 = 10;
    g_DisplaySettings.engineState[DISPLAY_MAIN].blendCoeff1 = 6;

    OamMgr_InitEngine(0, DISPLAY_MAIN);
    OamMgr_Reset(&g_OamMgr[DISPLAY_MAIN], 0, 0);
    DC_PurgeRange(g_OamMgr[DISPLAY_MAIN].oam, 0x400);
    GX_LoadOam(g_OamMgr[DISPLAY_MAIN].oam, 0, 0x400);
    OamMgr_InitEngine(0, DISPLAY_SUB);
    OamMgr_Reset(&g_OamMgr[DISPLAY_SUB], 0, 0);
    DC_PurgeRange(g_OamMgr[DISPLAY_SUB].oam, 0x400);
    GXs_LoadOam(g_OamMgr[DISPLAY_SUB].oam, 0, 0x400);
    OamMgr_InitEngine(0, DISPLAY_EXTENDED);
    OamMgr_SetAffineCount(&g_OamMgr[DISPLAY_EXTENDED], 0);
    OamMgr_ResetCommandQueues(&g_OamMgr[DISPLAY_MAIN]);
    OamMgr_ResetCommandQueues(&g_OamMgr[DISPLAY_SUB]);
}

void STSample_InterruptCallback(void) {
    if (SystemStatusFlags.vblank != FALSE) {
        Comm_VBlank();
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

void STSample_RegisterVBlank(void) {
    STSample_InitDisplay();
    Interrupts_RegisterVBlankCallback(STSample_InterruptCallback, 1);
}
