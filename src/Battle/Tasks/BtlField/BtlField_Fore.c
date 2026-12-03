#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Tasks/BtlField.h"
#include "Engine/EasyTask.h"
#include "FixedPoint.h"
#include "SpriteMgr.h"

#include <nitro/mi/cpumem.h>

/// One entry of the foreground band table: where the band sits, the sheet it is cut from and the
/// four sprite indices.
typedef struct BtlFieldForeRow {
    /* 0x00 */ Vec                  pos; // world position, in pixels
    /* 0x0C */ const BinIdentifier* pack;
    /* 0x10 */ u8                   packIndex;
    /* 0x11 */ u8                   charDataIndex;
    /* 0x12 */ u8                   animDataIndex;
    /* 0x13 */ u8                   cellTableIndex;
    /* 0x14 */ u8                   paletteDataIndex;
    /* 0x15 */ u8                   animIndex;
    /* 0x16 */ u8                   unk_16[2];
} BtlFieldForeRow; // Size: 0x18

/// One backdrop band: its sprite and the world position the sprite is projected from.
typedef struct BtlFieldForeBand {
    /* 0x00 */ BattleSprite sprite;
    /* 0x60 */ Vec          position; // world position, 0x1000 = 1 pixel
} BtlFieldForeBand;                   // Size: 0x6C

/// The foreground task data, `TaskHandle.dataSize` = 0xDC.
typedef struct BtlFieldFore {
    /* 0x00 */ BtlFieldForeBand bands[2];
    /* 0xD8 */ s16              count; // live bands
} BtlFieldFore;                        // Size: 0xDC

static s32 BtlField_Fore_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Task_BtlField_Fore = {"Task_BtlField_Fore", BtlField_Fore_RunTask, sizeof(BtlFieldFore)};

/// The foreground band table, indexed by background id and band.
static const BtlFieldForeRow BtlField_Fore_Bands[15] = {
    {   {491, 191, 0},  &BtlField_UG_Idens[1], 2, 5, 7, 6, 8, 0},
    {{491, 191, -256},  &BtlField_UG_Idens[1], 2, 5, 7, 6, 8, 1},
    {   {284, 128, 0},  &BtlField_UG_Idens[3], 2, 5, 7, 6, 8, 0},
    {   {464, 136, 0},  &BtlField_UG_Idens[9], 2, 5, 7, 6, 8, 0},
    {   {344, 127, 0}, &BtlField_UG_Idens[12], 2, 5, 7, 6, 8, 0},
    {{344, 127, -256}, &BtlField_UG_Idens[12], 2, 5, 7, 6, 8, 1},
    {   {384, 161, 0}, &BtlField_UG_Idens[13], 2, 5, 7, 6, 8, 0},
    {    {-6, 127, 0}, &BtlField_UG_Idens[20], 2, 5, 7, 6, 8, 0},
    {   {384, 161, 0}, &BtlField_UG_Idens[13], 2, 5, 7, 6, 9, 0},
    {   {344, 127, 0}, &BtlField_UG_Idens[12], 2, 5, 7, 6, 9, 0},
    {{344, 127, -256}, &BtlField_UG_Idens[12], 2, 5, 7, 6, 9, 1},
    {   {464, 136, 0},  &BtlField_UG_Idens[9], 2, 5, 7, 6, 9, 0},
    {   {491, 191, 0},  &BtlField_UG_Idens[1], 2, 5, 7, 6, 9, 0},
    {{491, 191, -256},  &BtlField_UG_Idens[1], 2, 5, 7, 6, 9, 1},
    {   {384, 156, 0}, &BtlField_UG_Idens[21], 2, 5, 7, 6, 8, 0},
};

/// Spawns band `index` as `band` and counts it in.
// Nonmatching: load order
static void BtlField_Fore_LoadBand(BtlFieldFore* fore, BtlFieldForeBand* band, s32 index) {
    BattleSpriteAnimation  anim;
    const BtlFieldForeRow* row = &BtlField_Fore_Bands[index];

    BtlSprite_InitAnim(&anim.anim, 2, row->pack);
    anim.anim.packIndex  = row->packIndex;
    anim.anim.bits_10_11 = 0;
    anim.anim.unk_28     = row->animDataIndex;
    anim.anim.unk_18     = 2;
    anim.anim.unk_1C     = row->charDataIndex;
    anim.anim.unk_20     = row->paletteDataIndex;
    anim.anim.unk_26     = row->cellTableIndex;
    anim.anim.animIndex  = row->animIndex + 1;
    anim.animTable       = NULL;
    BtlSprite_Load(&band->sprite, &anim);
    BtlSprite_SetPriority(&band->sprite, 0);
    band->position.x = I2F(row->pos.x);
    band->position.y = I2F(row->pos.y);
    band->position.z = I2F(row->pos.z);
    fore->count++;
}

/// Spawns the bands the background id asks for.
// Nonmatching: switch tree pivot
static s32 BtlField_Fore_Init(TaskPool* pool, Task* task, void* args) {
    BtlFieldFore* fore    = task->data;
    s32*          bgIndex = args;

    MI_CpuSet(fore, 0, sizeof(*fore));
    fore->count = 0;
    switch (*bgIndex) {
        case 1:
            BtlField_Fore_LoadBand(fore, &fore->bands[0], 0);
            BtlField_Fore_LoadBand(fore, &fore->bands[1], 1);
            break;
        case 3:
            BtlField_Fore_LoadBand(fore, &fore->bands[0], 2);
            break;
        case 9:
            BtlField_Fore_LoadBand(fore, &fore->bands[0], 3);
            break;
        case 12:
            BtlField_Fore_LoadBand(fore, &fore->bands[0], 4);
            BtlField_Fore_LoadBand(fore, &fore->bands[1], 5);
            break;
        case 13:
            BtlField_Fore_LoadBand(fore, &fore->bands[0], 6);
            break;
        case 20:
            BtlField_Fore_LoadBand(fore, &fore->bands[0], 7);
            break;
        case 28:
            BtlField_Fore_LoadBand(fore, &fore->bands[0], 8);
            break;
        case 33:
            BtlField_Fore_LoadBand(fore, &fore->bands[0], 9);
            BtlField_Fore_LoadBand(fore, &fore->bands[1], 10);
            break;
        case 34:
            BtlField_Fore_LoadBand(fore, &fore->bands[0], 11);
            break;
        case 39:
            BtlField_Fore_LoadBand(fore, &fore->bands[0], 12);
            BtlField_Fore_LoadBand(fore, &fore->bands[1], 13);
            break;
        case 21:
        case 40:
            BtlField_Fore_LoadBand(fore, &fore->bands[0], 14);
            break;
    }
    return 1;
}

/// Advances every live band.
static s32 BtlField_Fore_Update(TaskPool* pool, Task* task, void* args) {
    BtlFieldFore* fore = task->data;

    for (s32 i = 0; i < fore->count; i++) {
        BtlSprite_Update(&fore->bands[i].sprite);
    }
    return 1;
}

/// Projects and draws the bands.
static s32 BtlField_Fore_Render(TaskPool* pool, Task* task, void* args) {
    BtlFieldFore* fore = task->data;

    if (gBattle->flags & BATTLE_FLAG_FIELDS_STOPPED) {
        return 1;
    }
    for (s32 i = 0; i < fore->count; i++) {
        s32 posX = BtlStage_ToScreenX(DISPLAY_MAIN, fore->bands[i].position.x);
        s32 posY = BtlStage_ToScreenY(DISPLAY_MAIN, fore->bands[i].position.y, fore->bands[i].position.z);
        BtlSprite_SetPosition(&fore->bands[i].sprite, posX, posY);
        BtlSprite_Render(&fore->bands[i].sprite);
    }
    return 1;
}

/// Releases every live band.
static s32 BtlField_Fore_Release(TaskPool* pool, Task* task, void* args) {
    BtlFieldFore* fore = task->data;

    for (s32 i = 0; i < fore->count; i++) {
        BtlSprite_Release(&fore->bands[i].sprite);
    }
    fore->count = 0;
    return 1;
}

static s32 BtlField_Fore_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlField_Fore_Init,
        .update     = BtlField_Fore_Update,
        .render     = BtlField_Fore_Render,
        .cleanup    = BtlField_Fore_Release,
    };

    return stages.iter[stage](pool, task, args);
}

// Nonmatching: switch tree pivot
void BtlField_Fore_Spawn(s32 bgIndex) {
    s32 args;

    switch (bgIndex) {
        case 1:
        case 3:
        case 9:
        case 12:
        case 13:
        case 20:
        case 21:
        case 28:
        case 33:
        case 34:
        case 39:
        case 40:
            args = bgIndex;
            EasyTask_CreateTask(&gBattle->commonPool, &Task_BtlField_Fore, NULL, 0, NULL, &args);
            break;
        default:
            break;
    }
}
