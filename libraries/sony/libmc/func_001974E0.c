// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > sony > libmc > func_001974E0.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libmc/func_001974E0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define func_001974E0 tobcd
#include "http/m2c.h"


/* Turns a number from 0 to 99 into "binary-coded decimal", the form the console's clock uses: each decimal digit takes
   four bits, so 59 becomes 0x59. In: the number. Out: the coded form.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libmc/func_001974E0.c func_001974E0
s32 func_001974E0(s32 arg0) {
    u32 temp_a0;

    temp_a0 = arg0 & 0xFF;
    return (((temp_a0 / 10U) * 6) + temp_a0) & 0xFF;
}

/* Turns a binary-coded decimal value from the console's clock (each decimal digit in four bits, so 0x59 is 59) back
   into an ordinary number.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/func_003263E8.c frombcd
unsigned char frombcd(unsigned char x)
{
    unsigned char t = (x >> 4) * 6;
    return x - t;
}
