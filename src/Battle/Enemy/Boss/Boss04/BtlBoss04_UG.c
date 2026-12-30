#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/Boss/Boss04.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BossExp1.h"
#include "Display.h"
#include "Engine/Core/OamMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include "Engine/File/DatMgr.h"
#include "Engine/File/PacMgr.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/Math/Random.h"
#include "Engine/Math/Rect.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Sound/SndMgr.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "FixedPoint.h"
#include "SpriteMgr.h"
#include <nitro/fx.h>
#include <nitro/gx/gx_bgcnt.h>
#include <nitro/mi/cpumem.h>

static void func_ov019_020f6f54(BtlBoss04_UG* ug);
static void func_ov019_020f7304(BtlBoss04_UG* ug);
static void func_ov019_020f74fc(BtlBoss04_UG* ug);
static void func_ov019_020f7698(BtlBoss04_UG* ug);
static void func_ov019_020f7834(BtlBoss04_UG* ug);
static void func_ov019_020f7970(BtlBoss04_UG* ug);
static void func_ov019_020f7ad0(BtlBoss04_UG* ug);
static void func_ov019_020f7c2c(BtlBoss04_UG* ug);
static void func_ov019_020f8080(BtlBoss04_UG* ug);
static void func_ov019_020f8228(BtlBoss04_UG* ug);
static void func_ov019_020f83e0(BtlBoss04_UG* ug);
static void func_ov019_020f85c8(BtlBoss04_UG* ug);
static void func_ov019_020f8b90(SpriteAnimation* anim);

static const u8 data_ov019_020fa740[36] = {24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 48, 48, 48, 48, 48,
                                           48, 3,  3,  3,  3,  24, 24, 24, 24, 3,  3,  3,  24, 24, 24, 24, 24, 24};

static void func_ov019_020f8bf0(SpriteAnimation* anim);
static void func_ov019_020f8d38(BtlBoss04_UG* ug);
static void func_ov019_020f8f48(BtlBoss04_UG* ug);

static const SpriteAnimation data_ov019_020fa648 = {
    .bits_0_1   = 0,
    .dataType   = 1,
    .bits_7_9   = 5,
    .bits_12_13 = 1,
    .unk_02.raw = 0x800,
    .unk_1C     = 4,
    .unk_20     = 8,
    .unk_22     = 2,
    .unk_26     = 5,
    .unk_28     = 6,
    .animIndex  = 1,
};

static s32 BtlBoss04_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const OamCellBounds data_ov019_020fa5e8 = {512, 512, -512, -512};

const TaskHandle Tsk_BtlBoss04_UG = {"Tsk_BtlBoss04_UG", BtlBoss04_UG_RunTask, sizeof(BtlBoss04_UG)};

static const u8 data_ov019_020fa730[4] = {7, 11, 12, 13};

static s32 data_ov019_020faa58;

static const u16 data_ov019_020fa6a0[36] = {0, 0, 1, 2, 0, 1, 2, 0, 1, 2, 0, 1, 2, 0, 1, 2, 0, 1,
                                            2, 0, 1, 2, 3, 0, 0, 1, 2, 0, 1, 2, 0, 1, 2, 3, 4, 5};

static OamCellPos func_ov019_020f5a04(OamCellPiece* piece) {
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

static void func_ov019_020f5a64(OamCellBounds* bounds, OamCellPiece* piece) {
    OamCellPos    pos   = func_ov019_020f5a04(piece);
    OamCellShape* shape = OamMgr_GetCellShape(piece);
    OamCellBounds box;

    box.left   = pos.x;
    box.top    = pos.y;
    box.right  = pos.x + shape->width;
    box.bottom = pos.y + shape->height;
    *bounds    = box;
}

// Nonmatching
static void func_ov019_020f5adc(OamCellPiece* piece, void* screen, s32* position, OamCellBounds* bounds, s32 paletteBase,
                                s32 flipVertical, s32 flipHorizontal, s32 charBase, u32 mappingMode, s32 wrapH, s32 wrapV) {
    s32 screenX;
    s32 screenY;
    s32 column;
    s32 row;
    s32 firstColumn;
    u32 charName;
    s32 firstRow;

    OamCellShape* shape        = OamMgr_GetCellShape(piece);
    OamCellPos    pos          = func_ov019_020f5a04(piece);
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

static s32 func_ov019_020f5dac(Unk_Bitfield attrs) {
    return attrs.unk_05 & 0x10;
}

static s32 func_ov019_020f5dc8(Unk_Bitfield attrs) {
    return attrs.unk_05 & 0x8;
}

static u16 func_ov019_020f5de4(Sprite* sprite) {
    return ((u16*)sprite->cellTable)[sprite->cellIndex * 4 + 1];
}

static OamCellPiece* func_ov019_020f5e00(Sprite* sprite) {
    SpriteCell* cells = sprite->cellTable;

    return (OamCellPiece*)&((u16*)cells)[cells[sprite->cellIndex].pieceOffset];
}

static void func_ov019_020f5e18(OamCellBounds* out, Sprite* sprite) {
    OamCellBounds total = data_ov019_020fa5e8;
    OamCellBounds bounds;
    s32           i;

    if ((sprite->cellTable == NULL) || (sprite->cellIndex < 0)) {
        *out = total;
    } else {
        s32           count  = func_ov019_020f5de4(sprite);
        OamCellPiece* pieces = func_ov019_020f5e00(sprite);
        for (i = 0; i < count; i++) {
            func_ov019_020f5a64(&bounds, (OamCellPiece*)&((u16*)pieces)[i * 4]);
            Rect_Union((s32*)&total, (s32*)&total, (s32*)&bounds);
        }
        *out = total;
    }
}

// Nonmatching
static void func_ov019_020f5ed4(Ov019BgSprite* bgSprite, void* screen, OamCellBounds* bounds, s32 paletteBase, s32 charBase,
                                u32 mappingMode, s32 wrapH, s32 wrapV) {
    s32 position[2];
    s32 attrs[2];

    if (bounds->left != 0x200) {
        if (bgSprite->sprite.cellTable != NULL) {
            if (bgSprite->sprite.cellIndex >= 0) {
                u16           pieceCount = func_ov019_020f5de4(&bgSprite->sprite);
                OamCellPiece* pieces     = func_ov019_020f5e00(&bgSprite->sprite);
                position[0]              = bgSprite->sprite.posX + bgSprite->sprite.scaleX;
                position[1]              = bgSprite->sprite.posY + bgSprite->sprite.scaleY;
                attrs[1]                 = func_ov019_020f5dac(bgSprite->sprite.unk_0A);
                attrs[0]                 = func_ov019_020f5dc8(bgSprite->sprite.unk_0A);
                for (s32 i = 0; i < pieceCount; i++) {
                    func_ov019_020f5adc(&pieces[i], screen, position, bounds, paletteBase, attrs[1], attrs[0], charBase,
                                        mappingMode, wrapH, wrapV);
                }
            }
        }
    }
}

// Nonmatching
static void func_ov019_020f5ff8(Ov019BgSprite* bgSprite, SpriteFrameInfo* frameInfo, Unk_Bitfield attrs) {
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
static void func_ov019_020f60ac(Ov019BgSprite* bgSprite, SpriteFrameInfo* frameInfo, Unk_Bitfield attrs) {
    OamCellPiece* piece = frameInfo->cellPieces;

    bgSprite->sprite.lastCellPieces = piece;
    u32 engine                      = bgSprite->sprite.bits_0_1;
    OamMgr_QueueCellCharTransfers(&g_OamMgr[engine],
                                  g_BgResourceManagers[engine]->vramBase +
                                      (Display_GetBGSettings(engine, bgSprite->bgLayer)->charBase << 0xE),
                                  0x100, (s32)((BgResourceData*)bgSprite->sprite.unk34)->payload, piece);
    MI_CpuSet(g_BgResourceManagers[engine]->vramBase + (Display_GetBGSettings(engine, bgSprite->bgLayer)->charBase << 0xE), 0,
              256);
}

static void func_ov019_020f6164(void* bgSprite) {
    Sprite*          sprite     = bgSprite;
    SpriteFrameInfo* renderData = sprite->frameInfoCallback(sprite, 0, SPRITE_FRAME_RENDER);
    u32              engine     = sprite->bits_0_1;

    if (sprite->bits_7) {
        if (renderData->cellPieces != NULL) {
            Unk_Bitfield attrs = sprite->unk_0A;

            switch (sprite->bits_3_4) {
                case 0:
                case 2:
                    func_ov019_020f5ff8(bgSprite, renderData, attrs);
                    break;
                case 1:
                case 3:
                    func_ov019_020f60ac(bgSprite, renderData, attrs);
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

static s32 func_ov019_020f6230(Ov019BgSprite* bgSprite, SpriteAnimation* anim) {
    s32     index[5];
    Sprite* sprite = &bgSprite->sprite;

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

static void func_ov019_020f662c(Ov019BgSprite* bgSprite) {
    bgSprite->sprite.frameInfoCallback(&bgSprite->sprite, 0, 3);
    if (bgSprite->sprite.resourceData != NULL) {
        DatMgr_ReleaseData(bgSprite->sprite.resourceData);
    }
    Sprite_Init(&bgSprite->sprite);
}

static void func_ov019_020f6660(Ov019BgSprite* bgSprite) {
    u32 engine     = bgSprite->sprite.bits_0_1;
    s32 isFlippedH = func_ov019_020f5dc8(bgSprite->sprite.unk_0A);
    s32 isFlippedV = func_ov019_020f5dac(bgSprite->sprite.unk_0A);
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

static void func_ov019_020f676c(Ov019BgSprite* bgSprite) {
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

static void func_ov019_020f67dc(Ov019BgSprite* bgSprite) {
    u32 engine = bgSprite->sprite.bits_0_1;

    bgSprite->paletteLoaded = 0;
    BgResMgr_ReleaseScreen(g_BgResourceManagers[engine], bgSprite->screenRes);
    BgResMgr_ReleaseChar(g_BgResourceManagers[engine], bgSprite->charRes);
    PaletteMgr_ReleaseResource(g_PaletteManagers[engine], bgSprite->sprite.paletteData);
    bgSprite->screenRes          = NULL;
    bgSprite->charRes            = NULL;
    bgSprite->sprite.paletteData = NULL;
}

static void func_ov019_020f6850(Ov019BgSprite* bgSprite) {
    MI_CpuSet(bgSprite, 0, sizeof(*bgSprite));
    Sprite_Init(&bgSprite->sprite);
}

static void func_ov019_020f6874(Ov019BgSprite* bgSprite) {
    if (bgSprite->paletteLoaded) {
        Sprite_Update(&bgSprite->sprite);
    }
}

// Nonmatching
static void func_ov019_020f6890(Ov019BgSprite* bgSprite) {
    OamCellBounds bounds;
    u32           count;
    u32           engine = bgSprite->sprite.bits_0_1;

    if (bgSprite->paletteLoaded) {
        func_ov019_020f6164(bgSprite);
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
        func_ov019_020f5e18(&bounds, &bgSprite->sprite);
        bgSprite->bounds = bounds;
        func_ov019_020f5ed4(bgSprite, ((BgResourceData*)bgSprite->screenStorage)->payload, &bgSprite->bounds,
                            bgSprite->paletteStart,
                            8 / (g_DisplaySettings.engineState[engine].bgSettings[bgSprite->bgLayer].colorMode + 1),
                            bgSprite->sprite.bits_3_4, 0, 0);
        BgResMgr_ReleaseScreen(g_BgResourceManagers[engine], bgSprite->screenRes);
        bgSprite->screenRes =
            BgResMgr_AllocScreen(g_BgResourceManagers[engine], bgSprite->screenStorage, screenBase, screenSizeText);
        func_ov019_020f6660(bgSprite);
    }
}

static s32 func_ov019_020f6a08(Ov019BgSprite* bgSprite, Ov019BgSpriteParams* params) {
    if (bgSprite->sprite.resourceData == NULL && bgSprite->screenRes == NULL && bgSprite->charRes == NULL &&
        bgSprite->sprite.paletteData == NULL)
    {
        func_ov019_020f6850(bgSprite);
        bgSprite->bgLayer         = params->bgLayer;
        bgSprite->paletteSlotType = params->paletteSlotType;
        bgSprite->paletteStart    = params->paletteStart;
        func_ov019_020f6230(bgSprite, &params->anim);
        func_ov019_020f676c(bgSprite);
        return 1;
    }
    return 0;
}

static void func_ov019_020f6a7c(Ov019BgSprite* bgSprite) {
    func_ov019_020f67dc(bgSprite);
    if (bgSprite->sprite.frameInfoCallback != NULL) {
        func_ov019_020f662c(bgSprite);
    }
}

static void func_ov019_020f6aa0(BtlBoss04_UG* ug, s32 index) {
    u32   i;
    void* source = Data_GetPackEntryData(ug->unk_1350, index);

    ug->unk_1360              = source;
    ug->bgSprite.sprite.unk3C = source;
    for (i = 0; i < 3; i++) {
        ug->sprites[i].basePaletteSource  = ug->unk_1360;
        ug->sprites[i].basePalette        = ug->unk_1364;
        ug->sprites[i].sprite.unk3C       = ug->unk_1360;
        ug->sprites[i].sprite.paletteData = ug->unk_1364;
    }
}

static void func_ov019_020f6b14(BtlBoss04_UG* ug) {
    ug->unk_1368 = data_ov019_020fa730[gBoss04DamageLevel];
    func_ov019_020f6aa0(ug, data_ov019_020fa730[gBoss04DamageLevel]);
}

static void func_ov019_020f6b40(BtlBoss04_UG* ug) {
    if ((ug->unk_136C % 10) == 0) {
        ug->unk_1368 = (ug->unk_136C / 10) % 4 + 7;
        func_ov019_020f6aa0(ug, ug->unk_1368);
    }
}

static void func_ov019_020f6b94(BtlBoss04_UG* ug, s32 damage) {
    u32 total = ug->unk_1384;

    ug->unk_1384       = total + damage;
    gBoss04DamageLevel = (s32)(total + damage) / 10;
    if (gBoss04DamageLevel >= 4) {
        gBoss04DamageLevel = 3;
    }
    func_ov019_020f6b14(ug);
}

void func_ov019_020f6be0(BattleActor* actor) {
    func_ov019_020f6b94((BtlBoss04_UG*)actor, 1);
}

static const u16 data_ov019_020fa5cc[3];
static const u16 data_ov019_020fa6e8[36];

// Nonmatching
static void func_ov019_020f6bf0(BtlBoss04_UG* ug, s16 anim, s32 loop) {
    u16 tableIndex;
    s32 i;

    if (ug->base.sprite.animTableIndex != anim) {
        tableIndex      = data_ov019_020fa6a0[anim];
        u16 paletteBase = data_ov019_020fa6e8[anim];
        for (i = 0; i < 3; i++) {
            if (tableIndex == 0 || anim == 33) {
                if (ug->sprites[i].sprite.frameInfoCallback != NULL) {
                    BtlSprite_Release(&ug->sprites[i]);
                }
                BtlEnmMgr_LoadSprite(0, &ug->sprites[i], &BtlBoss04_Idens[6], data_ov019_020fa278, tableIndex, 0,
                                     data_ov019_020fa5cc[i], 2, 2, i + paletteBase);
            }
            BtlSprite_SetAnimFromTable(&ug->sprites[i], tableIndex, loop);
        }
        func_ov019_020f6b14(ug);
        ug->base.sprite.animTableIndex       = anim;
        ug->base.sprite.sprite.animationMode = loop + 1;
    }
}

static void func_ov019_020f6d0c(BtlBoss04_UG* ug, s32 index, s32 index2) {
    if (ug->unk_136C >= index2) {
        if (ug->unk_136C < (index2 + 3)) {
            ug->unk_1354[ug->unk_136C - index2] = DatMgr_LoadPackEntry(
                1, NULL, 0, &BtlBoss04_Idens[6], (s16)((ug->unk_136C + data_ov019_020fa6e8[index]) - index2), 0);
        }
    }
}

static void func_ov019_020f6da0(BtlBoss04_UG* ug) {
    s32 i;

    for (i = 0; i < 3; i++) {
        DatMgr_ReleaseData(ug->unk_1354[i]);
    }
}

static void func_ov019_020f6dcc(BtlBoss04_UG* ug) {
    gBoss04IsAltForm = 1;
    func_ov019_020f8f48(ug);
    func_ov019_020f8d38(ug);
    func_ov019_020f6bf0(ug, 0, 0);
}

static void func_ov019_020f6e04(BtlBoss04_UG* ug) {
    gBoss04IsAltForm = 0;
    func_ov019_020f8f48(ug);
    func_ov019_020f8d38(ug);
    func_ov019_020f6bf0(ug, 23, 0);
}

static void func_ov019_020f6e3c(BtlBoss04_UG* ug) {
    if (ug->unk_1388 == 0) {
        if ((gBattle->bossDamageByPartner + gBattle->bossDamageByPlayer) >= (gBattle->bossMaxHp * 3) / 4) {
            ug->unk_1388 = 1;
            BtlEnmAi_PlaySe(&ug->base, SEIDX_HIGASHI_N_BTL_PNC01);
        }
    }
}

static void func_ov019_020f6e9c(BtlBoss04_UG* ug, void (*callback)(BtlBoss04_UG*)) {
    BattleEnemyActor* partner = ug->base.partner;

    BtlEnmAi_ResetState(&ug->base);
    ug->unk_1378 = callback;
    ug->unk_1374 = 0;
    ug->unk_136C = 0;
    ug->base.actor.flags &= ~0x10;
    if (partner != NULL) {
        partner->actor.flags &= ~0x10;
    }
}

static const SpriteAnimation data_ov019_020fa674 = {
    .bits_0_1   = 0,
    .dataType   = 1,
    .bits_7_9   = 5,
    .bits_12_13 = 1,
    .unk_02.raw = 0x800,
    .unk_1C     = 1,
    .unk_20     = 7,
    .unk_22     = 2,
    .unk_26     = 2,
    .unk_28     = 3,
    .animIndex  = 1,
};

static void func_ov019_020f6ee4(BtlBoss04_UG* ug) {
    if (ug->unk_136C == 0) {
        BtlEnmMgr_SpawnBossBar(&ug->base.actor);
        ug->unk_136C = 100;
    }
    if (ug->unk_136C > 0) {
        ug->unk_136C--;
    }
    if (ug->unk_136C <= 0) {
        BtlEnmAi_PlaySe(&ug->base, SEIDX_HIGASHI_N_BTL_OTHER03);
        func_ov019_020f6e9c(ug, func_ov019_020f6f54);
    }
}

static BOOL data_ov019_020fa9f4 = 1;

static void func_ov019_020f6f54(BtlBoss04_UG* ug) {
    if (ug->unk_136C == 0) {
        if (gBoss04IsAltForm) {
            func_ov019_020f6e04(ug);
        }
        func_ov019_020f6bf0(ug, 23, 0);
        ug->unk_1370 = BtlEnmAi_RollIdleTime(&ug->base);
    }
    if (ug->unk_136C >= ug->unk_1370) {
        if (gBoss04DamageLevel < 3) {
            func_ov019_020f6e9c(ug, func_ov019_020f74fc);
        } else {
            func_ov019_020f6e9c(ug, func_ov019_020f83e0);
        }
    } else {
        ug->unk_136C++;
    }
    if (gBattle->bossHp < ((gBattle->bossMaxHp * 6) / 10)) {
        func_ov019_020f6e9c(ug, func_ov019_020f7304);
    }
}

static void func_ov019_020f704c(BtlBoss04_UG* ug) {
    BattleActor* mainActor = gBattle->player;

    if (ug->unk_136C == 0) {
        if (gBoss04IsAltForm == 0) {
            func_ov019_020f6dcc(ug);
        }
        func_ov019_020f6bf0(ug, 0, 0);
        ug->unk_1370 = BtlEnmAi_RollIdleTime(ug->base.partner);
    }
    if (ug->unk_136C >= ug->unk_1370) {
        if (RNG_Next(gBattle->bossDamageByPartner + gBattle->bossDamageByPlayer) < gBattle->bossDamageByPartner) {
            func_ov019_020f6e9c(ug, func_ov019_020f7834);
        } else {
            BtlBoss04UGCallback states[5] = {func_ov019_020f7970, func_ov019_020f7ad0, func_ov019_020f7c2c,
                                             func_ov019_020f8080, func_ov019_020f8228};
            func_ov019_020f6e9c(ug, states[RNG_Next(5)]);
            if (mainActor->position.x < ((ug->unk_134C->width / 2) - I2F(100))) {
                if (RNG_Next(2)) {
                    func_ov019_020f6e9c(ug, func_ov019_020f7970);
                } else {
                    func_ov019_020f6e9c(ug, func_ov019_020f8080);
                }
            } else if (mainActor->position.x > ((ug->unk_134C->width / 2) + I2F(100))) {
                if (RNG_Next(2)) {
                    func_ov019_020f6e9c(ug, func_ov019_020f7ad0);
                } else {
                    func_ov019_020f6e9c(ug, func_ov019_020f8228);
                }
            } else if (mainActor->position.x < (ug->unk_134C->width / 2)) {
                s32 roll = RNG_Next(100);
                if (roll < 60) {
                    func_ov019_020f6e9c(ug, func_ov019_020f7970);
                } else if (roll < 80) {
                    func_ov019_020f6e9c(ug, func_ov019_020f7c2c);
                } else {
                    func_ov019_020f6e9c(ug, func_ov019_020f8080);
                }
            } else {
                s32 roll2 = RNG_Next(100);
                if (roll2 < 60) {
                    func_ov019_020f6e9c(ug, func_ov019_020f7ad0);
                } else if (roll2 < 80) {
                    func_ov019_020f6e9c(ug, func_ov019_020f7c2c);
                } else {
                    func_ov019_020f6e9c(ug, func_ov019_020f8228);
                }
            }
        }
        if (RNG_Next(6) == 0) {
            func_ov019_020f6e9c(ug, func_ov019_020f7698);
        }
        if (gBoss04DamageLevel >= 3) {
            func_ov019_020f6e9c(ug, func_ov019_020f85c8);
        }
        if ((ug->sprites[0].sprite.currentFrame == 11) && (ug->sprites[0].sprite.frameTimer == 1)) {
            BtlEnmAi_PlaySe(&ug->base, SEIDX_SE_B004_VOC_IDLE);
        }
    } else {
        ug->unk_136C++;
    }
}

static void func_ov019_020f7304(BtlBoss04_UG* ug) {
    BattleEnemyActor* partner = ug->base.partner;

    switch (ug->unk_1374) {
        case 0:
            if (ug->unk_136C == 0) {
                gBoss04LightningEnabled = 0;
                EasyFade_FadeBothDisplays(FADER_SMOOTH, 16, 0x1000);
                ug->unk_1370 = 60;
                ug->base.actor.flags |= 0x10;
                partner->actor.flags |= 0x10;
                BtlEnmAi_PlaySe(&ug->base, SEIDX_SE_B004_FLASH01);
            }
            if (ug->unk_136C == 1) {
                EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x333);
            }
            if (ug->unk_136C < ug->unk_1370) {
                ug->unk_136C++;
            } else {
                ug->unk_136C = 0;
                ug->unk_1374++;
            }
            break;
        case 1:
            if (ug->unk_136C == 0) {
                if (gBoss04IsAltForm) {
                    func_ov019_020f6e04(ug);
                } else {
                    func_ov019_020f6dcc(ug);
                }
                EasyFade_FadeBothDisplays(FADER_SMOOTH, 16, 0x1000);
                ug->unk_1370 = 120;
                BtlEnmAi_PlaySe(&ug->base, SEIDX_SE_B004_FLASH02);
                BtlEnmAi_PlaySe(&ug->base, SEIDX_HIGASHI_N_BTL_FB07);
            }
            if (ug->unk_136C == 1) {
                EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x19A);
            }
            if ((ug->unk_136C >= ug->unk_1370) && (EasyFade_IsFading() == 0)) {
                gBoss04LightningEnabled = 1;
                ug->base.actor.flags &= ~0x10;
                partner->actor.flags &= ~0x10;
                if (gBoss04IsAltForm) {
                    func_ov019_020f6e9c(ug, func_ov019_020f704c);
                } else {
                    func_ov019_020f6e9c(ug, func_ov019_020f6f54);
                }
            } else {
                ug->unk_136C++;
            }
            break;
    }
}

static void func_ov019_020f74fc(BtlBoss04_UG* ug) {
    BattleEnemyActor* partner = ug->base.partner;

    switch (ug->unk_1374) {
        case 0:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0(ug, 24, 1);
                BtlEnmAi_PlaySe(&ug->base, SEIDX_SE_B004_VOC_PRE_ATTACK);
                BtlEnmAi_PlaySe(&ug->base, SEIDX_HIGASHI_N_BTL_FB05);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->sprites[0].sprite)) {
                ug->unk_136C = 0;
                ug->unk_1374++;
            } else {
                ug->unk_136C++;
            }
            break;
        case 1:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0(ug, 25, 0);
                ug->base.actor.flags |= 0x10;
                partner->actor.flags |= 0x10;
                ug->unk_1370 = 120;
                BtlBoss04_EffAbsorb_CreateTask(&ug->base, ug->base.actor.position.x, 0, -I2F(92));
            }
            if (ug->unk_136C < ug->unk_1370) {
                ug->unk_136C++;
            } else {
                ug->base.actor.flags &= ~0x10;
                partner->actor.flags &= ~0x10;
                ug->unk_136C = 0;
                ug->unk_1374++;
            }
            break;
        case 2:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0(ug, 26, 1);
                func_ov019_020f6b94(ug, 10);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->sprites[0].sprite)) {
                func_ov019_020f6e9c(ug, func_ov019_020f6f54);
            } else {
                ug->unk_136C++;
            }
            break;
    }
}

static void func_ov019_020f7698(BtlBoss04_UG* ug) {
    BattleEnemyActor* partner = ug->base.partner;

    switch (ug->unk_1374) {
        case 0:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0(ug, 1, 1);
                BtlEnmAi_PlaySe(&ug->base, SEIDX_SE_B004_VOC_PRE_ATTACK);
                BtlEnmAi_PlaySe(&ug->base, SEIDX_HIGASHI_N_BTL_FB05);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->sprites[0].sprite)) {
                ug->unk_136C = 0;
                ug->unk_1374++;
            } else {
                ug->unk_136C++;
            }
            break;
        case 1:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0(ug, 2, 0);
                ug->base.actor.flags |= 0x10;
                partner->actor.flags |= 0x10;
                ug->unk_1370 = 120;
                BtlBoss04_EffAbsorb_CreateTask(&ug->base, ug->base.actor.position.x, 0, -I2F(108));
            }
            if (ug->unk_136C < ug->unk_1370) {
                ug->unk_136C++;
            } else {
                ug->base.actor.flags &= ~0x10;
                partner->actor.flags &= ~0x10;
                ug->unk_136C = 0;
                ug->unk_1374++;
            }
            break;
        case 2:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0(ug, 3, 1);
                func_ov019_020f6b94(ug, 10);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->sprites[0].sprite)) {
                func_ov019_020f6e9c(ug, func_ov019_020f704c);
            } else {
                ug->unk_136C++;
            }
            break;
    }
}

static void func_ov019_020f7834(BtlBoss04_UG* ug) {
    switch (ug->unk_1374) {
        case 0:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0(ug, 4, 1);
                BtlEnmAi_PlaySe(&ug->base, SEIDX_SE_B004_VOC_ATTACK02);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->sprites[0].sprite)) {
                ug->unk_136C = 0;
                ug->unk_1374++;
            } else {
                ug->unk_136C++;
            }
            break;
        case 1:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0(ug, 5, 0);
                ug->unk_1370 = RNG_Next(30) + 30;
            }
            if (ug->unk_136C < ug->unk_1370) {
                ug->unk_136C++;
            } else {
                ug->unk_136C = 0;
                ug->unk_1374++;
            }
            break;
        case 2:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0(ug, 6, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->sprites[0].sprite)) {
                func_ov019_020f6e9c(ug, func_ov019_020f704c);
            } else {
                ug->unk_136C++;
            }
            break;
    }
}

static void func_ov019_020f7970(BtlBoss04_UG* ug) {
    switch (ug->unk_1374) {
        case 0:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0(ug, 7, 1);
                BtlEnmAi_PlaySe(&ug->base, SEIDX_SE_B004_VOC_ATTACK01);
                BtlEnmAi_PlaySe(&ug->base, SEIDX_HIGASHI_N_BTL_FB04);
            }
            if (ug->unk_136C < 76) {
                ug->unk_136C++;
            } else {
                ug->unk_136C = 0;
                ug->unk_1374++;
            }
            break;
        case 1:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0(ug, 8, 1);
                ug->unk_1370 = 60;
            }
            if (ug->unk_136C == 2) {
                BtlBoss04_EffPunch_CreateTask(ug, ug->base.actor.position.x - I2F(40), I2F(24), 0);
            }
            if (ug->unk_136C < ug->unk_1370) {
                ug->unk_136C++;
            } else {
                ug->unk_136C = 0;
                ug->unk_1374++;
            }
            break;
        case 2:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0(ug, 9, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->sprites[0].sprite)) {
                func_ov019_020f6e9c(ug, func_ov019_020f704c);
            } else {
                ug->unk_136C++;
            }
            break;
    }
}

static void func_ov019_020f7ad0(BtlBoss04_UG* ug) {
    switch (ug->unk_1374) {
        case 0:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0(ug, 10, 1);
                BtlEnmAi_PlaySe(&ug->base, SEIDX_SE_B004_VOC_ATTACK01);
                BtlEnmAi_PlaySe(&ug->base, SEIDX_HIGASHI_N_BTL_FB04);
            }
            if (ug->unk_136C < 76) {
                ug->unk_136C++;
            } else {
                ug->unk_136C = 0;
                ug->unk_1374++;
            }
            break;
        case 1:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0(ug, 11, 1);
            }
            if (ug->unk_136C == 2) {
                BtlBoss04_EffPunch_CreateTask(ug, ug->base.actor.position.x + I2F(40), I2F(24), 0);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->sprites[0].sprite)) {
                ug->unk_136C = 0;
                ug->unk_1374++;
            } else {
                ug->unk_136C++;
            }
            break;
        case 2:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0(ug, 12, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->sprites[0].sprite)) {
                func_ov019_020f6e9c(ug, func_ov019_020f704c);
            } else {
                ug->unk_136C++;
            }
            break;
    }
}

static void func_ov019_020f7c2c(BtlBoss04_UG* ug) {
    switch (ug->unk_1374) {
        case 0:
            BtlEnmAi_PlaySe(&ug->base, SEIDX_HIGASHI_N_BTL_FB04);
            if (RNG_Next(2)) {
                ug->unk_1374 = 1;
            } else {
                ug->unk_1374 = 2;
            }
            break;
        case 1:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0(ug, 30, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->sprites[0].sprite)) {
                ug->unk_136C = 0;
                ug->unk_1374 = 3;
            } else {
                ug->unk_136C++;
            }
            break;
        case 2:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0(ug, 33, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->sprites[0].sprite)) {
                ug->unk_136C = 0;
                ug->unk_1374 = 4;
            } else {
                ug->unk_136C++;
            }
            break;
        case 3:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0(ug, 31, 1);
                BtlEnmAi_PlaySe(&ug->base, SEIDX_SE_B004_PUNCH_BIG);
                ug->unk_1380 = BtlEnmAi_AttackAt(256, &ug->base, ug->base.actor.position.x - I2F(40), I2F(24), 0);
                if (ug->unk_1380 == 1) {
                    BtlEnmAi_PlaySe(&ug->base, SEIDX_SE_B004_PUNCH_BIG_HIT);
                }
                data_ov019_020faa58++;
            }
            if (SpriteMgr_IsAnimationFinished(&ug->sprites[0].sprite)) {
                ug->unk_136C = 0;
                ug->unk_1374 = 5;
            } else {
                ug->unk_136C++;
            }
            break;
        case 4:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0(ug, 34, 1);
                BtlEnmAi_PlaySe(&ug->base, SEIDX_SE_B004_PUNCH_BIG);
                ug->unk_1380 = BtlEnmAi_AttackAt(256, &ug->base, ug->base.actor.position.x + I2F(40), I2F(24), 0);
                if (ug->unk_1380 == 1) {
                    BtlEnmAi_PlaySe(&ug->base, SEIDX_SE_B004_PUNCH_BIG_HIT);
                }
                data_ov019_020faa58++;
            }
            if (SpriteMgr_IsAnimationFinished(&ug->sprites[0].sprite)) {
                ug->unk_136C = 0;
                ug->unk_1374 = 6;
            } else {
                ug->unk_136C++;
            }
            break;
        case 5:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0(ug, 32, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->sprites[0].sprite)) {
                ug->unk_136C = 0;
                ug->unk_1374 = 4;
            } else {
                ug->unk_136C++;
            }
            if (data_ov019_020faa58 > 5) {
                data_ov019_020faa58 = 0;
                func_ov019_020f6e9c(ug, func_ov019_020f704c);
            }
            break;
        case 6:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0(ug, 35, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->sprites[0].sprite)) {
                ug->unk_136C = 0;
                ug->unk_1374 = 3;
            } else {
                ug->unk_136C++;
            }
            if (data_ov019_020faa58 > 5) {
                data_ov019_020faa58 = 0;
                func_ov019_020f6e9c(ug, func_ov019_020f704c);
            }
            break;
        default:
            break;
    }
}

static void func_ov019_020f7fa8(BtlBoss04_UG* ug, s32 halfWidth, s32 x) {
    s32          xVelocity;
    BattleActor* mainActor = gBattle->player;

    if (ug->unk_1380 == 0) {
        BattleAttackInfo attack = *BtlHit_GetAttackInfo(255);
        attack.halfWidth        = halfWidth;
        attack.halfHeight       = 48;
        attack.halfDepth        = 128;
        ug->unk_1380            = BtlEnmAi_AttackAtWithInfo(&attack, &ug->base, x, 0x18000, 0);
        if (ug->unk_1380) {
            if (x) {
                xVelocity = -0xC000;
            } else {
                xVelocity = 0xC000;
            }
            mainActor->xVelocity = xVelocity;
            mainActor->zVelocity = -0x8000;
        }
        if (ug->unk_1380) {
            BtlEnmAi_PlaySe(&ug->base, SEIDX_SE_B004_BIG_SWISH_HIT);
        }
    }
}

static void func_ov019_020f8080(BtlBoss04_UG* ug) {
    switch (ug->unk_1374) {
        case 0:
            func_ov019_020f6d0c(ug, 13, 0);
            if (ug->unk_136C == 3) {
                func_ov019_020f6bf0(ug, 13, 1);
                func_ov019_020f6da0(ug);
                BtlEnmAi_PlaySe(&ug->base, SEIDX_HIGASHI_N_BTL_FB03);
            }
            if (ug->unk_136C < 76) {
                ug->unk_136C++;
            } else {
                ug->unk_136C = 0;
                ug->unk_1374++;
            }
            break;
        case 1:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0(ug, 14, 1);
                ug->unk_1380 = 0;
                func_ov019_020f7fa8(ug, 100, 0);
                BtlEnmAi_PlaySe(&ug->base, SEIDX_SE_B004_BIG_SWISH);
            }
            if (ug->unk_136C == 2) {
                func_ov019_020f7fa8(ug, 188, 0);
            }
            if (ug->unk_136C == 4) {
                func_ov019_020f7fa8(ug, 272, 0);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->sprites[0].sprite)) {
                ug->unk_136C = 0;
                ug->unk_1374++;
            } else {
                ug->unk_136C++;
            }
            break;
        case 2:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0(ug, 15, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->sprites[0].sprite)) {
                func_ov019_020f6e9c(ug, func_ov019_020f704c);
            } else {
                ug->unk_136C++;
            }
            break;
    }
}

static const SpriteAnimation data_ov019_020fa61c = {
    .bits_0_1   = 1,
    .dataType   = 1,
    .bits_7_9   = 5,
    .bits_12_13 = 1,
    .unk_02.raw = 0x800,
    .unk_1C     = 1,
    .unk_20     = 7,
    .unk_22     = 2,
    .unk_26     = 2,
    .unk_28     = 3,
    .animIndex  = 1,
};

static void func_ov019_020f8228(BtlBoss04_UG* ug) {
    switch (ug->unk_1374) {
        case 0:
            func_ov019_020f6d0c(ug, 16, 0);
            if (ug->unk_136C == 3) {
                func_ov019_020f6bf0(ug, 16, 1);
                func_ov019_020f6da0(ug);
                BtlEnmAi_PlaySe(&ug->base, SEIDX_HIGASHI_N_BTL_FB03);
            }
            if (ug->unk_136C < 76) {
                ug->unk_136C++;
            } else {
                ug->unk_136C = 0;
                ug->unk_1374++;
            }
            break;
        case 1:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0(ug, 17, 1);
                ug->unk_1380 = 0;
                func_ov019_020f7fa8(ug, 100, ug->unk_134C->width);
                BtlEnmAi_PlaySe(&ug->base, SEIDX_SE_B004_BIG_SWISH);
            }
            if (ug->unk_136C == 2) {
                func_ov019_020f7fa8(ug, 188, ug->unk_134C->width);
            }
            if (ug->unk_136C == 4) {
                func_ov019_020f7fa8(ug, 272, ug->unk_134C->width);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->sprites[0].sprite)) {
                ug->unk_136C = 0;
                ug->unk_1374++;
            } else {
                ug->unk_136C++;
            }
            break;
        case 2:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0(ug, 18, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->sprites[0].sprite)) {
                func_ov019_020f6e9c(ug, func_ov019_020f704c);
            } else {
                ug->unk_136C++;
            }
            break;
    }
}

static void func_ov019_020f83e0(BtlBoss04_UG* ug) {
    switch (ug->unk_1374) {
        case 0:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0(ug, 27, 1);
                BtlEnmAi_PlaySe(&ug->base, SEIDX_SE_B004_VOC_PRE_ATTACK);
                BtlEnmAi_PlaySe(&ug->base, SEIDX_HIGASHI_N_BTL_FB06);
            }
            if (ug->unk_136C == 69) {
                BtlEnmAi_PlaySe(&ug->base, SEIDX_SE_B004_SPATTACK01);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->sprites[0].sprite)) {
                ug->unk_136C = 0;
                ug->unk_1374++;
            } else {
                ug->unk_136C = ug->unk_136C + 1;
            }
            break;
        case 1:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0(ug, 28, 0);
                ug->unk_1370 = 300;
                BtlBoss04_EffLightBallLrg_CreateTask(&ug->base, ug->base.actor.position.x, 0, -I2F(80));
            }
            if ((ug->unk_136C % 25) == 0) {
                BtlBoss04_EffLightBallSml_UG_CreateTaskVariant0(ug, ug->base.actor.position.x, I2F(24), -I2F(104));
            }
            if ((s32)ug->unk_136C < ug->unk_1370) {
                ug->unk_136C = ug->unk_136C + 1;
            } else {
                SndMgr_StopPlayingSE(SEIDX_SE_B004_SPATTACK01);
                ug->unk_136C = 0;
                ug->unk_1374++;
            }
            break;
        case 2:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0(ug, 29, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->sprites[0].sprite)) {
                func_ov019_020f6e9c(ug, func_ov019_020f6f54);
                gBoss04DamageLevel = 0;
                ug->unk_1384       = 0;
            } else {
                ug->unk_136C = ug->unk_136C + 1;
            }
            break;
    }
    func_ov019_020f6b40(ug);
}

static void func_ov019_020f85c8(BtlBoss04_UG* ug) {
    BattleActor* mainActor = gBattle->player;

    switch (ug->unk_1374) {
        default:
            break;
        case 0:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0(ug, 19, 1);
                BtlEnmAi_PlaySe(&ug->base, SEIDX_SE_B004_VOC_PRE_ATTACK);
                BtlEnmAi_PlaySe(&ug->base, SEIDX_HIGASHI_N_BTL_FB06);
            }
            if (ug->unk_136C == 34) {
                BtlEnmAi_PlaySe(&ug->base, SEIDX_SE_B004_SPATTACK01);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->sprites[0].sprite)) {
                ug->unk_136C = 0;
                ug->unk_1374 = ug->unk_1374 + 1;
            } else {
                ug->unk_136C = ug->unk_136C + 1;
            }
            break;
        case 1:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0(ug, 20, 0);
                ug->unk_1370 = 300;
                BtlBoss04_EffLightBallLrg_CreateTask(&ug->base, ug->base.actor.position.x, 0, -I2F(96));
            }
            if ((ug->unk_136C) % 15 == 0) {
                BtlBoss04_EffLightBallSml_UG_CreateTaskVariant1(ug, ug->base.actor.position.x, I2F(24), -I2F(120));
            }
            if ((s32)ug->unk_136C < ug->unk_1370) {
                ug->unk_136C = ug->unk_136C + 1;
            } else {
                ug->unk_136C = 0;
                ug->unk_1374 = ug->unk_1374 + 1;
            }
            break;
        case 2:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0(ug, 21, 1);
                gBoss04LightningEnabled = 0;
                EasyFade_FadeBothDisplays(FADER_SMOOTH, 16, 0x1000);
                ug->unk_1370 = 120;
                BtlEnmAi_PlaySe(&ug->base, SEIDX_SE_B004_SPATTACK02);
            }
            if (((s32)ug->unk_136C % 30 == 0) && ((s32)ug->unk_136C >= 30)) {
                BtlBoss04_EffLightning_CreateTask(ug, mainActor->position.x, mainActor->position.y, 0);
            }
            if (ug->unk_136C == 1) {
                EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x1000);
            }
            if ((s32)ug->unk_136C < ug->unk_1370) {
                ug->unk_136C = ug->unk_136C + 1;
            } else {
                gBoss04LightningEnabled = 1;
                SndMgr_StopPlayingSE(SEIDX_SE_B004_SPATTACK01);
                ug->unk_136C = 0;
                ug->unk_1374 = ug->unk_1374 + 1;
            }
            break;
        case 3:
            if (ug->unk_136C == 0) {
                func_ov019_020f6bf0(ug, 22, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&ug->sprites[0].sprite)) {
                func_ov019_020f6e9c(ug, func_ov019_020f704c);
                gBoss04DamageLevel = 0;
                ug->unk_1384       = 0;
            } else {
                ug->unk_136C = ug->unk_136C + 1;
            }
            break;
    }
    func_ov019_020f6b40(ug);
}

static const VtxXY BtlBoss04_UG_ExplosionPos[2] = {
    {128, 96},
    {128, 96},
};

static void func_ov019_020f88c0(BtlBoss04_UG* ug) {
    BossExp1Anims anims;

    if (ug->unk_136C == 0) {
        data_ov019_020fa9f4 = 1;
        func_ov019_020f8bf0(&anims.slots[0].anim);
        func_ov019_020f8b90(&anims.slots[2].anim);
        anims.slots[0].anim.pos = BtlBoss04_UG_ExplosionPos[0];
        anims.slots[2].anim.pos = BtlBoss04_UG_ExplosionPos[1];
        anims.slots[1]          = anims.slots[0];
        anims.slots[3]          = anims.slots[2];
        BossExp1_SetAnims(&anims);
    }
    s32 finished = BossExp1_Play(&ug->base);
    if (BossExp1_IsRunning() && data_ov019_020fa9f4) {
        func_ov019_020f8f48(ug);
        data_ov019_020fa9f4 = 0;
    }
    if ((finished == 0) && (EasyFade_IsFading() == 0)) {
        ug->unk_137C = 0;
    } else {
        ug->unk_136C++;
    }
}

static void func_ov019_020f89e4(BtlBoss04_UG* ug) {
    if ((gBattle->flags & BATTLE_FLAG_SPECIAL) == 0) {
        if (gBoss04IsAltForm) {
            func_ov019_020f6e9c(ug, func_ov019_020f704c);
        } else {
            func_ov019_020f6e9c(ug, func_ov019_020f6f54);
        }
    }
}

static void func_ov019_020f8a38(void) {
    // Retail defines these, but only the pan offset is used.
    const s16 unused_48  = 72;
    const s16 unused_140 = 320;
    const s16 panOffsetY = -64;
    const s16 unused_100 = 256;
    const s32 unused_96  = 150;
    const s32 unused_40  = 64;

    BattleStage* camera = &gBattle->stages[0];
    BtlStage_SetFieldRect(0, 96, 432, 416, 496);
    camera->floorSlope = FX_Atan2Idx(0, camera->width);
    camera->floorTop   = 0;
    camera->panOffsetY = I2F(panOffsetY);
}

static void func_ov019_020f8a98(void) {
    BattleStage* camera = &gBattle->stages[1];

    BtlStage_SetFieldRect(1, 128, 432, 384, 504);
    camera->panOffsetY = 0;
}

static void func_ov019_020f8ae0(void* unused) {
    gBattle->stages[0].flags = 0;
    gBattle->stages[1].flags = 0;
    func_ov019_020f8a38();
    func_ov019_020f8a98();
}

static void func_ov019_020f8b18(void) {
    Display_InitMainBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 2, 3, 1, 524);
    g_DisplaySettings.engineState[0].bgSettings[2].priority = 2;
    g_DisplaySettings.controls[0].layers |= 4;
    Display_SetBlendCoeffs(0, 6, 10);
}

static void func_ov019_020f8b90(SpriteAnimation* anim) {
    SpriteAnimation params = data_ov019_020fa61c;

    params.binIden = &BtlBoss04_Idens[8];
    *anim          = params;
}

static void func_ov019_020f8bf0(SpriteAnimation* anim) {
    SpriteAnimation params = data_ov019_020fa648;

    params.binIden = &BtlBoss04_Idens[8];
    *anim          = params;
}

static void func_ov019_020f8c50(SpriteAnimation* anim) {
    SpriteAnimation params = data_ov019_020fa674;

    params.binIden = &BtlBoss04_Idens[5];
    if (gBoss04IsAltForm) {
        params.unk_1C = 1;
        params.unk_26 = 2;
        params.unk_28 = 3;
    } else {
        params.unk_1C = 4;
        params.unk_26 = 5;
        params.unk_28 = 6;
    }
    *anim = params;
}

static void func_ov019_020f8cf8(Ov019BgSprite* bgSprite) {
    Ov019BgSpriteParams params;

    func_ov019_020f8c50(&params.anim);
    params.bgLayer         = 2;
    params.paletteSlotType = 0;
    params.paletteStart    = 13;
    func_ov019_020f6a08(bgSprite, &params);
}

static void func_ov019_020f8d38(BtlBoss04_UG* ug) {
    func_ov019_020f8b18();
    func_ov019_020f8cf8(&ug->bgSprite);
}

static void func_ov019_020f8d50(BtlBoss04_UG* ug) {
    s32 i;

    if (gBattle->flags & BATTLE_FLAG_FIELDS_STOPPED) {
        if (func_ov019_020fa11c() == 0) {
            func_ov019_020f67dc(&ug->bgSprite);
            ug->unk_134C->flags &= ~1;
        }
    } else {
        func_ov019_020f8b18();
        ug->bgSprite.bgLayer = 2;
        func_ov019_020f676c(&ug->bgSprite);
        if (func_ov019_020fa11c()) {
            ug->unk_134C->flags |= 1;
        }
    }
    func_ov019_020f6874(&ug->bgSprite);
    for (i = 0; i < 3; i++) {
        BtlSprite_Update(&ug->sprites[i]);
    }
}

static const u16 data_ov019_020fa5cc[3] = {336, 248, 272};

// Nonmatching
static void func_ov019_020f8e04(BtlBoss04_UG* ug) {
    s32 i;

    if (((gBattle->flags & BATTLE_FLAG_FIELDS_STOPPED) == 0) || ((gBattle->flags & BATTLE_FLAG_FEAT) == 0)) {
        s32 x                    = BtlStage_ToScreenX(0, ug->base.actor.position.x);
        s32 y                    = BtlStage_ToScreenY(0, 0, -0x60000);
        ug->bgSprite.sprite.posX = x;
        ug->bgSprite.sprite.posY = y;
        func_ov019_020f6890(&ug->bgSprite);
        s32 depths[3] = {3, 2, 1};
        depths[0]     = data_ov019_020fa740[ug->base.sprite.animTableIndex];
        for (i = 0; i < 3; i++) {
            BattleSprite* sprite = &ug->sprites[i];

            x = BtlStage_ToScreenX(0, ug->base.actor.position.x);
            y = BtlStage_ToScreenY(0, 0, -0x60000);
            BtlSprite_SetPosition(sprite, x, y);
            BtlSprite_SetSortKey(sprite, 0x7FFFFFFF - FX32_CONVERT(depths[i]));
            BtlSprite_Render(sprite);
            ug->base.actor.screenX = x;
            ug->base.actor.screenY = y + 96;
        }
    }
}

static void func_ov019_020f8f48(BtlBoss04_UG* ug) {
    s32 i;

    func_ov019_020f6a7c(&ug->bgSprite);
    for (i = 0; i < 3; i++) {
        if (ug->sprites[i].sprite.frameInfoCallback != NULL) {
            BtlSprite_Release(&ug->sprites[i]);
        }
    }
}

static s32 BtlBoss04_UG_Init(TaskPool* pool, Task* task, void* args) {
    BtlBoss04_UG* ug = task->data;

    MI_CpuSet(ug, 0, sizeof(*ug));
    ug->unk_134C = &gBattle->stages[0];
    func_ov019_020f8ae0(ug);
    BattleActor* mainActor = gBattle->player;
    mainActor->position.x  = gBattle->stages[0].width / 2;
    mainActor->position.y  = gBattle->stages[0].height / 2;
    BtlStage_SetCameraTarget(0, mainActor->position.x, mainActor->position.y, mainActor->position.z);
    ug->unk_134C->viewX  = ug->unk_134C->targetX;
    ug->unk_134C->focusY = ug->unk_134C->targetY;
    ug->unk_134C->focusZ = ug->unk_134C->targetZ;
    ug->unk_1350         = DatMgr_LoadRawData(1, NULL, 0, &BtlBoss04_Idens[5]);
    ug->unk_1360         = Data_GetPackEntryData(ug->unk_1350, 7);
    ug->unk_1364         = PaletteMgr_AcquireContiguous(*g_PaletteManagers, ug->unk_1360, 5, 2);
    BtlEnmMgr_InitActor(&ug->base, args);
    ug->base.actor.position.x = ug->unk_134C->width / 2;
    ug->base.actor.position.y = 0;
    ug->base.actor.position.z = 0;
    ug->unk_137C              = 1;
    func_ov019_020f6e04(ug);
    BtlEnmAi_AddToMainList(&ug->base);
    func_ov019_020f6e9c(ug, func_ov019_020f6ee4);
    return 1;
}

static s32 BtlBoss04_UG_Update(TaskPool* pool, Task* task, void* args) {
    BtlBoss04_UG* ug = task->data;

    switch (BtlActor_PopPendingCommand(&ug->base.actor)) {
        case 1:
            break;
        case 3:
            func_ov019_020f6e9c(ug, func_ov019_020f88c0);
            break;
        case 6:
            func_ov019_020f6e9c(ug, func_ov019_020f89e4);
            break;
    }
    if (ug->unk_1378 != NULL) {
        ug->unk_1378(ug);
    }
    BtlActor_UpdateEffects(0, &ug->base.actor);
    func_ov019_020f8d50(ug);
    func_ov019_020f6e3c(ug);
    return ug->unk_137C;
}

static s32 BtlBoss04_UG_Render(TaskPool* pool, Task* task, void* args) {
    BtlBoss04_UG* ug = task->data;

    if (gBoss04LightningFlash) {
        func_ov019_020f6aa0(ug, ug->unk_1368 + 7);
    } else {
        func_ov019_020f6aa0(ug, ug->unk_1368);
    }
    if (ug->base.actor.flags & 1) {
        ug->base.actor.flags = ug->base.actor.flags & ~1;
    }
    func_ov019_020f8e04(ug);
    return 1;
}

static s32 BtlBoss04_UG_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlBoss04_UG* ug = task->data;

    func_ov019_020f8f48(ug);
    DatMgr_ReleaseData(ug->unk_1350);
    PaletteMgr_ReleaseResource(*g_PaletteManagers, ug->unk_1364);
    BtlEnmAi_RemoveFromMainList(&ug->base);
    BtlEnmAi_ResetPalette((BattleNoiseActor*)ug);
    return 1;
}

static s32 BtlBoss04_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlBoss04_UG_Init,
        .update     = BtlBoss04_UG_Update,
        .render     = BtlBoss04_UG_Render,
        .cleanup    = BtlBoss04_UG_Destroy,
    };

    return stages.iter[stage](pool, task, args);
}

static const u16 data_ov019_020fa6e8[36] = {1,  4,  4,  4,  7,  7,  7,  10, 10, 10, 13, 13, 13, 16, 16, 16, 19, 19,
                                            19, 22, 22, 22, 22, 25, 28, 28, 28, 31, 31, 31, 34, 34, 34, 34, 34, 34};
