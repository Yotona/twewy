#include "nitro/gx/gx_state.h"
#include "nitro/reg.h"

GXState GxState;

void GX_InitGXState(void) {
    GxState.lcdc          = 0;
    GxState.bg            = 0;
    GxState.obj           = 0;
    GxState.arm7          = 0;
    GxState.tex           = 0;
    GxState.texPltt       = 0;
    GxState.clearImage    = 0;
    GxState.bgExtPltt     = 0;
    GxState.objExtPltt    = 0;
    GxState.subBg         = 0;
    GxState.subObj        = 0;
    GxState.subBgExtPltt  = 0;
    GxState.subObjExtPltt = 0;
    REG_VRAM_CNT_ABCD     = 0;
    REG_VRAM_CNT_E        = 0;
    REG_VRAM_CNT_F        = 0;
    REG_VRAM_CNT_G        = 0;
    REG_VRAM_CNT_HI       = 0;
}