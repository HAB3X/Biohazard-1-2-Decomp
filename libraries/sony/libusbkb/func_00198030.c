// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > sony > libusbkb > func_00198030.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libusbkb/func_00198030.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "sdk/libusbkb.h"
#include "usbkb_decls.h"

/* Chooses a keyboard's key layout: which table sceUsbKbCnvRawCode turns its keys into characters with (0 the 101-key
   table, 1 the Japanese 106-key table, 2 the 106-key table with kana). The game's keyboard set-up at start-up chooses
   1. In: `no`, which keyboard; `value`, the layout. Out: 0 when set, -11 for no such keyboard, -12 for a bad value.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/func_00198030.c func_00198030
s32 sceUsbKbSetArrangement(s32 no, s32 value) {
    /* Refuse a keyboard the library does not have, and a value other than 0, 1 or 2. */
    if (no >= USBKB.max) {
        return -11;
    }
    if ((u32)value >= 3U) {
        return -12;
    }
    /* Store it in that keyboard's record. */
    USBKB.dev[no].arrange = value;
    return 0;
}
