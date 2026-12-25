// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > sony > libmc > func_00197530.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libmc/func_00197530.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "http/m2c.h"

u8 frombcd(u8);


/* Turns all six parts of a clock reading (year, month, day, hour, minute, second) from the clock's coded form into
   ordinary numbers, in place. In: `arg0`, the reading.
   Name: Sony's, from Monster Hunter's symbol list. AdjustTime calls it before it adds the minutes.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libmc/convertfrombcd.c convertfrombcd
void convertfrombcd(void *arg0) {
    M2C_FIELD(arg0, u8 *, 7) = frombcd(M2C_FIELD(arg0, u8 *, 7));
    M2C_FIELD(arg0, u8 *, 6) = frombcd(M2C_FIELD(arg0, u8 *, 6));
    M2C_FIELD(arg0, u8 *, 5) = frombcd(M2C_FIELD(arg0, u8 *, 5));
    M2C_FIELD(arg0, u8 *, 3) = frombcd(M2C_FIELD(arg0, u8 *, 3));
    M2C_FIELD(arg0, u8 *, 2) = frombcd(M2C_FIELD(arg0, u8 *, 2));
    M2C_FIELD(arg0, u8 *, 1) = frombcd(M2C_FIELD(arg0, u8 *, 1));
}
