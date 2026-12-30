#include "Battle/BattleRegion.h"
#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss04.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BossExp1.h"
#include "Battle/Psych/Tasks/BtlPsy.h"
#include "Display.h"
#include "Engine/Core/OamMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include "Engine/File/DatMgr.h"
#include "Engine/File/PacMgr.h"
#include "Engine/Math/Rect.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/TexVram.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "FixedPoint.h"
#include "SpriteMgr.h"
#include <nitro/fx.h>
#include <nitro/fx/fx_matrix.h>
#include <nitro/gx/gx_bgcnt.h>
#include <nitro/mi/cpumem.h>

static void func_ov019_020f4608(BtlBoss04_RG* rg);
static void func_ov019_020f46c8(BtlBoss04_RG* rg);
static void func_ov019_020f4818(BtlBoss04_RG* rg);
static void func_ov019_020f496c(BtlBoss04_RG* rg);
static void func_ov019_020f4b9c(BtlBoss04_RG* rg);
static void func_ov019_020f57c4(BtlBoss04_RG* rg);
static s32  BtlBoss04_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static s32 data_ov019_020faa54;

static const u8 data_ov019_020fa4a4[4] = {10, 14, 15, 16};

static const OamCellBounds data_ov019_020fa4c4 = {512, 512, -512, -512};

static const SpriteAnimation data_ov019_020fa4d4 = {
    .bits_0_1   = 1,
    .dataType   = 1,
    .bits_7_9   = 5,
    .bits_12_13 = 1,
    .unk_02.raw = 0x800,
    .unk_20     = 10,
    .unk_22     = 2,
    .animIndex  = 1,
};

static const s32 data_ov019_020fa52c[36] = {
    0,  7,  8,  9,  4,  5,  6, 10, 11, 13, 14, 15, 17, 10, 11, 13, 14, 15,
    17, 18, 19, 20, 21, 22, 7, 8,  9,  18, 19, 21, 23, 24, 25, 26, 27, 28,
};

static OamCellPos func_ov019_020f31c4(OamCellPiece* piece) {
    OamCellPos pos;

    pos.x = piece->attr1 & 0x1FF;
    pos.y = (u8)piece->attr0;
    if (pos.x >= 0x100) {
        pos.x -= 0x200;
    }
    if (pos.y >= 128) {
        pos.y -= 0x100;
    }
    return pos;
}

static void func_ov019_020f3224(OamCellBounds* bounds, OamCellPiece* piece) {
    OamCellPos    pos   = func_ov019_020f31c4(piece);
    OamCellShape* shape = OamMgr_GetCellShape(piece);
    OamCellBounds box;

    box.left   = pos.x;
    box.top    = pos.y;
    box.right  = pos.x + shape->width;
    box.bottom = pos.y + shape->height;
    *bounds    = box;
}

// Nonmatching
static void func_ov019_020f329c(OamCellPiece* piece, void* screen, s32* position, OamCellBounds* bounds, s32 paletteBase,
                                s32 flipVertical, s32 flipHorizontal, s32 charBase, u32 mappingMode, s32 wrapH, s32 wrapV) {
    s32 screenX;
    s32 screenY;
    s32 column;
    s32 row;
    s32 firstColumn;
    u32 charName;
    s32 firstRow;

    OamCellShape* shape        = OamMgr_GetCellShape(piece);
    OamCellPos    pos          = func_ov019_020f31c4(piece);
    OamCellPos    tileCountPos = pos;
    s32           tileBase     = paletteBase + F2I(piece->attr2);
    if (flipHorizontal) {
        firstColumn = (((bounds->right - (s16)((u16)tileCountPos.x)) +
                        ((u32)((bounds->right - (s16)((u16)tileCountPos.x)) >> 2) >> 0x1D)) >>
                       3) -
                      1;
    } else {
        firstColumn = (((s16)((u16)tileCountPos.x) - bounds->left) +
                       ((u32)(((s16)((u16)tileCountPos.x) - bounds->left) >> 2) >> 0x1D)) >>
                      3;
    }
    if (flipVertical) {
        firstRow = (((bounds->bottom - tileCountPos.y) + ((u32)((bounds->bottom - tileCountPos.y) >> 2) >> 0x1D)) >> 3) - 1;
    } else {
        firstRow = ((tileCountPos.y - bounds->top) + ((u32)((tileCountPos.y - bounds->top) >> 2) >> 0x1D)) >> 3;
    }
    s32 flipY = (piece->attr1 & 0x2000) >> 0xD;
    s32 flipX = F2I(piece->attr1 & 0x1000);
    if (flipVertical) {
        flipY = ~flipY & 1;
    }
    if (flipHorizontal) {
        flipX = ~flipX & 1;
    }
    switch (mappingMode) {
        default:
            break;
        case 0:
        case 2:
            charName = piece->charName & 0x1FFF;
            break;
        case 1:
        case 3:
            charName = piece->attr2 & 0x3FF;
            break;
    }
    s32 tileY = 0;
    if (piece->attr0 & 0x2000) {
        charName = (charName + (charName >> 0x1F)) >> 1;
    }
    if (shape->unk_04 > 0) {
        s32 offsetY    = 0;
        s32 paletteRow = charName + charBase;
        do {
            s32 tileX = 0;
            if (shape->unk_00 > 0) {
                s32 offsetX = 0;
                do {
                    if (wrapH == 0) {
                        if (flipHorizontal) {
                            screenX = (position[0] - (s16)((u16)tileCountPos.x)) - offsetX;
                        } else {
                            screenX = position[0] + (s16)((u16)tileCountPos.x) + offsetX;
                        }
                        if ((screenX > -8) && (screenX < 0x100)) {
                            goto block_32;
                        }
                    } else {
                    block_32:
                        if (wrapV == 0) {
                            if (flipVertical) {
                                screenY = (position[1] - tileCountPos.y) - offsetY;
                            } else {
                                screenY = position[1] + tileCountPos.y + offsetY;
                            }
                            if ((screenY > -8) && (screenY < 192)) {
                                goto block_38;
                            }
                        } else {
                        block_38:
                            if (flipHorizontal) {
                                column = firstColumn - tileX;
                            } else {
                                column = firstColumn + tileX;
                            }
                            if (flipVertical) {
                                row = firstRow - tileY;
                            } else {
                                row = firstRow + tileY;
                            }
                            ((u16*)screen)[column + (row << 5)] = (paletteRow + ((tileY * shape->unk_00) + tileX)) |
                                                                  (flipX << 0xA) | (flipY << 0xB) | I2F(tileBase);
                        }
                    }
                    tileX++;
                    offsetX += 8;
                } while (tileX < shape->unk_00);
            }
            tileY++;
            offsetY += 8;
        } while (tileY < shape->unk_04);
    }
}

static const SpriteAnimation data_ov019_020fa500 = {
    .bits_0_1   = 1,
    .dataType   = 1,
    .bits_7_9   = 5,
    .bits_12_13 = 1,
    .unk_02.raw = 0x800,
    .unk_20     = 0,
    .unk_22     = 2,
    .animIndex  = 1,
};

static s32 func_ov019_020f356c(Unk_Bitfield attrs) {
    return attrs.unk_05 & 0x10;
}

static s32 func_ov019_020f3588(Unk_Bitfield attrs) {
    return attrs.unk_05 & 0x8;
}

static u16 func_ov019_020f35a4(Sprite* sprite) {
    return ((u16*)sprite->cellTable)[sprite->cellIndex * 4 + 1];
}

static OamCellPiece* func_ov019_020f35c0(Sprite* sprite) {
    SpriteCell* cells = sprite->cellTable;

    return (OamCellPiece*)&((u16*)cells)[cells[sprite->cellIndex].pieceOffset];
}

static void func_ov019_020f35d8(OamCellBounds* out, Sprite* sprite) {
    OamCellBounds total = data_ov019_020fa4c4;
    OamCellBounds bounds;
    s32           i;

    if ((sprite->cellTable == NULL) || (sprite->cellIndex < 0)) {
        *out = total;
    } else {
        s32           count  = func_ov019_020f35a4(sprite);
        OamCellPiece* pieces = func_ov019_020f35c0(sprite);
        for (i = 0; i < count; i++) {
            func_ov019_020f3224(&bounds, (OamCellPiece*)&((u16*)pieces)[i * 4]);
            Rect_Union((s32*)&total, (s32*)&total, (s32*)&bounds);
        }
        *out = total;
    }
}

// Nonmatching
static void func_ov019_020f3694(Ov019BgSprite* bgSprite, void* screen, OamCellBounds* bounds, s32 paletteBase, s32 charBase,
                                u32 mappingMode, s32 wrapH, s32 wrapV) {
    s32 position[2];
    s32 attrs[2];

    if (bounds->left != 0x200) {
        if (bgSprite->sprite.cellTable != NULL) {
            if (bgSprite->sprite.cellIndex >= 0) {
                u16           pieceCount = func_ov019_020f35a4(&bgSprite->sprite);
                OamCellPiece* pieces     = func_ov019_020f35c0(&bgSprite->sprite);
                position[0]              = bgSprite->sprite.posX + bgSprite->sprite.scaleX;
                position[1]              = bgSprite->sprite.posY + bgSprite->sprite.scaleY;
                attrs[1]                 = func_ov019_020f356c(bgSprite->sprite.unk_0A);
                attrs[0]                 = func_ov019_020f3588(bgSprite->sprite.unk_0A);
                for (s32 i = 0; i < pieceCount; i++) {
                    func_ov019_020f329c(&pieces[i], screen, position, bounds, paletteBase, attrs[1], attrs[0], charBase,
                                        mappingMode, wrapH, wrapV);
                }
            }
        }
    }
}

// Nonmatching
static void func_ov019_020f37b8(Ov019BgSprite* bgSprite, SpriteFrameInfo* frameInfo, Unk_Bitfield attrs) {
    u32 size;
    u32 engine = bgSprite->sprite.bits_0_1;

    if (bgSprite->charRes == NULL) {
        if (!(((BgResourceData*)bgSprite->sprite.unk34)->header.format & 0xF0)) {
            size = ((((BgResourceData*)bgSprite->sprite.unk34)->header.raw & ~255) >> 8) - 4;
        } else {
            size = (((BgResourceData*)bgSprite->sprite.unk34)->header.raw & ~255) >> 8;
        }
        BgResource* bgResource = BgResMgr_AllocChar32(g_BgResourceManagers[engine], bgSprite->sprite.unk34,
                                                      Display_GetBGSettings(engine, bgSprite->bgLayer)->charBase, 8, size);
        bgSprite->charRes      = bgResource;
        if (bgResource != NULL) {
            MI_CpuSet(g_BgResourceManagers[engine]->vramBase + ((bgResource->bitmapIndex - 1) << 8), 0, 256);
        }
    }
}

// Nonmatching
static void func_ov019_020f386c(Ov019BgSprite* bgSprite, SpriteFrameInfo* frameInfo, Unk_Bitfield attrs) {
    OamCellPiece* piece = frameInfo->cellPieces;

    bgSprite->sprite.lastCellPieces = piece;
    u32 engine                      = bgSprite->sprite.bits_0_1;
    OamMgr_QueueCellCharTransfers(&g_OamMgr[engine],
                                  g_BgResourceManagers[engine]->vramBase +
                                      (g_DisplaySettings.engineState[engine].bgSettings[bgSprite->bgLayer].charBase << 0xE),
                                  0x100, (s32)((BgResourceData*)bgSprite->sprite.unk34)->payload, piece);
    MI_CpuSet(g_BgResourceManagers[engine]->vramBase +
                  (g_DisplaySettings.engineState[engine].bgSettings[bgSprite->bgLayer].charBase << 0xE),
              0, 256);
}

static void func_ov019_020f3924(void* bgSprite) {
    Sprite*          sprite     = bgSprite;
    SpriteFrameInfo* renderData = sprite->frameInfoCallback(sprite, 0, SPRITE_FRAME_RENDER);
    u32              engine     = sprite->bits_0_1;

    if (sprite->bits_7) {
        if (renderData->cellPieces != NULL) {
            Unk_Bitfield attrs = sprite->unk_0A;

            switch (sprite->bits_3_4) {
                case 0:
                case 2:
                    func_ov019_020f37b8(bgSprite, renderData, attrs);
                    break;
                case 1:
                case 3:
                    func_ov019_020f386c(bgSprite, renderData, attrs);
                    break;
                default:
                    break;
            }
        }
        if (sprite->paletteData != NULL && sprite->paletteData->sourcePalette != sprite->unk3C) {
            PaletteMgr_SetSource(g_PaletteManagers[engine], sprite->paletteData, sprite->unk3C);
        }
    }
}

static s32 func_ov019_020f39f0(Ov019BgSprite* bgSprite, SpriteAnimation* anim) {
    Sprite* sprite = &bgSprite->sprite;
    s32     index[5];

    Sprite_Init(sprite);
    sprite->bits_0_1      = anim->bits_0_1;
    sprite->bit_2         = anim->bit_6;
    sprite->bits_3_4      = anim->bits_10_11;
    sprite->animationMode = anim->bits_12_13;
    sprite->unk_0A        = anim->unk_02;
    sprite->posX          = anim->pos.x;
    sprite->posY          = anim->pos.y;
    index[0]              = 4;
    index[1]              = anim->unk_1C;
    index[2]              = anim->unk_20;
    index[3]              = anim->unk_26;
    index[4]              = anim->unk_28;
    s32 dataType          = anim->dataType;
    switch (anim->unk_18) {
        case 0: {
            BinIdentifier* iden = anim->binIden;

            sprite->resourceData = (BinMgr_FindById(iden) == NULL) ? DatMgr_LoadRawData(dataType, NULL, 0, iden)
                                                                   : DatMgr_LoadUncompressedBin(dataType, iden);
        } break;
        case 1: {
            BinIdentifier* iden = anim->binIden;

            sprite->resourceData = (BinMgr_FindById(iden) == NULL) ? DatMgr_LoadCompressedBin(dataType, NULL, 0, iden)
                                                                   : DatMgr_LoadResource(dataType, iden);
        } break;
        case 2: {
            BinIdentifier* iden = anim->binIden;
            s16            idx  = anim->packIndex;

            sprite->resourceData = (BinMgr_FindById(iden) == NULL) ? DatMgr_LoadPackEntry(dataType, NULL, 0, iden, idx, 0)
                                                                   : DatMgr_LoadPackEntryDirect(dataType, iden, idx, 0);
        } break;
        case 3: {
            BinIdentifier* iden = anim->binIden;
            s16            idx  = anim->packIndex;

            sprite->resourceData = (BinMgr_FindById(iden) == NULL) ? DatMgr_LoadPackEntry(dataType, NULL, 0, iden, idx, 1)
                                                                   : DatMgr_LoadPackEntryDirect(dataType, iden, idx, 1);
        } break;
        case 4:
            sprite->resourceData = DatMgr_GeneratePackedData(dataType, NULL, NULL, anim->binIden, &index);
            if (index[1] > 0) {
                index[1] = 1;
            }
            index[3] = 3;
            if (index[2] > 0) {
                index[2] = 2;
            }
            index[4] = 4;
            break;
    }
    Sprite_ChangeAnimation(sprite, Data_GetPackEntryData(sprite->resourceData, index[4]), anim->animIndex,
                           Data_GetPackEntryData(sprite->resourceData, index[3]));
    if (index[1] > 0) {
        sprite->unk34  = Data_GetPackEntryData(sprite->resourceData, index[1]);
        sprite->bit_13 = 1;
    }
    s32 tmp22        = anim->unk_22;
    u32 paletteSlots = tmp22;
    if (index[2] > 0) {
        s32 tmp24 = anim->unk_24;
        if ((tmp24 == 0) || (tmp24 == 0xFFFF)) {
            if (tmp22 == 0) {
                PackEntry* entries = sprite->resourceData->buffer + sizeof(PackHeader);

                paletteSlots = ((entries[index[2]].size + 0x1F) & ~0x1F) >> 5; // palette bytes -> 16-color slots
            }
        } else if (tmp22 == 0) {
            paletteSlots = 1;
        }
        sprite->unk3C  = Data_GetPackEntryData(sprite->resourceData, index[2]);
        sprite->bit_14 = 1;
    }
    // The palette is allocated later (func_ov019_020f3f2c); only its slot count is kept here.
    bgSprite->paletteCount = paletteSlots;
    sprite->lastCellPieces = NULL;
    if (anim->frameInfoCallback != NULL) {
        sprite->frameInfoCallback = anim->frameInfoCallback;
    }
    sprite->owner = anim->owner;
    sprite->frameInfoCallback(sprite, anim->callbackArg, SPRITE_FRAME_LOAD);
    return 1;
}

static void func_ov019_020f3dec(Ov019BgSprite* bgSprite) {
    bgSprite->sprite.frameInfoCallback(&bgSprite->sprite, 0, 3);
    if (bgSprite->sprite.resourceData != NULL) {
        DatMgr_ReleaseData(bgSprite->sprite.resourceData);
    }
    Sprite_Init(&bgSprite->sprite);
}

static void func_ov019_020f3e20(Ov019BgSprite* bgSprite) {
    u32 engine     = bgSprite->sprite.bits_0_1;
    s32 isFlippedH = func_ov019_020f3588(bgSprite->sprite.unk_0A);
    s32 isFlippedV = func_ov019_020f356c(bgSprite->sprite.unk_0A);
    s32 hOffset    = I2F(0 - (bgSprite->bounds.left + (bgSprite->sprite.posX + bgSprite->sprite.scaleX)));
    s32 vOffset    = I2F(0 - (bgSprite->bounds.top + (bgSprite->sprite.posY + bgSprite->sprite.scaleY)));

    if (isFlippedH) {
        hOffset += I2F(bgSprite->bounds.left + bgSprite->bounds.right);
    }
    if (isFlippedV) {
        vOffset += I2F(bgSprite->bounds.top + bgSprite->bounds.bottom);
    }

    Display_SetBGOffset(engine, bgSprite->bgLayer, hOffset, vOffset);
}

static void func_ov019_020f3f2c(Ov019BgSprite* bgSprite) {
    u32 engine = bgSprite->sprite.bits_0_1;

    bgSprite->paletteLoaded = 1;
    if (bgSprite->sprite.paletteData == NULL) {
        if (bgSprite->sprite.unk3C != NULL) {
            bgSprite->sprite.paletteData =
                PaletteMgr_AllocPaletteNoProto(g_PaletteManagers[engine], bgSprite->sprite.unk3C, bgSprite->paletteSlotType,
                                               bgSprite->paletteStart, bgSprite->paletteCount);
        }
    }
}

static void func_ov019_020f3f9c(Ov019BgSprite* bgSprite) {
    u32 engine = bgSprite->sprite.bits_0_1;

    bgSprite->paletteLoaded = 0;
    BgResMgr_ReleaseScreen(g_BgResourceManagers[engine], bgSprite->screenRes);
    BgResMgr_ReleaseChar(g_BgResourceManagers[engine], bgSprite->charRes);
    PaletteMgr_ReleaseResource(g_PaletteManagers[engine], bgSprite->sprite.paletteData);
    bgSprite->screenRes          = NULL;
    bgSprite->charRes            = NULL;
    bgSprite->sprite.paletteData = NULL;
}

const TaskHandle Tsk_BtlBoss04_RG = {"Tsk_BtlBoss04._RG", BtlBoss04_RG_RunTask, sizeof(BtlBoss04_RG)};

static void func_ov019_020f4010(Ov019BgSprite* bgSprite) {
    MI_CpuSet(bgSprite, 0, sizeof(*bgSprite));
    Sprite_Init(&bgSprite->sprite);
}

static void func_ov019_020f4034(Ov019BgSprite* bgSprite) {
    if (bgSprite->paletteLoaded) {
        Sprite_Update(&bgSprite->sprite);
    }
}

// Nonmatching
static void func_ov019_020f4050(Ov019BgSprite* bgSprite) {
    OamCellBounds bounds;
    u32           count;
    u32           engine = bgSprite->sprite.bits_0_1;

    if (bgSprite->paletteLoaded) {
        func_ov019_020f3924(bgSprite);
        u32 screenBase     = g_DisplaySettings.engineState[engine].bgSettings[bgSprite->bgLayer].screenBase;
        u32 screenSizeText = g_DisplaySettings.engineState[engine].bgSettings[bgSprite->bgLayer].screenSizeText;
        switch (screenSizeText) {
            default:
                break;
            case 0:
                count = 0x800;
                break;
            case 1:
            case 2:
                count = 0x1000;
                break;
            case 3:
                count = 0x2000;
                break;
        }
        MI_CpuSet(((BgResourceData*)bgSprite->screenStorage)->payload, 0, count);
        func_ov019_020f35d8(&bounds, &bgSprite->sprite);
        bgSprite->bounds = bounds;
        func_ov019_020f3694(bgSprite, ((BgResourceData*)bgSprite->screenStorage)->payload, &bgSprite->bounds,
                            bgSprite->paletteStart,
                            8 / (g_DisplaySettings.engineState[engine].bgSettings[bgSprite->bgLayer].colorMode + 1),
                            bgSprite->sprite.bits_3_4, 0, 0);
        BgResMgr_ReleaseScreen(g_BgResourceManagers[engine], bgSprite->screenRes);
        bgSprite->screenRes =
            BgResMgr_AllocScreen(g_BgResourceManagers[engine], bgSprite->screenStorage, screenBase, screenSizeText);
        func_ov019_020f3e20(bgSprite);
    }
}

static s32 func_ov019_020f41c8(Ov019BgSprite* bgSprite, Ov019BgSpriteParams* params) {
    if (bgSprite->sprite.resourceData == NULL && bgSprite->screenRes == NULL && bgSprite->charRes == NULL &&
        bgSprite->sprite.paletteData == NULL)
    {
        func_ov019_020f4010(bgSprite);
        bgSprite->bgLayer         = params->bgLayer;
        bgSprite->paletteSlotType = params->paletteSlotType;
        bgSprite->paletteStart    = params->paletteStart;
        func_ov019_020f39f0(bgSprite, &params->anim);
        func_ov019_020f3f2c(bgSprite);
        return 1;
    }
    return 0;
}

static void func_ov019_020f423c(Ov019BgSprite* bgSprite) {
    func_ov019_020f3f9c(bgSprite);
    if (bgSprite->sprite.frameInfoCallback != NULL) {
        func_ov019_020f3dec(bgSprite);
    }
}

static s32 func_ov019_020f4260(BattleActor* actor) {
    if (gBoss04IsAltForm) {
        return 120;
    }
    return 112;
}

static s32 func_ov019_020f427c(BattleActor* actor) {
    return 0;
}

static s32 func_ov019_020f4284(BattleActor* actor) {
    if (gBoss04IsAltForm) {
        return -23;
    }
    return -16;
}

static void func_ov019_020f42a0(BtlBoss04_RG* rg) {
    u8 entryIndex = data_ov019_020fa4a4[gBoss04DamageLevel];

    if (gBoss04LightningFlash) {
        entryIndex += 7;
    }
    void* resource                    = Data_GetPackEntryData(rg->bgSprites[0].sprite.resourceData, entryIndex);
    rg->base.sprite.basePaletteSource = resource;
    rg->base.sprite.sprite.unk3C      = resource;
    rg->bgSprites[0].sprite.unk3C     = resource;
}

static void func_ov019_020f430c(SpriteAnimation* anim, s32 index) {
    SpriteAnimation params = data_ov019_020fa4d4;

    params.binIden   = &BtlBoss04_Idens[4];
    params.unk_1C    = 4;
    params.unk_26    = 5;
    params.animIndex = index + 1;
    params.unk_28    = 6;
    *anim            = params;
}

static void func_ov019_020f4390(SpriteAnimation* anim, s32 index) {
    SpriteAnimation params = data_ov019_020fa500;

    params.binIden   = &BtlBoss04_Idens[4];
    params.unk_1C    = 7;
    params.unk_26    = 8;
    params.animIndex = index + 1;
    params.unk_28    = 9;
    *anim            = params;
}

static void func_ov019_020f4414(Ov019BgSprite* bgSprite, s32 index) {
    Ov019BgSpriteParams params;

    func_ov019_020f430c(&params.anim, index);
    params.bgLayer         = 1;
    params.paletteSlotType = 0;
    params.paletteStart    = 13;
    func_ov019_020f41c8(bgSprite, &params);
}

static void func_ov019_020f4454(Ov019BgSprite* bgSprite, s32 index) {
    Ov019BgSpriteParams params;

    func_ov019_020f4390(&params.anim, index);
    params.bgLayer         = 2;
    params.paletteSlotType = 0;
    params.paletteStart    = 13;
    func_ov019_020f41c8(bgSprite, &params);
}

static void func_ov019_020f4494(BtlBoss04_RG* rg, s32 animTableIndex, s32 playOnce) {
    Sprite_ChangeAnimation(&rg->bgSprites[0].sprite, rg->bgSprites[0].sprite.animData, animTableIndex + 1,
                           rg->bgSprites[0].sprite.cellTable);
    Sprite_ChangeAnimation(&rg->bgSprites[1].sprite, rg->bgSprites[1].sprite.animData, animTableIndex + 1,
                           rg->bgSprites[1].sprite.cellTable);
    if (playOnce & 1) {
        rg->bgSprites[0].sprite.animationMode = 2;
        rg->bgSprites[1].sprite.animationMode = 2;
    } else {
        rg->bgSprites[0].sprite.animationMode = 1;
        rg->bgSprites[1].sprite.animationMode = 1;
    }
    BtlSprite_SetAnimFromTable(&rg->base.sprite, animTableIndex, playOnce);
}

static void func_ov019_020f4544(BtlBoss04_RG* rg) {
    func_ov019_020f4494(rg, data_ov019_020fa52c[rg->base.partner->sprite.animTableIndex],
                        (u16)(rg->base.partner->sprite.sprite.animationMode - 1));
}

static void func_ov019_020f457c(BtlBoss04_RG* rg, void (*callback)(BtlBoss04_RG*)) {
    BtlEnmAi_ResetState(&rg->base);
    rg->unk_1D0 = callback;
    rg->unk_1CC = 0;
    rg->unk_1C4 = 0;
}

static void func_ov019_020f45a0(BtlBoss04_RG* rg) {
    if (rg->unk_1C4 == 0) {
        rg->unk_1C4 = 100;
    }
    if (rg->unk_1C4 > 0) {
        func_02026590(&rg->unk_1C0->panOffsetY, 0, rg->unk_1C4);
        rg->unk_1C4--;
    }
    if (rg->unk_1C4 <= 0) {
        func_ov019_020f457c(rg, func_ov019_020f4608);
    }
}

static void func_ov019_020f4608(BtlBoss04_RG* rg) {
    switch (rg->base.partner->sprite.animTableIndex) {
        case 4: {
            s32 value           = data_ov019_020faa54;
            data_ov019_020faa54 = value + 1;
            if ((value % 2)) {
                func_ov019_020f457c(rg, func_ov019_020f46c8);
                return;
            }
            func_ov019_020f457c(rg, func_ov019_020f4818);
            break;
        }
        case 24:
        case 1:
            func_ov019_020f457c(rg, func_ov019_020f496c);
            break;
        case 27:
        case 19:
            func_ov019_020f457c(rg, func_ov019_020f4b9c);
            break;
        default:
            func_ov019_020f4544(rg);
            break;
    }
}

static void func_ov019_020f46c8(BtlBoss04_RG* rg) {
    BattleEnemyActor* partner = rg->base.partner;

    switch (rg->unk_1CC) {
        case 0:
            if (rg->unk_1C4 == 0) {
                func_ov019_020f4494(rg, 1, 1);
                BtlEnmAi_PlaySe(&rg->base, SEIDX_HIGASHI_N_BTL_ATCM04);
            }
            if (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite)) {
                rg->unk_1C4 = 0;
                rg->unk_1CC++;
            } else {
                rg->unk_1C4++;
            }
            break;
        case 1:
            if (rg->unk_1C4 == 0) {
                func_ov019_020f4494(rg, 2, 0);
                BtlEnmAi_AttackCharacter(262, &rg->base, rg->base.actor.position.x);
                BtlEnmAi_PlaySe(&rg->base, SEIDX_SE_B004_PUNCH_BIG);
                BtlEnmAi_PlaySe(&rg->base, SEIDX_SE_B004_PUNCH_BIG_HIT);
            }
            if (partner->sprite.animTableIndex == 6) {
                rg->unk_1C4 = 0;
                rg->unk_1CC++;
            } else {
                rg->unk_1C4++;
            }
            break;
        case 2:
            if (rg->unk_1C4 == 0) {
                func_ov019_020f4494(rg, 3, 1);
            }
            if (partner->sprite.animTableIndex != 6) {
                func_ov019_020f457c(rg, func_ov019_020f4608);
                return;
            }
            rg->unk_1C4++;
    }
}

static void func_ov019_020f4818(BtlBoss04_RG* rg) {
    BattleEnemyActor* partner = rg->base.partner;

    switch (rg->unk_1CC) {
        case 0:
            if (rg->unk_1C4 == 0) {
                func_ov019_020f4494(rg, 4, 1);
                BtlEnmAi_PlaySe(&rg->base, SEIDX_HIGASHI_N_BTL_ATCM03);
            }
            if (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite)) {
                rg->unk_1C4 = 0;
                rg->unk_1CC++;
            } else {
                rg->unk_1C4++;
            }
            break;
        case 1:
            if (rg->unk_1C4 == 0) {
                func_ov019_020f4494(rg, 5, 0);
                BtlEnmAi_AttackCharacter(261, &rg->base, rg->base.actor.position.x);
                BtlPsy_FldShake_CreateTask();
                BtlEnmAi_PlaySe(&rg->base, SEIDX_SE_B004_PUNCH_BIG);
                BtlEnmAi_PlaySe(&rg->base, SEIDX_SE_B004_PUNCH_BIG_HIT);
            }
            if (partner->sprite.animTableIndex == 6) {
                rg->unk_1C4 = 0;
                rg->unk_1CC++;
            } else {
                rg->unk_1C4++;
            }
            break;
        case 2:
            if (rg->unk_1C4 == 0) {
                func_ov019_020f4494(rg, 6, 1);
            }
            if (partner->sprite.animTableIndex != 6) {
                func_ov019_020f457c(rg, func_ov019_020f4608);
                return;
            }
            rg->unk_1C4++;
    }
}

static void func_ov019_020f496c(BtlBoss04_RG* rg) {
    BattleEnemyActor* actor = rg->base.partner;

    switch (rg->unk_1CC) {
        case 0:
            if (rg->unk_1C4 == 0) {
                func_ov019_020f4494(rg, 7, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite)) {
                rg->unk_1C4 = 0;
                rg->unk_1CC++;
            } else {
                rg->unk_1C4++;
            }
            break;
        case 1:
            if (rg->unk_1C4 == 0) {
                func_ov019_020f4494(rg, 8, 0);
                BtlBoss04_EffAbsorb_CreateTask(&rg->base, I2F_RND(func_ov019_020f4260(&rg->base.actor) + 24),
                                               I2F_RND(func_ov019_020f427c(&rg->base.actor) + 24),
                                               I2F_RND(func_ov019_020f4284(&rg->base.actor)));
            }
            if ((actor->sprite.animTableIndex == 3) || (actor->sprite.animTableIndex == 26)) {
                rg->unk_1C4 = 0;
                rg->unk_1CC++;
            } else {
                rg->unk_1C4++;
            }
            break;
        case 2:
            if (rg->unk_1C4 == 0) {
                func_ov019_020f4494(rg, 9, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite)) {
                func_ov019_020f457c(rg, func_ov019_020f4608);
                return;
            }
            rg->unk_1C4++;
    }
}

// Nonmatching: conversion scheduling and switch layout differ from retail.
static void func_ov019_020f4b9c(BtlBoss04_RG* rg) {
    BattleEnemyActor* partner = rg->base.partner;

    switch (rg->unk_1CC) {
        case 0:
            if (rg->unk_1C4 == 0) {
                func_ov019_020f4494(rg, 18, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite)) {
                rg->unk_1C4 = 0;
                rg->unk_1CC++;
            } else {
                rg->unk_1C4++;
            }
            break;
        case 1:
            if (rg->unk_1C4 == 0) {
                func_ov019_020f4494(rg, 19, 0);
                fx32 depth  = FX32_CONVERT(func_ov019_020f427c(&rg->base.actor) + func_ov019_020f4284(&rg->base.actor) + 96);
                fx32 spawnX = FX32_CONVERT(func_ov019_020f4260(&rg->base.actor) - 32);
                s32  height = rg->unk_1C0->height / 2;
                BtlBoss04_EffLightBallLrg_CreateTask(&rg->base, spawnX, height, depth - height);
            }
            s32 timer = rg->unk_1C4;
            if (gBoss04IsAltForm) {
                if (timer % 40 == 0) {
                    fx32 depth2 =
                        FX32_CONVERT(func_ov019_020f427c(&rg->base.actor) + func_ov019_020f4284(&rg->base.actor) + 96);
                    fx32 spawnX2 = FX32_CONVERT(func_ov019_020f4260(&rg->base.actor) - 32);
                    s32  height2 = rg->unk_1C0->height / 2;
                    BtlBoss04_EffLightBallSml_RG_CreateTaskVariant1(rg, spawnX2, height2 + 0x1000, depth2 - height2);
                }
            } else if (timer % 60 == 0) {
                fx32 depth3  = FX32_CONVERT(func_ov019_020f427c(&rg->base.actor) + func_ov019_020f4284(&rg->base.actor) + 96);
                fx32 spawnX3 = FX32_CONVERT(func_ov019_020f4260(&rg->base.actor) - 32);
                s32  height3 = rg->unk_1C0->height / 2;
                BtlBoss04_EffLightBallSml_RG_CreateTaskVariant0(rg, spawnX3, height3 + 0x1000, depth3 - height3);
            }
            rg->unk_1C4++;
            if (partner->sprite.animTableIndex == 21) {
                rg->unk_1C4 = 0;
                rg->unk_1CC++;
            }
            if (partner->sprite.animTableIndex == 29) {
                rg->unk_1C4 = 0;
                rg->unk_1CC += 2;
            }
            break;
        case 2:
            if (rg->unk_1C4 == 0) {
                func_ov019_020f4494(rg, 20, 1);
            }
            rg->unk_1C4++;
            if (partner->sprite.animTableIndex == 22) {
                rg->unk_1C4 = 0;
                rg->unk_1CC++;
            }
            if (partner->sprite.animTableIndex == 0) {
                func_ov019_020f457c(rg, func_ov019_020f4608);
            }
            break;
        case 3:
            if (rg->unk_1C4 == 0) {
                func_ov019_020f4494(rg, 21, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite) == 0) {
                rg->unk_1C4++;
            } else {
                func_ov019_020f457c(rg, func_ov019_020f4608);
            }
            break;
    }
}

static void func_ov019_020f50a8(BtlBoss04_RG* rg) {
    switch (rg->unk_1CC) {
        case 0:
            if ((rg->unk_1C4 == 0) && (rg->base.actor.flags & 0x2000)) {
                BtlEnmAi_GrantRewards(&rg->base);
            }
            if (BossExp1_IsRunning()) {
                func_ov019_020f57c4(rg);
                rg->unk_1C4 = 0;
                rg->unk_1CC++;
            } else {
                rg->unk_1C4++;
            }
            break;
        case 1:
            if ((gBattle->flags & BATTLE_FLAG_SPECIAL) == 0) {
                rg->unk_1D4 = 0;
            } else {
                rg->unk_1C4++;
            }
            break;
    }
}

static void func_ov019_020f5150(BtlBoss04_RG* rg) {
    if ((gBattle->flags & BATTLE_FLAG_SPECIAL) == 0) {
        func_ov019_020f457c(rg, func_ov019_020f4608);
    }
}

static void func_ov019_020f5180(void) {
    Display_InitSubBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 2, 3, 0, 0x420C);
    Display_InitSubBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 6, 6, 1, 0x4618);
    g_DisplaySettings.engineState[1].bgSettings[1].priority = 2;
    g_DisplaySettings.engineState[1].bgSettings[2].priority = 1;
    g_DisplaySettings.controls[1].layers |= 6;
}

static void func_ov019_020f5220(void) {
    g_DisplaySettings.controls[1].layers &= ~2;
    g_DisplaySettings.controls[1].layers &= ~4;
}

static void func_ov019_020f523c(BtlBoss04_RG* rg) {
    Sprite* sprite = &rg->bgSprites[0].sprite;

    if (sprite->cellTable != NULL) {
        OamCellPos result         = func_ov019_020f31c4(func_ov019_020f35c0(sprite));
        rg->base.actor.position.x = FX32_CONVERT(result.x + (sprite->scaleX + func_ov019_020f4260(&rg->base.actor)) + 4);
        rg->base.actor.position.y = FX32_CONVERT(func_ov019_020f427c(&rg->base.actor)) + rg->unk_1C0->height / 2;
        rg->base.actor.position.z =
            FX32_CONVERT(result.y + (sprite->scaleY + func_ov019_020f4284(&rg->base.actor)) + 4) - rg->unk_1C0->height / 2;
    }
}

static void func_ov019_020f53f8(BtlBoss04_RG* rg) {
    func_ov019_020f5180();
    func_ov019_020f4414(&rg->bgSprites[0], 22);
    func_ov019_020f4454(&rg->bgSprites[1], 22);
    BtlSprite_LoadFromTable(1, &rg->base.sprite, &BtlBoss04_Idens[4], data_ov019_020fa190, 22, 10, 224);
}

static void func_ov019_020f5460(BtlBoss04_RG* rg) {
    if (gBattle->flags & BATTLE_FLAG_FIELDS_STOPPED) {
        if (func_ov019_020f98e0() == 0) {
            func_ov019_020f3f9c(&rg->bgSprites[0]);
            func_ov019_020f3f9c(&rg->bgSprites[1]);
            rg->unk_1C0->flags &= ~1;
        }
    } else if (rg->base.sprite.sprite.resourceData != 0) {
        func_ov019_020f5180();
        rg->bgSprites[0].bgLayer = 1;
        func_ov019_020f3f2c(&rg->bgSprites[0]);
        rg->bgSprites[1].bgLayer = 2;
        func_ov019_020f3f2c(&rg->bgSprites[1]);
        if (func_ov019_020f98e0()) {
            rg->unk_1C0->flags |= 1;
        }
    }
    func_ov019_020f4034(&rg->bgSprites[0]);
    func_ov019_020f4034(&rg->bgSprites[1]);
    BtlSprite_Update(&rg->base.sprite);
    func_ov019_020f523c(rg);
}

static void func_ov019_020f5538(BtlBoss04_RG* rg) {
    if (((gBattle->flags & BATTLE_FLAG_FIELDS_STOPPED) == 0) || ((gBattle->flags & BATTLE_FLAG_FEAT) == 0)) {
        s32 z;
        s32 screenX                  = BtlStage_ToScreenX(1, I2F_RND(func_ov019_020f4260(&rg->base.actor)));
        z                            = I2F_RND(func_ov019_020f4284(&rg->base.actor));
        s32 screenY                  = BtlStage_ToScreenY(1, I2F_RND(func_ov019_020f427c(&rg->base.actor)), z);
        rg->bgSprites[0].sprite.posX = screenX;
        rg->bgSprites[0].sprite.posY = screenY;
        rg->bgSprites[1].sprite.posX = screenX;
        rg->bgSprites[1].sprite.posY = screenY;
        func_ov019_020f4050(&rg->bgSprites[0]);
        func_ov019_020f4050(&rg->bgSprites[1]);
        s32 z2;
        s32 screenX2 = BtlStage_ToScreenX(1, I2F_RND(func_ov019_020f4260(&rg->base.actor)));
        z2           = I2F_RND(func_ov019_020f4284(&rg->base.actor));
        BtlSprite_SetPosition(&rg->base.sprite, screenX2,
                              BtlStage_ToScreenY(1, I2F_RND(func_ov019_020f427c(&rg->base.actor)), z2));
        BtlSprite_SetSortKey(&rg->base.sprite, 0x7FDFFFFF);
        BtlSprite_Render(&rg->base.sprite);
    }
}

static void func_ov019_020f57c4(BtlBoss04_RG* rg) {
    func_ov019_020f5220();
    func_ov019_020f423c(&rg->bgSprites[0]);
    func_ov019_020f423c(&rg->bgSprites[1]);
    BtlSprite_Release(&rg->base.sprite);
}

static s32 BtlBoss04_RG_Init(TaskPool* pool, Task* task, void* args) {
    BtlBoss04_RG* rg = task->data;

    MI_CpuSet(rg, 0, sizeof(*rg));
    rg->unk_1C0 = &gBattle->stages[1];
    BtlEnmMgr_PlacePartner((rg->unk_1C0->width / 2) + I2F(80), rg->unk_1C0->height / 2);
#ifdef REGION_USA
    gBattle->flags |= BATTLE_FLAG_NO_GUARD_TURN;
#endif
    rg->unk_1C0->viewX  = rg->unk_1C0->targetX;
    rg->unk_1C0->focusY = rg->unk_1C0->targetY;
    rg->unk_1C0->focusZ = rg->unk_1C0->targetZ;
    BtlEnmMgr_InitActor(&rg->base, args);
    rg->base.actor.centerOffsetX = 0;
    rg->base.actor.centerHeight  = 0;
    rg->base.actor.position.x    = (rg->unk_1C0->width / 2) - I2F(64);
    rg->base.actor.position.y    = rg->unk_1C0->height / 2;
    rg->base.actor.position.z    = 0;
    rg->unk_1D4                  = 1;
    BtlEnmAi_AddToSubList(&rg->base);
    func_ov019_020f53f8(rg);
    func_ov019_020f457c(rg, func_ov019_020f45a0);
    return 1;
}

static s32 BtlBoss04_RG_Update(TaskPool* pool, Task* task, void* args) {
    BtlBoss04_RG* rg = task->data;

    switch (BtlActor_PopPendingCommand(&rg->base.actor)) {
        case 1:
            break;
        case 3:
            func_ov019_020f457c(rg, func_ov019_020f50a8);
            break;
        case 6:
            func_ov019_020f457c(rg, func_ov019_020f5150);
            break;
    }
    if (rg->unk_1D0 != NULL) {
        rg->unk_1D0(rg);
    }
    BtlActor_UpdateEffects(1, &rg->base.actor);
    func_ov019_020f5460(rg);
    return rg->unk_1D4;
}

static s32 BtlBoss04_RG_Render(TaskPool* pool, Task* task, void* args) {
    BtlBoss04_RG* rg = task->data;

    func_ov019_020f42a0(rg);
    func_ov019_020f5538(rg);
    return 1;
}

static s32 BtlBoss04_RG_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlBoss04_RG* rg = task->data;

    func_ov019_020f57c4(rg);
    BtlEnmAi_RemoveFromSubList(&rg->base);
    return 1;
}

static s32 BtlBoss04_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlBoss04_RG_Init,
        .update     = BtlBoss04_RG_Update,
        .render     = BtlBoss04_RG_Render,
        .cleanup    = BtlBoss04_RG_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}
