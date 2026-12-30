#include "Battle/BattleRegion.h"
#include "Battle/Enemy/Boss/Boss06.h"
#include "Engine/Core/DMA.h"
#include "Engine/File/BinMgr.h"
#include "Engine/File/DatMgr.h"
#include "Field/Flash/FO3D.h"
#include "FixedPoint.h"
#include <nitro/g3.h>
#include <nitro/gx.h>
#include <nitro/reg.h>

static u16 gBoss06MainPalette[256];

static const BinIdentifier data_ov021_020f7910[2] = {
    {21,   "Apl_Mot/b_fix.nsbtx"},
    {21, "Apl_Mot/b_fix_a.nsbtx"},
};

static u16 gBoss06SubPalette[32];

// Nonmatching
s32 func_ov021_020f6e18(BtlBoss06Backdrop* backdrop, u16 index) {
    backdrop->position.x   = I2F(128);
    backdrop->position.y   = I2F(96);
    Data* data             = DatMgr_LoadRawData(2, NULL, 0, &data_ov021_020f7910[index * 2]);
    backdrop->resources[0] = data;
    NNSG3dResTex* tex      = func_0202bd5c(data->buffer);
    func_02001b44(1, 0x1C000, (u8*)tex + tex->texOfsData, 0x4000);
    func_02001b44(2, 0x3E00, (u8*)tex + tex->plttOfsData, 0x200);
    Data* data2            = DatMgr_LoadRawData(2, NULL, 0, &data_ov021_020f7910[(index * 2) + 1]);
    backdrop->resources[1] = data2;
    NNSG3dResTex* tex2     = func_0202bd5c(data2->buffer);
    func_02001b44(1, 0x18000, (u8*)tex2 + tex2->texOfsData, 0x4000);
    func_02001b44(2, 0x3DC0, (u8*)tex2 + tex2->plttOfsData, 64);
    return 1;
}

// Nonmatching
void func_ov021_020f6ef4(BtlBoss06Backdrop* backdrop, u32 alpha) {
    GXTexFmt textureFormat[2] = {GX_TEXFMT_PLTT256, 1};
    u32      textureBase[2]   = {0x1C000, 0x18000};
    u32      paletteBase[2]   = {0x3E00, 0x3DC0};
    s32      i;
    u32      polygonId = 0;

    for (i = 0; i < 2; i++, polygonId += 0x1000000) {
        G3_PushMtx();
        G3_Translate(backdrop->position.x, backdrop->position.y, 0);
        REG_GFX_FIFO_MATRIX_SCALE = 0x80000;
        REG_GFX_FIFO_MATRIX_SCALE = 0x80000;
        REG_GFX_FIFO_MATRIX_SCALE = 0x1000;
        func_020370cc(FX_SinCosTable_[0], FX_SinCosTable_[1]);
        REG_GFX_FIFO_TEXTURE_PARAM = (textureFormat[i] << 26) | (textureBase[i] >> 3) | 0x62400000;
        G3_TexPlttBase(paletteBase[i], textureFormat[i]);
        REG_GFX_FIFO_POLYGON_ATTR = polygonId | 0xC0 | (alpha << 16);
        G3_Begin(1);
        REG_GFX_FIFO_VERTEX_TEXCOORD = 0;
        G3_Vtx(0xF800, 0xF800, 0);
        REG_GFX_FIFO_VERTEX_TEXCOORD = 0x8000000;
        (*(vu32*)(REG_BASE | 0x494)) = 0x800F800;
        REG_GFX_FIFO_VERTEX_TEXCOORD = 0x8000800;
        (*(vu32*)(REG_BASE | 0x494)) = 0x8000800;
        REG_GFX_FIFO_VERTEX_TEXCOORD = 0x800;
        (*(vu32*)(REG_BASE | 0x494)) = 0xF8000800;
        G3_End();
        G3_PopMtx(1);
    }
}

// Nonmatching
void func_ov021_020f70f4(BtlBoss06Backdrop* backdrop, u16 brightness) {
    s32           i;
    s32           j;
    NNSG3dResTex* tex         = func_0202bd5c(backdrop->resources[0]->buffer);
    u16*          mainPalette = (const u8*)tex + tex->plttOfsData;

    for (i = 0; i < 0x100; i++) {
        s32 index                 = i;
        u16 green                 = (mainPalette[index] >> 5) & 0x1F;
        u32 blueBits              = mainPalette[index] << 6;
        s32 blueDelta             = (31 - (blueBits >> 0x10)) * brightness;
        u16 red                   = mainPalette[index] & 0x1F;
        s32 greenDelta            = (31 - green) * brightness;
        gBoss06MainPalette[index] = ((((greenDelta / 31) + green) << 0x10) >> 0xB) +
                                    ((((blueDelta / 31) + (blueBits >> 0x10)) << 0x10) >> 6) +
                                    (u16)((((31 - red) * brightness) / 31) + red);
    }
    func_02001b44(2, 0x3E00, gBoss06MainPalette, 0x200);
    NNSG3dResTex* tex2       = func_0202bd5c(backdrop->resources[1]->buffer);
    u16*          subPalette = (const u8*)tex2 + tex2->plttOfsData;
    for (j = 0; j < 32; j++) {
        s32 index2                = j;
        u16 green2                = (subPalette[index2] >> 5) & 0x1F;
        s32 greenDelta2           = (31 - green2) * brightness;
        u16 red2                  = subPalette[index2] & 0x1F;
        u32 blueBits2             = subPalette[index2] << 6;
        s32 blueDelta2            = (31 - (blueBits2 >> 0x10)) * brightness;
        gBoss06SubPalette[index2] = ((((greenDelta2 / 31) + green2) << 0x10) >> 0xB) +
                                    ((((blueDelta2 / 31) + (blueBits2 >> 0x10)) << 0x10) >> 6) +
                                    (u16)((((31 - red2) * brightness) / 31) + red2);
    }
    func_02001b44(2, 0x3DC0, gBoss06SubPalette, 64);
}

void func_ov021_020f72c8(BtlBoss06Backdrop* backdrop) {
    DatMgr_ReleaseData(backdrop->resources[0]);
    DatMgr_ReleaseData(backdrop->resources[1]);
}
