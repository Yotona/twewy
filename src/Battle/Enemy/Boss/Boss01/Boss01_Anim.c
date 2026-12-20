#include "Battle/Enemy/Boss/Boss01.h"

typedef struct {
    /* 0x00 */ Ov016SpriteParams        params;
    /* 0x08 */ const void*              unk8;
    /* 0x0C */ const Ov016SpriteParams* unkC;
    /* 0x10 */ u16                      unk10;
    /* 0x12 */ u16                      unk12;
    /* 0x14 */ u16                      unk14;
    /* 0x16 */ u16                      unk16;
} Ov016AnimConfig;

const BinIdentifier data_ov016_02128f88 = {3, "Apl_Mor/Grp_Boss01b.bin"};
const BinIdentifier data_ov016_02128f90 = {3, "Apl_Mor/Grp_Boss01c.bin"};
const BinIdentifier data_ov016_02128f98 = {3, "Apl_Mor/Grp_Boss01s.bin"};

typedef struct {
    const void*              unk8;
    const Ov016SpriteParams* unkC;
    u16                      unk10;
    u16                      unk12;
    u16                      unk14;
    u16                      unk16;
} Ov016AnimConfigTail;

static const Ov016SpriteParams data_ov016_02128f70 = {1, 3, 2, 0};

static const Ov016AnimConfigTail data_ov016_02128f78 = {
    &data_ov016_02128f88, (const Ov016SpriteParams*)&data_ov016_02128f70, 0, 4, 0xD0, 0};

// Nonmatching: Significant variation, needs rewritten
void func_ov016_021256c0(BattleSpriteAnimation* arg0, s32 arg1, s32 arg2) {
    const Ov016SpriteParams* temp_r6;
    u16                      var_r1;
    Unk_Bitfield             temp_r2;
    temp_r6 = ((const Ov016AnimConfig*)&data_ov016_02128f70)->unkC;
    BtlSprite_InitAnim(&arg0->anim, arg1, arg1 == 2 ? &data_ov016_02128f90 : &data_ov016_02128f88);
    arg0->anim.bits_10_11 = 0;
    arg0->anim.unk_1C     = temp_r6->unk0;
    arg0->anim.unk_26     = temp_r6->unk4;
    arg0->anim.unk_28     = temp_r6->unk2;
    arg0->anim.unk_20     = 4;
    arg0->anim.animIndex  = (temp_r6->unk6 + 1);
    arg0->animTable       = NULL;
    arg0->anim.pos.x      = 0x80;
    arg0->anim.pos.y      = 0x60;
    temp_r2               = arg0->anim.unk_02;
    if (arg2 != 1) {
        var_r1 = temp_r2.unk_05 & ~8;
    } else {
        var_r1 = temp_r2.unk_05 | 8;
    }
    temp_r2.unk_05    = var_r1;
    arg0->anim.unk_02 = temp_r2;
}
