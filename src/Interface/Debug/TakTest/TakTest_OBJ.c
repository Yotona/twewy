#include "Engine/EasyTask.h"
#include "SpriteMgr.h"

typedef struct {
    /* 0x00 */ Sprite sprite;
} TakTest_OBJ; // Size: 0x40

typedef struct {
    /* 0x0*/ s32 dataType;
} TakTest_OBJ_Args;

SpriteFrameInfo* TakTest_OBJ_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode);
s32              TakTest_OBJ_RunTask(TaskPool* pool, Task* task, void* args, s32 stage);

#ifdef REGION_USA
    #define TAKTEST_OVL_SELF 43
#else
    #define TAKTEST_OVL_SELF 42
#endif

static char TakTest_OBJ_GrpPath[] = "Apl_Kit/GRP_FldDownScreen.bin";

static const BinIdentifier TakTest_OBJ_BinIdentifiers[2] = {
    {TAKTEST_OVL_SELF, TakTest_OBJ_GrpPath},
    {TAKTEST_OVL_SELF, TakTest_OBJ_GrpPath},
};

static const SpriteAnimation TakTest_OBJ_Anim = {
    .bits_0_1          = 0,
    .dataType          = 0,
    .bit_6             = 0,
    .bits_7_9          = 5,
    .bits_10_11        = 0,
    .bits_12_13        = 1,
    .bits_14_15        = 0,
    .unk_02            = 0,
    .pos               = {0xC0, 0},
    .frameInfoCallback = TakTest_OBJ_GetFrameInfo,
    .callbackArg       = 0,
    .owner             = NULL,
    .binIden           = &TakTest_OBJ_BinIdentifiers[1],
    .unk_18            = 2,
    .packIndex         = 1,
    .unk_1C            = 1,
    .unk_1E            = 0,
    .unk_20            = 4,
    .unk_22            = 1,
    .unk_24            = 0,
    .unk_26            = 2,
    .unk_28            = 3,
    .animIndex         = 1,
};

const TaskHandle Tsk_TakTest_OBJ = {"Tsk_TakTest_OBJ", TakTest_OBJ_RunTask, sizeof(TakTest_OBJ)};

SpriteFrameInfo* TakTest_OBJ_GetFrameInfo(Sprite* sprite, s32 arg, s32 mode) {
    Sprite_FrameInfoCallback(sprite, mode);
}

void TakTest_OBJ_Load(TakTest_OBJ* obj, TakTest_OBJ_Args* args) {
    SpriteAnimation anim = TakTest_OBJ_Anim;
    anim.dataType        = args->dataType;
    _Sprite_Load(&obj->sprite, &anim);
}

s32 TakTest_OBJ_Init(TaskPool* pool, Task* task, void* args) {
    TakTest_OBJ*      obj     = task->data;
    TakTest_OBJ_Args* objArgs = args;

    TakTest_OBJ_Load(obj, objArgs);
    return 1;
}

s32 TakTest_OBJ_Update(TaskPool* pool, Task* task, void* args) {
    TakTest_OBJ* obj = task->data;

    Sprite_Update(&obj->sprite);
    return 1;
}

s32 TakTest_OBJ_Render(TaskPool* pool, Task* task, void* args) {
    TakTest_OBJ* obj = task->data;

    Sprite_RenderFrame(&obj->sprite);
    return 1;
}

s32 TakTest_OBJ_Destroy(TaskPool* pool, Task* task, void* args) {
    TakTest_OBJ* obj = task->data;

    Sprite_Release(&obj->sprite);
    return 1;
}

s32 TakTest_OBJ_RunTask(TaskPool* pool, Task* task, void* args, s32 stage) {
    const TaskStages stages = {
        .initialize = TakTest_OBJ_Init,
        .update     = TakTest_OBJ_Update,
        .render     = TakTest_OBJ_Render,
        .cleanup    = TakTest_OBJ_Destroy,
    };
    return stages.iter[stage](pool, task, args);
}

s32 TakTest_OBJ_CreateTask(TaskPool* pool, s32 arg1) {
    s32 sp8 = arg1;
    EasyTask_CreateTask(pool, &Tsk_TakTest_OBJ, NULL, 0, NULL, &sp8);
}
