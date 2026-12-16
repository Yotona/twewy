#include "Interface/Phone/NoiseReport.h"
#include "Save/Inventory.h"
#include "Save/Savefile.h"
#include <nitro/mi/cpumem.h>

NrepRecord NoiseReportData_Records[96];

static const SpriteAnimation NoiseReportData_Anim = {
    .bits_0_1          = 0,
    .dataType          = 0,
    .bit_6             = 0,
    .bits_7_9          = 5,
    .bits_10_11        = 0,
    .bits_12_13        = 1,
    .bits_14_15        = 0,
    .unk_02.raw        = 0,
    .posX              = 0,
    .posY              = 0,
    .frameInfoCallback = NoiseReportData_GetFrameInfo,
    .callbackArg       = 0,
    .owner             = NULL,
    .binIden           = NULL,
    .unk_18            = 0,
    .packIndex         = 0,
    .unk_1C            = 0,
    .unk_1E            = 0,
    .unk_20            = 0,
    .unk_22            = 1,
    .unk_24            = 0,
    .unk_26            = 0,
    .unk_28            = 0,
    .animIndex         = 1,
};

SpriteFrameInfo* NoiseReportData_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallback(sprite, mode);
}

void NoiseReportData_InitAnim(SpriteAnimation* anim, s32 bits_0_1, s32 dataType, const BinIdentifier* binIden, s16 unk_1C,
                              s16 unk_26, s16 unk_28, s16 unk_20) {
    SpriteAnimation template = NoiseReportData_Anim;

    MI_CpuCopyU8(&template, anim, sizeof(SpriteAnimation));
    anim->bits_0_1  = bits_0_1;
    anim->dataType  = dataType;
    anim->binIden   = binIden;
    anim->unk_18    = 0;
    anim->packIndex = 0;
    anim->unk_1C    = unk_1C;
    anim->unk_26    = unk_26;
    anim->unk_28    = unk_28;
    anim->unk_20    = unk_20;
    anim->unk_22    = 1;
    anim->bits_7_9  = 5;
}

void NoiseReportData_SetDigits(Sprite* digits, s16 frame, u32 value, s16 count, BOOL showZeros) {
    if (showZeros == FALSE && value == 0) {
        NoiseReportData_SetAnimation(digits, frame);
        digits++;
        count--;
    }
    for (; count > 0; count--) {
        s32 digitFrame = value % 10 + frame;
        if (showZeros == FALSE && value == 0) {
            NoiseReportData_SetAnimation(digits, 0);
        } else {
            NoiseReportData_SetAnimation(digits, digitFrame);
            value /= 10;
        }
        digits++;
    }
}

BOOL NoiseReportData_IsPointInRect(s16 x, s16 y, s16 left, s16 top, s16 width, s16 height) {
    if ((x >= left) && (x <= (left + width)) && (y >= top) && (y <= (top + height))) {
        return TRUE;
    }
    return FALSE;
}

s32 NoiseReportData_ChangeAnimation(Sprite* sprite, s16 frame, s32 animEntry, s32 cellEntry) {
    void* anim  = Data_GetPackEntryData(sprite->resourceData, animEntry);
    void* cells = Data_GetPackEntryData(sprite->resourceData, cellEntry);

    return Sprite_ChangeAnimation(sprite, anim, frame, cells);
}

void NoiseReportData_SetAnimation(Sprite* sprite, s16 frame) {
    if (sprite->animIndex != frame) {
        Sprite_SetAnimation(sprite, sprite->animData, frame, sprite->cellTable);
    }
}

BOOL NoiseReportData_IsHelpSeen(void) {
    return Inventory_IsHelpSeen(2);
}

#ifndef REGION_USA
void NoiseReportData_SetHelpSeen(BOOL seen) {
    if (seen == TRUE) {
        Inventory_SetHelpSeen(2);
    }
}
#endif

NrepRecord* NoiseReportData_GetRecord(s32 index) {
    return &NoiseReportData_Records[index];
}

BOOL NoiseReportData_IsUnreported(s16 index) {
    if (NoiseReportData_Records[index].count == 0 || index >= 96 || index < 0) {
        return TRUE;
    }
    return FALSE;
}

void NoiseReportData_LoadRecords(NoiseReport* report) {
    for (s32 i = 0; i < 96; i++) {
        NoiseReportData_Records[i].level     = gSaveData.noiseRecords[i].minimumBattleLevel;
        NoiseReportData_Records[i].dropFlags = gSaveData.noiseRecords[i].dropFlags;
        NoiseReportData_Records[i].count     = gSaveData.noiseRecords[i].unk_2;
        NoiseReportData_Records[i].bestTime  = gSaveData.bestDefeatTimes[i];
    }
}
