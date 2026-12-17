#ifndef INTERFACE_DEBUG_FIELD_FIELDDEBUG_H
#define INTERFACE_DEBUG_FIELD_FIELDDEBUG_H

#include "Engine/Resources/ResourceMgr.h"
#include "Engine/Text/Text.h"

// One selectable event inside an EventSelectCategory.
typedef struct {
    /* 0x0 */ s16         eventId;
    /* 0x2 */ s16         unk_2;
    /* 0x4 */ const char* name;
} EventSelectEntry; // Size: 0x8

// One row of the event select menu: a named list of events.
typedef struct {
    /* 0x0 */ const EventSelectEntry* entries;
    /* 0x4 */ s16                     count;
    /* 0x8 */ const char*             name;
} EventSelectCategory; // Size: 0xC

#define EVENT_SELECT_CATEGORY_COUNT 51

typedef struct {
    /* 0x00000 */ ResourceManager  resources;
    /* 0x11580 */ ResourceManager* prevResources;
    /* 0x11584 */ s32              unk_11584;
    /* 0x11588 */ char             pad_11588[0x1000C];
    /* 0x21594 */ s32              unk_21594;
    /* 0x21598 */ char             pad_21598[0x8];
    /* 0x215A0 */ TextObject       text;
    /* 0x216B4 */ char             pad_216B4[0x300];
    /* 0x219B4 */ s32              unk_219B4;
    /* 0x219B8 */ s16              unk_219B8;
    /* 0x219BA */ char             pad_219BA[0x2];
} FieldSelectObject; // Size: 0x219BC

typedef struct {
    /* 0x00000 */ ResourceManager  resources;
    /* 0x11580 */ ResourceManager* prevResources;
    /* 0x11584 */ s32              unk_11584;
    /* 0x11588 */ char             pad_11588[0x1000C];
    /* 0x21594 */ s32              unk_21594;
    /* 0x21598 */ char             pad_21598[0x8];
    /* 0x215A0 */ TextObject       text;
    /* 0x216B4 */ char             pad_216B4[0x2FC];
    /* 0x219B0 */ s32              selectedRow; // area select (FieldSceneLoad): row the ">" cursor points at
} EventSelectObject;                            // Size: 0x219B4

void FieldVBlank_Register(void);

#endif // INTERFACE_DEBUG_FIELD_FIELDDEBUG_H
