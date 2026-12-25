// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_IsEndcode.c */
/* CRI ADX player: recognising the end of an ADX file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"

/* Says whether a piece of sound data starts with the mark that ends an ADX sound (the two bytes 0x80 0x01). In: `buf`,
   the data; `len`, its length in bytes; `ftrlen`, where to put the end part's length (all of `len`) when it does. Out:
   1 when it does, 0 when not. The movie player's sound part calls it to find where a movie's sound ends.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_IsEndcode
int ADXT_IsEndcode(unsigned char *buf, int len, int *ftrlen) {
    unsigned short word;

    if (len < 2) {
        return 0;
    }
    word = *(unsigned short *)buf;
    if ((unsigned short)((word >> 8) | (word << 8)) != 0x8001) {
        return 0;
    }
    *ftrlen = len;
    return 1;
}
