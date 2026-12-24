// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > cri > adx > func_0019A5A0.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libusbkb/func_0019A5A0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define func_0019A5A0 CheckAddress
#include "http/types_5.h"


/* Turns a memory address in one of the console's address ranges (top digit 7) into the same place in another range
   (top digit 8); other addresses pass through unchanged.
   Cross-match: vetusmagnus/rac3-uya-decomp, src/boot_elf/core/12A948.c, ADXSJD_GetLpEndPos.
 * Original repository: vetusmagnus/rac3-uya-decomp at fc118a0b7442665a2b181055dc352ce5d117c41b.
 * See config/cross_project_matches.json for provenance.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/func_0019A5A0.c func_0019A5A0
u32 func_0019A5A0(u32 a) {
    if ((a >> 28) == 7) {
        a &= 0x0FFFFFFF;
        a |= 0x80000000;
    }
    return a;
}
