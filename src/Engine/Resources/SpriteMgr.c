#include "SpriteMgr.h"
#include "Engine/Core/OamMgr.h"

#include <nitro/mi/cpumem.h>

const s16 data_0205adb4[12] = {1, 0, 0, 0, 8, 8, 8, 8, 0, 0, 0, 0};

SpriteFrameInfo g_SpriteFrameInfo;

static s32 AnimCmd_Start(Sprite* sprite);
static s32 AnimCmd_Nop(Sprite* sprite);
static s32 AnimCmd_PlayFrame(Sprite* sprite);
static s32 AnimCmd_Wait(Sprite* sprite);
static s32 AnimCmd_Skip(Sprite* sprite);
static s32 AnimCmd_SetLoopFrame(Sprite* sprite);
static s32 AnimCmd_Loop(Sprite* sprite);
static s32 AnimCmd_Jump(Sprite* sprite);
static s32 AnimCmd_SetPosition(Sprite* sprite);
static s32 AnimCmd_AddPosition(Sprite* sprite);
static s32 AnimCmd_SetScale(Sprite* sprite);

typedef s32 (*AnimCommand)(Sprite*);
const AnimCommand data_0205adcc[11] = {
    AnimCmd_Start,       AnimCmd_PlayFrame, AnimCmd_Nop,          AnimCmd_Skip, AnimCmd_Wait, AnimCmd_SetPosition,
    AnimCmd_AddPosition, AnimCmd_SetScale,  AnimCmd_SetLoopFrame, AnimCmd_Loop, AnimCmd_Jump,
};

static SpriteFrameInfo* Sprite_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    switch (mode) {
        case SPRITE_FRAME_UPDATE:
            g_SpriteFrameInfo.updateSteps = 1;
            return &g_SpriteFrameInfo;
        case SPRITE_FRAME_RENDER:
            g_SpriteFrameInfo.pieceCount = 0;
            g_SpriteFrameInfo.cellPieces = NULL;
            g_SpriteFrameInfo.affine     = NULL;
            g_SpriteFrameInfo.sortKey    = -1;
            SpriteFrameInfo* ret         = &g_SpriteFrameInfo;
            if (sprite->animData != NULL) {
                if (sprite->cellTable != NULL) {
                    if (sprite->cellIndex >= 0) {
                        // pieceCount is read through raw pointer arithmetic; see Sprite_FillFrameInfo.
                        ret->pieceCount = *((u16*)sprite->cellTable + (sprite->cellIndex * 4 + 1));
                        ret->cellPieces =
                            (OamCellPiece*)((u16*)sprite->cellTable + sprite->cellTable[sprite->cellIndex].pieceOffset);
                    }
                }
            }
            return ret;
        default:
            return NULL;
    }
}

s32 AnimCmd_Start(Sprite* sprite) {
    s32 var_r3        = 0;
    sprite->isPlaying = TRUE;

    switch (sprite->animationMode) {
        case ANIM_MODE_STATIC:
            sprite->animData = NULL;
            break;
        case ANIM_MODE_LOOPED:
            sprite->currentFrame = sprite->loopFrame;
            sprite->scaleX       = 0;
            sprite->scaleY       = 0;
            var_r3               = 1;
            break;
    }
    return var_r3;
}

s32 AnimCmd_Nop(Sprite* sprite) {
    return 0;
}

s32 AnimCmd_PlayFrame(Sprite* sprite) {
    s32 var_r1 = 0;

    sprite->cellIndex = (s16) * (sprite->animData + (((sprite->currentFrame * 4) + 1)));
    s16 temp_r3       = *(sprite->animData + (((sprite->currentFrame * 4) + 2)));

    if (temp_r3 > 0) {
        sprite->frameTimer++;
        if (sprite->frameTimer > temp_r3) {
            sprite->bit_11     = 1;
            sprite->frameTimer = 0;
            var_r1             = 1;
            sprite->currentFrame++;
        }
    }
    return var_r1;
}

s32 AnimCmd_Wait(Sprite* sprite) {
    s32 var_r1 = 0;

    sprite->cellIndex = -1;

    s16 temp_r3 = *(sprite->animData + (((sprite->currentFrame * 4) + 1)));
    if (temp_r3 > 0) {
        sprite->frameTimer++;
        if (sprite->frameTimer > temp_r3) {
            sprite->bit_11     = 1;
            sprite->frameTimer = 0;
            var_r1             = 1;
            sprite->currentFrame++;
        }
    }
    return var_r1;
}

s32 AnimCmd_Skip(Sprite* sprite) {
    s32 var_r3 = 0;

    s16 temp_r2 = *(sprite->animData + (((sprite->currentFrame * 4) + 1)));
    if (temp_r2 > 0) {
        sprite->frameTimer++;
        if (sprite->frameTimer > temp_r2) {
            sprite->frameTimer = 0;
            var_r3             = 1;
            sprite->currentFrame++;
        }
    }
    return var_r3;
}

static s32 AnimCmd_SetLoopFrame(Sprite* sprite) {
    sprite->currentFrame++;
    sprite->loopFrame = sprite->currentFrame;
    return 1;
}

static s32 AnimCmd_Loop(Sprite* sprite) {
    sprite->currentFrame = sprite->loopFrame;
    sprite->cellIndex    = -1;
    return 1;
}

s32 AnimCmd_Jump(Sprite* sprite) {
    sprite->currentFrame =
        ((s16) * (sprite->animData + ((*(sprite->animData + (((sprite->currentFrame * 4) + 1))) + 4))) >> 2);
    sprite->loopFrame = sprite->currentFrame;
    return 1;
}

s32 AnimCmd_SetPosition(Sprite* sprite) {
    sprite->posX = *(sprite->animData + (((sprite->currentFrame * 4) + 1)));
    sprite->posY = *(sprite->animData + (((sprite->currentFrame * 4) + 2)));
    sprite->currentFrame++;
    return 1;
}

s32 AnimCmd_AddPosition(Sprite* sprite) {
    sprite->posX += *(sprite->animData + (((sprite->currentFrame * 4) + 1)));
    sprite->posY += *(sprite->animData + (((sprite->currentFrame * 4) + 2)));
    sprite->currentFrame++;
    return 1;
}

s32 AnimCmd_SetScale(Sprite* sprite) {
    sprite->scaleX = *(sprite->animData + (((sprite->currentFrame * 4) + 1)));
    sprite->scaleY = *(sprite->animData + (((sprite->currentFrame * 4) + 2)));
    sprite->currentFrame++;
    return 1;
}

void Sprite_Init(Sprite* sprite) {
    MI_CpuSet(sprite, 0, sizeof(Sprite));
    sprite->bits_3_4          = 0;
    sprite->bits_0_1          = 0;
    sprite->animationMode     = ANIM_MODE_ONCE;
    sprite->bits_7            = 1;
    sprite->bits_9            = 1;
    sprite->posY              = 0xC0;
    sprite->cellIndex         = -1;
    sprite->frameInfoCallback = Sprite_GetFrameInfo;
}

void Sprite_Update(Sprite* sprite) {
    SpriteFrameInfo* temp_r4 = sprite->frameInfoCallback(sprite, 0, SPRITE_FRAME_UPDATE);

    sprite->isPlaying = FALSE;
    sprite->bit_11    = 0;
    if (sprite->animData != NULL) {
        for (s32 var_r5 = 0; var_r5 < temp_r4->updateSteps; var_r5++) {
            while (data_0205adcc[(*(sprite->animData + (sprite->currentFrame * 4)))](sprite) == TRUE) {
                // Loop until condition is false
            }
        }
    }
}

static void func_0200dde8(Sprite* sprite, SpriteFrameInfo* arg1, Unk_Bitfield arg2) { // Render sprite, version 1
    u32 tempbit = sprite->bits_0_1;
    s16 endX    = 0;
    if (sprite->unk_0A.unk_05 & 8) { //?is sprite flipped?
        endX = sprite->posX - sprite->scaleX;
    } else {
        endX = sprite->posX + sprite->scaleX;
    }

    BOOL         isAnimating = FALSE;
    ObjResource* tempchar    = sprite->charData;

    if (tempchar->bitmapIndex != tempchar->unk_12) { // if currentFrame != maxFrame?
        isAnimating = TRUE;
    }
    if (isAnimating == TRUE) {
        ObjResMgr_LoadToVram(g_ObjResourceManagers[tempbit], tempchar, sprite->unk34, NULL); // replace texture in VRAM?
    }
    if (tempbit == 2) {
        PaletteResource* tempPalette = sprite->paletteData;
        u32              tempArg     = 0;
        switch (tempbit) {
            case 0:
                tempArg = ((u32*)&g_PaletteManagers[0]->unk_04)[tempPalette->slotType];
                break;
            case 1:
                tempArg = ((u32*)&g_PaletteManagers[1]->unk_04)[tempPalette->slotType];
                break;
            case 2:
                if (tempPalette->slotType == 6) {
                    tempArg = 0x200;
                }
                break;
        }
        func_02003ef4(arg1->sortKey, endX, sprite->posY + sprite->scaleY, arg1->cellPieces, (s32)arg2.raw,
                      sprite->charData->bitmapIndex * 32, tempArg, arg1->affine);
        return;
    }
    s16           temp_lr = sprite->charData->bitmapIndex;
    u16           attrs   = arg2.raw & 0xFFFF; // mask is a no-op, but keeps attrs off the sunk-load path
    OamCellPiece* pieces  = arg1->cellPieces;
    s16           posY    = sprite->posY;
    s16           scaleY  = sprite->scaleY;
    if (tempbit != 2) {
        Unk_Bitfield                 temp_arg2;
        volatile Unk_Bitfield* const p = &temp_arg2;

        temp_arg2.raw = attrs;
        if (p->unk_00 == 1) {
            pieces = OamMgr_BuildVisibleCellPiecesAffine(&g_OamMgr[tempbit], endX, posY + scaleY, pieces, attrs, temp_lr,
                                                         &g_OamMgr[tempbit].affine[p->unk_05]);
        } else {
            pieces = OamMgr_BuildVisibleCellPieces(&g_OamMgr[tempbit], endX, posY + scaleY, pieces, attrs, temp_lr);
        }
    }
    arg1->cellPieces = pieces;
    s32 sortKey      = arg1->sortKey;
    if (sortKey >= 0) {
        OamMgr_SubmitCommand(&g_OamMgr[tempbit], sortKey, arg1->cellPieces);
        return;
    }
    OamMgr_CopyCellPiecesToOam(&g_OamMgr[tempbit], arg1->cellPieces);
}

static void func_0200e034(Sprite* sprite, SpriteFrameInfo* arg1, Unk_Bitfield arg2) { // Render sprite, version 2
    u32  tempbit = sprite->bits_0_1;
    BOOL isAnimating;                // initialised below the endX branch, matching the original schedule
    s16  endX = 0;
    if (sprite->unk_0A.unk_05 & 8) { //?is sprite flipped?
        endX = sprite->posX - sprite->scaleX;
    } else {
        endX = sprite->posX + sprite->scaleX;
    }
    isAnimating   = FALSE;
    void* charSrc = sprite->charData->loadedCharData;
    if (sprite->charData->bitmapIndex != sprite->charData->unk_12) { // if currentFrame != maxFrame?
        isAnimating = TRUE;
    }
    if (isAnimating == TRUE || charSrc != sprite->unk34 || arg1->cellPieces != sprite->lastCellPieces) {
        OamCellPiece* cellPieces = arg1->cellPieces;
        sprite->lastCellPieces   = cellPieces;
        ObjResMgr_LoadToVram(g_ObjResourceManagers[tempbit], sprite->charData, sprite->unk34,
                             cellPieces); // queue this cell's char transfers
    }
    if (tempbit == 2) {
        arg1->cellPieces             = OamMgr_CloneCellPieces(NULL, arg1->cellPieces);
        PaletteResource* tempPalette = sprite->paletteData;
        u32              tempArg     = 0;
        switch (tempbit) {
            case 0:
                tempArg = ((u32*)&g_PaletteManagers[0]->unk_04)[tempPalette->slotType];
                break;
            case 1:
                tempArg = ((u32*)&g_PaletteManagers[1]->unk_04)[tempPalette->slotType];
                break;
            case 2:
                if (tempPalette->slotType == 6) {
                    tempArg = 0x200;
                }
                break;
        }
        func_02003ef4(arg1->sortKey, endX, sprite->posY + sprite->scaleY, arg1->cellPieces, (s32)arg2.raw,
                      sprite->charData->bitmapIndex * 32, tempArg, arg1->affine);
        return;
    }
    s16           temp_lr = sprite->charData->bitmapIndex;
    u16           attrs   = arg2.raw & 0xFFFF; // mask is a no-op, but keeps attrs off the sunk-load path
    OamCellPiece* pieces  = arg1->cellPieces;
    s16           posY    = sprite->posY;
    s16           scaleY  = sprite->scaleY;
    if (tempbit != 2) {
        // arg2 is copied to a stack home and re-read from it at the bit-0 test and again for
        // the affine group index; volatile reproduces those reloads.
        Unk_Bitfield                 temp_arg2;
        volatile Unk_Bitfield* const p = &temp_arg2;

        temp_arg2.raw = attrs;
        if (p->unk_00 == 1) {
            pieces = OamMgr_BuildVisibleCellPiecesAffine(&g_OamMgr[tempbit], endX, posY + scaleY, pieces, attrs, temp_lr,
                                                         &g_OamMgr[tempbit].affine[p->unk_05]);
        } else {
            pieces = OamMgr_BuildVisibleCellPieces(&g_OamMgr[tempbit], endX, posY + scaleY, pieces, attrs, temp_lr);
        }
    }
    arg1->cellPieces = pieces;
    arg1->cellPieces = OamMgr_CloneCellPieces(arg1->cellPieces, arg1->cellPieces);
    s32 sortKey      = arg1->sortKey;
    if (sortKey >= 0) {
        OamMgr_SubmitCommand(&g_OamMgr[tempbit], sortKey, arg1->cellPieces);
        return;
    }
    OamMgr_CopyCellPiecesToOam(&g_OamMgr[tempbit], arg1->cellPieces);
}

void Sprite_RenderFrame(Sprite* sprite) {
    SpriteFrameInfo* renderData = sprite->frameInfoCallback(sprite, 0, SPRITE_FRAME_RENDER);

    u32 test2 = sprite->bits_0_1;

    if (sprite->bits_7 != 0 && sprite->charData != NULL && sprite->paletteData != NULL) {
        PaletteResource* pData = sprite->paletteData;
        if (renderData->cellPieces != NULL) {
            // Compiler optimization: unk_0A is copied into a local variable. Stored onto the stack.
            // Normally Stack allocation would happen at the start of the function with a `sub sp, sp, 0xXX` instrunction
            // But in this function the stack allocation only happens when the local variable is needed for a function call
            // Thus we get `sub r3, sp, 0x04` right before the local variable is passed into the function calls below.
            Unk_Bitfield unk = sprite->unk_0A;
            unk.unk_12 += pData->palIndex;
            switch (sprite->bits_3_4) {
                case 0:
                case 2:
                    func_0200dde8(sprite, renderData, unk);
                    break;
                case 1:
                case 3:
                    func_0200e034(sprite, renderData, unk);
                    break;
                default:
                    break;
            }
        }

        if (sprite->paletteData->sourcePalette != sprite->unk3C) {
            PaletteMgr_SetSource(g_PaletteManagers[test2], sprite->paletteData, sprite->unk3C);
        }
    }
}

static s32 Sprite_LoadFromData(Sprite* sprite, SpriteAnimation* arg1) {
    Sprite_Init(sprite);

    sprite->bits_0_1      = arg1->bits_0_1;
    sprite->bit_2         = arg1->bit_6;
    sprite->bits_3_4      = arg1->bits_10_11;
    sprite->animationMode = arg1->bits_12_13;

    sprite->unk_0A = arg1->unk_02;
    sprite->posX   = arg1->pos.x;
    sprite->posY   = arg1->pos.y;

    s32 sp8[5];
    sp8[0] = 4;
    sp8[1] = arg1->unk_1C;
    sp8[2] = arg1->unk_20;
    sp8[3] = arg1->unk_26;
    sp8[4] = arg1->unk_28;

    s32 dataType = arg1->dataType;

    switch (arg1->unk_18) { // Resource loading type?
        case 0: {           // Raw file or uncompressed bin
            BinIdentifier* iden = arg1->binIden;

            sprite->resourceData = (BinMgr_FindById(arg1->binIden) == NULL) ? DatMgr_LoadRawData(dataType, NULL, 0, iden)
                                                                            : DatMgr_LoadUncompressedBin(dataType, iden);
        } break;

        case 1: { // Compressed bin or resource
            BinIdentifier* iden = arg1->binIden;

            sprite->resourceData = (BinMgr_FindById(arg1->binIden) == NULL) ? DatMgr_LoadCompressedBin(dataType, NULL, 0, iden)
                                                                            : DatMgr_LoadResource(dataType, iden);
        } break;

        case 2: { // Uncompressed Pack archive
            BinIdentifier* iden = arg1->binIden;
            s16            idx  = arg1->packIndex;

            sprite->resourceData = (BinMgr_FindById(arg1->binIden) == NULL)
                                       ? DatMgr_LoadPackEntry(dataType, NULL, 0, iden, idx, 0)
                                       : DatMgr_LoadPackEntryDirect(dataType, iden, idx, 0);
        } break;

        case 3: { // Compressed Pack archive
            BinIdentifier* iden = arg1->binIden;
            s16            idx  = arg1->packIndex;

            sprite->resourceData = (BinMgr_FindById(iden) == NULL) ? DatMgr_LoadPackEntry(dataType, NULL, 0, iden, idx, 1)
                                                                   : DatMgr_LoadPackEntryDirect(dataType, iden, idx, 1);
        } break;

        case 4: { // No file, generate empty data
            sprite->resourceData = DatMgr_GeneratePackedData(dataType, NULL, NULL, arg1->binIden, &sp8);
            if (sp8[1] > 0) {
                sp8[1] = 1;
            }
            sp8[3] = 3;
            if (sp8[2] > 0) {
                sp8[2] = 2;
            }
            sp8[4] = 4;
        } break;
    }

    void*       animData  = Data_GetPackEntryData(sprite->resourceData, sp8[4]);
    SpriteCell* cellTable = (SpriteCell*)Data_GetPackEntryData(sprite->resourceData, sp8[3]);

    Sprite_ChangeAnimation(sprite, animData, arg1->animIndex, cellTable);
    void* var_r1_2 = NULL;
    void* var_r6   = NULL;
    switch (sprite->bits_3_4) { // Decide character data loading type (based on Sprite data mode/type?)
        case 0: {
            var_r1_2 = Data_GetPackEntryData(sprite->resourceData, sp8[1]);
            var_r6   = Data_GetPackEntryData(sprite->resourceData, sp8[2]);
        } break;

        case 1: {
            var_r6 = Data_GetPackEntryData(sprite->resourceData, sp8[2]);
        } break;

        case 2: {
            var_r1_2 = Data_GetPackEntryData(sprite->resourceData, sp8[1]);
        } break;
    }

    s32 charFormat = arg1->unk_1E;
    if ((charFormat == 0) && (var_r1_2 == NULL)) {
        charFormat = cellTable->charByteSize;
    }

    u32 temp_r4_4 = arg1->bits_0_1;
    u32 temp_r6_4 = arg1->bit_6;
    u16 temp_r5_6 = arg1->bits_7_9;

    if (sp8[1] > 0) {
        sprite->charData = ObjResMgr_AllocResource(g_ObjResourceManagers[temp_r4_4], var_r1_2, charFormat, temp_r6_4);

        sprite->unk34  = Data_GetPackEntryData(sprite->resourceData, sp8[1]);
        sprite->bit_13 = 1;
    }

    u32 var_r3 = arg1->unk_22;
    if (sp8[2] > 0) {
        if ((arg1->unk_24 == 0) || (arg1->unk_24 == 0xFFFF)) {
            if (arg1->unk_22 == 0) {
                PackEntry* entries = (PackEntry*)((u8*)sprite->resourceData->buffer + sizeof(PackHeader));
                var_r3             = ((entries[sp8[2]].size + 0x1F) & ~0x1F) >> 5; // palette bytes -> 16-color slots
            }
            sprite->paletteData = PaletteMgr_AcquireContiguous(g_PaletteManagers[temp_r4_4], var_r6, temp_r5_6, var_r3);
        } else {
            if (arg1->unk_22 == 0) {
                var_r3 = 1;
            }
            sprite->paletteData = PaletteMgr_AcquireMasked(g_PaletteManagers[temp_r4_4], var_r6, temp_r5_6, var_r3);
        }

        sprite->unk3C = Data_GetPackEntryData(sprite->resourceData, sp8[2]);

        sprite->bit_14 = 1;
    }

    if (((sp8[1] > 0) && (sprite->charData == NULL)) || ((sp8[2] > 0) && (sprite->paletteData == NULL))) {
        Sprite_Release(sprite);
        return 0;
    }

    sprite->lastCellPieces = NULL;
    if (arg1->frameInfoCallback != NULL) {
        sprite->frameInfoCallback = arg1->frameInfoCallback;
        if (sprite->animData == NULL) {
            sprite->animData = data_0205adb4;
        }
    }
    sprite->owner = arg1->owner;
    sprite->frameInfoCallback(sprite, arg1->callbackArg, SPRITE_FRAME_LOAD);
    return 1;
}

s32 Sprite_Load(Sprite* sprite, SpriteAnimation* anim) {
    return Sprite_LoadFromData(sprite, anim);
}

void Sprite_Release(Sprite* sprite) {
    sprite->frameInfoCallback(sprite, 0, SPRITE_FRAME_RELEASE);

    u32 temp_r4 = sprite->bits_0_1;

    if (sprite->resourceData != 0) {
        DatMgr_ReleaseData(sprite->resourceData);
    }

    if ((sprite->bit_13 == 1) && (sprite->charData != 0)) {
        ObjResMgr_ReleaseResource(g_ObjResourceManagers[temp_r4], sprite->charData);
    }
    if ((sprite->bit_14 == 1) && (sprite->paletteData != NULL)) {
        PaletteMgr_ReleaseResource(g_PaletteManagers[temp_r4], sprite->paletteData);
    }
    Sprite_Init(sprite);
}

BOOL Sprite_HasAnimation(Sprite* sprite) {
    BOOL hasAnim = TRUE;
    if (sprite->animData == NULL) {
        hasAnim = FALSE;
    }
    return hasAnim;
}

BOOL SpriteMgr_IsAnimationFinished(Sprite* sprite) {
    s32 ret = FALSE;
    if (sprite->animData != 0) {
        switch (*(sprite->animData + (sprite->currentFrame * 4))) { // Check AnimCmd ID
            case 2:                                                 // AnimCmd_Nop
                ret = TRUE;
                break;
            case 0: // AnimCmd_Start
                if (sprite->animationMode == ANIM_MODE_ONCE) {
                    ret = TRUE;
                }
                break;
        }
    }
    return ret;
}

BOOL SpriteMgr_IsFrameFinished(Sprite* sprite) {
    BOOL ret = TRUE;

    if (sprite->animData != 0) {
        if (*(sprite->animData + (sprite->currentFrame * 4)) == 1) {
            s16 animDuration = *(sprite->animData + ((sprite->currentFrame * 4) + 2));
            if ((animDuration > 0) && (sprite->frameTimer != animDuration)) {
                ret = FALSE;
            }
        }
    }
    return ret;
}

void Sprite_SetAnimation(Sprite* sprite, s16* animData, s16 animFrame, SpriteCell* cellTable) {
    if (animFrame >= *animData) {
        animFrame = 0;
    }

    sprite->isPlaying     = FALSE;
    sprite->bit_11        = 0;
    sprite->isSingleFrame = 0;
    sprite->scaleX        = 0;
    sprite->scaleY        = 0;
    sprite->currentFrame  = animData[animFrame + 4] >> 2; // what?
    sprite->loopFrame     = sprite->currentFrame;
    sprite->frameTimer    = 0;
    sprite->animIndex     = animFrame;
    sprite->cellIndex     = -1;
    sprite->animData      = animData;
    sprite->cellTable     = cellTable;
}

s32 Sprite_ChangeAnimation(Sprite* arg0, void* animData, s16 animIndex, SpriteCell* cellTable) {
    if ((arg0->animData == animData) && (arg0->animIndex == animIndex) && (arg0->cellTable == cellTable)) {
        return 0;
    }
    Sprite_SetAnimation(arg0, animData, animIndex, cellTable);
    return 1;
}

static void Sprite_SetStaticCell(Sprite* arg0, SpriteCell* cellTable, s16 cellIndex) {
    arg0->isPlaying     = FALSE;
    arg0->bit_11        = 0;
    arg0->isSingleFrame = 1;
    arg0->scaleX        = 0;
    arg0->scaleY        = 0;
    arg0->currentFrame  = 0;
    arg0->loopFrame     = 0;
    arg0->frameTimer    = 0;
    arg0->animIndex     = 0;
    arg0->cellIndex     = cellIndex;
    arg0->animData      = data_0205adb4;
    arg0->cellTable     = cellTable;
}

s32 Sprite_ChangePalette(Sprite* sprite, s32 arg1, void* arg2, u16 arg3, u32 arg4) {
    if (sprite->paletteData != NULL) {
        PaletteMgr_ReleaseResource(g_PaletteManagers[arg1], sprite->paletteData);
        sprite->bit_14 = 0;
    }

    PaletteResource* palette = PaletteMgr_AcquireContiguous(g_PaletteManagers[arg1], arg2, arg3, arg4);
    if (palette != NULL) {
        sprite->paletteData = palette;
        sprite->unk3C       = arg2;
        sprite->bit_14      = 1;
    }
    return 0;
}

void Sprite_Restart(Sprite* sprite) {
    if (sprite->isSingleFrame == FALSE) {
        Sprite_SetAnimation(sprite, sprite->animData, sprite->animIndex, sprite->cellTable);
    } else {
        Sprite_SetStaticCell(sprite, sprite->cellTable, sprite->cellIndex);
    }
}

void Sprite_RenderAltPalette(Sprite* arg0, PaletteResource* arg1, UnkSmallInternal* arg2, s16 arg3) {
    void* temp30;
    void* temp3C;

    if ((arg1 != 0) && (arg2 != 0)) {
        temp30            = arg0->paletteData;
        temp3C            = arg0->unk3C;
        arg0->paletteData = arg1;
        arg0->unk3C       = arg2;
    }

    u32 temp                    = arg0->paletteData->palIndex & 0xFF;
    arg0->paletteData->palIndex = temp + arg3;

    Sprite_Render(arg0);

    arg0->paletteData->palIndex = temp;
    if ((arg1 != 0) && (arg2 != 0)) {
        arg0->paletteData = temp30;
        arg0->unk3C       = temp3C;
    }
}

s32 _Sprite_Load(Sprite* sprite, SpriteAnimation* anim) {
    return Sprite_Load(sprite, anim);
}

BOOL Sprite_UpdateAndCheck(Sprite* sprite) {
    BOOL hasAnim = FALSE;
    if (sprite != NULL) {
        Sprite_Update(sprite);
        hasAnim = Sprite_HasAnimation(sprite);
    }
    return hasAnim;
}

void Sprite_Render(Sprite* sprite) {
    if (sprite != NULL) {
        Sprite_RenderFrame(sprite);
    }
}

void Sprite_Destroy(Sprite* sprite) {
    if (sprite != NULL) {
        Sprite_Release(sprite);
    }
}

// TODO: Appears to only be used by data_0205ad9c/ObjResMgr_Reset, possibly just type Task
typedef struct {
    /* 0x00 */ char    unk_00[0x18];
    /* 0x18 */ Sprite* unk_18;
} UnkTemp;

void func_0200ed38(s32 unused, UnkTemp* arg1, void* arg2) {
    Sprite_Load(arg1->unk_18, arg2);
}

BOOL func_0200ed4c(s32 unused, UnkTemp* arg1) {
    Sprite* arg = arg1->unk_18;

    BOOL ret = FALSE;
    if (arg != NULL) {
        Sprite_Update(arg);
        ret = Sprite_HasAnimation(arg);
    }
    return ret;
}

BOOL func_0200ed74(s32 unused, UnkTemp* arg1) {
    if (arg1->unk_18 != NULL) {
        Sprite_RenderFrame(arg1->unk_18);
    }
    return TRUE;
}

BOOL func_0200ed90(s32 unused, UnkTemp* arg1) {
    if (arg1->unk_18 != NULL) {
        Sprite_Release(arg1->unk_18);
    }
    return TRUE;
}
