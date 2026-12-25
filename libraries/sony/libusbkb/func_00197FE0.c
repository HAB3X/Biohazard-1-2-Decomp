// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > sony > libusbkb > func_00197FE0.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libusbkb/func_00197FE0.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "sdk/libusbkb.h"

/* Chooses whether a keyboard's keys come back as raw key numbers (0) or as characters (1). The game's keyboard set-up
   at start-up asks for raw numbers and turns them into letters itself. In: `no`, which keyboard; `type`. Out: 0 when
   set, -11 for no such keyboard, -12 for a bad type. Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/sceUsbKbSetCodeType.c sceUsbKbSetCodeType
int sceUsbKbSetCodeType(int no, unsigned int type) {
    /* Refuse a keyboard the library does not have, and a type other than 0 or 1. */
    if (no >= USBKB.max) {
        return -11;
    }
    if (type >= 2U) {
        return -12;
    }
    /* Store it in that keyboard's record. */
    USBKB.dev[no].codetype = type;
    return 0;
}
