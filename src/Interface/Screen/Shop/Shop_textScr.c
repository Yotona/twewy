#ifndef REGION_USA
    #define func_02024434 func_020243a8
#endif

#include "Interface/Screen/Shop.h"
#include "Save/Inventory.h"
#include "Util/SysFont.h"
#include "common_data.h"

// JP has no slammer stats tab, so it lacks the seven stat fonts.
#ifdef REGION_USA
    #define SHOP_TEXTSCR_FONT_COUNT 17
#else
    #define SHOP_TEXTSCR_FONT_COUNT 10
#endif

#define SHOP_TEXTSCR_LAYOUT_A (0 * SHOP_TEXTSCR_FONT_COUNT)
#define SHOP_TEXTSCR_LAYOUT_B (1 * SHOP_TEXTSCR_FONT_COUNT)
#define SHOP_TEXTSCR_LAYOUT_C (2 * SHOP_TEXTSCR_FONT_COUNT)
#define SHOP_TEXTSCR_LAYOUT_D (3 * SHOP_TEXTSCR_FONT_COUNT)

typedef struct {
    /* 0x00 */ void*   owner;
    /* 0x04 */ SysFont fonts[SHOP_TEXTSCR_FONT_COUNT];
} Shop_textScr; // Size: 0x840 (JP: 0x4DC)

typedef struct {
    /* 0x00 */ s32         dataType;
    /* 0x04 */ ShopObject* shop;
} Shop_textScr_Args; // Size: 0x8

extern void OS_WaitForever(void);

static s32 Shop_textScr_Init(TaskPool* pool, Task* task, void* args);
static s32 Shop_textScr_Update(TaskPool* pool, Task* task, void* args);
static s32 Shop_textScr_Render(TaskPool* pool, Task* task, void* args);
static s32 Shop_textScr_Destroy(TaskPool* pool, Task* task, void* args);
static s32 Shop_textScr_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static Point Shop_textScr_FontPos[4 * SHOP_TEXTSCR_FONT_COUNT] = {
#ifdef REGION_USA
    // SHOP_TEXTSCR_LAYOUT_A
    { 43, 113},
    {  6, 131},
    {117, 143},
    {148, 155},
    {148, 167},
    {  0,   0},
    {  0,   0},
    {  0,   0},
    {  0,   0},
    {  0,   0},
    { 50, 141},
    {132, 141},
    {214, 141},
    {132, 153},
    {214, 153},
    {132, 165},
    {214, 165},
    // SHOP_TEXTSCR_LAYOUT_B
    { 43, 113},
    { 99, 129},
    {  9, 141},
    {  0,   0},
    {  0,   0},
    {  0,   0},
    {  0,   0},
    {  0,   0},
    {  0,   0},
    {  0,   0},
    { 50, 141},
    {132, 141},
    {214, 141},
    {132, 153},
    {214, 153},
    {132, 165},
    {214, 165},
    // SHOP_TEXTSCR_LAYOUT_C
    { 43, 113},
    {  9, 141},
    {130, 141},
    {160, 141},
    {  9, 154},
    {130, 154},
    {160, 154},
    {  9, 167},
    {130, 167},
    {160, 167},
    { 50, 141},
    {132, 141},
    {214, 141},
    {132, 153},
    {214, 153},
    {132, 165},
    {214, 165},
    // SHOP_TEXTSCR_LAYOUT_D
    { 43, 113},
    {  6, 131},
    {148, 131},
    {148, 143},
    {148, 155},
    {148, 167},
    {  0,   0},
    {  0,   0},
    {  0,   0},
    {  0,   0},
    { 50, 141},
    {132, 141},
    {214, 141},
    {132, 153},
    {214, 153},
    {132, 165},
    {214, 165},
#else
    // SHOP_TEXTSCR_LAYOUT_A
    {43, 113},
    {6, 131},
    {117, 143},
    {148, 155},
    {148, 167},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    // SHOP_TEXTSCR_LAYOUT_B
    {43, 113},
    {99, 129},
    {10, 141},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    // SHOP_TEXTSCR_LAYOUT_C
    {43, 113},
    {6, 141},
    {130, 141},
    {160, 141},
    {6, 154},
    {130, 154},
    {160, 154},
    {6, 167},
    {130, 167},
    {160, 167},
    // SHOP_TEXTSCR_LAYOUT_D
    {43, 113},
    {6, 131},
    {148, 131},
    {148, 143},
    {148, 155},
    {148, 167},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
#endif
};

static const TaskHandle Tsk_Shop_textScr = {"Tsk_Shop_textScr", Shop_textScr_RunTask, sizeof(Shop_textScr)};

u16 Shop_textScr_GetAttackAtLevel(u16 base, s16 growth, s32 level) {
    return (u16)((growth * (level - 1)) + base);
}

u16 Shop_textScr_GetDurationAtLevel(u16 base, s16 growth, s32 level) {
    return (u16)((growth * (level - 1)) + base);
}

// Splits a duration in frames into whole seconds and tenths of a second.
// The clamp writes are dead: the original falls through and overwrites them.
void Shop_textScr_SplitSeconds(u16 frames, u16* out) {
    if (frames >= 6040) {
        out[0] = 99;
        out[1] = 9;
    }

    u16 remainder = frames % 60;
    out[0]        = frames / 60;
    remainder     = remainder * 100 / 60;
    out[1]        = remainder / 10;
}

void Shop_textScr_InitFonts(Shop_textScr* textScr) {
    for (s32 i = 0; i < SHOP_TEXTSCR_FONT_COUNT; i++) {
        SysFont_Init(&textScr->fonts[i]);
        SysFont_SetColor(&textScr->fonts[i], 14);
        SysFont_SetSpacing(&textScr->fonts[i], TRUE, 0);
    }
}

// Lists the items (and counts) that a trade-in slot asks for, one row of three fonts per entry.
void Shop_textScr_DrawTradeIn(Shop_textScr* textScr, u16* charData, u16* map) {
    u16         i;
    u16         itemID;
    u16         nameBase;
    ShopObject* shop = textScr->owner;
#ifdef REGION_USA
    SysCode buffer[100];
#else
    SysCode buffer[20];
#endif

    for (i = 0; i < SHOP_TEXTSCR_FONT_COUNT; i++) {
        SysFont_SetPos(&textScr->fonts[i], Shop_textScr_FontPos[SHOP_TEXTSCR_LAYOUT_C + i].x,
                       Shop_textScr_FontPos[SHOP_TEXTSCR_LAYOUT_C + i].y);
    }

    for (i = 0; i < 3; i++) {
        itemID                 = shop->slots[shop->selectedSlot].tradeInItemIDs[i];
        s32          itemIndex = Inventory_GetCategorizedIndex(itemID);
        ItemCategory category  = Inventory_GetCategory(itemID);
        u8           required  = shop->slots[shop->selectedSlot].tradeInCounts[i];
        u8           owned     = Shop_GetOwnedCount(itemID);

        if (required == 0) {
            continue;
        }

        if (category == ITEM_CATEGORY_PIN) {
            nameBase = SYSMSG_PIN_NAMES_START;
        } else if (category == ITEM_CATEGORY_THREAD) {
            nameBase = SYSMSG_THREAD_NAMES_START;
        } else if (category == ITEM_CATEGORY_FOOD) {
            nameBase = SYSMSG_FOOD_NAMES_START;
        } else {
            nameBase = SYSMSG_SWAG_NAMES_START;
        }

        s32 row = i * 3;

        u16      nameRow = row + 1;
        SysCode* fmt     = SysFont_GetMsgBuf(&textScr->fonts[nameRow], SYSMSG_SHOP_TRADE_ITEM_FMT);
        SysCode* name    = SysFont_GetMsgBuf(&textScr->fonts[nameRow], nameBase + itemIndex);

        SysFont_Format(buffer, fmt, name);
        SysFont_SetHAlign(&textScr->fonts[nameRow], 1, SYSFONT_NO_LIMIT);
        SysFont_DrawToScreen(&textScr->fonts[nameRow], buffer, map + 2, charData + 2, 0);
        Mem_Free(&gDebugHeap, fmt);
        Mem_Free(&gDebugHeap, name);

        u16      requiredRow = row + 2;
        SysCode* requiredFmt = SysFont_GetMsgBuf(&textScr->fonts[requiredRow], SYSMSG_SHOP_TRADE_REQUIRED_FMT);

        SysFont_Format(buffer, requiredFmt, required);
        SysFont_SetHAlign(&textScr->fonts[requiredRow], 1, SYSFONT_NO_LIMIT);
        SysFont_DrawToScreen(&textScr->fonts[requiredRow], buffer, map + 2, charData + 2, 0);
        Mem_Free(&gDebugHeap, requiredFmt);

        u16 ownedRow = (i + 1) * 3;

#ifdef REGION_USA
        if (required > owned) {
            requiredFmt = SysFont_GetMsgBuf(&textScr->fonts[ownedRow], SYSMSG_SHOP_TRADE_OWNED_LOW_FMT);
        } else {
            requiredFmt = SysFont_GetMsgBuf(&textScr->fonts[ownedRow], SYSMSG_SHOP_TRADE_OWNED_FMT);
        }
#else
        requiredFmt = SysFont_GetMsgBuf(&textScr->fonts[ownedRow], SYSMSG_SHOP_TRADE_OWNED_FMT);
#endif
        SysFont_Format(buffer, requiredFmt, owned);
        SysFont_SetHAlign(&textScr->fonts[ownedRow], 1, SYSFONT_NO_LIMIT);
        SysFont_DrawToScreen(&textScr->fonts[ownedRow], buffer, map + 2, charData + 2, 0);
        Mem_Free(&gDebugHeap, requiredFmt);
    }
}

void Shop_textScr_DrawPin(Shop_textScr* textScr, u16* charData, u16* map, u16 itemIndex) {
    ShopObject* shop = textScr->owner;
    RawPinData  raw;

    Shop_LoadPinEntry(&raw, itemIndex);

    switch (shop->selectedTab) {
        case 0: {
            for (u16 i = 0; i < SHOP_TEXTSCR_FONT_COUNT; i++) {
                SysFont_SetPos(&textScr->fonts[i], Shop_textScr_FontPos[SHOP_TEXTSCR_LAYOUT_A + i].x,
                               Shop_textScr_FontPos[SHOP_TEXTSCR_LAYOUT_A + i].y);
            }

            if (raw.brand <= 0x0C) {
                SysFont_SetMsg(&textScr->fonts[1], raw.brand + SYSMSG_BRAND_NAMES_START);
                SysFont_SetHAlign(&textScr->fonts[1], 0, 107);
                SysFont_DrawCurrentToScreen(&textScr->fonts[1], map + 2, charData + 2, 0);
            } else {
                SysFont_SetMsg(&textScr->fonts[1], SYSMSG_BRAND_UNBRANDED);
                SysFont_SetHAlign(&textScr->fonts[1], 0, 107);
                SysFont_DrawCurrentToScreen(&textScr->fonts[1], map + 2, charData + 2, 0);
            }

            if (raw.psychId != 0xFFFF) {
                SysFont_SetMsg(&textScr->fonts[2], raw.psychId + SYSMSG_PSYCH_NAMES_START);
                SysFont_SetHAlign(&textScr->fonts[2], 0, 132);
                SysFont_DrawCurrentToScreen(&textScr->fonts[2], map + 2, charData + 2, 0);
            } else if (raw.abilityId == 0xFF) {
                SysFont_SetMsg(&textScr->fonts[2], SYSMSG_STAT_NONE);
                SysFont_SetHAlign(&textScr->fonts[2], 0, 132);
                SysFont_DrawCurrentToScreen(&textScr->fonts[2], map + 2, charData + 2, 0);
            } else {
                SysFont_SetMsg(&textScr->fonts[2], raw.abilityId + SYSMSG_THREAD_ABILITY_NAME_START);
                SysFont_SetHAlign(&textScr->fonts[2], 0, 132);
                SysFont_DrawCurrentToScreen(&textScr->fonts[2], map + 2, charData + 2, 0);
            }

            {
#ifdef REGION_USA
                SysCode buffer[40];
#else
                SysCode buffer[20];
#endif
                u16 attack          = raw.attack;
                s16 attackGrowth    = raw.attackGrowth;
                s32 recoveryPercent = func_02024434(itemIndex);
                if (recoveryPercent != 0) {
                    SysCode* fmt = SysFont_GetMsgBuf(&textScr->fonts[3], SYSMSG_PIN_RECOVERY_FMT);
                    SysFont_Format(buffer, fmt, recoveryPercent);
                    SysFont_SetHAlign(&textScr->fonts[3], 0, 101);
                    SysFont_DrawToScreen(&textScr->fonts[3], buffer, map + 2, charData + 2, 0);
                    Mem_Free(&gDebugHeap, fmt);
                } else if (attack == 0) {
                    SysFont_SetMsg(&textScr->fonts[3], SYSMSG_PIN_STAT_NONE);
                    SysFont_SetHAlign(&textScr->fonts[3], 0, 101);
                    SysFont_DrawCurrentToScreen(&textScr->fonts[3], map + 2, charData + 2, 0);
                } else {
                    SysCode fmt[5] = {SYSFONT_CODE_FMT_STR, SYSFONT_GLYPH_SPACE, SYSFONT_CODE_COLOR(12), SYSFONT_CODE_FMT_U32,
                                      SYSFONT_CODE_STR_END}; // "<str> <cC><u32>"

                    SysCode* label = SysFont_GetMsgBuf(&textScr->fonts[3], SYSMSG_STAT_ATTACK);

                    SysFont_Format(buffer, fmt, label, Shop_textScr_GetAttackAtLevel(attack, attackGrowth, 1));
                    SysFont_SetHAlign(&textScr->fonts[3], 0, 101);
                    SysFont_DrawToScreen(&textScr->fonts[3], buffer, map + 2, charData + 2, 0);
                    Mem_Free(&gDebugHeap, label);
                }
            }

            {
#ifdef REGION_USA
                SysCode buffer[40];
#else
                SysCode buffer[20];
#endif

                if (raw.durationType == 0) {
                    SysFont_SetMsg(&textScr->fonts[4], SYSMSG_PIN_STAT_NONE);
                    SysFont_SetHAlign(&textScr->fonts[4], 0, 101);
                    SysFont_DrawCurrentToScreen(&textScr->fonts[4], map + 2, charData + 2, 0);
                } else if (raw.durationType == 1 || raw.durationType == 2) {
#ifdef REGION_USA
                    u16      total = Shop_textScr_GetDurationAtLevel(raw.duration, raw.durationGrowth, 1);
                    SysCode* fmt;

                    if (total == 1) {
                        fmt = SysFont_GetMsgBuf(&textScr->fonts[4], SYSMSG_PIN_DURATION_USE_FMT);
                    } else {
                        fmt = SysFont_GetMsgBuf(&textScr->fonts[4], SYSMSG_PIN_DURATION_USES_FMT);
                    }

                    SysFont_Format(buffer, fmt, total);
#else
                    SysCode* fmt = SysFont_GetMsgBuf(&textScr->fonts[4], SYSMSG_PIN_DURATION_USES_FMT);

                    SysFont_Format(buffer, fmt, Shop_textScr_GetDurationAtLevel(raw.duration, raw.durationGrowth, 1));
#endif
                    SysFont_SetHAlign(&textScr->fonts[4], 0, 101);
                    SysFont_DrawToScreen(&textScr->fonts[4], buffer, map + 2, charData + 2, 0);
                    Mem_Free(&gDebugHeap, fmt);
                } else {
                    SysCode* fmt = SysFont_GetMsgBuf(&textScr->fonts[4], SYSMSG_PIN_DURATION_TIME_FMT);
                    u16      duration[3];

                    Shop_textScr_SplitSeconds(Shop_textScr_GetDurationAtLevel(raw.duration, raw.durationGrowth, 1), duration);
                    SysFont_Format(buffer, fmt, duration[0], duration[1]);
                    SysFont_SetHAlign(&textScr->fonts[4], 0, 101);
                    SysFont_DrawToScreen(&textScr->fonts[4], buffer, map + 2, charData + 2, 0);
                    Mem_Free(&gDebugHeap, fmt);
                }
            }
        } break;

        case 1: {
            for (u16 i = 0; i < SHOP_TEXTSCR_FONT_COUNT; i++) {
                SysFont_SetPos(&textScr->fonts[i], Shop_textScr_FontPos[SHOP_TEXTSCR_LAYOUT_B + i].x,
                               Shop_textScr_FontPos[SHOP_TEXTSCR_LAYOUT_B + i].y);
            }

            if (raw.inputType != 0xFF) {
                SysFont_SetMsg(&textScr->fonts[1], raw.inputType + SYSMSG_PIN_INPUT_TYPES_START);
                SysFont_SetHAlign(&textScr->fonts[1], 0, 149);
                SysFont_DrawCurrentToScreen(&textScr->fonts[1], map + 2, charData + 2, 0);
            } else {
                SysFont_SetMsg(&textScr->fonts[1], SYSMSG_STAT_NONE);
                SysFont_SetHAlign(&textScr->fonts[1], 0, 149);
                SysFont_DrawCurrentToScreen(&textScr->fonts[1], map + 2, charData + 2, 0);
            }

            SysFont_SetMsg(&textScr->fonts[2], itemIndex + SYSMSG_PIN_EFFECT_HELP_START);
            SysFont_SetHAlign(&textScr->fonts[2], 1, SYSFONT_NO_LIMIT);
            SysFont_DrawCurrentToScreen(&textScr->fonts[2], map + 2, charData + 2, 0);
        } break;

        case 2: {
            for (u16 i = 0; i < SHOP_TEXTSCR_FONT_COUNT; i++) {
                SysFont_SetPos(&textScr->fonts[i], Shop_textScr_FontPos[SHOP_TEXTSCR_LAYOUT_B + i].x,
                               Shop_textScr_FontPos[SHOP_TEXTSCR_LAYOUT_B + i].y);
            }

            SysFont_SetMsg(&textScr->fonts[2], itemIndex + SYSMSG_PIN_GROWTH_HELP_START);
            SysFont_SetHAlign(&textScr->fonts[2], 1, SYSFONT_NO_LIMIT);
            SysFont_DrawCurrentToScreen(&textScr->fonts[2], map + 2, charData + 2, 0);
        } break;

#ifdef REGION_USA
        case 3: {

            SysCode buffer[20];
            for (u16 i = 0; i < SHOP_TEXTSCR_FONT_COUNT; i++) {
                SysFont_SetPos(&textScr->fonts[i], Shop_textScr_FontPos[SHOP_TEXTSCR_LAYOUT_B + i].x,
                               Shop_textScr_FontPos[SHOP_TEXTSCR_LAYOUT_B + i].y);
            }

            SysCode fmt[2] = {SYSFONT_CODE_FMT_U32, SYSFONT_CODE_STR_END}; // "<u32>"
            SysFont_SetMsg(&textScr->fonts[2], SYSMSG_PIN_TINPIN_HELP_START);
            SysFont_SetHAlign(&textScr->fonts[2], 1, SYSFONT_NO_LIMIT);
            SysFont_DrawCurrentToScreen(&textScr->fonts[2], map + 2, charData + 2, 0);

            for (u16 i = 0; i < 7; i++) {
                SysFont_Format(buffer, fmt, shop->slots[shop->selectedSlot].slammerStats[i]);
                SysFont_SetHAlign(&textScr->fonts[i + 10], 0, 20);
                SysFont_SetColor(&textScr->fonts[i + 10], 12);
                SysFont_DrawToScreen(&textScr->fonts[i + 10], buffer, map + 2, charData + 2, 0);
            }
        } break;
#else
        // JP prints the slammer stats inside the help text instead.
        case 3: {
            for (u16 i = 0; i < SHOP_TEXTSCR_FONT_COUNT; i++) {
                SysFont_SetPos(&textScr->fonts[i], Shop_textScr_FontPos[SHOP_TEXTSCR_LAYOUT_B + i].x,
                               Shop_textScr_FontPos[SHOP_TEXTSCR_LAYOUT_B + i].y);
            }

            SysFont_SetMsg(&textScr->fonts[2], itemIndex + SYSMSG_PIN_TINPIN_HELP_START);
            SysFont_SetHAlign(&textScr->fonts[2], 1, SYSFONT_NO_LIMIT);
            SysFont_DrawCurrentToScreen(&textScr->fonts[2], map + 2, charData + 2, 0);
        } break;
#endif
        case 4:
            Shop_textScr_DrawTradeIn(textScr, charData, map);
            break;
    }

    SysFont_SetMsg(&textScr->fonts[0], itemIndex + SYSMSG_PIN_NAMES_START);
    SysFont_SetHAlign(&textScr->fonts[0], 0, 114);
    SysFont_DrawCurrentToScreen(&textScr->fonts[0], map + 2, charData + 2, 0);
}

void Shop_textScr_DrawThread(Shop_textScr* textScr, u16* charData, u16* map, u16 itemIndex) {
    ShopObject* shop = textScr->owner;
    RawItemData raw;

    Shop_LoadItemEntry(&raw, itemIndex);

    switch (shop->selectedTab) {
        case 0: {
#ifdef REGION_USA
            SysCode buffer[200];
#else
            SysCode buffer[50];
#endif

            for (u16 i = 0; i < SHOP_TEXTSCR_FONT_COUNT; i++) {
                SysFont_SetPos(&textScr->fonts[i], Shop_textScr_FontPos[SHOP_TEXTSCR_LAYOUT_D + i].x,
                               Shop_textScr_FontPos[SHOP_TEXTSCR_LAYOUT_D + i].y);
            }

            SysFont_SetMsg(&textScr->fonts[1], raw.brand + SYSMSG_BRAND_NAMES_START);
            SysFont_SetHAlign(&textScr->fonts[1], 0, 107);
            SysFont_DrawCurrentToScreen(&textScr->fonts[1], map + 2, charData + 2, 0);

            {
                SysCode fmt[4] = {SYSFONT_CODE_FMT_STR, SYSFONT_CODE_COLOR(12), SYSFONT_CODE_FMT_U32,
                                  SYSFONT_CODE_STR_END}; // "<str><cC><u32>"

                SysCode* label = SysFont_GetMsgBuf(&textScr->fonts[2], SYSMSG_BRAVERY_REQ);
                SysFont_Format(buffer, fmt, label, raw.unk_08);
                SysFont_SetHAlign(&textScr->fonts[2], 0, 101);
                SysFont_DrawToScreen(&textScr->fonts[2], buffer, map + 2, charData + 2, 0);
                Mem_Free(&gDebugHeap, label);
            }

            if (raw.attack == 0) {
                SysFont_SetMsg(&textScr->fonts[3], SYSMSG_STAT_NONE);
                SysFont_SetHAlign(&textScr->fonts[3], 0, 101);
                SysFont_DrawCurrentToScreen(&textScr->fonts[3], map + 2, charData + 2, 0);
            } else {
                SysCode* label = SysFont_GetMsgBuf(&textScr->fonts[3], SYSMSG_STAT_ATTACK);
                SysCode* fmt;

                if (raw.attack > 0) {
                    fmt = SysFont_GetMsgBuf(&textScr->fonts[3], SYSMSG_STAT_BONUS_FMT);
                } else {
                    fmt        = SysFont_GetMsgBuf(&textScr->fonts[3], SYSMSG_STAT_PENALTY_FMT);
                    raw.attack = -raw.attack;
                }

                SysFont_Format(buffer, fmt, label, raw.attack);
                SysFont_SetHAlign(&textScr->fonts[3], 0, 101);
                SysFont_DrawToScreen(&textScr->fonts[3], buffer, map + 2, charData + 2, 0);
                Mem_Free(&gDebugHeap, fmt);
                Mem_Free(&gDebugHeap, label);
            }

            if (raw.defense == 0) {
                SysFont_SetMsg(&textScr->fonts[4], SYSMSG_STAT_NONE);
                SysFont_SetHAlign(&textScr->fonts[4], 0, 101);
                SysFont_DrawCurrentToScreen(&textScr->fonts[4], map + 2, charData + 2, 0);
            } else {
                SysCode* fmt;
                SysCode* label = SysFont_GetMsgBuf(&textScr->fonts[4], SYSMSG_STAT_DEFENSE);

                if (raw.defense > 0) {
                    fmt = SysFont_GetMsgBuf(&textScr->fonts[4], SYSMSG_STAT_BONUS_FMT);
                } else {
                    fmt         = SysFont_GetMsgBuf(&textScr->fonts[4], SYSMSG_STAT_PENALTY_FMT);
                    raw.defense = -raw.defense;
                }

                SysFont_Format(buffer, fmt, label, raw.defense);
                SysFont_SetHAlign(&textScr->fonts[4], 0, 101);
                SysFont_DrawToScreen(&textScr->fonts[4], buffer, map + 2, charData + 2, 0);
                Mem_Free(&gDebugHeap, fmt);
                Mem_Free(&gDebugHeap, label);
            }

            if (raw.health == 0) {
                SysFont_SetMsg(&textScr->fonts[5], SYSMSG_STAT_NONE);
                SysFont_DrawCurrentToScreen(&textScr->fonts[5], map + 2, charData + 2, 0);
                SysFont_SetHAlign(&textScr->fonts[5], 0, 101);
            } else {
                SysCode* fmt;
                SysCode* label = SysFont_GetMsgBuf(&textScr->fonts[5], SYSMSG_STAT_HP);

                if (raw.health > 0) {
                    fmt = SysFont_GetMsgBuf(&textScr->fonts[5], SYSMSG_STAT_BONUS_FMT);
                } else {
                    fmt        = SysFont_GetMsgBuf(&textScr->fonts[5], SYSMSG_STAT_PENALTY_FMT);
                    raw.health = -raw.health;
                }

                SysFont_Format(buffer, fmt, label, raw.health);
                SysFont_SetHAlign(&textScr->fonts[5], 0, 101);
                SysFont_DrawToScreen(&textScr->fonts[5], buffer, map + 2, charData + 2, 0);
                Mem_Free(&gDebugHeap, fmt);
                Mem_Free(&gDebugHeap, label);
            }
        } break;

        case 1: {
#ifdef REGION_USA
            SysCode buffer[40];
#else
            SysCode buffer[20];
#endif
            SysCode fmt[3] = {SYSFONT_CODE_FMT_STR, SYSFONT_CODE_FMT_STR, SYSFONT_CODE_STR_END}; // "<str><str>"

            for (u16 i = 0; i < SHOP_TEXTSCR_FONT_COUNT; i++) {
                SysFont_SetPos(&textScr->fonts[i], Shop_textScr_FontPos[SHOP_TEXTSCR_LAYOUT_B + i].x,
                               Shop_textScr_FontPos[SHOP_TEXTSCR_LAYOUT_B + i].y);
            }

            {
                SysCode* threadLabel = SysFont_GetMsgBuf(&textScr->fonts[1], SYSMSG_THREAD_ATTRIBUTE_LABEL);
                SysCode* slotName =
                    SysFont_GetMsgBuf(&textScr->fonts[1], (s16)(raw.unk_03 + SYSMSG_THREAD_ATTRIBUTE_NAMES_START));

                SysFont_Format(buffer, fmt, threadLabel, slotName);
                SysFont_SetHAlign(&textScr->fonts[1], 0, 149);
                SysFont_DrawToScreen(&textScr->fonts[1], buffer, map + 2, charData + 2, 0);
                Mem_Free(&gDebugHeap, threadLabel);
                Mem_Free(&gDebugHeap, slotName);
            }

            SysFont_SetMsg(&textScr->fonts[2], itemIndex + SYSMSG_THREAD_DESC_START);
            SysFont_SetHAlign(&textScr->fonts[2], 1, SYSFONT_NO_LIMIT);
            SysFont_DrawCurrentToScreen(&textScr->fonts[2], map + 2, charData + 2, 0);
        } break;

        case 2: {
            for (u16 i = 0; i < SHOP_TEXTSCR_FONT_COUNT; i++) {
                SysFont_SetPos(&textScr->fonts[i], Shop_textScr_FontPos[SHOP_TEXTSCR_LAYOUT_B + i].x,
                               Shop_textScr_FontPos[SHOP_TEXTSCR_LAYOUT_B + i].y);
            }

#ifdef REGION_USA
            ShopItemSlot* slot = &shop->slots[shop->selectedSlot];
#else
            ShopItemSlot* slot = shop->visibleSlots[shop->cursor];
#endif
            if (slot->abilityRevealed == TRUE) {
                SysFont_SetMsg(&textScr->fonts[1], raw.unk_10 + SYSMSG_THREAD_ABILITY_NAME_START);
                SysFont_SetHAlign(&textScr->fonts[1], 0, 149);
                SysFont_DrawCurrentToScreen(&textScr->fonts[1], map + 2, charData + 2, 0);

                SysFont_SetMsg(&textScr->fonts[2], raw.unk_10 + SYSMSG_THREAD_ABILITY_HELP_START);
                SysFont_SetHAlign(&textScr->fonts[2], 1, SYSFONT_NO_LIMIT);
                SysFont_DrawCurrentToScreen(&textScr->fonts[2], map + 2, charData + 2, 0);
            } else {
                SysFont_SetMsg(&textScr->fonts[1], SYSMSG_THREAD_ABILITY_LOCKED);
                SysFont_SetHAlign(&textScr->fonts[1], 0, 149);
                SysFont_DrawCurrentToScreen(&textScr->fonts[1], map + 2, charData + 2, 0);

                SysFont_SetMsg(&textScr->fonts[2], SYSMSG_THREAD_ABILITY_LOCKED_HELP);
                SysFont_SetHAlign(&textScr->fonts[2], 1, SYSFONT_NO_LIMIT);
                SysFont_DrawCurrentToScreen(&textScr->fonts[2], map + 2, charData + 2, 0);
            }
        } break;

        case 4:
            Shop_textScr_DrawTradeIn(textScr, charData, map);
            break;
    }

    SysFont_SetMsg(&textScr->fonts[0], itemIndex + SYSMSG_THREAD_NAMES_START);
    SysFont_SetHAlign(&textScr->fonts[0], 0, 114);
    SysFont_DrawCurrentToScreen(&textScr->fonts[0], map + 2, charData + 2, 0);
}

void Shop_textScr_DrawFood(Shop_textScr* textScr, u16* charData, u16* map, s32 itemIndex) {
    ShopObject* shop = textScr->owner;

    RawFoodData raw;

    Shop_LoadFoodEntry(&raw, itemIndex);

    switch (shop->selectedTab) {
        case 0: {
            for (u16 i = 0; i < SHOP_TEXTSCR_FONT_COUNT; i++) {
                SysFont_SetPos(&textScr->fonts[i], Shop_textScr_FontPos[SHOP_TEXTSCR_LAYOUT_B + i].x,
                               Shop_textScr_FontPos[SHOP_TEXTSCR_LAYOUT_B + i].y);
            }

            SysFont_SetMsg(&textScr->fonts[1], SYSMSG_FOOD_ITEM_LABEL);
            SysFont_SetHAlign(&textScr->fonts[1], 0, 149);
            SysFont_DrawCurrentToScreen(&textScr->fonts[1], map + 2, charData + 2, 0);

            SysFont_SetMsg(&textScr->fonts[2], itemIndex + SYSMSG_FOOD_DESC_START);
            SysFont_SetHAlign(&textScr->fonts[2], 1, SYSFONT_NO_LIMIT);
            SysFont_DrawCurrentToScreen(&textScr->fonts[2], map + 2, charData + 2, 0);
        } break;

        case 1: {
            for (u16 i = 0; i < SHOP_TEXTSCR_FONT_COUNT; i++) {
                SysFont_SetPos(&textScr->fonts[i], Shop_textScr_FontPos[SHOP_TEXTSCR_LAYOUT_B + i].x,
                               Shop_textScr_FontPos[SHOP_TEXTSCR_LAYOUT_B + i].y);
            }

            SysCode* fmt;
#ifdef REGION_USA
            if (raw.unk_02 == 1) {
                fmt = SysFont_GetMsgBuf(&textScr->fonts[1], SYSMSG_FOOD_DIGEST_BYTE);
            } else {
                fmt = SysFont_GetMsgBuf(&textScr->fonts[1], SYSMSG_FOOD_DIGEST_BYTES);
            }
#else
            fmt = SysFont_GetMsgBuf(&textScr->fonts[1], SYSMSG_FOOD_DIGEST_BYTES);
#endif

#ifdef REGION_USA
            SysCode buffer[200];
#else
            SysCode buffer[50];
#endif
            SysFont_Format(buffer, fmt, raw.unk_02);
            SysFont_SetHAlign(&textScr->fonts[1], 0, 149);
            SysFont_DrawToScreen(&textScr->fonts[1], buffer, map + 2, charData + 2, 0);
            Mem_Free(&gDebugHeap, fmt);

            s16      msgIndex = raw.stat + SYSMSG_FOOD_EFFECT_START;
            SysCode* text     = SysFont_GetMsgBuf(&textScr->fonts[2], msgIndex);
            SysFont_Format(buffer, text, raw.unk_0C, raw.statBonus);
            SysFont_DrawToScreen(&textScr->fonts[2], buffer, map + 2, charData + 2, 0);
            Mem_Free(&gDebugHeap, text);
        } break;

        case 4:
            Shop_textScr_DrawTradeIn(textScr, charData, map);
            break;
    }

    SysFont_SetMsg(&textScr->fonts[0], itemIndex + SYSMSG_FOOD_NAMES_START);
    SysFont_SetHAlign(&textScr->fonts[0], 0, 114);
    SysFont_DrawCurrentToScreen(&textScr->fonts[0], map + 2, charData + 2, 0);
}

void Shop_textScr_DrawSwag(Shop_textScr* textScr, u16* charData, u16* map, s32 itemIndex) {
    ShopObject* shop = textScr->owner;

    switch (shop->selectedTab) {
        case 0: {
            for (u16 i = 0; i < SHOP_TEXTSCR_FONT_COUNT; i++) {
                SysFont_SetPos(&textScr->fonts[i], Shop_textScr_FontPos[SHOP_TEXTSCR_LAYOUT_B + i].x,
                               Shop_textScr_FontPos[SHOP_TEXTSCR_LAYOUT_B + i].y);
            }

            SysFont_SetMsg(&textScr->fonts[1], SYSMSG_SWAG_LABEL);
            SysFont_SetHAlign(&textScr->fonts[1], 0, 149);
            SysFont_DrawCurrentToScreen(&textScr->fonts[1], map + 2, charData + 2, 0);

            SysFont_SetMsg(&textScr->fonts[2], itemIndex + SYSMSG_SWAG_DESC_START);
            SysFont_SetHAlign(&textScr->fonts[2], 1, SYSFONT_NO_LIMIT);
            SysFont_DrawCurrentToScreen(&textScr->fonts[2], map + 2, charData + 2, 0);
        } break;

        case 4:
            Shop_textScr_DrawTradeIn(textScr, charData, map);
            break;

        default:
            break;
    }

    SysFont_SetMsg(&textScr->fonts[0], itemIndex + SYSMSG_SWAG_NAMES_START);
    SysFont_SetHAlign(&textScr->fonts[0], 0, 114);
    SysFont_DrawCurrentToScreen(&textScr->fonts[0], map + 2, charData + 2, 0);
}

void Shop_textScr_DrawItem(Shop_textScr* textScr) {
    ShopObject* shop = textScr->owner;

    u16* map      = shop->resources[5].screenMap;
    u16* charData = shop->resources[5].charData;

    if (map == NULL || charData == NULL) {
        OS_WaitForever();
    }

    u16          itemID        = shop->slots[shop->selectedSlot].itemID;
    u16          categoryIndex = Inventory_GetCategorizedIndex(itemID);
    ItemCategory category      = Inventory_GetCategory(itemID);

    if (itemID == 0xFFFF) {
        return;
    }

    switch (category) {
        case ITEM_CATEGORY_PIN:
            Shop_textScr_DrawPin(textScr, charData, map, categoryIndex);
            break;
        case ITEM_CATEGORY_THREAD:
            Shop_textScr_DrawThread(textScr, charData, map, categoryIndex);
            break;
        case ITEM_CATEGORY_FOOD:
            Shop_textScr_DrawFood(textScr, charData, map, categoryIndex);
            break;
        case ITEM_CATEGORY_SWAG:
            Shop_textScr_DrawSwag(textScr, charData, map, categoryIndex);
            break;
        default:
            break;
    }
}

static s32 Shop_textScr_Init(TaskPool* pool, Task* task, void* args) {
    Shop_textScr*      textScr  = task->data;
    Shop_textScr_Args* taskArgs = args;

    textScr->owner = taskArgs->shop;
    Shop_textScr_InitFonts(textScr);
    Shop_textScr_DrawItem(textScr);
    return 1;
}

static s32 Shop_textScr_Update(TaskPool* pool, Task* task, void* args) {
    Shop_textScr* textScr = task->data;
    ShopObject*   shop    = textScr->owner;

    if ((shop->flags & 0x40) != 0) {
        shop->flags = (u16)(shop->flags & ~0x40);
        Shop_ReloadBgResource(&shop->resources[5], 0, 1, 0, 15, 1);
        Shop_textScr_DrawItem(textScr);
    }

    return 1;
}

static s32 Shop_textScr_Render(TaskPool* pool, Task* task, void* args) {
    return 1;
}

static s32 Shop_textScr_Destroy(TaskPool* pool, Task* task, void* args) {
    Shop_textScr* textScr = task->data;

    for (s32 i = 0; i < SHOP_TEXTSCR_FONT_COUNT; i++) {
        SysFont_Destroy(&textScr->fonts[i]);
    }

    return 1;
}

static s32 Shop_textScr_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = Shop_textScr_Init,
        .update     = Shop_textScr_Update,
        .render     = Shop_textScr_Render,
        .cleanup    = Shop_textScr_Destroy,
    };
    return stages.iter[stage](pool, task, args);
}

s32 Shop_textScr_CreateTask(TaskPool* pool, s32 dataType, ShopObject* shop) {
    Shop_textScr_Args args;

    args.dataType = dataType;
    args.shop     = shop;
    return EasyTask_CreateTask(pool, &Tsk_Shop_textScr, NULL, 0, NULL, &args);
}
