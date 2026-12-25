// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > sony > libmc > func_00197530_1.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libmc/func_00197530.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "http/m2c.h"

u8 tobcd(u8);


/* Turns all six parts of a clock reading (year, month, day, hour, minute, second) from ordinary numbers into the
   clock's coded form, in place: each part is one byte (one small number, 0 to 255) holding two decimal digits, one in
   each half (BCD, binary-coded decimal; 25 is stored as the byte programmers write 0x25). It is the opposite of
   convertfrombcd. In: `arg0`, the reading. AdjustTime calls it when it puts a corrected time back.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libmc/converttobcd.c converttobcd
void converttobcd(void *arg0) {
    M2C_FIELD(arg0, u8 *, 7) = tobcd(M2C_FIELD(arg0, u8 *, 7));
    M2C_FIELD(arg0, u8 *, 6) = tobcd(M2C_FIELD(arg0, u8 *, 6));
    M2C_FIELD(arg0, u8 *, 5) = tobcd(M2C_FIELD(arg0, u8 *, 5));
    M2C_FIELD(arg0, u8 *, 3) = tobcd(M2C_FIELD(arg0, u8 *, 3));
    M2C_FIELD(arg0, u8 *, 2) = tobcd(M2C_FIELD(arg0, u8 *, 2));
    M2C_FIELD(arg0, u8 *, 1) = tobcd(M2C_FIELD(arg0, u8 *, 1));
}
