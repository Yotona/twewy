#include "Battle/Enemy/BtlEnmMgr.h"
#include "Interface/Phone/NoiseReport.h"
#include <nitro/mi/cpumem.h>

typedef struct {
    /* 0x000 */ Sprite hp[5];
    /* 0x140 */ Sprite power[4];
    /* 0x240 */ Sprite variant1Resist[3]; // 200 minus the damage percentage taken from variant 1 attacks
    /* 0x300 */ Sprite variant1PercentSign;
    /* 0x340 */ Sprite variant2Resist[3]; // same for variant 2 attacks
    /* 0x400 */ Sprite variant2PercentSign;
    /* 0x440 */ Sprite pp[3];
    /* 0x500 */ Sprite exp[5];
    /* 0x640 */ Sprite drops[4];
} NrepPreviewStats; // Size: 0x740

typedef struct {
    /* 0x000 */ BOOL             known;
    /* 0x004 */ Sprite           enemy;
    /* 0x044 */ Sprite           enemyExtra;
    /* 0x084 */ NrepPreviewStats stats;
    /* 0x7C4 */ s16              shownIndex;
} NrepPreview; // Size: 0x7C8

typedef struct {
    /* 0x0 */ const BinIdentifier* binIden;
} NrepPreviewArgs; // Size: 0x4

static s32 NrepPreview_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

// Noise with a second sprite layered over the preview, terminated by 96
static const s16 NrepPreview_LayeredNoise[3] = {21, 95, 96};

#ifdef REGION_USA
static const BinIdentifier NrepPreview_BinIdentifier = {43, "Apl_Hor/Grp_Preview.bin"};
#else
static const BinIdentifier NrepPreview_BinIdentifier = {42, "Apl_Hor/Grp_Preview.bin"};
#endif

void NrepPreview_CreateTask(const BinIdentifier* binIden) {
    static const TaskHandle Tsk_NrepPreview = {"Tsk_NrepPreview", NrepPreview_RunTask, sizeof(NrepPreview)};
    NrepPreviewArgs         args;

    MI_CpuSet(&args, 0, sizeof(NrepPreviewArgs));
    args.binIden = binIden;
    EasyTask_CreateTask(gNoiseReport->pool, &Tsk_NrepPreview, NULL, 0, NULL, &args);
}

static void NrepPreview_LoadStats(NrepPreview* preview, NrepPreviewStats* stats, NrepPreviewArgs* args) {
    SpriteAnimation anim;

    NoiseReportData_InitAnim(&anim, 1, gNoiseReport->dataSlot, args->binIden, 1, 2, 3, 4);
    for (s32 i = 4; i >= 0; i--) {
        Sprite* sprite = &stats->hp[i];
        _Sprite_Load(sprite, &anim);
        stats->hp[i].posX = (4 - i) * 5 + 21;
        stats->hp[i].posY = 21;
        NoiseReportData_SetAnimation(sprite, 13);
        sprite->unk_0A.unk_10 = 2;
    }
    for (s32 i = 3; i >= 0; i--) {
        Sprite* sprite = &stats->power[i];
        _Sprite_Load(sprite, &anim);
        stats->power[i].posX = (3 - i) * 5 + 70;
        stats->power[i].posY = 21;
        NoiseReportData_SetAnimation(sprite, 13);
        sprite->unk_0A.unk_10 = 2;
    }
    for (s32 i = 2; i >= 0; i--) {
        Sprite* sprite = &stats->variant1Resist[i];
        _Sprite_Load(sprite, &anim);
        stats->variant1Resist[i].posX = (2 - i) * 5 + 108;
        stats->variant1Resist[i].posY = 21;
        NoiseReportData_SetAnimation(sprite, 13);
        sprite->unk_0A.unk_10 = 2;
    }
    _Sprite_Load(&stats->variant1PercentSign, &anim);
    stats->variant1PercentSign.posX = 123;
    stats->variant1PercentSign.posY = 21;
    NoiseReportData_SetAnimation(&stats->variant1PercentSign, 23);
    stats->variant1PercentSign.unk_0A.unk_10 = 2;
    for (s32 i = 2; i >= 0; i--) {
        Sprite* sprite = &stats->variant2Resist[i];
        _Sprite_Load(sprite, &anim);
        stats->variant2Resist[i].posX = (2 - i) * 5 + 147;
        stats->variant2Resist[i].posY = 21;
        NoiseReportData_SetAnimation(sprite, 13);
        sprite->unk_0A.unk_10 = 2;
    }
    _Sprite_Load(&stats->variant2PercentSign, &anim);
    stats->variant2PercentSign.posX = 162;
    stats->variant2PercentSign.posY = 21;
    NoiseReportData_SetAnimation(&stats->variant2PercentSign, 23);
    stats->variant2PercentSign.unk_0A.unk_10 = 2;
    for (s32 i = 2; i >= 0; i--) {
        Sprite* sprite = &stats->pp[i];
        _Sprite_Load(sprite, &anim);
        stats->pp[i].posX = (2 - i) * 5 + 186;
        stats->pp[i].posY = 21;
        NoiseReportData_SetAnimation(sprite, 13);
        sprite->unk_0A.unk_10 = 2;
    }
    for (s32 i = 4; i >= 0; i--) {
        Sprite* sprite = &stats->exp[i];
        _Sprite_Load(sprite, &anim);
        stats->exp[i].posX = (4 - i) * 5 + 225;
        stats->exp[i].posY = 21;
        NoiseReportData_SetAnimation(sprite, 13);
        sprite->unk_0A.unk_10 = 2;
    }
    _Sprite_Load(&stats->drops[3], &anim);
    stats->drops[3].posX = 63;
    stats->drops[3].posY = 60;
    NoiseReportData_SetAnimation(&stats->drops[3], 24);
    stats->drops[3].unk_0A.unk_10 = 2;
    _Sprite_Load(&stats->drops[2], &anim);
    stats->drops[2].posX = 63;
    stats->drops[2].posY = 86;
    NoiseReportData_SetAnimation(&stats->drops[2], 24);
    stats->drops[2].unk_0A.unk_10 = 2;
    _Sprite_Load(&stats->drops[1], &anim);
    stats->drops[1].posX = 63;
    stats->drops[1].posY = 112;
    NoiseReportData_SetAnimation(&stats->drops[1], 24);
    stats->drops[1].unk_0A.unk_10 = 2;
    _Sprite_Load(&stats->drops[0], &anim);
    stats->drops[0].posX = 63;
    stats->drops[0].posY = 138;
    NoiseReportData_SetAnimation(&stats->drops[0], 24);
    stats->drops[0].unk_0A.unk_10 = 2;
}

static void NrepPreview_UpdateStats(NrepPreview* preview) {
    s32     count  = 29;
    Sprite* sprite = preview->stats.hp;
    s16     index  = gNoiseReport->status.selected;

    if (index >= 96 || preview->known == FALSE) {
        NoiseReportData_SetDigits(&preview->stats.hp[0], 13, 0, 5, FALSE);
        NoiseReportData_SetDigits(&preview->stats.power[0], 13, 0, 4, FALSE);
        NoiseReportData_SetDigits(&preview->stats.variant1Resist[0], 13, 0, 3, FALSE);
        NoiseReportData_SetDigits(&preview->stats.variant2Resist[0], 13, 0, 3, FALSE);
        NoiseReportData_SetDigits(&preview->stats.pp[0], 13, 0, 3, FALSE);
        NoiseReportData_SetDigits(&preview->stats.exp[0], 13, 0, 5, FALSE);
        NoiseReportData_SetAnimation(&preview->stats.drops[0], 0);
        NoiseReportData_SetAnimation(&preview->stats.drops[1], 0);
        NoiseReportData_SetAnimation(&preview->stats.drops[2], 0);
        NoiseReportData_SetAnimation(&preview->stats.drops[3], 0);
    } else {
        NrepRecord*                     record = NoiseReportData_GetRecord(index);
        const struct BattleEnemyParams* params = NoiseReport_GetEnemyParams(index);

        s16 variant1Resist;
        s16 variant2Resist;
        s16 variant1Damage = params->unk_10;
        s16 variant2Damage = params->unk_12;
        s32 value          = 200 - variant1Damage;
        if (value > 200) {
            value = 200;
        } else if (value < 0) {
            value = 0;
        }
        variant1Resist = value;
        value          = 200 - variant2Damage;
        if (value > 200) {
            value = 200;
        } else if (value < 0) {
            value = 0;
        }
        variant2Resist = value;

        NoiseReportData_SetDigits(&preview->stats.hp[0], 13, params->maxHp, 5, FALSE);
        NoiseReportData_SetDigits(&preview->stats.power[0], 13, params->powerPercent, 4, FALSE);
        NoiseReportData_SetDigits(&preview->stats.variant1Resist[0], 13, variant1Resist, 3, FALSE);
        NoiseReportData_SetDigits(&preview->stats.variant2Resist[0], 13, variant2Resist, 3, FALSE);
        NoiseReportData_SetDigits(&preview->stats.pp[0], 13, params->pp, 3, FALSE);
        NoiseReportData_SetDigits(&preview->stats.exp[0], 13, params->exp, 5, FALSE);

        NoiseReportData_SetAnimation(&preview->stats.drops[0], (record->dropFlags & 8) ? 24 : 0);
        NoiseReportData_SetAnimation(&preview->stats.drops[1], (record->dropFlags & 4) ? 24 : 0);
        NoiseReportData_SetAnimation(&preview->stats.drops[2], (record->dropFlags & 2) ? 24 : 0);
        NoiseReportData_SetAnimation(&preview->stats.drops[3], (record->dropFlags & 1) ? 24 : 0);
    }

    do {
        Sprite_Update(sprite);
        count--;
        sprite++;
    } while (count > 0);
}

static void NrepPreview_RenderStats(NrepPreview* preview) {
    s32     count  = 29;
    Sprite* sprite = preview->stats.hp;

    do {
        Sprite_RenderFrame(sprite);
        count--;
        sprite++;
    } while (count > 0);
}

static void NrepPreview_ReleaseStats(NrepPreview* preview) {
    s32     count  = 29;
    Sprite* sprite = preview->stats.hp;

    do {
        Sprite_Release(sprite);
        count--;
        sprite++;
    } while (count > 0);
}

static BOOL NrepPreview_HasExtraLayer(NrepPreview* preview) {
    s16 index = gNoiseReport->status.selected;
    s32 i     = 0;

    while (TRUE) {
        if (NrepPreview_LayeredNoise[i] == 96) {
            return FALSE;
        }
        if (NrepPreview_LayeredNoise[i] == index) {
            return TRUE;
        }
        i++;
    }
}

static void NrepPreview_LoadEnemy(NrepPreview* preview) {
    SpriteAnimation anim;

    if (preview->shownIndex == gNoiseReport->status.selected) {
        return;
    }

    preview->shownIndex = gNoiseReport->status.selected;
    if (preview->enemy.resourceData != NULL) {
        Sprite_Release(&preview->enemy);
    }
    if (preview->enemyExtra.resourceData != NULL) {
        Sprite_Release(&preview->enemyExtra);
    }
    NoiseReportData_InitAnim(&anim, 1, gNoiseReport->dataSlot, &NrepPreview_BinIdentifier, 1, 2, 3, 4);
    anim.unk_18    = 2;
    anim.unk_22    = 2;
    anim.packIndex = gNoiseReport->status.selected + 1;
    if (anim.packIndex < 97) {
        _Sprite_Load(&preview->enemy, &anim);
        NoiseReportData_SetAnimation(&preview->enemy, 1);
        preview->enemy.posX          = 190;
        preview->enemy.posY          = 88;
        preview->enemy.unk_0A.unk_10 = 2;
        if (NrepPreview_HasExtraLayer(preview)) {
            _Sprite_Load(&preview->enemyExtra, &anim);
            NoiseReportData_SetAnimation(&preview->enemyExtra, 2);
            preview->enemyExtra.posX          = 190;
            preview->enemyExtra.posY          = 88;
            preview->enemyExtra.unk_0A.unk_10 = 2;
        }
    }
}

static s32 NrepPreview_Init(NrepPreview* preview, NrepPreviewArgs* args) {
    MI_CpuSet(preview, 0, sizeof(NrepPreview));
    preview->shownIndex = -1;
    NrepPreview_LoadStats(preview, &preview->stats, args);
    NrepPreview_LoadEnemy(preview);
    return 1;
}

static s32 NrepPreview_Update(NrepPreview* preview) {
    s16 index = gNoiseReport->status.selected;

    NoiseReportData_GetRecord(index);
    preview->known = NoiseReportData_IsUnreported(index) == FALSE;
    NrepPreview_LoadEnemy(preview);
    NrepPreview_UpdateStats(preview);
    if (preview->known) {
        if (preview->enemy.resourceData != NULL) {
            Sprite_Update(&preview->enemy);
        }
        if (preview->enemyExtra.resourceData != NULL) {
            Sprite_Update(&preview->enemyExtra);
        }
    }
    return 1;
}

static s32 NrepPreview_Render(NrepPreview* preview) {
    NrepPreview_RenderStats(preview);
    if (preview->known) {
        if (preview->enemy.resourceData != NULL) {
            Sprite_RenderFrame(&preview->enemy);
        }
        if (preview->enemyExtra.resourceData != NULL) {
            Sprite_RenderFrame(&preview->enemyExtra);
        }
    }
    return 1;
}

static s32 NrepPreview_Destroy(NrepPreview* preview) {
    NrepPreview_ReleaseStats(preview);
    if (preview->enemy.resourceData != NULL) {
        Sprite_Release(&preview->enemy);
    }
    if (preview->enemyExtra.resourceData != NULL) {
        Sprite_Release(&preview->enemyExtra);
    }
    return 1;
}

static s32 NrepPreview_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    NrepPreview* preview = task->data;

    switch (stage) {
        case 0:
            return NrepPreview_Init(preview, args);
        case 1:
            return NrepPreview_Update(preview);
        case 2:
            return NrepPreview_Render(preview);
        case 3:
            return NrepPreview_Destroy(preview);
        default:
            return 0;
    }
}
