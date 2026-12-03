#include "Battle/Psych/BtlPsyTrail.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlObsMgr.h"
#include "Battle/Core/BtlSe.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Core/BtlTouch.h"
#include "Battle/Psych/BtlPsyAnim.h"
#include "Battle/Psych/BtlPsyUtil.h"
#include "Engine/Sound/SndMgr.h"
#include "Engine/Sound/SndMgrSeIdx.h"
#include <nitro/fx.h>

void BtlPsyTrail_Init(BattlePsychTrail* effect) {
    effect->state = 0;
    effect->count = 0;
    effect->scale = 0x1F000;
    BtlPsyAnim_Load(&effect->spriteA, 2, 1, 181, 1);
    BtlSprite_SetSortKey(&effect->spriteA, 999);
    BtlPsyAnim_Load(&effect->spriteB, 2, 1, 182, 0);
    BtlSprite_SetSortKey(&effect->spriteB, 1000);
}

// Nonmatching: duplicated position loads are scheduled differently.
s32 BtlPsyTrail_Update(BattlePsychTrail* effect) {
    s32 count;

    BtlSprite_Update(&effect->spriteA);
    BtlSprite_Update(&effect->spriteB);
    switch (effect->state) {
        case 0:
            effect->points[effect->count][0] = gBattle->touchWork.x;
            effect->points[effect->count][1] = gBattle->touchWork.y;
            effect->count++;
            if (BtlTouch_IsGesture(BTL_TOUCH_GESTURE_DRAG) == 0) {
                effect->state = 3;
                return 1;
            }
            count = effect->count;
            if (count > 2) {
                if (BtlPsyUtil_GetDistancePx(effect->points[count - 1][0], effect->points[count - 1][1], gBattle->touchWork.x,
                                             gBattle->touchWork.y) > 0x6000)
                {
                    if (effect->count < 120) {
                        s16 x = effect->points[count - 1][0];
                        s16 y = effect->points[count - 1][1];

                        effect->points[count - 1][0]     = x + (gBattle->touchWork.x - x) / 2;
                        effect->points[count - 1][1]     = y + (gBattle->touchWork.y - y) / 2;
                        effect->points[effect->count][0] = gBattle->touchWork.x;
                        effect->points[effect->count][1] = gBattle->touchWork.y;
                        effect->count++;
                    }
                }
                if (BtlPsyTrail_IsValidStroke(effect)) {
                    BtlSe_PlayPanned(SEIDX_SE_PSY_FIREBALL01_02, effect->pivotX);
                    effect->state = 1;
                    return 1;
                }
                if (effect->count >= 120) {
                    effect->state = 3;
                    return 1;
                }
            }
            if (SndMgr_IsSEPlaying(SEIDX_SE_PSY_FIREBALL01_01) == 0) {
                BtlSe_PlayPanned(SEIDX_SE_PSY_FIREBALL01_01, gBattle->touchWork.x);
            }
            return 1;
        case 1:
            effect->scale -= 0x1800;
            if (effect->scale < 0x1000) {
                effect->state = 2;
            }
            return 1;
        case 2:
            return 0;
        case 3:
            return 2;
    }
    return 1;
}

// Nonmatching: register allocation in the render loop differs.
void BtlPsyTrail_Render(BattlePsychTrail* effect) {
    s32 i;

    for (i = 0; i < effect->count; i++) {
        BtlSprite_SetPosition(&effect->spriteA, effect->points[i][0], effect->points[i][1]);
        BtlSprite_SetSortKey(&effect->spriteA, 0x3B6000);
        if (effect->scale >= 0x1000) {
            if (effect->scale < 0x1F000) {
                BtlSprite_RenderTranslucent(&effect->spriteA, effect->scale >> 12);
            } else {
                BtlSprite_Render(&effect->spriteA);
            }
        }
    }
    if (effect->state) {
        return;
    }
    BtlSprite_SetPosition(&effect->spriteB, gBattle->touchWork.x, gBattle->touchWork.y);
    BtlSprite_SetSortKey(&effect->spriteB, 0x3B7000);
    BtlSprite_Render(&effect->spriteB);
}

void BtlPsyTrail_Release(BattlePsychTrail* effect) {
    BtlSprite_Release(&effect->spriteA);
    BtlSprite_Release(&effect->spriteB);
}

// Nonmatching: register allocation differs.
s32 BtlPsyTrail_IsValidStroke(BattlePsychTrail* effect) {
    s16(*points)[2] = effect->points;
    s32 last        = effect->count - 1;
    s32 mid         = last / 2;
    s32 midX;
    s32 midY;
    s32 min = 0x3E8000;
    s32 max = 0;
    s32 dist;
    s32 i;

    if (BtlPsyUtil_GetDistancePx(points[0][0], points[0][1], points[last][0], points[last][1]) > 0x10000) {
        return 0;
    }
    dist = BtlPsyUtil_GetDistancePx(points[0][0], points[0][1], points[mid][0], points[mid][1]);
    if (dist < 0x30000 || dist > 0x100000) {
        return 0;
    }
    midX = points[0][0] + (points[mid][0] - points[0][0]) / 2;
    midY = points[0][1] + (points[mid][1] - points[0][1]) / 2;
    for (i = 0; i < last; i++) {
        dist = BtlPsyUtil_GetDistancePx(midX, midY, points[i][0], points[i][1]);
        if (min > dist) {
            min = dist;
        }
        if (max < dist) {
            max = dist;
        }
    }
    if (max - min > 0x30000) {
        return 0;
    }
    effect->pivotX = midX;
    effect->pivotY = midY;
    return 1;
}
