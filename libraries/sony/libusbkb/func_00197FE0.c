// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > sony > libusbkb > func_00197FE0.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libusbkb/func_00197FE0.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "http/m2c.h"

extern char USBKB[];


/* Sets one of a USB keyboard's two-way settings in the library's record of it. It sits where Sony's
   sceUsbKbSetReadMode sits and makes the same checks. In: `arg0`, which keyboard; `arg1`, 0 or 1. Out: 0 when set, -11
   for no such keyboard, -12 for a bad value.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/sceUsbKbSetCodeType.c sceUsbKbSetCodeType
s32 sceUsbKbSetCodeType(s32 arg0, u32 arg1) {
    if (arg0 >= M2C_FIELD(((void *)USBKB), s32 *, 0)) {
        return -0xB;
    }
    if (arg1 >= 2U) {
        return -0xC;
    }
    M2C_FIELD(((arg0 * 0x38) + M2C_FIELD(((void *)USBKB), s32 *, 4)), u32 *, 4) = arg1;
    return 0;
}
