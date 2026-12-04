// These engine helpers retain address-based names in each ROM.
#ifdef REGION_JP
    #define func_0200d1d8 func_0200d174
    #define func_0200d858 func_0200d7f4
    #define func_0203aafc func_0203b460
#endif

#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Partner/Joshua.h"
#include "Engine/Color.h"
#include "Engine/Core/DMA.h"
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
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/ResourceMgr.h"
#include "Engine/Resources/ScreenMapper.h"
#include "Engine/Resources/TexVram.h"
#include "Save/Inventory.h"
#include "Save/Savefile.h"
#include "common_data.h"
#include <nitro/fx.h>
#include <nitro/g2.h>
#include <nitro/gx.h>
#include <nitro/mi.h>
#include <nitro/mi/cpumem.h>
#include <stddef.h>

/// Joshua's battle task (retail allocation: 0x150 bytes).
typedef struct BtlPlayer02 {
    /* 0x000 */ BattleActor  actor;
    /* 0x07C */ BattleSprite body;
    /* 0x0DC */ BattleSprite effect;
    /* 0x13C */ u16          action;
    /* 0x13E */ s16          unk_13E;
    /* 0x140 */ s16          timer140;
    /* 0x142 */ s16          timer142;
    /* 0x144 */ s16          timer144;
    /* 0x146 */ s16          effectTimer;
    /* 0x148 */ void (*step)(void*);
    /* 0x14C */ s16 phase;
    /* 0x14E */ s16 timer;
} BtlPlayer02;

/// A number card, its two visual layers, and its intrusive list node.
enum {
    NUMBER_CARD_SHOW_BACK        = 1 << 0,
    NUMBER_CARD_ANSWERED         = 1 << 1,
    NUMBER_CARD_ANSWER_ANIM_DONE = 1 << 2,
    NUMBER_CARD_CORRECT          = 1 << 3,
};

typedef struct BtlNumberCard {
    /* 0x00 */ u16            number;
    /* 0x02 */ u16            variant;
    /* 0x04 */ BattleSprite   face;
    /* 0x64 */ BattleSprite   back;
    /* 0xC4 */ s16            visible;
    /* 0xC6 */ s16            phase;
    /* 0xC8 */ s16            timer;
    /* 0xCA */ u16            flags;
    /* 0xCC */ s16            index;
    /* 0xCE */ s16            x;
    /* 0xD0 */ s16            y;
    /* 0xD2 */ u16            unk_D2;
    /* 0xD4 */ s32            z;
    /* 0xD8 */ s16            delay;
    /* 0xDA */ u16            unk_DA;
    /* 0xDC */ BattleListNode node;
} BtlNumberCard;

typedef struct BtlNumberCardMgr {
    /* 0x000 */ s16           index;
    /* 0x002 */ u16           unk_002;
    /* 0x004 */ BattleList    list;
    /* 0x00C */ BtlNumberCard cards[5];
} BtlNumberCardMgr; // Size: 0x494

typedef struct BtlCardNumberTask {
    /* 0x000 */ BattleSprite     sprite;
    /* 0x060 */ u32              unk_060;
    /* 0x064 */ BattleCmdDeck    effectCmd;
    /* 0x094 */ BtlNumberCardMgr manager;
} BtlCardNumberTask; // Size: 0x528

typedef char BtlNumberCardSizeCheck[sizeof(BtlNumberCard) == 0xE8 ? 1 : -1];
typedef char BtlNumberCardMgrSizeCheck[sizeof(BtlNumberCardMgr) == 0x494 ? 1 : -1];
typedef char BtlCardNumberTaskSizeCheck[sizeof(BtlCardNumberTask) == 0x528 ? 1 : -1];
typedef char BtlCardNumberTaskCmdCheck[offsetof(BtlCardNumberTask, effectCmd) == 0x64 ? 1 : -1];
typedef char BtlCardNumberTaskMgrCheck[offsetof(BtlCardNumberTask, manager) == 0x94 ? 1 : -1];
typedef char BtlNumberCardMgrListCheck[offsetof(BtlNumberCardMgr, list) == 4 ? 1 : -1];

/// One of the fifteen reusable objects in Joshua's third special attack.
typedef struct BtlFeat12Object {
    /* 0x00 */ s32          active;
    /* 0x04 */ BattleSprite sprite;
    /* 0x64 */ u16          animation;
    /* 0x66 */ u16          unk_66;
    /* 0x68 */ s32          x;
    /* 0x6C */ s32          y;
    /* 0x70 */ s32          scale;
    /* 0x74 */ s32          rotation;
    /* 0x78 */ s32          velocityX;
    /* 0x7C */ s32          velocityY;
    /* 0x80 */ s32          rotationSpeed;
    /* 0x84 */ s32          scaleSpeed;
} BtlFeat12Object;

typedef struct BtlFeat12 BtlFeat12;
/// One step of the state list; 2 runs the next step at once, 1 ends the task.
typedef s32 (*BtlFeat12State)(BtlFeat12*);

/// Joshua's third special attack: the falling objects plus four background layers on both screens.
struct BtlFeat12 {
    /* 0x000 */ BtlFeat12State*  states;
    /* 0x004 */ u32              unk_004;
    /* 0x008 */ BtlFeat12Object  objects[15];
    /* 0x800 */ u16              sequence;
    /* 0x802 */ u16              unk_802;
    /* 0x804 */ s32              spawned;
    /* 0x808 */ Data*            pack;
    /* 0x80C */ Data*            screenData[4];
    /* 0x81C */ BgResource*      chars[4];
    /* 0x82C */ ScreenMapEntry   screens[4];
    /* 0x8CC */ void*            tiles0[4];
    /* 0x8DC */ void*            tiles1[2];
    /* 0x8E4 */ void*            tiles2[1];
    /* 0x8E8 */ void*            tiles3[2];
    /* 0x8F0 */ PaletteResource* palettes[2];
    /* 0x8F8 */ u8               unk_8F8[0x12];
    /* 0x90A */ u16              unk_90A;
    /* 0x90C */ s16              stateIndex;
    /* 0x90E */ u16              unk_90E;
    /* 0x910 */ s32              unk_910;
    /* 0x914 */ s32              unk_914;
    /* 0x918 */ s32              unk_918;
    /* 0x91C */ s32              unk_91C;
    /* 0x920 */ s32              unk_920;
    /* 0x924 */ s32              unk_924;
    /* 0x928 */ s32              unk_928;
    /* 0x92C */ s32              unk_92C;
    /* 0x930 */ void*            unk_930;
    /* 0x934 */ void*            unk_934;
    /* 0x938 */ s16              unk_938;
    /* 0x93A */ s16              unk_93A;
    /* 0x93C */ u16              unk_93C;
    /* 0x93E */ u16              unk_93E;
    /* 0x940 */ u16              unk_940;
    /* 0x942 */ u8               unk_942[0x6];
    /* 0x948 */ s32              unk_948;
    /* 0x94C */ s32              unk_94C;
    /* 0x950 */ s32              unk_950;
    /* 0x954 */ u32              unk_954;
    /* 0x958 */ s16              timers[3];
    /* 0x95E */ u16              unk_95E;
}; // Size: 0x960

typedef char BtlPlayer02SizeCheck[sizeof(BtlPlayer02) == 0x150 ? 1 : -1];
typedef char BtlFeat12ObjectSizeCheck[sizeof(BtlFeat12Object) == 0x88 ? 1 : -1];
typedef char BtlFeat12SizeCheck[sizeof(BtlFeat12) == 0x960 ? 1 : -1];

typedef s32 (*BtlStateCallback)(void*);

struct BtlArmObstaclePattern {
    /* 0x0 */ u16 unk0; /* inferred */
    /* 0x2 */ u16 unk2; /* inferred */
    /* 0x4 */ u16 unk4; /* inferred */
    /* 0x6 */ u16 unk6; /* inferred */
    /* 0x8 */ u16 unk8; /* inferred */
    /* 0xA */ u16 unkA; /* inferred */
    /* 0xC */ u16 unkC; /* inferred */
}; /* size = 0xE */

struct BtlFeat11Pattern {
    /* 0x0 */ u16 unk0; /* inferred */
    /* 0x2 */ u16 unk2; /* inferred */
    /* 0x4 */ u16 unk4; /* inferred */
    /* 0x6 */ u16 unk6; /* inferred */
    /* 0x8 */ u16 unk8; /* inferred */
}; /* size = 0xA */
extern BinIdentifier Iden_BtlSpecialYoshua2a;
extern BinIdentifier Iden_BtlSpecialYoshua2b;
extern BinIdentifier Iden_BtlSpecialYoshua;
extern BinIdentifier Iden_BtlSpecialYoshua1;
extern BinIdentifier Iden_BtlSpecial2_Yoshua;
extern BinIdentifier Iden_BtlSpecial2;
extern s32           BtlActSp00_Released;
typedef struct BtlArmAngel {
    /* 0x00 */ BattleSprite sprites[4];
    /* 0x180 */ void*       unk_180;
    /* 0x184 */ s16         unk_184;
    /* 0x186 */ s16         unk_186;
    /* 0x188 */ s32         unk_188;
} BtlArmAngel; // Size: 0x18C

struct BtlArmElement;
typedef void (*BtlArmElementCallback)(struct BtlArmElement*);

typedef struct BtlArmElement {
    /* 0x00 */ BattleSprite           sprites[8];
    /* 0x300 */ BtlArmElementCallback unk_300;
    /* 0x304 */ s16                   unk_304;
    /* 0x306 */ s16                   unk_306;
    /* 0x308 */ s32                   unk_308;
    /* 0x30C */ s32                   unk_30C;
} BtlArmElement; // Size: 0x310

struct BtlArmLaser;
typedef void (*BtlArmLaserCallback)(struct BtlArmLaser*);

typedef struct BtlArmLaser {
    /* 0x00 */ BattleSprite        sprites[2];
    /* 0xC0 */ void*               unk_C0;
    /* 0xC4 */ s32                 unk_C4;
    /* 0xC8 */ s32                 unk_C8;
    /* 0xCC */ BtlArmLaserCallback unk_CC;
    /* 0xD0 */ s16                 unk_D0;
    /* 0xD2 */ s16                 unk_D2;
    /* 0xD4 */ s32                 unk_D4;
} BtlArmLaser; // Size: 0xD8

typedef struct BtlArmLockOn BtlArmLockOn;

/// One lock-on marker of Joshua's lock-on arm; it sits in one of the lock-on's two lists.
typedef struct BtlArmLockOnMarker {
    /* 0x00 */ BattleEnemyActor* target;
    /* 0x04 */ BattleSprite      sprite;
    /* 0x64 */ s16               unk_64;
    /* 0x66 */ u8                unk_66[0x2];
    /* 0x68 */ BattleListNode    node;
} BtlArmLockOnMarker; // Size: 0x74

struct BtlArmLockOn {
    /* 0x000 */ u16* command; // shared command consumed and cleared by this task
    /* 0x004 */ u8   unk_04[0x6];
    /* 0x00A */ s16  unk_0A;
    /* 0x00C */ void (*step)(BtlArmLockOn*);
    /* 0x010 */ s16                phase;
    /* 0x012 */ s16                timer;
    /* 0x014 */ BtlArmLockOnMarker markers[8];
    /* 0x3B4 */ BattleList         lists[2];
}; // Size: 0x3C4

struct BtlCmdNum;
typedef void (*BtlCmdNumCallback)(struct BtlCmdNum*);

typedef struct BtlCmdNum {
    /* 0x00 */ u16               unk_00;
    /* 0x02 */ u8                unk_02[0x2];
    /* 0x04 */ BattleSprite      sprite;
    /* 0x64 */ s32               unk_64;
    /* 0x68 */ s32               unk_68;
    /* 0x6C */ s32               unk_6C;
    /* 0x70 */ s32               unk_70;
    /* 0x74 */ BtlCmdNumCallback state;
    /* 0x78 */ s16               unk_78;
    /* 0x7A */ s16               unk_7A;
    /* 0x7C */ s32               unk_7C;
    /* 0x80 */ s32               unk_80;
    /* 0x84 */ s32               unk_84;
} BtlCmdNum; // Size: 0x88

/// Creation arguments of a BtlCmdNum: the number shown and its screen position.
typedef struct BtlCmdNumArgs {
    /* 0x0 */ u16 number;
    /* 0x4 */ s32 x;
    /* 0x8 */ s32 y;
} BtlCmdNumArgs;

typedef struct BtlFeat10 BtlFeat10;
/// One step of the state list; 2 runs the next step at once.
typedef s32 (*BtlFeat10State)(BtlFeat10*);

struct BtlFeat10 {
    /* 0x00 */ BtlFeat10State*  states;
    /* 0x04 */ u8               unk_04[0x4];
    /* 0x08 */ void*            unk_08;
    /* 0x0C */ Data*            unk_0C;
    /* 0x10 */ Data*            unk_10;
    /* 0x14 */ s32              unk_14;
    /* 0x18 */ s32              unk_18;
    /* 0x1C */ s32              unk_1C;
    /* 0x20 */ s32              unk_20;
    /* 0x24 */ PaletteResource* unk_24;
    /* 0x28 */ PaletteResource* unk_28;
    /* 0x2C */ s32              unk_2C;
    /* 0x30 */ void*            unk_30;
    /* 0x34 */ void*            unk_34;
    /* 0x38 */ u8               unk_38[0x82];
    /* 0xBA */ s16              unk_BA;
    /* 0xBC */ s16              unk_BC;
    /* 0xBE */ s16              unk_BE;
    /* 0xC0 */ s16              unk_C0;
    /* 0xC2 */ u8               unk_C2[0xE];
    /* 0xD0 */ s16              unk_D0;
    /* 0xD2 */ s16              unk_D2;
    /* 0xD4 */ s16              unk_D4;
    /* 0xD6 */ u8               unk_D6[0x2];
}; // Size: 0xD8

typedef struct BtlFeat10Aura BtlFeat10Aura;
/// One step of the aura's state list; returns 2 to run the next step at once, 1 to delete the task.
typedef s32 (*BtlFeat10AuraState)(BtlFeat10Aura*);

/// Creation arguments of the aura task, copied whole into it.
typedef struct BtlFeat10AuraArgs {
    /* 0x0 */ s32 engine; // screen the aura is drawn on; also picks the state list
    /* 0x4 */ u16 variant;
    /* 0x6 */ u16 unk_06;
} BtlFeat10AuraArgs; // Size: 0x8

struct BtlFeat10Aura {
    /* 0x000 */ BtlFeat10AuraArgs   args;
    /* 0x008 */ BtlFeat10AuraState* states;
    /* 0x00C */ s32                 unk_0C;
    /* 0x010 */ BattleSprite        sprite_10;
    /* 0x070 */ s32                 unk_70;
    /* 0x074 */ s32                 unk_74;
    /* 0x078 */ BattleSprite        sprite_78;
    /* 0x0D8 */ s32                 unk_D8;
    /* 0x0DC */ s32                 unk_DC;
    /* 0x0E0 */ BattleSprite        sprite_E0;
    /* 0x140 */ s32                 unk_140;
    /* 0x144 */ s32                 unk_144;
    /* 0x148 */ u8                  unk_148[0x8];
    /* 0x150 */ s32                 unk_150;
    /* 0x154 */ u8                  unk_154[0x2];
    /* 0x156 */ u16                 unk_156;
    /* 0x158 */ u16                 unk_158;
    /* 0x15A */ s16                 unk_15A;
    /* 0x15C */ s16                 unk_15C;
    /* 0x15E */ u8                  unk_15E[0xA];
    /* 0x168 */ s32                 unk_168;
    /* 0x16C */ s32                 unk_16C;
}; // Size: 0x170

typedef struct BtlFeat10Obj BtlFeat10Obj;
/// One step of the state list; 2 runs the next step at once.
typedef s32 (*BtlFeat10ObjState)(BtlFeat10Obj*);

typedef struct BtlFeat10ObjParams {
    /* 0x00 */ u8           unk_00[4];
    /* 0x04 */ s32          mode;
    /* 0x08 */ BattleSprite sprites[2];
    /* 0xC8 */ s32          x;
    /* 0xCC */ s32          y;
    /* 0xD0 */ s32          unk_D4;
    /* 0xD4 */ s32          unk_D8;
    /* 0xD8 */ s32          unk_DC;
    /* 0xDC */ u8           unk_E0[8];
    /* 0xE4 */ s32          shadowVisible;
    /* 0xE8 */ s32          flipped;
    /* 0xEC */ u16          variant;
    /* 0xEE */ u8           padding[2];
} BtlFeat10ObjParams; // Size: 0xF0

struct BtlFeat10Obj {
    /* 0x00 */ BtlFeat10ObjState* states;
    /* 0x04 */ BtlFeat10ObjParams params;
    /* 0xF4 */ u16                unk_F4;
    /* 0xF6 */ s16                unk_F6;
    /* 0xF8 */ u16                unk_F8;
    /* 0xFA */ u8                 unk_FA[0x6];
    /* 0x100 */ s32               unk_100;
    /* 0x104 */ s32               unk_104;
    /* 0x108 */ u8                unk_108[0x4];
    /* 0x10C */ s16               unk_10C;
    /* 0x10E */ s16               unk_10E;
    /* 0x110 */ s16               unk_110;
    /* 0x112 */ u8                unk_112[0x2];
}; // Size: 0x114

typedef struct BtlFeat11 BtlFeat11;
/// One step of the state list; 2 runs the next step at once.
typedef s32 (*BtlFeat11State)(BtlFeat11*);

struct BtlFeat11 {
    /* 0x00 */ BtlFeat11State*  states;
    /* 0x04 */ u8               unk_04[0xC];
    /* 0x10 */ Data*            unk_10;
    /* 0x14 */ Data*            unk_14;
    /* 0x18 */ BgResource*      unk_18;
    /* 0x1C */ BgResource*      unk_1C;
    /* 0x20 */ BgResource*      unk_20;
    /* 0x24 */ BgResource*      unk_24;
    /* 0x28 */ u8               unk_28[0x8];
    /* 0x30 */ BgResource*      unk_30;
    /* 0x34 */ BgResource*      unk_34;
    /* 0x38 */ BgResource*      unk_38;
    /* 0x3C */ BgResource*      unk_3C;
    /* 0x40 */ u8               unk_40[0xA0];
    /* 0xE0 */ PaletteResource* unk_E0;
    /* 0xE4 */ PaletteResource* unk_E4;
    /* 0xE8 */ s32              unk_E8;
    /* 0xEC */ s32              unk_EC;
    /* 0xF0 */ s32              unk_F0;
    /* 0xF4 */ s32              unk_F4;
    /* 0xF8 */ s32              unk_F8;
    /* 0xFC */ s32              unk_FC;
    /* 0x100 */ s32             unk_100;
    /* 0x104 */ u8              unk_104[0x2];
    /* 0x106 */ u16             unk_106;
    /* 0x108 */ s16             unk_108;
    /* 0x10A */ u8              unk_10A[0x2];
    /* 0x10C */ void*           unk_10C;
    /* 0x110 */ void*           unk_110;
    /* 0x114 */ u16             unk_114;
    /* 0x116 */ u16             unk_116;
    /* 0x118 */ u16             unk_118;
    /* 0x11A */ u16             unk_11A;
    /* 0x11C */ u8              unk_11C[0x18];
    /* 0x134 */ s16             unk_134;
    /* 0x136 */ s16             unk_136;
    /* 0x138 */ s16             unk_138;
    /* 0x13A */ u8              unk_13A[0x2];
}; // Size: 0x13C

typedef struct BtlFeat11Meteo BtlFeat11Meteo;
/// One step of the state list; 2 runs the next step at once.
typedef s32 (*BtlFeat11MeteoState)(BtlFeat11Meteo*);

typedef struct BtlFeat11MeteoParams {
    /* 0x00 */ s32          engine;
    /* 0x04 */ BattleSprite sprites[2];
    /* 0xC4 */ s32          x;
    /* 0xC8 */ s32          y;
    /* 0xCC */ u8           unk_D0[8];
    /* 0xD4 */ s32          unk_D8;
    /* 0xD8 */ s32          flipped;
    /* 0xDC */ u16          variant;
    /* 0xDE */ u8           padding[2];
} BtlFeat11MeteoParams; // Size: 0xE0

struct BtlFeat11Meteo {
    /* 0x00 */ BtlFeat11MeteoState* states;
    /* 0x04 */ BtlFeat11MeteoParams params;
    /* 0xE4 */ u16                  unk_E4;
    /* 0xE6 */ s16                  unk_E6;
    /* 0xE8 */ u16                  unk_E8;
    /* 0xEA */ u8                   unk_EA[0x6];
    /* 0xF0 */ s32                  unk_F0;
    /* 0xF4 */ s32                  unk_F4;
    /* 0xF8 */ u8                   unk_F8[0x4];
    /* 0xFC */ s16                  unk_FC;
    /* 0xFE */ s16                  unk_FE;
    /* 0x100 */ s16                 unk_100;
    /* 0x102 */ u8                  unk_102[0x2];
}; // Size: 0x104

typedef char BtlFeat10ObjParamsSizeCheck[sizeof(BtlFeat10ObjParams) == 0xF0 ? 1 : -1];
typedef char BtlFeat10ObjParamsOffsetCheck[offsetof(BtlFeat10Obj, params) == 4 ? 1 : -1];
typedef char BtlFeat10ObjSizeCheck[sizeof(BtlFeat10Obj) == 0x114 ? 1 : -1];
typedef char BtlFeat11MeteoParamsSizeCheck[sizeof(BtlFeat11MeteoParams) == 0xE0 ? 1 : -1];
typedef char BtlFeat11MeteoParamsOffsetCheck[offsetof(BtlFeat11Meteo, params) == 4 ? 1 : -1];
typedef char BtlFeat11MeteoSizeCheck[sizeof(BtlFeat11Meteo) == 0x104 ? 1 : -1];

typedef struct BtlArmObstacleArgs {
    s32               engine;
    u16               variant;
    s16               attackParam;
    BattleEnemyActor* owner;
    struct {
        fx32 x;
        fx32 y;
    } position;
    s32 delay;
} BtlArmObstacleArgs;

typedef struct BtlArmObs {
    /* 0x00 */ BattleSprite       sprites[3];
    /* 0x120 */ BattleActor       actor;
    /* 0x19C */ BattleEnemyActor* owner;
    /* 0x1A0 */ u16               unk_1A0;
    /* 0x1A2 */ u16               unk_1A2;
    /* 0x1A4 */ s16               unk_1A4;
    /* 0x1A6 */ u8                unk_1A6[0x2];
    /* 0x1A8 */ void*             unk_1A8;
    /* 0x1AC */ s16               unk_1AC;
    /* 0x1AE */ s16               unk_1AE;
    /* 0x1B0 */ s32               unk_1B0;
    /* 0x1B4 */ s32               unk_1B4;
    /* 0x1B8 */ s32               unk_1B8;
#ifdef REGION_USA
    /* 0x1BC */ s32 facingAtSpawn;
#endif
    s32 active;
} BtlArmObs; // Size: 0x1C4 in USA, 0x1C0 in JP

#ifdef REGION_USA
typedef char BtlArmObsSizeCheck[sizeof(BtlArmObs) == 0x1C4 ? 1 : -1];
#else
typedef char BtlArmObsSizeCheck[sizeof(BtlArmObs) == 0x1C0 ? 1 : -1];
#endif

s32 OS_WaitForever();
s32 SndMgr_StartPlayingSE(s32);

void BtlObsMgr_InitActor(void*, u16);
void BtlObsMgr_PlaySe(s32, s32, s32);
u16  BtlCmdQueue_Pop(void);
u16  BtlCmdQueue_TakeDirection(void);
s32  BtlCmdQueue_IsPartnerJumping(void);
void BtlCmdQueue_SetPartnerReady(s32);
void BtlCmdQueue_SetPartnerJumping(s32);
s32  BtlCmdDeck_AddProgress(s32, s32);
void BtlCmdDeck_Init(BattleCmdDeck*, u8, void*);
void BtlCmdDeck_Save(BattleCmdDeck*);
void BtlCmdDeck_DealBoard(s32);
void BtlCmdDeck_Disable(void);
void BtlPlayerUtil_UpdateRegen(s32, void*);
void BtlPlayerUtil_UpdateAuraInvincibility(s32);
u16  BtlPlayerUtil_UpdateIdlePose(void*, s32, s32);
void BtlPlayerUtil_WarpCharacter(s32, s32, s32, s32);
BOOL BtlMgr_IsStageFrozen(u16);
s32  BtlMgr_GetAttack(s32);
s32  BtlMgr_GetDefense(s32);
void BtlEff_Splash_Spawn(s32, s32, s32, s32, s16, s32);
s32  BtlAbility_IsActive(s32);
s32  BtlAbility_IsActiveForPartner(s32);
s32  BtlAbility_GetValue(s32);
s32  BtlAbility_GetPartnerValue(s32);
void BtlFeat_SplashEnm_Spawn(u16, u16, s32);
void BtlFeat_SplashBg_Spawn(s32, u16, u16, u16);
void BtlEnmAi_FacePartner(void*);
s32  BtlEnmAi_FindSubSpotFromHome(void*, void*);

s16            func_ov005_020e7360(u16 arg0);
s32            func_ov005_020e73a4(u16 arg0, BtlNumberCardMgr* arg1);
s32            func_ov005_020e73f0(void);
BtlNumberCard* func_ov005_020e74c4(BtlNumberCardMgr* arg0, s16 arg1);
void           func_ov005_020e758c(BtlPlayer02* arg0);
void           func_ov005_020e75b8(void* arg0, s32 arg1);
void           func_ov005_020e7634(void* arg0, s32 arg1);
void           func_ov005_020e7700(void* arg0, s32 arg1);
void           func_ov005_020e78dc(void* arg0, u32 arg1);
void           func_ov005_020e7af0(void* arg0, s32 arg1);
void           func_ov005_020e7b58(void* arg0);
void           func_ov005_020e7bb8(void* arg0);
void           func_ov005_020e7d48(void* arg0);
void           func_ov005_020e8078(void* arg0);
void           func_ov005_020e81e8(void* arg0);
void           func_ov005_020e8288(void* arg0);
void           func_ov005_020e83c0(void* arg0);
void           func_ov005_020e84dc(void* arg0);
void           func_ov005_020e8584(void* arg0);
void           func_ov005_020e8630(void* arg0);
void           func_ov005_020e86c4(void* arg0);
void           func_ov005_020e8778(void* arg0);
void           func_ov005_020e882c(void* arg0);
void           func_ov005_020e88b8(void* arg0);
void           func_ov005_020e8998(void* arg0);
void           func_ov005_020e8a94(void* arg0);
void           func_ov005_020e8ae8(void* arg0);
s32            func_ov005_020e8b3c(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020e8d00(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020e8eb8(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020e8ee0(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020e8f00(TaskPool* pool, Task* task, void* args, s32 stage);
s32            func_ov005_020e8f68(BattleEnemyActor* target, BattleList* list, s32 maxLocks);
void*          func_ov005_020e8fb8(BtlArmLockOn* lockOn);
void           func_ov005_020e9088(BtlArmLockOnMarker* marker);
void           func_ov005_020e90dc(BtlArmLockOn* lockOn);
void           func_ov005_020e9204(BtlArmLockOn* lockOn);
s32            func_ov005_020e925c(BtlArmLockOn* lockOn);
u16            func_ov005_020e92a8(BtlArmLockOnMarker* marker);
void           func_ov005_020e933c(BtlArmLockOnMarker* marker, s16 arg1);
void           func_ov005_020e951c(BtlArmLockOn* lockOn);
void           func_ov005_020e9560(BtlArmLockOn* arg0);
void           func_ov005_020e95e0(BtlArmLockOn* arg0);
void           func_ov005_020e969c(BtlArmLockOn* lockOn);
void           func_ov005_020e9728(BtlArmLockOn* lockOn);
void           func_ov005_020e9750(BtlArmLockOn* arg0);
void           func_ov005_020e9820(BtlArmLockOn* arg0);
void           func_ov005_020e9934(BtlArmLockOn* arg0);
void           func_ov005_020e997c(BtlArmLockOn* arg0);
void           func_ov005_020e9a18(BtlArmLockOn* arg0);
s32            func_ov005_020e9aec(TaskPool* pool, Task* task, void* args);
s32            func_ov005_020e9b4c(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020e9b78(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020e9bbc(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020e9bd0(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
void           func_ov005_020e9c38(BtlArmObs* arg0, void (*arg1)(BtlArmObs*));
void           func_ov005_020e9c50(s32 attackId, void* arg1);
void           func_ov005_020e9d28(BtlArmObs* arg0);
void           func_ov005_020e9db0(BtlArmObs* arg0);
void           func_ov005_020e9e58(BtlArmObs* arg0);
s32            func_ov005_020e9ed8(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020ea078(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020ea0fc(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020ea194(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020ea1bc(TaskPool*, Task*, void*, s32);
void           func_ov005_020ea204(BattleEnemyActor* enemy, u32 arg1, u32 arg2, s16 arg3);
void           func_ov005_020ea33c(void);
void           func_ov005_020ea3fc(BtlArmLaser* arg0);
s32            func_ov005_020ea460(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020ea548(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020ea59c(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020ea628(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020ea648(TaskPool*, Task*, void*, s32);
void           func_ov005_020ea690(void* arg0);
void           func_ov005_020ea6d0(BtlArmAngel* arg0, s32 arg1, s32 arg2);
void           func_ov005_020ea774(BtlArmAngel* arg0);
s32            func_ov005_020ea82c(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020ea8b4(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020ea918(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020ea948(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020ea978(TaskPool*, Task*, void*, s32);
void           func_ov005_020ea9c0(void);
void           func_ov005_020eaa00(BtlArmElement* arg0, s32 arg1, s32 arg2);
void           func_ov005_020eaa84(BtlArmElement* arg0);
s32            func_ov005_020eab50(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020eac54(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020eacb8(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020eace4(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020ead10(TaskPool*, Task*, void*, s32);
void           func_ov005_020ead58(void);
void           func_ov005_020ead98(BtlCmdNum* arg0, BtlCmdNumCallback arg1);
void           func_ov005_020eadac(BattleSprite* arg0, u16 arg1);
void           func_ov005_020eae58(BtlNumberCard* card, u32 arg1);
s32            func_ov005_020eaecc(void);
s32            func_ov005_020eaf04(void);
void           func_ov005_020eaf54(BtlCmdNum* arg0);
void           func_ov005_020eb018(BtlCmdNum* arg0);
void           func_ov005_020eb0b4(BtlCmdNum* arg0);
s32            func_ov005_020eb128(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020eb1a4(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020eb1f0(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020eb23c(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020eb254(TaskPool*, Task*, void*, s32);
void           func_ov005_020eb2ec(BattleSprite* arg0, s32 arg1, s32 arg2);
void           func_ov005_020eb3b0(BtlNumberCardMgr* arg0, s16 arg1, s16 arg2, s16 arg3);
void           func_ov005_020eb4a4(BtlNumberCard* arg0);
void           func_ov005_020eb5d0(BtlNumberCard* arg0);
void           func_ov005_020eb6a8(BtlNumberCardMgr* arg0);
void           func_ov005_020eb6fc(BtlNumberCardMgr* arg0);
void           func_ov005_020eb798(BtlNumberCardMgr* arg0);
void           func_ov005_020eb7d0(BtlCardNumberTask* arg0);
s32            func_ov005_020eb818(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020eb8fc(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020eb928(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020eb954(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020eb97c(TaskPool* pool, Task* task, void* args, s32 stage);
void           func_ov005_020eb9e4(BtlFeat10* arg0);
void           func_ov005_020eba08(BtlFeat10* arg0, BtlFeat10State* states, void*);
s32            func_ov005_020eba14(BtlFeat10* arg0);
s32            func_ov005_020eba58(BtlFeat10* arg0);
s32            func_ov005_020ebbbc(BtlFeat10* arg0);
s32            func_ov005_020ebbe8(BtlFeat10* arg0);
s32            func_ov005_020ebc00(BtlFeat10* arg0);
s32            func_ov005_020ebc18(BtlFeat10* arg0);
s32            func_ov005_020ebc30(BtlFeat10* arg0);
s32            func_ov005_020ebc54(BtlFeat10* arg0);
void           func_ov005_020ebc7c(BtlFeat10* arg0);
s32            func_ov005_020ebf4c(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020ec044(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020ec128(TaskPool* pool, Task* task, void* args);
void           func_ov005_020ec130(BtlFeat10* arg0);
s32            func_ov005_020ec1b4(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020ec1c8(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
void           func_ov005_020ec210(BtlFeat10Aura* arg0);
void           func_ov005_020ec22c(BtlFeat10Aura* arg0, BtlFeat10AuraState* states);
s32            func_ov005_020ec234(BtlFeat10Aura* arg0);
s32            func_ov005_020ec23c(BtlFeat10Aura* arg0);
s32            func_ov005_020ec35c(BtlFeat10Aura* arg0);
s32            func_ov005_020ec470(BtlFeat10Aura* arg0);
s32            func_ov005_020ec4a4(BtlFeat10Aura* arg0);
s32            func_ov005_020ec4d8(BtlFeat10Aura* arg0);
s32            func_ov005_020ec50c(BtlFeat10Aura* arg0);
s32            func_ov005_020ec534(BtlFeat10Aura* arg0);
s32            func_ov005_020ec55c(BtlFeat10Aura* arg0);
s32            func_ov005_020ec584(BtlFeat10Aura* arg0);
s32            func_ov005_020ec5b0(BtlFeat10Aura* arg0);
s32            func_ov005_020ec5dc(BtlFeat10Aura* arg0);
s32            func_ov005_020ec608(BtlFeat10Aura* arg0);
s32            func_ov005_020ec698(BtlFeat10Aura* arg0);
s32            func_ov005_020ec6e4(TaskPool* pool, Task* task, void* args);
s32            func_ov005_020ec780(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020ec848(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020ec90c(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020ec934(TaskPool*, Task*, void*, s32);
void           func_ov005_020ec97c(TaskPool* arg0, s32 arg1, s16 arg2);
void           func_ov005_020ec9b0(BtlFeat10Obj* feat);
void           func_ov005_020ec9d4(BtlFeat10Obj* arg0, BtlFeat10ObjState* states);
void           func_ov005_020ec9dc(BtlFeat10Obj* feat);
s32            func_ov005_020eca84(BtlFeat10Obj* arg0);
s32            func_ov005_020eca8c(BtlFeat10Obj* arg0);
s32            func_ov005_020ecab4(BtlFeat10Obj* arg0);
void           func_ov005_020ecae0(BtlFeat10Obj* feat);
s32            func_ov005_020ecb54(BtlFeat10Obj* arg0);
s32            func_ov005_020ecb88(BtlFeat10Obj* arg0);
s32            func_ov005_020ecda8(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020ecee4(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020ecfa4(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020ed078(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020ed098(TaskPool*, Task*, void*, s32);
void           func_ov005_020ed0e0(u16 arg0, s32 arg1, s32 arg2);
void           func_ov005_020ed134(BtlFeat11* feat);
void           func_ov005_020ed158(BtlFeat11* arg0, BtlFeat11State* states);
void           func_ov005_020ed160(BtlFeat11* arg0);
s32            func_ov005_020ed234(BtlFeat11* arg0);
s32            func_ov005_020ed23c(BtlFeat11* arg0);
s32            func_ov005_020ed524(BtlFeat11* arg0);
s32            func_ov005_020ed7ac(BtlFeat11* arg0);
s32            func_ov005_020edb7c(BtlFeat11* arg0);
s32            func_ov005_020edcbc(BtlFeat11* arg0);
s32            func_ov005_020edcd8(BtlFeat11* arg0);
s32            func_ov005_020edcf4(BtlFeat11* arg0);
void           func_ov005_020edd1c(BtlFeat11* arg0);
s32            func_ov005_020edd88(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020edd9c(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020ee020(TaskPool* pool, Task* task, void* args);
s32            func_ov005_020ee028(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020ee03c(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);
void           func_ov005_020ee084(BtlFeat11Meteo* feat);
void           func_ov005_020ee0a8(BtlFeat11Meteo* arg0, BtlFeat11MeteoState* states);
s32            func_ov005_020ee0b0(BtlFeat11Meteo* arg0);
s32            func_ov005_020ee0b8(BtlFeat11Meteo* arg0);
s32            func_ov005_020ee0e0(BtlFeat11Meteo* arg0);
s32            func_ov005_020ee10c(BtlFeat11Meteo* arg0);
s32            func_ov005_020ee144(BtlFeat11Meteo* arg0);
s32            func_ov005_020ee1c8(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020ee2d4(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020ee37c(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020ee3d4(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020ee3ec(TaskPool*, Task*, void*, s32);
void           func_ov005_020ee434(s32 arg0, s32 arg1);
void           func_ov005_020ee484(BtlFeat12* feat);
void           func_ov005_020ee4a8(BtlFeat12* feat, BtlFeat12State* states);
s32            func_ov005_020ee4b0(BtlFeat12* feat);
s32            func_ov005_020ee4b8(BtlFeat12* feat);
s32            func_ov005_020ee798(BtlFeat12* feat);
s32            func_ov005_020ee848(BtlFeat12* feat);
void           func_ov005_020eea28(BtlFeat12* feat, u16 arg1);
s32            func_ov005_020eeb4c(BtlFeat12* feat);
s32            func_ov005_020eef64(BtlFeat12* feat);
void           func_ov005_020ef05c(BtlFeat12* self, u16 elapsed);
s32            func_ov005_020ef28c(BtlFeat12* feat);
s32            func_ov005_020ef6c0(BtlFeat12* feat);
void           func_ov005_020ef8c4(BtlFeat12* feat);
s32            func_ov005_020efa6c(BtlFeat12* feat);
s32            func_ov005_020efa88(BtlFeat12* feat);
s32            func_ov005_020efaa4(BtlFeat12* feat);
s32            func_ov005_020efacc(BtlFeat12* feat);
void           func_ov005_020efaf4(void);
void           func_ov005_020efb0c(BtlFeat12* feat);
s32            func_ov005_020efb98(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020efbac(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020eff7c(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020f0074(TaskPool* arg0, Task* arg1, void* arg2);
s32            func_ov005_020f0088(TaskPool* arg0, Task* arg1, void* arg2, s32 arg3);

extern u32                 data_ov005_020f0c20[1];
extern u32                 data_ov005_020f0c24[1];
extern u32                 data_ov005_020f0c28[6];
extern char                data_ov005_020f0820[16];
extern char                data_ov005_020f0830[20];
extern u8                  data_ov005_020f0844[3];
extern u8                  data_ov005_020f0847[13];
extern char                data_ov005_020f0854[20];
extern char                data_ov005_020f0868[20];
extern char                data_ov005_020f087c[20];
extern char                data_ov005_020f0890[16];
extern char                data_ov005_020f08a0[16];
extern char                data_ov005_020f08b0[16];
extern BtlFeat10State      data_ov005_020f08c0[10];
extern char                data_ov005_020f08e8[12];
extern char                data_ov005_020f08f4[20];
extern BtlFeat10AuraState  data_ov005_020f0908[9];
extern BtlFeat10AuraState  data_ov005_020f092c[9];
extern BtlFeat10AuraState  data_ov005_020f0950[9];
extern BtlFeat10AuraState  data_ov005_020f0974[9];
extern BtlFeat10AuraState  data_ov005_020f0998[9];
extern BtlFeat10AuraState  data_ov005_020f09bc[9];
extern char                data_ov005_020f09e0[20];
extern BtlFeat10ObjState   data_ov005_020f09f4[5];
extern char                data_ov005_020f0a08[16];
extern BtlFeat11State      data_ov005_020f0a18[9];
extern BtlFeat11MeteoState data_ov005_020f0a3c[5];
extern char                data_ov005_020f0a50[20];
extern char                data_ov005_020f0a64[16];
extern BtlFeat12State      data_ov005_020f0a74[8];
extern BtlFeat12State      data_ov005_020f0a94[5];
extern s32                 data_ov005_020f0aa8[94];

extern const s16              data_ov005_020f00d0[4][10];
extern const TaskHandle       data_ov005_020f0120;
extern const TaskStages       data_ov005_020f012c;
extern const BattleSpriteAnim data_ov005_020f013c[32];
extern const TaskHandle       data_ov005_020f023c;
extern const TaskStages       data_ov005_020f0248;
extern const u16              data_ov005_020f0258[2];
extern const u16              data_ov005_020f025c[2];
extern const u16              data_ov005_020f0260[2];
extern const u16              data_ov005_020f0264[2];
extern const u16              data_ov005_020f0268[2];
extern const TaskHandle       data_ov005_020f026c;

extern const TaskStages                   data_ov005_020f0278;
extern const struct BtlArmObstaclePattern data_ov005_020f0288[10];
extern const TaskHandle                   data_ov005_020f0314;
extern const TaskStages                   data_ov005_020f0320;
extern const BattleSpriteAnim             data_ov005_020f0330[2];
extern const TaskHandle                   data_ov005_020f0340;
extern const TaskStages                   data_ov005_020f034c;
extern const TaskHandle                   data_ov005_020f035c;
extern const TaskStages                   data_ov005_020f0368;
extern const TaskHandle                   data_ov005_020f0378;
extern const TaskStages                   data_ov005_020f0384;
extern const TaskHandle                   data_ov005_020f0394;
extern const TaskStages                   data_ov005_020f03a0;
extern const BattleSpriteAnim             data_ov005_020f03b0[56];
// Retail's additional labels identify entries/components of this one table.
#define data_ov005_020f03b6 (&data_ov005_020f03b0[0].animIndex)
#define data_ov005_020f03b4 (&data_ov005_020f03b0[0].cellDataIndex)
#define data_ov005_020f03b2 (&data_ov005_020f03b0[0].animDataIndex)
#define data_ov005_020f0498 (&data_ov005_020f03b0[29])
#define data_ov005_020f0524 (&data_ov005_020f03b0[46].cellDataIndex)

extern const TaskHandle              Tsk_BtlFeat10;
extern const TaskStages              data_ov005_020f057c;
extern const u32                     data_ov005_020f058c[38];
extern const TaskHandle              data_ov005_020f0624;
extern const TaskStages              data_ov005_020f0630;
extern const BattleSpriteAnim        data_ov005_020f0640[3];
extern BtlFeat10AuraState* const     data_ov005_020f0658[6];
extern const BattleSpriteAnim        data_ov005_020f0670[3];
extern const TaskHandle              data_ov005_020f0688;
extern const TaskStages              data_ov005_020f0694;
extern const struct BtlFeat11Pattern data_ov005_020f06a4[10];
extern const TaskHandle              Tsk_BtlFeat11;
extern const TaskStages              data_ov005_020f0714;
extern const u32                     data_ov005_020f0724[9];
extern const TaskHandle              data_ov005_020f0748;
extern const TaskStages              data_ov005_020f0754;
extern const TaskHandle              Tsk_BtlFeat12;
extern const u16                     data_ov005_020f0770[6];
extern const TaskStages              data_ov005_020f077c;
extern const u32                     data_ov005_020f078c[5];
extern const u32                     data_ov005_020f07a0[1];
extern const BattleSpriteAnim        data_ov005_020f07a4[6];
extern const BattleSpriteAnim        data_ov005_020f07d4[6];

u32 data_ov005_020f0c20[1];

u32 data_ov005_020f0c24[1];

u32 data_ov005_020f0c28[6];

char data_ov005_020f0820[16] = "Tsk_BtlPlayer02";

char data_ov005_020f0830[20] = "Tsk_BtlArm_LockOn";

u8 data_ov005_020f0844[3] = {
    0x54,
    0x73,
    0x6B,
};

u8 data_ov005_020f0847[13] = {
    0x5F, 0x42, 0x74, 0x6C, 0x41, 0x72, 0x6D, 0x5F, 0x4F, 0x62, 0x73, 0x00, 0x00,
};

char data_ov005_020f0854[20] = "Tsk_BtlArm_Laser";

char data_ov005_020f0868[20] = "Tsk_BtlArm_Angel";

char data_ov005_020f087c[20] = "Tsk_BtlArm_Element";

char data_ov005_020f0890[16] = "Tsk_BtlCmd_Num";

char data_ov005_020f08a0[16] = "Tsk_BtlCard_Num";

char data_ov005_020f08b0[16] = "Tsk_BtlFeat10";

BtlFeat10State data_ov005_020f08c0[10] = {
    func_ov005_020eba14, func_ov005_020eba58, func_ov005_020ebbe8, func_ov005_020ebc30, func_ov005_020ebc00,
    func_ov005_020ebc30, func_ov005_020ebc54, func_ov005_020ebc18, func_ov005_020ebc30, func_ov005_020ebbbc,
};

char data_ov005_020f08e8[12] = "prcset_Main";

char data_ov005_020f08f4[20] = "Tsk_BtlFeat10_Aura";

BtlFeat10AuraState data_ov005_020f0908[9] = {
    func_ov005_020ec23c, func_ov005_020ec698, func_ov005_020ec4a4, func_ov005_020ec608, func_ov005_020ec534,
    func_ov005_020ec608, func_ov005_020ec5b0, func_ov005_020ec608, func_ov005_020ec234,
};

BtlFeat10AuraState data_ov005_020f092c[9] = {
    func_ov005_020ec35c, func_ov005_020ec698, func_ov005_020ec4a4, func_ov005_020ec608, func_ov005_020ec534,
    func_ov005_020ec608, func_ov005_020ec5b0, func_ov005_020ec608, func_ov005_020ec234,
};

BtlFeat10AuraState data_ov005_020f0950[9] = {
    func_ov005_020ec23c, func_ov005_020ec698, func_ov005_020ec4d8, func_ov005_020ec608, func_ov005_020ec55c,
    func_ov005_020ec608, func_ov005_020ec5dc, func_ov005_020ec608, func_ov005_020ec234,
};

BtlFeat10AuraState data_ov005_020f0974[9] = {
    func_ov005_020ec23c, func_ov005_020ec698, func_ov005_020ec470, func_ov005_020ec608, func_ov005_020ec50c,
    func_ov005_020ec608, func_ov005_020ec584, func_ov005_020ec608, func_ov005_020ec234,
};

BtlFeat10AuraState data_ov005_020f0998[9] = {
    func_ov005_020ec35c, func_ov005_020ec698, func_ov005_020ec470, func_ov005_020ec608, func_ov005_020ec50c,
    func_ov005_020ec608, func_ov005_020ec584, func_ov005_020ec608, func_ov005_020ec234,
};

BtlFeat10AuraState data_ov005_020f09bc[9] = {
    func_ov005_020ec35c, func_ov005_020ec698, func_ov005_020ec4d8, func_ov005_020ec608, func_ov005_020ec55c,
    func_ov005_020ec608, func_ov005_020ec5dc, func_ov005_020ec608, func_ov005_020ec234,
};

char data_ov005_020f09e0[20] = "Tsk_BtlFeat10_Obj";

BtlFeat10ObjState data_ov005_020f09f4[5] = {
    func_ov005_020eca8c, func_ov005_020ecab4, func_ov005_020ecb54, func_ov005_020ecb88, func_ov005_020eca84,
};

char data_ov005_020f0a08[16] = "Tsk_BtlFeat11";

BtlFeat11State data_ov005_020f0a18[9] = {
    func_ov005_020ed524, func_ov005_020ed7ac, func_ov005_020edb7c, func_ov005_020edcbc, func_ov005_020edcf4,
    func_ov005_020edcd8, func_ov005_020edcf4, func_ov005_020ed23c, func_ov005_020ed234,
};

BtlFeat11MeteoState data_ov005_020f0a3c[5] = {
    func_ov005_020ee0b8, func_ov005_020ee0e0, func_ov005_020ee10c, func_ov005_020ee144, func_ov005_020ee0b0,
};

char data_ov005_020f0a50[20] = "Tsk_BtlFeat11_Meteo";

char data_ov005_020f0a64[16] = "Tsk_BtlFeat12";

BtlFeat12State data_ov005_020f0a74[8] = {
    func_ov005_020ee848, func_ov005_020eeb4c, func_ov005_020efacc, func_ov005_020eef64,
    func_ov005_020ee798, func_ov005_020ef28c, func_ov005_020efacc, func_ov005_020ef6c0,
};

BtlFeat12State data_ov005_020f0a94[5] = {
    func_ov005_020efa88, func_ov005_020efaa4, func_ov005_020efa6c, func_ov005_020ee4b8, func_ov005_020ee4b0,
};

s32 data_ov005_020f0aa8[94] = {
    0xFFFFF800, 0xFFFFD000, 0x00000000, 0x00000029, 0xFFFFF000, 0x00000800, 0x00000003, 0x00000052, 0x00000B33, 0x00001000,
    0x00000001, 0x00000052, 0x00002000, 0xFFFFF333, 0x00000002, 0x00000052, 0x00001000, 0xFFFFF800, 0x00000000, 0x00000052,
    0xFFFFF800, 0x00002000, 0x00000000, 0x00000052, 0x00000CCD, 0xFFFFD000, 0x00000004, 0x00000052, 0xFFFFE000, 0xFFFFF000,
    0x00000004, 0x00000029, 0x00001333, 0x00000CCD, 0x00000002, 0x00000052, 0x00003000, 0xFFFFE800, 0x00000000, 0x00000052,
    0xFFFFE800, 0xFFFFF000, 0x00000005, 0x00000052, 0x00000800, 0x00001800, 0x00000002, 0x00000052, 0x0000199A, 0xFFFFF000,
    0x00000000, 0x00000029, 0xFFFFF4CD, 0xFFFFE000, 0x00000004, 0x00000052, 0x00000800, 0x00001800, 0x00000005, 0x00000052,
    0x00001000, 0xFFFFFCCD, 0x00000000, 0x00000052, 0xFFFFDB33, 0xFFFFF000, 0x00000004, 0x00000052, 0xFFFFF000, 0xFFFFF4CD,
    0x00000002, 0x00000029, 0x00003333, 0x00000CCD, 0x00000005, 0x00000052, 0x00002800, 0xFFFFF000, 0x00000000, 0x00000029,
    0xFFFFE000, 0x00000800, 0x00000004, 0x00000052, 0x00001B33, 0x00001000, 0x00000000, 0x00000052, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
};

/// Per battle difficulty: the percentages func_ov005_020e7360 rolls against.
const s16 data_ov005_020f00d0[4][10] = {
    {0,   0,   0,   0,   0, 100, 100, 100, 100, 100},
    {0,  10,  20,  30,  40,  60,  70,  80,  90, 100},
    {0,  90,  80,  70,  60,  40,  30,  20,  10, 100},
    {0, 100, 100, 100, 100,   0,   0,   0,   0, 100},
};

const TaskHandle data_ov005_020f0120 = {data_ov005_020f0820, func_ov005_020e8f00, 0x150};

const TaskStages data_ov005_020f012c = {
    func_ov005_020e8b3c,
    func_ov005_020e8d00,
    func_ov005_020e8eb8,
    func_ov005_020e8ee0,
};

const BattleSpriteAnim data_ov005_020f013c[32] = {
    {   1,    3,    2,   1},
    {   1,    3,    2,   2},
    {   1,    3,    2,   0},
    {   1,    3,    2,   3},
    {   1,    3,    2,   4},
    {   4,    6,    5,   0},
    {   4,    6,    5,   1},
    {   4,    6,    5,   2},
    {   4,    6,    5,   3},
    {   4,    6,    5,   4},
    {   4,    6,    5,   5},
    {   4,    6,    5,   6},
    {   4,    6,    5,   7},
    {   4,    6,    5,   8},
    {   4,    6,    5,   9},
    {   4,    6,    5, 0xA},
    {   4,    6,    5, 0xB},
    {   4,    6,    5, 0xC},
    {   4,    6,    5,   1},
    { 0xD,  0xF,  0xE,   0},
    {0x10, 0x12, 0x11,   0},
    {0x13, 0x15, 0x14,   0},
    {0x16, 0x18, 0x17,   0},
    {0x19, 0x1B, 0x1A,   0},
    {   7,    9,    8,   0},
    {   7,    9,    8,   1},
    { 0xA,  0xC,  0xB,   0},
    { 0xA,  0xC,  0xB,   1},
    { 0xA,  0xC,  0xB,   2},
    { 0xA,  0xC,  0xB,   3},
    { 0xA,  0xC,  0xB,   4},
    {0x1C, 0x1E, 0x1D,   0},
};

const TaskHandle data_ov005_020f023c = {data_ov005_020f0830, func_ov005_020e9bd0, 0x3C4};

const TaskStages data_ov005_020f0248 = {
    func_ov005_020e9aec,
    func_ov005_020e9b4c,
    func_ov005_020e9b78,
    func_ov005_020e9bbc,
};

const u16 data_ov005_020f0258[2] = {0, 0};

const u16 data_ov005_020f025c[2] = {1, 0};

const u16 data_ov005_020f0260[2] = {2, 5};

const u16 data_ov005_020f0264[2] = {3, 6};

const u16 data_ov005_020f0268[2] = {4, 7};

const TaskHandle data_ov005_020f026c = {data_ov005_020f0844, func_ov005_020ea1bc, sizeof(BtlArmObs)};

const TaskStages data_ov005_020f0278 = {
    func_ov005_020e9ed8,
    func_ov005_020ea078,
    func_ov005_020ea0fc,
    func_ov005_020ea194,
};

const struct BtlArmObstaclePattern data_ov005_020f0288[10] = {
    {0x002D, 0x002F, 0x002E, 0x0030, 0x0000, 0x0002, 0x0012},
    {0x002D, 0x002F, 0x002E, 0x0030, 0x0001, 0x0002, 0x0012},
    {0x002D, 0x002F, 0x002E, 0x0030, 0x0002, 0x0002, 0x0012},
    {0x0031, 0x0033, 0x0032, 0x0034, 0x0000, 0x0003, 0x0013},
    {0x0031, 0x0033, 0x0032, 0x0034, 0x0001, 0x0003, 0x0013},
    {0x002D, 0x002F, 0x002E, 0x0030, 0x0003, 0x0003, 0x0014},
    {0x0031, 0x0033, 0x0032, 0x0034, 0x0002, 0x0003, 0x0015},
    {0x002D, 0x002F, 0x002E, 0x0030, 0x0004, 0x0004, 0x0016},
    {0x0035, 0x0037, 0x0036, 0x0038, 0x0000, 0x0005, 0x0017},
    {0x0039, 0x003B, 0x003A, 0x003C, 0x0000, 0x0005, 0x0017},
};

const TaskHandle data_ov005_020f0314 = {data_ov005_020f0854, func_ov005_020ea648, 0xD8};

const TaskStages data_ov005_020f0320 = {
    func_ov005_020ea460,
    func_ov005_020ea548,
    func_ov005_020ea59c,
    func_ov005_020ea628,
};

const BattleSpriteAnim data_ov005_020f0330[2] = {
    {0x22, 0x24, 0x23, 0},
    {0x22, 0x24, 0x23, 1},
};

const TaskHandle data_ov005_020f0340 = {data_ov005_020f0868, func_ov005_020ea978, 0x18C};

const TaskStages data_ov005_020f034c = {
    func_ov005_020ea82c,
    func_ov005_020ea8b4,
    func_ov005_020ea918,
    func_ov005_020ea948,
};

const TaskHandle data_ov005_020f035c = {data_ov005_020f087c, func_ov005_020ead10, 0x310};

const TaskStages data_ov005_020f0368 = {
    func_ov005_020eab50,
    func_ov005_020eac54,
    func_ov005_020eacb8,
    func_ov005_020eace4,
};

const TaskHandle data_ov005_020f0378 = {data_ov005_020f0890, func_ov005_020eb254, 0x88};

const TaskStages data_ov005_020f0384 = {
    func_ov005_020eb128,
    func_ov005_020eb1a4,
    func_ov005_020eb1f0,
    func_ov005_020eb23c,
};

const TaskHandle data_ov005_020f0394 = {data_ov005_020f08a0, func_ov005_020eb97c, 0x528};

const TaskStages data_ov005_020f03a0 = {
    func_ov005_020eb818,
    func_ov005_020eb8fc,
    func_ov005_020eb928,
    func_ov005_020eb954,
};

const BattleSpriteAnim data_ov005_020f03b0[56] = {
    {1, 3, 2, 33},
    {1, 3, 2, 34},
    {1, 3, 2, 35},
    {1, 3, 2, 36},
    {1, 3, 2, 37},
    {1, 3, 2, 38},
    {1, 3, 2, 39},
    {1, 3, 2, 40},
    {1, 3, 2, 41},
    {1, 3, 2, 42},
    {1, 3, 2, 43},
    {1, 3, 2, 44},
    {1, 3, 2, 45},
    {1, 3, 2, 46},
    {1, 3, 2, 47},
    {1, 3, 2, 48},
    {1, 3, 2, 49},
    {1, 3, 2, 50},
    {1, 3, 2, 51},
    {1, 3, 2, 52},
    {1, 3, 2, 53},
    {1, 3, 2, 54},
    {1, 3, 2, 55},
    {1, 3, 2, 11},
    {1, 3, 2, 12},
    {1, 3, 2, 13},
    {1, 3, 2, 14},
    {1, 3, 2, 15},
    {1, 3, 2, 16},
    {1, 3, 2, 17},
    {1, 3, 2, 18},
    {1, 3, 2, 19},
    {1, 3, 2, 20},
    {1, 3, 2,  1},
    {1, 3, 2,  2},
    {1, 3, 2,  3},
    {1, 3, 2,  4},
    {1, 3, 2,  5},
    {1, 3, 2,  6},
    {1, 3, 2,  7},
    {1, 3, 2,  8},
    {1, 3, 2,  9},
    {1, 3, 2, 10},
    {1, 3, 2, 23},
    {1, 3, 2, 24},
    {1, 3, 2, 25},
    {1, 3, 2, 26},
    {1, 3, 2, 27},
    {1, 3, 2, 28},
    {1, 3, 2, 29},
    {1, 3, 2, 30},
    {1, 3, 2, 31},
    {1, 3, 2, 32},
    {1, 3, 2,  0},
    {1, 3, 2, 21},
    {1, 3, 2, 22},
};

const TaskHandle Tsk_BtlFeat10 = {data_ov005_020f08b0, func_ov005_020ec1c8, 0xD8};

const TaskStages data_ov005_020f057c = {
    func_ov005_020ebf4c,
    func_ov005_020ec044,
    func_ov005_020ec128,
    func_ov005_020ec1b4,
};

const u32 data_ov005_020f058c[38] = {
    0x001E0000, 0x0002000D, 0x00E20000, 0x0000000A, 0x005A0001, 0x0002000D, 0x00A60001, 0x0001000A, 0x00500002, 0x0000000D,
    0x00B00002, 0x0002000A, 0x000A0003, 0x0002000D, 0x00F60003, 0x0001000A, 0x00500005, 0x0002000D, 0x00B00005, 0x0000000A,
    0x003C0006, 0x0002000D, 0x00C40006, 0x0002000A, 0x000A0007, 0x0000000D, 0x00F60007, 0x0001003C, 0x003C0008, 0x00000003,
    0x00BE0009, 0x0000000A, 0x003C0009, 0x00010003, 0x00BE0008, 0x00010003, 0x0000FFFF, 0x00000000,
};

const TaskHandle data_ov005_020f0624 = {data_ov005_020f08f4, func_ov005_020ec934, 0x170};

const TaskStages data_ov005_020f0630 = {
    func_ov005_020ec6e4,
    func_ov005_020ec780,
    func_ov005_020ec848,
    func_ov005_020ec90c,
};

const BattleSpriteAnim data_ov005_020f0640[3] = {
    {5,   7,   6, 0},
    {9, 0xB, 0xA, 1},
    {9, 0xB, 0xA, 0},
};

/// The aura's state lists, by [variant][args->unk_00 == 0].
BtlFeat10AuraState* const data_ov005_020f0658[6] = {
    data_ov005_020f0974, data_ov005_020f0998, data_ov005_020f0908,
    data_ov005_020f092c, data_ov005_020f0950, data_ov005_020f09bc,
};

const BattleSpriteAnim data_ov005_020f0670[3] = {
    {1,   3,   2, 0},
    {9, 0xB, 0xA, 1},
    {9, 0xB, 0xA, 0},
};

const TaskHandle data_ov005_020f0688 = {data_ov005_020f09e0, func_ov005_020ed098, 0x114};

const TaskStages data_ov005_020f0694 = {
    func_ov005_020ecda8,
    func_ov005_020ecee4,
    func_ov005_020ecfa4,
    func_ov005_020ed078,
};

const struct BtlFeat11Pattern data_ov005_020f06a4[10] = {
    {0x002D, 0x002F, 0x002E, 0x0030, 0x0000},
    {0x002D, 0x002F, 0x002E, 0x0030, 0x0001},
    {0x002D, 0x002F, 0x002E, 0x0030, 0x0002},
    {0x0031, 0x0033, 0x0032, 0x0034, 0x0000},
    {0x0031, 0x0033, 0x0032, 0x0034, 0x0001},
    {0x002D, 0x002F, 0x002E, 0x0030, 0x0003},
    {0x0031, 0x0033, 0x0032, 0x0034, 0x0002},
    {0x002D, 0x002F, 0x002E, 0x0030, 0x0004},
    {0x0035, 0x0037, 0x0036, 0x0038, 0x0000},
    {0x0039, 0x003B, 0x003A, 0x003C, 0x0000},
};

const TaskHandle Tsk_BtlFeat11 = {data_ov005_020f0a08, func_ov005_020ee03c, 0x13C};

const TaskStages data_ov005_020f0714 = {
    func_ov005_020edd88,
    func_ov005_020edd9c,
    func_ov005_020ee020,
    func_ov005_020ee028,
};

const u32 data_ov005_020f0724[9] = {
    0xFFFEC000, 0x00032000, 0x00064000, 0x00000000, 0xFFFCE000, 0xFFF9C000, 0x00032000, 0x00096000, 0x000C8000,
};

const TaskHandle data_ov005_020f0748 = {data_ov005_020f0a50, func_ov005_020ee3ec, 0x104};

const TaskStages data_ov005_020f0754 = {
    func_ov005_020ee1c8,
    func_ov005_020ee2d4,
    func_ov005_020ee37c,
    func_ov005_020ee3d4,
};

const TaskHandle Tsk_BtlFeat12 = {data_ov005_020f0a64, func_ov005_020f0088, 0x960};

const u16 data_ov005_020f0770[6] = {7, 8, 9, 7, 8, 9};

const TaskStages data_ov005_020f077c = {
    func_ov005_020efb98,
    func_ov005_020efbac,
    func_ov005_020eff7c,
    func_ov005_020f0074,
};

const u32 data_ov005_020f078c[5] = {
    0x00020001, 0x00040003, 0x00060005, 0x00080007, 0x000A0009,
};

const u32 data_ov005_020f07a0[1] = {
    0x000C000B,
};

const BattleSpriteAnim data_ov005_020f07a4[6] = {
    {4, 6, 5, 0},
    {4, 6, 5, 1},
    {4, 6, 5, 2},
    {4, 6, 5, 3},
    {4, 6, 5, 4},
    {4, 6, 5, 5},
};

const BattleSpriteAnim data_ov005_020f07d4[6] = {
    {1, 3, 2, 0},
    {1, 3, 2, 1},
    {1, 3, 2, 2},
    {1, 3, 2, 3},
    {1, 3, 2, 4},
    {1, 3, 2, 5},
};

s16 func_ov005_020e7360(u16 arg0) {
    if ((s32)RNG_Next(100) < data_ov005_020f00d0[gSaveData.battleDifficulty][arg0]) {
        return 2;
    }
    return 0;
}

s32 func_ov005_020e73a4(u16 number, BtlNumberCardMgr* mgr) {
    BtlNumberCard* card = BtlList_GetHead(&mgr->list);

    while (card != NULL) {
        if ((card->flags & NUMBER_CARD_ANSWERED) && card->number == number) {
            return 1;
        }
        card = BtlList_GetNext(&card->node);
    }
    return 0;
}

s32 func_ov005_020e73f0(void) {
    return Inventory_GetOwnedCount(ITEM_STICKER_FUSION_BOOST_JOSHUA) != 0;
}

// Nonmatching: Instruction matching remains.
void func_ov005_020e740c(BtlNumberCardMgr* mgr, s32 redeal) {
    u16               shuffledNumbers[10];
    BtlNumberCardMgr* board;
    s16               initialVisibility;
    s32               cardIndex;
    u16               equalityCardIndex;
    BtlNumberCard*    card;

    board             = mgr;
    equalityCardIndex = RNG_Next(5U);
    BtlCmdDeck_Shuffle(shuffledNumbers, 0xA);
    cardIndex = 0;
    card      = BtlList_GetHead(&board->list);
    if (card != NULL) {
        do {
            card->number = (u16)shuffledNumbers[cardIndex];
            if (cardIndex == equalityCardIndex) {
                card->variant = 1;
            } else {
                card->variant = func_ov005_020e7360(card->number);
            }
            card->flags = 0;
            if (redeal != 0) {
                initialVisibility = 0;
            } else {
                initialVisibility = 1;
            }
            card->visible = initialVisibility;
            card->phase   = 0;
            card->timer   = 0;
            cardIndex += 1;
            card = BtlList_GetNext(&card->node);
        } while (card != NULL);
    }
    board->index = 0;
}

BtlNumberCard* func_ov005_020e74c4(BtlNumberCardMgr* state, s16 index) {
    BtlNumberCard* card = BtlList_GetHead(&state->list);
    while (card != NULL) {
        if (card->index == index) {
            return card;
        }
        card = BtlList_GetNext(&card->node);
    }
    return card;
}

// Nonmatching: Instruction matching remains.
s16 func_ov005_020e74fc(u16* deck, u32 capacity, BtlNumberCardMgr* mgr) {
    s32 hasNext;
    s32 insertIndex;
    s32 shiftIndex;
    s32 cardCount;
    u16 nextNumber;
    u16 shiftedNumber;
    u16 number;

    number    = 0;
    cardCount = 0;
    if (capacity != 0) {
        do {
            if (func_ov005_020e73a4(number, mgr) == 0) {
                insertIndex = (s32)RNG_Next(cardCount + 1);
                shiftIndex  = cardCount;
                if (cardCount > insertIndex) {
                    do {
                        shiftedNumber    = deck[shiftIndex - 1];
                        deck[shiftIndex] = shiftedNumber;
                        shiftIndex -= 1;
                    } while (shiftIndex > insertIndex);
                }
                deck[insertIndex] = number;
                cardCount         = (s32)(s16)(cardCount + 1);
            }
            nextNumber = number + 1;
            hasNext    = capacity > (u32)nextNumber;
            number     = nextNumber;
        } while (hasNext);
    }
    return (s16)cardCount;
}

void func_ov005_020e758c(BtlPlayer02* player) {
    s16 temp_r1;
    s16 temp_r2;

    temp_r2 = player->timer140;
    if ((s32)temp_r2 > 0) {
        player->timer140 = (s16)(temp_r2 - 1);
    }
    temp_r1 = player->timer142;
    if ((s32)temp_r1 > 0) {
        player->timer142 = (s16)(temp_r1 - 1);
    }
}

// Nonmatching: Instruction matching remains.
void func_ov005_020e75b8(void* arg0, s32 arg1) {
    BtlPlayer02* player = arg0;
    u16          var_r1;

    switch (arg1) {
        case 0:
            var_r1 = 5;
            break;
        case 1:
            var_r1 = 6;
            break;
        case 2:
            var_r1 = 7;
            break;
        default:
            var_r1 = 6;
            break;
    }
    if (player->actor.hit.fromBehind) {
        var_r1 += 3;
    }
    BtlSprite_SetAnimFromTable((void*)((void*)(&player->body)), var_r1, 1);
    if (arg1 != 0) {
        return;
    }
    BtlSprite_Restart((void*)((void*)(&player->body)));
}

void func_ov005_020e7634(void* arg0, s32 arg1) {

    if (arg1 != 0) {
        switch (RNG_Next(2U)) {
            case 0:
                BtlSe_PlayAtSubX(0x3BD, ((BtlPlayer02*)arg0)->actor.position.x);
                return;
            case 1:
                BtlSe_PlayAtSubX(0x3BE, ((BtlPlayer02*)arg0)->actor.position.x);
                return;
        }
    } else {
        if ((s32)((BtlPlayer02*)arg0)->timer142 > 0) {
            return;
        }
        switch (RNG_Next(3U)) {
            case 0:
                BtlSe_PlayAtSubX(0x3BA, ((BtlPlayer02*)arg0)->actor.position.x);
                break;
            case 1:
                BtlSe_PlayAtSubX(0x3BB, ((BtlPlayer02*)arg0)->actor.position.x);
                break;
            case 2:
                BtlSe_PlayAtSubX(0x3BC, ((BtlPlayer02*)arg0)->actor.position.x);
                break;
        }
#ifdef REGION_JP
        ((BtlPlayer02*)arg0)->timer142 = 30;
#else
        ((BtlPlayer02*)arg0)->timer142 = 45;
#endif
    }
}

// Nonmatching: Instruction matching remains.
void func_ov005_020e7700(void* arg0, s32 arg1) {

    if (arg1 != 0) {
        switch ((u32)RNG_Next(9U)) {
            default:
                return;
            case 0:
                BtlSe_PlayAtSubX(0x3AB, ((BtlPlayer02*)arg0)->actor.position.x);
                return;
            case 1:
                BtlSe_PlayAtSubX(0x3AC, ((BtlPlayer02*)arg0)->actor.position.x);
                return;
            case 2:
                BtlSe_PlayAtSubX(0x3AD, ((BtlPlayer02*)arg0)->actor.position.x);
                return;
            case 3:
                BtlSe_PlayAtSubX(0x3AE, ((BtlPlayer02*)arg0)->actor.position.x);
                return;
            case 4:
                BtlSe_PlayAtSubX(0x3AF, ((BtlPlayer02*)arg0)->actor.position.x);
                return;
            case 5:
                BtlSe_PlayAtSubX(0x3B0, ((BtlPlayer02*)arg0)->actor.position.x);
                return;
            case 6:
                BtlSe_PlayAtSubX(0x3B1, ((BtlPlayer02*)arg0)->actor.position.x);
                return;
            case 7:
                BtlSe_PlayAtSubX(0x3B2, ((BtlPlayer02*)arg0)->actor.position.x);
                return;
            case 8:
                BtlSe_PlayAtSubX(0x3B3, ((BtlPlayer02*)arg0)->actor.position.x);
                return;
        }
    } else {
        if ((s32)((BtlPlayer02*)arg0)->timer140 > 0) {
            return;
        }
        switch ((u32)RNG_Next(8U)) {
            default:
                break;
            case 0:
                BtlSe_PlayAtSubX(0x3A3, ((BtlPlayer02*)arg0)->actor.position.x);
                break;
            case 1:
                BtlSe_PlayAtSubX(0x3A4, ((BtlPlayer02*)arg0)->actor.position.x);
                break;
            case 2:
                BtlSe_PlayAtSubX(0x3A5, ((BtlPlayer02*)arg0)->actor.position.x);
                break;
            case 3:
                BtlSe_PlayAtSubX(0x3A6, ((BtlPlayer02*)arg0)->actor.position.x);
                break;
            case 4:
                BtlSe_PlayAtSubX(0x3A7, ((BtlPlayer02*)arg0)->actor.position.x);
                break;
            case 5:
                BtlSe_PlayAtSubX(0x3A8, ((BtlPlayer02*)arg0)->actor.position.x);
                break;
            case 6:
                BtlSe_PlayAtSubX(0x3A9, ((BtlPlayer02*)arg0)->actor.position.x);
                break;
            case 7:
                BtlSe_PlayAtSubX(0x3AA, ((BtlPlayer02*)arg0)->actor.position.x);
                break;
        }
        ((BtlPlayer02*)arg0)->timer140 = 0x2D;
    }
}

// Nonmatching: Instruction matching remains.
void func_ov005_020e78dc(void* arg0, u32 arg1) {
    switch (arg1) {
        default:
            return;
        case 7:
            if (Inventory_GetOwnedCount(ITEM_STICKER_LEVITATE) == 0) {
                return;
            }
            ((BtlPlayer02*)arg0)->step  = func_ov005_020e8a94;
            ((BtlPlayer02*)arg0)->phase = 0;
            ((BtlPlayer02*)arg0)->timer = 0;
            return;
        case 6:
            if (Inventory_GetOwnedCount(ITEM_STICKER_SIDESTEP) == 0) {
                return;
            }
            if ((s32)((BtlPlayer02*)arg0)->timer144 > 0) {
                return;
            }
            BtlCmdQueue_SetPartnerReady(0);
            ((BtlPlayer02*)arg0)->step  = func_ov005_020e8998;
            ((BtlPlayer02*)arg0)->phase = 0;
            ((BtlPlayer02*)arg0)->timer = 0;
            return;
        case 3:
            if (Inventory_GetOwnedCount(ITEM_STICKER_PHONE_CAMERA) != 0) {
                ((BtlPlayer02*)arg0)->step  = func_ov005_020e88b8;
                ((BtlPlayer02*)arg0)->phase = 0;
                ((BtlPlayer02*)arg0)->timer = 0;
                return;
            }
            ((BtlPlayer02*)arg0)->step  = func_ov005_020e84dc;
            ((BtlPlayer02*)arg0)->phase = 0;
            ((BtlPlayer02*)arg0)->timer = 0;
            return;
        case 8:
            ((BtlPlayer02*)arg0)->step  = func_ov005_020e84dc;
            ((BtlPlayer02*)arg0)->phase = 0;
            ((BtlPlayer02*)arg0)->timer = 0;
            return;
        case 1:
        case 4:
        case 5:
            ((BtlPlayer02*)arg0)->step  = func_ov005_020e8584;
            ((BtlPlayer02*)arg0)->phase = 0;
            ((BtlPlayer02*)arg0)->timer = 0;
            return;
        case 2:
            ((BtlPlayer02*)arg0)->step  = func_ov005_020e8630;
            ((BtlPlayer02*)arg0)->phase = 0;
            ((BtlPlayer02*)arg0)->timer = 0;
            return;
            return;
    }
}

static inline void BtlPlayer02_SetStep(BtlPlayer02* player, void (*step)(void*)) {
    player->step  = step;
    player->phase = 0;
    player->timer = 0;
}

void func_ov005_020e7a40(BtlPlayer02* player, u32 action) {
    switch (action) {
        case 6:
            BtlPlayer02_SetStep(player, func_ov005_020e8ae8);
            break;
        case 3:
        case 8:
            BtlPlayer02_SetStep(player, func_ov005_020e84dc);
            break;
        case 1:
        case 4:
        case 5:
            BtlPlayer02_SetStep(player, func_ov005_020e8778);
            break;
        case 2:
            BtlPlayer02_SetStep(player, func_ov005_020e882c);
            break;
    }
}

void func_ov005_020e7af0(void* arg0, s32 arg1) {
    s32 var_r4;

    if (((BtlPlayer02*)arg0)->action == 0) {
        var_r4 = BtlCmdQueue_Pop();
    }
    switch (BtlCmdQueue_TakeDirection()) {
        case 2:
            ((BtlPlayer02*)arg0)->actor.isFlipped = 1;
            break;
        case 1:
            ((BtlPlayer02*)arg0)->actor.isFlipped = 0;
            break;
    }
    if (arg1 != 0) {
        func_ov005_020e7a40(arg0, (u32)var_r4);
        return;
    }
    func_ov005_020e78dc(arg0, (u32)var_r4);
}

// Nonmatching: Instruction matching remains.
void func_ov005_020e7b58(void* arg0) {
    BtlPlayer02* player = arg0;

    player->actor.isFlipped = BtlStage_ToScreenX(1, player->actor.position.x) < 0x80;
    if (gBattle->state == BATTLE_STATE_FIGHT) {
        player->step  = func_ov005_020e83c0;
        player->phase = 0;
        player->timer = 0;
    }
}

void func_ov005_020e7bb8(void* arg0) {
    BtlPlayer02* player = arg0;
    s16          temp_r1_2;

    switch (player->phase) {
        case 0:
            if (player->timer == 0) {
                gBattle->cmdCancelRequest = 1;
                player->action            = 8;
                player->actor.flags       = (s32)(player->actor.flags | 2);
                func_ov005_020e75b8(player, 0);
                func_ov005_020e7634(player, 0);
                player->timer = (s16)(player->timer + 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)((void*)(&player->body))) == 0) {
                return;
            }
            player->phase = (s16)(player->phase + 1);
            player->timer = 0;
            return;
        case 1:
            if (player->timer == 0) {
                func_ov005_020e75b8(player, 1);
                player->timer = (s16)player->actor.hit.stunTimer;
            }
            temp_r1_2 = player->timer;
            if ((s32)temp_r1_2 > 0) {
                player->timer = (s16)(temp_r1_2 - 1);
            }
            if ((s32)player->timer > 0) {
                return;
            }
            if (player->actor.periodicEffectMode == 4) {
                return;
            }
            player->phase = (s16)(player->phase + 1);
            player->timer = 0;
            return;
        case 2:
            if (player->timer == 0) {
                func_ov005_020e75b8(player, 2);
                player->timer = (s16)(player->timer + 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)((void*)(&player->body))) == 0) {
                return;
            }
            player->actor.flags      = (s32)(player->actor.flags & ~2);
            player->actor.position.x = (s32)gBattle->stages[1].centerX;
            player->step             = func_ov005_020e83c0;
            player->phase            = 0;
            player->timer            = 0;
            return;
    }
}

// Nonmatching: Instruction matching remains.
void func_ov005_020e7d48(void* arg0) {
    BtlPlayer02* player = arg0;
    s32          temp_r1;
    s32          temp_r1_2;

    switch (player->phase) {
        default:
            BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
            return;
        case 0:
            if (player->timer == 0) {
                gBattle->cmdCancelRequest = 1;
                player->action            = 8;
                player->actor.flags       = (s32)(player->actor.flags | 0x4002);
                temp_r1                   = player->actor.hit.sourceX;
                if ((s32)player->actor.position.x > temp_r1) {
                    player->actor.isFlipped = 0;
                }
                if ((s32)player->actor.position.x < temp_r1) {
                    player->actor.isFlipped = 1;
                }
                BtlSprite_SetAnimFromTable((void*)((void*)(&player->body)), 0xBU, 1);
                BtlSprite_Restart((void*)((void*)(&player->body)));
                func_ov005_020e7634(player, 1);
                player->timer = (s16)(player->timer + 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)((void*)(&player->body))) != 0) {
                BtlSprite_SetAnimFromTable((void*)((void*)(&player->body)), 0xCU, 0);
                player->phase = (s16)(player->phase + 1);
                player->timer = 0;
            }
            BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
            return;
        case 1:
            if ((InputStatus.buttonState.pressedButtons & 0xCF3) && !(player->actor.flags & 0x20000) &&
                (Inventory_GetOwnedCount(ITEM_STICKER_SAFE_LANDING_JOSHUA) != 0))
            {
                temp_r1_2           = player->actor.flags | 0x10;
                player->actor.flags = temp_r1_2;
                player->actor.flags = (s32)(temp_r1_2 & 0xFFFFBFFD);
                player->step        = func_ov005_020e8078;
                player->phase       = 0;
                player->timer       = 0;
                return;
            }
            if ((player->timer == 0) && ((s32)player->actor.zVelocity >= 0)) {
                BtlSprite_SetAnimFromTable((void*)((void*)(&player->body)), 0xDU, 0);
                player->timer = (s16)(player->timer + 1);
            }
            if ((s32)player->actor.position.z >= 0) {
                player->phase = (s16)(player->phase + 1);
                player->timer = 0;
            }
            BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
            return;
        case 2:
            if (player->timer == 0) {
                BtlSprite_SetAnimFromTable((void*)((void*)(&player->body)), 0xEU, 1);
                player->actor.flags = (s32)((player->actor.flags | 0x10) & 0xFFFFBFFD);
                player->timer       = (s16)(player->timer + 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)((void*)(&player->body))) != 0) {
                player->phase = (s16)(player->phase + 1);
                player->timer = 0;
            }
            BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
            return;
        case 3:
            if (player->timer == 0) {
                BtlSprite_SetAnimFromTable((void*)((void*)(&player->body)), 0xFU, 0);
                player->timer = 0x1E;
            }
            player->timer = (s16)(player->timer - 1);
            if ((s32)player->timer <= 0) {
                player->phase = (s16)(player->phase + 1);
                player->timer = 0;
            }
            BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
            return;
        case 4:
            if (player->timer == 0) {
                BtlSprite_SetAnimFromTable((void*)((void*)(&player->body)), 0x10U, 1);
                BtlSe_PlayAtMainX(0x369, gBattle->player->position.x);
                player->timer = (s16)(player->timer + 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)((void*)(&player->body))) != 0) {
                player->step  = func_ov005_020e8078;
                player->phase = 0;
                player->timer = 0;
            }
            BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
            return;
    }
}

void func_ov005_020e8078(void* arg0) {
    BtlPlayer02* player = arg0;
    s16          temp_r1_2;
    s32          temp_r2;

    switch (player->phase) {
        case 0:
            if (player->timer == 0) {
                temp_r2 = gBattle->stages[1].centerX;
                if ((s32)player->actor.position.x > temp_r2) {
                    player->actor.isFlipped = 0;
                }
                if ((s32)player->actor.position.x < temp_r2) {
                    player->actor.isFlipped = 1;
                }
                BtlSprite_SetAnimFromTable(&player->body, 0x11U, 1);
                player->actor.flags &= 0xFFFFBFFD;
                BtlActor_SetJumpDuration(&player->actor, 0x10);
                player->timer = 0x10;
            }
            temp_r1_2 = player->timer;
            if ((s32)temp_r1_2 > 0) {
                func_02026590(&player->actor.position.x, gBattle->stages[1].centerX, (u16)temp_r1_2);
                func_02026590(&player->actor.position.y, gBattle->stages[1].centerY, (u16)player->timer);
                player->timer = (s16)(player->timer - 1);
            }
            if ((s32)player->timer <= 0) {
                player->phase = (s16)(player->phase + 1);
                player->timer = 0;
            }
            break;
        case 1:
            if ((s32)player->actor.position.z >= 0) {
                player->actor.flags &= ~0x10;
                player->step  = func_ov005_020e83c0;
                player->phase = 0;
                player->timer = 0;
            }
            break;
    }
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
}

void func_ov005_020e81e8(void* arg0) {
    BtlPlayer02* player = arg0;

    switch (player->phase) {
        case 0: {
            if (player->timer == 0) {
                BtlSprite_SetAnimFromTable(&player->body, 0x12, 1);
                BtlSprite_Restart(&player->body);
            }
            player->timer = 0;
            player->phase++;
        } break;

        case 1: {
            if (SpriteMgr_IsAnimationFinished(&player->body.sprite)) {
                player->timer = 0;
                player->phase++;
            } else {
                player->timer++;
            }
        } break;

        case 2:
            break;
    }
}

void func_ov005_020e8288(void* arg0) {
    BtlPlayer02* player = arg0;

    switch (player->phase) {
        case 0:
            gBattle->cmdCancelRequest = 1;
            player->action            = 8;
            player->actor.flags       = (s32)(player->actor.flags | 0x10);
            BtlSprite_SetPaletteMode((void*)((void*)(&player->body)), 2);
            BtlSprite_SetAnimFromTable((void*)((void*)(&player->body)), 0x1FU, 1);
            player->actor.zVelocity = -0x2000;
            player->phase           = (s16)(player->phase + 1);
            break;
        case 1:
            if ((s32)player->actor.zVelocity > 0) {
                player->actor.zVelocity = 0;
            }
            if (SpriteMgr_IsAnimationFinished((void*)((void*)(&player->body))) != 0) {
                BtlSprite_SetAnimFromTable((void*)((void*)(&player->body)), 0U, 0);
                BtlSprite_SetPaletteMode((void*)((void*)(&player->body)), 0);
                player->phase = (s16)(player->phase + 1);
            }
            break;
        case 2:
            if (!(gBattle->flags & BATTLE_FLAG_LEVEL_UP)) {
                player->actor.flags = (s32)(player->actor.flags & ~0x10);
                player->step        = func_ov005_020e83c0;
                player->phase       = 0;
                player->timer       = 0;
            }
            break;
    }
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
}

void func_ov005_020e83c0(void* arg0) {
    BtlPlayer02* player = arg0;
    s16          temp_r1;

    if (player->actor.position.x != gBattle->stages[1].centerX) {
        player->step  = func_ov005_020e8078;
        player->phase = 0;
        player->timer = 0;
        return;
    }
    BtlCmdQueue_SetPartnerJumping(0);
    temp_r1 = player->phase;
    if (temp_r1 == 0) {
        player->phase = (s16)(temp_r1 + 1);
    } else {
        BtlCmdQueue_SetPartnerReady(1);
    }
    switch (BtlPlayerUtil_UpdateIdlePose((void*)(&player->unk_13E), gBattle->partnerDamage, player->timer)) {
        case 1:
            BtlSprite_SetAnimFromTable((void*)((void*)(&player->body)), 0U, 0);
            break;
        case 2:
            BtlSprite_SetAnimFromTable((void*)((void*)(&player->body)), 1U, 0);
            break;
        case 3:
            BtlSprite_SetAnimFromTable((void*)((void*)(&player->body)), 2U, 0);
            break;
    }
    player->timer = (s16)(player->timer + 1);
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
    func_ov005_020e7af0(player, 0);
}

void func_ov005_020e84dc(void* arg0) {
    BtlPlayer02* player = arg0;
    s16          temp_r1;

    if (BtlCmdQueue_IsPartnerJumping() != 0) {
        player->actor.zVelocity = 0;
    }
    if (player->timer == 0) {
        player->action = 8;
        player->timer  = 0x14;
    }
    temp_r1 = player->timer;
    if ((s32)temp_r1 > 0) {
        player->timer = (s16)(temp_r1 - 1);
    }
    if ((s32)player->timer > 0) {
        return;
    }
    if (BtlCmdQueue_IsPartnerJumping() != 0) {
        player->step  = func_ov005_020e86c4;
        player->phase = 0;
        player->timer = 0;
        return;
    }
    player->step  = func_ov005_020e83c0;
    player->phase = 0;
    player->timer = 0;
}

void func_ov005_020e8584(void* arg0) {
    BtlPlayer02* player = arg0;

    switch (player->phase) {
        case 0:
            if (player->timer == 0) {
                BtlSprite_SetAnimFromTable((void*)((void*)(&player->body)), 0x13U, 1);
                BtlSprite_Restart((void*)((void*)(&player->body)));
                player->action = 1;
                func_ov005_020e7700(player, 0);
                player->timer = 0xA;
            }
            player->timer = (s16)(player->timer - 1);
            if ((s32)player->timer > 0) {
                return;
            }
            player->phase = (s16)(player->phase + 1);
            player->timer = 0;
            return;
        case 1:
            func_ov005_020e7af0(player, 0);
            return;
    }
}

void func_ov005_020e8630(void* arg0) {
    BtlPlayer02* player = arg0;
    if (player->timer == 0) {
        BtlSprite_SetAnimFromTable((void*)((void*)(&player->body)), 0x14U, 1);
        BtlSe_PlayAtSubX(0x16B, player->actor.position.x);
        player->action = 2;
        func_ov005_020e7700(player, 1);
        player->timer = 0x46;
    }
    player->timer = (s16)(player->timer - 1);
    if ((s32)player->timer > 0) {
        return;
    }
    player->step  = func_ov005_020e84dc;
    player->phase = 0;
    player->timer = 0;
}

void func_ov005_020e86c4(void* arg0) {
    BtlPlayer02* player = arg0;

    BtlCmdQueue_SetPartnerJumping(1);
    BtlCmdQueue_SetPartnerReady(1);
    switch (BtlPlayerUtil_UpdateIdlePose((void*)(&player->unk_13E), gBattle->partnerDamage, player->timer)) {
        case 1:
            BtlSprite_SetAnimFromTable((void*)((void*)(&player->body)), 3U, 0);
            break;
        case 2:
            BtlSprite_SetAnimFromTable((void*)((void*)(&player->body)), 4U, 0);
            break;
    }
    player->timer           = (s16)(player->timer + 1);
    player->actor.zVelocity = 0;
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
    func_ov005_020e7af0(player, 1);
}

void func_ov005_020e8778(void* arg0) {
    BtlPlayer02* player = arg0;

    switch (player->phase) {
        case 0:
            if (player->timer == 0) {
                BtlSprite_SetAnimFromTable((void*)((void*)(&player->body)), 0x15U, 1);
                BtlSprite_Restart((void*)((void*)(&player->body)));
                player->action = 1;
                func_ov005_020e7700(player, 0);
                player->timer = 0xF;
            }
            player->timer = (s16)(player->timer - 1);
            if ((s32)player->timer <= 0) {
                player->phase = (s16)(player->phase + 1);
                player->timer = 0;
            }
            break;
        case 1:
            func_ov005_020e7af0(player, 1);
            break;
    }
    player->actor.zVelocity = 0;
}

void func_ov005_020e882c(void* arg0) {
    BtlPlayer02* player = arg0;
    if (player->timer == 0) {
        BtlSprite_SetAnimFromTable((void*)((void*)(&player->body)), 0x16U, 1);
        player->action = 2;
        func_ov005_020e7700(player, 1);
        player->timer = 0x50;
    }
    player->timer = (s16)(player->timer - 1);
    if ((s32)player->timer <= 0) {
        player->step  = func_ov005_020e86c4;
        player->phase = 0;
        player->timer = 0;
    }
    player->actor.zVelocity = 0;
}

void func_ov005_020e88b8(void* arg0) {
    BtlPlayer02* player = arg0;

    switch (player->phase) {
        case 0:
            if (player->timer == 0) {
                BtlCmdQueue_SetPartnerReady(0);
                BtlSprite_SetAnimFromTable((void*)((void*)(&player->body)), 0x17U, 1);
                BtlSe_PlayAtSubX(0x3B4, player->actor.position.x);
                player->timer = (s16)(player->timer + 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)((void*)(&player->body))) == 0) {
                return;
            }
            player->action = 3;
            player->phase  = (s16)(player->phase + 1);
            player->timer  = 0;
            return;
        case 1:
            if (player->timer == 0) {
                player->timer = 0x1E;
            }
            player->timer = (s16)(player->timer - 1);
            if ((s32)player->timer > 0) {
                return;
            }
            player->step  = func_ov005_020e83c0;
            player->phase = 0;
            player->timer = 0;
            return;
    }
}

void func_ov005_020e8998(void* arg0) {
    BtlPlayer02* player = arg0;

    switch (player->phase) {
        case 0:
            if (player->timer == 0) {
                BtlSprite_SetAnimFromTable((void*)((void*)(&player->body)), 0x18U, 1);
                player->actor.flags = (s32)(player->actor.flags | 0x10);
                player->timer       = 0x1E;
            }
            player->timer = (s16)(player->timer - 1);
            if ((s32)player->timer > 0) {
                return;
            }
            player->phase = (s16)(player->phase + 1);
            player->timer = 0;
            return;
        case 1:
            if (player->timer == 0) {
                BtlSprite_SetAnimFromTable((void*)((void*)(&player->body)), 0x19U, 1);
                player->timer = (s16)(player->timer + 1);
            }
            if (SpriteMgr_IsAnimationFinished((void*)((void*)(&player->body))) == 0) {
                return;
            }
            player->actor.flags = (s32)(player->actor.flags & ~0x10);
            player->timer144    = 5;
            player->step        = func_ov005_020e83c0;
            player->phase       = 0;
            player->timer       = 0;
            return;
    }
}

void func_ov005_020e8a94(void* arg0) {
    BtlPlayer02* player = arg0;
    BtlPlayerUtil_WarpCharacter(1, player->actor.position.x, player->actor.position.y, -0x34000);
    BtlSe_PlayAtSubX(0x16C, player->actor.position.x);
    BtlCmdQueue_SetPartnerJumping(1);
    player->step  = func_ov005_020e86c4;
    player->phase = 0;
    player->timer = 0;
}

void func_ov005_020e8ae8(void* arg0) {
    BtlPlayer02* player = arg0;
    BtlPlayerUtil_WarpCharacter(1, player->actor.position.x, player->actor.position.y, 0);
    BtlSe_PlayAtSubX(0x16D, player->actor.position.x);
    BtlCmdQueue_SetPartnerJumping(0);
    player->step  = func_ov005_020e83c0;
    player->phase = 0;
    player->timer = 0;
}

// Nonmatching: Instruction matching remains.
s32 func_ov005_020e8b3c(TaskPool* pool, Task* task, void* args) {
    BtlPlayer02* player;

    player = (BtlPlayer02*)((BattleActor*)task->data);
    MI_CpuSet(player, 0U, 0x150U);
    BtlActor_Init((void*)player, 0);
    gBattle->partner           = &player->actor;
    player->unk_13E            = 0;
    player->timer144           = 0;
    player->effectTimer        = 0;
    player->timer140           = 0;
    player->timer142           = 0;
    player->actor.isFlipped    = 0;
    player->actor.position.x   = gBattle->stages[1].centerX;
    player->actor.position.y   = gBattle->stages[1].centerY;
    player->actor.position.z   = 0;
    player->actor.radius       = 0xC;
    player->actor.height       = 0x30;
    player->actor.centerHeight = 0x18;
    player->actor.attack       = BtlMgr_GetAttack(1);
    player->actor.defense      = BtlMgr_GetDefense(1);
    if (BtlAbility_IsActiveForPartner(1) != 0) {
        player->actor.attack += BtlAbility_GetPartnerValue(1);
    }
    if (BtlAbility_IsActiveForPartner(2) != 0) {
        player->actor.defense += BtlAbility_GetPartnerValue(2);
    }
    player->actor.baseArgs.power = player->actor.attack;
    *(s16*)&player->action       = 0;
    BtlStage_SetCameraTarget(1, player->actor.position.x, player->actor.position.y, player->actor.position.z);
    player->step  = func_ov005_020e7b58;
    player->phase = 0;
    player->timer = 0;
    BtlSprite_LoadFromTable(1, (void*)((BattleSprite*)(&player->body)), (void*)&Iden_BtlPly02, data_ov005_020f013c, 2U, 0x2BU,
                            0x64U);
    BtlHit_LoadSparkForActor(1, &player->effect, &player->actor);
    EasyTask_CreateTask(&gBattle->subPool, &data_ov005_020f023c, NULL, 0, NULL, (void*)&player->action);
    return 1;
}

s32 func_ov005_020e8d00(TaskPool* pool, Task* task, void* args) {
    BtlPlayer02* player;
    s16          temp_r1;
    s32          temp_r0_2;
    void (*temp_r1_2)(void*);

    player = (BtlPlayer02*)((BattleActor*)task->data);
    switch ((u32)BtlActor_PopPendingCommand((void*)player)) {
        default:
            break;
        case 1:
            if (!(player->actor.flags & 0x20000) && (BtlAbility_IsActiveForPartner(0x37) != 0)) {
                player->actor.zVelocity = -0x3800;
                player->step            = func_ov005_020e7d48;
                player->phase           = 0;
                player->timer           = 0;
            } else {
                player->step  = func_ov005_020e7bb8;
                player->phase = 0;
                player->timer = 0;
            }
            break;
        case 2:
            temp_r0_2 = player->actor.flags;
            if (!(temp_r0_2 & 0x20000) && !(temp_r0_2 & 0x4000) && (BtlAbility_IsActiveForPartner(0x36) != 0)) {
                player->actor.zVelocity = 0;
                player->step            = func_ov005_020e7bb8;
                player->phase           = 0;
                player->timer           = 0;
            } else {
                player->step  = func_ov005_020e7d48;
                player->phase = 0;
                player->timer = 0;
            }
            break;
        case 3:
            player->step  = func_ov005_020e81e8;
            player->phase = 0;
            player->timer = 0;
            break;
        case 8:
            player->step  = func_ov005_020e8288;
            player->phase = 0;
            player->timer = 0;
            break;
    }
    temp_r1 = player->timer144;
    if ((s32)temp_r1 > 0) {
        player->timer144 = (s16)(temp_r1 - 1);
    }
    temp_r1_2 = player->step;
    if (temp_r1_2 != NULL) {
        temp_r1_2(player);
    }
    BtlActor_UpdateEffects(1, (void*)player);
    BtlActor_UpdatePhysics((void*)player);
    BtlPlayerUtil_UpdateRegen(1, &player->effectTimer);
    BtlPlayerUtil_UpdateAuraInvincibility(1);
    BtlSprite_Update((void*)((BattleSprite*)(&player->body)));
    BtlSprite_Update((void*)&player->effect);
    func_ov005_020e758c(player);
    return 1;
}

s32 func_ov005_020e8eb8(TaskPool* pool, Task* task, void* args) {
    BtlPlayer02* player;

    player = (BtlPlayer02*)((BattleActor*)task->data);
    BtlActor_Render((void*)player, (void*)&player->body);
    BtlHit_DrawSparkOnActor(&player->effect, &player->actor);
    return 1;
}

s32 func_ov005_020e8ee0(TaskPool* pool, Task* task, void* args) {
    BtlPlayer02* player = task->data;

    BtlSprite_Release(&player->body);
    BtlSprite_Release(&player->effect);
    return 1;
}

s32 func_ov005_020e8f00(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = data_ov005_020f012c;
    if (BtlMgr_IsStageFrozen(stage) != 0) {
        return 1;
    }
    return stages.iter[stage](pool, task, args);
}

s32 func_ov005_020e8f68(BattleEnemyActor* target, BattleList* list, s32 maxLocks) {
    BtlArmLockOnMarker* marker = BtlList_GetHead(list);

    while (marker != NULL) {
        if (target == marker->target && marker->unk_64 > maxLocks) {
            return 1;
        }
        marker = BtlList_GetNext(&marker->node);
    }
    return 0;
}

// Nonmatching: Instruction matching remains.
void* func_ov005_020e8fb8(BtlArmLockOn* lockOn) {
    s32               var_r0;
    s32               var_r1_2;
    s32               var_r9;
    s32               facing;
    BattleEnemyActor* unit;
    void*             var_r8;

    var_r9 = 0x100000;
    var_r8 = NULL;
    unit   = BtlList_GetHead(&gBattle->enemiesSub);
    if (unit != NULL) {
        do {
            if (gBattle->partner->isFlipped == 0) {
                facing = 1;
            } else {
                facing = 0;
            }
            if ((BtlMgr_IsTargetOnSide(unit, facing) != 0) &&
                (func_ov005_020e8f68(unit, &lockOn->lists[1], (s32)(lockOn->unk_0A)) == 0))
            {
                var_r1_2 = unit->actor.position.x - gBattle->partner->position.x;
                if (var_r1_2 < 0) {
                    var_r0 = 0 - var_r1_2;
                } else {
                    var_r0 = var_r1_2;
                }
                if (var_r9 > var_r0) {
                    if (var_r1_2 < 0) {
                        var_r1_2 = 0 - var_r1_2;
                    }
                    var_r9 = var_r1_2;
                    var_r8 = unit;
                }
            }
            unit = BtlList_GetNext(&unit->node);
        } while (unit != NULL);
    }
    return var_r8;
}

void func_ov005_020e9088(BtlArmLockOnMarker* marker) {
    if (BtlCmdQueue_IsPartnerJumping() != 0) {
        func_ov005_020ea690(marker->target);
    } else {
        BtlSprite_SetAnim((void*)((BattleSprite*)(&marker->sprite)), 1U, 1);
        BtlSprite_Restart((void*)((BattleSprite*)(&marker->sprite)));
    }
    gBattle->lockOnTarget = marker->target;
}

// Nonmatching: Instruction matching remains.
void func_ov005_020e90dc(BtlArmLockOn* lockOn) {
    struct {
        s32 x, y;
    } position;
    BtlArmLockOnMarker* next;
    BtlArmLockOnMarker* marker;
    BattleEnemyActor*   enemy;
    s32                 facing;

    marker = BtlList_GetHead((BattleList*)((void*)(&lockOn->lists[1])));
    if (marker != NULL) {
        do {
            enemy = marker->target;
            if ((enemy->flags196.bits.b0 != 1) && (enemy->flags196.bits.b3 != 1)) {
                if (!(gBattle->flags & BATTLE_FLAG_NO_GUARD_TURN)) {
                    if (gBattle->partner->isFlipped == 0) {
                        facing = 1;
                    } else {
                        facing = 0;
                    }
                    if ((BtlMgr_IsTargetOnSide(enemy, facing) != 0) && (BtlEnmAi_FindSubSpotFromHome(enemy, &position.x) != 0))
                    {
                        enemy->homeX            = position.x;
                        enemy->actor.position.x = position.x;
                        enemy->homeY            = position.y;
                        enemy->actor.position.y = position.y;
                        BtlEnmAi_FacePartner(enemy);
                        BtlMgr_RecordDamageDealt(1, 0);
                        BtlHit_Stagger(1, &enemy->actor, 0x78);
                    }
                }
            }
            next = BtlList_GetNext(&marker->node);
            BtlList_Remove((BattleList*)((void*)(&lockOn->lists[1])), &marker->node);
            BtlList_Append((BattleList*)((void*)(&lockOn->lists[0])), &marker->node, marker);
            marker = next;
        } while (next != NULL);
    }
    lockOn->unk_0A = 0;
}

void func_ov005_020e9204(BtlArmLockOn* lockOn) {
    BtlArmLockOnMarker* next;
    BtlArmLockOnMarker* marker;

    marker = BtlList_GetHead(&lockOn->lists[1]);
    if (marker != NULL) {
        do {
            next = BtlList_GetNext(&marker->node);
            BtlList_Remove(&lockOn->lists[1], &marker->node);
            BtlList_Append(&lockOn->lists[0], &marker->node, marker);
            marker = next;
        } while (next != NULL);
    }
    lockOn->unk_0A = 0;
}

s32 func_ov005_020e925c(BtlArmLockOn* lockOn) {
    s16                 var_r4;
    BtlArmLockOnMarker* marker;

    var_r4 = 0;
    marker = BtlList_GetHead(&lockOn->lists[1]);
    if (marker != NULL) {
        do {
            if ((s32)(marker->unk_64) >= 2) {
                var_r4 += 1;
            }
            marker = BtlList_GetNext((BattleListNode*)((void*)(&marker->node)));
        } while (marker != NULL);
    }
    if ((s32)var_r4 >= 3) {
        return 1;
    }
    return 0;
}

u16 func_ov005_020e92a8(BtlArmLockOnMarker* marker) {
    s16 tier;
    u16 roll;

    roll = RNG_Next(2U);
    tier = marker->unk_64;
    if (tier < 2) {
        return data_ov005_020f0258[roll];
    }
    if (tier < 3) {
        return data_ov005_020f025c[roll];
    }
    if (tier < 4) {
        return data_ov005_020f0260[roll];
    }
    if (tier < 5) {
        return data_ov005_020f0264[roll];
    }
    return data_ov005_020f0268[roll];
}

// Nonmatching: Instruction matching remains.
void func_ov005_020e933c(BtlArmLockOnMarker* marker, s16 arg1) {
    s16 temp_r0_2;
    s16 var_r7;
    s16 var_r8;
    s32 var_r5;
    u16 var_r6;

    var_r8 = arg1;
    switch ((u32)func_ov005_020e92a8(marker)) {
        default:
            return;
        case 0:
            var_r7 = marker->unk_64;
            if ((s32)var_r7 > 5) {
                var_r7 = 5;
            }
            var_r6 = RNG_Next(3U);
            var_r5 = 0;
            if ((s32)var_r7 <= 0) {
                return;
            }
            do {
                func_ov005_020ea204(marker->target, 0U, (u32)(s16)var_r6, var_r8);
                var_r5 += 1;
                var_r8 += 0x10;
                var_r6 += 1;
            } while (var_r5 < (s32)var_r7);
            return;
        case 1:
            func_ov005_020ea204(marker->target, 1U, (u32)(s16)RNG_Next(2U), var_r8);
            return;
        case 2:
            func_ov005_020ea204(marker->target, 2U, 0U, var_r8);
            return;
        case 3:
            func_ov005_020ea204(marker->target, 3U, 0U, var_r8);
            return;
        case 4:
            func_ov005_020ea204(marker->target, 4U, 0U, var_r8);
            return;
        case 5:
            func_ov005_020ea204(marker->target, 0U, (u32)(s16)RNG_Next(3U), var_r8);
            func_ov005_020ea204(marker->target, 1U, (u32)(s16)RNG_Next(2U), (s16)(var_r8 + 0x10));
            return;
        case 6:
            temp_r0_2 = (s16)RNG_Next(2U);
            func_ov005_020ea204(marker->target, 1U, (u32)temp_r0_2, var_r8);
            func_ov005_020ea204(marker->target, 1U, (u32)(s16)(temp_r0_2 + 1), (s16)(var_r8 + 0x10));
            return;
        case 7:
            func_ov005_020ea204(marker->target, 1U, (u32)(s16)RNG_Next(2U), var_r8);
            func_ov005_020ea204(marker->target, 2U, 0U, (s16)(var_r8 + 0x10));
            return;
    }
}

// Nonmatching: Instruction matching remains.
void func_ov005_020e951c(BtlArmLockOn* lockOn) {
    s16                 var_r5;
    BtlArmLockOnMarker* marker;

    var_r5 = 0;
    marker = BtlList_GetHead(&lockOn->lists[1]);
    if (marker == NULL) {
        return;
    }
    do {
        func_ov005_020e933c(marker, var_r5);
        var_r5 += 8;
        marker = BtlList_GetNext(&marker->node);
    } while (marker != NULL);
}

void func_ov005_020e9560(BtlArmLockOn* lockOn) {
    s32                 i      = 0;
    BtlArmLockOnMarker* marker = lockOn->markers;

    for (; i < 8; i++) {
        marker->target = NULL;
        marker->unk_64 = 0;
        BtlList_Append(&lockOn->lists[0], &marker->node, marker);
        BtlSprite_LoadDirect(1, &marker->sprite, (void*)&Iden_BtlMenu, 0x34, 0x36U, 0x35U, 0x3FU, 0U);
        marker++;
    }
}

// Nonmatching: Instruction matching remains.
void func_ov005_020e95e0(BtlArmLockOn* arg0) {
    BtlArmLockOnMarker* next;
    BtlArmLockOnMarker* marker;
    s32                 facing;

    marker = BtlList_GetHead((BattleList*)((void*)&arg0->lists[1]));
    if (marker == NULL) {
        return;
    }
    do {
        next = BtlList_GetNext((BattleListNode*)(&marker->node));
        if (gBattle->partner->isFlipped == 0) {
            facing = 1;
        } else {
            facing = 0;
        }
        if (BtlMgr_IsTargetOnSide(marker->target, facing) == 0) {
            BtlList_Remove((BattleList*)((void*)&arg0->lists[1]), (BattleListNode*)(&marker->node));
            BtlList_Append((BattleList*)((void*)&arg0->lists[0]), (BattleListNode*)(&marker->node), marker);
        } else {
            if (SpriteMgr_IsAnimationFinished((void*)(&marker->sprite)) != 0) {
                BtlSprite_SetAnim((void*)(&marker->sprite), 0U, 0);
            }
            BtlSprite_Update((void*)(&marker->sprite));
        }
        marker = next;
    } while (next != NULL);
}

void func_ov005_020e969c(BtlArmLockOn* lockOn) {
    BtlArmLockOnMarker* marker;
    BattleEnemyActor*   target;

    marker = BtlList_GetHead(&lockOn->lists[1]);
    if (marker == NULL) {
        return;
    }
    do {
        target = marker->target;
        BtlSprite_SetPosition(
            &marker->sprite, BtlStage_ToScreenX(1, target->actor.position.x + (target->actor.centerOffsetX << 0xC)),
            BtlStage_ToScreenY(1, target->actor.position.y, target->actor.position.z - (target->actor.centerHeight << 0xC)));
        BtlSprite_SetSortKey(&marker->sprite, 0xB);
        BtlSprite_Render(&marker->sprite);
        marker = BtlList_GetNext(&marker->node);
    } while (marker != NULL);
}

void func_ov005_020e9728(BtlArmLockOn* lockOn) {
    s32 i;

    for (i = 0; i < 8; i++) {
        BtlSprite_Release(&lockOn->markers[i].sprite);
    }
}

// Nonmatching: switch-table layout differs; command dispatch and side effects match retail.
void func_ov005_020e9750(BtlArmLockOn* arg0) {
    u16* temp_r1;
    u16  temp_r2;

    temp_r1 = arg0->command;
    temp_r2 = *temp_r1;
    if (temp_r2 != 0) {
        *temp_r1 = 0;
    }
    switch (temp_r2) {
        default:
            return;
        case 3:
            arg0->step  = func_ov005_020e9a18;
            arg0->phase = 0;
            arg0->timer = 0;
            return;
        case 8:
            func_ov005_020e9204(arg0);
            return;
        case 1:
        case 4:
        case 5:
            arg0->step  = func_ov005_020e9820;
            arg0->phase = 0;
            arg0->timer = 0;
            return;
        case 2:
            if (BtlCmdQueue_IsPartnerJumping() != 0) {
                arg0->step  = func_ov005_020e997c;
                arg0->phase = 0;
                arg0->timer = 0;
                return;
            }
            arg0->step  = func_ov005_020e9934;
            arg0->phase = 0;
            arg0->timer = 0;
            return;
    }
}

void func_ov005_020e9820(BtlArmLockOn* lockOn) {
    BtlArmLockOnMarker* freeMarker;
    BtlArmLockOnMarker* marker;
    BattleEnemyActor*   target;

    target = func_ov005_020e8fb8(lockOn);
    if (target == NULL) {
        lockOn->unk_0A = (s16)(lockOn->unk_0A + 1);
        target         = func_ov005_020e8fb8(lockOn);
    }
    if (target == NULL) {
        lockOn->unk_0A            = 0;
        gBattle->cmdCancelRequest = 1;
        lockOn->step              = func_ov005_020e9750;
        lockOn->phase             = 0;
        lockOn->timer             = 0;
        return;
    }
    marker = BtlList_GetHead(&lockOn->lists[1]);
    while (marker != NULL) {
        if (target == marker->target) {
            marker->unk_64 = (s16)(marker->unk_64 + 1);
            func_ov005_020e9088(marker);
            lockOn->step  = func_ov005_020e9750;
            lockOn->phase = 0;
            lockOn->timer = 0;
            return;
        }
        marker = BtlList_GetNext(&marker->node);
    }
    freeMarker = BtlList_GetHead(&lockOn->lists[0]);
    if (freeMarker != NULL) {
        freeMarker->target = target;
        freeMarker->unk_64 = 1;
        func_ov005_020e9088(freeMarker);
        BtlList_Remove(&lockOn->lists[0], &freeMarker->node);
        BtlList_Append(&lockOn->lists[1], &freeMarker->node, freeMarker);
    }
    lockOn->step  = func_ov005_020e9750;
    lockOn->phase = 0;
    lockOn->timer = 0;
}

void func_ov005_020e9934(BtlArmLockOn* arg0) {
    if (func_ov005_020e925c(arg0) != 0) {
        func_ov005_020ea33c();
    } else {
        func_ov005_020e951c(arg0);
    }
    func_ov005_020e9204(arg0);
    arg0->step  = func_ov005_020e9750;
    arg0->phase = 0;
    arg0->timer = 0;
}

void func_ov005_020e997c(BtlArmLockOn* arg0) {

    switch (arg0->phase) {
        case 0:
            if (arg0->timer == 0) {
                arg0->timer = 0x18;
            }
            arg0->timer = (s16)(arg0->timer - 1);
            if ((s32)(arg0->timer) > 0) {
                return;
            }
            arg0->phase = (s16)(arg0->phase + 1);
            arg0->timer = 0;
            return;
        case 1:
            if ((s32)(arg0->unk_0A) < 5) {
                func_ov005_020ead58();
            } else {
                func_ov005_020ea9c0();
            }
            func_ov005_020e9204(arg0);
            arg0->step  = func_ov005_020e9750;
            arg0->phase = 0;
            arg0->timer = 0;
            return;
    }
}

void func_ov005_020e9a18(BtlArmLockOn* arg0) {

    switch (arg0->phase) {
        case 0:
            BtlSe_PlayAtSubX(0x175, gBattle->partner->position.x);
#ifdef REGION_USA
            if (EasyFade_IsFading() == 0) {
                EasyFade_FadeBothDisplays(FADER_SMOOTH, 0x10, 0x1000);
            }
#else
            EasyFade_FadeBothDisplays(FADER_SMOOTH, 0x10, 0x1000);
#endif
            arg0->phase = (s16)(arg0->phase + 1);
            return;
        case 1:
            if (arg0->timer == 0) {
#ifdef REGION_USA
                if (EasyFade_IsFading() == 0) {
                    EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x800);
                }
#else
                EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x800);
#endif
                func_ov005_020e90dc(arg0);
                arg0->timer = (s16)(arg0->timer + 1);
            }
            if (EasyFade_IsFading() != 0) {
                return;
            }
            arg0->step  = func_ov005_020e9750;
            arg0->phase = 0;
            arg0->timer = 0;
            return;
    }
}

s32 func_ov005_020e9aec(TaskPool* pool, Task* task, void* args) {
    BtlArmLockOn* lockOn = task->data;

    MI_CpuSet(lockOn, 0U, sizeof(BtlArmLockOn));
    lockOn->command = args;
    lockOn->unk_0A  = 0;
    BtlList_Init(&lockOn->lists[0]);
    BtlList_Init(&lockOn->lists[1]);
    func_ov005_020e9560(lockOn);
    lockOn->step  = func_ov005_020e9750;
    lockOn->phase = 0;
    lockOn->timer = 0;
    return 1;
}

s32 func_ov005_020e9b4c(TaskPool* pool, Task* task, void* args) {
    s32 (*temp_r1)(void*);
    BtlArmLockOn* temp_r4;

    temp_r4 = task->data;
    if (temp_r4->step != NULL) {
        temp_r4->step(temp_r4);
    }
    func_ov005_020e95e0(temp_r4);
    return 1;
}

s32 func_ov005_020e9b78(TaskPool* pool, Task* task, void* args) {
    BtlArmLockOn* lockOn = task->data;

    if (gBattle->flags & BATTLE_FLAG_FEAT) {
        return 1;
    }
    if (BtlCmdQueue_IsPartnerJumping() == 0) {
        func_ov005_020e969c(lockOn);
    }
    return 1;
}

s32 func_ov005_020e9bbc(TaskPool* pool, Task* task, void* args) {
    func_ov005_020e9728(task->data);
    return 1;
}

s32 func_ov005_020e9bd0(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov005_020f0248;
    if (BtlMgr_IsStageFrozen(arg3) != 0) {
        return 1;
    }
    return stages.iter[arg3](pool, task, arg2);
}

void func_ov005_020e9c38(BtlArmObs* arg0, void (*arg1)(BtlArmObs*)) {
    arg0->unk_1A8 = arg1;
    arg0->unk_1AC = 0;
    arg0->unk_1AE = 0;
}

// Nonmatching: Instruction matching remains.
void func_ov005_020e9c50(s32 attackId, void* arg1) {
    BattleAttackInfo attack;
    BattleActor*     partner;

    attack = *(BtlHit_GetAttackInfo(attackId));
    if (BtlAbility_IsActive(0x21) != 0) {
        attack.flags.bits.statusEffect = BtlAbility_GetValue(0x21);
    }
    partner = gBattle->partner;
    BtlHit_AttackActor(&attack, &partner->baseArgs, arg1, partner->position.x);
}

#ifdef REGION_USA
void func_ov005_020e9cc8(s32 facing)
#else
void func_ov005_020e9cc8(void)
#endif
{
    BattleEnemyActor* var_r5;

    var_r5 = BtlList_GetHead(&gBattle->enemiesSub);
    if (var_r5 == NULL) {
        return;
    }
    do {
#ifdef REGION_JP
        s32 facing = gBattle->partner->isFlipped == 0 ? 1 : 0;
#endif
        if (BtlMgr_IsTargetOnSide(var_r5, facing) != 0) {
            func_ov005_020e9c50(0x17, var_r5);
        }
        var_r5 = BtlList_GetNext(&var_r5->node);
    } while (var_r5 != NULL);
}

void func_ov005_020e9d28(BtlArmObs* arg0) {

    arg0->actor.zVelocity = 0;
    switch (arg0->unk_1AC) {
        case 0:
            if (arg0->unk_1AE == 0) {
                arg0->unk_1AE = (s16)(arg0->unk_1A4);
            }
            arg0->unk_1AE = (s16)(arg0->unk_1AE - 1);
            if ((s32)(arg0->unk_1AE) > 0) {
                return;
            }
            arg0->unk_1AC = (s16)(arg0->unk_1AC + 1);
            arg0->unk_1AE = 0;
            return;
        case 1:
            arg0->unk_1B4 = 1;
            arg0->unk_1B8 = 1;
            func_ov005_020e9c38(arg0, func_ov005_020e9db0);
            return;
    }
}

void func_ov005_020e9db0(BtlArmObs* arg0) {
    s32 facing;

    if ((s32)(arg0->actor.position.z) < 0) {
        return;
    }
    if (arg0->unk_1B0 == 0) {
        BtlObsMgr_PlaySe(1, arg0->unk_1A0, arg0->actor.position.x);
        if (arg0->unk_1A2 == 0x17) {
#ifdef REGION_USA
            func_ov005_020e9cc8(arg0->facingAtSpawn);
#else
            func_ov005_020e9cc8();
#endif
        } else {
            if (gBattle->partner->isFlipped == 0) {
                facing = 1;
            } else {
                facing = 0;
            }
            if (BtlMgr_IsTargetOnSide(arg0->owner, facing) != 0) {
                func_ov005_020e9c50((s32)(arg0->unk_1A2), arg0->owner);
            }
        }
    }
    func_ov005_020e9c38(arg0, func_ov005_020e9e58);
}

void func_ov005_020e9e58(BtlArmObs* arg0) {
    if (arg0->unk_1AE < 10) {
        arg0->unk_1B8 = !arg0->unk_1B8;
    } else if (arg0->unk_1AE % 3 == 0) {
        arg0->unk_1B8 = 1;
    } else {
        arg0->unk_1B8 = 0;
    }

    if (arg0->unk_1AE > 20) {
        arg0->unk_1B8 = 0;
        arg0->active  = 0;
    } else {
        arg0->unk_1AE++;
    }
}

s32 func_ov005_020e9ed8(TaskPool* pool, Task* task, void* args) {
    const BtlArmObstacleArgs* params = args;
    BtlArmObs*                temp_r4;
#ifdef REGION_USA
    s32 var_r3;
#endif
    const struct BtlArmObstaclePattern* temp_r5;
    u16                                 temp_r1;

    temp_r4 = (BtlArmObs*)((BattleSprite*)task->data);
    MI_CpuSet(temp_r4, 0U, sizeof(*temp_r4));
    BtlObsMgr_InitActor(&temp_r4->actor, params->variant);
#ifdef REGION_USA
    var_r3 = 0;
#endif
    temp_r4->unk_1A0 = (u16)params->variant;
    temp_r4->owner   = params->owner;
    temp_r4->unk_1A4 = (s16)params->attackParam;
    temp_r4->unk_1B0 = (s32)params->delay;
    temp_r4->unk_1B4 = 0;
    temp_r4->unk_1B8 = 0;
#ifdef REGION_USA
    if (gBattle->partner->isFlipped == 0) {
        var_r3 = 1;
    }
    temp_r4->facingAtSpawn = var_r3;
#endif
    temp_r4->active           = 1;
    temp_r4->actor.position.x = (s32)params->position.x;
    temp_r4->actor.position.y = (s32)params->position.y;
    temp_r4->actor.position.z = -0x80000;
    func_ov005_020e9c38(temp_r4, func_ov005_020e9d28);
    temp_r1 = temp_r4->unk_1A0;
    temp_r5 = &data_ov005_020f0288[temp_r1];
    BtlSprite_LoadDirect(params->engine, (void*)temp_r4, (void*)&Iden_BtlPly02, (s32)data_ov005_020f0288[temp_r1].unk0,
                         (u16)(s32)temp_r5->unk2, (u16)(s32)temp_r5->unk4, (u16)(s32)temp_r5->unk6, (u16)(s32)temp_r5->unk8);
    BtlSprite_SetAnim((void*)temp_r4, temp_r5->unk8, 0);
    BtlHit_LoadSpark(params->engine, &temp_r4->sprites[1], temp_r5->unkA);
    temp_r4->unk_1A2 = (u16)temp_r5->unkC;
    BtlSprite_LoadDirect(params->engine, (void*)&temp_r4->sprites[2], (void*)&Iden_BtlPly02, 0x1F, 0x21U, 0x20U, 0x2CU, 0U);
    BtlSprite_SetAnim((void*)&temp_r4->sprites[2], 0U, 1);
    BtlSprite_SetPriority(&temp_r4->sprites[2], 0);
    BtlSe_PlayAtSubX(0x16A, temp_r4->actor.position.x);
    return 1;
}

s32 func_ov005_020ea078(TaskPool* pool, Task* task, void* args) {
    BtlArmObs* temp_r4;
    s32 (*temp_r1)(BattleSprite*);

    temp_r4 = (BtlArmObs*)((BattleSprite*)task->data);
    if (gBattle->flags & (BATTLE_FLAG_SPECIAL | BATTLE_FLAG_FEAT)) {
        return 0;
    }
    temp_r1 = ((s32(*)(BattleSprite*))temp_r4->unk_1A8);
    if (temp_r1 != NULL) {
        temp_r1(&temp_r4->sprites[0]);
    }
    BtlActor_UpdatePhysics((void*)&temp_r4->actor);
    if (temp_r4->unk_1B4 != 0) {
        if (SpriteMgr_IsAnimationFinished((void*)&temp_r4->sprites[2]) != 0) {
            temp_r4->unk_1B4 = 0;
        }
        BtlSprite_Update((void*)&temp_r4->sprites[2]);
    }
    BtlSprite_Update((void*)temp_r4);
    BtlSprite_Update((void*)&temp_r4->sprites[1]);
    return (temp_r4->active);
}

s32 func_ov005_020ea0fc(TaskPool* pool, Task* task, void* args) {
    BtlArmObs* temp_r4;
    s32        temp_r1;
    s32        var_r0;

    temp_r4 = (BtlArmObs*)((BattleSprite*)task->data);
    if (temp_r4->unk_1B8 != 0) {
        BtlActor_Render((void*)&temp_r4->actor, (void*)temp_r4);
        BtlHit_DrawSparkOnActor(&temp_r4->sprites[1], &temp_r4->actor);
    }
    if (temp_r4->unk_1B4 != 0) {
        temp_r1 = temp_r4->actor.position.x;
        if ((temp_r4->sprites[2].sprite.bits_0_1) == 1) {
            var_r0 = BtlStage_ToScreenX(1, temp_r1);
        } else {
            var_r0 = BtlStage_ToScreenX(0, temp_r1);
        }
        BtlSprite_SetPosition((void*)&temp_r4->sprites[2], var_r0, 0x60);
        BtlSprite_SetSortKey(&temp_r4->sprites[2], 0x7FFFFFFF - temp_r4->actor.position.y);
        BtlSprite_Render((void*)&temp_r4->sprites[2]);
    }
    return 1;
}

s32 func_ov005_020ea194(TaskPool* pool, Task* task, void* args) {
    BtlArmObs* temp_r4;

    temp_r4 = (BtlArmObs*)((BattleSprite*)task->data);
    BtlSprite_Release((void*)temp_r4);
    BtlSprite_Release((void*)&temp_r4->sprites[1]);
    BtlSprite_Release((void*)&temp_r4->sprites[2]);
    return 1;
}

s32 func_ov005_020ea1bc(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov005_020f0278;
    return stages.iter[arg3](pool, task, arg2);
}

// Nonmatching: Instruction matching remains.
void func_ov005_020ea204(BattleEnemyActor* enemy, u32 arg1, u32 arg2, s16 arg3) {
    BtlArmObstacleArgs params;
    s16                temp_r0;
    s16                temp_r1_2;
    u32                temp_r1;

    switch (arg1) {
        default:
        case 0:
            params.variant = arg2 % 3;
            break;
        case 4:
            params.variant = 7;
            break;
        case 3:
            params.variant = 6;
            break;
        case 2:
            params.variant = 5;
            break;
        case 1:
            temp_r1        = arg2 >> 0x1F;
            params.variant = (s32)arg2 % 2 + 3;
            break;
    }
    params.attackParam = arg3;
    params.owner       = enemy;
    params.engine      = 1;
    params.position.x =
        enemy->actor.position.x + (((0 - enemy->actor.radius) + RNG_Next((enemy->actor.radius * 2) + 1)) << 0xC);
    temp_r0           = enemy->actor.radius;
    temp_r1_2         = enemy->actor.radius;
    params.position.y = enemy->actor.position.y + (((0 - ((temp_r1_2 / 2))) + RNG_Next((((temp_r0 / 2)) * 2) + 1)) << 0xC);
    params.delay      = 0;
    EasyTask_CreateTask(&gBattle->subPool, &data_ov005_020f026c, NULL, 0, NULL, &params);
}

// Nonmatching: Instruction matching remains.
void func_ov005_020ea33c(void) {
    BtlArmObstacleArgs params;
    s32                temp_r0;
    s32                temp_r1;

    params.variant     = RNG_Next(2U) + 8;
    params.attackParam = 0;
    params.owner       = 0;
    params.delay       = 0;
    params.engine      = 1;
    temp_r1            = gBattle->stages[1].width;
    temp_r0            = temp_r1 >> 1;
    if (gBattle->partner->isFlipped == 0) {
        params.position.x = (s32)(temp_r1 + ((u32)temp_r0 >> 0x1E)) >> 2;
    } else {
        params.position.x = ((s32)(temp_r1 + ((u32)temp_r0 >> 0x1E)) >> 2) * 3;
    }
    params.position.y = (gBattle->stages[1].height / 2);
    EasyTask_CreateTask(&gBattle->subPool, &data_ov005_020f026c, NULL, 0, NULL, &params);
}

void func_ov005_020ea3fc(BtlArmLaser* arg0) {
    BattleActor* partner;

    if (arg0->unk_D0 == 0) {
        partner = gBattle->partner;
        BtlHit_AttackActor(BtlHit_GetAttackInfo(0x1A), &partner->baseArgs, arg0->unk_C0, partner->position.x);
        arg0->unk_D0 = (s16)(arg0->unk_D0 + 1);
    }
    if (SpriteMgr_IsAnimationFinished((void*)((void*)&arg0->sprites[1])) != 0) {
        arg0->unk_D4 = 0;
    }
}

// Nonmatching: Instruction matching remains.
s32 func_ov005_020ea460(TaskPool* pool, Task* task, void* args) {
    BattleActor* owner = args;
    BtlArmLaser* laser;

    laser = (BtlArmLaser*)((BattleSprite*)task->data);
    MI_CpuSet(laser, 0U, 0xD8U);
    laser->unk_C0 = args;
    laser->unk_C4 = owner->position.x;
    laser->unk_C8 = ((BattleActor*)laser->unk_C0)->position.y;
    laser->unk_D4 = 1;
    laser->unk_CC = func_ov005_020ea3fc;
    laser->unk_D0 = 0;
    laser->unk_D2 = 0;
    BtlSprite_LoadFromTable(1, (void*)laser, (void*)&Iden_BtlPly02, data_ov005_020f0330, 0U, 0x2CU, 0x10U);
    BtlSprite_SetAnimFromTable((void*)laser, 0U, 1);
    BtlSprite_LoadFromTable(1, (void*)&laser->sprites[1], (void*)&Iden_BtlPly02, data_ov005_020f0330, 1U, 0x2CU, 0x34U);
    BtlSprite_SetAnimFromTable((void*)&laser->sprites[1], 1U, 1);
    BtlSe_PlayAtSubX(0x167, laser->unk_C4);
    return 1;
}

s32 func_ov005_020ea548(TaskPool* pool, Task* task, void* args) {
    BtlArmLaser*        laser;
    BtlArmLaserCallback temp_r1;

    laser = (BtlArmLaser*)((BattleSprite*)task->data);
    if (gBattle->flags & (BATTLE_FLAG_SPECIAL | BATTLE_FLAG_FEAT)) {
        return 0;
    }
    temp_r1 = laser->unk_CC;
    if (temp_r1 != NULL) {
        temp_r1(laser);
    }
    BtlSprite_Update((void*)laser);
    BtlSprite_Update((void*)&laser->sprites[1]);
    return (laser->unk_D4);
}

s32 func_ov005_020ea59c(TaskPool* pool, Task* task, void* args) {
    BtlArmLaser* laser;
    s32          temp_r4;
    s32          temp_r5;

    laser   = (BtlArmLaser*)((BattleSprite*)task->data);
    temp_r5 = BtlStage_ToScreenX(1, laser->unk_C4);
    temp_r4 = BtlStage_ToScreenY(1, laser->unk_C8, 0);
    BtlSprite_SetPosition((void*)laser, temp_r5, 0x60);
    BtlSprite_SetSortKey(&laser->sprites[0], 0x7FFFFFFD - laser->unk_C8);
    BtlSprite_Render((void*)laser);
    BtlSprite_SetPosition((void*)&laser->sprites[1], temp_r5, temp_r4);
    BtlSprite_SetSortKey(&laser->sprites[1], 0x7FFFFFFE - laser->unk_C8);
    BtlSprite_Render((void*)&laser->sprites[1]);
    return 1;
}

s32 func_ov005_020ea628(TaskPool* pool, Task* task, void* args) {
    BtlArmLaser* laser;

    laser = (BtlArmLaser*)((BattleSprite*)task->data);
    BtlSprite_Release((void*)laser);
    BtlSprite_Release((void*)&laser->sprites[1]);
    return 1;
}

s32 func_ov005_020ea648(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov005_020f0320;
    return stages.iter[arg3](pool, task, arg2);
}

void func_ov005_020ea690(void* arg0) {
    EasyTask_CreateTask(&gBattle->commonPool, &data_ov005_020f0314, NULL, 0, NULL, (void*)arg0);
}

// Nonmatching: Instruction matching remains.
void func_ov005_020ea6d0(BtlArmAngel* arg0, s32 arg1, s32 arg2) {
    s32 var_r1;
    s32 var_r4;

    if (arg2 != 0) {
        var_r4 = 0x40;
    } else {
        var_r4 = 0xC0;
    }
    BtlSprite_LoadDirect(1, (void*)&arg0->sprites[0], (void*)&Iden_BtlPly02, 0x25, 0x27, 0x26, 0x2C, (u16)arg1);
    BtlSprite_SetAnim((void*)&arg0->sprites[0], (u16)arg1, 1);
    if (arg2 == 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    BtlSprite_SetFlip((void*)&arg0->sprites[0], var_r1);
    BtlSprite_SetPriority(&arg0->sprites[0], 0);
    BtlSprite_SetPosition((void*)&arg0->sprites[0], var_r4, 0x60);
    BtlSprite_SetSortKey(&arg0->sprites[0], 0);
}

// Nonmatching: Instruction matching remains.
void func_ov005_020ea774(BtlArmAngel* arg0) {
    BattleAttackInfo  attack;
    BattleActor*      partner;
    BattleEnemyActor* var_r6;

    attack = *(BtlHit_GetAttackInfo(0x19));
    if (BtlAbility_IsActive(0x21) != 0) {
        attack.flags.bits.statusEffect = BtlAbility_GetValue(0x21);
    }
    partner = gBattle->partner;
    var_r6  = BtlList_GetHead(&gBattle->enemiesSub);
    if (var_r6 != NULL) {
        do {
            BtlHit_AttackActor(&attack, &partner->baseArgs, &var_r6->actor, partner->position.x);
            var_r6 = BtlList_GetNext(&var_r6->node);
        } while (var_r6 != NULL);
    }
    if (SpriteMgr_IsAnimationFinished((void*)arg0) != 0) {
        arg0->unk_188 = 0;
    }
}

s32 func_ov005_020ea82c(TaskPool* pool, Task* task, void* args) {
    BtlArmAngel* angel;

    angel = task->data;
    MI_CpuSet(angel, 0U, 0x18CU);
    angel->unk_188 = 1;
    angel->unk_180 = func_ov005_020ea774;
    angel->unk_184 = 0;
    angel->unk_186 = 0;
    func_ov005_020ea6d0(angel, 0, 1);
    func_ov005_020ea6d0((void*)&angel->sprites[1], 0, 0);
    func_ov005_020ea6d0((void*)&angel->sprites[2], 1, 1);
    func_ov005_020ea6d0((void*)&angel->sprites[3], 1, 0);
    BtlSe_Play(0x169);
    return 1;
}

s32 func_ov005_020ea8b4(TaskPool* pool, Task* task, void* args) {
    BtlArmAngel* angel;
    s32 (*temp_r1)(BattleSprite*);

    angel = (BtlArmAngel*)((BattleSprite*)task->data);
    if (gBattle->flags & (BATTLE_FLAG_SPECIAL | BATTLE_FLAG_FEAT)) {
        return 0;
    }
    temp_r1 = ((s32(*)(BattleSprite*))angel->unk_180);
    if (temp_r1 != NULL) {
        temp_r1(&angel->sprites[0]);
    }
    BtlSprite_Update((void*)angel);
    BtlSprite_Update((void*)&angel->sprites[1]);
    BtlSprite_Update((void*)&angel->sprites[2]);
    BtlSprite_Update((void*)&angel->sprites[3]);
    return (angel->unk_188);
}

s32 func_ov005_020ea918(TaskPool* pool, Task* task, void* args) {
    BtlArmAngel* angel;

    angel = (BtlArmAngel*)((BattleSprite*)task->data);
    BtlSprite_Render((void*)angel);
    BtlSprite_Render((void*)&angel->sprites[1]);
    BtlSprite_Render((void*)&angel->sprites[2]);
    BtlSprite_Render((void*)&angel->sprites[3]);
    return 1;
}

s32 func_ov005_020ea948(TaskPool* pool, Task* task, void* args) {
    BtlArmAngel* angel;

    angel = (BtlArmAngel*)((BattleSprite*)task->data);
    BtlSprite_Release((void*)angel);
    BtlSprite_Release((void*)&angel->sprites[1]);
    BtlSprite_Release((void*)&angel->sprites[2]);
    BtlSprite_Release((void*)&angel->sprites[3]);
    return 1;
}

s32 func_ov005_020ea978(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov005_020f034c;
    return stages.iter[arg3](pool, task, arg2);
}

void func_ov005_020ea9c0(void) {
    EasyTask_CreateTask(&gBattle->commonPool, &data_ov005_020f0340, NULL, 0, NULL, NULL);
}

// Nonmatching: Instruction matching remains.
void func_ov005_020eaa00(BtlArmElement* arg0, s32 arg1, s32 arg2) {
    s32 var_r4;

    if (arg2 != 0) {
        var_r4 = 0x40;
    } else {
        var_r4 = 0xC0;
    }
    BtlSprite_LoadDirect(1, (void*)&arg0->sprites[0], (void*)&Iden_BtlPly02, 0x22, 0x24, 0x23, 0x2C, (u16)arg1);
    BtlSprite_SetAnim((void*)&arg0->sprites[0], (u16)arg1, 1);
    BtlSprite_SetPriority(&arg0->sprites[0], 0);
    BtlSprite_SetPosition((void*)&arg0->sprites[0], var_r4, 0x60);
}

// Nonmatching: Instruction matching remains.
void func_ov005_020eaa84(BtlArmElement* arg0) {
    BattleAttackInfo  attack;
    BattleActor*      partner;
    BattleEnemyActor* var_r6;

    attack = *(BtlHit_GetAttackInfo(0x18));
    if (BtlAbility_IsActive(0x21) != 0) {
        attack.flags.bits.statusEffect = BtlAbility_GetValue(0x21);
    }
    partner = gBattle->partner;
    var_r6  = BtlList_GetHead(&gBattle->enemiesSub);
    if (var_r6 != NULL) {
        do {
#ifdef REGION_USA
            s32 facing = arg0->unk_308;
#else
            s32 facing = gBattle->partner->isFlipped == 0 ? 1 : 0;
#endif
            if (BtlMgr_IsTargetOnSide(var_r6, facing) != 0) {
                BtlHit_AttackActor(&attack, &partner->baseArgs, &var_r6->actor, partner->position.x);
            }
            var_r6 = BtlList_GetNext(&var_r6->node);
        } while (var_r6 != NULL);
    }
    if (SpriteMgr_IsAnimationFinished((void*)((void*)&arg0->sprites[3])) != 0) {
        arg0->unk_30C = 0;
    }
}

s32 func_ov005_020eab50(TaskPool* pool, Task* task, void* args) {
    s32            var_r0;
    s32            var_r1;
    BtlArmElement* element;

    element = task->data;
    MI_CpuSet(element, 0U, 0x310U);
    if (gBattle->partner->isFlipped == 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    element->unk_308 = var_r0;
    element->unk_30C = 1;
    element->unk_300 = func_ov005_020eaa84;
    element->unk_304 = 0;
    element->unk_306 = 0;
    func_ov005_020eaa00(element, 2, element->unk_308);
    func_ov005_020eaa00((void*)&element->sprites[1], 3, element->unk_308);
    func_ov005_020eaa00((void*)&element->sprites[2], 4, element->unk_308);
    func_ov005_020eaa00((void*)&element->sprites[3], 5, element->unk_308);
    func_ov005_020eaa00((void*)&element->sprites[4], 6, element->unk_308);
    func_ov005_020eaa00((void*)&element->sprites[5], 7, element->unk_308);
    func_ov005_020eaa00((void*)&element->sprites[6], 8, element->unk_308);
    func_ov005_020eaa00((void*)&element->sprites[7], 9, element->unk_308);
    if (element->unk_308 != 0) {
        var_r1 = 0x40;
    } else {
        var_r1 = 0xC0;
    }
    BtlSe_PlayPanned(SEIDX_SE_JOSHUA_BEAM_ANGEL, var_r1);
    return 1;
}

s32 func_ov005_020eac54(TaskPool* pool, Task* task, void* args) {
    BtlArmElement* element = task->data;

    if (gBattle->flags & (BATTLE_FLAG_SPECIAL | BATTLE_FLAG_FEAT)) {
        return 0;
    }
    if (element->unk_300 != NULL) {
        element->unk_300(element);
    }
    for (s32 i = 0; i < 8; i++) {
        BtlSprite_Update(&element->sprites[i]);
    }
    return element->unk_30C;
}

s32 func_ov005_020eacb8(TaskPool* pool, Task* task, void* args) {
    BtlArmElement* element = task->data;

    for (s32 i = 0; i < 8; i++) {
        BtlSprite_Render(&element->sprites[i]);
    }
    return 1;
}

s32 func_ov005_020eace4(TaskPool* pool, Task* task, void* args) {
    BtlArmElement* element = task->data;

    for (s32 i = 0; i < 8; i++) {
        BtlSprite_Release(&element->sprites[i]);
    }
    return 1;
}

s32 func_ov005_020ead10(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov005_020f0368;
    return stages.iter[arg3](pool, task, arg2);
}

void func_ov005_020ead58(void) {
    EasyTask_CreateTask(&gBattle->commonPool, &data_ov005_020f035c, NULL, 0, NULL, NULL);
}

void func_ov005_020ead98(BtlCmdNum* arg0, BtlCmdNumCallback arg1) {
    arg0->state  = arg1;
    arg0->unk_7A = 0;
    arg0->unk_78 = 0;
}

void func_ov005_020eadac(BattleSprite* sprite, u16 arg1) {
    BattleSpriteAnimation animation;

    BtlSprite_InitAnim(&animation.anim, 1, &Iden_BtlCmd);
    animation.anim.unk_18     = 2;
    animation.anim.packIndex  = 3;
    animation.anim.bits_10_11 = 0;
    animation.anim.unk_1C     = 4;
    animation.anim.unk_26     = 5;
    animation.anim.unk_28     = 6;
    animation.anim.unk_20     = 7;
    animation.anim.animIndex  = arg1 + 1;
    animation.animTable       = 0;
    BtlSprite_Load(sprite, &animation);
    BtlSprite_SetAnim((void*)((BattleSprite*)sprite), arg1, 0);
    BtlSprite_SetPriority((BattleSprite*)sprite, 0);
    BtlSprite_SetSortKey((BattleSprite*)sprite, 2);
}

void func_ov005_020eae58(BtlNumberCard* card, u32 arg1) {
    s32 var_r3;
    u16 temp_r2;

    temp_r2 = card->variant;
    var_r3  = 0;
    switch (temp_r2) {
        case 1:
            if (card->number == arg1) {
                var_r3 = 1;
            }
            break;
        case 0:
            if ((u32)(card->number) < arg1) {
                var_r3 = 1;
            }
            break;
        case 2:
            if ((u32)(card->number) > arg1) {
                var_r3 = 1;
            }
            break;
    }
    if (var_r3 != 0) {
        card->flags = (u16)(card->flags | NUMBER_CARD_CORRECT);
    }
    card->flags  = (u16)(card->flags | NUMBER_CARD_ANSWERED);
    card->number = (u16)arg1;
}

s32 func_ov005_020eaecc(void) {
    BtlNumberCard*    card;
    BtlNumberCardMgr* mgr;
    u16               flags;

    mgr  = (BtlNumberCardMgr*)BtlCmdDeck_GetPartnerData();
    card = func_ov005_020e74c4(mgr, mgr->index);
    if (card != 0) {
        flags = card->flags;
        if (!(flags & NUMBER_CARD_ANSWER_ANIM_DONE) && (flags & NUMBER_CARD_ANSWERED)) {
            return 0;
        }
    }
    return 1;
}

s32 func_ov005_020eaf04(void) {
    BtlNumberCard*    card;
    BtlNumberCardMgr* mgr;
    s32               var_r5;

    mgr    = (BtlNumberCardMgr*)BtlCmdDeck_GetPartnerData();
    var_r5 = 0;
    card   = func_ov005_020e74c4(mgr, mgr->index);
    if ((card != 0) && (card->flags & NUMBER_CARD_CORRECT)) {
        var_r5 = BtlCmdDeck_AddProgress(1, card->x);
    }
    mgr->index = (s16)(mgr->index + 1);
    return var_r5;
}

void func_ov005_020eaf54(BtlCmdNum* arg0) {
    BtlNumberCard*    card;
    BtlNumberCardMgr* mgr;
    s16               temp_r0_2;
    BtlNumberCard*    temp_r4;

    mgr     = (BtlNumberCardMgr*)BtlCmdDeck_GetPartnerData();
    card    = func_ov005_020e74c4(mgr, mgr->index);
    temp_r4 = card;
    if (arg0->unk_78 == 0) {
        arg0->unk_78 = 0x10;
    }
    temp_r0_2 = arg0->unk_78;
    if ((s32)temp_r0_2 > 0) {
        if (temp_r4 != NULL) {
            func_020265d4((void*)&arg0->unk_64, temp_r4->x << 0xC, (u16)temp_r0_2);
            func_020265d4((void*)&arg0->unk_68, temp_r4->y << 0xC, (u16)(arg0->unk_78));
        }
        arg0->unk_78 = (s16)(arg0->unk_78 - 1);
    }
    if ((s32)(arg0->unk_78) > 0) {
        return;
    }
    if (temp_r4 != NULL) {
        arg0->unk_80 = 0;
        func_ov005_020eae58(temp_r4, (u32)(arg0->unk_00));
        func_ov005_020ead98(arg0, func_ov005_020eb018);
        return;
    }
    func_ov005_020ead98(arg0, func_ov005_020eb0b4);
}

void func_ov005_020eb018(BtlCmdNum* arg0) {

    switch (arg0->unk_7A) {
        case 0:
            if (func_ov005_020eaecc() == 0) {
                return;
            }
            arg0->unk_7A = (s16)(arg0->unk_7A + 1);
            return;
        case 1:
            if (func_ov005_020eaf04() == 0) {
                arg0->unk_84 = 0;
                return;
            }
            EasyFade_FadeBothDisplays(FADER_SMOOTH, 0x10, 0x1000);
            arg0->unk_7A = (s16)(arg0->unk_7A + 1);
            arg0->unk_78 = 0;
            return;
        case 2:
            EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x1000);
            arg0->unk_84 = 0;
            return;
    }
}

void func_ov005_020eb0b4(BtlCmdNum* arg0) {
    s32 temp_r0_2;
    s32 temp_r1;

    switch (arg0->unk_7A) {
        case 0:
            BtlSprite_SetAnim((void*)((void*)&arg0->sprite), (u16)(arg0->unk_00 + 0x14), 0);
            arg0->unk_7A = (s16)(arg0->unk_7A + 1);
            return;
        case 1:
            temp_r1      = arg0->unk_70 + 0x800;
            arg0->unk_70 = temp_r1;
            temp_r0_2    = arg0->unk_6C + temp_r1;
            arg0->unk_6C = temp_r0_2;
            if (temp_r0_2 >= 0x20000) {
                arg0->unk_84 = 0;
            }
            return;
    }
}

s32 func_ov005_020eb128(TaskPool* pool, Task* task, void* args) {
    BtlCmdNumArgs* numberArgs = args;
    BtlCmdNum*     number;

    number = task->data;
    MI_CpuSet(number, 0U, 0x88U);
    number->unk_7C = 0;
    number->unk_80 = 1;
    number->unk_84 = 1;
    number->unk_00 = numberArgs->number;
    number->unk_64 = numberArgs->x;
    number->unk_68 = numberArgs->y;
    number->unk_6C = 0;
    number->unk_70 = 0;
    func_ov005_020eadac((void*)&number->sprite, numberArgs->number * 2);
    func_ov005_020ead98(number, func_ov005_020eaf54);
    return 1;
}

s32 func_ov005_020eb1a4(TaskPool* pool, Task* task, void* args) {
    BtlCmdNumCallback callback;
    BtlCmdNum*        number;

    number = task->data;
#ifdef REGION_USA
    if (gBattle->flags & (BATTLE_FLAG_SPECIAL | BATTLE_FLAG_FEAT)) {
        return 0;
    }
#endif
    callback = number->state;
    if (callback != NULL) {
        callback(number);
    }
    BtlSprite_Update(&number->sprite);
    return number->unk_84;
}

s32 func_ov005_020eb1f0(TaskPool* pool, Task* task, void* args) {
    BtlCmdNum* number;

    number = task->data;
    if (number->unk_80 != 0) {
        BtlSprite_SetPosition((void*)((void*)&number->sprite), (s32)(number->unk_64 * 0x10) >> 0x10,
                              (s32)((number->unk_68 + number->unk_6C) * 0x10) >> 0x10);
        BtlSprite_Render((void*)((void*)&number->sprite));
    }
    return 1;
}

s32 func_ov005_020eb23c(TaskPool* pool, Task* task, void* args) {
    BtlCmdNum* number = task->data;
    BtlSprite_Release(&number->sprite);
    return 1;
}

s32 func_ov005_020eb254(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov005_020f0384;

#ifdef REGION_JP
    if (BtlMgr_IsStageFrozen(arg3)) {
        return 1;
    }
#endif
    return stages.iter[arg3](pool, task, arg2);
}

void func_ov005_020eb29c(s32 number, s32 x, s32 y) {
    BtlCmdNumArgs args;

    args.x      = x;
    args.y      = y;
    args.number = (s16)number;
    EasyTask_CreateTask(&gBattle->commonPool, &data_ov005_020f0378, NULL, 0, NULL, &args);
}

// Nonmatching: Instruction matching remains.
void func_ov005_020eb2ec(BattleSprite* sprite, s32 arg1, s32 arg2) {
    BattleSpriteAnimation animation;

    BtlSprite_InitAnim(&animation.anim, 1, &Iden_BtlCmd);
    animation.animTable       = data_ov005_020f03b0;
    animation.anim.unk_18     = 2;
    animation.anim.packIndex  = 3;
    animation.anim.bits_10_11 = 1;
    animation.anim.unk_1C     = (s16)data_ov005_020f03b0[arg1].charDataIndex;
    animation.anim.unk_1E     = arg2 << 5;
    animation.anim.unk_26     = (s16)data_ov005_020f03b0[arg1].cellDataIndex;
    animation.anim.unk_28     = (s16)data_ov005_020f03b0[arg1].animDataIndex;
    animation.anim.unk_20     = 7;
    animation.anim.animIndex  = data_ov005_020f03b0[arg1].animIndex + 1;
    BtlSprite_Load(sprite, &animation);
    BtlSprite_SetPriority((BattleSprite*)sprite, 0);
}

void func_ov005_020eb3b0(BtlNumberCardMgr* mgr, s16 arg1, s16 arg2, s16 arg3) {
    BtlNumberCard* card;

    card          = &mgr->cards[arg1];
    card->number  = 0xFFFF;
    card->x       = arg2;
    card->y       = arg3;
    card->index   = arg1;
    card->visible = 1;
    card->phase   = 0;
    card->timer   = 0;
    card->z       = 0;
    card->delay   = (s16)(card->index * 0x10);
    func_ov005_020eb2ec(&card->face, 0, 0x10);
    func_ov005_020eb2ec(&card->back, 0xA, 0x14);
    BtlSprite_SetAnimFromTable(&card->face, 0U, 0);
    BtlSprite_SetPosition(&card->face, (s32)arg2, (s32)arg3);
    BtlSprite_SetSortKey(&card->face, 4);
    BtlSprite_SetAnimFromTable(&card->back, 0xAU, 0);
    BtlSprite_SetPosition(&card->back, (s32)(s16)(arg2 + 7), (s32)(s16)(arg3 + 7));
    BtlSprite_SetSortKey(&card->back, 2);
    BtlList_Append(&mgr->list, &card->node, card);
}

// Nonmatching: Instruction matching remains.
void func_ov005_020eb4a4(BtlNumberCard* arg0) {

    switch (arg0->visible) {
        default:
            return;
        case 0:
            if (arg0->timer == 0) {
                BtlSprite_SetAnimFromTable(&arg0->face, 0xDU, 1);
                arg0->timer = (s16)(arg0->timer + 1);
            }
            if (SpriteMgr_IsAnimationFinished(&arg0->face.sprite) == 0) {
                return;
            }
            arg0->visible = 1;
            arg0->timer   = 0;
            return;
        case 1:
            if (arg0->timer == 0) {
                BtlSprite_SetAnimFromTable(&arg0->face, (u16)(arg0->number), 0);
                arg0->timer = (s16)(arg0->timer + 1);
            }
            if (!(arg0->flags & NUMBER_CARD_ANSWERED)) {
                return;
            }
            BtlSprite_SetAnimFromTable(&arg0->face, (u16)(arg0->number + 0x17), 1);
            arg0->visible = 2;
            arg0->timer   = 0;
            return;
        case 2:
            if (SpriteMgr_IsAnimationFinished(&arg0->face.sprite) == 0) {
                return;
            }
            BtlSprite_SetAnimFromTable(&arg0->face, (u16)(arg0->number + 0x21), 1);
            arg0->flags   = (u16)(arg0->flags | NUMBER_CARD_ANSWER_ANIM_DONE);
            arg0->visible = 3;
            return;
        case 3:
        case 4:
            return;
    }
}

// Nonmatching: Instruction matching remains.
void func_ov005_020eb5d0(BtlNumberCard* arg0) {
    u16 flags;

    switch (arg0->phase) {
        default:
            return;
        case 0:
            BtlSprite_SetAnimFromTable(&arg0->back, (u16)(arg0->variant + 0xA), 0);
            arg0->flags = (u16)(arg0->flags | NUMBER_CARD_SHOW_BACK);
            arg0->phase = (s16)(arg0->phase + 1);
            return;
        case 1:
            flags = arg0->flags;
            if (!(flags & NUMBER_CARD_ANSWERED)) {
                return;
            }
            if (flags & NUMBER_CARD_CORRECT) {
                BtlSprite_SetAnimFromTable(&arg0->back, 0x36U, 1);
                arg0->phase = (s16)(arg0->phase + 1);
                return;
            }
            arg0->flags = (u16)(flags & ~NUMBER_CARD_SHOW_BACK);
            arg0->phase = 3;
            return;
        case 2:
            if (SpriteMgr_IsAnimationFinished(&arg0->back.sprite) == 0) {
                return;
            }
            BtlSprite_SetAnimFromTable(&arg0->back, 0x37U, 0);
            arg0->phase = (s16)(arg0->phase + 1);
            return;
        case 3:
            return;
    }
}

void func_ov005_020eb6a8(BtlNumberCardMgr* mgr) {
    BtlNumberCard* card;

    card = BtlList_GetHead(&mgr->list);
    if (card == NULL) {
        return;
    }
    do {
        func_ov005_020eb4a4(card);
        func_ov005_020eb5d0(card);
        BtlSprite_Update(&card->face);
        BtlSprite_Update(&card->back);
        BtlCmdDeck_EaseToSine(&card->z, &card->delay);
        card = BtlList_GetNext(&card->node);
    } while (card != NULL);
}

void func_ov005_020eb6fc(BtlNumberCardMgr* mgr) {
    s16            var_r5;
    BtlNumberCard* card;

    card = BtlList_GetHead(&mgr->list);
    if (card == NULL) {
        return;
    }
    do {
        if (card->flags & NUMBER_CARD_ANSWERED) {
            var_r5 = card->y;
        } else {
            var_r5 = card->y + ((s32)(card->z) >> 0xC);
        }
        BtlSprite_SetPosition(&card->face, (s32)(card->x), (s32)var_r5);
        BtlSprite_Render(&card->face);
        if (card->flags & NUMBER_CARD_SHOW_BACK) {
            BtlSprite_SetPosition(&card->back, (s32)(s16)(card->x + 7), (s32)(s16)(var_r5 + 7));
            BtlSprite_Render(&card->back);
        }
        card = BtlList_GetNext(&card->node);
    } while (card != NULL);
}

void func_ov005_020eb798(BtlNumberCardMgr* mgr) {
    BtlNumberCard* card;

    card = BtlList_GetHead(&mgr->list);
    if (card == NULL) {
        return;
    }
    do {
        BtlSprite_Release(&card->face);
        BtlSprite_Release(&card->back);
        card = BtlList_GetNext(&card->node);
    } while (card != NULL);
}

void func_ov005_020eb7d0(BtlCardNumberTask* task) {
    BtlNumberCard* card;
    card = func_ov005_020e74c4(&task->manager, task->manager.index);
    if (card == 0) {
        return;
    }
    BtlSprite_SetPosition(&task->sprite, (s32)(card->x), (s32)(s16)(card->y + ((s32)(card->z) >> 0xC)));
    BtlSprite_Render(&task->sprite);
}

s32 func_ov005_020eb818(TaskPool* pool, Task* task, void* args) {
    BtlCardNumberTask* temp_r4;

    temp_r4 = (BtlCardNumberTask*)task->data;
    MI_CpuSet(temp_r4, 0U, sizeof(*temp_r4));
    BtlCmdDeck_Init(&temp_r4->effectCmd, 1, &temp_r4->manager);
    if (func_ov005_020e73f0() == 0) {
        BtlCmdDeck_Disable();
    }
    BtlList_Init(&temp_r4->manager.list);
    func_ov005_020eb3b0(&temp_r4->manager, 0, 0xB2, 0x12);
    func_ov005_020eb3b0(&temp_r4->manager, 1, 0x99, 0x12);
    func_ov005_020eb3b0(&temp_r4->manager, 2, 0x80, 0x12);
    func_ov005_020eb3b0(&temp_r4->manager, 3, 0x67, 0x12);
    func_ov005_020eb3b0(&temp_r4->manager, 4, 0x4E, 0x12);
    BtlCmdDeck_DealBoard(0);
    func_ov005_020eb2ec(&temp_r4->sprite, 0x35, 4);
    BtlSprite_SetAnimFromTable(&temp_r4->sprite, 0x35U, 0);
    BtlSprite_SetSortKey(&temp_r4->sprite, 3);
    return 1;
}

s32 func_ov005_020eb8fc(TaskPool* pool, Task* task, void* args) {
    BtlCardNumberTask* temp_r4;

    temp_r4 = (BtlCardNumberTask*)task->data;
    if (!(temp_r4->effectCmd.flags & 1)) {
        func_ov005_020eb6a8(&temp_r4->manager);
        BtlSprite_Update(&temp_r4->sprite);
    }
    return 1;
}

s32 func_ov005_020eb928(TaskPool* pool, Task* task, void* args) {
    BtlCardNumberTask* temp_r4;

    temp_r4 = (BtlCardNumberTask*)task->data;
    if (!(temp_r4->effectCmd.flags & 1)) {
        func_ov005_020eb6fc(&temp_r4->manager);
        func_ov005_020eb7d0(temp_r4);
    }
    return 1;
}

s32 func_ov005_020eb954(TaskPool* pool, Task* task, void* args) {
    BtlCardNumberTask* temp_r4;

    temp_r4 = (BtlCardNumberTask*)task->data;
    func_ov005_020eb798(&temp_r4->manager);
    BtlSprite_Release(&temp_r4->sprite);
    BtlCmdDeck_Save(&temp_r4->effectCmd);
    return 1;
}

s32 func_ov005_020eb97c(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = data_ov005_020f03a0;
    if (BtlMgr_IsStageFrozen(stage) != 0) {
        return 1;
    }
    return stages.iter[stage](pool, task, args);
}

void func_ov005_020eb9e4(BtlFeat10* feat) {
    feat->unk_BC = (s16)(feat->unk_BC + 1);
    feat->unk_BA = 0;
    feat->unk_D0 = 0;
    feat->unk_D2 = 0;
    feat->unk_D4 = 0;
}

void func_ov005_020eba08(BtlFeat10* feat, BtlFeat10State* states, void* arg2) {
    feat->states = states;
    feat->unk_08 = arg2;
}

s32 func_ov005_020eba14(BtlFeat10* feat) {
    feat->unk_BE = 0;
    feat->unk_C0 = 0;
    BtlFeat_SplashEnm_Spawn(4, 0x2D, 0x174);
    PaletteMgr_UnknownLoop((void*)g_PaletteManagers[1]);
    func_ov005_020eb9e4(feat);
    return 0;
}

// Nonmatching: Instruction matching remains.
s32 func_ov005_020eba58(BtlFeat10* feat) {
    typedef struct {
        u16 command, x, delay, variant;
    } Entry;
    typedef struct {
        Entry entries[19];
    } Sequence;
    Sequence script = *(const Sequence*)data_ov005_020f058c;
    u16*     index  = (u16*)&feat->unk_BE;
    u16*     timer  = (u16*)&feat->unk_C0;
    u16      command;
    if (*timer != 0) {
        --*timer;
        return 0;
    }
    command = script.entries[*index].command;
    if ((command & 0xFFF0) != 0xFFF0) {
        func_ov005_020ed0e0(command, script.entries[*index].x << 12, script.entries[*index].variant);
    }
    *timer = script.entries[*index].delay;
    ++*index;
    command = script.entries[*index].command;
    switch (command) {
        case 0xFFFE:
            data_ov005_020f0c20[0] = 0;
            break;
        case 0xEEEE:
            EasyFade_FadeBothDisplays(FADER_LINEAR, 0x10, 0x800);
            ++*index;
            break;
        case 0xFFFD:
            data_ov005_020f0c20[0] = 1;
            break;
    }
    if (script.entries[*index].command == 0xFFFF) {
        func_ov005_020eb9e4(feat);
    }
    return 0;
}

s32 func_ov005_020ebbbc(BtlFeat10* feat) {
    data_ov005_020f0c20[0] = 1;
    PaletteMgr_UnknownLoop((void*)g_PaletteManagers[1]);
    return 1;
}

s32 func_ov005_020ebbe8(BtlFeat10* feat) {
    feat->unk_BE = 0xA;
    func_ov005_020eb9e4(feat);
    return 2;
}

s32 func_ov005_020ebc00(BtlFeat10* feat) {
    feat->unk_BE = 0x1E;
    func_ov005_020eb9e4(feat);
    return 2;
}

s32 func_ov005_020ebc18(BtlFeat10* feat) {
    feat->unk_BE = 0x3C;
    func_ov005_020eb9e4(feat);
    return 2;
}

s32 func_ov005_020ebc30(BtlFeat10* feat) {
    u16 temp_r1;

    temp_r1 = *(u16*)&feat->unk_BE;
    if (temp_r1 != 0) {
        *(u16*)&feat->unk_BE = (u16)(temp_r1 - 1);
    } else {
        func_ov005_020eb9e4(feat);
    }
    return 0;
}

s32 func_ov005_020ebc54(BtlFeat10* feat) {
    EasyFade_FadeBothDisplays(FADER_LINEAR, 0x10, 0x1000);
    func_ov005_020eb9e4(feat);
    return 0;
}

// Nonmatching: Instruction matching remains.
void func_ov005_020ebc7c(BtlFeat10* feat) {
    Data* temp_r0;
    Data* temp_r0_2;
    Data* temp_r2;
    Data* temp_r2_4;
    void* var_r1;
    void* var_r1_2;
    void* var_r4;
    void* var_r4_2;
    void* var_r5;
    void* var_r5_2;

    g_DisplaySettings.engineState[0].bgSettings[1].priority = 2;
    g_DisplaySettings.controls[0].layers                    = g_DisplaySettings.controls[0].layers & ~4 & ~8;
    switch (g_DisplaySettings.engineState[0].bgSettings[1].bgMode) {
        default:
            break;
        case DISPLAY_BGMODE_AFFINE:
        case DISPLAY_BGMODE_PLTT:
        case DISPLAY_BGMODE_BMP256:
        case DISPLAY_BGMODE_BMPDIRECT:
        case DISPLAY_BGMODE_BMPLARGE:
            g_DisplaySettings.engineState[0].bgAffines[1].unk_14 = 1;
            break;
    }
    g_DisplaySettings.engineState[0].bgOffsets[1].hOffset   = 0;
    g_DisplaySettings.engineState[0].bgOffsets[1].vOffset   = 0;
    g_DisplaySettings.engineState[1].bgSettings[1].priority = 2;
    g_DisplaySettings.controls[1].layers                    = g_DisplaySettings.controls[1].layers & ~4 & ~8;
    switch (g_DisplaySettings.engineState[1].bgSettings[1].bgMode) {
        default:
            break;
        case DISPLAY_BGMODE_AFFINE:
        case DISPLAY_BGMODE_PLTT:
        case DISPLAY_BGMODE_BMP256:
        case DISPLAY_BGMODE_BMPDIRECT:
        case DISPLAY_BGMODE_BMPLARGE:
            g_DisplaySettings.engineState[1].bgAffines[1].unk_14 = 1;
            break;
    }
    g_DisplaySettings.engineState[1].bgOffsets[1].hOffset = 0;
    g_DisplaySettings.engineState[1].bgOffsets[1].vOffset = 0;
    feat->unk_10                                          = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial2, 1, 0);
    feat->unk_0C                                          = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial2, 2, 0);
    temp_r2                                               = feat->unk_10;
    var_r1                                                = Data_GetPackEntryData(temp_r2, 3);
    var_r4                                                = Data_GetPackEntryData(temp_r2, 4);
    temp_r0                                               = feat->unk_0C;
    var_r5                                                = Data_GetPackEntryData(temp_r0, 2);
    feat->unk_14                                          = BgResMgr_AllocChar32(g_BgResourceManagers[0], var_r1,
                                                                                 g_DisplaySettings.engineState[0].bgSettings[1].charBase, 0, 0x7B60);
    feat->unk_1C =
        BgResMgr_AllocScreen(g_BgResourceManagers[0], var_r4, g_DisplaySettings.engineState[0].bgSettings[1].screenBase,
                             g_DisplaySettings.engineState[0].bgSettings[1].screenSizeText);
    feat->unk_24 = PaletteMgr_AllocPalette((void*)(g_PaletteManagers[0]), (void*)var_r5, 0U, 0, 1U);
    PaletteMgr_Flush((void*)(g_PaletteManagers[0]), (void*)feat->unk_24);
    temp_r2_4    = feat->unk_10;
    var_r1_2     = Data_GetPackEntryData(temp_r2_4, 1);
    var_r5_2     = Data_GetPackEntryData(temp_r2_4, 2);
    temp_r0_2    = feat->unk_0C;
    var_r4_2     = Data_GetPackEntryData(temp_r0_2, 1);
    feat->unk_18 = BgResMgr_AllocChar32(g_BgResourceManagers[1], var_r1_2,
                                        g_DisplaySettings.engineState[1].bgSettings[1].charBase, 0, 0x7B60);
    feat->unk_20 =
        BgResMgr_AllocScreen(g_BgResourceManagers[1], var_r5_2, g_DisplaySettings.engineState[1].bgSettings[1].screenBase,
                             g_DisplaySettings.engineState[1].bgSettings[1].screenSizeText);
    feat->unk_28 = PaletteMgr_AllocPalette((void*)g_PaletteManagers[1], (void*)var_r4_2, 0U, 0, 1U);
    PaletteMgr_Flush((void*)g_PaletteManagers[1], (void*)feat->unk_28);
    feat->unk_2C = 0;
}

s32 func_ov005_020ebf4c(TaskPool* pool, Task* task, void* args) {
    BtlFeat10* feat;

    feat = task->data;
    MI_CpuSet(feat, 0U, 0xD8U);
    data_ov005_020f0c20[0] = 0;
    func_ov005_020ec97c(&gBattle->specialPool, 0, 0);
    func_ov005_020ec97c(&gBattle->specialPool, 1, 0);
    func_0203aafc(3, G2_GetBG1CharPtr(), 0, 0x10000);
    func_0203aafc(3, G2S_GetBG1CharPtr(), 0, 0x10000);
    feat->unk_30 = BtlList_GetHead(&gBattle->enemiesMain);
    feat->unk_34 = BtlList_GetHead(&gBattle->enemiesSub);
    func_ov005_020ebc7c(feat);
    EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x800);
    func_ov005_020eba08(feat, data_ov005_020f08c0, data_ov005_020f08e8);
    return 1;
}

// Nonmatching: Instruction matching remains.
s32 func_ov005_020ec044(TaskPool* pool, Task* task, void* args) {
    s32        temp_r0;
    s32        temp_r2;
    BtlFeat10* feat;

    feat = task->data;
    if (feat->states[feat->unk_BC] == 0) {
        return 0;
    }
    temp_r2      = feat->unk_2C + 0x6000;
    feat->unk_2C = temp_r2;
    switch (g_DisplaySettings.engineState[0].bgSettings[1].bgMode) {
        default:
            break;
        case DISPLAY_BGMODE_AFFINE:
        case DISPLAY_BGMODE_PLTT:
        case DISPLAY_BGMODE_BMP256:
        case DISPLAY_BGMODE_BMPDIRECT:
        case DISPLAY_BGMODE_BMPLARGE:
            g_DisplaySettings.engineState[0].bgAffines[1].unk_14 = 1;
            break;
    }
    g_DisplaySettings.engineState[0].bgOffsets[1].vOffset = temp_r2;
    g_DisplaySettings.engineState[0].bgOffsets[1].hOffset = 0;
    switch (g_DisplaySettings.engineState[1].bgSettings[1].bgMode) {
        default:
            break;
        case DISPLAY_BGMODE_AFFINE:
        case DISPLAY_BGMODE_PLTT:
        case DISPLAY_BGMODE_BMP256:
        case DISPLAY_BGMODE_BMPDIRECT:
        case DISPLAY_BGMODE_BMPLARGE:
            g_DisplaySettings.engineState[1].bgAffines[1].unk_14 = 1;
            break;
    }
    g_DisplaySettings.engineState[1].bgOffsets[1].hOffset = 0;
    g_DisplaySettings.engineState[1].bgOffsets[1].vOffset = feat->unk_2C;
    do {
        temp_r0 = feat->states[feat->unk_BC](feat);
    } while (temp_r0 == 2);
    if (temp_r0 != 1) {
        return 1;
    }
    return 0;
}

s32 func_ov005_020ec128(TaskPool* pool, Task* task, void* args) {
    return 1;
}

void func_ov005_020ec130(BtlFeat10* feat) {
    BgResMgr_ReleaseScreen((void*)(g_BgResourceManagers[0]), (void*)(*(BgResource**)&feat->unk_1C));
    PaletteMgr_ReleaseResource((void*)(g_PaletteManagers[0]), (void*)feat->unk_24);
    BgResMgr_ReleaseChar((void*)(g_BgResourceManagers[0]), (void*)(*(BgResource**)&feat->unk_14));
    BgResMgr_ReleaseScreen((void*)g_BgResourceManagers[1], (void*)(*(BgResource**)&feat->unk_20));
    PaletteMgr_ReleaseResource((void*)g_PaletteManagers[1], (void*)feat->unk_28);
    BgResMgr_ReleaseChar((void*)g_BgResourceManagers[1], (void*)(*(BgResource**)&feat->unk_18));
    DatMgr_ReleaseData(feat->unk_0C);
    DatMgr_ReleaseData(feat->unk_10);
}

s32 func_ov005_020ec1b4(TaskPool* pool, Task* task, void* args) {
    func_ov005_020ec130(task->data);
    return 0;
}

s32 func_ov005_020ec1c8(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov005_020f057c;
    return stages.iter[arg3](pool, task, arg2);
}

void func_ov005_020ec210(BtlFeat10Aura* feat) {
    feat->unk_15A         = (s16)(feat->unk_15A + 1);
    *(s16*)&feat->unk_156 = 0;
}

void func_ov005_020ec22c(BtlFeat10Aura* feat, BtlFeat10AuraState* states) {
    feat->states = states;
}

s32 func_ov005_020ec234(BtlFeat10Aura* feat) {
    return 1;
}

// Nonmatching: Instruction matching remains.
s32 func_ov005_020ec23c(BtlFeat10Aura* feat) {
    data_ov005_020f0c24[0] = 0;
    feat->unk_70           = 0x80000;
    feat->unk_74           = 0x91000;
    BtlSprite_LoadFromTable(feat->args.engine, (void*)((void*)&feat->sprite_10), (void*)&Iden_BtlSpecialYoshua,
                            data_ov005_020f0640, 0U, 8U, 0x50U);
    BtlSprite_SetAnimFromTable((void*)((void*)&feat->sprite_10), 0U, 0);
    feat->unk_D8 = (s32)(feat->unk_70);
    feat->unk_DC = (s32)(feat->unk_74 - 0x14000);
    BtlSprite_LoadFromTable(feat->args.engine, (void*)((void*)&feat->sprite_78), (void*)&Iden_BtlSpecialYoshua,
                            data_ov005_020f0640, 1U, 0xCU, 0x50U);
    BtlSprite_SetAnimFromTable((void*)((void*)&feat->sprite_78), 1U, 0);
    feat->unk_140 = (s32)(feat->unk_70);
    feat->unk_144 = (s32)(feat->unk_74 + 0x38000);
    BtlSprite_LoadFromTable(feat->args.engine, (void*)((void*)&feat->sprite_E0), (void*)&Iden_BtlSpecialYoshua,
                            data_ov005_020f0640, 2U, 0xCU, 0x50U);
    BtlSprite_SetAnimFromTable((void*)((void*)&feat->sprite_E0), 2U, 0);
    func_ov005_020ec210(feat);
    return 2;
}

s32 func_ov005_020ec35c(BtlFeat10Aura* feat) {
    feat->unk_70 = 0x80000;
    feat->unk_74 = 0x87000;
    BtlSprite_LoadFromTable(feat->args.engine, (void*)((void*)&feat->sprite_10), (void*)&Iden_BtlSpecialYoshua,
                            data_ov005_020f0670, 0U, 4U, 0x50U);
    BtlSprite_SetAnimFromTable((void*)((void*)&feat->sprite_10), 0U, 0);
    feat->unk_D8 = (s32)(feat->unk_70);
    feat->unk_DC = (s32)(feat->unk_74 - 0x14000);
    BtlSprite_LoadFromTable(feat->args.engine, (void*)((void*)&feat->sprite_78), (void*)&Iden_BtlSpecialYoshua,
                            data_ov005_020f0670, 1U, 0xCU, 0x50U);
    BtlSprite_SetAnimFromTable((void*)((void*)&feat->sprite_78), 1U, 0);
    feat->unk_140 = (s32)(feat->unk_70);
    feat->unk_144 = (s32)(feat->unk_74 - 0x38000);
    BtlSprite_LoadFromTable(feat->args.engine, (void*)((void*)&feat->sprite_E0), (void*)&Iden_BtlSpecialYoshua,
                            data_ov005_020f0670, 2U, 0xCU, 0x50U);
    BtlSprite_SetAnimFromTable((void*)((void*)&feat->sprite_E0), 2U, 0);
    func_ov005_020ec210(feat);
    return 2;
}

s32 func_ov005_020ec470(BtlFeat10Aura* feat) {
    feat->unk_15C = 0x14;
    feat->unk_168 = 0xFFFFFD9A;
    feat->unk_16C = 0xFFFFFEE1;
    func_ov005_020ec210(feat);
    return 2;
}

s32 func_ov005_020ec4a4(BtlFeat10Aura* feat) {
    feat->unk_15C = 0x14;
    feat->unk_168 = 0xFFFFFD9A;
    feat->unk_16C = 0xFFFFFEE1;
    func_ov005_020ec210(feat);
    return 2;
}

s32 func_ov005_020ec4d8(BtlFeat10Aura* feat) {
    feat->unk_15C = 0x14;
    feat->unk_168 = 0xFFFFFD9A;
    feat->unk_16C = 0xFFFFFEE1;
    func_ov005_020ec210(feat);
    return 2;
}

s32 func_ov005_020ec50c(BtlFeat10Aura* feat) {
    feat->unk_15C = 0xA;
    feat->unk_168 = 0xFFFFFEE1;
    func_ov005_020ec210(feat);
    return 2;
}

s32 func_ov005_020ec534(BtlFeat10Aura* feat) {
    feat->unk_15C = 0xA;
    feat->unk_168 = -0x800;
    func_ov005_020ec210(feat);
    return 2;
}

s32 func_ov005_020ec55c(BtlFeat10Aura* feat) {
    feat->unk_15C = 0xA;
    feat->unk_168 = -0x800;
    func_ov005_020ec210(feat);
    return 2;
}

s32 func_ov005_020ec584(BtlFeat10Aura* feat) {
    feat->unk_15C = 0xFA;
    feat->unk_168 = -0x52;
    feat->unk_16C = 0;
    func_ov005_020ec210(feat);
    return 2;
}

s32 func_ov005_020ec5b0(BtlFeat10Aura* feat) {
    feat->unk_15C = 0xD2;
    feat->unk_168 = -0x52;
    feat->unk_16C = 0;
    func_ov005_020ec210(feat);
    return 2;
}

s32 func_ov005_020ec5dc(BtlFeat10Aura* feat) {
    feat->unk_15C = 0x168;
    feat->unk_168 = -0x52;
    feat->unk_16C = 0;
    func_ov005_020ec210(feat);
    return 2;
}

s32 func_ov005_020ec608(BtlFeat10Aura* feat) {
    s32 temp_r5;

    feat->unk_74  = (s32)(feat->unk_74 + feat->unk_168);
    feat->unk_DC  = (s32)(feat->unk_DC + feat->unk_168);
    feat->unk_144 = (s32)(feat->unk_144 + feat->unk_168);
    temp_r5       = feat->unk_16C;
    if (((f32)temp_r5 / 4096.0f) < 0.0f) {
        feat->unk_168 = (s32)(feat->unk_168 + temp_r5);
    }
    *(u16*)&feat->unk_15C = (u16)(*(u16*)&feat->unk_15C - 1);
    if (*(u16*)&feat->unk_15C == 0) {
        func_ov005_020ec210(feat);
    }
    return 0;
}

s32 func_ov005_020ec698(BtlFeat10Aura* feat) {
    if (feat->unk_156 == 0) {
        feat->unk_156 = 5U;
        feat->unk_150 = 0x10000;
    }
    feat->unk_156 = (u16)(feat->unk_156 - 1);
    if (feat->unk_156 == 0) {
        func_ov005_020ec210(feat);
    }
    return 0;
}

s32 func_ov005_020ec6e4(TaskPool* pool, Task* task, void* args) {
    typedef struct {
        BtlFeat10AuraState* states[2];
    } Choice;
    typedef struct {
        Choice rows[3];
    } ChoiceTable;
    ChoiceTable    choices;
    BtlFeat10Aura* aura = task->data;

    MI_CpuSet(aura, 0, sizeof(BtlFeat10Aura));
    aura->args    = *(const BtlFeat10AuraArgs*)args;
    aura->unk_158 = 0;
    choices       = *(const ChoiceTable*)data_ov005_020f0658;
    if (aura->args.engine == 0) {
        func_ov005_020ec22c(aura, choices.rows[aura->args.variant].states[1]);
    } else {
        func_ov005_020ec22c(aura, choices.rows[aura->args.variant].states[0]);
    }
    return 1;
}

// Nonmatching: Instruction matching remains.
s32 func_ov005_020ec780(TaskPool* pool, Task* task, void* args) {
    s32            temp_r0;
    BtlFeat10Aura* feat;

    feat = task->data;
    if (feat->states[feat->unk_15A] == 0) {
        return 0;
    }
    do {
        temp_r0 = feat->states[feat->unk_15A](feat);
    } while (temp_r0 == 2);
    if (temp_r0 == 1) {
        return 0;
    }
    if (data_ov005_020f0c24[0] != 0) {
        return 0;
    }
    BtlSprite_Update((void*)((void*)&feat->sprite_10));
    BtlSprite_Update((void*)((void*)&feat->sprite_78));
    BtlSprite_Update((void*)((void*)&feat->sprite_E0));
    if (feat->unk_0C == 0) {
        if ((feat->unk_158 % 36) == 0) {
            SndMgr_StartPlayingSE(0x16E);
        }
    }
    return 1;
}

// Nonmatching: Instruction matching remains.
s32 func_ov005_020ec848(TaskPool* pool, Task* task, void* args) {
    BtlFeat10Aura* feat;

    feat = task->data;
    BtlSprite_SetPosition((void*)((void*)&feat->sprite_78), (s32)(feat->unk_D8 * 0x10) >> 0x10,
                          (s32)(feat->unk_DC * 0x10) >> 0x10);
    BtlSprite_SetSortKey((void*)&feat->sprite_78, 0x7FFFFFFF - feat->unk_74);
    BtlSprite_Render((void*)((void*)&feat->sprite_78));
    BtlSprite_SetPosition((void*)((void*)&feat->sprite_10), (s32)(feat->unk_70 * 0x10) >> 0x10,
                          (s32)(feat->unk_74 * 0x10) >> 0x10);
    BtlSprite_SetSortKey((void*)&feat->sprite_10, 0x7FFFFFFF - feat->unk_74);
    BtlSprite_Render((void*)((void*)&feat->sprite_10));
    BtlSprite_SetPosition((void*)((void*)&feat->sprite_E0), (s32)(feat->unk_140 * 0x10) >> 0x10,
                          (s32)(feat->unk_144 * 0x10) >> 0x10);
    BtlSprite_SetSortKey((void*)&feat->sprite_E0, 0x7FFFFFFF - feat->unk_144);
    BtlSprite_Render((void*)((void*)&feat->sprite_E0));
    return 1;
}

s32 func_ov005_020ec90c(TaskPool* pool, Task* task, void* args) {
    BtlFeat10Aura* feat = task->data;

    BtlSprite_Release(&feat->sprite_10);
    BtlSprite_Release(&feat->sprite_78);
    BtlSprite_Release(&feat->sprite_E0);
    return 0;
}

s32 func_ov005_020ec934(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov005_020f0630;
    return stages.iter[arg3](pool, task, arg2);
}

void func_ov005_020ec97c(TaskPool* pool, s32 arg1, s16 arg2) {
    struct {
        s32 sp8;
        s16 spC;
    } params;

    params.sp8 = arg1;
    params.spC = arg2;
    EasyTask_CreateTask((void*)pool, &data_ov005_020f0624, NULL, 0, NULL, (void*)&params.sp8);
}

void func_ov005_020ec9b0(BtlFeat10Obj* feat) {
    feat->unk_F6  = (s16)(feat->unk_F6 + 1);
    feat->unk_10C = 0;
    feat->unk_10E = 0;
    feat->unk_110 = 0;
}

void func_ov005_020ec9d4(BtlFeat10Obj* feat, BtlFeat10ObjState* states) {
    feat->states = states;
}

void func_ov005_020ec9dc(BtlFeat10Obj* feat) {
    const struct BtlFeat11Pattern* pattern;

    pattern = &data_ov005_020f06a4[feat->params.variant];
    if ((s32)(feat->params.y) < 0xE0000) {
        return;
    }
    if (feat->params.sprites[0].sprite.bits_0_1 == 0) {
        return;
    }
    BtlSprite_Release((void*)((void*)(&feat->params.sprites[0])));
    BtlSprite_LoadDirect(0, (void*)((void*)(&feat->params.sprites[0])), (void*)&Iden_BtlPly02, (s32)pattern->unk0,
                         (u16)(s32)pattern->unk2, (u16)(s32)pattern->unk4, (u16)(s32)pattern->unk6, (u16)(s32)pattern->unk8);
    BtlSprite_SetAnim((void*)((void*)(&feat->params.sprites[0])), pattern->unk8, 0);
    BtlSprite_SetFlip((void*)((void*)(&feat->params.sprites[0])), feat->params.flipped);
}

s32 func_ov005_020eca84(BtlFeat10Obj* feat) {
    return 1;
}

s32 func_ov005_020eca8c(BtlFeat10Obj* feat) {
    *(s16*)&feat->unk_F4 = 0;
    feat->unk_100        = 0;
    feat->unk_104        = 0x59A;
    func_ov005_020ec9b0(feat);
    return 2;
}

s32 func_ov005_020ecab4(BtlFeat10Obj* feat) {
    if (feat->unk_F4 == 0) {
        func_ov005_020ec9b0(feat);
    }
    feat->unk_F4 = (u16)(feat->unk_F4 - 1);
    return 0;
}

// Nonmatching: Instruction matching remains.
void func_ov005_020ecae0(BtlFeat10Obj* feat) {

    switch (feat->params.variant) {
        default:
        case 4:
            OS_WaitForever();
            return;
        case 0:
        case 1:
        case 2:
        case 3:
            BtlSe_PlayAtMainX(0x30, feat->params.x);
            return;
        case 5:
        case 6:
        case 7:
            BtlSe_PlayAtMainX(0x31, feat->params.x);
            return;
        case 8:
        case 9:
            BtlSe_PlayAtMainX(0x32, feat->params.x);
            return;
    }
}

s32 func_ov005_020ecb54(BtlFeat10Obj* feat) {
    *(s16*)&feat->unk_F4 = 0x23;
    feat->unk_100        = 0x2000;
    feat->unk_104        = 0x99A;
    *(s16*)&feat->unk_F8 = 0;
    func_ov005_020ec9b0(feat);
    return 2;
}

// Nonmatching: Instruction matching remains.
s32 func_ov005_020ecb88(BtlFeat10Obj* feat) {
    s32 temp_r0_2;
    s32 var_r0;
    s32 var_r1;
    u32 temp_r2;

    feat->params.y = (s32)(feat->params.y + feat->unk_100);
    temp_r2        = feat->params.sprites[0].sprite.bits_0_1;
    if (feat->params.unk_DC == 0) {
        var_r0 = feat->unk_100 + feat->unk_104;
    } else {
        var_r0 = feat->unk_100 + 0x4CD;
    }
    feat->unk_100 = var_r0;
    switch (feat->params.mode) {
        case 1:
            if ((temp_r2 == 1) && (feat->params.unk_DC == 0)) {
                if ((s32)(feat->params.y) > 0x64000) {
                    feat->unk_100       = -0x5000;
                    feat->params.unk_DC = 1;
                    func_ov005_020ecae0(feat);
                    feat->params.unk_D8 = 0;
                    feat->params.unk_D4 = 0x5000;
                }
            }
            break;
        case 0:
            if ((temp_r2 == 0) && (feat->params.unk_DC == 0)) {
                if ((u32)(u16)(feat->params.variant + 0xFFF8) <= 1U) {
                    var_r1 = 0x18C000;
                } else {
                    var_r1 = 0x164000;
                }
                if ((s32)(feat->params.y) > var_r1) {
                    feat->unk_100       = -0x5000;
                    feat->params.unk_DC = 1;
                    func_ov005_020ecae0(feat);
                    feat->params.unk_D8 = 0;
                    feat->params.unk_D4 = 0x5000;
                }
            }
            break;
    }
    func_ov005_020ec9dc(feat);
    if (feat->params.unk_DC != 0) {
        temp_r0_2           = feat->params.unk_D4 - 0x1000;
        feat->params.unk_D4 = temp_r0_2;
        if (temp_r0_2 < 0) {
            feat->params.unk_D4 = 0x5000;
            feat->params.unk_D8 = (s32)(feat->params.unk_D8 + 0x1000);
        }
        if ((s32)(feat->params.unk_D8) >= 0x5000) {
            func_ov005_020ec9b0(feat);
        }
        return 0;
    }
    if ((u32)(u16)(feat->params.variant + 0xFFF8) <= 1U) {
        if ((feat->unk_F8 % 5) != 0) {
            BtlEff_Splash_Spawn(feat->params.sprites[0].sprite.bits_0_1, feat->params.x, feat->params.y, 0, 4, 1);
        }
    }
    if ((s32)(feat->params.y) > 0x1E0000) {
        func_ov005_020ec9b0(feat);
    }
    feat->unk_F8 = (u16)(feat->unk_F8 + 1);
    feat->unk_F4 = (u16)(feat->unk_F4 - 1);
    return 0;
}

s32 func_ov005_020ecda8(TaskPool* pool, Task* task, void* args) {
    const BtlFeat10ObjParams*      params = args;
    const struct BtlFeat11Pattern* temp_r5_2;
    u16                            temp_r5;
    BtlFeat10Obj*                  feat;

    feat = task->data;
    MI_CpuSet(feat, 0U, 0x114U);
    feat->params.variant = (u16)params->variant;
    feat->params.flipped = (s32)params->flipped;
    feat->params.x       = (s32)params->x;
    feat->params.y       = -0x14000;
    feat->params.mode    = (s32)params->mode;
    temp_r5              = feat->params.variant;
    temp_r5_2            = &data_ov005_020f06a4[temp_r5];
    BtlSprite_LoadDirect(1, (void*)&feat->params.sprites[0], (void*)&Iden_BtlPly02, (s32)data_ov005_020f06a4[temp_r5].unk0,
                         (u16)(s32)temp_r5_2->unk2, (u16)(s32)temp_r5_2->unk4, (u16)(s32)temp_r5_2->unk6,
                         (u16)(s32)temp_r5_2->unk8);
    BtlSprite_SetAnim((void*)&feat->params.sprites[0], temp_r5_2->unk8, 0);
    BtlSprite_SetFlip((void*)&feat->params.sprites[0], feat->params.flipped);
    BtlSprite_LoadDirect(1, (void*)&feat->params.sprites[1], (void*)&Iden_BtlPly02, 0x1F, 0x21U, 0x20U, 0x2CU, 0U);
    BtlSprite_SetAnim((void*)&feat->params.sprites[1], 0U, 1);
    BtlSprite_SetPriority(&feat->params.sprites[1], 0);
    feat->params.shadowVisible = 1;
    BtlSe_PlayAtSubX(0x16A, feat->params.x);
    func_ov005_020ec9d4(feat, data_ov005_020f09f4);
    return 1;
}

s32 func_ov005_020ecee4(TaskPool* pool, Task* task, void* args) {
    s32           temp_r0;
    BtlFeat10Obj* feat;

    feat = task->data;
    if (feat->states[feat->unk_F6] == 0) {
        return 0;
    }
    do {
        temp_r0 = feat->states[feat->unk_F6](feat);
    } while (temp_r0 == 2);
    if (temp_r0 == 1) {
        return 0;
    }
    BtlSprite_Update((void*)((void*)&feat->params.sprites[0]));
    if (feat->params.shadowVisible != 0) {
        if (SpriteMgr_IsAnimationFinished((void*)((void*)&feat->params.sprites[1])) != 0) {
            feat->params.shadowVisible = 0;
        } else {
            BtlSprite_Update((void*)((void*)&feat->params.sprites[1]));
            BtlSprite_Update((void*)((void*)&feat->params.sprites[1]));
            BtlSprite_Update((void*)((void*)&feat->params.sprites[1]));
        }
    }
    if (data_ov005_020f0c20[0] != 0) {
        return 0;
    }
    if (BtlActSp00_Released != 1) {
        return 1;
    }
    return 0;
}

// Nonmatching: Instruction matching remains.
s32 func_ov005_020ecfa4(TaskPool* pool, Task* task, void* args) {
    s32           temp_r5;
    s32           var_r6;
    BtlFeat10Obj* feat;

    feat = task->data;
    if ((s32)(feat->params.unk_D4) < (s32)(feat->params.unk_D8)) {
        return 1;
    }
    temp_r5 = (s32)(feat->params.x * 0x10) >> 0x10;
    var_r6  = (s32)(feat->params.y * 0x10) >> 0x10;
    if (feat->params.sprites[0].sprite.bits_0_1 == 0) {
        var_r6 = (s32)(s16)(var_r6 - 0x100);
    }
    if (feat->params.shadowVisible != 0) {
        BtlSprite_SetPosition((void*)((void*)&feat->params.sprites[1]), temp_r5, 0x60);
        BtlSprite_SetSortKey((void*)&feat->params.sprites[1], 0x7FFFEFFF - feat->params.y);
        BtlSprite_SetPriority((void*)&feat->params.sprites[1], 2);
        BtlSprite_Render((void*)((void*)&feat->params.sprites[1]));
    }
    BtlSprite_SetPosition((void*)((void*)&feat->params.sprites[0]), temp_r5, var_r6);
    BtlSprite_SetSortKey((void*)&feat->params.sprites[0], 0x7FFFFFFF - feat->params.y);
    BtlSprite_SetPriority((void*)&feat->params.sprites[1], 1);
    BtlSprite_Render((void*)((void*)&feat->params.sprites[0]));
    return 1;
}

s32 func_ov005_020ed078(TaskPool* pool, Task* task, void* args) {
    BtlFeat10Obj* feat = task->data;

    BtlSprite_Release(&feat->params.sprites[1]);
    BtlSprite_Release(&feat->params.sprites[0]);
    return 0;
}

s32 func_ov005_020ed098(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov005_020f0694;
    return stages.iter[arg3](pool, task, arg2);
}

// Nonmatching: Instruction matching remains.
void func_ov005_020ed0e0(u16 arg0, s32 arg1, s32 arg2) {
    BtlFeat10ObjParams params;

    params.x       = arg1;
    params.mode    = arg2;
    params.variant = arg0;
    params.flipped = 0;
    EasyTask_CreateTask(&gBattle->specialPool, &data_ov005_020f0688, NULL, 0, NULL, &params);
}

void func_ov005_020ed134(BtlFeat11* feat) {
    feat->unk_108 = (s16)(feat->unk_108 + 1);
    feat->unk_134 = 0;
    feat->unk_136 = 0;
    feat->unk_138 = 0;
}

void func_ov005_020ed158(BtlFeat11* feat, BtlFeat11State* states) {
    feat->states = states;
}

// Nonmatching: Instruction matching remains.
void func_ov005_020ed160(BtlFeat11* feat) {
    data_ov005_020f0c28[0] = 1;
    BgResMgr_ReleaseChar((void*)g_BgResourceManagers[1], (void*)feat->unk_1C);
    BgResMgr_ReleaseChar((void*)(g_BgResourceManagers[0]), (void*)feat->unk_18);
    BgResMgr_ReleaseScreen((void*)g_BgResourceManagers[1], (void*)feat->unk_24);
    BgResMgr_ReleaseScreen((void*)(g_BgResourceManagers[0]), (void*)feat->unk_20);
    BgResMgr_ReleaseChar((void*)g_BgResourceManagers[1], (void*)feat->unk_34);
    BgResMgr_ReleaseChar((void*)(g_BgResourceManagers[0]), (void*)feat->unk_30);
    BgResMgr_ReleaseScreen((void*)g_BgResourceManagers[1], (void*)feat->unk_3C);
    BgResMgr_ReleaseScreen((void*)(g_BgResourceManagers[0]), (void*)feat->unk_38);
    PaletteMgr_ReleaseResource((void*)g_PaletteManagers[1], (void*)feat->unk_E4);
    PaletteMgr_ReleaseResource((void*)(g_PaletteManagers[0]), (void*)feat->unk_E0);
    DatMgr_ReleaseData(feat->unk_10);
    DatMgr_ReleaseData(feat->unk_14);
}

s32 func_ov005_020ed234(BtlFeat11* feat) {
    return 1;
}

// Nonmatching: Instruction matching remains.
s32 func_ov005_020ed23c(BtlFeat11* feat) {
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
    g_DisplaySettings.engineState[0].bgSettings[0].mosaic   = 0;
    g_DisplaySettings.engineState[0].bgSettings[1].mosaic   = 0;
    g_DisplaySettings.engineState[0].bgSettings[2].mosaic   = 0;
    g_DisplaySettings.engineState[0].bgSettings[3].mosaic   = 0;
    Display_SetMainLayers(0x1F);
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
    g_DisplaySettings.engineState[1].bgSettings[0].mosaic   = 0;
    g_DisplaySettings.engineState[1].bgSettings[1].mosaic   = 0;
    g_DisplaySettings.engineState[1].bgSettings[2].mosaic   = 0;
    g_DisplaySettings.engineState[1].bgSettings[3].mosaic   = 0;
    Display_SetSubLayers(0x1E);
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
    g_DisplaySettings.controls[0].hBlank                  = 0;
    g_DisplaySettings.controls[1].hBlank                  = 0;
    Display_Commit();
    func_ov005_020ed134(feat);
    return 0;
}

// Nonmatching: Instruction matching remains.
s32 func_ov005_020ed524(BtlFeat11* feat) {
    g_DisplaySettings.engineState[0].blendMode = 1;
    Display_SetBlendLayers(0, 0, 0x2F);
    g_DisplaySettings.engineState[1].blendMode = 1;
    Display_SetBlendLayers(1, 0, 0x2F);
    Display_InitSubBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 0, 3, 0, 0xC);
    Display_InitSubBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 2, 3, 1, 0x20C);
    Display_InitSubBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 4, 5, 1, 0x4414);
    g_DisplaySettings.engineState[1].bgSettings[0].priority = 0;
    g_DisplaySettings.engineState[1].bgSettings[1].priority = 1;
    g_DisplaySettings.engineState[1].bgSettings[2].priority = 2;
    g_DisplaySettings.engineState[1].bgSettings[3].priority = 3;
    g_DisplaySettings.engineState[1].bgSettings[0].mosaic   = 0;
    g_DisplaySettings.engineState[1].bgSettings[1].mosaic   = 0;
    g_DisplaySettings.engineState[1].bgSettings[2].mosaic   = 0;
    g_DisplaySettings.engineState[1].bgSettings[3].mosaic   = 0;
    g_DisplaySettings.controls[1].layers                    = 0xE;
    Display_SetSubLayers(0xE | 0x10);
    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 0, 3, 0, 0xC);
    Display_InitMainBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 2, 3, 1, 0x20C);
    Display_InitMainBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 4, 1, 1, 0x4404);
    g_DisplaySettings.engineState[0].bgSettings[0].priority = 0;
    g_DisplaySettings.engineState[0].bgSettings[1].priority = 1;
    g_DisplaySettings.engineState[0].bgSettings[2].priority = 2;
    g_DisplaySettings.engineState[0].bgSettings[3].priority = 3;
    g_DisplaySettings.engineState[0].bgSettings[0].mosaic   = 0;
    g_DisplaySettings.engineState[0].bgSettings[1].mosaic   = 0;
    g_DisplaySettings.engineState[0].bgSettings[2].mosaic   = 0;
    g_DisplaySettings.engineState[0].bgSettings[3].mosaic   = 0;
    g_DisplaySettings.controls[0].layers                    = 0x1F;
    switch (g_DisplaySettings.engineState[0].bgSettings[1].bgMode) {
        default:
            break;
        case DISPLAY_BGMODE_AFFINE:
        case DISPLAY_BGMODE_PLTT:
        case DISPLAY_BGMODE_BMP256:
        case DISPLAY_BGMODE_BMPDIRECT:
        case DISPLAY_BGMODE_BMPLARGE:
            g_DisplaySettings.engineState[0].bgAffines[1].unk_14 = 1;
            break;
    }
    g_DisplaySettings.engineState[0].bgOffsets[1].hOffset = 0;
    g_DisplaySettings.engineState[0].bgOffsets[1].vOffset = 0x8000;
    switch (g_DisplaySettings.engineState[1].bgSettings[1].bgMode) {
        default:
            break;
        case DISPLAY_BGMODE_AFFINE:
        case DISPLAY_BGMODE_PLTT:
        case DISPLAY_BGMODE_BMP256:
        case DISPLAY_BGMODE_BMPDIRECT:
        case DISPLAY_BGMODE_BMPLARGE:
            g_DisplaySettings.engineState[1].bgAffines[1].unk_14 = 1;
            break;
    }
    g_DisplaySettings.engineState[1].bgOffsets[1].hOffset = 0;
    g_DisplaySettings.engineState[1].bgOffsets[1].vOffset = 0x8000;
    g_DisplaySettings.controls[0].hBlank                  = 1;
    g_DisplaySettings.controls[1].hBlank                  = 1;
    Display_Commit();
    func_ov005_020ed134(feat);
    return 2;
}

// Nonmatching: Instruction matching remains.
s32 func_ov005_020ed7ac(BtlFeat11* feat) {
    Data* temp_r0;
    Data* temp_r0_2;
    Data* temp_r2;
    Data* temp_r2_4;
    Data* temp_r2_7;
    Data* temp_r2_9;
    void* var_r1;
    void* var_r1_2;
    void* var_r1_3;
    void* var_r1_4;
    void* var_r4;
    void* var_r4_2;
    void* var_r4_3;
    void* var_r4_4;
    void* var_r5;
    void* var_r5_2;

    feat->unk_14 = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial2, 1, 0);
    feat->unk_10 = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial2, 3, 0);
    temp_r2      = feat->unk_14;
    var_r1       = Data_GetPackEntryData(temp_r2, 3);
    var_r4       = Data_GetPackEntryData(temp_r2, 4);
    temp_r0      = feat->unk_10;
    var_r5       = Data_GetPackEntryData(temp_r0, 2);
    feat->unk_30 = BgResMgr_AllocChar32(g_BgResourceManagers[0], var_r1,
                                        g_DisplaySettings.engineState[0].bgSettings[3].charBase, 0, 0x7B60);
    feat->unk_38 =
        BgResMgr_AllocScreen(g_BgResourceManagers[0], var_r4, g_DisplaySettings.engineState[0].bgSettings[3].screenBase,
                             g_DisplaySettings.engineState[0].bgSettings[3].screenSizeText);
    feat->unk_E0 = PaletteMgr_AllocPalette((void*)(g_PaletteManagers[0]), (void*)var_r5, 0U, 0, 8U);
    PaletteMgr_Flush((void*)(g_PaletteManagers[0]), (void*)feat->unk_E0);
    temp_r2_4    = feat->unk_14;
    var_r1_2     = Data_GetPackEntryData(temp_r2_4, 1);
    var_r5_2     = Data_GetPackEntryData(temp_r2_4, 2);
    temp_r0_2    = feat->unk_10;
    var_r4_2     = Data_GetPackEntryData(temp_r0_2, 1);
    feat->unk_34 = BgResMgr_AllocChar32(g_BgResourceManagers[1], var_r1_2,
                                        g_DisplaySettings.engineState[1].bgSettings[3].charBase, 0, 0x7B60);
    feat->unk_3C =
        BgResMgr_AllocScreen(g_BgResourceManagers[1], var_r5_2, g_DisplaySettings.engineState[1].bgSettings[3].screenBase,
                             g_DisplaySettings.engineState[1].bgSettings[3].screenSizeText);
    feat->unk_E4 = PaletteMgr_AllocPalette((void*)g_PaletteManagers[1], (void*)var_r4_2, 0U, 0, 8U);
    PaletteMgr_Flush((void*)g_PaletteManagers[1], (void*)feat->unk_E4);
    temp_r2_7    = feat->unk_10;
    var_r1_3     = Data_GetPackEntryData(temp_r2_7, 5);
    var_r4_3     = Data_GetPackEntryData(temp_r2_7, 6);
    feat->unk_18 = BgResMgr_AllocChar32(g_BgResourceManagers[0], var_r1_3,
                                        g_DisplaySettings.engineState[0].bgSettings[2].charBase, 0, 0x8000);
    feat->unk_20 =
        BgResMgr_AllocScreen(g_BgResourceManagers[0], var_r4_3, g_DisplaySettings.engineState[0].bgSettings[2].screenBase,
                             g_DisplaySettings.engineState[0].bgSettings[2].screenSizeText);
    temp_r2_9    = feat->unk_10;
    var_r1_4     = Data_GetPackEntryData(temp_r2_9, 3);
    var_r4_4     = Data_GetPackEntryData(temp_r2_9, 4);
    feat->unk_1C = BgResMgr_AllocChar32(g_BgResourceManagers[1], var_r1_4,
                                        g_DisplaySettings.engineState[1].bgSettings[2].charBase, 0, 0x8000);
    feat->unk_24 =
        BgResMgr_AllocScreen(g_BgResourceManagers[1], var_r4_4, g_DisplaySettings.engineState[1].bgSettings[2].screenBase,
                             g_DisplaySettings.engineState[1].bgSettings[2].screenSizeText);
    feat->unk_E8          = 0;
    feat->unk_EC          = 0;
    feat->unk_F0          = 0;
    feat->unk_EC          = 0;
    feat->unk_F0          = 0;
    feat->unk_F4          = 0;
    feat->unk_F8          = 0;
    *(s16*)&feat->unk_114 = 0;
    *(s16*)&feat->unk_116 = 0;
    *(s16*)&feat->unk_118 = 0;
    *(s16*)&feat->unk_11A = 0;
    *(s16*)&feat->unk_106 = 0;
    BtlFeat_SplashEnm_Spawn(4, 0x2D, 0x170);
    BtlFeat_SplashBg_Spawn(0, 1, 1, 0xFA);
    BtlFeat_SplashBg_Spawn(1, 1, 1, 0xFA);
    func_ov005_020ec97c(&gBattle->specialPool, 0, 1);
    func_ov005_020ec97c(&gBattle->specialPool, 1, 1);
    SndMgr_StartPlayingSE(0x16F);
    func_ov005_020ed134(feat);
    return 0;
}

// Nonmatching: Instruction matching remains.
s32 func_ov005_020edb7c(BtlFeat11* feat) {
    typedef struct {
        s32 values[9];
    } Positions;
    Positions positions = *(const Positions*)data_ov005_020f0724;
    u16       temp_r1;
    u16       temp_r1_2;

    temp_r1 = feat->unk_106;
    if (temp_r1 == 0) {
        feat->unk_106 = 6U;
        temp_r1_2     = feat->unk_114;
        if (feat->unk_11A & 1) {
            func_ov005_020ee434(0, 0x100000 - positions.values[temp_r1_2]);
            feat->unk_114 = (u16)(feat->unk_114 + 1);
        } else {
            func_ov005_020ee434(1, positions.values[temp_r1_2]);
            feat->unk_116 = (u16)(feat->unk_116 + 1);
        }
        if (feat->unk_11A == 1) {
            EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x800);
        }
        feat->unk_11A = (u16)(feat->unk_11A + 1);
        if (feat->unk_116 == 9) {
            if (feat->unk_118 == 1) {
                EasyFade_FadeBothDisplays(FADER_LINEAR, 0x10, 0xCCD);
                func_ov005_020ed134(feat);
            } else {
                feat->unk_114 = 0U;
                feat->unk_116 = 0U;
                feat->unk_118 = (u16)(feat->unk_118 + 1);
                feat->unk_11A = 0U;
            }
        }
        return 0;
    }
    feat->unk_106 = (u16)(temp_r1 - 1);
    return 0;
}

s32 func_ov005_020edcbc(BtlFeat11* feat) {
    *(s16*)&feat->unk_114 = 0xA;
    func_ov005_020ed134(feat);
    return 2;
}

s32 func_ov005_020edcd8(BtlFeat11* feat) {
    *(s16*)&feat->unk_114 = 0x1E;
    func_ov005_020ed134(feat);
    return 2;
}

s32 func_ov005_020edcf4(BtlFeat11* feat) {
    u16 temp_r2;

    temp_r2 = feat->unk_114;
    if (temp_r2 != 0) {
        feat->unk_114 = (u16)(temp_r2 - 1);
    } else {
        func_ov005_020ed134(feat);
    }
    return 0;
}

// Nonmatching: Instruction matching remains.
void func_ov005_020edd1c(BtlFeat11* feat) {
    MI_CpuSet(feat, 0U, 0x13CU);
    data_ov005_020f0c28[0] = 0;
    feat->unk_10C          = BtlList_GetHead(&gBattle->enemiesMain);
    feat->unk_110          = BtlList_GetHead(&gBattle->enemiesSub);
    func_ov005_020ed158(feat, data_ov005_020f0a18);
}

s32 func_ov005_020edd88(TaskPool* pool, Task* task, void* args) {
    func_ov005_020edd1c(task->data);
    return 1;
}

// Nonmatching: Instruction matching remains.
s32 func_ov005_020edd9c(TaskPool* pool, Task* task, void* args) {
    s32        temp_ip;
    s32        temp_r0;
    s32        temp_r0_2;
    s32        temp_r0_3;
    s32        temp_r0_4;
    s32        temp_r0_5;
    s32        temp_r0_6;
    s32        temp_r0_7;
    s32        temp_r2;
    s32        temp_r2_2;
    s32        temp_r2_3;
    BtlFeat11* feat;

    feat = task->data;
    if (feat->states[feat->unk_108] == 0) {
        return 0;
    }
    temp_r2      = feat->unk_E8 - 0xC000;
    feat->unk_E8 = temp_r2;
    switch (g_DisplaySettings.engineState[0].bgSettings[3].bgMode) {
        default:
            break;
        case DISPLAY_BGMODE_AFFINE:
        case DISPLAY_BGMODE_PLTT:
        case DISPLAY_BGMODE_BMP256:
        case DISPLAY_BGMODE_BMPDIRECT:
        case DISPLAY_BGMODE_BMPLARGE:
            g_DisplaySettings.engineState[0].bgAffines[3].unk_14 = 1;
            break;
    }
    g_DisplaySettings.engineState[0].bgOffsets[3].hOffset = 0;
    g_DisplaySettings.engineState[0].bgOffsets[3].vOffset = temp_r2;
    switch (g_DisplaySettings.engineState[1].bgSettings[3].bgMode) {
        default:
            break;
        case DISPLAY_BGMODE_AFFINE:
        case DISPLAY_BGMODE_PLTT:
        case DISPLAY_BGMODE_BMP256:
        case DISPLAY_BGMODE_BMPDIRECT:
        case DISPLAY_BGMODE_BMPLARGE:
            g_DisplaySettings.engineState[1].bgAffines[3].unk_14 = 1;
            break;
    }
    g_DisplaySettings.engineState[1].bgOffsets[3].hOffset = 0;
    g_DisplaySettings.engineState[1].bgOffsets[3].vOffset = feat->unk_E8;
    if (SysControl.buttonState.pressedButtons & 0x200) {
        func_0200f8f8(&gBattle->specialPool);
    }
    temp_r2_2 = RNG_Next(4U) + 4;
    temp_r0   = feat->unk_F4;
    if (feat->unk_FC != 0) {
        temp_r0_2    = temp_r0 + (temp_r2_2 << 0xC);
        feat->unk_F4 = temp_r0_2;
        if (temp_r0_2 > 0) {
            feat->unk_F4 = 0;
            feat->unk_FC = 0;
        }
    } else {
        temp_r0_3    = temp_r0 - (temp_r2_2 << 0xC);
        feat->unk_F4 = temp_r0_3;
        if (temp_r0_3 < 0) {
            feat->unk_F4 = 0;
            feat->unk_FC = 1;
        }
    }
    temp_r2_3 = RNG_Next(4U) + 4;
    temp_r0_4 = feat->unk_F8;
    if (feat->unk_100 != 0) {
        temp_r0_5    = temp_r0_4 + (temp_r2_3 << 0xC);
        feat->unk_F8 = temp_r0_5;
        if (temp_r0_5 > 0) {
            feat->unk_F8  = 0;
            feat->unk_100 = 0;
        }
    } else {
        temp_r0_6    = temp_r0_4 - (temp_r2_3 << 0xC);
        feat->unk_F8 = temp_r0_6;
        if (temp_r0_6 < 0) {
            feat->unk_F8  = 0;
            feat->unk_100 = 1;
        }
    }
    feat->unk_EC = (s32)(feat->unk_EC + 0x3000);
    temp_ip      = feat->unk_F0 + 0x6000;
    feat->unk_F0 = temp_ip;
    switch (g_DisplaySettings.engineState[0].bgSettings[2].bgMode) {
        default:
            break;
        case DISPLAY_BGMODE_AFFINE:
        case DISPLAY_BGMODE_PLTT:
        case DISPLAY_BGMODE_BMP256:
        case DISPLAY_BGMODE_BMPDIRECT:
        case DISPLAY_BGMODE_BMPLARGE:
            g_DisplaySettings.engineState[0].bgAffines[2].unk_14 = 1;
            break;
    }
    g_DisplaySettings.engineState[0].bgOffsets[2].hOffset = feat->unk_EC + feat->unk_F4;
    g_DisplaySettings.engineState[0].bgOffsets[2].vOffset = feat->unk_F8 - temp_ip;
    switch (g_DisplaySettings.engineState[1].bgSettings[2].bgMode) {
        default:
            break;
        case DISPLAY_BGMODE_AFFINE:
        case DISPLAY_BGMODE_PLTT:
        case DISPLAY_BGMODE_BMP256:
        case DISPLAY_BGMODE_BMPDIRECT:
        case DISPLAY_BGMODE_BMPLARGE:
            g_DisplaySettings.engineState[1].bgAffines[2].unk_14 = 1;
            break;
    }
    g_DisplaySettings.engineState[1].bgOffsets[2].vOffset = feat->unk_F8 - feat->unk_F0;
    g_DisplaySettings.engineState[1].bgOffsets[2].hOffset = feat->unk_F4 - feat->unk_EC;
    do {
        temp_r0_7 = feat->states[feat->unk_108](feat);
    } while (temp_r0_7 == 2);
    if (temp_r0_7 != 1) {
        return 1;
    }
    return 0;
}

s32 func_ov005_020ee020(TaskPool* pool, Task* task, void* args) {
    return 1;
}

s32 func_ov005_020ee028(TaskPool* pool, Task* task, void* args) {
    func_ov005_020ed160(task->data);
    return 1;
}

s32 func_ov005_020ee03c(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov005_020f0714;
    return stages.iter[arg3](pool, task, arg2);
}

void func_ov005_020ee084(BtlFeat11Meteo* feat) {
    feat->unk_E6  = (s16)(feat->unk_E6 + 1);
    feat->unk_FC  = 0;
    feat->unk_FE  = 0;
    feat->unk_100 = 0;
}

void func_ov005_020ee0a8(BtlFeat11Meteo* feat, BtlFeat11MeteoState* states) {
    feat->states = states;
}

s32 func_ov005_020ee0b0(BtlFeat11Meteo* feat) {
    return 1;
}

s32 func_ov005_020ee0b8(BtlFeat11Meteo* feat) {
    *(s16*)&feat->unk_E4 = 0;
    feat->unk_F0         = 0;
    feat->unk_F4         = 0x59A;
    func_ov005_020ee084(feat);
    return 2;
}

s32 func_ov005_020ee0e0(BtlFeat11Meteo* feat) {
    if (feat->unk_E4 == 0) {
        func_ov005_020ee084(feat);
    }
    feat->unk_E4 = (u16)(feat->unk_E4 - 1);
    return 0;
}

s32 func_ov005_020ee10c(BtlFeat11Meteo* feat) {
    *(s16*)&feat->unk_E4 = 0x23;
    feat->unk_F0         = 0x1A66;
    feat->unk_F4         = 0x34CD;
    *(s16*)&feat->unk_E8 = 0;
    func_ov005_020ee084(feat);
    return 2;
}

// Nonmatching: Instruction matching remains.
s32 func_ov005_020ee144(BtlFeat11Meteo* feat) {
    s32 temp_r0;
    s32 temp_r1;
    s32 var_r0;

    temp_r1 = feat->params.x;
    if (feat->params.engine == 0) {
        var_r0 = temp_r1 - feat->unk_F0;
    } else {
        var_r0 = temp_r1 + feat->unk_F0;
    }
    feat->params.x = var_r0;
    temp_r0        = feat->params.y + feat->unk_F4;
    feat->params.y = temp_r0;
    if ((temp_r0 > 0x140000) || (data_ov005_020f0c28[0] != 0)) {
        BtlSprite_Release((void*)((void*)&feat->params.sprites[0]));
        func_ov005_020ee084(feat);
    }
    feat->unk_E8 = (u16)(feat->unk_E8 + 1);
    feat->unk_E4 = (u16)(feat->unk_E4 - 1);
    return 0;
}

// Nonmatching: Instruction matching remains.
s32 func_ov005_020ee1c8(TaskPool* pool, Task* task, void* args) {
    const BtlFeat11MeteoParams* params = args;
    BtlFeat11Meteo*             feat;

    feat = task->data;
    MI_CpuSet(feat, 0U, 0x104U);
    feat->params.engine  = (s32)params->engine;
    feat->params.variant = (u16)params->variant;
    feat->params.flipped = (s32)params->flipped;
    feat->params.x       = (s32)params->x;
    feat->params.y       = -0x14000;
    if (params->engine == 0) {
        BtlSprite_LoadDirect(params->engine, (void*)&feat->params.sprites[0], (void*)&Iden_BtlSpecialYoshua1, 5, 7U, 6U, 8U,
                             0U);
    } else {
        BtlSprite_LoadDirect(params->engine, (void*)&feat->params.sprites[0], (void*)&Iden_BtlSpecialYoshua1, 1, 3U, 2U, 4U,
                             0U);
    }
    BtlSprite_SetAnim((void*)&feat->params.sprites[0], 0U, 0);
    BtlSprite_SetPriority(&feat->params.sprites[0], 3);
    BtlSprite_SetFlip((void*)&feat->params.sprites[0], feat->params.flipped);
    func_ov005_020ee0a8(feat, data_ov005_020f0a3c);
    return 1;
}

s32 func_ov005_020ee2d4(TaskPool* pool, Task* task, void* args) {
    s32             temp_r0;
    BtlFeat11Meteo* feat;

    feat = task->data;
    if (feat->states[feat->unk_E6] == 0) {
        return 0;
    }
    do {
        temp_r0 = feat->states[feat->unk_E6](feat);
    } while (temp_r0 == 2);
    if (temp_r0 == 1) {
        return 0;
    }
    BtlSprite_Update((void*)((void*)&feat->params.sprites[0]));
    if (feat->params.unk_D8 != 0) {
        if (SpriteMgr_IsAnimationFinished((void*)((void*)&feat->params.sprites[1])) != 0) {
            feat->params.unk_D8 = 0;
        } else {
            BtlSprite_Update((void*)((void*)&feat->params.sprites[1]));
            BtlSprite_Update((void*)((void*)&feat->params.sprites[1]));
            BtlSprite_Update((void*)((void*)&feat->params.sprites[1]));
        }
    }
    if (BtlActSp00_Released != 1) {
        return 1;
    }
    return 0;
}

s32 func_ov005_020ee37c(TaskPool* pool, Task* task, void* args) {
    BtlFeat11Meteo* feat;

    feat = task->data;
    BtlSprite_SetPosition((void*)((void*)&feat->params.sprites[0]), (s32)(feat->params.x * 0x10) >> 0x10,
                          (s32)(feat->params.y * 0x10) >> 0x10);
    BtlSprite_SetSortKey((void*)&feat->params.sprites[0], 0x7FFFFFFF - feat->params.y);
    BtlSprite_SetPriority((void*)&feat->params.sprites[1], 1);
    BtlSprite_Render((void*)((void*)&feat->params.sprites[0]));
    return 1;
}

s32 func_ov005_020ee3d4(TaskPool* pool, Task* task, void* args) {
    BtlFeat11Meteo* feat = task->data;

    BtlSprite_Release(&feat->params.sprites[0]);
    return 0;
}

s32 func_ov005_020ee3ec(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov005_020f0754;
    return stages.iter[arg3](pool, task, arg2);
}

void func_ov005_020ee434(s32 arg0, s32 arg1) {
    BtlFeat11MeteoParams params;

    params.x       = arg1;
    params.engine  = arg0;
    params.flipped = 0;
    // Retail leaves variant uninitialized; the task stores it but never uses it.
    EasyTask_CreateTask(&gBattle->specialPool, &data_ov005_020f0748, NULL, 0, NULL, &params);
}

void func_ov005_020ee484(BtlFeat12* feat) {
    feat->stateIndex = (s16)(feat->stateIndex + 1);
    feat->timers[0]  = 0;
    feat->timers[1]  = 0;
    feat->timers[2]  = 0;
}

void func_ov005_020ee4a8(BtlFeat12* feat, BtlFeat12State* states) {
    feat->states = states;
}

s32 func_ov005_020ee4b0(BtlFeat12* feat) {
    return 1;
}

// Nonmatching: Instruction matching remains.
s32 func_ov005_020ee4b8(BtlFeat12* feat) {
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
    g_DisplaySettings.engineState[0].bgSettings[0].mosaic   = 0;
    g_DisplaySettings.engineState[0].bgSettings[1].mosaic   = 0;
    g_DisplaySettings.engineState[0].bgSettings[2].mosaic   = 0;
    g_DisplaySettings.engineState[0].bgSettings[3].mosaic   = 0;
    Display_SetMainLayers(0x1F);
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
    g_DisplaySettings.engineState[1].bgSettings[0].mosaic   = 0;
    g_DisplaySettings.engineState[1].bgSettings[1].mosaic   = 0;
    g_DisplaySettings.engineState[1].bgSettings[2].mosaic   = 0;
    g_DisplaySettings.engineState[1].bgSettings[3].mosaic   = 0;
    Display_SetSubLayers(0x1E);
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
    func_ov005_020ee484(feat);
    return 0;
}

s32 func_ov005_020ee798(BtlFeat12* feat) {
    BgResMgr_ReleaseChar((void*)(g_BgResourceManagers[0]), (void*)(feat->chars[0]));
    feat->chars[0] = NULL;
    BgResMgr_ReleaseChar((void*)(g_BgResourceManagers[0]), (void*)(feat->chars[2]));
    feat->chars[2] = NULL;
    BgResMgr_ReleaseChar((void*)g_BgResourceManagers[1], (void*)(feat->chars[1]));
    feat->chars[1] = NULL;
    BgResMgr_ReleaseChar((void*)g_BgResourceManagers[1], (void*)(feat->chars[3]));
    feat->chars[3] = NULL;
    PaletteMgr_ReleaseResource((void*)(g_PaletteManagers[0]), (void*)(feat->palettes[0]));
    feat->palettes[0] = NULL;
    PaletteMgr_ReleaseResource((void*)g_PaletteManagers[1], (void*)(feat->palettes[1]));
    feat->palettes[1] = NULL;
    func_ov005_020ee484(feat);
    return 2;
}

// Nonmatching: Instruction matching remains.
s32 func_ov005_020ee848(BtlFeat12* feat) {
    g_DisplaySettings.engineState[0].blendMode = 1;
    Display_SetBlendLayers(0, 0, 0x2F);
    g_DisplaySettings.engineState[1].blendMode = 1;
    Display_SetBlendLayers(1, 0, 0x2F);
    Display_InitSubBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 0, 5, 0, 0x14);
    Display_InitSubBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 2, 3, 1, 0x420C);
    Display_InitSubBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 4, 5, 1, 0x4414);
    g_DisplaySettings.engineState[1].bgSettings[0].priority = 0;
    g_DisplaySettings.engineState[1].bgSettings[1].priority = 1;
    g_DisplaySettings.engineState[1].bgSettings[2].priority = 2;
    g_DisplaySettings.engineState[1].bgSettings[3].priority = 3;
    g_DisplaySettings.engineState[1].bgSettings[0].mosaic   = 0;
    g_DisplaySettings.engineState[1].bgSettings[1].mosaic   = 0;
    g_DisplaySettings.engineState[1].bgSettings[2].mosaic   = 0;
    g_DisplaySettings.engineState[1].bgSettings[3].mosaic   = 0;
    Display_SetSubLayers(0x1C);
    Display_InitMainBG1(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_256x256, GX_BG_COLORS_16, 0, 3, 0, 0xC);
    Display_InitMainBG2(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 2, 3, 1, 0x420C);
    Display_InitMainBG3(DISPLAY_BGMODE_TEXT, GX_BG_SIZE_TEXT_512x256, GX_BG_COLORS_16, 4, 1, 1, 0x4404);
    g_DisplaySettings.engineState[0].bgSettings[0].priority = 0;
    g_DisplaySettings.engineState[0].bgSettings[1].priority = 1;
    g_DisplaySettings.engineState[0].bgSettings[2].priority = 2;
    g_DisplaySettings.engineState[0].bgSettings[3].priority = 3;
    g_DisplaySettings.engineState[0].bgSettings[0].mosaic   = 0;
    g_DisplaySettings.engineState[0].bgSettings[1].mosaic   = 0;
    g_DisplaySettings.engineState[0].bgSettings[2].mosaic   = 0;
    g_DisplaySettings.engineState[0].bgSettings[3].mosaic   = 0;
    Display_SetMainLayers(0x1D);
    Display_Commit();
    func_ov005_020ee484(feat);
    return 0;
}

// Nonmatching: Instruction matching remains.
void func_ov005_020eea28(BtlFeat12* feat, u16 set) {
    u16 packIndices[4][3];
    u16 i;

    MI_CpuCopy16(data_ov005_020f078c, packIndices, sizeof(packIndices));
    for (i = 0; i < 4; i++) {
        if (feat->screenData[i] != NULL) {
            DatMgr_ReleaseData(feat->screenData[i]);
        }
        feat->screenData[i] = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecialYoshua2a, packIndices[i][set], 0);
    }
    feat->tiles0[0] = ((BgResourceData*)feat->screenData[0]->buffer)->payload;
    feat->tiles0[1] = ((BgResourceData*)feat->screenData[1]->buffer)->payload;
    feat->tiles0[2] = ((BgResourceData*)feat->screenData[2]->buffer)->payload;
    feat->tiles0[3] = ((BgResourceData*)feat->screenData[3]->buffer)->payload;
    func_0200d1d8(&feat->screens[1], 1, 2, 0, feat->tiles0, 2, 2);
}

s32 func_ov005_020eeb4c(BtlFeat12* feat) {
    Data*           temp_r0;
    Data*           temp_r0_2;
    Data*           temp_r0_3;
    Data*           temp_r0_4;
    BgResourceData* var_r0;
    BgResourceData* var_r0_2;
    BgResourceData* var_r0_3;
    void*           var_r1;
    void*           var_r4;
    void*           var_r5;
    void*           var_r6;
    void*           var_r7;
    void*           var_r8;

    temp_r0           = feat->pack;
    var_r1            = Data_GetPackEntryData(temp_r0, 2);
    var_r4            = Data_GetPackEntryData(temp_r0, 3);
    var_r5            = Data_GetPackEntryData(temp_r0, 1);
    var_r6            = Data_GetPackEntryData(temp_r0, 6);
    var_r7            = Data_GetPackEntryData(temp_r0, 7);
    var_r8            = Data_GetPackEntryData(temp_r0, 5);
    feat->chars[1]    = BgResMgr_AllocChar32(g_BgResourceManagers[1], var_r1,
                                             g_DisplaySettings.engineState[1].bgSettings[2].charBase, 0, 0x8000);
    feat->chars[3]    = BgResMgr_AllocChar32(g_BgResourceManagers[1], var_r4,
                                             g_DisplaySettings.engineState[1].bgSettings[3].charBase, 0, 0x8000);
    feat->palettes[1] = PaletteMgr_AllocPalette((void*)g_PaletteManagers[1], (void*)var_r5, 0U, 0, 0xFU);
    feat->chars[0]    = BgResMgr_AllocChar32(g_BgResourceManagers[0], var_r6,
                                             g_DisplaySettings.engineState[0].bgSettings[2].charBase, 0, 0x8000);
    feat->chars[2]    = BgResMgr_AllocChar32(g_BgResourceManagers[0], var_r7,
                                             g_DisplaySettings.engineState[0].bgSettings[3].charBase, 0, 0x8000);
    feat->palettes[0] = PaletteMgr_AllocPalette((void*)(g_PaletteManagers[0]), (void*)var_r8, 0U, 0, 0xFU);
    temp_r0_2         = feat->pack;
    var_r0            = Data_GetPackEntryData(temp_r0_2, 4);
    feat->tiles1[0]   = var_r0->payload;
    temp_r0_3         = feat->pack;
    var_r0_2          = Data_GetPackEntryData(temp_r0_3, 8);
    feat->tiles2[0]   = var_r0_2->payload;
    temp_r0_4         = feat->pack;
    var_r0_3          = Data_GetPackEntryData(temp_r0_4, 9);
    feat->tiles3[0]   = var_r0_3->payload;
    func_0200d1d8((void*)(&feat->screens[3]), 1, 3, 0, (void*)(&feat->tiles1[0]), 1, 1);
    func_0200d1d8((void*)(&feat->screens[0]), 0, 2, 0, (void*)(&feat->tiles2[0]), 1, 1);
    func_0200d1d8((void*)(&feat->screens[2]), 0, 3, 0, (void*)(&feat->tiles3[0]), 1, 1);
    func_0200d858(&feat->screens[1], 0, 0, 0);
    func_0200d858(&feat->screens[3], 0, 0, 0);
    func_0200d858(&feat->screens[0], 0, 0, 0);
    func_0200d858(&feat->screens[2], 0, 0, 0);
    PaletteMgr_Flush((void*)g_PaletteManagers[1], (void*)(feat->palettes[1]));
    PaletteMgr_Flush((void*)(g_PaletteManagers[0]), (void*)(feat->palettes[0]));
    (*(s16*)&feat->unk_90A) = 0x82;
    feat->unk_910           = 0;
    feat->unk_920           = 0;
    feat->unk_924           = 0x8000;
    feat->unk_938           = 0;
    feat->unk_93A           = 0;
    feat->unk_93C           = 0;
    feat->unk_93E           = 0U;
    feat->unk_910           = 0x37000;
    feat->unk_914           = 0x112000;
    feat->unk_920           = 0;
    feat->unk_924           = -0x40000;
    feat->unk_91C           = -0x8000;
    feat->unk_92C           = -0x8000;
    feat->unk_948           = 0x4CD;
    feat->unk_94C           = -0x19A;
    feat->unk_950           = 0x666;
    (*(s16*)&feat->unk_90A) = 0xC8;
    feat->unk_93E           = 0U;
    feat->unk_940           = 5;
    func_ov005_020eea28(feat, feat->unk_93E);
    func_ov005_020ec97c(&gBattle->specialPool, 0, 2);
    func_ov005_020ec97c(&gBattle->specialPool, 1, 2);
    SndMgr_StartPlayingSE(0x171);
    func_ov005_020ee484(feat);
    return 0;
}

s32 func_ov005_020eef64(BtlFeat12* feat) {
    u16 temp_r0;
    u16 temp_r1;

    feat->unk_948 = (s32)(feat->unk_948 + 4);
    feat->unk_94C = (s32)(feat->unk_94C - 0x3D);
    if (feat->unk_90A == 0x32) {
        EasyFade_FadeBothDisplays(FADER_LINEAR, 0x10, 0xCCD);
    }
    temp_r0 = feat->unk_940;
    if (temp_r0 != 0) {
        feat->unk_940 = (u16)(temp_r0 - 1);
    } else {
        feat->unk_940 = 5U;
        feat->unk_93E = (u16)(feat->unk_93E + 1);
        feat->unk_93E = (u16)(feat->unk_93E % 3);
        func_ov005_020eea28(feat, feat->unk_93E);
    }
    feat->unk_910 = (s32)(feat->unk_910 + feat->unk_948);
    feat->unk_914 = (s32)(feat->unk_914 + feat->unk_94C);
    feat->unk_924 = (s32)(feat->unk_924 + feat->unk_950);
    temp_r1       = feat->unk_90A;
    if (temp_r1 != 0) {
        feat->unk_90A = (u16)(temp_r1 - 1);
    } else {
        func_ov005_020ee484(feat);
    }
    return 0;
}

/// Read a trajectory word using the retail overlay's data/BSS boundary.
static s32 BtlPlayer02_TrajectoryWord(u32 offset) {
    if (offset < 376)
        return data_ov005_020f0aa8[offset / 4];
    if (offset == 376)
        return data_ov005_020f0c20[0];
    if (offset == 380)
        return data_ov005_020f0c24[0];
    return data_ov005_020f0c28[(offset - 384) / 4];
}

// Nonmatching: Instruction matching remains.
void func_ov005_020ef05c(BtlFeat12* self, u16 elapsed) {
    u16 sequence   = self->sequence;
    u16 slot       = sequence % 15;
    u16 trajectory = sequence % 25;
    u16 animation;
    if (elapsed % 5 != 0) {
        return;
    }
    self->spawned = 1;
    if (self->objects[slot].active != 0) {
        BtlSprite_Release(&self->objects[slot].sprite);
    }
    self->objects[slot].active    = 1;
    self->objects[slot].animation = data_ov005_020f0aa8[slot * 4 + 2];
    animation                     = self->objects[slot].animation;
    BtlSprite_LoadFromTable(2, &self->objects[slot].sprite, &Iden_BtlSpecialYoshua2b, data_ov005_020f07a4, animation,
                            data_ov005_020f0770[animation % 3], 0x118);
    BtlSprite_SetFlip(&self->objects[slot].sprite, 0);
    self->objects[slot].x             = (RNG_Next(21) + 118) << 12;
    self->objects[slot].y             = (RNG_Next(31) + 325) << 12;
    self->objects[slot].velocityX     = FX_Mul(BtlPlayer02_TrajectoryWord(trajectory * 16), 0x3000);
    self->objects[slot].velocityY     = FX_Mul(BtlPlayer02_TrajectoryWord(trajectory * 16 + 4), 0x3000);
    self->objects[slot].rotation      = slot * 2000;
    self->objects[slot].rotationSpeed = (slot + 1) * 50 + 100;
    self->objects[slot].scale         = 410;
    self->objects[slot].scaleSpeed    = BtlPlayer02_TrajectoryWord(trajectory * 16 + 12);
    self->sequence++;
}

// Nonmatching: Instruction matching remains.
s32 func_ov005_020ef28c(BtlFeat12* feat) {
    Data* temp_r0;
    u32   temp_r1_5;
    void* var_r1;
    void* var_r4;
    void* var_r5;
    void* var_r6;

    func_ov005_020ef8c4(feat);
    feat->pack = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial2_Yoshua, 4, 0);
    g_DisplaySettings.controls[0].layers &= ~4;
    g_DisplaySettings.controls[1].layers &= ~4;
    temp_r0           = feat->pack;
    var_r1            = Data_GetPackEntryData(temp_r0, 2);
    var_r4            = Data_GetPackEntryData(temp_r0, 1);
    var_r5            = Data_GetPackEntryData(temp_r0, 6);
    var_r6            = Data_GetPackEntryData(temp_r0, 5);
    feat->chars[3]    = BgResMgr_AllocChar32(g_BgResourceManagers[1], var_r1,
                                             g_DisplaySettings.engineState[1].bgSettings[3].charBase, 0, 0x8000);
    feat->palettes[1] = PaletteMgr_AllocPalette((void*)g_PaletteManagers[1], (void*)var_r4, 0U, 0, 0xFU);
    feat->chars[2]    = BgResMgr_AllocChar32(g_BgResourceManagers[0], var_r5,
                                             g_DisplaySettings.engineState[0].bgSettings[3].charBase, 0, 0x8000);
    feat->palettes[0] = PaletteMgr_AllocPalette((void*)(g_PaletteManagers[0]), (void*)var_r6, 0U, 0, 0xFU);
    feat->tiles1[0]   = ((BgResourceData*)Data_GetPackEntryData(feat->pack, 3))->payload;
    feat->tiles1[1]   = ((BgResourceData*)Data_GetPackEntryData(feat->pack, 4))->payload;
    feat->tiles3[0]   = ((BgResourceData*)Data_GetPackEntryData(feat->pack, 7))->payload;
    feat->tiles3[1]   = ((BgResourceData*)Data_GetPackEntryData(feat->pack, 8))->payload;
    func_0200d1d8((void*)(&feat->screens[3]), 1, 3, 0, (void*)(&feat->tiles1[0]), 2, 1);
    func_0200d1d8((void*)(&feat->screens[2]), 0, 3, 0, (void*)(&feat->tiles3[0]), 2, 1);
    ScreenMapper_UnbindLayer(0, 2);
    ScreenMapper_UnbindLayer(1, 2);
    feat->tiles0[0] = NULL;
    feat->tiles2[0] = NULL;
    func_0200d858(&feat->screens[3], 0, 0, 0);
    func_0200d858(&feat->screens[2], 0, 0, 0);
    PaletteMgr_Flush((void*)g_PaletteManagers[1], (void*)(feat->palettes[1]));
    PaletteMgr_Flush((void*)(g_PaletteManagers[0]), (void*)(feat->palettes[0]));
    (*(s16*)&feat->unk_90A)              = 0x82;
    feat->unk_918                        = 0x80000;
    feat->unk_91C                        = 0;
    feat->unk_928                        = 0x80000;
    feat->unk_92C                        = 0;
    feat->unk_938                        = 0;
    feat->unk_93A                        = 0;
    (*(s16*)&feat->unk_93E)              = 0;
    feat->unk_93C                        = 0;
    (*(s16*)&feat->unk_93E)              = 0;
    (*(s16*)&feat->unk_90A)              = 0xB4;
    (*(s16*)&feat->sequence)             = 0;
    temp_r1_5                            = g_DisplaySettings.controls[0].layers & ~4;
    g_DisplaySettings.controls[0].layers = temp_r1_5;
    Display_SetMainLayers(temp_r1_5 | 2);
    g_DisplaySettings.controls[1].layers |= 2;
    switch (g_DisplaySettings.engineState[0].bgSettings[1].bgMode) {
        default:
            break;
        case DISPLAY_BGMODE_AFFINE:
        case DISPLAY_BGMODE_PLTT:
        case DISPLAY_BGMODE_BMP256:
        case DISPLAY_BGMODE_BMPDIRECT:
        case DISPLAY_BGMODE_BMPLARGE:
            g_DisplaySettings.engineState[0].bgAffines[1].unk_14 = 1;
            break;
    }
    g_DisplaySettings.engineState[0].bgOffsets[1].hOffset = 0;
    g_DisplaySettings.engineState[0].bgOffsets[1].vOffset = 0x8000;
    switch (g_DisplaySettings.engineState[1].bgSettings[1].bgMode) {
        default:
            break;
        case DISPLAY_BGMODE_AFFINE:
        case DISPLAY_BGMODE_PLTT:
        case DISPLAY_BGMODE_BMP256:
        case DISPLAY_BGMODE_BMPDIRECT:
        case DISPLAY_BGMODE_BMPLARGE:
            g_DisplaySettings.engineState[1].bgAffines[1].unk_14 = 1;
            break;
    }
    g_DisplaySettings.engineState[1].bgOffsets[1].hOffset = 0;
    g_DisplaySettings.engineState[1].bgOffsets[1].vOffset = 0x8000;
    Display_Commit();
    BtlFeat_SplashEnm_Spawn(4, 0x19, 0x173);
    BtlFeat_SplashBg_Spawn(0, 1, 2, 0x91);
    BtlFeat_SplashBg_Spawn(1, 1, 2, 0x91);
    SndMgr_StartPlayingSE(0x172);
    func_ov005_020ee484(feat);
    return 0;
}

// Nonmatching: Instruction matching remains.
s32 func_ov005_020ef6c0(BtlFeat12* feat) {
    s32 temp_r0_2;
    s32 temp_r1_2;
    s32 var_r0;
    s32 var_r0_2;
    u16 temp_r1;
    u16 temp_r1_3;
    u16 i;

    for (i = 0; i < 15; i++) {
        feat->objects[i].scale += feat->objects[i].scaleSpeed;
        if (feat->objects[i].scale > 0x1000) {
            feat->objects[i].scale = 0x1000;
        }
    }
    temp_r1 = feat->unk_940;
    if (temp_r1 == 0) {
        feat->unk_940 = 0U;
        if (feat->unk_93C != 0) {
            var_r0 = RNG_Next(3U) + 6;
        } else {
            var_r0 = RNG_Next(3U) - 8;
        }
        feat->unk_918 = (s32)(feat->unk_918 + (var_r0 << 0xC));
        temp_r0_2     = feat->unk_918;
        if (temp_r0_2 < 0x78000) {
            feat->unk_918 = 0x78000;
            feat->unk_93C = (u16)(feat->unk_93C + 1);
            feat->unk_93C = (u16)(feat->unk_93C & 1);
        } else if (temp_r0_2 > 0x88000) {
            feat->unk_918 = 0x88000;
            feat->unk_93C = (u16)(feat->unk_93C + 1);
            feat->unk_93C = (u16)(feat->unk_93C & 1);
        }
        if (feat->unk_93E != 0) {
            var_r0_2 = RNG_Next(3U) + 6;
        } else {
            var_r0_2 = RNG_Next(0xFU) - 8;
        }
        feat->unk_91C = (s32)(feat->unk_91C + (var_r0_2 << 0xC));
        temp_r1_2     = feat->unk_91C;
        if (temp_r1_2 < -0x8000) {
            feat->unk_91C = -0x8000;
            feat->unk_93E = (u16)(feat->unk_93E + 1);
            feat->unk_93E = (u16)(feat->unk_93E & 1);
        } else if (temp_r1_2 > 0x8000) {
            feat->unk_91C = 0x8000;
            feat->unk_93E = (u16)(feat->unk_93E + 1);
            feat->unk_93E = (u16)(feat->unk_93E & 1);
        }
    } else {
        feat->unk_940 = (u16)(temp_r1 - 1);
    }
    feat->unk_928 = (s32)(feat->unk_918);
    feat->unk_92C = (s32)(feat->unk_91C);
    func_ov005_020ef05c(feat, (u16)(0xB4 - feat->unk_90A));
    if (feat->unk_90A == 0x32) {
        func_ov005_020efaf4();
    }
    temp_r1_3 = feat->unk_90A;
    if (temp_r1_3 != 0) {
        feat->unk_90A = (u16)(temp_r1_3 - 1);
    } else {
        func_ov005_020ee484((void*)feat);
    }
    return 0;
}

void func_ov005_020ef8c4(BtlFeat12* feat) {
    u16 i;

    ScreenMapper_UnbindLayer(0, 2);
    ScreenMapper_UnbindLayer(0, 3);
    ScreenMapper_UnbindLayer(1, 2);
    ScreenMapper_UnbindLayer(1, 3);
    if (feat->chars[1] != NULL) {
        BgResMgr_ReleaseChar(g_BgResourceManagers[1], feat->chars[1]);
        feat->chars[1] = NULL;
    }
    if (feat->chars[3] != NULL) {
        BgResMgr_ReleaseChar(g_BgResourceManagers[1], feat->chars[3]);
        feat->chars[3] = NULL;
    }
    if (feat->chars[0] != NULL) {
        BgResMgr_ReleaseChar(g_BgResourceManagers[0], feat->chars[0]);
        feat->chars[0] = NULL;
    }
    if (feat->chars[2] != NULL) {
        BgResMgr_ReleaseChar(g_BgResourceManagers[0], feat->chars[2]);
        feat->chars[2] = NULL;
    }
    if (feat->spawned != 0) {
        feat->spawned = 0;
        for (i = 0; i < 15; i++) {
            if (feat->objects[i].active != 0) {
                feat->objects[i].active = 0;
                BtlSprite_Release(&feat->objects[i].sprite);
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (feat->screenData[i] != NULL) {
            DatMgr_ReleaseData(feat->screenData[i]);
            feat->screenData[i] = NULL;
        }
    }
    if (feat->palettes[0] != NULL) {
        PaletteMgr_ReleaseResource(g_PaletteManagers[0], feat->palettes[0]);
        feat->palettes[0] = NULL;
    }
    if (feat->palettes[1] != NULL) {
        PaletteMgr_ReleaseResource(g_PaletteManagers[1], feat->palettes[1]);
        feat->palettes[1] = NULL;
    }
    if (feat->pack == NULL) {
        return;
    }
    DatMgr_ReleaseData(feat->pack);
    feat->pack = NULL;
}

s32 func_ov005_020efa6c(BtlFeat12* feat) {
    func_ov005_020ef8c4(feat);
    func_ov005_020ee484(feat);
    return 0;
}

s32 func_ov005_020efa88(BtlFeat12* feat) {
    feat->unk_938 = 0x1E;
    func_ov005_020ee484(feat);
    return 2;
}

s32 func_ov005_020efaa4(BtlFeat12* feat) {
    u16 temp_r2;

    temp_r2 = (*(u16*)&feat->unk_938);
    if (temp_r2 != 0) {
        (*(u16*)&feat->unk_938) = (u16)(temp_r2 - 1);
    } else {
        func_ov005_020ee484(feat);
    }
    return 0;
}

s32 func_ov005_020efacc(BtlFeat12* feat) {
    EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x800);
    func_ov005_020ee484(feat);
    return 0;
}

void func_ov005_020efaf4(void) {
    EasyFade_FadeBothDisplays(FADER_LINEAR, 0x10, 0x800);
}

void func_ov005_020efb0c(BtlFeat12* feat) {
    MI_CpuSet(feat, 0U, 0x960U);
    feat->unk_930 = BtlList_GetHead(&gBattle->enemiesMain);
    feat->unk_934 = BtlList_GetHead(&gBattle->enemiesSub);
    feat->pack    = DatMgr_LoadPackEntry(1, NULL, 0, &Iden_BtlSpecial2_Yoshua, 3, 0);
    func_ov005_020ee4a8(feat, data_ov005_020f0a74);
}

s32 func_ov005_020efb98(TaskPool* pool, Task* task, void* args) {
    func_ov005_020efb0c(task->data);
    return 1;
}

// Nonmatching: Instruction matching remains.
s32 func_ov005_020efbac(TaskPool* pool, Task* task, void* args) {
    BtlFeat12*       feat = task->data;
    BtlFeat12Object* object;
    s32              result;
    s32              x;
    s32              y;
    u16              i;

    if (feat->states[feat->stateIndex] == NULL) {
        return 0;
    }
    do {
        result = feat->states[feat->stateIndex](feat);
    } while (result == 2);
    if (result == 1) {
        return 0;
    }
    if (feat->spawned != 0) {
        for (i = 0; i < 15 && i < feat->sequence; i++) {
            object = &feat->objects[i];
            if (object->active != 0) {
                object->x += object->velocityX;
                object->y += object->velocityY;
                object->rotation += object->rotationSpeed;
                x = object->x >> 12;
                y = object->y >> 12;
                if (y < 0xDE && object->sprite.sprite.bits_0_1 == 2) {
                    BtlSprite_Release(&object->sprite);
                    BtlSprite_LoadFromTable(1, &object->sprite, &Iden_BtlSpecialYoshua2b, data_ov005_020f07d4,
                                            object->animation, data_ov005_020f0770[object->animation % 3], 0x118);
                    BtlSprite_SetAnimFromTable(&object->sprite, object->animation, 1);
                }
                if (y < 0 || y > 0x1DE || x < -0x1E || x > 0x11E) {
                    object->active = 0;
                    BtlSprite_Release(&object->sprite);
                }
                BtlSprite_Update(&object->sprite);
            }
        }
    }
    if (feat->tiles0[0] != NULL) {
        Display_SetBGOffset(feat->screens[1].engineId, feat->screens[1].bgLayer, feat->unk_910, feat->unk_914);
    }
    if (feat->tiles1[0] != NULL) {
        Display_SetBGOffset(feat->screens[3].engineId, feat->screens[3].bgLayer, feat->unk_918, feat->unk_91C + 0x8000);
    }
    if (feat->tiles2[0] != NULL) {
        Display_SetBGOffset(feat->screens[0].engineId, feat->screens[0].bgLayer, feat->unk_920, feat->unk_924);
    }
    if (feat->tiles3[0] != NULL) {
        Display_SetBGOffset(feat->screens[2].engineId, feat->screens[2].bgLayer, feat->unk_928, feat->unk_92C + 0x8000);
    }
    return 1;
}

// Nonmatching: Instruction matching remains.
s32 func_ov005_020eff7c(TaskPool* pool, Task* task, void* args) {
    BtlFeat12*       feat = task->data;
    BtlFeat12Object* object;
    u16              i;
    s32              x;
    s32              y;

    if (feat->spawned != 0) {
        for (i = 0; i < 15 && i < feat->sequence; i++) {
            object = &feat->objects[i];
            if (object->active != 0) {
                x = (s16)(object->x >> 12);
                y = (s16)(object->y >> 12);
                BtlSprite_SetAffineTransform(&object->sprite, object->rotation, object->scale, object->scale, 1);
                if (y < 0xDE) {
                    BtlSprite_SetPosition(&object->sprite, x, y);
                    BtlSprite_SetSortKey(&object->sprite, 0);
                    BtlSprite_Render(&object->sprite);
                } else if (y > 0xE2) {
                    BtlSprite_SetPosition(&object->sprite, x, (s16)(y - 0x100));
                    BtlSprite_SetSortKey(&object->sprite, 0);
                    BtlSprite_Render(&object->sprite);
                }
            }
        }
    }
    return 1;
}

s32 func_ov005_020f0074(TaskPool* pool, Task* task, void* args) {
    func_ov005_020ef8c4(task->data);
    return 1;
}

s32 func_ov005_020f0088(TaskPool* pool, Task* task, void* arg2, s32 arg3) {
    TaskStages stages = data_ov005_020f077c;
    return stages.iter[arg3](pool, task, arg2);
}
