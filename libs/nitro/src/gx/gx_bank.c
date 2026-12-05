#include "nitro/gx/gx_bank.h"
#include "nitro/gx/gx_init.h"
#include "nitro/gx/gx_state.h"
#include "nitro/os.h"
#include "nitro/reg.h"

static void GX_VRAMCNT_SetLCDC_(u32 lcdc) {
    if ((lcdc & 0x1) != 0) {
        REG_VRAM_CNT_A = 0x80;
    }
    if ((lcdc & 0x2) != 0) {
        REG_VRAM_CNT_B = 0x80;
    }
    if ((lcdc & 0x4) != 0) {
        REG_VRAM_CNT_C = 0x80;
    }
    if ((lcdc & 0x8) != 0) {
        REG_VRAM_CNT_D = 0x80;
    }
    if ((lcdc & 0x10) != 0) {
        REG_VRAM_CNT_E = 0x80;
    }
    if ((lcdc & 0x20) != 0) {
        REG_VRAM_CNT_F = 0x80;
    }
    if ((lcdc & 0x40) != 0) {
        REG_VRAM_CNT_G = 0x80;
    }
    if ((lcdc & 0x80) != 0) {
        REG_VRAM_CNT_H = 0x80;
    }
    if ((lcdc & 0x100) != 0) {
        REG_VRAM_CNT_I = 0x80;
    }
}

void GX_SetBankForBG(GXVRam bank) {
    GxState.lcdc = ~bank & (GxState.lcdc | GxState.bg);
    GxState.bg   = bank;
    switch (bank) {
        case 0x0:
            break;
        case 0x8:
            REG_VRAM_CNT_D = 0x81;
            break;
        case 0xc:
            REG_VRAM_CNT_D = 0x89;
        case 0x4:
            REG_VRAM_CNT_C = 0x81;
            break;
        case 0xe:
            REG_VRAM_CNT_D = 0x91;
        case 0x6:
            REG_VRAM_CNT_C = 0x89;
        case 0x2:
            REG_VRAM_CNT_B = 0x81;
            break;
        case 0xf:
            REG_VRAM_CNT_D = 0x99;
        case 0x7:
            REG_VRAM_CNT_C = 0x91;
        case 0x3:
            REG_VRAM_CNT_B = 0x89;
        case 0x1:
            REG_VRAM_CNT_A = 0x81;
            break;
        case 0xb:
            REG_VRAM_CNT_A = 0x81;
            REG_VRAM_CNT_B = 0x89;
            REG_VRAM_CNT_D = 0x91;
            break;
        case 0xd:
            REG_VRAM_CNT_D = 0x91;
        case 0x5:
            REG_VRAM_CNT_A = 0x81;
            REG_VRAM_CNT_C = 0x89;
            break;
        case 0x9:
            REG_VRAM_CNT_A = 0x81;
            REG_VRAM_CNT_D = 0x89;
            break;
        case 0xa:
            REG_VRAM_CNT_B = 0x81;
            REG_VRAM_CNT_D = 0x89;
            break;
        case 0x70:
            REG_VRAM_CNT_G = 0x99;
        case 0x30:
            REG_VRAM_CNT_F = 0x91;
        case 0x10:
            REG_VRAM_CNT_E = 0x81;
            break;
        case 0x50:
            REG_VRAM_CNT_G = 0x91;
            REG_VRAM_CNT_E = 0x81;
            break;
        case 0x60:
            REG_VRAM_CNT_G = 0x89;
        case 0x20:
            REG_VRAM_CNT_F = 0x81;
            break;
        case 0x40:
            REG_VRAM_CNT_G = 0x81;
            break;
    }
    GX_VRAMCNT_SetLCDC_(GxState.lcdc);
}

void GX_SetBankForOBJ(GXVRam bank) {
    GxState.lcdc = ~bank & (GxState.lcdc | GxState.obj);
    GxState.obj  = bank;
    switch (bank) {
        case 0x0:
            break;
        case 0x3:
            REG_VRAM_CNT_B = 0x8a;
        case 0x1:
            REG_VRAM_CNT_A = 0x82;
            break;
        case 0x2:
            REG_VRAM_CNT_B = 0x82;
            break;
        case 0x70:
            REG_VRAM_CNT_G = 0x9a;
        case 0x30:
            REG_VRAM_CNT_F = 0x92;
        case 0x10:
            REG_VRAM_CNT_E = 0x82;
            break;
        case 0x50:
            REG_VRAM_CNT_G = 0x92;
            REG_VRAM_CNT_E = 0x82;
            break;
        case 0x60:
            REG_VRAM_CNT_G = 0x8a;
        case 0x20:
            REG_VRAM_CNT_F = 0x82;
            break;
        case 0x40:
            REG_VRAM_CNT_G = 0x82;
            break;
    }
    GX_VRAMCNT_SetLCDC_(GxState.lcdc);
}

void GX_SetBankForBGExtPltt(GXVRam bank) {
    GxState.lcdc      = ~bank & (GxState.lcdc | GxState.bgExtPltt);
    GxState.bgExtPltt = bank;
    switch (bank) {
        case 0x10:
            REG_DISPCNT |= 0x40000000;
            REG_VRAM_CNT_E = 0x84;
            break;
        case 0x40:
            REG_DISPCNT |= 0x40000000;
            REG_VRAM_CNT_G = 0x8c;
            break;
        case 0x60:
            REG_VRAM_CNT_G = 0x8c;
        case 0x20:
            REG_VRAM_CNT_F = 0x84;
            REG_DISPCNT |= 0x40000000;
            break;
        case 0x0:
            REG_DISPCNT &= ~0x40000000;
            break;
    }
    GX_VRAMCNT_SetLCDC_(GxState.lcdc);
}

// BOOL GX_TrySetBankForBGExtPltt(s32 bank) {
//     if (!OS_func_0109(bank, GX_lockId)) {
//         return false;
//     }
//     GxState.lcdc      = ~bank & (GxState.lcdc | GxState.bgExtPltt);
//     GxState.bgExtPltt = bank;
//     switch (bank) {
//         case 0x10:
//             REG_DISPCNT |= 0x40000000;
//             REG_VRAM_CNT_E = 0x84;
//             break;
//         case 0x40:
//             REG_DISPCNT |= 0x40000000;
//             REG_VRAM_CNT_G = 0x8c;
//             break;
//         case 0x60:
//             REG_VRAM_CNT_G = 0x8c;
//         case 0x20:
//             REG_VRAM_CNT_F = 0x84;
//             REG_DISPCNT |= 0x40000000;
//             break;
//         case 0x0:
//             REG_DISPCNT &= ~0x40000000;
//             break;
//     }
//     GX_VRAMCNT_SetLCDC_(GxState.lcdc);
//     return true;
// }

void GX_SetBankForOBJExtPltt(GXVRam bank) {
    GxState.lcdc       = ~bank & (GxState.lcdc | GxState.objExtPltt);
    GxState.objExtPltt = bank;
    switch (bank) {
        case 0x20:
            REG_DISPCNT |= 0x80000000;
            REG_VRAM_CNT_F = 0x85;
            break;
        case 0x40:
            REG_DISPCNT |= 0x80000000;
            REG_VRAM_CNT_G = 0x85;
            break;
        case 0x0:
            REG_DISPCNT &= ~0x80000000;
            break;
    }
    GX_VRAMCNT_SetLCDC_(GxState.lcdc);
}

void GX_SetBankForTex(GXVRam tex) {
    GxState.lcdc = (GxState.lcdc | GxState.tex) & ~tex;
    GxState.tex  = tex;
    if (tex == 0) {
        REG_DISP3DCNT &= 0xCFFE;
    } else {
        REG_DISP3DCNT = (REG_DISP3DCNT & ~0x3000) | 0x1;
        switch (tex) {
            case GX_VRAM_AC:
                REG_VRAM_CNT_A = 0x83;
                REG_VRAM_CNT_C = 0x8B;
                break;
            case GX_VRAM_AD:
                REG_VRAM_CNT_A = 0x83;
                REG_VRAM_CNT_D = 0x8B;
                break;
            case GX_VRAM_BD:
                REG_VRAM_CNT_B = 0x83;
                REG_VRAM_CNT_D = 0x8B;
                break;
            case GX_VRAM_ABD:
                REG_VRAM_CNT_A = 0x83;
                REG_VRAM_CNT_B = 0x8B;
                REG_VRAM_CNT_D = 0x93;
                break;
            case GX_VRAM_ACD:
                REG_VRAM_CNT_A = 0x83;
                REG_VRAM_CNT_C = 0x8B;
                REG_VRAM_CNT_D = 0x93;
                break;
            case GX_VRAM_D:
                REG_VRAM_CNT_D = 0x83;
                break;
            case GX_VRAM_CD:
                REG_VRAM_CNT_D = 0x8B;
            case GX_VRAM_C:
                REG_VRAM_CNT_C = 0x83;
                break;
            case 14:
                REG_VRAM_CNT_D = 0x93;
            case 6:
                REG_VRAM_CNT_C = 0x8B;
            case 2:
                REG_VRAM_CNT_B = 0x83;
                break;
            case 15:
                REG_VRAM_CNT_D = 0x9B;
            case 7:
                REG_VRAM_CNT_C = 0x93;
            case 3:
                REG_VRAM_CNT_B = 0x8B;
            case 1:
                REG_VRAM_CNT_A = 0x83;
                break;
        }
    }
    GX_VRAMCNT_SetLCDC_(GxState.lcdc);
}

void GX_SetBankForTexPltt(GXVRam texPltt) {
    GxState.lcdc    = (GxState.lcdc | GxState.texPltt) & ~texPltt;
    GxState.texPltt = texPltt;
    switch (texPltt) {
        case GX_VRAM_FG:
            REG_VRAM_CNT_G = 0x8B;
        case GX_VRAM_F:
            REG_VRAM_CNT_F = 0x83;
            break;
        case GX_VRAM_G:
            REG_VRAM_CNT_G = 0x83;
            break;
        case 0x70:
            REG_VRAM_CNT_G = 0x9B;
        case 0x30:
            REG_VRAM_CNT_F = 0x93;
        case 0x10:
            REG_VRAM_CNT_E = 0x83;
            break;
        case 0x0:
            break;
    }
    GX_VRAMCNT_SetLCDC_(GxState.lcdc);
}

void GX_SetBankForClearImage(GXVRam clearImage) {
    GxState.lcdc       = (GxState.lcdc | GxState.clearImage) & ~clearImage;
    GxState.clearImage = clearImage;
    switch (clearImage) {
        case 3:
            REG_VRAM_CNT_A = 0x93;
        case 2:
            REG_VRAM_CNT_B = 0x9B;
            REG_DISP3DCNT |= 0x4000;
            break;
        case 12:
            REG_VRAM_CNT_C = 0x93;
        case 8:
            REG_VRAM_CNT_D = 0x9B;
            REG_DISP3DCNT |= 0x4000;
            break;
        case 0:
            REG_DISP3DCNT &= ~0x4000;
            break;
        case 1:
            REG_VRAM_CNT_A = 0x9B;
            REG_DISP3DCNT |= 0x4000;
            break;
        case 4:
            REG_VRAM_CNT_C = 0x9B;
            REG_DISP3DCNT |= 0x4000;
            break;
    }
    GX_VRAMCNT_SetLCDC_(GxState.lcdc);
}

// // https://decomp.me/scratch/FVqpo
// void GX_SetBankForARM7(s32 bank) {
//     GxState.lcdc = (GxState.lcdc | GxState.arm7) & ~bank;
//     GxState.arm7 = bank;
//     switch (bank) {
//         case 0:
//             break;
//         case 12:
//             REG_VRAM_CNT_D = 0x8A;
//             REG_VRAM_CNT_C = 0x82;
//             break;
//         case 4:
//             REG_VRAM_CNT_C = 0x82;
//             break;
//         case 8:
//             REG_VRAM_CNT_D = 0x82;
//             break;
//     }
//     GX_VRAMCNT_SetLCDC_(GxState.lcdc);
// }

// BOOL GX_TrySetBankForOBJExtPltt(GXVRam bank) {
//     if (!OS_func_0109(bank, GX_lockId)) {
//         return false;
//     }
//     GxState.lcdc       = ~bank & (GxState.lcdc | GxState.objExtPltt);
//     GxState.objExtPltt = bank;
//     switch (bank) {
//         case 0x20:
//             REG_DISPCNT |= 0x80000000;
//             REG_VRAM_CNT_F = 0x85;
//             break;
//         case 0x40:
//             REG_DISPCNT |= 0x80000000;
//             REG_VRAM_CNT_G = 0x85;
//             break;
//         case 0x0:
//             REG_DISPCNT &= ~0x80000000;
//             break;
//     }
//     GX_VRAMCNT_SetLCDC_(GxState.lcdc);
//     return true;
// }

void GX_SetBankForLCDC(GXVRam bank) {
    GxState.lcdc |= bank;
    GX_VRAMCNT_SetLCDC_(bank);
}

// Nonmatching
void GX_SetBankForSubBG(GXVRam bank) {
    GxState.lcdc  = ~bank & (GxState.lcdc | GxState.subBg);
    GxState.subBg = bank;
    switch (bank) {
        case 0x1:
            break;
        case 0x4:
            REG_VRAM_CNT_C = 0x84;
            break;
        case 0x180:
            REG_VRAM_CNT_I = 0x81;
        case 0x80:
            REG_VRAM_CNT_H = 0x81;
            break;
    }
    GX_VRAMCNT_SetLCDC_(GxState.lcdc);
}

void GX_SetBankForSubOBJ(GXVRam bank) {
    GxState.lcdc   = ~bank & (GxState.lcdc | GxState.subObj);
    GxState.subObj = bank;
    switch (bank) {
        case 0x0:
            break;
        case 0x8:
            REG_VRAM_CNT_D = 0x84;
            break;
        case 0x100:
            REG_VRAM_CNT_I = 0x82;
            break;
    }
    GX_VRAMCNT_SetLCDC_(GxState.lcdc);
}

void GX_SetBankForSubBGExtPltt(GXVRam bank) {
    GxState.lcdc         = ~bank & (GxState.lcdc | GxState.subBgExtPltt);
    GxState.subBgExtPltt = bank;
    switch (bank) {
        case 0x80:
            REG_DISPCNT_SUB |= 0x40000000;
            REG_VRAM_CNT_H = 0x82;
            break;
        case 0x0:
            REG_DISPCNT_SUB &= ~0x40000000;
            break;
    }
    GX_VRAMCNT_SetLCDC_(GxState.lcdc);
}

// BOOL GX_TrySetBankForSubBGExtPltt(GXVRam bank) {
//     if (!OS_func_0109(bank, GX_lockId)) {
//         return false;
//     }
//     GxState.lcdc         = ~bank & (GxState.lcdc | GxState.subBgExtPltt);
//     GxState.subBgExtPltt = bank;
//     switch (bank) {
//         case 0x80:
//             REG_DISPCNT_SUB |= 0x40000000;
//             REG_VRAM_CNT_H = 0x82;
//             break;
//         case 0x0:
//             REG_DISPCNT_SUB &= ~0x40000000;
//             break;
//     }
//     GX_VRAMCNT_SetLCDC_(GxState.lcdc);
//     return true;
// }

void GX_SetBankForSubOBJExtPltt(GXVRam bank) {
    GxState.lcdc          = ~bank & (GxState.lcdc | GxState.subObjExtPltt);
    GxState.subObjExtPltt = bank;
    switch (bank) {
        case 0x100:
            REG_DISPCNT_SUB |= 0x80000000;
            REG_VRAM_CNT_I = 0x83;
            break;
        case 0x0:
            REG_DISPCNT_SUB &= ~0x80000000;
            break;
    }
    GX_VRAMCNT_SetLCDC_(GxState.lcdc);
}

// BOOL GX_TrySetBankForSubOBJExtPltt(GXVRam bank) {
//     if (!OS_func_0109(bank, GX_lockId)) {
//         return false;
//     }
//     GxState.lcdc          = ~bank & (GxState.lcdc | GxState.subObjExtPltt);
//     GxState.subObjExtPltt = bank;
//     switch (bank) {
//         case 0x100:
//             REG_DISPCNT_SUB |= 0x80000000;
//             REG_VRAM_CNT_I = 0x83;
//             break;
//         case 0x0:
//             REG_DISPCNT_SUB &= ~0x80000000;
//             break;
//     }
//     GX_VRAMCNT_SetLCDC_(GxState.lcdc);
//     return true;
// }

static u16 resetBankForX_(u16* bank) {
    u16 prev = *bank;
    *bank    = 0;
    GxState.lcdc |= prev;
    GX_VRAMCNT_SetLCDC_(prev);
    return prev;
}

GXVRam GX_ResetBankForBGExtPltt(void) {
    REG_DISPCNT &= ~0x40000000;
    return resetBankForX_(&GxState.bgExtPltt);
}

GXVRam GX_ResetBankForOBJExtPltt(void) {
    REG_DISPCNT &= ~0x80000000;
    return resetBankForX_(&GxState.objExtPltt);
}

GXVRam GX_ResetBankForTex(void) {
    return resetBankForX_(&GxState.tex);
}

GXVRam GX_ResetBankForTexPltt(void) {
    return resetBankForX_(&GxState.texPltt);
}

GXVRam GX_ResetBankForClearImage(void) {
    return resetBankForX_(&GxState.clearImage);
}

GXVRam GX_ResetBankForSubBG(void) {
    return resetBankForX_(&GxState.subBg);
}

GXVRam GX_ResetBankForSubOBJ(void) {
    return resetBankForX_(&GxState.subObj);
}

GXVRam GX_ResetBankForSubBGExtPltt(void) {
    REG_DISPCNT_SUB &= ~0x40000000;
    return resetBankForX_(&GxState.subBgExtPltt);
}

GXVRam GX_ResetBankForSubOBJExtPltt(void) {
    REG_DISPCNT_SUB &= ~0x80000000;
    return resetBankForX_(&GxState.subObjExtPltt);
}

static GXVRam disableBankForX_(u16* bank) {
    GXVRam prev = *bank;
    *bank       = 0;

    if ((prev & 0x1) != 0) {
        REG_VRAM_CNT_A = 0;
    }
    if ((prev & 0x2) != 0) {
        REG_VRAM_CNT_B = 0;
    }
    if ((prev & 0x4) != 0) {
        REG_VRAM_CNT_C = 0;
    }
    if ((prev & 0x8) != 0) {
        REG_VRAM_CNT_D = 0;
    }
    if ((prev & 0x10) != 0) {
        REG_VRAM_CNT_E = 0;
    }
    if ((prev & 0x20) != 0) {
        REG_VRAM_CNT_F = 0;
    }
    if ((prev & 0x40) != 0) {
        REG_VRAM_CNT_G = 0;
    }
    if ((prev & 0x80) != 0) {
        REG_VRAM_CNT_H = 0;
    }
    if ((prev & 0x100) != 0) {
        REG_VRAM_CNT_I = 0;
    }
    OSi_UnlockVram((u16)prev, GX_lockId);
    return prev;
}

GXVRam GX_DisableBankForBG(void) {
    return disableBankForX_(&GxState.bg);
}

GXVRam GX_DisableBankForOBJ(void) {
    return disableBankForX_(&GxState.obj);
}

// GXVRam GX_DisableBankForBGExtPltt(void) {
//     REG_DISPCNT &= ~0x40000000;
//     return disableBankForX_(&GxState.bgExtPltt);
// }

GXVRam GX_DisableBankForOBJExtPltt(void) {
    REG_DISPCNT &= ~0x80000000;
    return disableBankForX_(&GxState.objExtPltt);
}

GXVRam GX_DisableBankForTex(void) {
    return disableBankForX_(&GxState.tex);
}

GXVRam GX_DisableBankForTexPltt(void) {
    return disableBankForX_(&GxState.texPltt);
}

// GXVRam GX_DisableBankForClearImage(void) {
//     return disableBankForX_(&GxState.clearImage);
// }

// GXVRam GX_DisableBankForARM7(void) {
//     return disableBankForX_(&GxState.arm7);
// }

GXVRam GX_DisableBankForLCDC(void) {
    return disableBankForX_(&GxState.lcdc);
}

// GXVRam GX_DisableBankForSubBG(void) {
//     return disableBankForX_(&GxState.subBg);
// }

// GXVRam GX_DisableBankForSubOBJ(void) {
//     return disableBankForX_(&GxState.subObj);
// }

// GXVRam GX_DisableBankForSubBGExtPltt(void) {
//     REG_DISPCNT_SUB &= ~0x40000000;
//     return disableBankForX_(&GxState.subBgExtPltt);
// }

// GXVRam GX_DisableBankForSubOBJExtPltt(void) {
//     REG_DISPCNT_SUB &= ~0x80000000;
//     return disableBankForX_(&GxState.subObjExtPltt);
// }

GXVRam GX_GetBankForBG(void) {
    return GxState.bg;
}

GXVRam GX_GetBankForOBJ(void) {
    return GxState.obj;
}

GXVRam GX_GetBankForBGExtPltt(void) {
    return GxState.bgExtPltt;
}

GXVRam GX_GetBankForOBJExtPltt(void) {
    return GxState.objExtPltt;
}

GXVRam GX_GetBankForTex(void) {
    return GxState.tex;
}

GXVRam GX_GetBankForSubBG(void) {
    return GxState.subBg;
}

GXVRam GX_GetBankForSubOBJ(void) {
    return GxState.subObj;
}

GXVRam GX_GetBankForSubBGExtPltt(void) {
    return GxState.subBgExtPltt;
}

GXVRam GX_GetBankForSubOBJExtPltt(void) {
    return GxState.subObjExtPltt;
}

static u32 GetBankSize(u32 vram) {
    u32 size = 0;

    if (vram & GX_VRAM_A) {
        size += 0x20000;
    }
    if (vram & GX_VRAM_B) {
        size += 0x20000;
    }
    if (vram & GX_VRAM_C) {
        size += 0x20000;
    }
    if (vram & GX_VRAM_D) {
        size += 0x20000;
    }
    if (vram & GX_VRAM_E) {
        size += 0x10000;
    }
    if (vram & GX_VRAM_F) {
        size += 0x4000;
    }
    if (vram & GX_VRAM_G) {
        size += 0x4000;
    }
    if (vram & GX_VRAM_H) {
        size += 0x8000;
    }
    if (vram & GX_VRAM_I) {
        size += 0x4000;
    }

    return size;
}

u32 GX_GetSizeOfBG(void) {
    return GetBankSize(GxState.bg);
}

u32 GX_GetSizeOfSubBG(void) {
    return GetBankSize(GxState.subBg);
}