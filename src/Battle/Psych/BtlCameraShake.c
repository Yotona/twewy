#include "Battle/Psych/BtlCameraShake.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSprite.h"
#include "Engine/Math/Random.h"

void BtlCameraShake_Bind(BattleCameraShake* obj, s32 stage, s32 axis) {
    obj->camera         = &gBattle->stages[stage];
    obj->camera->shakeX = 0;
    obj->camera->shakeY = 0;
    obj->camera->shakeZ = 0;
    obj->timer          = -1;
    obj->axis           = axis;
}

void BtlCameraShake_Start(BattleCameraShake* obj, s32 period, s32 offset) {
    obj->period = period;
    obj->timer  = period;
    obj->dir    = 0;
    obj->offset = offset;
}

s32 BtlCameraShake_Update(BattleCameraShake* obj, s32 delta, s32 min, s32 max) {
    s32 hit = 0;
    s32 value;

    if (obj->timer == -1) {
        return 0;
    }
    if (--obj->timer == 0) {
        obj->timer = obj->period;
        obj->dir   = obj->dir == 0 ? 1 : 0;
        if (obj->axis == 0) {
            obj->camera->shakeX = (RNG_Next(3) - 1) << 12;
        } else {
            obj->camera->shakeY = (RNG_Next(3) - 1) << 12;
        }
    }
    obj->offset += delta;
    if (obj->offset > max) {
        obj->offset = max;
        hit         = 1;
    } else if (obj->offset < min) {
        obj->offset = min;
        hit         = 1;
    }
    if (obj->dir) {
        value = -obj->offset;
    } else {
        value = obj->offset;
    }
    if (obj->axis == 0) {
        obj->camera->shakeY = value;
    } else {
        obj->camera->shakeX = value;
    }
    return hit;
}

void BtlCameraShake_Reset(BattleCameraShake* obj) {
    obj->camera->shakeX = 0;
    obj->camera->shakeY = 0;
    obj->camera->shakeZ = 0;
}
