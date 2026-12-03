#include "Battle/Enemy/Boss/Boss03.h"
#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlCollision.h"
#include "Battle/Core/BtlHit.h"
#include "Battle/Core/BtlMgr.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlStage.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Enemy/BtlEnm/BtlEnm013.h"
#include "Battle/Enemy/BtlEnm/BtlEnm024.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Battle/Enemy/Tasks/BtlEnmShot.h"
#include "Engine/Core/DMA.h"
#include "Engine/Core/Interrupts.h"
#include "Engine/EasyTask.h"
#include "Engine/File/BinMgr.h"
#include "Engine/File/DatMgr.h"
#include "Engine/IO/EasyFade.h"
#include "Engine/IO/Input.h"
#include "Engine/Math/Random.h"
#include "Engine/Resources/ResourceMgr.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "Otosu/OtosuGame.h"
#include "SpriteMgr.h"

#include <nitro/fx.h>
#include <nitro/mi/cpumem.h>

// void  BtlSprite_SetSortKey(void*, s32);                                                /* extern */
// void  BtlStage_WorldToScreen(s32, s16*, s16*, s32, ...);                                 /* extern */
// s32   BtlStage_ToScreenX(s32, s32);                                                  /* extern */
// void   BtlCollision_SetDisabled(void**, s32);                                               /* extern */
// void  BtlSe_Play(s32);                                                       /* extern */
// s32   BtlEnmMgr_IsSubScreen(void**);                                                    /* extern */
// s32   BtlEnmMgr_IsPausedForSpecial();                                                          /* extern */
// s32   BtlEnmMgr_IsSpecialActive();                                                          /* extern */
// void  BtlEnmMgr_InitActor(void*, s32);                                                /* extern */
// void  BtlEnmAi_LoadMainSprite(void**);                                                    /* extern */
// void  BtlEnmAi_UpdateMain(void**);                                                    /* extern */
// void  BtlEnmAi_Render();                                                          /* extern */
// void  BtlEnmAi_ReleaseMain(s32);                                                       /* extern */
// void  BtlEnmAi_FacePlayer(void**);                                                    /* extern */
// void  BtlEnmAi_Defeat(void*);                                                     /* extern */
// s32   BtlEnmAi_AttackAt(u16, void*, s32, s32, s32);                                 /* extern */
// void  func_ov003_020cb128(void*, s32, u32);                                           /* extern */
// void  func_ov003_020cb130(void*, void*, s32, s32, void*);                             /* extern */
// void  func_ov003_020cb150(void*);                                                     /* extern */
// void  func_ov003_020cb194(void*);                                                     /* extern */
// void  func_ov003_020cb200(void*, u16);                                                /* extern */
// void  func_ov003_020cb304(void*, u16);                                                /* extern */
// s32   func_ov003_020cb32c(void*, s32);                                                /* extern */
// void* func_ov003_020cb42c(s32, s32, s32);                                             /* extern */
// s32   func_ov003_020cb648(void*, s32);                                                /* extern */
// s32   func_ov003_020cb764(s32);                                                       /* extern */
// s16   func_ov003_020cb910(void**, void**, void**, s32, s32, s32, s32, s32, s32, s32); /* extern */
// s32   func_ov003_020cba54(s32, s32, s32, s32, s32, s32);                              /* extern */
// void  func_ov003_020cc38c(s32, s32, s32, s32);                                        /* extern */
// void* func_ov003_020cc750(s32);                                                       /* extern */
// s32   BtlHit_AttackCharacter(s32, void*, s32);                                           /* extern */
// void  BtlMgr_AddExp(s32);                                                       /* extern */
// s32   BtlEnmAi_IsBusy(void*);                                                     /* extern */
// void  func_ov003_020cb264(void*, void*);                                              /* extern */
// s32   func_ov003_020cb348(void*, s32);                                                /* extern */
// s32   func_ov003_020cb3c4(s32, s32);                                                  /* extern */
// s32   BtlStage_ClampToFloor(void*, void*, s32, s32);                                    /* extern */
// s32   BtlEnmMgr_CreatePairTasks(s32, s32, s32*, s32*, s32*, s32*);                          /* extern */
// void  BtlEnmAi_AddToList(void*);                                                     /* extern */
// void  BtlEnmAi_RemoveFromList(void*);                                                     /* extern */
// s32   func_ov003_020cb55c(void*);                                                     /* extern */
// s32   func_ov003_020cb744(s32, ...);                                                  /* extern */
// s32   func_ov003_020cb7a4(s32);                                                       /* extern */
// void  func_ov003_020cbafc(void*, void*, void*, s32, s32, s32, s32, s32, s32, s32);    /* extern */
// s32   func_ov003_020cc5d0(void**);                                                    /* extern */
// void  BtlStage_SetFieldRect(s32, s32, s32, s32, s32, s32);                              /* extern */
// void  BtlStage_SetCameraTarget(s32, s32, s32, s32);                                        /* extern */
// s16   BtlStage_ToScreenY(s32, s32, s32);                                             /* extern */
// void  BtlCollision_Add(void*, s32, s32, s32);                                      /* extern */
// void  BtlCollision_Remove(s32);                                                       /* extern */
// void  BtlCollision_SetPosition(void*, s32, s32, s32);                                      /* extern */
// s32   BtlCollision_GetLayerList(s32);                                                       /* extern */
// void  BtlCollision_CollideAll(s32, s32);                                                  /* extern */
// void* BtlList_GetHead(s32);                                                       /* extern */
// void* BtlList_GetNext(void*);                                                     /* extern */
// s32   BtlObsMgr_SpawnTask(u16, void*, s32, void*);                                    /* extern */
// void  BtlHit_AttackActor(s32, void*, void*, s32);                                    /* extern */
// void  BtlMgr_AddUnitHp(s32, void*, s16);                                           /* extern */
// void  BtlPop_Num_Spawn(s32, s16, void*, s32);                                      /* extern */
// void  BtlEnmMgr_PlaySe(s32, s32, s32);                                             /* extern */
// void  BtlEnmAi_ResetState();                                                          /* extern */
// s32   BtlEnmAi_RollIdleTime(void*);                                                     /* extern */
// s32   BtlEnmAi_RollAttack(void*);                                                     /* extern */
// void  BtlEnmAi_LoadSubSprite(void*);                                                     /* extern */
// void  BtlEnmAi_UpdateSub(void*);                                                     /* extern */
// void  BtlEnmAi_FacePartner(void*);                                                     /* extern */
// s32   BtlEnmAi_UpdateEntrance(void*);                                                     /* extern */
// s32   BtlEnmAi_UpdateSubStagger(void*, s32);                                                /* extern */
// s32   BtlEnmAi_UpdateMainStagger(void*, s32);                                                /* extern */
// void* BtlEnmAi_UpdateSpecialWait(void*, s32, s32);                                           /* extern */
// void  BtlEnmAnim_LayerInitLoaded(void*, void*, s32, s32, s32, s32);                          /* extern */
// void  BtlEnmAnim_LayerInit(void*, void*, void*, void*, void*);                         /* extern */
// void  BtlEnmAnim_LayerSetFrames(void*, void*);                                              /* extern */
// void  BtlEnmAnim_LayerChain(void*, void*);                                              /* extern */
// void  BtlEnmAnim_LayerUpdate(void*);                                                     /* extern */
// void  BtlEnmAnim_LayerRelease(void*);                                                     /* extern */
// void  BtlCmdDeck_Disable();                                                          /* extern */
// void  BtlHit_LoadSpark(s32, void**, s32);                                          /* extern */
// void  BtlHit_DrawSpark(s32, s32, s32);                                             /* extern */
// void  BtlHit_LoadSparkForActor(s32, void**, void**);                                       /* extern */
// void  BtlBadgeActor_Request(s32, s32);                                                  /* extern */
// void  func_ov003_020bb48c(s32, u8, s32, s32, s32, s32, s32);                          /* extern */
// void* BtlEnmMgr_GetParams(void*);                                                     /* extern */
// void  BtlEnmAi_AddToMainList(void**);                                                    /* extern */
// void  BtlEnmAi_DefeatSub();                                                          /* extern */
// s32   BtlEnmAi_UpdateSubDeath();                                                          /* extern */
// s32   BtlEnmAi_UpdateBossDeath();                                                          /* extern */
// s32   BtlHit_AttackAt(s32, void*, s32, s32, s32);                                 /* extern */
// void  BtlEnmMgr_LinkWithGroup(void**, s32);                                               /* extern */
// void  BtlEnmAi_AddToSubList(void**);                                                    /* extern */
// void  BtlEnmAi_RemoveFromSubList(s32);                                                       /* extern */
// s32   BtlEnmAi_UpdateWarp();                                                          /* extern */
// s32   BtlEnmAi_UpdateMainDeath();                                                          /* extern */
// s32   BtlEnmAi_UpdateSubDefeat();                                                          /* extern */
/* extern */
/* extern */
/* extern */
// void  BtlEnmAi_SetFacing(void*, s32);                                                /* extern */
// s32   BtlEnmAi_UpdateFlash(void*);                                                     /* extern */
// s32   BtlEnmAi_UpdateLaunch(void*, s32);                                                /* extern */
// s32   BtlEnmAi_UpdateMainDefeat();                                                          /* extern */
// void  func_ov003_020cb520(void*, s32);                                                /* extern */
// void  func_ov003_020cb578(void*, s32);                                                /* extern */
// void  func_ov003_020cb5b0(void*, s32, s32);                                           /* extern */
// void  func_ov003_020cbcb4(s32*, s32*, u16, s32, s32);                                 /* extern */
// s32   func_ov003_020cc300(void*, s32);                                                /* extern */
// s32   func_ov003_020cc354(void*);                                                     /* extern */
// u32   func_ov003_020cc430(void*, s32, s32, s32);                                      /* extern */
// void  func_ov003_020cc784(void*, s32);                                                /* extern */
// s32   func_ov003_020cc7c0(s16, s16, s32);                                             /* extern */
// void  func_ov003_020cc834(void*, void*, void*, s32, s32);                             /* extern */
// void  func_ov003_020cd988(void*, void*, void*, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
//                           s32);                                                       /* extern */
// void  func_ov003_020d0518(void*, s32, s32, s32, void*, s32, s32, s32, s32, s32);      /* extern */
// void  func_ov003_020d1dc0(void*, s32, s32, s32, s32);                                 /* extern */
// void  func_ov003_020d23e8(void*, u16, s32, s32, s32, s32);                            /* extern */
// void  func_ov003_020d2bc0(void**);                                                    /* extern */
// s32   BtlStage_ToWorldX(s32, s32);                                                  /* extern */
// void  BtlHit_DrawSparkOnActor(void*, void*);                                              /* extern */
// void  BtlEnmAi_UpdateAffine();                                                          /* extern */
// void  BtlEnmAi_FaceMainCentre(void*);                                                     /* extern */

static void func_ov017_0213ee0c();
static void func_ov017_0213efa8(s32*, s32*);
static void func_ov017_02140a8c(s32, void*, s32, s32);
static void func_ov017_02140b14(u32 arg0, BattleSprite* arg1, s32 arg2, s32 arg3);
static void func_ov017_0213df24(s32 arg0);
static void func_ov017_0213e074();
static void func_ov017_0213e088(u32 arg0, s32 arg1);
static s32* func_ov017_0213e204(s32 arg0);
static void func_ov017_0213f394(void* arg0);
static void func_ov017_0213f4cc(void* arg0);
static s32  func_ov017_0213f630(s32 arg0, BattleEnemyActor* arg1, void* arg2);
static s32  func_ov017_0213731c(void*, s32);
static s32  func_ov017_021373d8(void*, s32);
static s32  func_ov017_02137494(void*, s32);
static s32  func_ov017_02137600(void*, s32);
static s16  func_ov017_02137730(void*, s32);
static void func_ov017_0213778c(void*, s32, s32, s32);
static s32  func_ov017_0213779c(void*);
static s32  func_ov017_021377d4(void*);
static void func_ov017_02137848(void*, s32);
static s32  func_ov017_0213789c(s32, s32);
static s32  func_ov017_021378e4();
static void func_ov017_0213d6b4(s32, s32);
static void func_ov017_0213e17c(u32, s32);
static void func_ov017_0213e3a4();
static void func_ov017_0213e3b8();
static s32  func_ov017_0213eeb8();
static s32  func_ov017_0213ef4c();
static void func_ov017_0213f0bc(s32);
static void func_ov017_0213f15c(s32);
static void func_ov017_0213f20c(u8);
static s32  func_ov017_0213f5fc(s32);
static void func_ov017_02140b9c(void*, s16);
static s32  func_ov017_02140c40(void*, s32, s32, s32, s16);
static void func_ov017_02133718(void* arg0);
static void func_ov017_02133ad0(void* arg0);
static void func_ov017_02133d9c(void* arg0);
static void func_ov017_0213400c(void* arg0);
static void func_ov017_02134190(void* arg0);
static void func_ov017_02134378(void* arg0);
static void func_ov017_02134600(void* arg0);
static void func_ov017_021348c0(void* arg0);
static void func_ov017_02134d58(void* arg0);
static void func_ov017_02135124(void* arg0);
static s32  func_ov017_02135438(void* arg0, s16 arg1);
static s32  func_ov017_021354e4(void* arg0, s16 arg1);
static s32  func_ov017_021355a0(void* arg0, s16* arg1, s32 arg2, s16 arg3);
static void func_ov017_02135868(void* arg0);
static void func_ov017_02135a38(void* arg0);
static void func_ov017_02135d60(void* arg0);
static s16  func_ov017_02135dac(void* arg0, s32 arg1);
static void func_ov017_02135e08(void* arg0, s32 arg1);
static void func_ov017_02135e7c(void* arg0, s32 arg1);
static s32  func_ov017_02135eb0(void* arg0, s32 arg1);
static s16  func_ov017_02135ecc(void* arg0, s32 arg1);
static void func_ov017_02135edc(void* arg0, s32 arg1, s16 arg2);
static void func_ov017_021360ac(void* arg0);
static void func_ov017_021361ac(void* arg0);
static void func_ov017_021362b0(void* arg0);
static void func_ov017_021363c4(void* arg0);
static void func_ov017_021364b8(void* arg0);
static void func_ov017_02136d90(void* arg0);
static void func_ov017_02136fa0(void* arg0);
static s32  func_ov017_02137228(void* arg0, s16 arg1);
static s32  func_ov017_0213727c(void* arg0, s32 arg1, s16 arg2);
static s32  func_ov017_0213cfec(void*, s32);
static s16  func_ov017_0213d13c(void*, s32);
static void func_ov017_0213d198(void*, s32, s32, s32);
static s32  func_ov017_0213d1a8(void*);
static void func_ov017_0213d1e0(void*, s32);
static s32  func_ov017_0213d27c(s32, s32);
static s32  func_ov017_0213d298(void*);
static s32  func_ov017_0213d2f4(void*);
static void func_ov017_02140cbc(void*);
static void func_ov017_02137d64(void* arg0);
static void func_ov017_02137edc(void* arg0);
static void func_ov017_02137fd0(void* arg0);
static void func_ov017_02138048(void* arg0);
static void func_ov017_021380dc(void* arg0);
static void func_ov017_021389d0(void* arg0);
static void func_ov017_02138b70(void* arg0);
static s32  func_ov017_02138eb4(void* arg0, s32 arg1, s16 arg2);
static s32  func_ov017_02138fdc(void* arg0, s16 arg1);
static s32  func_ov017_0213903c(void* arg0, s16 arg1);
static s32  func_ov017_021390e4(void* arg0, s16 arg1);
static s32  func_ov017_02139194(void* arg0, s16 arg1);
static s32  func_ov017_021392b8(void* arg0, s32 arg1);
static s16  func_ov017_02139408(void* arg0, s32 arg1);
static void func_ov017_02139464(void* arg0, s32 arg1, s32 arg2, s32 arg3);
static s32  func_ov017_02139474(void* arg0);
static void func_ov017_021394ac(void* arg0, s32 arg1);
static s32  func_ov017_02139534(void* arg0, s32 arg1);
static s32  func_ov017_02139550(void* arg0);
static void func_ov017_02139b40(void* arg0);
static void func_ov017_02139c54(void* arg0);
static void func_ov017_02139d14(void* arg0);
static void func_ov017_02139de0(void* arg0);
static void func_ov017_02139f1c(void* arg0);
static void func_ov017_0213a01c(void* arg0);
static void func_ov017_0213a458(void* arg0);
static s32  func_ov017_0213a7a0(void* arg0, s16 arg1);
static s32  func_ov017_0213a818(void* arg0, s16 arg1);
static s32  func_ov017_0213a8e0(void* arg0, s16 arg1);
static s32  func_ov017_0213a9cc(void* arg0, s16 arg1);
static s32  func_ov017_0213ab24(void* arg0, s32 arg1);
static s16  func_ov017_0213ac5c(void* arg0, s32 arg1);
static void func_ov017_0213acc8(void* arg0, s32 arg1);
static s32  func_ov017_0213ad4c(void* arg0, s32 arg1);
static s32  func_ov017_0213ada0();
static void func_ov017_0213b594(void* arg0);
static void func_ov017_0213b6d0(void* arg0);
static void func_ov017_0213b7c4(void* arg0);
static void func_ov017_0213b83c(void* arg0);
static void func_ov017_0213b8cc(void* arg0);
static void func_ov017_0213c1d4(void* arg0);
static void func_ov017_0213c60c(void* arg0);
static s32  func_ov017_0213cbcc(void* arg0, s32 arg1, s16 arg2);
static s32  func_ov017_0213cd00(void* arg0, s16 arg1);
static s32  func_ov017_0213cd60(void* arg0, s16 arg1);
static s32  func_ov017_0213ce14(void* arg0, s16 arg1);
static s32  func_ov017_0213ced0(void* arg0, s16 arg1);

extern SubroutineArgs      data_ov017_021427b8;
extern s32                 data_ov017_021435bc;
extern s32                 data_ov017_021435be;
extern s32                 data_ov017_02143614;
extern s32                 data_ov017_02143660;
extern const char          data_ov017_021436ac[];
extern BtlBinSet           data_ov017_02143a24;
extern BtlBinEntry         data_ov017_02143a38[];
extern s32                 data_ov017_02143a40;
extern s32                 data_ov017_02143a48;
extern s32                 data_ov017_02143a50;
extern s32                 data_ov017_02143a58;
extern s32                 data_ov017_02143a60;
extern s32                 data_ov009_02123944;
extern const BinIdentifier data_ov009_02124154[];
extern const BinIdentifier data_ov009_02124610[];
extern s32                 data_ov017_02143774;
extern s32                 data_ov017_02143790;
extern s32                 data_ov017_021437ac;
extern s32                 data_ov017_02143a64;
extern s32                 data_ov017_021428fc;
extern s32                 data_ov017_02142900;
extern s32                 data_ov017_02142904;
extern SubroutineArgs      data_ov017_02142954;
extern s32                 data_ov017_02143810;
extern s32                 data_ov017_02143814;

extern const s32 data_ov017_02142be4;
extern const s32 data_ov017_02142ae4;
extern const s32 data_ov017_021429e4;
extern const s32 data_ov017_02142aa4;
extern const s32 data_ov017_021429ac;

extern s32   data_ov017_02143848;
extern s32   data_ov017_0214385c;
extern s32   data_ov017_02143870;
extern s32   data_ov017_021438a8;
static void* data_ov017_021438e0[0xE] = {
    &data_ov017_02142be4,
    &data_ov017_02142ae4,
    &data_ov017_021429e4,
    &data_ov017_02142aa4,
    &data_ov017_021429ac,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
};

extern const s32 data_ov017_0214299c; /* unable to generate initializer: unknown type; const */
extern const s32 data_ov017_02142b9c; /* unable to generate initializer: unknown type; const */
extern const s32 data_ov017_021429cc; /* unable to generate initializer: unknown type; const */
extern const s32 data_ov017_021429bc; /* unable to generate initializer: unknown type; const */
extern const s32 data_ov017_02142b64; /* unable to generate initializer: unknown type; const */
extern const s32 data_ov017_0214298c; /* unable to generate initializer: unknown type; const */
extern const s32 data_ov017_02142ac4; /* unable to generate initializer: unknown type; const */
extern const s32 data_ov017_02142994; /* unable to generate initializer: unknown type; const */
extern const s32 data_ov017_02142a84; /* unable to generate initializer: unknown type; const */
extern const s32 data_ov017_02142c34; /* unable to generate initializer: unknown type; const */
extern const s32 data_ov017_02142984; /* unable to generate initializer: unknown type; const */
extern const s32 data_ov017_021429fc; /* unable to generate initializer: unknown type; const */
extern const s32 data_ov017_02142b04; /* unable to generate initializer: unknown type; const */
extern const s32 data_ov017_02142b34; /* unable to generate initializer: unknown type; const */

static void* data_ov017_02143918[0xE] = {
    &data_ov017_0214299c, &data_ov017_02142b9c, &data_ov017_021429cc, &data_ov017_021429bc, &data_ov017_02142b64,
    &data_ov017_0214298c, &data_ov017_02142ac4, &data_ov017_02142994, &data_ov017_02142a84, &data_ov017_02142c34,
    &data_ov017_02142984, &data_ov017_021429fc, &data_ov017_02142b04, &data_ov017_02142b34,
};
static const BinIdentifier    data_ov017_02142058      = {3, "Apl_Suy/Grp_Boss14.bin"};
static const BattleSpriteAnim data_ov017_02142970      = {13, 15, 14, 3};
static u16                    data_ov017_02142a14[0xE] = {4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4};                /* const */
static u16                    data_ov017_02142a30[0xE] = {4, 4, 4, 4, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0};                /* const */
static u16                    data_ov017_02142a4c[0xE] = {0x14, 0x40, 0x11, 0xA0, 0xC0, 0, 0, 0, 0, 0, 0, 0, 0, 0}; /* const */
static u16                    data_ov017_02142a68[0xE] = {
    0x24, 0x4C, 0x2A, 0x28, 0x40, 0x29, 0x29, 0xA4, 0xC0, 0xE8, 0xC0, 0xE0, 0x138, 0x170,
}; /* const */
extern const s32 data_ov017_02142cc8; /* unable to generate initializer: unknown type; const */
extern const s32 data_ov017_02142ccc; /* unable to generate initializer: unknown type; const */

extern s32              data_ov017_021426f8;
extern s32              data_ov017_021426fa;
extern SubroutineArgs   data_ov017_021426fc;
extern SubroutineArgs   data_ov017_02142754;
extern s32              data_ov017_02142770;
extern s32              data_ov017_02142772;
extern SubroutineArgs   data_ov017_02142780;
extern SubroutineArgs   data_ov017_0214279c;
extern s32              data_ov017_0214357c;
extern s32              data_ov017_0214357e;
extern Boss03DataStruct data_ov017_02142040;
extern s32              data_ov017_021425b8;
extern s32              data_ov017_021425c8;
extern s32              data_ov017_021425d8;
extern s32              data_ov017_021425e8;
extern s32              data_ov017_021425f8;
extern s32              data_ov017_02142608;
extern SubroutineArgs   data_ov017_02142624;
extern SubroutineArgs   data_ov017_02142640;

extern SubroutineArgs data_ov017_021426d0;
extern s32            data_ov017_021426e0;
extern s32            data_ov017_021426e2;

/////////////////////// KEEP FORWARD DECLARED ///////////////////////
static s32  func_ov017_0213064c(s32 arg0, BattleEnemyActor* arg1, void* arg2);
static s32  func_ov017_0213066c(s32 arg0, BattleEnemyActor* arg1, void* arg2);
static void func_ov017_0213ed98(s32, void*);
static void func_ov017_021337e4(void* arg0);

static void BtlBoss03_NoisAttk_CreateTask(s32* arg0);
static void BtlBoss03_FailPly_CreateTask(s32, s32);
static void BtlBoss03_SeqEntry_CreateTask(void*);
static void BtlBoss03_ShotEff_CreateTask(s32);
static void BtlBoss03_NoisAppr_CreateTask(u16 arg0, s32 arg1, s32 arg2, void* arg3, void* arg4);
static void BtlBoss03_KindanMgr_CreateTask();
static s32  BtlBoss03_AppearBlackBall_CreateTask(s32, s32, s32, s32, s32, s32, s32);
static s32  BtlBoss03_EffRush_CreateTask(void*);
static s32  BtlBoss03_EffSign_CreateTask(void*);
static void BtlBoss03_EffPosture_CreateTask(void*);
static void BtlBoss03_EffCatch_CreateTask(void*);
/////////////////////// KEEP FORWARD DECLARED ///////////////////////

static s32 Boss03_BeginFadeOut(s32 unused) {
    EasyFade_FadeBothDisplays(FADER_SMOOTH, 16, 0x1000);
    return 0;
}

static s32 func_ov017_021302b8(s32 arg0) {
    EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x1000);
    if ((arg0 > 0) && (EasyFade_IsFading() == 0)) {
        return 0;
    }
    return 1;
}

static void func_ov017_021302f0(void* arg0) {
    SubroutineArgs subroutine_arg0;
    s32            spC;
    s32            sp8;
    s32            temp_r4;
    s32            temp_r5;
    s32            var_r8;
    u16            temp_r3;
    u16            var_r2;
    u32            temp_r0;
    u32            temp_r1;
    u32            temp_r1_2;

    sp8     = data_ov017_02142040.unk20;
    spC     = data_ov017_02142040.unk24;
    temp_r4 = func_ov003_020cb744(1);
    temp_r5 = func_ov003_020cb7a4(1);
    if ((s32)(((Boss03*)arg0)->unk28 - (temp_r4 >> 1)) >= 0) {
        var_r2 = 1;
    } else {
        var_r2 = 0;
    }
    if ((s32)((Boss03*)arg0)->unk30 <= -0x20000) {
        var_r8 = 1;
    } else {
        var_r8 = 0;
    }
    temp_r0                = ((u32)(var_r8 << 0x10) >> 0xF) + var_r2 + RNG_Next(3) + 1;
    temp_r1                = temp_r0 >> 0x1F;
    temp_r3                = temp_r1 + ROTATE_RIGHT((temp_r0 << 0x1E) - temp_r1, 0x1E);
    temp_r1_2              = temp_r3 >> 0x1F;
    ((Boss03*)arg0)->unk28 = (s32)((&sp8)[temp_r1_2 + ROTATE_RIGHT((temp_r3 << 0x1F) - temp_r1_2, 0x1F)] + (temp_r4 >> 1));
    ((Boss03*)arg0)->unk2C = (s32)(temp_r5 >> 1);
    ((Boss03*)arg0)->unk30 = (s32)(&subroutine_arg0)[temp_r3 >> 1].unk0;
}

static void func_ov017_021303d4(void* arg0) {
    BOOL var_r0 = BtlEnmMgr_IsSubScreen((BattleSprite*)(arg0 + 0x84)) != 0;

    func_ov003_020cb498(var_r0, 0x3C, func_ov017_0213066c, &BtlBoss03_NoisAttk_CreateTask);
}

static void* func_ov017_02130408(s32 arg0) {
    for (s32 i = 0; i < 4; i++) {
        void* result = func_ov003_020cb42c(arg0, i + 43, 0);
        if (result != NULL) {
            return result;
        }
    }
    return NULL;
}

static void func_ov017_02130444(void* arg0, void* arg1, s32 arg2, s32 arg3, s32 arg4, void* arg5) {
    s16 sp20;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 temp_r7;
    s32 var_r11;
    s32 var_r11_2;
    s32 var_r4;
    s32 var_r4_2;
    s32 var_r5;
    s32 var_r5_2;

    s32 var_r6 = (arg5 != NULL) ? ((Boss03*)arg5)->unk30 : -0x80000;

    if (arg2 != 0) {
        var_r11 = 0;
        var_r4  = 0;
        var_r5  = 0;
        if (arg0 != NULL) {
            ((SubroutineArgs*)&sp14)->unk0 = ((Boss03*)arg0)->unk0;
            ((SubroutineArgs*)&sp14)->unk4 = (s32)((Boss03*)arg0)->unk4;
            ((SubroutineArgs*)&sp14)->unk8 = (s32)((Boss03*)arg0)->unk8;
            ((SubroutineArgs*)&sp14)->unkC = (s32)((Boss03*)arg0)->unkC;
        } else if ((arg4 == 0) && (arg5 != NULL)) {
            sp14    = ((Boss03*)arg5)->unk28;
            sp18    = ((Boss03*)arg5)->unk2C;
            var_r11 = ((Boss03*)arg5)->unk40;
            var_r4  = ((Boss03*)arg5)->unk44;
            var_r5  = ((Boss03*)arg5)->unk38;
        } else {
            sp14 = RNG_Next((func_ov003_020cb744(0) >> 0xC) + 1) << 0xC;
            sp18 = RNG_Next((func_ov003_020cb7a4(0) >> 0xC) + 1) << 0xC;
        }
        sp20 = 0;
        sp10 = BtlBoss03_AppearBlackBall_CreateTask(0, sp14, sp18, var_r6, var_r11, var_r4, var_r5);
    }

    if (arg3 != 0) {
        var_r11_2 = 0;
        var_r4_2  = 0;
        var_r5_2  = 0;
        if (arg1 != NULL) {
            ((SubroutineArgs*)&sp14)->unk0 = ((Boss03*)arg1)->unk0;
            ((SubroutineArgs*)&sp14)->unk4 = (s32)((Boss03*)arg1)->unk4;
            ((SubroutineArgs*)&sp14)->unk8 = (s32)((Boss03*)arg1)->unk8;
            ((SubroutineArgs*)&sp14)->unkC = (s32)((Boss03*)arg1)->unkC;
        } else if ((arg4 == 1) && (arg5 != NULL)) {
            sp14      = ((Boss03*)arg5)->unk28;
            sp18      = ((Boss03*)arg5)->unk2C;
            var_r11_2 = ((Boss03*)arg5)->unk40;
            var_r4_2  = ((Boss03*)arg5)->unk44;
            var_r5_2  = ((Boss03*)arg5)->unk38;
        } else {
            temp_r7 = RNG_Next(0x41) - 0x20;
            sp14    = func_ov003_020cb764(1) + (temp_r7 << 0xC);
            if (RNG_Next(0x64) >= 0x32U) {
                sp14 += 0x40000;
            } else {
                sp14 -= 0x40000;
            }
            sp18 = RNG_Next((func_ov003_020cb7a4(1) >> 0xC) + 1) << 0xC;
        }
        sp20 = 1;
        spC  = BtlBoss03_AppearBlackBall_CreateTask(1, sp14, sp18, var_r6, var_r11_2, var_r4_2, var_r5_2);
    }

    if ((arg2 != 0) && (arg3 != 0)) {
        func_ov017_0213d6b4(sp10, spC);
    }
}

static s32 func_ov017_02130630(s32 arg0) {
    func_ov003_020cb498(arg0, 0x3C, func_ov017_0213064c, NULL);
}

static s32 func_ov017_0213064c(s32 arg0, BattleEnemyActor* arg1, void* arg2) {
    s32 temp_r0 = ((Boss03*)arg1)->unk7C;

    if ((temp_r0 >= 0x2B) && (temp_r0 <= 0x2E)) {
        return 0;
    }
    return 1;
}

static s32 func_ov017_0213066c(s32 arg0, BattleEnemyActor* arg1, void* arg2) {
    s32 temp_r0;

    temp_r0 = ((Boss03*)arg1)->unk7C;
    if ((temp_r0 >= 0x2B) && (temp_r0 <= 0x2E)) {
        return 0;
    }
    ((void (*)(void*))arg2)(arg1);
    return 1;
}

/// MARK: BtlBoss03_00_RG

typedef struct BtlBoss03_00_RG {
    /* 0x000 */ BattleEnemyActor base;
    /* 0x1C0 */ s16              unk_1C0;
    /* 0x1C2 */ s16              unk_1C2;
    /* 0x1C4 */ s16              unk_1C4;
    /* 0x1C6 */ s16              unk_1C6;
    /* 0x1C8 */ void (*unk_1C8)(struct BtlBoss03_00_RG*);
    /* 0x1CC */ s32 unk_1CC;
} BtlBoss03_00_RG; // Size: 0x1D4

static void func_ov017_02130714(BtlBoss03_00_RG* rg);
static void func_ov017_021307c4(BtlBoss03_00_RG* rg);
static void func_ov017_0213082c(BtlBoss03_00_RG* rg);
static s32  func_ov017_021309d8(BtlBoss03_00_RG* rg, s16 arg1);

static s32 BtlBoss03_00_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlBoss03_00_RG = {"Tsk_BtlBoss03_00_RG", BtlBoss03_00_RG_RunTask, 0x1D4};

static void func_ov017_02130698(BtlBoss03_00_RG* rg, void (*arg1)(BtlBoss03_00_RG*)) {
    BtlEnmAi_ResetState(&rg->base);
    rg->unk_1C8      = arg1;
    rg->base.partner = 0;
    rg->base.unk_188 = 0;
}

static void func_ov017_021306c0(BtlBoss03_00_RG* rg) {
    if (rg->unk_1C0 == 0) {
        gBattle->goal = BATTLE_GOAL_SCRIPTED;
    }

    if (BtlEnmAi_UpdateEntrance(&rg->base) == 0) {
        func_ov017_02130698(rg, func_ov017_02130714);
    }
}

static void func_ov017_02130714(BtlBoss03_00_RG* rg) {
    void* temp_r4 = rg->base.unk_188;

    if (rg->unk_1C0 == 0) {
        BtlSprite_Release(&rg->base.sprite);
        func_ov017_02140a8c(1, &rg->base.sprite, 0, 0);
        BtlSprite_SetAnimFromTable(&rg->base.sprite, 1U, 0U);
    }
    if (((Boss03*)temp_r4)->unk4 != 0) {
        func_ov017_02130698(rg, func_ov017_0213082c);
        return;
    }
    if ((rg->unk_1C0 >= 10) && (func_ov017_0213ef4c() > 0)) {
        func_ov017_02130698(rg, func_ov017_021307c4);
    } else if (rg->unk_1C0 < 10) {
        rg->unk_1C0++;
    }
}

static void func_ov017_021307c4(BtlBoss03_00_RG* rg) {
    if (rg->unk_1C0 == 0) {
        BtlSe_PlayPanned(SEIDX_MINAMI_BTL_FB04, BtlStage_ToScreenX(1, rg->base.actor.position.x));
    }

    s32 prev = rg->unk_1C0;
    rg->unk_1C0++;

    if (func_ov017_021309d8(rg, prev) == 0) {
        func_ov017_02130698(rg, func_ov017_02130714);
    }
}

static void func_ov017_0213082c(BtlBoss03_00_RG* rg) {
    void* temp_r4 = rg->base.unk_188;

    switch (rg->unk_1C4) {
        case 0: {
            rg->unk_1C0 = 0;
            rg->unk_1C4 = 1;
        } break;

        case 1: {
            if (rg->unk_1C0 == 0) {
                BtlSe_PlayPanned(SEIDX_MINAMI_BTL_FB03, BtlStage_ToScreenX(1, rg->base.actor.position.x));
            }
            if (func_ov017_021309d8(rg, rg->unk_1C0) == 0) {
                rg->unk_1C0 = 0;
                rg->unk_1C4 = 2;
            } else {
                rg->unk_1C0++;
            }
        } break;

        case 2: {
            SubroutineArgs subroutine_arg0;

            if (rg->unk_1C0 == 0) {
                rg->unk_1C0++;
                BtlSprite_Release(&rg->base.sprite);
                func_ov017_02140a8c(1, &rg->base.sprite, 1, 0);
                BtlSprite_SetAnimFromTable(&rg->base.sprite, 8, 1);
            }
            if (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite) != FALSE) {
                BtlBoss03_SeqEntry_CreateTask(&subroutine_arg0);
                ((Boss03*)temp_r4)->unkC = 1;
                ((Boss03*)temp_r4)->unk8 = 1;
                rg->unk_1CC              = 0;
                rg->base.actor.flags |= ACTOR_FLAG_DEFEATED;
                BtlSprite_Release(&rg->base.sprite);
            }
        } break;
    }
}

static void func_ov017_02130990(BtlBoss03_00_RG* rg) {
    if (rg->unk_1C0 == 0) {
        rg->unk_1C0++;
    }
    if (BtlEnmAi_UpdateSpecialWait(&rg->base, 0, 0) == 0) {
        func_ov017_02130698(rg, func_ov017_02130714);
    }
}

static s32 func_ov017_021309d8(BtlBoss03_00_RG* rg, s16 arg1) {
    if (arg1 == 0) {
        BtlSprite_Release(&rg->base.sprite);
        func_ov017_02140a8c(1, &rg->base.sprite, 3, 0);
        BtlSprite_SetAnimFromTable(&rg->base.sprite, 1, 1);
        BtlEnmAi_SetFacing(&rg->base, 0);
    }

    if ((rg->base.sprite.sprite.cellIndex == 11) && (rg->base.sprite.sprite.frameTimer == 1)) {
        while (func_ov017_0213ef4c() != 0) {
            func_ov017_02140b9c(rg, 0);
        }

        BtlSe_PlayPanned(SEIDX_SE_B005_BADGE_NAGE01, BtlStage_ToScreenX(1, rg->base.actor.position.x));
    }

    return SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite) == 0;
}

static void func_ov017_02130a90(void) {
    return;
}

static s32 BtlBoss03_00_RG_Init(TaskPool* pool, Task* task, void* args) {
    BtlBoss03_00_RG* rg = task->data;

    MI_CpuSet(rg, 0, 0x1D4);
    BtlEnmMgr_InitActor(&rg->base, args);
    BtlEnmAi_LoadSubSprite(&rg->base);
    BtlEnmAi_FacePartner(&rg->base);
    rg->unk_1CC = 1;
    func_ov003_020cb520(&rg->base.actor, 0);
    rg->base.actor.position.x = (func_ov003_020cb744(1) >> 1);
    rg->base.actor.position.y = (func_ov003_020cb7a4(1) >> 1);
    rg->base.actor.position.z = -0x4A000;
    rg->base.actor.flags |= ACTOR_FLAG_INTANGIBLE | ACTOR_FLAG_NO_TARGET_MARKER;
    BtlCollision_SetDisabled(&rg->base.collider, 1);
    func_ov017_02130698(rg, func_ov017_021306c0);
    func_ov017_0213ed98((s32)func_ov017_02130a90, rg);
    return 1;
}

static s32 BtlBoss03_00_RG_Update(TaskPool* pool, Task* task, void* args) {
    BtlBoss03_00_RG* rg = task->data;

    rg->base.unk_188 = rg->base.partner->unk_188;

    if (BtlEnmMgr_IsPausedForSpecial(rg) != 0) {
        if (rg->base.actor.pendingCommand == ACTOR_CMD_FEAT) {
            BtlActor_PopPendingCommand(&rg->base.actor);
        }
        return 1;
    }

    if (BtlActor_PopPendingCommand(&rg->base.actor) == ACTOR_CMD_FEAT) {
        rg->base.actor.flags |= ACTOR_FLAG_TOUCHED;
        if (rg->base.actor.flags == 0) {
            func_ov017_02130698(rg, func_ov017_02130990);
        }
    }
    if (rg->unk_1C8 != NULL) {
        rg->unk_1C8(rg);
    }
    BtlEnmAi_UpdateSub(&rg->base);
    return rg->unk_1CC;
}

static s32 BtlBoss03_00_RG_Render(TaskPool* pool, Task* task, void* args) {
    BtlBoss03_00_RG* rg = task->data;

    BtlEnmAi_RenderNoise(rg);
    return 1;
}

static s32 BtlBoss03_00_RG_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlBoss03_00_RG* rg = task->data;

    BtlEnmAi_ReleaseNoise(rg);
    return 1;
}

static s32 BtlBoss03_00_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages data_ov017_02142624 = {
        .initialize = BtlBoss03_00_RG_Init,
        .update     = BtlBoss03_00_RG_Update,
        .render     = BtlBoss03_00_RG_Render,
        .cleanup    = BtlBoss03_00_RG_Destroy,
    };
    return data_ov017_02142624.iter[stage](pool, task, args);
}

/// MARK: BtlBoss03_00_UG

typedef struct BtlBoss03_00_UG {
    /* 0x000 */ BattleEnemyActor base;
    /* 0x1C0 */ u8               unk_1C0[0x1CC - 0x1C0];
    /* 0x1CC */ s32              unk_1CC;
    /* 0x1D0 */ char             unk_1D0[0x1D4 - 0x1D0];
    /* 0x1D4 */ s32              unk_1D4;
    /* 0x1D8 */ char             unk_1D8[0x1E0 - 0x1D8];
    /* 0x1E0 */ s32              unk_1E0;
} BtlBoss03_00_UG; // Size: 0x1E4

static s32 BtlBoss03_00_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlBoss03_00_UG = {"Tsk_BtlBoss03_00_UG", BtlBoss03_00_UG_RunTask, 0x1E4};

static s32 BtlBoss03_00_UG_Init(TaskPool* pool, Task* task, void* args) {
    BtlBoss03_00_UG* ug = task->data;

    MI_CpuSet(ug, 0, 0x1E4);
    func_ov017_0213df24(0);
    func_ov017_0213e088(0, 0);
    func_ov017_0213e088(14, 0);
    func_ov017_0213e088(15, 0);
    func_ov017_0213e088(16, 0);
    BtlBoss03_KindanMgr_CreateTask();
    func_ov017_0213f20c(0);
    BtlEnmMgr_InitActor(&ug->base, args);
    BtlEnmAi_LoadMainSprite(&ug->base);
    ug->base.unk_188 = &ug->unk_1D4;
    ug->base.flags18C |= 1;
    ug->base.actor.flags |= ACTOR_FLAG_INTANGIBLE | ACTOR_FLAG_NO_TARGET_MARKER;
    BtlCollision_SetDisabled(&ug->base.collider, 1);
    BtlSprite_Release(&ug->base.sprite);
    ug->unk_1CC = 1;
}

static s32 BtlBoss03_00_UG_Update(TaskPool* pool, Task* task, void* args) {
    BtlBoss03_00_UG* ug = task->data;

    void (*temp_r1_2)(void*);
    s32   temp_r0;
    s32   temp_r1;
    void* temp_r4;
    void* temp_r5;

    temp_r4 = ((Boss03*)task)->unk18;
    temp_r5 = temp_r4 + 0x1D4;
    if (BtlEnmMgr_IsPausedForSpecial(temp_r4) != 0) {
        if (((Boss03*)temp_r4)->unk20 == 6) {
            BtlActor_PopPendingCommand(temp_r4);
        }
        return 1;
    }
    if (((Boss03*)temp_r5)->unk8 != 0) {
        ((Boss03*)temp_r4)->unk1CC = 0;
        ((Boss03*)temp_r4)->unk54  = (s32)(((Boss03*)temp_r4)->unk54 | 4);
    }
    temp_r0 = (s32)func_ov017_02130630(0);
    temp_r1 = ((Boss03*)temp_r4)->unk1D0;
    if (temp_r0 < temp_r1) {
        ((Boss03*)temp_r4)->unk1D4 = (s16)(((Boss03*)temp_r4)->unk1D4 + (temp_r1 - temp_r0));
        ((Boss03*)temp_r5)->unk2   = (s16)(((Boss03*)temp_r5)->unk2 + (((Boss03*)temp_r4)->unk1D0 - temp_r0));
        if ((s32)((Boss03*)temp_r4)->unk1D4 >= 4) {
            ((Boss03*)temp_r5)->unk4 = 1;
        }
    }
    ((Boss03*)temp_r4)->unk1D0 = temp_r0;
    temp_r1_2                  = ((Boss03*)temp_r4)->unk1C8;
    if (temp_r1_2 != NULL) {
        temp_r1_2(temp_r4);
    }
    BtlEnmAi_UpdateMain((BattleEnemyActor*)temp_r4);
    return ((Boss03*)temp_r4)->unk1CC;
}

static s32 BtlBoss03_00_UG_Render(TaskPool* pool, Task* task, void* args) {
    BtlBoss03_00_UG* ug = task->data;

    BtlEnmAi_Render(&ug->base);
    return 1;
}

static s32 BtlBoss03_00_UG_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlBoss03_00_UG* ug = task->data;

    BtlEnmAi_ReleaseMain(&ug->base);
    if (ug->unk_1E0 == 0) {
        func_ov017_0213e074();
    }
    return 1;
}

static s32 BtlBoss03_00_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages data_ov017_02142640 = {
        .initialize = BtlBoss03_00_UG_Init,
        .update     = BtlBoss03_00_UG_Update,
        .render     = BtlBoss03_00_UG_Render,
        .cleanup    = BtlBoss03_00_UG_Destroy,
    };
    return data_ov017_02142640.iter[stage](pool, task, args);
}

/// MARK: BtlBoss03_01_RG

typedef struct {
    /* 0x00 */ s16   unk_00;
    /* 0x02 */ char  unk_02[0x2];
    /* 0x04 */ s32   unk_04;
    /* 0x08 */ s32   unk_08;
    /* 0x0C */ s32   unk_0C;
    /* 0x10 */ s32   unk_10;
    /* 0x14 */ s16   unk_14;
    /* 0x16 */ char  unk_16[0x18 - 0x16];
    /* 0x18 */ void* unk_18;
    /* 0x1C */ s32   unk_1C;
    /* 0x20 */ s32   unk_20;
    /* 0x24 */ s32   unk_24;
} RGBlob;

typedef struct BtlBoss03_01_RG {
    /* 0x000 */ BattleEnemyActor base;
    /* 0x1C0 */ s16              unk_1C0;
    /* 0x1C2 */ s16              unk_1C2;
    /* 0x1C4 */ s16              unk_1C4;
    /* 0x1C8 */ void (*unk_1C8)(struct BtlBoss03_01_RG*);
    /* 0x1CC */ s32  unk_1CC;
    /* 0x1D0 */ s16  unk_1D0;
    /* 0x1D2 */ s16  unk_1D2[4];
    /* 0x1DA */ s16  unk_1DA;
    /* 0x1DC */ char unk_1DC[0x1E0 - 0x1DC];
    /* 0x1E0 */ s32  unk_1E0;
    /* 0x1E4 */ s16  unk_1E4;
    /* 0x1E6 */ u16  unk_1E6;
    /* 0x1E8 */ char unk_1E8[0x1EC - 0x1E8];
    /* 0x1EC */ s32  unk_1EC[5];
    /* 0x200 */ s32  unk_200[4];
} BtlBoss03_01_RG; // Size: 0x210

typedef struct {
    s32 unk_0;
    s32 unk_4;
} UnkRGTuple;

static const UnkRGTuple data_ov017_0214267c[4] = {
    {0x1000, -0x3000},
    {0x1800, -0x3800},
    {0x2000, -0x4000},
    {0x2800, -0x3CCD},
};

static const UnkRGTuple data_ov017_0214269c[5] = {
    {-0x1666, -0x3333},
    {-0x1E66, -0x399A},
    {-0x299A, -0x2CCD},
    {-0x3333, -0x3000},
    {-0x4000, -0x2E66},
};

static const struct {
    /* 0x0 */ s16 unk_0;
    /* 0x2 */ s16 unk_2;
} data_ov017_0214265c[2][4] = {
    {{1200, 300}, {720, 60},   {0, 0}, {300, 0}},
    { {600, 300},    {0, 0}, {300, 0}, {300, 0}},
};

static void func_ov017_02133074(BtlBoss03_01_RG* rg);
static void func_ov017_021331fc(BtlBoss03_01_RG* rg);
static void func_ov017_021315d4(BtlBoss03_01_RG* rg);
static void func_ov017_021318a8(BtlBoss03_01_RG* rg);
static void func_ov017_02131cd0(BtlBoss03_01_RG* rg);
static void func_ov017_0213104c(BtlBoss03_01_RG* rg);
static void func_ov017_02132378(BtlBoss03_01_RG* rg);
static void func_ov017_021312fc(BtlBoss03_01_RG* rg);
static void func_ov017_021316f0(BtlBoss03_01_RG* rg);
static void func_ov017_02131fcc(BtlBoss03_01_RG* rg);
static void func_ov017_02131458(BtlBoss03_01_RG* rg);
static s32  func_ov017_02132d4c(BtlBoss03_01_RG* rg, s32 arg1, s16 arg2);
static s32  func_ov017_02132dc8(BtlBoss03_01_RG* rg, s16* arg1, s32 arg2, s16 arg3);

static s32 BtlBoss03_01_RG_WarpDisappear(BtlBoss03_01_RG* rg, s16 arg1);
static s32 BtlBoss03_01_RG_WarpAppear(BtlBoss03_01_RG* rg, s16 arg1);

static void BtlBoss03_01_RG_ResetCooldownRandom(BtlBoss03_01_RG* rg, s32 cdSlot);
static void BtlBoss03_01_RG_TickCooldown(BtlBoss03_01_RG* rg, s32 cdSlot);
static BOOL BtlBoss03_01_RG_IsCooldownReady(BtlBoss03_01_RG* rg, s32 cdSlot);
static s16  BtlBoss03_01_RG_GetCooldown(BtlBoss03_01_RG* rg, s32 cdSlot);
static void BtlBoss03_01_RG_SetCooldown(BtlBoss03_01_RG* rg, s32 cdSlot, s16 cooldown);

static s32 BtlBoss03_01_RG_Init(BtlBoss03_01_RG* rg, void* arg1);
static s32 BtlBoss03_01_RG_Update(BtlBoss03_01_RG* rg);
static s32 BtlBoss03_01_RG_Render(BtlBoss03_01_RG* rg);
static s32 BtlBoss03_01_RG_Destroy(BtlBoss03_01_RG* rg);
static s32 BtlBoss03_01_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static inline void BtlBoss03_01_RG_PlaySE_BtlFb(BtlBoss03_01_RG* rg, s32 arg1) {
    if ((SndMgr_IsSEPlaying(SEIDX_MINAMI_BTL_FB06) == FALSE) || (SndMgr_IsSEPlaying(SEIDX_MINAMI_BTL_FB01) == FALSE)) {
        SndMgrSeIdx seIdx = (RNG_Next(100) < 50) ? SEIDX_MINAMI_BTL_FB06 : SEIDX_MINAMI_BTL_FB01;
        BtlSe_PlayPanned(seIdx, BtlStage_ToScreenX(arg1, rg->base.actor.position.x));
    }
}

static inline void BtlBoss03_01_RG_PlaySE_BtlAtc(BtlBoss03_01_RG* rg, s32 arg1) {
    SndMgrSeIdx seIdx = (RNG_Next(100) < 50) ? SEIDX_MINAMI_BTL_ATCM02 : SEIDX_MINAMI_BTL_ATCS03;
    BtlSe_PlayPanned(seIdx, BtlStage_ToScreenX(arg1, rg->base.actor.position.x));
}

const TaskHandle Tsk_BtlBoss03_01_RG = {"Tsk_BtlBoss03_01_RG", BtlBoss03_01_RG_RunTask, sizeof(BtlBoss03_01_RG)};

static void BtlBoss03_01_RG_SetState(BtlBoss03_01_RG* rg, void (*callback)(BtlBoss03_01_RG*)) {
    BtlEnmAi_ResetState(&rg->base);
    rg->unk_1C8 = callback;
    rg->unk_1C4 = 0;
    rg->unk_1C0 = 0;
}

static void func_ov017_02130e7c(BtlBoss03_01_RG* rg) {
    BtlBoss03_01_RG_SetState(rg, func_ov017_021315d4);
    rg->unk_1E4++;
    if (rg->unk_1E4 >= 3) {
        rg->unk_1E4 = 0;
        BtlBoss03_01_RG_ResetCooldownRandom(rg, 3);
    }
}

static void func_ov017_02130ec4(BtlBoss03_01_RG* rg) {
    if ((s32)RNG_Next(100) < 60) {
        BtlBoss03_01_RG_SetState(rg, func_ov017_021318a8);
    } else {
        BtlBoss03_01_RG_SetState(rg, func_ov017_02131cd0);
    }
    rg->unk_1E4 = 0;
}

static void func_ov017_02130f10(BtlBoss03_01_RG* rg) {
    if (rg->unk_1C0 == 0) {
        rg->unk_1C0++;
        if (rg->base.spriteIndex == 0) {
            gBattle->goal = BATTLE_GOAL_SCRIPTED;
        }
    }
    if (BtlEnmAi_UpdateEntrance(&rg->base) == 0) {
        BtlBoss03_01_RG_SetState(rg, func_ov017_0213104c);
    }
}

static void func_ov017_02130f78(BtlBoss03_01_RG* rg) {
    RGBlob* temp = rg->base.unk_188;

    if (rg->unk_1C0 == 0) {
        rg->unk_1C0++;
        rg->unk_1E6 &= ~2;
    }

    if (temp->unk_10 != 0) {
        rg->unk_1CC = 0;
        rg->base.actor.flags |= ACTOR_FLAG_DEFEATED;
    } else if (temp->unk_0C != 0) {
        rg->base.flags18C &= ~1;
        rg->base.actor.flags &= ~ACTOR_FLAG_INTANGIBLE;
        BtlCollision_SetDisabled(&rg->base.collider, 0);
        BtlBoss03_01_RG_SetState(rg, func_ov017_02132378);
    } else if (temp->unk_08 != 0) {
        temp->unk_08 = 0;
        BtlBoss03_01_RG_SetCooldown(rg, 1, temp->unk_14);
        BtlBoss03_01_RG_SetState(rg, func_ov017_021312fc);
    }
}

static void func_ov017_0213104c(BtlBoss03_01_RG* rg) {
    RGBlob* temp = rg->base.unk_188;

    if (rg->unk_1C0 == 0) {
        if (rg->base.spriteIndex == 0) {
            BtlSprite_Release(&rg->base.sprite);
            func_ov017_02140a8c(1, &rg->base.sprite, 0, 0);
            BtlSprite_SetAnimFromTable(&rg->base.sprite, 0, 0);
        } else {
            BtlSprite_SetAnimFromTable(&rg->base.sprite, 0, 0);
        }
        rg->unk_1C2 = BtlEnmAi_RollIdleTime(&rg->base);
        if (temp != NULL) {
            temp->unk_1C = 1;
        }
        rg->unk_1E6 |= 2;
    }

    if ((rg->base.spriteIndex == 0) && (func_ov017_0213ef4c() > 0)) {
        temp->unk_1C = 0;
        BtlBoss03_01_RG_SetState(rg, func_ov017_021316f0);
        return;
    }

    BtlEnmAi_FacePartner(&rg->base);

    if (rg->base.spriteIndex == 0) {
        if (((rg->base.actor.currentHp * 100) / rg->base.actor.maxHp) < 30) {
            temp->unk_1C = 0;
            BtlBoss03_01_RG_SetState(rg, func_ov017_02132378);
            return;
        }

        s32 threshold;
        if ((func_ov003_020cb648(&rg->base, 70) != 0) || (threshold = (rg->base.actor.maxHp / 10), temp->unk_00 >= threshold))
        {
            temp->unk_1C = 0;
            BtlBoss03_01_RG_SetState(rg, func_ov017_02131fcc);
            return;
        }
        if ((BtlBoss03_01_RG_IsCooldownReady(rg, 1) != 0) && (func_ov017_0213f5fc(1) != 0)) {
            BtlBoss03_01_RG_ResetCooldownRandom(rg, 1);
            temp->unk_1C = 0;
            func_ov017_021303d4(rg);
            return;
        }
    }

    if (rg->base.spriteIndex == 1) {
        if ((temp->unk_24 != 0) && (temp->unk_18 != 0)) {
            if (BtlBoss03_01_RG_IsCooldownReady(rg, 0) != 0) {
                temp->unk_1C = 0;
                temp->unk_18 = 0;
                temp->unk_24 = 0;
                BtlBoss03_01_RG_SetState(rg, func_ov017_02131458);
                func_ov003_020cb578(&rg->base.actor, 0);
                return;
            }
        }
    } else if ((rg->base.spriteIndex == 2) && (temp->unk_24 != 0)) {
        BtlBoss03_01_RG_SetState(rg, func_ov017_02131458);
        func_ov003_020cb578(&rg->base.actor, 0);
        return;
    }

    if (rg->unk_1C0 > rg->unk_1C2) {
        temp->unk_1C = 0;
        if (BtlEnmAi_RollAttack(&rg->base) != 0) {
            func_ov017_02130ec4(rg);
        } else if (BtlBoss03_01_RG_IsCooldownReady(rg, 3) != 0) {
            func_ov017_02130e7c(rg);
        } else {
            rg->unk_1C0 = 1;
        }
    } else {
        rg->unk_1C0++;
    }
}

static void func_ov017_021312fc(BtlBoss03_01_RG* rg) {
    if (rg->unk_1C0 == 0) {
        func_ov017_021302f0(rg);
        BtlBoss03_01_RG_PlaySE_BtlFb(rg, 1);
        rg->unk_1E6 &= ~2;
    }
    if (BtlBoss03_01_RG_WarpAppear(rg, rg->unk_1C0) == 0) {
        BtlBoss03_01_RG_ResetCooldownRandom(rg, 0);
        BtlBoss03_01_RG_SetState(rg, func_ov017_0213104c);
    } else {
        rg->unk_1C0++;
    }
}

static void func_ov017_021313c8(BtlBoss03_01_RG* rg) {
    RGBlob* temp = rg->base.unk_188;

    if (rg->unk_1C0 == 0) {
        rg->unk_1E6 &= ~2;
    }
    if (BtlBoss03_01_RG_WarpDisappear(rg, rg->unk_1C0) == 0) {
        rg->base.actor.flags |= ACTOR_FLAG_INTANGIBLE;
        BtlBoss03_01_RG_SetState(rg, func_ov017_02130f78);
        temp->unk_14 = BtlBoss03_01_RG_GetCooldown(rg, 1);
        temp->unk_04 = 1;
        BtlSprite_Release(&rg->base.sprite);
    } else {
        rg->unk_1C0++;
    }
}

static void func_ov017_02131458(BtlBoss03_01_RG* rg) {
    switch (rg->unk_1C4) {
        case 0: {
            if (rg->unk_1C0 == 0) {
                rg->unk_1E6 &= ~2;
            }
            if (BtlBoss03_01_RG_WarpDisappear(rg, rg->unk_1C0) == 0) {
                rg->unk_1C0 = 0;
                rg->unk_1C4 = 1;
            } else {
                rg->unk_1C0++;
            }
        } break;

        case 1: {
            if (rg->unk_1C0 == 0) {
                rg->base.spriteIndex = (rg->base.spriteIndex == 1) ? 2 : 1;
                void* temp           = BtlEnmMgr_GetSpriteDesc(&rg->base);
                BtlSprite_SetPaletteSource(&rg->base.sprite, ((Boss03*)temp)->unkA);
                ((Boss03*)rg)->unkD4  = (s32)((Boss03*)rg)->unkC0;
                void* temp_r0         = BtlEnmMgr_GetParams(&rg->base);
                ((Boss03*)rg)->unk192 = (s16)((Boss03*)temp_r0)->unk10;
                ((Boss03*)rg)->unk194 = (s16)((Boss03*)temp_r0)->unk12;
                BtlBoss03_01_RG_PlaySE_BtlFb(rg, 1);
            }
            if (BtlBoss03_01_RG_WarpAppear(rg, rg->unk_1C0) == 0) {
                func_ov003_020cb578(&rg->base.actor, 1);
                BtlBoss03_01_RG_SetState(rg, func_ov017_0213104c);
                BtlBoss03_01_RG_ResetCooldownRandom(rg, 0);
            } else {
                rg->unk_1C0++;
            }
        } break;
    }
}

static void func_ov017_021315d4(BtlBoss03_01_RG* rg) {
    switch (rg->unk_1C4) {
        case 0: {
            if (rg->unk_1C0 == 0) {
                rg->unk_1E6 &= ~2;
            }
            if (BtlBoss03_01_RG_WarpDisappear(rg, rg->unk_1C0) == 0) {
                rg->unk_1C0 = 0;
                rg->unk_1C4 = 1;
            } else {
                rg->unk_1C0++;
            }
        } break;

        case 1: {
            if (rg->unk_1C0 == 0) {
                func_ov017_021302f0(rg);
                BtlBoss03_01_RG_PlaySE_BtlFb(rg, 1);
            }
            if (BtlBoss03_01_RG_WarpAppear(rg, rg->unk_1C0) == 0) {
                BtlBoss03_01_RG_SetState(rg, func_ov017_0213104c);
            } else {
                rg->unk_1C0++;
            }
        } break;
    }
}

static void func_ov017_021316f0(BtlBoss03_01_RG* rg) {
    switch (rg->unk_1C4) {
        case 0: {
            if (rg->unk_1C0 == 0) {
                if (func_ov003_020cb648(&rg->base, 70) != 0) {
                    func_ov017_0213f20c(1);
                } else {
                    func_ov017_0213f20c(0);
                }
                BtlEnmAi_SetFacing(&rg->base, 0);
                BtlBoss03_01_RG_PlaySE_BtlAtc(rg, 1);
                rg->unk_1E6 &= ~2;
            }

            s32 temp_r6 = func_ov017_02132d4c(rg, 0, rg->unk_1C0);
            if (rg->base.sprite.sprite.cellIndex == 4 && rg->base.sprite.sprite.frameTimer == 1) {
                while (func_ov017_0213ef4c() > 0) {
                    func_ov017_02140b9c(rg, 0);
                }
                BtlSe_PlayPanned(SEIDX_SE_B005_BADGE_NAGE01, BtlStage_ToScreenX(1, rg->base.actor.position.x));
            }
            if (temp_r6 == 0) {
                rg->unk_1C0 = 0;
                rg->unk_1C4 = 1;
            } else {
                rg->unk_1C0++;
            }
        } break;

        case 1: {
            if (rg->unk_1C0 == 0) {
                BtlSprite_Release(&rg->base.sprite);
                func_ov017_02140a8c(1, &rg->base.sprite, 0, 0);
                BtlSprite_SetAnimFromTable(&rg->base.sprite, 0, 0);
                rg->unk_1C2 = 30;
            }
            if (rg->unk_1C0 < rg->unk_1C2) {
                rg->unk_1C0++;
            } else {
                BtlBoss03_01_RG_SetState(rg, func_ov017_021313c8);
            }
        } break;
    }
}

static void func_ov017_021318a8(BtlBoss03_01_RG* rg) {
    u16   sp92;
    s16   sp8E;
    s32   sp88;
    s32   sp80;
    s32   sp74;
    s16   sp66;
    s16   sp62;
    s32   sp5C;
    s32   sp54;
    s32   sp48;
    s16   sp3A;
    s16   sp36;
    s32   sp30;
    s32   sp28;
    s32   sp1C;
    void* var_r6;
    s16   temp_r1_4;
    s32   var_r4;
    s32   var_r4_2;
    s32   var_r5;
    u16   temp_r1_3;

    switch (rg->unk_1C4) {
        case 0: {
            if (rg->unk_1C0 == 0) {
                rg->unk_1C0++;
                rg->unk_1E6 |= 2;
            }
            if (BtlEnmAi_UpdateFlash(&rg->base) == 0) {
                rg->unk_1C0 = 0;
                rg->unk_1C4 = 1;
            }
        } break;

        case 1: {
            if (rg->unk_1C0 == 0) {
                SndMgrSeIdx seIdx = (rg->base.spriteIndex == 0) ? SEIDX_MINAMI_BTL_ATCM04 : SEIDX_MINAMI_H_BTL_ATCS03;
                BtlSe_PlayPanned(seIdx, BtlStage_ToScreenX(1, rg->base.actor.position.x));
                if (rg->base.spriteIndex == 0) {
                    BtlSprite_Release(&rg->base.sprite);
                    func_ov017_02140a8c(1, &rg->base.sprite, 4, 0);
                    BtlSprite_SetAnimFromTable(&rg->base.sprite, 0, 1);
                } else {
                    BtlSprite_SetAnimFromTable(&rg->base.sprite, 15, 1);
                }
            }
            if ((rg->base.sprite.sprite.cellIndex == 4) && (rg->base.sprite.sprite.frameTimer == 1)) {
                temp_r1_3 = rg->base.spriteIndex;
                var_r4_2  = 0x30000;
                if (temp_r1_3 == 0) {
                    var_r6 = &data_ov017_021425d8;
                } else {
                    var_r6 = &data_ov017_021425e8;
                }
                if (((Boss03*)rg)->unk24 == 0) {
                    var_r5   = 0x8000;
                    var_r4_2 = -0x30000;
                } else {
                    var_r5 = 0;
                }
                if (temp_r1_3 == 0) {
                    ((s32(*)())func_ov003_020cc834)(&sp74, rg, var_r6, 0, 0);
                    sp80 += var_r4_2;
                    sp88 -= 0x28000;
                    sp8E = 0x20;
                    sp92 = ((Boss03*)var_r6)->unk8;
                    func_ov003_020d1dc0((BattleEnemyShotSource*)&sp74, 0x4000, var_r5, 0x1000, 5);
                    BtlSe_PlayPanned(SEIDX_SE_B005_FIRING_SHOT, BtlStage_ToScreenX(1, rg->base.actor.position.x));
                } else {
                    ((s32(*)())func_ov003_020cc834)(&sp48, rg, var_r6, 0, 0);
                    ((s32(*)())func_ov003_020cc834)(&sp1C, rg, var_r6, 0xF8, 0);
                    sp54 += var_r4_2;
                    sp62 = 0x20;
                    sp36 = 0x20;
                    sp5C -= 0x28000;
                    sp28 += var_r4_2;
                    sp30 -= 0x28000;
                    sp66 = ((Boss03*)var_r6)->unk8 - 0x16;
                    sp3A = ((Boss03*)var_r6)->unk8 - 0x16;
                    func_ov003_020d0518((BattleEnemyShotSource*)&sp48, 0x4000, var_r5, 0x1000, 4,
                                        (BattleEnemyShotSource*)&sp1C, 0x3000, var_r5, 0x1000, 3, 0x1E);
                    BtlSe_PlayPanned(SEIDX_SE_B005_FIRING_RAPID_SLOW, BtlStage_ToScreenX(1, rg->base.actor.position.x));
                    ((Boss03*)rg)->unk1E8 = 0x1E;
                }
            }
            if (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite) != 0) {
                rg->unk_1C0 = 0;
                rg->unk_1C4 = 2;
            } else {
                rg->unk_1C0++;
            }
        } break;

        case 2:
            if (rg->unk_1C0 == 0) {
                if (rg->base.spriteIndex == 0) {
                    BtlSprite_SetAnimFromTable(&rg->base.sprite, 1, 1);
                } else {
                    BtlSprite_SetAnimFromTable(&rg->base.sprite, 16, 1);
                }
            }
            if (rg->base.spriteIndex != 0) {
                temp_r1_4 = ((Boss03*)rg)->unk1E8;
                if ((s32)temp_r1_4 > 0) {
                    ((Boss03*)rg)->unk1E8 = (s16)(temp_r1_4 - 1);
                    if (((Boss03*)rg)->unk1E8 == 0) {
                        BtlSe_PlayPanned(SEIDX_SE_B005_FIRING_RAPID_SLOW, BtlStage_ToScreenX(1, rg->base.actor.position.x));
                    }
                }
            }
            if ((SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite) != 0) && ((s32)rg->unk_1C0 >= 0x3C)) {
                rg->unk_1C0 = 0;
                rg->unk_1C4 = 3;
                return;
            }
            rg->unk_1C0 = (s16)(rg->unk_1C0 + 1);
            return;
        case 3:
            if (rg->unk_1C0 == 0) {
                if (rg->base.spriteIndex == 0) {
                    BtlSprite_SetAnimFromTable(&rg->base.sprite, 3, 1);
                } else {
                    BtlSprite_SetAnimFromTable(&rg->base.sprite, 0x12, 1);
                }
            }
            if (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite) == 0) {
                return;
            }
            BtlBoss03_01_RG_SetState(rg, func_ov017_0213104c);
            return;
    }
}

static void func_ov017_02131cd0(BtlBoss03_01_RG* rg) {
    u16   sp26;
    s16   sp22;
    s32   sp1C;
    s32   sp14;
    s32   sp8;
    void* var_r5_2;
    s32   var_r9;
    u16   temp_r0;
    u16   var_r10;

    switch (rg->unk_1C4) {
        case 0: {
            if (rg->unk_1C0 == 0) {
                rg->unk_1C0++;
                rg->unk_1E6 |= 2;
            }
            if (BtlEnmAi_UpdateFlash(&rg->base) == 0) {
                rg->unk_1C0 = 0;
                rg->unk_1C4 = 1;
            }
        } break;

        case 1: {
            if (rg->unk_1C0 == 0) {
                SndMgrSeIdx seIdx = (rg->base.spriteIndex == 0) ? SEIDX_MINAMI_BTL_FB05 : SEIDX_MINAMI_H_BTL_ATCS01;
                BtlSe_PlayPanned(seIdx, BtlStage_ToScreenX(1, rg->base.actor.position.x));
                if (rg->base.spriteIndex == 0) {
                    BtlSprite_Release(&rg->base.sprite);
                    func_ov017_02140a8c(1, &rg->base.sprite, 4, 0);
                    BtlSprite_SetAnimFromTable(&rg->base.sprite, 0, 1);
                } else {
                    BtlSprite_SetAnimFromTable(&rg->base.sprite, 15, 1);
                }
            }
            if ((rg->base.sprite.sprite.cellIndex == 4) && (rg->base.sprite.sprite.frameTimer == 1)) {
                s32 var_r6 = 0x30000;
                if (rg->base.spriteIndex == 0) {
                    var_r5_2 = &data_ov017_021425d8;
                } else {
                    var_r5_2 = &data_ov017_021425e8;
                }
                if (rg->base.actor.isFlipped == FALSE) {
                    var_r6 = -0x30000;
                }
                ((s32(*)())func_ov003_020cc834)(&sp8, rg, var_r5_2, 0xF8, 0);
                var_r9 = 0;
                sp22   = 0x20;
                sp14 += var_r6;
                sp1C -= 0x28000;
                var_r10 = 0;
                temp_r0 = ((Boss03*)var_r5_2)->unk8;
                if (rg->base.spriteIndex == 0) {
                    sp26 = temp_r0;
                } else {
                    sp26 = temp_r0 - 0x16;
                }
                do {
                    func_ov003_020d23e8((BattleEnemyShotSource*)&sp8, var_r10, 0x2000, 0x800, 0x400, 0x800);
                    var_r9 += 1;
                    var_r10 += 0x2000;
                } while (var_r9 < 8);
                BtlSe_PlayPanned(SEIDX_SE_B005_FIRING_SPIRAL, BtlStage_ToScreenX(1, rg->base.actor.position.x));
            }
            if (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite) != 0) {
                rg->unk_1C0 = 0;
                rg->unk_1C4 = 2;
            } else {
                rg->unk_1C0++;
            }
        } break;

        case 2: {
            if (rg->unk_1C0 == 0) {
                if (rg->base.spriteIndex == 0) {
                    BtlSprite_SetAnimFromTable(&rg->base.sprite, 2, 1);
                } else {
                    BtlSprite_SetAnimFromTable(&rg->base.sprite, 17, 1);
                }
            }
            if (rg->unk_1C0 < 60) {
                rg->unk_1C0++;
            } else {
                rg->unk_1C0 = 0;
                rg->unk_1C4 = 3;
            }
        } break;

        case 3: {
            if (rg->unk_1C0 == 0) {
                if (rg->base.spriteIndex == 0) {
                    BtlSprite_SetAnimFromTable(&rg->base.sprite, 3, 1);
                } else {
                    BtlSprite_SetAnimFromTable(&rg->base.sprite, 18, 1);
                }
            }
            if (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite) != 0) {
                BtlBoss03_01_RG_SetState(rg, func_ov017_0213104c);
            }
        } break;
    }
}

static void func_ov017_02131fcc(BtlBoss03_01_RG* rg) {
    SubroutineArgs subroutine_arg0;
    BattleSprite*  sprite  = &rg->base.sprite;
    RGBlob*        temp_r4 = rg->base.unk_188;

    switch (rg->unk_1C4) {
        case 0: {
            if (rg->unk_1C0 == 0) {
                rg->unk_1DA = 30;
                rg->unk_1E6 &= ~2;
            }
            s32 temp = func_ov017_02132dc8(rg, &rg->unk_1DA, 0, rg->unk_1C0);
            if (rg->unk_1C0 == 12) {
                func_ov017_0213f0bc(1);
            }
            if (temp == 0) {
                rg->unk_1C0 = 0;
                rg->unk_1C4 = 1;
            } else {
                rg->unk_1C0++;
            }
        } break;

        case 1: {
            if (rg->unk_1C0 == 0) {
                rg->unk_1C0++;
                if (rg->base.spriteIndex == 0) {
                    BtlSprite_Release(&rg->base.sprite);
                    func_ov017_02140a8c(1, &rg->base.sprite, 6, 0);
                    BtlSprite_SetAnimFromTable(sprite, 0, 1);
                } else {
                    BtlSprite_SetAnimFromTable(sprite, 26, 1);
                }
            }
            if (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite)) {
                rg->unk_1C0 = 0;
                rg->unk_1C4 = 2;
            }
        } break;

        case 2: {
            if (rg->unk_1C0 == 0) {
                if (rg->base.spriteIndex == 0) {
                    BtlSprite_SetAnimFromTable(sprite, 1, 1);
                } else {
                    BtlSprite_SetAnimFromTable(sprite, 27, 1);
                }
            }
            if (rg->unk_1E0 == 0) {
                rg->unk_1C0 = 0;
                rg->unk_1C4 = 3;
            } else {
                rg->unk_1C0++;
            }
        } break;

        case 3: {
            if (rg->unk_1C0 == 0) {
                rg->unk_1C0++;
                if (rg->base.spriteIndex == 0) {
                    BtlSprite_SetAnimFromTable(sprite, 2, 1);
                } else {
                    BtlSprite_SetAnimFromTable(sprite, 28, 1);
                }
                BtlSe_PlayPanned(SEIDX_MINAMI_BTL_OTHER01, BtlStage_ToScreenX(1, rg->base.actor.position.x));
            }
            if (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite)) {
                rg->unk_1C0 = 0;
                rg->unk_1C4 = 4;
            }
        } break;

        case 4: {
            if (rg->unk_1C0 == 0) {
                rg->unk_1C0++;
                if (rg->base.spriteIndex == 0) {
                    BtlSprite_SetAnimFromTable(sprite, 3, 1);
                } else {
                    BtlSprite_SetAnimFromTable(sprite, 29, 1);
                }
                BtlSe_PlayPanned(SEIDX_SE_B005_NINGEN_LION_HENSHIN, BtlStage_ToScreenX(1, rg->base.actor.position.x));
            }
            if (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite)) {
                rg->unk_1C0 = 0;
                rg->unk_1C4 = 5;
            }
        } break;

        case 5: {
            if (rg->unk_1C0 == 0) {
                rg->unk_1C0++;
                if (rg->base.spriteIndex == 0) {
                    BtlSprite_Release(&rg->base.sprite);
                    func_ov017_02140a8c(1, &rg->base.sprite, 7, 0);
                    BtlSprite_SetAnimFromTable(&rg->base.sprite, 0, 1);
                } else {
                    BtlSprite_SetAnimFromTable(&rg->base.sprite, 30, 1);
                }
            }
            if (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite)) {
                func_ov017_0213f15c(1);
                Boss03_BeginFadeOut(0);
                BtlSe_Play(SEIDX_SE_B005_NINGEN_LION_HENSHIN02);

                BtlBoss03_SeqEntry_CreateTask(&subroutine_arg0);
                temp_r4->unk_20 = 1;
                temp_r4->unk_10 = 1;
                rg->unk_1CC     = 0;
                rg->base.actor.flags |= ACTOR_FLAG_DEFEATED;
            }
        } break;
    }
}

static void func_ov017_02132378(BtlBoss03_01_RG* rg) {
    s16   sp10;
    s32   spC;
    s32   sp8;
    void* sp4;

    RGBlob* temp_r4 = rg->base.unk_188;

    switch (rg->unk_1C4) {
        case 0: {
            rg->unk_1E6 &= ~2;
            if (temp_r4->unk_0C == 0) {
                Boss03_BeginFadeOut(0);
            }
            rg->unk_1C0 = 0;
            rg->unk_1C4 = 1;
        } break;

        case 1: {
            if (rg->unk_1C0 == 0) {
                func_ov017_021302f0(rg);
                BtlEnmAi_FacePartner(&rg->base);
                rg->base.actor.position.z = 0;
            }
            func_ov017_021302b8(rg->unk_1C0);
            if ((rg->unk_1C0 > 0) && (EasyFade_IsFading() == FALSE)) {
                rg->unk_1C0 = 0;
                rg->unk_1C4 = 2;
            } else {
                rg->unk_1C0++;
            }
        } break;

        case 2: {
            s32 temp_r0 = func_ov017_02132d4c(rg, 1, rg->unk_1C0);
            s32 var_r5  = 1;
            if (rg->base.actor.isFlipped == TRUE) {
                var_r5 = -1;
            }
            if (rg->base.sprite.sprite.cellIndex == 3 && rg->base.sprite.sprite.frameTimer == 1) {
                for (s32 i = 0; i < 5; i++) {
                    rg->unk_1EC[i] = func_ov017_02140c40(rg, var_r5 * data_ov017_0214269c[i].unk_0, RNG_Next(0x3001) - 0x1800,
                                                         data_ov017_0214269c[i].unk_4, 0x78);
                }
                BtlSe_PlayPanned(SEIDX_SE_B005_BADGE_NAGE01, BtlStage_ToScreenX(1, rg->base.actor.position.x));
            } else if (rg->base.sprite.sprite.cellIndex == 8 && rg->base.sprite.sprite.frameTimer == 1) {
                for (s32 i = 0; i < 4; i++) {
                    rg->unk_200[i] = func_ov017_02140c40(rg, var_r5 * data_ov017_0214267c[i].unk_0, RNG_Next(0x3001) - 0x1800,
                                                         data_ov017_0214267c[i].unk_4, 0x78);
                }
                BtlSe_PlayPanned(SEIDX_SE_B005_BADGE_NAGE01, BtlStage_ToScreenX(1, rg->base.actor.position.x));
            }
            if (temp_r0 == 0) {
                rg->unk_1C0 = 0;
                rg->unk_1C4 = 3;
            } else {
                rg->unk_1C0++;
            }
        } break;

        case 3: {
            if (rg->unk_1C0 == 0) {
                rg->unk_1C0++;
                if (rg->base.spriteIndex == 0) {
                    BtlSprite_Release(&rg->base.sprite);
                    func_ov017_02140a8c(1, &rg->base.sprite, 6, 0);
                    BtlSprite_SetAnimFromTable(&rg->base.sprite, 0, 1);
                } else {
                    BtlSprite_SetAnimFromTable(&rg->base.sprite, 26, 1);
                }
                func_ov017_0213f0bc(1);
            }
            if (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite)) {
                rg->unk_1C0 = 0;
                rg->unk_1C4 = 4;
            }
        } break;

        case 4: {
            if (rg->unk_1C0 == 0) {
                if (rg->base.spriteIndex == 0) {
                    BtlSprite_SetAnimFromTable(&rg->base.sprite, 1, 1);
                } else {
                    BtlSprite_SetAnimFromTable(&rg->base.sprite, 27, 1);
                }
                rg->unk_1C2 = 30;
            }
            if (rg->unk_1C0 < rg->unk_1C2) {
                rg->unk_1C0++;
            } else {
                rg->unk_1C0 = 0;
                rg->unk_1C4 = 5;
            }
        } break;

        case 5: {
            if (rg->unk_1C0 == 0) {
                rg->unk_1C0++;
                if (rg->base.spriteIndex == 0) {
                    BtlSprite_SetAnimFromTable(&rg->base.sprite, 2, 1);
                } else {
                    BtlSprite_SetAnimFromTable(&rg->base.sprite, 28, 1);
                }
                BtlSe_PlayPanned(SEIDX_MINAMI_BTL_OTHER02, BtlStage_ToScreenX(1, rg->base.actor.position.x));
            }
            if (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite)) {
                rg->unk_1C0 = 0;
                rg->unk_1C4 = 6;
            }
        } break;

        case 6: {
            if (rg->unk_1C0 == 0) {
                if (rg->base.spriteIndex == 0) {
                    BtlSprite_SetAnimFromTable(&rg->base.sprite, 3, 1);
                } else {
                    BtlSprite_SetAnimFromTable(&rg->base.sprite, 29, 1);
                }
                BtlSe_PlayPanned(SEIDX_SE_B005_NINGEN_LION_HENSHIN, BtlStage_ToScreenX(1, rg->base.actor.position.x));
                rg->unk_1C2 = 30;
            }
            if (rg->unk_1C0 < rg->unk_1C2) {
                rg->unk_1C0++;
            } else {
                rg->unk_1C0 = 0;
                rg->unk_1C4 = 7;
            }
        } break;

        case 7: {
            if (rg->unk_1C0 == 0) {
                rg->unk_1C0++;
                if (rg->base.spriteIndex == 0) {
                    BtlSprite_Release(&rg->base.sprite);
                    func_ov017_02140a8c(1, &rg->base.sprite, 7, 0);
                    BtlSprite_SetAnimFromTable(&rg->base.sprite, 0, 1);
                } else {
                    BtlSprite_SetAnimFromTable(&rg->base.sprite, 30, 1);
                }
            }
            if (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite)) {
                for (s32 i = 0; i < 9; i++) {
                    Task* task = EasyTask_GetTaskById(&gBattle->subPool, rg->unk_1EC[i]);
                    if (task != NULL) {
                        task->markedForDel = TRUE;
                    }
                    void* temp_r0_11              = rg + (i * 4);
                    ((Boss03*)temp_r0_11)->unk1EC = -1;
                }

                func_ov017_0213f15c(1);
                Boss03_BeginFadeOut(0);
                BtlSe_Play(SEIDX_SE_B005_NINGEN_LION_HENSHIN02);
                sp4  = rg;
                sp10 = 3;
                spC  = 0;
                sp8  = 0;
                BtlBoss03_SeqEntry_CreateTask(&sp4);
                rg->base.flags18C |= 1;
                rg->base.actor.flags |= ACTOR_FLAG_INTANGIBLE;
                BtlCollision_SetDisabled(&rg->base.collider, 1);
                temp_r4->unk_20 = 1;
                temp_r4->unk_10 = 1;
                rg->unk_1CC     = 0;
                rg->base.actor.flags |= ACTOR_FLAG_DEFEATED;
                BtlSprite_Release(&rg->base.sprite);
                BtlSprite_Release(((Boss03*)rg)->unk184 + 0x84);
            }
        } break;
    }
}

static void func_ov017_02132950(BtlBoss03_01_RG* rg) {
    if (rg->unk_1C0 == 0) {
        func_ov017_021302f0(rg);
        rg->unk_1E6 &= ~2;
    }
    if (BtlBoss03_01_RG_WarpAppear(rg, rg->unk_1C0) == 0) {
        BtlBoss03_01_RG_SetState(rg, func_ov017_0213104c);
    } else {
        rg->unk_1C0++;
    }
}

static void func_ov017_021329bc(BtlBoss03_01_RG* rg) {
    switch (rg->unk_1C4) {
        case 0: {
            if (rg->unk_1C0 == 0) {
                rg->unk_1E6 |= 2;
            }
            EasyFade_FadeBothDisplays(FADER_LINEAR, 0, 0x1000);
            if ((rg->unk_1C0 > 0) && (EasyFade_IsFading() == FALSE)) {
                rg->unk_1C0 = 0;
                rg->unk_1C4 = 1;
            } else {
                rg->unk_1C0++;
            }
        } break;

        case 1: {
            if (rg->unk_1C0 == 0) {
                rg->unk_1C0++;
                BtlSprite_Release(&rg->base.sprite);
                func_ov017_02140a8c(1, &rg->base.sprite, 0, 0);
                BtlSprite_SetAnimFromTable(&rg->base.sprite, 0, 0);
            }
            if ((func_ov003_020cb648(&rg->base, 30) != 0) || (func_ov017_0213eeb8() != 0)) {
                BtlBoss03_01_RG_SetState(rg, func_ov017_0213104c);
            }
        } break;
    }
}

static void func_ov017_02132ac0(BtlBoss03_01_RG* rg) {
    RGBlob* temp_r4 = rg->base.unk_188;

    if (BtlEnmAi_UpdateSubDefeat(&rg->base) == 0) {
        temp_r4->unk_10 = 1;
        rg->unk_1CC     = 0;
        rg->base.actor.flags |= ACTOR_FLAG_DEFEATED;
    } else {
        rg->unk_1C0++;
    }
}

static void func_ov017_02132b0c(BtlBoss03_01_RG* rg) {
    if (rg->unk_1C0 == 0) {
        rg->unk_1C0++;
        if (rg->base.spriteIndex == 0) {
            BtlSprite_Release(&rg->base.sprite);
            func_ov017_02140a8c(1, &rg->base.sprite, 0, 0);
        }
    }
    if (BtlEnmAi_UpdateSpecialWait(&rg->base, 0, 0) == 0) {
        BtlBoss03_01_RG_SetState(rg, func_ov017_0213104c);
    }
}

static s32 BtlBoss03_01_RG_WarpDisappear(BtlBoss03_01_RG* rg, s16 arg1) {
    if (arg1 == 0) {
        BattleSprite* sprite = &rg->base.sprite;

        rg->base.actor.flags |= ACTOR_FLAG_INTANGIBLE;
        BtlCollision_SetDisabled(&rg->base.collider, 1);
        if (rg->base.spriteIndex == 0) {
            BtlSprite_Release(sprite);
            func_ov017_02140a8c(1, sprite, 1, 0);
            BtlSprite_SetAnimFromTable(sprite, 6, 1);
        } else {
            BtlSprite_SetAnimFromTable(sprite, 7, 1);
        }
        if (gBattle->lockOnTarget == rg) {
            gBattle->lockOnTarget = 0;
        }
        BtlSe_PlayPanned(SEIDX_SE_B005_KUUKANN_TENNI_DISAPPEAR, BtlStage_ToScreenX(1, rg->base.actor.position.x));
    }
    if (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite) == FALSE) {
        return 1;
    }
    rg->base.flags18C |= 1;
    return 0;
}

static s32 BtlBoss03_01_RG_WarpAppear(BtlBoss03_01_RG* rg, s16 arg1) {
    if (arg1 == 0) {
        BattleSprite* sprite = &rg->base.sprite;

        rg->base.flags18C &= ~1;
        if (rg->base.spriteIndex == 0) {
            BtlSprite_Release(sprite);
            func_ov017_02140a8c(1, sprite, 1, 0);
            BtlSprite_SetAnimFromTable(sprite, 7, 1);
        } else {
            BtlSprite_SetAnimFromTable(sprite, 8, 1);
        }
        BtlEnmAi_FacePartner(&rg->base);
        BtlSe_PlayPanned(SEIDX_SE_B005_KUUKANN_TENNI_APPEAR, BtlStage_ToScreenX(1, rg->base.actor.position.x));
        rg->base.homeX = rg->base.actor.position.x;
        rg->base.homeY = rg->base.actor.position.y;
        rg->base.homeZ = rg->base.actor.position.z;
    }
    if (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite)) {
        BtlCollision_SetDisabled(&rg->base.collider, 0);
        rg->base.actor.flags &= ~ACTOR_FLAG_INTANGIBLE;
        BtlCollision_SetDisabled(&rg->base.collider, 0);
        return 0;
    } else {
        rg->unk_1C0++;
        return 1;
    }
}

static s32 func_ov017_02132d4c(BtlBoss03_01_RG* rg, s32 arg1, s16 arg2) {
    if (arg2 == 0) {
        BtlSprite_Release(&rg->base.sprite);
        if (arg1 != 0) {
            func_ov017_02140a8c(1, &rg->base.sprite, 5, 0);
            BtlSprite_SetAnimFromTable(&rg->base.sprite, 0, 1);
        } else {
            func_ov017_02140a8c(1, &rg->base.sprite, 3, 0);
            BtlSprite_SetAnimFromTable(&rg->base.sprite, 0, 1);
        }
    }
    return (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite) == FALSE);
}

static s32 func_ov017_02132dc8(BtlBoss03_01_RG* rg, s16* arg1, s32 arg2, s16 arg3) {
    if (arg3 == 0) {
        if (rg->base.spriteIndex == 0) {
            BtlSprite_Release(&rg->base.sprite);
            func_ov017_02140a8c(1, &rg->base.sprite, 4, 0);
            BtlSprite_SetAnimFromTable(&rg->base.sprite, 0, 1);
        } else {
            BtlSprite_SetAnimFromTable(&rg->base.sprite, 15, 1);
        }
    }

    switch (rg->base.sprite.animTableIndex) {
        case 0: {
            if (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite) != 0) {
                u16 var_r0 = (arg2 == 0);
                BtlSprite_SetAnimFromTable(&rg->base.sprite, 1, var_r0);
            }
        } break;

        case 15: {
            if (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite) != 0) {
                u16 var_r0_2 = (arg2 == 0);
                BtlSprite_SetAnimFromTable(&rg->base.sprite, 16, var_r0_2);
            }
        } break;

        case 1: {
            if (*arg1 > 0) {
                *arg1 = *arg1 - 1;
            } else {
                BtlSprite_SetAnimFromTable(&rg->base.sprite, 3, 1);
            }
        } break;

        case 16: {
            if (*arg1 > 0) {
                *arg1 = *arg1 - 1;
            } else {
                BtlSprite_SetAnimFromTable(&rg->base.sprite, 18, 1);
            }
        } break;

        case 18:
        case 3: {
            if (SpriteMgr_IsAnimationFinished(&rg->base.sprite.sprite) != 0) {
                return 0;
            }
        } break;
    }
    return 1;
}

static s32 BtlBoss03_01_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlBoss03_01_RG* rg = task->data;

    switch (stage) {
        case 0:
            return BtlBoss03_01_RG_Init(rg, args);
        case 1:
            return BtlBoss03_01_RG_Update(rg);
        case 2:
            return BtlBoss03_01_RG_Render(rg);
        case 3:
            return BtlBoss03_01_RG_Destroy(rg);
    }
    return 1;
}

static s32 BtlBoss03_01_RG_Init(BtlBoss03_01_RG* rg, void* arg1) {
    MI_CpuSet(rg, 0, sizeof(BtlBoss03_01_RG));

    u16 temp_r0 = ((Boss03*)arg1)->unk4;
    if (temp_r0 == 1) {
        ((Boss03*)arg1)->unk4 = 2;
    } else if (temp_r0 == 2) {
        ((Boss03*)arg1)->unk4 = 1;
    }

    BtlEnmMgr_InitActor(&rg->base, arg1);
    BtlEnmAi_LoadSubSprite(&rg->base);
    BtlEnmAi_FacePartner(&rg->base);
    func_ov003_020cb520(&rg->base.actor, 0);
    rg->base.actor.flags |= ACTOR_FLAG_NO_FLINCH;

    for (s32 i = 0; i < 4; i++) {
        BtlBoss03_01_RG_ResetCooldownRandom(rg, i);
    }

    BtlBoss03_01_RG_SetCooldown(rg, 3, 0);
    rg->unk_1CC = 1;
    rg->unk_1E6 &= ~2;

    if (rg->base.spriteIndex == 0) {
        func_ov017_02133074(rg);
    } else {
        func_ov017_021331fc(rg);
    }

    return 1;
}

static void func_ov017_02133074(BtlBoss03_01_RG* rg) {
    void*            temp_r4 = func_ov003_020cb42c(1, 43, 0);
    BtlBoss03_01_RG* temp    = (BtlBoss03_01_RG*)func_ov003_020cb42c(1, 45, 0);

    rg->base.actor.flags |= ACTOR_FLAG_NO_TARGET_MARKER;
    if (gBattle->state == BATTLE_STATE_SETUP) {
        Input_PollState(&InputStatus);
        if ((InputStatus.buttonState.currButtons & INPUT_BUTTON_A) == 0) {
            rg->base.flags18C |= 1;
            rg->base.actor.flags |= ACTOR_FLAG_INTANGIBLE;
            BtlCollision_SetDisabled(&rg->base.collider, 1);
            BtlBoss03_01_RG_SetState(rg, func_ov017_02130f78);
            BtlSprite_Release(&rg->base.sprite);
        } else {
            BtlBoss03_01_RG_SetState(rg, func_ov017_02130f10);
            rg->unk_1E6 |= 2;
        }
        return;
    }

    if (temp_r4 != NULL) {
        rg->base.flags18C |= 1;
        BtlBoss03_01_RG_SetState(rg, func_ov017_02132950);
        return;
    }

    rg->base.actor.currentHp = temp->base.actor.currentHp;

    if ((temp->base.flags18C & 1) == 0) {
        rg->base.actor.position.x = temp->base.actor.position.x;
        rg->base.actor.position.y = temp->base.actor.position.y;
        rg->base.actor.position.z = temp->base.actor.position.z;
        BtlBoss03_01_RG_SetState(rg, func_ov017_021329bc);
    } else {
        rg->base.flags18C |= 1;
        rg->base.actor.flags |= ACTOR_FLAG_INTANGIBLE;
        BtlCollision_SetDisabled(&rg->base.collider, 1);
        BtlBoss03_01_RG_SetState(rg, func_ov017_02130f78);
        BtlSprite_Release(&rg->base.sprite);
    }
}

static void func_ov017_021331fc(BtlBoss03_01_RG* rg) {
    BtlBoss03_01_RG_SetState(rg, func_ov017_02130f10);
    rg->unk_1E6 |= 2;
}

static s32 BtlBoss03_01_RG_Update(BtlBoss03_01_RG* rg) {
    RGBlob* temp_r4  = rg->base.partner->unk_188;
    rg->base.unk_188 = temp_r4;

    if (BtlEnmMgr_IsPausedForSpecial(rg) != 0) {
        if (rg->base.actor.pendingCommand == ACTOR_CMD_FEAT) {
            BtlActor_PopPendingCommand(&rg->base.actor);
        }
        return 1;
    }

    s16 temp_r1 = rg->unk_1D0 - rg->base.actor.currentHp;
    if (temp_r1 > 0) {
        temp_r4->unk_00 += temp_r1;
    }

    if ((rg->base.spriteIndex == 1) && (((u32)(rg->unk_1E6 << 0x1F) >> 0x1F) == 0) &&
        (func_ov003_020cb648(&rg->base, 0xA) != 0))
    {
        rg->unk_1E6 = (u16)((rg->unk_1E6 & ~1) | 1);
        BtlSe_PlayPanned(SEIDX_MINAMI_BTL_PNC01, BtlStage_ToScreenX(1, rg->base.actor.position.x));
    }

    switch (BtlActor_PopPendingCommand(&rg->base.actor)) {
        case ACTOR_CMD_DEFEAT:
            if (rg->base.spriteIndex != 0) {
                BtlCollision_SetDisabled(&rg->base.collider, 1);
                BtlBoss03_01_RG_SetState(rg, func_ov017_02132ac0);
            }
            break;
        case ACTOR_CMD_FEAT:
            rg->base.actor.flags |= ACTOR_FLAG_TOUCHED;
            if (rg->base.actor.flags == 0) {
                BtlBoss03_01_RG_SetState(rg, func_ov017_02132b0c);
            }
            break;
    }

    if ((gBattle->state == BATTLE_STATE_FIGHT) && (BtlEnmMgr_IsPausedForSpecial(rg) == 0)) {
        s32 var_r4 = 0;
        do {
            BtlBoss03_01_RG_TickCooldown(rg, var_r4);
            var_r4 += 1;
        } while (var_r4 < 4);
    }
    if ((gBattle->state == BATTLE_STATE_FIGHT) && (rg->base.spriteIndex != 0) &&
        !(rg->base.actor.flags & ACTOR_FLAG_DEFEATED) && (BtlBoss03_01_RG_IsCooldownReady(rg, 2) != 0))
    {
        BtlBoss03_01_RG_ResetCooldownRandom(rg, 2);
        func_ov003_020cb5b0(&rg->base, 33, 1);
    }
    if (rg->unk_1C8 != NULL) {
        rg->unk_1C8(rg);
    }
    BtlEnmAi_UpdateSub(&rg->base);
    rg->unk_1D0 = rg->base.actor.currentHp;
    return rg->unk_1CC;
}

static s32 BtlBoss03_01_RG_Render(BtlBoss03_01_RG* rg) {
    BtlEnmAi_RenderNoise(rg);
    return 1;
}

static s32 BtlBoss03_01_RG_Destroy(BtlBoss03_01_RG* rg) {
    BtlEnmAi_ReleaseNoise(rg);
    return 1;
}

static void BtlBoss03_01_RG_ResetCooldownRandom(BtlBoss03_01_RG* rg, s32 cdSlot) {
    s32 var_r4 = (rg->base.spriteIndex != 0) ? 1 : 0;
    s32 extra  = data_ov017_0214265c[var_r4][cdSlot].unk_2;
    s32 rnd    = RNG_Next((extra * 2) + 1);

    rg->unk_1D2[cdSlot] = data_ov017_0214265c[var_r4][cdSlot].unk_0 + (rnd - extra);
}

static void BtlBoss03_01_RG_TickCooldown(BtlBoss03_01_RG* rg, s32 cdSlot) {
    if (rg->unk_1D2[cdSlot] > 0) {
        rg->unk_1D2[cdSlot]--;
    }
}

static BOOL BtlBoss03_01_RG_IsCooldownReady(BtlBoss03_01_RG* rg, s32 cdSlot) {
    return rg->unk_1D2[cdSlot] == 0;
}

static s16 BtlBoss03_01_RG_GetCooldown(BtlBoss03_01_RG* rg, s32 cdSlot) {
    return rg->unk_1D2[cdSlot];
}

static void BtlBoss03_01_RG_SetCooldown(BtlBoss03_01_RG* rg, s32 cdSlot, s16 cooldown) {
    rg->unk_1D2[cdSlot] = cooldown;
}

/// MARK: BtlBoss03_01_UG

static s32 BtlBoss03_01_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlBoss03_01_UG = {"Tsk_BtlBoss03_01_UG", BtlBoss03_01_UG_RunTask, 0x0228};

static void func_ov017_02133524(void* arg0, void (*arg1)(void*)) {
    BtlEnmAi_ResetState(arg0);
    ((Boss03*)arg0)->unk1C8 = arg1;
    ((Boss03*)arg0)->unk1C4 = 0;
    ((Boss03*)arg0)->unk1C0 = 0;
}

static void func_ov017_0213354c(void* arg0) {
    u32 temp_r0;

    if (((Boss03*)arg0)->unk80 != 0) {
        func_ov017_02133524(arg0, func_ov017_02133d9c);
        ((Boss03*)arg0)->unk220 = 0;
        return;
    }
    temp_r0 = RNG_Next(0x64);
    if (((((Boss03*)arg0)->unk220 != 0) && ((s32)temp_r0 < 0x14)) || ((s32)temp_r0 < 0x28)) {
        ((Boss03*)arg0)->unk220 = 0;
        func_ov017_02133524(arg0, func_ov017_02133d9c);
        return;
    }
    func_ov017_02133524(arg0, func_ov017_02133ad0);
}

static void func_ov017_021335c8(void* arg0) {
    s32 temp_r0;

    temp_r0 = (s32)RNG_Next(0x64);
    if (temp_r0 < 0x28) {
        func_ov017_02133524(arg0, func_ov017_02134378);
        return;
    }
    if (temp_r0 < 0x46) {
        func_ov017_02133524(arg0, func_ov017_02134600);
        return;
    }
    func_ov017_02133524(arg0, func_ov017_021348c0);
}

static void func_ov017_02133624(void* arg0) {
    s16 temp_r1;

    temp_r1 = ((Boss03*)arg0)->unk1C0;
    if (temp_r1 == 0) {
        ((Boss03*)arg0)->unk1C0 = (s16)(temp_r1 + 1);
        if (((Boss03*)arg0)->unk80 == 0) {
            gBattle->goal = BATTLE_GOAL_SCRIPTED;
        }
    }
    if (BtlEnmAi_UpdateEntrance(arg0) != 0) {
        return;
    }
    func_ov017_02133524(arg0, func_ov017_021337e4);
}

static void func_ov017_0213368c(void* arg0) {
    s16   temp_r1;
    void* temp_r4;

    temp_r1 = ((Boss03*)arg0)->unk1C0;
    temp_r4 = ((Boss03*)arg0)->unk188;
    if (temp_r1 == 0) {
        ((Boss03*)arg0)->unk1C0 = (s16)(temp_r1 + 1);
        ((Boss03*)arg0)->unk224 = (u16)(((Boss03*)arg0)->unk224 & ~2);
    }
    if (((Boss03*)temp_r4)->unk4 != 0) {
        ((Boss03*)temp_r4)->unk4 = 0;
        func_ov017_02135edc(arg0, 1, ((Boss03*)temp_r4)->unk14);
        func_ov017_02133524(arg0, func_ov017_02133718);
    }
    if (((Boss03*)temp_r4)->unk10 == 0) {
        return;
    }
    ((Boss03*)arg0)->unk1CC = 0;
    ((Boss03*)arg0)->unk54  = (s32)(((Boss03*)arg0)->unk54 | 4);
}

static void func_ov017_02133718(void* arg0) {
    if (((Boss03*)arg0)->unk1C0 == 0) {
        ((Boss03*)arg0)->unk224 &= ~2;
        func_ov017_02135d60(arg0);
        BtlBoss03_01_RG_PlaySE_BtlFb(arg0, 0);
    }

    if (func_ov017_021354e4(arg0, ((Boss03*)arg0)->unk1C0) == 0) {
        func_ov017_02135e08(arg0, 0);
        func_ov017_02133524(arg0, func_ov017_021337e4);
    } else {
        ((Boss03*)arg0)->unk1C0++;
    }
}

static void func_ov017_021337e4(void* arg0) {
    s16   temp_r2;
    u16   temp_r0;
    void* temp_r4;

    temp_r4 = ((Boss03*)arg0)->unk188;
    if (((Boss03*)arg0)->unk1C0 == 0) {
        ((Boss03*)arg0)->unk224 = (u16)(((Boss03*)arg0)->unk224 | 2);
        if (((Boss03*)arg0)->unk80 == 0) {
            BtlSprite_Release(arg0 + 0x84);
            func_ov017_02140a8c(0, arg0 + 0x84, 0, 0);
            BtlSprite_SetAnimFromTable(arg0 + 0x84, 0U, 0U);
        } else {
            BtlSprite_SetAnimFromTable(arg0 + 0x84, 0U, 0U);
        }
        ((Boss03*)arg0)->unk1C2 = BtlEnmAi_RollIdleTime(arg0);
        if (temp_r4 != NULL) {
            ((Boss03*)temp_r4)->unk18 = 1;
        }
    }
    if ((((Boss03*)arg0)->unk80 == 0) && (func_ov017_0213ef4c() > 0)) {
        ((Boss03*)temp_r4)->unk18 = 0;
        func_ov017_02133524(arg0, func_ov017_02134190);
        return;
    }
    BtlEnmAi_FacePlayer(arg0);
    if (((Boss03*)arg0)->unk80 == 0) {
        if (func_ov003_020cb648(arg0, 0x1E) != 0) {
            ((Boss03*)temp_r4)->unk18 = 0;
            func_ov017_02133524(arg0, func_ov017_02135124);
            return;
        }
        if ((func_ov003_020cb648(arg0, 0x46) != 0) ||
            ((s32)((Boss03*)temp_r4)->unk0 >= (s32)(((u32)((Boss03*)arg0)->unk6E >> 0x1F) + (((Boss03*)arg0)->unk6E / 10))))
        {
            ((Boss03*)temp_r4)->unk18 = 0;
            func_ov017_02133524(arg0, func_ov017_02134d58);
            return;
        }
        if ((func_ov017_02135eb0(arg0, 1) != 0) && (func_ov017_0213f5fc(0) != 0)) {
            ((Boss03*)temp_r4)->unk18 = 0;
            func_ov017_02135e08(arg0, 1);
            func_ov017_021303d4(arg0);
            return;
        }
        goto block_18;
    }
block_18:
    temp_r0 = ((Boss03*)arg0)->unk80;
    switch (temp_r0) { /* irregular */
        case 1:
            if ((((Boss03*)temp_r4)->unk24 == 0) && (((Boss03*)temp_r4)->unk1C != 0) && (func_ov017_02135eb0(arg0, 0) != 0)) {
                ((Boss03*)temp_r4)->unk1C = 0;
                ((Boss03*)temp_r4)->unk18 = 0;
                ((Boss03*)temp_r4)->unk24 = 1;
                func_ov017_02133524(arg0, func_ov017_0213400c);
                func_ov003_020cb578(arg0, 0);
                return;
            }
        default:
        block_28:
            if ((BtlTouch_GetTapped(ACTOR_KIND_ENEMY) == arg0) || (BtlTouch_GetDragged(ACTOR_KIND_ENEMY) == arg0) ||
                (BtlTouch_GetSlashed(ACTOR_KIND_ENEMY) == arg0) || (BtlTouch_GetRapidTapped(ACTOR_KIND_ENEMY) == arg0))
            {
                ((Boss03*)arg0)->unk220 = 1;
            }
            if ((((Boss03*)arg0)->unk220 != 0) ||
                (temp_r2 = ((Boss03*)arg0)->unk1C0, ((s32)temp_r2 >= (s32)((Boss03*)arg0)->unk1C2)))
            {
                ((Boss03*)temp_r4)->unk18 = 0;
                if ((((Boss03*)arg0)->unk220 != 0) || (BtlEnmAi_RollAttack(arg0) == 0)) {
                    func_ov017_0213354c(arg0);
                    return;
                }
                func_ov017_021335c8(arg0);
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(temp_r2 + 1);
            return;
        case 2:
            if (((Boss03*)temp_r4)->unk24 == 0) {
                func_ov017_02133524(arg0, func_ov017_0213400c);
                func_ov003_020cb578(arg0, 0);
                return;
            }
            goto block_28;
    }
}

static void func_ov017_02133ad0(void* arg0) {
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r2;
    s32 temp_r2_2;
    s32 temp_r2_3;
    s32 temp_r4;
    s32 temp_r5;

    temp_r5 = func_ov003_020cb744(0);
    temp_r2 = ((Boss03*)arg0)->unk1C4;
    temp_r4 = func_ov003_020cb7a4(0);
    switch (temp_r2) { /* irregular */
        case 0:
            temp_r0 = ((Boss03*)arg0)->unk1C0;
            if (temp_r0 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r0 + 1);
                ((Boss03*)arg0)->unk224 = (u16)(((Boss03*)arg0)->unk224 | 2);
                ((Boss03*)arg0)->unk1D0 = (s32)(RNG_Next((temp_r5 >> 0xC) + 1) << 0xC);
                ((Boss03*)arg0)->unk1D4 = (s32)(RNG_Next((temp_r4 >> 0xC) + 1) << 0xC);
                ((Boss03*)arg0)->unk1D8 = 0;
                ((Boss03*)arg0)->unk1C2 = func_ov017_02135dac(arg0, 0x4000);
                if (((Boss03*)arg0)->unk80 == 0) {
                    BtlSprite_Release(arg0 + 0x84);
                    func_ov017_02140a8c(0, arg0 + 0x84, 1, 0);
                    temp_r2_2 = ((Boss03*)arg0)->unk24;
                    if (((temp_r2_2 == 0) && ((s32)((Boss03*)arg0)->unk1D0 < (s32)((Boss03*)arg0)->unk28)) ||
                        ((temp_r2_2 == 1) && ((s32)((Boss03*)arg0)->unk1D0 >= (s32)((Boss03*)arg0)->unk28)))
                    {
                        BtlSprite_SetAnimFromTable(arg0 + 0x84, 0U, 1U);
                    } else {
                        BtlSprite_SetAnimFromTable(arg0 + 0x84, 3U, 1U);
                    }
                } else {
                    temp_r2_3 = ((Boss03*)arg0)->unk24;
                    if (((temp_r2_3 == 0) && ((s32)((Boss03*)arg0)->unk1D0 < (s32)((Boss03*)arg0)->unk28)) ||
                        ((temp_r2_3 == 1) && ((s32)((Boss03*)arg0)->unk1D0 >= (s32)((Boss03*)arg0)->unk28)))
                    {
                        BtlSprite_SetAnimFromTable(arg0 + 0x84, 1U, 1U);
                    } else {
                        BtlSprite_SetAnimFromTable(arg0 + 0x84, 4U, 1U);
                    }
                }
            }
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) == 0) {
                return;
            }
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 1;
            return;
        case 1:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                BtlSprite_SetAnimFromTable(arg0 + 0x84, (u16)(((Boss03*)arg0)->unkC8 + 1), 0U);
                BtlSe_PlayPanned(SEIDX_SE_B005_TSUUJYOU_IDOU, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
            }
            ((Boss03*)arg0)->unk28 = (s32)(((Boss03*)arg0)->unk28 + ((Boss03*)arg0)->unk1DC);
            ((Boss03*)arg0)->unk2C = (s32)(((Boss03*)arg0)->unk2C + ((Boss03*)arg0)->unk1E0);
            ((Boss03*)arg0)->unk30 = (s32)(((Boss03*)arg0)->unk30 + ((Boss03*)arg0)->unk1E4);
            if (((s32)((Boss03*)arg0)->unk1C0 >= (s32)((Boss03*)arg0)->unk1C2) || (func_ov003_020cc300(arg0, 0) == 0)) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 2;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 2:
            temp_r0_2 = ((Boss03*)arg0)->unk1C0;
            if (temp_r0_2 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r0_2 + 1);
                BtlSprite_SetAnimFromTable(arg0 + 0x84, (u16)(((Boss03*)arg0)->unkC8 + 1), 1U);
            }
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) == 0) {
                return;
            }
            func_ov017_02133524(arg0, func_ov017_021337e4);
            return;
    }
}

static void func_ov017_02133d9c(void* arg0) {
    s32 sp8;
    s32 sp4;
    s16 temp_r1;
    s32 temp_r4;
    s32 var_r1;
    u32 var_r0;
    u32 var_r6;

    temp_r1 = ((Boss03*)arg0)->unk1C4;
    switch (temp_r1) { /* irregular */
        case 0:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                ((Boss03*)arg0)->unk224 = (u16)(((Boss03*)arg0)->unk224 & ~2);
            }
            if (func_ov017_02135438(arg0, ((Boss03*)arg0)->unk1C0) == 0) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 1;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 1:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                temp_r4 = (RNG_Next(0x41) + 0x40) << 0xC;
                var_r6  = func_ov003_020cc430(arg0, 0, temp_r4, 0xC00);
                func_02047e84(0);
                var_r0 = RNG_Next(0);
                var_r1 = 0;
            loop_10:
                if (var_r6 & 1) {
                    if (var_r0 != 0) {
                        var_r0 = (u32)(u16)(var_r0 - 1);
                        goto block_13;
                    }
                } else {
                block_13:
                    var_r1 += 1;
                    var_r6 = var_r6 >> 1;
                    if (var_r1 < 0x20) {
                        goto loop_10;
                    }
                }
                func_ov003_020cbcb4(&sp8, &sp4, (u16)(var_r1 << 0xB), temp_r4, 0xC00);
                ((Boss03*)arg0)->unk28 += sp8;
                ((Boss03*)arg0)->unk2C += sp4;
                BtlBoss03_01_RG_PlaySE_BtlFb(arg0, 0);
            }
            if (func_ov017_021354e4(arg0, ((Boss03*)arg0)->unk1C0) == 0) {
                func_ov017_02133524(arg0, func_ov017_021337e4);
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
    }
}

static void func_ov017_02133f74(void* arg0) {
    void* temp_r4;

    temp_r4 = ((Boss03*)arg0)->unk188;
    if (((Boss03*)arg0)->unk1C0 == 0) {
        ((Boss03*)arg0)->unk224 = (u16)(((Boss03*)arg0)->unk224 & ~2);
    }
    if (func_ov017_02135438(arg0, ((Boss03*)arg0)->unk1C0) == 0) {
        ((Boss03*)arg0)->unk54 = (s32)(((Boss03*)arg0)->unk54 | 0x10);
        func_ov017_02133524(arg0, func_ov017_0213368c);
        ((Boss03*)temp_r4)->unk14 = func_ov017_02135ecc(arg0, 1);
        ((Boss03*)temp_r4)->unk8  = 1;
        BtlSprite_Release(arg0 + 0x84);
        return;
    }
    ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
}

static void func_ov017_0213400c(void* arg0) {
    s16   temp_r1;
    u16   var_r0;
    void* temp_r0;

    temp_r1 = ((Boss03*)arg0)->unk1C4;
    switch (temp_r1) { /* irregular */
        case 0:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                ((Boss03*)arg0)->unk224 = (u16)(((Boss03*)arg0)->unk224 & ~2);
            }
            if (func_ov017_02135438(arg0, ((Boss03*)arg0)->unk1C0) == 0) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 1;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 1:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                if (((Boss03*)arg0)->unk80 == 1) {
                    var_r0 = 2;
                } else {
                    var_r0 = 1;
                }
                ((Boss03*)arg0)->unk80 = var_r0;
                BtlSprite_SetPaletteSource(arg0 + 0x84, ((Boss03*)BtlEnmMgr_GetSpriteDesc(arg0))->unkA);
                ((Boss03*)arg0)->unkD4  = (s32)((Boss03*)arg0)->unkC0;
                temp_r0                 = BtlEnmMgr_GetParams(arg0);
                ((Boss03*)arg0)->unk192 = (s16)((Boss03*)temp_r0)->unk10;
                ((Boss03*)arg0)->unk194 = (s16)((Boss03*)temp_r0)->unk12;
                BtlBoss03_01_RG_PlaySE_BtlFb(arg0, 0);
            }
            if (func_ov017_021354e4(arg0, ((Boss03*)arg0)->unk1C0) == 0) {
                func_ov003_020cb578(arg0, 1);
                func_ov017_02133524(arg0, func_ov017_021337e4);
                func_ov017_02135e08(arg0, 0);
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
    }
}

static void func_ov017_02134190(void* arg0) {
    s16 temp_r1;
    s16 temp_r1_2;
    s16 temp_r2;

    temp_r1 = ((Boss03*)arg0)->unk1C4;
    switch (temp_r1) { /* irregular */
        case 0:
            temp_r1_2 = ((Boss03*)arg0)->unk1C0;
            if (temp_r1_2 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r1_2 + 1);
                if (func_ov003_020cb648(arg0, 0x46) != 0) {
                    func_ov017_0213f20c(1);
                } else {
                    func_ov017_0213f20c(0);
                }
                if (((Boss03*)arg0)->unk80 == 0) {
                    BtlSprite_Release(arg0);
                    func_ov017_02140a8c(0, arg0 + 0x84, 3, 0);
                    BtlSprite_SetAnimFromTable(arg0 + 0x84, 0U, 1U);
                } else {
                    BtlSprite_SetAnimFromTable(arg0 + 0x84, 0xCU, 1U);
                }
                BtlEnmAi_SetFacing(arg0, 0);
                SndMgrSeIdx seIdx = (RNG_Next(100) < 50) ? SEIDX_MINAMI_BTL_ATCM02 : SEIDX_MINAMI_BTL_ATCS03;
                BtlSe_PlayPanned(seIdx, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
                ((Boss03*)arg0)->unk224 = (u16)(((Boss03*)arg0)->unk224 & ~2);
            }
            if ((((Boss03*)arg0)->unk9A == 4) && (((Boss03*)arg0)->unk8C == 1)) {
                if (func_ov017_0213ef4c() > 0) {
                    do {
                        func_ov017_02140b9c(arg0, 0);
                    } while (func_ov017_0213ef4c() > 0);
                }
                BtlSe_PlayPanned(SEIDX_SE_B005_BADGE_NAGE01, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
            }
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) == 0) {
                return;
            }
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 1;
            return;
        case 1:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                BtlSprite_Release(arg0 + 0x84);
                func_ov017_02140a8c(0, arg0 + 0x84, 0, 0);
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 0U, 0U);
                ((Boss03*)arg0)->unk1C2 = 0x1E;
            }
            temp_r2 = ((Boss03*)arg0)->unk1C0;
            if ((s32)temp_r2 < (s32)((Boss03*)arg0)->unk1C2) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r2 + 1);
                return;
            }
            func_ov017_02133524(arg0, func_ov017_02133f74);
            return;
    }
}

static void func_ov017_02134378(void* arg0) {
    u16   sp92;
    s16   sp8E;
    s32   sp88;
    s32   sp80;
    s32   sp74;
    s16   sp66;
    s16   sp62;
    s32   sp5C;
    s32   sp54;
    s32   sp48;
    s16   sp3A;
    s16   sp36;
    s32   sp30;
    s32   sp28;
    s32   sp1C;
    void* var_r7;
    s32   temp_r4;
    s32   var_r4;
    s32   var_r5;
    s32   var_r6;
    u16   temp_r1;

    if (((Boss03*)arg0)->unk1C0 == 0) {
        SndMgrSeIdx seIdx = (((Boss03*)arg0)->unk80 == 0) ? SEIDX_MINAMI_BTL_ATCM04 : SEIDX_MINAMI_H_BTL_ATCS03;
        BtlSe_PlayPanned(seIdx, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
        ((Boss03*)arg0)->unk218 = 0x3C;
        ((Boss03*)arg0)->unk224 = (u16)(((Boss03*)arg0)->unk224 | 2);
    }
    temp_r4 = func_ov017_021355a0(arg0, arg0 + 0x218, 0, ((Boss03*)arg0)->unk1C0);
    if (((Boss03*)arg0)->unk1C0 == 0xC) {
        temp_r1 = ((Boss03*)arg0)->unk80;
        var_r5  = 0x30000;
        if (temp_r1 == 0) {
            var_r7 = &data_ov017_021425d8;
        } else {
            var_r7 = &data_ov017_021425e8;
        }
        if (((Boss03*)arg0)->unk24 == 0) {
            var_r6 = 0x8000;
            var_r5 = -0x30000;
        } else {
            var_r6 = 0;
        }
        if (temp_r1 == 0) {
            ((s32(*)())func_ov003_020cc834)(&sp74, arg0, var_r7, 0);
            sp80 += var_r5;
            sp88 -= 0x28000;
            sp8E = 0x20;
            sp92 = ((Boss03*)var_r7)->unk8;
            func_ov003_020d1dc0((BattleEnemyShotSource*)&sp74, 0x4000, var_r6, 0x1000, 5);
            BtlSe_PlayPanned(SEIDX_SE_B005_FIRING_SHOT, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
        } else {
            ((s32(*)())func_ov003_020cc834)(&sp48, arg0, var_r7, 0);
            ((s32(*)())func_ov003_020cc834)(&sp1C, arg0, var_r7, 0xF2, 0);
            sp62 = 0x20;
            sp36 = 0x20;
            sp54 += var_r5;
            sp5C -= 0x28000;
            sp28 += var_r5;
            sp30 -= 0x28000;
            sp66 = ((Boss03*)var_r7)->unk8 - 0x16;
            sp3A = ((Boss03*)var_r7)->unk8 - 0x16;
            BtlSe_PlayPanned(SEIDX_SE_B005_FIRING_RAPID_SLOW, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
            func_ov003_020d0518((BattleEnemyShotSource*)&sp48, 0x4000, var_r6, 0x1000, 4, (BattleEnemyShotSource*)&sp1C,
                                0x3000, var_r6, 0x1000, 3, 0x1E);
        }
    }
    if ((((Boss03*)arg0)->unk80 != 0) && (((Boss03*)arg0)->unk1C0 == 0x2A)) {
        BtlSe_PlayPanned(SEIDX_SE_B005_FIRING_RAPID_SLOW, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
    }
    if (temp_r4 == 0) {
        func_ov017_02133524(arg0, func_ov017_021337e4);
        return;
    }
    ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
}

static void func_ov017_02134600(void* arg0) {
    u16   sp26;
    s16   sp22;
    s32   sp1C;
    s32   sp14;
    s32   sp8;
    void* var_r5_2;
    s16   temp_r1;
    s16   temp_r1_2;
    s32   var_r6;
    s32   var_r9;
    u16   temp_r0;
    u16   var_r10;
    void* temp_r0_2;
    void* temp_r0_3;

    temp_r1 = ((Boss03*)arg0)->unk1C4;
    switch (temp_r1) { /* irregular */
        case 0:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                SndMgrSeIdx seIdx;
                if (((Boss03*)arg0)->unk80 == 0) {
                    seIdx = SEIDX_MINAMI_BTL_FB05;
                } else {
                    seIdx = SEIDX_MINAMI_H_BTL_ATCS01;
                }
                BtlSe_PlayPanned(seIdx, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
                if (((Boss03*)arg0)->unk80 == 0) {
                    BtlSprite_Release(arg0);
                    func_ov017_02140a8c(0, arg0 + 0x84, 4, 0);
                    BtlSprite_SetAnimFromTable(arg0 + 0x84, 0U, 1U);
                } else {
                    BtlSprite_SetAnimFromTable(arg0 + 0x84, 0xFU, 1U);
                }
                ((Boss03*)arg0)->unk224 = (u16)(((Boss03*)arg0)->unk224 | 2);
            }
            if ((((Boss03*)arg0)->unk9A == 4) && (((Boss03*)arg0)->unk8C == 1)) {
                var_r6 = 0x30000;
                if (((Boss03*)arg0)->unk80 == 0) {
                    var_r5_2 = &data_ov017_021425d8;
                } else {
                    var_r5_2 = &data_ov017_021425e8;
                }
                if (((Boss03*)arg0)->unk24 == 0) {
                    var_r6 = -0x30000;
                }
                ((s32(*)())func_ov003_020cc834)(&sp8, arg0, var_r5_2, 0xF2, 0);
                var_r9 = 0;
                sp22   = 0x20;
                sp14 += var_r6;
                sp1C -= 0x28000;
                var_r10 = 0;
                temp_r0 = ((Boss03*)var_r5_2)->unk8;
                if (((Boss03*)arg0)->unk80 == 0) {
                    sp26 = temp_r0;
                } else {
                    sp26 = temp_r0 - 0x16;
                }
                do {
                    func_ov003_020d23e8((BattleEnemyShotSource*)&sp8, var_r10, 0x2000, 0x800, 0x400, 0x800);
                    var_r9 += 1;
                    var_r10 += 0x2000;
                } while (var_r9 < 8);
                BtlSe_PlayPanned(SEIDX_SE_B005_FIRING_SPIRAL, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
            }
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 1;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 1:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                temp_r0_2 = arg0 + 0x84;
                if (((Boss03*)arg0)->unk80 == 0) {
                    BtlSprite_SetAnimFromTable(temp_r0_2, 2, 1);
                } else {
                    BtlSprite_SetAnimFromTable(temp_r0_2, 17, 1);
                }
            }
            temp_r1_2 = ((Boss03*)arg0)->unk1C0;
            if ((s32)temp_r1_2 < 0x3C) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r1_2 + 1);
                return;
            }
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 2;
            return;
        case 2:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                temp_r0_3 = arg0 + 0x84;
                if (((Boss03*)arg0)->unk80 == 0) {
                    BtlSprite_SetAnimFromTable(temp_r0_3, 3, 1);
                } else {
                    BtlSprite_SetAnimFromTable(temp_r0_3, 18, 1);
                }
            }
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) == 0) {
                return;
            }
            func_ov017_02133524(arg0, func_ov017_021337e4);
            return;
    }
}

static void func_ov017_021348c0(void* arg0) {
    SubroutineArgs subroutine_arg0;
    s32            sp100;
    s32            spF8;
    s32            spEC;
    u16            spDE;
    s16            spDA;
    s32            spD4;
    s32            spCC;
    s32            spC0;
    s32            spBC;
    s32            spB8;
    s32            spB4;
    s32            spB0;
    s16            spAE;
    s16            spAC;
    s32            spA8;
    s32            spA4;
    s32            spA0;
    s16            sp9C;
    void*          sp98;
    void*          sp94;
    s16            sp86;
    s16            sp82;
    s32            sp7C;
    s32            sp74;
    s32            sp68;
    s16            sp5A;
    s16            sp56;
    s32            sp50;
    s32            sp48;
    s32            sp3C;
    void*          var_r6;
    void*          var_r7;
    s16            temp_r1;
    s32            var_r4_2;
    s32            var_r5;
    u16            temp_r1_2;
    void*          temp_r0;
    void*          temp_r0_2;

    temp_r1 = ((Boss03*)arg0)->unk1C4;
    switch (temp_r1) { /* irregular */
        case 0:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                SndMgrSeIdx seIdx;
                if (((Boss03*)arg0)->unk80 == 0) {
                    seIdx = SEIDX_MINAMI_BTL_FB07;
                } else if (RNG_Next(0x64) < 0x32U) {
                    seIdx = SEIDX_MINAMI_H_BTL_ATCS02;
                } else {
                    seIdx = SEIDX_MINAMI_H_BTL_FB07;
                }

                BtlSe_PlayPanned(seIdx, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
                if (((Boss03*)arg0)->unk80 == 0) {
                    BtlSprite_Release(arg0);
                    func_ov017_02140a8c(0, arg0 + 0x84, 4, 0);
                    BtlSprite_SetAnimFromTable(arg0 + 0x84, 4U, 1U);
                } else {
                    BtlSprite_SetAnimFromTable(arg0 + 0x84, 0x13U, 1U);
                }
                ((Boss03*)arg0)->unk224 = (u16)(((Boss03*)arg0)->unk224 | 2);
            }
            if ((((Boss03*)arg0)->unk9A == 0xA) && (((Boss03*)arg0)->unk8C == 1)) {
                temp_r1_2 = ((Boss03*)arg0)->unk80;
                var_r4_2  = 0x24000;
                if (temp_r1_2 == 0) {
                    var_r6 = &data_ov017_02142608;
                    var_r7 = &data_ov017_021425f8;
                } else {
                    var_r6 = &data_ov017_021425c8;
                    var_r7 = &data_ov017_021425b8;
                }
                if (((Boss03*)arg0)->unk24 == 0) {
                    var_r4_2 = -0x24000;
                    var_r5   = -0x60000;
                } else {
                    var_r5 = 0x60000;
                }
                if (temp_r1_2 == 0) {
                    BtlBoss03_ShotEff_CreateTask((s32)arg0);
                    ((s32(*)())func_ov003_020cc834)(&spEC, arg0, var_r6, 0xF2, 0);
                    ((s32(*)())func_ov003_020cc834)(&spC0, arg0, var_r7, 0xF2, 0);
                    ((Boss03DataStruct*)&sp100)->unk6 = 0x20;
                    spDA                              = 0x20;
                    spF8 += var_r4_2;
                    sp100 -= 0x32000;
                    spCC += var_r4_2;
                    spD4 -= 0x32000;
                    ((Boss03DataStruct*)&sp100)->unkA = (u16)((Boss03*)var_r6)->unk8;
                    sp98                              = &spC0;
                    sp94                              = &spEC;
                    sp9C                              = 0x1E;
                    spDE                              = ((Boss03*)var_r7)->unk8;
                    spA0                              = ((Boss03*)arg0)->unk28 + var_r5;
                    spAE                              = 8;
                    spB8                              = 0xCCD;
                    spA4                              = ((Boss03*)arg0)->unk2C;
                    spA8                              = -0x50000;
                    spAC                              = 0x1E;
                    spBC                              = 0xC00;
                    spB0                              = 0x4000;
                    spB4                              = 0x4000;
                    func_ov003_020d2bc0((BattleEnemyShotSplitArgs*)&sp94);
                    BtlSe_PlayPanned(SEIDX_SE_B005_FIRING_SPLIT, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
                } else {
                    BtlBoss03_ShotEff_CreateTask((s32)arg0);
                    ((s32(*)())func_ov003_020cc834)(&sp68, arg0, var_r6, 0xF2, 0);
                    ((s32(*)())func_ov003_020cc834)(&sp3C, arg0, var_r7, 0xF2, 0);
                    sp82 = 0x20;
                    sp56 = 0x20;
                    sp74 += var_r4_2;
                    sp7C -= 0x32000;
                    sp48 += var_r4_2;
                    sp50 -= 0x32000;
                    if (((Boss03*)arg0)->unk80 == 0) {
                        sp86 = ((Boss03*)var_r6)->unk8 - 0x16;
                        sp5A = ((Boss03*)var_r7)->unk8 - 0x16;
                    }
                    {
                        BattleEnemyShotChargeSplitArgs charge;

                        charge.source                = (BattleEnemyShotSource*)&sp68;
                        charge.childSource           = (BattleEnemyShotSource*)&sp3C;
                        charge.travelFrames          = 0x1E;
                        charge.target.x              = ((Boss03*)arg0)->unk28 + var_r5;
                        charge.target.y              = ((Boss03*)arg0)->unk2C;
                        charge.target.z              = -0x50000;
                        charge.patterns[0].delay     = 0x1E;
                        charge.patterns[0].count     = 8;
                        charge.patterns[0].speed     = 0x4000;
                        charge.patterns[0].velocityZ = 0x4000;
                        charge.patterns[0].damping   = 0x800;
                        charge.patterns[1].delay     = 0x3C;
                        charge.patterns[1].count     = 8;
                        charge.patterns[1].speed     = 0x4000;
                        charge.patterns[1].velocityZ = 0x4000;
                        charge.patterns[1].damping   = 0x400;
                        charge.yScale                = 0xC00;
                        func_ov003_020cd988(&charge);
                    }
                    BtlSe_PlayPanned(SEIDX_SE_B005_FIRING_BURST, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
                }
            }
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 1;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 1:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                temp_r0 = arg0 + 0x84;
                if (((Boss03*)arg0)->unk80 == 0) {
                    BtlSprite_SetAnimFromTable(temp_r0, 5, 1);
                } else {
                    BtlSprite_SetAnimFromTable(temp_r0, 20, 1);
                }
            }
            if ((SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) && ((s32)((Boss03*)arg0)->unk1C0 >= 0x3C)) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 2;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 2:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                temp_r0_2 = arg0 + 0x84;
                if (((Boss03*)arg0)->unk80 == 0) {
                    BtlSprite_SetAnimFromTable(temp_r0_2, 6, 1);
                } else {
                    BtlSprite_SetAnimFromTable(temp_r0_2, 21, 1);
                }
            }
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) == 0) {
                return;
            }
            func_ov017_02133524(arg0, func_ov017_021337e4);
            return;
    }
}

static void func_ov017_02134d58(void* arg0) {
    SubroutineArgs subroutine_arg0;
    s16            temp_r1;
    s16            temp_r1_2;
    s16            temp_r1_3;
    s16            temp_r1_4;
    s16            temp_r1_5;
    s32            temp_r4_2;
    void*          temp_r0;
    void*          temp_r0_2;
    void*          temp_r0_3;
    void*          temp_r4;

    temp_r1 = ((Boss03*)arg0)->unk1C4;
    temp_r4 = ((Boss03*)arg0)->unk188;
    switch (temp_r1) {
        default:
            return;
        case 0:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                ((Boss03*)arg0)->unk218 = 0x1E;
                ((Boss03*)arg0)->unk44  = 0;
                ((Boss03*)arg0)->unk40  = 0;
                ((Boss03*)arg0)->unk224 = (u16)(((Boss03*)arg0)->unk224 & ~2);
            }
            temp_r4_2 = func_ov017_021355a0(arg0, arg0 + 0x218, 0, ((Boss03*)arg0)->unk1C0);
            if (((Boss03*)arg0)->unk1C0 == 0xC) {
                func_ov017_0213f0bc(0);
            }
            if (temp_r4_2 == 0) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 1;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 1:
            temp_r1_2 = ((Boss03*)arg0)->unk1C0;
            if (temp_r1_2 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r1_2 + 1);
                if (((Boss03*)arg0)->unk80 == 0) {
                    BtlSprite_Release(arg0);
                    func_ov017_02140a8c(0, arg0 + 0x84, 6, 0);
                    BtlSprite_SetAnimFromTable(arg0 + 0x84, 0, 1);
                } else {
                    BtlSprite_SetAnimFromTable(arg0 + 0x84, 26, 1);
                }
            }
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) == 0) {
                return;
            }
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 2;
            return;
        case 2:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                temp_r0 = arg0 + 0x84;
                if (((Boss03*)arg0)->unk80 == 0) {
                    BtlSprite_SetAnimFromTable(temp_r0, 1, 1);
                } else {
                    BtlSprite_SetAnimFromTable(temp_r0, 27, 1);
                }
            }
            if (((Boss03*)arg0)->unk21C == 0) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 3;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 3:
            temp_r1_3 = ((Boss03*)arg0)->unk1C0;
            if (temp_r1_3 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r1_3 + 1);
                temp_r0_2               = arg0 + 0x84;
                if (((Boss03*)arg0)->unk80 == 0) {
                    BtlSprite_SetAnimFromTable(temp_r0_2, 2, 1);
                } else {
                    BtlSprite_SetAnimFromTable(temp_r0_2, 28, 1);
                }
                BtlSe_PlayPanned(SEIDX_MINAMI_BTL_OTHER01, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
            }
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) == 0) {
                return;
            }
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 4;
            return;
        case 4:
            temp_r1_4 = ((Boss03*)arg0)->unk1C0;
            if (temp_r1_4 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r1_4 + 1);
                temp_r0_3               = arg0 + 0x84;
                if (((Boss03*)arg0)->unk80 == 0) {
                    BtlSprite_SetAnimFromTable(temp_r0_3, 3, 1);
                } else {
                    BtlSprite_SetAnimFromTable(temp_r0_3, 29, 1);
                }
                BtlSe_PlayPanned(SEIDX_SE_B005_NINGEN_LION_HENSHIN, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
            }
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) == 0) {
                return;
            }
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 5;
            return;
        case 5:
            temp_r1_5 = ((Boss03*)arg0)->unk1C0;
            if (temp_r1_5 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r1_5 + 1);
                if (((Boss03*)arg0)->unk80 == 0) {
                    BtlSprite_Release(arg0);
                    func_ov017_02140a8c(0, arg0 + 0x84, 7, 0);
                    BtlSprite_SetAnimFromTable(arg0 + 0x84, 0U, 1U);
                } else {
                    BtlSprite_SetAnimFromTable(arg0 + 0x84, 0x1EU, 1U);
                }
            }
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) == 0) {
                return;
            }
            func_ov017_0213f15c(0);
            EasyFade_FadeBothDisplays(2, 0x10, 0x1000);
            BtlSe_Play(SEIDX_SE_B005_NINGEN_LION_HENSHIN02);
            subroutine_arg0.unk0 = (s32)arg0;
            subroutine_arg0.unk4 = 0;
            subroutine_arg0.unk8 = 0;
            subroutine_arg0.unkC = 2;
            BtlBoss03_SeqEntry_CreateTask(&subroutine_arg0);
            ((Boss03*)arg0)->unk54    = (s32)(((Boss03*)arg0)->unk54 | 4);
            ((Boss03*)temp_r4)->unk20 = 1;
            ((Boss03*)temp_r4)->unk10 = 1;
            ((Boss03*)arg0)->unk1CC   = 0;
            ((Boss03*)arg0)->unk54    = (s32)(((Boss03*)arg0)->unk54 | 4);
            return;
    }
}

static void func_ov017_02135124(void* arg0) {
    void* temp_r5;

    ((Boss03*)arg0)->unk224 = (u16)(((Boss03*)arg0)->unk224 & ~2);
    temp_r5                 = ((Boss03*)arg0)->unk188;
    Boss03_BeginFadeOut(0);
    ((Boss03*)temp_r5)->unkC = 1;
    ((Boss03*)arg0)->unk18C  = (u16)(((Boss03*)arg0)->unk18C | 1);
    ((Boss03*)arg0)->unk54   = (s32)(((Boss03*)arg0)->unk54 | 0x10);
    BtlCollision_SetDisabled(&((BattleEnemyActor*)arg0)->collider, 0);
    func_ov017_02133524(arg0, func_ov017_0213368c);
    BtlSprite_Release(arg0 + 0x84);
}

static void func_ov017_02135190(void* arg0) {
    s16 temp_r1;

    temp_r1 = ((Boss03*)arg0)->unk1C4;
    switch (temp_r1) { /* irregular */
        case 0:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                ((Boss03*)arg0)->unk224 = (u16)(((Boss03*)arg0)->unk224 & ~2);
            }
            EasyFade_FadeBothDisplays(0, 0, 0x1000);
            if (((s32)((Boss03*)arg0)->unk1C0 > 0) && (EasyFade_IsFading() == 0)) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 1;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 1:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                BtlSprite_Release(arg0 + 0x84);
                func_ov017_02140a8c(0, arg0 + 0x84, 0, 0);
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 0U, 0U);
                ((Boss03*)arg0)->unk1C2 = 0x1E;
            }
            if ((func_ov003_020cb648(arg0, 0x1E) == 0) && (func_ov017_0213eeb8() == 0)) {
                return;
            }
            func_ov017_02133524(arg0, func_ov017_021337e4);
            return;
    }
}

static void func_ov017_021352a0(void* arg0) {
    void* temp_r4;

    temp_r4 = ((Boss03*)arg0)->unk188;
    if (BtlEnmAi_UpdateMainDefeat(arg0) == 0) {
        ((Boss03*)temp_r4)->unk10 = 1;
        ((Boss03*)arg0)->unk1CC   = 0;
        ((Boss03*)arg0)->unk54    = (s32)(((Boss03*)arg0)->unk54 | 4);
        return;
    }
    ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
}

static void func_ov017_021352ec(void* arg0) {
    s16 temp_r2;
    s32 var_r0;
    s32 var_r4;

    temp_r2 = ((Boss03*)arg0)->unk1C0;
    if (temp_r2 == 0) {
        ((Boss03*)arg0)->unk1C0 = (s16)(temp_r2 + 1);
        if ((SndMgr_IsSEPlaying(SEIDX_MINAMI_BTL_DMG01) == 0) && (SndMgr_IsSEPlaying(SEIDX_MINAMI_BTL_DMG02) == 0)) {
            if (RNG_Next(0x64) < 0x32U) {
                var_r4 = SEIDX_MINAMI_BTL_DMG01;
            } else {
                var_r4 = SEIDX_MINAMI_BTL_DMG02;
            }
            BtlSe_PlayPanned(var_r4, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
        }
        if (((Boss03*)arg0)->unk80 == 0) {
            BtlSprite_Release(arg0 + 0x84);
            func_ov017_02140a8c(0, arg0 + 0x84, 2, 0);
        }
    }

    if (((Boss03*)arg0)->unk80 == 0) {
        var_r0 = BtlEnmAi_UpdateLaunch(arg0, 1);
    } else {
        var_r0 = BtlEnmAi_UpdateLaunch(arg0, 0xA);
    }
    if (var_r0 != 0) {
        return;
    }

    func_ov017_02133524(arg0, func_ov017_021337e4);
}

static void func_ov017_021353c4(void* arg0) {
    s16 temp_r1;

    temp_r1 = ((Boss03*)arg0)->unk1C0;
    if (temp_r1 == 0) {
        ((Boss03*)arg0)->unk1C0 = (s16)(temp_r1 + 1);
        if (((Boss03*)arg0)->unk80 == 0) {
            BtlSprite_Release(arg0 + 0x84);
            func_ov017_02140a8c(0, arg0 + 0x84, 0, 0);
        }
    }
    if (BtlEnmAi_UpdateSpecialWait(arg0, 0, 0) != 0) {
        return;
    }
    func_ov017_02133524(arg0, func_ov017_021337e4);
}

static s32 func_ov017_02135438(void* arg0, s16 arg1) {
    if (arg1 == 0) {
        ((Boss03*)arg0)->unk54 = (s32)(((Boss03*)arg0)->unk54 | 0x10);
        if (((Boss03*)arg0)->unk80 == 0) {
            BtlSprite_Release(arg0);
            func_ov017_02140a8c(0, arg0 + 0x84, 1, 0);
            BtlSprite_SetAnimFromTable(arg0 + 0x84, 6U, 1U);
        } else {
            BtlSprite_SetAnimFromTable(arg0 + 0x84, 7U, 1U);
        }
        BtlSe_PlayPanned(SEIDX_SE_B005_KUUKANN_TENNI_DISAPPEAR, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
    }
    if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) == 0) {
        return 1;
    }
    ((Boss03*)arg0)->unk18C = (u16)(((Boss03*)arg0)->unk18C | 1);
    return 0;
}

static s32 func_ov017_021354e4(void* arg0, s16 arg1) {
    if (arg1 == 0) {
        ((Boss03*)arg0)->unk18C = (u16)(((Boss03*)arg0)->unk18C & ~1);
        if (((Boss03*)arg0)->unk80 == 0) {
            BtlSprite_Release(arg0);
            func_ov017_02140a8c(0, arg0 + 0x84, 1, 0);
            BtlSprite_SetAnimFromTable(arg0 + 0x84, 7U, 1U);
        } else {
            BtlSprite_SetAnimFromTable(arg0 + 0x84, 8U, 1U);
        }
        BtlEnmAi_FacePlayer(arg0);
        BtlSe_PlayPanned(SEIDX_SE_B005_KUUKANN_TENNI_APPEAR, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
    }
    if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) == 0) {
        return 1;
    }
    ((Boss03*)arg0)->unk54 = (s32)(((Boss03*)arg0)->unk54 & ~0x10);
    BtlCollision_SetDisabled(arg0 + 0x144, 0);
    return 0;
}

static s32 func_ov017_021355a0(void* arg0, s16* arg1, s32 arg2, s16 arg3) {
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r0_3;
    u16 var_r0;
    u16 var_r0_2;

    if (arg3 == 0) {
        if (((Boss03*)arg0)->unk80 == 0) {
            BtlSprite_Release(arg0);
            func_ov017_02140a8c(0, arg0 + 0x84, 4, 0);
            BtlSprite_SetAnimFromTable(arg0 + 0x84, 0U, 1U);
        } else {
            BtlSprite_SetAnimFromTable(arg0 + 0x84, 0xFU, 1U);
        }
    }
    temp_r0 = ((Boss03*)arg0)->unkC8;
    switch ((s32)temp_r0) { /* irregular */
        case 0:
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                if (arg2 == 0) {
                    var_r0 = 1;
                } else {
                    var_r0 = 0;
                }
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 1U, var_r0);
            }
        default:
            return 1;
        case 15:
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                if (arg2 == 0) {
                    var_r0_2 = 1;
                } else {
                    var_r0_2 = 0;
                }
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 0x10U, var_r0_2);
            }
            /* Duplicate return node #35. Try simplifying control flow for better match */
            return 1;
        case 1:
            temp_r0_2 = *arg1;
            if ((s32)temp_r0_2 > 0) {
                *arg1 = temp_r0_2 - 1;
            } else {
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 3U, 1U);
            }
            /* Duplicate return node #35. Try simplifying control flow for better match */
            return 1;
        case 16:
            temp_r0_3 = *arg1;
            if ((s32)temp_r0_3 > 0) {
                *arg1 = temp_r0_3 - 1;
            } else {
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 0x12U, 1U);
            }
            /* Duplicate return node #35. Try simplifying control flow for better match */
            return 1;
        case 18:
        case 3:
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                return 0;
            }
            /* Duplicate return node #35. Try simplifying control flow for better match */
            return 1;
    }
}

static s32 BtlBoss03_01_UG_Init(TaskPool* pool, Task* task, void* args) {
    s32   var_r6;
    void* temp_r4;

    temp_r4 = task->data;

    func_ov003_020cb744(0);
    func_ov003_020cb7a4(0);
    MI_CpuSet(temp_r4, 0, 0x228);
    if (((Boss03*)args)->unk4 == 0) {
        if (gBattle->state == BATTLE_STATE_SETUP) {
            BtlBoss03_KindanMgr_CreateTask();
            func_ov017_0213df24(0);
        }
        func_ov017_0213e17c(0x11, 0);
        func_ov017_0213e17c(0x12, 0);
        func_ov017_0213e088(0, 0);
        func_ov017_0213e088(0xE, 0);
        func_ov017_0213e088(0xF, 0);
        func_ov017_0213e088(0x10, 0);
    }
    BtlEnmMgr_InitActor((BattleEnemyActor*)temp_r4, args);
    BtlEnmAi_LoadMainSprite((BattleEnemyActor*)temp_r4);
    BtlEnmAi_FacePlayer((BattleEnemyActor*)temp_r4);
    ((Boss03*)temp_r4)->unk188 = (void*)(temp_r4 + 0x1E8);
    var_r6                     = 0;
    ((Boss03*)temp_r4)->unk20C = 0;
    ((Boss03*)temp_r4)->unk54  = (s32)(((Boss03*)temp_r4)->unk54 | 0x40000000);
    do {
        func_ov017_02135e08(temp_r4, var_r6);
        var_r6 += 1;
    } while (var_r6 < 3);
    ((Boss03*)temp_r4)->unk1CC = 1;
    ((Boss03*)temp_r4)->unk224 = (u16)(((Boss03*)temp_r4)->unk224 & ~1);
    ((Boss03*)temp_r4)->unk224 = (u16)(((Boss03*)temp_r4)->unk224 & ~2);
    if (((Boss03*)args)->unk4 == 0) {
        func_ov017_02135868(temp_r4);
    } else {
        func_ov017_02135a38(temp_r4);
    }
    return 1;
}

static void func_ov017_02135868(void* arg0) {
    void* temp_r0;
    void* temp_r4;

    temp_r4                = func_ov003_020cb42c(0, 0x2B, 0);
    temp_r0                = func_ov003_020cb42c(0, 0x2D, 0);
    ((Boss03*)arg0)->unk54 = (s32)(((Boss03*)arg0)->unk54 | 0x20);
    if (gBattle->state == BATTLE_STATE_SETUP) {
        Input_PollState(&InputStatus);
        if (!(InputStatus.buttonState.currButtons & INPUT_BUTTON_A)) {
            func_ov017_02133524(arg0, func_ov017_02133624);
            ((Boss03*)arg0)->unk224 = (u16)(((Boss03*)arg0)->unk224 | 2);
            return;
        }
        ((Boss03*)arg0)->unk18C = (u16)(((Boss03*)arg0)->unk18C | 1);
        ((Boss03*)arg0)->unk54  = (s32)(((Boss03*)arg0)->unk54 | 0x10);
        BtlCollision_SetDisabled(arg0 + 0x144, 1);
        func_ov017_02133524(arg0, func_ov017_0213368c);
        BtlSprite_Release(arg0 + 0x84);
        return;
    }
    if (temp_r4 != NULL) {
        ((Boss03*)arg0)->unk18C = (u16)(((Boss03*)arg0)->unk18C | 1);
        ((Boss03*)arg0)->unk54  = (s32)(((Boss03*)arg0)->unk54 | 0x10);
        BtlCollision_SetDisabled(arg0 + 0x144, 1);
        func_ov017_02133524(arg0, func_ov017_0213368c);
        BtlSprite_Release(arg0 + 0x84);
        return;
    }
    ((Boss03*)arg0)->unk6C = (s16)((Boss03*)temp_r0)->unk6C;
    if (func_ov003_020cb648(arg0, 0x46) != 0) {
        func_ov017_0213f20c(1);
    } else {
        func_ov017_0213f20c(0);
    }
    if (!(((Boss03*)temp_r0)->unk18C & 1)) {
        ((Boss03*)arg0)->unk28 = (s32)((Boss03*)temp_r0)->unk28;
        ((Boss03*)arg0)->unk2C = (s32)((Boss03*)temp_r0)->unk2C;
        ((Boss03*)arg0)->unk30 = (s32)((Boss03*)temp_r0)->unk30;
        func_ov017_02133524(arg0, func_ov017_02135190);
        return;
    }
    ((Boss03*)arg0)->unk18C = (u16)(((Boss03*)arg0)->unk18C | 1);
    ((Boss03*)arg0)->unk54  = (s32)(((Boss03*)arg0)->unk54 | 0x10);
    BtlCollision_SetDisabled(arg0 + 0x144, 1);
    func_ov017_02133524(arg0, func_ov017_0213368c);
    BtlSprite_Release(arg0 + 0x84);
}

static void func_ov017_02135a38(void* arg0) {
    func_ov017_02133524(arg0, func_ov017_02133624);
    ((Boss03*)arg0)->unk224 = (u16)(((Boss03*)arg0)->unk224 | 2);
}

static s32 BtlBoss03_01_UG_Update(TaskPool* pool, Task* task, void* args) {
    void (*temp_r1_2)(void*);
    s16   temp_r1;
    s32   temp_r0;
    s32   temp_r0_2;
    s32   var_r6;
    void* temp_r4;
    void* temp_r5;

    temp_r4                                       = task->data;
    temp_r5                                       = temp_r4 + 0x1E8;
    ((Boss03*)((Boss03*)temp_r4)->unk184)->unk188 = temp_r5;
    if (BtlEnmMgr_IsPausedForSpecial(temp_r4) != 0) {
        if (((Boss03*)temp_r4)->unk20 == 6) {
            BtlActor_PopPendingCommand(temp_r4);
        }
        return 1;
    }
    temp_r1 = ((Boss03*)temp_r4)->unk210 - ((Boss03*)temp_r4)->unk6C;
    if ((s32)temp_r1 > 0) {
        ((Boss03*)temp_r4)->unk1E8 = (s16)(((Boss03*)temp_r4)->unk1E8 + temp_r1);
    }
    if ((((Boss03*)temp_r4)->unk80 == 1) && (((u32)(((Boss03*)temp_r4)->unk224 << 0x1F) >> 0x1F) == 0) &&
        (func_ov003_020cb648((BattleEnemyActor*)temp_r4, 0xA) != 0))
    {
        ((Boss03*)temp_r4)->unk224 = (u16)((((Boss03*)temp_r4)->unk224 & ~1) | 1);
        BtlSe_PlayPanned(SEIDX_MINAMI_BTL_PNC01, BtlStage_ToScreenX(0, ((Boss03*)temp_r4)->unk28));
    }
    temp_r0 = BtlActor_PopPendingCommand(temp_r4);
    switch (temp_r0) { /* irregular */
        case ACTOR_CMD_KNOCKDOWN:
            if (((u32)(((Boss03*)temp_r4)->unk224 << 0x1E) >> 0x1F) != 1) {
                ((Boss03*)temp_r4)->unk38 = 0;
            } else {
                ((Boss03*)temp_r5)->unk18 = 0;
                BtlCollision_SetDisabled(&((BattleEnemyActor*)temp_r4)->collider, 0);
                func_ov017_02133524(temp_r4, func_ov017_021352ec);
            }
            break;
        case ACTOR_CMD_DEFEAT:
            if (((Boss03*)temp_r4)->unk80 != 0) {
                BtlCollision_SetDisabled(&((BattleEnemyActor*)temp_r4)->collider, 1);
                func_ov017_02133524(temp_r4, func_ov017_021352a0);
            }
            break;
        case ACTOR_CMD_FEAT:
            temp_r0_2                 = ((Boss03*)temp_r4)->unk54 | 1;
            ((Boss03*)temp_r4)->unk54 = temp_r0_2;
            if (temp_r0_2 == 0) {
                func_ov017_02133524(temp_r4, func_ov017_021353c4);
            }
            break;
    }
    if ((gBattle->state == BATTLE_STATE_FIGHT) && (BtlEnmMgr_IsPausedForSpecial(temp_r4) == 0)) {
        var_r6 = 0;
        do {
            func_ov017_02135e7c(temp_r4, var_r6);
            var_r6 += 1;
        } while (var_r6 < 3);
        ((Boss03*)temp_r5)->unk14 = (s16)(((Boss03*)temp_r5)->unk14 - 1);
        if ((s32)((Boss03*)temp_r5)->unk14 < 0) {
            ((Boss03*)temp_r5)->unk14 = 0;
        }
    }
    if ((gBattle->state == BATTLE_STATE_FIGHT) && (((Boss03*)temp_r4)->unk80 != 0) && !(((Boss03*)temp_r4)->unk54 & 4) &&
        (func_ov017_02135eb0(temp_r4, 2) != 0))
    {
        func_ov017_02135e08(temp_r4, 2);
        func_ov003_020cb5b0(temp_r4, 0x21, 1);
    }
    temp_r1_2 = ((Boss03*)temp_r4)->unk1C8;
    if (temp_r1_2 != NULL) {
        temp_r1_2(temp_r4);
    }
    BtlEnmAi_UpdateMain((BattleEnemyActor*)temp_r4);
    ((Boss03*)temp_r4)->unk210 = (s16)((Boss03*)temp_r4)->unk6C;
    return ((Boss03*)temp_r4)->unk1CC;
}

static s32 BtlBoss03_01_UG_Render(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_Render(((Boss03*)task->data)->unk18);
    return 1;
}

static s32 BtlBoss03_01_UG_Destroy(TaskPool* pool, Task* task, void* args) {
    void* temp_r4;

    temp_r4 = ((Boss03*)task->data)->unk18;
    BtlEnmAi_ReleaseMain(temp_r4);
    if ((((Boss03*)temp_r4)->unk80 == 0) && (((Boss03*)temp_r4)->unk208 == 0)) {
        func_ov017_0213e074();
    }
    return 1;
}

static s32 BtlBoss03_01_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages data_ov017_021426d0 = {
        .initialize = BtlBoss03_01_UG_Init,
        .update     = BtlBoss03_01_UG_Update,
        .render     = BtlBoss03_01_UG_Render,
        .cleanup    = BtlBoss03_01_UG_Destroy,
    };
    return data_ov017_021426d0.iter[stage](pool, task, args);
}

static void func_ov017_02135d60(void* arg0) {
    ((Boss03*)arg0)->unk28 = (s32)(RNG_Next((func_ov003_020cb744(0) >> 0xC) + 1) << 0xC);
    ((Boss03*)arg0)->unk2C = (s32)(RNG_Next((func_ov003_020cb7a4(0) >> 0xC) + 1) << 0xC);
    ((Boss03*)arg0)->unk30 = 0;
}

static s16 func_ov017_02135dac(void* arg0, s32 arg1) {
    return func_ov003_020cb910(arg0 + 0x1DC, arg0 + 0x1E0, arg0 + 0x1E4, ((Boss03*)arg0)->unk28, ((Boss03*)arg0)->unk2C,
                               ((Boss03*)arg0)->unk30, ((Boss03*)arg0)->unk1D0, ((Boss03*)arg0)->unk1D4,
                               ((Boss03*)arg0)->unk1D8, arg1);
}

static void func_ov017_02135e08(void* arg0, s32 arg1) {
    s16 temp_r7;
    s32 temp_r4;
    s32 var_r1;

    if (((Boss03*)arg0)->unk80 != 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    temp_r4 = var_r1 * 0xC;
    temp_r7 = *((arg1 * 4) + (&data_ov017_021426e2 + temp_r4));
    ((Boss03*)(arg0 + (arg1 * 2)))->unk212 =
        (s16)(*((arg1 * 4) + (&data_ov017_021426e0 + temp_r4)) + ((0 - temp_r7) + RNG_Next((temp_r7 * 2) + 1)));
}

static void func_ov017_02135e7c(void* arg0, s32 arg1) {
    s16*  temp_ip;
    void* temp_r0;

    temp_ip       = arg0 + 0x212;
    temp_r0       = arg0 + (arg1 * 2);
    temp_ip[arg1] = temp_ip[arg1] - 1;
    if ((s32)((Boss03*)temp_r0)->unk212 < 0) {
        ((Boss03*)temp_r0)->unk212 = 0;
    }
}

static s32 func_ov017_02135eb0(void* arg0, s32 arg1) {
    if (((Boss03*)(arg0 + (arg1 * 2)))->unk212 == 0) {
        return 1;
    }
    return 0;
}

static s16 func_ov017_02135ecc(void* arg0, s32 arg1) {
    return ((Boss03*)(arg0 + (arg1 * 2)))->unk212;
}

static void func_ov017_02135edc(void* arg0, s32 arg1, s16 arg2) {
    ((Boss03*)(arg0 + (arg1 * 2)))->unk212 = arg2;
}

static void func_ov017_02135eec(void* arg0, void (*arg1)(void*)) {
    BtlEnmAi_ResetState(arg0);
    ((Boss03*)arg0)->unk1C8 = arg1;
    ((Boss03*)arg0)->unk1C4 = 0;
    ((Boss03*)arg0)->unk1C0 = 0;
}

static void func_ov017_02135f14(void* arg0) {
    func_ov017_02135eec(arg0, func_ov017_021361ac);
    ((Boss03*)arg0)->unk202 = (s16)(((Boss03*)arg0)->unk202 + 1);
    if ((s32)((Boss03*)arg0)->unk202 < 3) {
        return;
    }
    ((Boss03*)arg0)->unk202 = 0;
    func_ov017_02137848(arg0, 0);
}

static void func_ov017_02135f58(void* arg0) {
    s16 temp_r1;
    u32 temp_r0;

    temp_r1 = ((Boss03*)arg0)->unk1F6;
    if (temp_r1 == 3) {
        ((Boss03*)arg0)->unk1F6 = 0;
        func_ov017_02135eec(arg0, func_ov017_021364b8);
        return;
    }
    ((Boss03*)arg0)->unk1F6 = (s16)(temp_r1 + 1);
    temp_r0                 = RNG_Next(0x64);
    if ((s32)((Boss03*)arg0)->unk30 < 0) {
        if ((s32)temp_r0 < 0x32) {
            func_ov017_02135eec(arg0, func_ov017_021362b0);
        } else {
            func_ov017_02135eec(arg0, func_ov017_02136d90);
        }
    } else if ((s32)temp_r0 < 0x1E) {
        func_ov017_02135eec(arg0, func_ov017_021362b0);
    } else if ((s32)temp_r0 < 0x32) {
        func_ov017_02135eec(arg0, func_ov017_021363c4);
    } else {
        func_ov017_02135eec(arg0, func_ov017_02136d90);
    }
    ((Boss03*)arg0)->unk202 = 0;
}

static void func_ov017_02136024(void* arg0) {
    if (((Boss03*)arg0)->unk1C0 == 0) {
        gBattle->goal           = BATTLE_GOAL_SCRIPTED;
        ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
    }
    if (BtlEnmAi_UpdateEntrance(arg0) != 0) {
        return;
    }
    func_ov017_02135eec(arg0, func_ov017_021360ac);
}

static void func_ov017_02136084(void* arg0) {
    if (((Boss03*)((Boss03*)arg0)->unk188)->unk4 == 0) {
        return;
    }
    ((Boss03*)arg0)->unk1CC = 0;
    ((Boss03*)arg0)->unk54  = (s32)(((Boss03*)arg0)->unk54 | 4);
}

static void func_ov017_021360ac(void* arg0) {
    s16 temp_r1;
    s16 temp_r2;
    s32 temp_r0;

    BtlEnmAi_FacePartner(arg0);
    if (((s32)func_ov017_02130630(0) == 0) ||
        (temp_r1 = ((Boss03*)arg0)->unk6E, temp_r0 = ((Boss03*)arg0)->unk6C * 0x64, ((s32)(temp_r0 / temp_r1) < 0x1E)))
    {
        ((Boss03*)arg0)->unk1F8 = (u8)(((Boss03*)arg0)->unk1F8 & ~2);
        func_ov017_02135eec(arg0, func_ov017_02136fa0);
        func_ov017_0213e3b8();
        return;
    }
    if (((Boss03*)arg0)->unk1C0 == 0) {
        ((Boss03*)arg0)->unk1C2 = BtlEnmAi_RollIdleTime(arg0);
        ((Boss03*)arg0)->unk54  = (s32)(((Boss03*)arg0)->unk54 & ~0x40000000);
    }
    func_ov017_02137228(arg0, ((Boss03*)arg0)->unk1C0);
    temp_r2 = ((Boss03*)arg0)->unk1C0;
    if ((s32)temp_r2 >= (s32)((Boss03*)arg0)->unk1C2) {
        if (BtlEnmAi_RollAttack(arg0) != 0) {
            func_ov017_02135f58(arg0);
            return;
        }
        if (func_ov017_0213789c(arg0, 0) != 0) {
            func_ov017_02135f14(arg0);
            return;
        }
        ((Boss03*)arg0)->unk1C0 = 1;
        return;
    }
    ((Boss03*)arg0)->unk1C0 = (s16)(temp_r2 + 1);
}

static void func_ov017_021361ac(void* arg0) {
    s16 temp_r2;
    s32 var_r0;

    temp_r2 = ((Boss03*)arg0)->unk1C4;
    switch (temp_r2) {
        default:
            return;
        case 0:
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 1;
            ((Boss03*)arg0)->unk54  = (s32)(((Boss03*)arg0)->unk54 | 0x40000000);
            return;
        case 1:
            if (func_ov017_0213731c(arg0, ((Boss03*)arg0)->unk1C0) == 0) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 2;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 2:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                func_ov017_021302f0(arg0);
                if (func_ov017_021378e4() != 0) {
                    var_r0 = 0;
                } else {
                    var_r0 = -0x40000;
                }
                ((Boss03*)arg0)->unk30 = var_r0;
                BtlEnmAi_FacePartner(arg0);
            }
            if (func_ov017_021373d8(arg0, ((Boss03*)arg0)->unk1C0) == 0) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 3;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 3:
            func_ov017_02135eec(arg0, func_ov017_021360ac);
            return;
    }
}

static void func_ov017_021362b0(void* arg0) {
    s16 temp_r0;
    s16 temp_r2;

    temp_r2 = ((Boss03*)arg0)->unk1C4;
    switch (temp_r2) { /* irregular */
        case 0:
            temp_r0 = ((Boss03*)arg0)->unk1C0;
            if (temp_r0 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r0 + 1);
                if ((func_ov017_021378e4() != 0) && (((Boss03*)arg0)->unk30 != 0)) {
                    /* Duplicate return node #11. Try simplifying control flow for better match */
                    func_ov017_02135eec(arg0, func_ov017_021361ac);
                    return;
                }
                if ((func_ov017_021378e4() == 0) && (((Boss03*)arg0)->unk30 == 0)) {
                    func_ov017_02135eec(arg0, func_ov017_021361ac);
                    return;
                }
                ((Boss03*)arg0)->unk54 = (s32)(((Boss03*)arg0)->unk54 & ~0x40000000);
                goto block_13;
            }
        block_13:
            if (BtlEnmAi_UpdateFlash(arg0) != 0) {
                return;
            }
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 1;
            return;
        case 1:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                BtlEnmAi_FacePartner(arg0);
                BtlSe_PlayPanned(SEIDX_MINAMI_N_BTL_ATCS02, BtlStage_ToScreenX(1, ((Boss03*)arg0)->unk28));
            }
            if (func_ov017_02137494(arg0, ((Boss03*)arg0)->unk1C0) == 0) {
                func_ov017_02135eec(arg0, func_ov017_021360ac);
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
    }
}

static void func_ov017_021363c4(void* arg0) {
    s16 temp_r0;
    s16 temp_r2;

    temp_r2 = ((Boss03*)arg0)->unk1C4;
    switch (temp_r2) { /* irregular */
        case 0:
            temp_r0 = ((Boss03*)arg0)->unk1C0;
            if (temp_r0 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r0 + 1);
                ((Boss03*)arg0)->unk54  = (s32)(((Boss03*)arg0)->unk54 & ~0x40000000);
            }
            if (BtlEnmAi_UpdateFlash(arg0) != 0) {
                return;
            }
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 1;
            return;
        case 1:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                BtlEnmAi_FacePartner(arg0);
                BtlSe_PlayPanned(SEIDX_MINAMI_N_BTL_ATCS03, BtlStage_ToScreenX(1, ((Boss03*)arg0)->unk28));
                BtlSe_PlayPanned(SEIDX_SE_B006_KINNKYORI_KOUGEKI_L, BtlStage_ToScreenX(1, ((Boss03*)arg0)->unk28));
            }
            if (func_ov017_02137600(arg0, ((Boss03*)arg0)->unk1C0) == 0) {
                func_ov017_02135eec(arg0, func_ov017_021360ac);
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
    }
}

static void func_ov017_021364b8(void* arg0) {
    s16   spA;
    s16   sp8;
    s32   var_r1;
    s16   temp_r0;
    s16   temp_r0_11;
    s16   temp_r0_14;
    s16   temp_r0_2;
    s16   temp_r0_3;
    s16   temp_r0_4;
    s16   temp_r0_5;
    s16   temp_r0_7;
    s16   temp_r1;
    s32   temp_r0_10;
    s32   temp_r0_12;
    s32   temp_r0_13;
    s32   temp_r0_15;
    s32   temp_r0_6;
    s32   temp_r0_8;
    s32   temp_r0_9;
    s32   var_r0;
    s32   var_r0_2;
    s32   var_r0_3;
    s32   var_r0_4;
    s32   var_r0_5;
    s32   var_r0_6;
    s32   var_r0_7;
    void* temp_r4;

    temp_r1 = ((Boss03*)arg0)->unk1C4;
    temp_r4 = gBattle->partner;
    switch (temp_r1) {
        default:
            return;
        case 0:
            temp_r0 = ((Boss03*)arg0)->unk1C0;
            if (temp_r0 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r0 + 1);
                ((Boss03*)arg0)->unk1F8 = (u8)(((Boss03*)arg0)->unk1F8 & ~2);
            }
            if (BtlEnmAi_UpdateFlash(arg0) != 0) {
                return;
            }
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 1;
            ((Boss03*)arg0)->unk54  = (s32)(((Boss03*)arg0)->unk54 | 0x40000000);
            return;
        case 1:
            temp_r0_2 = ((Boss03*)arg0)->unk1C0;
            if (temp_r0_2 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r0_2 + 1);
                BtlSprite_Release(arg0 + 0x84);
                func_ov017_02140a8c(1, arg0 + 0x84, 8, 0);
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 3U, 0U);
                ((Boss03*)arg0)->unk1FC = BtlBoss03_EffSign_CreateTask(arg0);
                BtlSe_PlayPanned(SEIDX_MINAMI_N_BTL_FB06, BtlStage_ToScreenX(1, ((Boss03*)arg0)->unk28));
            }
            if (EasyTask_ValidateTaskId(&gBattle->subPool, arg0 + 0x1FC) != 0) {
                return;
            }
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 2;
            return;
        case 2:
            temp_r0_3 = ((Boss03*)arg0)->unk1C0;
            if (temp_r0_3 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r0_3 + 1);
                BtlSprite_Release(arg0 + 0x84);
                func_ov017_02140a8c(1, arg0 + 0x84, 9, 0);
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 2U, 1U);
                ((Boss03*)arg0)->unk1E8 = (s32)((Boss03*)arg0)->unk28;
                ((Boss03*)arg0)->unk1EC = (s32)((Boss03*)arg0)->unk2C;
                ((Boss03*)arg0)->unk1F0 = (s32)((Boss03*)arg0)->unk30;
                if (((Boss03*)arg0)->unk24 == 0) {
                    ((Boss03*)arg0)->unk1DC = -0x8000;
                } else {
                    ((Boss03*)arg0)->unk1DC = 0x8000;
                }
            }
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) == 0) {
                return;
            }
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 3;
            return;
        case 3:
            temp_r0_4 = ((Boss03*)arg0)->unk1C0;
            if (temp_r0_4 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r0_4 + 1);
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 3U, 0U);
                BtlBoss03_EffPosture_CreateTask(arg0);
            }
            ((Boss03*)arg0)->unk28 = (s32)(((Boss03*)arg0)->unk28 + ((Boss03*)arg0)->unk1DC);
            if (func_ov017_021377d4(arg0) != 0) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 4;
                return;
            }
            BtlStage_WorldToScreen(1, &spA, &sp8, ((Boss03*)arg0)->unk28, ((Boss03*)arg0)->unk2C, ((Boss03*)arg0)->unk30);
            if (func_ov003_020cc7c0(spA, sp8, 0x40) != 0) {
                return;
            }
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 0xC;
            return;
        case 4:
            temp_r0_5 = ((Boss03*)arg0)->unk1C0;
            if (temp_r0_5 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r0_5 + 1);
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 4U, 1U);
                BtlSe_PlayPanned(SEIDX_SE_B006_TUKAMIKOUGEKI_01, BtlStage_ToScreenX(1, ((Boss03*)arg0)->unk28));
            }
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 5;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 5:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 5U, 1U);
                BtlBoss03_EffCatch_CreateTask(arg0);
            }
            if ((((u32)(((Boss03*)arg0)->unk1F8 << 0x1F) >> 0x1F) == 0) && (func_ov003_020cc354(temp_r4) == 0) &&
                (func_ov017_021377d4(arg0) != 0))
            {
                ((Boss03*)arg0)->unk1F8 = (u8)((((Boss03*)arg0)->unk1F8 & ~1) | 1);
                func_ov003_020cc784(temp_r4, 0);
                ((Boss03*)temp_r4)->unk38 = 0;
                BtlActor_SetPendingCommand(temp_r4, ACTOR_CMD_KNOCKDOWN);
                ((Boss03*)temp_r4)->unk54 = (s32)(((Boss03*)temp_r4)->unk54 | 0x20000);
                gBattle->flags            = (s32)(gBattle->flags | BATTLE_FLAG_NO_LEVEL_UP);
                ((Boss03*)temp_r4)->unk10 = 0x12C;
                if (((Boss03*)arg0)->unk24 == 0) {
                    ((Boss03*)temp_r4)->unk24 = 1;
                } else {
                    ((Boss03*)temp_r4)->unk24 = 0;
                }
            }
            if (((u32)(((Boss03*)arg0)->unk1F8 << 0x1F) >> 0x1F) != 0) {
                temp_r0_6 = ((Boss03*)arg0)->unk28;
                if (((Boss03*)arg0)->unk24 == 0) {
                    var_r0 = temp_r0_6 - 0x48000;
                } else {
                    var_r0 = temp_r0_6 + 0x48000;
                }
                ((Boss03*)temp_r4)->unk28 = var_r0;
                ((Boss03*)temp_r4)->unk2C = (s32)((Boss03*)arg0)->unk2C;
                ((Boss03*)temp_r4)->unk30 = (s32)(((Boss03*)arg0)->unk30 - 0x20000);
            }
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 6;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 6:
            temp_r0_7 = ((Boss03*)arg0)->unk1C0;
            if (temp_r0_7 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r0_7 + 1);
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 6U, 1U);
                if (((u32)(((Boss03*)arg0)->unk1F8 << 0x1F) >> 0x1F) != 0) {
                    temp_r0_8 = ((Boss03*)arg0)->unk28;
                    if (((Boss03*)arg0)->unk24 == 0) {
                        var_r0_2 = temp_r0_8 - 0x18000;
                    } else {
                        var_r0_2 = temp_r0_8 + 0x18000;
                    }
                    ((Boss03*)temp_r4)->unk28 = var_r0_2;
                    ((Boss03*)temp_r4)->unk2C = (s32)((Boss03*)arg0)->unk2C;
                    ((Boss03*)temp_r4)->unk30 = (s32)(((Boss03*)arg0)->unk30 - 0x70000);
                }
            }
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) == 0) {
                return;
            }
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 7;
            return;
        case 7:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 7U, 1U);
                if (((u32)(((Boss03*)arg0)->unk1F8 << 0x1F) >> 0x1F) != 0) {
                    temp_r0_9 = ((Boss03*)arg0)->unk28;
                    if (((Boss03*)arg0)->unk24 == 0) {
                        var_r0_3 = temp_r0_9 - 0x18000;
                    } else {
                        var_r0_3 = temp_r0_9 + 0x18000;
                    }
                    ((Boss03*)temp_r4)->unk28 = var_r0_3;
                    ((Boss03*)temp_r4)->unk2C = (s32)((Boss03*)arg0)->unk2C;
                    ((Boss03*)temp_r4)->unk30 = (s32)(((Boss03*)arg0)->unk30 - 0x70000);
                }
            }
            if ((((u32)(((Boss03*)arg0)->unk1F8 << 0x1F) >> 0x1F) != 0) && (((Boss03*)arg0)->unk1C0 == 0xC)) {
                temp_r0_10 = ((Boss03*)arg0)->unk28;
                if (((Boss03*)arg0)->unk24 == 0) {
                    var_r0_4 = temp_r0_10 - 0x48000;
                } else {
                    var_r0_4 = temp_r0_10 + 0x48000;
                }
                ((Boss03*)temp_r4)->unk28 = var_r0_4;
                ((Boss03*)temp_r4)->unk2C = (s32)((Boss03*)arg0)->unk2C;
                ((Boss03*)temp_r4)->unk30 = (s32)(((Boss03*)arg0)->unk30 - 0x50000);
            }
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 8;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 8:
            temp_r0_11 = ((Boss03*)arg0)->unk1C0;
            if (temp_r0_11 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r0_11 + 1);
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 8U, 1U);
            }
            if (((u32)(((Boss03*)arg0)->unk1F8 << 0x1F) >> 0x1F) != 0) {
                temp_r0_12 = ((Boss03*)arg0)->unk28;
                if (((Boss03*)arg0)->unk24 == 0) {
                    var_r0_5 = temp_r0_12 - 0x48000;
                } else {
                    var_r0_5 = temp_r0_12 + 0x48000;
                }
                ((Boss03*)temp_r4)->unk28 = var_r0_5;
                ((Boss03*)temp_r4)->unk2C = (s32)((Boss03*)arg0)->unk2C;
                ((Boss03*)temp_r4)->unk30 = (s32)(((Boss03*)arg0)->unk30 - 0x20000);
                ((Boss03*)temp_r4)->unk38 = 0x20000;
                ((Boss03*)arg0)->unk1F8   = (u8)(((Boss03*)arg0)->unk1F8 & ~1);
                func_ov003_020cc784(temp_r4, 1);
                ((Boss03*)temp_r4)->unk10 = 0;
                func_ov003_020cc784(temp_r4, 1);
                func_ov017_0213e3a4();
                BtlBoss03_FailPly_CreateTask(arg0, temp_r4);
            }
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) == 0) {
                return;
            }
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 9;
            return;
        case 9:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 9U, 1U);
                func_ov017_0213778c(arg0, func_ov003_020cb764(1), ((Boss03*)arg0)->unk2C, ((Boss03*)arg0)->unk30);
                temp_r0_13 = ((Boss03*)arg0)->unk1D0;
                if (((Boss03*)arg0)->unk24 == 0) {
                    var_r0_6 = temp_r0_13 + 0x50000;
                } else {
                    var_r0_6 = temp_r0_13 - 0x50000;
                }
                ((Boss03*)arg0)->unk1D0 = var_r0_6;
                ((Boss03*)arg0)->unk1C2 = func_ov017_02137730(arg0, 0x4000);
            }
            ((Boss03*)arg0)->unk28 = (s32)(((Boss03*)arg0)->unk28 + ((Boss03*)arg0)->unk1DC);
            ((Boss03*)arg0)->unk2C = (s32)(((Boss03*)arg0)->unk2C + ((Boss03*)arg0)->unk1E0);
            ((Boss03*)arg0)->unk30 = (s32)(((Boss03*)arg0)->unk30 + ((Boss03*)arg0)->unk1E4);
            if (((s32)((Boss03*)arg0)->unk1C0 >= (s32)((Boss03*)arg0)->unk1C2) || (func_ov003_020cc300(arg0, 1) == 0)) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 0xA;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 10:
            temp_r0_14 = ((Boss03*)arg0)->unk1C0;
            if (temp_r0_14 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r0_14 + 1);
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 0xAU, 1U);
            }
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) == 0) {
                return;
            }
            func_ov017_02135eec(arg0, func_ov017_021360ac);
            ((Boss03*)arg0)->unk1F8 = (u8)(((Boss03*)arg0)->unk1F8 | 2);
            return;
        case 12:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                func_ov017_0213778c(arg0, func_ov003_020cb764(1), ((Boss03*)arg0)->unk1EC, ((Boss03*)arg0)->unk1F0);
                temp_r0_15 = ((Boss03*)arg0)->unk1D0;
                if ((s32)((Boss03*)arg0)->unk1E8 < temp_r0_15) {
                    var_r0_7 = temp_r0_15 + 0x50000;
                } else {
                    var_r0_7 = temp_r0_15 - 0x50000;
                }
                ((Boss03*)arg0)->unk1D0 = var_r0_7;
                if ((s32)((Boss03*)arg0)->unk1D0 > (s32)((Boss03*)arg0)->unk28) {
                    var_r1 = 1;
                } else {
                    var_r1 = 0;
                }
                BtlEnmAi_SetFacing(arg0, var_r1);
            }
            if (func_ov017_0213727c(arg0, 0, ((Boss03*)arg0)->unk1C0) == 0) {
                func_ov017_02135eec(arg0, func_ov017_021360ac);
                ((Boss03*)arg0)->unk1F8 = (u8)(((Boss03*)arg0)->unk1F8 | 2);
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
    }
}

static void func_ov017_02136d90(void* arg0) {
    s16   temp_r0;
    s16   temp_r2;
    s32   temp_r6;
    s32   var_r0;
    s32   var_r1;
    s32   var_r4;
    void* temp_r4;

    temp_r2 = ((Boss03*)arg0)->unk1C4;
    temp_r4 = func_ov003_020cc750(1);
    switch (temp_r2) {
        default:
            return;
        case 0:
            temp_r0 = ((Boss03*)arg0)->unk1C0;
            if (temp_r0 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r0 + 1);
                ((Boss03*)arg0)->unk54  = (s32)(((Boss03*)arg0)->unk54 & ~0x40000000);
            }
            if (BtlEnmAi_UpdateFlash(arg0) != 0) {
                return;
            }
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 2;
            return;
        case 1:
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 2;
            return;
        case 2:
            if (func_ov017_0213731c(arg0, ((Boss03*)arg0)->unk1C0) == 0) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 3;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 3:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                temp_r6 = ((Boss03*)temp_r4)->unk28;
                var_r1  = 0x50000;
                if (RNG_Next(0x64) < 0x32U) {
                    var_r1 = -0x50000;
                }
                ((Boss03*)arg0)->unk28 = (s32)(temp_r6 + var_r1);
                ((Boss03*)arg0)->unk2C = (s32)((Boss03*)temp_r4)->unk2C;
                if (((Boss03*)temp_r4)->unk30 == 0) {
                    var_r0 = 0;
                } else {
                    var_r0 = -0x40000;
                }
                ((Boss03*)arg0)->unk30 = var_r0;
                if (((var_r1 < 0) && (((Boss03*)temp_r4)->unk24 == 0)) || ((var_r1 > 0) && (((Boss03*)temp_r4)->unk24 == 1))) {
                    var_r4 = 0x506;
                } else {
                    var_r4 = 0x507;
                }
                BtlSe_PlayPanned(var_r4, BtlStage_ToScreenX(1, ((Boss03*)arg0)->unk28));
                BtlEnmAi_FacePartner(arg0);
            }
            if (func_ov017_021373d8(arg0, ((Boss03*)arg0)->unk1C0) == 0) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 4;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 4:
            if (func_ov017_02137494(arg0, ((Boss03*)arg0)->unk1C0) == 0) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 5;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 5:
            func_ov017_02135eec(arg0, func_ov017_021360ac);
            return;
    }
}

static void func_ov017_02136fa0(void* arg0) {
    SubroutineArgs subroutine_arg0;
    void*          temp_r4;

    temp_r4                = ((Boss03*)arg0)->unk188;
    ((Boss03*)arg0)->unk54 = (s32)(((Boss03*)arg0)->unk54 | 0x40000010);
    EasyFade_FadeBothDisplays(2, 0x10, 0x1000);
    subroutine_arg0.unk0 = (s32)arg0;
    subroutine_arg0.unk4 = 0;
    subroutine_arg0.unk8 = 0;
    subroutine_arg0.unkC = 1;
    BtlBoss03_SeqEntry_CreateTask(&subroutine_arg0);
    ((Boss03*)arg0)->unk1CC  = 0;
    ((Boss03*)temp_r4)->unk8 = 1;
    ((Boss03*)temp_r4)->unk4 = 1;
    ((Boss03*)arg0)->unk54   = (s32)(((Boss03*)arg0)->unk54 | 4);
    BtlSe_Play(SEIDX_SE_B005_LION_NINGEN_HENSHIN);
}

static void func_ov017_02137020(void* arg0) {
    s16 temp_r1;

    temp_r1 = ((Boss03*)arg0)->unk1C4;
    switch (temp_r1) { /* irregular */
        case 0:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                BtlSprite_Release(arg0 + 0x84);
                func_ov017_02140a8c(1, arg0 + 0x84, 0xB, 0);
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 2U, 1U);
                ((Boss03*)arg0)->unk54 = (s32)(((Boss03*)arg0)->unk54 | 0x40000000);
            }
            EasyFade_FadeBothDisplays(0, 0, 0x1000);
            if (((s32)((Boss03*)arg0)->unk1C0 > 0) && (EasyFade_IsFading() == 0)) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 1;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 1:
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) == 0) {
                return;
            }
            ((Boss03*)arg0)->unk1F8 = (u8)(((Boss03*)arg0)->unk1F8 | 2);
            func_ov017_02135eec(arg0, func_ov017_021360ac);
            return;
    }
}

static void func_ov017_02137110(void* arg0) {
    s16   temp_r1;
    u32   var_r1;
    u8    temp_r0;
    void* temp_r3;
    void* temp_r3_2;

    temp_r1 = ((Boss03*)arg0)->unk1C0;
    if (temp_r1 == 0) {
        ((Boss03*)arg0)->unk1C0 = (s16)(temp_r1 + 1);
        temp_r0                 = ((Boss03*)arg0)->unk1F8;
        var_r1                  = (u32)(temp_r0 << 0x1F) >> 0x1F;
        if (var_r1 != 0) {
            ((Boss03*)arg0)->unk1F8 = (u8)(temp_r0 & ~1);
            func_ov003_020cc784(gBattle->partner, 1);
            temp_r3                     = gBattle->partner;
            ((Boss03*)temp_r3)->unk54   = (s32)(((Boss03*)temp_r3)->unk54 & ~0x20000);
            temp_r3_2                   = gBattle->partner;
            ((Boss03*)temp_r3_2)->unk54 = (s32)(((Boss03*)temp_r3_2)->unk54 & ~0x4000);
            gBattle->flags              = (s32)(gBattle->flags & ~BATTLE_FLAG_NO_LEVEL_UP);
            BtlMgr_AddExp(0);
            gBattle->partner->hit.stunTimer = 0;
            func_ov003_020cc784(gBattle->partner, 1);
        }
        BtlSprite_Release((BattleSprite*)((u8*)arg0 + 0x84));
        func_ov017_02140a8c(1, arg0 + 0x84, 8, 0);
    }
    if (BtlEnmAi_UpdateSpecialWait(arg0, 0, 0) != 0) {
        return;
    }
    func_ov017_02135eec(arg0, func_ov017_021360ac);
}

static s32 func_ov017_02137228(void* arg0, s16 arg1) {
    if (arg1 == -1) {
        return 0;
    }
    if (arg1 == 0) {
        BtlSprite_Release(arg0 + 0x84);
        func_ov017_02140a8c(1, arg0 + 0x84, 8, 0);
        BtlSprite_SetAnimFromTable(arg0 + 0x84, 0U, 0U);
    }
    return 1;
}

static s32 func_ov017_0213727c(void* arg0, s32 arg1, s16 arg2) {
    if (arg2 == 0) {
        BtlSprite_Release(arg0 + 0x84);
        func_ov017_02140a8c(1, arg0 + 0x84, 0xA, 0);
        BtlSprite_SetAnimFromTable(arg0 + 0x84, 0U, 0U);
    }
    func_ov017_02137730(arg0, 0x4000);
    ((Boss03*)arg0)->unk28 = (s32)(((Boss03*)arg0)->unk28 + ((Boss03*)arg0)->unk1DC);
    ((Boss03*)arg0)->unk2C = (s32)(((Boss03*)arg0)->unk2C + ((Boss03*)arg0)->unk1E0);
    ((Boss03*)arg0)->unk30 = (s32)(((Boss03*)arg0)->unk30 + ((Boss03*)arg0)->unk1E4);
    if (func_ov017_0213779c(arg0) >= 0x4000) {
        return 1;
    }
    func_ov017_02137228(arg0, 0);
    return 0;
}

static s32 func_ov017_0213731c(void* arg0, s32 arg1) {
    if (arg1 == 0) {
        ((Boss03*)arg0)->unk54 = (s32)(((Boss03*)arg0)->unk54 | 0x10);
        BtlSprite_Release(arg0 + 0x84);
        func_ov017_02140a8c(1, arg0 + 0x84, 0xB, 0);
        BtlSprite_SetAnimFromTable(arg0 + 0x84, 0, 1);
        if (gBattle->lockOnTarget == arg0) {
            gBattle->lockOnTarget = 0;
        }
        BtlSe_PlayPanned(SEIDX_SE_B006_KUUKANN_TENNI_DISAPPEAR, BtlStage_ToScreenX(1, ((Boss03*)arg0)->unk28));
    }
    if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
        ((Boss03*)arg0)->unk18C = (u16)(((Boss03*)arg0)->unk18C | 1);
        return 0;
    }
    ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
    return 1;
}

static s32 func_ov017_021373d8(void* arg0, s32 arg1) {
    if (arg1 == 0) {
        ((Boss03*)arg0)->unk18C = (u16)(((Boss03*)arg0)->unk18C & ~1);
        BtlSprite_Release(arg0 + 0x84);
        func_ov017_02140a8c(1, arg0 + 0x84, 0xB, 0);
        BtlSprite_SetAnimFromTable(arg0 + 0x84, 1, 1);
        BtlSe_PlayPanned(SEIDX_SE_B006_KUUKANN_TENNI_APPEAR, BtlStage_ToScreenX(1, ((Boss03*)arg0)->unk28));
        ((Boss03*)arg0)->unk1AC = (s32)((Boss03*)arg0)->unk28;
        ((Boss03*)arg0)->unk1B0 = (s32)((Boss03*)arg0)->unk2C;
        ((Boss03*)arg0)->unk1B4 = (s32)((Boss03*)arg0)->unk30;
    }
    if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
        ((Boss03*)arg0)->unk54 = (s32)(((Boss03*)arg0)->unk54 & ~0x10);
        return 0;
    }
    ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
    return 1;
}

static s32 func_ov017_02137494(void* arg0, s32 arg1) {
    f32 var_r0;
    s16 temp_r0;
    s32 temp_r0_3;
    s32 var_r4;
    u8  temp_r0_2;

    if (arg1 == 0) {
        BtlSprite_Release(arg0 + 0x84);
        func_ov017_02140a8c(1, arg0 + 0x84, 0xC, 0);
        BtlSprite_SetAnimFromTable(arg0 + 0x84, 0, 1);
    }
    temp_r0 = ((Boss03*)arg0)->unkC8;
    switch (temp_r0) { /* irregular */
        case 0:
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 1, 1);
                BtlSe_PlayPanned(SEIDX_SE_B006_KINNKYORI_KOUGEKI_S, BtlStage_ToScreenX(1, ((Boss03*)arg0)->unk28));
            }
        default:
            return 1;
        case 1:
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 2, 1);
            }
            temp_r0_2 = ((Boss03*)BtlHit_GetAttackInfo(0xF9))->unk7;
            var_r4    = 0x40000;
            if (((Boss03*)arg0)->unk24 == 0) {
                var_r4 = -0x40000;
            }
            temp_r0_3 = temp_r0_2 << 0xC;
            if (temp_r0_2 != 0) {
                var_r0 = 0.5f + (f32)temp_r0_3;
            } else {
                var_r0 = (f32)temp_r0_3 - 0.5f;
            }
            BtlEnmAi_AttackAt(0xF90000U >> 0x10, arg0, ((Boss03*)arg0)->unk28 + var_r4, ((Boss03*)arg0)->unk2C,
                              ((Boss03*)arg0)->unk30 - (s32)var_r0);
            /* Duplicate return node #18. Try simplifying control flow for better match */
            return 1;
        case 2:
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                func_ov017_02137228(arg0, 0);
                return 0;
            }
            /* Duplicate return node #18. Try simplifying control flow for better match */
            return 1;
    }
}

static s32 func_ov017_02137600(void* arg0, s32 arg1) {
    s16 temp_r0;
    s32 var_r5;

    var_r5 = -0x40000;
    func_ov003_020cc750(1);
    if (((Boss03*)arg0)->unk24 == 1) {
        var_r5 = 0x40000;
    }
    if (arg1 == 0) {
        BtlSprite_Release(arg0 + 0x84);
        func_ov017_02140a8c(1, arg0 + 0x84, 0xD, 0);
        BtlSprite_SetAnimFromTable(arg0 + 0x84, 0, 1);
    }
    temp_r0 = ((Boss03*)arg0)->unkC8;
    switch (temp_r0) { /* irregular */
        case 0:
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 1, 1);
            }
        default:
            return 1;
        case 1:
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 2, 1);
            }
            if ((arg1 >= 8) && (arg1 <= 0x17)) {
                BtlEnmAi_AttackAt(0xFAU, arg0, ((Boss03*)arg0)->unk28 + var_r5, ((Boss03*)arg0)->unk2C,
                                  ((Boss03*)arg0)->unk30 - 0x20000);
            }
            /* Duplicate return node #17. Try simplifying control flow for better match */
            return 1;
        case 2:
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                func_ov017_02137228(arg0, 0);
                return 0;
            }
            /* Duplicate return node #17. Try simplifying control flow for better match */
            return 1;
    }
}

static s16 func_ov017_02137730(void* arg0, s32 arg1) {
    return func_ov003_020cb910(arg0 + 0x1DC, arg0 + 0x1E0, arg0 + 0x1E4, ((Boss03*)arg0)->unk28, ((Boss03*)arg0)->unk2C,
                               ((Boss03*)arg0)->unk30, ((Boss03*)arg0)->unk1D0, ((Boss03*)arg0)->unk1D4,
                               ((Boss03*)arg0)->unk1D8, arg1);
}

static void func_ov017_0213778c(void* arg0, s32 arg1, s32 arg2, s32 arg3) {
    ((Boss03*)arg0)->unk1D0 = arg1;
    ((Boss03*)arg0)->unk1D4 = arg2;
    ((Boss03*)arg0)->unk1D8 = arg3;
}

static s32 func_ov017_0213779c(void* arg0) {
    func_ov003_020cba54(((Boss03*)arg0)->unk28, ((Boss03*)arg0)->unk2C, ((Boss03*)arg0)->unk30, ((Boss03*)arg0)->unk1D0,
                        ((Boss03*)arg0)->unk1D4, ((Boss03*)arg0)->unk1D8);
}

static s32 func_ov017_021377d4(void* arg0) {
    s32 var_ip;

    var_ip = 0x48000;
    if (((Boss03*)arg0)->unk24 == 0) {
        var_ip = -0x48000;
    }
    return func_ov003_020cc38c(gBattle->partner, ((Boss03*)arg0)->unk28 + var_ip, ((Boss03*)arg0)->unk2C,
                               ((Boss03*)arg0)->unk30 - 0x20000, 0x10000, 0x20000, 0x10000);
}

static void func_ov017_02137834(void* arg0, s32 arg1) {
    ((Boss03*)(arg0 + (arg1 * 2)))->unk200 = 0;
}

static void func_ov017_02137848(void* arg0, s32 arg1) {
    s16 temp_r5;

    temp_r5 = *(s32*)((char*)&data_ov017_021426fa + (arg1 * 4));
    ((Boss03*)(arg0 + (arg1 * 2)))->unk200 =
        (s16)(*(s32*)((char*)&data_ov017_021426f8 + (arg1 * 4)) + ((0 - temp_r5) + RNG_Next((temp_r5 * 2) + 1)));
}

static s32 func_ov017_0213789c(s32 arg0, s32 arg1) {
    if (((Boss03*)(arg0 + (arg1 * 2)))->unk200 == 0) {
        return 1;
    }
    return 0;
}

static void func_ov017_021378b8(void* arg0, s32 arg1) {
    s16* temp_r1;
    s32  temp_r3;

    temp_r3 = arg1 * 2;
    if ((s32)((Boss03*)(arg0 + (arg1 * 2)))->unk200 <= 0) {
        return;
    }
    temp_r1              = arg0 + 0x200;
    *(temp_r1 + temp_r3) = *(temp_r1 + temp_r3) - 1;
}

static s32 func_ov017_021378e4(void) {
    if (gBattle->partner->position.z > -0x20000) {
        return 1;
    }
    return 0;
}

static s32 func_ov017_02137914(TaskPool* pool, Task* task, void* args) {
    void* temp_r4;
    void* temp_r5;

    temp_r5 = task->data;
    temp_r4 = func_ov003_020cb42c(1, 0x2C, 0);
    MI_CpuSet(temp_r5, 0, 0x204);
    BtlEnmMgr_InitActor(temp_r5, args);
    BtlEnmAi_LoadSubSprite(temp_r5);
    BtlEnmAi_FacePartner(temp_r5);
    ((Boss03*)temp_r5)->unk54 = (s32)(((Boss03*)temp_r5)->unk54 | 0x20);
    func_ov003_020cb520(temp_r5, 0);
    func_ov017_02137834(temp_r5, 0);
    ((Boss03*)temp_r5)->unk1CC = 1;
    ((Boss03*)temp_r5)->unk1F8 = (u8)(((Boss03*)temp_r5)->unk1F8 & ~2);
    if (gBattle->state == BATTLE_STATE_SETUP) {
        if (!(InputStatus.buttonState.currButtons & INPUT_BUTTON_A)) {
            ((Boss03*)temp_r5)->unk18C = (u16)(((Boss03*)temp_r5)->unk18C | 1);
            ((Boss03*)temp_r5)->unk54  = (s32)(((Boss03*)temp_r5)->unk54 | 0x10);
            func_ov017_02135eec(temp_r5, &func_ov017_02136084);
            BtlSprite_Release(temp_r5 + 0x84);
        } else {
            func_ov017_02135eec(temp_r5, &func_ov017_02136024);
            ((Boss03*)temp_r5)->unk28 = 0x100000;
            func_ov017_021302f0(temp_r5);
        }
    } else {
        ((Boss03*)temp_r5)->unk6C = (s16)((Boss03*)temp_r4)->unk6C;
        if (!(((Boss03*)temp_r4)->unk18C & 1)) {
            ((Boss03*)temp_r5)->unk28 = (s32)((Boss03*)temp_r4)->unk28;
            ((Boss03*)temp_r5)->unk2C = (s32)((Boss03*)temp_r4)->unk2C;
            ((Boss03*)temp_r5)->unk30 = (s32)((Boss03*)temp_r4)->unk30;
            func_ov017_02135eec(temp_r5, &func_ov017_02137020);
        } else {
            ((Boss03*)temp_r5)->unk18C = (u16)(((Boss03*)temp_r5)->unk18C | 1);
            ((Boss03*)temp_r5)->unk54  = (s32)(((Boss03*)temp_r5)->unk54 | 0x10);
            func_ov017_02135eec(temp_r5, &func_ov017_02136084);
            BtlSprite_Release(temp_r5 + 0x84);
        }
    }
    return 1;
}

static s32 func_ov017_02137aa0(TaskPool* pool, Task* task, void* args) {
    void (*temp_r1_2)(void*);
    s16   temp_r1;
    s16*  temp_r5;
    s32   temp_r0;
    s32   temp_r0_2;
    void* temp_r4;

    temp_r4                    = task->data;
    temp_r5                    = ((Boss03*)((Boss03*)temp_r4)->unk184)->unk188;
    ((Boss03*)temp_r4)->unk188 = temp_r5;
    if (BtlEnmMgr_IsPausedForSpecial(temp_r4) != 0) {
        if (((Boss03*)temp_r4)->unk20 == 6) {
            BtlActor_PopPendingCommand(temp_r4);
        }
        return 1;
    }
    temp_r1 = ((Boss03*)temp_r4)->unk1F4 - ((Boss03*)temp_r4)->unk6C;
    if ((s32)temp_r1 > 0) {
        *temp_r5 += temp_r1;
    }
    temp_r0 = BtlActor_PopPendingCommand(temp_r4);
    if ((temp_r0 != 3) && (temp_r0 == 6)) {
        temp_r0_2                 = ((Boss03*)temp_r4)->unk54 | 1;
        ((Boss03*)temp_r4)->unk54 = temp_r0_2;
        if (temp_r0_2 == 0) {
            func_ov017_02135eec(temp_r4, &func_ov017_02137110);
        }
    }
    if ((gBattle->state == BATTLE_STATE_FIGHT) && (BtlEnmMgr_IsPausedForSpecial(temp_r4) == 0)) {
        func_ov017_021378b8(temp_r4, 0);
    }
    temp_r1_2 = ((Boss03*)temp_r4)->unk1C8;
    if (temp_r1_2 != NULL) {
        temp_r1_2(temp_r4);
    }
    BtlEnmAi_UpdateSub(temp_r4);
    ((Boss03*)temp_r4)->unk1F4 = (s16)((Boss03*)temp_r4)->unk6C;
    return ((Boss03*)temp_r4)->unk1CC;
}

static s32 func_ov017_02137ba8(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_RenderNoise(((Boss03*)task->data)->unk18);
    return 1;
}

static s32 func_ov017_02137bbc(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_ReleaseNoise(((Boss03*)task->data)->unk18);
    return 1;
}

s32 func_ov017_02137bd0(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages data_ov017_021426fc = {
        .initialize = func_ov017_02137914,
        .update     = func_ov017_02137aa0,
        .render     = func_ov017_02137ba8,
        .cleanup    = func_ov017_02137bbc,
    };
    return data_ov017_021426fc.iter[stage](pool, task, args);
}

static void func_ov017_02137c18(void* arg0, void (*arg1)(void*)) {
    BtlEnmAi_ResetState(arg0);
    ((Boss03*)arg0)->unk1C8 = arg1;
    ((Boss03*)arg0)->unk1C4 = 0;
    ((Boss03*)arg0)->unk1C0 = 0;
}

static void func_ov017_02137c40(void* arg0) {
    func_ov017_02137c18(arg0, func_ov017_02137edc);
}

static void func_ov017_02137c54(void* arg0) {
    s32 temp_r0;
    u32 temp_r1;
    u8  temp_r2;

    temp_r2 = ((Boss03*)arg0)->unk208;
    temp_r1 = (u32)(temp_r2 << 0x1D) >> 0x1F;
    if (temp_r1 != 0) {
        ((Boss03*)arg0)->unk208 = (u8)(temp_r2 & ~4);
        func_ov017_02137c18(arg0, func_ov017_021389d0);
        return;
    }
    temp_r0 = RNG_Next(0x64);
    if (temp_r0 < 0x23) {
        func_ov017_02137c18(arg0, func_ov017_02137fd0);
        return;
    }
    if (temp_r0 < 0x32) {
        func_ov017_02137c18(arg0, func_ov017_02138048);
        return;
    }
    func_ov017_02137c18(arg0, func_ov017_021389d0);
}

static void func_ov017_02137cd4(void* arg0) {
    if (((Boss03*)arg0)->unk1C0 == 0) {
        gBattle->goal           = BATTLE_GOAL_SCRIPTED;
        ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
    }
    if (BtlEnmAi_UpdateEntrance(arg0) != 0) {
        return;
    }
    func_ov017_02137c18(arg0, func_ov017_02137d64);
}

static void func_ov017_02137d34(void* arg0) {
    if (((Boss03*)((Boss03*)arg0)->unk188)->unk4 == 0) {
        return;
    }
    ((Boss03*)arg0)->unk1CC = 0;
    ((Boss03*)arg0)->unk54  = (s32)(((Boss03*)arg0)->unk54 | 4);
    func_ov017_021394ac(arg0, 0);
}

static void func_ov017_02137d64(void* arg0) {
    s16 temp_r2;
    u32 temp_r3;

    BtlEnmAi_FacePlayer(arg0);
    if ((func_ov017_02130630(1) == 0) || ((s32)((s32)(((Boss03*)arg0)->unk6C * 0x64) / (s16)((Boss03*)arg0)->unk6E) < 0x1E)) {
        ((Boss03*)arg0)->unk208 = (u8)(((Boss03*)arg0)->unk208 & ~2);
        func_ov017_02137c18(arg0, func_ov017_02138b70);
        func_ov017_0213e3b8();
        return;
    }
    if (func_ov017_02139534(arg0, 0) != 0) {
        func_ov017_021394ac(arg0, 0);
        func_ov017_02137c18(arg0, func_ov017_021380dc);
        return;
    }
    if (((Boss03*)arg0)->unk1C0 == 0) {
        ((Boss03*)arg0)->unk1C2 = BtlEnmAi_RollIdleTime(arg0);
    }
    func_ov017_02138fdc(arg0, ((Boss03*)arg0)->unk1C0);
    if (((BtlTouch_GetTapped(ACTOR_KIND_ENEMY) == arg0) || (BtlTouch_GetDragged(ACTOR_KIND_ENEMY) == arg0) ||
         (BtlTouch_GetSlashed(ACTOR_KIND_ENEMY) == arg0) || (BtlTouch_GetRapidTapped(ACTOR_KIND_ENEMY) == arg0)) &&
        ((u32)RNG_Next(0x64) < 0x14U))
    {
        ((Boss03*)arg0)->unk208 = (u8)(((Boss03*)arg0)->unk208 | 4);
    }
    temp_r3 = (u32)(((Boss03*)arg0)->unk208 << 0x1D) >> 0x1F;
    if ((temp_r3 != 0) || (temp_r2 = ((Boss03*)arg0)->unk1C0, ((s32)temp_r2 >= (s32)((Boss03*)arg0)->unk1C2))) {
        if ((temp_r3 != 0) || (BtlEnmAi_RollAttack(arg0) != 0)) {
            func_ov017_02137c54(arg0);
            return;
        }
        func_ov017_02137c40(arg0);
        return;
    }
    ((Boss03*)arg0)->unk1C0 = (s16)(temp_r2 + 1);
}

static void func_ov017_02137edc(void* arg0) {
    s32 var_r1;
    s16 temp_r2;
    s32 temp_r4;
    s32 temp_r6;

    temp_r6 = func_ov003_020cb744(0);
    temp_r2 = ((Boss03*)arg0)->unk1C4;
    temp_r4 = func_ov003_020cb7a4(0);
    switch (temp_r2) { /* irregular */
        case 0:
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 1;
            ((Boss03*)arg0)->unk1D0 = (s32)(RNG_Next((temp_r6 >> 0xC) + 1) << 0xC);
            ((Boss03*)arg0)->unk1D4 = (s32)(RNG_Next((temp_r4 >> 0xC) + 1) << 0xC);
            var_r1                  = 0;
            ((Boss03*)arg0)->unk1D8 = 0;
            if ((s32)((Boss03*)arg0)->unk1D0 > (s32)((Boss03*)arg0)->unk28) {
                var_r1 = 1;
            }
            BtlEnmAi_SetFacing(arg0, var_r1);
            return;
        case 1:
            if (func_ov017_02138eb4(arg0, 1, ((Boss03*)arg0)->unk1C0) == 0) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 2;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 2:
            func_ov017_02137c18(arg0, func_ov017_02137d64);
            return;
    }
}

static void func_ov017_02137fd0(void* arg0) {
    if (((Boss03*)arg0)->unk1C0 == 0) {
        BtlEnmAi_FacePlayer(arg0);
        BtlSe_PlayPanned(SEIDX_MINAMI_N_BTL_ATCS02, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
    }
    if (func_ov017_02139194(arg0, ((Boss03*)arg0)->unk1C0) == 0) {
        func_ov017_02137c18(arg0, func_ov017_02137d64);
        return;
    }
    ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
}

static void func_ov017_02138048(void* arg0) {
    if (((Boss03*)arg0)->unk1C0 == 0) {
        BtlEnmAi_FacePlayer(arg0);
        BtlSe_PlayPanned(SEIDX_MINAMI_N_BTL_ATCS03, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
        BtlSe_PlayPanned(SEIDX_SE_B006_KINNKYORI_KOUGEKI_L, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
    }
    if (func_ov017_021392b8(arg0, ((Boss03*)arg0)->unk1C0) == 0) {
        func_ov017_02137c18(arg0, func_ov017_02137d64);
        return;
    }
    ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
}

static void func_ov017_021380dc(void* arg0) {
    s16   spA;
    s16   sp8;
    s32   var_r1;
    s16   temp_r0;
    s16   temp_r0_10;
    s16   temp_r0_13;
    s16   temp_r0_2;
    s16   temp_r0_3;
    s16   temp_r0_4;
    s16   temp_r0_6;
    s16   temp_r1;
    s32   temp_r0_11;
    s32   temp_r0_12;
    s32   temp_r0_5;
    s32   temp_r0_7;
    s32   temp_r0_8;
    s32   temp_r0_9;
    s32   temp_r2;
    s32   var_r0;
    s32   var_r0_2;
    s32   var_r0_3;
    s32   var_r0_4;
    s32   var_r0_5;
    s32   var_r0_6;
    s32   var_r0_7;
    s32   var_r0_8;
    s32   var_r0_9;
    void* temp_r4;

    temp_r1 = ((Boss03*)arg0)->unk1C4;
    temp_r4 = gBattle->player;
    switch (temp_r1) {
        default:
            return;
        case 0:
            temp_r0 = ((Boss03*)arg0)->unk1C0;
            if (temp_r0 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r0 + 1);
                BtlSprite_Release(arg0 + 0x84);
                func_ov017_02140a8c(0, arg0 + 0x84, 8, 0);
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 3, 1);
                ((Boss03*)arg0)->unk204 = BtlBoss03_EffSign_CreateTask(arg0);
                BtlSe_PlayPanned(SEIDX_MINAMI_N_BTL_FB06, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
            }
            EasyTask_ValidateTaskId(&gBattle->mainPool, arg0 + 0x204);
            if (((Boss03*)arg0)->unk204 != -1) {
                return;
            }
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 1;
            return;
        case 1:
            temp_r0_2 = ((Boss03*)arg0)->unk1C0;
            if (temp_r0_2 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r0_2 + 1);
                BtlSprite_Release(arg0 + 0x84);
                func_ov017_02140a8c(0, arg0 + 0x84, 9, 0);
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 2, 1);
                ((Boss03*)arg0)->unk1E8 = (s32)((Boss03*)arg0)->unk28;
                ((Boss03*)arg0)->unk1EC = (s32)((Boss03*)arg0)->unk2C;
                ((Boss03*)arg0)->unk1F0 = (s32)((Boss03*)arg0)->unk30;
                if (((Boss03*)arg0)->unk24 == 0) {
                    ((Boss03*)arg0)->unk1DC = -0x8000;
                } else {
                    ((Boss03*)arg0)->unk1DC = 0x8000;
                }
            }
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) == 0) {
                return;
            }
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 2;
            return;
        case 2:
            temp_r0_3 = ((Boss03*)arg0)->unk1C0;
            if (temp_r0_3 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r0_3 + 1);
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 3, 0);
                BtlBoss03_EffPosture_CreateTask(arg0);
                BtlCollision_SetDisabled(arg0 + 0x144, 1);
                ((Boss03*)arg0)->unk54 = (s32)(((Boss03*)arg0)->unk54 | 0x10000000);
            }
            ((Boss03*)arg0)->unk28 = (s32)(((Boss03*)arg0)->unk28 + ((Boss03*)arg0)->unk1DC);
            if (func_ov017_02139550(arg0) != 0) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 3;
                return;
            }
            BtlStage_WorldToScreen(0, &spA, &sp8, ((Boss03*)arg0)->unk28, ((Boss03*)arg0)->unk2C, ((Boss03*)arg0)->unk30);
            var_r0 = func_ov003_020cc7c0(spA, sp8, 0x40);
            if ((var_r0 == 0) && (((temp_r2 = ((Boss03*)arg0)->unk24, (temp_r2 == 0)) && ((s32)spA > 0x80)) ||
                                  ((temp_r2 == 1) && ((s32)spA < 0x80))))
            {
                var_r0 = 1;
            }
            if (var_r0 != 0) {
                return;
            }
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 0xB;
            return;
        case 3:
            temp_r0_4 = ((Boss03*)arg0)->unk1C0;
            if (temp_r0_4 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r0_4 + 1);
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 4, 1);
                BtlSe_PlayPanned(SEIDX_SE_B006_TUKAMIKOUGEKI_01, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
            }
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 4;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 4:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 5, 1);
                BtlBoss03_EffCatch_CreateTask(arg0);
            }
            if ((((u32)(((Boss03*)arg0)->unk208 << 0x1F) >> 0x1F) == 0) && (func_ov003_020cc354(temp_r4) == 0) &&
                (func_ov017_02139550(arg0) != 0))
            {
                ((Boss03*)arg0)->unk208 = (u8)((((Boss03*)arg0)->unk208 & ~1) | 1);
                func_ov003_020cc784(temp_r4, 0);
                BtlActor_SetPendingCommand(temp_r4, ACTOR_CMD_KNOCKDOWN);
                ((Boss03*)temp_r4)->unk54 = (s32)(((Boss03*)temp_r4)->unk54 | 0x20000);
                gBattle->flags            = (s32)(gBattle->flags | BATTLE_FLAG_NO_LEVEL_UP);
                ((Boss03*)temp_r4)->unk10 = 0x12C;
                if (((Boss03*)arg0)->unk24 == 0) {
                    var_r0_2 = 1;
                } else {
                    var_r0_2 = 0;
                }
                ((Boss03*)temp_r4)->unk24 = var_r0_2;
                func_ov003_020cc784(temp_r4, 0);
                ((Boss03*)temp_r4)->unk38 = 0;
            }
            if (((u32)(((Boss03*)arg0)->unk208 << 0x1F) >> 0x1F) != 0) {
                temp_r0_5 = ((Boss03*)arg0)->unk28;
                if (((Boss03*)arg0)->unk24 == 0) {
                    var_r0_3 = temp_r0_5 - 0x48000;
                } else {
                    var_r0_3 = temp_r0_5 + 0x48000;
                }
                ((Boss03*)temp_r4)->unk28 = var_r0_3;
                ((Boss03*)temp_r4)->unk2C = (s32)((Boss03*)arg0)->unk2C;
                ((Boss03*)temp_r4)->unk30 = (s32)(((Boss03*)arg0)->unk30 - 0x20000);
            }
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 5;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 5:
            temp_r0_6 = ((Boss03*)arg0)->unk1C0;
            if (temp_r0_6 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r0_6 + 1);
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 6, 1);
                if (((u32)(((Boss03*)arg0)->unk208 << 0x1F) >> 0x1F) != 0) {
                    temp_r0_7 = ((Boss03*)arg0)->unk28;
                    if (((Boss03*)arg0)->unk24 == 0) {
                        var_r0_4 = temp_r0_7 - 0x18000;
                    } else {
                        var_r0_4 = temp_r0_7 + 0x18000;
                    }
                    ((Boss03*)temp_r4)->unk28 = var_r0_4;
                    ((Boss03*)temp_r4)->unk2C = (s32)((Boss03*)arg0)->unk2C;
                    ((Boss03*)temp_r4)->unk30 = (s32)(((Boss03*)arg0)->unk30 - 0x70000);
                }
            }
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) == 0) {
                return;
            }
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 6;
            return;
        case 6:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 7, 1);
                if (((u32)(((Boss03*)arg0)->unk208 << 0x1F) >> 0x1F) != 0) {
                    temp_r0_8 = ((Boss03*)arg0)->unk28;
                    if (((Boss03*)arg0)->unk24 == 0) {
                        var_r0_5 = temp_r0_8 - 0x18000;
                    } else {
                        var_r0_5 = temp_r0_8 + 0x18000;
                    }
                    ((Boss03*)temp_r4)->unk28 = var_r0_5;
                    ((Boss03*)temp_r4)->unk2C = (s32)((Boss03*)arg0)->unk2C;
                    ((Boss03*)temp_r4)->unk30 = (s32)(((Boss03*)arg0)->unk30 - 0x70000);
                }
            }
            if ((((u32)(((Boss03*)arg0)->unk208 << 0x1F) >> 0x1F) != 0) && (((Boss03*)arg0)->unk1C0 == 0xC)) {
                temp_r0_9 = ((Boss03*)arg0)->unk28;
                if (((Boss03*)arg0)->unk24 == 0) {
                    var_r0_6 = temp_r0_9 - 0x48000;
                } else {
                    var_r0_6 = temp_r0_9 + 0x48000;
                }
                ((Boss03*)temp_r4)->unk28 = var_r0_6;
                ((Boss03*)temp_r4)->unk2C = (s32)((Boss03*)arg0)->unk2C;
                ((Boss03*)temp_r4)->unk30 = (s32)(((Boss03*)arg0)->unk30 - 0x50000);
            }
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 7;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 7:
            temp_r0_10 = ((Boss03*)arg0)->unk1C0;
            if (temp_r0_10 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r0_10 + 1);
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 8, 1);
            }
            if (((u32)(((Boss03*)arg0)->unk208 << 0x1F) >> 0x1F) != 0) {
                temp_r0_11 = ((Boss03*)arg0)->unk28;
                if (((Boss03*)arg0)->unk24 == 0) {
                    var_r0_7 = temp_r0_11 - 0x48000;
                } else {
                    var_r0_7 = temp_r0_11 + 0x48000;
                }
                ((Boss03*)temp_r4)->unk28 = var_r0_7;
                ((Boss03*)temp_r4)->unk2C = (s32)((Boss03*)arg0)->unk2C;
                ((Boss03*)temp_r4)->unk30 = (s32)(((Boss03*)arg0)->unk30 - 0x20000);
                ((Boss03*)temp_r4)->unk38 = 0x20000;
                ((Boss03*)arg0)->unk208   = (u8)(((Boss03*)arg0)->unk208 & ~1);
                func_ov003_020cc784(temp_r4, 1);
                BtlCollision_SetDisabled(arg0 + 0x144, 0);
                ((Boss03*)temp_r4)->unk10 = 0;
                func_ov003_020cc784(temp_r4, 1);
                func_ov017_0213e3a4();
                BtlBoss03_FailPly_CreateTask(arg0, temp_r4);
            }
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) == 0) {
                return;
            }
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 8;
            return;
        case 8:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 9, 1);
                func_ov017_02139464(arg0, ((Boss03*)arg0)->unk28, ((Boss03*)arg0)->unk2C, ((Boss03*)arg0)->unk30);
                temp_r0_12 = ((Boss03*)arg0)->unk1D0;
                if (((Boss03*)arg0)->unk24 == 0) {
                    var_r0_8 = temp_r0_12 + 0x20000;
                } else {
                    var_r0_8 = temp_r0_12 - 0x20000;
                }
                ((Boss03*)arg0)->unk1D0 = var_r0_8;
                ((Boss03*)arg0)->unk1C2 = func_ov017_02139408(arg0, 0x4000);
            }
            ((Boss03*)arg0)->unk28 = (s32)(((Boss03*)arg0)->unk28 + ((Boss03*)arg0)->unk1DC);
            ((Boss03*)arg0)->unk2C = (s32)(((Boss03*)arg0)->unk2C + ((Boss03*)arg0)->unk1E0);
            ((Boss03*)arg0)->unk30 = (s32)(((Boss03*)arg0)->unk30 + ((Boss03*)arg0)->unk1E4);
            if (((s32)((Boss03*)arg0)->unk1C0 >= (s32)((Boss03*)arg0)->unk1C2) || (func_ov003_020cc300(arg0, 0) == 0)) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 9;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 9:
            temp_r0_13 = ((Boss03*)arg0)->unk1C0;
            if (temp_r0_13 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r0_13 + 1);
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 0xA, 1);
            }
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) == 0) {
                return;
            }
            func_ov017_02137c18(arg0, func_ov017_02137d64);
            BtlCollision_SetDisabled(arg0 + 0x144, 0);
            ((Boss03*)arg0)->unk54 = (s32)(((Boss03*)arg0)->unk54 & ~0x10000000);
            return;
        case 11:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                if ((s32)((Boss03*)arg0)->unk28 < (s32)((Boss03*)temp_r4)->unk28) {
                    var_r0_9 = BtlStage_ToWorldX(0, 0x40);
                } else {
                    var_r0_9 = BtlStage_ToWorldX(0, 0xC0);
                }
                func_ov017_02139464(arg0, var_r0_9, ((Boss03*)arg0)->unk2C, ((Boss03*)arg0)->unk30);
                if ((s32)((Boss03*)arg0)->unk1D0 > (s32)((Boss03*)arg0)->unk28) {
                    var_r1 = 1;
                } else {
                    var_r1 = 0;
                }
                BtlEnmAi_SetFacing(arg0, var_r1);
            }
            if (func_ov017_02138eb4(arg0, 0, ((Boss03*)arg0)->unk1C0) == 0) {
                func_ov017_02137c18(arg0, func_ov017_02137d64);
                ((Boss03*)arg0)->unk54 = (s32)(((Boss03*)arg0)->unk54 & ~0x10000000);
                BtlCollision_SetDisabled(arg0 + 0x144, 0);
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
    }
}

static void func_ov017_021389d0(void* arg0) {
    s16   temp_r2;
    s32   temp_r7;
    s32   var_r4;
    s32   var_r5;
    void* temp_r4;

    temp_r2 = ((Boss03*)arg0)->unk1C4;
    temp_r4 = func_ov003_020cc750(0);
    switch (temp_r2) { /* irregular */
        case 0:
            if (func_ov017_0213903c(arg0, ((Boss03*)arg0)->unk1C0) == 0) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 1;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 1:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                temp_r7 = ((Boss03*)temp_r4)->unk28;
                var_r5  = 0x50000;
                if ((u32)RNG_Next(0x64) < 0x32U) {
                    var_r5 = -0x50000;
                }
                ((Boss03*)arg0)->unk28 = (s32)(temp_r7 + var_r5);
                ((Boss03*)arg0)->unk2C = (s32)((Boss03*)temp_r4)->unk2C;
                ((Boss03*)arg0)->unk30 = (s32)((Boss03*)temp_r4)->unk30;
                if (func_ov003_020cc300(arg0, 0) == 0) {
                    ((Boss03*)arg0)->unk28 = (s32)(temp_r7 - var_r5);
                }
                if (((var_r5 < 0) && (((Boss03*)temp_r4)->unk24 == 0)) || ((var_r5 > 0) && (((Boss03*)temp_r4)->unk24 == 1))) {
                    var_r4 = 0x506;
                } else {
                    var_r4 = 0x507;
                }
                BtlSe_PlayPanned(var_r4, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
                BtlEnmAi_FacePlayer(arg0);
            }
            if (func_ov017_021390e4(arg0, ((Boss03*)arg0)->unk1C0) == 0) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 2;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 2:
            if (func_ov017_02139194(arg0, ((Boss03*)arg0)->unk1C0) == 0) {
                func_ov017_02137c18(arg0, func_ov017_02137d64);
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
    }
}

static void func_ov017_02138b70(void* arg0) {
    SubroutineArgs subroutine_arg0;
    void*          temp_r4;

    temp_r4                = ((Boss03*)arg0)->unk188;
    ((Boss03*)arg0)->unk54 = (s32)(((Boss03*)arg0)->unk54 | 0x10);
    BtlCollision_SetDisabled(arg0 + 0x144, 1);
    EasyFade_FadeBothDisplays(2, 0x10, 0x1000);
    subroutine_arg0.unk0 = (s32)arg0;
    subroutine_arg0.unk4 = 0;
    subroutine_arg0.unk8 = 0;
    subroutine_arg0.unkC = 1;
    BtlBoss03_SeqEntry_CreateTask(&subroutine_arg0);
    ((Boss03*)arg0)->unk1CC  = 0;
    ((Boss03*)temp_r4)->unk8 = 1;
    ((Boss03*)temp_r4)->unk4 = 1;
    ((Boss03*)arg0)->unk54   = (s32)(((Boss03*)arg0)->unk54 | 4);
    BtlSe_Play(SEIDX_SE_B005_LION_NINGEN_HENSHIN);
}

static void func_ov017_02138bfc(void* arg0) {
    s16 temp_r1;

    temp_r1 = ((Boss03*)arg0)->unk1C4;
    switch (temp_r1) { /* irregular */
        case 0:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                BtlSprite_Release(arg0 + 0x84);
                func_ov017_02140a8c(0, arg0 + 0x84, 0xB, 0);
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 2, 1);
            }
            EasyFade_FadeBothDisplays(0, 0, 0x1000);
            if (((s32)((Boss03*)arg0)->unk1C0 > 0) && (EasyFade_IsFading() == 0)) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 1;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 1:
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) == 0) {
                return;
            }
            ((Boss03*)arg0)->unk208 = (u8)(((Boss03*)arg0)->unk208 | 2);
            func_ov017_02137c18(arg0, func_ov017_02137d64);
            return;
    }
}

static void func_ov017_02138ce0(void* arg0) {
    s16   temp_r1;
    s32   var_r5;
    u8    temp_r0;
    void* temp_r3;
    void* temp_r3_2;

    temp_r1 = ((Boss03*)arg0)->unk1C0;
    if (temp_r1 == 0) {
        ((Boss03*)arg0)->unk1C0 = (s16)(temp_r1 + 1);
        func_ov003_020cb520(arg0, 1);
        BtlSprite_Release(arg0 + 0x84);
        func_ov017_02140a8c(0, arg0 + 0x84, 9, 0);
        if ((SndMgr_IsSEPlaying(SEIDX_MINAMI_BTL_DMG01) == 0) && (SndMgr_IsSEPlaying(SEIDX_MINAMI_BTL_DMG02) == 0)) {
            if ((u32)RNG_Next(0x64) < 0x32U) {
                var_r5 = 0x4EF;
            } else {
                var_r5 = 0x4F0;
            }
            BtlSe_PlayPanned(var_r5, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
        }
        temp_r0 = ((Boss03*)arg0)->unk208;
        if (((u32)(temp_r0 << 0x1F) >> 0x1F) != 0) {
            ((Boss03*)arg0)->unk208 = (u8)(temp_r0 & ~1);
            func_ov003_020cc784(gBattle->player, 1);
            BtlCollision_SetDisabled(arg0 + 0x144, 0);
            temp_r3                     = gBattle->player;
            ((Boss03*)temp_r3)->unk54   = (s32)(((Boss03*)temp_r3)->unk54 & ~0x20000);
            temp_r3_2                   = gBattle->player;
            ((Boss03*)temp_r3_2)->unk54 = (s32)(((Boss03*)temp_r3_2)->unk54 & ~0x4000);
            gBattle->flags              = (s32)(gBattle->flags & ~BATTLE_FLAG_NO_LEVEL_UP);
            BtlMgr_AddExp(0);
            gBattle->player->hit.stunTimer = 0;
        }
    }
    if (BtlEnmAi_UpdateLaunch(arg0, 0) != 0) {
        return;
    }
    func_ov017_02137c18(arg0, func_ov017_02137d64);
}

static void func_ov017_02138e44(void* arg0) {
    s16 temp_r1;

    temp_r1 = ((Boss03*)arg0)->unk1C0;
    if (temp_r1 == 0) {
        ((Boss03*)arg0)->unk1C0 = (s16)(temp_r1 + 1);
        func_ov003_020cb520(arg0, 1);
        BtlSprite_Release(arg0 + 0x84);
        func_ov017_02140a8c(0, arg0 + 0x84, 8, 0);
    }
    if (BtlEnmAi_UpdateSpecialWait(arg0, 0, 0) != 0) {
        return;
    }
    func_ov017_02137c18(arg0, func_ov017_02137d64);
}

static s32 func_ov017_02138eb4(void* arg0, s32 arg1, s16 arg2) {
    s16 temp_r0;

    if (arg2 == 0) {
        BtlSprite_Release(arg0 + 0x84);
        func_ov017_02140a8c(0, arg0 + 0x84, 0xA, 0);
        BtlSprite_SetAnimFromTable(arg0 + 0x84, 0, 0);
        ((Boss03*)arg0)->unk20A = 0;
        ((Boss03*)arg0)->unk20C = func_ov017_02139408(arg0, 0x4000);
    }
    ((Boss03*)arg0)->unk28 = (s32)(((Boss03*)arg0)->unk28 + ((Boss03*)arg0)->unk1DC);
    ((Boss03*)arg0)->unk2C = (s32)(((Boss03*)arg0)->unk2C + ((Boss03*)arg0)->unk1E0);
    ((Boss03*)arg0)->unk30 = (s32)(((Boss03*)arg0)->unk30 + ((Boss03*)arg0)->unk1E4);
    temp_r0                = ((Boss03*)arg0)->unk9A;
    if ((temp_r0 != 3) && (temp_r0 != 6)) {

    } else {
        BtlSe_PlayPanned(SEIDX_SE_B006_FOOTSTEP, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
    }
    if (((s32)((Boss03*)arg0)->unk20A >= (s32)((Boss03*)arg0)->unk20C) || (func_ov017_02139474(arg0) < 0x4000) ||
        ((arg1 != 0) && (func_ov003_020cc300(arg0, 0) == 0)))
    {
        func_ov017_02138fdc(arg0, 0);
        return 0;
    }
    ((Boss03*)arg0)->unk20A = (s16)(((Boss03*)arg0)->unk20A + 1);
    return 1;
}

static s32 func_ov017_02138fdc(void* arg0, s16 arg1) {
    if (arg1 == -1) {
        return 0;
    }
    if (arg1 == 0) {
        BtlSprite_Release(arg0 + 0x84);
        func_ov017_02140a8c(0, arg0 + 0x84, 8, 0);
    }
    if (((Boss03*)arg0)->unkC8 != 0) {
        BtlSprite_SetAnimFromTable(arg0 + 0x84, 0, 0);
    }
    return 1;
}

static s32 func_ov017_0213903c(void* arg0, s16 arg1) {
    if (arg1 == 0) {
        ((Boss03*)arg0)->unk54 = (s32)(((Boss03*)arg0)->unk54 | 0x10);
        BtlCollision_SetDisabled(arg0 + 0x144, 1);
        BtlSprite_Release(arg0 + 0x84);
        func_ov017_02140a8c(0, arg0 + 0x84, 0xB, 0);
        BtlSprite_SetAnimFromTable(arg0 + 0x84, 0, 1);
        BtlSe_PlayPanned(SEIDX_SE_B006_KUUKANN_TENNI_DISAPPEAR, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
    }
    if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
        ((Boss03*)arg0)->unk18C = (u16)(((Boss03*)arg0)->unk18C | 1);
        return 0;
    }
    ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
    return 1;
}

static s32 func_ov017_021390e4(void* arg0, s16 arg1) {
    if (arg1 == 0) {
        ((Boss03*)arg0)->unk18C = (u16)(((Boss03*)arg0)->unk18C & ~1);
        BtlSprite_Release(arg0 + 0x84);
        func_ov017_02140a8c(0, arg0 + 0x84, 0xB, 0);
        BtlSprite_SetAnimFromTable(arg0 + 0x84, 1, 1);
        BtlSe_PlayPanned(SEIDX_SE_B006_KUUKANN_TENNI_APPEAR, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
    }
    if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
        ((Boss03*)arg0)->unk54 = (s32)(((Boss03*)arg0)->unk54 & ~0x10);
        BtlCollision_SetDisabled(arg0 + 0x144, 0);
        return 0;
    }
    ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
    return 1;
}

static s32 func_ov017_02139194(void* arg0, s16 arg1) {
    s16 temp_r0;
    s32 var_r5;

    var_r5 = -0x40000;
    if (((Boss03*)arg0)->unk1C0 == 0) {
        BtlSprite_Release(arg0 + 0x84);
        func_ov017_02140a8c(0, arg0 + 0x84, 0xC, 0);
        BtlSprite_SetAnimFromTable(arg0 + 0x84, 0, 1);
    }
    temp_r0 = ((Boss03*)arg0)->unkC8;
    if (((Boss03*)arg0)->unk24 == 1) {
        var_r5 = 0x40000;
    }
    switch (temp_r0) { /* irregular */
        case 0:
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 1, 1);
                BtlSe_PlayPanned(SEIDX_SE_B006_KINNKYORI_KOUGEKI_S, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
            }
        default:
            return 1;
        case 1:
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 2, 1);
            }
            BtlEnmAi_AttackAt(0xF3U, arg0, ((Boss03*)arg0)->unk28 + var_r5, ((Boss03*)arg0)->unk2C, ((Boss03*)arg0)->unk30);
            /* Duplicate return node #15. Try simplifying control flow for better match */
            return 1;
        case 2:
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                func_ov017_02138fdc(arg0, 0);
                return 0;
            }
            /* Duplicate return node #15. Try simplifying control flow for better match */
            return 1;
    }
}

static s32 func_ov017_021392b8(void* arg0, s32 arg1) {
    s16   temp_r0;
    s32   var_r4;
    s32   var_r5;
    void* temp_r6;

    var_r4  = -0x40000;
    var_r5  = -0x4000;
    temp_r6 = func_ov003_020cc750(0);
    if (((Boss03*)arg0)->unk24 == 1) {
        var_r4 = 0x40000;
        var_r5 = 0x4000;
    }
    if (arg1 == 0) {
        BtlSprite_Release(arg0 + 0x84);
        func_ov017_02140a8c(0, arg0 + 0x84, 0xD, 0);
        BtlSprite_SetAnimFromTable(arg0 + 0x84, 0, 1);
    }
    temp_r0 = ((Boss03*)arg0)->unkC8;
    switch (temp_r0) { /* irregular */
        case 0:
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 1, 1);
            }
        default:
            return 1;
        case 1:
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 2, 1);
            }
            if ((arg1 >= 8) && (arg1 <= 0x17) &&
                (BtlEnmAi_AttackAt(0xF4U, arg0, ((Boss03*)arg0)->unk28 + var_r4, ((Boss03*)arg0)->unk2C,
                                   ((Boss03*)arg0)->unk30) == 1))
            {
                ((Boss03*)temp_r6)->unk40 = var_r5;
                ((Boss03*)temp_r6)->unk48 = 0x19A;
            }
            /* Duplicate return node #18. Try simplifying control flow for better match */
            return 1;
        case 2:
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                func_ov017_02138fdc(arg0, 0);
                return 0;
            }
            /* Duplicate return node #18. Try simplifying control flow for better match */
            return 1;
    }
}

static s16 func_ov017_02139408(void* arg0, s32 arg1) {
    return func_ov003_020cb910(arg0 + 0x1DC, arg0 + 0x1E0, arg0 + 0x1E4, ((Boss03*)arg0)->unk28, ((Boss03*)arg0)->unk2C,
                               ((Boss03*)arg0)->unk30, ((Boss03*)arg0)->unk1D0, ((Boss03*)arg0)->unk1D4,
                               ((Boss03*)arg0)->unk1D8, arg1);
}

static void func_ov017_02139464(void* arg0, s32 arg1, s32 arg2, s32 arg3) {
    ((Boss03*)arg0)->unk1D0 = arg1;
    ((Boss03*)arg0)->unk1D4 = arg2;
    ((Boss03*)arg0)->unk1D8 = arg3;
}

static s32 func_ov017_02139474(void* arg0) {
    func_ov003_020cba54(((Boss03*)arg0)->unk28, ((Boss03*)arg0)->unk2C, ((Boss03*)arg0)->unk30, ((Boss03*)arg0)->unk1D0,
                        ((Boss03*)arg0)->unk1D4, ((Boss03*)arg0)->unk1D8);
}

static void func_ov017_021394ac(void* arg0, s32 arg1) {
    s16 temp_r5;

    temp_r5 = *(s32*)((char*)&data_ov017_0214357e + (arg1 * 4));
    ((Boss03*)(arg0 + (arg1 * 2)))->unk202 =
        (s16)(*(s32*)((char*)&data_ov017_0214357c + (arg1 * 4)) + ((0 - temp_r5) + RNG_Next((temp_r5 * 2) + 1)));
}

static void func_ov017_02139500(void* arg0, s32 arg1) {
    s16*  temp_ip;
    void* temp_r0;

    temp_ip       = arg0 + 0x202;
    temp_r0       = arg0 + (arg1 * 2);
    temp_ip[arg1] = temp_ip[arg1] - 1;
    if ((s32)((Boss03*)temp_r0)->unk202 < 0) {
        ((Boss03*)temp_r0)->unk202 = 0;
    }
}

static s32 func_ov017_02139534(void* arg0, s32 arg1) {
    if (((Boss03*)(arg0 + (arg1 * 2)))->unk202 == 0) {
        return 1;
    }
    return 0;
}

static s32 func_ov017_02139550(void* arg0) {
    s32 var_ip;

    var_ip = 0x48000;
    if (((Boss03*)arg0)->unk24 == 0) {
        var_ip = -0x48000;
    }
    return func_ov003_020cc38c(gBattle->player, ((Boss03*)arg0)->unk28 + var_ip, ((Boss03*)arg0)->unk2C,
                               ((Boss03*)arg0)->unk30, 0x10000, 0x20000, 0x10000);
}

/// MARK: BtlBoss03_02_UG

static s32 BtlBoss03_02_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlBoss03_02_UG = {"Tsk_BtlBoss03_02_UG", BtlBoss03_02_UG_RunTask, 0x218};

static s32 BtlBoss03_02_UG_Init(TaskPool* pool, Task* task, void* args) {
    u8    temp_r1;
    void* temp_r4;
    void* temp_r5;

    temp_r4 = task->data;
    temp_r5 = func_ov003_020cb42c(0, 0x2C, 0);
    MI_CpuSet(temp_r4, 0, 0x218);
    if (gBattle->state == BATTLE_STATE_SETUP) {
        func_ov017_0213df24(0);
        BtlBoss03_KindanMgr_CreateTask();
    }
    func_ov017_0213e17c(0xF, 0);
    func_ov017_0213e17c(0x10, 0);
    func_ov017_0213e088(8, 0);
    func_ov017_0213f20c(1);
    BtlEnmMgr_InitActor((BattleEnemyActor*)temp_r4, args);
    BtlEnmAi_LoadMainSprite((BattleEnemyActor*)temp_r4);
    BtlEnmAi_FacePlayer((BattleEnemyActor*)temp_r4);
    ((Boss03*)temp_r4)->unk54  = (s32)(((Boss03*)temp_r4)->unk54 | 0x40000020);
    ((Boss03*)temp_r4)->unk188 = (void*)(temp_r4 + 0x1F4);
    ((Boss03*)temp_r4)->unk1CC = 1;
    ((Boss03*)temp_r4)->unk210 = -1;
    func_ov017_021394ac(temp_r4, 0);
    temp_r1 = ((Boss03*)temp_r4)->unk208;
    if (gBattle->state == BATTLE_STATE_SETUP) {
        ((Boss03*)temp_r4)->unk208 = (u8)(temp_r1 | 2);
        Input_PollState(&InputStatus);
        if (!(InputStatus.buttonState.currButtons & INPUT_BUTTON_A)) {
            func_ov017_02137c18(temp_r4, func_ov017_02137cd4);
            ((Boss03*)temp_r4)->unk28 = -0x500000;
        } else {
            ((Boss03*)temp_r4)->unk18C = (u16)(((Boss03*)temp_r4)->unk18C | 1);
            ((Boss03*)temp_r4)->unk54  = (s32)(((Boss03*)temp_r4)->unk54 | 0x10);
            BtlCollision_SetDisabled(&((BattleEnemyActor*)temp_r4)->collider, 1);
            func_ov017_02137c18(temp_r4, func_ov017_02137d34);
            BtlSprite_Release(temp_r4 + 0x84);
        }
    } else {
        ((Boss03*)temp_r4)->unk208 = (u8)(temp_r1 & ~2);
        ((Boss03*)temp_r4)->unk6C  = (s16)((Boss03*)temp_r5)->unk6C;
        if (!(((Boss03*)temp_r5)->unk18C & 1)) {
            ((Boss03*)temp_r4)->unk28 = (s32)((Boss03*)temp_r5)->unk28;
            ((Boss03*)temp_r4)->unk2C = (s32)((Boss03*)temp_r5)->unk2C;
            ((Boss03*)temp_r4)->unk30 = (s32)((Boss03*)temp_r5)->unk30;
            func_ov017_02137c18(temp_r4, func_ov017_02138bfc);
        } else {
            ((Boss03*)temp_r4)->unk18C = (u16)(((Boss03*)temp_r4)->unk18C | 1);
            ((Boss03*)temp_r4)->unk54  = (s32)(((Boss03*)temp_r4)->unk54 | 0x10);
            BtlCollision_SetDisabled(&((BattleEnemyActor*)temp_r4)->collider, 1);
            func_ov017_02137c18(temp_r4, func_ov017_02137d34);
            BtlSprite_Release(temp_r4 + 0x84);
        }
    }
    return 1;
}

static s32 BtlBoss03_02_UG_Update(TaskPool* pool, Task* task, void* args) {
    void (*temp_r1_2)(void*);
    s16   temp_r1;
    s16*  temp_r5;
    s32   temp_r0;
    s32   temp_r0_2;
    void* temp_r4;

    temp_r4 = ((Boss03*)task->data)->unk18;
    temp_r5 = ((Boss03*)temp_r4)->unk188;
    if (BtlEnmMgr_IsPausedForSpecial(temp_r4) != 0) {
        if (((Boss03*)temp_r4)->unk20 == 6) {
            BtlActor_PopPendingCommand(temp_r4);
        }
        return 1;
    }
    temp_r0 = BtlActor_PopPendingCommand(temp_r4);
    switch (temp_r0) { /* irregular */
        case ACTOR_CMD_DEFEAT:
            break;
        case ACTOR_CMD_KNOCKDOWN:
            if (((u32)(((Boss03*)temp_r4)->unk208 << 0x1E) >> 0x1F) == 0) {
                ((Boss03*)temp_r4)->unk38 = 0;
            } else {
                BtlCollision_SetDisabled(&((BattleEnemyActor*)temp_r4)->collider, 0);
                ((Boss03*)temp_r4)->unk54 = (s32)(((Boss03*)temp_r4)->unk54 & ~0x10000000);
                func_ov017_02137c18(temp_r4, func_ov017_02138ce0);
            }
            break;
        case ACTOR_CMD_FEAT:
            BtlCollision_SetDisabled(&((BattleEnemyActor*)temp_r4)->collider, 0);
            temp_r0_2                 = (((Boss03*)temp_r4)->unk54 & ~0x10000000) | 1;
            ((Boss03*)temp_r4)->unk54 = temp_r0_2;
            if (temp_r0_2 == 0) {
                func_ov017_02137c18(temp_r4, func_ov017_02138e44);
            }
            break;
    }
    if ((gBattle->state == BATTLE_STATE_FIGHT) && (BtlEnmMgr_IsPausedForSpecial(temp_r4) == 0)) {
        func_ov017_02139500(temp_r4, 0);
    }
    if (((Boss03*)temp_r4)->unk210 != -1) {
        ((Boss03*)temp_r4)->unk214 = (s32)(((Boss03*)temp_r4)->unk214 + 1);
    }
    temp_r1 = ((Boss03*)temp_r4)->unk200 - ((Boss03*)temp_r4)->unk6C;
    if ((s32)temp_r1 > 0) {
        *temp_r5 += temp_r1;
    }
    ((Boss03*)temp_r4)->unk200 = (s16)((Boss03*)temp_r4)->unk6C;
    temp_r1_2                  = ((Boss03*)temp_r4)->unk1C8;
    if (temp_r1_2 != NULL) {
        temp_r1_2(temp_r4);
    }
    BtlEnmAi_UpdateMain((BattleEnemyActor*)temp_r4);
    return ((Boss03*)temp_r4)->unk1CC;
}

static s32 BtlBoss03_02_UG_Render(TaskPool* pool, Task* task, void* args) {
    s32   temp_r1;
    s32   var_z;
    void* temp_r4;

    temp_r4 = ((Boss03*)task->data)->unk18;
    temp_r1 = ((Boss03*)temp_r4)->unk210;
    var_z   = temp_r1 == -1;
    if (temp_r1 != -1) {
        var_z = ((Boss03*)temp_r4)->unk214 == 0;
    }
    if (var_z) {
        BtlEnmAi_Render(temp_r4);
    } else {
        BtlEnmAi_UpdateAffine(temp_r4);
        BtlHit_DrawSparkOnActor(temp_r4 + 0xE4, temp_r4);
    }
    return 1;
}

static s32 BtlBoss03_02_UG_Destroy(TaskPool* pool, Task* task, void* args) {
    void* temp_r4;

    temp_r4 = ((Boss03*)task->data)->unk18;
    BtlEnmAi_ReleaseMain(temp_r4);
    if (((Boss03*)temp_r4)->unk1FC == 0) {
        func_ov017_0213e074();
    }
    return 1;
}

static s32 BtlBoss03_02_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages data_ov017_02142754 = {
        .initialize = BtlBoss03_02_UG_Init,
        .update     = BtlBoss03_02_UG_Update,
        .render     = BtlBoss03_02_UG_Render,
        .cleanup    = BtlBoss03_02_UG_Destroy,
    };
    return data_ov017_02142754.iter[stage](pool, task, args);
}

static void func_ov017_021399dc(void* arg0, void (*arg1)(void*)) {
    BtlEnmAi_ResetState(arg0);
    ((Boss03*)arg0)->unk1C8 = arg1;
    ((Boss03*)arg0)->unk1C4 = 0;
    ((Boss03*)arg0)->unk1C0 = 0;
}

static void func_ov017_02139a04(void* arg0) {
    func_ov017_021399dc(arg0, func_ov017_02139d14);
    ((Boss03*)arg0)->unk1F8 = (s16)(((Boss03*)arg0)->unk1F8 + 1);
    if (((Boss03*)arg0)->unk1F8 != 3) {
        return;
    }
    func_ov017_0213acc8(arg0, 3);
    ((Boss03*)arg0)->unk1F8 = 0;
}

static void func_ov017_02139a50(void* arg0) {
    s32 temp_r0;

    if ((s32)((Boss03*)arg0)->unk1E8 >= 2) {
        ((Boss03*)arg0)->unk1E8 = 0;
        func_ov017_021399dc(arg0, func_ov017_0213a01c);
        return;
    }
    temp_r0 = RNG_Next(0x64);
    if ((s32)((Boss03*)arg0)->unk30 < 0) {
        func_ov017_021399dc(arg0, func_ov017_02139de0);
    } else if (temp_r0 < 0x41) {
        func_ov017_021399dc(arg0, func_ov017_02139de0);
    } else {
        func_ov017_021399dc(arg0, func_ov017_02139f1c);
    }
    ((Boss03*)arg0)->unk1F8 = 0;
}

static void func_ov017_02139ae0(void* arg0) {
    if (((Boss03*)arg0)->unk1C0 == 0) {
        gBattle->goal           = BATTLE_GOAL_SCRIPTED;
        ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
    }
    if (BtlEnmAi_UpdateEntrance(arg0) != 0) {
        return;
    }
    func_ov017_021399dc(arg0, func_ov017_02139b40);
}

static void func_ov017_02139b40(void* arg0) {
    s16 temp_r2;
    u32 temp_r0;

    BtlEnmAi_FacePartner(arg0);
    if (((Boss03*)arg0)->unk1EA == 2) {
        func_ov017_021399dc(arg0, func_ov017_02139c54);
        return;
    }
    if (func_ov017_0213ef4c() > 0) {
        func_ov017_021399dc(arg0, func_ov017_0213a458);
        return;
    }
    if (((Boss03*)arg0)->unk1C0 == 0) {
        ((Boss03*)arg0)->unk1C2 = BtlEnmAi_RollIdleTime(arg0);
        if (((Boss03*)arg0)->unk1EA == 1) {
            temp_r0                 = ((Boss03*)arg0)->unk1C2 * 3;
            ((Boss03*)arg0)->unk1C2 = (s16)((s32)(temp_r0 + (temp_r0 >> 0x1F)) >> 1);
        }
        ((Boss03*)arg0)->unk54 = (s32)(((Boss03*)arg0)->unk54 & ~0x40000000);
    }
    func_ov017_0213a7a0(arg0, ((Boss03*)arg0)->unk1C0);
    temp_r2 = ((Boss03*)arg0)->unk1C0;
    if ((s32)temp_r2 >= (s32)((Boss03*)arg0)->unk1C2) {
        if (BtlEnmAi_RollAttack(arg0) != 0) {
            func_ov017_02139a50(arg0);
            return;
        }
        if (func_ov017_0213ad4c(arg0, 3) != 0) {
            func_ov017_02139a04(arg0);
            return;
        }
        ((Boss03*)arg0)->unk1C0 = 1;
        return;
    }
    ((Boss03*)arg0)->unk1C0 = (s16)(temp_r2 + 1);
}

static void func_ov017_02139c54(void* arg0) {
    if (((Boss03*)arg0)->unk1C0 == 0) {
        BtlSprite_Release(arg0 + 0x84);
        func_ov017_02140a8c(1, arg0 + 0x84, 8, 0);
        BtlSprite_SetAnimFromTable(arg0 + 0x84, 2, 0);
        ((Boss03*)arg0)->unk54 = (s32)(((Boss03*)arg0)->unk54 & ~0x40000000);
    }
    if (func_ov017_0213ef4c() > 0) {
        func_ov017_021399dc(arg0, func_ov017_0213a458);
        return;
    }
    if (((Boss03*)arg0)->unk1EA != 2) {
        if (func_ov017_0213ef4c() > 0) {
            func_ov017_021399dc(arg0, func_ov017_0213a458);
            return;
        }
        func_ov017_021399dc(arg0, func_ov017_02139b40);
        return;
    }
    ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
}

static void func_ov017_02139d14(void* arg0) {
    s16 temp_r2;

    temp_r2 = ((Boss03*)arg0)->unk1C4;
    switch (temp_r2) { /* irregular */
        case 0:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                ((Boss03*)arg0)->unk54  = (s32)(((Boss03*)arg0)->unk54 | 0x40000000);
                ((Boss03*)arg0)->unk1FA = (u8)(((Boss03*)arg0)->unk1FA & ~8);
            }
            if (func_ov017_0213a818(arg0, ((Boss03*)arg0)->unk1C0) == 0) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 1;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 1:
            if (func_ov017_0213a8e0(arg0, ((Boss03*)arg0)->unk1C0) == 0) {
                func_ov017_021399dc(arg0, func_ov017_02139b40);
                ((Boss03*)arg0)->unk1FA = (u8)(((Boss03*)arg0)->unk1FA | 8);
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
    }
}

static void func_ov017_02139de0(void* arg0) {
    s16 temp_r0;
    s16 temp_r2;

    temp_r2 = ((Boss03*)arg0)->unk1C4;
    switch (temp_r2) { /* irregular */
        case 0:
            temp_r0 = ((Boss03*)arg0)->unk1C0;
            if (temp_r0 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r0 + 1);
                if ((func_ov017_0213ada0() != 0) && (((Boss03*)arg0)->unk30 != 0)) {
                    /* Duplicate return node #11. Try simplifying control flow for better match */
                    func_ov017_021399dc(arg0, func_ov017_02139d14);
                    return;
                }
                if ((func_ov017_0213ada0() == 0) && (((Boss03*)arg0)->unk30 == 0)) {
                    func_ov017_021399dc(arg0, func_ov017_02139d14);
                    return;
                }
                ((Boss03*)arg0)->unk54 = (s32)(((Boss03*)arg0)->unk54 & ~0x40000000);
                goto block_13;
            }
        block_13:
            if (BtlEnmAi_UpdateFlash(arg0) != 0) {
                return;
            }
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 1;
            return;
        case 1:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                ((Boss03*)arg0)->unk1E8 = (s16)(((Boss03*)arg0)->unk1E8 + 1);
                BtlEnmAi_FacePartner(arg0);
                BtlSe_PlayPanned(SEIDX_MINAMI_N_BTL_ATCM03, BtlStage_ToScreenX(1, ((Boss03*)arg0)->unk28));
                BtlSe_PlayPanned(SEIDX_SE_B007_KINNKYORI_KOUGEKI_S, BtlStage_ToScreenX(1, ((Boss03*)arg0)->unk28));
            }
            if (func_ov017_0213a9cc(arg0, ((Boss03*)arg0)->unk1C0) == 0) {
                func_ov017_021399dc(arg0, func_ov017_02139b40);
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
    }
}

static void func_ov017_02139f1c(void* arg0) {
    s16 temp_r0;
    s16 temp_r2;

    temp_r2 = ((Boss03*)arg0)->unk1C4;
    switch (temp_r2) { /* irregular */
        case 0:
            temp_r0 = ((Boss03*)arg0)->unk1C0;
            if (temp_r0 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r0 + 1);
                ((Boss03*)arg0)->unk54  = (s32)(((Boss03*)arg0)->unk54 & ~0x40000000);
            }
            if (BtlEnmAi_UpdateFlash(arg0) != 0) {
                return;
            }
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 1;
            return;
        case 1:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                ((Boss03*)arg0)->unk1E8 = (s16)(((Boss03*)arg0)->unk1E8 + 1);
                BtlEnmAi_FacePartner(arg0);
                BtlSe_PlayPanned(SEIDX_MINAMI_N_BTL_ATCM04, BtlStage_ToScreenX(1, ((Boss03*)arg0)->unk28));
                BtlSe_PlayPanned(SEIDX_SE_B007_KINNKYORI_KOUGEKI_L, BtlStage_ToScreenX(1, ((Boss03*)arg0)->unk28));
            }
            if (func_ov017_0213ab24(arg0, ((Boss03*)arg0)->unk1C0) == 0) {
                func_ov017_021399dc(arg0, func_ov017_02139b40);
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
    }
}

static void func_ov017_0213a01c(void* arg0) {
    f32   var_r0_2;
    s16   temp_r0;
    s16   temp_r0_2;
    s16   temp_r0_3;
    s16   temp_r0_7;
    s16   temp_r2;
    s16   temp_r2_2;
    s16   temp_r2_3;
    s32   temp_r0_5;
    s32   var_r0;
    s32   var_r0_3;
    s32   var_r0_4;
    u8    temp_r0_4;
    void* temp_r0_6;

    temp_r0 = ((Boss03*)arg0)->unk1C4;
    switch (temp_r0) {
        default:
            return;
        case 0:
            temp_r0_2 = ((Boss03*)arg0)->unk1C0;
            if (temp_r0_2 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r0_2 + 1);
                ((Boss03*)arg0)->unk54  = (s32)(((Boss03*)arg0)->unk54 & ~0x40000000);
                ((Boss03*)arg0)->unk1FA = (u8)(((Boss03*)arg0)->unk1FA & ~8);
            }
            if (BtlEnmAi_UpdateFlash(arg0) != 0) {
                return;
            }
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 1;
            return;
        case 1:
            temp_r0_3 = ((Boss03*)arg0)->unk1C0;
            if (temp_r0_3 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r0_3 + 1);
                BtlSprite_Release(arg0 + 0x84);
                func_ov017_02140a8c(1, arg0 + 0x84, 9, 0);
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 0xC, 1);
                BtlSe_PlayPanned(SEIDX_MINAMI_N_BTL_FB06, BtlStage_ToScreenX(1, ((Boss03*)arg0)->unk28));
                BtlSe_PlayPanned(SEIDX_SE_B007_BLION_TOSSHIN_KOUGEKI, BtlStage_ToScreenX(1, ((Boss03*)arg0)->unk28));
            }
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) == 0) {
                return;
            }
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 2;
            return;
        case 2:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 0xD, 0);
                if ((s32)((Boss03*)arg0)->unk28 < (s32)(func_ov003_020cb744(1) >> 1)) {
                    var_r0 = func_ov003_020cb764(0) + 0x20000;
                } else {
                    var_r0 = func_ov003_020cb764(0) - 0x20000;
                }
                ((Boss03*)arg0)->unk1D0 = var_r0;
                ((Boss03*)arg0)->unk1D4 = (s32)((Boss03*)arg0)->unk2C;
                ((Boss03*)arg0)->unk1D8 = (s32)((Boss03*)arg0)->unk30;
                ((Boss03*)arg0)->unk1C2 = func_ov017_0213ac5c(arg0, 0x8000);
                ((Boss03*)arg0)->unk1F4 = BtlBoss03_EffRush_CreateTask(arg0);
            }
            temp_r0_4 = ((Boss03*)BtlHit_GetAttackInfo(0xFD))->unk7;
            temp_r0_5 = temp_r0_4 << 0xC;
            if (temp_r0_4 != 0) {
                var_r0_2 = 0.5f + (f32)temp_r0_5;
            } else {
                var_r0_2 = (f32)temp_r0_5 - 0.5f;
            }
            BtlEnmAi_AttackAt(0xFDU, arg0, ((Boss03*)arg0)->unk28, ((Boss03*)arg0)->unk2C,
                              ((Boss03*)arg0)->unk30 - (s32)var_r0_2);
            temp_r2 = ((Boss03*)arg0)->unk1C0;
            if ((s32)temp_r2 < (s32)((Boss03*)arg0)->unk1C2) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r2 + 1);
                return;
            }
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 3;
            return;
        case 3:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 0xE, 1);
                if (((Boss03*)arg0)->unk24 == 0) {
                    var_r0_3 = func_ov003_020cb764(0) - 0x40000;
                } else {
                    var_r0_3 = func_ov003_020cb764(0) + 0x40000;
                }
                ((Boss03*)arg0)->unk1D0 = var_r0_3;
                ((Boss03*)arg0)->unk1D4 = (s32)((Boss03*)arg0)->unk2C;
                ((Boss03*)arg0)->unk1D8 = (s32)((Boss03*)arg0)->unk30;
                ((Boss03*)arg0)->unk1C2 = func_ov017_0213ac5c(arg0, 0x4000);
                EasyTask_ValidateTaskId(&gBattle->subPool, arg0 + 0x1F4);
                temp_r0_6 = EasyTask_GetTaskById(&gBattle->subPool, ((Boss03*)arg0)->unk1F4);
                if (temp_r0_6 != NULL) {
                    ((Boss03*)temp_r0_6)->unk4 = (u16)(((Boss03*)temp_r0_6)->unk4 | 0x10);
                }
            }
            temp_r2_2 = ((Boss03*)arg0)->unk1C0;
            if ((s32)temp_r2_2 < (s32)((Boss03*)arg0)->unk1C2) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r2_2 + 1);
                return;
            }
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 4;
            return;
        case 4:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 0xF, 0);
                if (((Boss03*)arg0)->unk24 == 0) {
                    var_r0_4 = func_ov003_020cb764(0) - 0x50000;
                } else {
                    var_r0_4 = func_ov003_020cb764(0) + 0x50000;
                }
                ((Boss03*)arg0)->unk1D0 = var_r0_4;
                ((Boss03*)arg0)->unk1D4 = (s32)((Boss03*)arg0)->unk2C;
                ((Boss03*)arg0)->unk1D8 = (s32)((Boss03*)arg0)->unk30;
                ((Boss03*)arg0)->unk1C2 = func_ov017_0213ac5c(arg0, 0x2000);
            }
            temp_r2_3 = ((Boss03*)arg0)->unk1C0;
            if ((s32)temp_r2_3 < (s32)((Boss03*)arg0)->unk1C2) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r2_3 + 1);
                return;
            }
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 5;
            ((Boss03*)arg0)->unk28  = (s32)((Boss03*)arg0)->unk1D0;
            ((Boss03*)arg0)->unk1E4 = 0;
            ((Boss03*)arg0)->unk1E0 = 0;
            ((Boss03*)arg0)->unk1DC = 0;
            return;
        case 5:
            temp_r0_7 = ((Boss03*)arg0)->unk1C0;
            if (temp_r0_7 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r0_7 + 1);
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 0x10, 1);
            }
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) == 0) {
                return;
            }
            func_ov017_021399dc(arg0, func_ov017_02139b40);
            ((Boss03*)arg0)->unk1FA = (u8)(((Boss03*)arg0)->unk1FA | 8);
            return;
    }
}

static void func_ov017_0213a458(void* arg0) {
    if (((Boss03*)arg0)->unk1C0 == 0) {
        BtlSprite_Release(arg0 + 0x84);
        func_ov017_02140a8c(1, arg0 + 0x84, 9, 0);
        BtlSprite_SetAnimFromTable(arg0 + 0x84, 0xB, 1);
        ((Boss03*)arg0)->unk54  = (s32)(((Boss03*)arg0)->unk54 | 0x40000000);
        ((Boss03*)arg0)->unk1FA = (u8)(((Boss03*)arg0)->unk1FA & ~8);
    }
    if ((((Boss03*)arg0)->unk9A == 0xD) && (((Boss03*)arg0)->unk8C == 1)) {
        if (func_ov017_0213ef4c() > 0) {
            do {
                func_ov017_02140cbc(arg0);
            } while (func_ov017_0213ef4c() > 0);
        }
    }
    if (((Boss03*)arg0)->unk1C0 == 0x16) {
        BtlSe_PlayPanned(SEIDX_SE_B005_BADGE_NAGE01, BtlStage_ToScreenX(1, ((Boss03*)arg0)->unk28));
    }
    if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
        func_ov017_021399dc(arg0, func_ov017_02139b40);
        ((Boss03*)arg0)->unk1FA = (u8)(((Boss03*)arg0)->unk1FA & ~8);
        return;
    }
    ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
}

static void func_ov017_0213a558(void* arg0) {
    s16 temp_r1 = ((Boss03*)arg0)->unk1C4;

    switch (temp_r1) { /* irregular */
        case 0:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                BtlSprite_Release(arg0 + 0x84);
                func_ov017_02140a8c(1, arg0 + 0x84, 0xB, 0);
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 2, 1);
                ((Boss03*)arg0)->unk54  = (s32)(((Boss03*)arg0)->unk54 | 0x40000000);
                ((Boss03*)arg0)->unk1FA = (u8)(((Boss03*)arg0)->unk1FA & ~8);
            }
            EasyFade_FadeBothDisplays(0, 0, 0x1000);
            if (((s32)((Boss03*)arg0)->unk1C0 > 0) && (EasyFade_IsFading() == 0)) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 1;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 1:
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) == 0) {
                return;
            }
            func_ov017_021399dc(arg0, func_ov017_02139b40);
            if ((s32)((Boss03*)arg0)->unk6C <= 0) {
                ((Boss03*)arg0)->unk54 = (s32)(((Boss03*)arg0)->unk54 | 0x2000);
                BtlEnmAi_Defeat(arg0);
            }
            ((Boss03*)arg0)->unk1FA = (u8)(((Boss03*)arg0)->unk1FA | 8);
            return;
    }
}

static void func_ov017_0213a674(void* arg0) {
    s16   temp_r0;
    void* temp_r4;

    temp_r0 = ((Boss03*)arg0)->unk1C0;
    temp_r4 = ((Boss03*)arg0)->unk188;
    if (temp_r0 == 0) {
        ((Boss03*)arg0)->unk1C0 = (s16)(temp_r0 + 1);
        BtlSprite_Release(arg0 + 0x84);
        func_ov017_02140a8c(1, arg0 + 0x84, 8, 0);
        BtlSprite_SetAnimFromTable(arg0 + 0x84, 1, 1);
        ((Boss03*)arg0)->unk1E4 = 0;
        ((Boss03*)arg0)->unk1E0 = 0;
        ((Boss03*)arg0)->unk1DC = 0;
    }
    if (BtlEnmAi_UpdateSubDefeat(arg0) == 0) {
        gBattle->flags           = (s32)(gBattle->flags | BATTLE_FLAG_SCRIPTED_GOAL_MET);
        ((Boss03*)temp_r4)->unk4 = 1;
        ((Boss03*)arg0)->unk1CC  = 0;
        return;
    }
    ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
}

static void func_ov017_0213a728(void* arg0) {
    s16 temp_r0;

    temp_r0 = ((Boss03*)arg0)->unk1C0;
    if (temp_r0 == 0) {
        ((Boss03*)arg0)->unk1C0 = (s16)(temp_r0 + 1);
        BtlSprite_Release(arg0 + 0x84);
        func_ov017_02140a8c(1, arg0 + 0x84, 8, 0);
        ((Boss03*)arg0)->unk1E4 = 0;
        ((Boss03*)arg0)->unk1E0 = 0;
        ((Boss03*)arg0)->unk1DC = 0;
    }
    if (BtlEnmAi_UpdateSpecialWait(arg0, 0, 0) != 0) {
        return;
    }
    func_ov017_021399dc(arg0, func_ov017_02139b40);
}

static s32 func_ov017_0213a7a0(void* arg0, s16 arg1) {
    if (arg1 == -1) {
        return 0;
    }
    if (arg1 == 0) {
        BtlSprite_Release(arg0 + 0x84);
        func_ov017_02140a8c(1, arg0 + 0x84, 8, 0);
        if (((Boss03*)arg0)->unk1EA == 0) {
            BtlSprite_SetAnimFromTable(arg0 + 0x84, 1, 0);
        } else {
            BtlSprite_SetAnimFromTable(arg0 + 0x84, 0, 0);
        }
    }
    return 1;
}

static s32 func_ov017_0213a818(void* arg0, s16 arg1) {
    if (arg1 == 0) {
        ((Boss03*)arg0)->unk54 = (s32)(((Boss03*)arg0)->unk54 | 0x10);
        BtlCollision_SetDisabled(arg0 + 0x144, 1);
        BtlSprite_Release(arg0 + 0x84);
        func_ov017_02140a8c(1, arg0 + 0x84, 0xB, 0);
        BtlSprite_SetAnimFromTable(arg0 + 0x84, 0, 1);
        if (gBattle->lockOnTarget == arg0) {
            gBattle->lockOnTarget = 0;
        }
        BtlSe_PlayPanned(SEIDX_SE_B006_KUUKANN_TENNI_DISAPPEAR, BtlStage_ToScreenX(1, ((Boss03*)arg0)->unk28));
    }
    if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
        ((Boss03*)arg0)->unk18C = (u16)(((Boss03*)arg0)->unk18C | 1);
        return 0;
    }
    ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
    return 1;
}

static s32 func_ov017_0213a8e0(void* arg0, s16 arg1) {
    s32 var_r0;

    if (arg1 == 0) {
        ((Boss03*)arg0)->unk18C = (u16)(((Boss03*)arg0)->unk18C & ~1);
        func_ov017_021302f0(arg0);
        if (func_ov017_0213ada0() != 0) {
            var_r0 = 0;
        } else {
            var_r0 = -0x40000;
        }
        ((Boss03*)arg0)->unk30 = var_r0;
        BtlEnmAi_FacePartner(arg0);
        BtlSprite_Release(arg0 + 0x84);
        func_ov017_02140a8c(1, arg0 + 0x84, 0xB, 0);
        BtlSprite_SetAnimFromTable(arg0 + 0x84, 1, 1);
        BtlSe_PlayPanned(SEIDX_SE_B006_KUUKANN_TENNI_APPEAR, BtlStage_ToScreenX(1, ((Boss03*)arg0)->unk28));
        ((Boss03*)arg0)->unk1AC = (s32)((Boss03*)arg0)->unk28;
        ((Boss03*)arg0)->unk1B0 = (s32)((Boss03*)arg0)->unk2C;
        ((Boss03*)arg0)->unk1B4 = (s32)((Boss03*)arg0)->unk30;
    }
    if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
        BtlCollision_SetDisabled(arg0 + 0x144, 0);
        ((Boss03*)arg0)->unk54 = (s32)(((Boss03*)arg0)->unk54 & ~0x10);
        return 0;
    }
    ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
    return 1;
}

static s32 func_ov017_0213a9cc(void* arg0, s16 arg1) {
    f32 var_r0;
    s16 temp_r0;
    s32 temp_r0_3;
    s32 var_r4;
    u8  temp_r0_2;

    var_r4 = -0x40000;
    if (arg1 == 0) {
        BtlSprite_Release(arg0 + 0x84);
        func_ov017_02140a8c(1, arg0 + 0x84, 0xC, 0);
        BtlSprite_SetAnimFromTable(arg0 + 0x84, 3, 1);
    }
    temp_r0 = ((Boss03*)arg0)->unkC8;
    if (((Boss03*)arg0)->unk24 == 1) {
        var_r4 = 0x40000;
    }
    switch (temp_r0) { /* irregular */
        case 3:
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 4, 1);
            }
        default:
            return 1;
        case 4:
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 5, 1);
            }
            temp_r0_2 = ((Boss03*)BtlHit_GetAttackInfo(0xF9))->unk7;
            temp_r0_3 = temp_r0_2 << 0xC;
            if (temp_r0_2 != 0) {
                var_r0 = 0.5f + (f32)temp_r0_3;
            } else {
                var_r0 = (f32)temp_r0_3 - 0.5f;
            }
            BtlEnmAi_AttackAt(0xF90000U >> 0x10, arg0, ((Boss03*)arg0)->unk28 + var_r4, ((Boss03*)arg0)->unk2C,
                              ((Boss03*)arg0)->unk30 - (s32)var_r0);
            /* Duplicate return node #18. Try simplifying control flow for better match */
            return 1;
        case 5:
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                func_ov017_0213a7a0(arg0, 0);
                return 0;
            }
            /* Duplicate return node #18. Try simplifying control flow for better match */
            return 1;
    }
}

static s32 func_ov017_0213ab24(void* arg0, s32 arg1) {
    s16 temp_r0;
    s32 var_r5;

    var_r5 = -0x40000;
    func_ov003_020cc750(1);
    if (((Boss03*)arg0)->unk24 == 1) {
        var_r5 = 0x40000;
    }
    if (arg1 == 0) {
        BtlSprite_Release(arg0 + 0x84);
        func_ov017_02140a8c(1, arg0 + 0x84, 0xD, 0);
        BtlSprite_SetAnimFromTable(arg0 + 0x84, 3, 1);
    }
    temp_r0 = ((Boss03*)arg0)->unkC8;
    switch (temp_r0) { /* irregular */
        case 3:
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 4, 1);
            }
        default:
            return 1;
        case 4:
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 5, 1);
            }
            if ((arg1 >= 8) && (arg1 <= 0x17)) {
                BtlHit_GetAttackInfo(0xFA);
                BtlEnmAi_AttackAt(0xFAU, arg0, ((Boss03*)arg0)->unk28 + var_r5, ((Boss03*)arg0)->unk2C,
                                  ((Boss03*)arg0)->unk30 - 0x20000);
            }
            /* Duplicate return node #17. Try simplifying control flow for better match */
            return 1;
        case 5:
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                func_ov017_0213a7a0(arg0, 0);
                return 0;
            }
            /* Duplicate return node #17. Try simplifying control flow for better match */
            return 1;
    }
}

static s16 func_ov017_0213ac5c(void* arg0, s32 arg1) {
    return func_ov003_020cb910(arg0 + 0x1DC, arg0 + 0x1E0, arg0 + 0x1E4, ((Boss03*)arg0)->unk28, ((Boss03*)arg0)->unk2C,
                               ((Boss03*)arg0)->unk30, ((Boss03*)arg0)->unk1D0, ((Boss03*)arg0)->unk1D4,
                               ((Boss03*)arg0)->unk1D8, arg1);
}

static void func_ov017_0213acb8(void* arg0, s32 arg1, s16 arg2) {
    ((Boss03*)(arg0 + (arg1 * 2)))->unk1EC = arg2;
}

static void func_ov017_0213acc8(void* arg0, s32 arg1) {
    s16 temp_r5;

    temp_r5 = *(s32*)((char*)&data_ov017_02142772 + (arg1 * 4));
    ((Boss03*)(arg0 + (arg1 * 2)))->unk1EC =
        (s16)(*(s32*)((char*)&data_ov017_02142770 + (arg1 * 4)) + ((0 - temp_r5) + RNG_Next((temp_r5 * 2) + 1)));
}

static void func_ov017_0213ad1c(void* arg0, s32 arg1) {
    s32*  temp_ip;
    s32   temp_r3;
    void* temp_r0;

    temp_ip = arg0 + 0x1EC;
    temp_r3 = arg1 * 2;
    temp_r0 = arg0 + (arg1 * 2);
    temp_ip[temp_r3]--;
    if ((s32)((Boss03*)temp_r0)->unk1EC < 0) {
        ((Boss03*)temp_r0)->unk1EC = 0;
    }
}

static s32 func_ov017_0213ad4c(void* arg0, s32 arg1) {
    if (((Boss03*)(arg0 + (arg1 * 2)))->unk1EC == 0) {
        return 1;
    }
    return 0;
}

static void func_ov017_0213ad68(void* arg0, s32 arg1) {
    ((Boss03*)(arg0 + (arg1 * 2)))->unk1EC = 0;
}

static void func_ov017_0213ad7c(void* arg0) {
    u8 temp_r0;
    u8 var_r0;

    temp_r0 = ((Boss03*)arg0)->unk1FA;
    if (func_ov017_0213eeb8() == 1) {
        var_r0 = temp_r0 | 4;
    } else {
        var_r0 = temp_r0 | 2;
    }
    ((Boss03*)arg0)->unk1FA = var_r0;
}

static s32 func_ov017_0213ada0(void) {
    if (gBattle->partner->position.z > -0x20000) {
        return 1;
    }
    return 0;
}

static s32 BtlBoss03_03_RG_Init(TaskPool* pool, Task* task, void* args) {
    s32   var_r4;
    void* temp_r4;
    void* temp_r5;

    temp_r5 = ((Boss03*)task->data)->unk18;
    temp_r4 = func_ov003_020cb42c(1, 0x2C, 0);
    MI_CpuSet(temp_r5, 0, 0x1FC);
    BtlEnmMgr_InitActor(temp_r5, args);
    BtlEnmAi_LoadSubSprite(temp_r5);
    BtlEnmAi_FacePartner(temp_r5);
    func_ov017_0213ed98((s32)func_ov017_0213ad7c, (s32)temp_r5);
    ((Boss03*)temp_r5)->unk54 = (s32)(((Boss03*)temp_r5)->unk54 | 0x20);
    func_ov003_020cb520(temp_r5, 0);
    ((Boss03*)temp_r5)->unk1CC = 1;
    ((Boss03*)temp_r5)->unk1FA = (u8)(((Boss03*)temp_r5)->unk1FA & ~1);
    if (gBattle->state == BATTLE_STATE_SETUP) {
        func_ov017_021302f0(temp_r5);
        func_ov017_021399dc(temp_r5, func_ov017_02139ae0);
    } else {
        ((Boss03*)temp_r5)->unk6C = (s16)((Boss03*)temp_r4)->unk6C;
        func_ov017_021399dc(temp_r5, func_ov017_0213a558);
        ((Boss03*)temp_r5)->unk28 = (s32)((Boss03*)temp_r4)->unk28;
        ((Boss03*)temp_r5)->unk2C = (s32)((Boss03*)temp_r4)->unk2C;
        ((Boss03*)temp_r5)->unk30 = (s32)((Boss03*)temp_r4)->unk30;
    }
    var_r4 = 0;
    do {
        func_ov017_0213acc8(temp_r5, var_r4);
        var_r4 += 1;
    } while (var_r4 < 4);
    ((Boss03*)temp_r5)->unk62 = 0x32;
    return 1;
}

static s32 BtlBoss03_03_RG_Update(TaskPool* pool, Task* task, void* args) {
    void (*temp_r1_2)(void*);
    s16   temp_r0_4;
    s32   temp_r0;
    s32   temp_r0_2;
    s32   var_r5;
    u8    temp_r0_3;
    u8    temp_r1;
    void* temp_r4;

    temp_r4                    = ((Boss03*)task->data)->unk18;
    ((Boss03*)temp_r4)->unk188 = ((Boss03*)((Boss03*)temp_r4)->unk184)->unk188;
    if (BtlEnmMgr_IsPausedForSpecial(temp_r4) != 0) {
        if (((Boss03*)temp_r4)->unk20 == 6) {
            BtlActor_PopPendingCommand(temp_r4);
        }
        return 1;
    }
    if ((((u32)(((Boss03*)temp_r4)->unk1FA << 0x1F) >> 0x1F) == 0) &&
        (func_ov003_020cb648((BattleEnemyActor*)temp_r4, 0xA) != 0))
    {
        ((Boss03*)temp_r4)->unk1FA = (u8)((((Boss03*)temp_r4)->unk1FA & ~1) | 1);
        BtlSe_PlayPanned(SEIDX_MINAMI_N_BTL_FB05, BtlStage_ToScreenX(1, ((Boss03*)temp_r4)->unk28));
    }
    temp_r0 = BtlActor_PopPendingCommand(temp_r4);
    switch (temp_r0) {         /* switch 1; irregular */
        case ACTOR_CMD_DEFEAT: /* switch 1 */
            BtlCollision_SetDisabled(&((BattleEnemyActor*)temp_r4)->collider, 1);
            func_ov017_021399dc(temp_r4, func_ov017_0213a674);
            break;
        case ACTOR_CMD_FEAT: /* switch 1 */
            temp_r0_2                 = ((Boss03*)temp_r4)->unk54 | 1;
            ((Boss03*)temp_r4)->unk54 = temp_r0_2;
            if (temp_r0_2 == 0) {
                func_ov017_021399dc(temp_r4, func_ov017_0213a728);
            }
            break;
    }
    if (((Boss03*)temp_r4)->unk1EA != 2) {
        temp_r0_3 = ((Boss03*)temp_r4)->unk1FA;
        if ((((u32)(temp_r0_3 << 0x1E) >> 0x1F) != 1) && (((u32)(temp_r0_3 << 0x1D) >> 0x1F) != 1)) {

        } else {
            ((Boss03*)temp_r4)->unk1EA = 1;
            func_ov017_0213ad68(temp_r4, 2);
        }
    }
    if ((gBattle->state == BATTLE_STATE_FIGHT) && (BtlEnmMgr_IsPausedForSpecial(temp_r4) == 0)) {
        var_r5 = 0;
        do {
            func_ov017_0213ad1c(temp_r4, var_r5);
            var_r5 += 1;
        } while (var_r5 < 4);
    }
    temp_r0_4 = ((Boss03*)temp_r4)->unk1EA;
    switch (temp_r0_4) { /* switch 2; irregular */
        case 0:          /* switch 2 */
            if (func_ov017_0213ad4c(temp_r4, 1) != 0) {
                func_ov017_0213acc8(temp_r4, 2);
                ((Boss03*)temp_r4)->unk1EA = 1;
                ((Boss03*)temp_r4)->unk62  = 0x32;
            }
            break;
        case 1: /* switch 2 */
            if (func_ov017_0213ad4c(temp_r4, 2) != 0) {
                temp_r1 = ((Boss03*)temp_r4)->unk1FA;
                if (((u32)(temp_r1 << 0x1E) >> 0x1F) == 1) {
                    ((Boss03*)temp_r4)->unk1FA = (u8)(temp_r1 & ~2);
                    func_ov017_0213acb8(temp_r4, 0, 0xF0);
                } else if (((u32)(temp_r1 << 0x1D) >> 0x1F) == 1) {
                    ((Boss03*)temp_r4)->unk1FA = (u8)(temp_r1 & ~4);
                    func_ov017_0213acb8(temp_r4, 0, 0x12C);
                } else {
                    func_ov017_0213acc8(temp_r4, 0);
                }
                ((Boss03*)temp_r4)->unk1EA = 2;
                ((Boss03*)temp_r4)->unk62  = 0x96;
            }
            break;
        case 2: /* switch 2 */
            if (func_ov017_0213ad4c(temp_r4, 0) != 0) {
                func_ov017_0213acc8(temp_r4, 1);
                ((Boss03*)temp_r4)->unk1EA = 0;
                ((Boss03*)temp_r4)->unk62  = 0x32;
            }
            break;
    }
    ((Boss03*)temp_r4)->unk28 = (s32)(((Boss03*)temp_r4)->unk28 + ((Boss03*)temp_r4)->unk1DC);
    ((Boss03*)temp_r4)->unk2C = (s32)(((Boss03*)temp_r4)->unk2C + ((Boss03*)temp_r4)->unk1E0);
    ((Boss03*)temp_r4)->unk30 = (s32)(((Boss03*)temp_r4)->unk30 + ((Boss03*)temp_r4)->unk1E4);
    temp_r1_2                 = ((Boss03*)temp_r4)->unk1C8;
    if (temp_r1_2 != NULL) {
        temp_r1_2(temp_r4);
    }
    BtlEnmAi_UpdateSub(temp_r4);
    return ((Boss03*)temp_r4)->unk1CC;
}

static s32 BtlBoss03_03_RG_Render(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_Render(((Boss03*)task->data)->unk18);
    return 1;
}

static s32 BtlBoss03_03_RG_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_ReleaseNoise(((Boss03*)task->data)->unk18);
    return 1;
}

static s32 BtlBoss03_03_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlBoss03_03_RG = {"Tsk_BtlBoss03_03_RG", BtlBoss03_03_RG_RunTask, 0x1FC};

static s32 BtlBoss03_03_RG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages data_ov017_02142780 = {
        .initialize = BtlBoss03_03_RG_Init,
        .update     = BtlBoss03_03_RG_Update,
        .render     = BtlBoss03_03_RG_Render,
        .cleanup    = BtlBoss03_03_RG_Destroy,
    };
    return data_ov017_02142780.iter[stage](pool, task, args);
}

static s32 BtlBoss03_03_UG_Init(TaskPool* pool, Task* task, void* args) {
    void* temp_r4;
    void* temp_r5;

    temp_r4 = ((Boss03*)task->data)->unk18;
    temp_r5 = func_ov003_020cb42c(0, 0x2C, 0);
    MI_CpuSet(temp_r4, 0, 0x1DC);
    ((Boss03*)temp_r4)->unk188 = (void*)(temp_r4 + 0x1D4);
    if (gBattle->state == BATTLE_STATE_SETUP) {
        func_ov017_0213df24(0);
        BtlBoss03_KindanMgr_CreateTask();
    }
    func_ov017_0213e088(8, 0);
    func_ov017_0213e17c(0xF, 0);
    func_ov017_0213e17c(0x10, 0);
    func_ov017_0213f20c(1);
    BtlEnmMgr_InitActor((BattleEnemyActor*)temp_r4, args);
    BtlEnmAi_LoadMainSprite((BattleEnemyActor*)temp_r4);
    ((Boss03*)temp_r4)->unk54 = (s32)(((Boss03*)temp_r4)->unk54 | 0x20);
    if (gBattle->state != BATTLE_STATE_SETUP) {
        ((Boss03*)temp_r4)->unk6C = (s16)((Boss03*)temp_r5)->unk6C;
    }
    ((Boss03*)temp_r4)->unk18C = (u16)(((Boss03*)temp_r4)->unk18C | 1);
    ((Boss03*)temp_r4)->unk54  = (s32)(((Boss03*)temp_r4)->unk54 | 0x10);
    BtlCollision_SetDisabled(&((BattleEnemyActor*)temp_r4)->collider, 1);
    BtlSprite_Release(temp_r4 + 0x84);
    ((Boss03*)temp_r4)->unk1CC = 1;
}

static s32 BtlBoss03_03_UG_Update(TaskPool* pool, Task* task, void* args) {
    void* temp_r4;
    void* temp_r5;

    temp_r4                                       = ((Boss03*)task->data)->unk18;
    temp_r5                                       = temp_r4 + 0x1D4;
    ((Boss03*)((Boss03*)temp_r4)->unk184)->unk188 = temp_r5;
    if (BtlEnmMgr_IsPausedForSpecial(temp_r4) != 0) {
        if (((Boss03*)temp_r4)->unk20 == 6) {
            BtlActor_PopPendingCommand(temp_r4);
        }
        return 1;
    }
    if (((Boss03*)temp_r5)->unk4 != 0) {
        ((Boss03*)temp_r5)->unk4   = 0;
        ((Boss03*)temp_r4)->unk1CC = 0;
        ((Boss03*)temp_r4)->unk54  = (s32)(((Boss03*)temp_r4)->unk54 | 4);
    }
    if ((s32)((Boss03*)temp_r4)->unk1D0 > func_ov017_02130630(0)) {
        ((Boss03*)temp_r4)->unk1D4 = 1;
    }
    ((Boss03*)temp_r4)->unk1D0 = (s16)func_ov017_02130630(0);
    return ((Boss03*)temp_r4)->unk1CC;
}

static s32 BtlBoss03_03_UG_Render(TaskPool* pool, Task* task, void* args) {
    return 1;
}

static s32 BtlBoss03_03_UG_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_ReleaseMain(((Boss03*)task->data)->unk18);
    func_ov017_0213e074();
    return 1;
}

/// MARK: BtlBoss03_03_UG
static s32 BtlBoss03_03_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlBoss03_03_UG = {"Tsk_BtlBoss03_03_UG", BtlBoss03_03_UG_RunTask, 0x1DC};

static s32 BtlBoss03_03_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages data_ov017_0214279c = {
        .initialize = BtlBoss03_03_UG_Init,
        .update     = BtlBoss03_03_UG_Update,
        .render     = BtlBoss03_03_UG_Render,
        .cleanup    = BtlBoss03_03_UG_Destroy,
    };
    return data_ov017_0214279c.iter[stage](pool, task, args);
}

static void func_ov017_0213b454(void* arg0, void (*arg1)(void*)) {
    BtlEnmAi_ResetState(arg0);
    ((Boss03*)arg0)->unk1C8 = arg1;
    ((Boss03*)arg0)->unk1C4 = 0;
    ((Boss03*)arg0)->unk1C0 = 0;
}

static void func_ov017_0213b47c(void* arg0) {
    func_ov017_0213b454(arg0, func_ov017_0213b6d0);
}

static void func_ov017_0213b490(void* arg0) {
    s32 temp_r4;
    u32 temp_r1;
    u8  temp_r2;
    void (*var_r1)(void*);

    temp_r2 = ((Boss03*)arg0)->unk200;
    temp_r1 = (u32)(temp_r2 << 0x1C) >> 0x1F;
    if (temp_r1 != 0) {
        ((Boss03*)arg0)->unk200 = (u8)(temp_r2 & ~8);
        func_ov017_0213b454(arg0, func_ov017_0213c60c);
        return;
    }
    temp_r4 = RNG_Next(0x64);
    if (func_ov017_0213d2f4(arg0) != 0) {
        if (temp_r4 < 0x1E) {
            var_r1 = func_ov017_0213b7c4;
        } else if (temp_r4 < 0x37) {
            var_r1 = func_ov017_0213b83c;
        } else if (temp_r4 < 0x55) {
            var_r1 = func_ov017_0213c60c;
        } else {
            var_r1 = func_ov017_0213c1d4;
        }
    } else if (temp_r4 < 0x28) {
        var_r1 = func_ov017_0213b7c4;
    } else if (temp_r4 < 0x46) {
        var_r1 = func_ov017_0213b83c;
    } else {
        var_r1 = func_ov017_0213c60c;
    }
    func_ov017_0213b454(arg0, var_r1);
}

static void func_ov017_0213b534(void* arg0) {
    if (((Boss03*)arg0)->unk1C0 == 0) {
        gBattle->goal           = BATTLE_GOAL_SCRIPTED;
        ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
    }
    if (BtlEnmAi_UpdateEntrance(arg0) != 0) {
        return;
    }
    func_ov017_0213b454(arg0, func_ov017_0213b594);
}

static void func_ov017_0213b594(void* arg0) {
    s16 temp_r2;
    u32 temp_r3;

    BtlEnmAi_FacePlayer(arg0);
    if (func_ov017_0213d27c(arg0, 0) != 0) {
        func_ov017_0213d1e0(arg0, 0);
        func_ov017_0213b454(arg0, func_ov017_0213b8cc);
        return;
    }
    if (((Boss03*)arg0)->unk1C0 == 0) {
        ((Boss03*)arg0)->unk1C2 = BtlEnmAi_RollIdleTime(arg0);
    }
    func_ov017_0213cd00(arg0, ((Boss03*)arg0)->unk1C0);
    if (((BtlTouch_GetTapped(ACTOR_KIND_ENEMY) == arg0) || (BtlTouch_GetDragged(ACTOR_KIND_ENEMY) == arg0) ||
         (BtlTouch_GetSlashed(ACTOR_KIND_ENEMY) == arg0) || (BtlTouch_GetRapidTapped(ACTOR_KIND_ENEMY) == arg0)) &&
        (func_ov003_020cb648(arg0, 0x28) != 0) && ((u32)RNG_Next(0x64) < 0x21U))
    {
        ((Boss03*)arg0)->unk200 = (u8)(((Boss03*)arg0)->unk200 | 8);
    }
    temp_r3 = (u32)(((Boss03*)arg0)->unk200 << 0x1C) >> 0x1F;
    if ((temp_r3 != 0) || (temp_r2 = ((Boss03*)arg0)->unk1C0, ((s32)temp_r2 >= (s32)((Boss03*)arg0)->unk1C2))) {
        if ((temp_r3 != 0) || (BtlEnmAi_RollAttack(arg0) != 0)) {
            func_ov017_0213b490(arg0);
            return;
        }
        func_ov017_0213b47c(arg0);
        return;
    }
    ((Boss03*)arg0)->unk1C0 = (s16)(temp_r2 + 1);
}

static void func_ov017_0213b6d0(void* arg0) {
    s32 var_r1;
    s16 temp_r2;
    s32 temp_r4;
    s32 temp_r6;

    temp_r6 = func_ov003_020cb744(0);
    temp_r2 = ((Boss03*)arg0)->unk1C4;
    temp_r4 = func_ov003_020cb7a4(0);
    switch (temp_r2) { /* irregular */
        case 0:
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 1;
            ((Boss03*)arg0)->unk1D0 = (s32)(RNG_Next((temp_r6 >> 0xC) + 1) << 0xC);
            ((Boss03*)arg0)->unk1D4 = (s32)(RNG_Next((temp_r4 >> 0xC) + 1) << 0xC);
            var_r1                  = 0;
            ((Boss03*)arg0)->unk1D8 = 0;
            if ((s32)((Boss03*)arg0)->unk1D0 > (s32)((Boss03*)arg0)->unk28) {
                var_r1 = 1;
            }
            BtlEnmAi_SetFacing(arg0, var_r1);
            return;
        case 1:
            if (func_ov017_0213cbcc(arg0, 1, ((Boss03*)arg0)->unk1C0) == 0) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 2;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 2:
            func_ov017_0213b454(arg0, func_ov017_0213b594);
            return;
    }
}

static void func_ov017_0213b7c4(void* arg0) {
    if (((Boss03*)arg0)->unk1C0 == 0) {
        BtlEnmAi_FacePlayer(arg0);
        BtlSe_PlayPanned(SEIDX_HANEKOMA_N_BTL_ATCS01, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
    }
    if (func_ov017_0213ced0(arg0, ((Boss03*)arg0)->unk1C0) == 0) {
        func_ov017_0213b454(arg0, func_ov017_0213b594);
        return;
    }
    ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
}

static void func_ov017_0213b83c(void* arg0) {
    if (((Boss03*)arg0)->unk1C0 == 0) {
        BtlEnmAi_FacePlayer(arg0);
        BtlSe_PlayPanned(SEIDX_HANEKOMA_N_BTL_ATCM01, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
        BtlSe_PlayPanned(SEIDX_SE_B006_KINNKYORI_KOUGEKI_L, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
    }
    if (func_ov017_0213cfec(arg0, ((Boss03*)arg0)->unk1C0) == 0) {
        func_ov017_0213b454(arg0, func_ov017_0213b594);
        return;
    }
    ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
}

static void func_ov017_0213b8cc(void* arg0) {
    s16   spA;
    s16   sp8;
    s32   var_r1;
    s16   temp_r0;
    s16   temp_r0_10;
    s16   temp_r0_13;
    s16   temp_r0_2;
    s16   temp_r0_3;
    s16   temp_r0_4;
    s16   temp_r0_6;
    s16   temp_r1;
    s32   temp_r0_11;
    s32   temp_r0_12;
    s32   temp_r0_5;
    s32   temp_r0_7;
    s32   temp_r0_8;
    s32   temp_r0_9;
    s32   temp_r2;
    s32   var_r0;
    s32   var_r0_2;
    s32   var_r0_3;
    s32   var_r0_4;
    s32   var_r0_5;
    s32   var_r0_6;
    s32   var_r0_7;
    s32   var_r0_8;
    s32   var_r0_9;
    void* temp_r4;

    temp_r1 = ((Boss03*)arg0)->unk1C4;
    temp_r4 = gBattle->player;
    switch (temp_r1) {
        default:
            return;
        case 0:
            temp_r0 = ((Boss03*)arg0)->unk1C0;
            if (temp_r0 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r0 + 1);
                BtlSprite_Release(arg0 + 0x84);
                func_ov017_02140a8c(0, arg0 + 0x84, 8, 1);
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 3, 1);
                ((Boss03*)arg0)->unk1FC = BtlBoss03_EffSign_CreateTask(arg0);
                BtlSe_PlayPanned(SEIDX_HANEKOMA_N_BTL_FB07, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
            }
            EasyTask_ValidateTaskId(&gBattle->mainPool, arg0 + 0x1FC);
            if (((Boss03*)arg0)->unk1FC != -1) {
                return;
            }
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 1;
            return;
        case 1:
            temp_r0_2 = ((Boss03*)arg0)->unk1C0;
            if (temp_r0_2 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r0_2 + 1);
                BtlSprite_Release(arg0 + 0x84);
                func_ov017_02140a8c(0, arg0 + 0x84, 9, 1);
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 2, 1);
                ((Boss03*)arg0)->unk1E8 = (s32)((Boss03*)arg0)->unk28;
                ((Boss03*)arg0)->unk1EC = (s32)((Boss03*)arg0)->unk2C;
                ((Boss03*)arg0)->unk1F0 = (s32)((Boss03*)arg0)->unk30;
                if (((Boss03*)arg0)->unk24 == 0) {
                    ((Boss03*)arg0)->unk1DC = -0x8000;
                } else {
                    ((Boss03*)arg0)->unk1DC = 0x8000;
                }
            }
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) == 0) {
                return;
            }
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 2;
            return;
        case 2:
            temp_r0_3 = ((Boss03*)arg0)->unk1C0;
            if (temp_r0_3 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r0_3 + 1);
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 3, 0);
                BtlBoss03_EffPosture_CreateTask(arg0);
                BtlCollision_SetDisabled(arg0 + 0x144, 1);
                ((Boss03*)arg0)->unk54 = (s32)(((Boss03*)arg0)->unk54 | 0x10000000);
            }
            ((Boss03*)arg0)->unk28 = (s32)(((Boss03*)arg0)->unk28 + ((Boss03*)arg0)->unk1DC);
            if (func_ov017_0213d298(arg0) != 0) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 3;
                return;
            }
            BtlStage_WorldToScreen(0, &spA, &sp8, ((Boss03*)arg0)->unk28, ((Boss03*)arg0)->unk2C, ((Boss03*)arg0)->unk30);
            var_r0 = func_ov003_020cc7c0(spA, sp8, 0x40);
            if ((var_r0 == 0) && (((temp_r2 = ((Boss03*)arg0)->unk24, (temp_r2 == 0)) && ((s32)spA > 0x80)) ||
                                  ((temp_r2 == 1) && ((s32)spA < 0x80))))
            {
                var_r0 = 1;
            }
            if (var_r0 != 0) {
                return;
            }
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 0xB;
            return;
        case 3:
            temp_r0_4 = ((Boss03*)arg0)->unk1C0;
            if (temp_r0_4 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r0_4 + 1);
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 4, 1);
                BtlSe_PlayPanned(SEIDX_SE_B006_TUKAMIKOUGEKI_01, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
            }
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 4;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 4:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 5, 1);
                BtlBoss03_EffCatch_CreateTask(arg0);
            }
            if ((((u32)(((Boss03*)arg0)->unk200 << 0x1F) >> 0x1F) == 0) && (func_ov003_020cc354(temp_r4) == 0) &&
                (func_ov017_0213d298(arg0) != 0))
            {
                ((Boss03*)arg0)->unk200 = (u8)((((Boss03*)arg0)->unk200 & ~1) | 1);
                func_ov003_020cc784(temp_r4, 0);
                BtlCollision_SetDisabled(arg0 + 0x144, 1);
                BtlActor_SetPendingCommand(temp_r4, ACTOR_CMD_KNOCKDOWN);
                ((Boss03*)temp_r4)->unk54 = (s32)(((Boss03*)temp_r4)->unk54 | 0x20000);
                gBattle->flags            = (s32)(gBattle->flags | BATTLE_FLAG_NO_LEVEL_UP);
                ((Boss03*)temp_r4)->unk10 = 0x12C;
                if (((Boss03*)arg0)->unk24 == 0) {
                    var_r0_2 = 1;
                } else {
                    var_r0_2 = 0;
                }
                ((Boss03*)temp_r4)->unk24 = var_r0_2;
                func_ov003_020cc784(temp_r4, 0);
                ((Boss03*)temp_r4)->unk38 = 0;
            }
            if (((u32)(((Boss03*)arg0)->unk200 << 0x1F) >> 0x1F) != 0) {
                temp_r0_5 = ((Boss03*)arg0)->unk28;
                if (((Boss03*)arg0)->unk24 == 0) {
                    var_r0_3 = temp_r0_5 - 0x48000;
                } else {
                    var_r0_3 = temp_r0_5 + 0x48000;
                }
                ((Boss03*)temp_r4)->unk28 = var_r0_3;
                ((Boss03*)temp_r4)->unk2C = (s32)((Boss03*)arg0)->unk2C;
                ((Boss03*)temp_r4)->unk30 = (s32)(((Boss03*)arg0)->unk30 - 0x20000);
            }
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 5;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 5:
            temp_r0_6 = ((Boss03*)arg0)->unk1C0;
            if (temp_r0_6 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r0_6 + 1);
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 6, 1);
                if (((u32)(((Boss03*)arg0)->unk200 << 0x1F) >> 0x1F) != 0) {
                    temp_r0_7 = ((Boss03*)arg0)->unk28;
                    if (((Boss03*)arg0)->unk24 == 0) {
                        var_r0_4 = temp_r0_7 - 0x18000;
                    } else {
                        var_r0_4 = temp_r0_7 + 0x18000;
                    }
                    ((Boss03*)temp_r4)->unk28 = var_r0_4;
                    ((Boss03*)temp_r4)->unk2C = (s32)((Boss03*)arg0)->unk2C;
                    ((Boss03*)temp_r4)->unk30 = (s32)(((Boss03*)arg0)->unk30 - 0x70000);
                }
            }
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) == 0) {
                return;
            }
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 6;
            return;
        case 6:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 7, 1);
                if (((u32)(((Boss03*)arg0)->unk200 << 0x1F) >> 0x1F) != 0) {
                    temp_r0_8 = ((Boss03*)arg0)->unk28;
                    if (((Boss03*)arg0)->unk24 == 0) {
                        var_r0_5 = temp_r0_8 - 0x18000;
                    } else {
                        var_r0_5 = temp_r0_8 + 0x18000;
                    }
                    ((Boss03*)temp_r4)->unk28 = var_r0_5;
                    ((Boss03*)temp_r4)->unk2C = (s32)((Boss03*)arg0)->unk2C;
                    ((Boss03*)temp_r4)->unk30 = (s32)(((Boss03*)arg0)->unk30 - 0x70000);
                }
            }
            if ((((u32)(((Boss03*)arg0)->unk200 << 0x1F) >> 0x1F) != 0) && (((Boss03*)arg0)->unk1C0 == 0xC)) {
                temp_r0_9 = ((Boss03*)arg0)->unk28;
                if (((Boss03*)arg0)->unk24 == 0) {
                    var_r0_6 = temp_r0_9 - 0x48000;
                } else {
                    var_r0_6 = temp_r0_9 + 0x48000;
                }
                ((Boss03*)temp_r4)->unk28 = var_r0_6;
                ((Boss03*)temp_r4)->unk2C = (s32)((Boss03*)arg0)->unk2C;
                ((Boss03*)temp_r4)->unk30 = (s32)(((Boss03*)arg0)->unk30 - 0x50000);
            }
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 7;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 7:
            temp_r0_10 = ((Boss03*)arg0)->unk1C0;
            if (temp_r0_10 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r0_10 + 1);
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 8, 1);
            }
            if (((u32)(((Boss03*)arg0)->unk200 << 0x1F) >> 0x1F) != 0) {
                temp_r0_11 = ((Boss03*)arg0)->unk28;
                if (((Boss03*)arg0)->unk24 == 0) {
                    var_r0_7 = temp_r0_11 - 0x48000;
                } else {
                    var_r0_7 = temp_r0_11 + 0x48000;
                }
                ((Boss03*)temp_r4)->unk28 = var_r0_7;
                ((Boss03*)temp_r4)->unk2C = (s32)((Boss03*)arg0)->unk2C;
                ((Boss03*)temp_r4)->unk30 = (s32)(((Boss03*)arg0)->unk30 - 0x20000);
                ((Boss03*)temp_r4)->unk38 = 0x20000;
                ((Boss03*)arg0)->unk200   = (u8)(((Boss03*)arg0)->unk200 & ~1);
                func_ov003_020cc784(temp_r4, 1);
                BtlCollision_SetDisabled(arg0 + 0x144, 0);
                ((Boss03*)temp_r4)->unk10 = 0;
                func_ov003_020cc784(temp_r4, 1);
                ((Boss03*)arg0)->unk204 = 0;
                func_ov017_0213e3a4();
                BtlBoss03_FailPly_CreateTask(arg0, temp_r4);
            }
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) == 0) {
                return;
            }
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 8;
            return;
        case 8:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 9, 1);
                func_ov017_0213d198(arg0, ((Boss03*)arg0)->unk28, ((Boss03*)arg0)->unk2C, ((Boss03*)arg0)->unk30);
                temp_r0_12 = ((Boss03*)arg0)->unk1D0;
                if (((Boss03*)arg0)->unk24 == 0) {
                    var_r0_8 = temp_r0_12 + 0x20000;
                } else {
                    var_r0_8 = temp_r0_12 - 0x20000;
                }
                ((Boss03*)arg0)->unk1D0 = var_r0_8;
                ((Boss03*)arg0)->unk1C2 = func_ov017_0213d13c(arg0, 0x4000);
            }
            ((Boss03*)arg0)->unk28 = (s32)(((Boss03*)arg0)->unk28 + ((Boss03*)arg0)->unk1DC);
            ((Boss03*)arg0)->unk2C = (s32)(((Boss03*)arg0)->unk2C + ((Boss03*)arg0)->unk1E0);
            ((Boss03*)arg0)->unk30 = (s32)(((Boss03*)arg0)->unk30 + ((Boss03*)arg0)->unk1E4);
            if (((s32)((Boss03*)arg0)->unk1C0 >= (s32)((Boss03*)arg0)->unk1C2) || (func_ov003_020cc300(arg0, 0) == 0)) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 9;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 9:
            temp_r0_13 = ((Boss03*)arg0)->unk1C0;
            if (temp_r0_13 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r0_13 + 1);
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 0xA, 1);
            }
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) == 0) {
                return;
            }
            func_ov017_0213b454(arg0, func_ov017_0213b594);
            BtlCollision_SetDisabled(arg0 + 0x144, 0);
            ((Boss03*)arg0)->unk54 = (s32)(((Boss03*)arg0)->unk54 & ~0x10000000);
            return;
        case 11:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                if ((s32)((Boss03*)arg0)->unk28 < (s32)((Boss03*)temp_r4)->unk28) {
                    var_r0_9 = BtlStage_ToWorldX(0, 0x40);
                } else {
                    var_r0_9 = BtlStage_ToWorldX(0, 0xC0);
                }
                func_ov017_0213d198(arg0, var_r0_9, ((Boss03*)arg0)->unk2C, ((Boss03*)arg0)->unk30);
                if ((s32)((Boss03*)arg0)->unk1D0 > (s32)((Boss03*)arg0)->unk28) {
                    var_r1 = 1;
                } else {
                    var_r1 = 0;
                }
                BtlEnmAi_SetFacing(arg0, var_r1);
            }
            if (func_ov017_0213cbcc(arg0, 0, ((Boss03*)arg0)->unk1C0) == 0) {
                func_ov017_0213b454(arg0, func_ov017_0213b594);
                ((Boss03*)arg0)->unk54 = (s32)(((Boss03*)arg0)->unk54 & ~0x10000000);
                BtlCollision_SetDisabled(arg0 + 0x144, 0);
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
    }
}

static void func_ov017_0213c1d4(void* arg0) {
    f32   var_r0;
    f32   var_r0_3;
    s16   temp_r0;
    s16   temp_r0_10;
    s16   temp_r0_4;
    s16   temp_r1;
    s16   temp_r2;
    s16   temp_r2_2;
    s16   temp_r2_3;
    s32   temp_r0_2;
    s32   temp_r0_3;
    s32   temp_r0_6;
    s32   temp_r0_7;
    s32   temp_r0_9;
    s32   var_r0_2;
    s32   var_r0_4;
    s32   var_r0_5;
    u8    temp_r0_5;
    void* temp_r0_8;

    temp_r0   = ((Boss03*)arg0)->unk70;
    temp_r0_2 = temp_r0 << 0xC;
    if ((s32)temp_r0 > 0) {
        var_r0 = 0.5f + (f32)temp_r0_2;
    } else {
        var_r0 = (f32)temp_r0_2 - 0.5f;
    }
    temp_r0_3 = (s32)var_r0;
    temp_r1   = ((Boss03*)arg0)->unk1C4;
    switch (temp_r1) {
        default:
            return;
        case 0:
            temp_r0_4 = ((Boss03*)arg0)->unk1C0;
            if (temp_r0_4 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r0_4 + 1);
                BtlSprite_Release(arg0 + 0x84);
                func_ov017_02140a8c(0, arg0 + 0x84, 9, 1);
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 0xC, 1);
                BtlSe_PlayPanned(SEIDX_HANEKOMA_N_BTL_ATCM04, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
                BtlSe_PlayPanned(SEIDX_SE_B007_BLION_TOSSHIN_KOUGEKI, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
                BtlEnmAi_FaceMainCentre(arg0);
            }
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) == 0) {
                return;
            }
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 1;
            return;
        case 1:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 0xD, 0);
                if (((Boss03*)arg0)->unk24 == 0) {
                    var_r0_2 = temp_r0_3 + 0x30000;
                } else {
                    var_r0_2 = (func_ov003_020cb744(0) - temp_r0_3) - 0x30000;
                }
                ((Boss03*)arg0)->unk1D0 = var_r0_2;
                ((Boss03*)arg0)->unk1D4 = (s32)((Boss03*)arg0)->unk2C;
                ((Boss03*)arg0)->unk1D8 = (s32)((Boss03*)arg0)->unk30;
                ((Boss03*)arg0)->unk1C2 = func_ov017_0213d13c(arg0, 0x8000);
                ((Boss03*)arg0)->unk1FC = BtlBoss03_EffRush_CreateTask(arg0);
            }
            ((Boss03*)arg0)->unk28 = (s32)(((Boss03*)arg0)->unk28 + ((Boss03*)arg0)->unk1DC);
            ((Boss03*)arg0)->unk2C = (s32)(((Boss03*)arg0)->unk2C + ((Boss03*)arg0)->unk1E0);
            ((Boss03*)arg0)->unk30 = (s32)(((Boss03*)arg0)->unk30 + ((Boss03*)arg0)->unk1E4);
            temp_r0_5              = ((Boss03*)BtlHit_GetAttackInfo(0xF7))->unk7;
            temp_r0_6              = temp_r0_5 << 0xC;
            if (temp_r0_5 != 0) {
                var_r0_3 = 0.5f + (f32)temp_r0_6;
            } else {
                var_r0_3 = (f32)temp_r0_6 - 0.5f;
            }
            BtlEnmAi_AttackAt(0xF7U, arg0, ((Boss03*)arg0)->unk28, ((Boss03*)arg0)->unk2C,
                              ((Boss03*)arg0)->unk30 - (s32)var_r0_3);
            temp_r2 = ((Boss03*)arg0)->unk1C0;
            if ((s32)temp_r2 < (s32)((Boss03*)arg0)->unk1C2) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r2 + 1);
                return;
            }
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 2;
            return;
        case 2:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 0xE, 1);
                temp_r0_7 = ((Boss03*)arg0)->unk28;
                if (((Boss03*)arg0)->unk24 == 0) {
                    var_r0_4 = temp_r0_7 - 0x20000;
                } else {
                    var_r0_4 = temp_r0_7 + 0x20000;
                }
                ((Boss03*)arg0)->unk1D0 = var_r0_4;
                ((Boss03*)arg0)->unk1D4 = (s32)((Boss03*)arg0)->unk2C;
                ((Boss03*)arg0)->unk1D8 = (s32)((Boss03*)arg0)->unk30;
                ((Boss03*)arg0)->unk1C2 = func_ov017_0213d13c(arg0, 0x4000);
                EasyTask_ValidateTaskId(&gBattle->mainPool, arg0 + 0x1FC);
                temp_r0_8 = EasyTask_GetTaskById(&gBattle->mainPool, ((Boss03*)arg0)->unk1FC);
                if (temp_r0_8 != NULL) {
                    ((Boss03*)temp_r0_8)->unk4 = (u16)(((Boss03*)temp_r0_8)->unk4 | 0x10);
                }
            }
            ((Boss03*)arg0)->unk28 = (s32)(((Boss03*)arg0)->unk28 + ((Boss03*)arg0)->unk1DC);
            ((Boss03*)arg0)->unk2C = (s32)(((Boss03*)arg0)->unk2C + ((Boss03*)arg0)->unk1E0);
            ((Boss03*)arg0)->unk30 = (s32)(((Boss03*)arg0)->unk30 + ((Boss03*)arg0)->unk1E4);
            temp_r2_2              = ((Boss03*)arg0)->unk1C0;
            if ((s32)temp_r2_2 < (s32)((Boss03*)arg0)->unk1C2) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r2_2 + 1);
                return;
            }
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 3;
            return;
        case 3:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 0xF, 0);
                temp_r0_9 = ((Boss03*)arg0)->unk28;
                if (((Boss03*)arg0)->unk24 == 0) {
                    var_r0_5 = temp_r0_9 - 0x10000;
                } else {
                    var_r0_5 = temp_r0_9 + 0x10000;
                }
                ((Boss03*)arg0)->unk1D0 = var_r0_5;
                ((Boss03*)arg0)->unk1D4 = (s32)((Boss03*)arg0)->unk2C;
                ((Boss03*)arg0)->unk1D8 = (s32)((Boss03*)arg0)->unk30;
                ((Boss03*)arg0)->unk1C2 = func_ov017_0213d13c(arg0, 0x2000);
            }
            ((Boss03*)arg0)->unk28 = (s32)(((Boss03*)arg0)->unk28 + ((Boss03*)arg0)->unk1DC);
            ((Boss03*)arg0)->unk2C = (s32)(((Boss03*)arg0)->unk2C + ((Boss03*)arg0)->unk1E0);
            ((Boss03*)arg0)->unk30 = (s32)(((Boss03*)arg0)->unk30 + ((Boss03*)arg0)->unk1E4);
            temp_r2_3              = ((Boss03*)arg0)->unk1C0;
            if ((s32)temp_r2_3 < (s32)((Boss03*)arg0)->unk1C2) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r2_3 + 1);
                return;
            }
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 4;
            ((Boss03*)arg0)->unk28  = (s32)((Boss03*)arg0)->unk1D0;
            ((Boss03*)arg0)->unk1E4 = 0;
            ((Boss03*)arg0)->unk1E0 = 0;
            ((Boss03*)arg0)->unk1DC = 0;
            return;
        case 4:
            temp_r0_10 = ((Boss03*)arg0)->unk1C0;
            if (temp_r0_10 == 0) {
                ((Boss03*)arg0)->unk1C0 = (s16)(temp_r0_10 + 1);
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 0x10, 1);
            }
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) == 0) {
                return;
            }
            func_ov017_0213b454(arg0, func_ov017_0213b594);
            return;
    }
}

static void func_ov017_0213c60c(void* arg0) {
    s16   temp_r2;
    s32   temp_r6;
    s32   var_r7;
    void* temp_r4;

    temp_r2 = ((Boss03*)arg0)->unk1C4;
    temp_r4 = func_ov003_020cc750(0);
    switch (temp_r2) {
        default:
            return;
        case 0:
            ((Boss03*)arg0)->unk1C0 = 0;
            ((Boss03*)arg0)->unk1C4 = 1;
            return;
        case 1:
            if (func_ov017_0213cd60(arg0, ((Boss03*)arg0)->unk1C0) == 0) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 2;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 2:
            if (((Boss03*)arg0)->unk1C0 == 0) {
                temp_r6 = ((Boss03*)temp_r4)->unk28;
                var_r7  = 0x50000;
                if ((u32)RNG_Next(0x64) < 0x32U) {
                    var_r7 = -0x50000;
                }
                ((Boss03*)arg0)->unk28 = (s32)(temp_r6 + var_r7);
                ((Boss03*)arg0)->unk2C = (s32)((Boss03*)temp_r4)->unk2C;
                ((Boss03*)arg0)->unk30 = (s32)((Boss03*)temp_r4)->unk30;
                if (func_ov003_020cc300(arg0, 0) == 0) {
                    ((Boss03*)arg0)->unk28 = (s32)(temp_r6 - var_r7);
                }
                if (func_ov017_0213d27c(arg0, 1) != 0) {
                    func_ov017_0213d1e0(arg0, 1);
                    BtlSe_PlayPanned(SEIDX_HANEKOMA_N_BTL_FB05, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
                }
                BtlEnmAi_FacePlayer(arg0);
            }
            if (func_ov017_0213ce14(arg0, ((Boss03*)arg0)->unk1C0) == 0) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 3;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 3:
            if (func_ov017_0213ced0(arg0, ((Boss03*)arg0)->unk1C0) == 0) {
                ((Boss03*)arg0)->unk1C0 = 0;
                ((Boss03*)arg0)->unk1C4 = 4;
                return;
            }
            ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
            return;
        case 4:
            func_ov017_0213b454(arg0, func_ov017_0213b594);
            return;
    }
}

static void func_ov017_0213c7c0(void* arg0) {
    s16   temp_r1;
    u8    temp_r0_2;
    void* temp_r0;
    void* temp_r3;
    void* temp_r3_2;

    temp_r1 = ((Boss03*)arg0)->unk1C0;
    if (temp_r1 == 0) {
        ((Boss03*)arg0)->unk1C0 = (s16)(temp_r1 + 1);
        func_ov003_020cb520(arg0, 1);
        EasyTask_ValidateTaskId(&gBattle->mainPool, arg0 + 0x1FC);
        temp_r0 = EasyTask_GetTaskById(&gBattle->mainPool, ((Boss03*)arg0)->unk1FC);
        if (temp_r0 != NULL) {
            ((Boss03*)temp_r0)->unk4 = (u16)(((Boss03*)temp_r0)->unk4 | 0x10);
        }
        BtlSprite_Release(arg0 + 0x84);
        func_ov017_02140a8c(0, arg0 + 0x84, 9, 1);
        if (SndMgr_IsSEPlaying(SEIDX_HANEKOMA_N_BTL_DMG03) == 0) {
            BtlSe_PlayPanned(SEIDX_HANEKOMA_N_BTL_DMG03, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
        }
        temp_r0_2 = ((Boss03*)arg0)->unk200;
        if (((u32)(temp_r0_2 << 0x1F) >> 0x1F) != 0) {
            ((Boss03*)arg0)->unk200 = (u8)(temp_r0_2 & ~1);
            func_ov003_020cc784(gBattle->player, 1);
            BtlCollision_SetDisabled(arg0 + 0x144, 0);
            temp_r3                     = gBattle->player;
            ((Boss03*)temp_r3)->unk54   = (s32)(((Boss03*)temp_r3)->unk54 & ~0x20000);
            temp_r3_2                   = gBattle->player;
            ((Boss03*)temp_r3_2)->unk54 = (s32)(((Boss03*)temp_r3_2)->unk54 & ~0x4000);
            gBattle->flags              = (s32)(gBattle->flags & ~BATTLE_FLAG_NO_LEVEL_UP);
            BtlMgr_AddExp(0);
            gBattle->player->hit.stunTimer = 0;
        }
    }
    if (BtlEnmAi_UpdateLaunch(arg0, 0) != 0) {
        return;
    }
    func_ov017_0213b454(arg0, func_ov017_0213b594);
}

static void func_ov017_0213c930(void* arg0) {
    u8    temp_r0;
    void* temp_r0_2;
    void* temp_r3;
    void* temp_r3_2;

    if (((Boss03*)arg0)->unk1C0 == 0) {
        temp_r0 = ((Boss03*)arg0)->unk200;
        if (((u32)(temp_r0 << 0x1F) >> 0x1F) != 0) {
            ((Boss03*)arg0)->unk200 = (u8)(temp_r0 & ~1);
            func_ov003_020cc784(gBattle->player, 1);
            BtlCollision_SetDisabled(arg0 + 0x144, 0);
            temp_r3                     = gBattle->player;
            ((Boss03*)temp_r3)->unk54   = (s32)(((Boss03*)temp_r3)->unk54 & ~0x20000);
            temp_r3_2                   = gBattle->player;
            ((Boss03*)temp_r3_2)->unk54 = (s32)(((Boss03*)temp_r3_2)->unk54 & ~0x4000);
            gBattle->flags              = (s32)(gBattle->flags & ~BATTLE_FLAG_NO_LEVEL_UP);
            BtlMgr_AddExp(0);
            gBattle->player->hit.stunTimer = 0;
        }
        EasyTask_ValidateTaskId(&gBattle->mainPool, arg0 + 0x1FC);
        temp_r0_2 = EasyTask_GetTaskById(&gBattle->mainPool, ((Boss03*)arg0)->unk1FC);
        if (temp_r0_2 != NULL) {
            ((Boss03*)temp_r0_2)->unk4 = (u16)(((Boss03*)temp_r0_2)->unk4 | 0x10);
        }
        BtlSprite_Release(arg0 + 0x84);
        func_ov017_02140a8c(0, arg0 + 0x84, 8, 1);
    }
    if (BtlEnmAi_UpdateMainDefeat(arg0) == 0) {
        gBattle->flags          = (s32)(gBattle->flags | BATTLE_FLAG_SCRIPTED_GOAL_MET);
        ((Boss03*)arg0)->unk1CC = 0;
        return;
    }
    ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
}

static void func_ov017_0213ca84(void* arg0) {
    s16   temp_r2;
    u8    temp_r0;
    void* temp_r0_2;
    void* temp_r3;
    void* temp_r3_2;

    temp_r2 = ((Boss03*)arg0)->unk1C0;
    if (temp_r2 == 0) {
        ((Boss03*)arg0)->unk1C0 = (s16)(temp_r2 + 1);
        func_ov003_020cb520(arg0, 1);
        temp_r0 = ((Boss03*)arg0)->unk200;
        if (((u32)(temp_r0 << 0x1F) >> 0x1F) != 0) {
            ((Boss03*)arg0)->unk200 = (u8)(temp_r0 & ~1);
            func_ov003_020cc784(gBattle->player, 1);
            BtlCollision_SetDisabled(arg0 + 0x144, 0);
            temp_r3                     = gBattle->player;
            ((Boss03*)temp_r3)->unk54   = (s32)(((Boss03*)temp_r3)->unk54 & ~0x20000);
            temp_r3_2                   = gBattle->player;
            ((Boss03*)temp_r3_2)->unk54 = (s32)(((Boss03*)temp_r3_2)->unk54 & ~0x4000);
            gBattle->flags              = (s32)(gBattle->flags & ~BATTLE_FLAG_NO_LEVEL_UP);
            BtlMgr_AddExp(0);
            gBattle->player->hit.stunTimer = 0;
        }
        EasyTask_ValidateTaskId(&gBattle->mainPool, arg0 + 0x1FC);
        temp_r0_2 = EasyTask_GetTaskById(&gBattle->mainPool, ((Boss03*)arg0)->unk1FC);
        if (temp_r0_2 != NULL) {
            ((Boss03*)temp_r0_2)->unk4 = (u16)(((Boss03*)temp_r0_2)->unk4 | 0x10);
        }
        BtlSprite_Release(arg0 + 0x84);
        func_ov017_02140a8c(0, arg0 + 0x84, 8, 1);
    }
    if (BtlEnmAi_UpdateSpecialWait(arg0, 0, 0) != 0) {
        return;
    }
    func_ov017_0213b454(arg0, func_ov017_0213b594);
}

static s32 func_ov017_0213cbcc(void* arg0, s32 arg1, s16 arg2) {
    s16 temp_r0;

    if (arg2 == 0) {
        BtlSprite_Release(arg0 + 0x84);
        func_ov017_02140a8c(0, arg0 + 0x84, 0xA, 1);
        BtlSprite_SetAnimFromTable(arg0 + 0x84, 0, 0);
        ((Boss03*)arg0)->unk208 = 0;
        ((Boss03*)arg0)->unk20A = func_ov017_0213d13c(arg0, 0x4000);
    }
    func_ov017_0213d13c(arg0, 0x4000);
    ((Boss03*)arg0)->unk28 = (s32)(((Boss03*)arg0)->unk28 + ((Boss03*)arg0)->unk1DC);
    ((Boss03*)arg0)->unk2C = (s32)(((Boss03*)arg0)->unk2C + ((Boss03*)arg0)->unk1E0);
    ((Boss03*)arg0)->unk30 = (s32)(((Boss03*)arg0)->unk30 + ((Boss03*)arg0)->unk1E4);
    temp_r0                = ((Boss03*)arg0)->unk9A;
    if ((temp_r0 != 3) && (temp_r0 != 6)) {

    } else {
        BtlSe_PlayPanned(SEIDX_SE_B006_FOOTSTEP, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
    }
    if (((s32)((Boss03*)arg0)->unk208 >= (s32)((Boss03*)arg0)->unk20A) || (func_ov017_0213d1a8(arg0) < 0x4000) ||
        ((arg1 != 0) && (func_ov003_020cc300(arg0, 0) == 0)))
    {
        func_ov017_0213cd00(arg0, 0);
        return 0;
    }
    ((Boss03*)arg0)->unk208 = (s16)(((Boss03*)arg0)->unk208 + 1);
    return 1;
}

static s32 func_ov017_0213cd00(void* arg0, s16 arg1) {
    if (arg1 == -1) {
        return 0;
    }
    if (arg1 == 0) {
        BtlSprite_Release(arg0 + 0x84);
        func_ov017_02140a8c(0, arg0 + 0x84, 8, 1);
    }
    if (((Boss03*)arg0)->unkC8 != 0) {
        BtlSprite_SetAnimFromTable(arg0 + 0x84, 0, 0);
    }
    return 1;
}

static s32 func_ov017_0213cd60(void* arg0, s16 arg1) {
    if (arg1 == 0) {
        ((Boss03*)arg0)->unk54 = (s32)(((Boss03*)arg0)->unk54 | 0x10);
        BtlCollision_SetDisabled(arg0 + 0x144, 1);
        ((Boss03*)arg0)->unk54 = (s32)(((Boss03*)arg0)->unk54 | 0x40000000);
        BtlSprite_Release(arg0 + 0x84);
        func_ov017_02140a8c(0, arg0 + 0x84, 0xB, 1);
        BtlSprite_SetAnimFromTable(arg0 + 0x84, 0, 1);
        BtlSe_PlayPanned(SEIDX_SE_B006_KUUKANN_TENNI_DISAPPEAR, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
    }
    if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
        ((Boss03*)arg0)->unk18C = (u16)(((Boss03*)arg0)->unk18C | 1);
        return 0;
    }
    ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
    return 1;
}

static s32 func_ov017_0213ce14(void* arg0, s16 arg1) {
    if (arg1 == 0) {
        ((Boss03*)arg0)->unk18C = (u16)(((Boss03*)arg0)->unk18C & ~1);
        BtlSprite_Release(arg0 + 0x84);
        func_ov017_02140a8c(0, arg0 + 0x84, 0xB, 1);
        BtlSprite_SetAnimFromTable(arg0 + 0x84, 1, 1);
        BtlSe_PlayPanned(SEIDX_SE_B006_KUUKANN_TENNI_APPEAR, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
    }
    if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
        ((Boss03*)arg0)->unk54 = (s32)(((Boss03*)arg0)->unk54 & ~0x10);
        BtlCollision_SetDisabled(arg0 + 0x144, 0);
        ((Boss03*)arg0)->unk54 = (s32)(((Boss03*)arg0)->unk54 & ~0x40000000);
        return 0;
    }
    ((Boss03*)arg0)->unk1C0 = (s16)(((Boss03*)arg0)->unk1C0 + 1);
    return 1;
}

static s32 func_ov017_0213ced0(void* arg0, s16 arg1) {
    s16 temp_r0;
    s32 var_r4;

    var_r4 = -0x40000;
    if (arg1 == 0) {
        BtlSprite_Release(arg0 + 0x84);
        func_ov017_02140a8c(0, arg0 + 0x84, 0xC, 1);
        BtlSprite_SetAnimFromTable(arg0 + 0x84, 3, 1);
    }
    temp_r0 = ((Boss03*)arg0)->unkC8;
    if (((Boss03*)arg0)->unk24 == 1) {
        var_r4 = 0x40000;
    }
    switch (temp_r0) { /* irregular */
        case 3:
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 4, 1);
                BtlSe_PlayPanned(SEIDX_SE_B006_KINNKYORI_KOUGEKI_S, BtlStage_ToScreenX(0, ((Boss03*)arg0)->unk28));
            }
        default:
            return 1;
        case 4:
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 5, 1);
            }
            BtlEnmAi_AttackAt(0xF3U, arg0, ((Boss03*)arg0)->unk28 + var_r4, ((Boss03*)arg0)->unk2C, ((Boss03*)arg0)->unk30);
            /* Duplicate return node #15. Try simplifying control flow for better match */
            return 1;
        case 5:
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                func_ov017_0213cd00(arg0, 0);
                return 0;
            }
            /* Duplicate return node #15. Try simplifying control flow for better match */
            return 1;
    }
}

static s32 func_ov017_0213cfec(void* arg0, s32 arg1) {
    s16   temp_r0;
    s32   var_r4;
    s32   var_r5;
    void* temp_r6;

    var_r4  = -0x40000;
    var_r5  = -0x4000;
    temp_r6 = func_ov003_020cc750(0);
    if (((Boss03*)arg0)->unk24 == 1) {
        var_r4 = 0x40000;
        var_r5 = 0x4000;
    }
    if (arg1 == 0) {
        BtlSprite_Release(arg0 + 0x84);
        func_ov017_02140a8c(0, arg0 + 0x84, 0xD, 1);
        BtlSprite_SetAnimFromTable(arg0 + 0x84, 3, 1);
    }
    temp_r0 = ((Boss03*)arg0)->unkC8;
    switch (temp_r0) { /* irregular */
        case 3:
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 4, 1);
            }
        default:
            return 1;
        case 4:
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                BtlSprite_SetAnimFromTable(arg0 + 0x84, 5, 1);
            }
            if ((arg1 >= 8) && (arg1 <= 0x17) &&
                (BtlEnmAi_AttackAt(0xF4, arg0, ((Boss03*)arg0)->unk28 + var_r4, ((Boss03*)arg0)->unk2C,
                                   ((Boss03*)arg0)->unk30) == 1))
            {
                ((Boss03*)temp_r6)->unk40 = var_r5;
                ((Boss03*)temp_r6)->unk48 = 0x19A;
            }
            /* Duplicate return node #18. Try simplifying control flow for better match */
            return 1;
        case 5:
            if (SpriteMgr_IsAnimationFinished((Sprite*)((u8*)arg0 + 0x84)) != 0) {
                func_ov017_0213cd00(arg0, 0);
                return 0;
            }
            /* Duplicate return node #18. Try simplifying control flow for better match */
            return 1;
    }
}

static s16 func_ov017_0213d13c(void* arg0, s32 arg1) {
    return func_ov003_020cb910(arg0 + 0x1DC, arg0 + 0x1E0, arg0 + 0x1E4, ((Boss03*)arg0)->unk28, ((Boss03*)arg0)->unk2C,
                               ((Boss03*)arg0)->unk30, ((Boss03*)arg0)->unk1D0, ((Boss03*)arg0)->unk1D4,
                               ((Boss03*)arg0)->unk1D8, arg1);
}

static void func_ov017_0213d198(void* arg0, s32 arg1, s32 arg2, s32 arg3) {
    ((Boss03*)arg0)->unk1D0 = arg1;
    ((Boss03*)arg0)->unk1D4 = arg2;
    ((Boss03*)arg0)->unk1D8 = arg3;
}

static s32 func_ov017_0213d1a8(void* arg0) {
    func_ov003_020cba54(((Boss03*)arg0)->unk28, ((Boss03*)arg0)->unk2C, ((Boss03*)arg0)->unk30, ((Boss03*)arg0)->unk1D0,
                        ((Boss03*)arg0)->unk1D4, ((Boss03*)arg0)->unk1D8);
}

static void func_ov017_0213d1e0(void* arg0, s32 arg1) {
    s16 temp_r5;

    temp_r5 = *(s32*)((char*)&data_ov017_021435be + (arg1 * 4));
    ((Boss03*)(arg0 + (arg1 * 2)))->unk1F6 =
        (s16)(*(s32*)((char*)&data_ov017_021435bc + (arg1 * 4)) + ((0 - temp_r5) + RNG_Next((temp_r5 * 2) + 1)));
}

static void func_ov017_0213d234(void* arg0, s32 arg1) {
    ((Boss03*)(arg0 + (arg1 * 2)))->unk1F6 = 0;
}

static void func_ov017_0213d248(void* arg0, s32 arg1) {
    s32   temp_ip;
    s32   temp_r3;
    void* temp_r0;

    temp_ip = arg0 + 0x1F6;
    temp_r3 = arg1 * 2;
    temp_r0 = arg0 + (arg1 * 2);
    ((s32*)temp_ip)[temp_r3]--;
    if ((s32)((Boss03*)temp_r0)->unk1F6 < 0) {
        ((Boss03*)temp_r0)->unk1F6 = 0;
    }
}

static s32 func_ov017_0213d27c(s32 arg0, s32 arg1) {
    if (((Boss03*)(arg0 + (arg1 * 2)))->unk1F6 == 0) {
        return 1;
    }
    return 0;
}

static s32 func_ov017_0213d298(void* arg0) {
    s32 var_ip = 0x48000;
    if (((Boss03*)arg0)->unk24 == 0) {
        var_ip = -0x48000;
    }
    return func_ov003_020cc38c(gBattle->player, ((Boss03*)arg0)->unk28 + var_ip, ((Boss03*)arg0)->unk2C,
                               ((Boss03*)arg0)->unk30, 0x10000, 0x20000, 0x10000);
}

static s32 func_ov017_0213d2f4(void* arg0) {
    s32   temp_r1;
    s32   temp_r1_2;
    void* temp_r4;

    temp_r4 = gBattle->player;
    temp_r1 = ((Boss03*)arg0)->unk28;
    if (((temp_r1 < func_ov003_020cb764(0)) && ((s32)((Boss03*)temp_r4)->unk28 > temp_r1)) ||
        ((temp_r1_2 = ((Boss03*)arg0)->unk28, (temp_r1_2 > func_ov003_020cb764(0))) &&
         ((s32)((Boss03*)temp_r4)->unk28 < temp_r1_2)))
    {
        return 1;
    }
    return 0;
}

/// MARK: Boss03_04_UG

static s32 BtlBoss03_04_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle data_ov017_021427ac = {"Tsk_BtlBoss03_04_UG", BtlBoss03_04_UG_RunTask, 524};

static s32 BtlBoss03_04_UG_Init(TaskPool* pool, Task* task, void* args) {
    void** temp_r4;

    temp_r4 = ((Boss03*)task->data)->unk18;
    MI_CpuSet(temp_r4, 0, 0x20C);
    func_ov017_0213df24(1);
    func_ov017_0213e088(8U, 1);
    BtlEnmMgr_InitActor((BattleEnemyActor*)temp_r4, args);
    BtlEnmAi_LoadMainSprite((BattleEnemyActor*)temp_r4);
    BtlEnmAi_FacePlayer((BattleEnemyActor*)temp_r4);
    ((Boss03*)temp_r4)->unk1CC = 1;
    ((Boss03*)temp_r4)->unk200 = (u8)(((Boss03*)temp_r4)->unk200 & ~2);
    func_ov017_0213d1e0(temp_r4, 0);
    func_ov017_0213d234(temp_r4, 1);
    ((Boss03*)temp_r4)->unk200 = (u8)(((Boss03*)temp_r4)->unk200 | 4);
    func_ov017_0213b454(temp_r4, &func_ov017_0213b534);
    ((Boss03*)temp_r4)->unk54 = (s32)(((Boss03*)temp_r4)->unk54 | 0x40000000);
    return 1;
}

static s32 BtlBoss03_04_UG_Update(TaskPool* pool, Task* task, void* args) {
    void (*temp_r1)(void*);
    s32    temp_r0;
    s32    temp_r0_2;
    void** temp_r4;

    temp_r4 = ((Boss03*)task->data)->unk18;
    if (BtlEnmMgr_IsPausedForSpecial(temp_r4) != 0) {
        if (((Boss03*)temp_r4)->unk20 == 6) {
            BtlActor_PopPendingCommand((BattleActor*)temp_r4);
        }
        return 1;
    }
    if ((((u32)(((Boss03*)temp_r4)->unk200 << 0x1E) >> 0x1F) == 0) &&
        (func_ov003_020cb648((BattleEnemyActor*)temp_r4, 0x32) != 0))
    {
        ((Boss03*)temp_r4)->unk200 = (u8)(((Boss03*)temp_r4)->unk200 | 2);
        BtlSe_PlayPanned(SEIDX_HANEKOMA_N_BTL_FB04, BtlStage_ToScreenX(0, ((Boss03*)temp_r4)->unk28));
    }
    temp_r0 = BtlActor_PopPendingCommand((BattleActor*)temp_r4);
    switch (temp_r0) { /* irregular */
        case ACTOR_CMD_KNOCKDOWN:
            if (((u32)(((Boss03*)temp_r4)->unk200 << 0x1D) >> 0x1F) == 0) {
                ((Boss03*)temp_r4)->unk38 = 0;
            } else {
                BtlCollision_SetDisabled(&((BattleEnemyActor*)temp_r4)->collider, 0);
                ((Boss03*)temp_r4)->unk54 = (s32)(((Boss03*)temp_r4)->unk54 & ~0x10000000);
                func_ov017_0213b454(temp_r4, &func_ov017_0213c7c0);
            }
            break;
        case ACTOR_CMD_DEFEAT:
            BtlCollision_SetDisabled(&((BattleEnemyActor*)temp_r4)->collider, 1);
            func_ov017_0213b454(temp_r4, &func_ov017_0213c930);
            break;
        case ACTOR_CMD_FEAT:
            BtlCollision_SetDisabled(&((BattleEnemyActor*)temp_r4)->collider, 0);
            temp_r0_2                 = (((Boss03*)temp_r4)->unk54 & ~0x10000000) | 1;
            ((Boss03*)temp_r4)->unk54 = temp_r0_2;
            if (temp_r0_2 == 0) {
                func_ov017_0213b454(temp_r4, &func_ov017_0213ca84);
            }
            break;
    }
    if ((gBattle->state == BATTLE_STATE_FIGHT) && (BtlEnmMgr_IsPausedForSpecial(temp_r4) == 0)) {
        func_ov017_0213d248(temp_r4, 0);
        func_ov017_0213d248(temp_r4, 1);
    }
    temp_r1 = ((Boss03*)temp_r4)->unk1C8;
    if (temp_r1 != NULL) {
        temp_r1(temp_r4);
    }
    BtlEnmAi_UpdateMain((BattleEnemyActor*)temp_r4);
    ((Boss03*)temp_r4)->unk1F4 = (s16)((Boss03*)temp_r4)->unk6C;
    gBattle->lockOnTarget      = 0;
    return ((Boss03*)temp_r4)->unk1CC;
}

static s32 BtlBoss03_04_UG_Render(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_Render(((Boss03*)task->data)->unk18);
    return 1;
}

static s32 BtlBoss03_04_UG_Destroy(TaskPool* pool, Task* task, void* args) {
    BtlEnmAi_ReleaseMain(((Boss03*)task->data)->unk18);
    func_ov017_0213e074();
    return 1;
}

static s32 BtlBoss03_04_UG_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages data_ov017_021427b8 = {
        .initialize = BtlBoss03_04_UG_Init,
        .update     = BtlBoss03_04_UG_Update,
        .render     = BtlBoss03_04_UG_Render,
        .cleanup    = BtlBoss03_04_UG_Destroy,
    };
    return data_ov017_021427b8.iter[stage](pool, task, args);
}

/// MARK: Boss03_AppearBlackBall

typedef struct {

} Boss03_AppearBlackBall; // Size: 0xE4

typedef struct {
    /* 0x00 */ s32 unk_0;
    /* 0x04 */ s32 unk_4;
    /* 0x08 */ s32 unk_8;
    /* 0x0C */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
} Boss03_AppearBlackBall_Args;

static s32 BtlBoss03_AppearBlackBall_Init(void* arg0, void* arg1);
static s32 BtlBoss03_AppearBlackBall_Update(void* arg0);
static s32 BtlBoss03_AppearBlackBall_Render(s32 arg0);
static s32 BtlBoss03_AppearBlackBall_Destroy(s32 arg0);
static s32 BtlBoss03_AppearBlackBall_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Task_BtlBoss03_AppearBlackBall = {"Task_BtlBoss03_AppearBlackBall", BtlBoss03_AppearBlackBall_RunTask,
                                                          0xE4};

static s32 BtlBoss03_AppearBlackBall_CreateTask(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    Boss03_AppearBlackBall_Args args;
    args.unk_0  = arg0;
    args.unk_4  = arg1;
    args.unk_8  = arg2;
    args.unk_C  = arg3;
    args.unk_10 = arg4;
    args.unk_14 = arg5;
    args.unk_18 = arg6;

    TaskPool* taskPool;
    if (arg0 != 1) {
        taskPool = &gBattle->mainPool;
    } else {
        taskPool = &gBattle->subPool;
    }
    EasyTask_CreateTask(taskPool, &Task_BtlBoss03_AppearBlackBall, 0, 0, 0, &args);
}

static void func_ov017_0213d6b4(s32 arg0, s32 arg1) {
    void* temp_r4 = EasyTask_GetTaskData(&gBattle->mainPool, arg0);
    void* temp_r0 = EasyTask_GetTaskData(&gBattle->subPool, arg1);

    ((Boss03*)temp_r4)->unk0  = arg1;
    ((Boss03*)temp_r0)->unk0  = arg0;
    ((Boss03*)temp_r4)->unk7C = (void*)(temp_r0 + 4);
    ((Boss03*)temp_r0)->unk7C = (void*)(temp_r4 + 4);
}

static s32 BtlBoss03_AppearBlackBall_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    Boss03_AppearBlackBall* appearBlackBall = task->data;

    switch (stage) {
        case 0:
            return BtlBoss03_AppearBlackBall_Init(appearBlackBall, args);
        case 1:
            return BtlBoss03_AppearBlackBall_Update(appearBlackBall);
        case 2:
            return BtlBoss03_AppearBlackBall_Render(appearBlackBall);
        case 3:
            return BtlBoss03_AppearBlackBall_Destroy(appearBlackBall);
    }
    return 1;
}

static s32 BtlBoss03_AppearBlackBall_Init(void* arg0, void* arg1) {
    u32 var_r0;

    MI_CpuSet(arg0, 0, 0xE4);
    BtlActor_Init(arg0 + 4, ACTOR_KIND_OBJECT);
    ((Boss03*)arg0)->unk74 = 0xC;
    ((Boss03*)arg0)->unk76 = 0x1E;
    ((Boss03*)arg0)->unk40 = 0x2B8;
    var_r0                 = 0;
    ((Boss03*)arg0)->unk4C = 0;
    ((Boss03*)arg0)->unk50 = 0xF33;
    ((Boss03*)arg0)->unk54 = 0;
    ((Boss03*)arg0)->unk2C = (s32)((Boss03*)arg1)->unk4;
    ((Boss03*)arg0)->unk30 = (s32)((Boss03*)arg1)->unk8;
    ((Boss03*)arg0)->unk34 = (s32)((Boss03*)arg1)->unkC;
    ((Boss03*)arg0)->unk44 = (s32)((Boss03*)arg1)->unk10;
    ((Boss03*)arg0)->unk48 = (s32)((Boss03*)arg1)->unk14;
    ((Boss03*)arg0)->unk3C = (s32)((Boss03*)arg1)->unk18;
    ((Boss03*)arg0)->unk0  = (void*)-1;
    if (((Boss03*)arg1)->unk0 == 1) {
        var_r0 = 1;
    }
    func_ov017_02140b14(var_r0, arg0 + 0x80, 0, 0);
    return 1;
}

static s32 BtlBoss03_AppearBlackBall_Update(void* arg0) {
    SubroutineArgs subroutine_arg0;
    s32            sp18;
    s32            sp14;
    s32            sp10;
    s16            temp_r0_2;
    s16            temp_r0_3;
    s16            temp_r0_4;
    s32            temp_r0_5;
    s32*           var_r4;
    void*          var_r5;
    void*          temp_r0;
    void*          temp_r0_6;
    void*          temp_r0_7;
    void*          temp_r1;

    temp_r0 = func_ov003_020cb42c(1, 0x2F, 0);
    if ((gBattle->flags & BATTLE_FLAG_SCRIPTED_GOAL_MET) || ((temp_r0 != NULL) && (((Boss03*)temp_r0)->unk54 & 4))) {
        return 0;
    }
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 1;
    }
    BtlActor_UpdatePhysics(arg0 + 4);
    temp_r0_2 = ((Boss03*)arg0)->unkE2;
    switch (temp_r0_2) { /* irregular */
        case 0:
            temp_r0_3 = ((Boss03*)arg0)->unkE0;
            if (temp_r0_3 == 0) {
                ((Boss03*)arg0)->unkE0 = (s16)(temp_r0_3 + 1);
                BtlSprite_SetAnimFromTable(arg0 + 0x80, 0, 0);
            }
            if ((s32)((Boss03*)arg0)->unk34 > -0x40000) {
                ((Boss03*)arg0)->unkE0 = 0;
                ((Boss03*)arg0)->unkE2 = 1;
            }
        default:
            BtlSprite_Update(arg0 + 0x80);
            return 1;
        case 1:
            temp_r0_4 = ((Boss03*)arg0)->unkE0;
            if (temp_r0_4 == 0) {
                ((Boss03*)arg0)->unkE0 = (s16)(temp_r0_4 + 1);
                BtlSprite_SetAnimFromTable(arg0 + 0x80, 6, 0);
            }
            if (((Boss03*)arg0)->unk34 == 0) {
                ((Boss03*)arg0)->unkE0 = 0;
                ((Boss03*)arg0)->unkE2 = 2;
            }
            /* Duplicate return node #32. Try simplifying control flow for better match */
            BtlSprite_Update(arg0 + 0x80);
            return 1;
        case 2:
            if (((Boss03*)arg0)->unk34 == 0) {
                if ((((Boss03*)arg0)->unk0 != -1) && (((Boss03*)((Boss03*)arg0)->unk7C)->unk30 != 0)) {
                    /* Duplicate return node #32. Try simplifying control flow for better match */
                    BtlSprite_Update(arg0 + 0x80);
                    return 1;
                }
                var_r4    = NULL;
                var_r5    = NULL;
                temp_r0_5 = BtlEnmMgr_IsSubScreen(arg0 + 0x80);
                if (temp_r0_5 != 0) {
                    sp10   = ((Boss03*)arg0)->unk2C;
                    var_r4 = &sp10;
                    sp14   = ((Boss03*)arg0)->unk30;
                    sp18   = ((Boss03*)arg0)->unk34;
                } else {
                    var_r5 = &subroutine_arg0;
                }
                if (((Boss03*)arg0)->unk0 != -1) {
                    temp_r1 = ((Boss03*)arg0)->unk7C;
                    if (temp_r0_5 == 0) {
                        sp10      = ((Boss03*)temp_r1)->unk28;
                        sp14      = ((Boss03*)((Boss03*)arg0)->unk7C)->unk2C;
                        var_r4    = &sp10;
                        sp18      = ((Boss03*)((Boss03*)arg0)->unk7C)->unk30;
                        temp_r0_6 = EasyTask_GetTaskById(&gBattle->subPool, ((Boss03*)arg0)->unk0);
                        if (temp_r0_6 != NULL) {
                            ((Boss03*)temp_r0_6)->unk4 = (u16)(((Boss03*)temp_r0_6)->unk4 | 0x10);
                        }
                    } else {
                        var_r5    = &subroutine_arg0;
                        temp_r0_7 = EasyTask_GetTaskById(&gBattle->mainPool, ((Boss03*)arg0)->unk0);
                        if (temp_r0_7 != NULL) {
                            ((Boss03*)temp_r0_7)->unk4 = (u16)(((Boss03*)temp_r0_7)->unk4 | 0x10);
                        }
                    }
                }
                func_ov017_0213ee0c();
                func_ov017_0213efa8(var_r4, var_r5);
                return 0;
            }
            /* Duplicate return node #32. Try simplifying control flow for better match */
            BtlSprite_Update(arg0 + 0x80);
            return 1;
    }
}

static s32 BtlBoss03_AppearBlackBall_Render(s32 arg0) {
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 1;
    }
    BtlActor_Render(arg0 + 4, arg0 + 0x80);
    return 1;
}

static s32 BtlBoss03_AppearBlackBall_Destroy(s32 arg0) {
    BtlSprite_Release(arg0 + 0x80);
    return 1;
}

static s32 BtlBoss03_BlckBall_Abs_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Task_BtlBoss03_BlckBall_Abs = {"Task_BtlBoss03_BlckBall_Abs", BtlBoss03_BlckBall_Abs_RunTask, 0x98};

static s32 BtlBoss03_BlckBall_Abs_CreateTask(void* arg0) {
    void**    sp8;
    TaskPool* taskPool;

    if (BtlEnmMgr_IsSubScreen((BattleSprite*)((u8*)arg0 + 0x84)) == 0) {
        taskPool = &gBattle->mainPool;
    } else {
        taskPool = &gBattle->subPool;
    }
    sp8 = arg0;
    return EasyTask_CreateTask(taskPool, &Task_BtlBoss03_BlckBall_Abs, 0, 0, 0, &sp8);
}

static s32 BtlBoss03_BlckBall_Abs_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    s16    sp1A;
    s16    sp18;
    s32    var_r0;
    s32    var_r0_2;
    s32    var_r0_3;
    void*  temp_r0;
    void*  temp_r0_2;
    void*  temp_r1;
    void*  temp_r1_2;
    void*  temp_r4;
    void*  temp_r4_2;
    void** temp_r5;

    temp_r5 = ((Boss03*)task)->unk18;
    switch (stage) {
        default:
            return 1;
        case 0:
            if (BtlEnmMgr_IsSubScreen(args + 0x84) != 0) {
                var_r0 = 1;
            } else {
                var_r0 = 0;
            }
            temp_r4 = func_ov017_02130408(var_r0);
            MI_CpuSet(temp_r5, 0, 0x98);
            func_ov017_02140b14((u32)(((Boss03*)args)->unk84 << 0x1E) >> 0x1E, (BattleSprite*)temp_r5, 0, 0);
            BtlSprite_SetAnimFromTable((BattleSprite*)temp_r5, 6, 0);
            ((Boss03*)temp_r5)->unk60 = (s32)((Boss03*)args)->unk28;
            ((Boss03*)temp_r5)->unk64 = (s32)((Boss03*)args)->unk2C;
            ((Boss03*)temp_r5)->unk68 = (s32)((Boss03*)args)->unk30;
            ((Boss03*)temp_r5)->unk6C = (s32)(((Boss03*)temp_r4)->unk28 + ((RNG_Next(0x31) - 0x18) << 0xC));
            ((Boss03*)temp_r5)->unk70 = (s32)((Boss03*)temp_r4)->unk2C;
            ((Boss03*)temp_r5)->unk74 = (s32)((((Boss03*)temp_r4)->unk30 - 0x20000) + ((RNG_Next(0x41) - 0x20) << 0xC));
            func_ov003_020cb910((s32*)((u8*)temp_r5 + 0x78), (s32*)((u8*)temp_r5 + 0x7C), (s32*)((u8*)temp_r5 + 0x80),
                                ((Boss03*)temp_r5)->unk60, ((Boss03*)temp_r5)->unk64, ((Boss03*)temp_r5)->unk68,
                                ((Boss03*)temp_r5)->unk6C, ((Boss03*)temp_r5)->unk70, ((Boss03*)temp_r5)->unk74, 0x2000);
            ((Boss03*)temp_r5)->unk90 = 1;
            ((Boss03*)temp_r5)->unk94 = (void*)args;
            ((Boss03*)args)->unk18E   = 0;
            temp_r1                   = args;
            ((Boss03*)temp_r1)->unk54 = (s32)(((Boss03*)temp_r1)->unk54 | 0x20);
            temp_r1_2                 = ((Boss03*)args)->unk184;
            if (temp_r1_2 != NULL) {
                ((Boss03*)temp_r1_2)->unk54 = (s32)(((Boss03*)temp_r1_2)->unk54 | 0x20);
            }
            if (gBattle->lockOnTarget == args) {
                gBattle->lockOnTarget = 0;
            }
            temp_r0 = ((Boss03*)args)->unk184;
            if (temp_r0 != NULL) {
                ((Boss03*)temp_r0)->unk184                = 0;
                ((Boss03*)((Boss03*)args)->unk184)->unk78 = 0;
                ((Boss03*)args)->unk184                   = NULL;
                ((Boss03*)args)->unk78                    = 0;
            }
            temp_r0_2                    = args;
            ((Boss03*)temp_r0_2)->unk18C = (u16)(((Boss03*)temp_r0_2)->unk18C | 0x1000);
            BtlEnmAi_Defeat(args);
            /* Duplicate return node #36. Try simplifying control flow for better match */
            return 1;
        case 1:
            if (BtlEnmMgr_IsSpecialActive() != 0) {
                return 1;
            }
            if (((Boss03*)temp_r5)->unk88 != 0) {

            } else {
                if (((Boss03*)temp_r5)->unk84 == 0) {
                    if (BtlEnmMgr_IsSubScreen(((Boss03*)temp_r5)->unk94 + 0x84) != 0) {
                        var_r0_2 = 1;
                    } else {
                        var_r0_2 = 0;
                    }
                    temp_r4_2                 = func_ov017_02130408(var_r0_2);
                    ((Boss03*)temp_r5)->unk84 = (s16)(((Boss03*)temp_r5)->unk84 + 1);
                    ((Boss03*)temp_r5)->unk60 = (s32)((Boss03*)((Boss03*)temp_r5)->unk94)->unk28;
                    ((Boss03*)temp_r5)->unk64 = (s32)((Boss03*)((Boss03*)temp_r5)->unk94)->unk2C;
                    ((Boss03*)temp_r5)->unk68 = (s32)((Boss03*)((Boss03*)temp_r5)->unk94)->unk30;
                    ((Boss03*)temp_r5)->unk6C = (s32)(((Boss03*)temp_r4_2)->unk28 + ((RNG_Next(0x31) - 0x18) << 0xC));
                    ((Boss03*)temp_r5)->unk70 = (s32)((Boss03*)temp_r4_2)->unk2C;
                    ((Boss03*)temp_r5)->unk74 =
                        (s32)((((Boss03*)temp_r4_2)->unk30 - 0x20000) + ((RNG_Next(0x41) - 0x20) << 0xC));
                    func_ov003_020cb910((s32*)((u8*)temp_r5 + 0x78), (s32*)((u8*)temp_r5 + 0x7C), (s32*)((u8*)temp_r5 + 0x80),
                                        ((Boss03*)temp_r5)->unk60, ((Boss03*)temp_r5)->unk64, ((Boss03*)temp_r5)->unk68,
                                        ((Boss03*)temp_r5)->unk6C, ((Boss03*)temp_r5)->unk70, ((Boss03*)temp_r5)->unk74,
                                        0x2000);
                }
                ((Boss03*)temp_r5)->unk60 = (s32)(((Boss03*)temp_r5)->unk60 + ((Boss03*)temp_r5)->unk78);
                ((Boss03*)temp_r5)->unk64 = (s32)(((Boss03*)temp_r5)->unk64 + ((Boss03*)temp_r5)->unk7C);
                ((Boss03*)temp_r5)->unk68 = (s32)(((Boss03*)temp_r5)->unk68 + ((Boss03*)temp_r5)->unk80);
                if (func_ov003_020cba54(((Boss03*)temp_r5)->unk60, ((Boss03*)temp_r5)->unk64, ((Boss03*)temp_r5)->unk68,
                                        ((Boss03*)temp_r5)->unk6C, ((Boss03*)temp_r5)->unk70,
                                        ((Boss03*)temp_r5)->unk74) < 0x2000)
                {
                    ((Boss03*)temp_r5)->unk84 = 0;
                    ((Boss03*)temp_r5)->unk88 = 1;
                }
            }
            BtlSprite_Update((BattleSprite*)temp_r5);
            /* Duplicate return node #36. Try simplifying control flow for better match */
            return 1;
        case 2:
            if (BtlEnmMgr_IsSpecialActive() != 0) {
                return 1;
            }
            if (BtlEnmMgr_IsSubScreen((BattleSprite*)temp_r5) != 0) {
                var_r0_3 = 1;
            } else {
                var_r0_3 = 0;
            }
            BtlStage_WorldToScreen(var_r0_3, &sp1A, &sp18, ((Boss03*)temp_r5)->unk60, ((Boss03*)temp_r5)->unk64,
                                   ((Boss03*)temp_r5)->unk68);
            BtlSprite_SetPosition((BattleSprite*)temp_r5, sp1A, sp18);
            BtlSprite_SetSortKey((BattleSprite*)temp_r5, 0x7FFFFFFF - ((Boss03*)temp_r5)->unk64);
            BtlSprite_Render((BattleSprite*)temp_r5);
            /* Duplicate return node #36. Try simplifying control flow for better match */
            return 1;
        case 3:
            BtlSprite_Release((BattleSprite*)temp_r5);
            /* Duplicate return node #36. Try simplifying control flow for better match */
            return 1;
    }
}

static void func_ov017_0213df24(s32 arg0) {
    s32* temp_r1;
    s32  temp_hi;
    s32  temp_hi_2;
    s32  var_r10;
    s32  var_r3;
    s32  var_r7;
    u32  temp_r0;
    u32  temp_r0_2;
    u32  temp_r0_3;
    u32  temp_r0_4;
    u32  temp_r4;
    u32  temp_r7;
    u32  temp_r8;
    u32  var_r5;
    u32  var_r6;
    u32  var_r9;

    var_r5  = 0;
    var_r6  = 0;
    var_r9  = 0;
    var_r7  = 0;
    temp_r1 = func_ov017_0213e204(arg0);
    do {
        temp_r0 = func_ov003_020cb368(temp_r1[var_r7]);
        temp_hi = temp_r0 > var_r5;
        var_r7 += 1;
        if (temp_hi) {
            var_r5 = temp_r0;
        }
    } while (var_r7 < 0xE);
    temp_r0_2 = func_ov003_020cb368(temp_r1[14]);
    if (temp_r0_2 > 0U) {
        var_r6 = temp_r0_2;
    }
    temp_r7 = func_ov003_020cb368(temp_r1[15]);
    temp_r8 = func_ov003_020cb368(temp_r1[16]);
    var_r10 = 0x11;
    do {
        temp_r0_3 = func_ov003_020cb368(temp_r1[var_r10]);
        temp_hi_2 = temp_r0_3 > var_r9;
        var_r10 += 1;
        if (temp_hi_2) {
            var_r9 = temp_r0_3;
        }
    } while (var_r10 < 0x13);
    func_ov003_020cb128((s32*)data_ov017_02143a38, 0, 0U);
    func_ov003_020cb128(&data_ov017_02143a40, 0, var_r5);
    temp_r4 = var_r5 + var_r6;
    func_ov003_020cb128(&data_ov017_02143a48, 0, temp_r4);
    func_ov003_020cb128(&data_ov017_02143a50, 0, temp_r7 + temp_r4);
    func_ov003_020cb128(&data_ov017_02143a58, 0, temp_r4);
    temp_r0_4 = temp_r7 + temp_r8;
    if (temp_r0_4 > var_r9) {
        var_r3 = temp_r4 + temp_r0_4;
    } else {
        var_r3 = temp_r4 + var_r9;
    }
    func_ov003_020cb130(&data_ov017_02143a24, data_ov017_02143a38, 0x13, var_r3, data_ov017_021436ac);
    func_ov003_020cb150(&data_ov017_02143a24);
}

static void func_ov017_0213e074(void) {
    func_ov003_020cb194(&data_ov017_02143a24);
}

static void func_ov017_0213e088(u32 arg0, s32 arg1) {
    s32* table;
    s32  temp_r4;
    u16  var_r5;

    var_r5  = 0;
    table   = func_ov017_0213e204(arg1);
    temp_r4 = table[arg0];
    if (arg0 <= 0xDU) {
        var_r5 = 0;
    } else {
        switch (arg0) { /* irregular */
            case 14:
                var_r5 = 1;
                break;
            case 15:
                var_r5 = 2;
                break;
            case 16:
                var_r5 = 3;
                break;
            default:
                var_r5 = 4;
                break;
        }
    }
    if (func_ov003_020cb32c(&data_ov017_02143a24, temp_r4) == 1) {
        return;
    }
    if (*(s32*)((char*)&data_ov017_02143a38 + (var_r5 * 8)) != 0) {
        func_ov003_020cb304(&data_ov017_02143a24, var_r5);
    }
    *(s32*)((char*)&data_ov017_02143a38 + (var_r5 * 8)) = temp_r4;
    func_ov003_020cb200(&data_ov017_02143a24, var_r5);
}

static void func_ov017_0213e134(s32 arg0, s32 arg1) {
    s32* table;
    u16  var_r4;

    table  = func_ov017_0213e204(arg1);
    var_r4 = 0;
loop_1:
    if (table[var_r4] == arg0) {
        func_ov017_0213e088((u32)var_r4, arg1);
        return;
    }
    var_r4 += 1;
    if ((s32)var_r4 >= 0x13) {
        return;
    }
    goto loop_1;
}

static void func_ov017_0213e17c(u32 arg0, s32 arg1) {
    u16 var_r4;

    var_r4 = 0;
    if (arg0 <= 0xDU) {
        var_r4 = 0;
    } else {
        switch (arg0) { /* irregular */
            case 14:
                var_r4 = 1;
                break;
            case 15:
                var_r4 = 2;
                break;
            case 16:
                var_r4 = 3;
                break;
            default:
                var_r4 = 4;
                break;
        }
    }
    if (*(s32*)((char*)&data_ov017_02143a38 + (var_r4 * 8)) != *(s32*)((char*)&data_ov017_02143660 + (arg0 * 4))) {
        return;
    }
    func_ov003_020cb304(&data_ov017_02143a24, var_r4);
}

static s32* func_ov017_0213e204(s32 arg0) {
    if (arg0 == 1) {
        return (s32*)&data_ov017_02143614;
    }
    return (s32*)&data_ov017_02143660;
}

static s32 BtlBoss03_EffPress_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);
static s32 BtlBoss03_EffCatch_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);
static s32 BtlBoss03_EffPosture_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);
static s32 BtlBoss03_EffSign_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlBoss03_EffPress    = {"Tsk_BtlBoss03_EffPress", BtlBoss03_EffPress_RunTask, 0x68};
static const TaskHandle Tsk_BtlBoss03_EffCatch    = {"Tsk_BtlBoss03_EffCatch", BtlBoss03_EffCatch_RunTask, 0x64};
static const TaskHandle Task_BtlBoss03_EffPosture = {"Task_BtlBoss03_EffPosture", BtlBoss03_EffPosture_RunTask, 0x64};
static const TaskHandle Task_BtlBoss03_EffSign    = {"Task_BtlBoss03_EffSign", BtlBoss03_EffSign_RunTask, 0x68};

static s32 BtlBoss03_EffSign_CreateTask(void* arg0) {
    void** sp8;
    void*  var_r0;

    sp8 = arg0;
    if (BtlEnmMgr_IsSubScreen((BattleSprite*)((u8*)arg0 + 0x84)) == 0) {
        var_r0 = &gBattle->mainPool;
    } else {
        var_r0 = &gBattle->subPool;
    }
    EasyTask_CreateTask(var_r0, &Task_BtlBoss03_EffSign, 0, 0, 0, &sp8);
}

static void BtlBoss03_EffPosture_CreateTask(void* arg0) {
    void** sp8;
    void*  var_r0;

    sp8 = arg0;
    if (BtlEnmMgr_IsSubScreen((BattleSprite*)((u8*)arg0 + 0x84)) == 0) {
        var_r0 = &gBattle->mainPool;
    } else {
        var_r0 = &gBattle->subPool;
    }
    EasyTask_CreateTask(var_r0, &Task_BtlBoss03_EffPosture, 0, 0, 0, &sp8);
}

static void BtlBoss03_EffCatch_CreateTask(void* arg0) {
    void**    sp8;
    TaskPool* taskPool;

    sp8 = arg0;
    if (BtlEnmMgr_IsSubScreen((BattleSprite*)((u8*)arg0 + 0x84)) == 0) {
        taskPool = &gBattle->mainPool;
    } else {
        taskPool = &gBattle->subPool;
    }
    EasyTask_CreateTask(taskPool, &Tsk_BtlBoss03_EffCatch, 0, 0, 0, &sp8);
}

static void BtlBoss03_EffPress_CreateTask(void* arg0) {
    void**    sp8;
    TaskPool* taskPool;

    if (data_ov017_02143a60 != 0) {
        sp8 = arg0;
        if (BtlEnmMgr_IsSubScreen((BattleSprite*)((u8*)arg0 + 0x84)) == 0) {
            taskPool = &gBattle->mainPool;
        } else {
            taskPool = &gBattle->subPool;
        }
        EasyTask_CreateTask(taskPool, &Tsk_BtlBoss03_EffPress, 0, 0, 0, &sp8);
    }
}

static void func_ov017_0213e3a4(void) {
    data_ov017_02143a60 = 1;
}

static void func_ov017_0213e3b8(void) {
    data_ov017_02143a60 = 0;
}

static s32 BtlBoss03_EffSign_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    s32    var_r3;
    s32    var_r5;
    void*  temp_r0;
    void*  temp_r1;
    void** temp_r4;

    temp_r4 = ((Boss03*)task)->unk18;
    var_r5  = 1;
    switch (stage) {
        default:
            return var_r5;
        case 0:
            MI_CpuSet(temp_r4, 0, 0x68);
            temp_r1 = args;
            if (((Boss03*)temp_r1)->unk7C == 0x2F) {
                var_r3 = 1;
            } else {
                var_r3 = 0;
            }
            func_ov017_02140b14((u32)(((Boss03*)temp_r1)->unk84 << 0x1E) >> 0x1E, (BattleSprite*)temp_r4, 3, var_r3);
            BtlSprite_SetAnimFromTable((BattleSprite*)temp_r4, 3, 1);
            temp_r0                   = args;
            ((Boss03*)temp_r4)->unk60 = temp_r0;
            if (((Boss03*)temp_r0)->unk24 == 1) {
                BtlSprite_SetFlip((BattleSprite*)temp_r4, 1);
            }
            /* Duplicate return node #23. Try simplifying control flow for better match */
            return var_r5;
        case 1:
            if (BtlEnmMgr_IsSpecialActive() != 0) {
                return 1;
            }
            if (((Boss03*)temp_r4)->unk64 == 0x10) {
                BtlSe_Play(SEIDX_SE_B006_WINDOW_NOISE);
            }
            BtlSprite_Update((BattleSprite*)temp_r4);
            if (SpriteMgr_IsAnimationFinished((Sprite*)temp_r4) != 0) {
                var_r5 = 0;
            } else {
                ((Boss03*)temp_r4)->unk64 = (s16)(((Boss03*)temp_r4)->unk64 + 1);
            }
            /* Duplicate return node #23. Try simplifying control flow for better match */
            return var_r5;
        case 2:
            if (BtlEnmMgr_IsSpecialActive() != 0) {
                return 1;
            }
            BtlSprite_SetPosition((BattleSprite*)temp_r4, 0x80, 0x60);
            BtlSprite_SetSortKey((BattleSprite*)temp_r4, 0x7FFFFFFF - ((Boss03*)((Boss03*)temp_r4)->unk60)->unk2C);
            BtlSprite_Render((BattleSprite*)temp_r4);
            /* Duplicate return node #23. Try simplifying control flow for better match */
            return var_r5;
        case 3:
            BtlSprite_Release((BattleSprite*)temp_r4);
            /* Duplicate return node #23. Try simplifying control flow for better match */
            return var_r5;
    }
}

static s32 BtlBoss03_EffPosture_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    s16    spA;
    s16    sp8;
    s32    var_r0;
    s32    var_r3;
    s32    var_r5;
    void*  temp_r0;
    void*  temp_r1;
    void*  temp_r6;
    void** temp_r4;

    temp_r4 = ((Boss03*)task)->unk18;
    var_r5  = 1;
    switch (stage) {
        default:
            return var_r5;
        case 0:
            MI_CpuSet(temp_r4, 0, 0x64);
            temp_r1 = args;
            if (((Boss03*)temp_r1)->unk7C == 0x2F) {
                var_r3 = 1;
            } else {
                var_r3 = 0;
            }
            func_ov017_02140b14((u32)(((Boss03*)temp_r1)->unk84 << 0x1E) >> 0x1E, (BattleSprite*)temp_r4, 3, var_r3);
            BtlSprite_SetAnimFromTable((BattleSprite*)temp_r4, 0, 1);
            temp_r0                   = args;
            ((Boss03*)temp_r4)->unk60 = temp_r0;
            if (((Boss03*)temp_r0)->unk24 == 1) {
                BtlSprite_SetFlip((BattleSprite*)temp_r4, 1);
            }
            /* Duplicate return node #24. Try simplifying control flow for better match */
            return var_r5;
        case 1:
            if (BtlEnmMgr_IsSpecialActive() != 0) {
                return 1;
            }
            BtlSprite_Update((BattleSprite*)temp_r4);
            if (SpriteMgr_IsAnimationFinished((Sprite*)temp_r4) != 0) {
                var_r5 = 0;
            }
            /* Duplicate return node #24. Try simplifying control flow for better match */
            return var_r5;
        case 2:
            if (BtlEnmMgr_IsSpecialActive() != 0) {
                return 1;
            }
            temp_r6 = ((Boss03*)temp_r4)->unk60;
            if (BtlEnmMgr_IsSubScreen((BattleSprite*)temp_r4) != 0) {
                var_r0 = 1;
            } else {
                var_r0 = 0;
            }
            BtlStage_WorldToScreen(var_r0, &spA, &sp8, ((Boss03*)temp_r6)->unk28, ((Boss03*)temp_r6)->unk2C,
                                   ((Boss03*)temp_r6)->unk30);
            BtlSprite_SetPosition((BattleSprite*)temp_r4, spA, sp8);
            BtlSprite_SetSortKey((BattleSprite*)temp_r4, 0x7FFFFFFF - ((Boss03*)((Boss03*)temp_r4)->unk60)->unk2C);
            BtlSprite_Render((BattleSprite*)temp_r4);
            /* Duplicate return node #24. Try simplifying control flow for better match */
            return var_r5;
        case 3:
            BtlSprite_Release((BattleSprite*)temp_r4);
            /* Duplicate return node #24. Try simplifying control flow for better match */
            return var_r5;
    }
}

static s32 BtlBoss03_EffCatch_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    s16    spA;
    s16    sp8;
    s32    var_r0;
    s32    var_r3;
    s32    var_r5;
    void*  temp_r0;
    void*  temp_r1;
    void*  temp_r6;
    void** temp_r4;

    temp_r4 = ((Boss03*)task)->unk18;
    var_r5  = 1;
    switch (stage) {
        default:
            return var_r5;
        case 0:
            MI_CpuSet(temp_r4, 0, 0x64);
            temp_r1 = args;
            if (((Boss03*)temp_r1)->unk7C == 0x2F) {
                var_r3 = 1;
            } else {
                var_r3 = 0;
            }
            func_ov017_02140b14((u32)(((Boss03*)temp_r1)->unk84 << 0x1E) >> 0x1E, (BattleSprite*)temp_r4, 3, var_r3);
            BtlSprite_SetAnimFromTable((BattleSprite*)temp_r4, 1, 1);
            temp_r0                   = args;
            ((Boss03*)temp_r4)->unk60 = temp_r0;
            if (((Boss03*)temp_r0)->unk24 == 1) {
                BtlSprite_SetFlip((BattleSprite*)temp_r4, 1);
            }
            /* Duplicate return node #24. Try simplifying control flow for better match */
            return var_r5;
        case 1:
            if (BtlEnmMgr_IsSpecialActive() != 0) {
                return 1;
            }
            BtlSprite_Update((BattleSprite*)temp_r4);
            if (SpriteMgr_IsAnimationFinished((Sprite*)temp_r4) != 0) {
                var_r5 = 0;
            }
            /* Duplicate return node #24. Try simplifying control flow for better match */
            return var_r5;
        case 2:
            if (BtlEnmMgr_IsSpecialActive() != 0) {
                return 1;
            }
            temp_r6 = ((Boss03*)temp_r4)->unk60;
            if (BtlEnmMgr_IsSubScreen((BattleSprite*)temp_r4) != 0) {
                var_r0 = 1;
            } else {
                var_r0 = 0;
            }
            BtlStage_WorldToScreen(var_r0, &spA, &sp8, ((Boss03*)temp_r6)->unk28, ((Boss03*)temp_r6)->unk2C,
                                   ((Boss03*)temp_r6)->unk30);
            BtlSprite_SetPosition((BattleSprite*)temp_r4, spA, sp8);
            BtlSprite_SetSortKey((BattleSprite*)temp_r4, 0x7FFFFFFF - ((Boss03*)((Boss03*)temp_r4)->unk60)->unk2C);
            BtlSprite_Render((BattleSprite*)temp_r4);
            /* Duplicate return node #24. Try simplifying control flow for better match */
            return var_r5;
        case 3:
            BtlSprite_Release((BattleSprite*)temp_r4);
            /* Duplicate return node #24. Try simplifying control flow for better match */
            return var_r5;
    }
}

static s32 BtlBoss03_EffPress_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    s16    spA;
    s16    sp8;
    s16    temp_r0_2;
    s32    var_r0;
    s32    var_r0_2;
    s32    var_r3;
    s32    var_r5;
    void*  temp_r0;
    void*  temp_r1;
    void*  temp_r1_2;
    void** temp_r4;

    temp_r4 = ((Boss03*)task)->unk18;
    var_r5  = 1;
    switch (stage) {
        default:
            return var_r5;
        case 0:
            MI_CpuSet(temp_r4, 0, 0x68);
            temp_r1 = args;
            if (((Boss03*)temp_r1)->unk7C == 0x2F) {
                var_r3 = 1;
            } else {
                var_r3 = 0;
            }
            func_ov017_02140b14((u32)(((Boss03*)temp_r1)->unk84 << 0x1E) >> 0x1E, (BattleSprite*)temp_r4, 3, var_r3);
            BtlSprite_SetAnimFromTable((BattleSprite*)temp_r4, 2, 1);
            temp_r0                   = args;
            ((Boss03*)temp_r4)->unk60 = temp_r0;
            if (((Boss03*)temp_r0)->unk24 == 1) {
                BtlSprite_SetFlip((BattleSprite*)temp_r4, 1);
            }
            /* Duplicate return node #31. Try simplifying control flow for better match */
            return var_r5;
        case 1:
            temp_r0_2 = ((Boss03*)temp_r4)->unk64;
            if (temp_r0_2 == 0) {
                ((Boss03*)temp_r4)->unk64 = (s16)(temp_r0_2 + 1);
                temp_r1_2                 = ((Boss03*)temp_r4)->unk60;
                if (BtlEnmMgr_IsSubScreen(((Boss03*)temp_r4)->unk60 + 0x84) != 0) {
                    var_r0 = BtlStage_ToScreenX(1, ((Boss03*)temp_r1_2)->unk28);
                } else {
                    var_r0 = BtlStage_ToScreenX(0, ((Boss03*)temp_r1_2)->unk28);
                }
                BtlSe_PlayPanned(SEIDX_SE_B006_TUKAMIKOUGEKI_02, var_r0);
            }
            if (data_ov017_02143a60 == 0) {
                return 0;
            }
            if (BtlEnmMgr_IsSpecialActive() != 0) {
                return 1;
            }
            BtlSprite_Update((BattleSprite*)temp_r4);
            if (SpriteMgr_IsAnimationFinished((Sprite*)temp_r4) != 0) {
                var_r5 = 0;
            }
            /* Duplicate return node #31. Try simplifying control flow for better match */
            return var_r5;
        case 2:
            if (BtlEnmMgr_IsSpecialActive() != 0) {
                return 1;
            }
            if (BtlEnmMgr_IsSubScreen((BattleSprite*)temp_r4) != 0) {
                var_r0_2 = 1;
            } else {
                var_r0_2 = 0;
            }
            BtlStage_WorldToScreen(var_r0_2, &spA, &sp8, ((Boss03*)((Boss03*)temp_r4)->unk60)->unk28,
                                   ((Boss03*)((Boss03*)temp_r4)->unk60)->unk2C, ((Boss03*)((Boss03*)temp_r4)->unk60)->unk30);
            BtlSprite_SetPosition((BattleSprite*)temp_r4, spA, sp8);
            BtlSprite_SetSortKey((BattleSprite*)temp_r4, 0x7FFFFFFF - ((Boss03*)((Boss03*)temp_r4)->unk60)->unk2C);
            BtlSprite_Render((BattleSprite*)temp_r4);
            /* Duplicate return node #31. Try simplifying control flow for better match */
            return var_r5;
        case 3:
            BtlSprite_Release((BattleSprite*)temp_r4);
            /* Duplicate return node #31. Try simplifying control flow for better match */
            return var_r5;
    }
}

static s32 BtlBoss03_EffRush_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Task_BtlBoss03_EffRush = {"Task_BtlBoss03_EffRush", BtlBoss03_EffRush_RunTask, 0x64};

static s32 BtlBoss03_EffRush_CreateTask(void* arg0) {
    void** sp8;
    void*  var_r0;

    sp8 = arg0;
    if (BtlEnmMgr_IsSubScreen((BattleSprite*)((u8*)arg0 + 0x84)) == 0) {
        var_r0 = &gBattle->mainPool;
    } else {
        var_r0 = &gBattle->subPool;
    }
    EasyTask_CreateTask(var_r0, &Task_BtlBoss03_EffRush, 0, 0, 0, &sp8);
}

static s32 BtlBoss03_EffRush_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    s16    spA;
    s16    sp8;
    s32    var_r0;
    s32    var_r3;
    s32    var_r5;
    void*  temp_r1;
    void*  temp_r6;
    void** temp_r4;

    temp_r4 = ((Boss03*)task)->unk18;
    var_r5  = 1;
    switch (stage) {
        default:
            return var_r5;
        case 0:
            MI_CpuSet(temp_r4, 0, 0x64);
            temp_r1 = args;
            if (((Boss03*)temp_r1)->unk7C == 0x2F) {
                var_r3 = 1;
            } else {
                var_r3 = 0;
            }
            func_ov017_02140b14((u32)(((Boss03*)temp_r1)->unk84 << 0x1E) >> 0x1E, (BattleSprite*)(temp_r4 + 4), 4, var_r3);
            BtlSprite_SetAnimFromTable((BattleSprite*)temp_r4 + 4, 0, 0);
            if (((Boss03*)args)->unk24 == 1) {
                BtlSprite_SetFlip((BattleSprite*)temp_r4 + 4, 1);
            }
            *temp_r4 = *(void**)args;
            /* Duplicate return node #25. Try simplifying control flow for better match */
            return var_r5;
        case 1:
            if (BtlEnmMgr_IsSpecialActive() != 0) {
                return 1;
            }
            if (Sprite_HasAnimation(*temp_r4 + 0x84) == 0) {
                var_r5 = 0;
            }
            BtlSprite_Update((BattleSprite*)temp_r4 + 4);
            /* Duplicate return node #25. Try simplifying control flow for better match */
            return var_r5;
        case 2:
            if (BtlEnmMgr_IsSpecialActive() != 0) {
                return 1;
            }
            temp_r6 = *temp_r4;
            if (BtlEnmMgr_IsSubScreen((BattleSprite*)(temp_r4 + 4)) != 0) {
                var_r0 = 1;
            } else {
                var_r0 = 0;
            }
            BtlStage_WorldToScreen(var_r0, &spA, &sp8, ((Boss03*)temp_r6)->unk28, ((Boss03*)temp_r6)->unk2C,
                                   ((Boss03*)temp_r6)->unk30);
            BtlSprite_SetPosition((BattleSprite*)temp_r4 + 4, spA, sp8);
            BtlSprite_SetSortKey((BattleSprite*)temp_r4 + 4, 0x7FFFFFFF - ((Boss03*)*temp_r4)->unk2C);
            BtlSprite_Render((BattleSprite*)temp_r4 + 4);
            /* Duplicate return node #25. Try simplifying control flow for better match */
            return var_r5;
        case 3:
            BtlSprite_Release((BattleSprite*)temp_r4 + 4);
            /* Duplicate return node #25. Try simplifying control flow for better match */
            return var_r5;
    }
}

/// MARK: BtlBoss03_FailPly

typedef struct {
    /* 0x00 */ char  unk_00[0x28];
    /* 0x28 */ void* unk_28;
    /* 0x2C */ char  unk_2C[0x4];
    /* 0x30 */ s32   unk_30;
    /* 0x34 */ s32   unk_34;
    /* 0x38 */ s32   unk_38;
    /* 0x3C */ s32   unk_3C;
    /* 0x40 */ char  unk_40[0x54 - 0x40];
    /* 0x54 */ s32   unk_54;
} UnkFailPlyStruct;

typedef struct {
    /* 0x00 */ void*             unk_00;
    /* 0x04 */ UnkFailPlyStruct* unk_04;
    /* 0x08 */ u32               unk_08;
    /* 0x0C */ BattleAttackArgs  args; // copy of the owner's baseArgs
} BtlBoss03_FailPly;                   // Size: 0x14

typedef struct {
    /* 0x0 */ s32 unk_0;
    /* 0x4 */ s32 unk_4;
} BtlBoss03_FailPly_Args;

static s32 BtlBoss03_FailPly_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlBoss03_FailPly = {"Tsk_BtlBoss03_FailPly", BtlBoss03_FailPly_RunTask, 0x14};

static void BtlBoss03_FailPly_CreateTask(s32 arg0, s32 arg1) {
    BtlBoss03_FailPly_Args args;
    TaskPool*              taskPool;

    args.unk_0 = arg0;
    args.unk_4 = arg1;
    if (BtlEnmMgr_IsSubScreen((BattleSprite*)((u8*)arg0 + 0x84)) == 0) {
        taskPool = &gBattle->mainPool;
    } else {
        taskPool = &gBattle->subPool;
    }
    EasyTask_CreateTask(taskPool, &Tsk_BtlBoss03_FailPly, NULL, 0, NULL, &args);
}

static s32 BtlBoss03_FailPly_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlBoss03_FailPly*      failPly     = task->data;
    BtlBoss03_FailPly_Args* failPlyArgs = args;

    void* temp_r4 = ((Boss03*)task)->unk18;
    s32   var_r5  = 1;

    switch (stage) {
        case 0: {
            failPly->unk_04 = failPlyArgs->unk_4;

            void* temp_r3               = failPlyArgs->unk_0;
            failPly->args.power         = (u16)((Boss03*)temp_r3)->unk4;
            failPly->args.comboFrames   = (u16)((Boss03*)temp_r3)->unk6;
            failPly->args.powerPercent  = (u16)((Boss03*)temp_r3)->unk8;
            failPly->args.effectPercent = (u16)((Boss03*)temp_r3)->unkA;
            failPly->unk_00             = failPlyArgs->unk_0;

            if (BtlEnmMgr_IsSubScreen(failPlyArgs->unk_0 + 0x84) != 0) {
                failPly->unk_08 = 251;
            } else {
                failPly->unk_08 = 245;
            }
        } break;

        case 1: {
            if (failPly->unk_04->unk_30 + (failPly->unk_04->unk_38 + failPly->unk_04->unk_3C) >= 0) {
                BtlBoss03_EffPress_CreateTask(failPly->unk_00);
                failPly->unk_04->unk_54 &= ~0x20000;
                failPly->unk_04->unk_54 &= ~0x4000;
                gBattle->flags &= ~BATTLE_FLAG_NO_LEVEL_UP;
                BtlHit_AttackCharacter(BtlHit_GetAttackInfo(failPly->unk_08), &failPly->args, failPly->unk_04->unk_28);
                BtlMgr_AddExp(0);
                var_r5 = 0;
            }
        } break;
    }
    return var_r5;
}

static void* func_ov017_0213ece0(u32 arg0) {
    switch (arg0) {
        default:
            return NULL;
        case 0:
            return &data_ov009_02124610[2];
        case 1:
            return &data_ov009_02123944;
        case 2:
            return func_ov009_020f3448(4);
        case 3:
            return func_ov009_020f6f88(2);
        case 4:
            return &data_ov009_02124154[4];
    }
}

/// MARK: BtlBoss03_KindanMgr

static s32 BtlBoss03_KindanMgr_Init(void* arg0, s32);
static s32 BtlBoss03_KindanMgr_Update(void* arg0);
static s32 BtlBoss03_KindanMgr_Destroy(s32 arg0);

static s32 BtlBoss03_KindanMgr_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Task_BtlBoss03_KindanMgr = {"Task_BtlBoss03_KindanMgr", BtlBoss03_KindanMgr_RunTask, 0x88};

static void BtlBoss03_KindanMgr_CreateTask(void) {
    s32 sp8;

    data_ov017_02143a64 = EasyTask_CreateTask(&gBattle->commonPool, &Task_BtlBoss03_KindanMgr, 0, 0, 0, &sp8);
}

static void func_ov017_0213ed98(s32 arg0, void* arg1) {
    void* temp_r0 = EasyTask_GetTaskData(&gBattle->commonPool, data_ov017_02143a64);

    ((Boss03*)temp_r0)->unk8 = arg0;
    ((Boss03*)temp_r0)->unkC = arg1;
}

static void func_ov017_0213edd4(void) {
    void* temp_r0 = EasyTask_GetTaskData(&gBattle->commonPool, data_ov017_02143a64);

    ((Boss03*)temp_r0)->unk38 = (s16)(((Boss03*)temp_r0)->unk38 + 1);
}

static void func_ov017_0213ee0c(void) {
    void* temp_r0 = EasyTask_GetTaskData(&gBattle->commonPool, data_ov017_02143a64);

    s16 temp_r1 = ((Boss03*)temp_r0)->unk38;
    if ((s32)temp_r1 > 0) {
        ((Boss03*)temp_r0)->unk38 = (s16)(temp_r1 - 1);
    }
}

static void* func_ov017_0213ee48(s32 arg0, s32 arg1) {
    void* temp_r0 = EasyTask_GetTaskData(&gBattle->commonPool, data_ov017_02143a64);

    if (arg0 == 1) {
        return EasyTask_GetTaskData(&gBattle->subPool, ((Boss03*)(temp_r0 + (arg1 * 8)))->unk40);
    }
    return EasyTask_GetTaskData(&gBattle->mainPool, ((Boss03*)(temp_r0 + (arg1 * 8)))->unk44);
}

static s32 func_ov017_0213eeb8(void) {
    s32   var_r3;
    void* temp_r0;
    void* temp_r2;

    temp_r0 = EasyTask_GetTaskData(&gBattle->commonPool, data_ov017_02143a64);
    if ((func_ov003_020cb348(temp_r0 + 0x64, 0) > 1) || (func_ov003_020cb348(temp_r0 + 0x64, 1) > 1)) {
        return 0;
    }
    var_r3 = 0;
loop_4:
    temp_r2 = temp_r0 + (var_r3 * 8);
    if ((((Boss03*)temp_r2)->unk40 == -1) && (((Boss03*)temp_r2)->unk44 == -1)) {
        var_r3 += 1;
        if (var_r3 >= 4) {
            return 1;
        }
        goto loop_4;
    }
    return 0;
}

static s32 func_ov017_0213ef4c(void) {
    s16   temp_r1_2;
    s16   temp_r2;
    s32   var_r3;
    s32   var_r4;
    void* temp_r0;
    void* temp_r1;

    var_r4  = 0;
    temp_r0 = EasyTask_GetTaskData(&gBattle->commonPool, data_ov017_02143a64);
    var_r3  = 0;
    do {
        temp_r1   = temp_r0 + (var_r3 * 2);
        temp_r2   = ((Boss03*)temp_r1)->unk24;
        temp_r1_2 = ((Boss03*)temp_r1)->unk2E;
        var_r3 += 1;
        var_r4 += temp_r2 - temp_r1_2;
    } while (var_r3 < 5);
    return var_r4 - ((Boss03*)temp_r0)->unk38;
}

static void func_ov017_0213efa8(s32* arg0, s32* arg1) {
    void* temp_r0;
    s32   temp_r3;
    s32   var_r0;
    s32   var_r5;
    s32   var_r6;
    u16   temp_r5;
    void* temp_r1;
    void* temp_r1_2;
    void* temp_r2;
    void* temp_r4;

    temp_r4 = EasyTask_GetTaskData(&gBattle->commonPool, data_ov017_02143a64);
    func_ov017_0213ef4c();
    var_r0 = RNG_Next(0);
    var_r5 = 0;
loop_1:
    temp_r1 = temp_r4 + (var_r5 * 2);
    temp_r3 = var_r5 * 2;
    var_r0 -= ((Boss03*)temp_r1)->unk24 - ((Boss03*)temp_r1)->unk2E;
    if (var_r0 < 0) {
        temp_r1_2                             = temp_r4 + 0x2E;
        ((Boss03*)(temp_r4 + temp_r3))->unk2E = (s16)(((Boss03*)(temp_r4 + temp_r3))->unk2E + 1);
    } else {
        var_r5 += 1;
        if (var_r5 < 5) {
            goto loop_1;
        }
    }
    if (var_r5 == 5) {
        return;
    }
    temp_r5 = (u16)var_r5;
    var_r6  = 0;
loop_7:
    temp_r2 = temp_r4 + (var_r6 * 8);
    if ((((Boss03*)temp_r2)->unk40 == -1) && (((Boss03*)temp_r2)->unk44 == -1)) {

    } else {
        var_r6 += 1;
        if (var_r6 < 4) {
            goto loop_7;
        }
    }
    if (var_r6 == 4) {
        return;
    }
    temp_r0 = func_ov017_0213ece0((u32)temp_r5);
    if (func_ov003_020cb32c(temp_r4 + 0x64, temp_r0) == 0) {
        func_ov003_020cb264(temp_r4 + 0x64, temp_r0);
    }
    BtlBoss03_NoisAppr_CreateTask(temp_r5, arg0, arg1, temp_r4 + 0x40 + (var_r6 * 8), temp_r4 + 0x44 + (var_r6 * 8));
}

static void func_ov017_0213f0bc(s32 arg0) {
    s32   var_r5;
    void* temp_r0;
    void* temp_r0_2;
    void* temp_r4;

    temp_r4 = EasyTask_GetTaskData(&gBattle->commonPool, data_ov017_02143a64);
    var_r5  = 0;
    do {
        temp_r0 = func_ov017_0213ee48(arg0, var_r5);
        if ((temp_r0 != NULL) && !(((Boss03*)temp_r0)->unk54 & 4)) {
            if (arg0 == 1) {
                ((Boss03*)(temp_r4 + (var_r5 * 8)))->unk40 = BtlBoss03_BlckBall_Abs_CreateTask(arg0);
            } else {
                ((Boss03*)(temp_r4 + (var_r5 * 8)))->unk44 = BtlBoss03_BlckBall_Abs_CreateTask(arg0);
            }
        } else {
            temp_r0_2 = temp_r4 + (var_r5 * 8);
            if (arg0 == 1) {
                ((Boss03*)temp_r0_2)->unk40 = -1;
            } else {
                ((Boss03*)temp_r0_2)->unk44 = -1;
            }
        }
        var_r5 += 1;
    } while (var_r5 < 4);
}

static void func_ov017_0213f15c(s32 arg0) {
    s32   var_r6;
    void* temp_r0;
    void* temp_r0_2;
    void* temp_r5;

    temp_r5 = EasyTask_GetTaskData(&gBattle->commonPool, data_ov017_02143a64);
    var_r6  = 0;
    do {
        if (arg0 == 1) {
            temp_r0 = EasyTask_GetTaskById(&gBattle->subPool, ((Boss03*)(temp_r5 + (var_r6 * 8)))->unk40);
            if (temp_r0 != NULL) {
                ((Boss03*)temp_r0)->unk4 = (u16)(((Boss03*)temp_r0)->unk4 | 0x10);
            }
            ((Boss03*)(temp_r5 + (var_r6 * 8)))->unk40 = -1;
        } else {
            temp_r0_2 = EasyTask_GetTaskById(&gBattle->mainPool, ((Boss03*)(temp_r5 + (var_r6 * 8)))->unk44);
            if (temp_r0_2 != NULL) {
                ((Boss03*)temp_r0_2)->unk4 = (u16)(((Boss03*)temp_r0_2)->unk4 | 0x10);
            }
            ((Boss03*)(temp_r5 + (var_r6 * 8)))->unk44 = -1;
        }
        var_r6 += 1;
    } while (var_r6 < 4);
}

static void func_ov017_0213f20c(u8 arg0) {
    void* temp_r0;

    temp_r0 = EasyTask_GetTaskData(&gBattle->commonPool, data_ov017_02143a64);
    if (((u32)(((Boss03*)temp_r0)->unk3C << 0x1F) >> 0x1F) == arg0) {
        return;
    }
    ((Boss03*)temp_r0)->unk3A = 0;
    ((Boss03*)temp_r0)->unk3C = (u8)((((Boss03*)temp_r0)->unk3C & ~1) | (arg0 & 1));
    if (func_ov017_0213eeb8() == 0) {
        return;
    }
    func_ov003_020cb304(temp_r0 + 0x64, 0);
    func_ov003_020cb304(temp_r0 + 0x64, 1);
    func_ov017_0213f394(temp_r0);
    func_ov017_0213f4cc(temp_r0);
}

static u32 func_ov017_0213f2a8(void* arg0) {
    void* var_r6_2;
    s32   var_ip;
    s32   var_lr;
    s32   var_r10;
    s32   var_r3;
    u16   var_r6;
    u16*  temp_r8;
    u32   var_r5;
    u32   var_r9;
    void* temp_r1;

    var_r5 = 0;
    var_r6 = 0;
    do {
        void* iden = func_ov017_0213ece0((u32)var_r6);
        temp_r1    = arg0 + (var_r6 * 4);
        var_r6 += 1;
        ((Boss03*)temp_r1)->unk10 = func_ov003_020cb368(iden);
    } while ((s32)var_r6 < 5);
    var_r3 = 0;
    do {
        if (var_r3 == 0) {
            var_r6_2 = &data_ov017_02143774;
        } else {
            var_r6_2 = &data_ov017_02143790;
        }
        var_ip = 0;
        if (7 > 0) {
            do {
                temp_r8 = *((u16**)((u8*)var_r6_2 + (var_ip * 4)));
                var_r9  = 0;
                var_r10 = 0;
            loop_8:
                var_lr = 0;
                if (*temp_r8 != 5) {
                loop_9:
                    if (var_r10 == *(temp_r8 + (var_lr * 2))) {
                        var_r9 += ((Boss03*)(arg0 + (var_r10 * 4)))->unk10;
                    } else {
                        var_lr += 1;
                        if (*(temp_r8 + (var_lr * 2)) != 5) {
                            goto loop_9;
                        }
                    }
                }
                var_r10 += 1;
                if (var_r10 < 5) {
                    goto loop_8;
                }
                var_ip += 1;
                if (var_r5 < var_r9) {
                    var_r5 = var_r9;
                }
            } while (var_ip < 7);
        }
        var_r3 += 1;
    } while (var_r3 < 2);
    return var_r5;
}

static void func_ov017_0213f394(void* arg0) {
    void* var_r4;
    s32   var_r0;
    s32   var_r1;
    s32   var_r4_2;
    u16   temp_r1;
    u16   var_r2;
    u16*  temp_r3;
    void* temp_r0;
    void* temp_r2;

    if (((u32)(((Boss03*)arg0)->unk3C << 0x1F) >> 0x1F) == 0) {
        var_r4 = &data_ov017_02143774;
    } else {
        var_r4 = &data_ov017_02143790;
    }
    if (((Boss03*)arg0)->unk60 == 0xFFFF) {
        ((Boss03*)arg0)->unk60 = (u16)RNG_Next(7);
        ((Boss03*)arg0)->unk3A = (u16)(((Boss03*)arg0)->unk3A | (1 << ((Boss03*)arg0)->unk60));
    } else {
        if (func_02047e84(((Boss03*)arg0)->unk3A) == 7) {
            ((Boss03*)arg0)->unk3A = 0U;
        }
        var_r0 = RNG_Next(7 - func_02047e84(((Boss03*)arg0)->unk3A));
        var_r2 = 0;
        if (7 > 0) {
        loop_9:
            if (!(((Boss03*)arg0)->unk3A & (1 << var_r2))) {
                if (var_r0 == 0) {
                    ((Boss03*)arg0)->unk3A = (u16)(((Boss03*)arg0)->unk3A | (1 << var_r2));
                    ((Boss03*)arg0)->unk60 = var_r2;
                } else {
                    var_r0 = (s32)(u16)(var_r0 - 1);
                    goto block_13;
                }
            } else {
            block_13:
                var_r2 += 1;
                if ((s32)var_r2 < 7) {
                    goto loop_9;
                }
            }
        }
    }
    var_r1   = 0;
    temp_r3  = ((u16**)var_r4)[((Boss03*)arg0)->unk60];
    var_r4_2 = 0;
    do {
        temp_r0                   = arg0 + (var_r1 * 2);
        ((Boss03*)temp_r0)->unk24 = 0;
        var_r1 += 1;
        ((Boss03*)temp_r0)->unk2E = 0;
    } while (var_r1 < 5);
    if (*temp_r3 == 5) {
        return;
    }
    do {
        temp_r1 = *(temp_r3 + (var_r4_2 * 2));
        var_r4_2 += 1;
        temp_r2                   = arg0 + (temp_r1 * 2);
        ((Boss03*)temp_r2)->unk24 = (s16)(((Boss03*)temp_r2)->unk24 + 1);
    } while (*(temp_r3 + (var_r4_2 * 2)) != 5);
}

static void func_ov017_0213f4cc(void* arg0) {
    void* var_r4;
    s32   var_r1;
    s32   var_r7;
    u16   var_r6;
    u16*  temp_r5;
    void* var_r8;

    var_r7 = 0;
    if (((u32)(((Boss03*)arg0)->unk3C << 0x1F) >> 0x1F) == 0) {
        var_r4 = &data_ov017_02143774;
    } else {
        var_r4 = &data_ov017_02143790;
    }
    func_ov003_020cb128(arg0 + 0x78, NULL, 0);
    func_ov003_020cb128(arg0 + 0x80, NULL, 0);
    var_r6  = 0;
    var_r8  = arg0 + 0x78;
    temp_r5 = ((u16**)var_r4)[((Boss03*)arg0)->unk60];
    do {
        var_r1 = 0;
        if (*temp_r5 != 5) {
        loop_5:
            if (var_r6 == *(temp_r5 + (var_r1 * 2))) {
                func_ov003_020cb128(var_r8, func_ov017_0213ece0((u32)var_r6), var_r7);
                var_r8 += 8;
                var_r7 += ((Boss03*)(arg0 + (var_r6 * 4)))->unk10;
            } else {
                var_r1 += 1;
                if (*(temp_r5 + (var_r1 * 2)) != 5) {
                    goto loop_5;
                }
            }
        }
        var_r6 += 1;
    } while ((s32)var_r6 < 5);
}

static s16 func_ov017_0213f59c(void* arg0) {
    s16 temp_r1;
    s16 var_r3;
    s32 var_r2;

    var_r3 = 0;
    var_r2 = 0;
    do {
        temp_r1 = ((Boss03*)(arg0 + (var_r2 * 2)))->unk24;
        var_r2 += 1;
        var_r3 += temp_r1;
    } while (var_r2 < 5);
    return var_r3;
}

static s16 func_ov017_0213f5cc(void* arg0) {
    s16 temp_r1;
    s16 var_r3;
    s32 var_r2;

    var_r3 = 0;
    var_r2 = 0;
    do {
        temp_r1 = ((Boss03*)(arg0 + (var_r2 * 2)))->unk2E;
        var_r2 += 1;
        var_r3 += temp_r1;
    } while (var_r2 < 5);
    return var_r3;
}

static s32 func_ov017_0213f5fc(s32 arg0) {
    s32 sp0;

    sp0 = 1;
    if (func_ov003_020cb498(arg0, 0x3C, func_ov017_0213f630, &sp0) == 0) {
        sp0 = 0;
    }
    return sp0;
}

static s32 func_ov017_0213f630(s32 arg0, BattleEnemyActor* arg1, void* arg2) {
    s32   temp_r1;
    void* temp_r0;

    if (*(s32*)arg2 == 0) {
        return 0;
    }
    if ((s32)((Boss03*)arg1)->unk7C >= 0x20) {
        return 0;
    }
    temp_r0 = BtlEnmMgr_GetSpriteDesc(arg1);
    temp_r1 = ((Boss03*)arg1)->unk7C;
    if ((temp_r1 != 3) && (temp_r1 != 0x10)) {
        goto block_11;
    }
    if ((((Boss03*)arg1)->unkC8 != ((Boss03*)temp_r0)->unk8) && (BtlEnmAi_IsBusy(arg1) == 0) && (((Boss03*)arg1)->unk5C != 4))
    {
        *(s32*)arg2 = 0;
        return 0;
    }
block_11:
    if (((Boss03*)arg1)->unk18C & 0x10) {
        *(s32*)arg2 = 0;
        return 0;
    }
    return 1;
}

static s32 BtlBoss03_KindanMgr_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    void* kindanMgr = task->data;

    switch (stage) {
        case 0:
            return BtlBoss03_KindanMgr_Init(kindanMgr, args);
        case 1:
            return BtlBoss03_KindanMgr_Update(kindanMgr);
        case 3:
            return BtlBoss03_KindanMgr_Destroy(kindanMgr);
    }
    return 1;
}

static s32 BtlBoss03_KindanMgr_Init(void* arg0, s32) {
    s32   var_r2;
    u32   temp_r5;
    void* temp_r0;

    MI_CpuSet(arg0, 0, 0x88);
    var_r2                 = 0;
    ((Boss03*)arg0)->unk0  = 0;
    ((Boss03*)arg0)->unk38 = 0;
    ((Boss03*)arg0)->unk24 = 0;
    ((Boss03*)arg0)->unk26 = 0;
    ((Boss03*)arg0)->unk28 = 0;
    ((Boss03*)arg0)->unk2A = 0;
    ((Boss03*)arg0)->unk2C = 8;
    ((Boss03*)arg0)->unk2E = 0;
    ((Boss03*)arg0)->unk30 = 0;
    ((Boss03*)arg0)->unk32 = 0;
    ((Boss03*)arg0)->unk34 = 0;
    ((Boss03*)arg0)->unk36 = 0;
    do {
        temp_r0                   = arg0 + (var_r2 * 8);
        ((Boss03*)temp_r0)->unk40 = -1;
        var_r2 += 1;
        ((Boss03*)temp_r0)->unk44 = -1;
    } while (var_r2 < 4);
    ((Boss03*)arg0)->unk60 = 0xFFFF;
    func_ov017_0213f394(arg0);
    temp_r5 = func_ov017_0213f2a8(arg0);
    func_ov017_0213f4cc(arg0);
    func_ov003_020cb130(arg0 + 0x64, arg0 + 0x78, 2, temp_r5, &data_ov017_021437ac);
    func_ov003_020cb150(arg0 + 0x64);
    return 1;
}

static s32 BtlBoss03_KindanMgr_Update(void* arg0) {
    s32 sp4;
    s32 sp0;
    void (*temp_r2)(s32, s32);
    void (*temp_r3)(s32, s32, s32);
    s16   temp_r0_4;
    s16   temp_r1;
    s16   temp_r4;
    s32   temp_r0;
    s32   temp_r0_2;
    s32   temp_r0_5;
    s32   temp_r4_2;
    s32   temp_r4_3;
    s32   temp_r4_4;
    s32   temp_r4_5;
    s32   temp_r5;
    s32   temp_r5_2;
    s32   temp_r5_3;
    s32   temp_r5_4;
    s32   var_r11;
    s32   var_r2;
    s32   var_r4;
    s32   var_r5;
    s32   var_r6;
    s32   var_r7;
    s32   var_r8;
    s32   var_r9;
    void* temp_r0_3;

    sp4     = 0;
    sp0     = 0;
    var_r11 = 0;
    var_r5  = 0;
    var_r6  = 0;
    var_r9  = 0;
    var_r7  = arg0 + 0x40;
    var_r8  = arg0 + 0x44;
    do {
        if ((((Boss03*)(arg0 + (var_r9 * 8)))->unk40 != -1) && (EasyTask_ValidateTaskId(&gBattle->subPool, var_r7) == 0)) {
            var_r5 += 1;
        }
        if (((Boss03*)(arg0 + (var_r9 * 8)))->unk40 != -1) {
            sp0 += 1;
        }
        if ((((Boss03*)(arg0 + (var_r9 * 8)))->unk44 != -1) && (EasyTask_ValidateTaskId(&gBattle->mainPool, var_r8) == 0)) {
            var_r6 += 1;
        }
        temp_r0 = ((Boss03*)(arg0 + (var_r9 * 8)))->unk44;
        var_r9 += 1;
        if (temp_r0 != -1) {
            var_r11 += 1;
        }
        var_r7 += 8;
        var_r8 += 8;
    } while (var_r9 < 4);
    if ((var_r5 == 0) && (var_r6 == 0)) {

    } else {
        temp_r3 = ((Boss03*)arg0)->unk8;
        if (temp_r3 != NULL) {
            temp_r3(((Boss03*)arg0)->unkC, var_r5, var_r6);
        }
    }
    temp_r4 = func_ov017_0213f5cc(arg0);
    if ((temp_r4 == func_ov017_0213f59c(arg0)) && ((sp0 + var_r11) == 0) && (func_ov003_020cb348(arg0 + 0x64, 0) <= 1) &&
        (func_ov003_020cb348(arg0 + 0x64, 1) <= 1))
    {
        func_ov003_020cb304(arg0 + 0x64, 0);
        func_ov003_020cb304(arg0 + 0x64, 1);
        func_ov017_0213f394(arg0);
        func_ov017_0213f4cc(arg0);
    }
    temp_r4_2 = func_ov003_020cb3c4(1, 3);
    temp_r4_3 = temp_r4_2 + func_ov003_020cb3c4(1, 8);
    temp_r4_4 = temp_r4_3 + func_ov003_020cb3c4(1, 9);
    temp_r4_5 = temp_r4_4 + func_ov003_020cb3c4(1, 0x10);
    var_r4    = temp_r4_5 + func_ov003_020cb3c4(1, 0x1F);
    temp_r5   = func_ov003_020cb3c4(0, 3);
    temp_r5_2 = temp_r5 + func_ov003_020cb3c4(0, 8);
    temp_r5_3 = temp_r5_2 + func_ov003_020cb3c4(0, 9);
    temp_r5_4 = temp_r5_3 + func_ov003_020cb3c4(0, 0x10);
    temp_r0_2 = temp_r5_4 + func_ov003_020cb3c4(0, 0x1F);
    if (var_r4 <= temp_r0_2) {
        var_r4 = temp_r0_2;
    }
    var_r2 = 0;
    do {
        temp_r0_3 = arg0 + (var_r2 * 2);
        temp_r1   = ((Boss03*)temp_r0_3)->unk24;
        temp_r0_4 = ((Boss03*)temp_r0_3)->unk2E;
        var_r2 += 1;
        temp_r0_5 = sp4 + (temp_r1 - temp_r0_4);
        sp4       = temp_r0_5;
    } while (var_r2 < 5);
    if ((temp_r0_5 > 0) && (var_r4 < 4)) {
        temp_r2 = ((Boss03*)arg0)->unk0;
        if (temp_r2 != NULL) {
            temp_r2(((Boss03*)arg0)->unk4, 4 - var_r4);
        }
    }
    return 1;
}

static s32 BtlBoss03_KindanMgr_Destroy(s32 arg0) {
    func_ov003_020cb194(arg0 + 0x64);
    return 1;
}

/// MARK: BtlBoss03_NoisAppr

typedef struct {
    /* 0x00 */ s16                unk_0;
    /* 0x02 */ s16                unk_2;
    /* 0x04 */ Unk_From_NoisAppr* unk_4;
    /* 0x08 */ Unk_From_NoisAppr* unk_8;
} BtlBoss03_NoisAppr;

typedef struct {
    /* 0x0 */ s32   unk_0;
    /* 0x4 */ s32   unk_4;
    /* 0x8 */ void* unk_8;
    /* 0xC */ void* unk_C;
} Appr;

static Appr data_ov017_021428f8[5] = {};

typedef struct {
    /* 0x00 */ u16   unk_0;
    /* 0x02 */ char  pad_2[2];
    /* 0x04 */ Vec*  unk_4;
    /* 0x08 */ Vec*  unk_8;
    /* 0x0C */ void* unk_C;
    /* 0x10 */ void* unk_10;
} BtlBoss03_NoisAppr_Args;

typedef struct {
    s32 unk_0;
    s16 unk_4;
    u16 unk_6;
    Vec unk_8;
} ApprBlob;

static s32 BtlBoss03_NoisAppr_Init(BtlBoss03_NoisAppr* noisAppr, void*);
static s32 BtlBoss03_NoisAppr_Update(BtlBoss03_NoisAppr* noisAppr);
static s32 BtlBoss03_NoisAppr_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle data_ov017_021428ec = {"Task_BtlBoss03_NoisAppr", BtlBoss03_NoisAppr_RunTask, 0x0C};

static void BtlBoss03_NoisAppr_CreateTask(u16 arg0, s32 arg1, s32 arg2, void* arg3, void* arg4) {
    BtlBoss03_NoisAppr_Args args;
    args.unk_4  = arg1;
    args.unk_8  = arg2;
    args.unk_0  = arg0;
    args.unk_C  = arg3;
    args.unk_10 = arg4;
    EasyTask_CreateTask(&gBattle->commonPool, &data_ov017_021428ec, 0, 0, 0, &args);
}

static s32 BtlBoss03_NoisAppr_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlBoss03_NoisAppr* noisAppr = task->data;

    switch (stage) {
        case 0:
            return BtlBoss03_NoisAppr_Init(noisAppr, args);
        case 1:
            return BtlBoss03_NoisAppr_Update(noisAppr);
        default:
            return 1;
    }
}

static s32 BtlBoss03_NoisAppr_Init(BtlBoss03_NoisAppr* noisAppr, void* arg1) {
    BtlBoss03_NoisAppr_Args* noisApprArgs = arg1;

    s32 sp34;
    s32 sp30;
    s32 sp2C;
    u16 sp2A;
    u16 sp28;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    u16 sp16;

    void* var_r4 = NULL;
    void* var_r5 = NULL;

    ApprBlob blob0;
    ApprBlob blob1;

    MI_CpuSet(noisAppr, 0, sizeof(BtlBoss03_NoisAppr));

    if (noisApprArgs->unk_4 != 0) {
        blob0.unk_0 = data_ov017_021428f8[noisApprArgs->unk_0].unk_0;
        blob0.unk_4 = data_ov017_021428f8[noisApprArgs->unk_0].unk_4;
        blob0.unk_6 &= ~1;
        var_r4        = data_ov017_021428f8[noisApprArgs->unk_0].unk_C;
        blob0.unk_8.x = noisApprArgs->unk_4->x;
        blob0.unk_8.y = noisApprArgs->unk_4->y;
        blob0.unk_8.z = noisApprArgs->unk_4->z;
    }

    if (noisApprArgs->unk_8 != 0) {
        blob1.unk_0 = data_ov017_021428f8[noisApprArgs->unk_0].unk_0;
        blob1.unk_4 = data_ov017_021428f8[noisApprArgs->unk_0].unk_4;
        var_r5      = data_ov017_021428f8[noisApprArgs->unk_0].unk_8;
        blob1.unk_6 &= ~1;
        blob1.unk_8.x = noisApprArgs->unk_8->x;
        blob1.unk_8.y = noisApprArgs->unk_8->y;
        blob1.unk_8.z = noisApprArgs->unk_8->z;
    }

    s32 spC, sp8;
    BtlEnmMgr_CreatePairTasks(var_r4, var_r5, &blob0, &blob1, &spC, &sp8);

    noisAppr->unk_4 = NULL;
    noisAppr->unk_8 = NULL;

    if (noisApprArgs->unk_4 != NULL) {
        noisAppr->unk_4 = EasyTask_GetTaskData(&gBattle->subPool, spC);
        ((Boss03*)noisAppr->unk_4)->unk54 |= 0x20;
        ((Boss03*)noisAppr->unk_4)->unk54 |= 0x10;
    }

    if (noisApprArgs->unk_8 != NULL) {
        noisAppr->unk_8 = EasyTask_GetTaskData(&gBattle->mainPool, sp8);
        ((Boss03*)noisAppr->unk_8)->unk54 |= 0x20;
        ((Boss03*)noisAppr->unk_8)->unk54 |= 0x10;
    }

    noisApprArgs->unk_C  = spC;
    noisApprArgs->unk_10 = sp8;
    return 1;
}

static s32 BtlBoss03_NoisAppr_Update(BtlBoss03_NoisAppr* noisAppr) {
    if ((noisAppr->unk_4 != NULL) && (((Boss03*)noisAppr->unk_4)->unk54 & 4)) {
        noisAppr->unk_4 = NULL;
    }

    if ((noisAppr->unk_8 != NULL) && (((Boss03*)noisAppr->unk_8)->unk54 & 4)) {
        noisAppr->unk_8 = NULL;
    }

    if ((noisAppr->unk_4 == NULL) && (noisAppr->unk_8 == NULL)) {
        return 0;
    }

    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 1;
    }

    switch (noisAppr->unk_2) {
        case 0: {
            if ((noisAppr->unk_4 != NULL) && (noisAppr->unk_4->unk_1A8 == 0) && (noisAppr->unk_4->unk_1A4 == 1)) {
                noisAppr->unk_4->unk_1A6 = 1;
            }

            if ((noisAppr->unk_8 != NULL) && (noisAppr->unk_8->unk_1A8 == 0) && (noisAppr->unk_8->unk_1A4 == 1)) {
                noisAppr->unk_8->unk_1A6 = 1;
            }

            if (((noisAppr->unk_4 != NULL) && (noisAppr->unk_4->unk_1A8 == 3)) ||
                ((noisAppr->unk_8 != NULL) && (noisAppr->unk_8->unk_1A8 == 3)))
            {
                noisAppr->unk_0 = 0;
                noisAppr->unk_2++;
            }
            noisAppr->unk_0++;
        } break;

        case 1: {
            if (noisAppr->unk_0 == 0xA) {
                if (noisAppr->unk_4 != NULL) {
                    ((Boss03*)noisAppr->unk_4)->unk54 &= ~0x20;
                    ((Boss03*)noisAppr->unk_4)->unk54 &= ~0x10;
                }

                if (noisAppr->unk_8 != NULL) {
                    ((Boss03*)noisAppr->unk_8)->unk54 &= ~0x20;
                    ((Boss03*)noisAppr->unk_8)->unk54 &= ~0x10;
                }
                return 0;
            }
            noisAppr->unk_0++;
        } break;
    }

    return 1;
}

/// MARK: BtlBoss03_NoisAttk

static s32 BtlBoss03_NoisAttk_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Task_BtlBoss03_NoisAttk = {"Task_BtlBoss03_NoisAttk", BtlBoss03_NoisAttk_RunTask, 0x10C};

static void BtlBoss03_NoisAttk_CreateTask(s32* arg0) {
    TaskPool* taskPool;

    if (BtlEnmMgr_IsSubScreen((BattleSprite*)((u8*)arg0 + 0x84)) == 0) {
        taskPool = &gBattle->mainPool;
    } else {
        taskPool = &gBattle->subPool;
    }
    EasyTask_CreateTask(taskPool, &Task_BtlBoss03_NoisAttk, 0, 0, 0, arg0);
}

static s16 func_ov017_0213fec0(void* arg0, s32 arg1) {
    return func_ov003_020cb910(arg0 + 0xF8, arg0 + 0xFC, arg0 + 0x100, ((Boss03*)arg0)->unk88, ((Boss03*)arg0)->unk8C,
                               ((Boss03*)arg0)->unk90, ((Boss03*)arg0)->unkEC, ((Boss03*)arg0)->unkF0, ((Boss03*)arg0)->unkF4,
                               arg1);
}

static s32 BtlBoss03_NoisAttk_Init(TaskPool* pool, Task* task, void* args) {
    void* temp_r4;

    temp_r4 = ((Boss03*)args)->unk18;
    MI_CpuSet(temp_r4, 0, 0x10C);
    func_ov017_02140b14((u32)(((Boss03*)args)->unk84 << 0x1E) >> 0x1E, temp_r4, 0, 0);
    BtlActor_Init(temp_r4 + 0x60, ACTOR_KIND_OBJECT);
    ((Boss03*)temp_r4)->unkD0 = (s16)((Boss03*)args)->unk70;
    ((Boss03*)temp_r4)->unkD2 = (s16)((Boss03*)args)->unk72;
    ((Boss03*)temp_r4)->unkDC = args;
    ((Boss03*)temp_r4)->unkE8 = 1;
}

static s32 BtlBoss03_NoisAttk_Update(TaskPool* pool, Task* task, void* args) {
    s32   var_r0_2;
    s16   temp_ip;
    s16   temp_lr;
    s16   temp_r0;
    s16   temp_r0_2;
    s16   temp_r0_5;
    s16   temp_r1_7;
    s16   temp_r1_8;
    s16   temp_r2_3;
    s16   temp_r2_4;
    s32   temp_r1;
    s32   temp_r2_2;
    s32   var_r0;
    u16   var_r0_3;
    u32   temp_r1_6;
    u32   temp_r3_2;
    u32   temp_ret;
    void* temp_r0_3;
    void* temp_r0_4;
    void* temp_r1_2;
    void* temp_r1_3;
    void* temp_r1_4;
    void* temp_r1_5;
    void* temp_r2;
    void* temp_r3;
    void* temp_r4;

    temp_r4 = ((Boss03*)task->data)->unk18;
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 0;
    }
    temp_r2 = ((Boss03*)temp_r4)->unkDC;
    temp_r1 = ((Boss03*)temp_r2)->unk54;
    if (temp_r1 & 4) {
        ((Boss03*)temp_r2)->unk28                   = (s32)((Boss03*)temp_r4)->unk88;
        ((Boss03*)((Boss03*)temp_r4)->unkDC)->unk2C = (s32)((Boss03*)temp_r4)->unk8C;
        ((Boss03*)((Boss03*)temp_r4)->unkDC)->unk30 = (s32)((Boss03*)temp_r4)->unk90;
        return 0;
    }
    temp_r0 = ((Boss03*)temp_r4)->unkE4;
    switch (temp_r0) {
        default:
            break;
        case 0:
            temp_r0_2 = ((Boss03*)temp_r4)->unkE0;
            if (temp_r0_2 == 0) {
                ((Boss03*)temp_r2)->unk54    = (s32)(temp_r1 | 0x10);
                temp_r1_2                    = ((Boss03*)temp_r4)->unkDC;
                ((Boss03*)temp_r1_2)->unk1AC = (s32)((Boss03*)temp_r1_2)->unk28;
                temp_r1_3                    = ((Boss03*)temp_r4)->unkDC;
                ((Boss03*)temp_r1_3)->unk1B0 = (s32)((Boss03*)temp_r1_3)->unk2C;
                temp_r1_4                    = ((Boss03*)temp_r4)->unkDC;
                ((Boss03*)temp_r1_4)->unk1B4 = (s32)((Boss03*)temp_r1_4)->unk30;
            } else if (temp_r0_2 == 1) {
                ((Boss03*)temp_r2)->unk54 = (s32)(temp_r1 & ~0x10);
                BtlSprite_SetAnimFromTable(temp_r4, 3U, 1);
                temp_r0_3                    = ((Boss03*)temp_r4)->unkDC;
                ((Boss03*)temp_r0_3)->unk18C = (u16)(((Boss03*)temp_r0_3)->unk18C | 1);
                temp_r3                      = ((Boss03*)temp_r4)->unkDC;
                ((Boss03*)temp_r3)->unk54    = (s32)(((Boss03*)temp_r3)->unk54 | 0x10);
                ((Boss03*)temp_r4)->unk104   = 1;
                ((Boss03*)temp_r4)->unk88    = (s32)((Boss03*)((Boss03*)temp_r4)->unkDC)->unk28;
                ((Boss03*)temp_r4)->unk8C    = (s32)((Boss03*)((Boss03*)temp_r4)->unkDC)->unk2C;
                ((Boss03*)temp_r4)->unk90    = 0x8000;
                if (BtlEnmMgr_IsSubScreen(((Boss03*)temp_r4)->unkDC + 0x84) == 0) {
                    temp_r1_5                   = ((Boss03*)temp_r4)->unkDC;
                    ((Boss03*)temp_r1_5)->unk54 = (s32)(((Boss03*)temp_r1_5)->unk54 | 0x10000000);
                }
                BtlEnmAi_RemoveFromList(((Boss03*)temp_r4)->unkDC);
            }
            if (SpriteMgr_IsAnimationFinished(temp_r4) != 0) {
                ((Boss03*)temp_r4)->unkE0 = 0;
                ((Boss03*)temp_r4)->unkE4 = 1;
            } else {
                ((Boss03*)temp_r4)->unkE0 = (s16)(((Boss03*)temp_r4)->unkE0 + 1);
            }
            break;
        case 1:
            if (((Boss03*)temp_r4)->unkE0 == 0) {
                temp_ret = RNG_Next(0x64);
                BtlSprite_SetAnimFromTable(temp_r4, (u16)((temp_ret >> 0x1F) + (temp_ret / 50) + 4), 0);
                ((Boss03*)temp_r4)->unkE2                    = 0x1E;
                ((Boss03*)((Boss03*)temp_r4)->unkDC)->unk28  = -0x80000;
                ((Boss03*)((Boss03*)temp_r4)->unkDC)->unk1AC = -0x80000;
            }
            temp_lr   = ((Boss03*)temp_r4)->unkE0;
            temp_r2_2 = temp_lr - (0xF * (((u32)temp_lr >> 0x1F) + ((s32)(temp_lr + MULT_HI(0x88888889, temp_lr)) >> 3)));
            temp_r3_2 = temp_r2_2 << 0x10;
            temp_r2_3 = *(
                FX_SinCosTable_ +
                (((s32)(u16)((temp_r3_2 >> 0x1F) + ((s32)(MULT_HI(0x88888889, temp_r3_2) + (temp_r2_2 << 0x10)) >> 3)) >> 4) *
                 4));
            temp_r1_6 = (temp_r2_3 << 0xF) + 0x800;
            ((Boss03*)temp_r4)->unk90 =
                (s32)(((Boss03*)((Boss03*)temp_r4)->unkDC)->unk30 +
                      ((temp_r1_6 >> 0xC) |
                       (((((temp_r2_3 >> 0x1F) << 0xF) | ((u32)temp_r2_3 >> 0x11)) + M2C_CARRY(temp_r1_6)) << 0x14)));
            temp_r2_4 = ((Boss03*)temp_r4)->unkE0;
            if ((s32)temp_r2_4 < (s32)((Boss03*)temp_r4)->unkE2) {
                ((Boss03*)temp_r4)->unkE0 = (s16)(temp_r2_4 + 1);
            } else {
                ((Boss03*)temp_r4)->unkE0 = 0;
                ((Boss03*)temp_r4)->unkE4 = 2;
            }
            break;
        case 2:
            if (((Boss03*)temp_r4)->unkE0 == 0) {
                ((Boss03*)temp_r4)->unkE2 = 0x1E;
            }
            temp_r1_7 = ((Boss03*)temp_r4)->unkE0;
            if ((s32)temp_r1_7 < (s32)((Boss03*)temp_r4)->unkE2) {
                ((Boss03*)temp_r4)->unkE0 = (s16)(temp_r1_7 + 1);
            } else {
                ((Boss03*)temp_r4)->unkE0 = 0;
                ((Boss03*)temp_r4)->unkE4 = 3;
            }
            break;
        case 3:
            if (((Boss03*)temp_r4)->unkE0 == 0) {
                if (SndMgr_IsSEPlaying(SEIDX_SE_B005_KINDAN_NOISE_BULLET01) == 0) {
                    BtlSe_Play(SEIDX_SE_B005_KINDAN_NOISE_BULLET01);
                }
                if (func_ov003_020cb55c(((Boss03*)temp_r4)->unkDC) == 1) {
                    var_r0 = 1;
                } else {
                    var_r0 = 0;
                }
                if (var_r0 != 0) {
                    var_r0_2 = 1;
                } else {
                    var_r0_2 = 0;
                }
                temp_r0_4                 = func_ov003_020cc750(var_r0_2);
                ((Boss03*)temp_r4)->unkEC = (s32)((((Boss03*)temp_r0_4)->unk28 * 2) - ((Boss03*)temp_r4)->unk88);
                ((Boss03*)temp_r4)->unkF0 = (s32)((((Boss03*)temp_r0_4)->unk2C * 2) - ((Boss03*)temp_r4)->unk8C);
                ((Boss03*)temp_r4)->unkF4 = -0x8000;
                ((Boss03*)temp_r4)->unkE2 = func_ov017_0213fec0(temp_r4, 0x4000);
            }
            ((Boss03*)temp_r4)->unk88 = (s32)(((Boss03*)temp_r4)->unk88 + ((Boss03*)temp_r4)->unkF8);
            ((Boss03*)temp_r4)->unk8C = (s32)(((Boss03*)temp_r4)->unk8C + ((Boss03*)temp_r4)->unkFC);
            ((Boss03*)temp_r4)->unk90 = (s32)(((Boss03*)temp_r4)->unk90 + ((Boss03*)temp_r4)->unk100);
            if (BtlEnmMgr_IsSubScreen((BattleSprite*)temp_r4) != 0) {
                var_r0_3 = 0xFC;
            } else {
                var_r0_3 = 0xF6;
            }
            BtlEnmAi_AttackAt(var_r0_3, ((Boss03*)temp_r4)->unkDC, ((Boss03*)temp_r4)->unk88, ((Boss03*)temp_r4)->unk8C,
                              ((Boss03*)temp_r4)->unk90);
            temp_r1_8 = ((Boss03*)temp_r4)->unkE0;
            if ((s32)temp_r1_8 < (s32)((Boss03*)temp_r4)->unkE2) {
                ((Boss03*)temp_r4)->unkE0 = (s16)(temp_r1_8 + 1);
            } else {
                ((Boss03*)temp_r4)->unkE0 = 0;
                ((Boss03*)temp_r4)->unkE4 = 4;
            }
            break;
        case 4:
            temp_r0_5 = ((Boss03*)temp_r4)->unkE0;
            if (temp_r0_5 == 0) {
                ((Boss03*)temp_r4)->unkE0 = (s16)(temp_r0_5 + 1);
                BtlSprite_SetAnimFromTable(temp_r4, 9U, 1);
                if (SndMgr_IsSEPlaying(SEIDX_SE_B005_KINDAN_NOISE_BULLET02) == 0) {
                    BtlSe_Play(SEIDX_SE_B005_KINDAN_NOISE_BULLET02);
                }
            }
            if (SpriteMgr_IsAnimationFinished(temp_r4) != 0) {
                ((Boss03*)temp_r4)->unk104 = 0;
                ((Boss03*)temp_r4)->unkE8  = 0;
            }
            break;
    }
    BtlActor_SetPendingCommand(((Boss03*)temp_r4)->unkDC, ACTOR_CMD_FEAT);
    temp_ip = ((Boss03*)temp_r4)->unkD0;
    if (BtlStage_ClampToFloor(temp_r4 + 0x88, temp_r4 + 0x8C, temp_ip << 0xC,
                              ((s32)(temp_ip + ((u32)temp_ip >> 0x1F)) >> 1) << 0xC) != 0)
    {
        ((Boss03*)temp_r4)->unkF8  = 0;
        ((Boss03*)temp_r4)->unkFC  = 0;
        ((Boss03*)temp_r4)->unk100 = 0;
    }
    BtlSprite_Update(temp_r4);
    return ((Boss03*)temp_r4)->unkE8;
}

static s32 BtlBoss03_NoisAttk_Render(TaskPool* pool, Task* task, void* args) {
    s16   spA;
    s16   sp8;
    s32   var_r0;
    void* temp_r4;

    temp_r4 = ((Boss03*)task->data)->unk18;
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 1;
    }
    if (((Boss03*)temp_r4)->unk104 != 0) {
        if (((u32)(((Boss03*)temp_r4)->unk0 << 0x1E) >> 0x1E) == 1) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        BtlStage_WorldToScreen(var_r0, &spA, &sp8, ((Boss03*)temp_r4)->unk88, ((Boss03*)temp_r4)->unk8C,
                               ((Boss03*)temp_r4)->unk90);
        BtlSprite_SetPosition(temp_r4, spA, sp8);
        BtlSprite_SetSortKey(temp_r4, 0x7FFFFFFF - ((Boss03*)temp_r4)->unk8C);
        BtlSprite_Render(temp_r4);
    }
    return 1;
}

static s32 BtlBoss03_NoisAttk_Destroy(TaskPool* pool, Task* task, void* args) {
    void* temp_r0;
    void* temp_r1;
    void* temp_r1_2;
    void* temp_r1_3;
    void* temp_r1_4;
    void* temp_r4;

    temp_r4 = ((Boss03*)task->data)->unk18;
    temp_r1 = ((Boss03*)temp_r4)->unkDC;
    if (!(((Boss03*)temp_r1)->unk54 & 4)) {
        ((Boss03*)temp_r1)->unk28                    = (s32)((Boss03*)temp_r4)->unk88;
        ((Boss03*)((Boss03*)temp_r4)->unkDC)->unk2C  = (s32)((Boss03*)temp_r4)->unk8C;
        ((Boss03*)((Boss03*)temp_r4)->unkDC)->unk30  = 0;
        ((Boss03*)((Boss03*)temp_r4)->unkDC)->unk1AC = (s32)((Boss03*)temp_r4)->unk88;
        ((Boss03*)((Boss03*)temp_r4)->unkDC)->unk1B0 = (s32)((Boss03*)temp_r4)->unk8C;
        ((Boss03*)((Boss03*)temp_r4)->unkDC)->unk1B4 = 0;
        temp_r0                                      = ((Boss03*)temp_r4)->unkDC;
        ((Boss03*)temp_r0)->unk18C                   = (u16)(((Boss03*)temp_r0)->unk18C & ~1);
        if (((u32)(((Boss03*)temp_r4)->unk108 << 0x1F) >> 0x1F) == 0) {
            temp_r1_2                   = ((Boss03*)temp_r4)->unkDC;
            ((Boss03*)temp_r1_2)->unk54 = (s32)(((Boss03*)temp_r1_2)->unk54 & ~0x10);
        }
        if (BtlEnmMgr_IsSubScreen(((Boss03*)temp_r4)->unkDC + 0x84) == 0) {
            temp_r1_3                   = ((Boss03*)temp_r4)->unkDC;
            ((Boss03*)temp_r1_3)->unk54 = (s32)(((Boss03*)temp_r1_3)->unk54 & ~0x10000000);
        }
        BtlEnmAi_AddToList(((Boss03*)temp_r4)->unkDC);
        if (((Boss03*)((Boss03*)temp_r4)->unkDC)->unk5C == 4) {
            BtlActor_ClearPeriodicEffect(((Boss03*)temp_r4)->unkDC);
        }
    }
    temp_r1_4                    = ((Boss03*)temp_r4)->unkDC;
    ((Boss03*)temp_r1_4)->unk18C = (u16)(((Boss03*)temp_r1_4)->unk18C & ~1);
    BtlSprite_Release(temp_r4);
    return 1;
}

static s32 BtlBoss03_NoisAttk_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages data_ov017_02142954 = {
        .initialize = BtlBoss03_NoisAttk_Init,
        .update     = BtlBoss03_NoisAttk_Update,
        .render     = BtlBoss03_NoisAttk_Render,
        .cleanup    = BtlBoss03_NoisAttk_Destroy,
    };
    return data_ov017_02142954.iter[stage](pool, task, args);
}

/// MARK: BtlBoss03_SeqEntry

typedef struct {
    /* 0x00 */ void* unk_00;
    /* 0x04 */ void (*unk_04)();
    /* 0x08 */ void (*unk_08)();
    /* 0x0C */ u16 unk_0C;
} BtlBoss03_SeqEntry_Args;

static s32 BtlBoss03_SeqEntry_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Task_BtlBoss03_SeqEntry = {"Task_BtlBoss03_SeqEntry", BtlBoss03_SeqEntry_RunTask, 0x2C};

static void BtlBoss03_SeqEntry_CreateTask(void* arg0) {
    EasyTask_CreateTask(&gBattle->commonPool, &Task_BtlBoss03_SeqEntry, 0, 0, 0, arg0);
}

static s32 BtlBoss03_SeqEntry_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    s32   spC;
    s32   sp8;
    s32   temp_r3;
    s32   var_r0;
    u16   temp_r2;
    void* temp_r0_3;
    void* temp_r0_4;
    void* temp_r4;
    void* var_r0_2;
    void* var_r1;

    void*                    temp_r5 = task->data;
    BtlBoss03_SeqEntry_Args* seqArgs = (BtlBoss03_SeqEntry_Args*)args;
    s32                      var_r6  = 1;

    switch (stage) {
        case 0:
            temp_r4                  = seqArgs->unk_00;
            ((Boss03*)temp_r5)->unk0 = seqArgs->unk_0C;
            if (func_ov003_020cb55c(temp_r4) == 1) {
                var_r0 = 1;
            } else {
                var_r0 = 0;
            }
            temp_r3 = ((Boss03*)temp_r5)->unk0 + 0x2B;
            if (var_r0 != 0) {
                var_r1   = temp_r4;
                var_r0_2 = ((Boss03*)temp_r4)->unk184;
            } else {
                var_r1   = ((Boss03*)temp_r4)->unk184;
                var_r0_2 = temp_r4;
            }
            ((Boss03*)temp_r5)->unk18 = temp_r3;
            ((Boss03*)temp_r5)->unk4  = temp_r3;
            ((Boss03*)temp_r5)->unk1C = 0;
            ((Boss03*)temp_r5)->unk8  = 0;
            ((Boss03*)temp_r5)->unkA  = (u16)((((Boss03*)temp_r5)->unkA & ~1) | 1);
            ((Boss03*)temp_r5)->unkC  = (s32)((Boss03*)var_r0_2)->unk28;
            ((Boss03*)temp_r5)->unk10 = (s32)((Boss03*)var_r0_2)->unk2C;
            ((Boss03*)temp_r5)->unk14 = (s32)((Boss03*)var_r0_2)->unk30;
            ((Boss03*)temp_r5)->unk1E = (u16)((((Boss03*)temp_r5)->unk1E & ~1) | 1);
            ((Boss03*)temp_r5)->unk20 = (s32)((Boss03*)var_r1)->unk28;
            ((Boss03*)temp_r5)->unk24 = (s32)((Boss03*)var_r1)->unk2C;
            ((Boss03*)temp_r5)->unk28 = (s32)((Boss03*)var_r1)->unk30;

            if (seqArgs->unk_04 != NULL) {
                seqArgs->unk_04();
            }
            if (seqArgs->unk_08 != NULL) {
                seqArgs->unk_08();
            }

            BtlSprite_Release(temp_r4 + 0x84);
            BtlSprite_Release(((Boss03*)temp_r4)->unk184 + 0x84);
            temp_r2 = ((Boss03*)temp_r5)->unk0;
            BtlEnmMgr_CreatePairTasks(*(s32*)((char*)&data_ov017_02143814 + (temp_r2 * 8)),
                                      *(s32*)((char*)&data_ov017_02143810 + (temp_r2 * 8)), temp_r5 + 0x18, temp_r5 + 4, &spC,
                                      &sp8);
            temp_r0_3                   = EasyTask_GetTaskData(&gBattle->subPool, spC);
            ((Boss03*)temp_r0_3)->unk54 = (s32)(((Boss03*)temp_r0_3)->unk54 | 0x08000000);
            temp_r0_4                   = EasyTask_GetTaskData(&gBattle->mainPool, sp8);
            ((Boss03*)temp_r0_4)->unk54 = (s32)(((Boss03*)temp_r0_4)->unk54 | 0x08000000);
            break;

        case 1:
            if (BtlEnmMgr_IsSpecialActive() != 0) {
                return 1;
            }
            var_r6 = 0;
            break;
    }
    return var_r6;
}

/// MARK: BtlBoss03_ShotEff

typedef struct {
    /* 0x00 */ char         unk_00[0x4];
    /* 0x04 */ BattleSprite unk_04;
} BtlBoss03_ShotEff; // Size: 0x64

static s32 BtlBoss03_ShotEff_Init(BtlBoss03_ShotEff* shotEff, void**);
static s32 BtlBoss03_ShotEff_Update(BtlBoss03_ShotEff* shotEff);
static s32 BtlBoss03_ShotEff_Render(BtlBoss03_ShotEff* shotEff);
static s32 BtlBoss03_ShotEff_Destroy(s32);
static s32 BtlBoss03_ShotEff_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlBoss03_ShotEff = {"Tsk_BtlBoss03_ShotEff", BtlBoss03_ShotEff_RunTask};

static void BtlBoss03_ShotEff_CreateTask(s32 arg0) {
    s32 sp8;

    BtlEnmMgr_IsSubScreen((BattleSprite*)(arg0 + 0x84));
    sp8 = arg0;
    EasyTask_CreateTask(&gBattle->subPool, &Tsk_BtlBoss03_ShotEff, 0, 0, 0, &sp8);
}

static s32 BtlBoss03_ShotEff_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlBoss03_ShotEff* shotEff = task->data;

    switch (stage) {
        case 0:
            return BtlBoss03_ShotEff_Init(shotEff, args);
        case 1:
            return BtlBoss03_ShotEff_Update(shotEff);
        case 2:
            return BtlBoss03_ShotEff_Render(shotEff);
        case 3:
            return BtlBoss03_ShotEff_Destroy(shotEff);
    }
    return 1;
}

static s32 BtlBoss03_ShotEff_Init(BtlBoss03_ShotEff* shotEff, void** arg1) {
    s32   var_r1;
    void* temp_r0;

    MI_CpuSet(shotEff, 0, 0x64);
    temp_r0          = *arg1;
    *(void**)shotEff = temp_r0;
    if (((Boss03*)temp_r0)->unk80 == 0) {
        func_ov017_02140b14((u32)(((Boss03*)*arg1)->unk84 << 0x1E) >> 0x1E, &shotEff->unk_04, 1, 0);
        BtlSprite_SetAnimFromTable(&shotEff->unk_04, 3, 1);
    } else {
        BtlSprite_LoadFromTable((u32)(((Boss03*)*arg1)->unk84 << 0x1E) >> 0x1E, &shotEff->unk_04, &data_ov017_02142058,
                                &data_ov017_02142970, 0, 0x12, 0x40);
        BtlSprite_SetAnimFromTable(&shotEff->unk_04, 0, 1);
    }
    if (((Boss03*)*arg1)->unk24 == 1) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    BtlSprite_SetFlip(&shotEff->unk_04, var_r1);
    return 1;
}

static s32 BtlBoss03_ShotEff_Update(BtlBoss03_ShotEff* shotEff) {
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 1;
    }

    BtlSprite_Update(&shotEff->unk_04);
    return SpriteMgr_IsAnimationFinished(&shotEff->unk_04.sprite) == FALSE;
}

static s32 BtlBoss03_ShotEff_Render(BtlBoss03_ShotEff* shotEff) {
    s16    spA;
    s16    sp8;
    s32    var_r0;
    void** temp_r1;
    void*  temp_ip;

    temp_r1 = (void**)shotEff;
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 1;
    }
    temp_ip = *temp_r1;
    if (BtlEnmMgr_IsSubScreen(&shotEff->unk_04) != 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    BtlStage_WorldToScreen(var_r0, &spA, &sp8, ((Boss03*)temp_ip)->unk28, ((Boss03*)temp_ip)->unk2C,
                           ((Boss03*)temp_ip)->unk30);
    if (((Boss03*)*temp_r1)->unk24 == 0) {
        BtlSprite_SetPosition(&shotEff->unk_04, (s16)(spA - 0x20), (s16)(sp8 - 0x30));
    } else {
        BtlSprite_SetPosition(&shotEff->unk_04, (s16)(spA + 0x20), (s16)(sp8 - 0x30));
    }
    BtlSprite_SetSortKey(&shotEff->unk_04, 0x7FFFFFFF - ((Boss03*)*temp_r1)->unk2C);
    BtlSprite_Render(&shotEff->unk_04);
    return 1;
}

static s32 BtlBoss03_ShotEff_Destroy(s32 arg0) {
    BtlSprite_Release(arg0 + 4);
    return 1;
}

static void func_ov017_02140a8c(s32 arg0, void* arg1, s32 arg2, s32 arg3) {
    void*  temp_r4;
    void** var_r0;

    if (arg3 != 0) {
        var_r0 = (void**)&data_ov017_021438a8;
    } else {
        var_r0 = (void**)&data_ov017_02143870;
    }
    temp_r4 = var_r0[arg2];
    func_ov017_0213e134(temp_r4, arg3);
    BtlSprite_LoadFromTable(arg0, arg1, temp_r4, data_ov017_02143918[arg2], 0, (s32)data_ov017_02142a14[arg2],
                            (s32)data_ov017_02142a68[arg2]);
}

static void func_ov017_02140b14(u32 arg0, BattleSprite* arg1, s32 arg2, s32 arg3) {
    void*  temp_r4;
    void** var_r0;

    if (arg3 != 0) {
        var_r0 = (void**)&data_ov017_02143848;
    } else {
        var_r0 = (void**)&data_ov017_0214385c;
    }
    temp_r4 = var_r0[arg2];
    func_ov017_0213e134(temp_r4, arg3);
    BtlSprite_LoadFromTable(arg0, arg1, temp_r4, data_ov017_021438e0[arg2], 0, (s32)data_ov017_02142a30[arg2],
                            (s32)data_ov017_02142a4c[arg2]);
}

/// MARK: BtlBoss03_ThrwBdge

typedef struct {
    /* 0x000 */ s32          unk_000;
    /* 0x004 */ BattleSprite unk_004;
    /* 0x064 */ BattleActor  actor;
    /* 0x0E0 */ s16          unk_0E0;
    /* 0x0E2 */ s16          unk_0E2;
    /* 0x0E4 */ s16          unk_0E4;
    /* 0x0E6 */ char         unk_0E6[2];
    /* 0x0E8 */ s32          unk_0E8;
    /* 0x0EC */ s32          unk_0EC;
    /* 0x0F0 */ s32          unk_0F0;
    /* 0x0F4 */ s32          unk_0F4;
    /* 0x0F8 */ s32          unk_0F8;
    /* 0x0FC */ s32          unk_0FC;
    /* 0x100 */ u16          unk_100;
    /* 0x102 */ char         unk_102[2];
    /* 0x104 */ s32          unk_104;
    /* 0x108 */ char         unk_108[0x118 - 0x108];
    /* 0x118 */ s32          unk_118;
} BtlBoss03_ThrwBdge; // Size: 0x11C

typedef struct {
    /* 0x00 */ s32  unk_00;
    /* 0x04 */ u16  unk_04;
    /* 0x06 */ char unk_06[2];
    /* 0x08 */ s32  unk_08;
    /* 0x0C */ s32  unk_0C;
    /* 0x10 */ s32  unk_10;
    /* 0x14 */ s16  unk_14;
    /* 0x16 */ char unk_16[2];
    /* 0x18 */ s32  unk_18;
    /* 0x1C */ s32  unk_1C;
    /* 0x20 */ s32  unk_20;
    /* 0x24 */ s32  unk_24;
} BtlBoss03_ThrwBdge_Args;

static void func_ov017_02140d44(s32 arg0, void* arg1);
static s32  BtlBoss03_ThrwBdge_Init(BtlBoss03_ThrwBdge* thrwBdge, BtlBoss03_ThrwBdge_Args* args);
static s32  BtlBoss03_ThrwBdge_Update(BtlBoss03_ThrwBdge* thrwBdge);
static s32  BtlBoss03_ThrwBdge_Render(BtlBoss03_ThrwBdge* thrwBdge);
static s32  BtlBoss03_ThrwBdge_Destroy(BtlBoss03_ThrwBdge* thrwBdge);
static s32  BtlBoss03_ThrwBdge_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlBoss03_ThrwBdge = {"Tsk_BtlBoss03_ThrwBdge", BtlBoss03_ThrwBdge_RunTask, 0x011C};

static void func_ov017_02140b9c(void* arg0, s16 arg1) {
    BtlBoss03_ThrwBdge_Args args;
    void*                   temp_r5;

    BtlEnmMgr_IsSubScreen((BattleSprite*)(arg0 + 0x84));
    args.unk_04 = arg1;
    args.unk_00 = arg0;
    temp_r5     = (void*)((u8*)(void*)((u8*)gBattle + 0x8C));
    args.unk_08 = RNG_Next(0x2001) - 0x1000;
    args.unk_0C = 0;
    args.unk_10 = RNG_Next(0x1001) - 0x5000;
    args.unk_14 = 15;
    func_ov017_02140d44(func_ov003_020cb55c(arg0), &args.unk_18);
    EasyTask_CreateTask(temp_r5 + 0x8000, &Tsk_BtlBoss03_ThrwBdge, 0, 0, 0, &args);
}

static s32 func_ov017_02140c40(void* arg0, s32 arg1, s32 arg2, s32 arg3, s16 arg4) {
    BtlBoss03_ThrwBdge_Args args;

    BtlEnmMgr_IsSubScreen((BattleSprite*)(arg0 + 0x84));
    args.unk_00 = arg0;
    args.unk_04 = 2;
    args.unk_08 = arg1;
    args.unk_0C = arg2;
    args.unk_10 = arg3;
    args.unk_14 = arg4;
    EasyTask_CreateTask(&gBattle->subPool, &Tsk_BtlBoss03_ThrwBdge, 0, 0, 0, &args);
}

static void func_ov017_02140cbc(void* arg0) {
    BtlBoss03_ThrwBdge_Args args;
    args.unk_00 = arg0;
    args.unk_04 = 3;
    args.unk_08 = RNG_Next(0x2001) - 0x1000;
    args.unk_0C = 0;
    args.unk_10 = RNG_Next(0x1001) - 0x5000;
    args.unk_14 = 30;
    EasyTask_CreateTask(&gBattle->subPool, &Tsk_BtlBoss03_ThrwBdge, 0, 0, 0, &args);
}

static void func_ov017_02140d44(s32 arg0, void* arg1) {
    s32 temp_r5;

    if (arg0 == 1) {
        temp_r5               = RNG_Next(65) - 32;
        ((Boss03*)arg1)->unk0 = (func_ov003_020cb764(1) + (temp_r5 << 0xC));
        ((Boss03*)arg1)->unk0 = (RNG_Next(100) < 50) ? ((Boss03*)arg1)->unk0 - 0x40000 : ((Boss03*)arg1)->unk0 + 0x40000;
        ((Boss03*)arg1)->unk4 = (RNG_Next((func_ov003_020cb7a4(1) >> 0xC) + 1) << 0xC);
        ((Boss03*)arg1)->unk8 = 0;
        ((Boss03*)arg1)->unkC = 1;
    } else {
        ((Boss03*)arg1)->unk0 = (RNG_Next((func_ov003_020cb744(0) >> 0xC) + 1) << 0xC);
        ((Boss03*)arg1)->unk4 = (RNG_Next((func_ov003_020cb7a4(0) >> 0xC) + 1) << 0xC);
        ((Boss03*)arg1)->unk8 = 0;
        ((Boss03*)arg1)->unkC = 0;
    }
}

static s32 BtlBoss03_ThrwBdge_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    BtlBoss03_ThrwBdge*      thrwBdge     = task->data;
    BtlBoss03_ThrwBdge_Args* thrwBdgeArgs = args;

    switch (stage) {
        case 0:
            return BtlBoss03_ThrwBdge_Init(thrwBdge, thrwBdgeArgs);
        case 1:
            return BtlBoss03_ThrwBdge_Update(thrwBdge);
        case 2:
            return BtlBoss03_ThrwBdge_Render(thrwBdge);
        case 3:
            return BtlBoss03_ThrwBdge_Destroy(thrwBdge);
    }
    return 1;
}

static s32 BtlBoss03_ThrwBdge_Init(BtlBoss03_ThrwBdge* thrwBdge, BtlBoss03_ThrwBdge_Args* args) {
    MI_CpuSet(thrwBdge, 0, sizeof(BtlBoss03_ThrwBdge));

    u32 temp_r0 = (*(Boss03**)args)->unk84 << 0x1E;
    if (args->unk_04 == 3) {
        func_ov017_02140b14(temp_r0 >> 0x1E, &thrwBdge->unk_004, 0, 0);
        BtlSprite_SetAnimFromTable(&thrwBdge->unk_004, 6U, 0);
    } else {
        func_ov017_02140b14(temp_r0 >> 0x1E, &thrwBdge->unk_004, 0, 0);
        if (args->unk_04 == 0) {
            BtlSprite_SetAnimFromTable(&thrwBdge->unk_004, 2U, 0);
        } else {
            u32 temp_ret = RNG_Next(100);
            BtlSprite_SetAnimFromTable(&thrwBdge->unk_004, (u16)((temp_ret >> 0x1F) + (temp_ret / 50)), 0);
        }
    }
    BtlActor_Init(&thrwBdge->actor, ACTOR_KIND_OBJECT);
    thrwBdge->actor.radius            = 0xC;
    thrwBdge->actor.height            = 0x1E;
    thrwBdge->actor.zGravity          = 0x2B8;
    thrwBdge->actor.linearDampingStep = 0xCD;
    thrwBdge->actor.dampingScale      = 0xF33;
    thrwBdge->actor.bounceScale       = 0x400;
    thrwBdge->actor.currentHp         = 2;
    thrwBdge->actor.xVelocity         = args->unk_08;
    thrwBdge->actor.yVelocity         = args->unk_0C;
    thrwBdge->unk_118                 = func_ov003_020cb55c((BattleEnemyActor*)args->unk_00);

    void* temp_r2 = args->unk_00;

    s32 var_r3 = (args->unk_04 == 3);

    s32 var_r6;
    if (((Boss03*)temp_r2)->unk24 != 0) {
        var_r6 = 1;
    } else {
        var_r6 = 0;
    }

    thrwBdge->actor.position.x =
        (s32)(((Boss03*)temp_r2)->unk28 + *(s32*)((u8*)&data_ov017_02142cc8 + (var_r3 * 0x10) + (var_r6 * 8)));
    thrwBdge->actor.position.y = (s32)(*(Boss03**)args)->unk2C;
    thrwBdge->actor.position.z =
        (s32)((*(Boss03**)args)->unk30 + *(s32*)((u8*)&data_ov017_02142ccc + (var_r3 * 0x10) + (var_r6 * 8)));
    thrwBdge->actor.zVelocity = args->unk_10;

    if (args->unk_04 <= 1) {
        s32 temp_r0_2 = func_ov003_020cc5d0(&thrwBdge->actor);

        thrwBdge->actor.xVelocity         = (args->unk_18 - thrwBdge->actor.position.x) / temp_r0_2;
        thrwBdge->actor.yVelocity         = (args->unk_1C - thrwBdge->actor.position.y) / temp_r0_2;
        thrwBdge->actor.linearDampingStep = 0;
    }

    thrwBdge->unk_000 = args->unk_00;
    thrwBdge->unk_100 = args->unk_04;
    thrwBdge->unk_0E2 = args->unk_14;

    if (args->unk_04 != 2) {
        func_ov017_0213edd4();
    }
    return 1;
}

static s32 BtlBoss03_ThrwBdge_Update(BtlBoss03_ThrwBdge* thrwBdge) {
    void* temp_r0 = func_ov003_020cb42c(1, 0x2F, 0);

    if ((gBattle->flags & BATTLE_FLAG_SCRIPTED_GOAL_MET) || ((temp_r0 != NULL) && (((Boss03*)temp_r0)->unk54 & 4))) {
        return 0;
    }
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 1;
    }
    BtlSprite_Update(&thrwBdge->unk_004);
    BtlActor_UpdatePhysics(&thrwBdge->actor);

    switch (thrwBdge->unk_0E4) {
        case 0: {
            thrwBdge->unk_0E0++;

            switch (thrwBdge->unk_100) {
                case 0:
                case 1: {
                    if (thrwBdge->actor.zVelocity >= 0) {
                        if (thrwBdge->unk_118 == 1) {
                            func_ov017_02130444(0, 0, 1, 1, 1, &thrwBdge->actor);
                        } else {
                            func_ov017_02130444(0, 0, 1, 1, 0, &thrwBdge->actor);
                        }
                        return 0;
                    }
                } break;

                case 3: {
                    if (thrwBdge->unk_0E0 >= thrwBdge->unk_0E2) {
                        func_ov017_02130444(0, 0, 1, 0, 0, NULL);
                        return 0;
                    }
                } break;

                case 2: {
                    if (thrwBdge->actor.position.z >= -0x10000) {
                        thrwBdge->unk_0E0 = 0;
                        thrwBdge->unk_0E4 = 1;
                    }
                } break;
            }
        } break;

        case 1: {
            if (thrwBdge->unk_0E0 == 0) {
                thrwBdge->unk_0E2 = 0x5A;
                BtlSprite_Release(&thrwBdge->unk_004);
                func_ov017_02140b14((u32)((*(Boss03**)thrwBdge)->unk84 << 0x1E) >> 0x1E, &thrwBdge->unk_004, 0, 0);
                BtlSprite_SetAnimFromTable(&thrwBdge->unk_004, 6, 1);
                thrwBdge->actor.zVelocity = 0x1000;
                thrwBdge->actor.zGravity  = 0xFFFFFCCD;
                thrwBdge->unk_104         = (s32)((RNG_Next(0x19) - 0x20) << 0xC);
            }
            if ((thrwBdge->actor.zVelocity < 0) && (thrwBdge->actor.position.z < thrwBdge->unk_104)) {
                thrwBdge->actor.zVelocity = 0;
                thrwBdge->actor.zGravity  = 0;
                thrwBdge->actor.xVelocity = 0;
                thrwBdge->actor.yVelocity = 0;
            }
            if ((thrwBdge->unk_004.animTableIndex == 6) && (SpriteMgr_IsAnimationFinished(&thrwBdge->unk_004.sprite) != 0)) {
                u16 var_r1;
                if (RNG_Next(100) < 50) {
                    var_r1 = 7;
                } else {
                    var_r1 = 8;
                }
                BtlSprite_SetAnimFromTable(&thrwBdge->unk_004, var_r1, 0);
            }
            if (thrwBdge->unk_0E0 < thrwBdge->unk_0E2) {
                thrwBdge->unk_0E0++;
            } else {
                thrwBdge->unk_0E0 = 0;
                thrwBdge->unk_0E4 = 2;
            }
        } break;

        case 2: {
            if (thrwBdge->unk_0E0 == 0) {
                thrwBdge->unk_0E8 = (s32)((*(Boss03**)thrwBdge)->unk28 + ((RNG_Next(0x31) - 0x18) << 0xC));
                thrwBdge->unk_0EC = (s32)(*(Boss03**)thrwBdge)->unk2C;
                thrwBdge->unk_0F0 = (s32)(((*(Boss03**)thrwBdge)->unk30 - 0x20000) + ((RNG_Next(0x41) - 0x20) << 0xC));
                func_ov003_020cba54(thrwBdge->actor.position.x, thrwBdge->actor.position.y, thrwBdge->actor.position.z,
                                    thrwBdge->unk_0E8, thrwBdge->unk_0EC, thrwBdge->unk_0F0);
                func_ov003_020cbafc(&thrwBdge->unk_0F4, &thrwBdge->unk_0F8, &thrwBdge->unk_0FC, thrwBdge->actor.position.x,
                                    thrwBdge->actor.position.y, thrwBdge->actor.position.z, thrwBdge->unk_0E8,
                                    thrwBdge->unk_0EC, thrwBdge->unk_0F0, 0x2000);
            }

            s32 temp_r4 =
                func_ov003_020cba54(thrwBdge->actor.position.x, thrwBdge->actor.position.y, thrwBdge->actor.position.z,
                                    thrwBdge->unk_0E8, thrwBdge->unk_0EC, thrwBdge->unk_0F0);
            thrwBdge->actor.position.x += thrwBdge->unk_0F4;
            thrwBdge->actor.position.y += thrwBdge->unk_0F8;
            thrwBdge->actor.position.z += thrwBdge->unk_0FC;

            if (temp_r4 < func_ov003_020cba54(thrwBdge->actor.position.x, thrwBdge->actor.position.y,
                                              thrwBdge->actor.position.z, thrwBdge->unk_0E8, thrwBdge->unk_0EC,
                                              thrwBdge->unk_0F0))
            {
                thrwBdge->unk_0FC = 0;
                thrwBdge->unk_0F8 = 0;
                thrwBdge->unk_0F4 = 0;
            }
            if (thrwBdge->unk_0E0 > 0x258) {
                return 0;
            }
            thrwBdge->unk_0E0++;
        } break;
    }

    return 1;
}

static s32 BtlBoss03_ThrwBdge_Render(BtlBoss03_ThrwBdge* thrwBdge) {
    if (BtlEnmMgr_IsSpecialActive() != 0) {
        return 1;
    }

    BOOL var_r0 = BtlEnmMgr_IsSubScreen(&thrwBdge->unk_004) != 0;
    s16  spA, sp8;

    BtlStage_WorldToScreen(var_r0, &spA, &sp8, thrwBdge->actor.position.x, thrwBdge->actor.position.y,
                           thrwBdge->actor.position.z);
    BtlSprite_SetPosition(&thrwBdge->unk_004, spA, sp8);
    BtlSprite_SetSortKey(&thrwBdge->unk_004, 0x7FFFFFFF - thrwBdge->actor.position.y);
    BtlSprite_Render(&thrwBdge->unk_004);
    return 1;
}

static s32 BtlBoss03_ThrwBdge_Destroy(BtlBoss03_ThrwBdge* thrwBdge) {
    BtlSprite_Release(&thrwBdge->unk_004);
    return 1;
}
