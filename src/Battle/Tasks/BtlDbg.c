#include "Battle/BattleRegion.h"

#include "Battle/Core/BtlDebug.h"
#include "Battle/Core/BtlList.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Tasks/BtlDbg.h"
#include "Engine/Core/OamMgr.h"
#include "Engine/EasyTask.h"
#include "FixedPoint.h"
#include <nitro/fx.h>
#include <nitro/g3.h>
#include <nitro/gx/gx_geometry.h>
#include <nitro/math.h>
#include <nitro/mi/cpumem.h>
#include <nitro/reg.h>

typedef struct BtlDbgRect {
    /* 0x00 */ s32            x;
    /* 0x04 */ s32            y;
    /* 0x08 */ s16            width;
    /* 0x0A */ s16            height;
    /* 0x0C */ s16            life; // frames left
    /* 0x0E */ u16            kind;
    /* 0x10 */ BattleListNode node;
} BtlDbgRect; // Size: 0x1C

typedef struct BtlDbg {
    /* 0x000 */ BtlDbgRect rects[64];
    /* 0x700 */ BattleList free;
    /* 0x708 */ BattleList shown;
} BtlDbg; // Size: 0x710

static s32 BtlDbg_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

static const TaskHandle Tsk_BtlDbg = {"Tsk_BtlDbg", BtlDbg_RunTask, sizeof(BtlDbg)};

static s32 BtlDbg_TaskId;

static void BtlDbg_DrawQuad(s32 kind, s32 x, s32 y, s32 width, s32 height) {
    OamAffineParam* affine = data_02059ad4;
    TexCoordQuad*   texCoord;
    VtxXY*          vertices;

    vertices = data_02059ab0;
    texCoord = data_02059b14;

    switch (kind) {
        case BTLDBG_KIND_ATTACK:
            G3_Color(GX_RGB(31, 0, 0));
            break;
        case BTLDBG_KIND_SCREEN:
            G3_Color(GX_RGB(31, 15, 15));
            break;
        case BTLDBG_KIND_HITBOX:
            G3_Color(GX_RGB(0, 0, 31));
            break;
        case BTLDBG_KIND_FOOTPRINT:
        default:
            G3_Color(GX_RGB(31, 31, 31));
            break;
    }
    G3_PushMtx();
    G3_Translate(x + (I2F(width) >> 1), y + (I2F(height) >> 1), I2F(1000));

    func_020370cc(SIN2(FX_SinCosTable_, affine->rotation), COS2(FX_SinCosTable_, affine->rotation));
    G3_Scale(width * affine->scaleX, height * affine->scaleY, FX32_ONE);
    REG_GFX_FIFO_TEXTURE_PARAM = 0x20000000;
    G3_TexPlttBase(0, GX_TEXFMT_NONE);
    REG_GFX_FIFO_POLYGON_ATTR = 0xC0;
    G3_Begin(GX_BEGIN_QUADS);
    GX_TexCoord(texCoord->vtx[0].s * width, texCoord->vtx[0].t * height);
    GX_Vtx16(vertices[0].x, vertices[0].y, 0x8000);
    GX_TexCoord(texCoord->vtx[1].s * width, texCoord->vtx[1].t * height);
    GX_Vtx16(vertices[1].x, vertices[1].y, 0x8000);
    GX_TexCoord(texCoord->vtx[2].s * width, texCoord->vtx[2].t * height);
    GX_Vtx16(vertices[2].x, vertices[2].y, 0x8000);
    GX_TexCoord(texCoord->vtx[3].s * width, texCoord->vtx[3].t * height);
    GX_Vtx16(vertices[3].x, vertices[3].y, 0x8000);
    G3_End();
    G3_PopMtx(1);
    G3_Color(GX_RGB(31, 31, 31));
}

static void BtlDbg_DrawRect(BtlDbgRect* rect) {
    s32 x;
    s32 y;

    if (rect->kind == BTLDBG_KIND_SCREEN) {
        x = rect->x;
        y = rect->y;
    } else {
        x = I2F(BtlStage_ToScreenX(DISPLAY_MAIN, rect->x));
        y = I2F(BtlStage_ToScreenY(DISPLAY_MAIN, rect->y, 0));
    }
    BtlDbg_DrawQuad(rect->kind, x, y, rect->width, rect->height);
}

/// Moves a rectangle from the free list to the shown list.
static void BtlDbg_AddRect(BtlDbg* dbg, u16 kind, u16 life, s32 x, s32 y, s16 width, s16 height) {
    BtlDbgRect* rect = BtlList_GetHead(&dbg->free);

    if (rect) {
        rect->kind   = kind;
        rect->life   = life;
        rect->x      = x;
        rect->y      = y;
        rect->width  = width;
        rect->height = height;
        BtlList_Remove(&dbg->free, &rect->node);
        BtlList_Append(&dbg->shown, &rect->node, rect);
    }
}

static void BtlDbg_FreeRect(BtlDbg* dbg, BtlDbgRect* rect) {
    if (rect) {
        BtlList_Remove(&dbg->shown, &rect->node);
        BtlList_Append(&dbg->free, &rect->node, rect);
    }
}

static s32 BtlDbg_Init(TaskPool* pool, Task* task, void* args) {
    BtlDbg* dbg = task->data;

    MI_CpuSet(dbg, 0, sizeof(*dbg));
    BtlList_Init(&dbg->free);
    BtlList_Init(&dbg->shown);
    for (s32 i = 0; i < 64; i++) {
        BtlList_Append(&dbg->free, &dbg->rects[i].node, &dbg->rects[i]);
    }
    return 1;
}

static s32 BtlDbg_Update(TaskPool* pool, Task* task, void* args) {
    return 1;
}

static s32 BtlDbg_Render(TaskPool* pool, Task* task, void* args) {
    BtlDbg* dbg = task->data;

    BtlDbgRect* rect = BtlList_GetHead(&dbg->shown);
    while (rect) {
        BtlDbg_DrawRect(rect);
        if (rect->life == 0) {
            BtlDbgRect* next = BtlList_GetNext(&rect->node);
            BtlDbg_FreeRect(dbg, rect);
            rect = next;
        } else {
            rect->life--;
            rect = BtlList_GetNext(&rect->node);
        }
    }
    return 1;
}

static s32 BtlDbg_Release(TaskPool* pool, Task* task, void* args) {
    return 1;
}

static s32 BtlDbg_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    TaskStages stages = {
        .initialize = BtlDbg_Init,
        .update     = BtlDbg_Update,
        .render     = BtlDbg_Render,
        .cleanup    = BtlDbg_Release,
    };
    return stages.iter[stage](pool, task, args);
}

void BtlDbg_CreateTask(void) {
    BtlDbg_TaskId = EasyTask_CreateTask(&gBattle->commonPool, &Tsk_BtlDbg, NULL, 0, NULL, NULL);
}

void BtlDbg_PostRect(u16 kind, u16 life, s32 x, s32 y, s16 width, s16 height) {
    BtlDbg* dbg = EasyTask_GetTaskData(&gBattle->commonPool, BtlDbg_TaskId);

    if (BtlDebug_GetSetting(BTL_DEBUG_SETTING_DISP_AREA) != BTL_DEBUG_DISP_AREA_OFF) {
        BtlDbg_AddRect(dbg, kind, life, x, y, width, height);
    }
}
