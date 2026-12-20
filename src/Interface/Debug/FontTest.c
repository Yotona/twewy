#ifdef REGION_JP
    #define data_0206aa78 data_0206b2d8
    #define data_0206aa7c data_0206b2dc
    #define func_0202b878 func_0202b820
    #define func_0203ab7c func_0203b4e0
    #define func_02041458 func_02041dbc
#endif

#include "Display.h"
#include "Engine/Core/Interrupts.h"
#include "Engine/Core/Memory.h"
#include "Engine/Core/OamMgr.h"
#include "Engine/Core/System.h"
#include "Engine/File/DatMgr.h"
#include "Engine/IO/TouchInput.h"
#include "Engine/Overlay/OverlayDispatcher.h"
#include "Engine/Overlay/OverlayManager.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/ResourceMgr.h"
#include "SpriteMgr.h"
#include "Util/SysFont.h"
#include "common_data.h"
#include <nitro/types.h>

typedef struct {
    /* 0x00000 */ ResourceManager  unk_00000;
    /* 0x11580 */ ResourceManager* unk_11580;
    /* 0x11584 */ s32              unk_11584;
    /* 0x11588 */ char             unk_11588[0x10428];
    /* 0x219B0 */ SysFont          font;
    /* 0x21A2C */ SysFont          spriteFont;
    /* 0x21AA8 */ void*            unk_21AA8;
    /* 0x21AAC */ s32              unk_21AAC;
    /* 0x21AB0 */ Sprite           unk_21AB0;
    /* 0x21AF0 */ Sprite           unk_21AF0;
    /* 0x21B30 */ s16              unk_21B30;
    /* 0x21B32 */ char             unk_21B32[0xA];
    /* 0x21B3C */ u16*             unk_21B3C;
    /* 0x21B40 */ u16*             unk_21B40;
} FontState; // Size: 0x21B44

const BinIdentifier FontTest_WindowBin = {1, "Apl_Fuk/Grp_FldMessWin.bin"};

const BinIdentifier FontTest_FontBin = {1, "Apl_Fuk/Grp_ForTest.bin"};

void FontTest_RegisterVBlank(void);

void FontTest_DrawScreenText(FontState* arg0) {
    g_PaletteBuffers[DISPLAY_SUB].bg[0] = 0;
    SysFont_InitWithFont(&arg0->font, 1, TRUE);
    SysFont_SetPos(&arg0->font, 0, 0);
    arg0->font.widthScale = 1;
    SysFont_SetPos(&arg0->font, 0, 0);
    SysFont_SetMsg(&arg0->font, SYSMSG_FONT_CHECK_TEXT);
    SysFont_DrawCurrentToScreen(&arg0->font, arg0->unk_21B3C + 2, arg0->unk_21B40 + 2, 0);
    SysFont_Destroy(&arg0->font);
}

void FontTest_DrawSpriteText(FontState* arg0) {
    SysFont_InitWithFont(&arg0->spriteFont, 1, TRUE);
    SysCode msg[6]    = {4, SYSFONT_CODE_LINEBREAK, 5, 6, 7, SYSFONT_CODE_STR_END};
    u16     order[22] = {1, 2, 4, 6, 3, 5, 22, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21};
    s32     offset[2] = {-64, -64};
    SysFont_SetPos(&arg0->spriteFont, 20, 10);
    SysFont_SetMsgPtr(&arg0->spriteFont, msg);
    SysFont_DrawCurrentToSprite(&arg0->spriteFont, &arg0->unk_21AF0, TRUE);
    SysFont_Destroy(&arg0->spriteFont);
}

void FontTest_ReleaseFont(FontState* arg0) {
    PaletteMgr_ReleaseResource(g_PaletteManagers[1], arg0->unk_21AAC);
    Mem_Free(&gDebugHeap, arg0->unk_21AA8);
}

void FontTest_LoadFont(FontState* arg0) {
    s32   slot = DatMgr_AllocateSlot();
    Data* pack;
    u16*  charData;
    u16*  map;

    arg0->unk_21AA8 = SysFont_GetAllocPal(0);
    PaletteMgr_AllocPalette(g_PaletteManagers[1], arg0->unk_21AA8, 0, 0, 1);
    pack            = DatMgr_LoadPackEntry(slot, NULL, 0, &FontTest_FontBin, 1, TRUE);
    charData        = Data_GetPackEntryData(pack, 1);
    map             = Data_GetPackEntryData(pack, 2);
    arg0->unk_21B40 = charData;
    arg0->unk_21B3C = map;
}

static SpriteFrameInfo* FontTest_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallback(sprite, mode);
}

void FontTest_LoadSprites(FontState* arg0) {
    SpriteAnimation anim = {
        .bits_7_9          = 5,
        .bits_10_11        = 1,
        .bits_12_13        = 1,
        .pos               = {50, 50},
        .frameInfoCallback = FontTest_GetFrameInfo,
        .binIden           = &FontTest_WindowBin,
        .unk_18            = 2,
        .unk_22            = 3,
        .animIndex         = 1,
    };

    anim.packIndex = 22;
    anim.unk_1C    = 2;
    anim.unk_20    = 1;
    anim.unk_26    = 3;
    anim.unk_28    = 4;
    anim.animIndex = 1;
    anim.dataType  = DatMgr_AllocateSlot();
    _Sprite_Load(&arg0->unk_21AB0, &anim);

    anim.packIndex = 1;
    anim.animIndex = 1;
    anim.pos.x     = 200;
    _Sprite_Load(&arg0->unk_21AF0, &anim);

    arg0->unk_21AB0.cellIndex = 1;
    arg0->unk_21AF0.cellIndex = 1;
    arg0->unk_21B30           = arg0->unk_21AB0.charData->bitmapIndex / 4;
    arg0->unk_21B30           = arg0->unk_21AF0.charData->bitmapIndex / 4;
}

void FontTest_Load(FontState* arg0) {
    SysCode msg[6] = {4, SYSFONT_CODE_LINEBREAK, 5, 6, 7, SYSFONT_CODE_STR_END};

    FS_LoadOverlay(0, &OVERLAY_31_ID);
    FontTest_LoadFont(arg0);
    FontTest_LoadSprites(arg0);
    Sprite_Update(&arg0->unk_21AB0);
    Sprite_RenderFrame(&arg0->unk_21AB0);
    Sprite_Update(&arg0->unk_21AF0);
    Sprite_RenderAltPalette(&arg0->unk_21AF0, 0, 0, 2);
    OamMgr_CommitMain();
    FontTest_DrawScreenText(arg0);
    DC_PurgeAll();

    u16* val = arg0->unk_21B3C + 2;
    func_0203ab7c(3, val, G2S_GetBG0ScrPtr(), 0x800);

    val = arg0->unk_21B40 + 2;
    func_0203ab7c(3, val, G2S_GetBG0CharPtr(), 0x8000);

    PaletteMgr_Flush(g_PaletteManagers[0], 0);
    PaletteMgr_Flush(g_PaletteManagers[1], 0);
}

FontTest_Unload(FontState* arg0) {
    FS_UnloadOverlay(0, &OVERLAY_31_ID);
    Sprite_Release(&arg0->unk_21AB0);
    Sprite_Release(&arg0->unk_21AF0);
    FontTest_ReleaseFont(arg0);
}

static const char* FontTest_SequenceName = "Seq_Text()";

void FontTest_Init(FontState* arg0) {
    char* sequence = FontTest_SequenceName;
    arg0           = Mem_AllocHeapTail(&gDebugHeap, sizeof(FontState));
    Mem_SetSequence(&gDebugHeap, arg0, sequence);
    MainOvlDisp_SetCbArg(arg0);

    arg0->unk_11584 = DatMgr_AllocateSlot();
    FontTest_RegisterVBlank();
    arg0->unk_11580 = ResourceMgr_ReinitManagers(&arg0->unk_00000);

    g_PaletteBuffers[DISPLAY_MAIN].bg[0]                = 0;
    g_PaletteBuffers[DISPLAY_SUB].bg[0]                 = 0;
    g_DisplaySettings.controls[DISPLAY_MAIN].brightness = 0;
    g_DisplaySettings.controls[DISPLAY_SUB].brightness  = 0;

    FontTest_Load(arg0);
    MainOvlDisp_NextProcessStage();
}

void FontTest_Update(FontState* arg0) {
    TouchInput_Update();
    Input_PollState(&InputStatus);
    if (SysControl.buttonState.pressedButtons & INPUT_BUTTON_A) {
        FontTest_DrawSpriteText(arg0);
    }

    if (func_02041458() == FALSE) {
        SysControl.buttonState.pressedButtons = 0;
        SysControl.buttonState.currButtons    = 0;
        TouchInput_Init();
    }

    if (SysControl.buttonState.pressedButtons & INPUT_BUTTON_SELECT) {
        OverlayTag tag;
        MainOvlDisp_Pop(&tag);
    }

    if (SysControl.buttonState.pressedButtons & INPUT_BUTTON_R) {
        Mem_ValidateSequences(&gDebugHeap);
        Mem_ValidateSequences(&gMainHeap);
    }
}

void FontTest_Destroy(FontState* arg0) {
    FontTest_Unload(arg0);
    ResourceMgr_ReinitManagers(NULL);
    DatMgr_ClearSlot(arg0->unk_11584);
    Mem_Free(&gDebugHeap, arg0);
}

static const OverlayProcess OvlProc_FontTest = {
    .init = FontTest_Init,
    .main = FontTest_Update,
    .exit = FontTest_Destroy,
};

void ProcessOverlay_FontTest(FontState* arg0) {
    s32 stage = MainOvlDisp_GetProcessStage();
    if (stage == PROCESS_STAGE_EXIT) {
        FontTest_Destroy(arg0);
    } else {
        OvlProc_FontTest.funcs[stage](arg0);
    }
}

void FontTest_InitDisplay(void) {
    Interrupts_Init();
    HBlank_Init();
    GX_Init();
    func_0202b878();
    DMA_Init(256);
    Display_Init();
    GX_DisableBankForLCDC();
    GX_SetBankForLCDC(0x1ff);
    GX_SetBankForTex(3);
    GX_SetBankForTexPltt(0x40);
    GX_SetBankForBG(0x20);
    GX_SetBankForOBJ(0x10);
    GX_SetBankForBGExtPltt(0);
    GX_SetBankForOBJExtPltt(0);
    GX_SetBankForSubBG(4);
    GX_SetBankForSubOBJ(8);
    GX_SetBankForSubBGExtPltt(0x80);
    GX_SetBankForSubOBJExtPltt(0x100);
    MI_CpuFill(0, 0x6800000, 0xa4000);
    MI_CpuFill(0, 0x6000000, 0x80000);
    MI_CpuFill(0, 0x6200000, 0x20000);
    MI_CpuFill(0, 0x6400000, 0x40000);
    MI_CpuFill(0, 0x6600000, 0x20000);
    MI_CpuFill(0, 0x6800000, 0xa4000);
    Display_CommitSynced();

    g_DisplaySettings.controls[DISPLAY_MAIN].dispMode  = GX_DISPMODE_GRAPHICS;
    g_DisplaySettings.controls[DISPLAY_MAIN].bgMode    = GX_BGMODE_0;
    g_DisplaySettings.controls[DISPLAY_MAIN].dimension = GX2D3D_MODE_3D;
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX2D3D_MODE_3D);

    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 16, 0, 0, 0x1000);

    g_DisplaySettings.engineState[0].bgSettings[0].priority = 1;
    g_DisplaySettings.engineState[0].bgSettings[0].priority = 1; // intentionally duplicated line for match
    g_DisplaySettings.engineState[0].bgSettings[1].priority = 1;
    g_DisplaySettings.engineState[0].bgSettings[2].priority = 1;
    g_DisplaySettings.engineState[0].bgSettings[3].priority = 1;

    g_DisplaySettings.engineState[0].bgSettings[0].mosaic = 0;
    g_DisplaySettings.engineState[0].bgSettings[1].mosaic = 0;
    g_DisplaySettings.engineState[0].bgSettings[2].mosaic = 0;
    g_DisplaySettings.engineState[0].bgSettings[3].mosaic = 0;

    g_DisplaySettings.controls[DISPLAY_MAIN].objTileMode = GX_OBJTILEMODE_1D_32K;
    g_DisplaySettings.controls[DISPLAY_MAIN].objBmpMode  = GX_OBJBMPMODE_1D_128K;
    g_DisplaySettings.controls[DISPLAY_SUB].objTileMode  = GX_OBJTILEMODE_1D_128K;
    g_DisplaySettings.controls[DISPLAY_SUB].objBmpMode   = GX_OBJBMPMODE_1D_128K;
    Display_SetMainLayers(LAYER_BG0 | LAYER_OBJ);
    data_0206aa78                                  = 0x300010;
    data_0206aa7c                                  = 0x400040;
    g_DisplaySettings.controls[DISPLAY_SUB].bgMode = GX_BGMODE_0;

    GXs_SetGraphicsMode(0);

    Display_InitSubBG0(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 0, 1, 0, 0x4);

    g_DisplaySettings.engineState[1].bgSettings[0].priority = 3;
    g_DisplaySettings.engineState[1].bgSettings[1].priority = 3;
    g_DisplaySettings.engineState[1].bgSettings[2].priority = 3;
    g_DisplaySettings.engineState[1].bgSettings[3].priority = 3;

    g_DisplaySettings.engineState[1].bgSettings[0].mosaic = 0;
    g_DisplaySettings.engineState[1].bgSettings[1].mosaic = 0;
    g_DisplaySettings.engineState[1].bgSettings[2].mosaic = 0;
    g_DisplaySettings.engineState[1].bgSettings[3].mosaic = 0;

    g_DisplaySettings.controls[DISPLAY_SUB].objTileMode = GX_OBJTILEMODE_1D_128K;
    g_DisplaySettings.controls[DISPLAY_SUB].objBmpMode  = GX_OBJBMPMODE_1D_128K;

    Display_SetSubLayers(LAYER_BG0 | LAYER_OBJ);

    REG_POWER_CNT &= ~0x8000;
    OamMgr_Init3DSpritePipeline();
    g_DisplaySettings.engineState[0].blendMode   = 1;
    g_DisplaySettings.engineState[0].blendLayer0 = 1;
    g_DisplaySettings.engineState[0].blendLayer1 = 63;
    g_DisplaySettings.engineState[0].blendCoeff0 = 10;
    g_DisplaySettings.engineState[0].blendCoeff1 = 6;
    OamMgr_InitExtended();
    OamMgr_ResetCommandQueues(&g_OamMgr[DISPLAY_MAIN]);
    OamMgr_ResetCommandQueues(&g_OamMgr[DISPLAY_SUB]);
}

void FontTest_VBlank(void) {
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

void FontTest_RegisterVBlank(void) {
    FontTest_InitDisplay();
    Interrupts_RegisterVBlankCallback(FontTest_VBlank, TRUE);
}
