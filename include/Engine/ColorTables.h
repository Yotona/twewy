#ifndef ENGINE_COLORTABLES_H
#define ENGINE_COLORTABLES_H

#include "Engine/Core/OamMgr.h"
#include <nitro/types.h>

/**
 * @brief BG screen file holding one blank 32x32 text screen.
 *
 * The data block doubles as an all-black palette.
 */
typedef struct BlankBgScreen {
    /* 0x000 */ u32 header;     ///< Size in bytes (header included) << 8, low byte = format (0 = uncompressed)
    /* 0x004 */ u16 data[1024]; ///< Screen entries, all zero
} BlankBgScreen;                // Size: 0x804

/// Cell made of the terminator piece alone.
extern const OamCellPiece data_02059d1c;

/// All-white palette for both 256-color palettes of one engine.
extern const u16 data_02059d24[512];

extern const BlankBgScreen data_0205a124;

#endif // ENGINE_COLORTABLES_H
