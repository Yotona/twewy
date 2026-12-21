#include "Field/Scene/FieldPaths.h"
#include "Field/Event/Events.h"
#include "Field/Scene/FieldBg.h"

const BinIdentifier Iden_NpcCeparateRG = {30, Field_NpcCeparateRGPath};

const u8 FieldAreaZones[44] = {
    6,  0,  4,  1,  2,  3,  5,  7,  8,  9,  9,  10, 11, 12, 13, 14, 15, 16, 17, 18, 22, 19,
    20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 22, 35, 36, 37, 38, 39, 40,
};

const u8 data_ov030_020dbdd8[88] = {
#ifdef REGION_USA
    1, 1, 1, 2, 2, 1, 1, 2, 2, 2, 2, 2, 2, 3, 3, 7, 1, 3, 2, 1, 1, 1, 1, 1, 1, 1, 4, 5, 4, 4,
    5, 4, 4, 5, 9, 9, 5, 0, 0, 2, 2, 1, 2, 3, 3, 2, 1, 1, 2, 1, 1, 4, 3, 1, 2, 2, 0, 1, 2, 3,
    3, 2, 2, 1, 1, 2, 1, 1, 1, 1, 1, 2, 2, 3, 3, 3, 5, 2, 3, 3, 2, 2, 1, 2, 1, 1, 1, 0,
#else
    1, 1, 1, 2, 2, 1, 1, 2, 2, 2, 2, 2, 2, 3, 3, 7, 1, 3, 2, 1, 1, 1, 1, 1, 1, 1, 4, 5, 4, 4,
    5, 4, 4, 5, 9, 9, 5, 0, 2, 2, 1, 2, 3, 3, 2, 1, 1, 2, 1, 1, 4, 3, 1, 2, 2, 0, 1, 2, 3, 3,
    2, 2, 1, 1, 2, 1, 1, 1, 1, 1, 2, 2, 3, 3, 3, 5, 2, 3, 3, 2, 2, 1, 2, 1, 1, 1, 0, 0,
#endif
};

void (*const data_ov030_020dbe30[44])(void) = {
    func_ov030_02084980, func_ov030_02085480, func_ov030_02086700, func_ov030_02088a5c, func_ov030_02089a40,
    func_ov030_0208b87c, func_ov030_0208d708, func_ov030_0208e6e4, func_ov030_0208f160, func_ov030_0209041c,
    func_ov030_02092c4c, func_ov030_02094b08, func_ov030_02096790, func_ov030_020979d0, func_ov030_02098500,
    func_ov030_02099010, func_ov030_02099858, func_ov030_0209af50, func_ov030_0209c0f4, func_ov030_0209ca24,
    func_ov030_0209d1d8, func_ov030_0209e16c, func_ov030_020a1ea8, func_ov030_020a20f8, (void (*)(void))func_ov030_020a2208,
    func_ov030_020a2a44, func_ov030_020a2d0c, func_ov030_020a2f74, func_ov030_020a30a4, func_ov030_020a315c,
    func_ov030_020a3184, func_ov030_020a31c4, func_ov030_020a36d8, func_ov030_020a3720, func_ov030_020a3758,
    func_ov030_020a3790, func_ov030_020a37c8, func_ov030_020a3800, func_ov030_020a3838, func_ov030_020a3860,
    func_ov030_020a3898, func_ov030_020a38d0, func_ov030_020a3908, func_ov030_0208496c,
};

char Field_SequenceNameStr[] = "Seq_Fld()";
char Field_ShopDataPath[]    = "Apl_Tak/ShopData.bin";
char Field_BgPath[]          = "Apl_Kit/GRP_FldBG.bin";
char Field_UpBgPath[]        = "Apl_Kit/GRP_FldUpBg.bin";
char Field_ScanPath[]        = "Apl_Kit/Grp_FldScan.bin";
char Field_EventPath[]       = "Apl_Kit/Grp_FldEvent.bin";
char Field_TouchPath[]       = "Apl_Kit/Grp_FldTouch.bin";
char Field_EvePicPath[]      = "Apl_Kit/Grp_FldEvePic.bin";
char Field_EncountPath[]     = "Apl_Kit/GRP_FldEncount.bin";
char Field_Event02Path[]     = "Apl_Kit/Grp_FldEvent02.bin";
#ifndef REGION_USA
char Field_SubTitlePath[] = "Apl_Kit/GRP_FldSubTitle.bin";
#endif
char Field_NpcCeparatePath[]   = "Apl_Kit/Grp_NpcCeparate.bin";
char Field_NpcCeparateRGPath[] = "Apl_Kit/GRP_NpcCeparate.bin";
#ifdef REGION_USA
char Field_SubTitlePath[] = "Apl_Kit/GRP_FldSubTitle.bin";
#endif
char Field_CommonTxcPath[]  = "Apl_Kit/Grp_FldCommonTxc.bin";
char Field_DownScreenPath[] = "Apl_Kit/GRP_FldDownScreen.bin";
