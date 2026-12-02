#include "Battle/Core/BtlCollision.h"

#include "Battle/Core/BtlMgr.h"
#include "FixedPoint.h"

#include <nitro/fx.h>
#include <nitro/math.h>

#define BTLCOLLIDER_FLAG_DISABLED (1 << 0)

typedef enum {
    BTLCOLLISION_LIST_PLAYER = 0,
    BTLCOLLISION_LIST_ENEMY  = 1, // enemies and effects
    BTLCOLLISION_LIST_BOSS   = 2, // large boss hitboxes
    BTLCOLLISION_LIST_COUNT  = 3
} BattleCollisionList;

static BattleList BtlCollision_LayerLists[BTLCOLLISION_LIST_COUNT];

/// The list colliders of a layer are stored in.
static BattleList* BtlCollision_FindList(BattleCollisionLayer layer) {
    switch (layer) {
        case BTLCOLLISION_LAYER_PLAYER:
            return &BtlCollision_LayerLists[BTLCOLLISION_LIST_PLAYER];
        case BTLCOLLISION_LAYER_ENEMY:
        case BTLCOLLISION_LAYER_UNKNOWN2:
        case BTLCOLLISION_LAYER_EFFECT:
            return &BtlCollision_LayerLists[BTLCOLLISION_LIST_ENEMY];
        case BTLCOLLISION_LAYER_UNKNOWN4:
        case BTLCOLLISION_LAYER_UNKNOWN5:
            return &BtlCollision_LayerLists[BTLCOLLISION_LIST_BOSS];
        default:
            return &BtlCollision_LayerLists[BTLCOLLISION_LIST_ENEMY];
    }
}

/// Clears the hit layers of every collider in a list.
static void BtlCollision_ClearHits(BattleList* list) {
    BattleCollider* collider = BtlList_GetHead(list);

    while (collider != NULL) {
        collider->hitLayers = 0;

        collider = BtlList_GetNext(&collider->node);
    }
}

/// Pushes two overlapping colliders apart and records the hit on both.
static void BtlCollision_CollidePair(BattleCollider* a, BattleCollider* b) {
    s32 radii = a->radius + b->radius;
    s32 dx    = a->x - b->x;
    s32 dy    = a->y - b->y;

    if (ABS(dx) < radii && ABS(dy) < radii) {
        s32 distance = FX_Sqrt(FX_Mul(dx, dx) + FX_Mul(dy, dy));
        s32 overlap  = radii - distance;

        if (overlap > 0) {
            s32 dz = a->z - b->z;

            if (dz < a->height && -dz < b->height) {
                a->hitLayers |= 1 << b->layer;
                b->hitLayers |= 1 << a->layer;

                s32 angle = FX_Atan2Idx(dy, dx);
                a->pushX = a->pushY = 0;
                BtlMgr_MoveByAngle(&a->pushX, &a->pushY, angle, overlap);
                b->pushX = -a->pushX;
                b->pushY = -a->pushY;
            }
        }
    }
}

void BtlCollision_Add(BattleCollider* collider, BattleCollisionLayer layer, s32 radius, s32 height) {
    collider->radius    = I2F(radius);
    collider->height    = I2F(height);
    collider->layer     = layer;
    collider->hitLayers = 0;
    collider->pushX     = 0;
    collider->pushY     = 0;
    BtlList_Append(BtlCollision_FindList(collider->layer), &collider->node, collider);
}

void BtlCollision_Remove(BattleCollider* collider) {
    BtlList_Remove(BtlCollision_FindList(collider->layer), &collider->node);
}

void BtlCollision_SetDisabled(BattleCollider* collider, BOOL disabled) {
    if (disabled) {
        collider->flags |= BTLCOLLIDER_FLAG_DISABLED;
    } else {
        collider->flags &= ~BTLCOLLIDER_FLAG_DISABLED;
    }
}

void BtlCollision_SetPosition(BattleCollider* collider, s32 x, s32 y, s32 z) {
    collider->x = x;
    collider->y = y << 1;
    collider->z = z;
}

void BtlCollision_ApplyPush(BattleCollider* collider, s32* x, s32* y, s32* z) {
    if ((collider->flags & BTLCOLLIDER_FLAG_DISABLED) == 0) {
        *x += collider->pushX >> 1;
        *y += collider->pushY >> 1;
    }
}

BattleList* BtlCollision_GetLayerList(BattleCollisionLayer layer) {
    return BtlCollision_FindList(layer);
}

void BtlCollision_CollideAll(BattleList* listA, BattleList* listB) {
    BattleCollider* a = BtlList_GetHead(listA);

    while (a != NULL) {
        BattleCollider* b = BtlList_GetTail(listB);

        while (b != NULL) {
            if (a == b) {
                break;
            }
            BtlCollision_CollidePair(a, b);
            b = BtlList_GetPrev(&b->node);
        }
        a = BtlList_GetNext(&a->node);
    }
}

/// Collides every enabled collider in listA with every enabled one in listB, each pair once.
static void BtlCollision_CollideEnabled(BattleList* listA, BattleList* listB) {
    BattleCollider* a = BtlList_GetHead(listA);

    while (a != NULL) {
        if (a->flags & BTLCOLLIDER_FLAG_DISABLED) {
            a = BtlList_GetNext(&a->node);
        } else {
            BattleCollider* b = BtlList_GetTail(listB);

            while (b != NULL) {
                if (a == b) {
                    break;
                }
                if (b->flags & BTLCOLLIDER_FLAG_DISABLED) {
                    b = BtlList_GetPrev(&b->node);
                } else {
                    BtlCollision_CollidePair(a, b);
                    b = BtlList_GetPrev(&b->node);
                }
            }
            a = BtlList_GetNext(&a->node);
        }
    }
}

void BtlCollision_Init(void) {
    for (s32 i = 0; i < BTLCOLLISION_LIST_COUNT; i++) {
        BtlList_Init(&BtlCollision_LayerLists[i]);
    }
}

void BtlCollision_Update(void) {
    for (s32 i = 0; i < BTLCOLLISION_LIST_COUNT; i++) {
        BtlCollision_ClearHits(&BtlCollision_LayerLists[i]);
    }

    BtlCollision_CollideEnabled(&BtlCollision_LayerLists[BTLCOLLISION_LIST_PLAYER],
                                &BtlCollision_LayerLists[BTLCOLLISION_LIST_PLAYER]);

    BtlCollision_CollideEnabled(&BtlCollision_LayerLists[BTLCOLLISION_LIST_PLAYER],
                                &BtlCollision_LayerLists[BTLCOLLISION_LIST_ENEMY]);

    BtlCollision_CollideAll(&BtlCollision_LayerLists[BTLCOLLISION_LIST_PLAYER],
                            &BtlCollision_LayerLists[BTLCOLLISION_LIST_BOSS]);

    BtlCollision_CollideEnabled(&BtlCollision_LayerLists[BTLCOLLISION_LIST_ENEMY],
                                &BtlCollision_LayerLists[BTLCOLLISION_LIST_ENEMY]);
}
