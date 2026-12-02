#include "Battle/Enemy/BtlEnmAnim.h"
#include "Battle/Core/BtlActor.h"
#include "Battle/Core/BtlAttackInfo.h"
#include "Battle/Core/BtlBgScript.h"
#include "Battle/Core/BtlSprite.h"
#include "Battle/Enemy/BtlEnmAi.h"
#include "Battle/Enemy/BtlEnmMgr.h"
#include "Engine/Core/DMA.h"
#include "Engine/File/BinMgr.h"
#include "Engine/File/DatMgr.h"
#include "Engine/Math/Random.h"
#include "Engine/Resources/BgResMgr.h"
#include "Engine/Resources/PaletteMgr.h"
#include "Engine/Resources/ScreenMapper.h"
#include "SpriteMgr.h"

/// Loads animation `animIndex` of `cmd->table` from file `cmd->iden[index]` into `owner`'s sprite and
/// gives it a new palette. Returns 0 when the animation could not be loaded.
static s32 BtlEnmAnim_SeqLoad(s32 engine, BattleEnemyActor* owner, const BattleSpriteDesc* cmd, u16 index, u16 animIndex,
                              void* paletteSrc, u16 palIdx, u16 flip) {
    Sprite* sprite = &owner->sprite.sprite;
    s32 result = BtlSprite_LoadFromTable(engine, &owner->sprite, &cmd->iden[index], cmd->table, animIndex, 0, cmd->charTiles);

    if (result == 0) {
        return 0;
    }
    Sprite_ChangePalette(sprite, engine, paletteSrc, 5, palIdx);
    sprite->animationMode = (flip == 0) ? ANIM_MODE_LOOPED : ANIM_MODE_ONCE;
    BtlEnmAi_AddToSubList(owner);
    return result;
}

/// Releases the current animation of `owner`'s sprite and loads animation `animIndex` of `cmd->table`
/// from file `cmd->iden[index]`, keeping the palette the sprite had before the switch.
// Nonmatching: register allocation differs.
static s32 BtlEnmAnim_SeqSwitch(BattleEnemyActor* owner, const BattleSpriteDesc* cmd, u16 index, u16 animIndex, u16 flip) {
    Sprite*           sprite  = &owner->sprite.sprite;
    PaletteResource*  palette = sprite->paletteData;
    UnkSmallInternal* palSrc  = sprite->unk3C;
    s32               engine  = sprite->bits_0_1;
    u16               count   = palette->chunkCount;

    Sprite_Release(sprite);
    BtlSprite_LoadFromTable(engine, &owner->sprite, &cmd->iden[index], cmd->table, animIndex, 0, cmd->charTiles);
    Sprite_ChangePalette(sprite, engine, palSrc, 5, count);
    sprite->animationMode = (flip == 0) ? ANIM_MODE_LOOPED : ANIM_MODE_ONCE;
    return 0;
}

/// Starts the first frame of an animation script on `owner`'s sprite.
void BtlEnmAnim_SeqStart(s32 engine, BattleEnemyActor* owner, const BattleSpriteDesc* cmd, BattleAnimSeq* script,
                         const BattleAnimSeqStep* steps, void* paletteSrc, u16 palIdx, u16 flip) {
    script->steps = steps;
    script->index = 0;
    script->loop  = flip;
    script->flags = 0;
    BtlEnmAnim_SeqLoad(engine, owner, cmd, steps->entry, steps->dataId, paletteSrc, palIdx, 1);
}

/// Advances an animation script once the sprite's current frame has played out.
// Nonmatching: register allocation differs.
s32 BtlEnmAnim_SeqUpdate(BattleEnemyActor* owner, const BattleSpriteDesc* cmd, BattleAnimSeq* script) {
    const BattleAnimSeqStep* step;
    s32                      result = 0;

    script->flags &= ~2;
    if (script->flags & 1) {
        return result;
    }
    if (SpriteMgr_IsAnimationFinished(&owner->sprite.sprite)) {
        script->index++;
        step = &script->steps[script->index];
        if (step->dataId == -1) {
            if (script->loop == 0) {
                script->index = 0;
                step          = script->steps;
                script->flags |= 2;
            } else {
                script->flags |= 1;
                return result;
            }
        }
        result = BtlEnmAnim_SeqSwitch(owner, cmd, step->entry, step->dataId, 1);
    }
    return result;
}

/// Starts `steps` on `owner`'s sprite without touching `paletteSrc`.
void BtlEnmAnim_SeqRestart(BattleEnemyActor* owner, const BattleSpriteDesc* cmd, BattleAnimSeq* script,
                           const BattleAnimSeqStep* steps, u16 loop) {
    script->steps = steps;
    script->index = 0;
    script->loop  = loop;
    script->flags = 0;
    BtlEnmAnim_SeqSwitch(owner, cmd, steps->entry, steps->dataId, 1);
}

/// Returns whether a non-looping animation script has played its last step.
s32 BtlEnmAnim_SeqIsFinished(BattleAnimSeq* script) {
    if (script->flags & 1) {
        return 1;
    }
    return 0;
}

/// Loads the cell data of `layer`'s current frame and hands the result to the layer's dest slot,
/// then mirrors the frame index down the layer chain.
static void BtlEnmAnim_LayerLoadFrame(BattleAnimLayer* layer) {
    const BattleAnimLayerFrame* frame = &layer->frames[layer->index];
    void*                       source;

    if (layer->loadedId != frame->dataId) {
        if (layer->data) {
            DatMgr_ReleaseData(layer->data);
        }
        layer->data     = DatMgr_LoadPackEntry(1, NULL, 0, layer->iden, frame->dataId, 0);
        layer->loadedId = frame->dataId;
    }
    source       = Data_GetPackEntryData(layer->data, frame->entry);
    *layer->dest = ((BattleBgTiles*)source)->pixels;
    func_0200d244(layer->unk_08);
    if (layer->next) {
        layer->next->index = layer->index;
        BtlEnmAnim_LayerLoadFrame(layer->next);
    }
}

/// Steps `layer` to the next frame, or back to frame 0 when the end marker is reached.
static s16 BtlEnmAnim_LayerNextIndex(BattleAnimLayer* layer) {
    s16 index = layer->index;

    if (layer->frames[index + 1].entry == -1) {
        if (layer->loop == 1) {
            index = 0;
        } else {
            layer->ended = 1;
        }
    } else {
        index++;
    }
    return index;
}

/// Returns how many frames `layer`'s current entry lasts (randomised for `random` layers).
static s16 BtlEnmAnim_LayerRollDuration(BattleAnimLayer* layer) {
    u16                         value;
    const BattleAnimLayerFrame* frame = &layer->frames[layer->index];

    value = frame->duration;

    if (layer->random == 1) {
        if (value) {
            value = value + RNG_Next(frame->randomRange);
        } else if ((s32)RNG_Next(100) < frame->randomRange) {
            value = 1;
        } else {
            layer->index = BtlEnmAnim_LayerNextIndex(layer);
            value        = BtlEnmAnim_LayerRollDuration(layer);
        }
    }
    return value;
}

/// Sets up `layer` around an already-loaded `data` block.
void BtlEnmAnim_LayerInitLoaded(BattleAnimLayer* layer, Data* data, s16 loadedId, u32 loop, u32 oneShot, u32 random) {
    layer->loadedId = loadedId;
    layer->data     = data;
    layer->loop     = (u16)loop;
    layer->oneShot  = (u16)oneShot;
    layer->random   = (u16)random;
    layer->ended    = 0;
    layer->chained  = 0;
}

/// Initialises `layer` and loads its first frame.
void BtlEnmAnim_LayerInit(BattleAnimLayer* layer, BinIdentifier* iden, s32 unk_08, void** dest,
                          const BattleAnimLayerFrame* frames) {
    layer->iden     = iden;
    layer->unk_08   = unk_08;
    layer->dest     = dest;
    layer->frames   = frames;
    layer->index    = 0;
    layer->timer    = 0;
    layer->next     = NULL;
    layer->duration = BtlEnmAnim_LayerRollDuration(layer);
    BtlEnmAnim_LayerLoadFrame(layer);
}

/// Swaps `layer` to a different frame table.
void BtlEnmAnim_LayerSetFrames(BattleAnimLayer* layer, const BattleAnimLayerFrame* frames) {
    if (layer->data) {
        DatMgr_ReleaseData(layer->data);
        layer->data = NULL;
    }
    layer->loadedId = 0;
    layer->frames   = frames;
    layer->index    = 0;
    layer->timer    = 0;
    layer->next     = NULL;
    layer->chained  = 0;
    layer->ended    = 0;
    layer->duration = BtlEnmAnim_LayerRollDuration(layer);
    BtlEnmAnim_LayerLoadFrame(layer);
}

/// Chains `next` behind `layer` so it follows the parent's frame index.
void BtlEnmAnim_LayerChain(BattleAnimLayer* layer, BattleAnimLayer* next) {
    layer->next   = next;
    next->chained = 1;
}

/// Ticks `layer`, advancing to the next frame when the current one has played out.
void BtlEnmAnim_LayerUpdate(BattleAnimLayer* layer) {
    if (layer->timer >= layer->duration) {
        layer->timer    = 0;
        layer->index    = BtlEnmAnim_LayerNextIndex(layer);
        layer->duration = BtlEnmAnim_LayerRollDuration(layer);
        BtlEnmAnim_LayerLoadFrame(layer);
    }
    layer->timer++;
}

/// Releases the pack entry `layer` currently holds.
void BtlEnmAnim_LayerRelease(BattleAnimLayer* layer) {
    if (layer->data) {
        DatMgr_ReleaseData(layer->data);
    }
}

/// Copies the BG tiles of `slot`'s current frame to its BG char VRAM destination.
static void BtlEnmAnim_SlotUploadChars(BattleBgAnimSlot* slot) {
    const BattleBgAnimFrame* anim = &slot->anims[slot->animIndex];
    s32                      size;
    void*                    source;

    if (slot->charData) {
        DatMgr_ReleaseData(slot->charData);
    }
    slot->charData = DatMgr_LoadPackEntry(1, NULL, 0, slot->charIden, anim->dataId, 0);
    source         = Data_GetPackEntryData(slot->charData, anim->entry);
    size           = (((const BattleBgTiles*)source)->header & ~0xFF) >> 8;
    if ((((const BattleBgTiles*)source)->format & 0xF0) == 0) {
        size -= 4;
    }
    slot->dataId = anim->dataId;
    func_02001b44(7, (s32)slot->charDest, ((const BattleBgTiles*)source)->pixels, size);
}

/// Reloads `slot`'s palette from the current frame, if the slot has one. Returns the new palette resource.
// Nonmatching: register allocation differs.
PaletteResource* BtlEnmAnim_SlotReloadPalette(BattleBgAnimSlot* slot) {
    const BattleBgAnimFrame* anim = &slot->anims[slot->animIndex];
    void*                    source;

    if (slot->hasPal == 0) {
        return NULL;
    }
    if (slot->palette) {
        PaletteMgr_ReleaseResource(g_PaletteManagers[slot->palEngine], slot->palette);
    }
    if (slot->paletteData) {
        DatMgr_ReleaseData(slot->paletteData);
    }
    slot->paletteData = DatMgr_LoadPackEntry(1, NULL, 0, slot->palIden, anim->dataId, 0);
    source            = Data_GetPackEntryData(slot->paletteData, anim->entry);
    slot->palette     = PaletteMgr_AllocPalette(g_PaletteManagers[slot->palEngine], source, 0, slot->palStart, slot->palCount);
    return slot->palette;
}

/// Sets `slot` up to animate `anims` into `charDest`; nothing is uploaded until the first update.
void BtlEnmAnim_SlotInit(BattleBgAnimSlot* slot, BinIdentifier* iden, const BattleBgAnimFrame* anims, void* charDest, u32 loop,
                         u32 disabled) {
    if (anims == NULL) {
        return;
    }
    slot->charIden    = iden;
    slot->anims       = anims;
    slot->charData    = NULL;
    slot->charDest    = charDest;
    slot->paletteData = NULL;
    slot->palette     = NULL;
    slot->dataId      = -1;
    slot->animIndex   = 0;
    slot->timer       = 0;
    slot->hasPal      = 0;
    slot->loop        = (u16)loop;
    slot->disabled    = (u16)disabled;
    slot->finished    = 0;
}

/// Gives `slot` its own palette from the pack `iden`, loaded at the first palette switch marker.
void BtlEnmAnim_SlotSetPalette(BattleBgAnimSlot* slot, PaletteResource* palette, BinIdentifier* iden, u32 engine, u8 palStart,
                               u8 palCount) {
    slot->palIden     = iden;
    slot->paletteData = NULL;
    slot->palette     = palette;
    slot->palEngine   = (u16)engine;
    slot->palStart    = palStart;
    slot->palCount    = palCount;
    slot->hasPal      = 1;
}

/// Swaps `slot` to a different animation table without reloading anything else.
void BtlEnmAnim_SlotSetAnims(BattleBgAnimSlot* slot, const BattleBgAnimFrame* anims) {
    if (anims == NULL) {
        return;
    }
    slot->anims     = anims;
    slot->animIndex = 0;
    slot->timer     = 0;
    slot->finished  = 0;
}

/// Advances `slot`'s animation while it has one, uploading tiles and switching palettes on markers.
// Nonmatching: the palette-marker and end-marker cases are laid out in the opposite order.
void BtlEnmAnim_SlotUpdate(BattleBgAnimSlot* slot) {
    const BattleBgAnimFrame* anim;
    s32                      run;

    if (slot->anims == NULL) {
        return;
    }
    if (slot->disabled != 1 && slot->finished != 1) {
        anim = &slot->anims[slot->animIndex];
        if (slot->timer == 0) {
            do {
                if (anim->entry == -1) {
                    if (slot->loop == 1) {
                        slot->animIndex = 0;
                        run             = 1;
                        anim            = &slot->anims[slot->animIndex];
                    } else {
                        run            = 0;
                        slot->finished = 1;
                    }
                } else if (anim->entry == -2) {
                    slot->animIndex++;
                    BtlEnmAnim_SlotReloadPalette(slot);
                    run = 1;
                    anim += 2;
                    slot->animIndex++;
                } else {
                    BtlEnmAnim_SlotUploadChars(slot);
                    run         = 0;
                    slot->timer = anim->duration;
                }
            } while (run);
        }
        slot->timer--;
        if (slot->timer == 0) {
            slot->animIndex++;
        }
    }
}

/// Releases everything `slot` loaded or allocated.
void BtlEnmAnim_SlotRelease(BattleBgAnimSlot* slot) {
    if (slot->anims == NULL) {
        return;
    }
    if (slot->charData) {
        DatMgr_ReleaseData(slot->charData);
    }
    if (slot->paletteData) {
        DatMgr_ReleaseData(slot->paletteData);
    }
    if (slot->palette) {
        PaletteMgr_ReleaseResource(g_PaletteManagers[slot->palEngine], slot->palette);
    }
}

/// Starts the scripted translation `steps` on `shake`.
void BtlEnmAnim_ShakeStart(BattleShake* shake, const BattleShakeStep* steps) {
    shake->steps   = steps;
    shake->frame   = 0;
    shake->index   = 0;
    shake->offsetX = steps->offsetX;
    shake->offsetY = steps->offsetY;
}

/// Advances the scripted translation by one frame, loading the next step's offset when it runs out.
void BtlEnmAnim_ShakeUpdate(BattleShake* shake) {
    BattleShakeStep* step;

    if (shake->steps == NULL) {
        return;
    }
    step = &((BattleShakeStep*)shake->steps)[shake->index];
    if (step->duration == -1) {
        return;
    }
    shake->frame++;
    if (shake->frame < step->duration) {
        return;
    }
    shake->frame = 0;
    shake->index++;
    shake->offsetX = step[1].offsetX;
    shake->offsetY = step[1].offsetY;
}

/// Applies the scripted translation to `actor`'s position.
void BtlEnmAnim_ShakeApply(BattleShake* shake, BattleActor* actor) {
    if (shake->steps == NULL) {
        return;
    }
    actor->position.x += shake->offsetX;
    actor->position.y += shake->offsetY;
}

/// Stops the scripted translation.
void BtlEnmAnim_ShakeStop(BattleShake* shake) {
    shake->steps = NULL;
}
