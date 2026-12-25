// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > sony > libmc > func_001974E0.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libmc/func_001974E0.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "http/m2c.h"


/* Turns a number from 0 to 99 into "binary-coded decimal", the form the console's clock uses: the tens digit and the
   units digit each get one half of a byte (a byte holds one small number, 0 to 255), so 59 is stored as the byte that
   programmers write 0x59 (89 counted normally). In: the number. Out: the coded form.
   Name: Sony's, from Monster Hunter's symbol list. converttobcd calls it for each part of a clock reading.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libmc/tobcd.c tobcd
s32 tobcd(s32 arg0) {
    u32 temp_a0;

    temp_a0 = arg0 & 0xFF;
    return (((temp_a0 / 10U) * 6) + temp_a0) & 0xFF;
}

/* Turns a binary-coded decimal value from the console's clock back into an ordinary number. In that form the tens
   digit and the units digit each take one half of a byte, so the byte programmers write 0x59 is 59. convertfrombcd
   calls it for each part of a clock reading.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/func_003263E8.c frombcd
unsigned char frombcd(unsigned char x)
{
    unsigned char t = (x >> 4) * 6;
    return x - t;
}
