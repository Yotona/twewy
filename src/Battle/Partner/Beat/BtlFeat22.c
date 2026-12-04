#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlList.h"
// Psych feat 22 (player 03): the full-screen "screen attack" overlay.
//
// The task draws two large paired sprites on top of four BG tilemaps (one pair
// per screen engine and BG layer) and fires the Awa sub-tasks that fly across
// the screen.  The state machine is driven by `stateCallbacks`, a table of
// per-state step functions indexed by `stateCounter`.

#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Partner/Beat.h"
#include "Display.h"
#include "Engine/EasyTask.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/Math/Random.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/ScreenMapper.h"
#include "Engine/Sound/SndMgr.h"

#include <nitro/fx/fx_division.h>
#include <nitro/mi/cpumem.h>
#include <nitro/os/cache.h>
extern void OS_WaitForever(void);
void        func_ov003_02082750(BattleSprite* sprite, s32 arg1);

/// MARK: Local types

/// One entry of an engine's screen-attack list, walked by `BtlFeat_ForEachEnmSnapshot`.
typedef struct {
    /* 0x00 */ void* unk_00; // combat unit that gets the pending command
    /* 0x04 */ char  unk_04[0x80 - 0x04];
    /* 0x80 */ u16   unk_80; // armed flag
    /* 0x82 */ char  unk_82[0x86 - 0x82];
    /* 0x86 */ s16   unk_86; // vertical spawn jitter
    /* 0x88 */ s16   unk_88;
    /* 0x8A */ char  unk_8A[0x9C - 0x8A];
} BtlFeat22Target; // Size: 0x9C

typedef struct BtlFeat22 {
    /* 0x000 */ s32 (**stateCallbacks)(struct BtlFeat22*);
    /* 0x004 */ char        unk_004[4];
    /* 0x008 */ const char* name;

    /* 0x00C */ BattleSprite spriteMainLeft;
    /* 0x06C */ s32          spriteMainLeftPosX;
    /* 0x070 */ s32          spriteMainLeftPosY;

    /* 0x074 */ BattleSprite spriteMainRight;
    /* 0x0D4 */ s32          spriteMainRightPosX;
    /* 0x0D8 */ s32          spriteMainRightPosY;

    /* 0x0DC */ ScreenMapEntry screenMapMainBG2;
    /* 0x104 */ ScreenMapEntry screenMapSubBG2;
    /* 0x12C */ ScreenMapEntry screenMapMainBG3;
    /* 0x154 */ ScreenMapEntry screenMapSubBG3;

    /* 0x17C */ void* bgTilesSubBG2[3];
    /* 0x188 */ void* bgTilesSubBG3[3];
    /* 0x194 */ void* bgTilesMainBG2[3];
    /* 0x1A0 */ void* bgTilesMainBG3[3];

    /* 0x1AC */ Data* packDataSubBG2[3];
    /* 0x1B8 */ Data* packDataSubBG3[3];
    /* 0x1C4 */ Data* packDataMainBG2[3];
    /* 0x1D0 */ Data* packDataMainBG3[3];

    /* 0x1DC */ PaletteResource* mainPalette;
    /* 0x1E0 */ PaletteResource* subPalette;
    /* 0x1E4 */ Data*            unk_1E4;
    /* 0x1E8 */ Data*            unk_1E8;
    /* 0x1EC */ char             unk_1EC[0x1FE - 0x1EC];
    /* 0x1FE */ u16              unk_1FE;

    /* 0x200 */ s16  stateCounter;
    /* 0x202 */ char unk_202[2];

    /* 0x204 */ s32 mainBG2OffsetX;
    /* 0x208 */ s32 mainBG2OffsetY;
    /* 0x20C */ s32 subBG2OffsetX;
    /* 0x210 */ s32 subBG2OffsetY;
    /* 0x214 */ s32 mainBG3OffsetX;
    /* 0x218 */ s32 mainBG3OffsetY;
    /* 0x21C */ s32 subBG3OffsetX;
    /* 0x220 */ s32 subBG3OffsetY;

    /* 0x224 */ BattleList* unk_224;
    /* 0x228 */ BattleList* unk_228;

    /* 0x22C */ u16  unk_22C;
    /* 0x22E */ u16  unk_22E;
    /* 0x230 */ u16  unk_230;
    /* 0x232 */ s16  unk_232;
    /* 0x234 */ u16  animVariant;
    /* 0x236 */ u16  animTimer;
    /* 0x238 */ u16  unk_238;
    /* 0x23A */ char unk_23A[0x240 - 0x23A];

    /* 0x240 */ s32 bgOffsetStep;
    /* 0x244 */ s32 unk_244;
    /* 0x248 */ s32 unk_248;
    /* 0x24C */ s32 subBG3OffsetStep;

    /* 0x250 */ s16 unk_250;
    /* 0x252 */ s16 unk_252;
    /* 0x254 */ s16 unk_254;
} BtlFeat22; // Size: 0x258

/// MARK: Forward declarations

void func_ov006_020edc28(BtlFeat22* feat);
void func_ov006_020edc8c(BtlFeat22* feat);
void func_ov006_020edcf0(BtlFeat22* feat);
void func_ov006_020eddc0(BtlFeat22* feat, u32 index, u16 variant);
void func_ov006_020ee16c(BtlFeat22* feat, s32 index, s32 variant, s32 arg3);
s32  func_ov006_020ee3c4(BtlFeat22* feat);
s32  func_ov006_020ee3cc(BtlFeat22* feat);
s32  func_ov006_020ee6ac(BtlFeat22* feat);
s32  func_ov006_020ee708(BtlFeat22* feat);
void func_ov006_020ee8a0(BtlFeat22* feat, s32 index);
s32  func_ov006_020eebfc(BtlFeat22* feat);
s32  func_ov006_020ef050(BtlFeat22* feat);
s32  func_ov006_020ef238(BtlFeat22* feat);
s32  func_ov006_020ef6fc(BtlFeat22* feat);
s32  func_ov006_020ef8bc(BtlFeat22* feat);
s32  func_ov006_020eff08(BtlFeat22* feat);
s32  func_ov006_020f00b4(BtlFeat22* feat);
s32  func_ov006_020f00d0(BtlFeat22* feat);
s32  func_ov006_020f00ec(BtlFeat22* feat);
s32  func_ov006_020f0114(BtlFeat22* feat);
s32  func_ov006_020f013c(TaskPool* pool, Task* task, void* args);
s32  func_ov006_020f01b8(TaskPool* pool, Task* task, void* args);
s32  func_ov006_020f03c0(TaskPool* pool, Task* task, void* args);
s32  func_ov006_020f03f8(TaskPool* pool, Task* task, void* args);
s32  func_ov006_020f041c(TaskPool* pool, Task* task, void* args, s32 stage);

/// MARK: External data / helpers

extern BinIdentifier Iden_BtlSpecialBito;
extern BinIdentifier Iden_BtlSpecial2_Bito;
extern BinIdentifier Iden_BtlBgEff22_SCR;

extern s32  func_02036974(void);
extern s32  func_02036a0c(void);
extern s32  G2_GetBG2CharPtr(void);
extern s32  G2_GetBG3CharPtr(void);
extern void func_0203ab7c(s32 arg0, void* src, s32 dst, s32 size);

extern void BtlFeat_ForEachEnmSnapshot(s32 engine, void (*callback)(), BtlFeat22* feat);
extern s32  BtlCutIn_GetSnapshotScreenX(s32 engine, BtlFeat22Target* target);
extern void BtlCutIn_SetSnapshotScreenX(s32 engine, BtlFeat22Target* target, s16 arg2);
extern void BtlCutIn_SetSpecialKind(s32 arg0);
extern void BtlFeat_SplashEnm_Spawn(s32 arg0, s32 arg1, s32 arg2);
extern void BtlFeat_SplashBg_Spawn(s32 engine, s32 arg1, s32 arg2, s32 arg3);

extern void func_ov006_020f0744(s32 x, s32 y, s32 velocity);
extern void func_ov006_020edd98(s32 engine, BtlFeat22Target* target);
extern void func_ov006_020eefc0(s32 engine, BtlFeat22Target* target, BtlFeat22* feat);
extern void func_ov006_020ef66c(s32 engine, BtlFeat22Target* target, BtlFeat22* feat);

/// MARK: Data

/// Sprite frame pairs for the two paired sprites of one screen attack variant.
const u16 data_ov006_020f0db8[3][2][4] = {
    {{0x03, 0x04, 0x03, 0x05}, {0x06, 0x07, 0x06, 0x08}},
    {{0x14, 0x15, 0x14, 0x16}, {0x17, 0x18, 0x17, 0x19}},
    {{0x28, 0x29, 0x28, 0x2A}, {0x25, 0x26, 0x25, 0x27}},
};

const u16 data_ov006_020f0de8[3][2][4] = {
    {{0x0B, 0x0C, 0x0B, 0x0D}, {0x0E, 0x0F, 0x0E, 0x10}},
    {{0x1C, 0x1D, 0x1C, 0x1E}, {0x1F, 0x20, 0x1F, 0x21}},
    {{0x31, 0x32, 0x31, 0x33}, {0x2E, 0x2F, 0x2E, 0x30}},
};

/// Animation table and start position of the two large paired sprites.
const BattleSpriteAnim data_ov006_020f0d88[6] = {
    {0x14, 0x16, 0x15, 0},
    {0x17, 0x19, 0x18, 0},
    {0x14, 0x16, 0x15, 0},
    {0x17, 0x19, 0x18, 0},
    {0x1A, 0x1C, 0x1B, 0},
    {0x1D, 0x1F, 0x1E, 0},
};

const u16 data_ov006_020f0d34[3][6] = {
    {0x03, 0x04, 0x05, 0x06, 0x07, 0x08},
    {0x14, 0x15, 0x16, 0x17, 0x18, 0x19},
    {0x28, 0x29, 0x2A, 0x25, 0x26, 0x27},
};

const u16 data_ov006_020f0d58[3][8] = {
    {0x0B, 0x0C, 0x0D, 0x00, 0x0E, 0x0F, 0x10, 0x00},
    {0x1C, 0x1D, 0x1E, 0x00, 0x1F, 0x20, 0x21, 0x00},
    {0x31, 0x32, 0x33, 0x00, 0x2E, 0x2F, 0x30, 0x00},
};

/// Paired-sprite spawn positions per attack variant.
const BeatFeaturePositions data_ov006_020f0d00 = {
    {{160, 90}, {-350, 130}, {90, 100}}
};

/// Task stages of the feat task; the dispatcher copies this block onto its stack.
const TaskStages data_ov006_020f0d24 = {
    func_ov006_020f013c,
    func_ov006_020f01b8,
    func_ov006_020f03c0,
    func_ov006_020f03f8,
};

s32 (*data_ov006_020f0fa8[30])(BtlFeat22*) = {
    func_ov006_020ee708, func_ov006_020eebfc, func_ov006_020f0114, func_ov006_020ef050, func_ov006_020ee6ac,
    func_ov006_020ef238, func_ov006_020f00d0, func_ov006_020f00ec, func_ov006_020f00b4, func_ov006_020f00ec,
    func_ov006_020f00b4, func_ov006_020f00ec, func_ov006_020f0114, func_ov006_020ef6fc, func_ov006_020ee6ac,
    func_ov006_020ef8bc, func_ov006_020f00d0, func_ov006_020f00ec, func_ov006_020f00b4, func_ov006_020f00ec,
    func_ov006_020f00b4, func_ov006_020f00ec, func_ov006_020f0114, func_ov006_020eff08, func_ov006_020f00b4,
    func_ov006_020f00ec, func_ov006_020f00b4, func_ov006_020f00ec, func_ov006_020ee3cc, func_ov006_020ee3c4,
};

/// Debug name of the feat task (referenced by the task handle below).
char data_ov006_020f0f98[0x10] = "Tsk_BtlFeat22";

const BeatFeatureTask Tsk_BtlFeat22 = {
    {data_ov006_020f0f98, func_ov006_020f041c, 0x258},
    {{{250, 80}, {-280, 110}, {166, 100}}},
};

s32 (*data_ov006_020f0fa8[30])(BtlFeat22*);

char data_ov006_020f1020[0x14] = "prcset_BtlFeat22";

/// Set when the feat task has fully torn the display down; the Awa sub-tasks
/// poll it to stop early.
s32 data_ov006_020f1060[8];

/// MARK: Functions

void func_ov006_020edbbc(BtlFeat22* feat) {
    feat->stateCounter++;
    feat->unk_250 = 0;
    feat->unk_252 = 0;
    feat->unk_254 = 0;
}

void func_ov006_020edbe0(BtlFeat22* feat, s32 (**callbacks)(BtlFeat22*), const char* name) {
    feat->stateCallbacks = callbacks;
    feat->name           = name;
}

void func_ov006_020edbec(BtlFeat22* feat) {
    if (feat->unk_1E4 != NULL) {
        DatMgr_ReleaseData(feat->unk_1E4);
        feat->unk_1E4 = NULL;
    }
    if (feat->unk_1E8 == NULL) {
        return;
    }
    DatMgr_ReleaseData(feat->unk_1E8);
    feat->unk_1E8 = NULL;
}

void func_ov006_020edc28(BtlFeat22* feat) {
    u16 i;

    for (i = 0; i < 3; i++) {
        if (feat->packDataSubBG2[i] != NULL) {
            DatMgr_ReleaseData(feat->packDataSubBG2[i]);
            feat->packDataSubBG2[i] = NULL;
        }
        if (feat->packDataMainBG2[i] != NULL) {
            DatMgr_ReleaseData(feat->packDataMainBG2[i]);
            feat->packDataMainBG2[i] = NULL;
        }
    }
}

void func_ov006_020edc8c(BtlFeat22* feat) {
    u16 i;

    for (i = 0; i < 3; i++) {
        if (feat->packDataSubBG3[i] != NULL) {
            DatMgr_ReleaseData(feat->packDataSubBG3[i]);
            feat->packDataSubBG3[i] = NULL;
        }
        if (feat->packDataMainBG3[i] != NULL) {
            DatMgr_ReleaseData(feat->packDataMainBG3[i]);
            feat->packDataMainBG3[i] = NULL;
        }
    }
}

void func_ov006_020edcf0(BtlFeat22* feat) {
    BtlSprite_Release(&feat->spriteMainLeft);
    BtlSprite_Release(&feat->spriteMainRight);

    ScreenMapper_UnbindLayer(0, 2);
    ScreenMapper_UnbindLayer(0, 3);
    ScreenMapper_UnbindLayer(1, 2);
    ScreenMapper_UnbindLayer(1, 3);

    if (feat->mainPalette != NULL) {
        PaletteMgr_ReleaseResource(g_PaletteManagers[DISPLAY_MAIN], feat->mainPalette);
        feat->mainPalette = NULL;
    }
    if (feat->subPalette != NULL) {
        PaletteMgr_ReleaseResource(g_PaletteManagers[DISPLAY_SUB], feat->subPalette);
        feat->subPalette = NULL;
    }
    func_ov006_020edbec(feat);
    func_ov006_020edc28(feat);
    func_ov006_020edc8c(feat);
}

void func_ov006_020edd98(s32 engine, BtlFeat22Target* target) {
    target->unk_80 = 0;
    target->unk_86 = RNG_Next(0x64);
    target->unk_88 = 0;
}

/// Loads the four BG tilemap layers for one Awa attack variant (`index` is the
/// engine pair selector, `variant` picks the frame pair).
// Nonmatching: instruction-identical apart from the register the table-copy
// loop keeps its counter and pointers in.
void func_ov006_020eddc0(BtlFeat22* feat, u32 index, u16 variant) {
    u16        spriteFrames[3][2][4];
    u16        subFrames[3][2][4];
    u16*       dst;
    const u16* src;
    u32        n;

    dst = &spriteFrames[0][0][0];
    src = &data_ov006_020f0db8[0][0][0];
    n   = 12;
    do {
        *dst++ = *src++;
        *dst++ = *src++;
    } while (--n != 0);

    dst = &subFrames[0][0][0];
    src = &data_ov006_020f0de8[0][0][0];
    n   = 12;
    do {
        *dst++ = *src++;
        *dst++ = *src++;
    } while (--n != 0);

    func_ov006_020edc28(feat);

    if (index < 2) {
        feat->packDataSubBG2[0] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, 1, 0);
        feat->bgTilesSubBG2[0]  = ((BgResourceData*)feat->packDataSubBG2[0]->buffer)->payload;
        feat->packDataSubBG2[1] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, spriteFrames[index][0][variant], 0);
        feat->bgTilesSubBG2[1]  = ((BgResourceData*)feat->packDataSubBG2[1]->buffer)->payload;
        feat->packDataSubBG2[2] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, spriteFrames[index][1][variant], 0);
        feat->bgTilesSubBG2[2]  = ((BgResourceData*)feat->packDataSubBG2[2]->buffer)->payload;

        feat->packDataMainBG2[0] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, 1, 0);
        feat->bgTilesMainBG2[0]  = ((BgResourceData*)feat->packDataMainBG2[0]->buffer)->payload;
        feat->packDataMainBG2[1] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, subFrames[index][0][variant], 0);
        feat->bgTilesMainBG2[1]  = ((BgResourceData*)feat->packDataMainBG2[1]->buffer)->payload;
        feat->packDataMainBG2[2] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, subFrames[index][1][variant], 0);
        feat->bgTilesMainBG2[2]  = ((BgResourceData*)feat->packDataMainBG2[2]->buffer)->payload;

        func_0200d1d8(&feat->screenMapSubBG2, 1, 2, NULL, feat->bgTilesSubBG2, 3, 1);
        func_0200d1d8(&feat->screenMapMainBG2, 0, 2, NULL, feat->bgTilesMainBG2, 3, 1);
        return;
    }

    feat->packDataSubBG2[2] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, 1, 0);
    feat->bgTilesSubBG2[2]  = ((BgResourceData*)feat->packDataSubBG2[2]->buffer)->payload;
    feat->packDataSubBG2[1] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, spriteFrames[index][0][variant], 0);
    feat->bgTilesSubBG2[1]  = ((BgResourceData*)feat->packDataSubBG2[1]->buffer)->payload;
    feat->packDataSubBG2[0] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, spriteFrames[index][1][variant], 0);
    feat->bgTilesSubBG2[0]  = ((BgResourceData*)feat->packDataSubBG2[0]->buffer)->payload;

    feat->packDataMainBG2[2] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, 1, 0);
    feat->bgTilesMainBG2[2]  = ((BgResourceData*)feat->packDataMainBG2[2]->buffer)->payload;
    feat->packDataMainBG2[1] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, subFrames[index][0][variant], 0);
    feat->bgTilesMainBG2[1]  = ((BgResourceData*)feat->packDataMainBG2[1]->buffer)->payload;
    feat->packDataMainBG2[0] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, subFrames[index][1][variant], 0);
    feat->bgTilesMainBG2[0]  = ((BgResourceData*)feat->packDataMainBG2[0]->buffer)->payload;

    func_0200d1d8(&feat->screenMapSubBG2, 1, 2, NULL, feat->bgTilesSubBG2, 1, 3);
    func_0200d1d8(&feat->screenMapMainBG2, 0, 2, NULL, feat->bgTilesMainBG2, 1, 3);
}

/// Same as `func_ov006_020eddc0` but for the three-frame BG2 layers of one
/// attack variant.
// Nonmatching: instruction-identical apart from register allocation in the
// table-copy loops.
void func_ov006_020ee16c(BtlFeat22* feat, s32 index, s32 variant, s32 arg3) {
    u16        subFrames[3][2][3];
    u16        spriteFrames[3][8];
    u16*       dst;
    const u16* src;
    u32        n;

    dst = &subFrames[0][0][0];
    src = &data_ov006_020f0d34[0][0];
    n   = 9;
    do {
        *dst++ = *src++;
        *dst++ = *src++;
    } while (--n != 0);

    dst = &spriteFrames[0][0];
    src = &data_ov006_020f0d58[0][0];
    n   = 12;
    do {
        *dst++ = *src++;
        *dst++ = *src++;
    } while (--n != 0);

    func_ov006_020edc28(feat);

    feat->packDataSubBG2[2] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, 1, 0);
    feat->bgTilesSubBG2[2]  = ((BgResourceData*)feat->packDataSubBG2[2]->buffer)->payload;
    feat->packDataSubBG2[1] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, subFrames[index][0][variant], 0);
    feat->bgTilesSubBG2[1]  = ((BgResourceData*)feat->packDataSubBG2[1]->buffer)->payload;
    feat->packDataSubBG2[0] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, subFrames[index][1][variant], 0);
    feat->bgTilesSubBG2[0]  = ((BgResourceData*)feat->packDataSubBG2[0]->buffer)->payload;

    feat->packDataMainBG2[2] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, 1, 0);
    feat->bgTilesMainBG2[2]  = ((BgResourceData*)feat->packDataMainBG2[2]->buffer)->payload;
    feat->packDataMainBG2[1] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, spriteFrames[index][variant], 0);
    feat->bgTilesMainBG2[1]  = ((BgResourceData*)feat->packDataMainBG2[1]->buffer)->payload;
    feat->packDataMainBG2[0] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, spriteFrames[index][variant + 4], 0);
    feat->bgTilesMainBG2[0]  = ((BgResourceData*)feat->packDataMainBG2[0]->buffer)->payload;

    func_0200d1d8(&feat->screenMapSubBG2, 1, 2, NULL, feat->bgTilesSubBG2, 1, 1);
    func_0200d858(&feat->screenMapSubBG2, 1, 0, NULL);

    if (arg3 == 0) {
        return;
    }
    func_0200d1d8(&feat->screenMapMainBG2, 0, 2, NULL, feat->bgTilesMainBG2, 1, 3);
    func_0200d858(&feat->screenMapMainBG2, 1, 0, NULL);
}

s32 func_ov006_020ee3c4(BtlFeat22* feat) {
    return 1;
}

// Nonmatching: pure register allocation (the retail build keeps one value
// fewer live, so it fits in r4-r8 instead of needing r9).
s32 func_ov006_020ee3cc(BtlFeat22* feat) {
    g_DisplaySettings.controls[0].brightness = 0x10;
    g_DisplaySettings.controls[1].brightness = 0x10;
    Display_CommitSynced();
    g_DisplaySettings.unk_000 = 0;
    REG_POWER_CNT &= ~0x8000;

    g_DisplaySettings.controls[0].dispMode  = GX_DISPMODE_GRAPHICS;
    g_DisplaySettings.controls[0].bgMode    = GX_BGMODE_0;
    g_DisplaySettings.controls[0].dimension = GX2D3D_MODE_3D;
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX2D3D_MODE_3D);

    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 0, 1, 0, 0x4004);
    Display_InitMainBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 2, 3, 1, 0x420C);
    Display_InitMainBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 4, 1, 1, 0x404);

    g_DisplaySettings.engineState[0].bgSettings[0].priority = 1;
    g_DisplaySettings.engineState[0].bgSettings[1].priority = 2;
    g_DisplaySettings.engineState[0].bgSettings[2].priority = 2;
    g_DisplaySettings.engineState[0].bgSettings[3].priority = 3;

    g_DisplaySettings.engineState[0].bgSettings[0].mosaic = 0;
    g_DisplaySettings.engineState[0].bgSettings[1].mosaic = 0;
    g_DisplaySettings.engineState[0].bgSettings[2].mosaic = 0;
    g_DisplaySettings.engineState[0].bgSettings[3].mosaic = 0;
    Display_SetMainLayers(LAYER_BG0 | LAYER_BG1 | LAYER_BG2 | LAYER_BG3 | LAYER_OBJ);

    g_DisplaySettings.controls[1].bgMode = GX_BGMODE_0;
    GXs_SetGraphicsMode(GX_BGMODE_0);
    Display_InitSubBG0(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_256, 6, 5, 0, 0x4694);
    Display_InitSubBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_256, 0, 1, 0, 0x4084);
    Display_InitSubBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_256, 2, 3, 1, 0x428C);
    Display_InitSubBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_256, 4, 5, 1, 0x494);

    g_DisplaySettings.engineState[1].bgSettings[0].priority = 1;
    g_DisplaySettings.engineState[1].bgSettings[1].priority = 2;
    g_DisplaySettings.engineState[1].bgSettings[2].priority = 2;
    g_DisplaySettings.engineState[1].bgSettings[3].priority = 3;

    g_DisplaySettings.engineState[1].bgSettings[0].mosaic = 0;
    g_DisplaySettings.engineState[1].bgSettings[1].mosaic = 0;
    g_DisplaySettings.engineState[1].bgSettings[2].mosaic = 0;
    g_DisplaySettings.engineState[1].bgSettings[3].mosaic = 0;
    Display_SetSubLayers(LAYER_BG1 | LAYER_BG2 | LAYER_BG3 | LAYER_OBJ);

    g_DisplaySettings.engineState[0].blendMode = 1;
    Display_SetBlendLayers(0, 1, 0x3E);
    Display_SetBlendCoeffs(0, 6, 0xA);

    g_DisplaySettings.engineState[1].blendMode = 1;
    Display_SetBlendLayers(1, 1, 0x3E);
    Display_SetBlendCoeffs(1, 6, 0xA);

    g_DisplaySettings.controls[0].windows |= 4;
    g_DisplaySettings.engineState[0].windowObj            = 8;
    g_DisplaySettings.engineState[0].windowObjEffects     = 0;
    g_DisplaySettings.engineState[0].windowOutside        = 0x17;
    g_DisplaySettings.engineState[0].windowOutsideEffects = 0;

    g_DisplaySettings.controls[1].windows |= 4;
    g_DisplaySettings.engineState[1].windowObj            = 8;
    g_DisplaySettings.engineState[1].windowObjEffects     = 0;
    g_DisplaySettings.engineState[1].windowOutside        = 0x17;
    g_DisplaySettings.engineState[1].windowOutsideEffects = 0;

    Display_Commit();
    func_ov006_020edbbc(feat);
    return 0;
}

/// Releases the two palettes and hands control to the next state.
s32 func_ov006_020ee6ac(BtlFeat22* feat) {
    if (feat->mainPalette != NULL) {
        PaletteMgr_ReleaseResource(g_PaletteManagers[DISPLAY_MAIN], feat->mainPalette);
        feat->mainPalette = NULL;
    }
    if (feat->subPalette != NULL) {
        PaletteMgr_ReleaseResource(g_PaletteManagers[DISPLAY_SUB], feat->subPalette);
        feat->subPalette = NULL;
    }
    func_ov006_020edbbc(feat);
    return 2;
}

// Nonmatching: pure register allocation around the sub BG2CNT setup.
s32 func_ov006_020ee708(BtlFeat22* feat) {
    g_DisplaySettings.engineState[0].blendMode = 1;
    Display_SetBlendLayers(0, 0, 0x2F);
    g_DisplaySettings.engineState[1].blendMode = 1;
    Display_SetBlendLayers(1, 0, 0x2F);

    Display_InitSubBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 2, 3, 1, 0x420C);
    Display_InitSubBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 4, 5, 1, 0x414);

    g_DisplaySettings.engineState[1].bgSettings[0].priority = 0;
    g_DisplaySettings.engineState[1].bgSettings[1].priority = 1;
    g_DisplaySettings.engineState[1].bgSettings[2].priority = 2;
    g_DisplaySettings.engineState[1].bgSettings[3].priority = 3;

    g_DisplaySettings.engineState[1].bgSettings[0].mosaic = 0;
    g_DisplaySettings.engineState[1].bgSettings[1].mosaic = 0;
    g_DisplaySettings.engineState[1].bgSettings[2].mosaic = 0;
    g_DisplaySettings.engineState[1].bgSettings[3].mosaic = 0;
    Display_SetSubLayers(LAYER_BG2 | LAYER_BG3 | LAYER_OBJ);

    Display_InitMainBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 2, 3, 1, 0x420C);
    Display_InitMainBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 4, 1, 1, 0x404);

    g_DisplaySettings.engineState[0].bgSettings[0].priority = 0;
    g_DisplaySettings.engineState[0].bgSettings[1].priority = 1;
    g_DisplaySettings.engineState[0].bgSettings[2].priority = 2;
    g_DisplaySettings.engineState[0].bgSettings[3].priority = 3;

    g_DisplaySettings.engineState[0].bgSettings[0].mosaic = 0;
    g_DisplaySettings.engineState[0].bgSettings[1].mosaic = 0;
    g_DisplaySettings.engineState[0].bgSettings[2].mosaic = 0;
    g_DisplaySettings.engineState[0].bgSettings[3].mosaic = 0;
    Display_SetMainLayers(LAYER_BG0 | LAYER_BG2 | LAYER_BG3 | LAYER_OBJ);

    Display_Commit();
    SndMgr_StartPlayingSE(0x176);
    func_ov006_020edbbc(feat);
    return 2;
}

/// Loads the animation pair of the two large sprites for attack variant `index`.
// Nonmatching: the right-hand spawn table lives in the tail of
// `Tsk_BtlFeat22`, which mwcc places at .rodata+0x1c instead of the
// retail +0x0c, so every table access below uses a different displacement.
void func_ov006_020ee8a0(BtlFeat22* feat, s32 index) {
    BeatFeaturePositions posA;
    BeatFeaturePositions posB;
    u16                  animIndex;
    u16                  animIndexNext;
    s32                  fixedX;
    s32                  fixedY;

    posA = data_ov006_020f0d00;
    posB = Tsk_BtlFeat22.rightSpawnPositions;

    animIndex     = index * 2;
    animIndexNext = animIndex + 1;

    if (index == 0) {
        BtlSprite_LoadFromTable(1, &feat->spriteMainLeft, &Iden_BtlSpecialBito, data_ov006_020f0d88, animIndex, 0x11, 0xD0);
    } else if (index == 1) {
        BtlSprite_Release(&feat->spriteMainLeft);
        BtlSprite_LoadFromTable(0, &feat->spriteMainLeft, &Iden_BtlSpecialBito, data_ov006_020f0d88, animIndex, 0x11, 0xD0);
    } else if (index == 2) {
        BtlSprite_Release(&feat->spriteMainLeft);
        BtlSprite_LoadFromTable(1, &feat->spriteMainLeft, &Iden_BtlSpecialBito, data_ov006_020f0d88, animIndex, 0x11, 0x40);
    } else {
        OS_WaitForever();
    }

    fixedX = posA.xy[index][0] << 12;
    if (posA.xy[index][0] > 0) {
        feat->spriteMainLeftPosX = (s32)(0.5f + (f32)fixedX);
    } else {
        feat->spriteMainLeftPosX = (s32)((f32)fixedX - 0.5f);
    }
    fixedY = posA.xy[index][1] << 12;
    if (posA.xy[index][1] > 0) {
        feat->spriteMainLeftPosY = (s32)(0.5f + (f32)fixedY);
    } else {
        feat->spriteMainLeftPosY = (s32)((f32)fixedY - 0.5f);
    }

    BtlSprite_SetPriority(&feat->spriteMainLeft, 0);
    BtlSprite_SetAnimFromTable(&feat->spriteMainLeft, animIndex, 0);
    func_ov003_02082750(&feat->spriteMainLeft, index % 2);

    if (index == 0) {
        BtlSprite_LoadFromTable(1, &feat->spriteMainRight, &Iden_BtlSpecialBito, data_ov006_020f0d88, animIndexNext, 0x12,
                                0xD0);
    } else if (index == 1) {
        BtlSprite_Release(&feat->spriteMainRight);
        BtlSprite_LoadFromTable(0, &feat->spriteMainRight, &Iden_BtlSpecialBito, data_ov006_020f0d88, animIndexNext, 0x12,
                                0xD0);
    } else if (index == 2) {
        BtlSprite_Release(&feat->spriteMainRight);
        BtlSprite_LoadFromTable(1, &feat->spriteMainRight, &Iden_BtlSpecialBito, data_ov006_020f0d88, animIndexNext, 0x12,
                                0x40);
    } else {
        OS_WaitForever();
    }

    BtlSprite_SetPriority(&feat->spriteMainRight, 0);

    fixedX = posB.xy[index][0] << 12;
    if (posB.xy[index][0] > 0) {
        feat->spriteMainRightPosX = (s32)(0.5f + (f32)fixedX);
    } else {
        feat->spriteMainRightPosX = (s32)((f32)fixedX - 0.5f);
    }
    fixedY = posB.xy[index][1] << 12;
    if (posB.xy[index][1] > 0) {
        feat->spriteMainRightPosY = (s32)(0.5f + (f32)fixedY);
    } else {
        feat->spriteMainRightPosY = (s32)((f32)fixedY - 0.5f);
    }

    BtlSprite_SetAnimFromTable(&feat->spriteMainRight, animIndexNext, 0);
    func_ov003_02082750(&feat->spriteMainRight, index % 2);
}

/// First screen-attack load: background layer B and the palettes.
// Nonmatching: instruction-identical apart from register allocation in the
// pack-blit argument setup.
s32 func_ov006_020eebfc(BtlFeat22* feat) {
    u8* buffer;

    {
        Data* data = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial2_Bito, 3, 0);

        DC_PurgeAll();
        buffer = data->buffer;
        func_0203ab7c(3, buffer + 4, func_02036974(), 0x7EC0);
        DatMgr_ReleaseData(data);
    }
    {
        Data* data = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial2_Bito, 4, 0);

        DC_PurgeAll();
        buffer = data->buffer;
        func_0203ab7c(3, buffer + 4, func_02036a0c(), 0x30C0);
        DatMgr_ReleaseData(data);
    }
    {
        Data* data = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial2_Bito, 5, 0);

        DC_PurgeAll();
        buffer = data->buffer;
        func_0203ab7c(3, buffer + 4, G2_GetBG2CharPtr(), 0x7960);
        DatMgr_ReleaseData(data);
    }
    {
        Data* data = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial2_Bito, 6, 0);

        DC_PurgeAll();
        buffer = data->buffer;
        func_0203ab7c(3, buffer + 4, G2_GetBG3CharPtr(), 0x4060);
        DatMgr_ReleaseData(data);
    }

    func_ov006_020edbec(feat);

    {
        Data* palDataA = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, 2, 0);
        u8*   palBufA;
        Data* palDataB;
        u8*   palBufB;

        feat->unk_1E8     = palDataA;
        palBufA           = palDataA->buffer;
        palDataB          = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, 0xA, 0);
        feat->unk_1E4     = palDataB;
        palBufB           = palDataB->buffer;
        feat->subPalette  = PaletteMgr_AllocPalette(g_PaletteManagers[DISPLAY_SUB], palBufA, 0, 0, 0xC);
        feat->mainPalette = PaletteMgr_AllocPalette(g_PaletteManagers[DISPLAY_MAIN], palBufB, 0, 0, 0xC);
    }

    func_ov006_020edc8c(feat);

    feat->packDataSubBG3[0]  = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, 9, 0);
    feat->bgTilesSubBG3[0]   = ((BgResourceData*)feat->packDataSubBG3[0]->buffer)->payload;
    feat->packDataMainBG3[0] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, 0x11, 0);
    feat->bgTilesMainBG3[0]  = ((BgResourceData*)feat->packDataMainBG3[0]->buffer)->payload;

    func_0200d1d8(&feat->screenMapSubBG3, 1, 3, NULL, feat->bgTilesSubBG3, 1, 1);
    func_0200d1d8(&feat->screenMapMainBG3, 0, 3, NULL, feat->bgTilesMainBG3, 1, 1);
    func_0200d858(&feat->screenMapSubBG2, 1, 0, NULL);
    func_0200d858(&feat->screenMapSubBG3, 1, 0, NULL);
    func_0200d858(&feat->screenMapMainBG2, 1, 0, NULL);
    func_0200d858(&feat->screenMapMainBG3, 1, 0, NULL);

    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_SUB], feat->subPalette);
    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_MAIN], feat->mainPalette);

    func_ov006_020ee8a0(feat, 0);

    feat->unk_1FE        = 0x82;
    feat->unk_238        = 0x12C;
    feat->mainBG2OffsetX = 0;
    feat->mainBG3OffsetX = 0;
    feat->mainBG3OffsetY = 0;
    feat->subBG3OffsetY  = 0x10000;
    feat->bgOffsetStep   = 0x5000;
    feat->unk_22C        = 0;
    feat->unk_22E        = 0;
    feat->unk_230        = 0;
    feat->unk_232        = 0;
    feat->animVariant    = 0;
    feat->animTimer      = 4;
    func_ov006_020eddc0(feat, 1, feat->animVariant);
    feat->unk_244 = 0;
    feat->unk_248 = 0;
    BtlFeat_ForEachEnmSnapshot(0, func_ov006_020edd98, feat);
    BtlFeat_ForEachEnmSnapshot(1, func_ov006_020edd98, feat);
    func_ov006_020edbbc(feat);
    return 0;
}

/// Per-target callback: arms a target once it scrolls into range and then hands
/// it to the "depart" update.
// Nonmatching: pure register allocation (engine/target/feat land in a
// different callee-saved set).
void func_ov006_020eefc0(s32 engine, BtlFeat22Target* target, BtlFeat22* feat) {
    s32 value  = BtlCutIn_GetSnapshotScreenX(engine, target);
    s32 offset = (-feat->mainBG2OffsetX >> 12) + 0x200;

    if (target->unk_80 == 0) {
        if (value > (s32)(u16)(target->unk_86 + (s16)offset)) {
            target->unk_80 = 1;
            BtlCutIn_SetSpecialKind(2);
            BtlActor_SetPendingCommand(target->unk_00, 6);
        }
    }
    if (target->unk_80 == 0) {
        return;
    }
    BtlCutIn_SetSnapshotScreenX(engine, target, (s16)(target->unk_86 + (s16)offset));
}

/// Advances the screen scroll and switches the attack variant every four frames.
s32 func_ov006_020ef050(BtlFeat22* feat) {
    if (feat->unk_244 >= 0x8000) {
        feat->unk_244 = 0x8000;
    } else {
        feat->unk_248 += 0x171;
    }

    feat->subBG3OffsetY += -0x266;
    feat->subBG2OffsetY = feat->subBG3OffsetY;

    feat->mainBG3OffsetY += 0x4CD;
    feat->mainBG2OffsetY = feat->mainBG3OffsetY;

    if (feat->mainBG2OffsetX > 0x1C8000) {
        feat->bgOffsetStep -= 0x11F;
        if (feat->unk_22E == 0) {
            feat->unk_22E = 1;
            EasyFade_FadeBothDisplays(FADER_LINEAR, 0x10, 0x2000);
        }
    }

    feat->animTimer--;
    if (feat->animTimer == 0) {
        feat->animTimer = 4;
        feat->animVariant++;
        feat->animVariant &= 3;
        func_ov006_020eddc0(feat, 0, feat->animVariant);
    }

    feat->unk_238 -= 0x14;
    feat->mainBG2OffsetX += feat->bgOffsetStep;
    feat->mainBG3OffsetX += feat->bgOffsetStep;
    feat->unk_1FE--;

    if (feat->mainBG2OffsetX > 0x200000) {
        feat->mainBG2OffsetX = 0x200000;
        func_ov006_020edbbc(feat);
    }

    BtlFeat_ForEachEnmSnapshot(0, func_ov006_020eefc0, feat);
    BtlFeat_ForEachEnmSnapshot(1, func_ov006_020eefc0, feat);

    {
        s32 shrink = FX_Divide(feat->mainBG2OffsetY, 0x3000);

        BtlSprite_SetPosition(&feat->spriteMainLeft, (s16)(((feat->spriteMainLeftPosX - feat->mainBG2OffsetX) >> 12) + 0x100),
                              (s16)((feat->spriteMainLeftPosY - shrink) >> 12));
        BtlSprite_SetPosition(&feat->spriteMainRight,
                              (s16)(((feat->spriteMainRightPosX - feat->mainBG2OffsetX) >> 12) + 0x100),
                              (s16)((feat->spriteMainRightPosY - shrink) >> 12));
    }
    return 0;
}

/// Second screen-attack load: layer C of both engines.
// Nonmatching: instruction-identical apart from register allocation in the
// pack-blit argument setup.
s32 func_ov006_020ef238(BtlFeat22* feat) {
    u8* buffer;

    {
        Data* data = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial2_Bito, 7, 0);

        DC_PurgeAll();
        buffer = data->buffer;
        func_0203ab7c(3, buffer + 4, func_02036974(), 0x7EC0);
        DatMgr_ReleaseData(data);
    }
    {
        Data* data = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial2_Bito, 8, 0);

        DC_PurgeAll();
        buffer = data->buffer;
        func_0203ab7c(3, buffer + 4, func_02036a0c(), 0x3C40);
        DatMgr_ReleaseData(data);
    }
    {
        Data* data = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial2_Bito, 9, 0);

        DC_PurgeAll();
        buffer = data->buffer;
        func_0203ab7c(3, buffer + 4, G2_GetBG2CharPtr(), 0x7960);
        DatMgr_ReleaseData(data);
    }
    {
        Data* data = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial2_Bito, 0xA, 0);

        DC_PurgeAll();
        buffer = data->buffer;
        func_0203ab7c(3, buffer + 4, G2_GetBG3CharPtr(), 0x3DA0);
        DatMgr_ReleaseData(data);
    }

    func_ov006_020edbec(feat);

    {
        Data* palDataA = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, 0x13, 0);
        u8*   palBufA;
        Data* palDataB;
        u8*   palBufB;

        feat->unk_1E8     = palDataA;
        palBufA           = palDataA->buffer;
        palDataB          = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, 0x1B, 0);
        feat->unk_1E4     = palDataB;
        palBufB           = palDataB->buffer;
        feat->subPalette  = PaletteMgr_AllocPalette(g_PaletteManagers[DISPLAY_SUB], palBufA, 0, 0, 0xC);
        feat->mainPalette = PaletteMgr_AllocPalette(g_PaletteManagers[DISPLAY_MAIN], palBufB, 0, 0, 0xC);
    }

    func_ov006_020edc8c(feat);

    feat->packDataSubBG3[0]  = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, 0x1A, 0);
    feat->bgTilesSubBG3[0]   = ((BgResourceData*)feat->packDataSubBG3[0]->buffer)->payload;
    feat->packDataMainBG3[0] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, 0x22, 0);
    feat->bgTilesMainBG3[0]  = ((BgResourceData*)feat->packDataMainBG3[0]->buffer)->payload;

    func_0200d1d8(&feat->screenMapSubBG2, 1, 2, NULL, feat->bgTilesSubBG2, 3, 1);
    func_0200d1d8(&feat->screenMapSubBG3, 1, 3, NULL, feat->bgTilesSubBG3, 1, 1);
    func_0200d1d8(&feat->screenMapMainBG2, 0, 2, NULL, feat->bgTilesMainBG2, 3, 1);
    func_0200d1d8(&feat->screenMapMainBG3, 0, 3, NULL, feat->bgTilesMainBG3, 1, 1);
    func_0200d858(&feat->screenMapSubBG2, 0, 0, NULL);
    func_0200d858(&feat->screenMapSubBG3, 0, 0, NULL);
    func_0200d858(&feat->screenMapMainBG2, 0, 0, NULL);
    func_0200d858(&feat->screenMapMainBG3, 0, 0, NULL);

    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_SUB], feat->subPalette);
    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_MAIN], feat->mainPalette);

    feat->unk_1FE        = 0x82;
    feat->unk_238        = 0x12C;
    feat->mainBG2OffsetX = 0x300000;
    feat->mainBG3OffsetX = 0x300000;
    feat->mainBG3OffsetY = 0;
    feat->subBG3OffsetY  = 0x10000;
    feat->bgOffsetStep   = -0x5000;
    feat->unk_22C        = 0;
    feat->unk_22E        = 0;
    feat->unk_244        = 0;
    feat->unk_232        = 0;
    feat->unk_244        = 0;
    feat->unk_248        = 0;
    feat->animVariant    = 0;
    feat->animTimer      = 4;
    func_ov006_020eddc0(feat, 1, feat->animVariant);
    feat->unk_230 = 0;
    func_ov006_020ee8a0(feat, 1);
    BtlFeat_ForEachEnmSnapshot(0, func_ov006_020edd98, feat);
    BtlFeat_ForEachEnmSnapshot(1, func_ov006_020edd98, feat);
    SndMgr_StartPlayingSE(0x177);
    func_ov006_020edbbc(feat);
    return 0;
}

/// Mirror of `func_ov006_020eefc0` for the second half of the attack.
// Nonmatching: pure register allocation, as in `func_ov006_020eefc0`.
void func_ov006_020ef66c(s32 engine, BtlFeat22Target* target, BtlFeat22* feat) {
    s32 value  = BtlCutIn_GetSnapshotScreenX(engine, target);
    s32 offset = (-feat->mainBG2OffsetX >> 12) + 0x1B0;

    if (target->unk_80 == 0) {
        if (value < (s32)(u16)((s16)offset - target->unk_86)) {
            target->unk_80 = 1;
            BtlCutIn_SetSpecialKind(2);
            BtlActor_SetPendingCommand(target->unk_00, 6);
        }
    }
    if (target->unk_80 == 0) {
        return;
    }
    BtlCutIn_SetSnapshotScreenX(engine, target, (s16)((s16)offset - target->unk_86));
}

/// Advances the second attack phase's screen scroll.
s32 func_ov006_020ef6fc(BtlFeat22* feat) {
    feat->subBG3OffsetY += -0x266;
    feat->subBG2OffsetY = feat->subBG3OffsetY;

    feat->mainBG3OffsetY += 0x4CD;
    feat->mainBG2OffsetY = feat->mainBG3OffsetY;

    feat->animTimer--;
    if (feat->animTimer == 0) {
        feat->animTimer = 4;
        feat->animVariant++;
        feat->animVariant &= 3;
        func_ov006_020eddc0(feat, 1, feat->animVariant);
    }

    if (feat->mainBG2OffsetX < 0x138000) {
        feat->bgOffsetStep += 0x11F;
        if (feat->unk_22E == 0) {
            feat->unk_22E = 1;
            EasyFade_FadeBothDisplays(FADER_LINEAR, 0x10, 0x2000);
        }
    }

    BtlFeat_ForEachEnmSnapshot(0, func_ov006_020ef66c, feat);
    BtlFeat_ForEachEnmSnapshot(1, func_ov006_020ef66c, feat);

    feat->unk_1FE--;
    feat->unk_238 -= 0x14;
    feat->mainBG2OffsetX += feat->bgOffsetStep;
    feat->mainBG3OffsetX += feat->bgOffsetStep;

    if (feat->mainBG2OffsetX < 0x100000) {
        feat->mainBG2OffsetX = 0x100000;
        func_ov006_020edbbc(feat);
    }

    {
        s32 shrink = FX_Divide(feat->mainBG2OffsetY, 0x3000);

        BtlSprite_SetPosition(&feat->spriteMainLeft, (s16)(((feat->spriteMainLeftPosX - feat->mainBG2OffsetX) >> 12) + 0x300),
                              (s16)((feat->spriteMainLeftPosY - shrink) >> 12));
        BtlSprite_SetPosition(&feat->spriteMainRight,
                              (s16)(((feat->spriteMainRightPosX - feat->mainBG2OffsetX) >> 12) + 0x300),
                              (s16)((feat->spriteMainRightPosY - shrink) >> 12));
    }
    return 0;
}

/// Third screen-attack load: layer D of both engines plus the full display setup.
// Nonmatching: instruction-identical apart from register allocation in the
// pack-blit and BG2CNT setup sequences.
s32 func_ov006_020ef8bc(BtlFeat22* feat) {
    u8* buffer;

    {
        Data* data = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial2_Bito, 0xB, 0);

        DC_PurgeAll();
        buffer = data->buffer;
        func_0203ab7c(3, buffer + 4, func_02036974(), 0x6280);
        DatMgr_ReleaseData(data);
    }
    {
        Data* data = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial2_Bito, 0xC, 0);

        DC_PurgeAll();
        buffer = data->buffer;
        func_0203ab7c(3, buffer + 4, func_02036a0c(), 0x8000);
        DatMgr_ReleaseData(data);
    }
    {
        Data* data = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial2_Bito, 0xD, 0);

        DC_PurgeAll();
        buffer = data->buffer;
        func_0203ab7c(3, buffer + 4, G2_GetBG2CharPtr(), 0x6280);
        DatMgr_ReleaseData(data);
    }
    {
        Data* data = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial2_Bito, 0xE, 0);

        DC_PurgeAll();
        buffer = data->buffer;
        func_0203ab7c(3, buffer + 4, G2_GetBG3CharPtr(), 0x8000);
        DatMgr_ReleaseData(data);
    }

    g_DisplaySettings.controls[0].layers |= 2;
    g_DisplaySettings.controls[1].layers |= 2;

    Display_SetBGOffset(DISPLAY_MAIN, DISPLAY_BG1, 0, 0x8000);
    Display_SetBGOffset(DISPLAY_SUB, DISPLAY_BG1, 0, 0x8000);

    Display_InitSubBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 0, 5, 0, 0x14);
    Display_InitSubBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 2, 3, 1, 0x420C);
    Display_InitSubBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 4, 5, 1, 0x414);

    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 0, 1, 0, 0x4);
    Display_InitMainBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 2, 3, 1, 0x420C);
    Display_InitMainBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 4, 1, 1, 0x404);

    g_DisplaySettings.engineState[0].bgSettings[2].priority = 0;
    g_DisplaySettings.engineState[1].bgSettings[2].priority = 0;

    func_ov006_020edbec(feat);

    {
        Data* palDataA = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, 0x24, 0);
        u8*   palBufA;
        Data* palDataB;
        u8*   palBufB;

        feat->unk_1E8     = palDataA;
        palBufA           = palDataA->buffer;
        palDataB          = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, 0x2D, 0);
        feat->unk_1E4     = palDataB;
        palBufB           = palDataB->buffer;
        feat->subPalette  = PaletteMgr_AllocPalette(g_PaletteManagers[DISPLAY_SUB], palBufA, 0, 0, 0xC);
        feat->mainPalette = PaletteMgr_AllocPalette(g_PaletteManagers[DISPLAY_MAIN], palBufB, 0, 0, 0xC);
    }

    func_ov006_020edc8c(feat);

    feat->packDataSubBG3[0]  = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, 0x2B, 0);
    feat->bgTilesSubBG3[0]   = ((BgResourceData*)feat->packDataSubBG3[0]->buffer)->payload;
    feat->packDataSubBG3[1]  = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, 0x2C, 0);
    feat->bgTilesSubBG3[1]   = ((BgResourceData*)feat->packDataSubBG3[1]->buffer)->payload;
    feat->packDataMainBG3[0] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, 0x34, 0);
    feat->bgTilesMainBG3[0]  = ((BgResourceData*)feat->packDataMainBG3[0]->buffer)->payload;
    feat->packDataMainBG3[1] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlBgEff22_SCR, 0x35, 0);
    feat->bgTilesMainBG3[1]  = ((BgResourceData*)feat->packDataMainBG3[1]->buffer)->payload;

    func_0200d1d8(&feat->screenMapSubBG3, 1, 3, NULL, feat->bgTilesSubBG3, 2, 3);
    func_0200d1d8(&feat->screenMapMainBG3, 0, 3, NULL, feat->bgTilesMainBG3, 2, 3);

    feat->animVariant = 0;
    feat->animTimer   = 4;
    func_0200d858(&feat->screenMapSubBG3, 0, 1, NULL);
    func_0200d858(&feat->screenMapMainBG3, 0, 1, NULL);

    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_SUB], feat->subPalette);
    PaletteMgr_Flush(g_PaletteManagers[DISPLAY_MAIN], feat->mainPalette);

    feat->unk_1FE        = 0x82;
    feat->unk_238        = 0x12C;
    feat->mainBG2OffsetX = 0;
    feat->subBG2OffsetX  = 0;
    feat->mainBG3OffsetX = 0;
    feat->subBG3OffsetX  = 0;
    feat->subBG2OffsetY  = -0x228000;
    feat->subBG3OffsetY  = -0x328000;
    feat->mainBG2OffsetY = 0x138000;
    feat->mainBG3OffsetY = 0x238000;
    feat->bgOffsetStep   = 0x5000;
    feat->unk_22E        = 0;

    Display_Commit();
    feat->subBG3OffsetStep = 0;
    feat->unk_230          = 0;

    BtlFeat_SplashEnm_Spawn(5, 0x14, 0x179);
    BtlFeat_SplashBg_Spawn(0, 2, 2, 0x8C);
    BtlFeat_SplashBg_Spawn(1, 2, 2, 0x8C);
    func_ov006_020ee16c(feat, 2, 0, feat->mainBG2OffsetY > 0);
    func_ov006_020ee8a0(feat, 2);
    feat->unk_230 = 0;
    SndMgr_StartPlayingSE(0x178);
    func_ov006_020edbbc(feat);
    return 0;
}

/// Third attack phase: the scroll accelerates away from the camera.
s32 func_ov006_020eff08(BtlFeat22* feat) {
    feat->subBG2OffsetY += feat->subBG3OffsetStep;
    feat->subBG3OffsetY = feat->subBG2OffsetY - 0x100000;
    feat->subBG3OffsetStep += 0x333;
    feat->mainBG2OffsetY += feat->bgOffsetStep;
    feat->mainBG3OffsetY = feat->mainBG2OffsetY + 0x100000;
    feat->bgOffsetStep += -0x266;

    if (feat->unk_230 == 0 && feat->mainBG2OffsetY < 0x11E000) {
        feat->unk_230 = 1;
        func_ov006_020f0744(0x1E000, 0xF2000, -0x1800);
        func_ov006_020f0744(0x64000, 0x106000, -0x2000);
        func_ov006_020f0744(0xE2000, 0xF2000, 0x1800);
        func_ov006_020f0744(0x9C000, 0x106000, 0x2000);
    }

    if (feat->mainBG2OffsetY < 0x64000 && feat->unk_22E == 0) {
        feat->unk_22E = 1;
        EasyFade_FadeBothDisplays(FADER_LINEAR, 0x10, 0x1000);
    }

    feat->animTimer = 4;
    feat->animVariant++;
    feat->animVariant &= 1;

    if (feat->mainBG2OffsetY < 0) {
        func_ov006_020edbbc(feat);
    }

    BtlSprite_SetPosition(&feat->spriteMainLeft, (s16)((feat->spriteMainLeftPosX - feat->mainBG2OffsetX) >> 12),
                          (s16)(((feat->spriteMainLeftPosY - feat->mainBG2OffsetY) >> 12) + 0x100));
    BtlSprite_SetPosition(&feat->spriteMainRight, (s16)((feat->spriteMainRightPosX - feat->mainBG2OffsetX) >> 12),
                          (s16)(((feat->spriteMainRightPosY - feat->mainBG2OffsetY) >> 12) + 0x100));
    return 0;
}

s32 func_ov006_020f00b4(BtlFeat22* feat) {
    feat->unk_22C = 0xA;
    func_ov006_020edbbc(feat);
    return 2;
}

s32 func_ov006_020f00d0(BtlFeat22* feat) {
    feat->unk_22C = 0x1E;
    func_ov006_020edbbc(feat);
    return 2;
}

s32 func_ov006_020f00ec(BtlFeat22* feat) {
    if (feat->unk_22C != 0) {
        feat->unk_22C--;
    } else {
        func_ov006_020edbbc(feat);
    }
    return 0;
}

s32 func_ov006_020f0114(BtlFeat22* feat) {
    EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x800);
    func_ov006_020edbbc(feat);
    return 0;
}

s32 func_ov006_020f013c(TaskPool* pool, Task* task, void* args) {
    BtlFeat22* feat = task->data;

    MI_CpuSet(feat, 0, sizeof(BtlFeat22));
    data_ov006_020f1060[0] = 0;
    feat->unk_224          = BtlList_GetHead(&gBattle->enemiesMain);
    feat->unk_228          = BtlList_GetHead(&gBattle->enemiesSub);
    func_ov006_020edbe0(feat, data_ov006_020f0fa8, data_ov006_020f1020);
    return 1;
}

s32 func_ov006_020f01b8(TaskPool* pool, Task* task, void* args) {
    BtlFeat22* feat = task->data;
    s32        result;

    if (feat->stateCallbacks[feat->stateCounter] == NULL) {
        return 0;
    }
    do {
        result = feat->stateCallbacks[feat->stateCounter](feat);
    } while (result == 2);
    if (result == 1) {
        return 0;
    }

    BtlSprite_Update(&feat->spriteMainLeft);
    BtlSprite_Update(&feat->spriteMainRight);

    Display_SetBGOffset(feat->screenMapSubBG2.engineId, feat->screenMapSubBG2.bgLayer, feat->mainBG2OffsetX,
                        feat->mainBG2OffsetY);
    Display_SetBGOffset(feat->screenMapSubBG3.engineId, feat->screenMapSubBG3.bgLayer, feat->subBG2OffsetX,
                        feat->subBG2OffsetY);
    Display_SetBGOffset(feat->screenMapMainBG2.engineId, feat->screenMapMainBG2.bgLayer, feat->mainBG3OffsetX,
                        feat->mainBG3OffsetY);
    Display_SetBGOffset(feat->screenMapMainBG3.engineId, feat->screenMapMainBG3.bgLayer, feat->subBG3OffsetX,
                        feat->subBG3OffsetY);
    return 1;
}

s32 func_ov006_020f03c0(TaskPool* pool, Task* task, void* args) {
    BtlFeat22* feat = task->data;

    BtlSprite_SetSortKey(&feat->spriteMainLeft, 3);
    BtlSprite_Render(&feat->spriteMainLeft);
    BtlSprite_SetSortKey(&feat->spriteMainRight, 3);
    BtlSprite_Render(&feat->spriteMainRight);
    return 1;
}

s32 func_ov006_020f03f8(TaskPool* pool, Task* task, void* args) {
    BtlFeat22* feat = task->data;

    data_ov006_020f1060[0] = 1;
    func_ov006_020edcf0(feat);
    return 0;
}

s32 func_ov006_020f041c(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = data_ov006_020f0d24;

    return stages.iter[stage](pool, task, args);
}
