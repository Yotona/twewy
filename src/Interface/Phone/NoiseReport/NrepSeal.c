#include "Interface/Phone/NoiseReport.h"
#include "common_data.h"
#include <nitro/mi/cpumem.h>

typedef struct {
    /* 0x000 */ BOOL   visible;
    /* 0x004 */ Sprite enemy;
    /* 0x044 */ Sprite drops[4];
    /* 0x144 */ Sprite levelLabel;
    /* 0x184 */ Sprite levelDigits[3];
} NrepSealEntry; // Size: 0x244

typedef struct {
    /* 0x0000 */ NrepSealEntry entries[24];
    /* 0x3660 */ s16           shownPage;
} NrepSeal; // Size: 0x3664

typedef struct {
    /* 0x0 */ const BinIdentifier* binIden;
} NrepSealArgs; // Size: 0x4

static s32 NrepSeal_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

#ifdef REGION_USA
static const BinIdentifier NrepSeal_BinIdentifier = {43, "Apl_Hor/Grp_Seal.bin"};
#else
static const BinIdentifier NrepSeal_BinIdentifier = {42, "Apl_Hor/Grp_Seal.bin"};
#endif

static const TaskHandle Tsk_NrepSeal = {"Tsk_NrepSeal", NrepSeal_RunTask, sizeof(NrepSeal)};

void NrepSeal_CreateTask(const BinIdentifier* binIden) {
    NrepSealArgs args;

    MI_CpuSet(&args, 0, sizeof(NrepSealArgs));
    args.binIden = binIden;
    EasyTask_CreateTask(gNoiseReport->pool, &Tsk_NrepSeal, NULL, 0, NULL, &args);
}

static void NrepSeal_GetSlotPos(s16* x, s16* y, s32 slot) {
    *x = (slot % 8) * 30 + 5;
    *y = (slot / 8) * 44 + 38;
}

static void NrepSeal_LoadPage(NrepSeal* seal) {
    SpriteAnimation anim;
    s16             x;
    s16             y;

    if (seal->shownPage == gNoiseReport->status.page) {
        return;
    }
    for (s32 i = 0; i < 24; i++) {
        seal->entries[i].visible = FALSE;
        if (seal->entries[i].enemy.resourceData != NULL) {
            Sprite_Release(&seal->entries[i].enemy);
        }
    }
    seal->shownPage = gNoiseReport->status.page;
    NoiseReportData_InitAnim(&anim, 2, gNoiseReport->dataSlot, &NrepSeal_BinIdentifier, 1, 2, 3, 4);
    anim.unk_18 = 2;
    for (s32 i = 0; i < 24; i++) {
        seal->entries[i].visible = TRUE;
        if (seal->entries[i].enemy.resourceData == NULL) {
            anim.bits_7_9  = (i < 15) ? 5 : 6;
            anim.packIndex = (s16)(gNoiseReport->status.page * 8 + (s16)i) + 1;
            if (anim.packIndex >= 97) {
                seal->entries[i].visible = FALSE;
            } else {
                _Sprite_Load(&seal->entries[i].enemy, &anim);
                NoiseReportData_ChangeAnimation(&seal->entries[i].enemy, 1, 3, 2);
                NrepSeal_GetSlotPos(&x, &y, i);
                s16 posX                             = x + 14;
                s16 posY                             = y + 14;
                seal->entries[i].enemy.posX          = posX;
                seal->entries[i].enemy.posY          = posY;
                seal->entries[i].enemy.unk_0A.unk_02 = 1;
            }
        }
    }
}

static s32 NrepSeal_Init(NrepSeal* seal, NrepSealArgs* args) {
    SpriteAnimation anim;
    s16             x;
    s16             y;

    NoiseReportData_InitAnim(&anim, 2, gNoiseReport->dataSlot, args->binIden, 4, 5, 6, 10);
    MI_CpuSet(seal, 0, sizeof(NrepSeal));
    seal->shownPage = -1;
    NrepSeal_LoadPage(seal);
    for (s32 i = 0; i < 24; i++) {
        NrepSealEntry* entry = &seal->entries[i];
        u16            posX;
        s16            posY;

        NrepSeal_GetSlotPos(&x, &y, i);

        posY = y + 32;
        posX = x + 24;
        _Sprite_Load(&entry->drops[0], &anim);
        entry->drops[0].posX = posX;
        entry->drops[0].posY = posY;
        NoiseReportData_ChangeAnimation(&entry->drops[0], 12, 6, 5);
        entry->drops[0].unk_0A.unk_02 = 1;

        posY = y + 32;
        posX = x + 17;
        _Sprite_Load(&entry->drops[1], &anim);
        entry->drops[1].posX = posX;
        entry->drops[1].posY = posY;
        NoiseReportData_ChangeAnimation(&entry->drops[1], 12, 6, 5);
        entry->drops[1].unk_0A.unk_02 = 1;

        posY = y + 32;
        posX = x + 10;
        _Sprite_Load(&entry->drops[2], &anim);
        entry->drops[2].posX = posX;
        entry->drops[2].posY = posY;
        NoiseReportData_ChangeAnimation(&entry->drops[2], 12, 6, 5);
        entry->drops[2].unk_0A.unk_02 = 1;

        posY = y + 32;
        posX = x + 3;
        _Sprite_Load(&entry->drops[3], &anim);
        entry->drops[3].posX = posX;
        entry->drops[3].posY = posY;
        NoiseReportData_ChangeAnimation(&entry->drops[3], 12, 6, 5);
        entry->drops[3].unk_0A.unk_02 = 1;

        posY = y + 40;
        posX = x;
        _Sprite_Load(&entry->levelLabel, &anim);
        entry->levelLabel.posX = posX;
        entry->levelLabel.posY = posY;
        NoiseReportData_ChangeAnimation(&entry->levelLabel, 1, 6, 5);
        entry->levelLabel.unk_0A.unk_02 = 1;

        posY = y + 40;
        posX = x + 25;
        _Sprite_Load(&entry->levelDigits[0], &anim);
        entry->levelDigits[0].posX = posX;
        entry->levelDigits[0].posY = posY;
        NoiseReportData_ChangeAnimation(&entry->levelDigits[0], 2, 6, 5);
        entry->levelDigits[0].unk_0A.unk_02 = 1;

        posY = y + 40;
        posX = x + 20;
        _Sprite_Load(&entry->levelDigits[1], &anim);
        entry->levelDigits[1].posX = posX;
        entry->levelDigits[1].posY = posY;
        NoiseReportData_ChangeAnimation(&entry->levelDigits[1], 2, 6, 5);
        entry->levelDigits[1].unk_0A.unk_02 = 1;

        posY = y + 40;
        posX = x + 15;
        _Sprite_Load(&entry->levelDigits[2], &anim);
        entry->levelDigits[2].posX = posX;
        entry->levelDigits[2].posY = posY;
        NoiseReportData_ChangeAnimation(&entry->levelDigits[2], 3, 6, 5);
        entry->levelDigits[2].unk_0A.unk_02 = 1;
    }
    return 1;
}

static s32 NrepSeal_Update(NrepSeal* seal) {
    NrepSealEntry* entry = seal->entries;

    NrepSeal_LoadPage(seal);
    for (s32 i = 0; i < 24; i++) {
        s16         index  = gNoiseReport->status.page * 8 + (s16)i;
        NrepRecord* record = NoiseReportData_GetRecord(index);

        if (NoiseReportData_IsUnreported(index)) {
            entry->visible = FALSE;
        }

        NoiseReportData_SetAnimation(&entry->drops[0], (record->dropFlags & 8) ? 12 : 0);
        NoiseReportData_SetAnimation(&entry->drops[1], (record->dropFlags & 4) ? 12 : 0);
        NoiseReportData_SetAnimation(&entry->drops[2], (record->dropFlags & 2) ? 12 : 0);
        NoiseReportData_SetAnimation(&entry->drops[3], (record->dropFlags & 1) ? 12 : 0);

        if (record->level == 0) {
            NoiseReportData_SetAnimation(&entry->levelLabel, 0);
            NoiseReportData_SetAnimation(&entry->levelDigits[0], 0);
            NoiseReportData_SetAnimation(&entry->levelDigits[1], 0);
            NoiseReportData_SetAnimation(&entry->levelDigits[2], 0);
        } else {
            NoiseReportData_SetAnimation(&entry->levelLabel, 1);
            NoiseReportData_SetDigits(entry->levelDigits, 2, record->level, 3, FALSE);
        }

        Sprite_Update(&entry->enemy);
        Sprite_Update(&entry->drops[0]);
        Sprite_Update(&entry->drops[1]);
        Sprite_Update(&entry->drops[2]);
        Sprite_Update(&entry->drops[3]);
        Sprite_Update(&entry->levelLabel);
        Sprite_Update(&entry->levelDigits[0]);
        Sprite_Update(&entry->levelDigits[1]);
        Sprite_Update(&entry->levelDigits[2]);
        entry++;
    }
    return 1;
}

static s32 NrepSeal_Render(NrepSeal* seal) {
    NrepSealEntry* entry = seal->entries;

    for (s32 i = 0; i < 24; i++) {
        if (entry->visible) {
            data_0206a890.unk_0C = gNoiseReport->status.helpOpen ? 15 : 31;
            data_0206a890.unk_0C &= 31;
            Sprite_RenderFrame(&entry->enemy);
            Sprite_RenderFrame(&entry->drops[0]);
            Sprite_RenderFrame(&entry->drops[1]);
            Sprite_RenderFrame(&entry->drops[2]);
            Sprite_RenderFrame(&entry->drops[3]);
            Sprite_RenderFrame(&entry->levelLabel);
            Sprite_RenderFrame(&entry->levelDigits[0]);
            Sprite_RenderFrame(&entry->levelDigits[1]);
            Sprite_RenderFrame(&entry->levelDigits[2]);
        }
        entry++;
    }
    return 1;
}

static s32 NrepSeal_Destroy(NrepSeal* seal) {
    NrepSealEntry* entry = seal->entries;

    for (s32 i = 0; i < 24; i++) {
        Sprite_Release(&entry->enemy);
        Sprite_Release(&entry->drops[0]);
        Sprite_Release(&entry->drops[1]);
        Sprite_Release(&entry->drops[2]);
        Sprite_Release(&entry->drops[3]);
        Sprite_Release(&entry->levelLabel);
        Sprite_Release(&entry->levelDigits[0]);
        Sprite_Release(&entry->levelDigits[1]);
        Sprite_Release(&entry->levelDigits[2]);
        entry++;
    }
    return 1;
}

static s32 NrepSeal_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    NrepSeal* seal = task->data;

    switch (stage) {
        case 0:
            return NrepSeal_Init(seal, args);
        case 1:
            return NrepSeal_Update(seal);
        case 2:
            return NrepSeal_Render(seal);
        case 3:
            return NrepSeal_Destroy(seal);
        default:
            return 0;
    }
}
