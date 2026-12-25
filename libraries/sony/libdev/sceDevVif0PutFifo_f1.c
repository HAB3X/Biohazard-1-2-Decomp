// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libdev > sceDevVif0PutFifo_f1.c */
/* From King's Field IV's decomp (Voicedrew11/kfiv-decomp, MIT; its licence is in LICENSE beside this file): src/game/libdev/sceDevVif0PutFifo.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   Words used here: a vector unit (VU0, VU1) is one of two small maths processors beside the main one; a VIF is the
   unit in front of each that unpacks the data sent to it; its line of waiting data (FIFO) holds 16-byte pieces.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
#include "sdk/libdev/common_6.h"
#include "sdk/libdev/libdev_internal.h"

typedef u32 u_long128 __attribute__((mode(TI)));

/* Pushes data into VIF0's line of waiting data, 16 bytes at a time. VIF0 is the unit in front of VU0 that unpacks the
   data sent to it. In: the data, and how many 16-byte pieces. Out: how many it pushed. A mistake in Sony's code (the
   @bug note inside) makes that always all of them. A debugging aid from Sony's library: no code in the game calls it.
   Name: Sony's, from King's Field IV's decomp (other decomps have the same code under the same name).
   Games: File 1 only.
   Versions: Japanese. */
// src: KFIV src/game/libdev/sceDevVif0PutFifo.c sceDevVif0PutFifo
int sceDevVif0PutFifo(u_long128 *source, int pieces) {
    int written = 0;

    while (pieces--) {
        /* @bug: VIF1's "line full" bit. VIF0's line is shorter and never sets it, so this never stops the push. */
        if (LIBDEV_REG32(VIF0_STAT) & VIF_STAT_FIFO_FULL) {
            return written;
        }
        *(volatile u_long128 *)VIF0_FIFO = *source++;
        written++;
    }
    return written;
}
