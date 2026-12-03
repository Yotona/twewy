#include "Battle/Tasks/BtlCmd.h"
#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlCmdQueue.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/EasyTask.h"
#include "Engine/IO/Input.h"
#include "Engine/Math/Random.h"
#include "Engine/Resources/TexVram.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include "FixedPoint.h"
#include "Save/Savefile.h"
#include "Save/Stats.h"
#include "SpriteMgr.h"

#include <nitro/mi/cpumem.h>

struct BtlCmd;

typedef void (*BtlCmdState)(struct BtlCmd*);

/// `BtlCmdCell::state`
enum {
    BTL_CMD_CELL_UNUSED = 0,
    BTL_CMD_CELL_MORE   = 1, // more cells follow
    BTL_CMD_CELL_LAST   = 2,
};

/// `BtlCmd::mode`
enum {
    BTL_CMD_MODE_START  = 0, // no input yet
    BTL_CMD_MODE_MANUAL = 1, // the player pressed a button
    BTL_CMD_MODE_AUTO   = 2, // the partner answers by itself
};

/// One cell of a record: what it shows and the animation it plays.
typedef struct BtlCmdCell {
    /* 0x0 */ u16 state; // BTL_CMD_CELL_*
    /* 0x2 */ u16 anim;
} BtlCmdCell;            // Size: 0x4

/// A row of cells with the two markers that branch off it.
typedef struct BtlCmdRecord {
    /* 0x000 */ s16          kind;   // which of the three the record is
    /* 0x002 */ s16          first;  // cell where the first branch marker sits, -1 for none
    /* 0x004 */ s16          second; // ... and the second
    /* 0x006 */ u16          value;
    /* 0x008 */ BOOL         ready;
    /* 0x00C */ BattleSprite marker;
    /* 0x06C */ BattleSprite cell;
    /* 0x0CC */ BtlCmdCell   cells[16];
} BtlCmdRecord; // Size: 0x10C

/// The length and branch ranges of one chain of cells: a row of seven halfwords.
typedef struct BtlCmdParams {
    /* 0x0 */ s16 length;
    /* 0x2 */ s16 firstMin;
    /* 0x4 */ s16 firstMax;
    /* 0x6 */ s16 branchMin;
    /* 0x8 */ s16 branchMax;
    /* 0xA */ s16 markerMin;
    /* 0xC */ s16 markerMax;
} BtlCmdParams; // Size: 0xE

typedef struct BtlCmd {
    /* 0x000 */ BattleCmdQueue queue;
    /* 0x11C */ BattleSprite   frame;
    /* 0x17C */ BattleSprite   firstMarker;
    /* 0x1DC */ BattleSprite   secondMarker;
    /* 0x23C */ BattleSprite   burst;
    /* 0x29C */ s32            x;
    /* 0x2A0 */ s32            y;
    /* 0x2A4 */ s32            targetX;
    /* 0x2A8 */ s32            targetY;
    /* 0x2AC */ s32            cursorX;
    /* 0x2B0 */ s32            cursorY;
    /* 0x2B4 */ s32            burstY;
    /* 0x2B8 */ s16            cellWidth; // 16 when the chain runs to the right, -16 to the left
    /* 0x2BA */ u16            reserved2BA;
    /* 0x2BC */ BOOL           bursting;
    /* 0x2C0 */ BOOL           visible;
    /* 0x2C4 */ BtlCmdState    state;
    /* 0x2C8 */ s16            unk_2C8;
    /* 0x2CA */ s16            moveTimer;
    /* 0x2CC */ s16            cursor; // index of the cell the cursor is on
    /* 0x2CE */ s16            step;   // how many records have been answered
    /* 0x2D0 */ u16            wanted;
    /* 0x2D2 */ u16            input;
    /* 0x2D4 */ u16            mode; // BTL_CMD_MODE_*
    /* 0x2D6 */ s16            counter;
    /* 0x2D8 */ u8             chain;
    /* 0x2D9 */ u8             reserved2D9;
    /* 0x2DA */ BtlCmdParams   params[2];
    /* 0x2F6 */ u8             reserved2F6[2];
    /* 0x2F8 */ BtlCmdRecord   records[3];
    /* 0x61C */ BtlCmdRecord*  current;
    /* 0x620 */ BtlCmdRecord*  otherA;
    /* 0x624 */ BtlCmdRecord*  otherB;
} BtlCmd; // Size: 0x628

static s32 BtlCmd_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

const TaskHandle Tsk_BtlCmd = {"Tsk_BtlCmd", BtlCmd_RunTask, sizeof(BtlCmd)};

static void BtlCmd_StateWaitPartner(BtlCmd* self);
static void BtlCmd_StateWaitStart(BtlCmd* self);
static void BtlCmd_StateMoveCursor(BtlCmd* self);
static s32  BtlCmd_Init(TaskPool* pool, Task* task, void* args);
static s32  BtlCmd_Update(TaskPool* pool, Task* task, void* args);
static s32  BtlCmd_Render(TaskPool* pool, Task* task, void* args);
static s32  BtlCmd_Release(TaskPool* pool, Task* task, void* args);

static const TaskStages BtlCmd_Stages = {
    .initialize = BtlCmd_Init,
    .update     = BtlCmd_Update,
    .render     = BtlCmd_Render,
    .cleanup    = BtlCmd_Release,
};

/// Frames without input before the partner plays by itself, per partner AI setting: {while the player plays, while
/// the partner already plays by itself}.
static const s16 BtlCmd_AutoWaits[4][2] = {
    {  0,   0},
    { 30, 120},
    {180, 120},
    {360, 120},
};

/// The chain parameters, picked by the badges the player wears.
static const BtlCmdParams BtlCmd_ChainParams[9] = {
    {0, 7, 8, 1, 1, 0, 0},
    {0, 4, 5, 1, 1, 0, 0},
    {0, 1, 3, 1, 1, 0, 0},
    {1, 7, 8, 1, 2, 7, 7},
    {1, 4, 5, 1, 1, 1, 1},
    {1, 2, 3, 2, 3, 0, 3},
    {1, 2, 5, 2, 5, 0, 5},
    {2, 6, 6, 1, 2, 6, 6},
    {3, 2, 2, 2, 2, 0, 2},
};

static void BtlCmd_SetState(BtlCmd* self, BtlCmdState state) {
    self->state     = state;
    self->unk_2C8   = 0;
    self->moveTimer = 0;
}

/// Loads a cell sprite.
static void BtlCmd_LoadCellSprite(BattleSprite* sprite, u16 index, s32 mode) {
    BattleSpriteAnimation anim;

    BtlSprite_InitAnim(&anim.anim, 1, &Iden_BtlCmd);
    anim.anim.bits_10_11 = 0;
    anim.anim.unk_18     = 2;
    anim.anim.packIndex  = 1;
    anim.anim.unk_1C     = 1;
    anim.anim.unk_26     = 2;
    anim.anim.unk_28     = 3;
    anim.anim.unk_20     = 4;
    anim.anim.animIndex  = index + 1;
    anim.animTable       = NULL;
    BtlSprite_Load(sprite, &anim);
    BtlSprite_SetPriority(sprite, 0);
    BtlSprite_SetAnim(sprite, index, mode);
    BtlSprite_SetSortKey(sprite, 3);
}

/// Loads a marker sprite for the kind of effect command the battle is running.
static void BtlCmd_LoadCardSprite(BattleSprite* sprite) {
    BattleSpriteAnimation anim;
    BattleCmdDeck*        command = gBattle->cmdDeck;

    BtlSprite_InitAnim(&anim.anim, 1, &Iden_BtlCmd);
    switch (command->partner) {
        case PARTNER_JOSHUA:
            anim.anim.unk_18     = 2;
            anim.anim.packIndex  = 3;
            anim.anim.bits_10_11 = 0;
            anim.anim.unk_1C     = 4;
            anim.anim.unk_26     = 5;
            anim.anim.unk_28     = 6;
            anim.anim.unk_20     = 7;
            anim.anim.animIndex  = 1;
            anim.animTable       = NULL;
            break;
        case PARTNER_BEAT:
            anim.anim.unk_18     = 2;
            anim.anim.packIndex  = 4;
            anim.anim.bits_10_11 = 0;
            anim.anim.unk_1C     = 1;
            anim.anim.unk_26     = 2;
            anim.anim.unk_28     = 3;
            anim.anim.unk_20     = 4;
            anim.anim.animIndex  = 1;
            anim.animTable       = NULL;
            break;
        case PARTNER_SHIKI:
        default:
            anim.anim.unk_18     = 2;
            anim.anim.packIndex  = 2;
            anim.anim.bits_10_11 = 0;
            anim.anim.unk_1C     = 4;
            anim.anim.unk_26     = 5;
            anim.anim.unk_28     = 6;
            anim.anim.unk_20     = 7;
            anim.anim.animIndex  = 1;
            anim.animTable       = NULL;
            break;
    }
    BtlSprite_Load(sprite, &anim);
    BtlSprite_SetPriority(sprite, 0);
    BtlSprite_SetSortKey(sprite, 3);
}

/// The chain parameter row that applies when no badge asks for another.
static s32 BtlCmd_GetDefaultParamsRow(s32 side) {
    s32 row = 5;

    switch (gBattle->partnerId) {
        case PARTNER_SHIKI:
            if (side != 1) {
                row = 4;
            }
            break;
        case PARTNER_JOSHUA:
            break;
        case PARTNER_BEAT:
            if (side != 1) {
                row = 4;
            }
            break;
        default:
            break;
    }
    return row;
}

/// Adds `amount` to `*value`, keeping it between 1 and 16.
static void BtlCmd_AddClamped(s16* value, s32 amount) {
    *value += amount;
    if (*value > 16) {
        *value = 16;
    }
    if (*value < 1) {
        *value = 1;
    }
}

/// Picks the two chains' parameters and lets the badges stretch them.
static void BtlCmd_InitParams(BtlCmd* self) {
    s32 row;
    s16 bonus;

    if (BtlAbility_IsActive(10)) {
        row = BtlAbility_GetValue(10);
    } else {
        row = BtlCmd_GetDefaultParamsRow(0);
    }
    self->params[0] = BtlCmd_ChainParams[row];
    if (BtlAbility_IsActive(11)) {
        row = BtlAbility_GetValue(11);
    } else {
        row = BtlCmd_GetDefaultParamsRow(1);
    }
    self->params[1] = BtlCmd_ChainParams[row];
    if (BtlAbility_IsActive(8)) {
        bonus = BtlAbility_GetValue(8);
        BtlCmd_AddClamped(&self->params[0].firstMin, bonus);
        BtlCmd_AddClamped(&self->params[0].firstMax, bonus);
        BtlCmd_AddClamped(&self->params[0].branchMin, bonus);
        BtlCmd_AddClamped(&self->params[0].branchMax, bonus);
        BtlCmd_AddClamped(&self->params[1].firstMin, bonus);
        BtlCmd_AddClamped(&self->params[1].firstMax, bonus);
        BtlCmd_AddClamped(&self->params[1].branchMin, bonus);
        BtlCmd_AddClamped(&self->params[1].branchMax, bonus);
    }
    if (BtlAbility_IsActive(12)) {
        s16 extra = BtlAbility_GetValue(12);

        self->params[0].length += extra;
        self->params[1].length += extra;
    }
    self->chain = 0;
}

/// Which way the enemies mostly stand compared with the partner: INPUT_BUTTON_Y for behind, INPUT_BUTTON_A for ahead.
static u32 BtlCmd_PickAutoInput(u32 wanted) {
    BattleActor* gauge = gBattle->partner;
    s32          ahead;
    s32          behind;
    u32          result;

    result = 0;
    behind = ahead = result;

    for (BattleNoiseActor* enemy = BtlList_GetHead(&gBattle->enemiesSub); enemy; enemy = BtlList_GetNext(&enemy->base.node)) {
        if ((enemy->base.actor.flags & ACTOR_FLAG_DEFEATED) == 0 && (enemy->base.actor.flags & ACTOR_FLAG_INTANGIBLE) == 0) {
            if (gauge->position.x < enemy->base.actor.position.x) {
                ahead++;
            } else {
                behind++;
            }
        }
    }
    if (wanted == INPUT_BUTTON_Y && behind > 0) {
        return wanted;
    }
    if (wanted == INPUT_BUTTON_A && ahead > 0) {
        return wanted;
    }
    if (behind + ahead > 0) {
        if (behind > ahead) {
            result = INPUT_BUTTON_Y;
        } else {
            result = INPUT_BUTTON_A;
        }
    }
    return result;
}

/// Counts the wait before the pad is read again.
static void BtlCmd_TickAutoWait(BtlCmd* self) {
    s32 level = gSaveData.playerStats.partnerAI;
    s32 wait;

    if (level) {
        switch (self->mode) {
            case BTL_CMD_MODE_START:
                wait = BtlCmd_AutoWaits[level][0];
                break;
            case BTL_CMD_MODE_MANUAL:
                wait = BtlCmd_AutoWaits[level][0];
                break;
            case BTL_CMD_MODE_AUTO:
                wait = BtlCmd_AutoWaits[level][1];
                break;
            default:
                return;
        }
        self->counter++;
        if (self->counter >= wait) {
            gBattle->flags |= BATTLE_FLAG_PARTNER_AUTO;
            self->mode    = BTL_CMD_MODE_AUTO;
            self->counter = 0;
            self->wanted  = BtlCmd_PickAutoInput(self->wanted);
            self->input   = self->wanted;
        }
    }
}

static void BtlCmd_TickAutoInput(BtlCmd* self) {
    s32 level = gSaveData.playerStats.partnerAI;

    if (level && self->mode == BTL_CMD_MODE_AUTO) {
        self->counter++;
        if (self->counter >= 15) {
            self->counter = 0;
            self->input   = self->wanted;
        }
    }
}

/// Reads the pad.
static void BtlCmd_ReadInput(BtlCmd* self) {
    s32 level = gSaveData.playerStats.partnerAI;

    if (level == 0) {
        self->input = InputStatus.buttonState.holdButtons;
    } else {
        if (InputStatus.buttonState.currButtons & (INPUT_BUTTON_A | INPUT_BUTTON_B | INPUT_BUTTON_RIGHT | INPUT_BUTTON_LEFT |
                                                   INPUT_BUTTON_UP | INPUT_BUTTON_DOWN | INPUT_BUTTON_X | INPUT_BUTTON_Y))
        {
            gBattle->flags &= ~BATTLE_FLAG_PARTNER_AUTO;
            self->mode    = BTL_CMD_MODE_MANUAL;
            self->counter = 0;
        }
        self->input = InputStatus.buttonState.holdButtons;
    }
}

/// Shows a cell: more follow, or it is the last (and `value` says which way the chain runs).
static void BtlCmd_SetCellAnim(BtlCmdCell* cell, s32 value, s32 last) {
    u16 anim;

    if (value > 0) {
        anim = 6;
    } else {
        anim = 4;
    }
    if (last) {
        anim++;
    }
    cell->anim = anim;
}

static void BtlCmd_FinishRecord(BtlCmdRecord* record, s32 width) {
    for (s32 i = 0; i < 16; i++) {
        BtlCmd_SetCellAnim(&record->cells[i], width, TRUE);
    }
    record->ready = TRUE;
}

/// Sets the frame and the two marker sprites from where the cursor is.
static void BtlCmd_UpdateMarkers(BtlCmd* self) {
    s16 anim = 0;

    if (self->cursor == self->current->first) {
        anim++;
        BtlSprite_SetAnim(&self->firstMarker, 9, 0);
    } else if (self->cursor > self->current->first) {
        BtlSprite_SetAnim(&self->firstMarker, 10, 0);
        BtlCmd_FinishRecord(self->otherA, self->cellWidth);
    }
    if (self->cursor == self->current->second) {
        anim += 2;
        BtlSprite_SetAnim(&self->secondMarker, 12, 0);
    } else if (self->cursor > self->current->second) {
        BtlSprite_SetAnim(&self->secondMarker, 13, 0);
        BtlCmd_FinishRecord(self->otherB, self->cellWidth);
    }
    BtlSprite_SetAnim(&self->frame, anim, 0);
}

/// Lays a record out: `count` cells, the branch markers somewhere inside the allowed range.
static void BtlCmd_LayOutRecord(BtlCmd* self, BtlCmdRecord* record, s32 count) {
    BtlCmdParams* params = &self->params[self->chain];
    s32           last   = count - 1;
    s32           i;

    for (i = 0; i < last; i++) {
        record->cells[i].state = BTL_CMD_CELL_MORE;
    }
    record->cells[last].state = BTL_CMD_CELL_LAST;
    for (i = count; i < 16; i++) {
        record->cells[i].state = BTL_CMD_CELL_UNUSED;
    }
    record->value = BtlCmdDeck_DealCard();
    if (self->current != record && self->step >= params->length - 1) {
        record->first  = -1;
        record->second = -1;
    } else if (self->step >= params->length) {
        record->first  = -1;
        record->second = -1;
    } else {
        s32 lim = params->markerMax;
        if (lim > last) {
            lim = last;
        }
        s32 lo = params->markerMin;
        if (lo > lim) {
            lo = lim;
        }
        s32 span       = lim - lo;
        record->first  = lo + RNG_Next(span + 1);
        record->second = lo + RNG_Next(span + 1);
    }
    for (i = 0; i < 16; i++) {
        BtlCmd_SetCellAnim(&record->cells[i], self->cellWidth, FALSE);
    }
    record->ready = FALSE;
}

static void BtlCmd_UpdateRecord(BtlCmd* self, BtlCmdRecord* record) {}

/// Draws the cells of a record from (`x`,`y`).
static void BtlCmd_RenderRecord(BtlCmd* self, BtlCmdRecord* record, s16 x, s16 y) {
    for (s32 i = 0; i < 16; i++) {
        if (record->cells[i].state == BTL_CMD_CELL_UNUSED) {
            break;
        }
        BtlSprite_SetAnim(&record->cell, record->cells[i].anim, 0);
        BtlSprite_SetPosition(&record->cell, x, y);
        BtlSprite_Update(&record->cell);
        BtlSprite_Render(&record->cell);
        x += self->cellWidth;
    }
    BtlCmdDeck_RenderCard(&record->marker, record->value, record->ready, x, y, self->cellWidth);
}

/// Starts the chain `chain`; `direction` 2 runs it to the right.
static void BtlCmd_StartChain(BtlCmd* self, s32 chain, s32 direction) {
    BtlCmdParams* params = &self->params[chain];

    if (direction == 2) {
        self->cellWidth = 16;
    } else {
        self->cellWidth = -16;
    }
    func_ov003_02086af0();
    BtlCmdQueue_SetDirection(direction);
    if (BtlCmdDeck_IsRoundComplete()) {
        BtlCmdDeck_DealBoard(1);
    }
    self->step    = 0;
    self->chain   = chain;
    self->cursor  = 0;
    self->targetX = self->x;
    self->targetY = self->y;
    self->cursorX = self->x + I2F(self->cellWidth);
    self->cursorY = self->y;
    BtlCmdQueue_Push(1);
    BtlSprite_SetAnim(&self->frame, 0, 0);
    BtlSprite_SetAnim(&self->firstMarker, 8, 0);
    BtlSprite_SetAnim(&self->secondMarker, 11, 0);
    BtlCmd_LayOutRecord(self, self->current, params->firstMin + RNG_Next(params->firstMax - params->firstMin + 1));
    BtlCmd_LayOutRecord(self, self->otherA, params->branchMin + RNG_Next(params->branchMax - params->branchMin + 1));
    BtlCmd_LayOutRecord(self, self->otherB, params->branchMin + RNG_Next(params->branchMax - params->branchMin + 1));
}

/// Moves on to `record` after a branch was taken.
static void BtlCmd_TakeBranch(BtlCmd* self, BtlCmdRecord* record) {
    BtlCmdParams* params = &self->params[self->chain];

    self->current = record;
    switch (self->current->kind) {
        case 0:
            self->otherA = &self->records[1];
            self->otherB = &self->records[2];
            break;
        case 1:
            self->otherA = &self->records[0];
            self->otherB = &self->records[2];
            break;
        case 2:
            self->otherA = &self->records[0];
            self->otherB = &self->records[1];
            break;
    }
    self->step++;
    self->cursor  = 0;
    self->targetX = self->x;
    self->targetY = self->y;
    BtlSprite_SetAnim(&self->frame, 0, 0);
    BtlSprite_SetAnim(&self->firstMarker, 8, 0);
    BtlSprite_SetAnim(&self->secondMarker, 11, 0);
    if (record->first != -1 || record->second != -1) {
        BtlCmd_LayOutRecord(self, self->otherA, params->branchMin + RNG_Next(params->branchMax - params->branchMin + 1));
        BtlCmd_LayOutRecord(self, self->otherB, params->branchMin + RNG_Next(params->branchMax - params->branchMin + 1));
    }
}

static void BtlCmd_StartBurst(BtlCmd* self, s32 y) {
    self->burstY   = y;
    self->bursting = TRUE;
    BtlSprite_Restart(&self->burst);
}

/// Answers the cell under the cursor (or ends the chain when `cancel` is set).
static void BtlCmd_AnswerCell(BtlCmd* self, s32 cancel) {
    if (cancel) {
        self->visible = FALSE;
        BtlCmdQueue_Clear();
        BtlCmdQueue_Push(3);
        BtlCmd_SetState(self, BtlCmd_StateWaitPartner);
    } else {
        BtlCmdCell* cell = &self->current->cells[self->cursor];
        switch (cell->state) {
            case BTL_CMD_CELL_MORE:
                BtlSe_Play(SEIDX_SE_GIRL_DART_CURSOR01);
                BtlCmdQueue_Push(1);
                break;
            case BTL_CMD_CELL_LAST:
                self->visible = FALSE;
                BtlSe_Play(SEIDX_SE_GIRL_DART_CURSOR02);
                BtlCmdQueue_Push(2);
                BtlCmdDeck_UseCard(self->current->value, self->x, self->y, self->cellWidth);
                break;
        }
        BtlCmd_SetCellAnim(cell, self->cellWidth, TRUE);
        self->cursor++;
        self->targetX = self->cursorX - I2F(self->cellWidth);
        self->targetY = self->cursorY;
        BtlCmd_StartBurst(self, self->y);
        BtlCmd_UpdateMarkers(self);
        BtlCmd_SetState(self, BtlCmd_StateMoveCursor);
    }
}

/// Waits for the first answer of the left chain.
static void BtlCmd_ReadStartInput(BtlCmd* self) {
    u16 input = self->input;

    if (input & (INPUT_BUTTON_B | INPUT_BUTTON_DOWN)) {
        BtlCmdQueue_Push(6);
        BtlCmd_SetState(self, BtlCmd_StateWaitPartner);
    } else if (input & (INPUT_BUTTON_X | INPUT_BUTTON_UP)) {
        BtlCmdQueue_Push(7);
        BtlCmd_SetState(self, BtlCmd_StateWaitPartner);
    } else if (input & (INPUT_BUTTON_Y | INPUT_BUTTON_LEFT)) {
        BtlCmd_StartChain(self, 0, 1);
        BtlCmd_SetState(self, BtlCmd_StateMoveCursor);
    } else if (input & (INPUT_BUTTON_A | INPUT_BUTTON_RIGHT)) {
        BtlCmd_StartChain(self, 0, 2);
        BtlCmd_SetState(self, BtlCmd_StateMoveCursor);
    }
}

/// The same for the right chain.
static void BtlCmd_ReadJumpStartInput(BtlCmd* self) {
    u16 input = self->input;

    if (input & (INPUT_BUTTON_B | INPUT_BUTTON_DOWN)) {
        BtlCmdQueue_Push(6);
        BtlCmd_SetState(self, BtlCmd_StateWaitPartner);
    } else if (input & (INPUT_BUTTON_Y | INPUT_BUTTON_LEFT)) {
        BtlCmd_StartChain(self, 1, 1);
        BtlCmd_SetState(self, BtlCmd_StateMoveCursor);
    } else if (input & (INPUT_BUTTON_A | INPUT_BUTTON_RIGHT)) {
        BtlCmd_StartChain(self, 1, 2);
        BtlCmd_SetState(self, BtlCmd_StateMoveCursor);
    }
}

static void BtlCmd_StateWaitPartner(BtlCmd* self) {
    if (BtlCmdQueue_IsPartnerReady()) {
        BtlCmdQueue_Clear();
        BtlCmd_SetState(self, BtlCmd_StateWaitStart);
    }
}

static void BtlCmd_StateWaitStart(BtlCmd* self) {
    BtlCmd_TickAutoWait(self);
    if (BtlCmdQueue_IsPartnerJumping()) {
        BtlCmd_ReadJumpStartInput(self);
    } else {
        BtlCmd_ReadStartInput(self);
    }
}

/// Follows the cursor along the current record.
static void BtlCmd_StateOnCell(BtlCmd* self) {
    BtlCmd_TickAutoInput(self);
    if (self->input & (INPUT_BUTTON_Y | INPUT_BUTTON_LEFT)) {
        BtlCmd_AnswerCell(self, self->cellWidth > 0);
    } else if (self->input & (INPUT_BUTTON_A | INPUT_BUTTON_RIGHT)) {
        BtlCmd_AnswerCell(self, self->cellWidth <= 0);
    } else if (self->input & (INPUT_BUTTON_X | INPUT_BUTTON_UP)) {
        if (self->cursor == self->current->first) {
            BtlCmdQueue_Push(4);
            BtlCmd_TakeBranch(self, self->otherA);
            self->cursorX = self->x + I2F(self->cellWidth);
            self->cursorY = self->y - I2F(18);
            BtlCmd_StartBurst(self, self->cursorY);
            BtlCmd_SetState(self, BtlCmd_StateMoveCursor);
        } else {
            self->visible = FALSE;
            BtlCmdQueue_Push(8);
            BtlCmd_SetState(self, BtlCmd_StateWaitPartner);
        }
    } else if (self->input & (INPUT_BUTTON_B | INPUT_BUTTON_DOWN)) {
        if (self->cursor == self->current->second) {
            BtlCmdQueue_Push(5);
            BtlCmd_TakeBranch(self, self->otherB);
            self->cursorX = self->x + I2F(self->cellWidth);
            self->cursorY = self->y + I2F(18);
            BtlCmd_StartBurst(self, self->cursorY);
            BtlCmd_SetState(self, BtlCmd_StateMoveCursor);
        } else {
            self->visible = FALSE;
            BtlCmdQueue_Push(8);
            BtlCmd_SetState(self, BtlCmd_StateWaitPartner);
        }
    } else if (self->queue.timer > 0) {
        self->queue.timer--;
    } else {
        self->visible = FALSE;
        BtlCmdQueue_Push(8);
        BtlCmd_SetState(self, BtlCmd_StateWaitPartner);
    }
}

/// Slides the cursor onto the next cell.
static void BtlCmd_StateMoveCursor(BtlCmd* self) {
    if (self->moveTimer == 0) {
        self->moveTimer = 3;
    }
    if (self->moveTimer > 0) {
        func_02026590(&self->cursorX, self->targetX, self->moveTimer);
        func_02026590(&self->cursorY, self->targetY, self->moveTimer);
        self->moveTimer--;
    }
    if (self->moveTimer <= 0) {
        if (self->current->cells[self->cursor].state == BTL_CMD_CELL_UNUSED) {
            BtlCmd_SetState(self, BtlCmd_StateWaitPartner);
        } else {
            self->visible     = TRUE;
            self->queue.timer = 90;
            if (BtlAbility_IsActive(14)) {
                self->queue.timer += (s16)BtlAbility_GetValue(14);
            }
            BtlCmd_SetState(self, BtlCmd_StateOnCell);
        }
    }
}

static s32 BtlCmd_Init(TaskPool* pool, Task* task, void* args) {
    BtlCmd* self = task->data;
    s32     i;

    MI_CpuSet(self, 0, sizeof(*self));
    self->records[0].kind = 0;
    self->records[1].kind = 1;
    self->records[2].kind = 2;
    self->current         = &self->records[0];
    self->otherA          = &self->records[1];
    self->otherB          = &self->records[2];
    self->cursor          = 0;
    self->cellWidth       = -16;
    self->x               = I2F(128);
    self->y               = I2F(163);
    self->cursorX = self->targetX = self->x;
    self->cursorY = self->targetY = self->y;
    for (i = 0; i < 3; i++) {
        BtlCmd_LoadCellSprite(&self->records[i].cell, 0, 0);
        BtlCmd_LoadCardSprite(&self->records[i].marker);
    }
    BtlCmd_LoadCellSprite(&self->frame, 3, 0);
    BtlSprite_SetSortKey(&self->frame, 4);
    BtlCmd_LoadCellSprite(&self->firstMarker, 8, 0);
    BtlSprite_SetSortKey(&self->firstMarker, 3);
    BtlCmd_LoadCellSprite(&self->secondMarker, 11, 0);
    BtlSprite_SetSortKey(&self->secondMarker, 3);
    BtlCmd_LoadCellSprite(&self->burst, 14, 1);
    BtlSprite_SetSortKey(&self->burst, 2);
    self->visible  = FALSE;
    self->bursting = FALSE;
    self->mode     = BTL_CMD_MODE_START;
    self->wanted   = 0;
    self->input    = 0;
    self->counter  = 0;
    gBattle->flags &= ~BATTLE_FLAG_PARTNER_AUTO;
    BtlCmdQueue_Init(&self->queue);
    BtlCmd_InitParams(self);
    BtlCmd_SetState(self, BtlCmd_StateWaitPartner);
    return 1;
}

static s32 BtlCmd_Update(TaskPool* pool, Task* task, void* args) {
    BtlCmd* self = task->data;

    if (gBattle->flags & BATTLE_FLAG_ACTORS_FROZEN) {
        return 1;
    }
    if (gBattle->state == BATTLE_STATE_FIGHT) {
        BtlCmd_ReadInput(self);
    } else {
        self->input = 0;
    }
    if (gBattle->cmdCancelRequest) {
        gBattle->cmdCancelRequest = 0;
        self->queue.timer         = 0;
        self->visible             = FALSE;
        BtlCmdQueue_Clear();
        BtlCmdQueue_Push(8);
        BtlCmd_SetState(self, BtlCmd_StateWaitPartner);
    }
    if (self->state) {
        self->state(self);
    }
    BtlSprite_Update(&self->frame);
    BtlCmd_UpdateRecord(self, self->current);
    if (self->current->first != -1) {
        BtlSprite_Update(&self->firstMarker);
        BtlCmd_UpdateRecord(self, self->otherA);
    }
    if (self->current->second != -1) {
        BtlSprite_Update(&self->secondMarker);
        BtlCmd_UpdateRecord(self, self->otherB);
    }
    if (self->bursting) {
        if (SpriteMgr_IsAnimationFinished(&self->burst.sprite)) {
            self->bursting = FALSE;
        }
        BtlSprite_Update(&self->burst);
    }
    return 1;
}

static s32 BtlCmd_Render(TaskPool* pool, Task* task, void* args) {
    BtlCmd* self = task->data;
    s16     xx;
    s32     yy;
    s16     px;
    s16     py;

    if (self->bursting) {
        BtlSprite_SetPosition(&self->burst, F2Ix(self->x), F2Ix(self->burstY));
        BtlSprite_Render(&self->burst);
    }
    if (self->visible == FALSE) {
        return 1;
    }
    px = F2I(self->x);
    py = F2I(self->y);
    BtlSprite_SetPosition(&self->frame, px, py);
    BtlSprite_Render(&self->frame);
    px = F2I(self->cursorX);
    py = F2I(self->cursorY);
    BtlCmd_RenderRecord(self, self->current, px, py);
    if (self->current->first != -1) {
        yy = py - 18;
        xx = self->current->first * self->cellWidth + px;
        BtlCmd_RenderRecord(self, self->otherA, self->cellWidth + xx, yy);
        BtlSprite_SetPosition(&self->firstMarker, xx, (s16)yy);
        BtlSprite_Render(&self->firstMarker);
    }
    if (self->current->second != -1) {
        yy = py + 18;
        xx = self->current->second * self->cellWidth + px;
        BtlCmd_RenderRecord(self, self->otherB, self->cellWidth + xx, yy);
        BtlSprite_SetPosition(&self->secondMarker, xx, (s16)yy);
        BtlSprite_Render(&self->secondMarker);
    }
    return 1;
}

static s32 BtlCmd_Release(TaskPool* pool, Task* task, void* args) {
    BtlCmd* self = task->data;

    for (s32 i = 0; i < 3; i++) {
        BtlSprite_Release(&self->records[i].cell);
        BtlSprite_Release(&self->records[i].marker);
    }
    BtlSprite_Release(&self->frame);
    BtlSprite_Release(&self->firstMarker);
    BtlSprite_Release(&self->secondMarker);
    BtlSprite_Release(&self->burst);
    return 1;
}

static s32 BtlCmd_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = BtlCmd_Stages;

    if (BtlMgr_IsStageFrozen(stage)) {
        return 1;
    }
    return stages.iter[stage](pool, task, args);
}
