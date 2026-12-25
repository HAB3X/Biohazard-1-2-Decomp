// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libdev > sceDevVif1PutFifo_f2.c */
/* Sony's device library (libdev): writing to VIF1's FIFO.
   From King's Field IV's decomp (Voicedrew11/kfiv-decomp, MIT; its licence is in LICENSE beside this file):
   src/game/libdev/sceDevVif1PutFifo.c.
   Words used here: a vector unit (VU0, VU1) is one of two small maths processors beside the main one; a VIF is the
   unit in front of each that unpacks the data sent to it; its line of waiting data (FIFO) holds 16-byte pieces.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "sdk/libdev/common_6.h"
#include "sdk/libdev/libdev_internal.h"

typedef u32 u_long128 __attribute__((mode(TI)));

/* Pushes data into VIF1's line of waiting data, 16 bytes at a time, until the line is full. VIF1 is the unit in front
   of VU1 that unpacks drawing data on its way there. In: the data, and how many 16-byte pieces. Out: how many it
   pushed. A debugging aid from Sony's library: no code in the game calls it.
   Name: Sony's, from King's Field IV's decomp (other decomps have the same code under the same name).
   Games: File 2 only.
   Versions: Japanese. */
// src: KFIV src/game/libdev/sceDevVif1PutFifo.c sceDevVif1PutFifo
int sceDevVif1PutFifo(u_long128 *source, int pieces) {
    int written = 0;

    while (pieces--) {
        if (LIBDEV_REG32(VIF1_STAT) & VIF_STAT_FIFO_FULL) {
            return written;
        }
        *(volatile u_long128 *)VIF1_FIFO = *source++;
        written++;
    }
    return written;
}
