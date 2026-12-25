// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libdev > sceDevVif1GetFifo.c */
/* From King's Field IV's decomp (Voicedrew11/kfiv-decomp, MIT; its licence is in the LICENSE of this library's folder): src/game/libdev/sceDevVif1GetFifo.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   Words used here: a vector unit (VU0, VU1) is one of two small maths processors beside the main one; a VIF is the
   unit in front of each that unpacks the data sent to it; its line of waiting data (FIFO) holds 16-byte pieces.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "sdk/libdev/common_6.h"
#include "sdk/libdev/libdev_internal.h"

typedef u32 u_long128 __attribute__((mode(TI)));

/* Takes data waiting in the line that runs back from the graphics chip through VIF1, 16 bytes at a time, until the line
   is empty or enough has been read. VIF1 is the unit in front of VU1 that unpacks drawing data on its way there. A
   debugging aid from Sony's library: no code in the game calls it. In: `destination`, where to put it; `pieces`, the
   most 16-byte pieces to take. Out: how many it took.
   Name: Sony's, from King's Field IV's decomp (other decomps have the same code under the same name).
   Games: Both games.
   Versions: Japanese. */
// src: KFIV src/game/libdev/sceDevVif1GetFifo.c sceDevVif1GetFifo
int sceDevVif1GetFifo(u_long128 *destination, int pieces) {
    int read_count = 0;

    while (pieces--) {
        if (!(LIBDEV_REG32(VIF1_STAT) & VIF_STAT_FIFO_COUNT_MASK)) {
            return read_count;
        }
        *destination++ = *(volatile u_long128 *)VIF1_FIFO;
        read_count++;
    }
    return read_count;
}
