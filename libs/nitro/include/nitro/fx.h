#ifndef _NITRO_FX_H
#define _NITRO_FX_H

#include "nitro/types.h"

#include <nitro/fx/fx_atan.h>
#include <nitro/fx/fx_division.h>
#include <nitro/fx/fx_init.h>
#include <nitro/fx/fx_matrix.h>
#include <nitro/fx/fx_vector.h>

#ifdef __cplusplus
extern "C" {
#endif

#define FX64C_SHIFT 32
#define FX32_SHIFT  12
#define FX16_SHIFT  12

#define FX32_ONE (fx32)(1 << FX32_SHIFT)
#define FX16_ONE (fx16)(1 << FX16_SHIFT)

#define FX_F32_TO_FX32(n) ((s32)(((n) * 8192 + 1) / 2))

#define FX_MUL(a, b)       (fx32)((((s64)(a)) * ((s64)(b)) + 0x800) >> FX32_SHIFT)
#define FX_MUL32x64C(a, b) (fx32)((((s64)(a)) * ((s64)(b)) + 0x80000000) >> FX64C_SHIFT)

#define FX32_CONVERT(x) (fx32)(((x) > 0) ? (((x) * 4096) + 0.5f) : (((x) * 4096) - 0.5f))

extern const fx16 FX_SinCosTable_[];

static inline fx32 FX_Mul(fx32 x, fx32 y) {
    return (((s64)x * (s64)y) + 0x800) >> FX32_SHIFT;
}

static inline fx16 FX_SinIdx(u16 angle) {
    return FX_SinCosTable_[(angle >> 4) * 2];
}

static inline fx16 FX_CosIdx(u16 angle) {
    return FX_SinCosTable_[((angle >> 4) * 2) + 1];
}

static inline fx16 FX_Sin(s16 angle) {
    if (angle < 0) {
        while (angle < 0) {
            angle += 0x1000;
        }
    } else {
        while (angle > 0x1000) {
            angle -= 0x1000;
        }
    }
    return FX_SinCosTable_[angle * 2];
}

static inline fx16 FX_Cos(s16 angle) {
    if (angle < 0) {
        while (angle < 0) {
            angle += 0x1000;
        }
    } else {
        while (angle > 0x1000) {
            angle -= 0x1000;
        }
    }
    return FX_SinCosTable_[(angle * 2) + 1];
}

static inline int FX_Whole(fx32 val) {
    return val >> 12;
}

void FX_Init(void);

#ifdef __cplusplus
} // extern "C"
#endif

#endif