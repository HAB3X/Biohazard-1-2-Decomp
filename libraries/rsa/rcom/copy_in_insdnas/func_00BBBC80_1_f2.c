// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BBBC80_1_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: a second copy of func_00BBBC80_f2.c's routine, of the library code under the
   DNAS check (Sony's disc and network check, run before File 2 goes online); the player sees only the check's
   progress. File 2's copy of netdnas's func_00729190. The matching C came from Pro Evolution Soccer 6's decomp (the
   // src: tag).
   Games: File 2 only.
   Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

/* Tidies a packed word of eight 4-bit fields, the same as func_006B1C88 (wordTransformSchedule, in
   include/rcom/netdnas_bsafe.h): each of the low seven fields keeps only its low 3 bits (0 to 7), and the top field
   becomes a count, its own low 3 bits or 5 when those are 0. What the game uses the answer for is not known yet; no
   caller was found in the C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BBBC80.c func_00BBBC80
s32 func_006CFF78(s32 selection) {
    return wordTransformSchedule(selection);
}
