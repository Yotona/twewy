#ifndef INTERFACE_DEBUG_CHKBTL_H
#define INTERFACE_DEBUG_CHKBTL_H

#include "Battle/Core/BtlSprite.h"
#include "Engine/Color.h"
#include "Engine/Core/DMA.h"
#include "Engine/Core/HBlank.h"
#include "Engine/Core/Interrupts.h"
#include "Engine/Core/Memory.h"
#include "Engine/Core/OamMgr.h"
#include "Engine/Core/System.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include "Engine/File/DatMgr.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/IO/Input.h"
#include "Engine/IO/TouchInput.h"
#include "Engine/Math/Random.h"
#include "Engine/Overlay/OverlayDispatcher.h"
#include "Engine/Overlay/OverlayManager.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/ResourceMgr.h"
#include "Engine/Resources/ScreenMapper.h"
#include "Engine/Sound/SndMgr.h"
#include "Engine/Text/BgTextLayer.h"
#include "Save/Savefile.h"
#include "common_data.h"
#include <nitro/fx.h>
#include <nitro/gx.h>
#include <nitro/mi/cpumem.h>
#include <printf.h>

typedef struct ChkBtlSelectorTemplate {
    const char*     name;
    SpriteAnimation animation;
} ChkBtlSelectorTemplate;

typedef struct ChkBtlState {
    ResourceManager resources;
    s32             dataSlot;
    Data*           selectorData;
    s32             selectedRow;
    s32             topRow;
    s32             pressedAction;
    s32             releasedAction;
    s32             unk11598;
    s32             touchReleased;
} ChkBtlState;
typedef char ChkBtlStateSizeCheck[sizeof(ChkBtlState) == 0x115A0 ? 1 : -1];

typedef struct ChkBtlBattleState {
    ChkBtlState  common;
    BattleSprite cursor;
    BattleSprite buttons[5];
    u8           unk117E0[0x11BFC - 0x117E0];
    BgText       text;
    u8           reservedTextSpace[0x41C - sizeof(BgText)];
} ChkBtlBattleState;

typedef struct ChkBtlEnemyState {
    ChkBtlState  common;
    u8           unk115A0[0x38];
    BattleSprite selector;
    u8           unk11638[0x11A54 - 0x11638];
    BgText       text;
    u8           reservedTextSpace[0x41C - sizeof(BgText)];
} ChkBtlEnemyState;

typedef char ChkBtlBattleStateSizeCheck[sizeof(ChkBtlBattleState) == 0x12018 ? 1 : -1];
typedef char ChkBtlEnemyStateSizeCheck[sizeof(ChkBtlEnemyState) == 0x11E70 ? 1 : -1];

typedef struct ChkBtlSetting {
    const char* label;
    s32         isBoolean;
} ChkBtlSetting;
typedef char ChkBtlSettingSizeCheck[sizeof(ChkBtlSetting) == 8 ? 1 : -1];

typedef struct ChkBtlEnemyType {
    u32         reserved;
    u16         id;
    u16         variantCount;
    const char* name;
} ChkBtlEnemyType;
typedef char ChkBtlEnemyTypeSizeCheck[sizeof(ChkBtlEnemyType) == 12 ? 1 : -1];

typedef struct ChkBtlEnemyCatalog {
    ChkBtlEnemyType types[60];
    u32             unk2D0;
    const char*     categoryLabels[2];
} ChkBtlEnemyCatalog;

typedef char ChkBtlEnemyCatalogSizeCheck[sizeof(ChkBtlEnemyCatalog) == 0x2DC ? 1 : -1];

typedef void (*ChkBtlBattleStage)(ChkBtlBattleState*);
typedef void (*ChkBtlEnemyStage)(ChkBtlEnemyState*);

s32 func_02010b84(s32*, s32, s32, s32, s32);

void             func_ov027_020e7360(void);
void             func_ov027_020e7484(void);
void             func_ov027_020e7554(void);
void             func_ov027_020e7570(void);
void             func_ov027_020e7588(ChkBtlBattleState* arg0);
void             func_ov027_020e7698(ChkBtlBattleState* arg0);
void             func_ov027_020e773c(ChkBtlBattleState* arg0);
void             func_ov027_020e7750(ChkBtlBattleState* arg0);
void             func_ov027_020e7908(ChkBtlBattleState* arg0);
void             func_ov027_020e7a58(ChkBtlBattleState* arg0);
void             func_ov027_020e7bbc(ChkBtlBattleState* arg0);
void             func_ov027_020e8054(ChkBtlBattleState* arg0);
void             func_ov027_020e8148(ChkBtlBattleState* arg0);
void             func_ov027_020e8184(ChkBtlBattleState* arg0);
void             func_ov027_020e8424(ChkBtlBattleState* arg0);
void             func_ov027_020e84fc(ChkBtlBattleState* arg0);
void             func_ov027_020e85b8(ChkBtlBattleState* arg0);
void             func_ov027_020e860c(void* state);
void             func_ov027_020e864c(void);
void             func_ov027_020e8770(void);
void             func_ov027_020e8840(void);
void             func_ov027_020e885c(void);
void             func_ov027_020e8874(char* output, s32 index);
void             func_ov027_020e88f0(ChkBtlEnemyState* arg0);
void             func_ov027_020e8a10(ChkBtlEnemyState* arg0);
void             func_ov027_020e8ab4(ChkBtlEnemyState* arg0);
void             func_ov027_020e8ac8(ChkBtlEnemyState* arg0);
void             func_ov027_020e8be8(s32 arg0, s32 arg1, s32 arg2);
void             func_ov027_020e8c0c(void);
void             func_ov027_020e8c90(ChkBtlEnemyState* arg0);
void             func_ov027_020e8d2c(ChkBtlEnemyState* arg0);
SpriteFrameInfo* func_ov027_020e91b8(Sprite* arg0, s32 unused1, s32 arg2);
void             func_ov027_020e9258(ChkBtlEnemyState* arg0);
s8               func_ov027_020e92dc(s32 unused0, s32 arg1);
s32              func_ov027_020e931c(s32 arg0);
void             func_ov027_020e93b8(ChkBtlEnemyState* arg0);
void             func_ov027_020e9494(ChkBtlEnemyState* arg0);
void             func_ov027_020e955c(ChkBtlEnemyState* arg0);
void             func_ov027_020e9618(ChkBtlEnemyState* arg0);
void             func_ov027_020e9670(void* state);

extern const BinIdentifier     data_ov027_020e96b0;
extern ChkBtlBattleStage const data_ov027_020e96b8[3];
extern ChkBtlEnemyStage const  data_ov027_020e99a0[3];
extern const u32               data_ov027_020e99ac[18];
extern char*                   data_ov027_020e9a00[1];
extern char                    data_ov027_020e9acc[16];
extern char                    data_ov027_020e9adc[20];
extern char                    data_ov027_020e9af0[20];
extern char                    data_ov027_020e9b04[20];
extern char                    data_ov027_020e9b18[20];
extern char                    data_ov027_020e9b2c[20];
extern char                    data_ov027_020e9b40[20];
extern char                    data_ov027_020e9b54[20];
extern char                    data_ov027_020e9b68[20];
extern char                    data_ov027_020e9b7c[20];
extern char                    data_ov027_020e9b90[20];
extern char                    data_ov027_020e9ba4[20];
extern char                    data_ov027_020e9bb8[20];
extern char                    data_ov027_020e9bcc[20];
extern char                    data_ov027_020e9be0[20];
extern char                    data_ov027_020e9bf4[20];
extern char                    data_ov027_020e9c08[20];
extern char                    data_ov027_020e9c1c[20];
extern char                    data_ov027_020e9c30[20];
extern char                    data_ov027_020e9c44[20];
extern char                    data_ov027_020e9c58[20];
extern char                    data_ov027_020e9c6c[20];
extern char                    data_ov027_020e9c80[20];
extern char                    data_ov027_020e9c94[20];
extern char                    data_ov027_020e9ca8[20];
extern char                    data_ov027_020e9cbc[20];
extern char                    data_ov027_020e9cd0[28];
extern char                    data_ov027_020e9cec[4];
extern char                    data_ov027_020e9cf0[4];
extern char                    data_ov027_020e9cf4[4];
extern char                    data_ov027_020e9cf8[4];
extern char                    data_ov027_020e9cfc[4];
extern char                    data_ov027_020e9d00[8];
extern char                    data_ov027_020e9d08[8];
extern char                    data_ov027_020e9d10[8];
extern char                    data_ov027_020e9d18[8];
extern char                    data_ov027_020e9d20[8];
extern char                    data_ov027_020e9d28[12];
extern char                    data_ov027_020e9d34[12];
extern char                    data_ov027_020e9d40[12];
extern char                    data_ov027_020e9d4c[12];
extern char                    data_ov027_020e9d58[12];
extern char                    data_ov027_020e9d64[12];
extern char                    data_ov027_020e9d70[12];
extern char                    data_ov027_020e9d7c[12];
extern char                    data_ov027_020e9d88[12];
extern char                    data_ov027_020e9d94[16];
extern char                    data_ov027_020e9da4[16];
extern char                    data_ov027_020e9db4[16];
extern char                    data_ov027_020e9dc4[16];
extern char                    data_ov027_020e9dd4[16];
extern char                    data_ov027_020e9de4[16];
extern char                    data_ov027_020e9df4[16];
extern char                    data_ov027_020e9e04[16];
extern char                    data_ov027_020e9e14[16];
extern char                    data_ov027_020e9e24[16];
extern char                    data_ov027_020e9e34[16];
extern char                    data_ov027_020e9e44[16];
extern char                    data_ov027_020e9e54[16];
extern char                    data_ov027_020e9e64[16];
extern char                    data_ov027_020e9e74[16];
extern char                    data_ov027_020e9e84[16];
extern char                    data_ov027_020e9e94[16];
extern char                    data_ov027_020e9ea4[16];
extern char                    data_ov027_020e9eb4[16];
extern char                    data_ov027_020e9ec4[16];
extern char                    data_ov027_020e9ed4[20];
extern char                    data_ov027_020e9ee8[20];
extern char                    data_ov027_020e9efc[20];
extern char                    data_ov027_020e9f10[20];
extern char                    data_ov027_020e9f24[20];
extern char                    data_ov027_020e9f38[20];
extern char                    data_ov027_020e9f4c[20];
extern u32                     data_ov027_020e9f60[5];
extern char                    data_ov027_020e9f74[20];
extern char                    data_ov027_020e9f88[20];
extern char                    data_ov027_020e9f9c[20];
extern char                    data_ov027_020e9fb0[20];
extern char                    data_ov027_020e9fc4[20];
extern char                    data_ov027_020e9fd8[24];
extern char                    data_ov027_020e9ff0[24];
extern char                    data_ov027_020ea008[24];
extern char                    data_ov027_020ea020[24];
extern char                    data_ov027_020ea038[24];
extern char                    data_ov027_020ea050[24];
extern char                    data_ov027_020ea068[24];
extern char                    data_ov027_020ea080[24];
extern char                    data_ov027_020ea098[24];
extern char                    data_ov027_020ea0b0[28];
extern char                    data_ov027_020ea0cc[28];
extern char                    data_ov027_020ea0e8[28];
extern char                    data_ov027_020ea104[28];
extern ChkBtlSelectorTemplate  data_ov027_020ea120;
extern ChkBtlSetting           data_ov027_020ea150[9];
extern char                    data_ov027_020ea198[4];
extern char                    data_ov027_020ea19c[8];
extern char                    data_ov027_020ea1a4[12];
extern char                    data_ov027_020ea1b0[12];
extern char                    data_ov027_020ea1bc[12];
extern char                    data_ov027_020ea1c8[12];
extern char                    data_ov027_020ea1d4[12];
extern char                    data_ov027_020ea1e0[12];
extern char                    data_ov027_020ea1ec[12];
extern char                    data_ov027_020ea1f8[12];
extern char                    data_ov027_020ea204[12];
extern char                    data_ov027_020ea210[16];
extern char                    data_ov027_020ea220[8];
extern char                    data_ov027_020ea228[4];
extern char                    data_ov027_020ea22c[4];
extern char                    data_ov027_020ea230[36];
extern char                    data_ov027_020ea254[12];

extern const ChkBtlEnemyCatalog data_ov027_020e96c4[1];

extern ChkBtlSetting data_ov027_020e9a04[25];

#endif
