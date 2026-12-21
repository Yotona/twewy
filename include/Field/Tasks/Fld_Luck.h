#ifndef FIELD_TASKS_FLD_LUCK_H
#define FIELD_TASKS_FLD_LUCK_H

#include "Engine/EasyTask.h"
#include "Field/FieldTypes.h"

// Fixed symbol placement of an area (FldLuckEntry::spawns).
typedef struct FldLuckSpawn {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s32 gate;      // FldGate that retires the symbol, or -1
    /* 0x08 */ s16 encounter; // -1 picks a random encounter
    /* 0x0A */ s16 pad;
} FldLuckSpawn;               // Size: 0xC

// Per-area placement list, reached through MainData::unk_310C (terminated by unk_0 == 0x46).
typedef struct FldLuckEntry {
    /* 0x00 */ s16           unk_0;
    /* 0x02 */ s16           unk_2;
    /* 0x04 */ s32           unk_4;
    /* 0x08 */ s32           unk_8;
    /* 0x0C */ s16           count;
    /* 0x0E */ s16           pad;
    /* 0x10 */ FldLuckSpawn* spawns;
} FldLuckEntry; // Size: 0x14

s32  Fld_Luck_TrySelectSymbol(TaskPool* pool, u32 id1, u32 id2);
s32  Fld_Luck_RemoveActiveSymbols(TaskPool* pool, u32 id);
void Fld_Luck_SpawnSymbols(TaskPool* pool, u32 id, FieldPos* anchor);
s16  Fld_Luck_GetDropRate(void);
s32  Fld_Luck_AddSymbol(TaskPool* pool, s16 x, s16 y, s16 kind, s16 mode, s32 mask);
void Fld_Luck_GenerateSymbols(void);
s32  Fld_Luck_IsScanEventAvailable(void);
s16  Fld_Luck_GetNormalSymbolPercent(void);
s32  Fld_Luck_CreateTask(TaskPool* pool, s32 dataType, s32 value);
void Fld_Luck_SetTarget(TaskPool* pool, u32 id, s32 arg2);

#endif // FIELD_TASKS_FLD_LUCK_H
