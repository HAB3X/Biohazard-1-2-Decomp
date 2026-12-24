// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > sony > libusbkb > func_00198030.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libusbkb/func_00198030.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "http/m2c.h" /* include/usbkb_decls.h declares this function the same way; its common.h is too new for this compiler */

/* The library's record: how many keyboards it handles (at 0), then where their records are (at 4; 0x38 bytes each). */
extern char USBKB[];


/* Sets one of a USB keyboard's three-way settings in the library's record of it. In: `no`, which keyboard; `value`,
   0, 1 or 2. Out: 0 when set, -11 for no such keyboard, -12 for a bad value.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/func_00198030.c func_00198030
s32 sceUsbKbSetArrangement(s32 no, s32 value) {
    /* Refuse a keyboard the library does not have, and a value other than 0, 1 or 2. */
    if (no >= M2C_FIELD(((void *)USBKB), s32 *, 0)) {
        return -0xB;
    }
    if ((u32)value >= 3U) {
        return -0xC;
    }
    /* Store it in that keyboard's record, 8 bytes in. */
    M2C_FIELD(((no * 0x38) + M2C_FIELD(((void *)USBKB), s32 *, 4)), u32 *, 8) = value;
    return 0;
}
