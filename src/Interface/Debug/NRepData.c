#include "Display.h"
#include "Engine/Core/DMA.h"
#include "Engine/Core/Interrupts.h"
#include "Engine/Core/OamMgr.h"
#include "Engine/Core/System.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/IO/Input.h"
#include "Engine/IO/TouchInput.h"
#include "Engine/Overlay/OverlayDispatcher.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/ResourceMgr.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "Interface/Debug/NRep.h"
#include "SpriteMgr.h"
#include "Util/SysFont.h"
#include "common_data.h"
#include <nitro/fs/overlay.h>
#include <nitro/os/cache.h>
#include <nitro/reg.h>
#include <nitro/types.h>

s32 func_ov043_020c6b70(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s16 arg4, s16 arg5) {
    if ((arg0 >= arg2) && (arg0 <= (s32)(arg2 + arg4)) && (arg1 >= arg3) && (arg1 <= (s32)(arg3 + arg5))) {
        return 1;
    }
    return 0;
}

void func_ov043_020c6bac(Sprite* sprite, s16 frame) {
    void* anim   = Data_GetPackEntryData(sprite->resourceData, 3);
    void* frames = Data_GetPackEntryData(sprite->resourceData, 2);

    Sprite_ChangeAnimation(sprite, anim, frame, frames);
}

void func_ov043_020c6bf8(NRepContext* ctx) {
    return;
}

void func_ov043_020c6bfc(NRepContext* ctx) {
    return;
}

s16 func_ov043_020c6c00(s16 x, s16 y) {
    VtxXY pos[2] = {
        {205, 2},
        {230, 2},
    };
    VtxXY size = {23, 19};
    s16   i;

    for (i = 0; i < 2; i++) {
        if (func_ov043_020c6b70(x, y, pos[i].x, pos[i].y, size.x, size.y) == 1) {
            return i;
        }
    }
    return -1;
}

void func_ov043_020c6ca8(MenuBgResource* res, s32 engine, s32 layer, s32 binIndex, s32 palStart, u32 palCount) {
    res->data        = DatMgr_LoadRawData(1, NULL, 0, &NRep_BinIdentifiers[binIndex]);
    res->charData    = Data_GetPackEntryData(res->data, 1);
    res->screenMap   = Data_GetPackEntryData(res->data, 2);
    res->paletteData = Data_GetPackEntryData(res->data, 3);
    if (engine == DISPLAY_MAIN) {
        MenuBg_AllocResources(res, DISPLAY_MAIN, layer, palStart, palCount);
    } else {
        MenuBg_AllocResources(res, DISPLAY_SUB, layer, palStart, palCount);
    }
}

void func_ov043_020c6ea8(MenuBgResource* arg0, s32 arg1) {
    if (arg1 == 0) {
        BgResMgr_ReleaseChar(g_BgResourceManagers[0], arg0->charResource);
        BgResMgr_ReleaseScreen(g_BgResourceManagers[0], arg0->screenResource);
        PaletteMgr_ReleaseResource(g_PaletteManagers[DISPLAY_MAIN], arg0->paletteResource);
    } else {
        BgResMgr_ReleaseChar(g_BgResourceManagers[1], arg0->charResource);
        BgResMgr_ReleaseScreen(g_BgResourceManagers[1], arg0->screenResource);
        PaletteMgr_ReleaseResource(g_PaletteManagers[DISPLAY_SUB], arg0->paletteResource);
    }
    DatMgr_ReleaseData(arg0->data);
}

void func_ov043_020c6f30(MenuBgResource* arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    func_ov043_020c6ea8(arg0, arg1);
    func_ov043_020c6ca8(arg0, arg1, arg2, arg3, arg4, arg5);
}

void func_ov043_020c6f78(MenuBgResource* arg0) {
    arg0->data            = NULL;
    arg0->screenResource  = NULL;
    arg0->charResource    = NULL;
    arg0->paletteResource = NULL;
    arg0->screenMap       = NULL;
    arg0->charData        = NULL;
    arg0->paletteData     = NULL;
}

void func_ov043_020c6f9c(NRepContext* ctx) {
    for (s32 i = 0; i < 4; i++) {
        func_ov043_020c6f78(&ctx->subRes[i]);
        func_ov043_020c6f78(&ctx->mainRes[i]);
    }
    func_ov043_020c6ca8(&ctx->mainRes[1], 0, 1, 2, 15, 1);
    func_ov043_020c6ca8(&ctx->mainRes[2], 0, 2, 1, 1, 1);
    func_ov043_020c6ca8(&ctx->mainRes[3], 0, 3, 0, 0, 1);
    func_ov043_020c6ca8(&ctx->subRes[1], 1, 1, 5, 15, 1);
    func_ov043_020c6ca8(&ctx->subRes[3], 1, 3, 4, 1, 13);
}

void func_ov043_020c707c(NRepContext* ctx) {
    return;
}

void func_ov043_020c7080(NRepContext* ctx) {
    func_ov043_020c6ea8(&ctx->mainRes[1], 0);
    func_ov043_020c6ea8(&ctx->mainRes[2], 0);
    func_ov043_020c6ea8(&ctx->mainRes[3], 0);
    func_ov043_020c6ea8(&ctx->subRes[1], 1);
    func_ov043_020c6ea8(&ctx->subRes[3], 1);
}
