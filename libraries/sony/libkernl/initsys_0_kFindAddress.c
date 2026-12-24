// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > initsys_0_kFindAddress.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/initsys.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl.h"

/* Searches a stretch of memory, four bytes at a time, for a given value. It runs inside the console's built-in
   program. In: `p`, `end`, the stretch; `value`. Out: where it was found, or 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/initsys.c kFindAddress
int *kFindAddress(int *p, int *end, int value)  {
    while (*p != value && p < end) {
        p++;
    }
    return p < end ? p : 0;
}
